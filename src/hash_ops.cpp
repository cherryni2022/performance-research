#include "simd_bench/hash_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cmath>
#include <cstring>

namespace simd_bench::hash_ops {

constexpr uint32_t BlockedBloomFilter::kSalt[8];

// ============================================================================
// 1. Single Integer Hash: Murmur3 Finalizer vs Hardware CRC32C
// ============================================================================
SIMD_ALWAYS_INLINE uint64_t murmur_mix64(uint64_t x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

SIMD_ALWAYS_INLINE uint32_t murmur_mix32(uint32_t x) {
    x ^= x >> 16;
    x *= 0x85ebca6bu;
    x ^= x >> 13;
    x *= 0xc2b2ae35u;
    x ^= x >> 16;
    return x;
}

uint64_t int_hash64_scalar(uint64_t x) {
    return murmur_mix64(x);
}

uint64_t int_hash_crc32_hw(uint64_t x) {
#if SIMD_HAS_SSE42
    // ClickHouse / Doris CRC32C integer hash (3-cycle latency, 1-cycle throughput)
    uint64_t h1 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, x);
    uint64_t h2 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, x >> 32 | (x << 32));
    return (h1 & 0xFFFFFFFFULL) | (h2 << 32);
#elif SIMD_ARM64 && defined(__ARM_FEATURE_CRC32)
    uint32_t h1 = __crc32cd(0x9e3779b9u, x);
    uint32_t h2 = __crc32cd(0xbf58476du, (x >> 32) | (x << 32));
    return static_cast<uint64_t>(h1) | (static_cast<uint64_t>(h2) << 32);
#else
    return murmur_mix64(x);
#endif
}

// ============================================================================
// 2. Batch 64-bit Key Hashing
// ============================================================================
SIMD_NO_AUTOVEC_FN
void batch_hash_u64_murmur_scalar(const uint64_t* keys, uint64_t* hashes, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        hashes[i] = murmur_mix64(keys[i]);
    }
}

void batch_hash_u64_crc32_hw(const uint64_t* keys, uint64_t* hashes, size_t n) {
    size_t i = 0;
#if SIMD_HAS_SSE42
    // 4-way unrolled ILP hides 3-cycle latency of crc32q
    for (; i + 4 <= n; i += 4) {
        uint64_t k0 = keys[i], k1 = keys[i + 1], k2 = keys[i + 2], k3 = keys[i + 3];
        uint64_t a0 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, k0);
        uint64_t a1 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, k1);
        uint64_t a2 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, k2);
        uint64_t a3 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, k3);
        uint64_t b0 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, (k0 >> 32) | (k0 << 32));
        uint64_t b1 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, (k1 >> 32) | (k1 << 32));
        uint64_t b2 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, (k2 >> 32) | (k2 << 32));
        uint64_t b3 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, (k3 >> 32) | (k3 << 32));
        hashes[i] = (a0 & 0xFFFFFFFFULL) | (b0 << 32);
        hashes[i + 1] = (a1 & 0xFFFFFFFFULL) | (b1 << 32);
        hashes[i + 2] = (a2 & 0xFFFFFFFFULL) | (b2 << 32);
        hashes[i + 3] = (a3 & 0xFFFFFFFFULL) | (b3 << 32);
    }
#endif
    for (; i < n; ++i) {
        hashes[i] = int_hash_crc32_hw(keys[i]);
    }
}

void batch_hash_u64_simd(const uint64_t* keys, uint64_t* hashes, size_t n) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Vectorized 4-way 64-bit hash using AVX2 _mm256_mul_epu32 (32x32->64) + cross-lane mixing
    const __m256i c1 = _mm256_set1_epi64x(0x9e3779b1u);
    const __m256i c2 = _mm256_set1_epi64x(0x85ebca77u);
    const __m256i c3 = _mm256_set1_epi64x(0xc2b2ae3du);
    for (; i + 4 <= n; i += 4) {
        __m256i k = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(keys + i));
        __m256i hi = _mm256_srli_epi64(k, 32);
        __m256i h = _mm256_xor_si256(_mm256_mul_epu32(k, c1), _mm256_mul_epu32(hi, c2));
        h = _mm256_xor_si256(h, _mm256_srli_epi64(h, 29));
        __m256i h_hi = _mm256_srli_epi64(h, 32);
        h = _mm256_xor_si256(_mm256_mul_epu32(h, c3), _mm256_slli_epi64(_mm256_mul_epu32(h_hi, c1), 32));
        h = _mm256_xor_si256(h, _mm256_srli_epi64(h, 32));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(hashes + i), h);
    }
#elif SIMD_HAS_NEON
    const uint32x2_t c1 = vdup_n_u32(0x9e3779b1u);
    const uint32x2_t c2 = vdup_n_u32(0x85ebca77u);
    const uint32x2_t c3 = vdup_n_u32(0xc2b2ae3du);
    for (; i + 2 <= n; i += 2) {
        uint64x2_t k = vld1q_u64(keys + i);
        uint32x2_t lo = vmovn_u64(k);
        uint32x2_t hi = vshrn_n_u64(k, 32);
        uint64x2_t h = veorq_u64(vmull_u32(lo, c1), vmull_u32(hi, c2));
        h = veorq_u64(h, vshrq_n_u64(h, 29));
        uint32x2_t hlo = vmovn_u64(h);
        uint32x2_t hhi = vshrn_n_u64(h, 32);
        h = veorq_u64(vmull_u32(hlo, c3), vshlq_n_u64(vmull_u32(hhi, c1), 32));
        h = veorq_u64(h, vshrq_n_u64(h, 32));
        vst1q_u64(hashes + i, h);
    }
#endif
    for (; i < n; ++i) {
        uint64_t k = keys[i];
        uint64_t lo = static_cast<uint32_t>(k);
        uint64_t hi = k >> 32;
        uint64_t h = (lo * 0x9e3779b1ULL) ^ (hi * 0x85ebca77ULL);
        h ^= h >> 29;
        uint64_t hlo = static_cast<uint32_t>(h);
        uint64_t hhi = h >> 32;
        h = (hlo * 0xc2b2ae3dULL) ^ ((hhi * 0x9e3779b1ULL) << 32);
        h ^= h >> 32;
        hashes[i] = h;
    }
}

// ============================================================================
// 3. Batch 32-bit Key Hashing (Bit-identical Murmur3 32-bit Avalanche: Arrow Hashing32 style)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void batch_hash_u32_scalar(const uint32_t* keys, uint32_t* hashes, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        hashes[i] = murmur_mix32(keys[i]);
    }
}

void batch_hash_u32_simd(const uint32_t* keys, uint32_t* hashes, size_t n) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i m1 = _mm256_set1_epi32(static_cast<int32_t>(0x85ebca6bu));
    const __m256i m2 = _mm256_set1_epi32(static_cast<int32_t>(0xc2b2ae35u));
    for (; i + 16 <= n; i += 16) {
        __m256i x0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(keys + i));
        __m256i x1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(keys + i + 8));
        x0 = _mm256_xor_si256(x0, _mm256_srli_epi32(x0, 16));
        x1 = _mm256_xor_si256(x1, _mm256_srli_epi32(x1, 16));
        x0 = _mm256_mullo_epi32(x0, m1);
        x1 = _mm256_mullo_epi32(x1, m1);
        x0 = _mm256_xor_si256(x0, _mm256_srli_epi32(x0, 13));
        x1 = _mm256_xor_si256(x1, _mm256_srli_epi32(x1, 13));
        x0 = _mm256_mullo_epi32(x0, m2);
        x1 = _mm256_mullo_epi32(x1, m2);
        x0 = _mm256_xor_si256(x0, _mm256_srli_epi32(x0, 16));
        x1 = _mm256_xor_si256(x1, _mm256_srli_epi32(x1, 16));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(hashes + i), x0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(hashes + i + 8), x1);
    }
    for (; i + 8 <= n; i += 8) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(keys + i));
        x = _mm256_xor_si256(x, _mm256_srli_epi32(x, 16));
        x = _mm256_mullo_epi32(x, m1);
        x = _mm256_xor_si256(x, _mm256_srli_epi32(x, 13));
        x = _mm256_mullo_epi32(x, m2);
        x = _mm256_xor_si256(x, _mm256_srli_epi32(x, 16));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(hashes + i), x);
    }
#elif SIMD_HAS_NEON
    const uint32x4_t m1 = vdupq_n_u32(0x85ebca6bu);
    const uint32x4_t m2 = vdupq_n_u32(0xc2b2ae35u);
    for (; i + 8 <= n; i += 8) {
        uint32x4_t x0 = vld1q_u32(keys + i);
        uint32x4_t x1 = vld1q_u32(keys + i + 4);
        x0 = veorq_u32(x0, vshrq_n_u32(x0, 16));
        x1 = veorq_u32(x1, vshrq_n_u32(x1, 16));
        x0 = vmulq_u32(x0, m1);
        x1 = vmulq_u32(x1, m1);
        x0 = veorq_u32(x0, vshrq_n_u32(x0, 13));
        x1 = veorq_u32(x1, vshrq_n_u32(x1, 13));
        x0 = vmulq_u32(x0, m2);
        x1 = vmulq_u32(x1, m2);
        x0 = veorq_u32(x0, vshrq_n_u32(x0, 16));
        x1 = veorq_u32(x1, vshrq_n_u32(x1, 16));
        vst1q_u32(hashes + i, x0);
        vst1q_u32(hashes + i + 4, x1);
    }
#endif
    for (; i < n; ++i) {
        hashes[i] = murmur_mix32(keys[i]);
    }
}

// ============================================================================
// 4. Bulk Byte Buffer Hashing (Scalar vs HW CRC32C 3-way vs XXH3-style SIMD Stripe)
// ============================================================================
SIMD_NO_AUTOVEC_FN
uint64_t hash_bytes_scalar(const uint8_t* data, size_t len) {
    uint64_t h = 0xcbf29ce484222325ULL ^ len;
    size_t i = 0;
    for (; i + 8 <= len; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t word;
        std::memcpy(&word, data + i, 8);
        h ^= word * 0x9e3779b185ebca87ULL;
        h = (h << 27) | (h >> 37);
        h = h * 0x100000001b3ULL + 0x52dce729ULL;
    }
    for (; i < len; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        h ^= data[i];
        h *= 0x100000001b3ULL;
    }
    return murmur_mix64(h);
}

uint64_t hash_bytes_crc32_hw(const uint8_t* data, size_t len) {
#if SIMD_HAS_SSE42
    uint64_t c0 = 0x9e3779b97f4a7c15ULL ^ len;
    uint64_t c1 = 0xbf58476d1ce4e5b9ULL;
    uint64_t c2 = 0x94d049bb133111ebULL;
    size_t i = 0;
    // 3-way parallel CRC32C pipelines fully saturate Intel's 1-per-cycle CRC32 unit (3-cycle latency)
    for (; i + 24 <= len; i += 24) {
        uint64_t w0, w1, w2;
        std::memcpy(&w0, data + i, 8);
        std::memcpy(&w1, data + i + 8, 8);
        std::memcpy(&w2, data + i + 16, 8);
        c0 = _mm_crc32_u64(c0, w0);
        c1 = _mm_crc32_u64(c1, w1);
        c2 = _mm_crc32_u64(c2, w2);
    }
    for (; i + 8 <= len; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        c0 = _mm_crc32_u64(c0, w);
    }
    for (; i < len; ++i) {
        c0 = _mm_crc32_u8(static_cast<uint32_t>(c0), data[i]);
    }
    return murmur_mix64(c0 ^ (c1 << 17) ^ (c2 << 33));
#elif SIMD_ARM64 && defined(__ARM_FEATURE_CRC32)
    uint32_t c0 = static_cast<uint32_t>(0x9e3779b9u ^ len);
    uint32_t c1 = 0xbf58476du;
    uint32_t c2 = 0x94d049bbu;
    size_t i = 0;
    for (; i + 24 <= len; i += 24) {
        uint64_t w0, w1, w2;
        std::memcpy(&w0, data + i, 8);
        std::memcpy(&w1, data + i + 8, 8);
        std::memcpy(&w2, data + i + 16, 8);
        c0 = __crc32cd(c0, w0);
        c1 = __crc32cd(c1, w1);
        c2 = __crc32cd(c2, w2);
    }
    for (; i + 8 <= len; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        c0 = __crc32cd(c0, w);
    }
    for (; i < len; ++i) {
        c0 = __crc32cb(c0, data[i]);
    }
    return murmur_mix64(static_cast<uint64_t>(c0) ^ (static_cast<uint64_t>(c1) << 17) ^ (static_cast<uint64_t>(c2) << 33));
#else
    return hash_bytes_scalar(data, len);
#endif
}

uint64_t hash_bytes_simd_stripe(const uint8_t* data, size_t len) {
#if SIMD_HAS_AVX2
    // XXH3-style 64-byte stripe with 2 x 256-bit (8 x 64-bit) parallel accumulators
    const __m256i secret0 = _mm256_setr_epi64x(
        0x9e3779b185ebca87LL, 0xc2b2ae3d27d4eb4fLL, 0x165667b19e3779f9LL, 0x85ebca77c2b2ae63LL);
    const __m256i secret1 = _mm256_setr_epi64x(
        0x27d4eb2f165667c5LL, 0x94d049bb133111ebLL, 0xbf58476d1ce4e5b9LL, 0x517cc1b727220a95LL);
    __m256i acc0 = secret0;
    __m256i acc1 = secret1;
    size_t i = 0;
    for (; i + 64 <= len; i += 64) {
        __m256i d0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i d1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 32));
        __m256i k0 = _mm256_xor_si256(d0, secret0);
        __m256i k1 = _mm256_xor_si256(d1, secret1);
        __m256i p0 = _mm256_mul_epu32(k0, _mm256_shuffle_epi32(k0, _MM_SHUFFLE(1, 0, 3, 2)));
        __m256i p1 = _mm256_mul_epu32(k1, _mm256_shuffle_epi32(k1, _MM_SHUFFLE(1, 0, 3, 2)));
        // Swap 32-bit halves of data and add into accumulator (XXH3_accumulate_512_avx2 pattern)
        acc0 = _mm256_add_epi64(acc0, _mm256_shuffle_epi32(d0, _MM_SHUFFLE(1, 0, 3, 2)));
        acc1 = _mm256_add_epi64(acc1, _mm256_shuffle_epi32(d1, _MM_SHUFFLE(1, 0, 3, 2)));
        acc0 = _mm256_add_epi64(acc0, p0);
        acc1 = _mm256_add_epi64(acc1, p1);
    }
    alignas(32) uint64_t lanes[8];
    _mm256_store_si256(reinterpret_cast<__m256i*>(lanes), acc0);
    _mm256_store_si256(reinterpret_cast<__m256i*>(lanes + 4), acc1);
    uint64_t h = len * 0x9e3779b185ebca87ULL;
    for (int k = 0; k < 8; ++k) {
        h ^= murmur_mix64(lanes[k]);
    }
    for (; i + 8 <= len; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        h ^= murmur_mix64(w);
    }
    for (; i < len; ++i) {
        h = (h * 31ULL) ^ data[i];
    }
    return murmur_mix64(h);
#elif SIMD_HAS_NEON
    static constexpr uint64_t kSecret0[2] = {0x9e3779b185ebca87ULL, 0xc2b2ae3d27d4eb4fULL};
    static constexpr uint64_t kSecret1[2] = {0x165667b19e3779f9ULL, 0x85ebca77c2b2ae63ULL};
    const uint64x2_t secret0 = vld1q_u64(kSecret0);
    const uint64x2_t secret1 = vld1q_u64(kSecret1);
    uint64x2_t acc0 = secret0;
    uint64x2_t acc1 = secret1;
    size_t i = 0;
    for (; i + 32 <= len; i += 32) {
        uint64x2_t d0 = vld1q_u64(reinterpret_cast<const uint64_t*>(data + i));
        uint64x2_t d1 = vld1q_u64(reinterpret_cast<const uint64_t*>(data + i + 16));
        uint64x2_t k0 = veorq_u64(d0, secret0);
        uint64x2_t k1 = veorq_u64(d1, secret1);
        uint64x2_t p0 = vmull_u32(vmovn_u64(k0), vshrn_n_u64(k0, 32));
        uint64x2_t p1 = vmull_u32(vmovn_u64(k1), vshrn_n_u64(k1, 32));
        acc0 = vaddq_u64(vaddq_u64(acc0, d0), p0);
        acc1 = vaddq_u64(vaddq_u64(acc1, d1), p1);
    }
    uint64_t h = len * 0x9e3779b185ebca87ULL;
    h ^= murmur_mix64(vgetq_lane_u64(acc0, 0)) ^ murmur_mix64(vgetq_lane_u64(acc0, 1));
    h ^= murmur_mix64(vgetq_lane_u64(acc1, 0)) ^ murmur_mix64(vgetq_lane_u64(acc1, 1));
    for (; i < len; ++i) h = (h * 31ULL) ^ data[i];
    return murmur_mix64(h);
#else
    return hash_bytes_scalar(data, len);
#endif
}

// ============================================================================
// 5. Blocked Bloom Filter (256-bit SIMD block, Impala / Arrow Acero / Doris style)
// ============================================================================
BlockedBloomFilter::BlockedBloomFilter(size_t expected_elements, double bits_per_key) {
    double total_bits = std::max(256.0, static_cast<double>(expected_elements) * bits_per_key);
    size_t blocks_needed = static_cast<size_t>(std::ceil(total_bits / 256.0));
    num_blocks_ = 1;
    while (num_blocks_ < blocks_needed) {
        num_blocks_ <<= 1;
    }
    block_mask_ = static_cast<uint32_t>(num_blocks_ - 1);
    blocks_.assign(num_blocks_ * 8, 0u);
}

void BlockedBloomFilter::insert(uint64_t hash) {
    uint32_t block_idx = static_cast<uint32_t>(hash >> 32) & block_mask_;
    uint32_t h = static_cast<uint32_t>(hash);
    uint32_t* block = blocks_.data() + static_cast<size_t>(block_idx) * 8;
#if SIMD_HAS_AVX2
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i vh = _mm256_set1_epi32(static_cast<int32_t>(h));
    __m256i shifts = _mm256_srli_epi32(_mm256_mullo_epi32(vh, salt), 27);
    __m256i mask = _mm256_sllv_epi32(_mm256_set1_epi32(1), shifts);
    __m256i cur = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(block));
    _mm256_storeu_si256(reinterpret_cast<__m256i*>(block), _mm256_or_si256(cur, mask));
#else
    for (int j = 0; j < 8; ++j) {
        uint32_t bit = (h * kSalt[j]) >> 27;
        block[j] |= (1u << bit);
    }
#endif
}

void BlockedBloomFilter::insert_batch(const uint64_t* hashes, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        if (i + 8 < n) {
            uint32_t pf_idx = static_cast<uint32_t>(hashes[i + 8] >> 32) & block_mask_;
            SIMD_PREFETCH_W(blocks_.data() + static_cast<size_t>(pf_idx) * 8);
        }
        insert(hashes[i]);
    }
}

SIMD_NO_AUTOVEC_FN
bool BlockedBloomFilter::find_scalar(uint64_t hash) const {
    uint32_t block_idx = static_cast<uint32_t>(hash >> 32) & block_mask_;
    uint32_t h = static_cast<uint32_t>(hash);
    const uint32_t* block = blocks_.data() + static_cast<size_t>(block_idx) * 8;
    for (int j = 0; j < 8; ++j) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t bit = (h * kSalt[j]) >> 27;
        if ((block[j] & (1u << bit)) == 0) {
            return false;
        }
    }
    return true;
}

SIMD_NO_AUTOVEC_FN
size_t BlockedBloomFilter::find_batch_scalar(const uint64_t* hashes, size_t n, uint8_t* out_matches) const {
    size_t hits = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        bool ok = find_scalar(hashes[i]);
        out_matches[i] = ok ? 1 : 0;
        hits += ok ? 1 : 0;
    }
    return hits;
}

size_t BlockedBloomFilter::find_batch_simd(const uint64_t* hashes, size_t n, uint8_t* out_matches) const {
    size_t hits = 0;
#if SIMD_HAS_AVX2
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i ones = _mm256_set1_epi32(1);
    const uint32_t* base = blocks_.data();
    const uint32_t bmask = block_mask_;

    for (size_t i = 0; i < n; ++i) {
        // Software prefetch 12 keys ahead to hide L3/DRAM latency on large Bloom filters
        if (i + 12 < n) {
            uint32_t pf_idx = static_cast<uint32_t>(hashes[i + 12] >> 32) & bmask;
            SIMD_PREFETCH_R(base + static_cast<size_t>(pf_idx) * 8);
        }
        uint64_t hash = hashes[i];
        uint32_t block_idx = static_cast<uint32_t>(hash >> 32) & bmask;
        __m256i vh = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(hash)));
        __m256i shifts = _mm256_srli_epi32(_mm256_mullo_epi32(vh, salt), 27);
        __m256i mask = _mm256_sllv_epi32(ones, shifts);
        __m256i blk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(base + static_cast<size_t>(block_idx) * 8));
        // _mm256_testc_si256(blk, mask) returns 1 iff (blk & mask) == mask for all 256 bits!
        uint8_t hit = static_cast<uint8_t>(_mm256_testc_si256(blk, mask));
        out_matches[i] = hit;
        hits += hit;
    }
#elif SIMD_HAS_NEON
    const uint32x4_t salt0 = vld1q_u32(kSalt);
    const uint32x4_t salt1 = vld1q_u32(kSalt + 4);
    const uint32x4_t ones = vdupq_n_u32(1);
    const uint32_t* base = blocks_.data();
    const uint32_t bmask = block_mask_;

    for (size_t i = 0; i < n; ++i) {
        if (i + 12 < n) {
            uint32_t pf_idx = static_cast<uint32_t>(hashes[i + 12] >> 32) & bmask;
            SIMD_PREFETCH_R(base + static_cast<size_t>(pf_idx) * 8);
        }
        uint64_t hash = hashes[i];
        uint32_t block_idx = static_cast<uint32_t>(hash >> 32) & bmask;
        uint32x4_t vh = vdupq_n_u32(static_cast<uint32_t>(hash));
        int32x4_t s0 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt0), 27));
        int32x4_t s1 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt1), 27));
        uint32x4_t m0 = vshlq_u32(ones, s0);
        uint32x4_t m1 = vshlq_u32(ones, s1);
        const uint32_t* blk = base + static_cast<size_t>(block_idx) * 8;
        uint32x4_t b0 = vld1q_u32(blk);
        uint32x4_t b1 = vld1q_u32(blk + 4);
        uint32x4_t miss = vorrq_u32(vbicq_u32(m0, b0), vbicq_u32(m1, b1));
        uint8_t hit = (vmaxvq_u32(miss) == 0) ? 1 : 0;
        out_matches[i] = hit;
        hits += hit;
    }
#else
    return find_batch_scalar(hashes, n, out_matches);
#endif
    return hits;
}

}  // namespace simd_bench::hash_ops
