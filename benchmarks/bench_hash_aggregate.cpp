#include <benchmark/benchmark.h>
#include "simd_bench/hash_aggregate.h"
#include "simd_bench/simd_config.h"

#include <random>
#include <vector>

using namespace simd_bench::operators;

namespace {

// Generates (keys, vals). If sparse=true, keys are 64-bit hashed so FixedHashTable cannot be used.
void make_agg_dataset(size_t n, size_t cardinality, bool sparse,
                      std::vector<int64_t>& keys, std::vector<int32_t>& vals) {
    keys.resize(n);
    vals.resize(n);
    std::mt19937_64 rng(42);
    for (size_t i = 0; i < n; ++i) {
        uint64_t g = rng() % cardinality;
        keys[i] = sparse ? static_cast<int64_t>((g + 1) * 0x9e3779b97f4a7c15ULL) : static_cast<int64_t>(g);
        vals[i] = static_cast<int32_t>((rng() % 20001) - 10000);
    }
}

// Arg0 = cardinality, Arg1 = sparse (0 = dense [0..C), 1 = sparse 64-bit keys)
void BM_HashAgg_ScalarStdMap(benchmark::State& state) {
    const size_t n = 1000000;
    const size_t card = static_cast<size_t>(state.range(0));
    const bool sparse = (state.range(1) != 0);
    std::vector<int64_t> keys;
    std::vector<int32_t> vals;
    make_agg_dataset(n, card, sparse, keys, vals);

    for (auto _ : state) {
        auto res = hash_agg_scalar_stdmap(keys.data(), vals.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HashAgg_ClickHouseStyle(benchmark::State& state) {
    const size_t n = 1000000;
    const size_t card = static_cast<size_t>(state.range(0));
    const bool sparse = (state.range(1) != 0);
    std::vector<int64_t> keys;
    std::vector<int32_t> vals;
    make_agg_dataset(n, card, sparse, keys, vals);

    for (auto _ : state) {
        auto res = hash_agg_clickhouse_style(keys.data(), vals.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HashAgg_DorisSwissStyle(benchmark::State& state) {
    const size_t n = 1000000;
    const size_t card = static_cast<size_t>(state.range(0));
    const bool sparse = (state.range(1) != 0);
    std::vector<int64_t> keys;
    std::vector<int32_t> vals;
    make_agg_dataset(n, card, sparse, keys, vals);

    for (auto _ : state) {
        auto res = hash_agg_doris_swiss_style(keys.data(), vals.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_ConditionalSum_Scalar(benchmark::State& state) {
    const size_t n = 1048576;
    const int sel = static_cast<int>(state.range(0));
    std::mt19937 rng(42);
    std::vector<int32_t> vals(n);
    std::vector<uint8_t> filter(n);
    for (size_t i = 0; i < n; ++i) {
        vals[i] = static_cast<int32_t>(rng() % 10000);
        filter[i] = (static_cast<int>(rng() % 100) < sel) ? 1 : 0;
    }
    for (auto _ : state) {
        int64_t s = conditional_sum_i32_scalar(vals.data(), filter.data(), n);
        benchmark::DoNotOptimize(s);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_ConditionalSum_SIMD(benchmark::State& state) {
    const size_t n = 1048576;
    const int sel = static_cast<int>(state.range(0));
    std::mt19937 rng(42);
    std::vector<int32_t> vals(n);
    std::vector<uint8_t> filter(n);
    for (size_t i = 0; i < n; ++i) {
        vals[i] = static_cast<int32_t>(rng() % 10000);
        filter[i] = (static_cast<int>(rng() % 100) < sel) ? 1 : 0;
    }
    for (auto _ : state) {
        int64_t s = conditional_sum_i32_simd(vals.data(), filter.data(), n);
        benchmark::DoNotOptimize(s);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

}  // namespace

// Dense low-card (1000, FixedHashTable applies), Sparse low-card (1000), Sparse med-card (50K), Sparse high-card (300K)
BENCHMARK(BM_HashAgg_ScalarStdMap)->Args({1000, 0})->Args({1000, 1})->Args({50000, 1})->Args({300000, 1})->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashAgg_ClickHouseStyle)->Args({1000, 0})->Args({1000, 1})->Args({50000, 1})->Args({300000, 1})->Unit(benchmark::kMillisecond);
BENCHMARK(BM_HashAgg_DorisSwissStyle)->Args({1000, 0})->Args({1000, 1})->Args({50000, 1})->Args({300000, 1})->Unit(benchmark::kMillisecond);

BENCHMARK(BM_ConditionalSum_Scalar)->Arg(10)->Arg(50)->Arg(90);
BENCHMARK(BM_ConditionalSum_SIMD)->Arg(10)->Arg(50)->Arg(90);
