#include <benchmark/benchmark.h>
#include "simd_bench/hash_join.h"
#include "simd_bench/simd_config.h"

#include <random>
#include <vector>

using namespace simd_bench::operators;

namespace {

void make_join_dataset(size_t build_n, size_t probe_n, int selectivity_pct,
                       std::vector<int64_t>& build_keys, std::vector<int32_t>& build_vals,
                       std::vector<int64_t>& probe_keys, std::vector<int32_t>& probe_vals) {
    build_keys.resize(build_n);
    build_vals.resize(build_n);
    probe_keys.resize(probe_n);
    probe_vals.resize(probe_n);

    // Sparse scrambled 64-bit keys on build side (with ~10% duplicates to exercise chaining)
    std::mt19937_64 rng(42);
    for (size_t i = 0; i < build_n; ++i) {
        uint64_t base_id = (i % 10 == 0 && i > 0) ? (i - 1) : i;
        build_keys[i] = static_cast<int64_t>((base_id + 1) * 0x9e3779b97f4a7c15ULL);
        build_vals[i] = static_cast<int32_t>(i & 0xFFFF);
    }

    for (size_t i = 0; i < probe_n; ++i) {
        if (static_cast<int>(i % 100) < selectivity_pct) {
            probe_keys[i] = build_keys[rng() % build_n];
        } else {
            uint64_t miss_id = build_n + 1000 + (rng() % 50000000ULL);
            probe_keys[i] = static_cast<int64_t>((miss_id + 1) * 0x9e3779b97f4a7c15ULL);
        }
        probe_vals[i] = static_cast<int32_t>(i & 0xFFFF);
    }
}

// Arg0 = selectivity percentage (1%, 20%, 100%)
void BM_HashJoin_ScalarStdMap(benchmark::State& state) {
    const size_t build_n = 100000;
    const size_t probe_n = 1000000;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int64_t> bk, pk;
    std::vector<int32_t> bv, pv;
    make_join_dataset(build_n, probe_n, sel, bk, bv, pk, pv);

    for (auto _ : state) {
        auto out = hash_join_scalar_stdmap(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n);
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

void BM_HashJoin_Doris_NoBloom(benchmark::State& state) {
    const size_t build_n = 100000;
    const size_t probe_n = 1000000;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int64_t> bk, pk;
    std::vector<int32_t> bv, pv;
    make_join_dataset(build_n, probe_n, sel, bk, bv, pk, pv);

    for (auto _ : state) {
        auto out = hash_join_doris_style(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, false);
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

void BM_HashJoin_Doris_WithSIMDBloom(benchmark::State& state) {
    const size_t build_n = 100000;
    const size_t probe_n = 1000000;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int64_t> bk, pk;
    std::vector<int32_t> bv, pv;
    make_join_dataset(build_n, probe_n, sel, bk, bv, pk, pv);

    for (auto _ : state) {
        auto out = hash_join_doris_style(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, true);
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

void BM_HashJoin_SwissSIMD_NoBloom(benchmark::State& state) {
    const size_t build_n = 100000;
    const size_t probe_n = 1000000;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int64_t> bk, pk;
    std::vector<int32_t> bv, pv;
    make_join_dataset(build_n, probe_n, sel, bk, bv, pk, pv);

    for (auto _ : state) {
        auto out = hash_join_swiss_simd(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, false);
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

void BM_HashJoin_SwissSIMD_WithSIMDBloom(benchmark::State& state) {
    const size_t build_n = 100000;
    const size_t probe_n = 1000000;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int64_t> bk, pk;
    std::vector<int32_t> bv, pv;
    make_join_dataset(build_n, probe_n, sel, bk, bv, pk, pv);

    for (auto _ : state) {
        auto out = hash_join_swiss_simd(bk.data(), bv.data(), build_n, pk.data(), pv.data(), probe_n, true);
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

}  // namespace

BENCHMARK(BM_HashJoin_ScalarStdMap)->Arg(1)->Arg(20)->Arg(100)->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashJoin_Doris_NoBloom)->Arg(1)->Arg(20)->Arg(100)->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashJoin_Doris_WithSIMDBloom)->Arg(1)->Arg(20)->Arg(100)->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashJoin_SwissSIMD_NoBloom)->Arg(1)->Arg(20)->Arg(100)->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashJoin_SwissSIMD_WithSIMDBloom)->Arg(1)->Arg(20)->Arg(100)->Unit(benchmark::kMillisecond);
