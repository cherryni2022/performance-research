#include "simd_bench/memory_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>

namespace simd_bench::memory {

// ============================================================================
// 1. Memory Copy
// ============================================================================
SIMD_NO_AUTOVEC_FN
void memcpy_scalar(void* dst, const void* src, size_t n) {
    auto* d = static_cast<uint8_t*>(dst);
    const auto* s = static_cast<const uint8_t*>(src);
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t v;
        std::memcpy(&v, s + i, 8);
        std::memcpy(d + i, &v, 8);
    }
    for (; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        d[i] = s[i];
    }
}

void memcpy_simd(void* dst, const void* src, size_t n) {
    auto* d = static_cast<uint8_t*>(dst);
    const auto* s = static_cast<const uint8_t*>(src);
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 128 <= n; i += 128) {
        __m256i v0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i));
        __m256i v1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 32));
        __m256i v2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 64));
        __m256i v3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 96));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i), v0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 32), v1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 64), v2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 96), v3);
    }
    for (; i + 32 <= n; i += 32) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i), v);
    }
#elif SIMD_HAS_NEON
    for (; i + 64 <= n; i += 64) {
        uint8x16_t v0 = vld1q_u8(s + i);
        uint8x16_t v1 = vld1q_u8(s + i + 16);
        uint8x16_t v2 = vld1q_u8(s + i + 32);
        uint8x16_t v3 = vld1q_u8(s + i + 48);
        vst1q_u8(d + i, v0);
        vst1q_u8(d + i + 16, v1);
        vst1q_u8(d + i + 32, v2);
        vst1q_u8(d + i + 48, v3);
    }
    for (; i + 16 <= n; i += 16) {
        vst1q_u8(d + i, vld1q_u8(s + i));
    }
#endif
    for (; i < n; ++i) d[i] = s[i];
}

// ============================================================================
// 2. Memory Fill
// ============================================================================
SIMD_NO_AUTOVEC_FN
void memset_scalar(void* dst, uint8_t value, size_t n) {
    auto* d = static_cast<uint8_t*>(dst);
    uint64_t pattern = value;
    pattern |= pattern << 8;
    pattern |= pattern << 16;
    pattern |= pattern << 32;
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        SIMD_NO_AUTOVEC_LOOP
        std::memcpy(d + i, &pattern, 8);
    }
    for (; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        d[i] = value;
    }
}

void memset_simd(void* dst, uint8_t value, size_t n) {
    auto* d = static_cast<uint8_t*>(dst);
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i v = _mm256_set1_epi8(static_cast<char>(value));
    for (; i + 128 <= n; i += 128) {
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i), v);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 32), v);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 64), v);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i + 96), v);
    }
    for (; i + 32 <= n; i += 32) {
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(d + i), v);
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v = vdupq_n_u8(value);
    for (; i + 64 <= n; i += 64) {
        vst1q_u8(d + i, v);
        vst1q_u8(d + i + 16, v);
        vst1q_u8(d + i + 32, v);
        vst1q_u8(d + i + 48, v);
    }
    for (; i + 16 <= n; i += 16) {
        vst1q_u8(d + i, v);
    }
#endif
    for (; i < n; ++i) d[i] = value;
}

// ============================================================================
// 3. Memory Compare
// ============================================================================
SIMD_NO_AUTOVEC_FN
int memcmp_scalar(const void* a, const void* b, size_t n) {
    const auto* pa = static_cast<const uint8_t*>(a);
    const auto* pb = static_cast<const uint8_t*>(b);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (pa[i] != pb[i]) {
            return static_cast<int>(pa[i]) - static_cast<int>(pb[i]);
        }
    }
    return 0;
}

int memcmp_simd(const void* a, const void* b, size_t n) {
    const auto* pa = static_cast<const uint8_t*>(a);
    const auto* pb = static_cast<const uint8_t*>(b);
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 32 <= n; i += 32) {
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pa + i));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(pb + i));
        uint32_t eq_mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(va, vb)));
        if (eq_mask != 0xFFFFFFFFu) {
            int pos = ctz32(~eq_mask);
            return static_cast<int>(pa[i + pos]) - static_cast<int>(pb[i + pos]);
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16_t va = vld1q_u8(pa + i);
        uint8x16_t vb = vld1q_u8(pb + i);
        uint8x16_t diff = veorq_u8(va, vb);
        if (vmaxvq_u8(diff) != 0) {
            for (size_t k = 0; k < 16; ++k) {
                if (pa[i + k] != pb[i + k]) {
                    return static_cast<int>(pa[i + k]) - static_cast<int>(pb[i + k]);
                }
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if (pa[i] != pb[i]) {
            return static_cast<int>(pa[i]) - static_cast<int>(pb[i]);
        }
    }
    return 0;
}

// ============================================================================
// 4. Byte Search (memchr)
// ============================================================================
SIMD_NO_AUTOVEC_FN
const void* memchr_scalar(const void* ptr, uint8_t target, size_t n) {
    const auto* p = static_cast<const uint8_t*>(ptr);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (p[i] == target) return p + i;
    }
    return nullptr;
}

const void* memchr_simd(const void* ptr, uint8_t target, size_t n) {
    const auto* p = static_cast<const uint8_t*>(ptr);
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i vt = _mm256_set1_epi8(static_cast<char>(target));
    for (; i + 32 <= n; i += 32) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(p + i));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v, vt)));
        if (mask != 0) {
            return p + i + ctz32(mask);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t vt = vdupq_n_u8(target);
    for (; i + 16 <= n; i += 16) {
        uint8x16_t eq = vceqq_u8(vld1q_u8(p + i), vt);
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            return p + i + (ctz64(nibble) >> 2);
        }
    }
#endif
    for (; i < n; ++i) {
        if (p[i] == target) return p + i;
    }
    return nullptr;
}

// ============================================================================
// 5. Bitmap Bitwise AND + Popcount (Muła / Harley-Seal / AVX2 pshufb popcount)
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t bitmap_and_popcount_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t count = 0;
    for (size_t i = 0; i < n_bytes; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t v = static_cast<uint8_t>(a[i] & b[i]);
        out[i] = v;
        count += static_cast<size_t>(popcount32(v));
    }
    return count;
}

size_t bitmap_and_popcount_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes) {
    size_t total = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Muła's AVX2 vpshufb lookup-table popcount fused with bitwise AND
    const __m256i lut = _mm256_setr_epi8(
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4,
        0, 1, 1, 2, 1, 2, 2, 3, 1, 2, 2, 3, 2, 3, 3, 4);
    const __m256i low_mask = _mm256_set1_epi8(0x0f);
    const __m256i zero = _mm256_setzero_si256();
    __m256i acc_sad = zero;

    // Accumulate up to 8 iterations (max 8 * 8 = 64 <= 255) in uint8 counters before psadbw
    while (i + 32 <= n_bytes) {
        __m256i local = zero;
        int inner = 0;
        for (; inner < 8 && i + 32 <= n_bytes; ++inner, i += 32) {
            __m256i v = _mm256_and_si256(
                _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i)),
                _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i)));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v);

            __m256i lo = _mm256_and_si256(v, low_mask);
            __m256i hi = _mm256_and_si256(_mm256_srli_epi16(v, 4), low_mask);
            __m256i cnt = _mm256_add_epi8(_mm256_shuffle_epi8(lut, lo), _mm256_shuffle_epi8(lut, hi));
            local = _mm256_add_epi8(local, cnt);
        }
        acc_sad = _mm256_add_epi64(acc_sad, _mm256_sad_epu8(local, zero));
    }
    alignas(32) uint64_t lane_counts[4];
    _mm256_store_si256(reinterpret_cast<__m256i*>(lane_counts), acc_sad);
    total += lane_counts[0] + lane_counts[1] + lane_counts[2] + lane_counts[3];
#elif SIMD_HAS_NEON
    // ARM64 NEON has native single-instruction vector popcount: vcntq_u8!
    uint64x2_t acc = vdupq_n_u64(0);
    for (; i + 16 <= n_bytes; i += 16) {
        uint8x16_t v = vandq_u8(vld1q_u8(a + i), vld1q_u8(b + i));
        vst1q_u8(out + i, v);
        uint8x16_t cnt = vcntq_u8(v);
        acc = vpadalq_u32(acc, vpaddlq_u16(vpaddlq_u8(cnt)));
    }
    total += vgetq_lane_u64(acc, 0) + vgetq_lane_u64(acc, 1);
#endif
    for (; i + 8 <= n_bytes; i += 8) {
        uint64_t va, vb;
        std::memcpy(&va, a + i, 8);
        std::memcpy(&vb, b + i, 8);
        uint64_t v = va & vb;
        std::memcpy(out + i, &v, 8);
        total += static_cast<size_t>(popcount64(v));
    }
    for (; i < n_bytes; ++i) {
        uint8_t v = static_cast<uint8_t>(a[i] & b[i]);
        out[i] = v;
        total += static_cast<size_t>(popcount32(v));
    }
    return total;
}

}  // namespace simd_bench::memory
