#include <benchmark/benchmark.h>
#include "simd_bench/filter_encoding_ops.h"
#include "simd_bench/simd_config.h"

#include <random>
#include <vector>

using namespace simd_bench::filter_enc;

namespace {

std::vector<uint8_t> make_filter_mask(size_t n, int selectivity_pct) {
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 99);
    std::vector<uint8_t> mask(n);
    for (size_t i = 0; i < n; ++i) {
        mask[i] = (dist(rng) < selectivity_pct) ? 1 : 0;
    }
    return mask;
}

// 1. Columnar Filter across selectivities: 1%, 10%, 50%, 90%, 99%
void BM_FilterI32_Scalar(benchmark::State& state) {
    const size_t n = 262144;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int32_t> data(n);
    for (size_t i = 0; i < n; ++i) data[i] = static_cast<int32_t>(i);
    auto mask = make_filter_mask(n, sel);
    std::vector<int32_t> out(n + 16);

    for (auto _ : state) {
        size_t cnt = filter_i32_scalar(data.data(), mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_FilterI32_SIMD(benchmark::State& state) {
    const size_t n = 262144;
    const int sel = static_cast<int>(state.range(0));
    std::vector<int32_t> data(n);
    for (size_t i = 0; i < n; ++i) data[i] = static_cast<int32_t>(i);
    auto mask = make_filter_mask(n, sel);
    std::vector<int32_t> out(n + 16);

    for (auto _ : state) {
        size_t cnt = filter_i32_simd(data.data(), mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

// 2. Doris-style Selection Vector Generation
void BM_SelectionVector_Scalar(benchmark::State& state) {
    const size_t n = 262144;
    const int sel = static_cast<int>(state.range(0));
    auto mask = make_filter_mask(n, sel);
    std::vector<uint32_t> out(n + 16);

    for (auto _ : state) {
        size_t cnt = build_selection_vector_scalar(mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SelectionVector_SIMD(benchmark::State& state) {
    const size_t n = 262144;
    const int sel = static_cast<int>(state.range(0));
    auto mask = make_filter_mask(n, sel);
    std::vector<uint32_t> out(n + 16);

    for (auto _ : state) {
        size_t cnt = build_selection_vector_simd(mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

// 3. Bit-Unpacking (Parquet / Arrow bpacking: 4, 8, 12, 16 bits)
void BM_BitUnpack_Scalar(benchmark::State& state) {
    const size_t n = 262144;
    const int bw = static_cast<int>(state.range(0));
    std::vector<uint32_t> orig(n), out(n);
    const uint32_t mask = (1u << bw) - 1u;
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>(i * 7 + 3) & mask;
    std::vector<uint8_t> packed((n * static_cast<size_t>(bw) + 7) / 8 + 16, 0);
    bit_pack_u32(orig.data(), n, bw, packed.data());

    for (auto _ : state) {
        bit_unpack_u32_scalar(packed.data(), n, bw, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_BitUnpack_SIMD(benchmark::State& state) {
    const size_t n = 262144;
    const int bw = static_cast<int>(state.range(0));
    std::vector<uint32_t> orig(n), out(n);
    const uint32_t mask = (1u << bw) - 1u;
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>(i * 7 + 3) & mask;
    std::vector<uint8_t> packed((n * static_cast<size_t>(bw) + 7) / 8 + 16, 0);
    bit_pack_u32(orig.data(), n, bw, packed.data());

    for (auto _ : state) {
        bit_unpack_u32_simd(packed.data(), n, bw, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

// 4. Parquet BYTE_STREAM_SPLIT Decode (float32)
void BM_ByteStreamSplitDecode_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<float> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<float>(i) * 0.125f;
    std::vector<uint8_t> encoded(n * 4);
    byte_stream_split_encode_f32_scalar(orig.data(), n, encoded.data());

    for (auto _ : state) {
        byte_stream_split_decode_f32_scalar(encoded.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_ByteStreamSplitDecode_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<float> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<float>(i) * 0.125f;
    std::vector<uint8_t> encoded(n * 4);
    byte_stream_split_encode_f32_scalar(orig.data(), n, encoded.data());

    for (auto _ : state) {
        byte_stream_split_decode_f32_simd(encoded.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

// 5. Parquet DELTA_BINARY_PACKED Decode
void BM_DeltaDecode_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<int32_t> deltas(n, 3);
    std::vector<int32_t> work(n);
    for (auto _ : state) {
        std::copy(deltas.begin(), deltas.end(), work.begin());
        delta_decode_i32_scalar(work.data(), n, 1, 100);
        benchmark::DoNotOptimize(work.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_DeltaDecode_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<int32_t> deltas(n, 3);
    std::vector<int32_t> work(n);
    for (auto _ : state) {
        std::copy(deltas.begin(), deltas.end(), work.begin());
        delta_decode_i32_simd(work.data(), n, 1, 100);
        benchmark::DoNotOptimize(work.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

}  // namespace

BENCHMARK(BM_FilterI32_Scalar)->Arg(1)->Arg(10)->Arg(50)->Arg(90)->Arg(99);
BENCHMARK(BM_FilterI32_SIMD)->Arg(1)->Arg(10)->Arg(50)->Arg(90)->Arg(99);

BENCHMARK(BM_SelectionVector_Scalar)->Arg(1)->Arg(10)->Arg(50)->Arg(90);
BENCHMARK(BM_SelectionVector_SIMD)->Arg(1)->Arg(10)->Arg(50)->Arg(90);

BENCHMARK(BM_BitUnpack_Scalar)->Arg(4)->Arg(8)->Arg(12)->Arg(16);
BENCHMARK(BM_BitUnpack_SIMD)->Arg(4)->Arg(8)->Arg(12)->Arg(16);

BENCHMARK(BM_ByteStreamSplitDecode_Scalar)->Arg(4096)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_SIMD)->Arg(4096)->Arg(65536)->Arg(262144);

BENCHMARK(BM_DeltaDecode_Scalar)->Arg(4096)->Arg(65536)->Arg(262144);
BENCHMARK(BM_DeltaDecode_SIMD)->Arg(4096)->Arg(65536)->Arg(262144);
