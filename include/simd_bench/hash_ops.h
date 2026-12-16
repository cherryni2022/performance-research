#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace simd_bench::hash_ops {

// 1. Single integer hashing: MurmurHash3 finalizer (ClickHouse intHash64) vs Hardware CRC32C
uint64_t int_hash64_scalar(uint64_t x);
uint64_t int_hash_crc32_hw(uint64_t x);

// 2. Batch 64-bit key hashing (Columnar batch hash: scalar Murmur vs HW CRC32C vs SIMD 4/8-way vectorized hash)
void batch_hash_u64_murmur_scalar(const uint64_t* keys, uint64_t* hashes, size_t n);
void batch_hash_u64_crc32_hw(const uint64_t* keys, uint64_t* hashes, size_t n);
void batch_hash_u64_simd(const uint64_t* keys, uint64_t* hashes, size_t n);

// 3. Batch 32-bit key hashing (Arrow Hashing32-style AVX2 8-way / NEON 4-way vectorized avalanche)
void batch_hash_u32_scalar(const uint32_t* keys, uint32_t* hashes, size_t n);
void batch_hash_u32_simd(const uint32_t* keys, uint32_t* hashes, size_t n);

// 4. Bulk byte buffer hashing (scalar FNV/Murmur vs HW CRC32C 3-way ILP vs SIMD 32-byte stripe hash like XXH3)
uint64_t hash_bytes_scalar(const uint8_t* data, size_t len);
uint64_t hash_bytes_crc32_hw(const uint8_t* data, size_t len);
uint64_t hash_bytes_simd_stripe(const uint8_t* data, size_t len);

// 5. Cache-line Blocked Bloom Filter (Arrow Acero / Impala / Doris style)
// Each block is 256 bits (8 x uint32_t) fitting inside half a cache line, probed in parallel via SIMD!
class BlockedBloomFilter {
public:
    explicit BlockedBloomFilter(size_t expected_elements, double bits_per_key = 10.0);

    void insert(uint64_t hash);
    void insert_batch(const uint64_t* hashes, size_t n);

    bool find_scalar(uint64_t hash) const;
    size_t find_batch_scalar(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;
    size_t find_batch_simd(const uint64_t* hashes, size_t n, uint8_t* out_matches) const;

    size_t num_blocks() const { return num_blocks_; }
    size_t memory_bytes() const { return blocks_.size() * sizeof(uint32_t); }

private:
    static constexpr uint32_t kSalt[8] = {
        0x47b6137bu, 0x44974d91u, 0x8824ad5bu, 0xa2b7289du,
        0x705495c7u, 0x2df1424bu, 0x9efc4947u, 0x5c6bfb31u
    };

    size_t num_blocks_ = 1;
    uint32_t block_mask_ = 0;
    std::vector<uint32_t> blocks_;  // 8 x uint32_t per block, 32-byte aligned logically
};

}  // namespace simd_bench::hash_ops
