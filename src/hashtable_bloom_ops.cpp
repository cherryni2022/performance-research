#include "simd_bench/hashtable_bloom_ops.h"

#include <algorithm>
#include <cstring>

namespace simd_bench::hashtable_bloom {

constexpr uint32_t ParquetSplitBlockBloomFilter::kSalt[8];

namespace {

constexpr size_t kHashBatchSize = 1024;
constexpr size_t kPrefetchDist = 16;

// ============================================================================
// Internal Helpers: Fast Hardware CRC32C 64-bit Hash, Primes, SIMD Tag Masks
// ============================================================================

SIMD_ALWAYS_INLINE uint64_t hash_u64_fast(uint64_t x) {
#if SIMD_HAS_SSE42
    uint64_t h1 = _mm_crc32_u64(0x9e3779b97f4a7c15ULL, x);
    uint64_t h2 = _mm_crc32_u64(0xbf58476d1ce4e5b9ULL, (x >> 32) | (x << 32));
    return (h1 & 0xFFFFFFFFULL) | (h2 << 32);
#elif SIMD_ARM64 && defined(__ARM_FEATURE_CRC32)
    uint32_t h1 = __crc32cd(0x9e3779b9u, x);
    uint32_t h2 = __crc32cd(0xbf58476du, (x >> 32) | (x << 32));
    return static_cast<uint64_t>(h1) | (static_cast<uint64_t>(h2) << 32);
#else
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
#endif
}

SIMD_ALWAYS_INLINE void hash_u64_batch_fast(const uint64_t* SIMD_RESTRICT keys,
                                            uint64_t* SIMD_RESTRICT hashes, size_t n) {
    size_t i = 0;
#if SIMD_HAS_SSE42
    // 4-way unrolled ILP hides 3-cycle latency of crc32q
    for (; i + 4 <= n; i += 4) {
        uint64_t k0 = keys[i];
        uint64_t k1 = keys[i + 1];
        uint64_t k2 = keys[i + 2];
        uint64_t k3 = keys[i + 3];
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
#elif SIMD_ARM64 && defined(__ARM_FEATURE_CRC32)
    for (; i + 4 <= n; i += 4) {
        uint64_t k0 = keys[i];
        uint64_t k1 = keys[i + 1];
        uint64_t k2 = keys[i + 2];
        uint64_t k3 = keys[i + 3];
        uint32_t a0 = __crc32cd(0x9e3779b9u, k0);
        uint32_t a1 = __crc32cd(0x9e3779b9u, k1);
        uint32_t a2 = __crc32cd(0x9e3779b9u, k2);
        uint32_t a3 = __crc32cd(0x9e3779b9u, k3);
        uint32_t b0 = __crc32cd(0xbf58476du, (k0 >> 32) | (k0 << 32));
        uint32_t b1 = __crc32cd(0xbf58476du, (k1 >> 32) | (k1 << 32));
        uint32_t b2 = __crc32cd(0xbf58476du, (k2 >> 32) | (k2 << 32));
        uint32_t b3 = __crc32cd(0xbf58476du, (k3 >> 32) | (k3 << 32));
        hashes[i] = static_cast<uint64_t>(a0) | (static_cast<uint64_t>(b0) << 32);
        hashes[i + 1] = static_cast<uint64_t>(a1) | (static_cast<uint64_t>(b1) << 32);
        hashes[i + 2] = static_cast<uint64_t>(a2) | (static_cast<uint64_t>(b2) << 32);
        hashes[i + 3] = static_cast<uint64_t>(a3) | (static_cast<uint64_t>(b3) << 32);
    }
#endif
    for (; i < n; ++i) {
        hashes[i] = hash_u64_fast(keys[i]);
    }
}

size_t next_power_of_two(size_t v, size_t min_val) {
    size_t p = min_val;
    while (p < v) {
        p <<= 1;
    }
    return p;
}

size_t next_prime(size_t n) {
    if (n <= 2) return 2;
    if ((n & 1u) == 0) ++n;
    while (true) {
        bool prime = true;
        for (size_t d = 3; d * d <= n; d += 2) {
            if (n % d == 0) {
                prime = false;
                break;
            }
        }
        if (prime) return n;
        n += 2;
    }
}

// Lemire fast-range mapping low 32 bits of hash uniformly onto [0, range).
// Independent from high bits (57..63) used for F14 7-bit tag!
SIMD_ALWAYS_INLINE size_t f14_home_chunk(uint64_t hash, size_t num_chunks) {
    return static_cast<size_t>((static_cast<uint64_t>(static_cast<uint32_t>(hash)) *
                                static_cast<uint64_t>(num_chunks)) >>
                               32);
}

// Double-hashing stride in [1, num_chunks - 1]; always coprime to prime num_chunks.
SIMD_ALWAYS_INLINE size_t f14_probe_stride(uint8_t tag, size_t num_chunks) {
    size_t raw = static_cast<size_t>(tag & 0x7Fu) * 2u + 1u;
    if (SIMD_LIKELY(raw < num_chunks)) {
        return raw;
    }
    return (num_chunks > 1) ? ((raw % (num_chunks - 1)) + 1u) : 1u;
}

#if SIMD_HAS_NEON
// Abseil SwissTable ARM64 NEON 4-bit-per-lane movemask via vshrn_n_u16:
// Compresses 16 comparison bytes (0x00 / 0xFF) into 64 bits where nibble i is 0xF iff lane i matched.
SIMD_ALWAYS_INLINE uint64_t neon_movemask4(uint8x16_t cmp) {
    uint8x8_t narrowed = vshrn_n_u16(vreinterpretq_u16_u8(cmp), 4);
    return vget_lane_u64(vreinterpret_u64_u8(narrowed), 0);
}

// Packs a 4-bit-per-lane mask (each nibble 0x0 or 0xF) into a 16-bit mask matching x86 _mm_movemask_epi8.
SIMD_ALWAYS_INLINE uint16_t neon_pack_mask4_to_16(uint64_t m4) {
    uint64_t x = m4 & 0x1111111111111111ULL;
    x = (x | (x >> 3)) & 0x0303030303030303ULL;
    x = (x | (x >> 6)) & 0x000F000F000F000FULL;
    x = (x | (x >> 12)) & 0x000000FF000000FFULL;
    return static_cast<uint16_t>(x | (x >> 24));
}
#endif

struct GroupMasks {
    uint32_t match;
    uint32_t empty;
};

// Loads 16 SwissTable control bytes once and computes both target H2 match mask and kSwissCtrlEmpty mask.
SIMD_ALWAYS_INLINE GroupMasks swiss_match_group_16(const uint8_t* ctrl_ptr, uint8_t h2) {
#if SIMD_X86_64
    __m128i grp = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl_ptr));
    __m128i cmp_m = _mm_cmpeq_epi8(grp, _mm_set1_epi8(static_cast<char>(h2)));
    __m128i cmp_e = _mm_cmpeq_epi8(grp, _mm_set1_epi8(static_cast<char>(kSwissCtrlEmpty)));
    return GroupMasks{
        static_cast<uint32_t>(_mm_movemask_epi8(cmp_m)),
        static_cast<uint32_t>(_mm_movemask_epi8(cmp_e)),
    };
#elif SIMD_HAS_NEON
    uint8x16_t grp = vld1q_u8(ctrl_ptr);
    uint8x16_t cmp_m = vceqq_u8(grp, vdupq_n_u8(h2));
    uint8x16_t cmp_e = vceqq_u8(grp, vdupq_n_u8(kSwissCtrlEmpty));
    return GroupMasks{
        static_cast<uint32_t>(neon_pack_mask4_to_16(neon_movemask4(cmp_m))),
        static_cast<uint32_t>(neon_pack_mask4_to_16(neon_movemask4(cmp_e))),
    };
#else
    uint32_t m = 0;
    uint32_t e = 0;
    for (size_t i = 0; i < 16; ++i) {
        uint8_t b = ctrl_ptr[i];
        if (b == h2) m |= (1u << i);
        if (b == kSwissCtrlEmpty) e |= (1u << i);
    }
    return GroupMasks{m, e};
#endif
}

SIMD_ALWAYS_INLINE uint32_t swiss_match_empty_16(const uint8_t* ctrl_ptr) {
#if SIMD_X86_64
    __m128i grp = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl_ptr));
    __m128i cmp_e = _mm_cmpeq_epi8(grp, _mm_set1_epi8(static_cast<char>(kSwissCtrlEmpty)));
    return static_cast<uint32_t>(_mm_movemask_epi8(cmp_e));
#elif SIMD_HAS_NEON
    uint8x16_t grp = vld1q_u8(ctrl_ptr);
    uint8x16_t cmp_e = vceqq_u8(grp, vdupq_n_u8(kSwissCtrlEmpty));
    return static_cast<uint32_t>(neon_pack_mask4_to_16(neon_movemask4(cmp_e)));
#else
    uint32_t e = 0;
    for (size_t i = 0; i < 16; ++i) {
        if (ctrl_ptr[i] == kSwissCtrlEmpty) e |= (1u << i);
    }
    return e;
#endif
}

// Loads 16-byte aligned F14 chunk header and returns 14-bit tag match mask (bits 0..13).
SIMD_ALWAYS_INLINE uint32_t f14_match_tag_14(const uint8_t* hdr_ptr, uint8_t tag) {
#if SIMD_X86_64
    __m128i hdr = _mm_load_si128(reinterpret_cast<const __m128i*>(hdr_ptr));
    __m128i cmp = _mm_cmpeq_epi8(hdr, _mm_set1_epi8(static_cast<char>(tag)));
    return static_cast<uint32_t>(_mm_movemask_epi8(cmp)) & kF14SlotMask;
#elif SIMD_HAS_NEON
    uint8x16_t hdr = vld1q_u8(hdr_ptr);
    uint8x16_t cmp = vceqq_u8(hdr, vdupq_n_u8(tag));
    return static_cast<uint32_t>(neon_pack_mask4_to_16(neon_movemask4(cmp))) & kF14SlotMask;
#else
    uint32_t m = 0;
    for (size_t i = 0; i < 14; ++i) {
        if (hdr_ptr[i] == tag) m |= (1u << i);
    }
    return m;
#endif
}

// Loads 16-byte aligned F14 chunk header and returns 14-bit empty mask (MSB == 0, bits 0..13).
SIMD_ALWAYS_INLINE uint32_t f14_match_empty_14(const uint8_t* hdr_ptr) {
#if SIMD_X86_64
    __m128i hdr = _mm_load_si128(reinterpret_cast<const __m128i*>(hdr_ptr));
    return (~static_cast<uint32_t>(_mm_movemask_epi8(hdr))) & kF14SlotMask;
#elif SIMD_HAS_NEON
    uint8x16_t hdr = vld1q_u8(hdr_ptr);
    uint8x16_t cmp_empty = vcgeq_s8(vreinterpretq_s8_u8(hdr), vdupq_n_s8(0));
    return static_cast<uint32_t>(neon_pack_mask4_to_16(neon_movemask4(cmp_empty))) & kF14SlotMask;
#else
    uint32_t e = 0;
    for (size_t i = 0; i < 14; ++i) {
        if ((hdr_ptr[i] & kF14TagOccupiedBit) == 0) e |= (1u << i);
    }
    return e;
#endif
}

}  // namespace

// ============================================================================
// 1. Control Tag Matching Micro-Kernels
// ============================================================================

SIMD_NO_AUTOVEC_FN
size_t match_ctrl_groups_16_scalar(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                   uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
    for (size_t g = 0; g < num_groups; ++g) {
        SIMD_NO_AUTOVEC_LOOP
        const uint8_t* ptr = ctrl + g * 16;
        uint32_t mm = 0;
        uint32_t em = 0;
        for (size_t j = 0; j < 16; ++j) {
            SIMD_NO_AUTOVEC_LOOP
            uint8_t b = ptr[j];
            if (b == target_h2) {
                mm |= (1u << j);
                ++total_matches;
            }
            if (b == kSwissCtrlEmpty) {
                em |= (1u << j);
            }
        }
        out_match_masks[g] = static_cast<uint16_t>(mm);
        out_empty_masks[g] = static_cast<uint16_t>(em);
    }
    return total_matches;
}

size_t match_ctrl_groups_16_simd(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                 uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
#if SIMD_X86_64
    const __m128i v_target = _mm_set1_epi8(static_cast<char>(target_h2));
    const __m128i v_empty = _mm_set1_epi8(static_cast<char>(kSwissCtrlEmpty));
    for (size_t g = 0; g < num_groups; ++g) {
        __m128i grp = _mm_loadu_si128(reinterpret_cast<const __m128i*>(ctrl + g * 16));
        uint32_t mm = static_cast<uint32_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(grp, v_target)));
        uint32_t em = static_cast<uint32_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(grp, v_empty)));
        out_match_masks[g] = static_cast<uint16_t>(mm);
        out_empty_masks[g] = static_cast<uint16_t>(em);
        total_matches += static_cast<size_t>(popcount32(mm));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v_target = vdupq_n_u8(target_h2);
    const uint8x16_t v_empty = vdupq_n_u8(kSwissCtrlEmpty);
    for (size_t g = 0; g < num_groups; ++g) {
        uint8x16_t grp = vld1q_u8(ctrl + g * 16);
        uint64_t mm4 = neon_movemask4(vceqq_u8(grp, v_target));
        uint64_t em4 = neon_movemask4(vceqq_u8(grp, v_empty));
        uint16_t mm = neon_pack_mask4_to_16(mm4);
        uint16_t em = neon_pack_mask4_to_16(em4);
        out_match_masks[g] = mm;
        out_empty_masks[g] = em;
        total_matches += static_cast<size_t>(popcount32(mm));
    }
#else
    return match_ctrl_groups_16_scalar(ctrl, num_groups, target_h2, out_match_masks, out_empty_masks);
#endif
    return total_matches;
}

size_t match_ctrl_groups_32_avx2(const uint8_t* ctrl, size_t num_groups, uint8_t target_h2,
                                 uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
    size_t g = 0;
#if SIMD_HAS_AVX2
    const __m256i v_target = _mm256_set1_epi8(static_cast<char>(target_h2));
    const __m256i v_empty = _mm256_set1_epi8(static_cast<char>(kSwissCtrlEmpty));
    for (; g + 2 <= num_groups; g += 2) {
        __m256i dual = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(ctrl + g * 16));
        uint32_t mm32 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(dual, v_target)));
        uint32_t em32 = static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(dual, v_empty)));
        std::memcpy(out_match_masks + g, &mm32, sizeof(uint32_t));
        std::memcpy(out_empty_masks + g, &em32, sizeof(uint32_t));
        total_matches += static_cast<size_t>(popcount32(mm32));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v_target = vdupq_n_u8(target_h2);
    const uint8x16_t v_empty = vdupq_n_u8(kSwissCtrlEmpty);
    for (; g + 2 <= num_groups; g += 2) {
        uint8x16_t grp0 = vld1q_u8(ctrl + g * 16);
        uint8x16_t grp1 = vld1q_u8(ctrl + (g + 1) * 16);
        uint16_t mm0 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(grp0, v_target)));
        uint16_t mm1 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(grp1, v_target)));
        uint16_t em0 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(grp0, v_empty)));
        uint16_t em1 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(grp1, v_empty)));
        out_match_masks[g] = mm0;
        out_match_masks[g + 1] = mm1;
        out_empty_masks[g] = em0;
        out_empty_masks[g + 1] = em1;
        total_matches += static_cast<size_t>(popcount32(static_cast<uint32_t>(mm0) |
                                                        (static_cast<uint32_t>(mm1) << 16)));
    }
#endif
    if (g < num_groups) {
        total_matches += match_ctrl_groups_16_simd(ctrl + g * 16, num_groups - g, target_h2,
                                                   out_match_masks + g, out_empty_masks + g);
    }
    return total_matches;
}

SIMD_NO_AUTOVEC_FN
size_t match_f14_chunks_scalar(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                               uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
    for (size_t c = 0; c < num_chunks; ++c) {
        SIMD_NO_AUTOVEC_LOOP
        const uint8_t* hdr = headers + c * 16;
        uint32_t mm = 0;
        uint32_t em = 0;
        for (size_t j = 0; j < 14; ++j) {
            SIMD_NO_AUTOVEC_LOOP
            uint8_t b = hdr[j];
            if (b == target_tag) {
                mm |= (1u << j);
                ++total_matches;
            }
            if ((b & kF14TagOccupiedBit) == 0) {
                em |= (1u << j);
            }
        }
        out_match_masks[c] = static_cast<uint16_t>(mm);
        out_empty_masks[c] = static_cast<uint16_t>(em);
    }
    return total_matches;
}

size_t match_f14_chunks_simd(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                             uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
#if SIMD_X86_64
    const __m128i v_target = _mm_set1_epi8(static_cast<char>(target_tag));
    for (size_t c = 0; c < num_chunks; ++c) {
        __m128i hdr = _mm_loadu_si128(reinterpret_cast<const __m128i*>(headers + c * 16));
        uint32_t mm = static_cast<uint32_t>(_mm_movemask_epi8(_mm_cmpeq_epi8(hdr, v_target))) & kF14SlotMask;
        // F14 MSB convention: occupied tags have bit 7 == 1, empty slots have bit 7 == 0
        uint32_t em = (~static_cast<uint32_t>(_mm_movemask_epi8(hdr))) & kF14SlotMask;
        out_match_masks[c] = static_cast<uint16_t>(mm);
        out_empty_masks[c] = static_cast<uint16_t>(em);
        total_matches += static_cast<size_t>(popcount32(mm));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v_target = vdupq_n_u8(target_tag);
    const int8x16_t v_zero_s8 = vdupq_n_s8(0);
    for (size_t c = 0; c < num_chunks; ++c) {
        uint8x16_t hdr = vld1q_u8(headers + c * 16);
        uint16_t mm = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(hdr, v_target))) & kF14SlotMask;
        uint8x16_t cmp_e = vcgeq_s8(vreinterpretq_s8_u8(hdr), v_zero_s8);
        uint16_t em = neon_pack_mask4_to_16(neon_movemask4(cmp_e)) & kF14SlotMask;
        out_match_masks[c] = mm;
        out_empty_masks[c] = em;
        total_matches += static_cast<size_t>(popcount32(mm));
    }
#else
    return match_f14_chunks_scalar(headers, num_chunks, target_tag, out_match_masks, out_empty_masks);
#endif
    return total_matches;
}

size_t match_f14_chunks_dual_avx2(const uint8_t* headers, size_t num_chunks, uint8_t target_tag,
                                  uint16_t* out_match_masks, uint16_t* out_empty_masks) {
    size_t total_matches = 0;
    size_t c = 0;
#if SIMD_HAS_AVX2
    static constexpr uint32_t kDualF14Mask = 0x3FFF3FFFu;
    const __m256i v_target = _mm256_set1_epi8(static_cast<char>(target_tag));
    for (; c + 2 <= num_chunks; c += 2) {
        __m256i dual = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(headers + c * 16));
        uint32_t mm32 =
            static_cast<uint32_t>(_mm256_movemask_epi8(_mm256_cmpeq_epi8(dual, v_target))) & kDualF14Mask;
        uint32_t em32 = (~static_cast<uint32_t>(_mm256_movemask_epi8(dual))) & kDualF14Mask;
        std::memcpy(out_match_masks + c, &mm32, sizeof(uint32_t));
        std::memcpy(out_empty_masks + c, &em32, sizeof(uint32_t));
        total_matches += static_cast<size_t>(popcount32(mm32));
    }
#elif SIMD_HAS_NEON
    const uint8x16_t v_target = vdupq_n_u8(target_tag);
    const int8x16_t v_zero_s8 = vdupq_n_s8(0);
    for (; c + 2 <= num_chunks; c += 2) {
        uint8x16_t hdr0 = vld1q_u8(headers + c * 16);
        uint8x16_t hdr1 = vld1q_u8(headers + (c + 1) * 16);
        uint16_t mm0 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(hdr0, v_target))) & kF14SlotMask;
        uint16_t mm1 = neon_pack_mask4_to_16(neon_movemask4(vceqq_u8(hdr1, v_target))) & kF14SlotMask;
        uint16_t em0 = neon_pack_mask4_to_16(neon_movemask4(vcgeq_s8(vreinterpretq_s8_u8(hdr0), v_zero_s8))) &
                       kF14SlotMask;
        uint16_t em1 = neon_pack_mask4_to_16(neon_movemask4(vcgeq_s8(vreinterpretq_s8_u8(hdr1), v_zero_s8))) &
                       kF14SlotMask;
        out_match_masks[c] = mm0;
        out_match_masks[c + 1] = mm1;
        out_empty_masks[c] = em0;
        out_empty_masks[c + 1] = em1;
        total_matches += static_cast<size_t>(popcount32(static_cast<uint32_t>(mm0) |
                                                        (static_cast<uint32_t>(mm1) << 16)));
    }
#endif
    if (c < num_chunks) {
        total_matches += match_f14_chunks_simd(headers + c * 16, num_chunks - c, target_tag,
                                               out_match_masks + c, out_empty_masks + c);
    }
    return total_matches;
}

// ============================================================================
// 2a. StdUnorderedMapTable (Separate Chaining Scalar Baseline)
// ============================================================================

StdUnorderedMapTable::StdUnorderedMapTable(size_t bucket_capacity) {
    map_.max_load_factor(1.0f);
    map_.rehash(std::max<size_t>(16, bucket_capacity));
}

void StdUnorderedMapTable::insert(uint64_t key, uint64_t value) {
    map_.insert_or_assign(key, value);
}

bool StdUnorderedMapTable::find(uint64_t key, uint64_t& out_value) const {
    auto it = map_.find(key);
    if (it == map_.end()) {
        return false;
    }
    out_value = it->second;
    return true;
}

size_t StdUnorderedMapTable::find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals,
                                        uint8_t* out_found) const {
    size_t hits = 0;
    for (size_t i = 0; i < n; ++i) {
        auto it = map_.find(keys[i]);
        if (it != map_.end()) {
            out_vals[i] = it->second;
            out_found[i] = 1;
            ++hits;
        } else {
            out_vals[i] = 0;
            out_found[i] = 0;
        }
    }
    return hits;
}

// ============================================================================
// 2b. ClickHouseHashTable (Power-of-Two Linear Probing, HW CRC32C, Zero-Key Sentinel)
// ============================================================================

ClickHouseHashTable::ClickHouseHashTable(size_t slot_capacity, double max_load_factor)
    : max_load_factor_(std::clamp(max_load_factor, 0.25, 0.95)) {
    capacity_ = next_power_of_two(slot_capacity, 16);
    mask_ = capacity_ - 1;
    rehash_threshold_ = std::min(capacity_ - 2, static_cast<size_t>(static_cast<double>(capacity_) * max_load_factor_));
    slots_.assign(capacity_, Slot{0, 0});
}

void ClickHouseHashTable::rehash(size_t new_cap) {
    AlignedVector<Slot> old = std::move(slots_);
    capacity_ = next_power_of_two(new_cap, 16);
    mask_ = capacity_ - 1;
    rehash_threshold_ = std::min(capacity_ - 2, static_cast<size_t>(static_cast<double>(capacity_) * max_load_factor_));
    slots_.assign(capacity_, Slot{0, 0});

    for (const auto& s : old) {
        if (s.key == 0) continue;
        size_t pos = static_cast<size_t>(hash_u64_fast(s.key)) & mask_;
        while (slots_[pos].key != 0) {
            pos = (pos + 1) & mask_;
        }
        slots_[pos] = s;
    }
}

void ClickHouseHashTable::insert(uint64_t key, uint64_t value) {
    if (SIMD_UNLIKELY(key == 0)) {
        if (!has_zero_) {
            has_zero_ = true;
            ++size_;
        }
        zero_val_ = value;
        return;
    }
    size_t pos = static_cast<size_t>(hash_u64_fast(key)) & mask_;
    while (true) {
        Slot& s = slots_[pos];
        if (s.key == 0) {
            s.key = key;
            s.val = value;
            ++size_;
            if (SIMD_UNLIKELY(size_ > rehash_threshold_)) {
                rehash(capacity_ * 2);
            }
            return;
        }
        if (s.key == key) {
            s.val = value;
            return;
        }
        pos = (pos + 1) & mask_;
    }
}

bool ClickHouseHashTable::find(uint64_t key, uint64_t& out_value) const {
    if (SIMD_UNLIKELY(key == 0)) {
        if (has_zero_) {
            out_value = zero_val_;
            return true;
        }
        return false;
    }
    size_t pos = static_cast<size_t>(hash_u64_fast(key)) & mask_;
    while (true) {
        const Slot& s = slots_[pos];
        if (s.key == key) {
            out_value = s.val;
            return true;
        }
        if (s.key == 0) {
            return false;
        }
        pos = (pos + 1) & mask_;
    }
}

size_t ClickHouseHashTable::find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals,
                                       uint8_t* out_found) const {
    size_t hits = 0;
    alignas(64) uint64_t hashes[kHashBatchSize];
    const Slot* SIMD_RESTRICT slots = slots_.data();
    const size_t mask = mask_;

    for (size_t off = 0; off < n; off += kHashBatchSize) {
        const size_t batch_n = std::min(kHashBatchSize, n - off);
        const uint64_t* b_keys = keys + off;
        uint64_t* b_vals = out_vals + off;
        uint8_t* b_found = out_found + off;

        hash_u64_batch_fast(b_keys, hashes, batch_n);

        for (size_t i = 0; i < batch_n; ++i) {
            if (i + kPrefetchDist < batch_n) {
                SIMD_PREFETCH_R(&slots[static_cast<size_t>(hashes[i + kPrefetchDist]) & mask]);
            }
            const uint64_t k = b_keys[i];
            if (SIMD_UNLIKELY(k == 0)) {
                if (has_zero_) {
                    b_vals[i] = zero_val_;
                    b_found[i] = 1;
                    ++hits;
                } else {
                    b_vals[i] = 0;
                    b_found[i] = 0;
                }
                continue;
            }
            size_t pos = static_cast<size_t>(hashes[i]) & mask;
            while (true) {
                const uint64_t sk = slots[pos].key;
                if (sk == k) {
                    b_vals[i] = slots[pos].val;
                    b_found[i] = 1;
                    ++hits;
                    break;
                }
                if (sk == 0) {
                    b_vals[i] = 0;
                    b_found[i] = 0;
                    break;
                }
                pos = (pos + 1) & mask;
            }
        }
    }
    return hits;
}

// ============================================================================
// 2c. SwissHashTable (Abseil/Velox 16-byte Sliding-Window Control Probing + Prefetch)
// ============================================================================

SwissHashTable::SwissHashTable(size_t slot_capacity, double max_load_factor)
    : max_load_factor_(std::clamp(max_load_factor, 0.25, 0.95)) {
    allocate(next_power_of_two(slot_capacity, kGroupWidth));
}

void SwissHashTable::set_ctrl(size_t idx, uint8_t val) {
    ctrl_[idx] = val;
    if (idx < kGroupWidth) {
        ctrl_[capacity_ + idx] = val;
    }
}

void SwissHashTable::allocate(size_t cap) {
    capacity_ = next_power_of_two(cap, kGroupWidth);
    mask_ = capacity_ - 1;
    rehash_threshold_ =
        std::min(capacity_ - 2, static_cast<size_t>(static_cast<double>(capacity_) * max_load_factor_));
    // Extra kGroupWidth mirrored bytes at end let unaligned 16-byte loads wrap seamlessly!
    ctrl_.assign(capacity_ + kGroupWidth, kSwissCtrlEmpty);
    slots_.assign(capacity_, Slot{0, 0});
}

void SwissHashTable::rehash(size_t new_cap) {
    AlignedVector<uint8_t> old_ctrl = std::move(ctrl_);
    AlignedVector<Slot> old_slots = std::move(slots_);
    const size_t old_cap = capacity_;

    allocate(new_cap);
    for (size_t i = 0; i < old_cap; ++i) {
        if (old_ctrl[i] == kSwissCtrlEmpty || old_ctrl[i] == kSwissCtrlDeleted) {
            continue;
        }
        const uint64_t key = old_slots[i].key;
        const uint64_t h = hash_u64_fast(key);
        const uint8_t h2 = static_cast<uint8_t>((h >> 57) & 0x7Fu);
        size_t pos = static_cast<size_t>(h) & mask_;
        size_t jump = 0;
        while (true) {
            uint32_t em = swiss_match_empty_16(ctrl_.data() + pos);
            if (SIMD_LIKELY(em != 0)) {
                size_t idx = (pos + static_cast<size_t>(ctz32(em))) & mask_;
                set_ctrl(idx, h2);
                slots_[idx] = old_slots[i];
                break;
            }
            jump += kGroupWidth;
            pos = (pos + jump) & mask_;
        }
    }
}

void SwissHashTable::insert(uint64_t key, uint64_t value) {
    const uint64_t h = hash_u64_fast(key);
    const uint8_t h2 = static_cast<uint8_t>((h >> 57) & 0x7Fu);
    size_t pos = static_cast<size_t>(h) & mask_;
    size_t jump = 0;

    while (true) {
        GroupMasks gm = swiss_match_group_16(ctrl_.data() + pos, h2);
        uint32_t m = gm.match;
        while (m != 0) {
            size_t idx = (pos + static_cast<size_t>(ctz32(m))) & mask_;
            if (SIMD_LIKELY(slots_[idx].key == key)) {
                slots_[idx].val = value;
                return;
            }
            m &= (m - 1);
        }
        if (SIMD_LIKELY(gm.empty != 0)) {
            size_t idx = (pos + static_cast<size_t>(ctz32(gm.empty))) & mask_;
            set_ctrl(idx, h2);
            slots_[idx] = Slot{key, value};
            ++size_;
            if (SIMD_UNLIKELY(size_ > rehash_threshold_)) {
                rehash(capacity_ * 2);
            }
            return;
        }
        jump += kGroupWidth;
        pos = (pos + jump) & mask_;
    }
}

bool SwissHashTable::find_with_hash(uint64_t key, uint64_t h, uint64_t& out_value) const {
    const uint8_t h2 = static_cast<uint8_t>((h >> 57) & 0x7Fu);
    size_t pos = static_cast<size_t>(h) & mask_;
    size_t jump = 0;
    const uint8_t* SIMD_RESTRICT ctrl = ctrl_.data();
    const Slot* SIMD_RESTRICT slots = slots_.data();
    const size_t mask = mask_;

    while (true) {
        GroupMasks gm = swiss_match_group_16(ctrl + pos, h2);
        uint32_t m = gm.match;
        while (m != 0) {
            size_t idx = (pos + static_cast<size_t>(ctz32(m))) & mask;
            if (SIMD_LIKELY(slots[idx].key == key)) {
                out_value = slots[idx].val;
                return true;
            }
            m &= (m - 1);
        }
        if (SIMD_LIKELY(gm.empty != 0)) {
            return false;
        }
        jump += kGroupWidth;
        if (SIMD_UNLIKELY(jump >= capacity_)) {
            return false;
        }
        pos = (pos + jump) & mask;
    }
}

bool SwissHashTable::find(uint64_t key, uint64_t& out_value) const {
    return find_with_hash(key, hash_u64_fast(key), out_value);
}

size_t SwissHashTable::find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals,
                                  uint8_t* out_found) const {
    size_t hits = 0;
    alignas(64) uint64_t hashes[kHashBatchSize];
    const uint8_t* SIMD_RESTRICT ctrl = ctrl_.data();
    const size_t mask = mask_;

    for (size_t off = 0; off < n; off += kHashBatchSize) {
        const size_t batch_n = std::min(kHashBatchSize, n - off);
        const uint64_t* b_keys = keys + off;
        uint64_t* b_vals = out_vals + off;
        uint8_t* b_found = out_found + off;

        hash_u64_batch_fast(b_keys, hashes, batch_n);

        for (size_t i = 0; i < batch_n; ++i) {
            if (i + kPrefetchDist < batch_n) {
                SIMD_PREFETCH_R(ctrl + (static_cast<size_t>(hashes[i + kPrefetchDist]) & mask));
            }
            uint64_t val = 0;
            if (find_with_hash(b_keys[i], hashes[i], val)) {
                b_vals[i] = val;
                b_found[i] = 1;
                ++hits;
            } else {
                b_vals[i] = 0;
                b_found[i] = 0;
            }
        }
    }
    return hits;
}

// ============================================================================
// 2d. F14HashTable (Meta F14-style 14-slot Cache-Line-Aligned Chunks + Overflow Counter)
// ============================================================================

F14HashTable::F14HashTable(size_t slot_capacity, double max_load_factor)
    : max_load_factor_(std::clamp(max_load_factor, 0.25, 0.95)) {
    allocate(std::max<size_t>(kChunkSlots * 2, slot_capacity));
}

void F14HashTable::allocate(size_t target_slots) {
    size_t min_chunks = (target_slots + kChunkSlots - 1) / kChunkSlots;
    num_chunks_ = next_prime(std::max<size_t>(2, min_chunks));
    const size_t total_slots = num_chunks_ * kChunkSlots;
    rehash_threshold_ = std::min(total_slots - kChunkSlots,
                                 static_cast<size_t>(static_cast<double>(total_slots) * max_load_factor_));
    chunks_.assign(num_chunks_, Chunk{});
}

void F14HashTable::rehash(size_t new_target_slots) {
    AlignedVector<Chunk> old_chunks = std::move(chunks_);
    size_ = 0;
    allocate(new_target_slots);

    for (const auto& oc : old_chunks) {
        if (oc.occupied_count == 0) continue;
        for (size_t s = 0; s < kChunkSlots; ++s) {
            if ((oc.tags[s] & kF14TagOccupiedBit) != 0) {
                insert(oc.slots[s].key, oc.slots[s].val);
            }
        }
    }
}

void F14HashTable::insert(uint64_t key, uint64_t value) {
    const uint64_t h = hash_u64_fast(key);
    const uint8_t tag = static_cast<uint8_t>(((h >> 57) & 0x7Fu) | kF14TagOccupiedBit);
    const size_t home = f14_home_chunk(h, num_chunks_);
    const size_t stride = f14_probe_stride(tag, num_chunks_);

    size_t idx = home;
    size_t step = 0;
    bool have_empty = false;
    size_t insert_chunk = 0;
    size_t insert_slot = 0;
    size_t insert_step = 0;

    // Phase 1: Search for existing key along overflow chain while noting first available slot
    while (step < num_chunks_) {
        Chunk& c = chunks_[idx];
        uint32_t m = f14_match_tag_14(c.tags, tag);
        while (m != 0) {
            size_t b = static_cast<size_t>(ctz32(m));
            if (SIMD_LIKELY(c.slots[b].key == key)) {
                c.slots[b].val = value;
                return;
            }
            m &= (m - 1);
        }
        if (!have_empty && c.occupied_count < kChunkSlots) {
            uint32_t em = f14_match_empty_14(c.tags);
            if (em != 0) {
                have_empty = true;
                insert_chunk = idx;
                insert_slot = static_cast<size_t>(ctz32(em));
                insert_step = step;
            }
        }
        if (c.overflow_count == 0) {
            break;
        }
        idx += stride;
        if (idx >= num_chunks_) idx -= num_chunks_;
        ++step;
    }

    // Phase 2: If no empty slot was seen along the overflow chain, keep probing for one
    while (!have_empty) {
        idx += stride;
        if (idx >= num_chunks_) idx -= num_chunks_;
        ++step;
        Chunk& c = chunks_[idx];
        if (c.occupied_count < kChunkSlots) {
            uint32_t em = f14_match_empty_14(c.tags);
            if (em != 0) {
                have_empty = true;
                insert_chunk = idx;
                insert_slot = static_cast<size_t>(ctz32(em));
                insert_step = step;
                break;
            }
        }
    }

    // Increment saturating outbound overflow counter on every skipped chunk along the chain
    if (insert_step > 0) {
        size_t p = home;
        for (size_t s = 0; s < insert_step; ++s) {
            if (chunks_[p].overflow_count < 255u) {
                ++chunks_[p].overflow_count;
            }
            p += stride;
            if (p >= num_chunks_) p -= num_chunks_;
        }
    }

    Chunk& target = chunks_[insert_chunk];
    target.tags[insert_slot] = tag;
    target.slots[insert_slot] = Slot{key, value};
    ++target.occupied_count;
    ++size_;

    if (SIMD_UNLIKELY(size_ > rehash_threshold_)) {
        rehash(capacity() * 2);
    }
}

bool F14HashTable::find_with_hash(uint64_t key, uint64_t h, uint64_t& out_value) const {
    const uint8_t tag = static_cast<uint8_t>(((h >> 57) & 0x7Fu) | kF14TagOccupiedBit);
    size_t idx = f14_home_chunk(h, num_chunks_);
    const size_t stride = f14_probe_stride(tag, num_chunks_);
    const Chunk* SIMD_RESTRICT chunks = chunks_.data();

    for (size_t step = 0; step < num_chunks_; ++step) {
        const Chunk& c = chunks[idx];
        uint32_t m = f14_match_tag_14(c.tags, tag);
        while (m != 0) {
            size_t b = static_cast<size_t>(ctz32(m));
            if (SIMD_LIKELY(c.slots[b].key == key)) {
                out_value = c.slots[b].val;
                return true;
            }
            m &= (m - 1);
        }
        // F14 early exit: if no keys from this chunk ever overflowed, stop immediately!
        if (SIMD_LIKELY(c.overflow_count == 0)) {
            return false;
        }
        idx += stride;
        if (idx >= num_chunks_) idx -= num_chunks_;
    }
    return false;
}

bool F14HashTable::find(uint64_t key, uint64_t& out_value) const {
    return find_with_hash(key, hash_u64_fast(key), out_value);
}

size_t F14HashTable::find_batch(const uint64_t* keys, size_t n, uint64_t* out_vals,
                                uint8_t* out_found) const {
    size_t hits = 0;
    alignas(64) uint64_t hashes[kHashBatchSize];
    const Chunk* SIMD_RESTRICT chunks = chunks_.data();
    const size_t nchunks = num_chunks_;

    for (size_t off = 0; off < n; off += kHashBatchSize) {
        const size_t batch_n = std::min(kHashBatchSize, n - off);
        const uint64_t* b_keys = keys + off;
        uint64_t* b_vals = out_vals + off;
        uint8_t* b_found = out_found + off;

        hash_u64_batch_fast(b_keys, hashes, batch_n);

        for (size_t i = 0; i < batch_n; ++i) {
            if (i + kPrefetchDist < batch_n) {
                SIMD_PREFETCH_R(&chunks[f14_home_chunk(hashes[i + kPrefetchDist], nchunks)]);
            }
            uint64_t val = 0;
            if (find_with_hash(b_keys[i], hashes[i], val)) {
                b_vals[i] = val;
                b_found[i] = 1;
                ++hits;
            } else {
                b_vals[i] = 0;
                b_found[i] = 0;
            }
        }
    }
    return hits;
}

// ============================================================================
// 3a. StandardScalarBloomFilter (Classic K=7 Independent Bit Positions)
// ============================================================================

StandardScalarBloomFilter::StandardScalarBloomFilter(size_t filter_bytes) {
    size_t bytes = next_power_of_two(filter_bytes, 64);
    num_bits_ = bytes * 8;
    bit_mask_ = num_bits_ - 1;
    words_.assign(bytes / sizeof(uint64_t), 0ULL);
}

void StandardScalarBloomFilter::clear() {
    std::memset(words_.data(), 0, words_.size() * sizeof(uint64_t));
}

SIMD_NO_AUTOVEC_FN
void StandardScalarBloomFilter::insert_scalar(uint64_t hash) {
    uint64_t pos = hash & bit_mask_;
    const uint64_t step = ((hash >> 32) | (hash << 32)) | 1ULL;
    uint64_t* w = words_.data();
    for (uint32_t k = 0; k < kNumHashes; ++k) {
        SIMD_NO_AUTOVEC_LOOP
        w[pos >> 6] |= (1ULL << (pos & 63u));
        pos = (pos + step) & bit_mask_;
    }
}

SIMD_NO_AUTOVEC_FN
void StandardScalarBloomFilter::insert_batch_scalar(const uint64_t* hashes, size_t n) {
    uint64_t* w = words_.data();
    const uint64_t bmask = bit_mask_;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t h = hashes[i];
        uint64_t pos = h & bmask;
        const uint64_t step = ((h >> 32) | (h << 32)) | 1ULL;
        for (uint32_t k = 0; k < kNumHashes; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            w[pos >> 6] |= (1ULL << (pos & 63u));
            pos = (pos + step) & bmask;
        }
    }
}

SIMD_NO_AUTOVEC_FN
bool StandardScalarBloomFilter::probe_scalar(uint64_t hash) const {
    uint64_t pos = hash & bit_mask_;
    const uint64_t step = ((hash >> 32) | (hash << 32)) | 1ULL;
    const uint64_t* w = words_.data();
    for (uint32_t k = 0; k < kNumHashes; ++k) {
        SIMD_NO_AUTOVEC_LOOP
        if ((w[pos >> 6] & (1ULL << (pos & 63u))) == 0) {
            return false;
        }
        pos = (pos + step) & bit_mask_;
    }
    return true;
}

SIMD_NO_AUTOVEC_FN
size_t StandardScalarBloomFilter::probe_batch_scalar(const uint64_t* hashes, size_t n,
                                                     uint8_t* out_matches) const {
    size_t hits = 0;
    const uint64_t* w = words_.data();
    const uint64_t bmask = bit_mask_;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t h = hashes[i];
        uint64_t pos = h & bmask;
        const uint64_t step = ((h >> 32) | (h << 32)) | 1ULL;
        uint8_t hit = 1;
        for (uint32_t k = 0; k < kNumHashes; ++k) {
            SIMD_NO_AUTOVEC_LOOP
            if ((w[pos >> 6] & (1ULL << (pos & 63u))) == 0) {
                hit = 0;
                break;
            }
            pos = (pos + step) & bmask;
        }
        out_matches[i] = hit;
        hits += hit;
    }
    return hits;
}

// ============================================================================
// 3b. ParquetSplitBlockBloomFilter (Exact Parquet SBBF + Velox/Doris Prefetch Unrolled)
// ============================================================================

ParquetSplitBlockBloomFilter::ParquetSplitBlockBloomFilter(size_t filter_bytes) {
    // Minimum 64 bytes (2 x 256-bit blocks) so block_shift_ is always in [32, 63] (zero UB)
    size_t bytes = next_power_of_two(filter_bytes, 64);
    num_blocks_ = bytes / 32;
    uint32_t log2_blocks = static_cast<uint32_t>(ctz64(num_blocks_));
    block_shift_ = 64u - log2_blocks;
    blocks_.assign(num_blocks_ * 8, 0u);
}

void ParquetSplitBlockBloomFilter::clear() {
    std::memset(blocks_.data(), 0, blocks_.size() * sizeof(uint32_t));
}

SIMD_NO_AUTOVEC_FN
void ParquetSplitBlockBloomFilter::insert_batch_scalar(const uint64_t* hashes, size_t n) {
    uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        uint32_t key = static_cast<uint32_t>(hash);
        uint32_t* blk = base + block_idx * 8;
        for (int j = 0; j < 8; ++j) {
            SIMD_NO_AUTOVEC_LOOP
            uint32_t bit = (key * kSalt[j]) >> 27;
            blk[j] |= (1u << bit);
        }
    }
}

void ParquetSplitBlockBloomFilter::insert_batch_simd(const uint64_t* hashes, size_t n) {
#if SIMD_HAS_AVX2
    uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i ones = _mm256_set1_epi32(1);
    for (size_t i = 0; i < n; ++i) {
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        __m256i vh = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(hash)));
        __m256i bit_shifts = _mm256_srli_epi32(_mm256_mullo_epi32(vh, salt), 27);
        __m256i mask = _mm256_sllv_epi32(ones, bit_shifts);
        __m256i* blk_ptr = reinterpret_cast<__m256i*>(base + block_idx * 8);
        __m256i cur = _mm256_load_si256(blk_ptr);
        _mm256_store_si256(blk_ptr, _mm256_or_si256(cur, mask));
    }
#elif SIMD_HAS_NEON
    uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const uint32x4_t salt0 = vld1q_u32(kSalt);
    const uint32x4_t salt1 = vld1q_u32(kSalt + 4);
    const uint32x4_t ones = vdupq_n_u32(1);
    for (size_t i = 0; i < n; ++i) {
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        uint32x4_t vh = vdupq_n_u32(static_cast<uint32_t>(hash));
        int32x4_t s0 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt0), 27));
        int32x4_t s1 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt1), 27));
        uint32x4_t m0 = vshlq_u32(ones, s0);
        uint32x4_t m1 = vshlq_u32(ones, s1);
        uint32_t* blk = base + block_idx * 8;
        vst1q_u32(blk, vorrq_u32(vld1q_u32(blk), m0));
        vst1q_u32(blk + 4, vorrq_u32(vld1q_u32(blk + 4), m1));
    }
#else
    insert_batch_scalar(hashes, n);
#endif
}

void ParquetSplitBlockBloomFilter::insert_batch_prefetch_unrolled(const uint64_t* hashes, size_t n) {
    size_t i = 0;
#if SIMD_HAS_AVX2
    uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i ones = _mm256_set1_epi32(1);

    // 4-way unrolled SIMD mask generation + 16-ahead write prefetch.
    // Block RMWs are applied sequentially so colliding block indices within the 4-key group
    // forward cleanly through the store buffer with zero lost bits.
    for (; i + 4 <= n; i += 4) {
        if (i + kPrefetchDist + 3 < n) {
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 1] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 2] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 3] >> shift) * 8);
        }
        uint64_t h0 = hashes[i];
        uint64_t h1 = hashes[i + 1];
        uint64_t h2 = hashes[i + 2];
        uint64_t h3 = hashes[i + 3];

        __m256i vh0 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h0)));
        __m256i vh1 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h1)));
        __m256i vh2 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h2)));
        __m256i vh3 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h3)));

        __m256i m0 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh0, salt), 27));
        __m256i m1 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh1, salt), 27));
        __m256i m2 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh2, salt), 27));
        __m256i m3 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh3, salt), 27));

        __m256i* p0 = reinterpret_cast<__m256i*>(base + static_cast<size_t>(h0 >> shift) * 8);
        _mm256_store_si256(p0, _mm256_or_si256(_mm256_load_si256(p0), m0));
        __m256i* p1 = reinterpret_cast<__m256i*>(base + static_cast<size_t>(h1 >> shift) * 8);
        _mm256_store_si256(p1, _mm256_or_si256(_mm256_load_si256(p1), m1));
        __m256i* p2 = reinterpret_cast<__m256i*>(base + static_cast<size_t>(h2 >> shift) * 8);
        _mm256_store_si256(p2, _mm256_or_si256(_mm256_load_si256(p2), m2));
        __m256i* p3 = reinterpret_cast<__m256i*>(base + static_cast<size_t>(h3 >> shift) * 8);
        _mm256_store_si256(p3, _mm256_or_si256(_mm256_load_si256(p3), m3));
    }
#elif SIMD_HAS_NEON
    uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const uint32x4_t salt0 = vld1q_u32(kSalt);
    const uint32x4_t salt1 = vld1q_u32(kSalt + 4);
    const uint32x4_t ones = vdupq_n_u32(1);
    for (; i + 4 <= n; i += 4) {
        if (i + kPrefetchDist + 3 < n) {
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 1] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 2] >> shift) * 8);
            SIMD_PREFETCH_W(base + static_cast<size_t>(hashes[i + kPrefetchDist + 3] >> shift) * 8);
        }
        for (size_t k = 0; k < 4; ++k) {
            uint64_t hash = hashes[i + k];
            uint32x4_t vh = vdupq_n_u32(static_cast<uint32_t>(hash));
            int32x4_t s0 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt0), 27));
            int32x4_t s1 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt1), 27));
            uint32_t* blk = base + static_cast<size_t>(hash >> shift) * 8;
            vst1q_u32(blk, vorrq_u32(vld1q_u32(blk), vshlq_u32(ones, s0)));
            vst1q_u32(blk + 4, vorrq_u32(vld1q_u32(blk + 4), vshlq_u32(ones, s1)));
        }
    }
#endif
    if (i < n) {
        insert_batch_simd(hashes + i, n - i);
    }
}

SIMD_NO_AUTOVEC_FN
size_t ParquetSplitBlockBloomFilter::probe_batch_scalar(const uint64_t* hashes, size_t n,
                                                        uint8_t* out_matches) const {
    size_t hits = 0;
    const uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    for (size_t i = 0; i < n; ++i) {
        SIMD_NO_AUTOVEC_LOOP
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        uint32_t key = static_cast<uint32_t>(hash);
        const uint32_t* blk = base + block_idx * 8;
        uint8_t hit = 1;
        for (int j = 0; j < 8; ++j) {
            SIMD_NO_AUTOVEC_LOOP
            uint32_t bit = (key * kSalt[j]) >> 27;
            if ((blk[j] & (1u << bit)) == 0) {
                hit = 0;
                break;
            }
        }
        out_matches[i] = hit;
        hits += hit;
    }
    return hits;
}

size_t ParquetSplitBlockBloomFilter::probe_batch_simd(const uint64_t* hashes, size_t n,
                                                      uint8_t* out_matches) const {
    size_t hits = 0;
#if SIMD_HAS_AVX2
    const uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i ones = _mm256_set1_epi32(1);
    for (size_t i = 0; i < n; ++i) {
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        __m256i vh = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(hash)));
        __m256i bit_shifts = _mm256_srli_epi32(_mm256_mullo_epi32(vh, salt), 27);
        __m256i mask = _mm256_sllv_epi32(ones, bit_shifts);
        __m256i blk = _mm256_load_si256(reinterpret_cast<const __m256i*>(base + block_idx * 8));
        // _mm256_testc_si256(blk, mask) returns 1 iff (~blk & mask) == 0, i.e., all 8 bits set!
        uint8_t hit = static_cast<uint8_t>(_mm256_testc_si256(blk, mask));
        out_matches[i] = hit;
        hits += hit;
    }
#elif SIMD_HAS_NEON
    const uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const uint32x4_t salt0 = vld1q_u32(kSalt);
    const uint32x4_t salt1 = vld1q_u32(kSalt + 4);
    const uint32x4_t ones = vdupq_n_u32(1);
    for (size_t i = 0; i < n; ++i) {
        uint64_t hash = hashes[i];
        size_t block_idx = static_cast<size_t>(hash >> shift);
        uint32x4_t vh = vdupq_n_u32(static_cast<uint32_t>(hash));
        int32x4_t s0 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt0), 27));
        int32x4_t s1 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt1), 27));
        uint32x4_t m0 = vshlq_u32(ones, s0);
        uint32x4_t m1 = vshlq_u32(ones, s1);
        const uint32_t* blk = base + block_idx * 8;
        uint32x4_t miss = vorrq_u32(vbicq_u32(m0, vld1q_u32(blk)), vbicq_u32(m1, vld1q_u32(blk + 4)));
        uint8_t hit = (vmaxvq_u32(miss) == 0) ? 1 : 0;
        out_matches[i] = hit;
        hits += hit;
    }
#else
    return probe_batch_scalar(hashes, n, out_matches);
#endif
    return hits;
}

size_t ParquetSplitBlockBloomFilter::probe_batch_prefetch_unrolled(const uint64_t* hashes, size_t n,
                                                                   uint8_t* out_matches) const {
    size_t hits = 0;
    size_t i = 0;
#if SIMD_HAS_AVX2
    const uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const __m256i salt = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(kSalt));
    const __m256i ones = _mm256_set1_epi32(1);

    // 4-way unrolled SIMD probe + 16-ahead software prefetch (Velox / Doris pattern)
    for (; i + 4 <= n; i += 4) {
        if (i + kPrefetchDist + 3 < n) {
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 1] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 2] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 3] >> shift) * 8);
        }
        uint64_t h0 = hashes[i];
        uint64_t h1 = hashes[i + 1];
        uint64_t h2 = hashes[i + 2];
        uint64_t h3 = hashes[i + 3];

        __m256i vh0 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h0)));
        __m256i vh1 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h1)));
        __m256i vh2 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h2)));
        __m256i vh3 = _mm256_set1_epi32(static_cast<int32_t>(static_cast<uint32_t>(h3)));

        __m256i m0 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh0, salt), 27));
        __m256i m1 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh1, salt), 27));
        __m256i m2 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh2, salt), 27));
        __m256i m3 = _mm256_sllv_epi32(ones, _mm256_srli_epi32(_mm256_mullo_epi32(vh3, salt), 27));

        __m256i b0 = _mm256_load_si256(reinterpret_cast<const __m256i*>(base + static_cast<size_t>(h0 >> shift) * 8));
        __m256i b1 = _mm256_load_si256(reinterpret_cast<const __m256i*>(base + static_cast<size_t>(h1 >> shift) * 8));
        __m256i b2 = _mm256_load_si256(reinterpret_cast<const __m256i*>(base + static_cast<size_t>(h2 >> shift) * 8));
        __m256i b3 = _mm256_load_si256(reinterpret_cast<const __m256i*>(base + static_cast<size_t>(h3 >> shift) * 8));

        uint8_t r0 = static_cast<uint8_t>(_mm256_testc_si256(b0, m0));
        uint8_t r1 = static_cast<uint8_t>(_mm256_testc_si256(b1, m1));
        uint8_t r2 = static_cast<uint8_t>(_mm256_testc_si256(b2, m2));
        uint8_t r3 = static_cast<uint8_t>(_mm256_testc_si256(b3, m3));

        out_matches[i] = r0;
        out_matches[i + 1] = r1;
        out_matches[i + 2] = r2;
        out_matches[i + 3] = r3;
        hits += static_cast<size_t>(r0) + r1 + r2 + r3;
    }
#elif SIMD_HAS_NEON
    const uint32_t* base = blocks_.data();
    const uint32_t shift = block_shift_;
    const uint32x4_t salt0 = vld1q_u32(kSalt);
    const uint32x4_t salt1 = vld1q_u32(kSalt + 4);
    const uint32x4_t ones = vdupq_n_u32(1);
    for (; i + 4 <= n; i += 4) {
        if (i + kPrefetchDist + 3 < n) {
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 1] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 2] >> shift) * 8);
            SIMD_PREFETCH_R(base + static_cast<size_t>(hashes[i + kPrefetchDist + 3] >> shift) * 8);
        }
        for (size_t k = 0; k < 4; ++k) {
            uint64_t hash = hashes[i + k];
            uint32x4_t vh = vdupq_n_u32(static_cast<uint32_t>(hash));
            int32x4_t s0 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt0), 27));
            int32x4_t s1 = vreinterpretq_s32_u32(vshrq_n_u32(vmulq_u32(vh, salt1), 27));
            uint32x4_t m0 = vshlq_u32(ones, s0);
            uint32x4_t m1 = vshlq_u32(ones, s1);
            const uint32_t* blk = base + static_cast<size_t>(hash >> shift) * 8;
            uint32x4_t miss = vorrq_u32(vbicq_u32(m0, vld1q_u32(blk)), vbicq_u32(m1, vld1q_u32(blk + 4)));
            uint8_t hit = (vmaxvq_u32(miss) == 0) ? 1 : 0;
            out_matches[i + k] = hit;
            hits += hit;
        }
    }
#endif
    if (i < n) {
        hits += probe_batch_simd(hashes + i, n - i, out_matches + i);
    }
    return hits;
}

}  // namespace simd_bench::hashtable_bloom
