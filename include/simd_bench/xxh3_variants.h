#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>

namespace simd_bench {
namespace xxh3_bench {

struct Hash128 {
    uint64_t low64;
    uint64_t high64;
    bool operator==(const Hash128& o) const noexcept {
        return low64 == o.low64 && high64 == o.high64;
    }
};

// Classic xxHash scalar baselines (compiled with XXH_SCALAR)
uint32_t xxh32(const void* data, size_t len, uint32_t seed = 0);
uint64_t xxh64(const void* data, size_t len, uint64_t seed = 0);

// XXH3 compiled explicitly with XXH_VECTOR=XXH_SCALAR
uint64_t xxh3_64_scalar(const void* data, size_t len);
Hash128 xxh3_128_scalar(const void* data, size_t len);
void batch_fixed_xxh3_64_scalar(const uint8_t* keys, size_t key_len, size_t num_keys, uint64_t* out);
void batch_varlen_xxh3_64_scalar(const uint32_t* offsets, const uint8_t* data, size_t num_keys, uint64_t* out);

#ifdef SIMD_BENCH_HAS_XXH3_SSE2
// XXH3 compiled explicitly with XXH_VECTOR=XXH_SSE2 (-msse2)
uint64_t xxh3_64_sse2(const void* data, size_t len);
Hash128 xxh3_128_sse2(const void* data, size_t len);
void batch_fixed_xxh3_64_sse2(const uint8_t* keys, size_t key_len, size_t num_keys, uint64_t* out);
void batch_varlen_xxh3_64_sse2(const uint32_t* offsets, const uint8_t* data, size_t num_keys, uint64_t* out);
#endif

#ifdef SIMD_BENCH_HAS_XXH3_AVX2
// XXH3 compiled explicitly with XXH_VECTOR=XXH_AVX2 (-mavx2)
uint64_t xxh3_64_avx2(const void* data, size_t len);
Hash128 xxh3_128_avx2(const void* data, size_t len);
void batch_fixed_xxh3_64_avx2(const uint8_t* keys, size_t key_len, size_t num_keys, uint64_t* out);
void batch_varlen_xxh3_64_avx2(const uint32_t* offsets, const uint8_t* data, size_t num_keys, uint64_t* out);
#endif

#ifdef SIMD_BENCH_HAS_XXH3_NEON
// XXH3 compiled explicitly with XXH_VECTOR=XXH_NEON (ARM64)
uint64_t xxh3_64_neon(const void* data, size_t len);
Hash128 xxh3_128_neon(const void* data, size_t len);
void batch_fixed_xxh3_64_neon(const uint8_t* keys, size_t key_len, size_t num_keys, uint64_t* out);
void batch_varlen_xxh3_64_neon(const uint32_t* offsets, const uint8_t* data, size_t num_keys, uint64_t* out);
#endif

}  // namespace xxh3_bench
}  // namespace simd_bench
