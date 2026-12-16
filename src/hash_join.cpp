#include "simd_bench/hash_join.h"
#include "simd_bench/filter_encoding_ops.h"
#include "simd_bench/hash_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cstring>
#include <unordered_map>

namespace simd_bench::operators {

namespace {

constexpr size_t kJoinBatchSize = 4096;
constexpr size_t kJoinPrefetchDist = 16;

// ============================================================================
// SwissTable SIMD Join Hash Table (Arrow Acero SwissJoin / F14 inspired)
// Unique keys live in SIMD 16-byte control groups; duplicate build rows chain
// via compact uint32_t next_dup[] array (1-based row indices, 0 = end).
// ============================================================================
class SwissJoinHashTable {
public:
    static constexpr uint8_t kEmpty = 0x80u;
    static constexpr size_t kGroupWidth = 16;

    void build(const int64_t* build_keys, const uint64_t* build_hashes, size_t n) {
        size_t cap = 64;
        while (cap * 3 < n * 4) cap <<= 1;  // <= 75% load factor
        capacity_ = cap;
        mask_ = cap - 1;
        ctrl_.assign(cap + kGroupWidth, kEmpty);
        keys_.resize(cap);
        head_row_.assign(cap, 0u);  // 1-based index into build table
        next_dup_.assign(n + 1, 0u);

        for (size_t i = 0; i < n; ++i) {
            if (i + kJoinPrefetchDist < n) {
                size_t pf = static_cast<size_t>(build_hashes[i + kJoinPrefetchDist]) & mask_;
                SIMD_PREFETCH_W(ctrl_.data() + pf);
                SIMD_PREFETCH_W(keys_.data() + pf);
            }
            int64_t key = build_keys[i];
            uint64_t h = build_hashes[i];
            uint8_t h2 = static_cast<uint8_t>((h >> 57) & 0x7Fu);
            size_t pos = static_cast<size_t>(h) & mask_;
            uint32_t row1 = static_cast<uint32_t>(i + 1);

            while (true) {
                uint32_t match_mask = match_byte_16(ctrl_.data() + pos, h2);
                bool found = false;
                while (match_mask != 0) {
                    int bit = ctz32(match_mask);
                    size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                    if (keys_[idx] == key) {
                        next_dup_[row1] = head_row_[idx];
                        head_row_[idx] = row1;
                        found = true;
                        break;
                    }
                    match_mask &= (match_mask - 1);
                }
                if (found) break;

                uint32_t empty_mask = match_byte_16(ctrl_.data() + pos, kEmpty);
                if (empty_mask != 0) {
                    int bit = ctz32(empty_mask);
                    size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                    ctrl_[idx] = h2;
                    if (idx < kGroupWidth) ctrl_[capacity_ + idx] = h2;
                    keys_[idx] = key;
                    head_row_[idx] = row1;
                    break;
                }
                pos = (pos + kGroupWidth) & mask_;
            }
        }
    }

    SIMD_ALWAYS_INLINE void prefetch(uint64_t hash) const {
        size_t pos = static_cast<size_t>(hash) & mask_;
        SIMD_PREFETCH_R(ctrl_.data() + pos);
        SIMD_PREFETCH_R(keys_.data() + pos);
    }

    // Returns 1-based head row index in build table, or 0 if not found
    SIMD_ALWAYS_INLINE uint32_t find_head(int64_t key, uint64_t hash) const {
        const uint8_t h2 = static_cast<uint8_t>((hash >> 57) & 0x7Fu);
        size_t pos = static_cast<size_t>(hash) & mask_;
        while (true) {
            uint32_t match_mask = match_byte_16(ctrl_.data() + pos, h2);
            while (match_mask != 0) {
                int bit = ctz32(match_mask);
                size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                if (SIMD_LIKELY(keys_[idx] == key)) {
                    return head_row_[idx];
                }
                match_mask &= (match_mask - 1);
            }
            if (SIMD_LIKELY(match_byte_16(ctrl_.data() + pos, kEmpty) != 0)) {
                return 0;
            }
            pos = (pos + kGroupWidth) & mask_;
        }
    }

    SIMD_ALWAYS_INLINE uint32_t next_row(uint32_t row1) const {
        return next_dup_[row1];
    }

private:
    static SIMD_ALWAYS_INLINE uint32_t match_byte_16(const uint8_t* ctrl_ptr, uint8_t target) {
#if SIMD_X86_64
        __m128i grp = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl_ptr));
        __m128i cmp = _mm_cmpeq_epi8(grp, _mm_set1_epi8(static_cast<char>(target)));
        return static_cast<uint32_t>(_mm_movemask_epi8(cmp));
#elif SIMD_HAS_NEON
        uint8x16_t grp = vld1q_u8(ctrl_ptr);
        uint8x16_t cmp = vceqq_u8(grp, vdupq_n_u8(target));
        static constexpr uint8_t kWeights[16] = {
            1, 2, 4, 8, 16, 32, 64, 128, 1, 2, 4, 8, 16, 32, 64, 128};
        uint8x16_t w = vandq_u8(cmp, vld1q_u8(kWeights));
        return static_cast<uint32_t>(vaddv_u8(vget_low_u8(w))) |
               (static_cast<uint32_t>(vaddv_u8(vget_high_u8(w))) << 8);
#else
        uint32_t m = 0;
        for (size_t i = 0; i < 16; ++i) {
            if (ctrl_ptr[i] == target) m |= (1u << i);
        }
        return m;
#endif
    }

    size_t capacity_ = 0;
    size_t mask_ = 0;
    std::vector<uint8_t> ctrl_;
    std::vector<int64_t> keys_;
    std::vector<uint32_t> head_row_;
    std::vector<uint32_t> next_dup_;
};

}  // namespace

// ============================================================================
// 1. Baseline: std::unordered_multimap row-at-a-time HashJoin
// ============================================================================
JoinOutputSummary hash_join_scalar_stdmap(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n) {
    std::unordered_multimap<int64_t, int32_t> map;
    map.reserve(build_n);
    for (size_t i = 0; i < build_n; ++i) {
        map.emplace(build_keys[i], build_vals[i]);
    }

    JoinOutputSummary out;
    for (size_t i = 0; i < probe_n; ++i) {
        auto range = map.equal_range(probe_keys[i]);
        for (auto it = range.first; it != range.second; ++it) {
            out.match_count++;
            out.checksum += static_cast<int64_t>(probe_vals[i]) + static_cast<int64_t>(it->second);
        }
    }
    return out;
}

// ============================================================================
// 2. Apache Doris-style JoinHashTable (first[]/next[] array chaining)
//    + Batch CRC32C hash + Optional SIMD Blocked Bloom Runtime Filter
//    + Doris SelectionVector compaction + Batch Prefetching
// ============================================================================
JoinOutputSummary hash_join_doris_style(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n,
    bool enable_bloom_filter) {
    JoinOutputSummary out;
    if (build_n == 0 || probe_n == 0) return out;

    // --- BUILD PHASE ---
    // Bucket size = power of 2 >= 2 * build_n (Doris hash_join_table_calc_bucket_size)
    size_t bucket_size = 64;
    while (bucket_size < build_n * 2) bucket_size <<= 1;
    const uint64_t bucket_mask = bucket_size - 1;

    std::vector<uint32_t> first(bucket_size, 0u);
    std::vector<uint32_t> next(build_n + 1, 0u);  // 1-based row index; 0 = end of chain

    std::vector<uint64_t> build_hashes(build_n);
    hash_ops::batch_hash_u64_crc32_hw(
        reinterpret_cast<const uint64_t*>(build_keys), build_hashes.data(), build_n);

    // Optional Runtime Filter (256-bit SIMD Blocked Bloom Filter)
    std::unique_ptr<hash_ops::BlockedBloomFilter> bloom;
    if (enable_bloom_filter) {
        bloom = std::make_unique<hash_ops::BlockedBloomFilter>(build_n, 10.0);
        bloom->insert_batch(build_hashes.data(), build_n);
    }

    // Build compact first[] / next[] chains with lookahead prefetch
    for (size_t i = 0; i < build_n; ++i) {
        if (i + kJoinPrefetchDist < build_n) {
            SIMD_PREFETCH_W(&first[build_hashes[i + kJoinPrefetchDist] & bucket_mask]);
        }
        uint64_t b = build_hashes[i] & bucket_mask;
        uint32_t row1 = static_cast<uint32_t>(i + 1);
        next[row1] = first[b];
        first[b] = row1;
    }

    // --- PROBE PHASE (4096-row vectorized blocks) ---
    alignas(64) uint64_t p_hashes[kJoinBatchSize];
    alignas(64) uint8_t bf_mask[kJoinBatchSize];
    alignas(64) uint32_t sel_idx[kJoinBatchSize + 16];
    alignas(64) uint32_t bucket_heads[kJoinBatchSize];

    for (size_t offset = 0; offset < probe_n; offset += kJoinBatchSize) {
        size_t batch_n = std::min(kJoinBatchSize, probe_n - offset);
        const int64_t* pk = probe_keys + offset;
        const int32_t* pv = probe_vals + offset;

        // Step 1: Batch CRC32C hashing
        hash_ops::batch_hash_u64_crc32_hw(reinterpret_cast<const uint64_t*>(pk), p_hashes, batch_n);

        // Step 2: Optional SIMD Blocked Bloom Filter + Doris SelectionVector compaction
        size_t active_n = batch_n;
        if (bloom) {
            size_t hits = bloom->find_batch_simd(p_hashes, batch_n, bf_mask);
            if (hits == 0) continue;
            active_n = filter_enc::build_selection_vector_simd(bf_mask, batch_n, sel_idx);
        } else {
            for (size_t i = 0; i < batch_n; ++i) sel_idx[i] = static_cast<uint32_t>(i);
        }

        // Step 3: Doris pre_build_idxs() — prefetch & fetch bucket heads in batch
        for (size_t s = 0; s < active_n; ++s) {
            if (s + kJoinPrefetchDist < active_n) {
                uint32_t pf_row = sel_idx[s + kJoinPrefetchDist];
                SIMD_PREFETCH_R(&first[p_hashes[pf_row] & bucket_mask]);
            }
            uint32_t row = sel_idx[s];
            bucket_heads[s] = first[p_hashes[row] & bucket_mask];
        }

        // Step 4: Walk compact next[] chain with prefetch on build_keys[head - 1]
        for (size_t s = 0; s < active_n; ++s) {
            if (s + kJoinPrefetchDist < active_n) {
                uint32_t pf_head = bucket_heads[s + kJoinPrefetchDist];
                if (pf_head != 0) {
                    SIMD_PREFETCH_R(&build_keys[pf_head - 1]);
                    SIMD_PREFETCH_R(&build_vals[pf_head - 1]);
                }
            }
            uint32_t build_idx = bucket_heads[s];
            if (build_idx == 0) continue;

            uint32_t p_row = sel_idx[s];
            int64_t key = pk[p_row];
            int64_t p_val = pv[p_row];
            while (build_idx != 0) {
                uint32_t b_row = build_idx - 1;
                if (SIMD_LIKELY(build_keys[b_row] == key)) {
                    out.match_count++;
                    out.checksum += p_val + static_cast<int64_t>(build_vals[b_row]);
                }
                build_idx = next[build_idx];
            }
        }
    }

    return out;
}

// ============================================================================
// 3. Arrow Acero SwissJoin / SIMD SwissTable HashJoin
// ============================================================================
JoinOutputSummary hash_join_swiss_simd(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n,
    bool enable_bloom_filter) {
    JoinOutputSummary out;
    if (build_n == 0 || probe_n == 0) return out;

    // --- BUILD PHASE ---
    std::vector<uint64_t> build_hashes(build_n);
    hash_ops::batch_hash_u64_crc32_hw(
        reinterpret_cast<const uint64_t*>(build_keys), build_hashes.data(), build_n);

    std::unique_ptr<hash_ops::BlockedBloomFilter> bloom;
    if (enable_bloom_filter) {
        bloom = std::make_unique<hash_ops::BlockedBloomFilter>(build_n, 10.0);
        bloom->insert_batch(build_hashes.data(), build_n);
    }

    SwissJoinHashTable table;
    table.build(build_keys, build_hashes.data(), build_n);

    // --- PROBE PHASE ---
    alignas(64) uint64_t p_hashes[kJoinBatchSize];
    alignas(64) uint8_t bf_mask[kJoinBatchSize];
    alignas(64) uint32_t sel_idx[kJoinBatchSize + 16];

    for (size_t offset = 0; offset < probe_n; offset += kJoinBatchSize) {
        size_t batch_n = std::min(kJoinBatchSize, probe_n - offset);
        const int64_t* pk = probe_keys + offset;
        const int32_t* pv = probe_vals + offset;

        hash_ops::batch_hash_u64_crc32_hw(reinterpret_cast<const uint64_t*>(pk), p_hashes, batch_n);

        size_t active_n = batch_n;
        if (bloom) {
            size_t hits = bloom->find_batch_simd(p_hashes, batch_n, bf_mask);
            if (hits == 0) continue;
            active_n = filter_enc::build_selection_vector_simd(bf_mask, batch_n, sel_idx);
        } else {
            for (size_t i = 0; i < batch_n; ++i) sel_idx[i] = static_cast<uint32_t>(i);
        }

        for (size_t s = 0; s < active_n; ++s) {
            if (s + kJoinPrefetchDist < active_n) {
                table.prefetch(p_hashes[sel_idx[s + kJoinPrefetchDist]]);
            }
            uint32_t p_row = sel_idx[s];
            uint32_t row1 = table.find_head(pk[p_row], p_hashes[p_row]);
            if (row1 == 0) continue;

            int64_t p_val = pv[p_row];
            while (row1 != 0) {
                out.match_count++;
                out.checksum += p_val + static_cast<int64_t>(build_vals[row1 - 1]);
                row1 = table.next_row(row1);
            }
        }
    }

    return out;
}

}  // namespace simd_bench::operators
