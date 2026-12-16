#include "simd_bench/compute_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <limits>

namespace simd_bench::compute {

// ============================================================================
// 1. Int64 Reduction Sum
// ============================================================================
SIMD_NO_AUTOVEC_FN
int64_t sum_i64_scalar(const int64_t* data, size_t n) {
    int64_t acc = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += data[i];
    }
    return acc;
}

int64_t sum_i64_simd(const int64_t* data, size_t n) {
#if SIMD_HAS_AVX2
    // 4-way unrolled AVX2 accumulators to hide vpaddq latency and saturate load ports
    __m256i acc0 = _mm256_setzero_si256();
    __m256i acc1 = _mm256_setzero_si256();
    __m256i acc2 = _mm256_setzero_si256();
    __m256i acc3 = _mm256_setzero_si256();
    size_t i = 0;
    for (; i + 16 <= n; i += 16) {
        acc0 = _mm256_add_epi64(acc0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)));
        acc1 = _mm256_add_epi64(acc1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 4)));
        acc2 = _mm256_add_epi64(acc2, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8)));
        acc3 = _mm256_add_epi64(acc3, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 12)));
    }
    __m256i acc = _mm256_add_epi64(_mm256_add_epi64(acc0, acc1), _mm256_add_epi64(acc2, acc3));
    for (; i + 4 <= n; i += 4) {
        acc = _mm256_add_epi64(acc, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)));
    }
    alignas(32) int64_t tmp[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(tmp), acc);
    int64_t total = tmp[0] + tmp[1] + tmp[2] + tmp[3];
    for (; i < n; ++i) total += data[i];
    return total;
#elif SIMD_HAS_SSE42
    __m128i acc0 = _mm_setzero_si128();
    __m128i acc1 = _mm_setzero_si128();
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        acc0 = _mm_add_epi64(acc0, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i)));
        acc1 = _mm_add_epi64(acc1, _mm_loadu_si128(reinterpret_cast<const __m128i*>(data + i + 2)));
    }
    __m128i acc = _mm_add_epi64(acc0, acc1);
    alignas(16) int64_t tmp[2];
    _mm_store_si128(reinterpret_cast<__m128i*>(tmp), acc);
    int64_t total = tmp[0] + tmp[1];
    for (; i < n; ++i) total += data[i];
    return total;
#elif SIMD_HAS_NEON
    int64x2_t acc0 = vdupq_n_s64(0);
    int64x2_t acc1 = vdupq_n_s64(0);
    int64x2_t acc2 = vdupq_n_s64(0);
    int64x2_t acc3 = vdupq_n_s64(0);
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        acc0 = vaddq_s64(acc0, vld1q_s64(data + i));
        acc1 = vaddq_s64(acc1, vld1q_s64(data + i + 2));
        acc2 = vaddq_s64(acc2, vld1q_s64(data + i + 4));
        acc3 = vaddq_s64(acc3, vld1q_s64(data + i + 6));
    }
    int64x2_t acc = vaddq_s64(vaddq_s64(acc0, acc1), vaddq_s64(acc2, acc3));
    int64_t total = vaddvq_s64(acc);
    for (; i < n; ++i) total += data[i];
    return total;
#else
    return sum_i64_scalar(data, n);
#endif
}

// ============================================================================
// 2. Float32 Dot Product (FMA)
// ============================================================================
SIMD_NO_AUTOVEC_FN
float dot_f32_scalar(const float* a, const float* b, size_t n) {
    float acc = 0.0f;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += a[i] * b[i];
    }
    return acc;
}

float dot_f32_simd(const float* a, const float* b, size_t n) {
#if SIMD_HAS_AVX2
    __m256 acc0 = _mm256_setzero_ps();
    __m256 acc1 = _mm256_setzero_ps();
    __m256 acc2 = _mm256_setzero_ps();
    __m256 acc3 = _mm256_setzero_ps();
    size_t i = 0;
    for (; i + 32 <= n; i += 32) {
#  if defined(__FMA__)
        acc0 = _mm256_fmadd_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i), acc0);
        acc1 = _mm256_fmadd_ps(_mm256_loadu_ps(a + i + 8), _mm256_loadu_ps(b + i + 8), acc1);
        acc2 = _mm256_fmadd_ps(_mm256_loadu_ps(a + i + 16), _mm256_loadu_ps(b + i + 16), acc2);
        acc3 = _mm256_fmadd_ps(_mm256_loadu_ps(a + i + 24), _mm256_loadu_ps(b + i + 24), acc3);
#  else
        acc0 = _mm256_add_ps(acc0, _mm256_mul_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i)));
        acc1 = _mm256_add_ps(acc1, _mm256_mul_ps(_mm256_loadu_ps(a + i + 8), _mm256_loadu_ps(b + i + 8)));
        acc2 = _mm256_add_ps(acc2, _mm256_mul_ps(_mm256_loadu_ps(a + i + 16), _mm256_loadu_ps(b + i + 16)));
        acc3 = _mm256_add_ps(acc3, _mm256_mul_ps(_mm256_loadu_ps(a + i + 24), _mm256_loadu_ps(b + i + 24)));
#  endif
    }
    __m256 acc = _mm256_add_ps(_mm256_add_ps(acc0, acc1), _mm256_add_ps(acc2, acc3));
    for (; i + 8 <= n; i += 8) {
#  if defined(__FMA__)
        acc = _mm256_fmadd_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i), acc);
#  else
        acc = _mm256_add_ps(acc, _mm256_mul_ps(_mm256_loadu_ps(a + i), _mm256_loadu_ps(b + i)));
#  endif
    }
    __m128 hi = _mm256_extractf128_ps(acc, 1);
    __m128 lo = _mm256_castps256_ps128(acc);
    __m128 sum4 = _mm_add_ps(lo, hi);
    __m128 shuf = _mm_movehdup_ps(sum4);
    __m128 sum2 = _mm_add_ps(sum4, shuf);
    shuf = _mm_movehl_ps(shuf, sum2);
    float total = _mm_cvtss_f32(_mm_add_ss(sum2, shuf));
    for (; i < n; ++i) total += a[i] * b[i];
    return total;
#elif SIMD_HAS_NEON
    float32x4_t acc0 = vdupq_n_f32(0.0f);
    float32x4_t acc1 = vdupq_n_f32(0.0f);
    float32x4_t acc2 = vdupq_n_f32(0.0f);
    float32x4_t acc3 = vdupq_n_f32(0.0f);
    size_t i = 0;
    for (; i + 16 <= n; i += 16) {
        acc0 = vfmaq_f32(acc0, vld1q_f32(a + i), vld1q_f32(b + i));
        acc1 = vfmaq_f32(acc1, vld1q_f32(a + i + 4), vld1q_f32(b + i + 4));
        acc2 = vfmaq_f32(acc2, vld1q_f32(a + i + 8), vld1q_f32(b + i + 8));
        acc3 = vfmaq_f32(acc3, vld1q_f32(a + i + 12), vld1q_f32(b + i + 12));
    }
    float32x4_t acc = vaddq_f32(vaddq_f32(acc0, acc1), vaddq_f32(acc2, acc3));
    for (; i + 4 <= n; i += 4) {
        acc = vfmaq_f32(acc, vld1q_f32(a + i), vld1q_f32(b + i));
    }
    float total = vaddvq_f32(acc);
    for (; i < n; ++i) total += a[i] * b[i];
    return total;
#else
    return dot_f32_scalar(a, b, n);
#endif
}

// ============================================================================
// 3. Int32 Min / Max Reduction
// ============================================================================
SIMD_NO_AUTOVEC_FN
std::pair<int32_t, int32_t> minmax_i32_scalar(const int32_t* data, size_t n) {
    if (n == 0) return {std::numeric_limits<int32_t>::max(), std::numeric_limits<int32_t>::min()};
    int32_t mn = data[0];
    int32_t mx = data[0];
    for (size_t i = 1; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (data[i] < mn) mn = data[i];
        if (data[i] > mx) mx = data[i];
    }
    return {mn, mx};
}

std::pair<int32_t, int32_t> minmax_i32_simd(const int32_t* data, size_t n) {
    if (n == 0) return {std::numeric_limits<int32_t>::max(), std::numeric_limits<int32_t>::min()};
#if SIMD_HAS_AVX2
    __m256i vmin0 = _mm256_set1_epi32(std::numeric_limits<int32_t>::max());
    __m256i vmax0 = _mm256_set1_epi32(std::numeric_limits<int32_t>::min());
    __m256i vmin1 = vmin0;
    __m256i vmax1 = vmax0;
    size_t i = 0;
    for (; i + 16 <= n; i += 16) {
        __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8));
        vmin0 = _mm256_min_epi32(vmin0, v0);
        vmax0 = _mm256_max_epi32(vmax0, v0);
        vmin1 = _mm256_min_epi32(vmin1, v1);
        vmax1 = _mm256_max_epi32(vmax1, v1);
    }
    __m256i vmin = _mm256_min_epi32(vmin0, vmin1);
    __m256i vmax = _mm256_max_epi32(vmax0, vmax1);
    for (; i + 8 <= n; i += 8) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        vmin = _mm256_min_epi32(vmin, v);
        vmax = _mm256_max_epi32(vmax, v);
    }
    alignas(32) int32_t mins[8], maxs[8];
    _mm256_store_si256(reinterpret_cast<__m256i*>(mins), vmin);
    _mm256_store_si256(reinterpret_cast<__m256i*>(maxs), vmax);
    int32_t mn = mins[0], mx = maxs[0];
    for (int k = 1; k < 8; ++k) {
        mn = std::min(mn, mins[k]);
        mx = std::max(mx, maxs[k]);
    }
    for (; i < n; ++i) {
        mn = std::min(mn, data[i]);
        mx = std::max(mx, data[i]);
    }
    return {mn, mx};
#elif SIMD_HAS_NEON
    int32x4_t vmin0 = vdupq_n_s32(std::numeric_limits<int32_t>::max());
    int32x4_t vmax0 = vdupq_n_s32(std::numeric_limits<int32_t>::min());
    int32x4_t vmin1 = vmin0;
    int32x4_t vmax1 = vmax0;
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        int32x4_t v0 = vld1q_s32(data + i);
        int32x4_t v1 = vld1q_s32(data + i + 4);
        vmin0 = vminq_s32(vmin0, v0);
        vmax0 = vmaxq_s32(vmax0, v0);
        vmin1 = vminq_s32(vmin1, v1);
        vmax1 = vmaxq_s32(vmax1, v1);
    }
    int32x4_t vmin = vminq_s32(vmin0, vmin1);
    int32x4_t vmax = vmaxq_s32(vmax0, vmax1);
    int32_t mn = vminvq_s32(vmin);
    int32_t mx = vmaxvq_s32(vmax);
    for (; i < n; ++i) {
        mn = std::min(mn, data[i]);
        mx = std::max(mx, data[i]);
    }
    return {mn, mx};
#else
    return minmax_i32_scalar(data, n);
#endif
}

// ============================================================================
// 4. Float32 SAXPY
// ============================================================================
SIMD_NO_AUTOVEC_FN
void saxpy_f32_scalar(float a, const float* x, float* y, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        y[i] = a * x[i] + y[i];
    }
}

void saxpy_f32_simd(float a, const float* x, float* y, size_t n) {
#if SIMD_HAS_AVX2
    const __m256 va = _mm256_set1_ps(a);
    size_t i = 0;
    for (; i + 16 <= n; i += 16) {
        __m256 vx0 = _mm256_loadu_ps(x + i);
        __m256 vy0 = _mm256_loadu_ps(y + i);
        __m256 vx1 = _mm256_loadu_ps(x + i + 8);
        __m256 vy1 = _mm256_loadu_ps(y + i + 8);
#  if defined(__FMA__)
        _mm256_storeu_ps(y + i, _mm256_fmadd_ps(va, vx0, vy0));
        _mm256_storeu_ps(y + i + 8, _mm256_fmadd_ps(va, vx1, vy1));
#  else
        _mm256_storeu_ps(y + i, _mm256_add_ps(_mm256_mul_ps(va, vx0), vy0));
        _mm256_storeu_ps(y + i + 8, _mm256_add_ps(_mm256_mul_ps(va, vx1), vy1));
#  endif
    }
    for (; i + 8 <= n; i += 8) {
        __m256 vx = _mm256_loadu_ps(x + i);
        __m256 vy = _mm256_loadu_ps(y + i);
#  if defined(__FMA__)
        _mm256_storeu_ps(y + i, _mm256_fmadd_ps(va, vx, vy));
#  else
        _mm256_storeu_ps(y + i, _mm256_add_ps(_mm256_mul_ps(va, vx), vy));
#  endif
    }
    for (; i < n; ++i) y[i] = a * x[i] + y[i];
#elif SIMD_HAS_NEON
    const float32x4_t va = vdupq_n_f32(a);
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        vst1q_f32(y + i, vfmaq_f32(vld1q_f32(y + i), va, vld1q_f32(x + i)));
        vst1q_f32(y + i + 4, vfmaq_f32(vld1q_f32(y + i + 4), va, vld1q_f32(x + i + 4)));
    }
    for (; i < n; ++i) y[i] = a * x[i] + y[i];
#else
    saxpy_f32_scalar(a, x, y, n);
#endif
}

// ============================================================================
// 5. Int32 Predicate Compare (data[i] > threshold -> 0/1 byte mask)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void cmp_gt_i32_scalar(const int32_t* data, size_t n, int32_t threshold, uint8_t* out_mask) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out_mask[i] = (data[i] > threshold) ? 1 : 0;
    }
}

void cmp_gt_i32_simd(const int32_t* data, size_t n, int32_t threshold, uint8_t* out_mask) {
#if SIMD_HAS_AVX2
    const __m256i vthresh = _mm256_set1_epi32(threshold);
    const __m256i ones = _mm256_set1_epi8(1);
    const __m256i perm = _mm256_setr_epi32(0, 4, 1, 5, 2, 6, 3, 7);
    size_t i = 0;
    for (; i + 32 <= n; i += 32) {
        __m256i c0 = _mm256_cmpgt_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i)), vthresh);
        __m256i c1 = _mm256_cmpgt_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 8)), vthresh);
        __m256i c2 = _mm256_cmpgt_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 16)), vthresh);
        __m256i c3 = _mm256_cmpgt_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 24)), vthresh);

        __m256i p01 = _mm256_packs_epi32(c0, c1);
        __m256i p23 = _mm256_packs_epi32(c2, c3);
        __m256i p = _mm256_packs_epi16(p01, p23);
        // Restore exact sequential element order after in-lane packs
        p = _mm256_permutevar8x32_epi32(p, perm);
        p = _mm256_and_si256(p, ones);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_mask + i), p);
    }
    for (; i < n; ++i) {
        out_mask[i] = (data[i] > threshold) ? 1 : 0;
    }
#elif SIMD_HAS_NEON
    const int32x4_t vthresh = vdupq_n_s32(threshold);
    const uint8x16_t ones = vdupq_n_u8(1);
    size_t i = 0;
    for (; i + 16 <= n; i += 16) {
        uint16x4_t n0 = vmovn_u32(vcgtq_s32(vld1q_s32(data + i), vthresh));
        uint16x4_t n1 = vmovn_u32(vcgtq_s32(vld1q_s32(data + i + 4), vthresh));
        uint16x4_t n2 = vmovn_u32(vcgtq_s32(vld1q_s32(data + i + 8), vthresh));
        uint16x4_t n3 = vmovn_u32(vcgtq_s32(vld1q_s32(data + i + 12), vthresh));
        uint8x8_t b01 = vmovn_u16(vcombine_u16(n0, n1));
        uint8x8_t b23 = vmovn_u16(vcombine_u16(n2, n3));
        uint8x16_t mask = vandq_u8(vcombine_u8(b01, b23), ones);
        vst1q_u8(out_mask + i, mask);
    }
    for (; i < n; ++i) {
        out_mask[i] = (data[i] > threshold) ? 1 : 0;
    }
#else
    cmp_gt_i32_scalar(data, n, threshold, out_mask);
#endif
}

// ============================================================================
// 6. Int32 Inclusive Prefix Sum (Hillis-Steele in-register scan)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void prefix_sum_i32_scalar(const int32_t* in, int32_t* out, size_t n) {
    int32_t acc = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += in[i];
        out[i] = acc;
    }
}

void prefix_sum_i32_simd(const int32_t* in, int32_t* out, size_t n) {
#if SIMD_HAS_AVX2
    __m256i carry = _mm256_setzero_si256();
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i));
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 4));
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 8));
        // Add element 3 (sum of lower 128-bit lane) to every element of upper 128-bit lane
        __m128i lo_sum = _mm_shuffle_epi32(_mm256_castsi256_si128(x), _MM_SHUFFLE(3, 3, 3, 3));
        __m256i cross = _mm256_inserti128_si256(_mm256_setzero_si256(), lo_sum, 1);
        x = _mm256_add_epi32(x, cross);
        x = _mm256_add_epi32(x, carry);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), x);
        // Broadcast element 7 as next carry
        __m128i hi_last = _mm_shuffle_epi32(_mm256_extracti128_si256(x, 1), _MM_SHUFFLE(3, 3, 3, 3));
        carry = _mm256_broadcastd_epi32(hi_last);
    }
    int32_t acc = (i > 0) ? out[i - 1] : 0;
    for (; i < n; ++i) {
        acc += in[i];
        out[i] = acc;
    }
#elif SIMD_HAS_NEON
    int32x4_t zero = vdupq_n_s32(0);
    int32x4_t carry = zero;
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        int32x4_t x = vld1q_s32(in + i);
        x = vaddq_s32(x, vextq_s32(zero, x, 3));
        x = vaddq_s32(x, vextq_s32(zero, x, 2));
        x = vaddq_s32(x, carry);
        vst1q_s32(out + i, x);
        carry = vdupq_laneq_s32(x, 3);
    }
    int32_t acc = (i > 0) ? out[i - 1] : 0;
    for (; i < n; ++i) {
        acc += in[i];
        out[i] = acc;
    }
#else
    prefix_sum_i32_scalar(in, out, n);
#endif
}

}  // namespace simd_bench::compute
