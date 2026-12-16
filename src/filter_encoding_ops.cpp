#include "simd_bench/filter_encoding_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>

namespace simd_bench::filter_enc {

namespace {

// Precomputed 256-entry lookup table for branchless 8-lane index/element compaction
// (inspired by Apache Doris be/src/util/simd/selection.h and AVX2 permute LUTs)
struct alignas(32) CompactLut8 {
    int32_t perm[256][8]{};
    uint8_t count[256]{};

    constexpr CompactLut8() {
        for (unsigned mask = 0; mask < 256; ++mask) {
            uint8_t c = 0;
            for (unsigned bit = 0; bit < 8; ++bit) {
                if (mask & (1u << bit)) {
                    perm[mask][c++] = static_cast<int32_t>(bit);
                }
            }
            count[mask] = c;
        }
    }
};

inline constexpr CompactLut8 kCompactLut8;

}  // namespace

// ============================================================================
// 1. Columnar Filter (ClickHouse bytes32MaskToBits32Mask + AVX2 permute compaction)
// ============================================================================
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

size_t filter_i32_simd(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out) {
    size_t out_idx = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    // Process 32 elements per iteration:
    //   - mask == 0: skip all 32 rows (high-selectivity filter fast path)
    //   - mask == 0xFFFFFFFF: bulk memcpy 32 rows (low-selectivity fast path)
    //   - mixed: 4 x 8-lane branchless _mm256_permutevar8x32_epi32 compaction
    for (; i + 32 <= n; i += 32) {
        __m256i f = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(filter + i));
        uint32_t mask = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(f, zero)));
        mask = ~mask;  // bit = 1 iff filter[i + b] != 0
        if (mask == 0) {
            continue;
        }
        if (mask == 0xFFFFFFFFu) {
            std::memcpy(out + out_idx, data + i, 32 * sizeof(int32_t));
            out_idx += 32;
            continue;
        }
        // Safe to write 8 elements (32 bytes) when we leave >= 8 elements tail or when out has capacity >= n
        for (int chunk = 0; chunk < 4; ++chunk) {
            uint8_t m8 = static_cast<uint8_t>((mask >> (chunk * 8)) & 0xFFu);
            if (m8 == 0) continue;
            if (m8 == 0xFFu) {
                __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + chunk * 8));
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), v);
                out_idx += 8;
            } else if (out_idx + 8 <= n) {
                __m256i v = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(data + i + chunk * 8));
                __m256i p = _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm[m8]));
                __m256i compacted = _mm256_permutevar8x32_epi32(v, p);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + out_idx), compacted);
                out_idx += kCompactLut8.count[m8];
            } else {
                // Near the very end of output buffer, avoid over-writing past out[n]
                uint32_t sub = m8;
                const int32_t* base = data + i + chunk * 8;
                while (sub) {
                    int b = ctz32(sub);
                    out[out_idx++] = base[b];
                    sub &= (sub - 1);
                }
            }
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16_t f = vld1q_u8(filter + i);
        uint8x16_t nz = vmvnq_u8(vceqzq_u8(f));
        uint64_t nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(nz), 4)), 0);
        if (nibble == 0) {
            continue;
        }
        if (nibble == 0xFFFFFFFFFFFFFFFFULL) {
            std::memcpy(out + out_idx, data + i, 16 * sizeof(int32_t));
            out_idx += 16;
            continue;
        }
        while (nibble != 0) {
            int pos = ctz64(nibble) >> 2;
            out[out_idx++] = data[i + pos];
            nibble &= ~(0xFULL << (pos * 4));
        }
    }
#endif
    for (; i < n; ++i) {
        if (filter[i]) out[out_idx++] = data[i];
    }
    return out_idx;
}

// ============================================================================
// 2. Selection Vector Generation (Doris simd::append_selected_indices)
// ============================================================================
SIMD_NO_AUTOVEC_FN
size_t build_selection_vector_scalar(const uint8_t* filter, size_t n, uint32_t* out_indices) {
    size_t count = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        if (filter[i]) {
            out_indices[count++] = static_cast<uint32_t>(i);
        }
    }
    return count;
}

size_t build_selection_vector_simd(const uint8_t* filter, size_t n, uint32_t* out_indices) {
    size_t count = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const __m256i zero = _mm256_setzero_si256();
    for (; i + 32 <= n; i += 32) {
        __m256i f = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(filter + i));
        uint32_t mask = ~static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(f, zero)));
        if (mask == 0) continue;
        for (int chunk = 0; chunk < 4; ++chunk) {
            uint8_t m8 = static_cast<uint8_t>((mask >> (chunk * 8)) & 0xFFu);
            if (m8 == 0) continue;
            uint32_t base = static_cast<uint32_t>(i + chunk * 8);
            if (count + 8 <= n) {
                __m256i offsets = _mm256_load_si256(reinterpret_cast<const __m256i*>(kCompactLut8.perm[m8]));
                __m256i idxs = _mm256_add_epi32(_mm256_set1_epi32(static_cast<int32_t>(base)), offsets);
                _mm256_storeu_si256(reinterpret_cast<__m256i*>(out_indices + count), idxs);
                count += kCompactLut8.count[m8];
            } else {
                uint32_t sub = m8;
                while (sub) {
                    int b = ctz32(sub);
                    out_indices[count++] = base + static_cast<uint32_t>(b);
                    sub &= (sub - 1);
                }
            }
        }
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16_t f = vld1q_u8(filter + i);
        uint8x16_t nz = vmvnq_u8(vceqzq_u8(f));
        uint64_t nibble = vget_lane_u64(vreinterpret_u64_u8(vshrn_n_u16(vreinterpretq_u16_u8(nz), 4)), 0);
        while (nibble != 0) {
            int pos = ctz64(nibble) >> 2;
            out_indices[count++] = static_cast<uint32_t>(i + pos);
            nibble &= ~(0xFULL << (pos * 4));
        }
    }
#endif
    for (; i < n; ++i) {
        if (filter[i]) out_indices[count++] = static_cast<uint32_t>(i);
    }
    return count;
}

// ============================================================================
// 3. Bit-Packing & Bit-Unpacking (Parquet / Arrow bpacking for 4, 8, 12, 16-bit)
// ============================================================================
void bit_pack_u32(const uint32_t* in, size_t n, int bit_width, uint8_t* out) {
    size_t bit_pos = 0;
    size_t total_bytes = (n * static_cast<size_t>(bit_width) + 7) / 8;
    std::memset(out, 0, total_bytes);
    const uint32_t mask = (bit_width == 32) ? 0xFFFFFFFFu : ((1u << bit_width) - 1u);
    for (size_t i = 0; i < n; ++i) {
        uint64_t val = static_cast<uint64_t>(in[i] & mask);
        size_t byte_idx = bit_pos >> 3;
        int bit_off = static_cast<int>(bit_pos & 7);
        uint64_t shifted = val << bit_off;
        for (int b = 0; b < 8 && (byte_idx + b) < total_bytes; ++b) {
            out[byte_idx + b] |= static_cast<uint8_t>((shifted >> (b * 8)) & 0xFFu);
        }
        bit_pos += static_cast<size_t>(bit_width);
    }
}

SIMD_NO_AUTOVEC_FN
void bit_unpack_u32_scalar(const uint8_t* in, size_t n, int bit_width, uint32_t* out) {
    const uint32_t mask = (bit_width == 32) ? 0xFFFFFFFFu : ((1u << bit_width) - 1u);
    size_t bit_pos = 0;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        size_t byte_idx = bit_pos >> 3;
        int bit_off = static_cast<int>(bit_pos & 7);
        uint64_t word = 0;
        size_t bytes_avail = ((n * static_cast<size_t>(bit_width) + 7) / 8) - byte_idx;
        size_t to_read = bytes_avail < 8 ? bytes_avail : 8;
        std::memcpy(&word, in + byte_idx, to_read);
        out[i] = static_cast<uint32_t>((word >> bit_off) & mask);
        bit_pos += static_cast<size_t>(bit_width);
    }
}

void bit_unpack_u32_simd(const uint8_t* in, size_t n, int bit_width, uint32_t* out) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    if (bit_width == 4) {
        // 8 x 4-bit = 4 bytes -> 8 x uint32_t (32 bytes)
        // Load 16 bytes -> unpack 32 x 4-bit values!
        const __m256i low_nibble = _mm256_set1_epi32(0x0F);
        const __m128i lo_mask = _mm_set1_epi8(0x0F);
        for (; i + 32 <= n; i += 32) {
            __m128i packed = _mm_loadu_si128(reinterpret_cast<const __m128i*>(in + i / 2));
            __m128i lo = _mm_and_si128(packed, lo_mask);
            __m128i hi = _mm_and_si128(_mm_srli_epi16(packed, 4), lo_mask);
            __m128i bytes0 = _mm_unpacklo_epi8(lo, hi);  // values 0..15
            __m128i bytes1 = _mm_unpackhi_epi8(lo, hi);  // values 16..31
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), _mm256_cvtepu8_epi32(bytes0));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 8), _mm256_cvtepu8_epi32(_mm_srli_si128(bytes0, 8)));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 16), _mm256_cvtepu8_epi32(bytes1));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 24), _mm256_cvtepu8_epi32(_mm_srli_si128(bytes1, 8)));
        }
        (void)low_nibble;
    } else if (bit_width == 8) {
        for (; i + 32 <= n; i += 32) {
            const uint8_t* p = in + i;
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(p))));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 8), _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(p + 8))));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 16), _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(p + 16))));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 24), _mm256_cvtepu8_epi32(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(p + 24))));
        }
    } else if (bit_width == 12) {
        // 8 x 12-bit = 12 bytes -> 8 x uint32_t using pshufb + variable shift + mask
        // For each pair of 12-bit values in 3 bytes [b0, b1, b2]:
        //   v0 = (b0 | (b1 << 8)) & 0xFFF
        //   v1 = ((b1 | (b2 << 8)) >> 4) & 0xFFF
        const __m128i shuf_lo = _mm_setr_epi8(
            0, 1, -1, -1,  1, 2, -1, -1,  3, 4, -1, -1,  4, 5, -1, -1);
        const __m128i shuf_hi = _mm_setr_epi8(
            6, 7, -1, -1,  7, 8, -1, -1,  9, 10, -1, -1,  10, 11, -1, -1);
        const __m256i shifts = _mm256_setr_epi32(0, 4, 0, 4, 0, 4, 0, 4);
        const __m256i mask12 = _mm256_set1_epi32(0x0FFF);
        // Ensure we have at least 16 bytes readable (i + 16 <= n => (i*12)/8 + 16 <= total_bytes)
        for (; i + 16 <= n; i += 8) {
            __m128i raw = _mm_loadu_si128(reinterpret_cast<const __m128i*>(in + (i * 3) / 2));
            __m128i lo = _mm_shuffle_epi8(raw, shuf_lo);
            __m128i hi = _mm_shuffle_epi8(raw, shuf_hi);
            __m256i v = _mm256_inserti128_si256(_mm256_castsi128_si256(lo), hi, 1);
            v = _mm256_and_si256(_mm256_srlv_epi32(v, shifts), mask12);
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), v);
        }
    } else if (bit_width == 16) {
        for (; i + 16 <= n; i += 16) {
            const uint8_t* p = in + i * 2;
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i), _mm256_cvtepu16_epi32(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p))));
            _mm256_storeu_si256(reinterpret_cast<__m256i*>(out + i + 8), _mm256_cvtepu16_epi32(_mm_loadu_si128(reinterpret_cast<const __m128i*>(p + 16))));
        }
    }
#elif SIMD_HAS_NEON
    if (bit_width == 4) {
        const uint8x16_t lo_mask = vdupq_n_u8(0x0F);
        for (; i + 32 <= n; i += 32) {
            uint8x16_t packed = vld1q_u8(in + i / 2);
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
    } else if (bit_width == 8) {
        for (; i + 16 <= n; i += 16) {
            uint8x16_t b = vld1q_u8(in + i);
            uint16x8_t w0 = vmovl_u8(vget_low_u8(b));
            uint16x8_t w1 = vmovl_u8(vget_high_u8(b));
            vst1q_u32(out + i, vmovl_u16(vget_low_u16(w0)));
            vst1q_u32(out + i + 4, vmovl_u16(vget_high_u16(w0)));
            vst1q_u32(out + i + 8, vmovl_u16(vget_low_u16(w1)));
            vst1q_u32(out + i + 12, vmovl_u16(vget_high_u16(w1)));
        }
    } else if (bit_width == 16) {
        for (; i + 8 <= n; i += 8) {
            uint16x8_t w = vld1q_u16(reinterpret_cast<const uint16_t*>(in + i * 2));
            vst1q_u32(out + i, vmovl_u16(vget_low_u16(w)));
            vst1q_u32(out + i + 4, vmovl_u16(vget_high_u16(w)));
        }
    }
#endif
    // Scalar tail for remaining elements (or unsupported bit_width)
    if (i < n) {
        const uint32_t mask = (bit_width == 32) ? 0xFFFFFFFFu : ((1u << bit_width) - 1u);
        size_t bit_pos = i * static_cast<size_t>(bit_width);
        size_t total_bytes = (n * static_cast<size_t>(bit_width) + 7) / 8;
        for (; i < n; ++i) {
            size_t byte_idx = bit_pos >> 3;
            int bit_off = static_cast<int>(bit_pos & 7);
            uint64_t word = 0;
            size_t to_read = (total_bytes - byte_idx) < 8 ? (total_bytes - byte_idx) : 8;
            std::memcpy(&word, in + byte_idx, to_read);
            out[i] = static_cast<uint32_t>((word >> bit_off) & mask);
            bit_pos += static_cast<size_t>(bit_width);
        }
    }
}

// ============================================================================
// 4. Parquet BYTE_STREAM_SPLIT Encode & Decode (float32, 4 streams)
// ============================================================================
void byte_stream_split_encode_f32_scalar(const float* in, size_t n, uint8_t* out) {
    const auto* src = reinterpret_cast<const uint8_t*>(in);
    uint8_t* s0 = out;
    uint8_t* s1 = out + n;
    uint8_t* s2 = out + 2 * n;
    uint8_t* s3 = out + 3 * n;
    for (size_t i = 0; i < n; ++i) {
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
    // Exact Apache Arrow byte_stream_split_internal_avx2.cc 32-value (128-byte) transpose kernel
    for (; i + 32 <= n; i += 32) {
        __m256i b0 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s0 + i));
        __m256i b1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s1 + i));
        __m256i b2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s2 + i));
        __m256i b3 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(s3 + i));

        // Interleave bytes within each 128-bit lane
        __m256i b01_lo = _mm256_unpacklo_epi8(b0, b1);  // lane0: 0..7, lane1: 16..23
        __m256i b01_hi = _mm256_unpackhi_epi8(b0, b1);  // lane0: 8..15, lane1: 24..31
        __m256i b23_lo = _mm256_unpacklo_epi8(b2, b3);
        __m256i b23_hi = _mm256_unpackhi_epi8(b2, b3);

        // Interleave 16-bit pairs into 32-bit floats (still in-lane!)
        __m256i v0 = _mm256_unpacklo_epi16(b01_lo, b23_lo);  // lane0: 0..3,   lane1: 16..19
        __m256i v1 = _mm256_unpackhi_epi16(b01_lo, b23_lo);  // lane0: 4..7,   lane1: 20..23
        __m256i v2 = _mm256_unpacklo_epi16(b01_hi, b23_hi);  // lane0: 8..11,  lane1: 24..27
        __m256i v3 = _mm256_unpackhi_epi16(b01_hi, b23_hi);  // lane0: 12..15, lane1: 28..31

        // Cross-lane permute into linear output order
        __m256i out0 = _mm256_permute2x128_si256(v0, v1, 0x20);  // 0..7
        __m256i out1 = _mm256_permute2x128_si256(v2, v3, 0x20);  // 8..15
        __m256i out2 = _mm256_permute2x128_si256(v0, v1, 0x31);  // 16..23
        __m256i out3 = _mm256_permute2x128_si256(v2, v3, 0x31);  // 24..31

        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 0), out0);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 32), out1);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 64), out2);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(dst + 4 * i + 96), out3);
    }
#elif SIMD_HAS_NEON
    for (; i + 16 <= n; i += 16) {
        uint8x16x4_t streams;
        streams.val[0] = vld1q_u8(s0 + i);
        streams.val[1] = vld1q_u8(s1 + i);
        streams.val[2] = vld1q_u8(s2 + i);
        streams.val[3] = vld1q_u8(s3 + i);
        // NEON has native 4-way interleaving store vst4q_u8!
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

// ============================================================================
// 5. Parquet DELTA_BINARY_PACKED Decode (Doris parquet_kernels::delta_decode)
// ============================================================================
SIMD_NO_AUTOVEC_FN
void delta_decode_i32_scalar(int32_t* values, size_t n, int32_t min_delta, int32_t init_value) {
    int32_t cur = init_value;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        cur = static_cast<int32_t>(static_cast<uint32_t>(cur) + static_cast<uint32_t>(values[i]) +
                                   static_cast<uint32_t>(min_delta));
        values[i] = cur;
    }
}

void delta_decode_i32_simd(int32_t* values, size_t n, int32_t min_delta, int32_t init_value) {
#if SIMD_HAS_AVX2
    const __m256i vmin = _mm256_set1_epi32(min_delta);
    __m256i carry = _mm256_set1_epi32(init_value);
    size_t i = 0;
    for (; i + 8 <= n; i += 8) {
        __m256i x = _mm256_add_epi32(_mm256_loadu_si256(reinterpret_cast<const __m256i*>(values + i)), vmin);
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 4));
        x = _mm256_add_epi32(x, _mm256_slli_si256(x, 8));
        __m128i lo_sum = _mm_shuffle_epi32(_mm256_castsi256_si128(x), _MM_SHUFFLE(3, 3, 3, 3));
        __m256i cross = _mm256_inserti128_si256(_mm256_setzero_si256(), lo_sum, 1);
        x = _mm256_add_epi32(x, cross);
        x = _mm256_add_epi32(x, carry);
        _mm256_storeu_si256(reinterpret_cast<__m256i*>(values + i), x);
        __m128i hi_last = _mm_shuffle_epi32(_mm256_extracti128_si256(x, 1), _MM_SHUFFLE(3, 3, 3, 3));
        carry = _mm256_broadcastd_epi32(hi_last);
    }
    int32_t cur = (i > 0) ? values[i - 1] : init_value;
    for (; i < n; ++i) {
        cur = static_cast<int32_t>(static_cast<uint32_t>(cur) + static_cast<uint32_t>(values[i]) +
                                   static_cast<uint32_t>(min_delta));
        values[i] = cur;
    }
#elif SIMD_HAS_NEON
    const int32x4_t vmin = vdupq_n_s32(min_delta);
    const int32x4_t zero = vdupq_n_s32(0);
    int32x4_t carry = vdupq_n_s32(init_value);
    size_t i = 0;
    for (; i + 4 <= n; i += 4) {
        int32x4_t x = vaddq_s32(vld1q_s32(values + i), vmin);
        x = vaddq_s32(x, vextq_s32(zero, x, 3));
        x = vaddq_s32(x, vextq_s32(zero, x, 2));
        x = vaddq_s32(x, carry);
        vst1q_s32(values + i, x);
        carry = vdupq_laneq_s32(x, 3);
    }
    int32_t cur = (i > 0) ? values[i - 1] : init_value;
    for (; i < n; ++i) {
        cur = static_cast<int32_t>(static_cast<uint32_t>(cur) + static_cast<uint32_t>(values[i]) +
                                   static_cast<uint32_t>(min_delta));
        values[i] = cur;
    }
#else
    delta_decode_i32_scalar(values, n, min_delta, init_value);
#endif
}

}  // namespace simd_bench::filter_enc
