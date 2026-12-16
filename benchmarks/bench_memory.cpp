#include <benchmark/benchmark.h>
#include "simd_bench/memory_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>
#include <numeric>
#include <random>

using namespace simd_bench;
using namespace simd_bench::memory;

namespace {

void BM_Memcpy_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> src(n, 0x5A), dst(n, 0);
    for (auto _ : state) {
        memcpy_scalar(dst.data(), src.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memcpy_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> src(n, 0x5A), dst(n, 0);
    for (auto _ : state) {
        memcpy_simd(dst.data(), src.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memcpy_Libc(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> src(n, 0x5A), dst(n, 0);
    for (auto _ : state) {
        std::memcpy(dst.data(), src.data(), n);
        benchmark::DoNotOptimize(dst.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memset_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> dst(n, 0);
    for (auto _ : state) {
        memset_scalar(dst.data(), 0xA5, n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memset_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> dst(n, 0);
    for (auto _ : state) {
        memset_simd(dst.data(), 0xA5, n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memset_Libc(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> dst(n, 0);
    for (auto _ : state) {
        std::memset(dst.data(), 0xA5, n);
        benchmark::DoNotOptimize(dst.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memcmp_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> a(n, 0x33), b(n, 0x33);
    b[n - 1] = 0x34;  // worst-case mismatch at very end
    for (auto _ : state) {
        int r = memcmp_scalar(a.data(), b.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n));
}

void BM_Memcmp_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> a(n, 0x33), b(n, 0x33);
    b[n - 1] = 0x34;
    for (auto _ : state) {
        int r = memcmp_simd(a.data(), b.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n));
}

void BM_Memcmp_Libc(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> a(n, 0x33), b(n, 0x33);
    b[n - 1] = 0x34;
    for (auto _ : state) {
        int r = std::memcmp(a.data(), b.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * n));
}

void BM_Memchr_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> buf(n, 'a');
    buf[n - 1] = '\n';
    for (auto _ : state) {
        const void* p = memchr_scalar(buf.data(), '\n', n);
        benchmark::DoNotOptimize(p);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memchr_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> buf(n, 'a');
    buf[n - 1] = '\n';
    for (auto _ : state) {
        const void* p = memchr_simd(buf.data(), '\n', n);
        benchmark::DoNotOptimize(p);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Memchr_Libc(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> buf(n, 'a');
    buf[n - 1] = '\n';
    for (auto _ : state) {
        const void* p = std::memchr(buf.data(), '\n', n);
        benchmark::DoNotOptimize(p);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_BitmapAndPopcount_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> a(n), b(n), out(n);
    std::mt19937 rng(42);
    for (size_t i = 0; i < n; ++i) {
        a[i] = static_cast<uint8_t>(rng());
        b[i] = static_cast<uint8_t>(rng());
    }
    for (auto _ : state) {
        size_t c = bitmap_and_popcount_scalar(a.data(), b.data(), out.data(), n);
        benchmark::DoNotOptimize(c);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n));
}

void BM_BitmapAndPopcount_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    AlignedVector<uint8_t> a(n), b(n), out(n);
    std::mt19937 rng(42);
    for (size_t i = 0; i < n; ++i) {
        a[i] = static_cast<uint8_t>(rng());
        b[i] = static_cast<uint8_t>(rng());
    }
    for (auto _ : state) {
        size_t c = bitmap_and_popcount_simd(a.data(), b.data(), out.data(), n);
        benchmark::DoNotOptimize(c);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n));
}

}  // namespace

BENCHMARK(BM_Memcpy_Scalar)->Arg(256)->Arg(16384)->Arg(1048576);
BENCHMARK(BM_Memcpy_SIMD)->Arg(256)->Arg(16384)->Arg(1048576);
BENCHMARK(BM_Memcpy_Libc)->Arg(256)->Arg(16384)->Arg(1048576);

BENCHMARK(BM_Memset_Scalar)->Arg(256)->Arg(16384)->Arg(1048576);
BENCHMARK(BM_Memset_SIMD)->Arg(256)->Arg(16384)->Arg(1048576);
BENCHMARK(BM_Memset_Libc)->Arg(256)->Arg(16384)->Arg(1048576);

BENCHMARK(BM_Memcmp_Scalar)->Arg(256)->Arg(16384)->Arg(262144);
BENCHMARK(BM_Memcmp_SIMD)->Arg(256)->Arg(16384)->Arg(262144);
BENCHMARK(BM_Memcmp_Libc)->Arg(256)->Arg(16384)->Arg(262144);

BENCHMARK(BM_Memchr_Scalar)->Arg(256)->Arg(16384)->Arg(262144);
BENCHMARK(BM_Memchr_SIMD)->Arg(256)->Arg(16384)->Arg(262144);
BENCHMARK(BM_Memchr_Libc)->Arg(256)->Arg(16384)->Arg(262144);

BENCHMARK(BM_BitmapAndPopcount_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_BitmapAndPopcount_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);
