#include <benchmark/benchmark.h>
#include "simd_bench/compute_ops.h"
#include "simd_bench/simd_config.h"

#include <random>
#include <vector>

using namespace simd_bench;
using namespace simd_bench::compute;

namespace {

std::vector<int64_t> make_i64(size_t n) {
    std::mt19937_64 rng(42);
    std::uniform_int_distribution<int64_t> dist(-10000, 10000);
    std::vector<int64_t> v(n);
    for (auto& x : v) x = dist(rng);
    return v;
}

std::vector<int32_t> make_i32(size_t n) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int32_t> dist(-100000, 100000);
    std::vector<int32_t> v(n);
    for (auto& x : v) x = dist(rng);
    return v;
}

std::vector<float> make_f32(size_t n, uint32_t seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
    std::vector<float> v(n);
    for (auto& x : v) x = dist(rng);
    return v;
}

void BM_SumI64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i64(n);
    for (auto _ : state) {
        auto res = sum_i64_scalar(data.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_SumI64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i64(n);
    for (auto _ : state) {
        auto res = sum_i64_simd(data.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DotF32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto a = make_f32(n, 42);
    auto b = make_f32(n, 1337);
    for (auto _ : state) {
        auto res = dot_f32_scalar(a.data(), b.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n * sizeof(float)));
}

void BM_DotF32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto a = make_f32(n, 42);
    auto b = make_f32(n, 1337);
    for (auto _ : state) {
        auto res = dot_f32_simd(a.data(), b.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n * sizeof(float)));
}

void BM_MinMaxI32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i32(n);
    for (auto _ : state) {
        auto res = minmax_i32_scalar(data.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_MinMaxI32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i32(n);
    for (auto _ : state) {
        auto res = minmax_i32_simd(data.data(), n);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_SaxpyF32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto x = make_f32(n, 1);
    auto y = make_f32(n, 2);
    for (auto _ : state) {
        saxpy_f32_scalar(2.5f, x.data(), y.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n * sizeof(float)));
}

void BM_SaxpyF32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto x = make_f32(n, 1);
    auto y = make_f32(n, 2);
    for (auto _ : state) {
        saxpy_f32_simd(2.5f, x.data(), y.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n * sizeof(float)));
}

void BM_CmpGtI32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i32(n);
    std::vector<uint8_t> mask(n);
    for (auto _ : state) {
        cmp_gt_i32_scalar(data.data(), n, 0, mask.data());
        benchmark::DoNotOptimize(mask.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * (sizeof(int32_t) + 1)));
}

void BM_CmpGtI32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto data = make_i32(n);
    std::vector<uint8_t> mask(n);
    for (auto _ : state) {
        cmp_gt_i32_simd(data.data(), n, 0, mask.data());
        benchmark::DoNotOptimize(mask.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * (sizeof(int32_t) + 1)));
}

void BM_PrefixSumI32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto in = make_i32(n);
    std::vector<int32_t> out(n);
    for (auto _ : state) {
        prefix_sum_i32_scalar(in.data(), out.data(), n);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n * sizeof(int32_t)));
}

void BM_PrefixSumI32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto in = make_i32(n);
    std::vector<int32_t> out(n);
    for (auto _ : state) {
        prefix_sum_i32_simd(in.data(), out.data(), n);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n * sizeof(int32_t)));
}

}  // namespace

// Sizes span L1 cache (1K-4K), L2 cache (16K-64K), and L3/DRAM (1M)
BENCHMARK(BM_SumI64_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_SumI64_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_DotF32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DotF32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_MinMaxI32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_MinMaxI32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_SaxpyF32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_SaxpyF32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_CmpGtI32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_CmpGtI32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_PrefixSumI32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_PrefixSumI32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);
