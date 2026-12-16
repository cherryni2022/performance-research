#include "simd_bench/hash_aggregate.h"
#include "simd_bench/hash_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cstring>
#include <limits>
#include <unordered_map>

namespace simd_bench::operators {

namespace {

constexpr size_t kBatchSize = 4096;
constexpr size_t kPrefetchDist = 16;

// ============================================================================
// ClickHouse-style Open-Addressing Linear Probing Hash Table (power-of-2, 0.5 max load)
// ============================================================================
class ClickHouseHashMap {
public:
    struct Slot {
        int64_t key = 0;
        uint32_t group_id = 0;
        uint8_t occupied = 0;
    };

    explicit ClickHouseHashMap(size_t init_cap = 1024) {
        size_t cap = 64;
        while (cap < init_cap) cap <<= 1;
        slots_.resize(cap);
        mask_ = cap - 1;
    }

    SIMD_ALWAYS_INLINE void prefetch(uint64_t hash) const {
        SIMD_PREFETCH_R(&slots_[hash & mask_]);
    }

    SIMD_ALWAYS_INLINE uint32_t find_or_emplace(int64_t key, uint64_t hash, uint32_t& num_groups) {
        if (SIMD_UNLIKELY((size_ + 1) * 2 > slots_.size())) {
            rehash(slots_.size() * 2);
        }
        size_t pos = static_cast<size_t>(hash) & mask_;
        while (true) {
            Slot& s = slots_[pos];
            if (!s.occupied) {
                s.occupied = 1;
                s.key = key;
                s.group_id = num_groups++;
                ++size_;
                return s.group_id;
            }
            if (s.key == key) {
                return s.group_id;
            }
            pos = (pos + 1) & mask_;
        }
    }

private:
    void rehash(size_t new_cap) {
        std::vector<Slot> old = std::move(slots_);
        slots_.assign(new_cap, Slot{});
        mask_ = new_cap - 1;
        for (const auto& s : old) {
            if (!s.occupied) continue;
            uint64_t h = hash_ops::int_hash_crc32_hw(static_cast<uint64_t>(s.key));
            size_t pos = static_cast<size_t>(h) & mask_;
            while (slots_[pos].occupied) {
                pos = (pos + 1) & mask_;
            }
            slots_[pos] = s;
        }
    }

    std::vector<Slot> slots_;
    size_t mask_ = 0;
    size_t size_ = 0;
};

// ============================================================================
// Doris PHHashMap / SwissTable (16-byte SIMD Control Group Probing)
// Control byte encoding:
//   0x80 (kEmpty) = empty slot
//   0x00..0x7F    = 7-bit h2 fingerprint of an occupied slot
// ============================================================================
class SwissAggHashMap {
public:
    static constexpr uint8_t kEmpty = 0x80u;
    static constexpr size_t kGroupWidth = 16;

    explicit SwissAggHashMap(size_t init_cap = 1024) {
        size_t cap = 64;
        while (cap < init_cap) cap <<= 1;
        alloc(cap);
    }

    SIMD_ALWAYS_INLINE void prefetch(uint64_t hash) const {
        size_t pos = static_cast<size_t>(hash) & mask_;
        SIMD_PREFETCH_R(ctrl_.data() + pos);
        SIMD_PREFETCH_R(keys_.data() + pos);
    }

    SIMD_ALWAYS_INLINE uint32_t find_or_emplace(int64_t key, uint64_t hash, uint32_t& num_groups) {
        // Maintain <= 75% load factor (SwissTable handles higher load than linear probing!)
        if (SIMD_UNLIKELY((size_ + 1) * 4 >= capacity_ * 3)) {
            rehash(capacity_ * 2);
        }
        const uint8_t h2 = static_cast<uint8_t>((hash >> 57) & 0x7Fu);
        size_t pos = static_cast<size_t>(hash) & mask_;

        while (true) {
            uint32_t match_mask = match_byte_16(ctrl_.data() + pos, h2);
            while (match_mask != 0) {
                int bit = ctz32(match_mask);
                size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                if (SIMD_LIKELY(keys_[idx] == key)) {
                    return group_ids_[idx];
                }
                match_mask &= (match_mask - 1);
            }
            uint32_t empty_mask = match_byte_16(ctrl_.data() + pos, kEmpty);
            if (SIMD_LIKELY(empty_mask != 0)) {
                int bit = ctz32(empty_mask);
                size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                set_ctrl(idx, h2);
                keys_[idx] = key;
                uint32_t gid = num_groups++;
                group_ids_[idx] = gid;
                ++size_;
                return gid;
            }
            pos = (pos + kGroupWidth) & mask_;
        }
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
        // Compress 16 bytes (0x00/0xFF) into 16-bit mask
        static constexpr uint8_t kWeights[16] = {
            1, 2, 4, 8, 16, 32, 64, 128, 1, 2, 4, 8, 16, 32, 64, 128};
        uint8x16_t w = vandq_u8(cmp, vld1q_u8(kWeights));
        uint32_t lo = vaddv_u8(vget_low_u8(w));
        uint32_t hi = vaddv_u8(vget_high_u8(w));
        return lo | (hi << 8);
#else
        uint32_t m = 0;
        for (size_t i = 0; i < 16; ++i) {
            if (ctrl_ptr[i] == target) m |= (1u << i);
        }
        return m;
#endif
    }

    SIMD_ALWAYS_INLINE void set_ctrl(size_t idx, uint8_t val) {
        ctrl_[idx] = val;
        // Mirror first 16 bytes at the end so unaligned 16-byte loads wrap seamlessly!
        if (idx < kGroupWidth) {
            ctrl_[capacity_ + idx] = val;
        }
    }

    void alloc(size_t cap) {
        capacity_ = cap;
        mask_ = cap - 1;
        ctrl_.assign(cap + kGroupWidth, kEmpty);
        keys_.resize(cap);
        group_ids_.resize(cap);
    }

    void rehash(size_t new_cap) {
        auto old_ctrl = std::move(ctrl_);
        auto old_keys = std::move(keys_);
        auto old_gids = std::move(group_ids_);
        size_t old_cap = capacity_;

        alloc(new_cap);
        for (size_t i = 0; i < old_cap; ++i) {
            if (old_ctrl[i] == kEmpty) continue;
            int64_t k = old_keys[i];
            uint64_t h = hash_ops::int_hash_crc32_hw(static_cast<uint64_t>(k));
            uint8_t h2 = static_cast<uint8_t>((h >> 57) & 0x7Fu);
            size_t pos = static_cast<size_t>(h) & mask_;
            while (true) {
                uint32_t em = match_byte_16(ctrl_.data() + pos, kEmpty);
                if (em != 0) {
                    int bit = ctz32(em);
                    size_t idx = (pos + static_cast<size_t>(bit)) & mask_;
                    set_ctrl(idx, h2);
                    keys_[idx] = k;
                    group_ids_[idx] = old_gids[i];
                    break;
                }
                pos = (pos + kGroupWidth) & mask_;
            }
        }
    }

    size_t capacity_ = 0;
    size_t mask_ = 0;
    size_t size_ = 0;
    std::vector<uint8_t> ctrl_;
    std::vector<int64_t> keys_;
    std::vector<uint32_t> group_ids_;
};

// SoA aggregate state storage for better cache locality during batch updates
struct SoAAggStates {
    std::vector<int64_t> keys;
    std::vector<int64_t> sums;
    std::vector<int64_t> counts;
    std::vector<int32_t> mins;
    std::vector<int32_t> maxs;

    void ensure_capacity(uint32_t num_groups) {
        if (num_groups > sums.size()) {
            size_t new_sz = std::max<size_t>(num_groups, sums.size() * 2 + 64);
            keys.resize(new_sz, 0);
            sums.resize(new_sz, 0);
            counts.resize(new_sz, 0);
            mins.resize(new_sz, std::numeric_limits<int32_t>::max());
            maxs.resize(new_sz, std::numeric_limits<int32_t>::min());
        }
    }

    std::vector<AggResultRow> export_rows(uint32_t num_groups) const {
        std::vector<AggResultRow> res(num_groups);
        for (uint32_t g = 0; g < num_groups; ++g) {
            res[g] = AggResultRow{keys[g], sums[g], counts[g], mins[g], maxs[g]};
        }
        return res;
    }
};

}  // namespace

// ============================================================================
// 1. Scalar Baseline (std::unordered_map)
// ============================================================================
std::vector<AggResultRow> hash_agg_scalar_stdmap(const int64_t* keys, const int32_t* vals, size_t n) {
    std::unordered_map<int64_t, AggResultRow> map;
    map.reserve(1024);
    for (size_t i = 0; i < n; ++i) {
        auto& st = map[keys[i]];
        if (st.count == 0) {
            st.key = keys[i];
            st.sum = vals[i];
            st.count = 1;
            st.min_val = vals[i];
            st.max_val = vals[i];
        } else {
            st.sum += vals[i];
            st.count += 1;
            if (vals[i] < st.min_val) st.min_val = vals[i];
            if (vals[i] > st.max_val) st.max_val = vals[i];
        }
    }
    std::vector<AggResultRow> out;
    out.reserve(map.size());
    for (auto& kv : map) {
        out.push_back(kv.second);
    }
    return out;
}

// ============================================================================
// 2. ClickHouse-style HashAggregate
//    - Fast path: FixedHashTable direct-index lookup when keys fit in [0, 65536)
//    - General path: Open-addressing + HW CRC32C batch hash + Lookahead Prefetch
// ============================================================================
std::vector<AggResultRow> hash_agg_clickhouse_style(const int64_t* keys, const int32_t* vals, size_t n) {
    if (n == 0) return {};

    // Quick SIMD-friendly range scan on first 4096 keys to check if FixedHashTable applies
    // (mirrors ClickHouse FixedHashTable for UInt8/UInt16 / low-range integer keys)
    int64_t min_k = keys[0], max_k = keys[0];
    size_t probe_len = std::min<size_t>(n, 4096);
    for (size_t i = 1; i < probe_len; ++i) {
        if (keys[i] < min_k) min_k = keys[i];
        if (keys[i] > max_k) max_k = keys[i];
    }

    if (min_k >= 0 && max_k < 65536) {
        // Verify full range or bail out dynamically if a key exceeds 65535
        bool all_in_range = true;
        static constexpr size_t kFixedCap = 65536;
        std::vector<int64_t> sums(kFixedCap, 0);
        std::vector<int64_t> counts(kFixedCap, 0);
        std::vector<int32_t> mins(kFixedCap, std::numeric_limits<int32_t>::max());
        std::vector<int32_t> maxs(kFixedCap, std::numeric_limits<int32_t>::min());

        size_t i = 0;
        for (; i < n; ++i) {
            uint64_t k = static_cast<uint64_t>(keys[i]);
            if (SIMD_UNLIKELY(k >= kFixedCap)) {
                all_in_range = false;
                break;
            }
            int32_t v = vals[i];
            sums[k] += v;
            counts[k] += 1;
            if (v < mins[k]) mins[k] = v;
            if (v > maxs[k]) maxs[k] = v;
        }
        if (all_in_range) {
            std::vector<AggResultRow> out;
            out.reserve(static_cast<size_t>(max_k - min_k + 1));
            for (size_t k = 0; k < kFixedCap; ++k) {
                if (counts[k] > 0) {
                    out.push_back(AggResultRow{static_cast<int64_t>(k), sums[k], counts[k], mins[k], maxs[k]});
                }
            }
            return out;
        }
    }

    // General ClickHouse HashTable path: batch CRC32C hash + software prefetch + SoA state updates
    ClickHouseHashMap table(2048);
    SoAAggStates states;
    uint32_t num_groups = 0;
    states.ensure_capacity(2048);

    alignas(64) uint64_t hashes[kBatchSize];
    alignas(64) uint32_t gids[kBatchSize];

    for (size_t offset = 0; offset < n; offset += kBatchSize) {
        size_t batch_n = std::min(kBatchSize, n - offset);
        const int64_t* b_keys = keys + offset;
        const int32_t* b_vals = vals + offset;

        // Stage 1: Vectorized / ILP HW CRC32C batch hashing
        hash_ops::batch_hash_u64_crc32_hw(reinterpret_cast<const uint64_t*>(b_keys), hashes, batch_n);

        // Stage 2: Batched HashTable lookup/emplace with software prefetching
        for (size_t i = 0; i < batch_n; ++i) {
            if (i + kPrefetchDist < batch_n) {
                table.prefetch(hashes[i + kPrefetchDist]);
            }
            uint32_t prev_groups = num_groups;
            uint32_t gid = table.find_or_emplace(b_keys[i], hashes[i], num_groups);
            gids[i] = gid;
            if (SIMD_UNLIKELY(num_groups > prev_groups)) {
                states.ensure_capacity(num_groups);
                states.keys[gid] = b_keys[i];
            }
        }

        // Stage 3: Columnar SoA aggregation update
        int64_t* SIMD_RESTRICT sums = states.sums.data();
        int64_t* SIMD_RESTRICT counts = states.counts.data();
        int32_t* SIMD_RESTRICT mins = states.mins.data();
        int32_t* SIMD_RESTRICT maxs = states.maxs.data();
        for (size_t i = 0; i < batch_n; ++i) {
            uint32_t g = gids[i];
            int32_t v = b_vals[i];
            sums[g] += v;
            counts[g] += 1;
            if (v < mins[g]) mins[g] = v;
            if (v > maxs[g]) maxs[g] = v;
        }
    }

    return states.export_rows(num_groups);
}

// ============================================================================
// 3. Doris-style SwissTable (PHHashMap) HashAggregate
//    - Always uses SIMD 16-byte control-group SwissTable (no FixedHashTable shortcut)
//      so benchmarks cleanly compare SwissTable SIMD probing vs linear probing!
// ============================================================================
std::vector<AggResultRow> hash_agg_doris_swiss_style(const int64_t* keys, const int32_t* vals, size_t n) {
    if (n == 0) return {};

    SwissAggHashMap table(2048);
    SoAAggStates states;
    uint32_t num_groups = 0;
    states.ensure_capacity(2048);

    alignas(64) uint64_t hashes[kBatchSize];
    alignas(64) uint32_t gids[kBatchSize];

    for (size_t offset = 0; offset < n; offset += kBatchSize) {
        size_t batch_n = std::min(kBatchSize, n - offset);
        const int64_t* b_keys = keys + offset;
        const int32_t* b_vals = vals + offset;

        // Stage 1: Batch HW CRC32C hash
        hash_ops::batch_hash_u64_crc32_hw(reinterpret_cast<const uint64_t*>(b_keys), hashes, batch_n);

        // Stage 2: SIMD SwissTable probing with software prefetching
        for (size_t i = 0; i < batch_n; ++i) {
            if (i + kPrefetchDist < batch_n) {
                table.prefetch(hashes[i + kPrefetchDist]);
            }
            uint32_t prev_groups = num_groups;
            uint32_t gid = table.find_or_emplace(b_keys[i], hashes[i], num_groups);
            gids[i] = gid;
            if (SIMD_UNLIKELY(num_groups > prev_groups)) {
                states.ensure_capacity(num_groups);
                states.keys[gid] = b_keys[i];
            }
        }

        // Stage 3: Columnar SoA aggregation update
        int64_t* SIMD_RESTRICT sums = states.sums.data();
        int64_t* SIMD_RESTRICT counts = states.counts.data();
        int32_t* SIMD_RESTRICT mins = states.mins.data();
        int32_t* SIMD_RESTRICT maxs = states.maxs.data();
        for (size_t i = 0; i < batch_n; ++i) {
            uint32_t g = gids[i];
            int32_t v = b_vals[i];
            sums[g] += v;
            counts[g] += 1;
            if (v < mins[g]) mins[g] = v;
            if (v > maxs[g]) maxs[g] = v;
        }
    }

    return states.export_rows(num_groups);
}

// ============================================================================
// 4. ClickHouse-style Conditional Sum (AggregateFunctionSum::addManyConditional)
// ============================================================================
SIMD_NO_AUTOVEC_FN
int64_t conditional_sum_i32_scalar(const int32_t* vals, const uint8_t* filter, size_t n) {
    int64_t acc = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (filter[i]) {
            acc += vals[i];
        }
    }
    return acc;
}

int64_t conditional_sum_i32_simd(const int32_t* vals, const uint8_t* filter, size_t n) {
    int64_t total = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    __m256i acc0 = zero;
    __m256i acc1 = zero;
    for (; i + 8 <= n; i += 8) {
        // Load 8 filter bytes -> expand to 8 x int32 -> compare != 0 -> mask values
        __m128i f8 = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(filter + i));
        __m256i f32 = _mm256_cvtepu8_epi32(f8);
        __m256i keep = _mm256_cmpgt_epi32(f32, zero);
        __m256i v = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(vals + i)), keep);
        // Widen 4 low + 4 high int32 to int64 and accumulate branchlessly
        __m256i lo64 = _mm256_cvtepi32_epi64(_mm256_castsi256_si128(v));
        __m256i hi64 = _mm256_cvtepi32_epi64(_mm256_extracti128_si256(v, 1));
        acc0 = _mm256_add_epi64(acc0, lo64);
        acc1 = _mm256_add_epi64(acc1, hi64);
    }
    __m256i acc = _mm256_add_epi64(acc0, acc1);
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), acc);
    total = tmp[0] + tmp[1] + tmp[2] + tmp[3];
#elif SIMD_HAS_NEON
    int64x2_t acc0 = vdupq_n_s64(0);
    int64x2_t acc1 = vdupq_n_s64(0);
    for (; i + 8 <= n; i += 8) {
        uint8x8_t f8 = vld1_u8(filter + i);
        uint16x8_t f16 = vmovl_u8(f8);
        uint32x4_t m0 = vtstq_u32(vmovl_u16(vget_low_u16(f16)), vdupq_n_u32(0xFF));
        uint32x4_t m1 = vtstq_u32(vmovl_u16(vget_high_u16(f16)), vdupq_n_u32(0xFF));
        int32x4_t v0 = vandq_s32(vld1q_s32(vals + i), vreinterpretq_s32_u32(m0));
        int32x4_t v1 = vandq_s32(vld1q_s32(vals + i + 4), vreinterpretq_s32_u32(m1));
        acc0 = vaddq_s64(acc0, vaddl_s32(vget_low_s32(v0), vget_high_s32(v0)));
        acc1 = vaddq_s64(acc1, vaddl_s32(vget_low_s32(v1), vget_high_s32(v1)));
    }
    total = vaddvq_s64(vaddq_s64(acc0, acc1));
#endif
    for (; i < n; ++i) {
        if (filter[i]) total += vals[i];
    }
    return total;
}

}  // namespace simd_bench::operators
