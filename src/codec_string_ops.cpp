#if defined(__linux__) && !defined(_GNU_SOURCE)
#  define _GNU_SOURCE
#endif

#include "simd_bench/codec_string_ops.h"
#include "simd_bench/simd_config.h"

#include <algorithm>
#include <cstring>
#include <string.h>
#include <unordered_map>
#include <vector>

namespace simd_bench::codec_string {

namespace {

// ----------------------------------------------------------------------------
// Internal helpers
// ----------------------------------------------------------------------------

SIMD_ALWAYS_INLINE uint64_t hash_i64_fast(int64_t key) {
    uint64_t k = static_cast<uint64_t>(key);
#if SIMD_HAS_SSE42 && SIMD_X86_64
    uint64_t h1 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, k);
    uint64_t h2 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, k ^ (k >> 32));
    return (h1 ^ (h2 << 32)) * 0x9e3779b97f4a7c15ULL;
#elif SIMD_ARM64 && defined(__ARM_FEATURE_CRC32)
    uint64_t h1 = __crc32cd(0x9e3779b9U, k);
    uint64_t h2 = __crc32cd(0xbf58476dU, k ^ (k >> 32));
    return (h1 ^ (h2 << 32)) * 0x9e3779b97f4a7c15ULL;
#else
    k ^= k >> 30;
    k *= 0xbf58476d1ce4e5b9ULL;
    k ^= k >> 27;
    k *= 0x94d049bb133111ebULL;
    k ^= k >> 31;
    return k;
#endif
}

SIMD_ALWAYS_INLINE uint16_t load_u16_unaligned(const char* p) {
    uint16_t v = 0;
    std::memcpy(&v, p, sizeof(uint16_t));
    return v;
}

SIMD_ALWAYS_INLINE uint32_t load_u32_unaligned(const char* p) {
    uint32_t v = 0;
    std::memcpy(&v, p, sizeof(uint32_t));
    return v;
}

SIMD_ALWAYS_INLINE uint64_t load_u64_unaligned(const char* p) {
    uint64_t v = 0;
    std::memcpy(&v, p, sizeof(uint64_t));
    return v;
}

#if SIMD_HAS_NEON
SIMD_ALWAYS_INLINE void neon_transpose_8x8_u8(const uint8x8_t in[8], uint8x8_t out[8]) {
    uint8x8_t a0 = vtrn1_u8(in[0], in[1]);
    uint8x8_t a1 = vtrn2_u8(in[0], in[1]);
    uint8x8_t a2 = vtrn1_u8(in[2], in[3]);
    uint8x8_t a3 = vtrn2_u8(in[2], in[3]);
    uint8x8_t a4 = vtrn1_u8(in[4], in[5]);
    uint8x8_t a5 = vtrn2_u8(in[4], in[5]);
    uint8x8_t a6 = vtrn1_u8(in[6], in[7]);
    uint8x8_t a7 = vtrn2_u8(in[6], in[7]);

    uint8x8_t b0 = vreinterpret_u8_u16(vtrn1_u16(vreinterpret_u16_u8(a0), vreinterpret_u16_u8(a2)));
    uint8x8_t b2 = vreinterpret_u8_u16(vtrn2_u16(vreinterpret_u16_u8(a0), vreinterpret_u16_u8(a2)));
    uint8x8_t b1 = vreinterpret_u8_u16(vtrn1_u16(vreinterpret_u16_u8(a1), vreinterpret_u16_u8(a3)));
    uint8x8_t b3 = vreinterpret_u8_u16(vtrn2_u16(vreinterpret_u16_u8(a1), vreinterpret_u16_u8(a3)));
    uint8x8_t b4 = vreinterpret_u8_u16(vtrn1_u16(vreinterpret_u16_u8(a4), vreinterpret_u16_u8(a6)));
    uint8x8_t b6 = vreinterpret_u8_u16(vtrn2_u16(vreinterpret_u16_u8(a4), vreinterpret_u16_u8(a6)));
    uint8x8_t b5 = vreinterpret_u8_u16(vtrn1_u16(vreinterpret_u16_u8(a5), vreinterpret_u16_u8(a7)));
    uint8x8_t b7 = vreinterpret_u8_u16(vtrn2_u16(vreinterpret_u16_u8(a5), vreinterpret_u16_u8(a7)));

    out[0] = vreinterpret_u8_u32(vtrn1_u32(vreinterpret_u32_u8(b0), vreinterpret_u32_u8(b4)));
    out[4] = vreinterpret_u8_u32(vtrn2_u32(vreinterpret_u32_u8(b0), vreinterpret_u32_u8(b4)));
    out[1] = vreinterpret_u8_u32(vtrn1_u32(vreinterpret_u32_u8(b1), vreinterpret_u32_u8(b5)));
    out[5] = vreinterpret_u8_u32(vtrn2_u32(vreinterpret_u32_u8(b1), vreinterpret_u32_u8(b5)));
    out[2] = vreinterpret_u8_u32(vtrn1_u32(vreinterpret_u32_u8(b2), vreinterpret_u32_u8(b6)));
    out[6] = vreinterpret_u8_u32(vtrn2_u32(vreinterpret_u32_u8(b2), vreinterpret_u32_u8(b6)));
    out[3] = vreinterpret_u8_u32(vtrn1_u32(vreinterpret_u32_u8(b3), vreinterpret_u32_u8(b7)));
    out[7] = vreinterpret_u8_u32(vtrn2_u32(vreinterpret_u32_u8(b3), vreinterpret_u32_u8(b7)));
}
#endif

// Fast memory-safe SIMD byte equality (uses overlapping end comparisons, never reads out-of-bounds)
SIMD_ALWAYS_INLINE bool memequal_simd(const char* a, const char* b, size_t len) {
#if SIMD_HAS_AVX2
    if (len >= 32) {
        size_t off = 0;
        for (; off + 32 < len; off += 32) {
            __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + off));
            __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + off));
            if (_mm256_movemask_epi8(_mm256_cmpeq_epi8(va, vb)) != -1) return false;
        }
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + len - 32));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + len - 32));
        return _mm256_movemask_epi8(_mm256_cmpeq_epi8(va, vb)) == -1;
    }
    if (len >= 16) {
        __m128i va0 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a));
        __m128i vb0 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b));
        __m128i va1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + len - 16));
        __m128i vb1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + len - 16));
        __m128i diff = _mm_or_si128(_mm_xor_si128(va0, vb0), _mm_xor_si128(va1, vb1));
        return _mm_testz_si128(diff, diff) != 0;
    }
#elif SIMD_HAS_NEON
    if (len >= 16) {
        size_t off = 0;
        for (; off + 16 < len; off += 16) {
            uint8x16_t va = vld1q_u8(reinterpret_cast<const uint8_t*>(a + off));
            uint8x16_t vb = vld1q_u8(reinterpret_cast<const uint8_t*>(b + off));
            if (vminvq_u8(vceqq_u8(va, vb)) != 0xFF) return false;
        }
        uint8x16_t va = vld1q_u8(reinterpret_cast<const uint8_t*>(a + len - 16));
        uint8x16_t vb = vld1q_u8(reinterpret_cast<const uint8_t*>(b + len - 16));
        return vminvq_u8(vceqq_u8(va, vb)) == 0xFF;
    }
#endif
    if (len >= 8) {
        return load_u64_unaligned(a) == load_u64_unaligned(b) &&
               load_u64_unaligned(a + len - 8) == load_u64_unaligned(b + len - 8);
    }
    if (len >= 4) {
        return load_u32_unaligned(a) == load_u32_unaligned(b) &&
               load_u32_unaligned(a + len - 4) == load_u32_unaligned(b + len - 4);
    }
    if (len >= 2) {
        return load_u16_unaligned(a) == load_u16_unaligned(b) && a[len - 1] == b[len - 1];
    }
    return len == 0 || a[0] == b[0];
}

// Choose second probe offset for 2-char SIMD substring search (ClickHouse PR #46289 style).
// Prefers nlen - 1, or a distinct byte from needle[0] if needle[0] == needle[nlen - 1].
SIMD_ALWAYS_INLINE size_t choose_second_probe_offset(const char* needle, size_t nlen) {
    size_t idx = nlen - 1;
    if (needle[idx] == needle[0]) {
        for (size_t k = nlen - 1; k >= 1; --k) {
            if (needle[k] != needle[0]) {
                idx = k;
                break;
            }
        }
    }
    return idx;
}

// Generic iterative SQL LIKE matcher ('%' = 0+, '_' = 1). Zero recursion, O(N*M) worst-case.
SIMD_NO_AUTOVEC_FN
bool like_match_one_scalar(const char* s, size_t slen, const char* p, size_t plen) {
    size_t si = 0;
    size_t pi = 0;
    size_t star_p = std::string::npos;
    size_t star_s = 0;
    while (si < slen) {
        SIMD_NO_AUTOVEC_LOOP
        if (pi < plen && (p[pi] == '_' || p[pi] == s[si])) {
            ++si;
            ++pi;
        } else if (pi < plen && p[pi] == '%') {
            star_p = pi++;
            star_s = si;
        } else if (star_p != std::string::npos) {
            pi = star_p + 1;
            si = ++star_s;
        } else {
            return false;
        }
    }
    while (pi < plen && p[pi] == '%') {
        SIMD_NO_AUTOVEC_LOOP
        ++pi;
    }
    return pi == plen;
}

// Locate row owning byte position `p` using monotonic cursor + binary search skip.
SIMD_ALWAYS_INLINE size_t advance_row_for_pos(const uint32_t* offsets, size_t n, size_t row, size_t p) {
    uint32_t p32 = static_cast<uint32_t>(p);
    if (SIMD_LIKELY(offsets[row + 1] > p32)) {
        return row;
    }
    ++row;
    if (row < n && offsets[row + 1] > p32) {
        return row;
    }
    const uint32_t* it = std::upper_bound(offsets + row + 1, offsets + n + 1, p32);
    return static_cast<size_t>((it - offsets) - 1);
}

// Whole-column SIMD literal scanner invoking callback(row, match_byte_pos) for every
// in-row match of `needle[0..nlen)` inside contiguous columnar string buffer `data[0..offsets[n])`.
template <typename Callback>
void scan_column_literal_simd(const uint32_t* offsets, const char* data, size_t n,
                              const char* needle, size_t nlen, Callback&& on_hit) {
    if (n == 0 || nlen == 0) return;
    const size_t total = static_cast<size_t>(offsets[n]);
    if (total < nlen) return;

    const size_t limit = total - nlen + 1;
    size_t row = 0;
    size_t i = 0;

    if (nlen == 1) {
        const char ch = needle[0];
#if SIMD_HAS_AVX2
        const __m256i vc = _mm256_set1_epi8(ch);
        for (; i + 32 <= limit; i += 32) {
            __m256i blk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
            uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(blk, vc)));
            while (mask != 0) {
                size_t p = i + static_cast<size_t>(ctz32(mask));
                row = advance_row_for_pos(offsets, n, row, p);
                if (p + 1 <= static_cast<size_t>(offsets[row + 1])) {
                    on_hit(row, p);
                }
                mask &= (mask - 1);
            }
        }
#elif SIMD_HAS_NEON
        const uint8x16_t vc = vdupq_n_u8(static_cast<uint8_t>(ch));
        for (; i + 16 <= limit; i += 16) {
            uint8x16_t eq = vceqq_u8(vld1q_u8(reinterpret_cast<const uint8_t*>(data + i)), vc);
            if (vmaxvq_u8(eq) != 0) {
                uint64_t nib = vget_lane_u64(
                    vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
                while (nib != 0) {
                    int bit = ctz64(nib) >> 2;
                    size_t p = i + static_cast<size_t>(bit);
                    row = advance_row_for_pos(offsets, n, row, p);
                    if (p + 1 <= static_cast<size_t>(offsets[row + 1])) {
                        on_hit(row, p);
                    }
                    nib &= ~(0xFULL << (bit * 4));
                }
            }
        }
#endif
        for (; i < limit; ++i) {
            if (data[i] == ch) {
                row = advance_row_for_pos(offsets, n, row, i);
                if (i + 1 <= static_cast<size_t>(offsets[row + 1])) {
                    on_hit(row, i);
                }
            }
        }
        return;
    }

    const size_t second_idx = choose_second_probe_offset(needle, nlen);
    const char c0 = needle[0];
    const char c1 = needle[second_idx];

#if SIMD_HAS_AVX2
    const __m256i v0 = _mm256_set1_epi8(c0);
    const __m256i v1 = _mm256_set1_epi8(c1);
    for (; i + 32 <= limit; i += 32) {
        __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + second_idx));
        __m256i eq = _mm256_and_si256(_mm256_cmpeq_epi8(b0, v0), _mm256_cmpeq_epi8(b1, v1));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(eq));
        while (mask != 0) {
            size_t p = i + static_cast<size_t>(ctz32(mask));
            if (nlen <= 2 || std::memcmp(data + p + 1, needle + 1, nlen - 1) == 0) {
                row = advance_row_for_pos(offsets, n, row, p);
                if (p + nlen <= static_cast<size_t>(offsets[row + 1])) {
                    on_hit(row, p);
                }
            }
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v0 = vdupq_n_u8(static_cast<uint8_t>(c0));
    const uint8x16_t v1 = vdupq_n_u8(static_cast<uint8_t>(c1));
    for (; i + 16 <= limit; i += 16) {
        uint8x16_t b0 = vld1q_u8(reinterpret_cast<const uint8_t*>(data + i));
        uint8x16_t b1 = vld1q_u8(reinterpret_cast<const uint8_t*>(data + i + second_idx));
        uint8x16_t eq = vandq_u8(vceqq_u8(b0, v0), vceqq_u8(b1, v1));
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nib = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            while (nib != 0) {
                int bit = ctz64(nib) >> 2;
                size_t p = i + static_cast<size_t>(bit);
                if (nlen <= 2 || std::memcmp(data + p + 1, needle + 1, nlen - 1) == 0) {
                    row = advance_row_for_pos(offsets, n, row, p);
                    if (p + nlen <= static_cast<size_t>(offsets[row + 1])) {
                        on_hit(row, p);
                    }
                }
                nib &= ~(0xFULL << (bit * 4));
            }
        }
    }
#endif
    for (; i < limit; ++i) {
        if (data[i] == c0 && data[i + second_idx] == c1) {
            if (nlen <= 2 || std::memcmp(data + i + 1, needle + 1, nlen - 1) == 0) {
                row = advance_row_for_pos(offsets, n, row, i);
                if (i + nlen <= static_cast<size_t>(offsets[row + 1])) {
                    on_hit(row, i);
                }
            }
        }
    }
}

}  // namespace

// ============================================================================
// 4.1 Bit-Packing & Bit-Unpacking (4-bit & 12-bit)
// ============================================================================

SIMD_NO_AUTOVEC_FN
void bit_pack_4bit_scalar(const uint32_t* in, size_t n, uint8_t* out) {
    size_t i = 0;
    for (; i + 1 < n; i += 2) {
        SIMD_NO_AUTOVEC_LOOP
        out[i >> 1] = static_cast<uint8_t>((in[i] & 0x0Fu) | ((in[i + 1] & 0x0Fu) << 4));
    }
    if (i < n) {
        out[i >> 1] = static_cast<uint8_t>(in[i] & 0x0Fu);
    }
}

void bit_pack_4bit_simd(const uint32_t* in, size_t n, uint8_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i mask4 = _mm256_set1_epi32(0x0F);
    const __m256i mul_nib = _mm256_set1_epi16(0x1001);  // b0 * 1 + b1 * 16
    for (; i + 32 <= n; i += 32) {
        __m256i v0 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i)), mask4);
        __m256i v1 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 8)), mask4);
        __m256i v2 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 16)), mask4);
        __m256i v3 = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 24)), mask4);

        __m256i p01 = _mm256_packus_epi32(v0, v1);
        __m256i p23 = _mm256_packus_epi32(v2, v3);
        __m256i bytes = _mm256_packus_epi16(p01, p23);
        __m256i paired16 = _mm256_maddubs_epi16(bytes, mul_nib);
        __m256i packed = _mm256_packus_epi16(paired16, paired16);
        __m128i lo = _mm256_castsi256_si128(packed);
        __m128i hi = _mm256_extracti128_si256(packed, 1);
        __m128i res = _mm_unpacklo_epi16(lo, hi);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + (i >> 1)), res);
    }
#elif SIMD_HAS_NEON
    const uint32x4_t mask4 = vdupq_n_u32(0x0Fu);
    for (; i + 16 <= n; i += 16) {
        uint32x4x2_t a = vld2q_u32(in + i);
        uint32x4x2_t b = vld2q_u32(in + i + 8);
        uint32x4_t c0 = vorrq_u32(vandq_u32(a.val[0], mask4), vshlq_n_u32(vandq_u32(a.val[1], mask4), 4));
        uint32x4_t c1 = vorrq_u32(vandq_u32(b.val[0], mask4), vshlq_n_u32(vandq_u32(b.val[1], mask4), 4));
        uint16x8_t w = vcombine_u16(vmovn_u32(c0), vmovn_u32(c1));
        vst1_u8(out + (i >> 1), vmovn_u16(w));
    }
#endif
    for (; i + 1 < n; i += 2) {
        out[i >> 1] = static_cast<uint8_t>((in[i] & 0x0Fu) | ((in[i + 1] & 0x0Fu) << 4));
    }
    if (i < n) {
        out[i >> 1] = static_cast<uint8_t>(in[i] & 0x0Fu);
    }
}

SIMD_NO_AUTOVEC_FN
void bit_unpack_4bit_scalar(const uint8_t* in, size_t n, uint32_t* out) {
    size_t i = 0;
    for (; i + 1 < n; i += 2) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b = in[i >> 1];
        out[i] = static_cast<uint32_t>(b & 0x0Fu);
        out[i + 1] = static_cast<uint32_t>(b >> 4);
    }
    if (i < n) {
        out[i] = static_cast<uint32_t>(in[i >> 1] & 0x0Fu);
    }
}

void bit_unpack_4bit_simd(const uint8_t* in, size_t n, uint32_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m128i lo_mask = _mm_set1_epi8(0x0F);
    for (; i + 32 <= n; i += 32) {
        __m128i packed = _mm_loadu_si128(reinterpret_cast<const __m128i*>(in + (i >> 1)));
        __m128i lo = _mm_and_si128(packed, lo_mask);
        __m128i hi = _mm_and_si128(_mm_srli_epi16(packed, 4), lo_mask);
        __m128i b0 = _mm_unpacklo_epi8(lo, hi);
        __m128i b1 = _mm_unpackhi_epi8(lo, hi);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), _mm256_cvtepu8_epi32(b0));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 8), _mm256_cvtepu8_epi32(_mm_srli_si128(b0, 8)));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 16), _mm256_cvtepu8_epi32(b1));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 24), _mm256_cvtepu8_epi32(_mm_srli_si128(b1, 8)));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t lo_mask = vdupq_n_u8(0x0F);
    for (; i + 32 <= n; i += 32) {
        uint8x16_t packed = vld1q_u8(in + (i >> 1));
        uint8x16_t lo = vandq_u8(packed, lo_mask);
        uint8x16_t hi = vshrq_n_u8(packed, 4);
        uint8x16_t b0 = vzip1q_u8(lo, hi);
        uint8x16_t b1 = vzip2q_u8(lo, hi);
        uint16x8_t w0 = vmovl_u8(vget_low_u8(b0));
        uint16x8_t w1 = vmovl_u8(vget_high_u8(b0));
        uint16x8_t w2 = vmovl_u8(vget_low_u8(b1));
        uint16x8_t w3 = vmovl_u8(vget_high_u8(b1));
        vst1q_u32(out + i, vmovl_u16(vget_low_u16(w0)));
        vst1q_u32(out + i + 4, vmovl_u16(vget_high_u16(w0)));
        vst1q_u32(out + i + 8, vmovl_u16(vget_low_u16(w1)));
        vst1q_u32(out + i + 12, vmovl_u16(vget_high_u16(w1)));
        vst1q_u32(out + i + 16, vmovl_u16(vget_low_u16(w2)));
        vst1q_u32(out + i + 20, vmovl_u16(vget_high_u16(w2)));
        vst1q_u32(out + i + 24, vmovl_u16(vget_low_u16(w3)));
        vst1q_u32(out + i + 28, vmovl_u16(vget_high_u16(w3)));
    }
#endif
    for (; i + 1 < n; i += 2) {
        uint8_t b = in[i >> 1];
        out[i] = static_cast<uint32_t>(b & 0x0Fu);
        out[i + 1] = static_cast<uint32_t>(b >> 4);
    }
    if (i < n) {
        out[i] = static_cast<uint32_t>(in[i >> 1] & 0x0Fu);
    }
}

SIMD_NO_AUTOVEC_FN
void bit_pack_12bit_scalar(const uint32_t* in, size_t n, uint8_t* out) {
    size_t i = 0;
    size_t o = 0;
    for (; i + 1 < n; i += 2, o += 3) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t v0 = in[i] & 0x0FFFu;
        uint32_t v1 = in[i + 1] & 0x0FFFu;
        out[o + 0] = static_cast<uint8_t>(v0 & 0xFFu);
        out[o + 1] = static_cast<uint8_t>(((v0 >> 8) & 0x0Fu) | ((v1 & 0x0Fu) << 4));
        out[o + 2] = static_cast<uint8_t>((v1 >> 4) & 0xFFu);
    }
    if (i < n) {
        uint32_t v0 = in[i] & 0x0FFFu;
        out[o + 0] = static_cast<uint8_t>(v0 & 0xFFu);
        out[o + 1] = static_cast<uint8_t>((v0 >> 8) & 0x0Fu);
    }
}

void bit_pack_12bit_simd(const uint32_t* in, size_t n, uint8_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i mask12 = _mm256_set1_epi32(0x0FFF);
    // Lane 0 gathers bytes [0,1,2, 8,9,10] into dst[0..5]; lane 1 gathers into dst[6..11].
    const __m256i shuf = _mm256_setr_epi8(
        0, 1, 2, 8, 9, 10, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1,
        -1, -1, -1, -1, -1, -1, 0, 1, 2, 8, 9, 10, -1, -1, -1, -1);
    // Guard i + 16 <= n guarantees 16-byte store at out + (i*3)/2 stays within (n*12+7)/8 bytes.
    for (; i + 16 <= n; i += 8) {
        __m256i v = _mm256_and_si256(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i)), mask12);
        // Each 64-bit lane has [v_even (bits 0..11), v_odd (bits 32..43)].
        // Shifting right by 20 places v_odd at bits 12..23 with zero overlap.
        __m256i combined = _mm256_or_si256(v, _mm256_srli_epi64(v, 20));
        __m256i shuffled = _mm256_shuffle_epi8(combined, shuf);
        __m128i packed12 = _mm_or_si128(_mm256_castsi256_si128(shuffled),
                                        _mm256_extracti128_si256(shuffled, 1));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(out + (i * 3) / 2), packed12);
    }
#elif SIMD_HAS_NEON
    const uint32x4_t mask12 = vdupq_n_u32(0x0FFFu);
    static const uint8_t kPackIdx[16] = {
        0, 1, 2, 8, 9, 10, 16, 17, 18, 24, 25, 26, 32, 32, 32, 32};
    const uint8x16_t pack_idx = vld1q_u8(kPackIdx);
    for (; i + 16 <= n; i += 8) {
        uint64x2_t a = vreinterpretq_u64_u32(vandq_u32(vld1q_u32(in + i), mask12));
        uint64x2_t b = vreinterpretq_u64_u32(vandq_u32(vld1q_u32(in + i + 4), mask12));
        a = vorrq_u64(a, vshrq_n_u64(a, 20));
        b = vorrq_u64(b, vshrq_n_u64(b, 20));
        uint8x16x2_t tbl;
        tbl.val[0] = vreinterpretq_u8_u64(a);
        tbl.val[1] = vreinterpretq_u8_u64(b);
        vst1q_u8(out + (i * 3) / 2, vqtbl2q_u8(tbl, pack_idx));
    }
#endif
    size_t o = (i * 3) / 2;
    for (; i + 1 < n; i += 2, o += 3) {
        uint32_t v0 = in[i] & 0x0FFFu;
        uint32_t v1 = in[i + 1] & 0x0FFFu;
        out[o + 0] = static_cast<uint8_t>(v0 & 0xFFu);
        out[o + 1] = static_cast<uint8_t>(((v0 >> 8) & 0x0Fu) | ((v1 & 0x0Fu) << 4));
        out[o + 2] = static_cast<uint8_t>((v1 >> 4) & 0xFFu);
    }
    if (i < n) {
        uint32_t v0 = in[i] & 0x0FFFu;
        out[o + 0] = static_cast<uint8_t>(v0 & 0xFFu);
        out[o + 1] = static_cast<uint8_t>((v0 >> 8) & 0x0Fu);
    }
}

SIMD_NO_AUTOVEC_FN
void bit_unpack_12bit_scalar(const uint8_t* in, size_t n, uint32_t* out) {
    size_t i = 0;
    size_t p = 0;
    for (; i + 1 < n; i += 2, p += 3) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t b0 = in[p + 0];
        uint32_t b1 = in[p + 1];
        uint32_t b2 = in[p + 2];
        out[i] = b0 | ((b1 & 0x0Fu) << 8);
        out[i + 1] = (b1 >> 4) | (b2 << 4);
    }
    if (i < n) {
        uint32_t b0 = in[p + 0];
        uint32_t b1 = in[p + 1];
        out[i] = b0 | ((b1 & 0x0Fu) << 8);
    }
}

void bit_unpack_12bit_simd(const uint8_t* in, size_t n, uint32_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m128i shuf_lo = _mm_setr_epi8(
        0, 1, -1, -1, 1, 2, -1, -1, 3, 4, -1, -1, 4, 5, -1, -1);
    const __m128i shuf_hi = _mm_setr_epi8(
        6, 7, -1, -1, 7, 8, -1, -1, 9, 10, -1, -1, 10, 11, -1, -1);
    const __m256i shifts = _mm256_setr_epi32(0, 4, 0, 4, 0, 4, 0, 4);
    const __m256i mask12 = _mm256_set1_epi32(0x0FFF);
    for (; i + 16 <= n; i += 8) {
        __m128i raw = _mm_loadu_si128(reinterpret_cast<const __m128i*>(in + (i * 3) / 2));
        __m128i lo = _mm_shuffle_epi8(raw, shuf_lo);
        __m128i hi = _mm_shuffle_epi8(raw, shuf_hi);
        __m256i v = _mm256_inserti128_si256(_mm256_castsi128_si256(lo), hi, 1);
        v = _mm256_and_si256(_mm256_srlv_epi32(v, shifts), mask12);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v);
    }
#elif SIMD_HAS_NEON
    static const uint8_t kLoIdx[16] = {
        0, 1, 255, 255, 1, 2, 255, 255, 3, 4, 255, 255, 4, 5, 255, 255};
    static const uint8_t kHiIdx[16] = {
        6, 7, 255, 255, 7, 8, 255, 255, 9, 10, 255, 255, 10, 11, 255, 255};
    static const int32_t kShifts[4] = {0, -4, 0, -4};
    const uint8x16_t lo_idx = vld1q_u8(kLoIdx);
    const uint8x16_t hi_idx = vld1q_u8(kHiIdx);
    const int32x4_t shifts = vld1q_s32(kShifts);
    const uint32x4_t mask12 = vdupq_n_u32(0x0FFFu);
    for (; i + 16 <= n; i += 8) {
        uint8x16_t raw = vld1q_u8(in + (i * 3) / 2);
        uint32x4_t v0 = vreinterpretq_u32_u8(vqtbl1q_u8(raw, lo_idx));
        uint32x4_t v1 = vreinterpretq_u32_u8(vqtbl1q_u8(raw, hi_idx));
        vst1q_u32(out + i, vandq_u32(vshlq_u32(v0, shifts), mask12));
        vst1q_u32(out + i + 4, vandq_u32(vshlq_u32(v1, shifts), mask12));
    }
#endif
    size_t p = (i * 3) / 2;
    for (; i + 1 < n; i += 2, p += 3) {
        uint32_t b0 = in[p + 0];
        uint32_t b1 = in[p + 1];
        uint32_t b2 = in[p + 2];
        out[i] = b0 | ((b1 & 0x0Fu) << 8);
        out[i + 1] = (b1 >> 4) | (b2 << 4);
    }
    if (i < n) {
        uint32_t b0 = in[p + 0];
        uint32_t b1 = in[p + 1];
        out[i] = b0 | ((b1 & 0x0Fu) << 8);
    }
}

// ============================================================================
// 4.2 Parquet BYTE_STREAM_SPLIT Encode & Decode (float32 4B & float64 8B)
// ============================================================================

SIMD_NO_AUTOVEC_FN
void byte_stream_split_encode_f32_scalar(const float* in, size_t n, uint8_t* out) {
    const auto* src = reinterpret_cast<const uint8_t*>(in);
    uint8_t* s0 = out;
    uint8_t* s1 = out + n;
    uint8_t* s2 = out + 2 * n;
    uint8_t* s3 = out + 3 * n;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        s0[i] = src[4 * i + 0];
        s1[i] = src[4 * i + 1];
        s2[i] = src[4 * i + 2];
        s3[i] = src[4 * i + 3];
    }
}

void byte_stream_split_encode_f32_simd(const float* in, size_t n, uint8_t* out) {
    const auto* src = reinterpret_cast<const uint8_t*>(in);
    uint8_t* s0 = out;
    uint8_t* s1 = out + n;
    uint8_t* s2 = out + 2 * n;
    uint8_t* s3 = out + 3 * n;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i shuf = _mm256_setr_epi8(
        0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15,
        0, 4, 8, 12, 1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15);
    for (; i + 32 <= n; i += 32) {
        __m256i r0 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 4 * i + 0)), shuf);
        __m256i r1 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 4 * i + 32)), shuf);
        __m256i r2 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 4 * i + 64)), shuf);
        __m256i r3 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 4 * i + 96)), shuf);

        __m256i a0 = _mm256_permute2x128_si256(r0, r2, 0x20);
        __m256i a1 = _mm256_permute2x128_si256(r0, r2, 0x31);
        __m256i a2 = _mm256_permute2x128_si256(r1, r3, 0x20);
        __m256i a3 = _mm256_permute2x128_si256(r1, r3, 0x31);

        __m256i u0 = _mm256_unpacklo_epi32(a0, a1);
        __m256i u1 = _mm256_unpackhi_epi32(a0, a1);
        __m256i u2 = _mm256_unpacklo_epi32(a2, a3);
        __m256i u3 = _mm256_unpackhi_epi32(a2, a3);

        _mm256_storeu_si256(reinterpret_cast<__m256i*>(s0 + i), _mm256_unpacklo_epi64(u0, u2));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(s1 + i), _mm256_unpackhi_epi64(u0, u2));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(s2 + i), _mm256_unpacklo_epi64(u1, u3));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(s3 + i), _mm256_unpackhi_epi64(u1, u3));
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16x4_t streams = vld4q_u8(src + 4 * i);
        vst1q_u8(s0 + i, streams.val[0]);
        vst1q_u8(s1 + i, streams.val[1]);
        vst1q_u8(s2 + i, streams.val[2]);
        vst1q_u8(s3 + i, streams.val[3]);
    }
#endif
    for (; i < n; ++i) {
        s0[i] = src[4 * i + 0];
        s1[i] = src[4 * i + 1];
        s2[i] = src[4 * i + 2];
        s3[i] = src[4 * i + 3];
    }
}

SIMD_NO_AUTOVEC_FN
void byte_stream_split_decode_f32_scalar(const uint8_t* in, size_t n, float* out) {
    auto* dst = reinterpret_cast<uint8_t*>(out);
    const uint8_t* s0 = in;
    const uint8_t* s1 = in + n;
    const uint8_t* s2 = in + 2 * n;
    const uint8_t* s3 = in + 3 * n;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        dst[4 * i + 0] = s0[i];
        dst[4 * i + 1] = s1[i];
        dst[4 * i + 2] = s2[i];
        dst[4 * i + 3] = s3[i];
    }
}

void byte_stream_split_decode_f32_simd(const uint8_t* in, size_t n, float* out) {
    auto* dst = reinterpret_cast<uint8_t*>(out);
    const uint8_t* s0 = in;
    const uint8_t* s1 = in + n;
    const uint8_t* s2 = in + 2 * n;
    const uint8_t* s3 = in + 3 * n;
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 32 <= n; i += 32) {
        __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s0 + i));
        __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s1 + i));
        __m256i b2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s2 + i));
        __m256i b3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s3 + i));

        __m256i b01_lo = _mm256_unpacklo_epi8(b0, b1);
        __m256i b01_hi = _mm256_unpackhi_epi8(b0, b1);
        __m256i b23_lo = _mm256_unpacklo_epi8(b2, b3);
        __m256i b23_hi = _mm256_unpackhi_epi8(b2, b3);

        __m256i v0 = _mm256_unpacklo_epi16(b01_lo, b23_lo);
        __m256i v1 = _mm256_unpackhi_epi16(b01_lo, b23_lo);
        __m256i v2 = _mm256_unpacklo_epi16(b01_hi, b23_hi);
        __m256i v3 = _mm256_unpackhi_epi16(b01_hi, b23_hi);

        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 0), _mm256_permute2x128_si256(v0, v1, 0x20));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 32), _mm256_permute2x128_si256(v2, v3, 0x20));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 64), _mm256_permute2x128_si256(v0, v1, 0x31));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 96), _mm256_permute2x128_si256(v2, v3, 0x31));
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16x4_t streams;
        streams.val[0] = vld1q_u8(s0 + i);
        streams.val[1] = vld1q_u8(s1 + i);
        streams.val[2] = vld1q_u8(s2 + i);
        streams.val[3] = vld1q_u8(s3 + i);
        vst4q_u8(dst + 4 * i, streams);
    }
#endif
    for (; i < n; ++i) {
        dst[4 * i + 0] = s0[i];
        dst[4 * i + 1] = s1[i];
        dst[4 * i + 2] = s2[i];
        dst[4 * i + 3] = s3[i];
    }
}

SIMD_NO_AUTOVEC_FN
void byte_stream_split_encode_f64_scalar(const double* in, size_t n, uint8_t* out) {
    const auto* src = reinterpret_cast<const uint8_t*>(in);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        const uint8_t* p = src + 8 * i;
        out[0 * n + i] = p[0];
        out[1 * n + i] = p[1];
        out[2 * n + i] = p[2];
        out[3 * n + i] = p[3];
        out[4 * n + i] = p[4];
        out[5 * n + i] = p[5];
        out[6 * n + i] = p[6];
        out[7 * n + i] = p[7];
    }
}

void byte_stream_split_encode_f64_simd(const double* in, size_t n, uint8_t* out) {
    const auto* src = reinterpret_cast<const uint8_t*>(in);
    uint8_t* s0 = out + 0 * n;
    uint8_t* s1 = out + 1 * n;
    uint8_t* s2 = out + 2 * n;
    uint8_t* s3 = out + 3 * n;
    uint8_t* s4 = out + 4 * n;
    uint8_t* s5 = out + 5 * n;
    uint8_t* s6 = out + 6 * n;
    uint8_t* s7 = out + 7 * n;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i shuf8 = _mm256_setr_epi8(
        0, 8, 1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15,
        0, 8, 1, 9, 2, 10, 3, 11, 4, 12, 5, 13, 6, 14, 7, 15);
    // Process 16 doubles (128 bytes) -> 8 streams x 16 bytes per iteration.
    for (; i + 16 <= n; i += 16) {
        __m256i r0 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 8 * i + 0)), shuf8);
        __m256i r1 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 8 * i + 32)), shuf8);
        __m256i r2 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 8 * i + 64)), shuf8);
        __m256i r3 = _mm256_shuffle_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + 8 * i + 96)), shuf8);

        __m256i a0 = _mm256_permute2x128_si256(r0, r2, 0x20);
        __m256i a1 = _mm256_permute2x128_si256(r0, r2, 0x31);
        __m256i a2 = _mm256_permute2x128_si256(r1, r3, 0x20);
        __m256i a3 = _mm256_permute2x128_si256(r1, r3, 0x31);

        __m256i u0 = _mm256_unpacklo_epi16(a0, a1);
        __m256i u1 = _mm256_unpackhi_epi16(a0, a1);
        __m256i u2 = _mm256_unpacklo_epi16(a2, a3);
        __m256i u3 = _mm256_unpackhi_epi16(a2, a3);

        __m256i w0 = _mm256_permute4x64_epi64(_mm256_unpacklo_epi32(u0, u2), _MM_SHUFFLE(3, 1, 2, 0));
        __m256i w1 = _mm256_permute4x64_epi64(_mm256_unpackhi_epi32(u0, u2), _MM_SHUFFLE(3, 1, 2, 0));
        __m256i w2 = _mm256_permute4x64_epi64(_mm256_unpacklo_epi32(u1, u3), _MM_SHUFFLE(3, 1, 2, 0));
        __m256i w3 = _mm256_permute4x64_epi64(_mm256_unpackhi_epi32(u1, u3), _MM_SHUFFLE(3, 1, 2, 0));

        _mm_storeu_si128(reinterpret_cast<__m128i*>(s0 + i), _mm256_castsi256_si128(w0));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s1 + i), _mm256_extracti128_si256(w0, 1));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s2 + i), _mm256_castsi256_si128(w1));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s3 + i), _mm256_extracti128_si256(w1, 1));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s4 + i), _mm256_castsi256_si128(w2));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s5 + i), _mm256_extracti128_si256(w2, 1));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s6 + i), _mm256_castsi256_si128(w3));
        _mm_storeu_si128(reinterpret_cast<__m128i*>(s7 + i), _mm256_extracti128_si256(w3, 1));
    }
#elif SIMD_HAS_NEON
    for (; i + 8 <= n; i += 8) {
        uint8x8_t rows[8], cols[8];
        for (int k = 0; k < 8; ++k) rows[k] = vld1_u8(src + 8 * (i + k));
        neon_transpose_8x8_u8(rows, cols);
        vst1_u8(s0 + i, cols[0]);
        vst1_u8(s1 + i, cols[1]);
        vst1_u8(s2 + i, cols[2]);
        vst1_u8(s3 + i, cols[3]);
        vst1_u8(s4 + i, cols[4]);
        vst1_u8(s5 + i, cols[5]);
        vst1_u8(s6 + i, cols[6]);
        vst1_u8(s7 + i, cols[7]);
    }
#endif
    for (; i < n; ++i) {
        const uint8_t* p = src + 8 * i;
        s0[i] = p[0]; s1[i] = p[1]; s2[i] = p[2]; s3[i] = p[3];
        s4[i] = p[4]; s5[i] = p[5]; s6[i] = p[6]; s7[i] = p[7];
    }
}

SIMD_NO_AUTOVEC_FN
void byte_stream_split_decode_f64_scalar(const uint8_t* in, size_t n, double* out) {
    auto* dst = reinterpret_cast<uint8_t*>(out);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t* p = dst + 8 * i;
        p[0] = in[0 * n + i];
        p[1] = in[1 * n + i];
        p[2] = in[2 * n + i];
        p[3] = in[3 * n + i];
        p[4] = in[4 * n + i];
        p[5] = in[5 * n + i];
        p[6] = in[6 * n + i];
        p[7] = in[7 * n + i];
    }
}

void byte_stream_split_decode_f64_simd(const uint8_t* in, size_t n, double* out) {
    auto* dst = reinterpret_cast<uint8_t*>(out);
    const uint8_t* s0 = in + 0 * n;
    const uint8_t* s1 = in + 1 * n;
    const uint8_t* s2 = in + 2 * n;
    const uint8_t* s3 = in + 3 * n;
    const uint8_t* s4 = in + 4 * n;
    const uint8_t* s5 = in + 5 * n;
    const uint8_t* s6 = in + 6 * n;
    const uint8_t* s7 = in + 7 * n;
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Process 32 doubles (256 bytes) per iteration using 3-stage unpack + permute2x128.
    for (; i + 32 <= n; i += 32) {
        __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s0 + i));
        __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s1 + i));
        __m256i b2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s2 + i));
        __m256i b3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s3 + i));
        __m256i b4 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s4 + i));
        __m256i b5 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s5 + i));
        __m256i b6 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s6 + i));
        __m256i b7 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s7 + i));

        __m256i u0 = _mm256_unpacklo_epi8(b0, b1);
        __m256i u1 = _mm256_unpackhi_epi8(b0, b1);
        __m256i u2 = _mm256_unpacklo_epi8(b2, b3);
        __m256i u3 = _mm256_unpackhi_epi8(b2, b3);
        __m256i u4 = _mm256_unpacklo_epi8(b4, b5);
        __m256i u5 = _mm256_unpackhi_epi8(b4, b5);
        __m256i u6 = _mm256_unpacklo_epi8(b6, b7);
        __m256i u7 = _mm256_unpackhi_epi8(b6, b7);

        // Low half (doubles 0..7 and 16..23)
        {
            __m256i q0 = _mm256_unpacklo_epi16(u0, u2);
            __m256i q1 = _mm256_unpackhi_epi16(u0, u2);
            __m256i q4 = _mm256_unpacklo_epi16(u4, u6);
            __m256i q5 = _mm256_unpackhi_epi16(u4, u6);

            __m256i d0 = _mm256_unpacklo_epi32(q0, q4);
            __m256i d1 = _mm256_unpackhi_epi32(q0, q4);
            __m256i d2 = _mm256_unpacklo_epi32(q1, q5);
            __m256i d3 = _mm256_unpackhi_epi32(q1, q5);

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 0), _mm256_permute2x128_si256(d0, d1, 0x20));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 32), _mm256_permute2x128_si256(d2, d3, 0x20));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 128), _mm256_permute2x128_si256(d0, d1, 0x31));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 160), _mm256_permute2x128_si256(d2, d3, 0x31));
        }
        // High half (doubles 8..15 and 24..31)
        {
            __m256i q2 = _mm256_unpacklo_epi16(u1, u3);
            __m256i q3 = _mm256_unpackhi_epi16(u1, u3);
            __m256i q6 = _mm256_unpacklo_epi16(u5, u7);
            __m256i q7 = _mm256_unpackhi_epi16(u5, u7);

            __m256i d4 = _mm256_unpacklo_epi32(q2, q6);
            __m256i d5 = _mm256_unpackhi_epi32(q2, q6);
            __m256i d6 = _mm256_unpacklo_epi32(q3, q7);
            __m256i d7 = _mm256_unpackhi_epi32(q3, q7);

            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 64), _mm256_permute2x128_si256(d4, d5, 0x20));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 96), _mm256_permute2x128_si256(d6, d7, 0x20));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 192), _mm256_permute2x128_si256(d4, d5, 0x31));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 8 * i + 224), _mm256_permute2x128_si256(d6, d7, 0x31));
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 8 <= n; i += 8) {
        uint8x8_t streams[8], rows[8];
        streams[0] = vld1_u8(s0 + i);
        streams[1] = vld1_u8(s1 + i);
        streams[2] = vld1_u8(s2 + i);
        streams[3] = vld1_u8(s3 + i);
        streams[4] = vld1_u8(s4 + i);
        streams[5] = vld1_u8(s5 + i);
        streams[6] = vld1_u8(s6 + i);
        streams[7] = vld1_u8(s7 + i);
        neon_transpose_8x8_u8(streams, rows);
        for (int k = 0; k < 8; ++k) vst1_u8(dst + 8 * (i + k), rows[k]);
    }
#endif
    for (; i < n; ++i) {
        uint8_t* p = dst + 8 * i;
        p[0] = s0[i]; p[1] = s1[i]; p[2] = s2[i]; p[3] = s3[i];
        p[4] = s4[i]; p[5] = s5[i]; p[6] = s6[i]; p[7] = s7[i];
    }
}

// ============================================================================
// 4.3 Delta Encoding & Decoding (int32 & int64)
// ============================================================================

SIMD_NO_AUTOVEC_FN
void delta_encode_i32_scalar(const int32_t* in, int32_t* out, size_t n, int32_t init_value) {
    uint32_t prev = static_cast<uint32_t>(init_value);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t cur = static_cast<uint32_t>(in[i]);
        out[i] = static_cast<int32_t>(cur - prev);
        prev = cur;
    }
}

void delta_encode_i32_simd(const int32_t* in, int32_t* out, size_t n, int32_t init_value) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256i prev_v = _mm256_set1_epi32(init_value);
    for (; i + 8 <= n; i += 8) {
        __m256i cur = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i));
        __m256i prev_lo = _mm256_permute2x128_si256(prev_v, cur, 0x21);
        __m256i shifted = _mm256_alignr_epi8(cur, prev_lo, 12);
        __m256i diff = _mm256_sub_epi32(cur, shifted);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), diff);
        prev_v = cur;
    }
#elif SIMD_HAS_NEON
    int32x4_t prev_v = vdupq_n_s32(init_value);
    for (; i + 4 <= n; i += 4) {
        int32x4_t cur = vld1q_s32(in + i);
        int32x4_t shifted = vextq_s32(prev_v, cur, 3);
        vst1q_s32(out + i, vsubq_s32(cur, shifted));
        prev_v = cur;
    }
#endif
    uint32_t prev = (i > 0) ? static_cast<uint32_t>(in[i - 1]) : static_cast<uint32_t>(init_value);
    for (; i < n; ++i) {
        uint32_t cur = static_cast<uint32_t>(in[i]);
        out[i] = static_cast<int32_t>(cur - prev);
        prev = cur;
    }
}

SIMD_NO_AUTOVEC_FN
void delta_decode_i32_scalar(const int32_t* in, int32_t* out, size_t n, int32_t init_value) {
    uint32_t acc = static_cast<uint32_t>(init_value);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += static_cast<uint32_t>(in[i]);
        out[i] = static_cast<int32_t>(acc);
    }
}

void delta_decode_i32_simd(const int32_t* in, int32_t* out, size_t n, int32_t init_value) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    const __m256i bcast7 = _mm256_set1_epi32(7);
    __m256i carry = _mm256_set1_epi32(init_value);
    for (; i + 8 <= n; i += 8) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i));
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 4));
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 8));
        __m128i lo_sum = _mm_shuffle_epi32(_mm256_castsi256_si128(x), _MM_SHUFFLE(3, 3, 3, 3));
        x = _mm256_add_epi32(x, _mm256_inserti128_si256(zero, lo_sum, 1));
        x = _mm256_add_epi32(x, carry);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), x);
        carry = _mm256_permutevar8x32_epi32(x, bcast7);
    }
#elif SIMD_HAS_NEON
    const int32x4_t zero = vdupq_n_s32(0);
    int32x4_t carry = vdupq_n_s32(init_value);
    for (; i + 4 <= n; i += 4) {
        int32x4_t x = vld1q_s32(in + i);
        x = vaddq_s32(x, vextq_s32(zero, x, 3));
        x = vaddq_s32(x, vextq_s32(zero, x, 2));
        x = vaddq_s32(x, carry);
        vst1q_s32(out + i, x);
        carry = vdupq_laneq_s32(x, 3);
    }
#endif
    uint32_t acc = (i > 0) ? static_cast<uint32_t>(out[i - 1]) : static_cast<uint32_t>(init_value);
    for (; i < n; ++i) {
        acc += static_cast<uint32_t>(in[i]);
        out[i] = static_cast<int32_t>(acc);
    }
}

SIMD_NO_AUTOVEC_FN
void delta_encode_i64_scalar(const int64_t* in, int64_t* out, size_t n, int64_t init_value) {
    uint64_t prev = static_cast<uint64_t>(init_value);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t cur = static_cast<uint64_t>(in[i]);
        out[i] = static_cast<int64_t>(cur - prev);
        prev = cur;
    }
}

void delta_encode_i64_simd(const int64_t* in, int64_t* out, size_t n, int64_t init_value) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256i prev_v = _mm256_set1_epi64x(init_value);
    for (; i + 4 <= n; i += 4) {
        __m256i cur = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i));
        __m256i prev_lo = _mm256_permute2x128_si256(prev_v, cur, 0x21);
        __m256i shifted = _mm256_alignr_epi8(cur, prev_lo, 8);
        __m256i diff = _mm256_sub_epi64(cur, shifted);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), diff);
        prev_v = cur;
    }
#elif SIMD_HAS_NEON
    int64x2_t prev_v = vdupq_n_s64(init_value);
    for (; i + 2 <= n; i += 2) {
        int64x2_t cur = vld1q_s64(in + i);
        int64x2_t shifted = vextq_s64(prev_v, cur, 1);
        vst1q_s64(out + i, vsubq_s64(cur, shifted));
        prev_v = cur;
    }
#endif
    uint64_t prev = (i > 0) ? static_cast<uint64_t>(in[i - 1]) : static_cast<uint64_t>(init_value);
    for (; i < n; ++i) {
        uint64_t cur = static_cast<uint64_t>(in[i]);
        out[i] = static_cast<int64_t>(cur - prev);
        prev = cur;
    }
}

SIMD_NO_AUTOVEC_FN
void delta_decode_i64_scalar(const int64_t* in, int64_t* out, size_t n, int64_t init_value) {
    uint64_t acc = static_cast<uint64_t>(init_value);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc += static_cast<uint64_t>(in[i]);
        out[i] = static_cast<int64_t>(acc);
    }
}

void delta_decode_i64_simd(const int64_t* in, int64_t* out, size_t n, int64_t init_value) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    __m256i carry = _mm256_set1_epi64x(init_value);
    for (; i + 4 <= n; i += 4) {
        __m256i x = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i));
        x = _mm256_add_epi64(x, _mm256_slli_si256(x, 8));
        __m256i lo1 = _mm256_permute4x64_epi64(x, _MM_SHUFFLE(1, 1, 1, 1));
        __m256i cross = _mm256_blend_epi32(zero, lo1, 0xF0);
        x = _mm256_add_epi64(x, cross);
        x = _mm256_add_epi64(x, carry);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), x);
        carry = _mm256_permute4x64_epi64(x, _MM_SHUFFLE(3, 3, 3, 3));
    }
#elif SIMD_HAS_NEON
    const int64x2_t zero = vdupq_n_s64(0);
    int64x2_t carry = vdupq_n_s64(init_value);
    for (; i + 2 <= n; i += 2) {
        int64x2_t x = vld1q_s64(in + i);
        x = vaddq_s64(x, vextq_s64(zero, x, 1));
        x = vaddq_s64(x, carry);
        vst1q_s64(out + i, x);
        carry = vdupq_laneq_s64(x, 1);
    }
#endif
    uint64_t acc = (i > 0) ? static_cast<uint64_t>(out[i - 1]) : static_cast<uint64_t>(init_value);
    for (; i < n; ++i) {
        acc += static_cast<uint64_t>(in[i]);
        out[i] = static_cast<int64_t>(acc);
    }
}

// ============================================================================
// 4.4 Dictionary Decode & Encode
// ============================================================================

SIMD_NO_AUTOVEC_FN
void dict_decode_i64_scalar(const int64_t* dict, const int32_t* codes, size_t n, int64_t* out) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = dict[codes[i]];
    }
}

void dict_decode_i64_simd(const int64_t* dict, const int32_t* codes, size_t n, int64_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    const auto* base = reinterpret_cast<const long long*>(dict);
    for (; i + 8 <= n; i += 8) {
        __m128i idx0 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(codes + i));
        __m128i idx1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(codes + i + 4));
        __m256i v0 = _mm256_i32gather_epi64(base, idx0, 8);
        __m256i v1 = _mm256_i32gather_epi64(base, idx1, 8);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 4), v1);
    }
#elif SIMD_HAS_NEON
    for (; i + 16 < n; i += 4) {
        SIMD_PREFETCH_R(dict + codes[i + 12]);
        SIMD_PREFETCH_R(dict + codes[i + 13]);
        SIMD_PREFETCH_R(dict + codes[i + 14]);
        SIMD_PREFETCH_R(dict + codes[i + 15]);
        int64_t t0 = dict[codes[i]];
        int64_t t1 = dict[codes[i + 1]];
        int64_t t2 = dict[codes[i + 2]];
        int64_t t3 = dict[codes[i + 3]];
        out[i] = t0;
        out[i + 1] = t1;
        out[i + 2] = t2;
        out[i + 3] = t3;
    }
#endif
    for (; i < n; ++i) {
        out[i] = dict[codes[i]];
    }
}

SIMD_NO_AUTOVEC_FN
void dict_decode_f32_scalar(const float* dict, const int32_t* codes, size_t n, float* out) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        out[i] = dict[codes[i]];
    }
}

void dict_decode_f32_simd(const float* dict, const int32_t* codes, size_t n, float* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    for (; i + 16 <= n; i += 16) {
        __m256i idx0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(codes + i));
        __m256i idx1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(codes + i + 8));
        __m256 v0 = _mm256_i32gather_ps(dict, idx0, 4);
        __m256 v1 = _mm256_i32gather_ps(dict, idx1, 4);
        _mm256_storeu_ps(out + i, v0);
        _mm256_storeu_ps(out + i + 8, v1);
    }
#elif SIMD_HAS_NEON
    for (; i + 16 < n; i += 4) {
        SIMD_PREFETCH_R(dict + codes[i + 12]);
        SIMD_PREFETCH_R(dict + codes[i + 13]);
        SIMD_PREFETCH_R(dict + codes[i + 14]);
        SIMD_PREFETCH_R(dict + codes[i + 15]);
        float t0 = dict[codes[i]];
        float t1 = dict[codes[i + 1]];
        float t2 = dict[codes[i + 2]];
        float t3 = dict[codes[i + 3]];
        out[i] = t0;
        out[i + 1] = t1;
        out[i + 2] = t2;
        out[i + 3] = t3;
    }
#endif
    for (; i < n; ++i) {
        out[i] = dict[codes[i]];
    }
}

SIMD_NO_AUTOVEC_FN
size_t dict_encode_i64_scalar_stdmap(const int64_t* in, size_t n, int32_t* codes_out,
                                     std::vector<int64_t>& dict_out) {
    dict_out.clear();
    std::unordered_map<int64_t, int32_t> table;
    table.reserve(256);
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        int64_t key = in[i];
        auto it = table.find(key);
        if (it != table.end()) {
            codes_out[i] = it->second;
        } else {
            int32_t code = static_cast<int32_t>(dict_out.size());
            table.emplace(key, code);
            dict_out.push_back(key);
            codes_out[i] = code;
        }
    }
    return dict_out.size();
}

namespace {

// Self-contained SwissTable-style SIMD open-addressing dictionary encoder table.
class SwissDictTable {
public:
    static constexpr int8_t kEmpty = -128;

    explicit SwissDictTable(size_t initial_cap = 256) {
        init(initial_cap);
    }

    SIMD_ALWAYS_INLINE int32_t find_or_insert(int64_t key, std::vector<int64_t>& dict_out) {
        if (SIMD_UNLIKELY(size_ * 4 >= cap_ * 3)) {
            rehash(cap_ * 2);
        }
        uint64_t h = hash_i64_fast(key);
        int8_t h2 = static_cast<int8_t>(h & 0x7Fu);
        size_t mask = cap_ - 1;
        size_t pos = (h >> 7) & mask;
        size_t step = 0;

        while (true) {
#if SIMD_X86_64
            __m128i ctrl_v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl_.data() + pos));
            uint32_t match_m = static_cast<uint32_t>(_mm_movemask_epi8(
                _mm_cmpeq_epi8(ctrl_v, _mm_set1_epi8(h2))));
            while (match_m != 0) {
                size_t slot = (pos + static_cast<size_t>(ctz32(match_m))) & mask;
                if (SIMD_LIKELY(keys_[slot] == key)) {
                    return codes_[slot];
                }
                match_m &= (match_m - 1);
            }
            uint32_t empty_m = static_cast<uint32_t>(_mm_movemask_epi8(
                _mm_cmpeq_epi8(ctrl_v, _mm_set1_epi8(kEmpty))));
            if (SIMD_LIKELY(empty_m != 0)) {
                size_t slot = (pos + static_cast<size_t>(ctz32(empty_m))) & mask;
                return insert_at(slot, h2, key, dict_out);
            }
#elif SIMD_HAS_NEON
            int8x16_t ctrl_v = vld1q_s8(ctrl_.data() + pos);
            uint8x16_t eq_h2 = vceqq_s8(ctrl_v, vdupq_n_s8(h2));
            uint64_t match_m = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq_h2), 4)), 0);
            while (match_m != 0) {
                int bit = ctz64(match_m) >> 2;
                size_t slot = (pos + static_cast<size_t>(bit)) & mask;
                if (SIMD_LIKELY(keys_[slot] == key)) {
                    return codes_[slot];
                }
                match_m &= ~(0xFULL << (bit * 4));
            }
            uint8x16_t eq_empty = vceqq_s8(ctrl_v, vdupq_n_s8(kEmpty));
            uint64_t empty_m = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq_empty), 4)), 0);
            if (SIMD_LIKELY(empty_m != 0)) {
                size_t slot = (pos + static_cast<size_t>(ctz64(empty_m) >> 2)) & mask;
                return insert_at(slot, h2, key, dict_out);
            }
#else
            size_t first_empty = cap_;
            for (size_t k = 0; k < 16; ++k) {
                int8_t c = ctrl_[pos + k];
                if (c == h2) {
                    size_t slot = (pos + k) & mask;
                    if (keys_[slot] == key) return codes_[slot];
                } else if (c == kEmpty && first_empty == cap_) {
                    first_empty = (pos + k) & mask;
                }
            }
            if (first_empty != cap_) {
                return insert_at(first_empty, h2, key, dict_out);
            }
#endif
            step += 16;
            pos = (pos + step) & mask;
        }
    }

private:
    void init(size_t cap) {
        cap_ = cap;
        size_ = 0;
        ctrl_.assign(cap_ + 16, kEmpty);
        keys_.resize(cap_);
        codes_.resize(cap_);
    }

    SIMD_ALWAYS_INLINE void set_ctrl(size_t slot, int8_t tag) {
        ctrl_[slot] = tag;
        if (slot < 16) ctrl_[slot + cap_] = tag;
    }

    SIMD_ALWAYS_INLINE int32_t insert_at(size_t slot, int8_t h2, int64_t key,
                                         std::vector<int64_t>& dict_out) {
        int32_t code = static_cast<int32_t>(dict_out.size());
        set_ctrl(slot, h2);
        keys_[slot] = key;
        codes_[slot] = code;
        ++size_;
        dict_out.push_back(key);
        return code;
    }

    void rehash(size_t new_cap) {
        std::vector<int8_t> old_ctrl = std::move(ctrl_);
        std::vector<int64_t> old_keys = std::move(keys_);
        std::vector<int32_t> old_codes = std::move(codes_);
        size_t old_cap = cap_;

        init(new_cap);
        size_t mask = cap_ - 1;

        for (size_t i = 0; i < old_cap; ++i) {
            if (old_ctrl[i] == kEmpty) continue;
            int64_t key = old_keys[i];
            int32_t code = old_codes[i];
            uint64_t h = hash_i64_fast(key);
            int8_t h2 = static_cast<int8_t>(h & 0x7Fu);
            size_t pos = (h >> 7) & mask;
            size_t step = 0;
            while (true) {
#if SIMD_X86_64
                __m128i cv = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl_.data() + pos));
                uint32_t em = static_cast<uint32_t>(_mm_movemask_epi8(
                    _mm_cmpeq_epi8(cv, _mm_set1_epi8(kEmpty))));
                if (em != 0) {
                    size_t slot = (pos + static_cast<size_t>(ctz32(em))) & mask;
                    set_ctrl(slot, h2);
                    keys_[slot] = key;
                    codes_[slot] = code;
                    ++size_;
                    break;
                }
#elif SIMD_HAS_NEON
                int8x16_t cv = vld1q_s8(ctrl_.data() + pos);
                uint8x16_t eq_empty = vceqq_s8(cv, vdupq_n_s8(kEmpty));
                uint64_t em = vget_lane_u64(
                    vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq_empty), 4)), 0);
                if (em != 0) {
                    size_t slot = (pos + static_cast<size_t>(ctz64(em) >> 2)) & mask;
                    set_ctrl(slot, h2);
                    keys_[slot] = key;
                    codes_[slot] = code;
                    ++size_;
                    break;
                }
#else
                bool placed = false;
                for (size_t k = 0; k < 16; ++k) {
                    if (ctrl_[pos + k] == kEmpty) {
                        size_t slot = (pos + k) & mask;
                        set_ctrl(slot, h2);
                        keys_[slot] = key;
                        codes_[slot] = code;
                        ++size_;
                        placed = true;
                        break;
                    }
                }
                if (placed) break;
#endif
                step += 16;
                pos = (pos + step) & mask;
            }
        }
    }

    size_t cap_ = 0;
    size_t size_ = 0;
    std::vector<int8_t> ctrl_;
    std::vector<int64_t> keys_;
    std::vector<int32_t> codes_;
};

}  // namespace

size_t dict_encode_i64_swiss_simd(const int64_t* in, size_t n, int32_t* codes_out,
                                  std::vector<int64_t>& dict_out) {
    dict_out.clear();
    dict_out.reserve(256);
    SwissDictTable table(256);
    for (size_t i = 0; i < n; ++i) {
        codes_out[i] = table.find_or_insert(in[i], dict_out);
    }
    return dict_out.size();
}

// ============================================================================
// 4.5 Run-Length Encoding (Parquet / OLAP RLE on int32)
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t rle_encode_i32_scalar(const int32_t* in, size_t n, RleRun* out) {
    if (n == 0) return 0;
    size_t runs = 0;
    int32_t cur = in[0];
    uint32_t len = 1;
    for (size_t i = 1; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (in[i] == cur) {
            ++len;
        } else {
            out[runs++] = RleRun{cur, len};
            cur = in[i];
            len = 1;
        }
    }
    out[runs++] = RleRun{cur, len};
    return runs;
}

size_t rle_encode_i32_simd(const int32_t* in, size_t n, RleRun* out) {
    if (n == 0) return 0;
    size_t runs = 0;
    size_t run_start = 0;
    size_t i = 0;

#if SIMD_HAS_AVX2
    // Compare 32 adjacent int32 pairs per iteration via cmpeq + movemask.
    // bit k == 1 iff in[i + k] != in[i + k + 1] (run boundary).
    for (; i + 33 <= n; i += 32) {
        __m256i eq0 = _mm256_cmpeq_epi32(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i)),
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 1)));
        __m256i eq1 = _mm256_cmpeq_epi32(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 8)),
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 9)));
        __m256i eq2 = _mm256_cmpeq_epi32(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 16)),
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 17)));
        __m256i eq3 = _mm256_cmpeq_epi32(
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 24)),
            _mm256_loadu_si256(reinterpret_cast<const __m256i*>(in + i + 25)));

        uint32_t m0 = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(eq0)));
        uint32_t m1 = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(eq1)));
        uint32_t m2 = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(eq2)));
        uint32_t m3 = static_cast<uint32_t>(_mm256_movemask_ps(_mm256_castsi256_ps(eq3)));
        uint32_t diff = ~(m0 | (m1 << 8) | (m2 << 16) | (m3 << 24));
        if (diff == 0) {
            continue;
        }
        while (diff != 0) {
            size_t end_pos = i + static_cast<size_t>(ctz32(diff)) + 1;
            out[runs++] = RleRun{in[run_start], static_cast<uint32_t>(end_pos - run_start)};
            run_start = end_pos;
            diff &= (diff - 1);
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 17 <= n; i += 16) {
        uint32x4_t eq0 = vceqq_s32(vld1q_s32(in + i), vld1q_s32(in + i + 1));
        uint32x4_t eq1 = vceqq_s32(vld1q_s32(in + i + 4), vld1q_s32(in + i + 5));
        uint32x4_t eq2 = vceqq_s32(vld1q_s32(in + i + 8), vld1q_s32(in + i + 9));
        uint32x4_t eq3 = vceqq_s32(vld1q_s32(in + i + 12), vld1q_s32(in + i + 13));
        uint32x4_t all_eq = vandq_u32(vandq_u32(eq0, eq1), vandq_u32(eq2, eq3));
        if (vminvq_u32(all_eq) != 0) {
            continue;
        }
        for (size_t k = 0; k < 16; ++k) {
            if (in[i + k] != in[i + k + 1]) {
                size_t end_pos = i + k + 1;
                out[runs++] = RleRun{in[run_start], static_cast<uint32_t>(end_pos - run_start)};
                run_start = end_pos;
            }
        }
    }
#endif

    for (; i + 1 < n; ++i) {
        if (in[i] != in[i + 1]) {
            size_t end_pos = i + 1;
            out[runs++] = RleRun{in[run_start], static_cast<uint32_t>(end_pos - run_start)};
            run_start = end_pos;
        }
    }
    out[runs++] = RleRun{in[run_start], static_cast<uint32_t>(n - run_start)};
    return runs;
}

SIMD_NO_AUTOVEC_FN
size_t rle_decode_i32_scalar(const RleRun* runs, size_t num_runs, int32_t* out) {
    size_t pos = 0;
    for (size_t r = 0; r < num_runs; ++r) {
        int32_t val = runs[r].value;
        uint32_t len = runs[r].length;
        for (uint32_t k = 0; k < len; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            out[pos++] = val;
        }
    }
    return pos;
}

size_t rle_decode_i32_simd(const RleRun* runs, size_t num_runs, int32_t* out) {
    size_t pos = 0;
    for (size_t r = 0; r < num_runs; ++r) {
        const int32_t val = runs[r].value;
        const size_t len = static_cast<size_t>(runs[r].length);
        int32_t* dst = out + pos;
        pos += len;

#if SIMD_HAS_AVX2
        if (len >= 8) {
            const __m256i v = _mm256_set1_epi32(val);
            size_t k = 0;
            for (; k + 32 <= len; k += 32) {
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + k), v);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + k + 8), v);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + k + 16), v);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + k + 24), v);
            }
            for (; k + 8 <= len; k += 8) {
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + k), v);
            }
            if (k < len) {
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + len - 8), v);
            }
        } else if (len >= 4) {
            const __m128i v = _mm_set1_epi32(val);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(dst), v);
            _mm_storeu_si128(reinterpret_cast<__m128i*>(dst + len - 4), v);
        } else {
            for (size_t k = 0; k < len; ++k) dst[k] = val;
        }
#elif SIMD_HAS_NEON
        if (len >= 4) {
            const int32x4_t v = vdupq_n_s32(val);
            size_t k = 0;
            for (; k + 16 <= len; k += 16) {
                vst1q_s32(dst + k, v);
                vst1q_s32(dst + k + 4, v);
                vst1q_s32(dst + k + 8, v);
                vst1q_s32(dst + k + 12, v);
            }
            for (; k + 4 <= len; k += 4) {
                vst1q_s32(dst + k, v);
            }
            if (k < len) {
                vst1q_s32(dst + len - 4, v);
            }
        } else {
            for (size_t k = 0; k < len; ++k) dst[k] = val;
        }
#else
        for (size_t k = 0; k < len; ++k) dst[k] = val;
#endif
    }
    return pos;
}

// ============================================================================
// 5.1 Column String Equality & Lexicographical Compare
// ============================================================================

SIMD_NO_AUTOVEC_FN
void fixed16_eq_scalar(const char* a, const char* b, size_t n, uint8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        const char* pa = a + i * 16;
        const char* pb = b + i * 16;
        uint8_t eq = 1;
        for (size_t k = 0; k < 16; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            if (pa[k] != pb[k]) {
                eq = 0;
                break;
            }
        }
        out[i] = eq;
    }
}

void fixed16_eq_memcmp(const char* a, const char* b, size_t n, uint8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        out[i] = (std::memcmp(a + i * 16, b + i * 16, 16) == 0) ? 1 : 0;
    }
}

void fixed16_eq_simd(const char* a, const char* b, size_t n, uint8_t* out) {
#if SIMD_HAS_AVX2
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        __m256i va0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i * 16));
        __m256i vb0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i * 16));
        __m256i va1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + (i + 2) * 16));
        __m256i vb1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + (i + 2) * 16));
        uint32_t m0 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(va0, vb0)));
        uint32_t m1 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(va1, vb1)));
        out[i + 0] = static_cast<uint8_t>((m0 & 0xFFFFu) == 0xFFFFu);
        out[i + 1] = static_cast<uint8_t>((m0 >> 16) == 0xFFFFu);
        out[i + 2] = static_cast<uint8_t>((m1 & 0xFFFFu) == 0xFFFFu);
        out[i + 3] = static_cast<uint8_t>((m1 >> 16) == 0xFFFFu);
    }
    for (; i + 2 <= n; i += 2) {
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i * 16));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i * 16));
        uint32_t m = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(va, vb)));
        out[i] = static_cast<uint8_t>((m & 0xFFFFu) == 0xFFFFu);
        out[i + 1] = static_cast<uint8_t>((m >> 16) == 0xFFFFu);
    }
    if (i < n) {
        __m128i va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i * 16));
        __m128i vb = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i * 16));
        out[i] = static_cast<uint8_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(va, vb)) == 0xFFFF);
    }
#elif SIMD_X86_64
    for (size_t i = 0; i < n; ++i) {
        __m128i va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i * 16));
        __m128i vb = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i * 16));
        out[i] = (_mm_movemask_epi8(_mm_cmpeq_epi8(va, vb)) == 0xFFFF) ? 1 : 0;
    }
#elif SIMD_HAS_NEON
    for (size_t i = 0; i < n; ++i) {
        uint8x16_t va = vld1q_u8(reinterpret_cast<const uint8_t*>(a + i * 16));
        uint8x16_t vb = vld1q_u8(reinterpret_cast<const uint8_t*>(b + i * 16));
        out[i] = (vminvq_u8(vceqq_u8(va, vb)) == 0xFF) ? 1 : 0;
    }
#else
    fixed16_eq_scalar(a, b, n, out);
#endif
}

SIMD_NO_AUTOVEC_FN
void fixed16_cmp_scalar(const char* a, const char* b, size_t n, int8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        const auto* pa = reinterpret_cast<const uint8_t*>(a + i * 16);
        const auto* pb = reinterpret_cast<const uint8_t*>(b + i * 16);
        int8_t res = 0;
        for (size_t k = 0; k < 16; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            if (pa[k] != pb[k]) {
                res = (pa[k] < pb[k]) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
                break;
            }
        }
        out[i] = res;
    }
}

void fixed16_cmp_memcmp(const char* a, const char* b, size_t n, int8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        int c = std::memcmp(a + i * 16, b + i * 16, 16);
        out[i] = (c < 0) ? static_cast<int8_t>(-1) : (c > 0 ? static_cast<int8_t>(1) : static_cast<int8_t>(0));
    }
}

void fixed16_cmp_simd(const char* a, const char* b, size_t n, int8_t* out) {
#if SIMD_HAS_AVX2
    size_t i = 0;
    for (; i + 2 <= n; i += 2) {
        __m256i va = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(a + i * 16));
        __m256i vb = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(b + i * 16));
        uint32_t diff = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(va, vb)));
        uint32_t d0 = diff & 0xFFFFu;
        if (d0 == 0) {
            out[i] = 0;
        } else {
            int pos = ctz32(d0);
            uint8_t ca = static_cast<uint8_t>(a[i * 16 + pos]);
            uint8_t cb = static_cast<uint8_t>(b[i * 16 + pos]);
            out[i] = (ca < cb) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
        }
        uint32_t d1 = diff >> 16;
        if (d1 == 0) {
            out[i + 1] = 0;
        } else {
            int pos = ctz32(d1);
            uint8_t ca = static_cast<uint8_t>(a[(i + 1) * 16 + pos]);
            uint8_t cb = static_cast<uint8_t>(b[(i + 1) * 16 + pos]);
            out[i + 1] = (ca < cb) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
        }
    }
    if (i < n) {
        __m128i va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i * 16));
        __m128i vb = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i * 16));
        uint32_t diff = (~static_cast<uint32_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(va, vb)))) & 0xFFFFu;
        if (diff == 0) {
            out[i] = 0;
        } else {
            int pos = ctz32(diff);
            uint8_t ca = static_cast<uint8_t>(a[i * 16 + pos]);
            uint8_t cb = static_cast<uint8_t>(b[i * 16 + pos]);
            out[i] = (ca < cb) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
        }
    }
#elif SIMD_X86_64
    for (size_t i = 0; i < n; ++i) {
        __m128i va = _mm_loadu_si128(reinterpret_cast<const __m128i*>(a + i * 16));
        __m128i vb = _mm_loadu_si128(reinterpret_cast<const __m128i*>(b + i * 16));
        uint32_t diff = (~static_cast<uint32_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(va, vb)))) & 0xFFFFu;
        if (diff == 0) {
            out[i] = 0;
        } else {
            int pos = ctz32(diff);
            uint8_t ca = static_cast<uint8_t>(a[i * 16 + pos]);
            uint8_t cb = static_cast<uint8_t>(b[i * 16 + pos]);
            out[i] = (ca < cb) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
        }
    }
#elif SIMD_HAS_NEON
    for (size_t i = 0; i < n; ++i) {
        const auto* pa = reinterpret_cast<const uint8_t*>(a + i * 16);
        const auto* pb = reinterpret_cast<const uint8_t*>(b + i * 16);
        uint8x16_t neq = vmvnq_u8(vceqq_u8(vld1q_u8(pa), vld1q_u8(pb)));
        if (vmaxvq_u8(neq) == 0) {
            out[i] = 0;
        } else {
            uint64_t nib = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(neq), 4)), 0);
            int pos = ctz64(nib) >> 2;
            out[i] = (pa[pos] < pb[pos]) ? static_cast<int8_t>(-1) : static_cast<int8_t>(1);
        }
    }
#else
    fixed16_cmp_scalar(a, b, n, out);
#endif
}

SIMD_NO_AUTOVEC_FN
void varlen_str_eq_scalar(const uint32_t* off_a, const char* data_a,
                          const uint32_t* off_b, const char* data_b,
                          size_t n, uint8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        uint32_t sa = off_a[i], la = off_a[i + 1] - sa;
        uint32_t sb = off_b[i], lb = off_b[i + 1] - sb;
        if (la != lb) {
            out[i] = 0;
            continue;
        }
        const char* pa = data_a + sa;
        const char* pb = data_b + sb;
        uint8_t eq = 1;
        for (uint32_t k = 0; k < la; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            if (pa[k] != pb[k]) {
                eq = 0;
                break;
            }
        }
        out[i] = eq;
    }
}

void varlen_str_eq_memcmp(const uint32_t* off_a, const char* data_a,
                          const uint32_t* off_b, const char* data_b,
                          size_t n, uint8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        uint32_t sa = off_a[i], la = off_a[i + 1] - sa;
        uint32_t sb = off_b[i], lb = off_b[i + 1] - sb;
        if (la != lb) {
            out[i] = 0;
        } else {
            out[i] = (la == 0 || std::memcmp(data_a + sa, data_b + sb, la) == 0) ? 1 : 0;
        }
    }
}

void varlen_str_eq_simd(const uint32_t* off_a, const char* data_a,
                        const uint32_t* off_b, const char* data_b,
                        size_t n, uint8_t* out) {
    for (size_t i = 0; i < n; ++i) {
        uint32_t sa = off_a[i], la = off_a[i + 1] - sa;
        uint32_t sb = off_b[i], lb = off_b[i + 1] - sb;
        if (la != lb) {
            out[i] = 0;
        } else {
            out[i] = memequal_simd(data_a + sa, data_b + sb, la) ? 1 : 0;
        }
    }
}

// ============================================================================
// 5.2 Substring Search (Scalar, memmem, 1-char SIMD, 2-char SIMD, Volnitsky)
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t substr_find_scalar_naive(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    const size_t limit = hlen - nlen + 1;
    const char first = needle[0];
    for (size_t i = 0; i < limit; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (haystack[i] == first) {
            size_t j = 1;
            while (j < nlen && haystack[i + j] == needle[j]) {
                SIMD_NO_AUTOVEC_LOOP
                ++j;
            }
            if (j == nlen) return i;
        }
    }
    return std::string::npos;
}

size_t substr_find_memmem(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
#if defined(__linux__) || defined(__APPLE__)
    const void* p = ::memmem(haystack, hlen, needle, nlen);
    return p ? static_cast<size_t>(static_cast<const char*>(p) - haystack) : std::string::npos;
#else
    return substr_find_simd_2char(haystack, hlen, needle, nlen);
#endif
}

size_t substr_find_simd_1char(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    const size_t limit = hlen - nlen + 1;
    const char first_ch = needle[0];
    size_t i = 0;

#if SIMD_HAS_AVX2
    const __m256i first = _mm256_set1_epi8(first_ch);
    for (; i + 32 <= limit; i += 32) {
        __m256i blk = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(haystack + i));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(blk, first)));
        while (mask != 0) {
            int bit = ctz32(mask);
            if (nlen == 1 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 1) == 0) {
                return i + static_cast<size_t>(bit);
            }
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t first = vdupq_n_u8(static_cast<uint8_t>(first_ch));
    for (; i + 16 <= limit; i += 16) {
        uint8x16_t eq = vceqq_u8(vld1q_u8(reinterpret_cast<const uint8_t*>(haystack + i)), first);
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nib = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            while (nib != 0) {
                int bit = ctz64(nib) >> 2;
                if (nlen == 1 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 1) == 0) {
                    return i + static_cast<size_t>(bit);
                }
                nib &= ~(0xFULL << (bit * 4));
            }
        }
    }
#endif
    for (; i < limit; ++i) {
        if (haystack[i] == first_ch) {
            if (nlen == 1 || std::memcmp(haystack + i + 1, needle + 1, nlen - 1) == 0) {
                return i;
            }
        }
    }
    return std::string::npos;
}

size_t substr_find_simd_2char(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    if (nlen == 1) {
        const void* p = std::memchr(haystack, needle[0], hlen);
        return p ? static_cast<size_t>(static_cast<const char*>(p) - haystack) : std::string::npos;
    }

    const size_t limit = hlen - nlen + 1;
    const size_t second_idx = choose_second_probe_offset(needle, nlen);
    const char c0 = needle[0];
    const char c1 = needle[second_idx];
    size_t i = 0;

#if SIMD_HAS_AVX2
    const __m256i v0 = _mm256_set1_epi8(c0);
    const __m256i v1 = _mm256_set1_epi8(c1);
    for (; i + 32 <= limit; i += 32) {
        __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(haystack + i));
        __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(haystack + i + second_idx));
        __m256i eq = _mm256_and_si256(_mm256_cmpeq_epi8(b0, v0), _mm256_cmpeq_epi8(b1, v1));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(eq));
        while (mask != 0) {
            int bit = ctz32(mask);
            if (nlen == 2 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 1) == 0) {
                return i + static_cast<size_t>(bit);
            }
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v0 = vdupq_n_u8(static_cast<uint8_t>(c0));
    const uint8x16_t v1 = vdupq_n_u8(static_cast<uint8_t>(c1));
    for (; i + 16 <= limit; i += 16) {
        uint8x16_t b0 = vld1q_u8(reinterpret_cast<const uint8_t*>(haystack + i));
        uint8x16_t b1 = vld1q_u8(reinterpret_cast<const uint8_t*>(haystack + i + second_idx));
        uint8x16_t eq = vandq_u8(vceqq_u8(b0, v0), vceqq_u8(b1, v1));
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nib = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            while (nib != 0) {
                int bit = ctz64(nib) >> 2;
                if (nlen == 2 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 1) == 0) {
                    return i + static_cast<size_t>(bit);
                }
                nib &= ~(0xFULL << (bit * 4));
            }
        }
    }
#endif
    for (; i < limit; ++i) {
        if (haystack[i] == c0 && haystack[i + second_idx] == c1) {
            if (nlen == 2 || std::memcmp(haystack + i + 1, needle + 1, nlen - 1) == 0) {
                return i;
            }
        }
    }
    return std::string::npos;
}

VolnitskySearcher::VolnitskySearcher(const char* needle, size_t nlen)
    : needle_(needle, nlen) {
    if (nlen >= 2 && nlen <= 255) {
        hash_.assign(kHashSize, 0);
        // Insert 2-byte ngrams in reverse order so earlier haystack starts are checked first.
        for (int i = static_cast<int>(nlen) - 2; i >= 0; --i) {
            size_t cell = static_cast<size_t>(load_u16_unaligned(needle + i));
            while (hash_[cell] != 0) {
                cell = (cell + 1) & (kHashSize - 1);
            }
            hash_[cell] = static_cast<uint8_t>(i + 1);
        }
        use_volnitsky_ = true;
    }
}

size_t VolnitskySearcher::search(const char* haystack, size_t hlen) const {
    const size_t nlen = needle_.size();
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    if (!use_volnitsky_ || hlen < 2 * nlen + 64) {
        return substr_find_simd_2char(haystack, hlen, needle_.data(), nlen);
    }

    const size_t step = nlen - 1;
    const size_t limit = hlen - nlen;
    const uint8_t* htab = hash_.data();
    const char* ndata = needle_.data();

    size_t pos = step - 1;
    for (; pos <= limit; pos += step) {
        size_t cell = static_cast<size_t>(load_u16_unaligned(haystack + pos));
        if (SIMD_UNLIKELY(htab[cell] != 0)) {
            size_t best = std::string::npos;
            do {
                size_t candidate = pos - static_cast<size_t>(htab[cell] - 1);
                if (candidate < best && std::memcmp(haystack + candidate, ndata, nlen) == 0) {
                    best = candidate;
                }
                cell = (cell + 1) & (kHashSize - 1);
            } while (htab[cell] != 0);
            if (best != std::string::npos) return best;
        }
    }

    const size_t tail_start = pos - step + 1;
    if (tail_start + nlen <= hlen) {
        size_t rel = substr_find_simd_2char(haystack + tail_start, hlen - tail_start, ndata, nlen);
        if (rel != std::string::npos) return tail_start + rel;
    }
    return std::string::npos;
}

size_t substr_find_volnitsky(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    if (nlen < 2 || nlen > 255 || hlen < 2 * nlen + 64) {
        return substr_find_simd_2char(haystack, hlen, needle, nlen);
    }

    // Standalone one-shot Volnitsky uses a 4 KB L1d-resident hash table (fast zero-init).
    static constexpr size_t kSmallHashSize = 4096;
    static constexpr size_t kSmallMask = kSmallHashSize - 1;
    uint8_t htab[kSmallHashSize];
    std::memset(htab, 0, sizeof(htab));

    auto hash16 = [](uint16_t ng) -> size_t {
        return static_cast<size_t>(static_cast<uint16_t>(ng * 40503u) >> 4);
    };

    for (int i = static_cast<int>(nlen) - 2; i >= 0; --i) {
        size_t cell = hash16(load_u16_unaligned(needle + i));
        while (htab[cell] != 0) {
            cell = (cell + 1) & kSmallMask;
        }
        htab[cell] = static_cast<uint8_t>(i + 1);
    }

    const size_t step = nlen - 1;
    const size_t limit = hlen - nlen;
    size_t pos = step - 1;
    for (; pos <= limit; pos += step) {
        size_t cell = hash16(load_u16_unaligned(haystack + pos));
        if (SIMD_UNLIKELY(htab[cell] != 0)) {
            size_t best = std::string::npos;
            do {
                size_t candidate = pos - static_cast<size_t>(htab[cell] - 1);
                if (candidate < best && std::memcmp(haystack + candidate, needle, nlen) == 0) {
                    best = candidate;
                }
                cell = (cell + 1) & kSmallMask;
            } while (htab[cell] != 0);
            if (best != std::string::npos) return best;
        }
    }

    const size_t tail_start = pos - step + 1;
    if (tail_start + nlen <= hlen) {
        size_t rel = substr_find_simd_2char(haystack + tail_start, hlen - tail_start, needle, nlen);
        if (rel != std::string::npos) return tail_start + rel;
    }
    return std::string::npos;
}

// ============================================================================
// 5.3 String Split (delimiter -> token (offset, length) spans)
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t string_split_scalar(const char* s, size_t n, char delim, StringSpan* out) {
    size_t count = 0;
    uint32_t start = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (s[i] == delim) {
            uint32_t pos = static_cast<uint32_t>(i);
            out[count++] = StringSpan{start, pos - start};
            start = pos + 1;
        }
    }
    out[count++] = StringSpan{start, static_cast<uint32_t>(n) - start};
    return count;
}

size_t string_split_simd(const char* s, size_t n, char delim, StringSpan* out) {
    size_t count = 0;
    uint32_t start = 0;
    size_t i = 0;

#if SIMD_HAS_AVX2
    const __m256i vd = _mm256_set1_epi8(delim);
    for (; i + 64 <= n; i += 64) {
        uint32_t m0 = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)), vd)));
        uint32_t m1 = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 32)), vd)));
        uint64_t mask = (static_cast<uint64_t>(m1) << 32) | m0;
        while (mask != 0) {
            uint32_t pos = static_cast<uint32_t>(i + static_cast<size_t>(ctz64(mask)));
            out[count++] = StringSpan{start, pos - start};
            start = pos + 1;
            mask &= (mask - 1);
        }
    }
    for (; i + 32 <= n; i += 32) {
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)), vd)));
        while (mask != 0) {
            uint32_t pos = static_cast<uint32_t>(i + static_cast<size_t>(ctz32(mask)));
            out[count++] = StringSpan{start, pos - start};
            start = pos + 1;
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t vd = vdupq_n_u8(static_cast<uint8_t>(delim));
    for (; i + 16 <= n; i += 16) {
        uint8x16_t eq = vceqq_u8(vld1q_u8(reinterpret_cast<const uint8_t*>(s + i)), vd);
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nib = vget_lane_u64(
                vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            while (nib != 0) {
                int bit = ctz64(nib) >> 2;
                uint32_t pos = static_cast<uint32_t>(i + static_cast<size_t>(bit));
                out[count++] = StringSpan{start, pos - start};
                start = pos + 1;
                nib &= ~(0xFULL << (bit * 4));
            }
        }
    }
#endif
    for (; i < n; ++i) {
        if (s[i] == delim) {
            uint32_t pos = static_cast<uint32_t>(i);
            out[count++] = StringSpan{start, pos - start};
            start = pos + 1;
        }
    }
    out[count++] = StringSpan{start, static_cast<uint32_t>(n) - start};
    return count;
}

// ============================================================================
// 5.4 SQL LIKE Matching & 5.5 SIMD Literal Prefilter
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t like_match_batch_scalar(const uint32_t* offsets, const char* data, size_t n,
                               const char* pattern, size_t plen, uint8_t* out) {
    size_t matched = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t s = offsets[i];
        uint32_t len = offsets[i + 1] - s;
        uint8_t hit = like_match_one_scalar(data + s, len, pattern, plen) ? 1 : 0;
        out[i] = hit;
        matched += hit;
    }
    return matched;
}

size_t simd_prefilter_literal_batch(const uint32_t* offsets, const char* data, size_t n,
                                    const char* anchor, size_t alen, uint8_t* out) {
    if (n == 0) return 0;
    if (alen == 0) {
        std::memset(out, 1, n);
        return n;
    }
    std::memset(out, 0, n);
    size_t matched = 0;
    scan_column_literal_simd(offsets, data, n, anchor, alen, [&](size_t row, size_t) {
        if (out[row] == 0) {
            out[row] = 1;
            ++matched;
        }
    });
    return matched;
}

size_t like_match_batch_simd(const uint32_t* offsets, const char* data, size_t n,
                             const char* pattern, size_t plen, uint8_t* out) {
    if (n == 0) return 0;

    // Normalize consecutive '%' wildcards and inspect wildcard structure.
    std::string norm;
    norm.reserve(plen);
    bool has_underscore = false;
    for (size_t i = 0; i < plen; ++i) {
        if (pattern[i] == '%') {
            if (norm.empty() || norm.back() != '%') norm.push_back('%');
        } else {
            if (pattern[i] == '_') has_underscore = true;
            norm.push_back(pattern[i]);
        }
    }

    if (norm == "%") {
        std::memset(out, 1, n);
        return n;
    }

    if (!has_underscore) {
        // Split normalized pattern on '%'.
        const bool lead_pct = !norm.empty() && norm.front() == '%';
        const bool trail_pct = !norm.empty() && norm.back() == '%';

        std::vector<std::string> parts;
        size_t pos = 0;
        while (pos < norm.size()) {
            while (pos < norm.size() && norm[pos] == '%') ++pos;
            if (pos >= norm.size()) break;
            size_t end = norm.find('%', pos);
            if (end == std::string::npos) end = norm.size();
            parts.emplace_back(norm.data() + pos, end - pos);
            pos = end;
        }

        // Fast-path 1: Exact match (no '%')
        if (!lead_pct && !trail_pct && parts.size() <= 1) {
            const char* lit = parts.empty() ? "" : parts[0].data();
            const size_t llen = parts.empty() ? 0 : parts[0].size();
            size_t matched = 0;
            for (size_t i = 0; i < n; ++i) {
                uint32_t s = offsets[i];
                size_t len = offsets[i + 1] - s;
                uint8_t hit = (len == llen && memequal_simd(data + s, lit, llen)) ? 1 : 0;
                out[i] = hit;
                matched += hit;
            }
            return matched;
        }

        // Fast-path 2: Prefix match (`prefix%`) with hoisted pattern preload
        if (!lead_pct && trail_pct && parts.size() == 1) {
            const char* lit = parts[0].data();
            const size_t llen = parts[0].size();
            size_t matched = 0;
            if (llen >= 8 && llen <= 16) {
                const uint64_t h0 = load_u64_unaligned(lit);
                const uint64_t h1 = load_u64_unaligned(lit + llen - 8);
                const size_t tail_off = llen - 8;
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    size_t len = offsets[i + 1] - s;
                    uint8_t hit = (len >= llen && load_u64_unaligned(data + s) == h0 &&
                                   load_u64_unaligned(data + s + tail_off) == h1) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            } else if (llen >= 4 && llen < 8) {
                const uint32_t h0 = load_u32_unaligned(lit);
                const uint32_t h1 = load_u32_unaligned(lit + llen - 4);
                const size_t tail_off = llen - 4;
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    size_t len = offsets[i + 1] - s;
                    uint8_t hit = (len >= llen && load_u32_unaligned(data + s) == h0 &&
                                   load_u32_unaligned(data + s + tail_off) == h1) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            } else {
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    size_t len = offsets[i + 1] - s;
                    uint8_t hit = (len >= llen && memequal_simd(data + s, lit, llen)) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            }
            return matched;
        }

        // Fast-path 3: Suffix match (`%suffix`) with hoisted pattern preload
        if (lead_pct && !trail_pct && parts.size() == 1) {
            const char* lit = parts[0].data();
            const size_t llen = parts[0].size();
            size_t matched = 0;
            if (llen >= 8 && llen <= 16) {
                const uint64_t h0 = load_u64_unaligned(lit);
                const uint64_t h1 = load_u64_unaligned(lit + llen - 8);
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    uint32_t e = offsets[i + 1];
                    size_t len = e - s;
                    uint8_t hit = (len >= llen && load_u64_unaligned(data + e - 8) == h1 &&
                                   load_u64_unaligned(data + e - llen) == h0) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            } else if (llen >= 4 && llen < 8) {
                const uint32_t h0 = load_u32_unaligned(lit);
                const uint32_t h1 = load_u32_unaligned(lit + llen - 4);
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    uint32_t e = offsets[i + 1];
                    size_t len = e - s;
                    uint8_t hit = (len >= llen && load_u32_unaligned(data + e - 4) == h1 &&
                                   load_u32_unaligned(data + e - llen) == h0) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            } else {
                for (size_t i = 0; i < n; ++i) {
                    uint32_t s = offsets[i];
                    size_t len = offsets[i + 1] - s;
                    uint8_t hit = (len >= llen && memequal_simd(data + s + len - llen, lit, llen)) ? 1 : 0;
                    out[i] = hit;
                    matched += hit;
                }
            }
            return matched;
        }

        // Fast-path 4: Single substring (`%needle%`) -> whole-column 2-char SIMD scan
        if (lead_pct && trail_pct && parts.size() == 1) {
            return simd_prefilter_literal_batch(offsets, data, n,
                                                parts[0].data(), parts[0].size(), out);
        }

        // Fast-path 5: Multi-substring (`%foo%bar%...%`) -> whole-column SIMD prefilter on first
        // literal + greedy SIMD suffix verification (each row checked at most once).
        if (lead_pct && trail_pct && parts.size() >= 2) {
            std::memset(out, 0, n);
            size_t matched = 0;
            size_t last_checked_row = n;
            const std::string& first = parts[0];

            scan_column_literal_simd(offsets, data, n, first.data(), first.size(),
                                     [&](size_t row, size_t hit_pos) {
                if (row == last_checked_row) return;
                last_checked_row = row;

                size_t cur = hit_pos + first.size();
                const size_t row_end = static_cast<size_t>(offsets[row + 1]);
                bool ok = true;
                for (size_t p = 1; p < parts.size(); ++p) {
                    const std::string& part = parts[p];
                    if (cur + part.size() > row_end) {
                        ok = false;
                        break;
                    }
                    size_t rel = substr_find_simd_2char(data + cur, row_end - cur,
                                                        part.data(), part.size());
                    if (rel == std::string::npos) {
                        ok = false;
                        break;
                    }
                    cur += rel + part.size();
                }
                if (ok) {
                    out[row] = 1;
                    ++matched;
                }
            });
            return matched;
        }

        // Fast-path 6: `prefix%suffix`
        if (!lead_pct && !trail_pct && parts.size() == 2) {
            const std::string& pre = parts[0];
            const std::string& suf = parts[1];
            const size_t min_len = pre.size() + suf.size();
            size_t matched = 0;
            for (size_t i = 0; i < n; ++i) {
                uint32_t s = offsets[i];
                size_t len = offsets[i + 1] - s;
                uint8_t hit = (len >= min_len &&
                               memequal_simd(data + s, pre.data(), pre.size()) &&
                               memequal_simd(data + s + len - suf.size(), suf.data(), suf.size()))
                                  ? 1
                                  : 0;
                out[i] = hit;
                matched += hit;
            }
            return matched;
        }
    }

    // General pattern (contains '_' or complex anchors): extract longest literal >= 2 bytes
    // for whole-column SIMD prefiltering, then verify candidates with exact LIKE matcher.
    size_t best_pos = 0, best_len = 0;
    for (size_t i = 0; i < norm.size();) {
        if (norm[i] == '%' || norm[i] == '_') {
            ++i;
            continue;
        }
        size_t j = i;
        while (j < norm.size() && norm[j] != '%' && norm[j] != '_') ++j;
        if (j - i > best_len) {
            best_pos = i;
            best_len = j - i;
        }
        i = j;
    }

    if (best_len >= 2) {
        std::memset(out, 0, n);
        size_t matched = 0;
        size_t last_checked_row = n;
        scan_column_literal_simd(offsets, data, n, norm.data() + best_pos, best_len,
                                 [&](size_t row, size_t) {
            if (row == last_checked_row) return;
            last_checked_row = row;
            uint32_t s = offsets[row];
            uint32_t len = offsets[row + 1] - s;
            if (like_match_one_scalar(data + s, len, norm.data(), norm.size())) {
                out[row] = 1;
                ++matched;
            }
        });
        return matched;
    }

    return like_match_batch_scalar(offsets, data, n, norm.data(), norm.size(), out);
}

}  // namespace simd_bench::codec_string
