#include "simd_bench/sort_vector_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <utility>

namespace simd_bench::sort_vector {

namespace {

// ============================================================================
// Common Lookup Tables & Helpers
// ============================================================================

#if SIMD_HAS_AVX2
// 256-entry LUT for 8-lane 32-bit partition/compaction:
// Lanes [0 .. count[m]-1] hold indices where bit == 1 (left partition / matched).
// Lanes [count[m] .. 7]   hold indices where bit == 0 (right partition).
struct alignas(32) PartitionLut8 {
    int32_t perm[256][8]{};
    uint8_t count[256]{};

    constexpr PartitionLut8() {
        for (unsigned m = 0; m < 256; ++m) {
            uint8_t lo = 0;
            uint8_t hi = 0;
            for (unsigned b = 0; b < 8; ++b) {
                if (m & (1u << b)) {
                    perm[m][lo++] = static_cast<int32_t>(b);
                }
            }
            hi = lo;
            for (unsigned b = 0; b < 8; ++b) {
                if ((m & (1u << b)) == 0) {
                    perm[m][hi++] = static_cast<int32_t>(b);
                }
            }
            count[m] = lo;
        }
    }
};

inline constexpr PartitionLut8 kPartLut8;

// 16-entry LUT for 4-lane 64-bit partition via _mm256_permutevar8x32_epi32:
// Each 64-bit lane j maps to 32-bit lane pair (2*j, 2*j + 1).
struct alignas(32) PartitionLut4_64 {
    int32_t perm[16][8]{};
    uint8_t count[16]{};

    constexpr PartitionLut4_64() {
        for (unsigned m = 0; m < 16; ++m) {
            uint8_t lo = 0;
            for (unsigned b = 0; b < 4; ++b) {
                if (m & (1u << b)) {
                    perm[m][2 * lo]     = static_cast<int32_t>(2 * b);
                    perm[m][2 * lo + 1] = static_cast<int32_t>(2 * b + 1);
                    ++lo;
                }
            }
            uint8_t hi = lo;
            for (unsigned b = 0; b < 4; ++b) {
                if ((m & (1u << b)) == 0) {
                    perm[m][2 * hi]     = static_cast<int32_t>(2 * b);
                    perm[m][2 * hi + 1] = static_cast<int32_t>(2 * b + 1);
                    ++hi;
                }
            }
            count[m] = lo;
        }
    }
};

inline constexpr PartitionLut4_64 kPartLut4_64;

SIMD_ALWAYS_INLINE __m256 fmadd256_ps(__m256 a, __m256 b, __m256 c) {
#  if defined(__FMA__)
    return _mm256_fmadd_ps(a, b, c);
#  else
    return _mm256_add_ps(_mm256_mul_ps(a, b), c);
#  endif
}

SIMD_ALWAYS_INLINE float hsum256_ps(__m256 v) {
    __m128 lo = _mm256_castps256_ps128(v);
    __m128 hi = _mm256_extractf128_ps(v, 1);
    __m128 sum4 = _mm_add_ps(lo, hi);
    __m128 shuf = _mm_movehdup_ps(sum4);
    __m128 sum2 = _mm_add_ps(sum4, shuf);
    shuf = _mm_movehl_ps(shuf, sum2);
    return _mm_cvtss_f32(_mm_add_ss(sum2, shuf));
}

SIMD_ALWAYS_INLINE int32_t hsum256_epi32(__m256i v) {
    __m128i lo = _mm256_castsi256_si128(v);
    __m128i hi = _mm256_extracti128_si256(v, 1);
    __m128i sum4 = _mm_add_epi32(lo, hi);
    __m128i sum2 = _mm_add_epi32(sum4, _mm_shuffle_epi32(sum4, _MM_SHUFFLE(1, 0, 3, 2)));
    __m128i sum1 = _mm_add_epi32(sum2, _mm_shuffle_epi32(sum2, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_cvtsi128_si32(sum1);
}
#endif  // SIMD_HAS_AVX2

#if (SIMD_HAS_SSE42 && !SIMD_HAS_AVX2) || SIMD_HAS_NEON
// 16-entry byte-shuffle LUT for 4-lane 32-bit partition/compaction
// Used by SSE4.2 (_mm_shuffle_epi8) and ARM64 NEON (vqtbl1q_u8).
struct alignas(16) BytePartitionLut4_32 {
    uint8_t perm[16][16]{};
    uint8_t count[16]{};

    constexpr BytePartitionLut4_32() {
        for (unsigned m = 0; m < 16; ++m) {
            uint8_t lo = 0;
            for (unsigned b = 0; b < 4; ++b) {
                if (m & (1u << b)) {
                    for (unsigned k = 0; k < 4; ++k) {
                        perm[m][4 * lo + k] = static_cast<uint8_t>(4 * b + k);
                    }
                    ++lo;
                }
            }
            uint8_t hi = lo;
            for (unsigned b = 0; b < 4; ++b) {
                if ((m & (1u << b)) == 0) {
                    for (unsigned k = 0; k < 4; ++k) {
                        perm[m][4 * hi + k] = static_cast<uint8_t>(4 * b + k);
                    }
                    ++hi;
                }
            }
            count[m] = lo;
        }
    }
};

inline constexpr BytePartitionLut4_32 kBytePartLut4_32;
#endif

#if SIMD_HAS_SSE42 && !SIMD_HAS_AVX2
SIMD_ALWAYS_INLINE float hsum128_ps(__m128 v) {
    __m128 shuf = _mm_movehdup_ps(v);
    __m128 sum2 = _mm_add_ps(v, shuf);
    shuf = _mm_movehl_ps(shuf, sum2);
    return _mm_cvtss_f32(_mm_add_ss(sum2, shuf));
}

SIMD_ALWAYS_INLINE int32_t hsum128_epi32(__m128i v) {
    __m128i sum2 = _mm_add_epi32(v, _mm_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2)));
    __m128i sum1 = _mm_add_epi32(sum2, _mm_shuffle_epi32(sum2, _MM_SHUFFLE(2, 3, 0, 1)));
    return _mm_cvtsi128_si32(sum1);
}
#endif

// Guaranteed-branchless pointer selection to eliminate 50/50 branch mispredictions
// in vectorized Quicksort partition and Bitonic Merge inner loops.
template <typename T>
SIMD_ALWAYS_INLINE const T* select_ptr_branchless(bool cond, const T* a, const T* b) {
#if defined(__x86_64__) && (defined(__GNUC__) || defined(__clang__))
    const T* res = b;
    asm("testb %1, %1; cmovneq %2, %0" : "+r"(res) : "r"(cond), "r"(a) : "cc");
    return res;
#else
    uintptr_t mask = -static_cast<uintptr_t>(cond);
    return reinterpret_cast<const T*>((reinterpret_cast<uintptr_t>(a) & mask) |
                                      (reinterpret_cast<uintptr_t>(b) & ~mask));
#endif
}

// Portable integer floor(log2(n)) for Introsort depth budget
inline int ilog2(size_t n) {
    int lg = 0;
    while (n > 1) {
        n >>= 1;
        ++lg;
    }
    return lg;
}

template <typename T>
SIMD_ALWAYS_INLINE T median3(T a, T b, T c) {
    if (a > b) std::swap(a, b);
    if (b > c) std::swap(b, c);
    if (a > b) std::swap(a, b);
    return b;
}

// Tukey's ninther (median of 9 evenly spaced samples) for balanced pivots
template <typename T>
SIMD_ALWAYS_INLINE T median9(const T* data, size_t n) {
    const size_t step = n / 8;
    T m0 = median3(data[0], data[step], data[2 * step]);
    T m1 = median3(data[3 * step], data[4 * step], data[5 * step]);
    T m2 = median3(data[6 * step], data[7 * step], data[n - 1]);
    return median3(m0, m1, m2);
}

template <typename T>
inline void insertion_sort_scalar(T* data, size_t n) {
    for (size_t i = 1; i < n; ++i) {
        T key = data[i];
        size_t j = i;
        while (j > 0 && data[j - 1] > key) {
            data[j] = data[j - 1];
            --j;
        }
        data[j] = key;
    }
}

template <typename T>
inline void heapsort_fallback(T* data, size_t n) {
    std::make_heap(data, data + n);
    std::sort_heap(data, data + n);
}

// ============================================================================
// Category 7.1 & 7.2 Internals: Bitonic Sorting & Merge Networks
// ============================================================================

#if SIMD_HAS_AVX2

// 8-element in-register AVX2 Bitonic Sorting Network for int32_t (6 stages)
SIMD_ALWAYS_INLINE __m256i sort8_i32_avx2(__m256i v) {
    __m256i s, mn, mx;
    // Stage 1: pairs (0,1)A (2,3)D (4,5)A (6,7)D
    s  = _mm256_shuffle_epi32(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0x66);

    // Stage 2a: stride 2 -> [0..3] asc, [4..7] desc
    s  = _mm256_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2));
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0x3C);

    // Stage 2b: stride 1 -> [0..3] asc, [4..7] desc
    s  = _mm256_shuffle_epi32(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0x5A);

    // Stage 3a: stride 4 -> all ascending
    s  = _mm256_permute2x128_si256(v, v, 0x01);
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0xF0);

    // Stage 3b: stride 2 -> all ascending
    s  = _mm256_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2));
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0xCC);

    // Stage 3c: stride 1 -> all ascending
    s  = _mm256_shuffle_epi32(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_epi32(v, s);
    mx = _mm256_max_epi32(v, s);
    v  = _mm256_blend_epi32(mn, mx, 0xAA);
    return v;
}

// 8+8 -> 16 in-register AVX2 Bitonic Merge Network for two sorted ascending int32x8 vectors.
// Outputs: `a` = lowest 8 sorted elements, `b` = highest 8 sorted elements.
SIMD_ALWAYS_INLINE void bitonic_merge_8x8_i32_avx2(__m256i& a, __m256i& b, __m256i rev_idx) {
    __m256i b_rev = _mm256_permutevar8x32_epi32(b, rev_idx);
    __m256i lo = _mm256_min_epi32(a, b_rev);
    __m256i hi = _mm256_max_epi32(a, b_rev);

    // Interleaved 3-stage bitonic merge on lo and hi for ILP
    __m256i lo_s = _mm256_permute2x128_si256(lo, lo, 0x01);
    __m256i hi_s = _mm256_permute2x128_si256(hi, hi, 0x01);
    lo = _mm256_blend_epi32(_mm256_min_epi32(lo, lo_s), _mm256_max_epi32(lo, lo_s), 0xF0);
    hi = _mm256_blend_epi32(_mm256_min_epi32(hi, hi_s), _mm256_max_epi32(hi, hi_s), 0xF0);

    lo_s = _mm256_shuffle_epi32(lo, _MM_SHUFFLE(1, 0, 3, 2));
    hi_s = _mm256_shuffle_epi32(hi, _MM_SHUFFLE(1, 0, 3, 2));
    lo = _mm256_blend_epi32(_mm256_min_epi32(lo, lo_s), _mm256_max_epi32(lo, lo_s), 0xCC);
    hi = _mm256_blend_epi32(_mm256_min_epi32(hi, hi_s), _mm256_max_epi32(hi, hi_s), 0xCC);

    lo_s = _mm256_shuffle_epi32(lo, _MM_SHUFFLE(2, 3, 0, 1));
    hi_s = _mm256_shuffle_epi32(hi, _MM_SHUFFLE(2, 3, 0, 1));
    lo = _mm256_blend_epi32(_mm256_min_epi32(lo, lo_s), _mm256_max_epi32(lo, lo_s), 0xAA);
    hi = _mm256_blend_epi32(_mm256_min_epi32(hi, hi_s), _mm256_max_epi32(hi, hi_s), 0xAA);

    a = lo;
    b = hi;
}

inline void sort_small_i32_avx2(int32_t* data, size_t n) {
    if (n <= 1) return;
    if (n == 2) {
        int32_t a = data[0], b = data[1];
        data[0] = (a < b) ? a : b;
        data[1] = (a < b) ? b : a;
        return;
    }
    if (n == 8) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data));
        v = sort8_i32_avx2(v);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), v);
        return;
    }
    if (n < 8) {
        alignas(32) int32_t buf[8];
        for (size_t i = 0; i < n; ++i) buf[i] = data[i];
        for (size_t i = n; i < 8; ++i) buf[i] = std::numeric_limits<int32_t>::max();
        __m256i v = sort8_i32_avx2(_mm256_load_si256(reinterpret_cast<const __m256i*>(buf)));
        _mm256_store_si256(reinterpret_cast<__m256i*>(buf), v);
        std::memcpy(data, buf, n * sizeof(int32_t));
        return;
    }
    const __m256i rev_idx = _mm256_setr_epi32(7, 6, 5, 4, 3, 2, 1, 0);
    if (n == 16) {
        __m256i a = sort8_i32_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)));
        __m256i b = sort8_i32_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + 8)));
        bitonic_merge_8x8_i32_avx2(a, b, rev_idx);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), a);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data + 8), b);
        return;
    }
    // 9 <= n <= 15
    alignas(32) int32_t buf[8];
    const size_t tail = n - 8;
    for (size_t i = 0; i < tail; ++i) buf[i] = data[8 + i];
    for (size_t i = tail; i < 8; ++i) buf[i] = std::numeric_limits<int32_t>::max();
    __m256i a = sort8_i32_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)));
    __m256i b = sort8_i32_avx2(_mm256_load_si256(reinterpret_cast<const __m256i*>(buf)));
    bitonic_merge_8x8_i32_avx2(a, b, rev_idx);
    _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), a);
    _mm256_store_si256(reinterpret_cast<__m256i*>(buf), b);
    std::memcpy(data + 8, buf, tail * sizeof(int32_t));
}

// 8-element in-register AVX2 Bitonic Sorting Network for float (6 stages)
SIMD_ALWAYS_INLINE __m256 sort8_f32_avx2(__m256 v) {
    __m256 s, mn, mx;
    s  = _mm256_permute_ps(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0x66);

    s  = _mm256_permute_ps(v, _MM_SHUFFLE(1, 0, 3, 2));
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0x3C);

    s  = _mm256_permute_ps(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0x5A);

    s  = _mm256_permute2f128_ps(v, v, 0x01);
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0xF0);

    s  = _mm256_permute_ps(v, _MM_SHUFFLE(1, 0, 3, 2));
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0xCC);

    s  = _mm256_permute_ps(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm256_min_ps(v, s);
    mx = _mm256_max_ps(v, s);
    v  = _mm256_blend_ps(mn, mx, 0xAA);
    return v;
}

SIMD_ALWAYS_INLINE void bitonic_merge_8x8_f32_avx2(__m256& a, __m256& b, __m256i rev_idx) {
    __m256 b_rev = _mm256_permutevar8x32_ps(b, rev_idx);
    __m256 lo = _mm256_min_ps(a, b_rev);
    __m256 hi = _mm256_max_ps(a, b_rev);

    __m256 lo_s = _mm256_permute2f128_ps(lo, lo, 0x01);
    __m256 hi_s = _mm256_permute2f128_ps(hi, hi, 0x01);
    lo = _mm256_blend_ps(_mm256_min_ps(lo, lo_s), _mm256_max_ps(lo, lo_s), 0xF0);
    hi = _mm256_blend_ps(_mm256_min_ps(hi, hi_s), _mm256_max_ps(hi, hi_s), 0xF0);

    lo_s = _mm256_permute_ps(lo, _MM_SHUFFLE(1, 0, 3, 2));
    hi_s = _mm256_permute_ps(hi, _MM_SHUFFLE(1, 0, 3, 2));
    lo = _mm256_blend_ps(_mm256_min_ps(lo, lo_s), _mm256_max_ps(lo, lo_s), 0xCC);
    hi = _mm256_blend_ps(_mm256_min_ps(hi, hi_s), _mm256_max_ps(hi, hi_s), 0xCC);

    lo_s = _mm256_permute_ps(lo, _MM_SHUFFLE(2, 3, 0, 1));
    hi_s = _mm256_permute_ps(hi, _MM_SHUFFLE(2, 3, 0, 1));
    lo = _mm256_blend_ps(_mm256_min_ps(lo, lo_s), _mm256_max_ps(lo, lo_s), 0xAA);
    hi = _mm256_blend_ps(_mm256_min_ps(hi, hi_s), _mm256_max_ps(hi, hi_s), 0xAA);

    a = lo;
    b = hi;
}

inline void sort_small_f32_avx2(float* data, size_t n) {
    if (n <= 1) return;
    if (n == 2) {
        float a = data[0], b = data[1];
        data[0] = (a < b) ? a : b;
        data[1] = (a < b) ? b : a;
        return;
    }
    const float inf = std::numeric_limits<float>::infinity();
    if (n == 8) {
        __m256 v = sort8_f32_avx2(_mm256_loadu_ps(data));
        _mm256_storeu_ps(data, v);
        return;
    }
    if (n < 8) {
        alignas(32) float buf[8];
        for (size_t i = 0; i < n; ++i) buf[i] = data[i];
        for (size_t i = n; i < 8; ++i) buf[i] = inf;
        __m256 v = sort8_f32_avx2(_mm256_load_ps(buf));
        _mm256_store_ps(buf, v);
        std::memcpy(data, buf, n * sizeof(float));
        return;
    }
    const __m256i rev_idx = _mm256_setr_epi32(7, 6, 5, 4, 3, 2, 1, 0);
    if (n == 16) {
        __m256 a = sort8_f32_avx2(_mm256_loadu_ps(data));
        __m256 b = sort8_f32_avx2(_mm256_loadu_ps(data + 8));
        bitonic_merge_8x8_f32_avx2(a, b, rev_idx);
        _mm256_storeu_ps(data, a);
        _mm256_storeu_ps(data + 8, b);
        return;
    }
    alignas(32) float buf[8];
    const size_t tail = n - 8;
    for (size_t i = 0; i < tail; ++i) buf[i] = data[8 + i];
    for (size_t i = tail; i < 8; ++i) buf[i] = inf;
    __m256 a = sort8_f32_avx2(_mm256_loadu_ps(data));
    __m256 b = sort8_f32_avx2(_mm256_load_ps(buf));
    bitonic_merge_8x8_f32_avx2(a, b, rev_idx);
    _mm256_storeu_ps(data, a);
    _mm256_store_ps(buf, b);
    std::memcpy(data + 8, buf, tail * sizeof(float));
}

// 4-element & 8-element in-register AVX2 Bitonic Sorting Network for int64_t
// (AVX2 emulates 64-bit min/max via vpcmpgtq + vpblendvb)
SIMD_ALWAYS_INLINE void minmax_i64_avx2(__m256i a, __m256i b, __m256i& mn, __m256i& mx) {
    __m256i gt = _mm256_cmpgt_epi64(a, b);
    mn = _mm256_blendv_epi8(a, b, gt);
    mx = _mm256_blendv_epi8(b, a, gt);
}

template <int Imm4>
SIMD_ALWAYS_INLINE __m256i blend_i64_avx2(__m256i mn, __m256i mx) {
    return _mm256_castpd_si256(_mm256_blend_pd(_mm256_castsi256_pd(mn), _mm256_castsi256_pd(mx), Imm4));
}

SIMD_ALWAYS_INLINE __m256i sort4_i64_avx2(__m256i v) {
    __m256i s, mn, mx;
    // Stage 1: (0,1)A (2,3)D
    s = _mm256_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2));
    minmax_i64_avx2(v, s, mn, mx);
    v = blend_i64_avx2<0x6>(mn, mx);

    // Stage 2a: stride 2 all ascending
    s = _mm256_permute2x128_si256(v, v, 0x01);
    minmax_i64_avx2(v, s, mn, mx);
    v = blend_i64_avx2<0xC>(mn, mx);

    // Stage 2b: stride 1 all ascending
    s = _mm256_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2));
    minmax_i64_avx2(v, s, mn, mx);
    v = blend_i64_avx2<0xA>(mn, mx);
    return v;
}

SIMD_ALWAYS_INLINE void bitonic_merge_4x4_i64_avx2(__m256i& a, __m256i& b) {
    __m256i b_rev = _mm256_permute4x64_epi64(b, _MM_SHUFFLE(0, 1, 2, 3));
    __m256i lo, hi;
    minmax_i64_avx2(a, b_rev, lo, hi);

    __m256i lo_s = _mm256_permute2x128_si256(lo, lo, 0x01);
    __m256i hi_s = _mm256_permute2x128_si256(hi, hi, 0x01);
    __m256i mn, mx;
    minmax_i64_avx2(lo, lo_s, mn, mx);
    lo = blend_i64_avx2<0xC>(mn, mx);
    minmax_i64_avx2(hi, hi_s, mn, mx);
    hi = blend_i64_avx2<0xC>(mn, mx);

    lo_s = _mm256_shuffle_epi32(lo, _MM_SHUFFLE(1, 0, 3, 2));
    hi_s = _mm256_shuffle_epi32(hi, _MM_SHUFFLE(1, 0, 3, 2));
    minmax_i64_avx2(lo, lo_s, mn, mx);
    lo = blend_i64_avx2<0xA>(mn, mx);
    minmax_i64_avx2(hi, hi_s, mn, mx);
    hi = blend_i64_avx2<0xA>(mn, mx);

    a = lo;
    b = hi;
}

inline void sort_small_i64_avx2(int64_t* data, size_t n) {
    if (n <= 1) return;
    if (n == 2) {
        int64_t a = data[0], b = data[1];
        data[0] = (a < b) ? a : b;
        data[1] = (a < b) ? b : a;
        return;
    }
    if (n == 4) {
        __m256i v = sort4_i64_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), v);
        return;
    }
    if (n < 4) {
        alignas(32) int64_t buf[4];
        for (size_t i = 0; i < n; ++i) buf[i] = data[i];
        for (size_t i = n; i < 4; ++i) buf[i] = std::numeric_limits<int64_t>::max();
        __m256i v = sort4_i64_avx2(_mm256_load_si256(reinterpret_cast<const __m256i*>(buf)));
        _mm256_store_si256(reinterpret_cast<__m256i*>(buf), v);
        std::memcpy(data, buf, n * sizeof(int64_t));
        return;
    }
    if (n == 8) {
        __m256i a = sort4_i64_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)));
        __m256i b = sort4_i64_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + 4)));
        bitonic_merge_4x4_i64_avx2(a, b);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), a);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(data + 4), b);
        return;
    }
    // 5 <= n <= 7
    alignas(32) int64_t buf[4];
    const size_t tail = n - 4;
    for (size_t i = 0; i < tail; ++i) buf[i] = data[4 + i];
    for (size_t i = tail; i < 4; ++i) buf[i] = std::numeric_limits<int64_t>::max();
    __m256i a = sort4_i64_avx2(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data)));
    __m256i b = sort4_i64_avx2(_mm256_load_si256(reinterpret_cast<const __m256i*>(buf)));
    bitonic_merge_4x4_i64_avx2(a, b);
    _mm256_storeu_si256(reinterpret_cast<__m256i*>(data), a);
    _mm256_store_si256(reinterpret_cast<__m256i*>(buf), b);
    std::memcpy(data + 4, buf, tail * sizeof(int64_t));
}

// ============================================================================
// Double-Pumped In-Place AVX2 Vectorized Partition (Zero Heap Allocation)
// ============================================================================
// Requires n >= 16 (2 * V, V = 8).
// Single _mm256_permutevar8x32_epi32 places < pivot in [0..k-1] and >= pivot in [k..7],
// writing both left and right partitions from the same permuted register.
template <bool Inclusive>
inline size_t partition_i32_avx2(int32_t* data, size_t n, int32_t pivot) {
    const __m256i vpivot = _mm256_set1_epi32(pivot);
    __m256i v_left  = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data));
    __m256i v_right = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + n - 8));

    int32_t* read_l  = data + 8;
    int32_t* read_r  = data + n - 8;
    int32_t* write_l = data;
    int32_t* write_r = data + n;

    auto partition_vec = [&](__m256i v) {
        uint32_t mask;
        if constexpr (!Inclusive) {
            __m256i cmp = _mm256_cmpgt_epi32(vpivot, v);
            mask = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(cmp)));
        } else {
            __m256i cmp = _mm256_cmpgt_epi32(v, vpivot);
            mask = (~static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(cmp)))) & 0xFFu;
        }
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut8.perm[mask]));
        __m256i p = _mm256_permutevar8x32_epi32(v, perm);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_l), p);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_r - 8), p);
        size_t k = kPartLut8.count[mask];
        write_l += k;
        write_r -= (8 - k);
    };

    while (read_r - read_l >= 8) {
        // Speculative branch allows OOO CPU to overlap next vector load with current vpermd/store
        const int32_t* src;
        if ((read_l - write_l) <= (write_r - read_r)) {
            src = read_l;
            read_l += 8;
        } else {
            read_r -= 8;
            src = read_r;
        }
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src));
        partition_vec(v);
    }

    // Drain remaining rem < 8 elements (prevent compiler turning tiny copy into vzeroupper+memcpy@PLT)
    const size_t rem = static_cast<size_t>(read_r - read_l);
    int32_t rem_buf[8];
    for (size_t i = 0; i < rem; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        rem_buf[i] = read_l[i];
    }
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) {
            *write_l++ = rem_buf[i];
        } else {
            *--write_r = rem_buf[i];
        }
    }

    // Now write_r - write_l == 16; drain v_left (disjoint 8 + 8 stores)
    partition_vec(v_left);

    // Now write_r - write_l == 8; single store places both halves of v_right into exact final positions
    {
        uint32_t mask;
        if constexpr (!Inclusive) {
            __m256i cmp = _mm256_cmpgt_epi32(vpivot, v_right);
            mask = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(cmp)));
        } else {
            __m256i cmp = _mm256_cmpgt_epi32(v_right, vpivot);
            mask = (~static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(cmp)))) & 0xFFu;
        }
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut8.perm[mask]));
        __m256i p = _mm256_permutevar8x32_epi32(v_right, perm);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_l), p);
        write_l += kPartLut8.count[mask];
    }

    return static_cast<size_t>(write_l - data);
}

template <bool Inclusive>
inline size_t partition_f32_avx2(float* data, size_t n, float pivot) {
    const __m256 vpivot = _mm256_set1_ps(pivot);
    __m256 v_left  = _mm256_loadu_ps(data);
    __m256 v_right = _mm256_loadu_ps(data + n - 8);

    float* read_l  = data + 8;
    float* read_r  = data + n - 8;
    float* write_l = data;
    float* write_r = data + n;

    auto partition_vec = [&](__m256 v) {
        __m256 cmp = Inclusive ? _mm256_cmp_ps(v, vpivot, _CMP_LE_OQ)
                               : _mm256_cmp_ps(v, vpivot, _CMP_LT_OQ);
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_ps(cmp));
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut8.perm[mask]));
        __m256 p = _mm256_permutevar8x32_ps(v, perm);
        _mm256_storeu_ps(write_l, p);
        _mm256_storeu_ps(write_r - 8, p);
        size_t k = kPartLut8.count[mask];
        write_l += k;
        write_r -= (8 - k);
    };

    while (read_r - read_l >= 8) {
        const float* src;
        if ((read_l - write_l) <= (write_r - read_r)) {
            src = read_l;
            read_l += 8;
        } else {
            read_r -= 8;
            src = read_r;
        }
        __m256 v = _mm256_loadu_ps(src);
        partition_vec(v);
    }

    const size_t rem = static_cast<size_t>(read_r - read_l);
    float rem_buf[8];
    for (size_t i = 0; i < rem; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        rem_buf[i] = read_l[i];
    }
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) {
            *write_l++ = rem_buf[i];
        } else {
            *--write_r = rem_buf[i];
        }
    }

    partition_vec(v_left);

    {
        __m256 cmp = Inclusive ? _mm256_cmp_ps(v_right, vpivot, _CMP_LE_OQ)
                               : _mm256_cmp_ps(v_right, vpivot, _CMP_LT_OQ);
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_ps(cmp));
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut8.perm[mask]));
        __m256 p = _mm256_permutevar8x32_ps(v_right, perm);
        _mm256_storeu_ps(write_l, p);
        write_l += kPartLut8.count[mask];
    }

    return static_cast<size_t>(write_l - data);
}

// Requires n >= 8 (2 * V, V = 4).
template <bool Inclusive>
inline size_t partition_i64_avx2(int64_t* data, size_t n, int64_t pivot) {
    const __m256i vpivot = _mm256_set1_epi64x(pivot);
    __m256i v_left  = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data));
    __m256i v_right = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + n - 4));

    int64_t* read_l  = data + 4;
    int64_t* read_r  = data + n - 4;
    int64_t* write_l = data;
    int64_t* write_r = data + n;

    auto partition_vec = [&](__m256i v) {
        uint32_t mask;
        if constexpr (!Inclusive) {
            __m256i cmp = _mm256_cmpgt_epi64(vpivot, v);
            mask = static_cast<uint32_t>(_mm256_movemask_pd(_mm256_castsi256_pd(cmp)));
        } else {
            __m256i cmp = _mm256_cmpgt_epi64(v, vpivot);
            mask = (~static_cast<uint32_t>(_mm256_movemask_pd(_mm256_castsi256_pd(cmp)))) & 0xFu;
        }
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut4_64.perm[mask]));
        __m256i p = _mm256_permutevar8x32_epi32(v, perm);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_l), p);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_r - 4), p);
        size_t k = kPartLut4_64.count[mask];
        write_l += k;
        write_r -= (4 - k);
    };

    while (read_r - read_l >= 4) {
        const int64_t* src;
        if ((read_l - write_l) <= (write_r - read_r)) {
            src = read_l;
            read_l += 4;
        } else {
            read_r -= 4;
            src = read_r;
        }
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src));
        partition_vec(v);
    }

    const size_t rem = static_cast<size_t>(read_r - read_l);
    int64_t rem_buf[4];
    for (size_t i = 0; i < rem; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        rem_buf[i] = read_l[i];
    }
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) {
            *write_l++ = rem_buf[i];
        } else {
            *--write_r = rem_buf[i];
        }
    }

    partition_vec(v_left);

    {
        uint32_t mask;
        if constexpr (!Inclusive) {
            __m256i cmp = _mm256_cmpgt_epi64(vpivot, v_right);
            mask = static_cast<uint32_t>(_mm256_movemask_pd(_mm256_castsi256_pd(cmp)));
        } else {
            __m256i cmp = _mm256_cmpgt_epi64(v_right, vpivot);
            mask = (~static_cast<uint32_t>(_mm256_movemask_pd(_mm256_castsi256_pd(cmp)))) & 0xFu;
        }
        __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut4_64.perm[mask]));
        __m256i p = _mm256_permutevar8x32_epi32(v_right, perm);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(write_l), p);
        write_l += kPartLut4_64.count[mask];
    }

    return static_cast<size_t>(write_l - data);
}

#elif SIMD_HAS_SSE42

// 4-element SSE4.2 Bitonic Sort & 4+4 -> 8 Bitonic Merge for int32_t
SIMD_ALWAYS_INLINE __m128i sort4_i32_sse(__m128i v) {
    __m128i s, mn, mx;
    s  = _mm_shuffle_epi32(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm_min_epi32(v, s);
    mx = _mm_max_epi32(v, s);
    v  = _mm_blend_epi16(mn, mx, 0x3C);

    s  = _mm_shuffle_epi32(v, _MM_SHUFFLE(1, 0, 3, 2));
    mn = _mm_min_epi32(v, s);
    mx = _mm_max_epi32(v, s);
    v  = _mm_blend_epi16(mn, mx, 0xF0);

    s  = _mm_shuffle_epi32(v, _MM_SHUFFLE(2, 3, 0, 1));
    mn = _mm_min_epi32(v, s);
    mx = _mm_max_epi32(v, s);
    v  = _mm_blend_epi16(mn, mx, 0xCC);
    return v;
}

SIMD_ALWAYS_INLINE void bitonic_merge_4x4_i32_sse(__m128i& a, __m128i& b) {
    __m128i b_rev = _mm_shuffle_epi32(b, _MM_SHUFFLE(0, 1, 2, 3));
    __m128i lo = _mm_min_epi32(a, b_rev);
    __m128i hi = _mm_max_epi32(a, b_rev);

    __m128i lo_s = _mm_shuffle_epi32(lo, _MM_SHUFFLE(1, 0, 3, 2));
    __m128i hi_s = _mm_shuffle_epi32(hi, _MM_SHUFFLE(1, 0, 3, 2));
    lo = _mm_blend_epi16(_mm_min_epi32(lo, lo_s), _mm_max_epi32(lo, lo_s), 0xF0);
    hi = _mm_blend_epi16(_mm_min_epi32(hi, hi_s), _mm_max_epi32(hi, hi_s), 0xF0);

    lo_s = _mm_shuffle_epi32(lo, _MM_SHUFFLE(2, 3, 0, 1));
    hi_s = _mm_shuffle_epi32(hi, _MM_SHUFFLE(2, 3, 0, 1));
    lo = _mm_blend_epi16(_mm_min_epi32(lo, lo_s), _mm_max_epi32(lo, lo_s), 0xCC);
    hi = _mm_blend_epi16(_mm_min_epi32(hi, hi_s), _mm_max_epi32(hi, hi_s), 0xCC);

    a = lo;
    b = hi;
}

template <bool Inclusive>
inline size_t partition_i32_sse(int32_t* data, size_t n, int32_t pivot) {
    const __m128i vpivot = _mm_set1_epi32(pivot);
    __m128i v_left  = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data));
    __m128i v_right = _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + n - 4));

    int32_t* read_l  = data + 4;
    int32_t* read_r  = data + n - 4;
    int32_t* write_l = data;
    int32_t* write_r = data + n;

    auto partition_vec = [&](__m128i v) {
        uint32_t mask;
        if constexpr (!Inclusive) {
            mask = static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(vpivot, v))));
        } else {
            mask = (~static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(v, vpivot))))) & 0xFu;
        }
        __m128i perm = _mm_load_si128(reinterpret_cast<const __m128i*>(kBytePartLut4_32.perm[mask]));
        __m128i p = _mm_shuffle_epi8(v, perm);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(write_l), p);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(write_r - 4), p);
        size_t k = kBytePartLut4_32.count[mask];
        write_l += k;
        write_r -= (4 - k);
    };

    while (read_r - read_l >= 4) {
        bool take_left = (read_l - write_l) <= (write_r - read_r);
        const int32_t* src = take_left ? read_l : (read_r - 4);
        read_l += take_left ? 4 : 0;
        read_r -= take_left ? 0 : 4;
        partition_vec(_mm_loadu_si128(reinterpret_cast<const __m128i*>(src)));
    }

    const size_t rem = static_cast<size_t>(read_r - read_l);
    int32_t rem_buf[4];
    for (size_t i = 0; i < rem; ++i) rem_buf[i] = read_l[i];
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) *write_l++ = rem_buf[i];
        else         *--write_r = rem_buf[i];
    }

    partition_vec(v_left);
    {
        uint32_t mask;
        if constexpr (!Inclusive) {
            mask = static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(vpivot, v_right))));
        } else {
            mask = (~static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(_mm_cmpgt_epi32(v_right, vpivot))))) & 0xFu;
        }
        __m128i perm = _mm_load_si128(reinterpret_cast<const __m128i*>(kBytePartLut4_32.perm[mask]));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(write_l), _mm_shuffle_epi8(v_right, perm));
        write_l += kBytePartLut4_32.count[mask];
    }
    return static_cast<size_t>(write_l - data);
}

#elif SIMD_HAS_NEON

// 4-element ARM64 NEON Bitonic Sort & 4+4 -> 8 Bitonic Merge for int32_t
SIMD_ALWAYS_INLINE int32x4_t sort4_i32_neon(int32x4_t v) {
    // Stage 1: (0,1)A (2,3)D
    int32x4_t s1 = vrev64q_s32(v);
    int32x4_t mn1 = vminq_s32(v, s1);
    int32x4_t mx1 = vmaxq_s32(v, s1);
    // lane 0=mn, 1=mx, 2=mx, 3=mn
    int32x2_t lo_pair = vtrn1_s32(vget_low_s32(mn1), vget_low_s32(mx1));
    int32x2_t hi_pair = vtrn1_s32(vget_high_s32(mx1), vget_high_s32(mn1));
    v = vcombine_s32(lo_pair, hi_pair);

    // Stage 2a: stride 2 all ascending
    int32x4_t s2 = vextq_s32(v, v, 2);
    int32x4_t mn2 = vminq_s32(v, s2);
    int32x4_t mx2 = vmaxq_s32(v, s2);
    v = vcombine_s32(vget_low_s32(mn2), vget_high_s32(mx2));

    // Stage 2b: stride 1 all ascending
    int32x4_t s3 = vrev64q_s32(v);
    int32x4_t mn3 = vminq_s32(v, s3);
    int32x4_t mx3 = vmaxq_s32(v, s3);
    return vtrn1q_s32(mn3, mx3);
}

SIMD_ALWAYS_INLINE void bitonic_merge_4x4_i32_neon(int32x4_t& a, int32x4_t& b) {
    int32x4_t b_rev = vrev64q_s32(b);
    b_rev = vextq_s32(b_rev, b_rev, 2);

    int32x4_t lo = vminq_s32(a, b_rev);
    int32x4_t hi = vmaxq_s32(a, b_rev);

    // Stride 2
    int32x4_t lo_s = vextq_s32(lo, lo, 2);
    int32x4_t hi_s = vextq_s32(hi, hi, 2);
    lo = vcombine_s32(vget_low_s32(vminq_s32(lo, lo_s)), vget_high_s32(vmaxq_s32(lo, lo_s)));
    hi = vcombine_s32(vget_low_s32(vminq_s32(hi, hi_s)), vget_high_s32(vmaxq_s32(hi, hi_s)));

    // Stride 1
    lo_s = vrev64q_s32(lo);
    hi_s = vrev64q_s32(hi);
    lo = vtrn1q_s32(vminq_s32(lo, lo_s), vmaxq_s32(lo, lo_s));
    hi = vtrn1q_s32(vminq_s32(hi, hi_s), vmaxq_s32(hi, hi_s));

    a = lo;
    b = hi;
}

SIMD_ALWAYS_INLINE float32x4_t sort4_f32_neon(float32x4_t v) {
    float32x4_t s1 = vrev64q_f32(v);
    float32x4_t mn1 = vminq_f32(v, s1);
    float32x4_t mx1 = vmaxq_f32(v, s1);
    float32x2_t lo_pair = vtrn1_f32(vget_low_f32(mn1), vget_low_f32(mx1));
    float32x2_t hi_pair = vtrn1_f32(vget_high_f32(mx1), vget_high_f32(mn1));
    v = vcombine_f32(lo_pair, hi_pair);

    float32x4_t s2 = vextq_f32(v, v, 2);
    float32x4_t mn2 = vminq_f32(v, s2);
    float32x4_t mx2 = vmaxq_f32(v, s2);
    v = vcombine_f32(vget_low_f32(mn2), vget_high_f32(mx2));

    float32x4_t s3 = vrev64q_f32(v);
    float32x4_t mn3 = vminq_f32(v, s3);
    float32x4_t mx3 = vmaxq_f32(v, s3);
    return vtrn1q_f32(mn3, mx3);
}

SIMD_ALWAYS_INLINE void bitonic_merge_4x4_f32_neon(float32x4_t& a, float32x4_t& b) {
    float32x4_t b_rev = vrev64q_f32(b);
    b_rev = vextq_f32(b_rev, b_rev, 2);

    float32x4_t lo = vminq_f32(a, b_rev);
    float32x4_t hi = vmaxq_f32(a, b_rev);

    float32x4_t lo_s = vextq_f32(lo, lo, 2);
    float32x4_t hi_s = vextq_f32(hi, hi, 2);
    lo = vcombine_f32(vget_low_f32(vminq_f32(lo, lo_s)), vget_high_f32(vmaxq_f32(lo, lo_s)));
    hi = vcombine_f32(vget_low_f32(vminq_f32(hi, hi_s)), vget_high_f32(vmaxq_f32(hi, hi_s)));

    lo_s = vrev64q_f32(lo);
    hi_s = vrev64q_f32(hi);
    lo = vtrn1q_f32(vminq_f32(lo, lo_s), vmaxq_f32(lo, lo_s));
    hi = vtrn1q_f32(vminq_f32(hi, hi_s), vmaxq_f32(hi, hi_s));

    a = lo;
    b = hi;
}

SIMD_ALWAYS_INLINE uint32_t neon_movemask_u32(uint32x4_t cmp) {
    static constexpr uint32_t kBits[4] = {1u, 2u, 4u, 8u};
    return vaddvq_u32(vandq_u32(cmp, vld1q_u32(kBits)));
}

template <bool Inclusive>
inline size_t partition_i32_neon(int32_t* data, size_t n, int32_t pivot) {
    const int32x4_t vpivot = vdupq_n_s32(pivot);
    int32x4_t v_left  = vld1q_s32(data);
    int32x4_t v_right = vld1q_s32(data + n - 4);

    int32_t* read_l  = data + 4;
    int32_t* read_r  = data + n - 4;
    int32_t* write_l = data;
    int32_t* write_r = data + n;

    auto partition_vec = [&](int32x4_t v) {
        uint32x4_t cmp = Inclusive ? vcleq_s32(v, vpivot) : vcltq_s32(v, vpivot);
        uint32_t mask = neon_movemask_u32(cmp);
        uint8x16_t perm = vld1q_u8(kBytePartLut4_32.perm[mask]);
        int32x4_t p = vreinterpretq_s32_u8(vqtbl1q_u8(vreinterpretq_u8_s32(v), perm));
        vst1q_s32(write_l, p);
        vst1q_s32(write_r - 4, p);
        size_t k = kBytePartLut4_32.count[mask];
        write_l += k;
        write_r -= (4 - k);
    };

    while (read_r - read_l >= 4) {
        bool take_left = (read_l - write_l) <= (write_r - read_r);
        const int32_t* src = take_left ? read_l : (read_r - 4);
        read_l += take_left ? 4 : 0;
        read_r -= take_left ? 0 : 4;
        partition_vec(vld1q_s32(src));
    }

    const size_t rem = static_cast<size_t>(read_r - read_l);
    int32_t rem_buf[4];
    for (size_t i = 0; i < rem; ++i) rem_buf[i] = read_l[i];
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) *write_l++ = rem_buf[i];
        else         *--write_r = rem_buf[i];
    }

    partition_vec(v_left);
    {
        uint32x4_t cmp = Inclusive ? vcleq_s32(v_right, vpivot) : vcltq_s32(v_right, vpivot);
        uint32_t mask = neon_movemask_u32(cmp);
        uint8x16_t perm = vld1q_u8(kBytePartLut4_32.perm[mask]);
        int32x4_t p = vreinterpretq_s32_u8(vqtbl1q_u8(vreinterpretq_u8_s32(v_right), perm));
        vst1q_s32(write_l, p);
        write_l += kBytePartLut4_32.count[mask];
    }
    return static_cast<size_t>(write_l - data);
}

template <bool Inclusive>
inline size_t partition_f32_neon(float* data, size_t n, float pivot) {
    const float32x4_t vpivot = vdupq_n_f32(pivot);
    float32x4_t v_left  = vld1q_f32(data);
    float32x4_t v_right = vld1q_f32(data + n - 4);

    float* read_l  = data + 4;
    float* read_r  = data + n - 4;
    float* write_l = data;
    float* write_r = data + n;

    auto partition_vec = [&](float32x4_t v) {
        uint32x4_t cmp = Inclusive ? vcleq_f32(v, vpivot) : vcltq_f32(v, vpivot);
        uint32_t mask = neon_movemask_u32(cmp);
        uint8x16_t perm = vld1q_u8(kBytePartLut4_32.perm[mask]);
        float32x4_t p = vreinterpretq_f32_u8(vqtbl1q_u8(vreinterpretq_u8_f32(v), perm));
        vst1q_f32(write_l, p);
        vst1q_f32(write_r - 4, p);
        size_t k = kBytePartLut4_32.count[mask];
        write_l += k;
        write_r -= (4 - k);
    };

    while (read_r - read_l >= 4) {
        bool take_left = (read_l - write_l) <= (write_r - read_r);
        const float* src = take_left ? read_l : (read_r - 4);
        read_l += take_left ? 4 : 0;
        read_r -= take_left ? 0 : 4;
        partition_vec(vld1q_f32(src));
    }

    const size_t rem = static_cast<size_t>(read_r - read_l);
    float rem_buf[4];
    for (size_t i = 0; i < rem; ++i) rem_buf[i] = read_l[i];
    for (size_t i = 0; i < rem; ++i) {
        bool go_left = Inclusive ? (rem_buf[i] <= pivot) : (rem_buf[i] < pivot);
        if (go_left) *write_l++ = rem_buf[i];
        else         *--write_r = rem_buf[i];
    }

    partition_vec(v_left);
    {
        uint32x4_t cmp = Inclusive ? vcleq_f32(v_right, vpivot) : vcltq_f32(v_right, vpivot);
        uint32_t mask = neon_movemask_u32(cmp);
        uint8x16_t perm = vld1q_u8(kBytePartLut4_32.perm[mask]);
        float32x4_t p = vreinterpretq_f32_u8(vqtbl1q_u8(vreinterpretq_u8_f32(v_right), perm));
        vst1q_f32(write_l, p);
        write_l += kBytePartLut4_32.count[mask];
    }
    return static_cast<size_t>(write_l - data);
}

#endif  // SIMD_HAS_AVX2 / SSE42 / NEON

// Portable scalar 2-way partition fallback (used for architectures without SIMD partition)
template <typename T, bool Inclusive>
inline size_t partition_scalar_fallback(T* data, size_t n, T pivot) {
    size_t i = 0;
    size_t j = n;
    while (i < j) {
        bool go_left = Inclusive ? (data[i] <= pivot) : (data[i] < pivot);
        if (go_left) {
            ++i;
        } else {
            --j;
            std::swap(data[i], data[j]);
        }
    }
    return i;
}

// Generic Vectorized Introsort driver (tail-call eliminated, O(log N) stack depth,
// O(N) duplicate stripping via known_min tracking, and heapsort worst-case fallback).
template <typename T, size_t SmallCutoff, typename SmallSortFn, typename PartLtFn, typename PartLeFn>
inline void simd_quicksort_impl(T* data, size_t n, int depth_limit, bool has_known_min, T known_min,
                                SmallSortFn&& small_sort, PartLtFn&& part_lt, PartLeFn&& part_le) {
    while (n > SmallCutoff) {
        if (depth_limit == 0) {
            heapsort_fallback(data, n);
            return;
        }
        --depth_limit;

        T pivot = median9(data, n);

        // If pivot equals the known lower bound from parent's right partition,
        // strip all elements == pivot in a single vectorized pass and skip them.
        if (has_known_min && pivot == known_min) {
            size_t eq_end = part_le(data, n, pivot);
            data += eq_end;
            n -= eq_end;
            has_known_min = false;
            continue;
        }

        size_t mid = part_lt(data, n, pivot);
        if (mid == 0) {
            // Pivot is the minimum element in this subarray; strip all equal elements.
            size_t eq_end = part_le(data, n, pivot);
            data += eq_end;
            n -= eq_end;
            has_known_min = false;
            continue;
        }
        if (mid == n) {
            // Defensive guard (cannot happen for finite pivot taken from data)
            heapsort_fallback(data, n);
            return;
        }

        // Recurse on smaller half, iterate on larger half for guaranteed O(log N) stack
        size_t left_n  = mid;
        size_t right_n = n - mid;
        if (left_n <= right_n) {
            simd_quicksort_impl<T, SmallCutoff>(data, left_n, depth_limit, has_known_min, known_min,
                                                small_sort, part_lt, part_le);
            data += mid;
            n = right_n;
            has_known_min = true;
            known_min = pivot;
        } else {
            simd_quicksort_impl<T, SmallCutoff>(data + mid, right_n, depth_limit, true, pivot,
                                                small_sort, part_lt, part_le);
            n = left_n;
            // has_known_min & known_min remain valid for left partition
        }
    }
    small_sort(data, n);
}

#if SIMD_HAS_AVX2 || SIMD_HAS_SSE42 || SIMD_HAS_NEON
// Fast scalar 2-way merge helper (used as tail drain for SIMD merge)
inline void merge_tail_fast(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out) {
    size_t ia = 0, ib = 0, io = 0;
    while (ia < na && ib < nb) {
        if (a[ia] <= b[ib]) {
            out[io++] = a[ia++];
        } else {
            out[io++] = b[ib++];
        }
    }
    if (ia < na) {
        std::memcpy(out + io, a + ia, (na - ia) * sizeof(int32_t));
    }
    if (ib < nb) {
        std::memcpy(out + io, b + ib, (nb - ib) * sizeof(int32_t));
    }
}
#endif

}  // namespace

// ============================================================================
// Category 7.1: Vectorized Quicksort Exports
// ============================================================================

void sort_i32_std(int32_t* data, size_t n) {
    std::sort(data, data + n);
}

void sort_i64_std(int64_t* data, size_t n) {
    std::sort(data, data + n);
}

void sort_f32_std(float* data, size_t n) {
    std::sort(data, data + n);
}

void sort_i32_simd(int32_t* data, size_t n) {
    if (n <= 1) return;
    int depth_limit = 2 * ilog2(n) + 2;
#if SIMD_HAS_AVX2
    simd_quicksort_impl<int32_t, 16>(
        data, n, depth_limit, false, int32_t{0},
        [](int32_t* p, size_t m) { sort_small_i32_avx2(p, m); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_avx2<false>(p, m, piv); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_avx2<true>(p, m, piv); });
#elif SIMD_HAS_SSE42
    simd_quicksort_impl<int32_t, 16>(
        data, n, depth_limit, false, int32_t{0},
        [](int32_t* p, size_t m) {
            if (m == 4) {
                _mm_storeu_si128(reinterpret_cast<__m128i*>(p),
                                 sort4_i32_sse(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p))));
            } else if (m == 8) {
                __m128i a = sort4_i32_sse(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p)));
                __m128i b = sort4_i32_sse(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + 4)));
                bitonic_merge_4x4_i32_sse(a, b);
                _mm_storeu_si128(reinterpret_cast<__m128i*>(p), a);
                _mm_storeu_si128(reinterpret_cast<__m128i*>(p + 4), b);
            } else {
                insertion_sort_scalar(p, m);
            }
        },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_sse<false>(p, m, piv); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_sse<true>(p, m, piv); });
#elif SIMD_HAS_NEON
    simd_quicksort_impl<int32_t, 16>(
        data, n, depth_limit, false, int32_t{0},
        [](int32_t* p, size_t m) {
            if (m == 4) {
                vst1q_s32(p, sort4_i32_neon(vld1q_s32(p)));
            } else if (m == 8) {
                int32x4_t a = sort4_i32_neon(vld1q_s32(p));
                int32x4_t b = sort4_i32_neon(vld1q_s32(p + 4));
                bitonic_merge_4x4_i32_neon(a, b);
                vst1q_s32(p, a);
                vst1q_s32(p + 4, b);
            } else {
                insertion_sort_scalar(p, m);
            }
        },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_neon<false>(p, m, piv); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_i32_neon<true>(p, m, piv); });
#else
    simd_quicksort_impl<int32_t, 16>(
        data, n, depth_limit, false, int32_t{0},
        [](int32_t* p, size_t m) { insertion_sort_scalar(p, m); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_scalar_fallback<int32_t, false>(p, m, piv); },
        [](int32_t* p, size_t m, int32_t piv) { return partition_scalar_fallback<int32_t, true>(p, m, piv); });
#endif
}

void sort_i64_simd(int64_t* data, size_t n) {
    if (n <= 1) return;
    int depth_limit = 2 * ilog2(n) + 2;
#if SIMD_HAS_AVX2
    simd_quicksort_impl<int64_t, 8>(
        data, n, depth_limit, false, int64_t{0},
        [](int64_t* p, size_t m) { sort_small_i64_avx2(p, m); },
        [](int64_t* p, size_t m, int64_t piv) { return partition_i64_avx2<false>(p, m, piv); },
        [](int64_t* p, size_t m, int64_t piv) { return partition_i64_avx2<true>(p, m, piv); });
#else
    simd_quicksort_impl<int64_t, 16>(
        data, n, depth_limit, false, int64_t{0},
        [](int64_t* p, size_t m) { insertion_sort_scalar(p, m); },
        [](int64_t* p, size_t m, int64_t piv) { return partition_scalar_fallback<int64_t, false>(p, m, piv); },
        [](int64_t* p, size_t m, int64_t piv) { return partition_scalar_fallback<int64_t, true>(p, m, piv); });
#endif
}

void sort_f32_simd(float* data, size_t n) {
    if (n <= 1) return;
    int depth_limit = 2 * ilog2(n) + 2;
#if SIMD_HAS_AVX2
    simd_quicksort_impl<float, 16>(
        data, n, depth_limit, false, 0.0f,
        [](float* p, size_t m) { sort_small_f32_avx2(p, m); },
        [](float* p, size_t m, float piv) { return partition_f32_avx2<false>(p, m, piv); },
        [](float* p, size_t m, float piv) { return partition_f32_avx2<true>(p, m, piv); });
#elif SIMD_HAS_NEON
    simd_quicksort_impl<float, 16>(
        data, n, depth_limit, false, 0.0f,
        [](float* p, size_t m) {
            if (m == 4) {
                vst1q_f32(p, sort4_f32_neon(vld1q_f32(p)));
            } else if (m == 8) {
                float32x4_t a = sort4_f32_neon(vld1q_f32(p));
                float32x4_t b = sort4_f32_neon(vld1q_f32(p + 4));
                bitonic_merge_4x4_f32_neon(a, b);
                vst1q_f32(p, a);
                vst1q_f32(p + 4, b);
            } else {
                insertion_sort_scalar(p, m);
            }
        },
        [](float* p, size_t m, float piv) { return partition_f32_neon<false>(p, m, piv); },
        [](float* p, size_t m, float piv) { return partition_f32_neon<true>(p, m, piv); });
#else
    simd_quicksort_impl<float, 16>(
        data, n, depth_limit, false, 0.0f,
        [](float* p, size_t m) { insertion_sort_scalar(p, m); },
        [](float* p, size_t m, float piv) { return partition_scalar_fallback<float, false>(p, m, piv); },
        [](float* p, size_t m, float piv) { return partition_scalar_fallback<float, true>(p, m, piv); });
#endif
}

// ============================================================================
// Category 7.2: Bitonic Merge Network (SIMD Merge, int32_t)
// ============================================================================

void merge_i32_std(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out) {
    std::merge(a, a + na, b, b + nb, out);
}

SIMD_NO_AUTOVEC_FN
void merge_i32_scalar(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out) {
    size_t ia = 0, ib = 0, io = 0;
    while (ia < na && ib < nb) {
        SIMD_NO_AUTOVEC_LOOP
        if (a[ia] <= b[ib]) {
            out[io++] = a[ia++];
        } else {
            out[io++] = b[ib++];
        }
    }
    while (ia < na) {
        SIMD_NO_AUTOVEC_LOOP
        out[io++] = a[ia++];
    }
    while (ib < nb) {
        SIMD_NO_AUTOVEC_LOOP
        out[io++] = b[ib++];
    }
}

void merge_i32_simd(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out) {
    if (na == 0) {
        if (nb > 0) std::memcpy(out, b, nb * sizeof(int32_t));
        return;
    }
    if (nb == 0) {
        std::memcpy(out, a, na * sizeof(int32_t));
        return;
    }

#if SIMD_HAS_AVX2
    if (na < 8 || nb < 8) {
        merge_tail_fast(a, na, b, nb, out);
        return;
    }
    const __m256i rev_idx = _mm256_setr_epi32(7, 6, 5, 4, 3, 2, 1, 0);
    __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a));
    __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b));
    size_t ia = 8, ib = 8, io = 0;

    bitonic_merge_8x8_i32_avx2(va, vb, rev_idx);
    _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + io), va);
    io += 8;

    while (ia + 8 <= na && ib + 8 <= nb) {
        const bool take_a = (a[ia] <= b[ib]);
        const int32_t* src = select_ptr_branchless(take_a, a + ia, b + ib);
        const size_t adv = static_cast<size_t>(take_a) * 8;
        ia += adv;
        ib += (8 - adv);
        va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src));
        bitonic_merge_8x8_i32_avx2(va, vb, rev_idx);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + io), va);
        io += 8;
    }

    // Drain carry register vb (8 sorted elements) + remaining elements of a and b
    alignas(32) int32_t carry[8];
    _mm256_store_si256(reinterpret_cast<__m256i*>(carry), vb);
    int32_t rem[16];
    if (ia + 8 > na) {
        const size_t rem_a = na - ia;
        merge_tail_fast(carry, 8, a + ia, rem_a, rem);
        merge_tail_fast(rem, 8 + rem_a, b + ib, nb - ib, out + io);
    } else {
        const size_t rem_b = nb - ib;
        merge_tail_fast(carry, 8, b + ib, rem_b, rem);
        merge_tail_fast(rem, 8 + rem_b, a + ia, na - ia, out + io);
    }
#elif SIMD_HAS_SSE42
    if (na < 4 || nb < 4) {
        merge_tail_fast(a, na, b, nb, out);
        return;
    }
    __m128i va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a));
    __m128i vb = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b));
    size_t ia = 4, ib = 4, io = 0;

    bitonic_merge_4x4_i32_sse(va, vb);
    _mm_storeu_si128(reinterpret_cast<__m128i*>(out + io), va);
    io += 4;

    while (ia + 4 <= na && ib + 4 <= nb) {
        if (a[ia] <= b[ib]) {
            va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + ia));
            ia += 4;
        } else {
            va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + ib));
            ib += 4;
        }
        bitonic_merge_4x4_i32_sse(va, vb);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + io), va);
        io += 4;
    }

    alignas(16) int32_t carry[4];
    _mm_store_si128(reinterpret_cast<__m128i*>(carry), vb);
    int32_t rem[8];
    if (ia + 4 > na) {
        const size_t rem_a = na - ia;
        merge_tail_fast(carry, 4, a + ia, rem_a, rem);
        merge_tail_fast(rem, 4 + rem_a, b + ib, nb - ib, out + io);
    } else {
        const size_t rem_b = nb - ib;
        merge_tail_fast(carry, 4, b + ib, rem_b, rem);
        merge_tail_fast(rem, 4 + rem_b, a + ia, na - ia, out + io);
    }
#elif SIMD_HAS_NEON
    if (na < 4 || nb < 4) {
        merge_tail_fast(a, na, b, nb, out);
        return;
    }
    int32x4_t va = vld1q_s32(a);
    int32x4_t vb = vld1q_s32(b);
    size_t ia = 4, ib = 4, io = 0;

    bitonic_merge_4x4_i32_neon(va, vb);
    vst1q_s32(out + io, va);
    io += 4;

    while (ia + 4 <= na && ib + 4 <= nb) {
        if (a[ia] <= b[ib]) {
            va = vld1q_s32(a + ia);
            ia += 4;
        } else {
            va = vld1q_s32(b + ib);
            ib += 4;
        }
        bitonic_merge_4x4_i32_neon(va, vb);
        vst1q_s32(out + io, va);
        io += 4;
    }

    alignas(16) int32_t carry[4];
    vst1q_s32(carry, vb);
    int32_t rem[8];
    if (ia + 4 > na) {
        const size_t rem_a = na - ia;
        merge_tail_fast(carry, 4, a + ia, rem_a, rem);
        merge_tail_fast(rem, 4 + rem_a, b + ib, nb - ib, out + io);
    } else {
        const size_t rem_b = nb - ib;
        merge_tail_fast(carry, 4, b + ib, rem_b, rem);
        merge_tail_fast(rem, 4 + rem_b, a + ia, na - ia, out + io);
    }
#else
    merge_i32_scalar(a, na, b, nb, out);
#endif
}

// ============================================================================
// Category 7.3: Sorted Set Intersection (uint32_t strictly increasing arrays)
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t intersect_u32_scalar(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out) {
    size_t ia = 0, ib = 0, out_idx = 0;
    while (ia < na && ib < nb) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t va = a[ia];
        uint32_t vb = b[ib];
        if (va == vb) {
            out[out_idx++] = va;
            ++ia;
            ++ib;
        } else if (va < vb) {
            ++ia;
        } else {
            ++ib;
        }
    }
    return out_idx;
}

// Exponential search (galloping) + branchless binary search for skewed intersections
size_t intersect_u32_galloping(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out) {
    if (na == 0 || nb == 0) return 0;
    if (na > nb) {
        std::swap(a, b);
        std::swap(na, nb);
    }
    size_t out_idx = 0;
    size_t ib = 0;

    for (size_t ia = 0; ia < na && ib < nb; ++ia) {
        const uint32_t target = a[ia];
        if (b[ib] < target) {
            // Exponential gallop to bracket target
            size_t step = 1;
            size_t lo = ib;
            size_t hi = ib + 1;
            while (hi < nb && b[hi] < target) {
                lo = hi;
                step <<= 1;
                hi = lo + step;
            }
            if (hi > nb) hi = nb;
            // Branchless binary search in [lo, hi) for first element >= target
            size_t len = hi - lo;
            while (len > 1) {
                size_t half = len >> 1;
                size_t mid = lo + half;
                lo = (b[mid] < target) ? mid : lo;
                len -= half;
            }
            ib = (lo < nb && b[lo] < target) ? (lo + 1) : lo;
        }
        if (ib < nb && b[ib] == target) {
            out[out_idx++] = target;
            ++ib;
        }
    }
    return out_idx;
}

// Lemire-style SIMD Intersection (AVX2 8-vs-8 / SSE4.2 4-vs-4 / NEON 4-vs-4)
size_t intersect_u32_simd(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out) {
    if (na == 0 || nb == 0) return 0;
    const size_t max_out = std::min(na, nb);
    size_t ia = 0, ib = 0, out_idx = 0;

#if SIMD_HAS_AVX2
    while (ia + 8 <= na && ib + 8 <= nb) {
        const uint32_t a_max = a[ia + 7];
        const uint32_t b_max = b[ib + 7];

        // Interval non-overlap fast skips (zero vector compares!)
        if (a_max < b[ib]) {
            ia += 8;
            continue;
        }
        if (b_max < a[ia]) {
            ib += 8;
            continue;
        }

        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + ia));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + ib));

        // 8-vs-8 all-pairs equality via 4 intra-lane rotations + cross-lane swap + 4 rotations
        __m256i vb1 = _mm256_shuffle_epi32(vb, _MM_SHUFFLE(0, 3, 2, 1));
        __m256i vb2 = _mm256_shuffle_epi32(vb, _MM_SHUFFLE(1, 0, 3, 2));
        __m256i vb3 = _mm256_shuffle_epi32(vb, _MM_SHUFFLE(2, 1, 0, 3));

        __m256i cmp0 = _mm256_or_si256(
            _mm256_or_si256(_mm256_cmpeq_epi32(va, vb),  _mm256_cmpeq_epi32(va, vb1)),
            _mm256_or_si256(_mm256_cmpeq_epi32(va, vb2), _mm256_cmpeq_epi32(va, vb3)));

        __m256i vbs  = _mm256_permute2x128_si256(vb, vb, 0x01);
        __m256i vbs1 = _mm256_shuffle_epi32(vbs, _MM_SHUFFLE(0, 3, 2, 1));
        __m256i vbs2 = _mm256_shuffle_epi32(vbs, _MM_SHUFFLE(1, 0, 3, 2));
        __m256i vbs3 = _mm256_shuffle_epi32(vbs, _MM_SHUFFLE(2, 1, 0, 3));

        __m256i cmp1 = _mm256_or_si256(
            _mm256_or_si256(_mm256_cmpeq_epi32(va, vbs),  _mm256_cmpeq_epi32(va, vbs1)),
            _mm256_or_si256(_mm256_cmpeq_epi32(va, vbs2), _mm256_cmpeq_epi32(va, vbs3)));

        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_or_si256(cmp0, cmp1))));
        if (mask != 0) {
            if (out_idx + 8 <= max_out) {
                __m256i perm = _mm256_load_si256(reinterpret_cast<const __m256i*>(kPartLut8.perm[mask]));
                __m256i compacted = _mm256_permutevar8x32_epi32(va, perm);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), compacted);
                out_idx += kPartLut8.count[mask];
            } else {
                uint32_t m = mask;
                while (m) {
                    int bit = ctz32(m);
                    out[out_idx++] = a[ia + static_cast<size_t>(bit)];
                    m &= (m - 1);
                }
            }
        }

        if (a_max == b_max) {
            ia += 8;
            ib += 8;
        } else if (a_max < b_max) {
            ia += 8;
        } else {
            ib += 8;
        }
    }
#elif SIMD_HAS_SSE42
    while (ia + 4 <= na && ib + 4 <= nb) {
        const uint32_t a_max = a[ia + 3];
        const uint32_t b_max = b[ib + 3];
        if (a_max < b[ib]) { ia += 4; continue; }
        if (b_max < a[ia]) { ib += 4; continue; }

        __m128i va  = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + ia));
        __m128i vb  = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + ib));
        __m128i vb1 = _mm_shuffle_epi32(vb, _MM_SHUFFLE(0, 3, 2, 1));
        __m128i vb2 = _mm_shuffle_epi32(vb, _MM_SHUFFLE(1, 0, 3, 2));
        __m128i vb3 = _mm_shuffle_epi32(vb, _MM_SHUFFLE(2, 1, 0, 3));

        __m128i cmp = _mm_or_si128(
            _mm_or_si128(_mm_cmpeq_epi32(va, vb),  _mm_cmpeq_epi32(va, vb1)),
            _mm_or_si128(_mm_cmpeq_epi32(va, vb2), _mm_cmpeq_epi32(va, vb3)));
        uint32_t mask = static_cast<uint32_t>(_mm_movemask_ps(_mm_castsi128_ps(cmp)));
        if (mask != 0) {
            if (out_idx + 4 <= max_out) {
                __m128i perm = _mm_load_si128(reinterpret_cast<const __m128i*>(kBytePartLut4_32.perm[mask]));
                _mm_storeu_si128(reinterpret_cast<__m128i*>(out + out_idx), _mm_shuffle_epi8(va, perm));
                out_idx += kBytePartLut4_32.count[mask];
            } else {
                uint32_t m = mask;
                while (m) {
                    int bit = ctz32(m);
                    out[out_idx++] = a[ia + static_cast<size_t>(bit)];
                    m &= (m - 1);
                }
            }
        }
        if (a_max == b_max) { ia += 4; ib += 4; }
        else if (a_max < b_max) { ia += 4; }
        else { ib += 4; }
    }
#elif SIMD_HAS_NEON
    while (ia + 4 <= na && ib + 4 <= nb) {
        const uint32_t a_max = a[ia + 3];
        const uint32_t b_max = b[ib + 3];
        if (a_max < b[ib]) { ia += 4; continue; }
        if (b_max < a[ia]) { ib += 4; continue; }

        uint32x4_t va  = vld1q_u32(a + ia);
        uint32x4_t vb  = vld1q_u32(b + ib);
        uint32x4_t vb1 = vextq_u32(vb, vb, 1);
        uint32x4_t vb2 = vextq_u32(vb, vb, 2);
        uint32x4_t vb3 = vextq_u32(vb, vb, 3);

        uint32x4_t cmp = vorrq_u32(
            vorrq_u32(vceqq_u32(va, vb),  vceqq_u32(va, vb1)),
            vorrq_u32(vceqq_u32(va, vb2), vceqq_u32(va, vb3)));
        uint32_t mask = neon_movemask_u32(cmp);
        if (mask != 0) {
            if (out_idx + 4 <= max_out) {
                uint8x16_t perm = vld1q_u8(kBytePartLut4_32.perm[mask]);
                uint32x4_t compacted = vreinterpretq_u32_u8(vqtbl1q_u8(vreinterpretq_u8_u32(va), perm));
                vst1q_u32(out + out_idx, compacted);
                out_idx += kBytePartLut4_32.count[mask];
            } else {
                uint32_t m = mask;
                while (m) {
                    int bit = ctz32(m);
                    out[out_idx++] = a[ia + static_cast<size_t>(bit)];
                    m &= (m - 1);
                }
            }
        }
        if (a_max == b_max) { ia += 4; ib += 4; }
        else if (a_max < b_max) { ia += 4; }
        else { ib += 4; }
    }
#else
    (void)max_out;
#endif

    // Scalar 2-pointer tail
    while (ia < na && ib < nb) {
        uint32_t va = a[ia];
        uint32_t vb = b[ib];
        if (va == vb) {
            out[out_idx++] = va;
            ++ia;
            ++ib;
        } else if (va < vb) {
            ++ia;
        } else {
            ++ib;
        }
    }
    return out_idx;
}

// Lemire SIMD Galloping: block-level exponential search + SIMD 1-vs-8 broadcast test
size_t intersect_u32_simd_galloping(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out) {
    if (na == 0 || nb == 0) return 0;
    if (na > nb) {
        std::swap(a, b);
        std::swap(na, nb);
    }

#if SIMD_HAS_AVX2
    size_t out_idx = 0;
    size_t ib = 0;
    for (size_t ia = 0; ia < na && ib < nb; ++ia) {
        const uint32_t target = a[ia];
        if (b[ib] > target) continue;
        if (b[ib] == target) {
            out[out_idx++] = target;
            ++ib;
            continue;
        }
        // Block-granularity exponential search (8 elements per block)
        if (ib + 8 <= nb && b[ib + 7] < target) {
            size_t lo = ib + 8;
            size_t step = 8;
            while (lo + step + 7 < nb && b[lo + step + 7] < target) {
                lo += step;
                step <<= 1;
            }
            size_t hi = std::min(lo + step, nb);
            // Branchless binary search at 8-element block granularity for first block with b[blk+7] >= target
            size_t num_blks = (hi > lo) ? ((hi - lo) / 8) : 0;
            size_t blk_lo = 0;
            size_t blk_len = num_blks;
            while (blk_len > 1) {
                size_t half = blk_len >> 1;
                size_t mid = blk_lo + half;
                blk_lo = (b[lo + mid * 8 + 7] < target) ? mid : blk_lo;
                blk_len -= half;
            }
            if (blk_lo < num_blks && b[lo + blk_lo * 8 + 7] < target) {
                ++blk_lo;
            }
            ib = lo + blk_lo * 8;
        }
        if (ib + 8 <= nb) {
            __m256i vt = _mm256_set1_epi32(static_cast<int32_t>(target));
            __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + ib));
            uint32_t mask = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(_mm256_cmpeq_epi32(vt, vb))));
            if (mask != 0) {
                out[out_idx++] = target;
                ib += static_cast<size_t>(ctz32(mask)) + 1;
            }
        } else {
            while (ib < nb && b[ib] < target) ++ib;
            if (ib < nb && b[ib] == target) {
                out[out_idx++] = target;
                ++ib;
            }
        }
    }
    return out_idx;
#elif SIMD_HAS_NEON
    size_t out_idx = 0;
    size_t ib = 0;
    for (size_t ia = 0; ia < na && ib < nb; ++ia) {
        const uint32_t target = a[ia];
        if (b[ib] > target) continue;
        if (b[ib] == target) {
            out[out_idx++] = target;
            ++ib;
            continue;
        }
        if (ib + 4 <= nb && b[ib + 3] < target) {
            size_t lo = ib + 4;
            size_t step = 4;
            while (lo + step + 3 < nb && b[lo + step + 3] < target) {
                lo += step;
                step <<= 1;
            }
            size_t hi = std::min(lo + step, nb);
            size_t num_blks = (hi > lo) ? ((hi - lo) / 4) : 0;
            size_t blk_lo = 0;
            size_t blk_len = num_blks;
            while (blk_len > 1) {
                size_t half = blk_len >> 1;
                size_t mid = blk_lo + half;
                blk_lo = (b[lo + mid * 4 + 3] < target) ? mid : blk_lo;
                blk_len -= half;
            }
            if (blk_lo < num_blks && b[lo + blk_lo * 4 + 3] < target) {
                ++blk_lo;
            }
            ib = lo + blk_lo * 4;
        }
        if (ib + 4 <= nb) {
            uint32x4_t vt = vdupq_n_u32(target);
            uint32x4_t vb = vld1q_u32(b + ib);
            uint32_t mask = neon_movemask_u32(vceqq_u32(vt, vb));
            if (mask != 0) {
                out[out_idx++] = target;
                ib += static_cast<size_t>(ctz32(mask)) + 1;
            }
        } else {
            while (ib < nb && b[ib] < target) ++ib;
            if (ib < nb && b[ib] == target) {
                out[out_idx++] = target;
                ++ib;
            }
        }
    }
    return out_idx;
#else
    return intersect_u32_galloping(a, na, b, nb, out);
#endif
}

// ============================================================================
// Category 8: Vector Search Distance Kernels
// ============================================================================

// --- 8.1 Float32 L2 Squared Distance ---

SIMD_NO_AUTOVEC_FN
float l2sq_f32_scalar(const float* a, const float* b, size_t dim) {
    float acc = 0.0f;
    for (size_t i = 0; i < dim; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        float d = a[i] - b[i];
        acc += d * d;
    }
    return acc;
}

// Faiss / hnswlib-style 16-float unrolled AVX2+FMA L2 squared kernel (2 accumulators)
float l2sq_f32_faiss16(const float* a, const float* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256 sum0 = _mm256_setzero_ps();
    __m256 sum1 = _mm256_setzero_ps();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        __m256 d0 = _mm256_sub_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i));
        __m256 d1 = _mm256_sub_ps(_mm256_loadu_ps(a + i + 8), _mm256_loadu_ps(b + i + 8));
        sum0 = fmadd256_ps(d0, d0, sum0);
        sum1 = fmadd256_ps(d1, d1, sum1);
    }
    __m256 sum = _mm256_add_ps(sum0, sum1);
    for (; i + 8 <= dim; i += 8) {
        __m256 d = _mm256_sub_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i));
        sum = fmadd256_ps(d, d, sum);
    }
    float total = hsum256_ps(sum);
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#elif SIMD_HAS_SSE42
    __m128 sum0 = _mm_setzero_ps();
    __m128 sum1 = _mm_setzero_ps();
    size_t i = 0;
    for (; i + 8 <= dim; i += 8) {
        __m128 d0 = _mm_sub_ps(_mm_loadu_ps(a + i), _mm_loadu_ps(b + i));
        __m128 d1 = _mm_sub_ps(_mm_loadu_ps(a + i + 4), _mm_loadu_ps(b + i + 4));
        sum0 = _mm_add_ps(sum0, _mm_mul_ps(d0, d0));
        sum1 = _mm_add_ps(sum1, _mm_mul_ps(d1, d1));
    }
    float total = hsum128_ps(_mm_add_ps(sum0, sum1));
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#elif SIMD_HAS_NEON
    float32x4_t sum0 = vdupq_n_f32(0.0f);
    float32x4_t sum1 = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 8 <= dim; i += 8) {
        float32x4_t d0 = vsubq_f32(vld1q_f32(a + i), vld1q_f32(b + i));
        float32x4_t d1 = vsubq_f32(vld1q_f32(a + i + 4), vld1q_f32(b + i + 4));
        sum0 = vfmaq_f32(sum0, d0, d0);
        sum1 = vfmaq_f32(sum1, d1, d1);
    }
    float total = vaddvq_f32(vaddq_f32(sum0, sum1));
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#else
    return l2sq_f32_scalar(a, b, dim);
#endif
}

// 4-way independent accumulator AVX2+FMA / NEON L2 squared kernel (32 floats/iter on AVX2)
float l2sq_f32_simd(const float* a, const float* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256 sum0 = _mm256_setzero_ps();
    __m256 sum1 = _mm256_setzero_ps();
    __m256 sum2 = _mm256_setzero_ps();
    __m256 sum3 = _mm256_setzero_ps();
    size_t i = 0;
    for (; i + 32 <= dim; i += 32) {
        __m256 d0 = _mm256_sub_ps(_mm256_loadu_ps(a + i),      _mm256_loadu_ps(b + i));
        __m256 d1 = _mm256_sub_ps(_mm256_loadu_ps(a + i + 8),  _mm256_loadu_ps(b + i + 8));
        __m256 d2 = _mm256_sub_ps(_mm256_loadu_ps(a + i + 16), _mm256_loadu_ps(b + i + 16));
        __m256 d3 = _mm256_sub_ps(_mm256_loadu_ps(a + i + 24), _mm256_loadu_ps(b + i + 24));
        sum0 = fmadd256_ps(d0, d0, sum0);
        sum1 = fmadd256_ps(d1, d1, sum1);
        sum2 = fmadd256_ps(d2, d2, sum2);
        sum3 = fmadd256_ps(d3, d3, sum3);
    }
    __m256 sum = _mm256_add_ps(_mm256_add_ps(sum0, sum1), _mm256_add_ps(sum2, sum3));
    for (; i + 8 <= dim; i += 8) {
        __m256 d = _mm256_sub_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i));
        sum = fmadd256_ps(d, d, sum);
    }
    float total = hsum256_ps(sum);
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#elif SIMD_HAS_SSE42
    __m128 sum0 = _mm_setzero_ps();
    __m128 sum1 = _mm_setzero_ps();
    __m128 sum2 = _mm_setzero_ps();
    __m128 sum3 = _mm_setzero_ps();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        __m128 d0 = _mm_sub_ps(_mm_loadu_ps(a + i),      _mm_loadu_ps(b + i));
        __m128 d1 = _mm_sub_ps(_mm_loadu_ps(a + i + 4),  _mm_loadu_ps(b + i + 4));
        __m128 d2 = _mm_sub_ps(_mm_loadu_ps(a + i + 8),  _mm_loadu_ps(b + i + 8));
        __m128 d3 = _mm_sub_ps(_mm_loadu_ps(a + i + 12), _mm_loadu_ps(b + i + 12));
        sum0 = _mm_add_ps(sum0, _mm_mul_ps(d0, d0));
        sum1 = _mm_add_ps(sum1, _mm_mul_ps(d1, d1));
        sum2 = _mm_add_ps(sum2, _mm_mul_ps(d2, d2));
        sum3 = _mm_add_ps(sum3, _mm_mul_ps(d3, d3));
    }
    __m128 sum = _mm_add_ps(_mm_add_ps(sum0, sum1), _mm_add_ps(sum2, sum3));
    for (; i + 4 <= dim; i += 4) {
        __m128 d = _mm_sub_ps(_mm_loadu_ps(a + i), _mm_loadu_ps(b + i));
        sum = _mm_add_ps(sum, _mm_mul_ps(d, d));
    }
    float total = hsum128_ps(sum);
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#elif SIMD_HAS_NEON
    float32x4_t sum0 = vdupq_n_f32(0.0f);
    float32x4_t sum1 = vdupq_n_f32(0.0f);
    float32x4_t sum2 = vdupq_n_f32(0.0f);
    float32x4_t sum3 = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        float32x4_t d0 = vsubq_f32(vld1q_f32(a + i),      vld1q_f32(b + i));
        float32x4_t d1 = vsubq_f32(vld1q_f32(a + i + 4),  vld1q_f32(b + i + 4));
        float32x4_t d2 = vsubq_f32(vld1q_f32(a + i + 8),  vld1q_f32(b + i + 8));
        float32x4_t d3 = vsubq_f32(vld1q_f32(a + i + 12), vld1q_f32(b + i + 12));
        sum0 = vfmaq_f32(sum0, d0, d0);
        sum1 = vfmaq_f32(sum1, d1, d1);
        sum2 = vfmaq_f32(sum2, d2, d2);
        sum3 = vfmaq_f32(sum3, d3, d3);
    }
    float32x4_t sum = vaddq_f32(vaddq_f32(sum0, sum1), vaddq_f32(sum2, sum3));
    for (; i + 4 <= dim; i += 4) {
        float32x4_t d = vsubq_f32(vld1q_f32(a + i), vld1q_f32(b + i));
        sum = vfmaq_f32(sum, d, d);
    }
    float total = vaddvq_f32(sum);
    for (; i < dim; ++i) {
        float d = a[i] - b[i];
        total += d * d;
    }
    return total;
#else
    return l2sq_f32_scalar(a, b, dim);
#endif
}

// --- 8.2 Float32 Inner Product (Dot Product) ---

SIMD_NO_AUTOVEC_FN
float dot_f32_scalar(const float* a, const float* b, size_t dim) {
    float acc = 0.0f;
    for (size_t i = 0; i < dim; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += a[i] * b[i];
    }
    return acc;
}

float dot_f32_faiss16(const float* a, const float* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256 sum0 = _mm256_setzero_ps();
    __m256 sum1 = _mm256_setzero_ps();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        sum0 = fmadd256_ps(_mm256_loadu_ps(a + i),     _mm256_loadu_ps(b + i),     sum0);
        sum1 = fmadd256_ps(_mm256_loadu_ps(a + i + 8), _mm256_loadu_ps(b + i + 8), sum1);
    }
    __m256 sum = _mm256_add_ps(sum0, sum1);
    for (; i + 8 <= dim; i += 8) {
        sum = fmadd256_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i), sum);
    }
    float total = hsum256_ps(sum);
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#elif SIMD_HAS_SSE42
    __m128 sum0 = _mm_setzero_ps();
    __m128 sum1 = _mm_setzero_ps();
    size_t i = 0;
    for (; i + 8 <= dim; i += 8) {
        sum0 = _mm_add_ps(sum0, _mm_mul_ps(_mm_loadu_ps(a + i),     _mm_loadu_ps(b + i)));
        sum1 = _mm_add_ps(sum1, _mm_mul_ps(_mm_loadu_ps(a + i + 4), _mm_loadu_ps(b + i + 4)));
    }
    float total = hsum128_ps(_mm_add_ps(sum0, sum1));
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#elif SIMD_HAS_NEON
    float32x4_t sum0 = vdupq_n_f32(0.0f);
    float32x4_t sum1 = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 8 <= dim; i += 8) {
        sum0 = vfmaq_f32(sum0, vld1q_f32(a + i),     vld1q_f32(b + i));
        sum1 = vfmaq_f32(sum1, vld1q_f32(a + i + 4), vld1q_f32(b + i + 4));
    }
    float total = vaddvq_f32(vaddq_f32(sum0, sum1));
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#else
    return dot_f32_scalar(a, b, dim);
#endif
}

float dot_f32_simd(const float* a, const float* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256 sum0 = _mm256_setzero_ps();
    __m256 sum1 = _mm256_setzero_ps();
    __m256 sum2 = _mm256_setzero_ps();
    __m256 sum3 = _mm256_setzero_ps();
    size_t i = 0;
    for (; i + 32 <= dim; i += 32) {
        sum0 = fmadd256_ps(_mm256_loadu_ps(a + i),      _mm256_loadu_ps(b + i),      sum0);
        sum1 = fmadd256_ps(_mm256_loadu_ps(a + i + 8),  _mm256_loadu_ps(b + i + 8),  sum1);
        sum2 = fmadd256_ps(_mm256_loadu_ps(a + i + 16), _mm256_loadu_ps(b + i + 16), sum2);
        sum3 = fmadd256_ps(_mm256_loadu_ps(a + i + 24), _mm256_loadu_ps(b + i + 24), sum3);
    }
    __m256 sum = _mm256_add_ps(_mm256_add_ps(sum0, sum1), _mm256_add_ps(sum2, sum3));
    for (; i + 8 <= dim; i += 8) {
        sum = fmadd256_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i), sum);
    }
    float total = hsum256_ps(sum);
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#elif SIMD_HAS_SSE42
    __m128 sum0 = _mm_setzero_ps();
    __m128 sum1 = _mm_setzero_ps();
    __m128 sum2 = _mm_setzero_ps();
    __m128 sum3 = _mm_setzero_ps();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        sum0 = _mm_add_ps(sum0, _mm_mul_ps(_mm_loadu_ps(a + i),      _mm_loadu_ps(b + i)));
        sum1 = _mm_add_ps(sum1, _mm_mul_ps(_mm_loadu_ps(a + i + 4),  _mm_loadu_ps(b + i + 4)));
        sum2 = _mm_add_ps(sum2, _mm_mul_ps(_mm_loadu_ps(a + i + 8),  _mm_loadu_ps(b + i + 8)));
        sum3 = _mm_add_ps(sum3, _mm_mul_ps(_mm_loadu_ps(a + i + 12), _mm_loadu_ps(b + i + 12)));
    }
    __m128 sum = _mm_add_ps(_mm_add_ps(sum0, sum1), _mm_add_ps(sum2, sum3));
    for (; i + 4 <= dim; i += 4) {
        sum = _mm_add_ps(sum, _mm_mul_ps(_mm_loadu_ps(a + i), _mm_loadu_ps(b + i)));
    }
    float total = hsum128_ps(sum);
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#elif SIMD_HAS_NEON
    float32x4_t sum0 = vdupq_n_f32(0.0f);
    float32x4_t sum1 = vdupq_n_f32(0.0f);
    float32x4_t sum2 = vdupq_n_f32(0.0f);
    float32x4_t sum3 = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        sum0 = vfmaq_f32(sum0, vld1q_f32(a + i),      vld1q_f32(b + i));
        sum1 = vfmaq_f32(sum1, vld1q_f32(a + i + 4),  vld1q_f32(b + i + 4));
        sum2 = vfmaq_f32(sum2, vld1q_f32(a + i + 8),  vld1q_f32(b + i + 8));
        sum3 = vfmaq_f32(sum3, vld1q_f32(a + i + 12), vld1q_f32(b + i + 12));
    }
    float32x4_t sum = vaddq_f32(vaddq_f32(sum0, sum1), vaddq_f32(sum2, sum3));
    for (; i + 4 <= dim; i += 4) {
        sum = vfmaq_f32(sum, vld1q_f32(a + i), vld1q_f32(b + i));
    }
    float total = vaddvq_f32(sum);
    for (; i < dim; ++i) total += a[i] * b[i];
    return total;
#else
    return dot_f32_scalar(a, b, dim);
#endif
}

// --- 8.3 Float32 Fused Single-Pass Cosine Distance ---

SIMD_NO_AUTOVEC_FN
float cosine_dist_f32_scalar(const float* a, const float* b, size_t dim) {
    float dot = 0.0f;
    float na = 0.0f;
    float nb = 0.0f;
    for (size_t i = 0; i < dim; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        float va = a[i];
        float vb = b[i];
        dot += va * vb;
        na  += va * va;
        nb  += vb * vb;
    }
    if (na == 0.0f || nb == 0.0f) return 1.0f;
    float dist = 1.0f - dot / (std::sqrt(na) * std::sqrt(nb));
    return (dist > 0.0f) ? dist : 0.0f;
}

float cosine_dist_f32_simd(const float* a, const float* b, size_t dim) {
#if SIMD_HAS_AVX2
    // 4-way fused accumulators (12 YMM accumulators + 2 temps = 14 YMM, zero register spills)
    __m256 dot0 = _mm256_setzero_ps(), dot1 = _mm256_setzero_ps();
    __m256 dot2 = _mm256_setzero_ps(), dot3 = _mm256_setzero_ps();
    __m256 na0  = _mm256_setzero_ps(), na1  = _mm256_setzero_ps();
    __m256 na2  = _mm256_setzero_ps(), na3  = _mm256_setzero_ps();
    __m256 nb0  = _mm256_setzero_ps(), nb1  = _mm256_setzero_ps();
    __m256 nb2  = _mm256_setzero_ps(), nb3  = _mm256_setzero_ps();

    size_t i = 0;
    for (; i + 32 <= dim; i += 32) {
        __m256 va = _mm256_loadu_ps(a + i);
        __m256 vb = _mm256_loadu_ps(b + i);
        dot0 = fmadd256_ps(va, vb, dot0);
        na0  = fmadd256_ps(va, va, na0);
        nb0  = fmadd256_ps(vb, vb, nb0);

        va = _mm256_loadu_ps(a + i + 8);
        vb = _mm256_loadu_ps(b + i + 8);
        dot1 = fmadd256_ps(va, vb, dot1);
        na1  = fmadd256_ps(va, va, na1);
        nb1  = fmadd256_ps(vb, vb, nb1);

        va = _mm256_loadu_ps(a + i + 16);
        vb = _mm256_loadu_ps(b + i + 16);
        dot2 = fmadd256_ps(va, vb, dot2);
        na2  = fmadd256_ps(va, va, na2);
        nb2  = fmadd256_ps(vb, vb, nb2);

        va = _mm256_loadu_ps(a + i + 24);
        vb = _mm256_loadu_ps(b + i + 24);
        dot3 = fmadd256_ps(va, vb, dot3);
        na3  = fmadd256_ps(va, va, na3);
        nb3  = fmadd256_ps(vb, vb, nb3);
    }

    __m256 vdot = _mm256_add_ps(_mm256_add_ps(dot0, dot1), _mm256_add_ps(dot2, dot3));
    __m256 vna  = _mm256_add_ps(_mm256_add_ps(na0, na1),   _mm256_add_ps(na2, na3));
    __m256 vnb  = _mm256_add_ps(_mm256_add_ps(nb0, nb1),   _mm256_add_ps(nb2, nb3));

    for (; i + 8 <= dim; i += 8) {
        __m256 va = _mm256_loadu_ps(a + i);
        __m256 vb = _mm256_loadu_ps(b + i);
        vdot = fmadd256_ps(va, vb, vdot);
        vna  = fmadd256_ps(va, va, vna);
        vnb  = fmadd256_ps(vb, vb, vnb);
    }

    float dot = hsum256_ps(vdot);
    float na  = hsum256_ps(vna);
    float nb  = hsum256_ps(vnb);
    for (; i < dim; ++i) {
        float va = a[i], vb = b[i];
        dot += va * vb;
        na  += va * va;
        nb  += vb * vb;
    }
    if (na == 0.0f || nb == 0.0f) return 1.0f;
    float dist = 1.0f - dot / (std::sqrt(na) * std::sqrt(nb));
    return (dist > 0.0f) ? dist : 0.0f;
#elif SIMD_HAS_SSE42
    __m128 vdot = _mm_setzero_ps();
    __m128 vna  = _mm_setzero_ps();
    __m128 vnb  = _mm_setzero_ps();
    size_t i = 0;
    for (; i + 4 <= dim; i += 4) {
        __m128 va = _mm_loadu_ps(a + i);
        __m128 vb = _mm_loadu_ps(b + i);
        vdot = _mm_add_ps(vdot, _mm_mul_ps(va, vb));
        vna  = _mm_add_ps(vna,  _mm_mul_ps(va, va));
        vnb  = _mm_add_ps(vnb,  _mm_mul_ps(vb, vb));
    }
    float dot = hsum128_ps(vdot);
    float na  = hsum128_ps(vna);
    float nb  = hsum128_ps(vnb);
    for (; i < dim; ++i) {
        float va = a[i], vb = b[i];
        dot += va * vb;
        na  += va * va;
        nb  += vb * vb;
    }
    if (na == 0.0f || nb == 0.0f) return 1.0f;
    float dist = 1.0f - dot / (std::sqrt(na) * std::sqrt(nb));
    return (dist > 0.0f) ? dist : 0.0f;
#elif SIMD_HAS_NEON
    float32x4_t dot0 = vdupq_n_f32(0.0f), dot1 = vdupq_n_f32(0.0f);
    float32x4_t na0  = vdupq_n_f32(0.0f), na1  = vdupq_n_f32(0.0f);
    float32x4_t nb0  = vdupq_n_f32(0.0f), nb1  = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 8 <= dim; i += 8) {
        float32x4_t va0 = vld1q_f32(a + i);
        float32x4_t vb0 = vld1q_f32(b + i);
        float32x4_t va1 = vld1q_f32(a + i + 4);
        float32x4_t vb1 = vld1q_f32(b + i + 4);
        dot0 = vfmaq_f32(dot0, va0, vb0);
        na0  = vfmaq_f32(na0,  va0, va0);
        nb0  = vfmaq_f32(nb0,  vb0, vb0);
        dot1 = vfmaq_f32(dot1, va1, vb1);
        na1  = vfmaq_f32(na1,  va1, va1);
        nb1  = vfmaq_f32(nb1,  vb1, vb1);
    }
    float32x4_t vdot = vaddq_f32(dot0, dot1);
    float32x4_t vna  = vaddq_f32(na0, na1);
    float32x4_t vnb  = vaddq_f32(nb0, nb1);
    for (; i + 4 <= dim; i += 4) {
        float32x4_t va = vld1q_f32(a + i);
        float32x4_t vb = vld1q_f32(b + i);
        vdot = vfmaq_f32(vdot, va, vb);
        vna  = vfmaq_f32(vna,  va, va);
        vnb  = vfmaq_f32(vnb,  vb, vb);
    }
    float dot = vaddvq_f32(vdot);
    float na  = vaddvq_f32(vna);
    float nb  = vaddvq_f32(vnb);
    for (; i < dim; ++i) {
        float va = a[i], vb = b[i];
        dot += va * vb;
        na  += va * va;
        nb  += vb * vb;
    }
    if (na == 0.0f || nb == 0.0f) return 1.0f;
    float dist = 1.0f - dot / (std::sqrt(na) * std::sqrt(nb));
    return (dist > 0.0f) ? dist : 0.0f;
#else
    return cosine_dist_f32_scalar(a, b, dim);
#endif
}

// --- 8.4 Int8 Quantized Dot Product & L2 Squared Distance ---

SIMD_NO_AUTOVEC_FN
int32_t dot_i8_scalar(const int8_t* a, const int8_t* b, size_t dim) {
    int32_t acc = 0;
    for (size_t i = 0; i < dim; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += static_cast<int32_t>(a[i]) * static_cast<int32_t>(b[i]);
    }
    return acc;
}

// Exact signed int8 dot product: AVX2 vpmovsxbw (cvtepi8_epi16) + vpmaddwd (madd_epi16)
// avoids the int8 -128 * -128 overflow and int16 saturation hazards of maddubs_epi16.
int32_t dot_i8_simd(const int8_t* a, const int8_t* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256i acc0 = _mm256_setzero_si256();
    __m256i acc1 = _mm256_setzero_si256();
    __m256i acc2 = _mm256_setzero_si256();
    __m256i acc3 = _mm256_setzero_si256();
    size_t i = 0;
    for (; i + 64 <= dim; i += 64) {
        __m256i a0 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)));
        __m256i b0 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i)));
        acc0 = _mm256_add_epi32(acc0, _mm256_madd_epi16(a0, b0));

        __m256i a1 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 16)));
        __m256i b1 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 16)));
        acc1 = _mm256_add_epi32(acc1, _mm256_madd_epi16(a1, b1));

        __m256i a2 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 32)));
        __m256i b2 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 32)));
        acc2 = _mm256_add_epi32(acc2, _mm256_madd_epi16(a2, b2));

        __m256i a3 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 48)));
        __m256i b3 = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 48)));
        acc3 = _mm256_add_epi32(acc3, _mm256_madd_epi16(a3, b3));
    }
    __m256i acc = _mm256_add_epi32(_mm256_add_epi32(acc0, acc1), _mm256_add_epi32(acc2, acc3));
    for (; i + 16 <= dim; i += 16) {
        __m256i va = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i)));
        __m256i vb = _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i)));
        acc = _mm256_add_epi32(acc, _mm256_madd_epi16(va, vb));
    }
    int32_t total = hsum256_epi32(acc);
    for (; i < dim; ++i) {
        total += static_cast<int32_t>(a[i]) * static_cast<int32_t>(b[i]);
    }
    return total;
#elif SIMD_HAS_SSE42
    __m128i acc0 = _mm_setzero_si128();
    __m128i acc1 = _mm_setzero_si128();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        __m128i a0 = _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(a + i)));
        __m128i b0 = _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(b + i)));
        __m128i a1 = _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(a + i + 8)));
        __m128i b1 = _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(b + i + 8)));
        acc0 = _mm_add_epi32(acc0, _mm_madd_epi16(a0, b0));
        acc1 = _mm_add_epi32(acc1, _mm_madd_epi16(a1, b1));
    }
    int32_t total = hsum128_epi32(_mm_add_epi32(acc0, acc1));
    for (; i < dim; ++i) {
        total += static_cast<int32_t>(a[i]) * static_cast<int32_t>(b[i]);
    }
    return total;
#elif SIMD_HAS_NEON
    int32x4_t acc0 = vdupq_n_s32(0);
    int32x4_t acc1 = vdupq_n_s32(0);
    size_t i = 0;
#  if defined(__ARM_FEATURE_DOTPROD)
    for (; i + 32 <= dim; i += 32) {
        acc0 = vdotq_s32(acc0, vld1q_s8(a + i),      vld1q_s8(b + i));
        acc1 = vdotq_s32(acc1, vld1q_s8(a + i + 16), vld1q_s8(b + i + 16));
    }
    for (; i + 16 <= dim; i += 16) {
        acc0 = vdotq_s32(acc0, vld1q_s8(a + i), vld1q_s8(b + i));
    }
#  else
    for (; i + 16 <= dim; i += 16) {
        int8x16_t va = vld1q_s8(a + i);
        int8x16_t vb = vld1q_s8(b + i);
        int16x8_t p_lo = vmull_s8(vget_low_s8(va), vget_low_s8(vb));
        int16x8_t p_hi = vmull_s8(vget_high_s8(va), vget_high_s8(vb));
        acc0 = vpadalq_s16(acc0, p_lo);
        acc1 = vpadalq_s16(acc1, p_hi);
    }
#  endif
    int32_t total = vaddvq_s32(vaddq_s32(acc0, acc1));
    for (; i < dim; ++i) {
        total += static_cast<int32_t>(a[i]) * static_cast<int32_t>(b[i]);
    }
    return total;
#else
    return dot_i8_scalar(a, b, dim);
#endif
}

SIMD_NO_AUTOVEC_FN
int32_t l2sq_i8_scalar(const int8_t* a, const int8_t* b, size_t dim) {
    int32_t acc = 0;
    for (size_t i = 0; i < dim; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        int32_t d = static_cast<int32_t>(a[i]) - static_cast<int32_t>(b[i]);
        acc += d * d;
    }
    return acc;
}

int32_t l2sq_i8_simd(const int8_t* a, const int8_t* b, size_t dim) {
#if SIMD_HAS_AVX2
    __m256i acc0 = _mm256_setzero_si256();
    __m256i acc1 = _mm256_setzero_si256();
    __m256i acc2 = _mm256_setzero_si256();
    __m256i acc3 = _mm256_setzero_si256();
    size_t i = 0;
    for (; i + 64 <= dim; i += 64) {
        __m256i d0 = _mm256_sub_epi16(
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i))),
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
        acc0 = _mm256_add_epi32(acc0, _mm256_madd_epi16(d0, d0));

        __m256i d1 = _mm256_sub_epi16(
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 16))),
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 16))));
        acc1 = _mm256_add_epi32(acc1, _mm256_madd_epi16(d1, d1));

        __m256i d2 = _mm256_sub_epi16(
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 32))),
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 32))));
        acc2 = _mm256_add_epi32(acc2, _mm256_madd_epi16(d2, d2));

        __m256i d3 = _mm256_sub_epi16(
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i + 48))),
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i + 48))));
        acc3 = _mm256_add_epi32(acc3, _mm256_madd_epi16(d3, d3));
    }
    __m256i acc = _mm256_add_epi32(_mm256_add_epi32(acc0, acc1), _mm256_add_epi32(acc2, acc3));
    for (; i + 16 <= dim; i += 16) {
        __m256i d = _mm256_sub_epi16(
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i))),
            _mm256_cvtepi8_epi16(_mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i))));
        acc = _mm256_add_epi32(acc, _mm256_madd_epi16(d, d));
    }
    int32_t total = hsum256_epi32(acc);
    for (; i < dim; ++i) {
        int32_t d = static_cast<int32_t>(a[i]) - static_cast<int32_t>(b[i]);
        total += d * d;
    }
    return total;
#elif SIMD_HAS_SSE42
    __m128i acc0 = _mm_setzero_si128();
    __m128i acc1 = _mm_setzero_si128();
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        __m128i d0 = _mm_sub_epi16(
            _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(a + i))),
            _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(b + i))));
        __m128i d1 = _mm_sub_epi16(
            _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(a + i + 8))),
            _mm_cvtepi8_epi16(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(b + i + 8))));
        acc0 = _mm_add_epi32(acc0, _mm_madd_epi16(d0, d0));
        acc1 = _mm_add_epi32(acc1, _mm_madd_epi16(d1, d1));
    }
    int32_t total = hsum128_epi32(_mm_add_epi32(acc0, acc1));
    for (; i < dim; ++i) {
        int32_t d = static_cast<int32_t>(a[i]) - static_cast<int32_t>(b[i]);
        total += d * d;
    }
    return total;
#elif SIMD_HAS_NEON
    int32x4_t acc0 = vdupq_n_s32(0);
    int32x4_t acc1 = vdupq_n_s32(0);
    size_t i = 0;
    for (; i + 16 <= dim; i += 16) {
        int8x16_t va = vld1q_s8(a + i);
        int8x16_t vb = vld1q_s8(b + i);
        int16x8_t d_lo = vsubl_s8(vget_low_s8(va), vget_low_s8(vb));
        int16x8_t d_hi = vsubl_s8(vget_high_s8(va), vget_high_s8(vb));
        acc0 = vmlal_s16(acc0, vget_low_s16(d_lo), vget_low_s16(d_lo));
        acc0 = vmlal_s16(acc0, vget_high_s16(d_lo), vget_high_s16(d_lo));
        acc1 = vmlal_s16(acc1, vget_low_s16(d_hi), vget_low_s16(d_hi));
        acc1 = vmlal_s16(acc1, vget_high_s16(d_hi), vget_high_s16(d_hi));
    }
    int32_t total = vaddvq_s32(vaddq_s32(acc0, acc1));
    for (; i < dim; ++i) {
        int32_t d = static_cast<int32_t>(a[i]) - static_cast<int32_t>(b[i]);
        total += d * d;
    }
    return total;
#else
    return l2sq_i8_scalar(a, b, dim);
#endif
}

// --- 8.5 1-to-N Batch Vector Scans ---

SIMD_NO_AUTOVEC_FN
void batch_l2sq_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    for (size_t v = 0; v < n_vecs; ++v) {
        const float* row = db + v * dim;
        float acc = 0.0f;
        for (size_t d = 0; d < dim; ++d) {
            SIMD_NO_AUTOVEC_LOOP
            float diff = query[d] - row[d];
            acc += diff * diff;
        }
        out_dists[v] = acc;
    }
}

void batch_l2sq_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    for (size_t v = 0; v < n_vecs; ++v) {
        out_dists[v] = l2sq_f32_simd(query, db + v * dim, dim);
    }
}

// 4-vector simultaneous scan reusing loaded query vector across 4 database rows
void batch_l2sq_f32_simd_4x(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
#if SIMD_HAS_AVX2
    size_t v = 0;
    for (; v + 4 <= n_vecs; v += 4) {
        const float* r0 = db + (v + 0) * dim;
        const float* r1 = db + (v + 1) * dim;
        const float* r2 = db + (v + 2) * dim;
        const float* r3 = db + (v + 3) * dim;

        __m256 acc0a = _mm256_setzero_ps(), acc0b = _mm256_setzero_ps();
        __m256 acc1a = _mm256_setzero_ps(), acc1b = _mm256_setzero_ps();
        __m256 acc2a = _mm256_setzero_ps(), acc2b = _mm256_setzero_ps();
        __m256 acc3a = _mm256_setzero_ps(), acc3b = _mm256_setzero_ps();

        size_t d = 0;
        for (; d + 16 <= dim; d += 16) {
            __m256 qa = _mm256_loadu_ps(query + d);
            __m256 qb = _mm256_loadu_ps(query + d + 8);

            __m256 x0 = _mm256_sub_ps(qa, _mm256_loadu_ps(r0 + d));
            __m256 y0 = _mm256_sub_ps(qb, _mm256_loadu_ps(r0 + d + 8));
            acc0a = fmadd256_ps(x0, x0, acc0a);
            acc0b = fmadd256_ps(y0, y0, acc0b);

            __m256 x1 = _mm256_sub_ps(qa, _mm256_loadu_ps(r1 + d));
            __m256 y1 = _mm256_sub_ps(qb, _mm256_loadu_ps(r1 + d + 8));
            acc1a = fmadd256_ps(x1, x1, acc1a);
            acc1b = fmadd256_ps(y1, y1, acc1b);

            __m256 x2 = _mm256_sub_ps(qa, _mm256_loadu_ps(r2 + d));
            __m256 y2 = _mm256_sub_ps(qb, _mm256_loadu_ps(r2 + d + 8));
            acc2a = fmadd256_ps(x2, x2, acc2a);
            acc2b = fmadd256_ps(y2, y2, acc2b);

            __m256 x3 = _mm256_sub_ps(qa, _mm256_loadu_ps(r3 + d));
            __m256 y3 = _mm256_sub_ps(qb, _mm256_loadu_ps(r3 + d + 8));
            acc3a = fmadd256_ps(x3, x3, acc3a);
            acc3b = fmadd256_ps(y3, y3, acc3b);
        }

        __m256 s0 = _mm256_add_ps(acc0a, acc0b);
        __m256 s1 = _mm256_add_ps(acc1a, acc1b);
        __m256 s2 = _mm256_add_ps(acc2a, acc2b);
        __m256 s3 = _mm256_add_ps(acc3a, acc3b);

        for (; d + 8 <= dim; d += 8) {
            __m256 q = _mm256_loadu_ps(query + d);
            __m256 x0 = _mm256_sub_ps(q, _mm256_loadu_ps(r0 + d));
            __m256 x1 = _mm256_sub_ps(q, _mm256_loadu_ps(r1 + d));
            __m256 x2 = _mm256_sub_ps(q, _mm256_loadu_ps(r2 + d));
            __m256 x3 = _mm256_sub_ps(q, _mm256_loadu_ps(r3 + d));
            s0 = fmadd256_ps(x0, x0, s0);
            s1 = fmadd256_ps(x1, x1, s1);
            s2 = fmadd256_ps(x2, x2, s2);
            s3 = fmadd256_ps(x3, x3, s3);
        }

        float t0 = hsum256_ps(s0);
        float t1 = hsum256_ps(s1);
        float t2 = hsum256_ps(s2);
        float t3 = hsum256_ps(s3);
        for (; d < dim; ++d) {
            float q = query[d];
            float d0 = q - r0[d]; t0 += d0 * d0;
            float d1 = q - r1[d]; t1 += d1 * d1;
            float d2 = q - r2[d]; t2 += d2 * d2;
            float d3 = q - r3[d]; t3 += d3 * d3;
        }
        out_dists[v + 0] = t0;
        out_dists[v + 1] = t1;
        out_dists[v + 2] = t2;
        out_dists[v + 3] = t3;
    }
    for (; v < n_vecs; ++v) {
        out_dists[v] = l2sq_f32_simd(query, db + v * dim, dim);
    }
#elif SIMD_HAS_NEON
    size_t v = 0;
    for (; v + 4 <= n_vecs; v += 4) {
        const float* r0 = db + (v + 0) * dim;
        const float* r1 = db + (v + 1) * dim;
        const float* r2 = db + (v + 2) * dim;
        const float* r3 = db + (v + 3) * dim;

        float32x4_t s0 = vdupq_n_f32(0.0f);
        float32x4_t s1 = vdupq_n_f32(0.0f);
        float32x4_t s2 = vdupq_n_f32(0.0f);
        float32x4_t s3 = vdupq_n_f32(0.0f);

        size_t d = 0;
        for (; d + 4 <= dim; d += 4) {
            float32x4_t q = vld1q_f32(query + d);
            float32x4_t x0 = vsubq_f32(q, vld1q_f32(r0 + d));
            float32x4_t x1 = vsubq_f32(q, vld1q_f32(r1 + d));
            float32x4_t x2 = vsubq_f32(q, vld1q_f32(r2 + d));
            float32x4_t x3 = vsubq_f32(q, vld1q_f32(r3 + d));
            s0 = vfmaq_f32(s0, x0, x0);
            s1 = vfmaq_f32(s1, x1, x1);
            s2 = vfmaq_f32(s2, x2, x2);
            s3 = vfmaq_f32(s3, x3, x3);
        }
        float t0 = vaddvq_f32(s0);
        float t1 = vaddvq_f32(s1);
        float t2 = vaddvq_f32(s2);
        float t3 = vaddvq_f32(s3);
        for (; d < dim; ++d) {
            float q = query[d];
            float d0 = q - r0[d]; t0 += d0 * d0;
            float d1 = q - r1[d]; t1 += d1 * d1;
            float d2 = q - r2[d]; t2 += d2 * d2;
            float d3 = q - r3[d]; t3 += d3 * d3;
        }
        out_dists[v + 0] = t0;
        out_dists[v + 1] = t1;
        out_dists[v + 2] = t2;
        out_dists[v + 3] = t3;
    }
    for (; v < n_vecs; ++v) {
        out_dists[v] = l2sq_f32_simd(query, db + v * dim, dim);
    }
#else
    batch_l2sq_f32_simd(query, db, n_vecs, dim, out_dists);
#endif
}

SIMD_NO_AUTOVEC_FN
void batch_dot_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    for (size_t v = 0; v < n_vecs; ++v) {
        const float* row = db + v * dim;
        float acc = 0.0f;
        for (size_t d = 0; d < dim; ++d) {
            SIMD_NO_AUTOVEC_LOOP
            acc += query[d] * row[d];
        }
        out_dists[v] = acc;
    }
}

void batch_dot_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    for (size_t v = 0; v < n_vecs; ++v) {
        out_dists[v] = dot_f32_simd(query, db + v * dim, dim);
    }
}

void batch_dot_f32_simd_4x(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
#if SIMD_HAS_AVX2
    size_t v = 0;
    for (; v + 4 <= n_vecs; v += 4) {
        const float* r0 = db + (v + 0) * dim;
        const float* r1 = db + (v + 1) * dim;
        const float* r2 = db + (v + 2) * dim;
        const float* r3 = db + (v + 3) * dim;

        __m256 acc0a = _mm256_setzero_ps(), acc0b = _mm256_setzero_ps();
        __m256 acc1a = _mm256_setzero_ps(), acc1b = _mm256_setzero_ps();
        __m256 acc2a = _mm256_setzero_ps(), acc2b = _mm256_setzero_ps();
        __m256 acc3a = _mm256_setzero_ps(), acc3b = _mm256_setzero_ps();

        size_t d = 0;
        for (; d + 16 <= dim; d += 16) {
            __m256 qa = _mm256_loadu_ps(query + d);
            __m256 qb = _mm256_loadu_ps(query + d + 8);

            acc0a = fmadd256_ps(qa, _mm256_loadu_ps(r0 + d), acc0a);
            acc0b = fmadd256_ps(qb, _mm256_loadu_ps(r0 + d + 8), acc0b);

            acc1a = fmadd256_ps(qa, _mm256_loadu_ps(r1 + d), acc1a);
            acc1b = fmadd256_ps(qb, _mm256_loadu_ps(r1 + d + 8), acc1b);

            acc2a = fmadd256_ps(qa, _mm256_loadu_ps(r2 + d), acc2a);
            acc2b = fmadd256_ps(qb, _mm256_loadu_ps(r2 + d + 8), acc2b);

            acc3a = fmadd256_ps(qa, _mm256_loadu_ps(r3 + d), acc3a);
            acc3b = fmadd256_ps(qb, _mm256_loadu_ps(r3 + d + 8), acc3b);
        }

        __m256 s0 = _mm256_add_ps(acc0a, acc0b);
        __m256 s1 = _mm256_add_ps(acc1a, acc1b);
        __m256 s2 = _mm256_add_ps(acc2a, acc2b);
        __m256 s3 = _mm256_add_ps(acc3a, acc3b);

        for (; d + 8 <= dim; d += 8) {
            __m256 q = _mm256_loadu_ps(query + d);
            s0 = fmadd256_ps(q, _mm256_loadu_ps(r0 + d), s0);
            s1 = fmadd256_ps(q, _mm256_loadu_ps(r1 + d), s1);
            s2 = fmadd256_ps(q, _mm256_loadu_ps(r2 + d), s2);
            s3 = fmadd256_ps(q, _mm256_loadu_ps(r3 + d), s3);
        }

        float t0 = hsum256_ps(s0);
        float t1 = hsum256_ps(s1);
        float t2 = hsum256_ps(s2);
        float t3 = hsum256_ps(s3);
        for (; d < dim; ++d) {
            float q = query[d];
            t0 += q * r0[d];
            t1 += q * r1[d];
            t2 += q * r2[d];
            t3 += q * r3[d];
        }
        out_dists[v + 0] = t0;
        out_dists[v + 1] = t1;
        out_dists[v + 2] = t2;
        out_dists[v + 3] = t3;
    }
    for (; v < n_vecs; ++v) {
        out_dists[v] = dot_f32_simd(query, db + v * dim, dim);
    }
#elif SIMD_HAS_NEON
    size_t v = 0;
    for (; v + 4 <= n_vecs; v += 4) {
        const float* r0 = db + (v + 0) * dim;
        const float* r1 = db + (v + 1) * dim;
        const float* r2 = db + (v + 2) * dim;
        const float* r3 = db + (v + 3) * dim;

        float32x4_t s0 = vdupq_n_f32(0.0f);
        float32x4_t s1 = vdupq_n_f32(0.0f);
        float32x4_t s2 = vdupq_n_f32(0.0f);
        float32x4_t s3 = vdupq_n_f32(0.0f);

        size_t d = 0;
        for (; d + 4 <= dim; d += 4) {
            float32x4_t q = vld1q_f32(query + d);
            s0 = vfmaq_f32(s0, q, vld1q_f32(r0 + d));
            s1 = vfmaq_f32(s1, q, vld1q_f32(r1 + d));
            s2 = vfmaq_f32(s2, q, vld1q_f32(r2 + d));
            s3 = vfmaq_f32(s3, q, vld1q_f32(r3 + d));
        }
        float t0 = vaddvq_f32(s0);
        float t1 = vaddvq_f32(s1);
        float t2 = vaddvq_f32(s2);
        float t3 = vaddvq_f32(s3);
        for (; d < dim; ++d) {
            float q = query[d];
            t0 += q * r0[d];
            t1 += q * r1[d];
            t2 += q * r2[d];
            t3 += q * r3[d];
        }
        out_dists[v + 0] = t0;
        out_dists[v + 1] = t1;
        out_dists[v + 2] = t2;
        out_dists[v + 3] = t3;
    }
    for (; v < n_vecs; ++v) {
        out_dists[v] = dot_f32_simd(query, db + v * dim, dim);
    }
#else
    batch_dot_f32_simd(query, db, n_vecs, dim, out_dists);
#endif
}

SIMD_NO_AUTOVEC_FN
void batch_cosine_dist_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    float q_norm_sq = 0.0f;
    for (size_t d = 0; d < dim; ++d) {
        SIMD_NO_AUTOVEC_LOOP
        q_norm_sq += query[d] * query[d];
    }
    if (q_norm_sq == 0.0f) {
        for (size_t v = 0; v < n_vecs; ++v) out_dists[v] = 1.0f;
        return;
    }
    const float q_norm = std::sqrt(q_norm_sq);
    for (size_t v = 0; v < n_vecs; ++v) {
        const float* row = db + v * dim;
        float dot = 0.0f;
        float r_norm_sq = 0.0f;
        for (size_t d = 0; d < dim; ++d) {
            SIMD_NO_AUTOVEC_LOOP
            float rv = row[d];
            dot += query[d] * rv;
            r_norm_sq += rv * rv;
        }
        if (r_norm_sq == 0.0f) {
            out_dists[v] = 1.0f;
        } else {
            float dist = 1.0f - dot / (q_norm * std::sqrt(r_norm_sq));
            out_dists[v] = (dist > 0.0f) ? dist : 0.0f;
        }
    }
}

void batch_cosine_dist_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists) {
    const float q_norm_sq = dot_f32_simd(query, query, dim);
    if (q_norm_sq == 0.0f) {
        for (size_t v = 0; v < n_vecs; ++v) out_dists[v] = 1.0f;
        return;
    }
    const float inv_q_norm = 1.0f / std::sqrt(q_norm_sq);
#if SIMD_HAS_AVX2
    for (size_t v = 0; v < n_vecs; ++v) {
        const float* row = db + v * dim;
        __m256 dot0 = _mm256_setzero_ps(), dot1 = _mm256_setzero_ps();
        __m256 dot2 = _mm256_setzero_ps(), dot3 = _mm256_setzero_ps();
        __m256 nr0  = _mm256_setzero_ps(), nr1  = _mm256_setzero_ps();
        __m256 nr2  = _mm256_setzero_ps(), nr3  = _mm256_setzero_ps();
        size_t d = 0;
        for (; d + 32 <= dim; d += 32) {
            __m256 r0 = _mm256_loadu_ps(row + d);
            dot0 = fmadd256_ps(_mm256_loadu_ps(query + d), r0, dot0);
            nr0  = fmadd256_ps(r0, r0, nr0);

            __m256 r1 = _mm256_loadu_ps(row + d + 8);
            dot1 = fmadd256_ps(_mm256_loadu_ps(query + d + 8), r1, dot1);
            nr1  = fmadd256_ps(r1, r1, nr1);

            __m256 r2 = _mm256_loadu_ps(row + d + 16);
            dot2 = fmadd256_ps(_mm256_loadu_ps(query + d + 16), r2, dot2);
            nr2  = fmadd256_ps(r2, r2, nr2);

            __m256 r3 = _mm256_loadu_ps(row + d + 24);
            dot3 = fmadd256_ps(_mm256_loadu_ps(query + d + 24), r3, dot3);
            nr3  = fmadd256_ps(r3, r3, nr3);
        }
        __m256 vdot = _mm256_add_ps(_mm256_add_ps(dot0, dot1), _mm256_add_ps(dot2, dot3));
        __m256 vnr  = _mm256_add_ps(_mm256_add_ps(nr0, nr1),   _mm256_add_ps(nr2, nr3));
        for (; d + 8 <= dim; d += 8) {
            __m256 r = _mm256_loadu_ps(row + d);
            vdot = fmadd256_ps(_mm256_loadu_ps(query + d), r, vdot);
            vnr  = fmadd256_ps(r, r, vnr);
        }
        float dot = hsum256_ps(vdot);
        float nr  = hsum256_ps(vnr);
        for (; d < dim; ++d) {
            float rv = row[d];
            dot += query[d] * rv;
            nr  += rv * rv;
        }
        if (nr == 0.0f) {
            out_dists[v] = 1.0f;
        } else {
            float dist = 1.0f - (dot * inv_q_norm) / std::sqrt(nr);
            out_dists[v] = (dist > 0.0f) ? dist : 0.0f;
        }
    }
#elif SIMD_HAS_NEON
    for (size_t v = 0; v < n_vecs; ++v) {
        const float* row = db + v * dim;
        float32x4_t dot0 = vdupq_n_f32(0.0f), dot1 = vdupq_n_f32(0.0f);
        float32x4_t nr0  = vdupq_n_f32(0.0f), nr1  = vdupq_n_f32(0.0f);
        size_t d = 0;
        for (; d + 8 <= dim; d += 8) {
            float32x4_t r0 = vld1q_f32(row + d);
            float32x4_t r1 = vld1q_f32(row + d + 4);
            dot0 = vfmaq_f32(dot0, vld1q_f32(query + d), r0);
            nr0  = vfmaq_f32(nr0,  r0, r0);
            dot1 = vfmaq_f32(dot1, vld1q_f32(query + d + 4), r1);
            nr1  = vfmaq_f32(nr1,  r1, r1);
        }
        float32x4_t vdot = vaddq_f32(dot0, dot1);
        float32x4_t vnr  = vaddq_f32(nr0, nr1);
        for (; d + 4 <= dim; d += 4) {
            float32x4_t r = vld1q_f32(row + d);
            vdot = vfmaq_f32(vdot, vld1q_f32(query + d), r);
            vnr  = vfmaq_f32(vnr,  r, r);
        }
        float dot = vaddvq_f32(vdot);
        float nr  = vaddvq_f32(vnr);
        for (; d < dim; ++d) {
            float rv = row[d];
            dot += query[d] * rv;
            nr  += rv * rv;
        }
        if (nr == 0.0f) {
            out_dists[v] = 1.0f;
        } else {
            float dist = 1.0f - (dot * inv_q_norm) / std::sqrt(nr);
            out_dists[v] = (dist > 0.0f) ? dist : 0.0f;
        }
    }
#else
    (void)inv_q_norm;
    for (size_t v = 0; v < n_vecs; ++v) {
        out_dists[v] = cosine_dist_f32_simd(query, db + v * dim, dim);
    }
#endif
}

}  // namespace simd_bench::sort_vector
