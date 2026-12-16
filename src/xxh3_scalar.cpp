#define XXH_INLINE_ALL
#define XXH_VECTOR 0  // XXH_SCALAR
#include <xxhash.h>

#include "simd_bench/xxh3_variants.h"

static_assert(XXH_VECTOR == XXH_SCALAR, "xxh3_scalar.cpp must compile with XXH_SCALAR");

namespace simd_bench {
namespace xxh3_bench {

uint32_t xxh32(const void* data, size_t len, uint32_t seed) {
    return XXH32(data, len, seed);
}

uint64_t xxh64(const void* data, size_t len, uint64_t seed) {
    return XXH64(data, len, seed);
}

uint64_t xxh3_64_scalar(const void* data, size_t len) {
    return XXH3_64bits(data, len);
}

Hash128 xxh3_128_scalar(const void* data, size_t len) {
    XXH128_hash_t h = XXH3_128bits(data, len);
    return {h.low64, h.high64};
}

template <size_t K>
static inline void batch_fixed_const(const uint8_t* keys, size_t num_keys, uint64_t* out) {
    for (size_t i = 0; i < num_keys; ++i) {
        out[i] = XXH3_64bits(keys + i * K, K);
    }
}

void batch_fixed_xxh3_64_scalar(const uint8_t* keys, size_t key_len, size_t num_keys, uint64_t* out) {
    switch (key_len) {
        case 8:  batch_fixed_const<8>(keys, num_keys, out); return;
        case 16: batch_fixed_const<16>(keys, num_keys, out); return;
        case 24: batch_fixed_const<24>(keys, num_keys, out); return;
        case 32: batch_fixed_const<32>(keys, num_keys, out); return;
        case 64: batch_fixed_const<64>(keys, num_keys, out); return;
        default:
            for (size_t i = 0; i < num_keys; ++i) {
                out[i] = XXH3_64bits(keys + i * key_len, key_len);
            }
            return;
    }
}

void batch_varlen_xxh3_64_scalar(const uint32_t* offsets, const uint8_t* data, size_t num_keys, uint64_t* out) {
    for (size_t i = 0; i < num_keys; ++i) {
        uint32_t start = offsets[i];
        uint32_t len = offsets[i + 1] - start;
        out[i] = XXH3_64bits(data + start, len);
    }
}

}  // namespace xxh3_bench
}  // namespace simd_bench
