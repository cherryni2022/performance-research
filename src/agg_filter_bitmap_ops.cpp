#include "simd_bench/agg_filter_bitmap_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cstring>
#include <limits>

namespace simd_bench::agg_filter_bitmap {

namespace {

// ============================================================================
// Compile-time Aligned Lookup Tables (resident in L1d / .rodata)
// ============================================================================

// 4-bit nibble -> 4 x 64-bit all-ones/zeros mask (512 bytes, AVX2 Doris mixed-word path)
struct alignas(32) MaskLut4To64 {
    int64_t mask[16][4]{};

    constexpr MaskLut4To64() {
        for (unsigned m = 0; m < 16; ++m) {
            for (unsigned lane = 0; lane < 4; ++lane) {
                mask[m][lane] = ((m >> lane) & 1u) ? -1LL : 0LL;
            }
        }
    }
};

// 2-bit pair -> 2 x 64-bit all-ones/zeros mask (64 bytes, SSE4.2 / NEON Doris mixed-word path)
struct alignas(16) MaskLut2To64 {
    int64_t mask[4][2]{};

    constexpr MaskLut2To64() {
        for (unsigned m = 0; m < 4; ++m) {
            for (unsigned lane = 0; lane < 2; ++lane) {
                mask[m][lane] = ((m >> lane) & 1u) ? -1LL : 0LL;
            }
        }
    }
};

// 256-entry 8-lane compaction LUT (Doris-style filter / selection vector / bit->index)
struct alignas(32) CompactLut8 {
    int32_t perm32[256][8]{};  // 8 KB: lane indices for AVX2 _mm256_permutevar8x32_epi32
    uint8_t perm8[256][8]{};   // 2 KB: compact byte lane offsets for vpmovzxbd / NEON
    uint8_t count[256]{};      // 256 B: popcount of mask

    constexpr CompactLut8() {
        for (unsigned m = 0; m < 256; ++m) {
            uint8_t c = 0;
            for (unsigned b = 0; b < 8; ++b) {
                if ((m >> b) & 1u) {
                    perm32[m][c] = static_cast<int32_t>(b);
                    perm8[m][c] = static_cast<uint8_t>(b);
                    ++c;
                }
            }
            count[m] = c;
        }
    }
};

[[maybe_unused]] inline constexpr MaskLut4To64 kMask4To64;
[[maybe_unused]] inline constexpr MaskLut2To64 kMask2To64;
[[maybe_unused]] inline constexpr CompactLut8 kCompactLut8;

inline constexpr uint8_t kPopcnt4[16] = {
    0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4
};

// ============================================================================
// Portable SIMD Helper Primitives
// ============================================================================

#if SIMD_HAS_AVX2
SIMD_ALWAYS_INLINE __m256i avx2_min_epi64(__m256i a, __m256i b) {
    return _mm256_blendv_epi8(a, b, _mm256_cmpgt_epi64(a, b));
}

SIMD_ALWAYS_INLINE __m256i avx2_max_epi64(__m256i a, __m256i b) {
    return _mm256_blendv_epi8(a, b, _mm256_cmpgt_epi64(b, a));
}

SIMD_ALWAYS_INLINE double avx2_hsum_pd(__m256d v) {
    __m128d lo = _mm256_castpd256_pd128(v);
    __m128d hi = _mm256_extractf128_pd(v, 1);
    __m128d sum2 = _mm_add_pd(lo, hi);
    __m128d shuf = _mm_unpackhi_pd(sum2, sum2);
    return _mm_cvtsd_f64(_mm_add_sd(sum2, shuf));
}
#endif

#if SIMD_HAS_SSE42
SIMD_ALWAYS_INLINE __m128i sse42_min_epi64(__m128i a, __m128i b) {
    return _mm_blendv_epi8(a, b, _mm_cmpgt_epi64(a, b));
}

SIMD_ALWAYS_INLINE __m128i sse42_max_epi64(__m128i a, __m128i b) {
    return _mm_blendv_epi8(a, b, _mm_cmpgt_epi64(b, a));
}
#endif

#if SIMD_HAS_NEON
SIMD_ALWAYS_INLINE int64x2_t neon_min_s64(int64x2_t a, int64x2_t b) {
    return vbslq_s64(vcgtq_s64(a, b), b, a);
}

SIMD_ALWAYS_INLINE int64x2_t neon_max_s64(int64x2_t a, int64x2_t b) {
    return vbslq_s64(vcgtq_s64(b, a), b, a);
}

// Convert 16 bytes (0 vs non-zero) to a 16-bit LSB mask
SIMD_ALWAYS_INLINE uint16_t neon_bytes16_to_bits16(const uint8_t* p) {
    static const uint8_t kBitPos[16] = {
        1, 2, 4, 8, 16, 32, 64, 128,
        1, 2, 4, 8, 16, 32, 64, 128
    };
    uint8x16_t bit_mask = vld1q_u8(kBitPos);
    uint8x16_t nz = vmvnq_u8(vceqzq_u8(vld1q_u8(p)));
    uint8x16_t m = vandq_u8(nz, bit_mask);
    uint8x8_t p1 = vpadd_u8(vget_low_u8(m), vget_high_u8(m));
    uint8x8_t p2 = vpadd_u8(p1, p1);
    uint8x8_t p3 = vpadd_u8(p2, p2);
    return vget_lane_u16(vreinterpret_u16_u8(p3), 0);
}
#endif

// ClickHouse-style bytes64MaskToBits64Mask: 64 bytes (0 vs non-zero) -> uint64_t bitmask
SIMD_ALWAYS_INLINE uint64_t bytes64_mask_to_bits64_mask(const uint8_t* bytes) {
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    __m256i eq_lo = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes)), zero);
    __m256i eq_hi = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes + 32)), zero);
    uint32_t m_lo = ~static_cast<uint32_t>(_mm256_movemask_epi8(eq_lo));
    uint32_t m_hi = ~static_cast<uint32_t>(_mm256_movemask_epi8(eq_hi));
    return static_cast<uint64_t>(m_lo) | (static_cast<uint64_t>(m_hi) << 32);
#elif SIMD_HAS_SSE42
    const __m128i zero = _mm_setzero_si128();
    uint64_t m0 = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(bytes)), zero)));
    uint64_t m1 = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(bytes + 16)), zero)));
    uint64_t m2 = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(bytes + 32)), zero)));
    uint64_t m3 = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(bytes + 48)), zero)));
    return m0 | (m1 << 16) | (m2 << 32) | (m3 << 48);
#elif SIMD_HAS_NEON
    uint64_t m0 = neon_bytes16_to_bits16(bytes);
    uint64_t m1 = neon_bytes16_to_bits16(bytes + 16);
    uint64_t m2 = neon_bytes16_to_bits16(bytes + 32);
    uint64_t m3 = neon_bytes16_to_bits16(bytes + 48);
    return m0 | (m1 << 16) | (m2 << 32) | (m3 << 48);
#else
    uint64_t m = 0;
    for (int k = 0; k < 64; ++k) {
        if (bytes[k]) m |= (1ULL << k);
    }
    return m;
#endif
}

}  // namespace

// ============================================================================
// Category 1: Simple Aggregation with NULLs
// ============================================================================

// --- 1.1 SUM Int64 ---
SIMD_NO_AUTOVEC_FN
AggResultI64 sum_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n) {
    uint64_t total = 0;
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            total += static_cast<uint64_t>(data[i]);
            ++cnt;
        }
    }
    return {static_cast<int64_t>(total), cnt};
}

AggResultI64 sum_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n) {
    uint64_t total = 0;
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256i sum0 = _mm256_setzero_si256();
    __m256i sum1 = _mm256_setzero_si256();
    __m256i sum2 = _mm256_setzero_si256();
    __m256i sum3 = _mm256_setzero_si256();
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i v16 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v16, zero128);  // 0xFF if null, 0x00 if valid
        uint32_t null_bits = static_cast<uint32_t>(_mm_movemask_epi8(is_null));
        cnt += static_cast<size_t>(16 - popcount32(null_bits));

        __m256i nm0 = _mm256_cvtepi8_epi64(is_null);
        __m256i nm1 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4));
        __m256i nm2 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8));
        __m256i nm3 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12));

        __m256i d0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i d1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 4));
        __m256i d2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8));
        __m256i d3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 12));

        sum0 = _mm256_add_epi64(sum0, _mm256_andnot_si256(nm0, d0));
        sum1 = _mm256_add_epi64(sum1, _mm256_andnot_si256(nm1, d1));
        sum2 = _mm256_add_epi64(sum2, _mm256_andnot_si256(nm2, d2));
        sum3 = _mm256_add_epi64(sum3, _mm256_andnot_si256(nm3, d3));
    }
    __m256i sum = _mm256_add_epi64(_mm256_add_epi64(sum0, sum1), _mm256_add_epi64(sum2, sum3));
    alignas(32) uint64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), sum);
    total = tmp[0] + tmp[1] + tmp[2] + tmp[3];
#elif SIMD_HAS_SSE42
    __m128i sum0 = _mm_setzero_si128();
    __m128i sum1 = _mm_setzero_si128();
    __m128i sum2 = _mm_setzero_si128();
    __m128i sum3 = _mm_setzero_si128();
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 8 <= n; i += 8) {
        __m128i v8 = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v8, zero128);
        uint32_t null_bits = static_cast<uint32_t>(_mm_movemask_epi8(is_null)) & 0xFFu;
        cnt += static_cast<size_t>(8 - popcount32(null_bits));

        __m128i nm0 = _mm_cvtepi8_epi64(is_null);
        __m128i nm1 = _mm_cvtepi8_epi64(_mm_srli_si128(is_null, 2));
        __m128i nm2 = _mm_cvtepi8_epi64(_mm_srli_si128(is_null, 4));
        __m128i nm3 = _mm_cvtepi8_epi64(_mm_srli_si128(is_null, 6));

        sum0 = _mm_add_epi64(sum0, _mm_andnot_si128(nm0, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i))));
        sum1 = _mm_add_epi64(sum1, _mm_andnot_si128(nm1, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 2))));
        sum2 = _mm_add_epi64(sum2, _mm_andnot_si128(nm2, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 4))));
        sum3 = _mm_add_epi64(sum3, _mm_andnot_si128(nm3, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 6))));
    }
    __m128i sum = _mm_add_epi64(_mm_add_epi64(sum0, sum1), _mm_add_epi64(sum2, sum3));
    alignas(16) uint64_t tmp[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(tmp), sum);
    total = tmp[0] + tmp[1];
#elif SIMD_HAS_NEON
    int64x2_t sum0 = vdupq_n_s64(0);
    int64x2_t sum1 = vdupq_n_s64(0);
    int64x2_t sum2 = vdupq_n_s64(0);
    int64x2_t sum3 = vdupq_n_s64(0);
    for (; i + 8 <= n; i += 8) {
        uint8x8_t v8 = vld1_u8(valid + i);
        uint8x8_t is_null = vceqz_u8(v8);  // 0xFF if null, 0x00 if valid
        uint8x8_t is_valid01 = vadd_u8(is_null, vdup_n_u8(1));
        cnt += static_cast<size_t>(vaddv_u8(is_valid01));

        int16x8_t n16 = vmovl_s8(vreinterpret_s8_u8(is_null));
        int32x4_t n32_lo = vmovl_s16(vget_low_s16(n16));
        int32x4_t n32_hi = vmovl_s16(vget_high_s16(n16));

        int64x2_t nm0 = vmovl_s32(vget_low_s32(n32_lo));
        int64x2_t nm1 = vmovl_s32(vget_high_s32(n32_lo));
        int64x2_t nm2 = vmovl_s32(vget_low_s32(n32_hi));
        int64x2_t nm3 = vmovl_s32(vget_high_s32(n32_hi));

        sum0 = vaddq_s64(sum0, vbicq_s64(vld1q_s64(data + i), nm0));
        sum1 = vaddq_s64(sum1, vbicq_s64(vld1q_s64(data + i + 2), nm1));
        sum2 = vaddq_s64(sum2, vbicq_s64(vld1q_s64(data + i + 4), nm2));
        sum3 = vaddq_s64(sum3, vbicq_s64(vld1q_s64(data + i + 6), nm3));
    }
    int64x2_t sum = vaddq_s64(vaddq_s64(sum0, sum1), vaddq_s64(sum2, sum3));
    total = static_cast<uint64_t>(vaddvq_s64(sum));
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            total += static_cast<uint64_t>(data[i]);
            ++cnt;
        }
    }
    return {static_cast<int64_t>(total), cnt};
}

AggResultI64 sum_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n) {
    uint64_t total = 0;
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256i sum0 = _mm256_setzero_si256();
    __m256i sum1 = _mm256_setzero_si256();
    __m256i sum2 = _mm256_setzero_si256();
    __m256i sum3 = _mm256_setzero_si256();
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                sum0 = _mm256_add_epi64(sum0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k)));
                sum1 = _mm256_add_epi64(sum1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4)));
                sum2 = _mm256_add_epi64(sum2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8)));
                sum3 = _mm256_add_epi64(sum3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12)));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                __m256i m0 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu]));
                __m256i m1 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu]));
                __m256i m2 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu]));
                __m256i m3 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu]));

                sum0 = _mm256_add_epi64(sum0, _mm256_and_si256(m0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k))));
                sum1 = _mm256_add_epi64(sum1, _mm256_and_si256(m1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4))));
                sum2 = _mm256_add_epi64(sum2, _mm256_and_si256(m2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8))));
                sum3 = _mm256_add_epi64(sum3, _mm256_and_si256(m3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12))));
            }
        }
    }
    __m256i sum = _mm256_add_epi64(_mm256_add_epi64(sum0, sum1), _mm256_add_epi64(sum2, sum3));
    alignas(32) uint64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), sum);
    total = tmp[0] + tmp[1] + tmp[2] + tmp[3];
#elif SIMD_HAS_SSE42
    __m128i sum0 = _mm_setzero_si128();
    __m128i sum1 = _mm_setzero_si128();
    __m128i sum2 = _mm_setzero_si128();
    __m128i sum3 = _mm_setzero_si128();
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                sum0 = _mm_add_epi64(sum0, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k)));
                sum1 = _mm_add_epi64(sum1, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 2)));
                sum2 = _mm_add_epi64(sum2, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 4)));
                sum3 = _mm_add_epi64(sum3, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 6)));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                __m128i m0 = _mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[w & 3u]));
                __m128i m1 = _mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 2) & 3u]));
                __m128i m2 = _mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 4) & 3u]));
                __m128i m3 = _mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 6) & 3u]));
                sum0 = _mm_add_epi64(sum0, _mm_and_si128(m0, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k))));
                sum1 = _mm_add_epi64(sum1, _mm_and_si128(m1, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 2))));
                sum2 = _mm_add_epi64(sum2, _mm_and_si128(m2, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 4))));
                sum3 = _mm_add_epi64(sum3, _mm_and_si128(m3, _mm_loadu_si128(reinterpret_cast<const __m128i*>(p + k + 6))));
            }
        }
    }
    __m128i sum = _mm_add_epi64(_mm_add_epi64(sum0, sum1), _mm_add_epi64(sum2, sum3));
    alignas(16) uint64_t tmp[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(tmp), sum);
    total = tmp[0] + tmp[1];
#elif SIMD_HAS_NEON
    int64x2_t sum0 = vdupq_n_s64(0);
    int64x2_t sum1 = vdupq_n_s64(0);
    int64x2_t sum2 = vdupq_n_s64(0);
    int64x2_t sum3 = vdupq_n_s64(0);
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                sum0 = vaddq_s64(sum0, vld1q_s64(p + k));
                sum1 = vaddq_s64(sum1, vld1q_s64(p + k + 2));
                sum2 = vaddq_s64(sum2, vld1q_s64(p + k + 4));
                sum3 = vaddq_s64(sum3, vld1q_s64(p + k + 6));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                int64x2_t m0 = vld1q_s64(kMask2To64.mask[w & 3u]);
                int64x2_t m1 = vld1q_s64(kMask2To64.mask[(w >> 2) & 3u]);
                int64x2_t m2 = vld1q_s64(kMask2To64.mask[(w >> 4) & 3u]);
                int64x2_t m3 = vld1q_s64(kMask2To64.mask[(w >> 6) & 3u]);
                sum0 = vaddq_s64(sum0, vandq_s64(m0, vld1q_s64(p + k)));
                sum1 = vaddq_s64(sum1, vandq_s64(m1, vld1q_s64(p + k + 2)));
                sum2 = vaddq_s64(sum2, vandq_s64(m2, vld1q_s64(p + k + 4)));
                sum3 = vaddq_s64(sum3, vandq_s64(m3, vld1q_s64(p + k + 6)));
            }
        }
    }
    int64x2_t sum = vaddq_s64(vaddq_s64(sum0, sum1), vaddq_s64(sum2, sum3));
    total = static_cast<uint64_t>(vaddvq_s64(sum));
#else
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; ++k) total += static_cast<uint64_t>(p[k]);
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            while (word) {
                total += static_cast<uint64_t>(p[ctz64(word)]);
                word &= (word - 1);
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            total += static_cast<uint64_t>(data[i]);
            ++cnt;
        }
    }
    return {static_cast<int64_t>(total), cnt};
}

// --- 1.2 SUM Float64 ---
SIMD_NO_AUTOVEC_FN
AggResultF64 sum_null_f64_scalar(const double* data, const uint8_t* valid, size_t n) {
    double total = 0.0;
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            total += data[i];
            ++cnt;
        }
    }
    return {total, cnt};
}

AggResultF64 sum_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n) {
    double total = 0.0;
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256d sum0 = _mm256_setzero_pd();
    __m256d sum1 = _mm256_setzero_pd();
    __m256d sum2 = _mm256_setzero_pd();
    __m256d sum3 = _mm256_setzero_pd();
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i v16 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v16, zero128);
        uint32_t null_bits = static_cast<uint32_t>(_mm_movemask_epi8(is_null));
        cnt += static_cast<size_t>(16 - popcount32(null_bits));

        __m256d nm0 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(is_null));
        __m256d nm1 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4)));
        __m256d nm2 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8)));
        __m256d nm3 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12)));

        // Bitwise andnot safely converts any NULL-slot garbage (even NaN/Inf) to +0.0
        sum0 = _mm256_add_pd(sum0, _mm256_andnot_pd(nm0, _mm256_loadu_pd(data + i)));
        sum1 = _mm256_add_pd(sum1, _mm256_andnot_pd(nm1, _mm256_loadu_pd(data + i + 4)));
        sum2 = _mm256_add_pd(sum2, _mm256_andnot_pd(nm2, _mm256_loadu_pd(data + i + 8)));
        sum3 = _mm256_add_pd(sum3, _mm256_andnot_pd(nm3, _mm256_loadu_pd(data + i + 12)));
    }
    __m256d sum = _mm256_add_pd(_mm256_add_pd(sum0, sum1), _mm256_add_pd(sum2, sum3));
    total = avx2_hsum_pd(sum);
#elif SIMD_HAS_SSE42
    __m128d sum0 = _mm_setzero_pd();
    __m128d sum1 = _mm_setzero_pd();
    __m128d sum2 = _mm_setzero_pd();
    __m128d sum3 = _mm_setzero_pd();
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 8 <= n; i += 8) {
        __m128i v8 = _mm_loadl_epi64(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v8, zero128);
        uint32_t null_bits = static_cast<uint32_t>(_mm_movemask_epi8(is_null)) & 0xFFu;
        cnt += static_cast<size_t>(8 - popcount32(null_bits));

        __m128d nm0 = _mm_castsi128_pd(_mm_cvtepi8_epi64(is_null));
        __m128d nm1 = _mm_castsi128_pd(_mm_cvtepi8_epi64(_mm_srli_si128(is_null, 2)));
        __m128d nm2 = _mm_castsi128_pd(_mm_cvtepi8_epi64(_mm_srli_si128(is_null, 4)));
        __m128d nm3 = _mm_castsi128_pd(_mm_cvtepi8_epi64(_mm_srli_si128(is_null, 6)));

        sum0 = _mm_add_pd(sum0, _mm_andnot_pd(nm0, _mm_loadu_pd(data + i)));
        sum1 = _mm_add_pd(sum1, _mm_andnot_pd(nm1, _mm_loadu_pd(data + i + 2)));
        sum2 = _mm_add_pd(sum2, _mm_andnot_pd(nm2, _mm_loadu_pd(data + i + 4)));
        sum3 = _mm_add_pd(sum3, _mm_andnot_pd(nm3, _mm_loadu_pd(data + i + 6)));
    }
    __m128d sum = _mm_add_pd(_mm_add_pd(sum0, sum1), _mm_add_pd(sum2, sum3));
    alignas(16) double tmp[2];
    _mm_store_pd(tmp, sum);
    total = tmp[0] + tmp[1];
#elif SIMD_HAS_NEON
    float64x2_t sum0 = vdupq_n_f64(0.0);
    float64x2_t sum1 = vdupq_n_f64(0.0);
    float64x2_t sum2 = vdupq_n_f64(0.0);
    float64x2_t sum3 = vdupq_n_f64(0.0);
    for (; i + 8 <= n; i += 8) {
        uint8x8_t v8 = vld1_u8(valid + i);
        uint8x8_t is_null = vceqz_u8(v8);
        cnt += static_cast<size_t>(vaddv_u8(vadd_u8(is_null, vdup_n_u8(1))));

        int16x8_t n16 = vmovl_s8(vreinterpret_s8_u8(is_null));
        int32x4_t n32_lo = vmovl_s16(vget_low_s16(n16));
        int32x4_t n32_hi = vmovl_s16(vget_high_s16(n16));

        uint64x2_t nm0 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_lo)));
        uint64x2_t nm1 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_lo)));
        uint64x2_t nm2 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_hi)));
        uint64x2_t nm3 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_hi)));

        sum0 = vaddq_f64(sum0, vreinterpretq_f64_u64(vbicq_u64(vreinterpretq_u64_f64(vld1q_f64(data + i)), nm0)));
        sum1 = vaddq_f64(sum1, vreinterpretq_f64_u64(vbicq_u64(vreinterpretq_u64_f64(vld1q_f64(data + i + 2)), nm1)));
        sum2 = vaddq_f64(sum2, vreinterpretq_f64_u64(vbicq_u64(vreinterpretq_u64_f64(vld1q_f64(data + i + 4)), nm2)));
        sum3 = vaddq_f64(sum3, vreinterpretq_f64_u64(vbicq_u64(vreinterpretq_u64_f64(vld1q_f64(data + i + 6)), nm3)));
    }
    float64x2_t sum = vaddq_f64(vaddq_f64(sum0, sum1), vaddq_f64(sum2, sum3));
    total = vaddvq_f64(sum);
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            total += data[i];
            ++cnt;
        }
    }
    return {total, cnt};
}

AggResultF64 sum_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n) {
    double total = 0.0;
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256d sum0 = _mm256_setzero_pd();
    __m256d sum1 = _mm256_setzero_pd();
    __m256d sum2 = _mm256_setzero_pd();
    __m256d sum3 = _mm256_setzero_pd();
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                sum0 = _mm256_add_pd(sum0, _mm256_loadu_pd(p + k));
                sum1 = _mm256_add_pd(sum1, _mm256_loadu_pd(p + k + 4));
                sum2 = _mm256_add_pd(sum2, _mm256_loadu_pd(p + k + 8));
                sum3 = _mm256_add_pd(sum3, _mm256_loadu_pd(p + k + 12));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                __m256d m0 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu])));
                __m256d m1 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu])));
                __m256d m2 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu])));
                __m256d m3 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu])));

                sum0 = _mm256_add_pd(sum0, _mm256_and_pd(m0, _mm256_loadu_pd(p + k)));
                sum1 = _mm256_add_pd(sum1, _mm256_and_pd(m1, _mm256_loadu_pd(p + k + 4)));
                sum2 = _mm256_add_pd(sum2, _mm256_and_pd(m2, _mm256_loadu_pd(p + k + 8)));
                sum3 = _mm256_add_pd(sum3, _mm256_and_pd(m3, _mm256_loadu_pd(p + k + 12)));
            }
        }
    }
    __m256d sum = _mm256_add_pd(_mm256_add_pd(sum0, sum1), _mm256_add_pd(sum2, sum3));
    total = avx2_hsum_pd(sum);
#elif SIMD_HAS_SSE42
    __m128d sum0 = _mm_setzero_pd();
    __m128d sum1 = _mm_setzero_pd();
    __m128d sum2 = _mm_setzero_pd();
    __m128d sum3 = _mm_setzero_pd();
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                sum0 = _mm_add_pd(sum0, _mm_loadu_pd(p + k));
                sum1 = _mm_add_pd(sum1, _mm_loadu_pd(p + k + 2));
                sum2 = _mm_add_pd(sum2, _mm_loadu_pd(p + k + 4));
                sum3 = _mm_add_pd(sum3, _mm_loadu_pd(p + k + 6));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                __m128d m0 = _mm_castsi128_pd(_mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[w & 3u])));
                __m128d m1 = _mm_castsi128_pd(_mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 2) & 3u])));
                __m128d m2 = _mm_castsi128_pd(_mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 4) & 3u])));
                __m128d m3 = _mm_castsi128_pd(_mm_load_si128(reinterpret_cast<const __m128i*>(kMask2To64.mask[(w >> 6) & 3u])));
                sum0 = _mm_add_pd(sum0, _mm_and_pd(m0, _mm_loadu_pd(p + k)));
                sum1 = _mm_add_pd(sum1, _mm_and_pd(m1, _mm_loadu_pd(p + k + 2)));
                sum2 = _mm_add_pd(sum2, _mm_and_pd(m2, _mm_loadu_pd(p + k + 4)));
                sum3 = _mm_add_pd(sum3, _mm_and_pd(m3, _mm_loadu_pd(p + k + 6)));
            }
        }
    }
    __m128d sum = _mm_add_pd(_mm_add_pd(sum0, sum1), _mm_add_pd(sum2, sum3));
    alignas(16) double tmp[2];
    _mm_store_pd(tmp, sum);
    total = tmp[0] + tmp[1];
#elif SIMD_HAS_NEON
    float64x2_t sum0 = vdupq_n_f64(0.0);
    float64x2_t sum1 = vdupq_n_f64(0.0);
    float64x2_t sum2 = vdupq_n_f64(0.0);
    float64x2_t sum3 = vdupq_n_f64(0.0);
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                sum0 = vaddq_f64(sum0, vld1q_f64(p + k));
                sum1 = vaddq_f64(sum1, vld1q_f64(p + k + 2));
                sum2 = vaddq_f64(sum2, vld1q_f64(p + k + 4));
                sum3 = vaddq_f64(sum3, vld1q_f64(p + k + 6));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                uint64x2_t m0 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[w & 3u]));
                uint64x2_t m1 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 2) & 3u]));
                uint64x2_t m2 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 4) & 3u]));
                uint64x2_t m3 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 6) & 3u]));
                sum0 = vaddq_f64(sum0, vreinterpretq_f64_u64(vandq_u64(m0, vreinterpretq_u64_f64(vld1q_f64(p + k)))));
                sum1 = vaddq_f64(sum1, vreinterpretq_f64_u64(vandq_u64(m1, vreinterpretq_u64_f64(vld1q_f64(p + k + 2)))));
                sum2 = vaddq_f64(sum2, vreinterpretq_f64_u64(vandq_u64(m2, vreinterpretq_u64_f64(vld1q_f64(p + k + 4)))));
                sum3 = vaddq_f64(sum3, vreinterpretq_f64_u64(vandq_u64(m3, vreinterpretq_u64_f64(vld1q_f64(p + k + 6)))));
            }
        }
    }
    float64x2_t sum = vaddq_f64(vaddq_f64(sum0, sum1), vaddq_f64(sum2, sum3));
    total = vaddvq_f64(sum);
#else
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; ++k) total += p[k];
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            while (word) {
                total += p[ctz64(word)];
                word &= (word - 1);
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            total += data[i];
            ++cnt;
        }
    }
    return {total, cnt};
}

// --- 1.3 MINMAX Int64 ---
SIMD_NO_AUTOVEC_FN
MinMaxResultI64 minmax_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            int64_t v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

MinMaxResultI64 minmax_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_max_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::max());
    const __m256i v_min_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::min());
    __m256i vmin0 = v_max_id, vmin1 = v_max_id, vmin2 = v_max_id, vmin3 = v_max_id;
    __m256i vmax0 = v_min_id, vmax1 = v_min_id, vmax2 = v_min_id, vmax3 = v_min_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i v16 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v16, zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));

        __m256i nm0 = _mm256_cvtepi8_epi64(is_null);
        __m256i nm1 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4));
        __m256i nm2 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8));
        __m256i nm3 = _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12));

        __m256i d0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i d1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 4));
        __m256i d2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8));
        __m256i d3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 12));

        vmin0 = avx2_min_epi64(vmin0, _mm256_blendv_epi8(d0, v_max_id, nm0));
        vmax0 = avx2_max_epi64(vmax0, _mm256_blendv_epi8(d0, v_min_id, nm0));
        vmin1 = avx2_min_epi64(vmin1, _mm256_blendv_epi8(d1, v_max_id, nm1));
        vmax1 = avx2_max_epi64(vmax1, _mm256_blendv_epi8(d1, v_min_id, nm1));
        vmin2 = avx2_min_epi64(vmin2, _mm256_blendv_epi8(d2, v_max_id, nm2));
        vmax2 = avx2_max_epi64(vmax2, _mm256_blendv_epi8(d2, v_min_id, nm2));
        vmin3 = avx2_min_epi64(vmin3, _mm256_blendv_epi8(d3, v_max_id, nm3));
        vmax3 = avx2_max_epi64(vmax3, _mm256_blendv_epi8(d3, v_min_id, nm3));
    }
    __m256i vmin = avx2_min_epi64(avx2_min_epi64(vmin0, vmin1), avx2_min_epi64(vmin2, vmin3));
    __m256i vmax = avx2_max_epi64(avx2_max_epi64(vmax0, vmax1), avx2_max_epi64(vmax2, vmax3));
    alignas(32) int64_t mins[4], maxs[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(mins), vmin);
    _mm256_store_si256(reinterpret_cast<__m256i*>(maxs), vmax);
    for (int k = 0; k < 4; ++k) {
        if (mins[k] < mn) mn = mins[k];
        if (maxs[k] > mx) mx = maxs[k];
    }
#elif SIMD_HAS_SSE42
    const __m128i v_max_id = _mm_set1_epi64x(std::numeric_limits<int64_t>::max());
    const __m128i v_min_id = _mm_set1_epi64x(std::numeric_limits<int64_t>::min());
    __m128i vmin0 = v_max_id, vmin1 = v_max_id;
    __m128i vmax0 = v_min_id, vmax1 = v_min_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 4 <= n; i += 4) {
        uint32_t v4 = 0;
        std::memcpy(&v4, valid + i, 4);
        __m128i is_null = _mm_cmpeq_epi8(_mm_cvtsi32_si128(static_cast<int>(v4)), zero128);
        cnt += static_cast<size_t>(4 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null)) & 0xFu));

        __m128i nm0 = _mm_cvtepi8_epi64(is_null);
        __m128i nm1 = _mm_cvtepi8_epi64(_mm_srli_si128(is_null, 2));
        __m128i d0 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i));
        __m128i d1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 2));

        vmin0 = sse42_min_epi64(vmin0, _mm_blendv_epi8(d0, v_max_id, nm0));
        vmax0 = sse42_max_epi64(vmax0, _mm_blendv_epi8(d0, v_min_id, nm0));
        vmin1 = sse42_min_epi64(vmin1, _mm_blendv_epi8(d1, v_max_id, nm1));
        vmax1 = sse42_max_epi64(vmax1, _mm_blendv_epi8(d1, v_min_id, nm1));
    }
    alignas(16) int64_t mins[2], maxs[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(mins), sse42_min_epi64(vmin0, vmin1));
    _mm_store_si128(reinterpret_cast<__m128i*>(maxs), sse42_max_epi64(vmax0, vmax1));
    mn = std::min(mins[0], mins[1]);
    mx = std::max(maxs[0], maxs[1]);
#elif SIMD_HAS_NEON
    const int64x2_t v_max_id = vdupq_n_s64(std::numeric_limits<int64_t>::max());
    const int64x2_t v_min_id = vdupq_n_s64(std::numeric_limits<int64_t>::min());
    int64x2_t vmin0 = v_max_id, vmin1 = v_max_id, vmin2 = v_max_id, vmin3 = v_max_id;
    int64x2_t vmax0 = v_min_id, vmax1 = v_min_id, vmax2 = v_min_id, vmax3 = v_min_id;
    for (; i + 8 <= n; i += 8) {
        uint8x8_t v8 = vld1_u8(valid + i);
        uint8x8_t is_null = vceqz_u8(v8);
        cnt += static_cast<size_t>(vaddv_u8(vadd_u8(is_null, vdup_n_u8(1))));

        int16x8_t n16 = vmovl_s8(vreinterpret_s8_u8(is_null));
        int32x4_t n32_lo = vmovl_s16(vget_low_s16(n16));
        int32x4_t n32_hi = vmovl_s16(vget_high_s16(n16));

        uint64x2_t nm0 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_lo)));
        uint64x2_t nm1 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_lo)));
        uint64x2_t nm2 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_hi)));
        uint64x2_t nm3 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_hi)));

        int64x2_t d0 = vld1q_s64(data + i);
        int64x2_t d1 = vld1q_s64(data + i + 2);
        int64x2_t d2 = vld1q_s64(data + i + 4);
        int64x2_t d3 = vld1q_s64(data + i + 6);

        vmin0 = neon_min_s64(vmin0, vbslq_s64(nm0, v_max_id, d0));
        vmax0 = neon_max_s64(vmax0, vbslq_s64(nm0, v_min_id, d0));
        vmin1 = neon_min_s64(vmin1, vbslq_s64(nm1, v_max_id, d1));
        vmax1 = neon_max_s64(vmax1, vbslq_s64(nm1, v_min_id, d1));
        vmin2 = neon_min_s64(vmin2, vbslq_s64(nm2, v_max_id, d2));
        vmax2 = neon_max_s64(vmax2, vbslq_s64(nm2, v_min_id, d2));
        vmin3 = neon_min_s64(vmin3, vbslq_s64(nm3, v_max_id, d3));
        vmax3 = neon_max_s64(vmax3, vbslq_s64(nm3, v_min_id, d3));
    }
    int64x2_t vmin = neon_min_s64(neon_min_s64(vmin0, vmin1), neon_min_s64(vmin2, vmin3));
    int64x2_t vmax = neon_max_s64(neon_max_s64(vmax0, vmax1), neon_max_s64(vmax2, vmax3));
    mn = std::min(vgetq_lane_s64(vmin, 0), vgetq_lane_s64(vmin, 1));
    mx = std::max(vgetq_lane_s64(vmax, 0), vgetq_lane_s64(vmax, 1));
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            int64_t v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

MinMaxResultI64 minmax_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_max_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::max());
    const __m256i v_min_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::min());
    __m256i vmin0 = v_max_id, vmin1 = v_max_id, vmin2 = v_max_id, vmin3 = v_max_id;
    __m256i vmax0 = v_min_id, vmax1 = v_min_id, vmax2 = v_min_id, vmax3 = v_min_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                __m256i d0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k));
                __m256i d1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4));
                __m256i d2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8));
                __m256i d3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12));
                vmin0 = avx2_min_epi64(vmin0, d0); vmax0 = avx2_max_epi64(vmax0, d0);
                vmin1 = avx2_min_epi64(vmin1, d1); vmax1 = avx2_max_epi64(vmax1, d1);
                vmin2 = avx2_min_epi64(vmin2, d2); vmax2 = avx2_max_epi64(vmax2, d2);
                vmin3 = avx2_min_epi64(vmin3, d3); vmax3 = avx2_max_epi64(vmax3, d3);
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                __m256i m0 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu]));
                __m256i m1 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu]));
                __m256i m2 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu]));
                __m256i m3 = _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu]));

                __m256i d0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k));
                __m256i d1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4));
                __m256i d2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8));
                __m256i d3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12));

                vmin0 = avx2_min_epi64(vmin0, _mm256_blendv_epi8(v_max_id, d0, m0));
                vmax0 = avx2_max_epi64(vmax0, _mm256_blendv_epi8(v_min_id, d0, m0));
                vmin1 = avx2_min_epi64(vmin1, _mm256_blendv_epi8(v_max_id, d1, m1));
                vmax1 = avx2_max_epi64(vmax1, _mm256_blendv_epi8(v_min_id, d1, m1));
                vmin2 = avx2_min_epi64(vmin2, _mm256_blendv_epi8(v_max_id, d2, m2));
                vmax2 = avx2_max_epi64(vmax2, _mm256_blendv_epi8(v_min_id, d2, m2));
                vmin3 = avx2_min_epi64(vmin3, _mm256_blendv_epi8(v_max_id, d3, m3));
                vmax3 = avx2_max_epi64(vmax3, _mm256_blendv_epi8(v_min_id, d3, m3));
            }
        }
    }
    __m256i vmin = avx2_min_epi64(avx2_min_epi64(vmin0, vmin1), avx2_min_epi64(vmin2, vmin3));
    __m256i vmax = avx2_max_epi64(avx2_max_epi64(vmax0, vmax1), avx2_max_epi64(vmax2, vmax3));
    alignas(32) int64_t mins[4], maxs[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(mins), vmin);
    _mm256_store_si256(reinterpret_cast<__m256i*>(maxs), vmax);
    for (int k = 0; k < 4; ++k) {
        if (mins[k] < mn) mn = mins[k];
        if (maxs[k] > mx) mx = maxs[k];
    }
#elif SIMD_HAS_NEON
    const int64x2_t v_max_id = vdupq_n_s64(std::numeric_limits<int64_t>::max());
    const int64x2_t v_min_id = vdupq_n_s64(std::numeric_limits<int64_t>::min());
    int64x2_t vmin0 = v_max_id, vmin1 = v_max_id, vmin2 = v_max_id, vmin3 = v_max_id;
    int64x2_t vmax0 = v_min_id, vmax1 = v_min_id, vmax2 = v_min_id, vmax3 = v_min_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                int64x2_t d0 = vld1q_s64(p + k);
                int64x2_t d1 = vld1q_s64(p + k + 2);
                int64x2_t d2 = vld1q_s64(p + k + 4);
                int64x2_t d3 = vld1q_s64(p + k + 6);
                vmin0 = neon_min_s64(vmin0, d0); vmax0 = neon_max_s64(vmax0, d0);
                vmin1 = neon_min_s64(vmin1, d1); vmax1 = neon_max_s64(vmax1, d1);
                vmin2 = neon_min_s64(vmin2, d2); vmax2 = neon_max_s64(vmax2, d2);
                vmin3 = neon_min_s64(vmin3, d3); vmax3 = neon_max_s64(vmax3, d3);
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                uint64x2_t m0 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[w & 3u]));
                uint64x2_t m1 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 2) & 3u]));
                uint64x2_t m2 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 4) & 3u]));
                uint64x2_t m3 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 6) & 3u]));
                int64x2_t d0 = vld1q_s64(p + k);
                int64x2_t d1 = vld1q_s64(p + k + 2);
                int64x2_t d2 = vld1q_s64(p + k + 4);
                int64x2_t d3 = vld1q_s64(p + k + 6);
                vmin0 = neon_min_s64(vmin0, vbslq_s64(m0, d0, v_max_id));
                vmax0 = neon_max_s64(vmax0, vbslq_s64(m0, d0, v_min_id));
                vmin1 = neon_min_s64(vmin1, vbslq_s64(m1, d1, v_max_id));
                vmax1 = neon_max_s64(vmax1, vbslq_s64(m1, d1, v_min_id));
                vmin2 = neon_min_s64(vmin2, vbslq_s64(m2, d2, v_max_id));
                vmax2 = neon_max_s64(vmax2, vbslq_s64(m2, d2, v_min_id));
                vmin3 = neon_min_s64(vmin3, vbslq_s64(m3, d3, v_max_id));
                vmax3 = neon_max_s64(vmax3, vbslq_s64(m3, d3, v_min_id));
            }
        }
    }
    int64x2_t vmin = neon_min_s64(neon_min_s64(vmin0, vmin1), neon_min_s64(vmin2, vmin3));
    int64x2_t vmax = neon_max_s64(neon_max_s64(vmax0, vmax1), neon_max_s64(vmax2, vmax3));
    mn = std::min(vgetq_lane_s64(vmin, 0), vgetq_lane_s64(vmin, 1));
    mx = std::max(vgetq_lane_s64(vmax, 0), vgetq_lane_s64(vmax, 1));
#else
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; ++k) {
                if (p[k] < mn) mn = p[k];
                if (p[k] > mx) mx = p[k];
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            while (word) {
                int64_t v = p[ctz64(word)];
                if (v < mn) mn = v;
                if (v > mx) mx = v;
                word &= (word - 1);
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            int64_t v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

// --- 1.4 MINMAX Float64 ---
SIMD_NO_AUTOVEC_FN
MinMaxResultF64 minmax_null_f64_scalar(const double* data, const uint8_t* valid, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            double v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

MinMaxResultF64 minmax_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_pos_inf = _mm256_set1_pd(std::numeric_limits<double>::infinity());
    const __m256d v_neg_inf = _mm256_set1_pd(-std::numeric_limits<double>::infinity());
    __m256d vmin0 = v_pos_inf, vmin1 = v_pos_inf, vmin2 = v_pos_inf, vmin3 = v_pos_inf;
    __m256d vmax0 = v_neg_inf, vmax1 = v_neg_inf, vmax2 = v_neg_inf, vmax3 = v_neg_inf;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i v16 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i));
        __m128i is_null = _mm_cmpeq_epi8(v16, zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));

        __m256d nm0 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(is_null));
        __m256d nm1 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4)));
        __m256d nm2 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8)));
        __m256d nm3 = _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12)));

        __m256d d0 = _mm256_loadu_pd(data + i);
        __m256d d1 = _mm256_loadu_pd(data + i + 4);
        __m256d d2 = _mm256_loadu_pd(data + i + 8);
        __m256d d3 = _mm256_loadu_pd(data + i + 12);

        vmin0 = _mm256_min_pd(vmin0, _mm256_blendv_pd(d0, v_pos_inf, nm0));
        vmax0 = _mm256_max_pd(vmax0, _mm256_blendv_pd(d0, v_neg_inf, nm0));
        vmin1 = _mm256_min_pd(vmin1, _mm256_blendv_pd(d1, v_pos_inf, nm1));
        vmax1 = _mm256_max_pd(vmax1, _mm256_blendv_pd(d1, v_neg_inf, nm1));
        vmin2 = _mm256_min_pd(vmin2, _mm256_blendv_pd(d2, v_pos_inf, nm2));
        vmax2 = _mm256_max_pd(vmax2, _mm256_blendv_pd(d2, v_neg_inf, nm2));
        vmin3 = _mm256_min_pd(vmin3, _mm256_blendv_pd(d3, v_pos_inf, nm3));
        vmax3 = _mm256_max_pd(vmax3, _mm256_blendv_pd(d3, v_neg_inf, nm3));
    }
    __m256d vmin = _mm256_min_pd(_mm256_min_pd(vmin0, vmin1), _mm256_min_pd(vmin2, vmin3));
    __m256d vmax = _mm256_max_pd(_mm256_max_pd(vmax0, vmax1), _mm256_max_pd(vmax2, vmax3));
    alignas(32) double mins[4], maxs[4];
    _mm256_store_pd(mins, vmin);
    _mm256_store_pd(maxs, vmax);
    for (int k = 0; k < 4; ++k) {
        if (mins[k] < mn) mn = mins[k];
        if (maxs[k] > mx) mx = maxs[k];
    }
#elif SIMD_HAS_SSE42
    const __m128d v_pos_inf = _mm_set1_pd(std::numeric_limits<double>::infinity());
    const __m128d v_neg_inf = _mm_set1_pd(-std::numeric_limits<double>::infinity());
    __m128d vmin0 = v_pos_inf, vmin1 = v_pos_inf;
    __m128d vmax0 = v_neg_inf, vmax1 = v_neg_inf;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 4 <= n; i += 4) {
        uint32_t v4 = 0;
        std::memcpy(&v4, valid + i, 4);
        __m128i is_null = _mm_cmpeq_epi8(_mm_cvtsi32_si128(static_cast<int>(v4)), zero128);
        cnt += static_cast<size_t>(4 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null)) & 0xFu));

        __m128d nm0 = _mm_castsi128_pd(_mm_cvtepi8_epi64(is_null));
        __m128d nm1 = _mm_castsi128_pd(_mm_cvtepi8_epi64(_mm_srli_si128(is_null, 2)));
        __m128d d0 = _mm_loadu_pd(data + i);
        __m128d d1 = _mm_loadu_pd(data + i + 2);

        vmin0 = _mm_min_pd(vmin0, _mm_blendv_pd(d0, v_pos_inf, nm0));
        vmax0 = _mm_max_pd(vmax0, _mm_blendv_pd(d0, v_neg_inf, nm0));
        vmin1 = _mm_min_pd(vmin1, _mm_blendv_pd(d1, v_pos_inf, nm1));
        vmax1 = _mm_max_pd(vmax1, _mm_blendv_pd(d1, v_neg_inf, nm1));
    }
    alignas(16) double mins[2], maxs[2];
    _mm_store_pd(mins, _mm_min_pd(vmin0, vmin1));
    _mm_store_pd(maxs, _mm_max_pd(vmax0, vmax1));
    mn = std::min(mins[0], mins[1]);
    mx = std::max(maxs[0], maxs[1]);
#elif SIMD_HAS_NEON
    const float64x2_t v_pos_inf = vdupq_n_f64(std::numeric_limits<double>::infinity());
    const float64x2_t v_neg_inf = vdupq_n_f64(-std::numeric_limits<double>::infinity());
    float64x2_t vmin0 = v_pos_inf, vmin1 = v_pos_inf, vmin2 = v_pos_inf, vmin3 = v_pos_inf;
    float64x2_t vmax0 = v_neg_inf, vmax1 = v_neg_inf, vmax2 = v_neg_inf, vmax3 = v_neg_inf;
    for (; i + 8 <= n; i += 8) {
        uint8x8_t v8 = vld1_u8(valid + i);
        uint8x8_t is_null = vceqz_u8(v8);
        cnt += static_cast<size_t>(vaddv_u8(vadd_u8(is_null, vdup_n_u8(1))));

        int16x8_t n16 = vmovl_s8(vreinterpret_s8_u8(is_null));
        int32x4_t n32_lo = vmovl_s16(vget_low_s16(n16));
        int32x4_t n32_hi = vmovl_s16(vget_high_s16(n16));

        uint64x2_t nm0 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_lo)));
        uint64x2_t nm1 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_lo)));
        uint64x2_t nm2 = vreinterpretq_u64_s64(vmovl_s32(vget_low_s32(n32_hi)));
        uint64x2_t nm3 = vreinterpretq_u64_s64(vmovl_s32(vget_high_s32(n32_hi)));

        float64x2_t d0 = vld1q_f64(data + i);
        float64x2_t d1 = vld1q_f64(data + i + 2);
        float64x2_t d2 = vld1q_f64(data + i + 4);
        float64x2_t d3 = vld1q_f64(data + i + 6);

        vmin0 = vminq_f64(vmin0, vbslq_f64(nm0, v_pos_inf, d0));
        vmax0 = vmaxq_f64(vmax0, vbslq_f64(nm0, v_neg_inf, d0));
        vmin1 = vminq_f64(vmin1, vbslq_f64(nm1, v_pos_inf, d1));
        vmax1 = vmaxq_f64(vmax1, vbslq_f64(nm1, v_neg_inf, d1));
        vmin2 = vminq_f64(vmin2, vbslq_f64(nm2, v_pos_inf, d2));
        vmax2 = vmaxq_f64(vmax2, vbslq_f64(nm2, v_neg_inf, d2));
        vmin3 = vminq_f64(vmin3, vbslq_f64(nm3, v_pos_inf, d3));
        vmax3 = vmaxq_f64(vmax3, vbslq_f64(nm3, v_neg_inf, d3));
    }
    float64x2_t vmin = vminq_f64(vminq_f64(vmin0, vmin1), vminq_f64(vmin2, vmin3));
    float64x2_t vmax = vmaxq_f64(vmaxq_f64(vmax0, vmax1), vmaxq_f64(vmax2, vmax3));
    mn = std::min(vgetq_lane_f64(vmin, 0), vgetq_lane_f64(vmin, 1));
    mx = std::max(vgetq_lane_f64(vmax, 0), vgetq_lane_f64(vmax, 1));
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            double v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

MinMaxResultF64 minmax_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_pos_inf = _mm256_set1_pd(std::numeric_limits<double>::infinity());
    const __m256d v_neg_inf = _mm256_set1_pd(-std::numeric_limits<double>::infinity());
    __m256d vmin0 = v_pos_inf, vmin1 = v_pos_inf, vmin2 = v_pos_inf, vmin3 = v_pos_inf;
    __m256d vmax0 = v_neg_inf, vmax1 = v_neg_inf, vmax2 = v_neg_inf, vmax3 = v_neg_inf;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                __m256d d0 = _mm256_loadu_pd(p + k);
                __m256d d1 = _mm256_loadu_pd(p + k + 4);
                __m256d d2 = _mm256_loadu_pd(p + k + 8);
                __m256d d3 = _mm256_loadu_pd(p + k + 12);
                vmin0 = _mm256_min_pd(vmin0, d0); vmax0 = _mm256_max_pd(vmax0, d0);
                vmin1 = _mm256_min_pd(vmin1, d1); vmax1 = _mm256_max_pd(vmax1, d1);
                vmin2 = _mm256_min_pd(vmin2, d2); vmax2 = _mm256_max_pd(vmax2, d2);
                vmin3 = _mm256_min_pd(vmin3, d3); vmax3 = _mm256_max_pd(vmax3, d3);
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                __m256d m0 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu])));
                __m256d m1 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu])));
                __m256d m2 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu])));
                __m256d m3 = _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu])));

                __m256d d0 = _mm256_loadu_pd(p + k);
                __m256d d1 = _mm256_loadu_pd(p + k + 4);
                __m256d d2 = _mm256_loadu_pd(p + k + 8);
                __m256d d3 = _mm256_loadu_pd(p + k + 12);

                vmin0 = _mm256_min_pd(vmin0, _mm256_blendv_pd(v_pos_inf, d0, m0));
                vmax0 = _mm256_max_pd(vmax0, _mm256_blendv_pd(v_neg_inf, d0, m0));
                vmin1 = _mm256_min_pd(vmin1, _mm256_blendv_pd(v_pos_inf, d1, m1));
                vmax1 = _mm256_max_pd(vmax1, _mm256_blendv_pd(v_neg_inf, d1, m1));
                vmin2 = _mm256_min_pd(vmin2, _mm256_blendv_pd(v_pos_inf, d2, m2));
                vmax2 = _mm256_max_pd(vmax2, _mm256_blendv_pd(v_neg_inf, d2, m2));
                vmin3 = _mm256_min_pd(vmin3, _mm256_blendv_pd(v_pos_inf, d3, m3));
                vmax3 = _mm256_max_pd(vmax3, _mm256_blendv_pd(v_neg_inf, d3, m3));
            }
        }
    }
    __m256d vmin = _mm256_min_pd(_mm256_min_pd(vmin0, vmin1), _mm256_min_pd(vmin2, vmin3));
    __m256d vmax = _mm256_max_pd(_mm256_max_pd(vmax0, vmax1), _mm256_max_pd(vmax2, vmax3));
    alignas(32) double mins[4], maxs[4];
    _mm256_store_pd(mins, vmin);
    _mm256_store_pd(maxs, vmax);
    for (int k = 0; k < 4; ++k) {
        if (mins[k] < mn) mn = mins[k];
        if (maxs[k] > mx) mx = maxs[k];
    }
#elif SIMD_HAS_NEON
    const float64x2_t v_pos_inf = vdupq_n_f64(std::numeric_limits<double>::infinity());
    const float64x2_t v_neg_inf = vdupq_n_f64(-std::numeric_limits<double>::infinity());
    float64x2_t vmin0 = v_pos_inf, vmin1 = v_pos_inf, vmin2 = v_pos_inf, vmin3 = v_pos_inf;
    float64x2_t vmax0 = v_neg_inf, vmax1 = v_neg_inf, vmax2 = v_neg_inf, vmax3 = v_neg_inf;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 8) {
                float64x2_t d0 = vld1q_f64(p + k);
                float64x2_t d1 = vld1q_f64(p + k + 2);
                float64x2_t d2 = vld1q_f64(p + k + 4);
                float64x2_t d3 = vld1q_f64(p + k + 6);
                vmin0 = vminq_f64(vmin0, d0); vmax0 = vmaxq_f64(vmax0, d0);
                vmin1 = vminq_f64(vmin1, d1); vmax1 = vmaxq_f64(vmax1, d1);
                vmin2 = vminq_f64(vmin2, d2); vmax2 = vmaxq_f64(vmax2, d2);
                vmin3 = vminq_f64(vmin3, d3); vmax3 = vmaxq_f64(vmax3, d3);
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 8, w >>= 8) {
                uint64x2_t m0 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[w & 3u]));
                uint64x2_t m1 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 2) & 3u]));
                uint64x2_t m2 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 4) & 3u]));
                uint64x2_t m3 = vreinterpretq_u64_s64(vld1q_s64(kMask2To64.mask[(w >> 6) & 3u]));
                float64x2_t d0 = vld1q_f64(p + k);
                float64x2_t d1 = vld1q_f64(p + k + 2);
                float64x2_t d2 = vld1q_f64(p + k + 4);
                float64x2_t d3 = vld1q_f64(p + k + 6);
                vmin0 = vminq_f64(vmin0, vbslq_f64(m0, d0, v_pos_inf));
                vmax0 = vmaxq_f64(vmax0, vbslq_f64(m0, d0, v_neg_inf));
                vmin1 = vminq_f64(vmin1, vbslq_f64(m1, d1, v_pos_inf));
                vmax1 = vmaxq_f64(vmax1, vbslq_f64(m1, d1, v_neg_inf));
                vmin2 = vminq_f64(vmin2, vbslq_f64(m2, d2, v_pos_inf));
                vmax2 = vmaxq_f64(vmax2, vbslq_f64(m2, d2, v_neg_inf));
                vmin3 = vminq_f64(vmin3, vbslq_f64(m3, d3, v_pos_inf));
                vmax3 = vmaxq_f64(vmax3, vbslq_f64(m3, d3, v_neg_inf));
            }
        }
    }
    float64x2_t vmin = vminq_f64(vminq_f64(vmin0, vmin1), vminq_f64(vmin2, vmin3));
    float64x2_t vmax = vmaxq_f64(vmaxq_f64(vmax0, vmax1), vmaxq_f64(vmax2, vmax3));
    mn = std::min(vgetq_lane_f64(vmin, 0), vgetq_lane_f64(vmin, 1));
    mx = std::max(vgetq_lane_f64(vmax, 0), vgetq_lane_f64(vmax, 1));
#else
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; ++k) {
                if (p[k] < mn) mn = p[k];
                if (p[k] > mx) mx = p[k];
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            while (word) {
                double v = p[ctz64(word)];
                if (v < mn) mn = v;
                if (v > mx) mx = v;
                word &= (word - 1);
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            double v = data[i];
            if (v < mn) mn = v;
            if (v > mx) mx = v;
            ++cnt;
        }
    }
    return {mn, mx, cnt};
}

// --- 1.5 Standalone MIN & MAX (dedicated single-op kernels) ---
SIMD_NO_AUTOVEC_FN
AggResultI64 min_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

AggResultI64 min_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::max());
    __m256i acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i is_null = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i)), zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));
        acc0 = avx2_min_epi64(acc0, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)), v_id, _mm256_cvtepi8_epi64(is_null)));
        acc1 = avx2_min_epi64(acc1, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 4)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4))));
        acc2 = avx2_min_epi64(acc2, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8))));
        acc3 = avx2_min_epi64(acc3, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 12)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12))));
    }
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), avx2_min_epi64(avx2_min_epi64(acc0, acc1), avx2_min_epi64(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] < mn) mn = tmp[k];
#else
    auto r = minmax_null_i64_clickhouse_simd(data, valid, n);
    return {r.min_val, r.count};
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

AggResultI64 min_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n) {
    int64_t mn = std::numeric_limits<int64_t>::max();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::max());
    __m256i acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                acc0 = avx2_min_epi64(acc0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k)));
                acc1 = avx2_min_epi64(acc1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4)));
                acc2 = avx2_min_epi64(acc2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8)));
                acc3 = avx2_min_epi64(acc3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12)));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                acc0 = avx2_min_epi64(acc0, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu]))));
                acc1 = avx2_min_epi64(acc1, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu]))));
                acc2 = avx2_min_epi64(acc2, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu]))));
                acc3 = avx2_min_epi64(acc3, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu]))));
            }
        }
    }
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), avx2_min_epi64(avx2_min_epi64(acc0, acc1), avx2_min_epi64(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] < mn) mn = tmp[k];
#else
    auto r = minmax_null_i64_doris_bitmap(data, valid_bits, n);
    return {r.min_val, r.count};
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

SIMD_NO_AUTOVEC_FN
AggResultI64 max_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

AggResultI64 max_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n) {
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::min());
    __m256i acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i is_null = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i)), zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));
        acc0 = avx2_max_epi64(acc0, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)), v_id, _mm256_cvtepi8_epi64(is_null)));
        acc1 = avx2_max_epi64(acc1, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 4)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4))));
        acc2 = avx2_max_epi64(acc2, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8))));
        acc3 = avx2_max_epi64(acc3, _mm256_blendv_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 12)), v_id, _mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12))));
    }
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), avx2_max_epi64(avx2_max_epi64(acc0, acc1), avx2_max_epi64(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] > mx) mx = tmp[k];
#else
    auto r = minmax_null_i64_clickhouse_simd(data, valid, n);
    return {r.max_val, r.count};
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

AggResultI64 max_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n) {
    int64_t mx = std::numeric_limits<int64_t>::min();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v_id = _mm256_set1_epi64x(std::numeric_limits<int64_t>::min());
    __m256i acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const int64_t* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                acc0 = avx2_max_epi64(acc0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k)));
                acc1 = avx2_max_epi64(acc1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4)));
                acc2 = avx2_max_epi64(acc2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8)));
                acc3 = avx2_max_epi64(acc3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12)));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                acc0 = avx2_max_epi64(acc0, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu]))));
                acc1 = avx2_max_epi64(acc1, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 4)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu]))));
                acc2 = avx2_max_epi64(acc2, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 8)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu]))));
                acc3 = avx2_max_epi64(acc3, _mm256_blendv_epi8(v_id, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + k + 12)), _mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu]))));
            }
        }
    }
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), avx2_max_epi64(avx2_max_epi64(acc0, acc1), avx2_max_epi64(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] > mx) mx = tmp[k];
#else
    auto r = minmax_null_i64_doris_bitmap(data, valid_bits, n);
    return {r.max_val, r.count};
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

SIMD_NO_AUTOVEC_FN
AggResultF64 min_null_f64_scalar(const double* data, const uint8_t* valid, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

AggResultF64 min_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_id = _mm256_set1_pd(std::numeric_limits<double>::infinity());
    __m256d acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i is_null = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i)), zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));
        acc0 = _mm256_min_pd(acc0, _mm256_blendv_pd(_mm256_loadu_pd(data + i), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(is_null))));
        acc1 = _mm256_min_pd(acc1, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 4), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4)))));
        acc2 = _mm256_min_pd(acc2, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 8), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8)))));
        acc3 = _mm256_min_pd(acc3, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 12), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12)))));
    }
    alignas(32) double tmp[4];
    _mm256_store_pd(tmp, _mm256_min_pd(_mm256_min_pd(acc0, acc1), _mm256_min_pd(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] < mn) mn = tmp[k];
#else
    auto r = minmax_null_f64_clickhouse_simd(data, valid, n);
    return {r.min_val, r.count};
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

AggResultF64 min_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n) {
    double mn = std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_id = _mm256_set1_pd(std::numeric_limits<double>::infinity());
    __m256d acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                acc0 = _mm256_min_pd(acc0, _mm256_loadu_pd(p + k));
                acc1 = _mm256_min_pd(acc1, _mm256_loadu_pd(p + k + 4));
                acc2 = _mm256_min_pd(acc2, _mm256_loadu_pd(p + k + 8));
                acc3 = _mm256_min_pd(acc3, _mm256_loadu_pd(p + k + 12));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                acc0 = _mm256_min_pd(acc0, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu])))));
                acc1 = _mm256_min_pd(acc1, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 4), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu])))));
                acc2 = _mm256_min_pd(acc2, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 8), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu])))));
                acc3 = _mm256_min_pd(acc3, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 12), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu])))));
            }
        }
    }
    alignas(32) double tmp[4];
    _mm256_store_pd(tmp, _mm256_min_pd(_mm256_min_pd(acc0, acc1), _mm256_min_pd(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] < mn) mn = tmp[k];
#else
    auto r = minmax_null_f64_doris_bitmap(data, valid_bits, n);
    return {r.min_val, r.count};
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            if (data[i] < mn) mn = data[i];
            ++cnt;
        }
    }
    return {mn, cnt};
}

SIMD_NO_AUTOVEC_FN
AggResultF64 max_null_f64_scalar(const double* data, const uint8_t* valid, size_t n) {
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

AggResultF64 max_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n) {
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_id = _mm256_set1_pd(-std::numeric_limits<double>::infinity());
    __m256d acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    const __m128i zero128 = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i is_null = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i)), zero128);
        cnt += static_cast<size_t>(16 - popcount32(static_cast<uint32_t>(_mm_movemask_epi8(is_null))));
        acc0 = _mm256_max_pd(acc0, _mm256_blendv_pd(_mm256_loadu_pd(data + i), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(is_null))));
        acc1 = _mm256_max_pd(acc1, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 4), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 4)))));
        acc2 = _mm256_max_pd(acc2, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 8), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 8)))));
        acc3 = _mm256_max_pd(acc3, _mm256_blendv_pd(_mm256_loadu_pd(data + i + 12), v_id, _mm256_castsi256_pd(_mm256_cvtepi8_epi64(_mm_srli_si128(is_null, 12)))));
    }
    alignas(32) double tmp[4];
    _mm256_store_pd(tmp, _mm256_max_pd(_mm256_max_pd(acc0, acc1), _mm256_max_pd(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] > mx) mx = tmp[k];
#else
    auto r = minmax_null_f64_clickhouse_simd(data, valid, n);
    return {r.max_val, r.count};
#endif
    for (; i < n; ++i) {
        if (valid[i]) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

AggResultF64 max_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n) {
    double mx = -std::numeric_limits<double>::infinity();
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256d v_id = _mm256_set1_pd(-std::numeric_limits<double>::infinity());
    __m256d acc0 = v_id, acc1 = v_id, acc2 = v_id, acc3 = v_id;
    for (; i + 64 <= n; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, valid_bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const double* p = data + i;
        if (word == ~0ULL) {
            cnt += 64;
            for (size_t k = 0; k < 64; k += 16) {
                acc0 = _mm256_max_pd(acc0, _mm256_loadu_pd(p + k));
                acc1 = _mm256_max_pd(acc1, _mm256_loadu_pd(p + k + 4));
                acc2 = _mm256_max_pd(acc2, _mm256_loadu_pd(p + k + 8));
                acc3 = _mm256_max_pd(acc3, _mm256_loadu_pd(p + k + 12));
            }
        } else {
            cnt += static_cast<size_t>(popcount64(word));
            uint64_t w = word;
            for (size_t k = 0; k < 64; k += 16, w >>= 16) {
                acc0 = _mm256_max_pd(acc0, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[w & 0xFu])))));
                acc1 = _mm256_max_pd(acc1, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 4), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 4) & 0xFu])))));
                acc2 = _mm256_max_pd(acc2, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 8), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 8) & 0xFu])))));
                acc3 = _mm256_max_pd(acc3, _mm256_blendv_pd(v_id, _mm256_loadu_pd(p + k + 12), _mm256_castsi256_pd(_mm256_load_si256(reinterpret_cast<const __m256i*>(kMask4To64.mask[(w >> 12) & 0xFu])))));
            }
        }
    }
    alignas(32) double tmp[4];
    _mm256_store_pd(tmp, _mm256_max_pd(_mm256_max_pd(acc0, acc1), _mm256_max_pd(acc2, acc3)));
    for (int k = 0; k < 4; ++k) if (tmp[k] > mx) mx = tmp[k];
#else
    auto r = minmax_null_f64_doris_bitmap(data, valid_bits, n);
    return {r.max_val, r.count};
#endif
    for (; i < n; ++i) {
        if ((valid_bits[i >> 3] >> (i & 7)) & 1u) {
            if (data[i] > mx) mx = data[i];
            ++cnt;
        }
    }
    return {mx, cnt};
}

// --- 1.6 COUNT ---
SIMD_NO_AUTOVEC_FN
size_t count_null_scalar(const uint8_t* valid, size_t n) {
    size_t cnt = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (valid[i]) ++cnt;
    }
    return cnt;
}

size_t count_null_clickhouse_simd(const uint8_t* valid, size_t n) {
    size_t nulls = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    __m256i acc_sad = zero;
    // Subtracting cmpeq(v, 0) (which is 0xFF=-1 for null, 0x00 for valid) adds +1 per null byte.
    // 4 loads per step, up to 63 steps -> max 252 <= 255 in each uint8 lane before sad_epu8.
    while (i + 128 <= n) {
        __m256i local = zero;
        for (int inner = 0; inner < 63 && i + 128 <= n; ++inner, i += 128) {
            __m256i c0 = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid + i)), zero);
            __m256i c1 = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid + i + 32)), zero);
            __m256i c2 = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid + i + 64)), zero);
            __m256i c3 = _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid + i + 96)), zero);
            __m256i sum4 = _mm256_add_epi8(_mm256_add_epi8(c0, c1), _mm256_add_epi8(c2, c3));
            local = _mm256_sub_epi8(local, sum4);
        }
        acc_sad = _mm256_add_epi64(acc_sad, _mm256_sad_epu8(local, zero));
    }
    if (i + 32 <= n) {
        __m256i local = zero;
        for (; i + 32 <= n; i += 32) {
            local = _mm256_sub_epi8(local, _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(valid + i)), zero));
        }
        acc_sad = _mm256_add_epi64(acc_sad, _mm256_sad_epu8(local, zero));
    }
    alignas(32) uint64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), acc_sad);
    nulls = static_cast<size_t>(tmp[0] + tmp[1] + tmp[2] + tmp[3]);
#elif SIMD_HAS_SSE42
    const __m128i zero = _mm_setzero_si128();
    __m128i acc_sad = zero;
    while (i + 64 <= n) {
        __m128i local = zero;
        for (int inner = 0; inner < 63 && i + 64 <= n; ++inner, i += 64) {
            __m128i c0 = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i)), zero);
            __m128i c1 = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i + 16)), zero);
            __m128i c2 = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i + 32)), zero);
            __m128i c3 = _mm_cmpeq_epi8(_mm_loadu_si128(reinterpret_cast<const __m128i*>(valid + i + 48)), zero);
            local = _mm_sub_epi8(local, _mm_add_epi8(_mm_add_epi8(c0, c1), _mm_add_epi8(c2, c3)));
        }
        acc_sad = _mm_add_epi64(acc_sad, _mm_sad_epu8(local, zero));
    }
    alignas(16) uint64_t tmp[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(tmp), acc_sad);
    nulls = static_cast<size_t>(tmp[0] + tmp[1]);
#elif SIMD_HAS_NEON
    uint64x2_t acc64 = vdupq_n_u64(0);
    while (i + 64 <= n) {
        uint8x16_t local = vdupq_n_u8(0);
        for (int inner = 0; inner < 63 && i + 64 <= n; ++inner, i += 64) {
            uint8x16_t c0 = vceqzq_u8(vld1q_u8(valid + i));
            uint8x16_t c1 = vceqzq_u8(vld1q_u8(valid + i + 16));
            uint8x16_t c2 = vceqzq_u8(vld1q_u8(valid + i + 32));
            uint8x16_t c3 = vceqzq_u8(vld1q_u8(valid + i + 48));
            local = vsubq_u8(local, vaddq_u8(vaddq_u8(c0, c1), vaddq_u8(c2, c3)));
        }
        acc64 = vpadalq_u32(acc64, vpaddlq_u16(vpaddlq_u8(local)));
    }
    nulls = static_cast<size_t>(vaddvq_u64(acc64));
#endif
    for (; i < n; ++i) {
        if (valid[i] == 0) ++nulls;
    }
    return n - nulls;
}

size_t count_null_doris_bitmap(const uint8_t* valid_bits, size_t n) {
    const size_t full_bytes = n >> 3;
    size_t cnt = popcount_simd(valid_bits, full_bytes);
    const size_t rem_bits = n & 7u;
    if (rem_bits != 0) {
        uint8_t mask = static_cast<uint8_t>((1u << rem_bits) - 1u);
        cnt += static_cast<size_t>(popcount32(static_cast<uint32_t>(valid_bits[full_bytes] & mask)));
    }
    return cnt;
}

// --- 1.7 AVG (Int64 & Float64) ---
SIMD_NO_AUTOVEC_FN
AggResultF64 avg_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n) {
    auto s = sum_null_i64_scalar(data, valid, n);
    double mean = (s.count > 0) ? (static_cast<double>(s.value) / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

AggResultF64 avg_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n) {
    auto s = sum_null_i64_clickhouse_simd(data, valid, n);
    double mean = (s.count > 0) ? (static_cast<double>(s.value) / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

AggResultF64 avg_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n) {
    auto s = sum_null_i64_doris_bitmap(data, valid_bits, n);
    double mean = (s.count > 0) ? (static_cast<double>(s.value) / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

SIMD_NO_AUTOVEC_FN
AggResultF64 avg_null_f64_scalar(const double* data, const uint8_t* valid, size_t n) {
    auto s = sum_null_f64_scalar(data, valid, n);
    double mean = (s.count > 0) ? (s.value / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

AggResultF64 avg_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n) {
    auto s = sum_null_f64_clickhouse_simd(data, valid, n);
    double mean = (s.count > 0) ? (s.value / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

AggResultF64 avg_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n) {
    auto s = sum_null_f64_doris_bitmap(data, valid_bits, n);
    double mean = (s.count > 0) ? (s.value / static_cast<double>(s.count)) : 0.0;
    return {mean, s.count};
}

// ============================================================================
// Category 2: Filter, Take/Gather & SelectionVector
// ============================================================================

// --- 2.1 Filter from uint8_t mask ---
SIMD_NO_AUTOVEC_FN
size_t filter_i32_scalar(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out) {
    size_t out_idx = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (filter[i]) {
            out[out_idx++] = data[i];
        }
    }
    return out_idx;
}

size_t filter_i32_clickhouse(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out) {
    size_t out_idx = 0;
    size_t i = 0;
    // ClickHouse ColumnsCommon::filterArraysImpl:
    // bytes64MaskToBits64Mask + 64-row all-0 skip & all-1 memcpy fast paths + tzcnt sparse loop
    for (; i + 64 <= n; i += 64) {
        uint64_t mask = bytes64_mask_to_bits64_mask(filter + i);
        if (mask == 0ULL) {
            continue;
        }
        if (mask == ~0ULL) {
            std::memcpy(out + out_idx, data + i, 64 * sizeof(int32_t));
            out_idx += 64;
            continue;
        }
        const int32_t* base = data + i;
        while (mask) {
            out[out_idx++] = base[ctz64(mask)];
            mask &= (mask - 1);
        }
    }
    for (; i < n; ++i) {
        if (filter[i]) out[out_idx++] = data[i];
    }
    return out_idx;
}

size_t filter_i32_doris_lut(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out) {
    size_t out_idx = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    for (; i + 32 <= n; i += 32) {
        __m256i f = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(filter + i));
        uint32_t mask = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(f, zero)));
        if (mask == 0u) {
            continue;
        }
        if (mask == 0xFFFFFFFFu) {
            std::memcpy(out + out_idx, data + i, 32 * sizeof(int32_t));
            out_idx += 32;
            continue;
        }
        if (SIMD_LIKELY(out_idx + 32 <= n)) {
            // Fully branchless 4 x 8-lane AVX2 vpermd compaction
            const uint8_t m0 = static_cast<uint8_t>(mask & 0xFFu);
            const uint8_t m1 = static_cast<uint8_t>((mask >> 8) & 0xFFu);
            const uint8_t m2 = static_cast<uint8_t>((mask >> 16) & 0xFFu);
            const uint8_t m3 = static_cast<uint8_t>((mask >> 24) & 0xFFu);

            __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
            __m256i c0 = _mm256_permutevar8x32_epi32(v0, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m0])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), c0);
            out_idx += kCompactLut8.count[m0];

            __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8));
            __m256i c1 = _mm256_permutevar8x32_epi32(v1, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m1])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), c1);
            out_idx += kCompactLut8.count[m1];

            __m256i v2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 16));
            __m256i c2 = _mm256_permutevar8x32_epi32(v2, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m2])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), c2);
            out_idx += kCompactLut8.count[m2];

            __m256i v3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 24));
            __m256i c3 = _mm256_permutevar8x32_epi32(v3, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m3])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), c3);
            out_idx += kCompactLut8.count[m3];
        } else {
            uint32_t sub = mask;
            const int32_t* base = data + i;
            while (sub) {
                out[out_idx++] = base[ctz32(sub)];
                sub &= (sub - 1);
            }
        }
    }
#elif SIMD_HAS_SSE42
    const __m128i zero = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i f = _mm_loadu_si128(reinterpret_cast<const __m128i*>(filter + i));
        uint32_t mask = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(f, zero)));
        if (mask == 0u) continue;
        if (mask == 0xFFFFu) {
            std::memcpy(out + out_idx, data + i, 16 * sizeof(int32_t));
            out_idx += 16;
            continue;
        }
        const int32_t* base = data + i;
        while (mask) {
            out[out_idx++] = base[ctz32(mask)];
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint16_t mask = neon_bytes16_to_bits16(filter + i);
        if (mask == 0u) continue;
        if (mask == 0xFFFFu) {
            std::memcpy(out + out_idx, data + i, 16 * sizeof(int32_t));
            out_idx += 16;
            continue;
        }
        uint32_t sub = mask;
        const int32_t* base = data + i;
        while (sub) {
            out[out_idx++] = base[ctz32(sub)];
            sub &= (sub - 1);
        }
    }
#endif
    for (; i < n; ++i) {
        if (filter[i]) out[out_idx++] = data[i];
    }
    return out_idx;
}

// --- 2.2 Fused Predicate Filter (data[i] > threshold) ---
SIMD_NO_AUTOVEC_FN
size_t filter_gt_i32_scalar(const int32_t* data, size_t n, int32_t threshold, int32_t* out) {
    size_t out_idx = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (data[i] > threshold) {
            out[out_idx++] = data[i];
        }
    }
    return out_idx;
}

size_t filter_gt_i32_clickhouse(const int32_t* data, size_t n, int32_t threshold, int32_t* out) {
    size_t out_idx = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i vth = _mm256_set1_epi32(threshold);
    for (; i + 64 <= n; i += 64) {
        uint64_t mask = 0;
        for (int c = 0; c < 8; ++c) {
            __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + c * 8));
            uint64_t m8 = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v, vth))));
            mask |= (m8 << (c * 8));
        }
        if (mask == 0ULL) continue;
        if (mask == ~0ULL) {
            std::memcpy(out + out_idx, data + i, 64 * sizeof(int32_t));
            out_idx += 64;
            continue;
        }
        const int32_t* base = data + i;
        while (mask) {
            out[out_idx++] = base[ctz64(mask)];
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const int32x4_t vth = vdupq_n_s32(threshold);
    static constexpr uint32_t kBitW[4] = {1u, 2u, 4u, 8u};
    const uint32x4_t bit_w = vld1q_u32(kBitW);
    for (; i + 16 <= n; i += 16) {
        uint32_t m0 = vaddvq_u32(vandq_u32(vcgtq_s32(vld1q_s32(data + i), vth), bit_w));
        uint32_t m1 = vaddvq_u32(vandq_u32(vcgtq_s32(vld1q_s32(data + i + 4), vth), bit_w));
        uint32_t m2 = vaddvq_u32(vandq_u32(vcgtq_s32(vld1q_s32(data + i + 8), vth), bit_w));
        uint32_t m3 = vaddvq_u32(vandq_u32(vcgtq_s32(vld1q_s32(data + i + 12), vth), bit_w));
        uint32_t mask = m0 | (m1 << 4) | (m2 << 8) | (m3 << 12);
        if (mask == 0u) continue;
        if (mask == 0xFFFFu) {
            std::memcpy(out + out_idx, data + i, 16 * sizeof(int32_t));
            out_idx += 16;
            continue;
        }
        const int32_t* base = data + i;
        while (mask) {
            out[out_idx++] = base[ctz32(mask)];
            mask &= (mask - 1);
        }
    }
#endif
    for (; i < n; ++i) {
        if (data[i] > threshold) out[out_idx++] = data[i];
    }
    return out_idx;
}

size_t filter_gt_i32_doris_lut(const int32_t* data, size_t n, int32_t threshold, int32_t* out) {
    size_t out_idx = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i vth = _mm256_set1_epi32(threshold);
    for (; i + 32 <= n; i += 32) {
        __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8));
        __m256i v2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 16));
        __m256i v3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 24));

        const uint8_t m0 = static_cast<uint8_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v0, vth))));
        const uint8_t m1 = static_cast<uint8_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v1, vth))));
        const uint8_t m2 = static_cast<uint8_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v2, vth))));
        const uint8_t m3 = static_cast<uint8_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpgt_epi32(v3, vth))));

        uint32_t mask = static_cast<uint32_t>(m0) | (static_cast<uint32_t>(m1) << 8) |
                        (static_cast<uint32_t>(m2) << 16) | (static_cast<uint32_t>(m3) << 24);
        if (mask == 0u) continue;
        if (mask == 0xFFFFFFFFu) {
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), v0);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx + 8), v1);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx + 16), v2);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx + 24), v3);
            out_idx += 32;
            continue;
        }
        if (SIMD_LIKELY(out_idx + 32 <= n)) {
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx),
                                _mm256_permutevar8x32_epi32(v0, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m0]))));
            out_idx += kCompactLut8.count[m0];

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx),
                                _mm256_permutevar8x32_epi32(v1, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m1]))));
            out_idx += kCompactLut8.count[m1];

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx),
                                _mm256_permutevar8x32_epi32(v2, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m2]))));
            out_idx += kCompactLut8.count[m2];

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx),
                                _mm256_permutevar8x32_epi32(v3, _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm32[m3]))));
            out_idx += kCompactLut8.count[m3];
        } else {
            const int32_t* base = data + i;
            while (mask) {
                out[out_idx++] = base[ctz32(mask)];
                mask &= (mask - 1);
            }
        }
    }
#else
    return filter_gt_i32_clickhouse(data, n, threshold, out);
#endif
    for (; i < n; ++i) {
        if (data[i] > threshold) out[out_idx++] = data[i];
    }
    return out_idx;
}

// --- 2.3 Take / Gather (int32_t & int64_t) ---
SIMD_NO_AUTOVEC_FN
void take_i32_scalar(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out) {
    for (size_t i = 0; i < n_indices; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = table[indices[i]];
    }
}

SIMD_NO_AUTOVEC_FN
void take_i32_prefetch(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out) {
    constexpr size_t kPrefetchDist = 16;
    size_t i = 0;
    for (; i + kPrefetchDist < n_indices; ++i) {
        SIMD_PREFETCH_R(table + indices[i + kPrefetchDist]);
        out[i] = table[indices[i]];
    }
    for (; i < n_indices; ++i) {
        out[i] = table[indices[i]];
    }
}

void take_i32_gather_simd(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const int* base = reinterpret_cast<const int*>(table);
    for (; i + 16 <= n_indices; i += 16) {
        __m256i idx0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(indices + i));
        __m256i idx1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(indices + i + 8));
        __m256i v0 = _mm256_i32gather_epi32(base, idx0, 4);
        __m256i v1 = _mm256_i32gather_epi32(base, idx1, 4);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 8), v1);
    }
    for (; i + 8 <= n_indices; i += 8) {
        __m256i idx = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(indices + i));
        __m256i v = _mm256_i32gather_epi32(base, idx, 4);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v);
    }
#elif SIMD_HAS_NEON
    // ARM64 NEON lacks hardware gather; emulate 4-wide vector pack + prefetch
    constexpr size_t kPrefetchDist = 16;
    for (; i + 4 <= n_indices; i += 4) {
        if (i + kPrefetchDist + 3 < n_indices) {
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist]);
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist + 1]);
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist + 2]);
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist + 3]);
        }
        int32x4_t v = vdupq_n_s32(table[indices[i]]);
        v = vsetq_lane_s32(table[indices[i + 1]], v, 1);
        v = vsetq_lane_s32(table[indices[i + 2]], v, 2);
        v = vsetq_lane_s32(table[indices[i + 3]], v, 3);
        vst1q_s32(out + i, v);
    }
#else
    take_i32_prefetch(table, indices, n_indices, out);
    return;
#endif
    for (; i < n_indices; ++i) {
        out[i] = table[indices[i]];
    }
}

SIMD_NO_AUTOVEC_FN
void take_i64_scalar(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out) {
    for (size_t i = 0; i < n_indices; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = table[indices[i]];
    }
}

SIMD_NO_AUTOVEC_FN
void take_i64_prefetch(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out) {
    constexpr size_t kPrefetchDist = 16;
    size_t i = 0;
    for (; i + kPrefetchDist < n_indices; ++i) {
        SIMD_PREFETCH_R(table + indices[i + kPrefetchDist]);
        out[i] = table[indices[i]];
    }
    for (; i < n_indices; ++i) {
        out[i] = table[indices[i]];
    }
}

void take_i64_gather_simd(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const long long* base = reinterpret_cast<const long long*>(table);
    for (; i + 8 <= n_indices; i += 8) {
        __m128i idx0 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(indices + i));
        __m128i idx1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(indices + i + 4));
        __m256i v0 = _mm256_i32gather_epi64(base, idx0, 8);
        __m256i v1 = _mm256_i32gather_epi64(base, idx1, 8);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 4), v1);
    }
    for (; i + 4 <= n_indices; i += 4) {
        __m128i idx = _mm_loadu_si128(reinterpret_cast<const __m128i*>(indices + i));
        __m256i v = _mm256_i32gather_epi64(base, idx, 8);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v);
    }
#elif SIMD_HAS_NEON
    constexpr size_t kPrefetchDist = 16;
    for (; i + 2 <= n_indices; i += 2) {
        if (i + kPrefetchDist + 1 < n_indices) {
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist]);
            SIMD_PREFETCH_R(table + indices[i + kPrefetchDist + 1]);
        }
        int64x2_t v = vdupq_n_s64(table[indices[i]]);
        v = vsetq_lane_s64(table[indices[i + 1]], v, 1);
        vst1q_s64(out + i, v);
    }
#else
    take_i64_prefetch(table, indices, n_indices, out);
    return;
#endif
    for (; i < n_indices; ++i) {
        out[i] = table[indices[i]];
    }
}

// --- 2.4 SelectionVector (uint8_t filter -> uint32_t indices) ---
SIMD_NO_AUTOVEC_FN
size_t selection_vector_scalar(const uint8_t* filter, size_t n, uint32_t* out_indices) {
    size_t count = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (filter[i]) {
            out_indices[count++] = static_cast<uint32_t>(i);
        }
    }
    return count;
}

size_t selection_vector_doris_lut(const uint8_t* filter, size_t n, uint32_t* out_indices) {
    size_t count = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    const __m256i step8 = _mm256_set1_epi32(8);
    for (; i + 32 <= n; i += 32) {
        __m256i f = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(filter + i));
        uint32_t mask = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(f, zero)));
        if (mask == 0u) continue;
        if (SIMD_LIKELY(count + 32 <= n)) {
            __m256i vbase = _mm256_set1_epi32(static_cast<int32_t>(i));
            const uint8_t m0 = static_cast<uint8_t>(mask & 0xFFu);
            const uint8_t m1 = static_cast<uint8_t>((mask >> 8) & 0xFFu);
            const uint8_t m2 = static_cast<uint8_t>((mask >> 16) & 0xFFu);
            const uint8_t m3 = static_cast<uint8_t>((mask >> 24) & 0xFFu);

            __m256i off0 = _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(kCompactLut8.perm8[m0])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + count), _mm256_add_epi32(vbase, off0));
            count += kCompactLut8.count[m0];
            vbase = _mm256_add_epi32(vbase, step8);

            __m256i off1 = _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(kCompactLut8.perm8[m1])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + count), _mm256_add_epi32(vbase, off1));
            count += kCompactLut8.count[m1];
            vbase = _mm256_add_epi32(vbase, step8);

            __m256i off2 = _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(kCompactLut8.perm8[m2])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + count), _mm256_add_epi32(vbase, off2));
            count += kCompactLut8.count[m2];
            vbase = _mm256_add_epi32(vbase, step8);

            __m256i off3 = _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(kCompactLut8.perm8[m3])));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + count), _mm256_add_epi32(vbase, off3));
            count += kCompactLut8.count[m3];
        } else {
            uint32_t sub = mask;
            const uint32_t base = static_cast<uint32_t>(i);
            while (sub) {
                out_indices[count++] = base + static_cast<uint32_t>(ctz32(sub));
                sub &= (sub - 1);
            }
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint16_t mask = neon_bytes16_to_bits16(filter + i);
        if (mask == 0u) continue;
        if (SIMD_LIKELY(count + 16 <= n)) {
            const uint8_t m0 = static_cast<uint8_t>(mask & 0xFFu);
            const uint8_t m1 = static_cast<uint8_t>((mask >> 8) & 0xFFu);

            uint16x8_t w0 = vmovl_u8(vld1_u8(kCompactLut8.perm8[m0]));
            uint32x4_t b0 = vdupq_n_u32(static_cast<uint32_t>(i));
            vst1q_u32(out_indices + count, vaddq_u32(b0, vmovl_u16(vget_low_u16(w0))));
            vst1q_u32(out_indices + count + 4, vaddq_u32(b0, vmovl_u16(vget_high_u16(w0))));
            count += kCompactLut8.count[m0];

            uint16x8_t w1 = vmovl_u8(vld1_u8(kCompactLut8.perm8[m1]));
            uint32x4_t b1 = vdupq_n_u32(static_cast<uint32_t>(i + 8));
            vst1q_u32(out_indices + count, vaddq_u32(b1, vmovl_u16(vget_low_u16(w1))));
            vst1q_u32(out_indices + count + 4, vaddq_u32(b1, vmovl_u16(vget_high_u16(w1))));
            count += kCompactLut8.count[m1];
        } else {
            uint32_t sub = mask;
            const uint32_t base = static_cast<uint32_t>(i);
            while (sub) {
                out_indices[count++] = base + static_cast<uint32_t>(ctz32(sub));
                sub &= (sub - 1);
            }
        }
    }
#else
    return selection_vector_tzcnt(filter, n, out_indices);
#endif
    for (; i < n; ++i) {
        if (filter[i]) out_indices[count++] = static_cast<uint32_t>(i);
    }
    return count;
}

size_t selection_vector_tzcnt(const uint8_t* filter, size_t n, uint32_t* out_indices) {
    size_t count = 0;
    size_t i = 0;
    for (; i + 64 <= n; i += 64) {
        uint64_t mask = bytes64_mask_to_bits64_mask(filter + i);
        if (mask == 0ULL) continue;
        const uint32_t base = static_cast<uint32_t>(i);
        while (mask) {
            out_indices[count++] = base + static_cast<uint32_t>(ctz64(mask));
            mask &= (mask - 1);
        }
    }
    for (; i < n; ++i) {
        if (filter[i]) out_indices[count++] = static_cast<uint32_t>(i);
    }
    return count;
}

// ============================================================================
// Category 3: Bitmap Operations (AND/OR, popcount, bit<->byte, bit->index)
// ============================================================================

// --- 3.1 Bitmap AND & OR ---
SIMD_NO_AUTOVEC_FN
void bitmap_and_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t i = 0;
    for (; i + 8 <= n_bytes; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t wa, wb;
        std::memcpy(&wa, a + i, 8);
        std::memcpy(&wb, b + i, 8);
        uint64_t wr = wa & wb;
        std::memcpy(out + i, &wr, 8);
    }
    for (; i < n_bytes; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = static_cast<uint8_t>(a[i] & b[i]);
    }
}

void bitmap_and_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 128 <= n_bytes; i += 128) {
        __m256i r0 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i)),
                                      _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i)));
        __m256i r1 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 32)),
                                      _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 32)));
        __m256i r2 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 64)),
                                      _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 64)));
        __m256i r3 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 96)),
                                      _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 96)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), r0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 32), r1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 64), r2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 96), r3);
    }
    for (; i + 32 <= n_bytes; i += 32) {
        __m256i r = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i)),
                                     _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), r);
    }
#elif SIMD_HAS_SSE42
    for (; i + 64 <= n_bytes; i += 64) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i),
                         _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)),
                                       _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 16),
                         _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 16)),
                                       _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 16))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 32),
                         _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 32)),
                                       _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 32))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 48),
                         _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 48)),
                                       _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 48))));
    }
    for (; i + 16 <= n_bytes; i += 16) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i),
                         _mm_and_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)),
                                       _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
    }
#elif SIMD_HAS_NEON
    for (; i + 64 <= n_bytes; i += 64) {
        vst1q_u8(out + i, vandq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
        vst1q_u8(out + i + 16, vandq_u8(vld1q_u8(a + i + 16), vld1q_u8(b + i + 16)));
        vst1q_u8(out + i + 32, vandq_u8(vld1q_u8(a + i + 32), vld1q_u8(b + i + 32)));
        vst1q_u8(out + i + 48, vandq_u8(vld1q_u8(a + i + 48), vld1q_u8(b + i + 48)));
    }
    for (; i + 16 <= n_bytes; i += 16) {
        vst1q_u8(out + i, vandq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
    }
#endif
    for (; i < n_bytes; ++i) {
        out[i] = static_cast<uint8_t>(a[i] & b[i]);
    }
}

SIMD_NO_AUTOVEC_FN
void bitmap_or_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t i = 0;
    for (; i + 8 <= n_bytes; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t wa, wb;
        std::memcpy(&wa, a + i, 8);
        std::memcpy(&wb, b + i, 8);
        uint64_t wr = wa | wb;
        std::memcpy(out + i, &wr, 8);
    }
    for (; i < n_bytes; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = static_cast<uint8_t>(a[i] | b[i]);
    }
}

void bitmap_or_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 128 <= n_bytes; i += 128) {
        __m256i r0 = _mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i)),
                                     _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i)));
        __m256i r1 = _mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 32)),
                                     _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 32)));
        __m256i r2 = _mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 64)),
                                     _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 64)));
        __m256i r3 = _mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i + 96)),
                                     _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i + 96)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), r0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 32), r1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 64), r2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 96), r3);
    }
    for (; i + 32 <= n_bytes; i += 32) {
        __m256i r = _mm256_or_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i)),
                                    _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), r);
    }
#elif SIMD_HAS_SSE42
    for (; i + 64 <= n_bytes; i += 64) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i),
                         _mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)),
                                      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 16),
                         _mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 16)),
                                      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 16))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 32),
                         _mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 32)),
                                      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 32))));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i + 48),
                         _mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 48)),
                                      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 48))));
    }
    for (; i + 16 <= n_bytes; i += 16) {
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + i),
                         _mm_or_si128(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)),
                                      _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
    }
#elif SIMD_HAS_NEON
    for (; i + 64 <= n_bytes; i += 64) {
        vst1q_u8(out + i, vorrq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
        vst1q_u8(out + i + 16, vorrq_u8(vld1q_u8(a + i + 16), vld1q_u8(b + i + 16)));
        vst1q_u8(out + i + 32, vorrq_u8(vld1q_u8(a + i + 32), vld1q_u8(b + i + 32)));
        vst1q_u8(out + i + 48, vorrq_u8(vld1q_u8(a + i + 48), vld1q_u8(b + i + 48)));
    }
    for (; i + 16 <= n_bytes; i += 16) {
        vst1q_u8(out + i, vorrq_u8(vld1q_u8(a + i), vld1q_u8(b + i)));
    }
#endif
    for (; i < n_bytes; ++i) {
        out[i] = static_cast<uint8_t>(a[i] | b[i]);
    }
}

// --- 3.2 Popcount ---
SIMD_NO_AUTOVEC_FN
size_t popcount_scalar_lut(const uint8_t* data, size_t n_bytes) {
    size_t total = 0;
    for (size_t i = 0; i < n_bytes; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b = data[i];
        total += kPopcnt4[b & 0x0Fu] + kPopcnt4[b >> 4];
    }
    return total;
}

size_t popcount_hw_u64(const uint8_t* data, size_t n_bytes) {
    size_t c0 = 0, c1 = 0, c2 = 0, c3 = 0;
    size_t i = 0;
    // 4-way unrolled HW popcnt64 breaks Intel Haswell/Skylake false-dependency chain on popcnt
    for (; i + 32 <= n_bytes; i += 32) {
        uint64_t w0, w1, w2, w3;
        std::memcpy(&w0, data + i, 8);
        std::memcpy(&w1, data + i + 8, 8);
        std::memcpy(&w2, data + i + 16, 8);
        std::memcpy(&w3, data + i + 24, 8);
        c0 += static_cast<size_t>(popcount64(w0));
        c1 += static_cast<size_t>(popcount64(w1));
        c2 += static_cast<size_t>(popcount64(w2));
        c3 += static_cast<size_t>(popcount64(w3));
    }
    size_t total = c0 + c1 + c2 + c3;
    for (; i + 8 <= n_bytes; i += 8) {
        uint64_t w;
        std::memcpy(&w, data + i, 8);
        total += static_cast<size_t>(popcount64(w));
    }
    for (; i < n_bytes; ++i) {
        total += static_cast<size_t>(popcount32(data[i]));
    }
    return total;
}

size_t popcount_simd(const uint8_t* data, size_t n_bytes) {
    size_t total = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Muła's AVX2 vpshufb lookup-table popcount (4-way unrolled, 128B/step, 7 steps -> max 224 <= 255)
    const __m256i lut = _mm256_setr_epi8(
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4);
    const __m256i low_mask = _mm256_set1_epi8(0x0F);
    const __m256i zero = _mm256_setzero_si256();
    __m256i acc_sad = zero;

    auto popcnt_vec = [&](__m256i v) -> __m256i {
        __m256i lo = _mm256_and_si256(v, low_mask);
        __m256i hi = _mm256_and_si256(_mm256_srli_epi16(v, 4), low_mask);
        return _mm256_add_epi8(_mm256_shuffle_epi8(lut, lo), _mm256_shuffle_epi8(lut, hi));
    };

    while (i + 128 <= n_bytes) {
        __m256i local = zero;
        for (int inner = 0; inner < 7 && i + 128 <= n_bytes; ++inner, i += 128) {
            __m256i c0 = popcnt_vec(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)));
            __m256i c1 = popcnt_vec(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 32)));
            __m256i c2 = popcnt_vec(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 64)));
            __m256i c3 = popcnt_vec(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 96)));
            local = _mm256_add_epi8(local, _mm256_add_epi8(_mm256_add_epi8(c0, c1), _mm256_add_epi8(c2, c3)));
        }
        acc_sad = _mm256_add_epi64(acc_sad, _mm256_sad_epu8(local, zero));
    }
    if (i + 32 <= n_bytes) {
        __m256i local = zero;
        for (; i + 32 <= n_bytes; i += 32) {
            local = _mm256_add_epi8(local, popcnt_vec(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i))));
        }
        acc_sad = _mm256_add_epi64(acc_sad, _mm256_sad_epu8(local, zero));
    }
    alignas(32) uint64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), acc_sad);
    total = static_cast<size_t>(tmp[0] + tmp[1] + tmp[2] + tmp[3]);
#elif SIMD_HAS_SSE42
    const __m128i lut = _mm_setr_epi8(0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4);
    const __m128i low_mask = _mm_set1_epi8(0x0F);
    const __m128i zero = _mm_setzero_si128();
    __m128i acc_sad = zero;
    auto popcnt_vec = [&](__m128i v) -> __m128i {
        __m128i lo = _mm_and_si128(v, low_mask);
        __m128i hi = _mm_and_si128(_mm_srli_epi16(v, 4), low_mask);
        return _mm_add_epi8(_mm_shuffle_epi8(lut, lo), _mm_shuffle_epi8(lut, hi));
    };
    while (i + 64 <= n_bytes) {
        __m128i local = zero;
        for (int inner = 0; inner < 7 && i + 64 <= n_bytes; ++inner, i += 64) {
            __m128i c0 = popcnt_vec(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i)));
            __m128i c1 = popcnt_vec(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 16)));
            __m128i c2 = popcnt_vec(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 32)));
            __m128i c3 = popcnt_vec(_mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 48)));
            local = _mm_add_epi8(local, _mm_add_epi8(_mm_add_epi8(c0, c1), _mm_add_epi8(c2, c3)));
        }
        acc_sad = _mm_add_epi64(acc_sad, _mm_sad_epu8(local, zero));
    }
    alignas(16) uint64_t tmp[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(tmp), acc_sad);
    total = static_cast<size_t>(tmp[0] + tmp[1]);
#elif SIMD_HAS_NEON
    uint64x2_t acc64 = vdupq_n_u64(0);
    while (i + 64 <= n_bytes) {
        uint8x16_t local = vdupq_n_u8(0);
        for (int inner = 0; inner < 7 && i + 64 <= n_bytes; ++inner, i += 64) {
            uint8x16_t c0 = vcntq_u8(vld1q_u8(data + i));
            uint8x16_t c1 = vcntq_u8(vld1q_u8(data + i + 16));
            uint8x16_t c2 = vcntq_u8(vld1q_u8(data + i + 32));
            uint8x16_t c3 = vcntq_u8(vld1q_u8(data + i + 48));
            local = vaddq_u8(local, vaddq_u8(vaddq_u8(c0, c1), vaddq_u8(c2, c3)));
        }
        acc64 = vpadalq_u32(acc64, vpaddlq_u16(vpaddlq_u8(local)));
    }
    if (i + 16 <= n_bytes) {
        uint8x16_t local = vdupq_n_u8(0);
        for (; i + 16 <= n_bytes; i += 16) {
            local = vaddq_u8(local, vcntq_u8(vld1q_u8(data + i)));
        }
        acc64 = vpadalq_u32(acc64, vpaddlq_u16(vpaddlq_u8(local)));
    }
    total = static_cast<size_t>(vaddvq_u64(acc64));
#endif
    for (; i < n_bytes; ++i) {
        total += static_cast<size_t>(popcount32(data[i]));
    }
    return total;
}

// --- 3.3 bytes_to_bits & bits_to_bytes ---
SIMD_NO_AUTOVEC_FN
void bytes_to_bits_scalar(const uint8_t* bytes, size_t n, uint8_t* out_bits) {
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b = 0;
        if (bytes[i + 0]) b |= 0x01u;
        if (bytes[i + 1]) b |= 0x02u;
        if (bytes[i + 2]) b |= 0x04u;
        if (bytes[i + 3]) b |= 0x08u;
        if (bytes[i + 4]) b |= 0x10u;
        if (bytes[i + 5]) b |= 0x20u;
        if (bytes[i + 6]) b |= 0x40u;
        if (bytes[i + 7]) b |= 0x80u;
        out_bits[i >> 3] = b;
    }
    if (i < n) {
        uint8_t b = 0;
        for (size_t k = 0; i + k < n; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            if (bytes[i + k]) b |= static_cast<uint8_t>(1u << k);
        }
        out_bits[i >> 3] = b;
    }
}

void bytes_to_bits_simd(const uint8_t* bytes, size_t n, uint8_t* out_bits) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    for (; i + 64 <= n; i += 64) {
        __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes + i));
        __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes + i + 32));
        uint32_t m0 = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v0, zero)));
        uint32_t m1 = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v1, zero)));
        uint64_t m64 = static_cast<uint64_t>(m0) | (static_cast<uint64_t>(m1) << 32);
        std::memcpy(out_bits + (i >> 3), &m64, 8);
    }
    for (; i + 32 <= n; i += 32) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(bytes + i));
        uint32_t m = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v, zero)));
        std::memcpy(out_bits + (i >> 3), &m, 4);
    }
#elif SIMD_HAS_SSE42
    const __m128i zero = _mm_setzero_si128();
    for (; i + 16 <= n; i += 16) {
        __m128i v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(bytes + i));
        uint16_t m = static_cast<uint16_t>(~_mm_movemask_epi8(_mm_cmpeq_epi8(v, zero)));
        std::memcpy(out_bits + (i >> 3), &m, 2);
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint16_t m = neon_bytes16_to_bits16(bytes + i);
        std::memcpy(out_bits + (i >> 3), &m, 2);
    }
#endif
    for (; i + 8 <= n; i += 8) {
        uint8_t b = 0;
        for (size_t k = 0; k < 8; ++k) {
            if (bytes[i + k]) b |= static_cast<uint8_t>(1u << k);
        }
        out_bits[i >> 3] = b;
    }
    if (i < n) {
        uint8_t b = 0;
        for (size_t k = 0; i + k < n; ++k) {
            if (bytes[i + k]) b |= static_cast<uint8_t>(1u << k);
        }
        out_bits[i >> 3] = b;
    }
}

SIMD_NO_AUTOVEC_FN
void bits_to_bytes_scalar(const uint8_t* bits, size_t n, uint8_t* out_bytes) {
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b = bits[i >> 3];
        out_bytes[i + 0] = static_cast<uint8_t>((b >> 0) & 1u);
        out_bytes[i + 1] = static_cast<uint8_t>((b >> 1) & 1u);
        out_bytes[i + 2] = static_cast<uint8_t>((b >> 2) & 1u);
        out_bytes[i + 3] = static_cast<uint8_t>((b >> 3) & 1u);
        out_bytes[i + 4] = static_cast<uint8_t>((b >> 4) & 1u);
        out_bytes[i + 5] = static_cast<uint8_t>((b >> 5) & 1u);
        out_bytes[i + 6] = static_cast<uint8_t>((b >> 6) & 1u);
        out_bytes[i + 7] = static_cast<uint8_t>((b >> 7) & 1u);
    }
    for (; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out_bytes[i] = static_cast<uint8_t>((bits[i >> 3] >> (i & 7)) & 1u);
    }
}

void bits_to_bytes_simd(const uint8_t* bits, size_t n, uint8_t* out_bytes) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Arrow util_avx2 / Doris / ClickHouse style: broadcast 32 bits, shuffle byte per 8-lane group,
    // test against power-of-2 bit masks, normalize to {0, 1}.
    const __m256i shuf = _mm256_setr_epi8(
        0, 0, 0, 0, 0, 0, 0, 0,  1, 1, 1, 1, 1, 1, 1, 1,
        2, 2, 2, 2, 2, 2, 2, 2,  3, 3, 3, 3, 3, 3, 3, 3);
    const __m256i bit_mask = _mm256_setr_epi8(
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80),
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80),
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80),
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80));
    const __m256i ones = _mm256_set1_epi8(1);

    for (; i + 64 <= n; i += 64) {
        uint32_t w0, w1;
        std::memcpy(&w0, bits + (i >> 3), 4);
        std::memcpy(&w1, bits + (i >> 3) + 4, 4);

        __m256i b0 = _mm256_shuffle_epi8(_mm256_set1_epi32(static_cast<int32_t>(w0)), shuf);
        __m256i b1 = _mm256_shuffle_epi8(_mm256_set1_epi32(static_cast<int32_t>(w1)), shuf);

        __m256i r0 = _mm256_and_si256(_mm256_cmpeq_epi8(_mm256_and_si256(b0, bit_mask), bit_mask), ones);
        __m256i r1 = _mm256_and_si256(_mm256_cmpeq_epi8(_mm256_and_si256(b1, bit_mask), bit_mask), ones);

        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_bytes + i), r0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_bytes + i + 32), r1);
    }
    for (; i + 32 <= n; i += 32) {
        uint32_t w;
        std::memcpy(&w, bits + (i >> 3), 4);
        __m256i b = _mm256_shuffle_epi8(_mm256_set1_epi32(static_cast<int32_t>(w)), shuf);
        __m256i r = _mm256_and_si256(_mm256_cmpeq_epi8(_mm256_and_si256(b, bit_mask), bit_mask), ones);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_bytes + i), r);
    }
#elif SIMD_HAS_SSE42
    const __m128i shuf = _mm_setr_epi8(0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1);
    const __m128i bit_mask = _mm_setr_epi8(
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80),
        1, 2, 4, 8, 16, 32, 64, static_cast<char>(0x80));
    const __m128i ones = _mm_set1_epi8(1);
    for (; i + 16 <= n; i += 16) {
        uint16_t w;
        std::memcpy(&w, bits + (i >> 3), 2);
        __m128i b = _mm_shuffle_epi8(_mm_set1_epi16(static_cast<short>(w)), shuf);
        __m128i r = _mm_and_si128(_mm_cmpeq_epi8(_mm_and_si128(b, bit_mask), bit_mask), ones);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out_bytes + i), r);
    }
#elif SIMD_HAS_NEON
    static const uint8_t kBitPos[16] = {
        1, 2, 4, 8, 16, 32, 64, 128,
        1, 2, 4, 8, 16, 32, 64, 128
    };
    const uint8x16_t bit_mask = vld1q_u8(kBitPos);
    const uint8x16_t ones = vdupq_n_u8(1);
    for (; i + 16 <= n; i += 16) {
        uint8x16_t b = vcombine_u8(vdup_n_u8(bits[i >> 3]), vdup_n_u8(bits[(i >> 3) + 1]));
        uint8x16_t r = vandq_u8(vtstq_u8(b, bit_mask), ones);
        vst1q_u8(out_bytes + i, r);
    }
#endif
    for (; i < n; ++i) {
        out_bytes[i] = static_cast<uint8_t>((bits[i >> 3] >> (i & 7)) & 1u);
    }
}

// --- 3.4 bits_to_indexes (bit -> uint32_t index expansion) ---
SIMD_NO_AUTOVEC_FN
size_t bits_to_indexes_scalar(const uint8_t* bits, size_t n_bits, uint32_t* out_indices) {
    size_t cnt = 0;
    for (size_t i = 0; i < n_bits; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if ((bits[i >> 3] >> (i & 7)) & 1u) {
            out_indices[cnt++] = static_cast<uint32_t>(i);
        }
    }
    return cnt;
}

size_t bits_to_indexes_tzcnt(const uint8_t* bits, size_t n_bits, uint32_t* out_indices) {
    size_t cnt = 0;
    size_t i = 0;
    for (; i + 64 <= n_bits; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        const uint32_t base = static_cast<uint32_t>(i);
        while (word) {
            out_indices[cnt++] = base + static_cast<uint32_t>(ctz64(word));
            word &= (word - 1);
        }
    }
    for (; i < n_bits; ++i) {
        if ((bits[i >> 3] >> (i & 7)) & 1u) {
            out_indices[cnt++] = static_cast<uint32_t>(i);
        }
    }
    return cnt;
}

size_t bits_to_indexes_simd(const uint8_t* bits, size_t n_bits, uint32_t* out_indices) {
    size_t cnt = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    // AVX2 2 KB byte-LUT expansion (vpmovzxbd + vpaddd + unaligned store), branchless per 64-bit word
    const __m256i step8 = _mm256_set1_epi32(8);
    for (; i + 64 <= n_bits; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        if (SIMD_LIKELY(cnt + 64 <= n_bits)) {
            __m256i vbase = _mm256_set1_epi32(static_cast<int32_t>(i));
            uint64_t w = word;
            for (int b = 0; b < 8; ++b, w >>= 8) {
                uint8_t m = static_cast<uint8_t>(w & 0xFFu);
                __m256i off = _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(kCompactLut8.perm8[m])));
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + cnt), _mm256_add_epi32(vbase, off));
                cnt += kCompactLut8.count[m];
                vbase = _mm256_add_epi32(vbase, step8);
            }
        } else {
            const uint32_t base = static_cast<uint32_t>(i);
            while (word) {
                out_indices[cnt++] = base + static_cast<uint32_t>(ctz64(word));
                word &= (word - 1);
            }
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 64 <= n_bits; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        if (SIMD_LIKELY(cnt + 64 <= n_bits)) {
            uint64_t w = word;
            for (int b = 0; b < 8; ++b, w >>= 8) {
                uint8_t m = static_cast<uint8_t>(w & 0xFFu);
                uint16x8_t w16 = vmovl_u8(vld1_u8(kCompactLut8.perm8[m]));
                uint32x4_t vbase = vdupq_n_u32(static_cast<uint32_t>(i + static_cast<size_t>(b) * 8));
                vst1q_u32(out_indices + cnt, vaddq_u32(vbase, vmovl_u16(vget_low_u16(w16))));
                vst1q_u32(out_indices + cnt + 4, vaddq_u32(vbase, vmovl_u16(vget_high_u16(w16))));
                cnt += kCompactLut8.count[m];
            }
        } else {
            const uint32_t base = static_cast<uint32_t>(i);
            while (word) {
                out_indices[cnt++] = base + static_cast<uint32_t>(ctz64(word));
                word &= (word - 1);
            }
        }
    }
#else
    return bits_to_indexes_tzcnt(bits, n_bits, out_indices);
#endif
    for (; i < n_bits; ++i) {
        if ((bits[i >> 3] >> (i & 7)) & 1u) {
            out_indices[cnt++] = static_cast<uint32_t>(i);
        }
    }
    return cnt;
}

size_t bits_to_indexes_bmi2(const uint8_t* bits, size_t n_bits, uint32_t* out_indices) {
#if SIMD_HAS_AVX2 && defined(__BMI2__)
    // Zero-LUT BMI2 PDEP+PEXT + AVX2 vpmovzxbd expansion:
    //   pdep(m, 0x0101..01) * 0xFF expands 8 bits into 8 byte-masks;
    //   pext(0x0706050403020100, mask) compresses active lane offsets into LSB bytes!
    size_t cnt = 0;
    size_t i = 0;
    const __m256i step8 = _mm256_set1_epi32(8);
    constexpr uint64_t kByteLowBits = 0x0101010101010101ULL;
    constexpr uint64_t kIdentity8 = 0x0706050403020100ULL;

    for (; i + 64 <= n_bits; i += 64) {
        uint64_t word = 0;
        std::memcpy(&word, bits + (i >> 3), 8);
        if (word == 0ULL) continue;
        if (SIMD_LIKELY(cnt + 64 <= n_bits)) {
            __m256i vbase = _mm256_set1_epi32(static_cast<int32_t>(i));
            uint64_t w = word;
            for (int b = 0; b < 8; ++b, w >>= 8) {
                uint64_t m = w & 0xFFULL;
                uint64_t byte_mask = _pdep_u64(m, kByteLowBits) * 0xFFULL;
                uint64_t packed_off = _pext_u64(kIdentity8, byte_mask);
                __m256i off = _mm256_cvtepu8_epi32(_mm_cvtsi64_si128(static_cast<int64_t>(packed_off)));
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + cnt), _mm256_add_epi32(vbase, off));
                cnt += static_cast<size_t>(popcount32(static_cast<uint32_t>(m)));
                vbase = _mm256_add_epi32(vbase, step8);
            }
        } else {
            const uint32_t base = static_cast<uint32_t>(i);
            while (word) {
                out_indices[cnt++] = base + static_cast<uint32_t>(ctz64(word));
                word &= (word - 1);
            }
        }
    }
    for (; i < n_bits; ++i) {
        if ((bits[i >> 3] >> (i & 7)) & 1u) {
            out_indices[cnt++] = static_cast<uint32_t>(i);
        }
    }
    return cnt;
#else
    return bits_to_indexes_simd(bits, n_bits, out_indices);
#endif
}

}  // namespace simd_bench::agg_filter_bitmap
