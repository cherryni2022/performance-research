#include "simd_bench/string_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>

namespace simd_bench::string_ops {

// ============================================================================
// 1. strlen (page-boundary-safe aligned SIMD loop like glibc strlen-avx2.S)
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t strlen_scalar(const char* s) {
    const char* p = s;
    while (*p != '\0') {
        SIMD_NO_AUTOVEC_LOOP
        ++p;
    }
    return static_cast<size_t>(p - s);
}

size_t strlen_simd(const char* s) {
#if SIMD_HAS_AVX2
    const char* p = s;
    // Align pointer down to 32-byte boundary so we never cross a page boundary
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    size_t misalign = addr & 31u;
    const char* aligned = p - misalign;
    const __m256i zero = _mm256_setzero_si256();

    __m256i v = _mm256_load_si256(reinterpret_cast<const __m256i*>(aligned));
    uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v, zero)));
    mask >>= misalign;
    if (mask != 0) {
        return static_cast<size_t>(ctz32(mask));
    }
    aligned += 32;
    while (true) {
        v = _mm256_load_si256(reinterpret_cast<const __m256i*>(aligned));
        mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(v, zero)));
        if (mask != 0) {
            return static_cast<size_t>((aligned - s) + ctz32(mask));
        }
        aligned += 32;
    }
#elif SIMD_HAS_NEON
    const char* p = s;
    uintptr_t addr = reinterpret_cast<uintptr_t>(p);
    size_t misalign = addr & 15u;
    const uint8_t* aligned = reinterpret_cast<const uint8_t*>(p - misalign);
    uint8x16_t v = vld1q_u8(aligned);
    uint8x16_t eq = vceqzq_u8(v);
    uint64_t nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
    nibble >>= (misalign * 4);
    if (nibble != 0) {
        return static_cast<size_t>(ctz64(nibble) >> 2);
    }
    aligned += 16;
    while (true) {
        v = vld1q_u8(aligned);
        if (vminvq_u8(v) == 0) {
            eq = vceqzq_u8(v);
            nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            return static_cast<size_t>((reinterpret_cast<const char*>(aligned) - s) + (ctz64(nibble) >> 2));
        }
        aligned += 16;
    }
#else
    return strlen_scalar(s);
#endif
}

// ============================================================================
// 2. ASCII to_lower (range check ['A', 'Z'] + conditional OR 0x20)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void to_lower_ascii_scalar(const char* src, char* dst, size_t n) {
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        unsigned char c = static_cast<unsigned char>(src[i]);
        dst[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c | 0x20) : static_cast<char>(c);
    }
}

void to_lower_ascii_simd(const char* src, char* dst, size_t n) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    // Classic signed range-check trick:
    // (c >= 'A' && c <= 'Z') <=> signed(c - ('A' + 128)) < ('Z' - 'A' + 1 - 128) = -102
    // Or simpler with cmpgt_epi8: (c > 'A'-1) & (c < 'Z'+1) since 'A'=65, 'Z'=90 are both positive signed int8!
    const __m256i v_A_minus_1 = _mm256_set1_epi8('A' - 1);
    const __m256i v_Z_plus_1 = _mm256_set1_epi8('Z' + 1);
    const __m256i v_flip = _mm256_set1_epi8(0x20);
    for (; i + 32 <= n; i += 32) {
        __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(src + i));
        __m256i ge_A = _mm256_cmpgt_epi8(v, v_A_minus_1);
        __m256i le_Z = _mm256_cmpgt_epi8(v_Z_plus_1, v);
        __m256i is_upper = _mm256_and_si256(ge_A, le_Z);
        __m256i lowered = _mm256_or_si256(v, _mm256_and_si256(is_upper, v_flip));
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + i), lowered);
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v_A = vdupq_n_u8('A');
    const uint8x16_t v_Z = vdupq_n_u8('Z');
    const uint8x16_t v_flip = vdupq_n_u8(0x20);
    for (; i + 16 <= n; i += 16) {
        uint8x16_t v = vld1q_u8(reinterpret_cast<const uint8_t*>(src + i));
        uint8x16_t is_upper = vandq_u8(vcgeq_u8(v, v_A), vcleq_u8(v, v_Z));
        uint8x16_t lowered = vorrq_u8(v, vandq_u8(is_upper, v_flip));
        vst1q_u8(reinterpret_cast<uint8_t*>(dst + i), lowered);
    }
#endif
    for (; i < n; ++i) {
        unsigned char c = static_cast<unsigned char>(src[i]);
        dst[i] = (c >= 'A' && c <= 'Z') ? static_cast<char>(c | 0x20) : static_cast<char>(c);
    }
}

// ============================================================================
// 3. ASCII Validation (Arrow / Doris / simdjson UTF-8 ASCII fast-path)
// ============================================================================
SIMD_NO_AUTOVEC_FN
bool is_ascii_scalar(const char* s, size_t n) {
    uint8_t acc = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        acc |= static_cast<uint8_t>(s[i]);
    }
    return (acc & 0x80u) == 0;
}

bool is_ascii_simd(const char* s, size_t n) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    __m256i acc0 = _mm256_setzero_si256();
    __m256i acc1 = _mm256_setzero_si256();
    for (; i + 64 <= n; i += 64) {
        acc0 = _mm256_or_si256(acc0, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)));
        acc1 = _mm256_or_si256(acc1, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 32)));
    }
    __m256i acc = _mm256_or_si256(acc0, acc1);
    for (; i + 32 <= n; i += 32) {
        acc = _mm256_or_si256(acc, _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)));
    }
    if (_mm256_movemask_epi8(acc) != 0) return false;
#elif SIMD_HAS_NEON
    uint8x16_t acc0 = vdupq_n_u8(0);
    uint8x16_t acc1 = vdupq_n_u8(0);
    for (; i + 32 <= n; i += 32) {
        acc0 = vorrq_u8(acc0, vld1q_u8(reinterpret_cast<const uint8_t*>(s + i)));
        acc1 = vorrq_u8(acc1, vld1q_u8(reinterpret_cast<const uint8_t*>(s + i + 16)));
    }
    uint8x16_t acc = vorrq_u8(acc0, acc1);
    if ((vmaxvq_u8(acc) & 0x80u) != 0) return false;
#endif
    uint8_t tail = 0;
    for (; i < n; ++i) tail |= static_cast<uint8_t>(s[i]);
    return (tail & 0x80u) == 0;
}

// ============================================================================
// 4. Count Delimiter Occurrences (CSV/JSON structural char scanning)
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t count_char_scalar(const char* s, size_t n, char ch) {
    size_t count = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        count += (s[i] == ch) ? 1 : 0;
    }
    return count;
}

size_t count_char_simd(const char* s, size_t n, char ch) {
    size_t total = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i target = _mm256_set1_epi8(ch);
    for (; i + 64 <= n; i += 64) {
        uint32_t m0 = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)), target)));
        uint32_t m1 = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i + 32)), target)));
        uint64_t combined = (static_cast<uint64_t>(m1) << 32) | m0;
        total += static_cast<size_t>(popcount64(combined));
    }
    for (; i + 32 <= n; i += 32) {
        uint32_t m = static_cast<uint32_t>(_mm256_movemask_epi8(
            _mm256_cmpeq_epi8(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(s + i)), target)));
        total += static_cast<size_t>(popcount32(m));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t target = vdupq_n_u8(static_cast<uint8_t>(ch));
    const uint8x16_t ones = vdupq_n_u8(1);
    while (i + 16 <= n) {
        uint8x16_t local = vdupq_n_u8(0);
        for (int k = 0; k < 255 && i + 16 <= n; ++k, i += 16) {
            uint8x16_t eq = vceqq_u8(vld1q_u8(reinterpret_cast<const uint8_t*>(s + i)), target);
            local = vaddq_u8(local, vandq_u8(eq, ones));
        }
        total += vaddlvq_u8(local);
    }
#endif
    for (; i < n; ++i) total += (s[i] == ch) ? 1 : 0;
    return total;
}

// ============================================================================
// 5. Substring Search (Wojciech Muła / ClickHouse SIMD first+last byte filter)
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t substr_find_scalar(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    const size_t limit = hlen - nlen + 1;
    for (size_t i = 0; i < limit; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (haystack[i] == needle[0] && haystack[i + nlen - 1] == needle[nlen - 1]) {
            if (nlen <= 2 || std::memcmp(haystack + i + 1, needle + 1, nlen - 2) == 0) {
                return i;
            }
        }
    }
    return std::string::npos;
}

size_t substr_find_simd(const char* haystack, size_t hlen, const char* needle, size_t nlen) {
    if (nlen == 0) return 0;
    if (nlen > hlen) return std::string::npos;
    if (nlen == 1) {
        const void* p = std::memchr(haystack, needle[0], hlen);
        return p ? static_cast<size_t>(static_cast<const char*>(p) - haystack) : std::string::npos;
    }

    const size_t limit = hlen - nlen + 1;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i first = _mm256_set1_epi8(needle[0]);
    const __m256i last = _mm256_set1_epi8(needle[nlen - 1]);
    for (; i + 32 <= limit; i += 32) {
        __m256i block_first = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(haystack + i));
        __m256i block_last = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(haystack + i + nlen - 1));
        __m256i eq = _mm256_and_si256(_mm256_cmpeq_epi8(block_first, first),
                                      _mm256_cmpeq_epi8(block_last, last));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(eq));
        while (mask != 0) {
            int bit = ctz32(mask);
            if (nlen <= 2 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 2) == 0) {
                return i + static_cast<size_t>(bit);
            }
            mask &= (mask - 1);
        }
    }
#elif SIMD_HAS_NEON
    const uint8x16_t first = vdupq_n_u8(static_cast<uint8_t>(needle[0]));
    const uint8x16_t last = vdupq_n_u8(static_cast<uint8_t>(needle[nlen - 1]));
    for (; i + 16 <= limit; i += 16) {
        uint8x16_t bf = vld1q_u8(reinterpret_cast<const uint8_t*>(haystack + i));
        uint8x16_t bl = vld1q_u8(reinterpret_cast<const uint8_t*>(haystack + i + nlen - 1));
        uint8x16_t eq = vandq_u8(vceqq_u8(bf, first), vceqq_u8(bl, last));
        if (vmaxvq_u8(eq) != 0) {
            uint64_t nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(eq), 4)), 0);
            while (nibble != 0) {
                int bit = ctz64(nibble) >> 2;
                if (nlen <= 2 || std::memcmp(haystack + i + bit + 1, needle + 1, nlen - 2) == 0) {
                    return i + static_cast<size_t>(bit);
                }
                nibble &= ~(0xFULL << (bit * 4));
            }
        }
    }
#endif
    for (; i < limit; ++i) {
        if (haystack[i] == needle[0] && haystack[i + nlen - 1] == needle[nlen - 1]) {
            if (nlen <= 2 || std::memcmp(haystack + i + 1, needle + 1, nlen - 2) == 0) {
                return i;
            }
        }
    }
    return std::string::npos;
}

// ============================================================================
// 6. Hex Encoding (Doris vstring_function::hex_encode using pshufb / vqtbl1q)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void hex_encode_scalar(const uint8_t* src, size_t n, char* dst) {
    static constexpr char kHex[] = "0123456789ABCDEF";
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b = src[i];
        dst[2 * i] = kHex[b >> 4];
        dst[2 * i + 1] = kHex[b & 0x0F];
    }
}

void hex_encode_simd(const uint8_t* src, size_t n, char* dst) {
    static constexpr char kHex[] = "0123456789ABCDEF";
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m128i lut = _mm_loadu_si128(reinterpret_cast<const __m128i*>(kHex));
    const __m128i low_mask = _mm_set1_epi8(0x0F);
    for (; i + 16 <= n; i += 16) {
        __m128i v = _mm_loadu_si128(reinterpret_cast<const __m128i*>(src + i));
        __m128i hi_nib = _mm_and_si128(_mm_srli_epi16(v, 4), low_mask);
        __m128i lo_nib = _mm_and_si128(v, low_mask);
        __m128i hi_hex = _mm_shuffle_epi8(lut, hi_nib);
        __m128i lo_hex = _mm_shuffle_epi8(lut, lo_nib);
        __m128i out_lo = _mm_unpacklo_epi8(hi_hex, lo_hex);
        __m128i out_hi = _mm_unpackhi_epi8(hi_hex, lo_hex);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(dst + 2 * i), out_lo);
        _mm_storeu_si128(reinterpret_cast<__m128i*>(dst + 2 * i + 16), out_hi);
    }
#elif SIMD_HAS_NEON
    const uint8x16_t lut = vld1q_u8(reinterpret_cast<const uint8_t*>(kHex));
    const uint8x16_t low_mask = vdupq_n_u8(0x0F);
    for (; i + 16 <= n; i += 16) {
        uint8x16_t v = vld1q_u8(src + i);
        uint8x16_t hi_hex = vqtbl1q_u8(lut, vshrq_n_u8(v, 4));
        uint8x16_t lo_hex = vqtbl1q_u8(lut, vandq_u8(v, low_mask));
        uint8x16x2_t zipped;
        zipped.val[0] = hi_hex;
        zipped.val[1] = lo_hex;
        vst2q_u8(reinterpret_cast<uint8_t*>(dst + 2 * i), zipped);
    }
#endif
    for (; i < n; ++i) {
        uint8_t b = src[i];
        dst[2 * i] = kHex[b >> 4];
        dst[2 * i + 1] = kHex[b & 0x0F];
    }
}

}  // namespace simd_bench::string_ops
