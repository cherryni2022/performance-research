#pragma once

#include "simd_bench/simd_config.h"

#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <vector>

#ifdef SIMD_BENCH_HAS_ABSL
#  include <absl/container/flat_hash_map.h>
#endif

namespace simd_bench::hashtable_bloom {

// ============================================================================
// 1. Control Tag Matching Micro-Kernels (16-byte SwissTable Group & 14-slot F14 Chunk)
// ============================================================================

// SwissTable control byte encoding (Abseil / Velox / Doris / Arrow style):
//   0x00..0x7F : occupied slot storing 7-bit H2 fingerprint
//   0x80       : empty slot (kSwissCtrlEmpty)
//   0xFE       : deleted / tombstone slot (kSwissCtrlDeleted)
static constexpr uint8_t kSwissCtrlEmpty = 0x80u;
static constexpr uint8_t kSwissCtrlDeleted = 0xFEu;

// Meta F14 chunk header encoding (16 bytes per chunk):
//   bytes 0..13 : 14 slot tags; 0x00 (MSB=0) = empty, 0x80..0xFF (MSB=1) = occupied 7-bit tag | 0x80
//   byte  14    : occupied_count (0..14) / hosted metadata
//   byte  15    : outbound overflow_count (saturating at 255; 0 allows early-exit on miss)
static constexpr uint8_t kF14TagOccupiedBit = 0x80u;
static constexpr uint16_t kF14SlotMask = 0x3FFFu;  // bits 0..13

// Batch tag search over num_groups 16-byte SwissTable control groups.
// Writes 16-bit match mask (ctrl[j] == target_h2) and 16-bit empty mask (ctrl[j] == kSwissCtrlEmpty)
// for each group. Returns total number of tag matches across all groups.
size_t match_ctrl_groups_16_scalar(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                   uint16_t* out_match_masks, uint16_t* out_empty_masks);
size_t match_ctrl_groups_16_simd(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                 uint16_t* out_match_masks, uint16_t* out_empty_masks);
size_t match_ctrl_groups_32_avx2(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                 uint16_t* out_match_masks, uint16_t* out_empty_masks);

// Batch tag search over num_chunks 16-byte Meta F14 chunk headers (14 valid tag slots per chunk).
// Writes 14-bit match mask (header[j] == target_tag) and 14-bit empty mask ((header[j] & 0x80) == 0)
// masked to bits 0..13 for each chunk. Returns total number of tag matches across all chunks.
size_t match_f14_chunks_scalar(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                               uint16_t* out_match_masks, uint16_t* out_empty_masks);
size_t match_f14_chunks_simd(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                             uint16_t* out_match_masks, uint16_t* out_empty_masks);
size_t match_f14_chunks_dual_avx2(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                                  uint16_t* out_match_masks, uint16_t* out_empty_masks);

// ============================================================================
// 2. Hash Table Lookup / Probe Architectures (uint64_t key -> uint64_t value)
// ============================================================================

// 2a. Baseline: std::unordered_map (separate chaining scalar reference)
class StdUnorderedMapTable {
public:
    explicit StdUnorderedMapTable(size_t bucket_capacity = 64);

    void insert(uint64_t key, uint64_t value);
    bool find(uint64_t key, uint64_t& out_value) const;
    size_t find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals, uint8_t* out_found) const;

    size_t size() const { return map_.size(); }
    size_t capacity() const { return map_.bucket_count(); }

private:
    std::unordered_map<uint64_t, uint64_t> map_;
};

// 2b. ClickHouse-style Open-Addressing Hash Table:
//     - Power-of-two linear probing with flat 16-byte {key, value} slots
//     - Zero-key sentinel (key == 0 marks empty slot; real key 0 stored out-of-line)
//     - Hardware CRC32C 64-bit hash + batched lookahead prefetch
class ClickHouseHashTable {
public:
    explicit ClickHouseHashTable(size_t slot_capacity = 64, double max_load_factor = 0.90);

    void insert(uint64_t key, uint64_t value);
    bool find(uint64_t key, uint64_t& out_value) const;
    size_t find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals, uint8_t* out_found) const;

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }

private:
    struct Slot {
        uint64_t key = 0;
        uint64_t val = 0;
    };

    void rehash(size_t new_cap);

    AlignedVector<Slot> slots_;
    size_t capacity_ = 0;
    size_t mask_ = 0;
    size_t size_ = 0;
    size_t rehash_threshold_ = 0;
    double max_load_factor_ = 0.90;
    bool has_zero_ = false;
    uint64_t zero_val_ = 0;
};

// 2c. SwissTable SIMD Hash Table (Velox / Abseil / Arrow style):
//     - 16-byte sliding-window control metadata with 16-byte mirrored tail (true Abseil layout)
//     - SIMD _mm_cmpeq_epi8 + _mm_movemask_epi8 (x86_64) / NEON vceqq_u8 + vshrn_n_u16 (ARM64)
//     - Triangular probing (step += 16) + 16-ahead batch software prefetch
class SwissHashTable {
public:
    static constexpr size_t kGroupWidth = 16;

    explicit SwissHashTable(size_t slot_capacity = 64, double max_load_factor = 0.90);

    void insert(uint64_t key, uint64_t value);
    bool find(uint64_t key, uint64_t& out_value) const;
    size_t find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals, uint8_t* out_found) const;

    size_t size() const { return size_; }
    size_t capacity() const { return capacity_; }

private:
    struct Slot {
        uint64_t key = 0;
        uint64_t val = 0;
    };

    void allocate(size_t cap);
    void rehash(size_t new_cap);
    void set_ctrl(size_t idx, uint8_t val);
    bool find_with_hash(uint64_t key, uint64_t hash, uint64_t& out_value) const;

    AlignedVector<uint8_t> ctrl_;
    AlignedVector<Slot> slots_;
    size_t capacity_ = 0;
    size_t mask_ = 0;
    size_t size_ = 0;
    size_t rehash_threshold_ = 0;
    double max_load_factor_ = 0.90;
};

// 2d. Meta F14-style Chunk Hash Table:
//     - 14-slot cache-line-aligned 256-byte chunks (16-byte SIMD header + 14 x 16-byte slots)
//     - Byte 15 outbound overflow counter enables immediate miss termination even on full chunks
//     - Double-hashing probe sequence over prime chunk count (exact load matching via Lemire fast-range)
//     - SIMD tag matching + 16-ahead batch software prefetch
class F14HashTable {
public:
    static constexpr size_t kChunkSlots = 14;

    explicit F14HashTable(size_t slot_capacity = 64, double max_load_factor = 0.90);

    void insert(uint64_t key, uint64_t value);
    bool find(uint64_t key, uint64_t& out_value) const;
    size_t find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals, uint8_t* out_found) const;

    size_t size() const { return size_; }
    size_t capacity() const { return num_chunks_ * kChunkSlots; }
    size_t num_chunks() const { return num_chunks_; }

private:
    struct Slot {
        uint64_t key = 0;
        uint64_t val = 0;
    };

    struct alignas(64) Chunk {
        uint8_t tags[kChunkSlots];
        uint8_t occupied_count;
        uint8_t overflow_count;
        Slot slots[kChunkSlots];
        uint8_t pad[16];
    };
    static_assert(sizeof(Chunk) == 256, "F14 Chunk must be 4 cache lines (256 bytes)");
    static_assert(alignof(Chunk) == 64, "F14 Chunk must be 64-byte cache-line aligned");

    void allocate(size_t target_slots);
    void rehash(size_t new_target_slots);
    bool find_with_hash(uint64_t key, uint64_t hash, uint64_t& out_value) const;

    AlignedVector<Chunk> chunks_;
    size_t num_chunks_ = 0;
    size_t size_ = 0;
    size_t rehash_threshold_ = 0;
    double max_load_factor_ = 0.90;
};

#ifdef SIMD_BENCH_HAS_ABSL
// 2e. Production Reference: absl::flat_hash_map (Google Abseil SwissTable)
// Header-only inline wrapper so linking works regardless of whether SIMD_BENCH_HAS_ABSL
// is defined on simd_bench_core or only on benchmark/test executables.
class AbslFlatHashMapTable {
public:
    explicit AbslFlatHashMapTable(size_t reserve_entries = 64) {
        map_.reserve(reserve_entries);
    }

    void insert(uint64_t key, uint64_t value) {
        map_.insert_or_assign(key, value);
    }

    bool find(uint64_t key, uint64_t& out_value) const {
        auto it = map_.find(key);
        if (it == map_.end()) {
            return false;
        }
        out_value = it->second;
        return true;
    }

    size_t find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals, uint8_t* out_found) const {
        size_t hits = 0;
        for (size_t i = 0; i < n; ++i) {
            auto it = map_.find(keys[i]);
            if (it != map_.end()) {
                out_vals[i] = it->second;
                out_found[i] = 1;
                ++hits;
            } else {
                out_vals[i] = 0;
                out_found[i] = 0;
            }
        }
        return hits;
    }

    size_t size() const { return map_.size(); }
    size_t capacity() const { return map_.bucket_count(); }

private:
    absl::flat_hash_map<uint64_t, uint64_t> map_;
};
#endif

// ============================================================================
// 3. Bloom Filter Insert & Probe Comparison
// ============================================================================

// 3a. Standard Scalar Bloom Filter (classic K=7 independent random bit positions across whole bitset)
//     Demonstrates K random cache-line touches per insert and short-circuiting branchy probes.
class StandardScalarBloomFilter {
public:
    static constexpr uint32_t kNumHashes = 7;

    explicit StandardScalarBloomFilter(size_t filter_bytes);

    void clear();
    void insert_scalar(uint64_t hash);
    void insert_batch_scalar(const uint64_t* hashes, size_t n);

    bool probe_scalar(uint64_t hash) const;
    size_t probe_batch_scalar(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;

    size_t memory_bytes() const { return words_.size() * sizeof(uint64_t); }
    size_t num_bits() const { return num_bits_; }

private:
    size_t num_bits_ = 512;
    uint64_t bit_mask_ = 511;
    AlignedVector<uint64_t> words_;
};

// 3b. Parquet / Arrow Split Block Bloom Filter (SBBF) + Velox / Doris Prefetch & Unrolled SIMD
//     Exact Apache Parquet specification:
//       - 256-bit blocks (8 x uint32_t), 1 cache-line touch per key
//       - Official 8 SALT constants
//       - Block index = (uint64_t(hash >> 32) * num_blocks) >> 32  (exact shift for power-of-2 blocks)
//       - Bit in word j = (uint32_t(hash) * kSalt[j]) >> 27
//     Supports three execution modes on the exact same bit-compatible block array:
//       1) Scalar SBBF baseline (SIMD_NO_AUTOVEC_FN)
//       2) Parquet / Arrow SBBF SIMD (AVX2 _mm256_mullo/srli/sllv/testc/or; NEON 2x128-bit)
//       3) Velox / Doris Blocked Bloom + Prefetch (16-ahead software prefetch + 4-way unrolled SIMD)
class ParquetSplitBlockBloomFilter {
public:
    static constexpr uint32_t kSalt[8] = {
        0x47b6137bu, 0x44974d91u, 0x8824ad5bu, 0xa2b7289du,
        0x705495c7u, 0x2df1424bu, 0x9efc4947u, 0x5c6bfb31u
    };

    explicit ParquetSplitBlockBloomFilter(size_t filter_bytes);

    void clear();

    // Batch Insert variants (all produce 100% bit-identical block state)
    void insert_batch_scalar(const uint64_t* hashes, size_t n);
    void insert_batch_simd(const uint64_t* hashes, size_t n);
    void insert_batch_prefetch_unrolled(const uint64_t* hashes, size_t n);

    // Batch Probe variants (all produce 100% bit-identical out_matches and hit counts)
    size_t probe_batch_scalar(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;
    size_t probe_batch_simd(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;
    size_t probe_batch_prefetch_unrolled(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;

    size_t memory_bytes() const { return blocks_.size() * sizeof(uint32_t); }
    size_t num_blocks() const { return num_blocks_; }
    const uint32_t* data() const { return blocks_.data(); }

private:
    size_t num_blocks_ = 2;
    uint32_t block_shift_ = 63;  // 64 - log2(num_blocks_), exact Parquet top-bit block selection
    AlignedVector<uint32_t> blocks_;
};

}  // namespace simd_bench::hashtable_bloom
