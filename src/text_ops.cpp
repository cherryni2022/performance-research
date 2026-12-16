#include "simd_bench/text_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>

namespace simd_bench {
namespace text_ops {

// ============================================================================
// 1. Strict RFC 3629 UTF-8 Scalar Validator
// ============================================================================
SIMD_NO_AUTOVEC_FN
bool validate_utf8_scalar(const char* data, size_t len) {
    const auto* p = reinterpret_cast<const uint8_t*>(data);
    size_t i = 0;
    while (i < len) {
        SIMD_NO_AUTOVEC_LOOP
        uint8_t b0 = p[i];
        if (b0 < 0x80) {
            ++i;
            continue;
        }
        if ((b0 & 0xE0) == 0xC0) {
            if (i + 1 >= len) return false;
            uint8_t b1 = p[i + 1];
            if ((b1 & 0xC0) != 0x80) return false;
            // Reject overlong 2-byte sequences (< 0xC2)
            if (b0 < 0xC2) return false;
            i += 2;
        } else if ((b0 & 0xF0) == 0xE0) {
            if (i + 2 >= len) return false;
            uint8_t b1 = p[i + 1];
            uint8_t b2 = p[i + 2];
            if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80) return false;
            // Reject overlong (E0 80..9F) and UTF-16 surrogates (ED A0..BF)
            if (b0 == 0xE0 && b1 < 0xA0) return false;
            if (b0 == 0xED && b1 >= 0xA0) return false;
            i += 3;
        } else if ((b0 & 0xF8) == 0xF0) {
            if (i + 3 >= len) return false;
            uint8_t b1 = p[i + 1];
            uint8_t b2 = p[i + 2];
            uint8_t b3 = p[i + 3];
            if ((b1 & 0xC0) != 0x80 || (b2 & 0xC0) != 0x80 || (b3 & 0xC0) != 0x80) return false;
            // Reject overlong (F0 80..8F) and > U+10FFFF (F4 90..BF or F5..F7)
            if (b0 == 0xF0 && b1 < 0x90) return false;
            if (b0 == 0xF4 && b1 >= 0x90) return false;
            if (b0 > 0xF4) return false;
            i += 4;
        } else {
            return false;
        }
    }
    return true;
}

// ============================================================================
// 2. Standard RFC 4648 Base64 Scalar Encode / Decode
// ============================================================================
size_t base64_encoded_size(size_t binary_len) {
    return ((binary_len + 2) / 3) * 4;
}

size_t base64_max_decoded_size(size_t b64_len) {
    return (b64_len / 4) * 3;
}

static constexpr char kBase64EncodeTable[64] = {
    'A','B','C','D','E','F','G','H','I','J','K','L','M','N','O','P',
    'Q','R','S','T','U','V','W','X','Y','Z','a','b','c','d','e','f',
    'g','h','i','j','k','l','m','n','o','p','q','r','s','t','u','v',
    'w','x','y','z','0','1','2','3','4','5','6','7','8','9','+','/'
};

static constexpr uint8_t kBase64DecodeTable[256] = {
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0x3E,0xFF,0xFF,0xFF,0x3F,
    0x34,0x35,0x36,0x37,0x38,0x39,0x3A,0x3B,0x3C,0x3D,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0x00,0x01,0x02,0x03,0x04,0x05,0x06,0x07,0x08,0x09,0x0A,0x0B,0x0C,0x0D,0x0E,
    0x0F,0x10,0x11,0x12,0x13,0x14,0x15,0x16,0x17,0x18,0x19,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0x1A,0x1B,0x1C,0x1D,0x1E,0x1F,0x20,0x21,0x22,0x23,0x24,0x25,0x26,0x27,0x28,
    0x29,0x2A,0x2B,0x2C,0x2D,0x2E,0x2F,0x30,0x31,0x32,0x33,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,
    0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF,0xFF
};

SIMD_NO_AUTOVEC_FN
size_t base64_encode_scalar(const uint8_t* SIMD_RESTRICT src, size_t len, char* SIMD_RESTRICT dst) {
    size_t i = 0;
    size_t o = 0;
    while (i + 3 <= len) {
        SIMD_NO_AUTOVEC_LOOP
        uint32_t v = (static_cast<uint32_t>(src[i]) << 16) |
                     (static_cast<uint32_t>(src[i + 1]) << 8) |
                     static_cast<uint32_t>(src[i + 2]);
        dst[o]     = kBase64EncodeTable[(v >> 18) & 0x3F];
        dst[o + 1] = kBase64EncodeTable[(v >> 12) & 0x3F];
        dst[o + 2] = kBase64EncodeTable[(v >> 6)  & 0x3F];
        dst[o + 3] = kBase64EncodeTable[v & 0x3F];
        i += 3;
        o += 4;
    }
    size_t rem = len - i;
    if (rem == 1) {
        uint32_t v = static_cast<uint32_t>(src[i]) << 16;
        dst[o]     = kBase64EncodeTable[(v >> 18) & 0x3F];
        dst[o + 1] = kBase64EncodeTable[(v >> 12) & 0x3F];
        dst[o + 2] = '=';
        dst[o + 3] = '=';
        o += 4;
    } else if (rem == 2) {
        uint32_t v = (static_cast<uint32_t>(src[i]) << 16) |
                     (static_cast<uint32_t>(src[i + 1]) << 8);
        dst[o]     = kBase64EncodeTable[(v >> 18) & 0x3F];
        dst[o + 1] = kBase64EncodeTable[(v >> 12) & 0x3F];
        dst[o + 2] = kBase64EncodeTable[(v >> 6)  & 0x3F];
        dst[o + 3] = '=';
        o += 4;
    }
    return o;
}

SIMD_NO_AUTOVEC_FN
bool base64_decode_scalar(const char* SIMD_RESTRICT src, size_t len, uint8_t* SIMD_RESTRICT dst, size_t* out_len) {
    if (len == 0) {
        *out_len = 0;
        return true;
    }
    if ((len & 3u) != 0) return false;

    const auto* s = reinterpret_cast<const uint8_t*>(src);
    size_t pad = 0;
    if (s[len - 1] == '=') ++pad;
    if (s[len - 2] == '=') ++pad;

    size_t full_blocks = (pad == 0) ? (len / 4) : (len / 4 - 1);
    size_t o = 0;
    for (size_t b = 0; b < full_blocks; ++b) {
        SIMD_NO_AUTOVEC_LOOP
        size_t idx = b * 4;
        uint8_t a = kBase64DecodeTable[s[idx]];
        uint8_t c = kBase64DecodeTable[s[idx + 1]];
        uint8_t d = kBase64DecodeTable[s[idx + 2]];
        uint8_t e = kBase64DecodeTable[s[idx + 3]];
        if ((a | c | d | e) & 0x80) return false;
        uint32_t v = (static_cast<uint32_t>(a) << 18) |
                     (static_cast<uint32_t>(c) << 12) |
                     (static_cast<uint32_t>(d) << 6) |
                     static_cast<uint32_t>(e);
        dst[o]     = static_cast<uint8_t>((v >> 16) & 0xFF);
        dst[o + 1] = static_cast<uint8_t>((v >> 8) & 0xFF);
        dst[o + 2] = static_cast<uint8_t>(v & 0xFF);
        o += 3;
    }

    if (pad > 0) {
        size_t idx = full_blocks * 4;
        uint8_t a = kBase64DecodeTable[s[idx]];
        uint8_t c = kBase64DecodeTable[s[idx + 1]];
        if ((a | c) & 0x80) return false;
        if (pad == 2) {
            if (s[idx + 2] != '=' || s[idx + 3] != '=') return false;
            dst[o++] = static_cast<uint8_t>((a << 2) | (c >> 4));
        } else {
            uint8_t d = kBase64DecodeTable[s[idx + 2]];
            if ((d & 0x80) || s[idx + 3] != '=') return false;
            uint32_t v = (static_cast<uint32_t>(a) << 18) |
                         (static_cast<uint32_t>(c) << 12) |
                         (static_cast<uint32_t>(d) << 6);
            dst[o++] = static_cast<uint8_t>((v >> 16) & 0xFF);
            dst[o++] = static_cast<uint8_t>((v >> 8) & 0xFF);
        }
    }
    *out_len = o;
    return true;
}

// ============================================================================
// 3. Scalar RFC-4180 CSV Parser Baseline
// ============================================================================
static inline int64_t parse_i64_fast(const char* p, size_t n) {
    if (n == 0) return 0;
    size_t i = 0;
    bool neg = false;
    if (p[0] == '-') { neg = true; i = 1; }
    int64_t val = 0;
    for (; i < n; ++i) {
        unsigned d = static_cast<unsigned>(p[i] - '0');
        if (d > 9u) break;
        val = val * 10 + static_cast<int64_t>(d);
    }
    return neg ? -val : val;
}

SIMD_NO_AUTOVEC_FN
CsvParseStats csv_parse_scalar(const char* data, size_t len, bool has_header) {
    CsvParseStats stats;
    size_t i = 0;
    if (has_header) {
        while (i < len && data[i] != '\n') {
            SIMD_NO_AUTOVEC_LOOP
            ++i;
        }
        if (i < len) ++i;
    }

    bool in_quote = false;
    size_t col = 0;
    size_t field_start = i;
    bool row_has_data = false;

    while (i < len) {
        SIMD_NO_AUTOVEC_LOOP
        char c = data[i];
        if (in_quote) {
            if (c == '"') {
                if (i + 1 < len && data[i + 1] == '"') {
                    i += 2;  // escaped quote ""
                    continue;
                }
                in_quote = false;
            }
            ++i;
        } else {
            if (c == '"') {
                in_quote = true;
                row_has_data = true;
                ++i;
            } else if (c == ',') {
                if (col == 0) {
                    stats.col0_sum += parse_i64_fast(data + field_start, i - field_start);
                }
                ++stats.fields;
                ++col;
                row_has_data = true;
                ++i;
                field_start = i;
            } else if (c == '\n') {
                size_t field_end = (i > field_start && data[i - 1] == '\r') ? (i - 1) : i;
                if (row_has_data || field_end > field_start) {
                    if (col == 0) {
                        stats.col0_sum += parse_i64_fast(data + field_start, field_end - field_start);
                    }
                    ++stats.fields;
                    ++stats.rows;
                }
                col = 0;
                row_has_data = false;
                ++i;
                field_start = i;
            } else {
                row_has_data = true;
                ++i;
            }
        }
    }

    if (row_has_data || len > field_start) {
        size_t field_end = (len > field_start && data[len - 1] == '\r') ? (len - 1) : len;
        if (col == 0) {
            stats.col0_sum += parse_i64_fast(data + field_start, field_end - field_start);
        }
        ++stats.fields;
        ++stats.rows;
    }
    return stats;
}

// ============================================================================
// 4. CSV Structural Delimiter Scanner (Scalar vs AVX2+PCLMULQDQ / NEON)
//    Finds byte offsets of all unquoted ',' and '\n' in a single pass.
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t csv_scan_structural_scalar(const char* SIMD_RESTRICT data, size_t len, uint32_t* SIMD_RESTRICT out_offsets) {
    size_t count = 0;
    bool in_quote = false;
    for (size_t i = 0; i < len; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        char c = data[i];
        if (c == '"') {
            in_quote = !in_quote;
        } else if (!in_quote && (c == ',' || c == '\n')) {
            out_offsets[count++] = static_cast<uint32_t>(i);
        }
    }
    return count;
}

static inline uint64_t prefix_xor_u64(uint64_t bitmask) {
#if SIMD_X86_64 && SIMD_HAS_PCLMUL
    // Carry-less multiply by all-ones computes exact 64-bit prefix XOR in 1 instruction
    __m128i m = _mm_set_epi64x(0, static_cast<long long>(bitmask));
    __m128i ones = _mm_set1_epi8(-1);
    return static_cast<uint64_t>(_mm_cvtsi128_si64(_mm_clmulepi64_si128(m, ones, 0x00)));
#else
    bitmask ^= bitmask << 1;
    bitmask ^= bitmask << 2;
    bitmask ^= bitmask << 4;
    bitmask ^= bitmask << 8;
    bitmask ^= bitmask << 16;
    bitmask ^= bitmask << 32;
    return bitmask;
#endif
}

#if SIMD_ARM64 && SIMD_HAS_NEON
static inline uint64_t neon_movemask_64(uint8x16_t b0, uint8x16_t b1, uint8x16_t b2, uint8x16_t b3) {
    static constexpr uint8_t kBitMask[16] = {
        0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80,
        0x01, 0x02, 0x04, 0x08, 0x10, 0x20, 0x40, 0x80
    };
    const uint8x16_t mask = vld1q_u8(kBitMask);
    uint8x16_t t0 = vandq_u8(b0, mask);
    uint8x16_t t1 = vandq_u8(b1, mask);
    uint8x16_t t2 = vandq_u8(b2, mask);
    uint8x16_t t3 = vandq_u8(b3, mask);
    uint8x16_t sum0 = vpaddq_u8(t0, t1);
    uint8x16_t sum1 = vpaddq_u8(t2, t3);
    sum0 = vpaddq_u8(sum0, sum1);
    sum0 = vpaddq_u8(sum0, sum0);
    return vgetq_lane_u64(vreinterpretq_u64_u8(sum0), 0);
}
#endif

size_t csv_scan_structural_simd(const char* SIMD_RESTRICT data, size_t len, uint32_t* SIMD_RESTRICT out_offsets) {
    size_t count = 0;
    size_t i = 0;
    uint64_t prev_in_quote = 0;

#if SIMD_X86_64 && SIMD_HAS_AVX2
    const __m256i v_quote = _mm256_set1_epi8('"');
    const __m256i v_comma = _mm256_set1_epi8(',');
    const __m256i v_nl    = _mm256_set1_epi8('\n');

    for (; i + 64 <= len; i += 64) {
        __m256i c0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i));
        __m256i c1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + 32));

        uint64_t q0 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(c0, v_quote)));
        uint64_t q1 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(c1, v_quote)));
        uint64_t quote_mask = q0 | (q1 << 32);

        __m256i d0 = _mm256_or_si256(_mm256_cmpeq_epi8(c0, v_comma), _mm256_cmpeq_epi8(c0, v_nl));
        __m256i d1 = _mm256_or_si256(_mm256_cmpeq_epi8(c1, v_comma), _mm256_cmpeq_epi8(c1, v_nl));
        uint64_t delim_mask = static_cast<uint32_t>(_mm256_movemask_epi8(d0)) |
                              (static_cast<uint64_t>(static_cast<uint32_t>(_mm256_movemask_epi8(d1))) << 32);

        uint64_t in_quote = prefix_xor_u64(quote_mask) ^ prev_in_quote;
        prev_in_quote = static_cast<uint64_t>(static_cast<int64_t>(in_quote) >> 63);

        uint64_t structural = delim_mask & ~in_quote;
        while (structural != 0) {
            out_offsets[count++] = static_cast<uint32_t>(i + static_cast<size_t>(ctz64(structural)));
            structural &= structural - 1;
        }
    }
#elif SIMD_ARM64 && SIMD_HAS_NEON
    const uint8x16_t v_quote = vdupq_n_u8('"');
    const uint8x16_t v_comma = vdupq_n_u8(',');
    const uint8x16_t v_nl    = vdupq_n_u8('\n');

    for (; i + 64 <= len; i += 64) {
        const auto* p = reinterpret_cast<const uint8_t*>(data + i);
        uint8x16_t c0 = vld1q_u8(p);
        uint8x16_t c1 = vld1q_u8(p + 16);
        uint8x16_t c2 = vld1q_u8(p + 32);
        uint8x16_t c3 = vld1q_u8(p + 48);

        uint64_t quote_mask = neon_movemask_64(
            vceqq_u8(c0, v_quote), vceqq_u8(c1, v_quote),
            vceqq_u8(c2, v_quote), vceqq_u8(c3, v_quote));
        uint64_t delim_mask = neon_movemask_64(
            vorrq_u8(vceqq_u8(c0, v_comma), vceqq_u8(c0, v_nl)),
            vorrq_u8(vceqq_u8(c1, v_comma), vceqq_u8(c1, v_nl)),
            vorrq_u8(vceqq_u8(c2, v_comma), vceqq_u8(c2, v_nl)),
            vorrq_u8(vceqq_u8(c3, v_comma), vceqq_u8(c3, v_nl)));

        uint64_t in_quote = prefix_xor_u64(quote_mask) ^ prev_in_quote;
        prev_in_quote = static_cast<uint64_t>(static_cast<int64_t>(in_quote) >> 63);

        uint64_t structural = delim_mask & ~in_quote;
        while (structural != 0) {
            out_offsets[count++] = static_cast<uint32_t>(i + static_cast<size_t>(ctz64(structural)));
            structural &= structural - 1;
        }
    }
#endif

    // Scalar tail preserving quote state
    bool in_q = (prev_in_quote != 0);
    for (; i < len; ++i) {
        char c = data[i];
        if (c == '"') {
            in_q = !in_q;
        } else if (!in_q && (c == ',' || c == '\n')) {
            out_offsets[count++] = static_cast<uint32_t>(i);
        }
    }
    return count;
}

}  // namespace text_ops
}  // namespace simd_bench
