#include "simd_bench/compute_ops.h"
#include "simd_bench/filter_encoding_ops.h"
#include "simd_bench/hash_aggregate.h"
#include "simd_bench/hash_join.h"
#include "simd_bench/hash_ops.h"
#include "simd_bench/memory_ops.h"
#include "simd_bench/simd_config.h"
#include "simd_bench/string_ops.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>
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
    std::cout << "ALL CORRECTNESS TESTS PASSED!" << std::endl;
    return 0;
}
