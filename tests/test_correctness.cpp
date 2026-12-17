#include "simd_bench/agg_filter_bitmap_ops.h"
#include "simd_bench/codec_string_ops.h"
#include "simd_bench/compute_ops.h"
#include "simd_bench/filter_encoding_ops.h"
#include "simd_bench/hash_aggregate.h"
#include "simd_bench/hash_join.h"
#include "simd_bench/hash_ops.h"
#include "simd_bench/hashtable_bloom_ops.h"
#include "simd_bench/memory_ops.h"
#include "simd_bench/simd_config.h"
#include "simd_bench/sort_vector_ops.h"
#include "simd_bench/string_ops.h"
#include "simd_bench/text_ops.h"

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
#  include "simd_bench/xxh3_variants.h"
#endif
#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
#  include "highwayhash/highwayhash_target.h"
#  include "highwayhash/instruction_sets.h"
#endif
#ifdef SIMD_BENCH_HAS_SIMDJSON
#  include <simdjson.h>
#endif
#ifdef SIMD_BENCH_HAS_NLOHMANN_JSON
#  include <nlohmann/json.hpp>
#endif
#ifdef SIMD_BENCH_HAS_SIMDUTF
#  include <simdutf.h>
#endif
#ifdef SIMD_BENCH_HAS_ARROW
#  include <arrow/api.h>
#  include <arrow/compute/api.h>
#  include <arrow/util/bitmap_ops.h>
#  include <arrow/util/compression.h>
#  include <arrow/util/cpu_info.h>
#  include <arrow/util/utf8.h>
#endif
#ifdef SIMD_BENCH_HAS_ARROW_CSV
#  include <arrow/csv/api.h>
#  include <arrow/csv/parser.h>
#endif
#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
#  include "simd_bench/arrow_hashing32.h"
#endif
#ifdef SIMD_BENCH_HAS_PARQUET
#  include <parquet/encoding.h>
#  include <parquet/types.h>
#endif
#ifdef SIMD_BENCH_HAS_LZ4
#  include <lz4.h>
#endif
#ifdef SIMD_BENCH_HAS_SNAPPY
#  include <snappy.h>
#endif
#ifdef SIMD_BENCH_HAS_RE2
#  include <re2/re2.h>
#endif
#ifdef SIMD_BENCH_HAS_ROARING
#  include <roaring/roaring.hh>
#endif
#ifdef SIMD_BENCH_HAS_HWY_VQSORT
#  include <hwy/contrib/sort/vqsort.h>
#endif
#ifdef SIMD_BENCH_HAS_SIMSIMD
#  include <simsimd/simsimd.h>
#endif

#include <algorithm>
#include <cfloat>
#include <cmath>
#include <cstring>
#include <iostream>
#include <limits>
#include <numeric>
#include <random>
#include <string>
#include <vector>

#define ASSERT_TRUE(cond)                                                                           \
    do {                                                                                            \
        if (!(cond)) {                                                                              \
            std::cerr << "FAIL at " << __FILE__ << ":" << __LINE__ << ": " #cond << std::endl;      \
            std::exit(1);                                                                           \
        }                                                                                           \
    } while (0)

#define ASSERT_EQ(a, b)                                                                             \
    do {                                                                                            \
        auto _va = (a);                                                                             \
        auto _vb = (b);                                                                             \
        if (!(_va == _vb)) {                                                                        \
            std::cerr << "FAIL at " << __FILE__ << ":" << __LINE__ << ": " #a " (" << _va           \
                      << ") != " #b " (" << _vb << ")" << std::endl;                                \
            std::exit(1);                                                                           \
        }                                                                                           \
    } while (0)

namespace {

void test_compute() {
    std::mt19937 rng(123);
    for (size_t n : {size_t(0), size_t(1), size_t(7), size_t(15), size_t(31), size_t(33), size_t(127), size_t(4099)}) {
        std::vector<int64_t> vi64(n);
        std::vector<int32_t> vi32(n);
        std::vector<float> vf1(n), vf2(n), vf3(n);
        for (size_t i = 0; i < n; ++i) {
            vi64[i] = static_cast<int64_t>(rng() % 20001) - 10000;
            vi32[i] = static_cast<int32_t>(rng() % 20001) - 10000;
            vf1[i] = static_cast<float>((static_cast<int>(rng() % 200) - 100)) * 0.1f;
            vf2[i] = static_cast<float>((static_cast<int>(rng() % 200) - 100)) * 0.1f;
            vf3[i] = vf2[i];
        }

        ASSERT_EQ(simd_bench::compute::sum_i64_scalar(vi64.data(), n),
                  simd_bench::compute::sum_i64_simd(vi64.data(), n));

        float d1 = simd_bench::compute::dot_f32_scalar(vf1.data(), vf2.data(), n);
        float d2 = simd_bench::compute::dot_f32_simd(vf1.data(), vf2.data(), n);
        ASSERT_TRUE(std::fabs(d1 - d2) <= 1e-2f + 1e-4f * std::fabs(d1));

        auto mm1 = simd_bench::compute::minmax_i32_scalar(vi32.data(), n);
        auto mm2 = simd_bench::compute::minmax_i32_simd(vi32.data(), n);
        ASSERT_EQ(mm1.first, mm2.first);
        ASSERT_EQ(mm1.second, mm2.second);

        simd_bench::compute::saxpy_f32_scalar(1.75f, vf1.data(), vf2.data(), n);
        simd_bench::compute::saxpy_f32_simd(1.75f, vf1.data(), vf3.data(), n);
        for (size_t i = 0; i < n; ++i) {
            ASSERT_TRUE(std::fabs(vf2[i] - vf3[i]) <= 1e-4f);
        }

        std::vector<uint8_t> m1(n), m2(n);
        simd_bench::compute::cmp_gt_i32_scalar(vi32.data(), n, 500, m1.data());
        simd_bench::compute::cmp_gt_i32_simd(vi32.data(), n, 500, m2.data());
        ASSERT_TRUE(m1 == m2);

        std::vector<int32_t> p1(n), p2(n);
        simd_bench::compute::prefix_sum_i32_scalar(vi32.data(), p1.data(), n);
        simd_bench::compute::prefix_sum_i32_simd(vi32.data(), p2.data(), n);
        ASSERT_TRUE(p1 == p2);
    }
    std::cout << "[PASS] compute_ops" << std::endl;
}

void test_memory() {
    std::mt19937 rng(456);
    for (size_t n : {size_t(0), size_t(1), size_t(15), size_t(31), size_t(63), size_t(129), size_t(1027)}) {
        std::vector<uint8_t> a(n), b(n), out1(n, 0), out2(n, 0);
        for (size_t i = 0; i < n; ++i) {
            a[i] = static_cast<uint8_t>(rng());
            b[i] = static_cast<uint8_t>(rng());
        }

        simd_bench::memory::memcpy_scalar(out1.data(), a.data(), n);
        simd_bench::memory::memcpy_simd(out2.data(), a.data(), n);
        ASSERT_TRUE(out1 == a && out2 == a);

        simd_bench::memory::memset_scalar(out1.data(), 0x5C, n);
        simd_bench::memory::memset_simd(out2.data(), 0x5C, n);
        ASSERT_TRUE(out1 == out2);

        ASSERT_EQ(simd_bench::memory::memcmp_scalar(a.data(), a.data(), n), 0);
        ASSERT_EQ(simd_bench::memory::memcmp_simd(a.data(), a.data(), n), 0);
        if (n > 0) {
            auto a_mod = a;
            a_mod[n - 1] ^= 0x01;
            int c1 = simd_bench::memory::memcmp_scalar(a.data(), a_mod.data(), n);
            int c2 = simd_bench::memory::memcmp_simd(a.data(), a_mod.data(), n);
            ASSERT_EQ((c1 > 0) - (c1 < 0), (c2 > 0) - (c2 < 0));

            uint8_t target = a[n / 2];
            ASSERT_EQ(simd_bench::memory::memchr_scalar(a.data(), target, n),
                      simd_bench::memory::memchr_simd(a.data(), target, n));
        }

        size_t pc1 = simd_bench::memory::bitmap_and_popcount_scalar(a.data(), b.data(), out1.data(), n);
        size_t pc2 = simd_bench::memory::bitmap_and_popcount_simd(a.data(), b.data(), out2.data(), n);
        ASSERT_EQ(pc1, pc2);
        ASSERT_TRUE(out1 == out2);
    }
    std::cout << "[PASS] memory_ops" << std::endl;
}

void test_string() {
    std::mt19937 rng(789);
    for (size_t n : {size_t(0), size_t(1), size_t(13), size_t(31), size_t(32), size_t(65), size_t(519)}) {
        std::string s(n, ' ');
        for (size_t i = 0; i < n; ++i) s[i] = static_cast<char>(' ' + (rng() % 95));

        ASSERT_EQ(simd_bench::string_ops::strlen_scalar(s.c_str()), n);
        ASSERT_EQ(simd_bench::string_ops::strlen_simd(s.c_str()), n);

        std::string l1(n, '\0'), l2(n, '\0');
        simd_bench::string_ops::to_lower_ascii_scalar(s.data(), l1.data(), n);
        simd_bench::string_ops::to_lower_ascii_simd(s.data(), l2.data(), n);
        ASSERT_EQ(l1, l2);

        ASSERT_TRUE(simd_bench::string_ops::is_ascii_scalar(s.data(), n));
        ASSERT_TRUE(simd_bench::string_ops::is_ascii_simd(s.data(), n));
        if (n > 0) {
            std::string non_ascii = s;
            non_ascii[n - 1] = static_cast<char>(0xC3);
            ASSERT_TRUE(!simd_bench::string_ops::is_ascii_scalar(non_ascii.data(), n));
            ASSERT_TRUE(!simd_bench::string_ops::is_ascii_simd(non_ascii.data(), n));
        }

        ASSERT_EQ(simd_bench::string_ops::count_char_scalar(s.data(), n, ','),
                  simd_bench::string_ops::count_char_simd(s.data(), n, ','));

        if (n >= 12) {
            std::string needle = s.substr(n - 9, 7);
            ASSERT_EQ(simd_bench::string_ops::substr_find_scalar(s.data(), n, needle.data(), needle.size()),
                      simd_bench::string_ops::substr_find_simd(s.data(), n, needle.data(), needle.size()));
            std::string missing = "~~NOT_HERE~~";
            ASSERT_EQ(simd_bench::string_ops::substr_find_scalar(s.data(), n, missing.data(), missing.size()),
                      simd_bench::string_ops::substr_find_simd(s.data(), n, missing.data(), missing.size()));
        }

        std::vector<uint8_t> raw(n);
        for (size_t i = 0; i < n; ++i) raw[i] = static_cast<uint8_t>(rng());
        std::string h1(2 * n, '\0'), h2(2 * n, '\0');
        simd_bench::string_ops::hex_encode_scalar(raw.data(), n, h1.data());
        simd_bench::string_ops::hex_encode_simd(raw.data(), n, h2.data());
        ASSERT_EQ(h1, h2);
    }
    std::cout << "[PASS] string_ops" << std::endl;
}

void test_hash() {
    std::mt19937 rng(321);
    const size_t n = 4099;
    std::vector<uint32_t> k32(n), h32_s(n), h32_v(n);
    for (auto& x : k32) x = rng();
    simd_bench::hash_ops::batch_hash_u32_scalar(k32.data(), h32_s.data(), n);
    simd_bench::hash_ops::batch_hash_u32_simd(k32.data(), h32_v.data(), n);
    ASSERT_TRUE(h32_s == h32_v);

    // Blocked Bloom Filter: 0 false negatives + exact match between scalar and SIMD
    simd_bench::hash_ops::BlockedBloomFilter bf(10000, 10.0);
    std::mt19937_64 rng64(99);
    std::vector<uint64_t> build_h(10000);
    for (auto& h : build_h) h = simd_bench::hash_ops::int_hash_crc32_hw(rng64());
    bf.insert_batch(build_h.data(), build_h.size());

    std::vector<uint64_t> probe_h(20000);
    for (size_t i = 0; i < 10000; ++i) probe_h[i] = build_h[i];
    for (size_t i = 10000; i < 20000; ++i) probe_h[i] = simd_bench::hash_ops::int_hash_crc32_hw(rng64());

    std::vector<uint8_t> m_s(20000), m_v(20000);
    size_t c_s = bf.find_batch_scalar(probe_h.data(), probe_h.size(), m_s.data());
    size_t c_v = bf.find_batch_simd(probe_h.data(), probe_h.size(), m_v.data());
    ASSERT_EQ(c_s, c_v);
    ASSERT_TRUE(m_s == m_v);
    // All inserted elements MUST hit (0 false negatives)
    for (size_t i = 0; i < 10000; ++i) ASSERT_EQ(m_v[i], 1);
    // False positive rate at 10 bits/key should be well under 5%
    ASSERT_TRUE(c_v < 10500);

    std::cout << "[PASS] hash_ops & BlockedBloomFilter (FPR=" << (c_v - 10000) / 100.0 << "%)" << std::endl;
}

void test_filter_encoding() {
    std::mt19937 rng(654);
    for (size_t n : {size_t(0), size_t(1), size_t(17), size_t(31), size_t(32), size_t(100), size_t(4099)}) {
        std::vector<int32_t> data(n), out1(n + 16), out2(n + 16);
        std::vector<uint8_t> mask(n);
        std::vector<uint32_t> sel1(n + 16), sel2(n + 16);
        for (size_t i = 0; i < n; ++i) {
            data[i] = static_cast<int32_t>(rng());
            mask[i] = (rng() % 3 == 0) ? 1 : 0;
        }
        size_t c1 = simd_bench::filter_enc::filter_i32_scalar(data.data(), mask.data(), n, out1.data());
        size_t c2 = simd_bench::filter_enc::filter_i32_simd(data.data(), mask.data(), n, out2.data());
        ASSERT_EQ(c1, c2);
        ASSERT_TRUE(std::equal(out1.begin(), out1.begin() + static_cast<ptrdiff_t>(c1), out2.begin()));

        size_t s1 = simd_bench::filter_enc::build_selection_vector_scalar(mask.data(), n, sel1.data());
        size_t s2 = simd_bench::filter_enc::build_selection_vector_simd(mask.data(), n, sel2.data());
        ASSERT_EQ(s1, s2);
        ASSERT_TRUE(std::equal(sel1.begin(), sel1.begin() + static_cast<ptrdiff_t>(s1), sel2.begin()));

        for (int bw : {4, 8, 12, 16}) {
            std::vector<uint32_t> orig(n), u1(n), u2(n);
            uint32_t m = (1u << bw) - 1u;
            for (size_t i = 0; i < n; ++i) orig[i] = rng() & m;
            std::vector<uint8_t> packed((n * static_cast<size_t>(bw) + 7) / 8 + 16, 0);
            simd_bench::filter_enc::bit_pack_u32(orig.data(), n, bw, packed.data());
            simd_bench::filter_enc::bit_unpack_u32_scalar(packed.data(), n, bw, u1.data());
            simd_bench::filter_enc::bit_unpack_u32_simd(packed.data(), n, bw, u2.data());
            ASSERT_TRUE(u1 == orig);
            ASSERT_TRUE(u2 == orig);
        }

        std::vector<float> orig_f(n), dec_s(n), dec_v(n);
        for (size_t i = 0; i < n; ++i) orig_f[i] = static_cast<float>(i) * 0.375f - 10.0f;
        std::vector<uint8_t> enc_f(n * 4);
        simd_bench::filter_enc::byte_stream_split_encode_f32_scalar(orig_f.data(), n, enc_f.data());
        simd_bench::filter_enc::byte_stream_split_decode_f32_scalar(enc_f.data(), n, dec_s.data());
        simd_bench::filter_enc::byte_stream_split_decode_f32_simd(enc_f.data(), n, dec_v.data());
        ASSERT_TRUE(dec_s == orig_f);
        ASSERT_TRUE(dec_v == orig_f);

        std::vector<int32_t> d1(n), d2(n);
        for (size_t i = 0; i < n; ++i) d1[i] = d2[i] = static_cast<int32_t>(rng() % 50);
        simd_bench::filter_enc::delta_decode_i32_scalar(d1.data(), n, -5, 1000);
        simd_bench::filter_enc::delta_decode_i32_simd(d2.data(), n, -5, 1000);
        ASSERT_TRUE(d1 == d2);
    }
    std::cout << "[PASS] filter_encoding_ops" << std::endl;
}

void test_hash_aggregate() {
    auto sort_rows = [](std::vector<simd_bench::operators::AggResultRow>& v) {
        std::sort(v.begin(), v.end(), [](const auto& a, const auto& b) { return a.key < b.key; });
    };
    auto check_equal = [&](const std::vector<int64_t>& keys, const std::vector<int32_t>& vals) {
        auto r_std = simd_bench::operators::hash_agg_scalar_stdmap(keys.data(), vals.data(), keys.size());
        auto r_ch = simd_bench::operators::hash_agg_clickhouse_style(keys.data(), vals.data(), keys.size());
        auto r_doris = simd_bench::operators::hash_agg_doris_swiss_style(keys.data(), vals.data(), keys.size());
        sort_rows(r_std);
        sort_rows(r_ch);
        sort_rows(r_doris);
        ASSERT_EQ(r_std.size(), r_ch.size());
        ASSERT_EQ(r_std.size(), r_doris.size());
        for (size_t i = 0; i < r_std.size(); ++i) {
            ASSERT_EQ(r_std[i].key, r_ch[i].key);
            ASSERT_EQ(r_std[i].sum, r_ch[i].sum);
            ASSERT_EQ(r_std[i].count, r_ch[i].count);
            ASSERT_EQ(r_std[i].min_val, r_ch[i].min_val);
            ASSERT_EQ(r_std[i].max_val, r_ch[i].max_val);

            ASSERT_EQ(r_std[i].key, r_doris[i].key);
            ASSERT_EQ(r_std[i].sum, r_doris[i].sum);
            ASSERT_EQ(r_std[i].count, r_doris[i].count);
            ASSERT_EQ(r_std[i].min_val, r_doris[i].min_val);
            ASSERT_EQ(r_std[i].max_val, r_doris[i].max_val);
        }
    };

    std::mt19937_64 rng(777);
    // Test 1: Dense keys (triggers ClickHouse FixedHashTable fast path)
    {
        size_t n = 50000;
        std::vector<int64_t> k(n);
        std::vector<int32_t> v(n);
        for (size_t i = 0; i < n; ++i) {
            k[i] = static_cast<int64_t>(rng() % 2000);
            v[i] = static_cast<int32_t>((rng() % 20001) - 10000);
        }
        check_equal(k, v);
    }
    // Test 2: Sparse high-cardinality keys (triggers dynamic rehash + general HashTable)
    {
        size_t n = 80000;
        std::vector<int64_t> k(n);
        std::vector<int32_t> v(n);
        for (size_t i = 0; i < n; ++i) {
            k[i] = static_cast<int64_t>((rng() % 25000) * 0x9e3779b97f4a7c15ULL);
            v[i] = static_cast<int32_t>((rng() % 20001) - 10000);
        }
        check_equal(k, v);
    }
    // Test 3: Conditional Sum
    {
        size_t n = 10003;
        std::vector<int32_t> v(n);
        std::vector<uint8_t> f(n);
        for (size_t i = 0; i < n; ++i) {
            v[i] = static_cast<int32_t>((rng() % 20001) - 10000);
            f[i] = (rng() % 3 == 0) ? 1 : 0;
        }
        ASSERT_EQ(simd_bench::operators::conditional_sum_i32_scalar(v.data(), f.data(), n),
                  simd_bench::operators::conditional_sum_i32_simd(v.data(), f.data(), n));
    }
    std::cout << "[PASS] hash_aggregate (ClickHouse & Doris SwissTable)" << std::endl;
}

void test_hash_join() {
    std::mt19937_64 rng(888);
    const size_t build_n = 10000;
    const size_t probe_n = 50000;
    std::vector<int64_t> bk(build_n), pk(probe_n);
    std::vector<int32_t> bv(build_n), pv(probe_n);

    // Include duplicate keys on build side (1-to-N join)
    for (size_t i = 0; i < build_n; ++i) {
        uint64_t id = (i % 5 == 0 && i > 0) ? (i - 1) : i;
        bk[i] = static_cast<int64_t>((id + 1) * 0x9e3779b97f4a7c15ULL);
        bv[i] = static_cast<int32_t>(i);
    }
    for (size_t i = 0; i < probe_n; ++i) {
        if (i % 4 == 0) {
            pk[i] = bk[rng() % build_n];
        } else {
            pk[i] = static_cast<int64_t>((build_n + 500 + (rng() % 1000000)) * 0x9e3779b97f4a7c15ULL);
        }
        pv[i] = static_cast<int32_t>(i);
    }

    auto ref = simd_bench::operators::hash_join_scalar_stdmap(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n);
    auto d0 = simd_bench::operators::hash_join_doris_style(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, false);
    auto d1 = simd_bench::operators::hash_join_doris_style(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, true);
    auto s0 = simd_bench::operators::hash_join_swiss_simd(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, false);
    auto s1 = simd_bench::operators::hash_join_swiss_simd(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, true);

    ASSERT_EQ(ref.match_count, d0.match_count);
    ASSERT_EQ(ref.checksum, d0.checksum);
    ASSERT_EQ(ref.match_count, d1.match_count);
    ASSERT_EQ(ref.checksum, d1.checksum);
    ASSERT_EQ(ref.match_count, s0.match_count);
    ASSERT_EQ(ref.checksum, s0.checksum);
    ASSERT_EQ(ref.match_count, s1.match_count);
    ASSERT_EQ(ref.checksum, s1.checksum);
    std::cout << "[PASS] hash_join (Doris & SwissSIMD, matches=" << ref.match_count << ")" << std::endl;
}

void test_text_parsing() {
    // 1. UTF-8 validation agreement (valid ASCII, multilingual, invalid edge cases)
    const std::string valid_ascii = "SELECT id, sum(val) FROM events WHERE region = 'ap-southeast-1';";
    const std::string valid_multi =
        "SIMD\xE5\x90\x91\xE9\x87\x8F\xE5\x8C\x96 caf\xC3\xA9 \xF0\x9F\x9A\x80\xF0\x9F\x94\xA5";
    const std::vector<std::string> invalid_utf8_cases = {
        std::string("\xC0\xAF", 2),              // overlong '/'
        std::string("\xE0\x80\xAF", 3),          // overlong 3-byte
        std::string("\xED\xA0\x80", 3),          // UTF-16 high surrogate U+D800
        std::string("\xF4\x90\x80\x80", 4),      // > U+10FFFF
        std::string("\xE4\xB8", 2),              // truncated 3-byte
        std::string("abc\x80xyz", 7),            // stray continuation byte
    };

    ASSERT_TRUE(simd_bench::text_ops::validate_utf8_scalar(valid_ascii.data(), valid_ascii.size()));
    ASSERT_TRUE(simd_bench::text_ops::validate_utf8_scalar(valid_multi.data(), valid_multi.size()));
    for (const auto& bad : invalid_utf8_cases) {
        ASSERT_TRUE(!simd_bench::text_ops::validate_utf8_scalar(bad.data(), bad.size()));
    }

#ifdef SIMD_BENCH_HAS_SIMDUTF
    const simdutf::implementation* saved_utf = simdutf::get_active_implementation();
    ASSERT_TRUE(simdutf::validate_utf8(valid_ascii.data(), valid_ascii.size()));
    ASSERT_TRUE(simdutf::validate_utf8(valid_multi.data(), valid_multi.size()));
    for (const auto& bad : invalid_utf8_cases) {
        ASSERT_TRUE(!simdutf::validate_utf8(bad.data(), bad.size()));
    }
    if (const auto* fb = simdutf::get_available_implementations()["fallback"]) {
        simdutf::get_active_implementation() = fb;
        ASSERT_TRUE(simdutf::validate_utf8(valid_multi.data(), valid_multi.size()));
        for (const auto& bad : invalid_utf8_cases) {
            ASSERT_TRUE(!simdutf::validate_utf8(bad.data(), bad.size()));
        }
        simdutf::get_active_implementation() = saved_utf;
    }
#endif
#ifdef SIMD_BENCH_HAS_ARROW
    arrow::util::InitializeUTF8();
    ASSERT_TRUE(arrow::util::ValidateUTF8(
        reinterpret_cast<const uint8_t*>(valid_multi.data()), static_cast<int64_t>(valid_multi.size())));
    for (const auto& bad : invalid_utf8_cases) {
        ASSERT_TRUE(!arrow::util::ValidateUTF8(
            reinterpret_cast<const uint8_t*>(bad.data()), static_cast<int64_t>(bad.size())));
    }
#endif

    // 2. Base64 encode/decode scalar vs simdutf across edge lengths
    std::mt19937 rng(77);
    for (size_t n : {size_t(0), size_t(1), size_t(2), size_t(3), size_t(15), size_t(31), size_t(64), size_t(1025)}) {
        std::vector<uint8_t> raw(n);
        for (size_t i = 0; i < n; ++i) raw[i] = static_cast<uint8_t>(rng() & 0xFF);
        std::string enc_scalar(simd_bench::text_ops::base64_encoded_size(n), '\0');
        size_t enc_len = simd_bench::text_ops::base64_encode_scalar(raw.data(), raw.size(), enc_scalar.data());
        ASSERT_EQ(enc_len, enc_scalar.size());

        std::vector<uint8_t> dec_scalar(n + 4, 0);
        size_t dec_len = 0;
        ASSERT_TRUE(simd_bench::text_ops::base64_decode_scalar(enc_scalar.data(), enc_scalar.size(), dec_scalar.data(), &dec_len));
        ASSERT_EQ(dec_len, n);
        dec_scalar.resize(dec_len);
        ASSERT_TRUE(dec_scalar == raw);

#ifdef SIMD_BENCH_HAS_SIMDUTF
        std::string enc_simd(simdutf::base64_length_from_binary(n), '\0');
        size_t simd_len = simdutf::binary_to_base64(
            reinterpret_cast<const char*>(raw.data()), raw.size(), enc_simd.data());
        ASSERT_EQ(simd_len, enc_scalar.size());
        ASSERT_TRUE(enc_simd == enc_scalar);

        std::vector<uint8_t> dec_simd(simdutf::maximal_binary_length_from_base64(enc_simd.data(), enc_simd.size()) + 4, 0);
        auto res = simdutf::base64_to_binary(enc_simd.data(), enc_simd.size(), reinterpret_cast<char*>(dec_simd.data()));
        ASSERT_TRUE(res.error == simdutf::SUCCESS);
        ASSERT_EQ(res.count, n);
        dec_simd.resize(res.count);
        ASSERT_TRUE(dec_simd == raw);
#endif
    }

    // 3. CSV structural scanner (Scalar vs AVX2+PCLMULQDQ/NEON) + Arrow CSV BlockParser
    std::string csv = "id,name,desc\n";
    for (int i = 1; i <= 50; ++i) {
        csv += std::to_string(i) + ",\"Alice \"\"A\"\", " + std::to_string(i) + "\",\"x,y,z\"\r\n";
    }
    std::vector<uint32_t> off_s(csv.size()), off_v(csv.size());
    size_t cs = simd_bench::text_ops::csv_scan_structural_scalar(csv.data(), csv.size(), off_s.data());
    size_t cv = simd_bench::text_ops::csv_scan_structural_simd(csv.data(), csv.size(), off_v.data());
    ASSERT_EQ(cs, cv);
    for (size_t i = 0; i < cs; ++i) ASSERT_EQ(off_s[i], off_v[i]);

    auto csv_stats = simd_bench::text_ops::csv_parse_scalar(csv.data(), csv.size(), true);
    ASSERT_EQ(csv_stats.rows, size_t(50));
    ASSERT_EQ(csv_stats.col0_sum, int64_t(50 * 51 / 2));

#ifdef SIMD_BENCH_HAS_ARROW_CSV
    {
        arrow::csv::BlockParser parser(arrow::csv::ParseOptions::Defaults());
        uint32_t parsed = 0;
        auto st = parser.ParseFinal(csv, &parsed);
        ASSERT_TRUE(st.ok());
        ASSERT_EQ(parser.num_rows(), 51);  // header + 50 rows
        ASSERT_EQ(parser.num_cols(), 3);
    }
#endif

    // 4. JSON parsing agreement: simdjson (DOM/OnDemand/fallback) vs nlohmann::json
    const std::string json_doc =
        "[{\"id\":10,\"qty\":2,\"note\":\"a\\\"b\"},{\"id\":25,\"qty\":5,\"note\":\"ok\"},{\"id\":100,\"qty\":3}]";
    int64_t expected_sum = (10 + 2) + (25 + 5) + (100 + 3);
#ifdef SIMD_BENCH_HAS_NLOHMANN_JSON
    {
        auto j = nlohmann::json::parse(json_doc);
        int64_t s = 0;
        for (const auto& item : j) s += item["id"].get<int64_t>() + item["qty"].get<int64_t>();
        ASSERT_EQ(s, expected_sum);
    }
#endif
#ifdef SIMD_BENCH_HAS_SIMDJSON
    {
        simdjson::padded_string padded(json_doc);
        simdjson::dom::parser dom_p;
        int64_t s_dom = 0;
        for (simdjson::dom::element el : dom_p.parse(padded).get_array()) {
            s_dom += el["id"].get_int64().value() + el["qty"].get_int64().value();
        }
        ASSERT_EQ(s_dom, expected_sum);

        simdjson::ondemand::parser od_p;
        int64_t s_od = 0;
        auto doc = od_p.iterate(padded);
        for (auto el : doc.get_array()) {
            auto obj = el.get_object();
            s_od += obj["id"].get_int64().value() + obj["qty"].get_int64().value();
        }
        ASSERT_EQ(s_od, expected_sum);
    }
#endif
    std::cout << "[PASS] text_parsing (UTF-8, Base64, CSV, JSON)" << std::endl;
}

void test_hash_libs() {
    std::mt19937 rng(999);
    const std::vector<size_t> lens = {0, 1, 7, 15, 16, 17, 31, 32, 33, 128, 240, 241, 1024, 65536};

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
    for (size_t n : lens) {
        std::vector<uint8_t> buf(n);
        for (size_t i = 0; i < n; ++i) buf[i] = static_cast<uint8_t>(rng() & 0xFF);
        uint64_t h64_s = simd_bench::xxh3_bench::xxh3_64_scalar(buf.data(), n);
        auto h128_s = simd_bench::xxh3_bench::xxh3_128_scalar(buf.data(), n);
#  ifdef SIMD_BENCH_HAS_XXH3_SSE2
        ASSERT_EQ(h64_s, simd_bench::xxh3_bench::xxh3_64_sse2(buf.data(), n));
        ASSERT_TRUE(h128_s == simd_bench::xxh3_bench::xxh3_128_sse2(buf.data(), n));
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
        ASSERT_EQ(h64_s, simd_bench::xxh3_bench::xxh3_64_avx2(buf.data(), n));
        ASSERT_TRUE(h128_s == simd_bench::xxh3_bench::xxh3_128_avx2(buf.data(), n));
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_NEON
        ASSERT_EQ(h64_s, simd_bench::xxh3_bench::xxh3_64_neon(buf.data(), n));
        ASSERT_TRUE(h128_s == simd_bench::xxh3_bench::xxh3_128_neon(buf.data(), n));
#  endif
    }
    std::cout << "[PASS] XXH3 multi-ISA (Scalar/SSE2/AVX2/NEON bit-exact)" << std::endl;
#endif

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
    const highwayhash::HHKey key HH_ALIGNAS(32) = {1, 2, 3, 4};
    for (size_t n : lens) {
        std::vector<uint8_t> buf(n);
        for (size_t i = 0; i < n; ++i) buf[i] = static_cast<uint8_t>(rng() & 0xFF);
        const char* p = reinterpret_cast<const char*>(buf.data());
        highwayhash::HHResult64 r_port = 0, r_disp = 0;
        highwayhash::HighwayHash<HH_TARGET_Portable>()(key, p, n, &r_port);
        highwayhash::InstructionSets::Run<highwayhash::HighwayHash>(key, p, n, &r_disp);
        ASSERT_EQ(r_port, r_disp);
#  ifdef SIMD_BENCH_HAS_HH_SSE41
        highwayhash::HHResult64 r_sse = 0;
        highwayhash::HighwayHash<HH_TARGET_SSE41>()(key, p, n, &r_sse);
        ASSERT_EQ(r_port, r_sse);
#  endif
#  ifdef SIMD_BENCH_HAS_HH_AVX2
        highwayhash::HHResult64 r_avx2 = 0;
        highwayhash::HighwayHash<HH_TARGET_AVX2>()(key, p, n, &r_avx2);
        ASSERT_EQ(r_port, r_avx2);
#  endif
#  ifdef SIMD_BENCH_HAS_HH_NEON
        highwayhash::HHResult64 r_neon = 0;
        highwayhash::HighwayHash<HH_TARGET_NEON>()(key, p, n, &r_neon);
        ASSERT_EQ(r_port, r_neon);
#  endif
    }
    std::cout << "[PASS] HighwayHash multi-ISA (Portable/SSE4.1/AVX2/NEON bit-exact)" << std::endl;
#endif

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
    const int64_t hw_flags = arrow::internal::CpuInfo::GetInstance()->hardware_flags();
    for (size_t key_len : {size_t(8), size_t(12), size_t(16), size_t(24), size_t(32), size_t(64)}) {
        const uint32_t num_keys = 1029;
        std::vector<uint8_t> keys(num_keys * key_len + 64, 0);
        for (size_t i = 0; i < num_keys * key_len; ++i) keys[i] = static_cast<uint8_t>(rng() & 0xFF);
        std::vector<uint32_t> h_scalar(num_keys), h_simd(num_keys), tmp(num_keys);
        arrow::compute::Hashing32::HashFixed(0, false, num_keys, key_len, keys.data(), h_scalar.data(), tmp.data());
        arrow::compute::Hashing32::HashFixed(hw_flags, false, num_keys, key_len, keys.data(), h_simd.data(), tmp.data());
        ASSERT_TRUE(h_scalar == h_simd);
    }
    {
        const uint32_t num_keys = 1029;
        std::vector<uint32_t> offsets(num_keys + 1);
        std::vector<uint8_t> data;
        for (uint32_t i = 0; i < num_keys; ++i) {
            offsets[i] = static_cast<uint32_t>(data.size());
            size_t len = (i == 0) ? 0 : ((i % 7 == 0) ? 16 : (rng() % 97));
            for (size_t j = 0; j < len; ++j) data.push_back(static_cast<uint8_t>(rng() & 0xFF));
        }
        offsets[num_keys] = static_cast<uint32_t>(data.size());
        data.resize(data.size() + 64, 0);
        std::vector<uint32_t> h_scalar(num_keys), h_simd(num_keys), tmp(num_keys);
        arrow::compute::Hashing32::HashVarLen(0, false, num_keys, offsets.data(), data.data(), h_scalar.data(), tmp.data());
        arrow::compute::Hashing32::HashVarLen(hw_flags, false, num_keys, offsets.data(), data.data(), h_simd.data(), tmp.data());
        ASSERT_TRUE(h_scalar == h_simd);
    }
    std::cout << "[PASS] Arrow Hashing32 (Scalar vs AVX2 bit-exact on Fixed & VarLen)" << std::endl;
#endif
}

#ifdef SIMD_BENCH_HAS_ARROW
void ensure_arrow_compute_init() {
    static bool initialized = []() {
        auto st = arrow::compute::Initialize();
        ASSERT_TRUE(st.ok());
        return true;
    }();
    (void)initialized;
}
#endif

void test_agg_filter_bitmap() {
    namespace afb = simd_bench::agg_filter_bitmap;
    std::mt19937_64 rng(20261);

    // 1. Category 1: Nullable simple aggregations (sum, min, max, minmax, count, avg)
    const std::vector<size_t> agg_sizes = {0, 1, 2, 3, 4, 7, 8, 15, 16, 31, 32, 33, 63, 64, 65, 127, 129, 1025, 4099};
    for (size_t n : agg_sizes) {
        for (int null_mode : {0, 10, 50, 100}) {  // 0%, 10%, 50%, 100% nulls
            std::vector<int64_t> vi64(n);
            std::vector<double> vf64(n);
            std::vector<uint8_t> valid(n, 0);
            for (size_t i = 0; i < n; ++i) {
                bool is_valid = false;
                if (null_mode == 0) {
                    is_valid = true;
                } else if (null_mode == 100) {
                    is_valid = false;
                } else if (null_mode == 50) {
                    // Mix all-valid 64-row blocks, all-null 64-row blocks, and random blocks
                    size_t blk = i / 64;
                    if (blk % 4 == 0) is_valid = true;
                    else if (blk % 4 == 1) is_valid = false;
                    else is_valid = ((rng() % 100) >= 50);
                } else {
                    is_valid = ((rng() % 100) >= static_cast<uint64_t>(null_mode));
                }
                // Use non-1 truthy bytes occasionally to verify valid[i] != 0 semantics
                valid[i] = is_valid ? static_cast<uint8_t>(1 + (i % 7)) : 0;
                if (is_valid) {
                    vi64[i] = static_cast<int64_t>(rng() % 200001) - 100000;
                    vf64[i] = static_cast<double>(static_cast<int64_t>(rng() % 20001) - 10000) * 0.125;
                } else {
                    // Adversarial garbage in NULL slots (NaN, +/-Inf, INT64_MIN/MAX)
                    vi64[i] = (i & 1) ? std::numeric_limits<int64_t>::max() : std::numeric_limits<int64_t>::min();
                    if (i % 3 == 0) vf64[i] = std::numeric_limits<double>::quiet_NaN();
                    else if (i % 3 == 1) vf64[i] = std::numeric_limits<double>::infinity();
                    else vf64[i] = -std::numeric_limits<double>::infinity();
                }
            }
            const size_t n_bit_bytes = (n + 7) / 8;
            std::vector<uint8_t> valid_bits(n_bit_bytes, 0);
            afb::bytes_to_bits_scalar(valid.data(), n, valid_bits.data());

            // COUNT
            const size_t cnt_s = afb::count_null_scalar(valid.data(), n);
            const size_t cnt_ch = afb::count_null_clickhouse_simd(valid.data(), n);
            const size_t cnt_d = afb::count_null_doris_bitmap(valid_bits.data(), n);
            ASSERT_EQ(cnt_s, cnt_ch);
            ASSERT_EQ(cnt_s, cnt_d);

            // SUM i64
            auto si64_s = afb::sum_null_i64_scalar(vi64.data(), valid.data(), n);
            auto si64_ch = afb::sum_null_i64_clickhouse_simd(vi64.data(), valid.data(), n);
            auto si64_d = afb::sum_null_i64_doris_bitmap(vi64.data(), valid_bits.data(), n);
            ASSERT_EQ(si64_s.count, cnt_s);
            ASSERT_EQ(si64_s.count, si64_ch.count);
            ASSERT_EQ(si64_s.count, si64_d.count);
            ASSERT_EQ(si64_s.value, si64_ch.value);
            ASSERT_EQ(si64_s.value, si64_d.value);

            // SUM f64
            auto sf64_s = afb::sum_null_f64_scalar(vf64.data(), valid.data(), n);
            auto sf64_ch = afb::sum_null_f64_clickhouse_simd(vf64.data(), valid.data(), n);
            auto sf64_d = afb::sum_null_f64_doris_bitmap(vf64.data(), valid_bits.data(), n);
            ASSERT_EQ(sf64_s.count, cnt_s);
            ASSERT_EQ(sf64_s.count, sf64_ch.count);
            ASSERT_EQ(sf64_s.count, sf64_d.count);
            ASSERT_TRUE(!std::isnan(sf64_s.value) && !std::isnan(sf64_ch.value) && !std::isnan(sf64_d.value));
            double tol_f64 = 1e-6 * (1.0 + std::fabs(sf64_s.value));
            ASSERT_TRUE(std::fabs(sf64_s.value - sf64_ch.value) <= tol_f64);
            ASSERT_TRUE(std::fabs(sf64_s.value - sf64_d.value) <= tol_f64);

            // MIN / MAX / MINMAX i64
            auto mmi64_s = afb::minmax_null_i64_scalar(vi64.data(), valid.data(), n);
            auto mmi64_ch = afb::minmax_null_i64_clickhouse_simd(vi64.data(), valid.data(), n);
            auto mmi64_d = afb::minmax_null_i64_doris_bitmap(vi64.data(), valid_bits.data(), n);
            auto mini64_s = afb::min_null_i64_scalar(vi64.data(), valid.data(), n);
            auto mini64_ch = afb::min_null_i64_clickhouse_simd(vi64.data(), valid.data(), n);
            auto mini64_d = afb::min_null_i64_doris_bitmap(vi64.data(), valid_bits.data(), n);
            auto maxi64_s = afb::max_null_i64_scalar(vi64.data(), valid.data(), n);
            auto maxi64_ch = afb::max_null_i64_clickhouse_simd(vi64.data(), valid.data(), n);
            auto maxi64_d = afb::max_null_i64_doris_bitmap(vi64.data(), valid_bits.data(), n);
            ASSERT_EQ(mmi64_s.count, cnt_s);
            ASSERT_EQ(mmi64_ch.count, cnt_s);
            ASSERT_EQ(mmi64_d.count, cnt_s);
            ASSERT_EQ(mini64_s.count, cnt_s);
            ASSERT_EQ(mini64_ch.count, cnt_s);
            ASSERT_EQ(mini64_d.count, cnt_s);
            ASSERT_EQ(maxi64_s.count, cnt_s);
            ASSERT_EQ(maxi64_ch.count, cnt_s);
            ASSERT_EQ(maxi64_d.count, cnt_s);
            if (cnt_s > 0) {
                ASSERT_EQ(mmi64_s.min_val, mmi64_ch.min_val);
                ASSERT_EQ(mmi64_s.min_val, mmi64_d.min_val);
                ASSERT_EQ(mmi64_s.max_val, mmi64_ch.max_val);
                ASSERT_EQ(mmi64_s.max_val, mmi64_d.max_val);
                ASSERT_EQ(mini64_s.value, mmi64_s.min_val);
                ASSERT_EQ(mini64_ch.value, mmi64_s.min_val);
                ASSERT_EQ(mini64_d.value, mmi64_s.min_val);
                ASSERT_EQ(maxi64_s.value, mmi64_s.max_val);
                ASSERT_EQ(maxi64_ch.value, mmi64_s.max_val);
                ASSERT_EQ(maxi64_d.value, mmi64_s.max_val);
            }

            // MIN / MAX / MINMAX f64
            auto mmf64_s = afb::minmax_null_f64_scalar(vf64.data(), valid.data(), n);
            auto mmf64_ch = afb::minmax_null_f64_clickhouse_simd(vf64.data(), valid.data(), n);
            auto mmf64_d = afb::minmax_null_f64_doris_bitmap(vf64.data(), valid_bits.data(), n);
            auto minf64_s = afb::min_null_f64_scalar(vf64.data(), valid.data(), n);
            auto minf64_ch = afb::min_null_f64_clickhouse_simd(vf64.data(), valid.data(), n);
            auto minf64_d = afb::min_null_f64_doris_bitmap(vf64.data(), valid_bits.data(), n);
            auto maxf64_s = afb::max_null_f64_scalar(vf64.data(), valid.data(), n);
            auto maxf64_ch = afb::max_null_f64_clickhouse_simd(vf64.data(), valid.data(), n);
            auto maxf64_d = afb::max_null_f64_doris_bitmap(vf64.data(), valid_bits.data(), n);
            ASSERT_EQ(mmf64_s.count, cnt_s);
            ASSERT_EQ(mmf64_ch.count, cnt_s);
            ASSERT_EQ(mmf64_d.count, cnt_s);
            ASSERT_EQ(minf64_s.count, cnt_s);
            ASSERT_EQ(minf64_ch.count, cnt_s);
            ASSERT_EQ(minf64_d.count, cnt_s);
            ASSERT_EQ(maxf64_s.count, cnt_s);
            ASSERT_EQ(maxf64_ch.count, cnt_s);
            ASSERT_EQ(maxf64_d.count, cnt_s);
            if (cnt_s > 0) {
                ASSERT_EQ(mmf64_s.min_val, mmf64_ch.min_val);
                ASSERT_EQ(mmf64_s.min_val, mmf64_d.min_val);
                ASSERT_EQ(mmf64_s.max_val, mmf64_ch.max_val);
                ASSERT_EQ(mmf64_s.max_val, mmf64_d.max_val);
                ASSERT_EQ(minf64_s.value, mmf64_s.min_val);
                ASSERT_EQ(minf64_ch.value, mmf64_s.min_val);
                ASSERT_EQ(minf64_d.value, mmf64_s.min_val);
                ASSERT_EQ(maxf64_s.value, mmf64_s.max_val);
                ASSERT_EQ(maxf64_ch.value, mmf64_s.max_val);
                ASSERT_EQ(maxf64_d.value, mmf64_s.max_val);
            }

            // AVG i64 & f64
            auto ai64_s = afb::avg_null_i64_scalar(vi64.data(), valid.data(), n);
            auto ai64_ch = afb::avg_null_i64_clickhouse_simd(vi64.data(), valid.data(), n);
            auto ai64_d = afb::avg_null_i64_doris_bitmap(vi64.data(), valid_bits.data(), n);
            ASSERT_EQ(ai64_s.count, cnt_s);
            ASSERT_EQ(ai64_ch.count, cnt_s);
            ASSERT_EQ(ai64_d.count, cnt_s);
            ASSERT_TRUE(std::fabs(ai64_s.value - ai64_ch.value) <= 1e-9 * (1.0 + std::fabs(ai64_s.value)));
            ASSERT_TRUE(std::fabs(ai64_s.value - ai64_d.value) <= 1e-9 * (1.0 + std::fabs(ai64_s.value)));

            auto af64_s = afb::avg_null_f64_scalar(vf64.data(), valid.data(), n);
            auto af64_ch = afb::avg_null_f64_clickhouse_simd(vf64.data(), valid.data(), n);
            auto af64_d = afb::avg_null_f64_doris_bitmap(vf64.data(), valid_bits.data(), n);
            ASSERT_EQ(af64_s.count, cnt_s);
            ASSERT_EQ(af64_ch.count, cnt_s);
            ASSERT_EQ(af64_d.count, cnt_s);
            ASSERT_TRUE(std::fabs(af64_s.value - af64_ch.value) <= 1e-9 * (1.0 + std::fabs(af64_s.value)));
            ASSERT_TRUE(std::fabs(af64_s.value - af64_d.value) <= 1e-9 * (1.0 + std::fabs(af64_s.value)));

#ifdef SIMD_BENCH_HAS_ARROW
            if (n == 0 || n == 65 || n == 1025) {
                ensure_arrow_compute_init();
                arrow::Int64Builder b_i64;
                arrow::DoubleBuilder b_f64;
                ASSERT_TRUE(b_i64.Reserve(static_cast<int64_t>(n)).ok());
                ASSERT_TRUE(b_f64.Reserve(static_cast<int64_t>(n)).ok());
                for (size_t i = 0; i < n; ++i) {
                    if (valid[i]) {
                        b_i64.UnsafeAppend(vi64[i]);
                        b_f64.UnsafeAppend(vf64[i]);
                    } else {
                        b_i64.UnsafeAppendNull();
                        b_f64.UnsafeAppendNull();
                    }
                }
                auto arr_i64 = b_i64.Finish().ValueOrDie();
                auto arr_f64 = b_f64.Finish().ValueOrDie();

                auto a_cnt = arrow::compute::Count(arr_i64, arrow::compute::CountOptions::Defaults()).ValueOrDie();
                ASSERT_EQ(static_cast<size_t>(a_cnt.scalar_as<arrow::Int64Scalar>().value), cnt_s);

                auto a_sum_i = arrow::compute::Sum(arr_i64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();
                auto a_mean_i = arrow::compute::Mean(arr_i64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();
                auto a_mm_i = arrow::compute::MinMax(arr_i64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();
                auto a_sum_f = arrow::compute::Sum(arr_f64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();
                auto a_mean_f = arrow::compute::Mean(arr_f64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();
                auto a_mm_f = arrow::compute::MinMax(arr_f64, arrow::compute::ScalarAggregateOptions::Defaults()).ValueOrDie();

                if (cnt_s == 0) {
                    ASSERT_TRUE(!a_sum_i.scalar()->is_valid);
                    ASSERT_TRUE(!a_mean_i.scalar()->is_valid);
                    ASSERT_TRUE(!a_sum_f.scalar()->is_valid);
                    ASSERT_TRUE(!a_mean_f.scalar()->is_valid);
                } else {
                    ASSERT_EQ(a_sum_i.scalar_as<arrow::Int64Scalar>().value, si64_s.value);
                    ASSERT_TRUE(std::fabs(a_mean_i.scalar_as<arrow::DoubleScalar>().value - ai64_s.value) <=
                                1e-9 * (1.0 + std::fabs(ai64_s.value)));
                    const auto& mms_i = a_mm_i.scalar_as<arrow::StructScalar>();
                    ASSERT_EQ(static_cast<const arrow::Int64Scalar&>(*mms_i.value[0]).value, mmi64_s.min_val);
                    ASSERT_EQ(static_cast<const arrow::Int64Scalar&>(*mms_i.value[1]).value, mmi64_s.max_val);

                    ASSERT_TRUE(std::fabs(a_sum_f.scalar_as<arrow::DoubleScalar>().value - sf64_s.value) <= tol_f64);
                    ASSERT_TRUE(std::fabs(a_mean_f.scalar_as<arrow::DoubleScalar>().value - af64_s.value) <=
                                1e-9 * (1.0 + std::fabs(af64_s.value)));
                    const auto& mms_f = a_mm_f.scalar_as<arrow::StructScalar>();
                    ASSERT_EQ(static_cast<const arrow::DoubleScalar&>(*mms_f.value[0]).value, mmf64_s.min_val);
                    ASSERT_EQ(static_cast<const arrow::DoubleScalar&>(*mms_f.value[1]).value, mmf64_s.max_val);
                }
            }
#endif
        }
    }

    // 2. Category 2: Filter, Fused Filter, Take/Gather, SelectionVector
    for (size_t n : {size_t(0), size_t(1), size_t(7), size_t(16), size_t(31), size_t(64), size_t(65), size_t(129), size_t(1025)}) {
        for (int sel : {0, 1, 10, 50, 90, 100}) {
            std::vector<int32_t> data(n);
            std::vector<uint8_t> mask(n);
            for (size_t i = 0; i < n; ++i) {
                data[i] = static_cast<int32_t>(rng() % 1000) - 500;
                if (sel == 0) mask[i] = 0;
                else if (sel == 100) mask[i] = 1;
                else if (sel == 50 && (i / 64) % 3 == 0) mask[i] = 1;
                else if (sel == 50 && (i / 64) % 3 == 1) mask[i] = 0;
                else mask[i] = ((rng() % 100) < static_cast<uint64_t>(sel)) ? 1 : 0;
            }
            std::vector<int32_t> out_s(n), out_ch(n), out_d(n);
            size_t cs = afb::filter_i32_scalar(data.data(), mask.data(), n, out_s.data());
            size_t cch = afb::filter_i32_clickhouse(data.data(), mask.data(), n, out_ch.data());
            size_t cd = afb::filter_i32_doris_lut(data.data(), mask.data(), n, out_d.data());
            ASSERT_EQ(cs, cch);
            ASSERT_EQ(cs, cd);
            ASSERT_TRUE(std::equal(out_s.begin(), out_s.begin() + static_cast<ptrdiff_t>(cs), out_ch.begin()));
            ASSERT_TRUE(std::equal(out_s.begin(), out_s.begin() + static_cast<ptrdiff_t>(cs), out_d.begin()));

            int32_t thresh = (sel == 0) ? 1000 : ((sel == 100) ? -1000 : (500 - sel * 10));
            std::vector<int32_t> fout_s(n), fout_ch(n), fout_d(n);
            size_t fs = afb::filter_gt_i32_scalar(data.data(), n, thresh, fout_s.data());
            size_t fch = afb::filter_gt_i32_clickhouse(data.data(), n, thresh, fout_ch.data());
            size_t fd = afb::filter_gt_i32_doris_lut(data.data(), n, thresh, fout_d.data());
            ASSERT_EQ(fs, fch);
            ASSERT_EQ(fs, fd);
            ASSERT_TRUE(std::equal(fout_s.begin(), fout_s.begin() + static_cast<ptrdiff_t>(fs), fout_ch.begin()));
            ASSERT_TRUE(std::equal(fout_s.begin(), fout_s.begin() + static_cast<ptrdiff_t>(fs), fout_d.begin()));

            std::vector<uint32_t> sv_s(n), sv_d(n), sv_t(n);
            size_t svs = afb::selection_vector_scalar(mask.data(), n, sv_s.data());
            size_t svd = afb::selection_vector_doris_lut(mask.data(), n, sv_d.data());
            size_t svt = afb::selection_vector_tzcnt(mask.data(), n, sv_t.data());
            ASSERT_EQ(svs, cs);
            ASSERT_EQ(svs, svd);
            ASSERT_EQ(svs, svt);
            ASSERT_TRUE(std::equal(sv_s.begin(), sv_s.begin() + static_cast<ptrdiff_t>(svs), sv_d.begin()));
            ASSERT_TRUE(std::equal(sv_s.begin(), sv_s.begin() + static_cast<ptrdiff_t>(svs), sv_t.begin()));

#ifdef SIMD_BENCH_HAS_ARROW
            if (n == 129 || n == 1025) {
                ensure_arrow_compute_init();
                arrow::Int32Builder db;
                arrow::BooleanBuilder mb;
                for (size_t i = 0; i < n; ++i) {
                    ASSERT_TRUE(db.Append(data[i]).ok());
                    ASSERT_TRUE(mb.Append(mask[i] != 0).ok());
                }
                auto d_arr = db.Finish().ValueOrDie();
                auto m_arr = mb.Finish().ValueOrDie();
                auto f_res = arrow::compute::Filter(d_arr, m_arr, arrow::compute::FilterOptions::Defaults()).ValueOrDie();
                auto f_arr = std::static_pointer_cast<arrow::Int32Array>(f_res.make_array());
                ASSERT_EQ(static_cast<size_t>(f_arr->length()), cs);
                for (size_t i = 0; i < cs; ++i) {
                    ASSERT_EQ(f_arr->Value(static_cast<int64_t>(i)), out_s[i]);
                }
            }
#endif
        }
    }

    // Take / Gather i32 & i64
    {
        const size_t table_n = 2048;
        std::vector<int32_t> t32(table_n);
        std::vector<int64_t> t64(table_n);
        for (size_t i = 0; i < table_n; ++i) {
            t32[i] = static_cast<int32_t>(i * 17 - 999);
            t64[i] = static_cast<int64_t>(i) * 1000003LL - 50000000LL;
        }
        for (size_t n_idx : {size_t(0), size_t(1), size_t(7), size_t(8), size_t(15), size_t(33), size_t(1029)}) {
            std::vector<int32_t> idx(n_idx);
            for (size_t i = 0; i < n_idx; ++i) idx[i] = static_cast<int32_t>(rng() % table_n);
            std::vector<int32_t> o32_s(n_idx), o32_p(n_idx), o32_g(n_idx);
            std::vector<int64_t> o64_s(n_idx), o64_p(n_idx), o64_g(n_idx);
            afb::take_i32_scalar(t32.data(), idx.data(), n_idx, o32_s.data());
            afb::take_i32_prefetch(t32.data(), idx.data(), n_idx, o32_p.data());
            afb::take_i32_gather_simd(t32.data(), idx.data(), n_idx, o32_g.data());
            ASSERT_TRUE(o32_s == o32_p);
            ASSERT_TRUE(o32_s == o32_g);

            afb::take_i64_scalar(t64.data(), idx.data(), n_idx, o64_s.data());
            afb::take_i64_prefetch(t64.data(), idx.data(), n_idx, o64_p.data());
            afb::take_i64_gather_simd(t64.data(), idx.data(), n_idx, o64_g.data());
            ASSERT_TRUE(o64_s == o64_p);
            ASSERT_TRUE(o64_s == o64_g);

#ifdef SIMD_BENCH_HAS_ARROW
            if (n_idx == 1029) {
                ensure_arrow_compute_init();
                arrow::Int32Builder tb32, ib;
                arrow::Int64Builder tb64;
                for (size_t i = 0; i < table_n; ++i) {
                    ASSERT_TRUE(tb32.Append(t32[i]).ok());
                    ASSERT_TRUE(tb64.Append(t64[i]).ok());
                }
                for (size_t i = 0; i < n_idx; ++i) ASSERT_TRUE(ib.Append(idx[i]).ok());
                auto a_t32 = tb32.Finish().ValueOrDie();
                auto a_t64 = tb64.Finish().ValueOrDie();
                auto a_idx = ib.Finish().ValueOrDie();
                auto r32 = std::static_pointer_cast<arrow::Int32Array>(
                    arrow::compute::Take(a_t32, a_idx, arrow::compute::TakeOptions::Defaults()).ValueOrDie().make_array());
                auto r64 = std::static_pointer_cast<arrow::Int64Array>(
                    arrow::compute::Take(a_t64, a_idx, arrow::compute::TakeOptions::Defaults()).ValueOrDie().make_array());
                ASSERT_EQ(static_cast<size_t>(r32->length()), n_idx);
                ASSERT_EQ(static_cast<size_t>(r64->length()), n_idx);
                for (size_t i = 0; i < n_idx; ++i) {
                    ASSERT_EQ(r32->Value(static_cast<int64_t>(i)), o32_s[i]);
                    ASSERT_EQ(r64->Value(static_cast<int64_t>(i)), o64_s[i]);
                }
            }
#endif
        }
    }

    // 3. Category 3: Bitmap operations (AND/OR, popcount, bit<->byte, bit->index)
    for (size_t n_bytes : {size_t(0), size_t(1), size_t(7), size_t(15), size_t(16), size_t(31), size_t(32), size_t(63), size_t(129), size_t(1027)}) {
        std::vector<uint8_t> a(n_bytes), b(n_bytes);
        for (size_t i = 0; i < n_bytes; ++i) {
            a[i] = static_cast<uint8_t>(rng() & 0xFF);
            b[i] = static_cast<uint8_t>(rng() & 0xFF);
        }
        std::vector<uint8_t> and_s(n_bytes), and_v(n_bytes), or_s(n_bytes), or_v(n_bytes);
        afb::bitmap_and_scalar(a.data(), b.data(), and_s.data(), n_bytes);
        afb::bitmap_and_simd(a.data(), b.data(), and_v.data(), n_bytes);
        afb::bitmap_or_scalar(a.data(), b.data(), or_s.data(), n_bytes);
        afb::bitmap_or_simd(a.data(), b.data(), or_v.data(), n_bytes);
        ASSERT_TRUE(and_s == and_v);
        ASSERT_TRUE(or_s == or_v);

        size_t pc_lut = afb::popcount_scalar_lut(a.data(), n_bytes);
        size_t pc_hw = afb::popcount_hw_u64(a.data(), n_bytes);
        size_t pc_simd = afb::popcount_simd(a.data(), n_bytes);
        ASSERT_EQ(pc_lut, pc_hw);
        ASSERT_EQ(pc_lut, pc_simd);

#ifdef SIMD_BENCH_HAS_ARROW
        if (n_bytes > 0) {
            std::vector<uint8_t> and_a(n_bytes), or_a(n_bytes);
            const int64_t n_bits = static_cast<int64_t>(n_bytes) * 8;
            arrow::internal::BitmapAnd(a.data(), 0, b.data(), 0, n_bits, 0, and_a.data());
            arrow::internal::BitmapOr(a.data(), 0, b.data(), 0, n_bits, 0, or_a.data());
            ASSERT_TRUE(and_a == and_s);
            ASSERT_TRUE(or_a == or_s);
            ASSERT_EQ(static_cast<size_t>(arrow::internal::CountSetBits(a.data(), 0, n_bits)), pc_lut);
        }
#endif
    }

    for (size_t n_bits : {size_t(0), size_t(1), size_t(7), size_t(8), size_t(9), size_t(31), size_t(32), size_t(63), size_t(64), size_t(65), size_t(257), size_t(1029)}) {
        std::vector<uint8_t> in_bytes(n_bits);
        std::vector<uint8_t> expected_01(n_bits);
        for (size_t i = 0; i < n_bits; ++i) {
            bool set = (rng() % 5 == 0);
            in_bytes[i] = set ? static_cast<uint8_t>(1 + (i % 5)) : 0;
            expected_01[i] = set ? 1 : 0;
        }
        const size_t n_bbytes = (n_bits + 7) / 8;
        std::vector<uint8_t> bits_s(n_bbytes, 0xFF), bits_v(n_bbytes, 0xFF);
        afb::bytes_to_bits_scalar(in_bytes.data(), n_bits, bits_s.data());
        afb::bytes_to_bits_simd(in_bytes.data(), n_bits, bits_v.data());
        ASSERT_TRUE(bits_s == bits_v);

        std::vector<uint8_t> exp_s(n_bits, 9), exp_v(n_bits, 9);
        afb::bits_to_bytes_scalar(bits_s.data(), n_bits, exp_s.data());
        afb::bits_to_bytes_simd(bits_s.data(), n_bits, exp_v.data());
        ASSERT_TRUE(exp_s == expected_01);
        ASSERT_TRUE(exp_v == expected_01);

        std::vector<uint32_t> idx_s(n_bits), idx_t(n_bits), idx_v(n_bits), idx_b(n_bits);
        size_t c_s = afb::bits_to_indexes_scalar(bits_s.data(), n_bits, idx_s.data());
        size_t c_t = afb::bits_to_indexes_tzcnt(bits_s.data(), n_bits, idx_t.data());
        size_t c_v = afb::bits_to_indexes_simd(bits_s.data(), n_bits, idx_v.data());
        size_t c_b = afb::bits_to_indexes_bmi2(bits_s.data(), n_bits, idx_b.data());
        ASSERT_EQ(c_s, c_t);
        ASSERT_EQ(c_s, c_v);
        ASSERT_EQ(c_s, c_b);
        ASSERT_TRUE(std::equal(idx_s.begin(), idx_s.begin() + static_cast<ptrdiff_t>(c_s), idx_t.begin()));
        ASSERT_TRUE(std::equal(idx_s.begin(), idx_s.begin() + static_cast<ptrdiff_t>(c_s), idx_v.begin()));
        ASSERT_TRUE(std::equal(idx_s.begin(), idx_s.begin() + static_cast<ptrdiff_t>(c_s), idx_b.begin()));
    }

    std::cout << "[PASS] agg_filter_bitmap_ops (Nullable Agg, Filter/Take/SelVec, Bitmaps + Arrow)" << std::endl;
}

void test_codec_string() {
    namespace cs = simd_bench::codec_string;
    std::mt19937_64 rng(20262);

    // 4.1 Bit-packing 4-bit & 12-bit
    for (size_t n : {size_t(0), size_t(1), size_t(2), size_t(3), size_t(7), size_t(8), size_t(15), size_t(16), size_t(31), size_t(32), size_t(33), size_t(65), size_t(1029)}) {
        std::vector<uint32_t> v4(n), v12(n);
        for (size_t i = 0; i < n; ++i) {
            v4[i] = static_cast<uint32_t>(rng() & 0xFu);
            v12[i] = static_cast<uint32_t>(rng() & 0xFFFu);
        }
        std::vector<uint8_t> p4_s((n * 4 + 7) / 8, 0), p4_v((n * 4 + 7) / 8, 0);
        cs::bit_pack_4bit_scalar(v4.data(), n, p4_s.data());
        cs::bit_pack_4bit_simd(v4.data(), n, p4_v.data());
        ASSERT_TRUE(p4_s == p4_v);
        std::vector<uint32_t> u4_s(n), u4_v(n);
        cs::bit_unpack_4bit_scalar(p4_s.data(), n, u4_s.data());
        cs::bit_unpack_4bit_simd(p4_v.data(), n, u4_v.data());
        ASSERT_TRUE(u4_s == v4);
        ASSERT_TRUE(u4_v == v4);

        std::vector<uint8_t> p12_s((n * 12 + 7) / 8, 0), p12_v((n * 12 + 7) / 8, 0);
        cs::bit_pack_12bit_scalar(v12.data(), n, p12_s.data());
        cs::bit_pack_12bit_simd(v12.data(), n, p12_v.data());
        ASSERT_TRUE(p12_s == p12_v);
        std::vector<uint32_t> u12_s(n), u12_v(n);
        cs::bit_unpack_12bit_scalar(p12_s.data(), n, u12_s.data());
        cs::bit_unpack_12bit_simd(p12_v.data(), n, u12_v.data());
        ASSERT_TRUE(u12_s == v12);
        ASSERT_TRUE(u12_v == v12);
    }

    // 4.2 ByteStreamSplit f32 & f64 (+ Parquet agreement)
    for (size_t n : {size_t(0), size_t(1), size_t(3), size_t(4), size_t(7), size_t(8), size_t(15), size_t(16), size_t(33), size_t(1027)}) {
        std::vector<float> f32(n), f32_s(n), f32_v(n);
        std::vector<double> f64(n), f64_s(n), f64_v(n);
        for (size_t i = 0; i < n; ++i) {
            f32[i] = static_cast<float>(static_cast<int>(rng() % 20001) - 10000) * 0.375f;
            f64[i] = static_cast<double>(static_cast<int64_t>(rng() % 200001) - 100000) * 0.125;
        }
        if (n > 0) {
            f32[0] = -0.0f;
            f64[0] = -0.0;
        }
        std::vector<uint8_t> enc32_s(n * 4), enc32_v(n * 4);
        cs::byte_stream_split_encode_f32_scalar(f32.data(), n, enc32_s.data());
        cs::byte_stream_split_encode_f32_simd(f32.data(), n, enc32_v.data());
        ASSERT_TRUE(enc32_s == enc32_v);
        cs::byte_stream_split_decode_f32_scalar(enc32_s.data(), n, f32_s.data());
        cs::byte_stream_split_decode_f32_simd(enc32_v.data(), n, f32_v.data());
        ASSERT_TRUE(n == 0 || std::memcmp(f32.data(), f32_s.data(), n * 4) == 0);
        ASSERT_TRUE(n == 0 || std::memcmp(f32.data(), f32_v.data(), n * 4) == 0);

        std::vector<uint8_t> enc64_s(n * 8), enc64_v(n * 8);
        cs::byte_stream_split_encode_f64_scalar(f64.data(), n, enc64_s.data());
        cs::byte_stream_split_encode_f64_simd(f64.data(), n, enc64_v.data());
        ASSERT_TRUE(enc64_s == enc64_v);
        cs::byte_stream_split_decode_f64_scalar(enc64_s.data(), n, f64_s.data());
        cs::byte_stream_split_decode_f64_simd(enc64_v.data(), n, f64_v.data());
        ASSERT_TRUE(n == 0 || std::memcmp(f64.data(), f64_s.data(), n * 8) == 0);
        ASSERT_TRUE(n == 0 || std::memcmp(f64.data(), f64_v.data(), n * 8) == 0);

#ifdef SIMD_BENCH_HAS_PARQUET
        if (n > 0) {
            auto pe32 = parquet::MakeTypedEncoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT);
            pe32->Put(f32.data(), static_cast<int>(n));
            auto pb32 = pe32->FlushValues();
            ASSERT_EQ(static_cast<size_t>(pb32->size()), enc32_v.size());
            ASSERT_TRUE(std::memcmp(pb32->data(), enc32_v.data(), enc32_v.size()) == 0);
            auto pd32 = parquet::MakeTypedDecoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT);
            pd32->SetData(static_cast<int>(n), enc32_v.data(), static_cast<int>(enc32_v.size()));
            std::vector<float> p_out32(n);
            ASSERT_EQ(pd32->Decode(p_out32.data(), static_cast<int>(n)), static_cast<int>(n));
            ASSERT_TRUE(std::memcmp(p_out32.data(), f32.data(), n * 4) == 0);

            auto pe64 = parquet::MakeTypedEncoder<parquet::DoubleType>(parquet::Encoding::BYTE_STREAM_SPLIT);
            pe64->Put(f64.data(), static_cast<int>(n));
            auto pb64 = pe64->FlushValues();
            ASSERT_EQ(static_cast<size_t>(pb64->size()), enc64_v.size());
            ASSERT_TRUE(std::memcmp(pb64->data(), enc64_v.data(), enc64_v.size()) == 0);
            auto pd64 = parquet::MakeTypedDecoder<parquet::DoubleType>(parquet::Encoding::BYTE_STREAM_SPLIT);
            pd64->SetData(static_cast<int>(n), enc64_v.data(), static_cast<int>(enc64_v.size()));
            std::vector<double> p_out64(n);
            ASSERT_EQ(pd64->Decode(p_out64.data(), static_cast<int>(n)), static_cast<int>(n));
            ASSERT_TRUE(std::memcmp(p_out64.data(), f64.data(), n * 8) == 0);
        }
#endif
    }

    // 4.3 Delta i32 & i64 (including wrapping extremes)
    for (size_t n : {size_t(0), size_t(1), size_t(3), size_t(4), size_t(7), size_t(8), size_t(15), size_t(16), size_t(33), size_t(1029)}) {
        std::vector<int32_t> in32(n), e32_s(n), e32_v(n), d32_s(n), d32_v(n);
        std::vector<int64_t> in64(n), e64_s(n), e64_v(n), d64_s(n), d64_v(n);
        for (size_t i = 0; i < n; ++i) {
            in32[i] = static_cast<int32_t>(rng());
            in64[i] = static_cast<int64_t>(rng());
        }
        if (n >= 2) {
            in32[0] = std::numeric_limits<int32_t>::min();
            in32[1] = std::numeric_limits<int32_t>::max();
            in64[0] = std::numeric_limits<int64_t>::min();
            in64[1] = std::numeric_limits<int64_t>::max();
        }
        cs::delta_encode_i32_scalar(in32.data(), e32_s.data(), n, 12345);
        cs::delta_encode_i32_simd(in32.data(), e32_v.data(), n, 12345);
        ASSERT_TRUE(e32_s == e32_v);
        cs::delta_decode_i32_scalar(e32_s.data(), d32_s.data(), n, 12345);
        cs::delta_decode_i32_simd(e32_v.data(), d32_v.data(), n, 12345);
        ASSERT_TRUE(d32_s == in32);
        ASSERT_TRUE(d32_v == in32);

        cs::delta_encode_i64_scalar(in64.data(), e64_s.data(), n, -987654321LL);
        cs::delta_encode_i64_simd(in64.data(), e64_v.data(), n, -987654321LL);
        ASSERT_TRUE(e64_s == e64_v);
        cs::delta_decode_i64_scalar(e64_s.data(), d64_s.data(), n, -987654321LL);
        cs::delta_decode_i64_simd(e64_v.data(), d64_v.data(), n, -987654321LL);
        ASSERT_TRUE(d64_s == in64);
        ASSERT_TRUE(d64_v == in64);
    }

    // 4.4 Dictionary Decode & Encode
    for (size_t n : {size_t(0), size_t(1), size_t(17), size_t(1029)}) {
        std::vector<int64_t> in64(n);
        for (size_t i = 0; i < n; ++i) {
            if (i % 23 == 0) in64[i] = 0;
            else if (i % 29 == 0) in64[i] = std::numeric_limits<int64_t>::min();
            else in64[i] = static_cast<int64_t>((rng() % 73) * 1000003LL - 50000LL);
        }
        std::vector<int32_t> c_std(n), c_sw(n);
        std::vector<int64_t> d_std, d_sw;
        size_t card_std = cs::dict_encode_i64_scalar_stdmap(in64.data(), n, c_std.data(), d_std);
        size_t card_sw = cs::dict_encode_i64_swiss_simd(in64.data(), n, c_sw.data(), d_sw);
        ASSERT_EQ(card_std, card_sw);
        ASSERT_TRUE(d_std == d_sw);
        ASSERT_TRUE(c_std == c_sw);

        std::vector<int64_t> dec64_s(n), dec64_v(n);
        cs::dict_decode_i64_scalar(d_sw.data(), c_sw.data(), n, dec64_s.data());
        cs::dict_decode_i64_simd(d_sw.data(), c_sw.data(), n, dec64_v.data());
        ASSERT_TRUE(dec64_s == in64);
        ASSERT_TRUE(dec64_v == in64);

        std::vector<float> dict_f(std::max<size_t>(card_sw, 1));
        for (size_t i = 0; i < dict_f.size(); ++i) dict_f[i] = static_cast<float>(i) * 0.5f - 3.0f;
        std::vector<float> decf_s(n), decf_v(n);
        cs::dict_decode_f32_scalar(dict_f.data(), c_sw.data(), n, decf_s.data());
        cs::dict_decode_f32_simd(dict_f.data(), c_sw.data(), n, decf_v.data());
        ASSERT_TRUE(decf_s == decf_v);

#ifdef SIMD_BENCH_HAS_ARROW
        if (n == 1029) {
            ensure_arrow_compute_init();
            arrow::Int64Builder b;
            for (int64_t x : in64) ASSERT_TRUE(b.Append(x).ok());
            auto arr = b.Finish().ValueOrDie();
            auto res = arrow::compute::DictionaryEncode(arr, arrow::compute::DictionaryEncodeOptions::Defaults()).ValueOrDie();
            auto darr = std::static_pointer_cast<arrow::DictionaryArray>(res.make_array());
            ASSERT_EQ(static_cast<size_t>(darr->dictionary()->length()), card_std);
        }
#endif
    }

    // 4.5 RLE
    for (size_t n : {size_t(0), size_t(1), size_t(2), size_t(15), size_t(16), size_t(33), size_t(1029)}) {
        std::vector<int32_t> vals(n);
        size_t pos = 0;
        int32_t cur = -10;
        while (pos < n) {
            size_t run_len = (pos % 3 == 0) ? 1 : (1 + (rng() % 40));
            for (size_t k = 0; k < run_len && pos < n; ++k) vals[pos++] = cur;
            cur += static_cast<int32_t>(1 + (rng() % 5));
        }
        std::vector<cs::RleRun> r_s(n), r_v(n);
        size_t nr_s = cs::rle_encode_i32_scalar(vals.data(), n, r_s.data());
        size_t nr_v = cs::rle_encode_i32_simd(vals.data(), n, r_v.data());
        ASSERT_EQ(nr_s, nr_v);
        for (size_t i = 0; i < nr_s; ++i) {
            ASSERT_EQ(r_s[i].value, r_v[i].value);
            ASSERT_EQ(r_s[i].length, r_v[i].length);
        }
        std::vector<int32_t> dec_s(n), dec_v(n);
        ASSERT_EQ(cs::rle_decode_i32_scalar(r_s.data(), nr_s, dec_s.data()), n);
        ASSERT_EQ(cs::rle_decode_i32_simd(r_v.data(), nr_v, dec_v.data()), n);
        ASSERT_TRUE(dec_s == vals);
        ASSERT_TRUE(dec_v == vals);
    }

    // 4.6 Compression round-trip (LZ4, Snappy, Arrow Codecs)
    {
        std::string payload;
        payload.reserve(65536);
        for (int i = 0; i < 1024; ++i) {
            payload += "event_id=" + std::to_string(i) + ",region=ap-southeast-1,status=OK,metric=42.5\n";
        }
#ifdef SIMD_BENCH_HAS_LZ4
        {
            int cap = LZ4_compressBound(static_cast<int>(payload.size()));
            std::vector<char> comp(static_cast<size_t>(cap));
            int csz = LZ4_compress_default(payload.data(), comp.data(), static_cast<int>(payload.size()), cap);
            ASSERT_TRUE(csz > 0);
            std::string decomp(payload.size(), '\0');
            int dsz = LZ4_decompress_safe(comp.data(), decomp.data(), csz, static_cast<int>(decomp.size()));
            ASSERT_EQ(dsz, static_cast<int>(payload.size()));
            ASSERT_EQ(decomp, payload);
        }
#endif
#ifdef SIMD_BENCH_HAS_SNAPPY
        {
            std::string comp, decomp;
            size_t csz = snappy::Compress(payload.data(), payload.size(), &comp);
            ASSERT_TRUE(csz > 0 && csz == comp.size());
            ASSERT_TRUE(snappy::Uncompress(comp.data(), comp.size(), &decomp));
            ASSERT_EQ(decomp, payload);
        }
#endif
#ifdef SIMD_BENCH_HAS_ARROW
        for (auto ctype : {arrow::Compression::LZ4, arrow::Compression::LZ4_FRAME, arrow::Compression::SNAPPY}) {
            auto codec = arrow::util::Codec::Create(ctype).ValueOrDie();
            int64_t cap = codec->MaxCompressedLen(static_cast<int64_t>(payload.size()),
                                                  reinterpret_cast<const uint8_t*>(payload.data()));
            std::vector<uint8_t> comp(static_cast<size_t>(cap));
            int64_t csz = codec->Compress(static_cast<int64_t>(payload.size()),
                                          reinterpret_cast<const uint8_t*>(payload.data()),
                                          cap, comp.data()).ValueOrDie();
            ASSERT_TRUE(csz > 0);
            std::string decomp(payload.size(), '\0');
            int64_t dsz = codec->Decompress(csz, comp.data(),
                                            static_cast<int64_t>(decomp.size()),
                                            reinterpret_cast<uint8_t*>(decomp.data())).ValueOrDie();
            ASSERT_EQ(dsz, static_cast<int64_t>(payload.size()));
            ASSERT_EQ(decomp, payload);
        }
#endif
    }

    // 5.1 String Equality & Compare (Fixed-16 & Varlen)
    for (size_t n : {size_t(0), size_t(1), size_t(7), size_t(16), size_t(33), size_t(257)}) {
        std::vector<char> a(n * 16), b(n * 16);
        for (size_t i = 0; i < n; ++i) {
            for (size_t k = 0; k < 16; ++k) a[i * 16 + k] = static_cast<char>(rng() & 0xFF);
            std::memcpy(b.data() + i * 16, a.data() + i * 16, 16);
            if (i % 3 == 1) {
                b[i * 16 + (i % 16)] ^= static_cast<char>(0x80);  // test unsigned byte ordering (0x80 vs 0x00)
            } else if (i % 3 == 2) {
                b[i * 16 + 15] = static_cast<char>(static_cast<uint8_t>(a[i * 16 + 15]) + 1);
            }
        }
        std::vector<uint8_t> eq_s(n), eq_m(n), eq_v(n);
        cs::fixed16_eq_scalar(a.data(), b.data(), n, eq_s.data());
        cs::fixed16_eq_memcmp(a.data(), b.data(), n, eq_m.data());
        cs::fixed16_eq_simd(a.data(), b.data(), n, eq_v.data());
        ASSERT_TRUE(eq_s == eq_m);
        ASSERT_TRUE(eq_s == eq_v);

        std::vector<int8_t> cmp_s(n), cmp_m(n), cmp_v(n);
        cs::fixed16_cmp_scalar(a.data(), b.data(), n, cmp_s.data());
        cs::fixed16_cmp_memcmp(a.data(), b.data(), n, cmp_m.data());
        cs::fixed16_cmp_simd(a.data(), b.data(), n, cmp_v.data());
        ASSERT_TRUE(cmp_s == cmp_m);
        ASSERT_TRUE(cmp_s == cmp_v);
    }

    {
        const size_t n = 259;
        std::vector<uint32_t> off_a(n + 1, 0), off_b(n + 1, 0);
        std::string da, db;
        for (size_t i = 0; i < n; ++i) {
            size_t len = (i == 0) ? 0 : ((i % 11 == 0) ? 73 : (1 + (rng() % 40)));
            std::string sa(len, 'a');
            for (size_t j = 0; j < len; ++j) sa[j] = static_cast<char>('a' + (rng() % 26));
            std::string sb = sa;
            if (i % 4 == 1 && !sb.empty()) sb[sb.size() - 1] ^= 1;
            else if (i % 4 == 2) sb.push_back('z');
            da += sa;
            db += sb;
            off_a[i + 1] = static_cast<uint32_t>(da.size());
            off_b[i + 1] = static_cast<uint32_t>(db.size());
        }
        std::vector<uint8_t> eq_s(n), eq_m(n), eq_v(n);
        cs::varlen_str_eq_scalar(off_a.data(), da.data(), off_b.data(), db.data(), n, eq_s.data());
        cs::varlen_str_eq_memcmp(off_a.data(), da.data(), off_b.data(), db.data(), n, eq_m.data());
        cs::varlen_str_eq_simd(off_a.data(), da.data(), off_b.data(), db.data(), n, eq_v.data());
        ASSERT_TRUE(eq_s == eq_m);
        ASSERT_TRUE(eq_s == eq_v);

#ifdef SIMD_BENCH_HAS_ARROW
        ensure_arrow_compute_init();
        arrow::StringBuilder ba, bb;
        for (size_t i = 0; i < n; ++i) {
            ASSERT_TRUE(ba.Append(da.data() + off_a[i], static_cast<int32_t>(off_a[i + 1] - off_a[i])).ok());
            ASSERT_TRUE(bb.Append(db.data() + off_b[i], static_cast<int32_t>(off_b[i + 1] - off_b[i])).ok());
        }
        auto res = arrow::compute::CallFunction("equal", {ba.Finish().ValueOrDie(), bb.Finish().ValueOrDie()}).ValueOrDie();
        auto barr = std::static_pointer_cast<arrow::BooleanArray>(res.make_array());
        for (size_t i = 0; i < n; ++i) {
            ASSERT_EQ(barr->Value(static_cast<int64_t>(i)) ? 1 : 0, static_cast<int>(eq_v[i]));
        }
#endif
    }

    // 5.2 Substring Search (including adversarial repeated-bigram needles)
    {
        std::string hay;
        for (int i = 0; i < 400; ++i) hay += "abacabadabacaba_xyz_0123456789_";
        hay += "NEEDLE_TARGET_16B_END";
        const std::vector<std::string> needles = {
            "", "a", "ab", "xyz", "abac", "abababab", "aaaaaaaa",
            "01234567", "NEEDLE_TARGET_16", "NEEDLE_TARGET_16B_END", "NOT_IN_HAYSTACK_AT_ALL"
        };
        for (const auto& nd : needles) {
            size_t r_naive = cs::substr_find_scalar_naive(hay.data(), hay.size(), nd.data(), nd.size());
            size_t r_mem = cs::substr_find_memmem(hay.data(), hay.size(), nd.data(), nd.size());
            size_t r_1c = cs::substr_find_simd_1char(hay.data(), hay.size(), nd.data(), nd.size());
            size_t r_2c = cs::substr_find_simd_2char(hay.data(), hay.size(), nd.data(), nd.size());
            size_t r_vol = cs::substr_find_volnitsky(hay.data(), hay.size(), nd.data(), nd.size());
            cs::VolnitskySearcher searcher(nd.data(), nd.size());
            size_t r_vol_cls = searcher.search(hay.data(), hay.size());
            ASSERT_EQ(r_naive, r_mem);
            ASSERT_EQ(r_naive, r_1c);
            ASSERT_EQ(r_naive, r_2c);
            ASSERT_EQ(r_naive, r_vol);
            ASSERT_EQ(r_naive, r_vol_cls);
        }
    }

    // 5.3 String Split
    {
        const std::vector<std::string> split_cases = {
            "", ",", ",,", "abc", ",a,,b,", std::string(100, 'x') + "," + std::string(77, 'y') + ",,end,"
        };
        for (const auto& s : split_cases) {
            std::vector<cs::StringSpan> sp_s(s.size() + 1), sp_v(s.size() + 1);
            size_t cs_cnt = cs::string_split_scalar(s.data(), s.size(), ',', sp_s.data());
            size_t cv_cnt = cs::string_split_simd(s.data(), s.size(), ',', sp_v.data());
            ASSERT_EQ(cs_cnt, cv_cnt);
            for (size_t i = 0; i < cs_cnt; ++i) {
                ASSERT_EQ(sp_s[i].offset, sp_v[i].offset);
                ASSERT_EQ(sp_s[i].length, sp_v[i].length);
            }
#ifdef SIMD_BENCH_HAS_ARROW
            ensure_arrow_compute_init();
            arrow::StringBuilder sb;
            ASSERT_TRUE(sb.Append(s).ok());
            arrow::compute::SplitPatternOptions sopts(",", -1, false);
            auto res = arrow::compute::CallFunction("split_pattern", {sb.Finish().ValueOrDie()}, &sopts).ValueOrDie();
            auto larr = std::static_pointer_cast<arrow::ListArray>(res.make_array());
            ASSERT_EQ(static_cast<size_t>(larr->value_length(0)), cs_cnt);
#endif
        }
    }

    // 5.4 LIKE & 5.5 SIMD Literal Prefilter (+ RE2 & Arrow agreement)
    {
        const std::vector<std::string> rows = {
            "", "prefix_hello_world", "abc_needle_xyz", "ends_with_suffix",
            "xx_foo1234bar_yy", "foo999bar", "foo_no_digits_bar",
            "prefix_suffix", "aXc_test", "needle", "just_some_random_long_string_without_matches_0123456789"
        };
        std::vector<uint32_t> off(rows.size() + 1, 0);
        std::string flat;
        for (size_t i = 0; i < rows.size(); ++i) {
            flat += rows[i];
            off[i + 1] = static_cast<uint32_t>(flat.size());
        }
        const std::vector<std::string> pats = {
            "%needle%", "prefix%", "%suffix", "%foo%bar%", "a_c%", "%", "", "needle"
        };
        for (const auto& pat : pats) {
            std::vector<uint8_t> m_s(rows.size()), m_v(rows.size());
            size_t c_s = cs::like_match_batch_scalar(off.data(), flat.data(), rows.size(), pat.data(), pat.size(), m_s.data());
            size_t c_v = cs::like_match_batch_simd(off.data(), flat.data(), rows.size(), pat.data(), pat.size(), m_v.data());
            ASSERT_EQ(c_s, c_v);
            ASSERT_TRUE(m_s == m_v);

#ifdef SIMD_BENCH_HAS_ARROW
            ensure_arrow_compute_init();
            arrow::StringBuilder sb;
            for (const auto& r : rows) ASSERT_TRUE(sb.Append(r).ok());
            arrow::compute::MatchSubstringOptions lopts(pat, false);
            auto res = arrow::compute::CallFunction("match_like", {sb.Finish().ValueOrDie()}, &lopts).ValueOrDie();
            auto barr = std::static_pointer_cast<arrow::BooleanArray>(res.make_array());
            for (size_t i = 0; i < rows.size(); ++i) {
                ASSERT_EQ(barr->Value(static_cast<int64_t>(i)) ? 1 : 0, static_cast<int>(m_v[i]));
            }
#endif
        }

        // Prefilter + RE2 + Arrow match_substring_regex agreement
        std::vector<uint8_t> cand(rows.size(), 0);
        const std::string anchor = "foo";
        size_t cand_cnt = cs::simd_prefilter_literal_batch(off.data(), flat.data(), rows.size(),
                                                           anchor.data(), anchor.size(), cand.data());
        ASSERT_EQ(cand_cnt, size_t(3));
        for (size_t i = 0; i < rows.size(); ++i) {
            bool has_anchor = (rows[i].find(anchor) != std::string::npos);
            ASSERT_EQ(cand[i] != 0, has_anchor);
        }

#ifdef SIMD_BENCH_HAS_RE2
        RE2 re("foo[0-9]+bar");
        ASSERT_TRUE(re.ok());
        std::vector<uint8_t> re2_direct(rows.size(), 0), re2_prefilt(rows.size(), 0);
        for (size_t i = 0; i < rows.size(); ++i) {
            re2_direct[i] = RE2::PartialMatch(re2::StringPiece(rows[i].data(), rows[i].size()), re) ? 1 : 0;
            if (cand[i]) {
                re2_prefilt[i] = RE2::PartialMatch(re2::StringPiece(rows[i].data(), rows[i].size()), re) ? 1 : 0;
            }
        }
        ASSERT_TRUE(re2_direct == re2_prefilt);
        ASSERT_EQ(static_cast<int>(re2_direct[4]), 1);
        ASSERT_EQ(static_cast<int>(re2_direct[5]), 1);
        ASSERT_EQ(static_cast<int>(re2_direct[6]), 0);
#endif
#ifdef SIMD_BENCH_HAS_ARROW
        {
            ensure_arrow_compute_init();
            arrow::StringBuilder sb;
            for (const auto& r : rows) ASSERT_TRUE(sb.Append(r).ok());
            arrow::compute::MatchSubstringOptions ropts("foo[0-9]+bar", false);
            auto res = arrow::compute::CallFunction("match_substring_regex", {sb.Finish().ValueOrDie()}, &ropts).ValueOrDie();
            auto barr = std::static_pointer_cast<arrow::BooleanArray>(res.make_array());
            ASSERT_TRUE(barr->Value(4));
            ASSERT_TRUE(barr->Value(5));
            ASSERT_TRUE(!barr->Value(6));
        }
#endif
    }

    std::cout << "[PASS] codec_string_ops (BitPack, ByteStreamSplit, Delta, Dict, RLE, LZ4/Snappy, Strings/LIKE/RE2)" << std::endl;
}

void test_hashtable_bloom() {
    namespace hb = simd_bench::hashtable_bloom;
    std::mt19937_64 rng(20263);

    // 1. Control tag matching micro-kernels (SwissTable 16B & F14 14-slot chunk)
    for (size_t ng : {size_t(0), size_t(1), size_t(2), size_t(3), size_t(7), size_t(15), size_t(33), size_t(257)}) {
        std::vector<uint8_t> ctrl(ng * 16);
        for (size_t i = 0; i < ctrl.size(); ++i) {
            uint64_t r = rng();
            if (r % 10 == 0) ctrl[i] = hb::kSwissCtrlEmpty;
            else if (r % 10 == 1) ctrl[i] = hb::kSwissCtrlDeleted;
            else ctrl[i] = static_cast<uint8_t>((r >> 8) & 0x7Fu);
        }
        const uint8_t target_h2 = 0x2Au;
        std::vector<uint16_t> m16_s(ng), e16_s(ng), m16_v(ng), e16_v(ng), m32_v(ng), e32_v(ng);
        size_t c16_s = hb::match_ctrl_groups_16_scalar(ctrl.data(), ng, target_h2, m16_s.data(), e16_s.data());
        size_t c16_v = hb::match_ctrl_groups_16_simd(ctrl.data(), ng, target_h2, m16_v.data(), e16_v.data());
        size_t c32_v = hb::match_ctrl_groups_32_avx2(ctrl.data(), ng, target_h2, m32_v.data(), e32_v.data());
        ASSERT_EQ(c16_s, c16_v);
        ASSERT_EQ(c16_s, c32_v);
        ASSERT_TRUE(m16_s == m16_v && e16_s == e16_v);
        ASSERT_TRUE(m16_s == m32_v && e16_s == e32_v);

        std::vector<uint8_t> f14_hdr(ng * 16);
        const uint8_t target_tag = static_cast<uint8_t>(hb::kF14TagOccupiedBit | 0x2Au);
        for (size_t c = 0; c < ng; ++c) {
            for (size_t j = 0; j < 14; ++j) {
                uint64_t r = rng();
                f14_hdr[c * 16 + j] = (r % 5 == 0) ? 0x00u : static_cast<uint8_t>(hb::kF14TagOccupiedBit | ((r >> 8) & 0x7Fu));
            }
            // Deliberately put matching/empty bytes in metadata slots 14..15 to verify kF14SlotMask masking
            f14_hdr[c * 16 + 14] = target_tag;
            f14_hdr[c * 16 + 15] = 0x00u;
        }
        std::vector<uint16_t> fm_s(ng), fe_s(ng), fm_v(ng), fe_v(ng), fm_d(ng), fe_d(ng);
        size_t fc_s = hb::match_f14_chunks_scalar(f14_hdr.data(), ng, target_tag, fm_s.data(), fe_s.data());
        size_t fc_v = hb::match_f14_chunks_simd(f14_hdr.data(), ng, target_tag, fm_v.data(), fe_v.data());
        size_t fc_d = hb::match_f14_chunks_dual_avx2(f14_hdr.data(), ng, target_tag, fm_d.data(), fe_d.data());
        ASSERT_EQ(fc_s, fc_v);
        ASSERT_EQ(fc_s, fc_d);
        ASSERT_TRUE(fm_s == fm_v && fe_s == fe_v);
        ASSERT_TRUE(fm_s == fm_d && fe_s == fe_d);
        for (size_t c = 0; c < ng; ++c) {
            ASSERT_EQ(static_cast<uint16_t>(fm_v[c] & ~hb::kF14SlotMask), uint16_t(0));
            ASSERT_EQ(static_cast<uint16_t>(fe_v[c] & ~hb::kF14SlotMask), uint16_t(0));
        }
    }

    // 2. Hash table agreement (incl. key=0, UINT64_MAX, updates, rehash, high load)
    {
        const size_t n_keys = 12000;
        std::vector<uint64_t> ins_keys(n_keys), ins_vals(n_keys);
        ins_keys[0] = 0;
        ins_vals[0] = 111111;
        ins_keys[1] = std::numeric_limits<uint64_t>::max();
        ins_vals[1] = 222222;
        for (size_t i = 2; i < n_keys; ++i) {
            ins_keys[i] = (i % 100 == 0) ? ins_keys[i - 2] : ((i + 1) * 0x9e3779b97f4a7c15ULL);
            ins_vals[i] = i * 3 + 7;
        }

        hb::StdUnorderedMapTable t_std(64);
        hb::ClickHouseHashTable t_ch(64, 0.85);
        hb::SwissHashTable t_sw(64, 0.85);
        hb::F14HashTable t_f14(64, 0.85);
#ifdef SIMD_BENCH_HAS_ABSL
        hb::AbslFlatHashMapTable t_absl(64);
#endif
        for (size_t i = 0; i < n_keys; ++i) {
            t_std.insert(ins_keys[i], ins_vals[i]);
            t_ch.insert(ins_keys[i], ins_vals[i]);
            t_sw.insert(ins_keys[i], ins_vals[i]);
            t_f14.insert(ins_keys[i], ins_vals[i]);
#ifdef SIMD_BENCH_HAS_ABSL
            t_absl.insert(ins_keys[i], ins_vals[i]);
#endif
        }
        ASSERT_EQ(t_std.size(), t_ch.size());
        ASSERT_EQ(t_std.size(), t_sw.size());
        ASSERT_EQ(t_std.size(), t_f14.size());
#ifdef SIMD_BENCH_HAS_ABSL
        ASSERT_EQ(t_std.size(), t_absl.size());
#endif

        const size_t n_probe = 16000;
        std::vector<uint64_t> pkeys(n_probe);
        pkeys[0] = 0;
        pkeys[1] = std::numeric_limits<uint64_t>::max();
        for (size_t i = 2; i < n_probe; ++i) {
            if (i % 2 == 0) pkeys[i] = ins_keys[rng() % n_keys];
            else pkeys[i] = (n_keys + 10000 + i) * 0xbf58476d1ce4e5b9ULL;
        }

        auto check_table = [&](const auto& tbl, const std::vector<uint64_t>& ref_v,
                               const std::vector<uint8_t>& ref_f, size_t ref_hits) {
            std::vector<uint64_t> ov(n_probe, 0);
            std::vector<uint8_t> of(n_probe, 0);
            size_t hits = tbl.find_batch(pkeys.data(), n_probe, ov.data(), of.data());
            ASSERT_EQ(hits, ref_hits);
            ASSERT_TRUE(of == ref_f);
            ASSERT_TRUE(ov == ref_v);
            uint64_t v0 = 0;
            ASSERT_TRUE(tbl.find(0, v0));
            ASSERT_EQ(v0, ref_v[0]);
        };

        std::vector<uint64_t> ref_v(n_probe, 0);
        std::vector<uint8_t> ref_f(n_probe, 0);
        size_t ref_hits = t_std.find_batch(pkeys.data(), n_probe, ref_v.data(), ref_f.data());
        check_table(t_ch, ref_v, ref_f, ref_hits);
        check_table(t_sw, ref_v, ref_f, ref_hits);
        check_table(t_f14, ref_v, ref_f, ref_hits);
#ifdef SIMD_BENCH_HAS_ABSL
        check_table(t_absl, ref_v, ref_f, ref_hits);
#endif
    }

    // 3. Bloom Filters (StandardScalarBloomFilter & ParquetSplitBlockBloomFilter)
    {
        const size_t filter_bytes = 32768;  // 256K bits -> ~10.2 bits/key for 25600 keys
        const size_t n_ins = 20003;
        const size_t n_probe = 40003;
        std::vector<uint64_t> ins_h(n_ins), probe_h(n_probe);
        for (size_t i = 0; i < n_ins; ++i) ins_h[i] = rng();
        for (size_t i = 0; i < n_ins; ++i) probe_h[i] = ins_h[i];
        for (size_t i = n_ins; i < n_probe; ++i) probe_h[i] = rng();

        hb::StandardScalarBloomFilter std_bf(filter_bytes);
        std_bf.insert_batch_scalar(ins_h.data(), n_ins);
        std::vector<uint8_t> std_m(n_probe);
        size_t std_hits = std_bf.probe_batch_scalar(probe_h.data(), n_probe, std_m.data());
        for (size_t i = 0; i < n_ins; ++i) ASSERT_EQ(std_m[i], 1);
        ASSERT_TRUE(std_hits < n_ins + 1000);  // FPR < 5%

        hb::ParquetSplitBlockBloomFilter bf_s(filter_bytes), bf_v(filter_bytes), bf_p(filter_bytes);
        bf_s.insert_batch_scalar(ins_h.data(), n_ins);
        bf_v.insert_batch_simd(ins_h.data(), n_ins);
        bf_p.insert_batch_prefetch_unrolled(ins_h.data(), n_ins);
        ASSERT_EQ(bf_s.memory_bytes(), bf_v.memory_bytes());
        ASSERT_TRUE(std::memcmp(bf_s.data(), bf_v.data(), bf_s.memory_bytes()) == 0);
        ASSERT_TRUE(std::memcmp(bf_s.data(), bf_p.data(), bf_s.memory_bytes()) == 0);

        std::vector<uint8_t> m_s(n_probe), m_v(n_probe), m_p(n_probe);
        size_t h_s = bf_s.probe_batch_scalar(probe_h.data(), n_probe, m_s.data());
        size_t h_v = bf_v.probe_batch_simd(probe_h.data(), n_probe, m_v.data());
        size_t h_p = bf_p.probe_batch_prefetch_unrolled(probe_h.data(), n_probe, m_p.data());
        ASSERT_EQ(h_s, h_v);
        ASSERT_EQ(h_s, h_p);
        ASSERT_TRUE(m_s == m_v);
        ASSERT_TRUE(m_s == m_p);
        for (size_t i = 0; i < n_ins; ++i) ASSERT_EQ(m_v[i], 1);
        ASSERT_TRUE(h_v < n_ins + 1000);  // FPR < 5%
    }

    std::cout << "[PASS] hashtable_bloom_ops (Swiss/F14 TagMatch, HashTables + Abseil, SBBF Bloom)" << std::endl;
}

void test_sort_vector() {
    namespace sv = simd_bench::sort_vector;
    std::mt19937_64 rng(20264);

    // 7.1 Vectorized Quicksort (int32, int64, float) + Google Highway VQSort
    const std::vector<size_t> sort_sizes = {0, 1, 2, 3, 4, 7, 8, 9, 15, 16, 17, 31, 32, 33, 64, 129, 1025, 4099};
    for (size_t n : sort_sizes) {
        for (int dist : {0, 1, 2, 3}) {  // 0=random, 1=reverse, 2=many_dups, 3=all_equal
            std::vector<int32_t> i32_ref(n);
            std::vector<int64_t> i64_ref(n);
            std::vector<float> f32_ref(n);
            for (size_t i = 0; i < n; ++i) {
                if (dist == 0) {
                    i32_ref[i] = static_cast<int32_t>(rng());
                    i64_ref[i] = static_cast<int64_t>(rng());
                    f32_ref[i] = static_cast<float>(static_cast<int>(rng() % 200001) - 100000) * 0.25f;
                } else if (dist == 1) {
                    i32_ref[i] = static_cast<int32_t>(n - i);
                    i64_ref[i] = static_cast<int64_t>(n - i) * 1000000LL;
                    f32_ref[i] = static_cast<float>(n - i) * -0.5f;
                } else if (dist == 2) {
                    int v = static_cast<int>(rng() % 8) - 4;
                    i32_ref[i] = v;
                    i64_ref[i] = v;
                    f32_ref[i] = static_cast<float>(v);
                } else {
                    i32_ref[i] = 42;
                    i64_ref[i] = -42;
                    f32_ref[i] = 3.5f;
                }
            }
            if (dist == 0 && n >= 4) {
                i32_ref[0] = std::numeric_limits<int32_t>::max();
                i32_ref[1] = std::numeric_limits<int32_t>::min();
                i64_ref[0] = std::numeric_limits<int64_t>::max();
                i64_ref[1] = std::numeric_limits<int64_t>::min();
                f32_ref[0] = FLT_MAX;
                f32_ref[1] = -FLT_MAX;
                f32_ref[2] = -0.0f;
                f32_ref[3] = 0.0f;
            }

            auto i32_simd = i32_ref;
            auto i64_simd = i64_ref;
            auto f32_simd = f32_ref;
#ifdef SIMD_BENCH_HAS_HWY_VQSORT
            auto i32_hwy = i32_ref;
            auto i64_hwy = i64_ref;
            auto f32_hwy = f32_ref;
#endif
            sv::sort_i32_std(i32_ref.data(), n);
            sv::sort_i32_simd(i32_simd.data(), n);
            ASSERT_TRUE(i32_ref == i32_simd);

            sv::sort_i64_std(i64_ref.data(), n);
            sv::sort_i64_simd(i64_simd.data(), n);
            ASSERT_TRUE(i64_ref == i64_simd);

            sv::sort_f32_std(f32_ref.data(), n);
            sv::sort_f32_simd(f32_simd.data(), n);
            ASSERT_TRUE(f32_ref == f32_simd);

#ifdef SIMD_BENCH_HAS_HWY_VQSORT
            hwy::VQSort(i32_hwy.data(), n, hwy::SortAscending());
            hwy::VQSort(i64_hwy.data(), n, hwy::SortAscending());
            hwy::VQSort(f32_hwy.data(), n, hwy::SortAscending());
            ASSERT_TRUE(i32_ref == i32_hwy);
            ASSERT_TRUE(i64_ref == i64_hwy);
            ASSERT_TRUE(f32_ref == f32_hwy);
#endif
        }
    }

    // 7.2 Bitonic Merge Network
    const std::vector<std::pair<size_t, size_t>> merge_pairs = {
        {0, 0}, {0, 13}, {13, 0}, {1, 1}, {7, 9}, {8, 8}, {16, 16}, {17, 31}, {257, 1029}
    };
    for (auto [na, nb] : merge_pairs) {
        std::vector<int32_t> a(na), b(nb);
        for (size_t i = 0; i < na; ++i) a[i] = static_cast<int32_t>(rng() % 5000) - 2500;
        for (size_t i = 0; i < nb; ++i) b[i] = static_cast<int32_t>(rng() % 5000) - 2500;
        if (na >= 2) {
            a[0] = std::numeric_limits<int32_t>::min();
            a[1] = std::numeric_limits<int32_t>::max();
        }
        std::sort(a.begin(), a.end());
        std::sort(b.begin(), b.end());
        std::vector<int32_t> o_std(na + nb), o_s(na + nb), o_v(na + nb);
        sv::merge_i32_std(a.data(), na, b.data(), nb, o_std.data());
        sv::merge_i32_scalar(a.data(), na, b.data(), nb, o_s.data());
        sv::merge_i32_simd(a.data(), na, b.data(), nb, o_v.data());
        ASSERT_TRUE(o_std == o_s);
        ASSERT_TRUE(o_std == o_v);
    }

    // 7.3 Sorted Set Intersection (including high-bit uint32_t + CRoaring agreement)
    auto test_intersect = [&](const std::vector<uint32_t>& a, const std::vector<uint32_t>& b) {
        const size_t cap = std::min(a.size(), b.size());
        std::vector<uint32_t> o_s(cap), o_g(cap), o_v(cap), o_vg(cap);
        size_t cs = sv::intersect_u32_scalar(a.data(), a.size(), b.data(), b.size(), o_s.data());
        size_t cg = sv::intersect_u32_galloping(a.data(), a.size(), b.data(), b.size(), o_g.data());
        size_t cv = sv::intersect_u32_simd(a.data(), a.size(), b.data(), b.size(), o_v.data());
        size_t cvg = sv::intersect_u32_simd_galloping(a.data(), a.size(), b.data(), b.size(), o_vg.data());
        ASSERT_EQ(cs, cg);
        ASSERT_EQ(cs, cv);
        ASSERT_EQ(cs, cvg);
        ASSERT_TRUE(std::equal(o_s.begin(), o_s.begin() + static_cast<ptrdiff_t>(cs), o_g.begin()));
        ASSERT_TRUE(std::equal(o_s.begin(), o_s.begin() + static_cast<ptrdiff_t>(cs), o_v.begin()));
        ASSERT_TRUE(std::equal(o_s.begin(), o_s.begin() + static_cast<ptrdiff_t>(cs), o_vg.begin()));

#ifdef SIMD_BENCH_HAS_ROARING
        roaring::Roaring ra(a.size(), a.data());
        roaring::Roaring rb(b.size(), b.data());
        ASSERT_EQ(static_cast<size_t>(ra.and_cardinality(rb)), cs);
        roaring::Roaring r_inter = ra & rb;
        ASSERT_EQ(static_cast<size_t>(r_inter.cardinality()), cs);
        std::vector<uint32_t> o_r(cs);
        if (cs > 0) r_inter.toUint32Array(o_r.data());
        ASSERT_TRUE(std::equal(o_s.begin(), o_s.begin() + static_cast<ptrdiff_t>(cs), o_r.begin()));
#endif
    };

    test_intersect({}, {});
    test_intersect({}, {1, 2, 3});
    test_intersect({0x7FFFFFFFu, 0x80000000u, 0xFFFFFFFEu, 0xFFFFFFFFu},
                   {0x80000000u, 0x80000001u, 0xFFFFFFFFu});
    {
        std::vector<uint32_t> a, b;
        for (uint32_t x = 0; x < 6000; ++x) {
            if (x % 3 == 0 || x % 5 == 0) a.push_back(x * 7 + 1);
            if (x % 2 == 0 || x % 5 == 0) b.push_back(x * 7 + 1);
        }
        test_intersect(a, b);
        std::vector<uint32_t> small_a;
        for (size_t i = 0; i < a.size(); i += 100) small_a.push_back(a[i]);
        test_intersect(small_a, b);
        test_intersect(b, small_a);
    }

    // 8. Vector Search Distance Kernels (+ SimSIMD agreement)
    for (size_t dim : {size_t(0), size_t(1), size_t(3), size_t(4), size_t(7), size_t(8), size_t(15), size_t(16), size_t(31), size_t(33), size_t(128), size_t(768)}) {
        std::vector<float> a(dim), b(dim);
        std::vector<int8_t> ia(dim), ib(dim);
        for (size_t i = 0; i < dim; ++i) {
            a[i] = static_cast<float>(static_cast<int>(rng() % 2001) - 1000) * 0.01f;
            b[i] = static_cast<float>(static_cast<int>(rng() % 2001) - 1000) * 0.01f;
            ia[i] = static_cast<int8_t>(static_cast<int>(rng() % 256) - 128);
            ib[i] = static_cast<int8_t>(static_cast<int>(rng() % 256) - 128);
        }
        if (dim >= 2) {
            ia[0] = -128; ib[0] = -128;
            ia[1] = 127;  ib[1] = -128;
        }

        float l2_s = sv::l2sq_f32_scalar(a.data(), b.data(), dim);
        float l2_f = sv::l2sq_f32_faiss16(a.data(), b.data(), dim);
        float l2_v = sv::l2sq_f32_simd(a.data(), b.data(), dim);
        float l2_tol = 1e-3f + 1e-4f * std::fabs(l2_s);
        ASSERT_TRUE(std::fabs(l2_s - l2_f) <= l2_tol);
        ASSERT_TRUE(std::fabs(l2_s - l2_v) <= l2_tol);

        float dot_s = sv::dot_f32_scalar(a.data(), b.data(), dim);
        float dot_f = sv::dot_f32_faiss16(a.data(), b.data(), dim);
        float dot_v = sv::dot_f32_simd(a.data(), b.data(), dim);
        float dot_tol = 1e-3f + 1e-4f * std::fabs(dot_s);
        ASSERT_TRUE(std::fabs(dot_s - dot_f) <= dot_tol);
        ASSERT_TRUE(std::fabs(dot_s - dot_v) <= dot_tol);

        float cos_s = sv::cosine_dist_f32_scalar(a.data(), b.data(), dim);
        float cos_v = sv::cosine_dist_f32_simd(a.data(), b.data(), dim);
        ASSERT_TRUE(std::fabs(cos_s - cos_v) <= 1e-4f);

        int32_t di8_s = sv::dot_i8_scalar(ia.data(), ib.data(), dim);
        int32_t di8_v = sv::dot_i8_simd(ia.data(), ib.data(), dim);
        ASSERT_EQ(di8_s, di8_v);

        int32_t l2i8_s = sv::l2sq_i8_scalar(ia.data(), ib.data(), dim);
        int32_t l2i8_v = sv::l2sq_i8_simd(ia.data(), ib.data(), dim);
        ASSERT_EQ(l2i8_s, l2i8_v);

#ifdef SIMD_BENCH_HAS_SIMSIMD
        if (dim > 0) {
            simsimd_distance_t ss_l2_ser = 0, ss_l2_hw = 0;
            simsimd_distance_t ss_dot_ser = 0, ss_dot_hw = 0;
            simsimd_distance_t ss_cos_ser = 0, ss_cos_hw = 0;
            simsimd_distance_t ss_di8_ser = 0, ss_di8_hw = 0;
            simsimd_distance_t ss_l2i8_ser = 0, ss_l2i8_hw = 0;

            simsimd_l2sq_f32_serial(a.data(), b.data(), dim, &ss_l2_ser);
            simsimd_dot_f32_serial(a.data(), b.data(), dim, &ss_dot_ser);
            simsimd_cos_f32_serial(a.data(), b.data(), dim, &ss_cos_ser);
            simsimd_dot_i8_serial(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                  reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_di8_ser);
            simsimd_l2sq_i8_serial(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                   reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_l2i8_ser);

#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
            simsimd_l2sq_f32_haswell(a.data(), b.data(), dim, &ss_l2_hw);
            simsimd_dot_f32_haswell(a.data(), b.data(), dim, &ss_dot_hw);
            simsimd_cos_f32_haswell(a.data(), b.data(), dim, &ss_cos_hw);
            simsimd_dot_i8_haswell(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                   reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_di8_hw);
            simsimd_l2sq_i8_haswell(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                    reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_l2i8_hw);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
            simsimd_l2sq_f32_neon(a.data(), b.data(), dim, &ss_l2_hw);
            simsimd_dot_f32_neon(a.data(), b.data(), dim, &ss_dot_hw);
            simsimd_cos_f32_neon(a.data(), b.data(), dim, &ss_cos_hw);
            simsimd_dot_i8_neon(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_di8_hw);
            simsimd_l2sq_i8_neon(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                                 reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_l2i8_hw);
#  else
            simsimd_l2sq_f32(a.data(), b.data(), dim, &ss_l2_hw);
            simsimd_dot_f32(a.data(), b.data(), dim, &ss_dot_hw);
            simsimd_cos_f32(a.data(), b.data(), dim, &ss_cos_hw);
            simsimd_dot_i8(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                           reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_di8_hw);
            simsimd_l2sq_i8(reinterpret_cast<const simsimd_i8_t*>(ia.data()),
                            reinterpret_cast<const simsimd_i8_t*>(ib.data()), dim, &ss_l2i8_hw);
#  endif
            ASSERT_TRUE(std::fabs(static_cast<double>(l2_s) - ss_l2_ser) <= l2_tol);
            ASSERT_TRUE(std::fabs(static_cast<double>(l2_s) - ss_l2_hw) <= l2_tol);
            ASSERT_TRUE(std::fabs(static_cast<double>(dot_s) - ss_dot_ser) <= dot_tol);
            ASSERT_TRUE(std::fabs(static_cast<double>(dot_s) - ss_dot_hw) <= dot_tol);
            double cos_clamped = std::max(0.0, static_cast<double>(cos_s));
            ASSERT_TRUE(std::fabs(cos_clamped - ss_cos_ser) <= 1e-3);
            ASSERT_TRUE(std::fabs(cos_clamped - ss_cos_hw) <= 1e-3);
            ASSERT_EQ(static_cast<int32_t>(std::llround(ss_di8_ser)), di8_s);
            ASSERT_EQ(static_cast<int32_t>(std::llround(ss_di8_hw)), di8_s);
            ASSERT_EQ(static_cast<int32_t>(std::llround(ss_l2i8_ser)), l2i8_s);
            ASSERT_EQ(static_cast<int32_t>(std::llround(ss_l2i8_hw)), l2i8_s);
        }
#endif
    }

    // Cosine edge cases (zero vector, identical vector)
    {
        std::vector<float> z(64, 0.0f), u(64, 2.0f);
        ASSERT_EQ(sv::cosine_dist_f32_scalar(z.data(), u.data(), 64), 1.0f);
        ASSERT_EQ(sv::cosine_dist_f32_simd(z.data(), u.data(), 64), 1.0f);
        ASSERT_TRUE(std::fabs(sv::cosine_dist_f32_scalar(u.data(), u.data(), 64)) <= 1e-5f);
        ASSERT_TRUE(std::fabs(sv::cosine_dist_f32_simd(u.data(), u.data(), 64)) <= 1e-5f);
    }

    // 1-to-N Batch vector scan
    for (size_t n_vecs : {size_t(0), size_t(1), size_t(3), size_t(4), size_t(5), size_t(17)}) {
        const size_t dim = 131;
        std::vector<float> q(dim), db(n_vecs * dim);
        for (size_t i = 0; i < dim; ++i) q[i] = static_cast<float>(static_cast<int>(rng() % 201) - 100) * 0.05f;
        for (size_t i = 0; i < n_vecs * dim; ++i) db[i] = static_cast<float>(static_cast<int>(rng() % 201) - 100) * 0.05f;
        std::vector<float> l2_s(n_vecs), l2_v(n_vecs), l2_4x(n_vecs);
        std::vector<float> dp_s(n_vecs), dp_v(n_vecs), dp_4x(n_vecs);
        std::vector<float> cs_s(n_vecs), cs_v(n_vecs);
        sv::batch_l2sq_f32_scalar(q.data(), db.data(), n_vecs, dim, l2_s.data());
        sv::batch_l2sq_f32_simd(q.data(), db.data(), n_vecs, dim, l2_v.data());
        sv::batch_l2sq_f32_simd_4x(q.data(), db.data(), n_vecs, dim, l2_4x.data());
        sv::batch_dot_f32_scalar(q.data(), db.data(), n_vecs, dim, dp_s.data());
        sv::batch_dot_f32_simd(q.data(), db.data(), n_vecs, dim, dp_v.data());
        sv::batch_dot_f32_simd_4x(q.data(), db.data(), n_vecs, dim, dp_4x.data());
        sv::batch_cosine_dist_f32_scalar(q.data(), db.data(), n_vecs, dim, cs_s.data());
        sv::batch_cosine_dist_f32_simd(q.data(), db.data(), n_vecs, dim, cs_v.data());
        for (size_t i = 0; i < n_vecs; ++i) {
            ASSERT_TRUE(std::fabs(l2_s[i] - l2_v[i]) <= 1e-2f + 1e-4f * std::fabs(l2_s[i]));
            ASSERT_TRUE(std::fabs(l2_s[i] - l2_4x[i]) <= 1e-2f + 1e-4f * std::fabs(l2_s[i]));
            ASSERT_TRUE(std::fabs(dp_s[i] - dp_v[i]) <= 1e-2f + 1e-4f * std::fabs(dp_s[i]));
            ASSERT_TRUE(std::fabs(dp_s[i] - dp_4x[i]) <= 1e-2f + 1e-4f * std::fabs(dp_s[i]));
            ASSERT_TRUE(std::fabs(cs_s[i] - cs_v[i]) <= 1e-4f);
        }
    }

    std::cout << "[PASS] sort_vector_ops (VQSort/SIMD Sort, Bitonic Merge, Intersect+CRoaring, Vector+SimSIMD)" << std::endl;
}

}  // namespace

int main() {
    std::cout << "Running SIMD correctness tests on ISA: " << simd_bench::detected_isa_summary() << std::endl;
    test_compute();
    test_memory();
    test_string();
    test_hash();
    test_filter_encoding();
    test_hash_aggregate();
    test_hash_join();
    test_text_parsing();
    test_hash_libs();
    test_agg_filter_bitmap();
    test_codec_string();
    test_hashtable_bloom();
    test_sort_vector();
    std::cout << "ALL CORRECTNESS TESTS PASSED!" << std::endl;
    return 0;
}
