#include <benchmark/benchmark.h>
#include "simd_bench/string_ops.h"
#include "simd_bench/simd_config.h"

#include <cstring>
#include <random>
#include <string>
#include <vector>

using namespace simd_bench::string_ops;

namespace {

std::string make_ascii_text(size_t n) {
    static constexpr char kAlphabet[] =
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789,;: ._-/";
    std::mt19937 rng(42);
    std::uniform_int_distribution<size_t> dist(0, sizeof(kAlphabet) - 2);
    std::string s(n, 'a');
    for (size_t i = 0; i < n; ++i) s[i] = kAlphabet[dist(rng)];
    return s;
}

void BM_Strlen_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto s = make_ascii_text(n);
    const char* ptr = s.c_str();
    for (auto _ : state) {
        size_t len = strlen_scalar(ptr);
        benchmark::DoNotOptimize(len);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Strlen_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto s = make_ascii_text(n);
    const char* ptr = s.c_str();
    for (auto _ : state) {
        size_t len = strlen_simd(ptr);
        benchmark::DoNotOptimize(len);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Strlen_Libc(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto s = make_ascii_text(n);
    const char* ptr = s.c_str();
    for (auto _ : state) {
        benchmark::DoNotOptimize(ptr);
        size_t len = std::strlen(ptr);
        benchmark::DoNotOptimize(len);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_ToLowerAscii_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    std::string dst(n, '\0');
    for (auto _ : state) {
        to_lower_ascii_scalar(src.data(), dst.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_ToLowerAscii_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    std::string dst(n, '\0');
    for (auto _ : state) {
        to_lower_ascii_simd(src.data(), dst.data(), n);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_IsAscii_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    for (auto _ : state) {
        bool ok = is_ascii_scalar(src.data(), n);
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_IsAscii_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    for (auto _ : state) {
        bool ok = is_ascii_simd(src.data(), n);
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_CountChar_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    for (auto _ : state) {
        size_t c = count_char_scalar(src.data(), n, ',');
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_CountChar_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto src = make_ascii_text(n);
    for (auto _ : state) {
        size_t c = count_char_simd(src.data(), n, ',');
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrFind_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto haystack = make_ascii_text(n);
    const std::string needle = "ClickHouseSIMD";
    if (n > 64) {
        std::memcpy(haystack.data() + n - 32, needle.data(), needle.size());
    }
    for (auto _ : state) {
        size_t pos = substr_find_scalar(haystack.data(), haystack.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrFind_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto haystack = make_ascii_text(n);
    const std::string needle = "ClickHouseSIMD";
    if (n > 64) {
        std::memcpy(haystack.data() + n - 32, needle.data(), needle.size());
    }
    for (auto _ : state) {
        size_t pos = substr_find_simd(haystack.data(), haystack.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HexEncode_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> src(n);
    for (size_t i = 0; i < n; ++i) src[i] = static_cast<uint8_t>(i * 131 + 7);
    std::vector<char> dst(2 * n);
    for (auto _ : state) {
        hex_encode_scalar(src.data(), n, dst.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HexEncode_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> src(n);
    for (size_t i = 0; i < n; ++i) src[i] = static_cast<uint8_t>(i * 131 + 7);
    std::vector<char> dst(2 * n);
    for (auto _ : state) {
        hex_encode_simd(src.data(), n, dst.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

}  // namespace

BENCHMARK(BM_Strlen_Scalar)->Arg(64)->Arg(1024)->Arg(65536);
BENCHMARK(BM_Strlen_SIMD)->Arg(64)->Arg(1024)->Arg(65536);
BENCHMARK(BM_Strlen_Libc)->Arg(64)->Arg(1024)->Arg(65536);

BENCHMARK(BM_ToLowerAscii_Scalar)->Arg(1024)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ToLowerAscii_SIMD)->Arg(1024)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_IsAscii_Scalar)->Arg(1024)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_IsAscii_SIMD)->Arg(1024)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_CountChar_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_CountChar_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_SubstrFind_Scalar)->Arg(1024)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_SubstrFind_SIMD)->Arg(1024)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_HexEncode_Scalar)->Arg(1024)->Arg(65536);
BENCHMARK(BM_HexEncode_SIMD)->Arg(1024)->Arg(65536);
