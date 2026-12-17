#include <benchmark/benchmark.h>

#include "simd_bench/agg_filter_bitmap_ops.h"
#include "simd_bench/simd_config.h"

#ifdef SIMD_BENCH_HAS_ARROW
#  include <arrow/api.h>
#  include <arrow/compute/api.h>
#  include <arrow/util/bitmap_ops.h>
#endif

#include <cstdint>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

using namespace simd_bench;
using namespace simd_bench::agg_filter_bitmap;

namespace {

#ifdef SIMD_BENCH_HAS_ARROW
void EnsureArrowInitialized() {
    static bool initialized = []() {
        auto st = arrow::compute::Initialize();
        if (!st.ok()) {
            std::cerr << "Arrow compute init warning: " << st.ToString() << std::endl;
        }
        return true;
    }();
    (void)initialized;
}
#endif

// ============================================================================
// Deterministic Data Generators
// ============================================================================

AlignedVector<int64_t> MakeI64Data(size_t n, uint64_t seed = 42) {
    std::mt19937_64 rng(seed);
    std::uniform_int_distribution<int64_t> dist(-100000, 100000);
    AlignedVector<int64_t> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

AlignedVector<double> MakeF64Data(size_t n, uint32_t seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(-1000.0, 1000.0);
    AlignedVector<double> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

AlignedVector<int32_t> MakeUniformI32Data(size_t n, int32_t lo = 0, int32_t hi = 99999, uint32_t seed = 42) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int32_t> dist(lo, hi);
    AlignedVector<int32_t> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

AlignedVector<uint8_t> MakeValidityBytes(size_t n, int null_pct, uint32_t seed = 1337) {
    AlignedVector<uint8_t> valid(n, 1);
    if (null_pct <= 0) return valid;
    if (null_pct >= 100) {
        std::fill(valid.begin(), valid.end(), 0);
        return valid;
    }
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 99);
    for (size_t i = 0; i < n; ++i) {
        valid[i] = (dist(rng) >= null_pct) ? 1 : 0;
    }
    return valid;
}

AlignedVector<uint8_t> MakeValidityBitmap(const AlignedVector<uint8_t>& valid) {
    AlignedVector<uint8_t> bits((valid.size() + 7) / 8, 0);
    bytes_to_bits_simd(valid.data(), valid.size(), bits.data());
    return bits;
}

AlignedVector<uint8_t> MakeRandomBitmapBytes(size_t n_bytes, uint32_t seed = 42) {
    std::mt19937 rng(seed);
    AlignedVector<uint8_t> b(n_bytes);
    for (size_t i = 0; i < n_bytes; ++i) b[i] = static_cast<uint8_t>(rng());
    return b;
}

AlignedVector<uint8_t> MakeDensityBitmap(size_t n_bits, int density_pct, uint32_t seed = 2025) {
    AlignedVector<uint8_t> flags(n_bits, 0);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 99);
    for (size_t i = 0; i < n_bits; ++i) {
        flags[i] = (dist(rng) < density_pct) ? 1 : 0;
    }
    AlignedVector<uint8_t> bits((n_bits + 7) / 8, 0);
    bytes_to_bits_simd(flags.data(), n_bits, bits.data());
    return bits;
}

// Pattern: 0 = sequential, 1 = clustered (64-row runs), 2 = random
AlignedVector<int32_t> MakeGatherIndices(size_t table_size, size_t n_indices, int pattern, uint32_t seed = 99) {
    AlignedVector<int32_t> idx(n_indices);
    if (pattern == 0) {
        for (size_t i = 0; i < n_indices; ++i) {
            idx[i] = static_cast<int32_t>(i % table_size);
        }
    } else if (pattern == 1) {
        constexpr size_t kCluster = 64;
        std::mt19937 rng(seed);
        const size_t max_base = (table_size > kCluster) ? (table_size - kCluster) : 0;
        std::uniform_int_distribution<size_t> dist(0, max_base);
        for (size_t i = 0; i < n_indices; i += kCluster) {
            size_t base = dist(rng);
            for (size_t k = 0; k < kCluster && i + k < n_indices; ++k) {
                idx[i + k] = static_cast<int32_t>(base + k);
            }
        }
    } else {
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int32_t> dist(0, static_cast<int32_t>(table_size - 1));
        for (size_t i = 0; i < n_indices; ++i) {
            idx[i] = dist(rng);
        }
    }
    return idx;
}

const char* PatternLabel(int pattern) {
    switch (pattern) {
        case 0: return "sequential";
        case 1: return "clustered";
        default: return "random";
    }
}

const char* BitmapTierLabel(size_t n_bits) {
    if (n_bits <= 65536) return "8KB_L1";
    if (n_bits <= 524288) return "64KB_L2";
    return "1MB_L3_DRAM";
}

#ifdef SIMD_BENCH_HAS_ARROW
std::shared_ptr<arrow::Array> MakeArrowI64Nullable(const AlignedVector<int64_t>& data,
                                                   const AlignedVector<uint8_t>& valid,
                                                   int null_pct) {
    arrow::Int64Builder builder;
    (void)builder.Reserve(static_cast<int64_t>(data.size()));
    if (null_pct <= 0) {
        for (size_t i = 0; i < data.size(); ++i) builder.UnsafeAppend(data[i]);
    } else {
        for (size_t i = 0; i < data.size(); ++i) {
            if (valid[i]) builder.UnsafeAppend(data[i]);
            else builder.UnsafeAppendNull();
        }
    }
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeArrowF64Nullable(const AlignedVector<double>& data,
                                                   const AlignedVector<uint8_t>& valid,
                                                   int null_pct) {
    arrow::DoubleBuilder builder;
    (void)builder.Reserve(static_cast<int64_t>(data.size()));
    if (null_pct <= 0) {
        for (size_t i = 0; i < data.size(); ++i) builder.UnsafeAppend(data[i]);
    } else {
        for (size_t i = 0; i < data.size(); ++i) {
            if (valid[i]) builder.UnsafeAppend(data[i]);
            else builder.UnsafeAppendNull();
        }
    }
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeArrowI32(const AlignedVector<int32_t>& data) {
    arrow::Int32Builder builder;
    (void)builder.Reserve(static_cast<int64_t>(data.size()));
    for (size_t i = 0; i < data.size(); ++i) builder.UnsafeAppend(data[i]);
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeArrowI64(const AlignedVector<int64_t>& data) {
    arrow::Int64Builder builder;
    (void)builder.Reserve(static_cast<int64_t>(data.size()));
    for (size_t i = 0; i < data.size(); ++i) builder.UnsafeAppend(data[i]);
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeArrowBoolFromMask(const AlignedVector<uint8_t>& mask) {
    arrow::BooleanBuilder builder;
    (void)builder.Reserve(static_cast<int64_t>(mask.size()));
    for (size_t i = 0; i < mask.size(); ++i) builder.UnsafeAppend(mask[i] != 0);
    return builder.Finish().ValueOrDie();
}
#endif

// ============================================================================
// Category 1: Simple Aggregation with NULLs (sum, minmax, count, avg)
// Args: {n, null_pct}
// ============================================================================

void ApplyAggFullArgs(benchmark::internal::Benchmark* b) {
    b->Args({65536, 0})->Args({65536, 10})->Args({65536, 50})
     ->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
}

void ApplyAggCompactArgs(benchmark::internal::Benchmark* b) {
    b->Args({65536, 10})
     ->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
}

// --- 1.1 Sum Int64 ---
void BM_AggNull_SumI64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = sum_null_i64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_SumI64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = sum_null_i64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_SumI64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = sum_null_i64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_SumI64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowI64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::Sum(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// --- 1.2 Sum Float64 ---
void BM_AggNull_SumF64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = sum_null_f64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_SumF64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = sum_null_f64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_SumF64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = sum_null_f64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_SumF64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowF64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::Sum(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// --- 1.3 MinMax Int64 ---
void BM_AggNull_MinMaxI64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = minmax_null_i64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_MinMaxI64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = minmax_null_i64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_MinMaxI64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = minmax_null_i64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_MinMaxI64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowI64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::MinMax(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// --- 1.4 MinMax Float64 ---
void BM_AggNull_MinMaxF64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = minmax_null_f64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_MinMaxF64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = minmax_null_f64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_MinMaxF64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = minmax_null_f64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_MinMaxF64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowF64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::MinMax(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// --- 1.5 Count ---
void BM_AggNull_Count_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        size_t cnt = count_null_scalar(valid.data(), n);
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_Count_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        size_t cnt = count_null_clickhouse_simd(valid.data(), n);
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_Count_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        size_t cnt = count_null_doris_bitmap(bits.data(), n);
        benchmark::DoNotOptimize(cnt);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_Count_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowI64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        // Reset cached null_count so Arrow executes its real CountSetBits bitmap scan when nullable
        arr->data()->SetNullCount(arrow::kUnknownNullCount);
        auto r = arrow::compute::Count(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// --- 1.6 Avg (Mean) Int64 & Float64 ---
void BM_AggNull_AvgI64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = avg_null_i64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_AvgI64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = avg_null_i64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_AvgI64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = avg_null_i64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_AvgI64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeI64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowI64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::Mean(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

void BM_AggNull_AvgF64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = avg_null_f64_scalar(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_AvgF64_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    for (auto _ : state) {
        auto r = avg_null_f64_clickhouse_simd(data.data(), valid.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

void BM_AggNull_AvgF64_DorisBitmap(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto bits = MakeValidityBitmap(valid);
    for (auto _ : state) {
        auto r = avg_null_f64_doris_bitmap(data.data(), bits.data(), n);
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_AggNull_AvgF64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int null_pct = static_cast<int>(state.range(1));
    auto data = MakeF64Data(n);
    auto valid = MakeValidityBytes(n, null_pct);
    auto arr = MakeArrowF64Nullable(data, valid, null_pct);
    for (auto _ : state) {
        auto r = arrow::compute::Mean(arr).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
    state.SetLabel("null=" + std::to_string(null_pct) + "%");
}
#endif

// ============================================================================
// Category 2: Filter, Take/Gather & SelectionVector
// ============================================================================

// --- 2.1 Filter (int32 > th, sizes 65536 & 1048576, selectivities 1%, 10%, 50%, 90%) ---
void ApplyFilterArgs(benchmark::internal::Benchmark* b) {
    b->Args({65536, 10})->Args({65536, 50})
     ->Args({1048576, 1})->Args({1048576, 10})->Args({1048576, 50})->Args({1048576, 90});
}

void BM_FilterPredI32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int sel_pct = static_cast<int>(state.range(1));
    auto data = MakeUniformI32Data(n, 0, 99999);
    const int32_t th = 100000 - sel_pct * 1000 - 1;
    AlignedVector<uint8_t> mask(n);
    for (size_t i = 0; i < n; ++i) mask[i] = (data[i] > th) ? 1 : 0;
    AlignedVector<int32_t> out(n);

    for (auto _ : state) {
        size_t cnt = filter_i32_scalar(data.data(), mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

void BM_FilterPredI32_ClickHouse(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int sel_pct = static_cast<int>(state.range(1));
    auto data = MakeUniformI32Data(n, 0, 99999);
    const int32_t th = 100000 - sel_pct * 1000 - 1;
    AlignedVector<uint8_t> mask(n);
    for (size_t i = 0; i < n; ++i) mask[i] = (data[i] > th) ? 1 : 0;
    AlignedVector<int32_t> out(n);

    for (auto _ : state) {
        size_t cnt = filter_i32_clickhouse(data.data(), mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

void BM_FilterPredI32_DorisLUT(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int sel_pct = static_cast<int>(state.range(1));
    auto data = MakeUniformI32Data(n, 0, 99999);
    const int32_t th = 100000 - sel_pct * 1000 - 1;
    AlignedVector<uint8_t> mask(n);
    for (size_t i = 0; i < n; ++i) mask[i] = (data[i] > th) ? 1 : 0;
    AlignedVector<int32_t> out(n);

    for (auto _ : state) {
        size_t cnt = filter_i32_doris_lut(data.data(), mask.data(), n, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

void BM_FilterPredI32_FusedDorisLUT(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int sel_pct = static_cast<int>(state.range(1));
    auto data = MakeUniformI32Data(n, 0, 99999);
    const int32_t th = 100000 - sel_pct * 1000 - 1;
    AlignedVector<int32_t> out(n);

    for (auto _ : state) {
        size_t cnt = filter_gt_i32_doris_lut(data.data(), n, th, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
    state.SetLabel("fused_gt sel=" + std::to_string(sel_pct) + "%");
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_FilterPredI32_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const int sel_pct = static_cast<int>(state.range(1));
    auto data = MakeUniformI32Data(n, 0, 99999);
    const int32_t th = 100000 - sel_pct * 1000 - 1;
    AlignedVector<uint8_t> mask(n);
    for (size_t i = 0; i < n; ++i) mask[i] = (data[i] > th) ? 1 : 0;
    auto arr = MakeArrowI32(data);
    auto bool_mask = MakeArrowBoolFromMask(mask);

    for (auto _ : state) {
        auto r = arrow::compute::Filter(arr, bool_mask).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}
#endif

// --- 2.2 Take / Gather (int32 & int64, table 65536 [L2/L3] & 4194304 [DRAM], 65536 indices) ---
constexpr size_t kTakeNumIndices = 65536;

void ApplyTakeArgs(benchmark::internal::Benchmark* b) {
    // {table_size, pattern: 0=sequential, 1=clustered, 2=random}
    b->Args({65536, 0})->Args({65536, 1})->Args({65536, 2})
     ->Args({4194304, 0})->Args({4194304, 1})->Args({4194304, 2});
}

void BM_TakeGatherI32_Scalar(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeUniformI32Data(table_size, -1000000, 1000000);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int32_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i32_scalar(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int32_t) * 3)));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

void BM_TakeGatherI32_Prefetch(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeUniformI32Data(table_size, -1000000, 1000000);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int32_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i32_prefetch(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int32_t) * 3)));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

void BM_TakeGatherI32_GatherSIMD(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeUniformI32Data(table_size, -1000000, 1000000);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int32_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i32_gather_simd(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int32_t) * 3)));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_TakeGatherI32_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeUniformI32Data(table_size, -1000000, 1000000);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    auto table_arr = MakeArrowI32(table);
    auto idx_arr = MakeArrowI32(indices);
    const auto opts = arrow::compute::TakeOptions::NoBoundsCheck();

    for (auto _ : state) {
        auto r = arrow::compute::Take(table_arr, idx_arr, opts).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int32_t) * 3)));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}
#endif

void BM_TakeGatherI64_Scalar(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeI64Data(table_size);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int64_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i64_scalar(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int64_t) * 2 + sizeof(int32_t))));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

void BM_TakeGatherI64_Prefetch(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeI64Data(table_size);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int64_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i64_prefetch(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int64_t) * 2 + sizeof(int32_t))));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

void BM_TakeGatherI64_GatherSIMD(benchmark::State& state) {
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeI64Data(table_size);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    AlignedVector<int64_t> out(kTakeNumIndices);

    for (auto _ : state) {
        take_i64_gather_simd(table.data(), indices.data(), kTakeNumIndices, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int64_t) * 2 + sizeof(int32_t))));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_TakeGatherI64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t table_size = static_cast<size_t>(state.range(0));
    const int pattern = static_cast<int>(state.range(1));
    auto table = MakeI64Data(table_size);
    auto indices = MakeGatherIndices(table_size, kTakeNumIndices, pattern);
    auto table_arr = MakeArrowI64(table);
    auto idx_arr = MakeArrowI32(indices);
    const auto opts = arrow::compute::TakeOptions::NoBoundsCheck();

    for (auto _ : state) {
        auto r = arrow::compute::Take(table_arr, idx_arr, opts).ValueOrDie();
        benchmark::DoNotOptimize(r);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kTakeNumIndices * (sizeof(int64_t) * 2 + sizeof(int32_t))));
    state.SetLabel(std::string(table_size <= 65536 ? "L2_L3_" : "DRAM_") + PatternLabel(pattern));
}
#endif

// --- 2.3 SelectionVector (uint8_t filter -> uint32_t indices, selectivities 1%, 10%, 50%, 90%) ---
constexpr size_t kSelVecN = 1048576;

void BM_SelVec_Scalar(benchmark::State& state) {
    const int sel_pct = static_cast<int>(state.range(0));
    auto mask = MakeValidityBytes(kSelVecN, 100 - sel_pct, 777);
    AlignedVector<uint32_t> out(kSelVecN);

    for (auto _ : state) {
        size_t cnt = selection_vector_scalar(mask.data(), kSelVecN, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

void BM_SelVec_DorisLUT(benchmark::State& state) {
    const int sel_pct = static_cast<int>(state.range(0));
    auto mask = MakeValidityBytes(kSelVecN, 100 - sel_pct, 777);
    AlignedVector<uint32_t> out(kSelVecN);

    for (auto _ : state) {
        size_t cnt = selection_vector_doris_lut(mask.data(), kSelVecN, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

void BM_SelVec_Tzcnt(benchmark::State& state) {
    const int sel_pct = static_cast<int>(state.range(0));
    auto mask = MakeValidityBytes(kSelVecN, 100 - sel_pct, 777);
    AlignedVector<uint32_t> out(kSelVecN);

    for (auto _ : state) {
        size_t cnt = selection_vector_tzcnt(mask.data(), kSelVecN, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kSelVecN));
    state.SetLabel("sel=" + std::to_string(sel_pct) + "%");
}

// ============================================================================
// Category 3: Bitmap Operations (AND/OR, popcount, bit<->byte, bit->index)
// Sizes: 65536 bits (8 KB, L1), 524288 bits (64 KB, L2), 8388608 bits (1 MB, L3/DRAM)
// ============================================================================

void ApplyBitmapSizeArgs(benchmark::internal::Benchmark* b) {
    b->Arg(65536)->Arg(524288)->Arg(8388608);
}

// --- 3.1 Bitmap AND ---
void BM_BitmapOps_And_Scalar(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bitmap_and_scalar(a.data(), b.data(), out.data(), n_bytes);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_And_SIMD(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bitmap_and_simd(a.data(), b.data(), out.data(), n_bytes);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_BitmapOps_And_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        arrow::internal::BitmapAnd(a.data(), 0, b.data(), 0, static_cast<int64_t>(n_bits), 0, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}
#endif

// --- 3.2 Bitmap OR ---
void BM_BitmapOps_Or_Scalar(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bitmap_or_scalar(a.data(), b.data(), out.data(), n_bytes);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_Or_SIMD(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bitmap_or_simd(a.data(), b.data(), out.data(), n_bytes);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_BitmapOps_Or_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto a = MakeRandomBitmapBytes(n_bytes, 42);
    auto b = MakeRandomBitmapBytes(n_bytes, 99);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        arrow::internal::BitmapOr(a.data(), 0, b.data(), 0, static_cast<int64_t>(n_bits), 0, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(3 * n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}
#endif

// --- 3.3 Popcount ---
void BM_BitmapOps_Popcount_ScalarLUT(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto data = MakeRandomBitmapBytes(n_bytes, 42);
    for (auto _ : state) {
        size_t c = popcount_scalar_lut(data.data(), n_bytes);
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_Popcount_HwU64(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto data = MakeRandomBitmapBytes(n_bytes, 42);
    for (auto _ : state) {
        size_t c = popcount_hw_u64(data.data(), n_bytes);
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_Popcount_SIMD(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto data = MakeRandomBitmapBytes(n_bytes, 42);
    for (auto _ : state) {
        size_t c = popcount_simd(data.data(), n_bytes);
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_BitmapOps_Popcount_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto data = MakeRandomBitmapBytes(n_bytes, 42);
    for (auto _ : state) {
        int64_t c = arrow::internal::CountSetBits(data.data(), 0, static_cast<int64_t>(n_bits));
        benchmark::DoNotOptimize(c);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}
#endif

// --- 3.4 bytes_to_bits & bits_to_bytes ---
void BM_BitmapOps_BytesToBits_Scalar(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto flags = MakeValidityBytes(n_bits, 50, 42);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bytes_to_bits_scalar(flags.data(), n_bits, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits + n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_BytesToBits_SIMD(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto flags = MakeValidityBytes(n_bits, 50, 42);
    AlignedVector<uint8_t> out(n_bytes);
    for (auto _ : state) {
        bytes_to_bits_simd(flags.data(), n_bits, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits + n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_BitsToBytes_Scalar(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto bits = MakeRandomBitmapBytes(n_bytes, 42);
    AlignedVector<uint8_t> out(n_bits);
    for (auto _ : state) {
        bits_to_bytes_scalar(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits + n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

void BM_BitmapOps_BitsToBytes_SIMD(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const size_t n_bytes = n_bits / 8;
    auto bits = MakeRandomBitmapBytes(n_bytes, 42);
    AlignedVector<uint8_t> out(n_bits);
    for (auto _ : state) {
        bits_to_bytes_simd(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits + n_bytes));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetLabel(BitmapTierLabel(n_bits));
}

// --- 3.5 bits_to_indexes (bit -> index expansion, densities 1%, 10%, 50%) ---
void ApplyBitsToIdxArgs(benchmark::internal::Benchmark* b) {
    b->Args({524288, 1})->Args({524288, 10})->Args({524288, 50})
     ->Args({8388608, 10});
}

void BM_BitmapOps_BitsToIndexes_Scalar(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const int density = static_cast<int>(state.range(1));
    auto bits = MakeDensityBitmap(n_bits, density);
    AlignedVector<uint32_t> out(n_bits);
    for (auto _ : state) {
        size_t cnt = bits_to_indexes_scalar(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits / 8));
    state.SetLabel(std::string(BitmapTierLabel(n_bits)) + " density=" + std::to_string(density) + "%");
}

void BM_BitmapOps_BitsToIndexes_Tzcnt(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const int density = static_cast<int>(state.range(1));
    auto bits = MakeDensityBitmap(n_bits, density);
    AlignedVector<uint32_t> out(n_bits);
    for (auto _ : state) {
        size_t cnt = bits_to_indexes_tzcnt(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits / 8));
    state.SetLabel(std::string(BitmapTierLabel(n_bits)) + " density=" + std::to_string(density) + "%");
}

void BM_BitmapOps_BitsToIndexes_SimdLut(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const int density = static_cast<int>(state.range(1));
    auto bits = MakeDensityBitmap(n_bits, density);
    AlignedVector<uint32_t> out(n_bits);
    for (auto _ : state) {
        size_t cnt = bits_to_indexes_simd(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits / 8));
    state.SetLabel(std::string(BitmapTierLabel(n_bits)) + " density=" + std::to_string(density) + "%");
}

void BM_BitmapOps_BitsToIndexes_Bmi2(benchmark::State& state) {
    const size_t n_bits = static_cast<size_t>(state.range(0));
    const int density = static_cast<int>(state.range(1));
    auto bits = MakeDensityBitmap(n_bits, density);
    AlignedVector<uint32_t> out(n_bits);
    for (auto _ : state) {
        size_t cnt = bits_to_indexes_bmi2(bits.data(), n_bits, out.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n_bits / 8));
    state.SetLabel(std::string(BitmapTierLabel(n_bits)) + " density=" + std::to_string(density) + "%");
}

}  // namespace

// ============================================================================
// Benchmark Registrations
// ============================================================================

// Category 1: Simple Aggregation with NULLs
BENCHMARK(BM_AggNull_SumI64_Scalar)->Apply(ApplyAggFullArgs);
BENCHMARK(BM_AggNull_SumI64_ClickHouse)->Apply(ApplyAggFullArgs);
BENCHMARK(BM_AggNull_SumI64_DorisBitmap)->Apply(ApplyAggFullArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_SumI64_Arrow)->Apply(ApplyAggFullArgs);
#endif

BENCHMARK(BM_AggNull_SumF64_Scalar)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_SumF64_ClickHouse)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_SumF64_DorisBitmap)->Apply(ApplyAggCompactArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_SumF64_Arrow)->Apply(ApplyAggCompactArgs);
#endif

BENCHMARK(BM_AggNull_MinMaxI64_Scalar)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_MinMaxI64_ClickHouse)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_MinMaxI64_DorisBitmap)->Apply(ApplyAggCompactArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_MinMaxI64_Arrow)->Apply(ApplyAggCompactArgs);
#endif

BENCHMARK(BM_AggNull_MinMaxF64_Scalar)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_MinMaxF64_ClickHouse)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_MinMaxF64_DorisBitmap)->Apply(ApplyAggCompactArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_MinMaxF64_Arrow)->Apply(ApplyAggCompactArgs);
#endif

BENCHMARK(BM_AggNull_Count_Scalar)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_Count_ClickHouse)->Apply(ApplyAggCompactArgs);
BENCHMARK(BM_AggNull_Count_DorisBitmap)->Apply(ApplyAggCompactArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_Count_Arrow)->Apply(ApplyAggCompactArgs);
#endif

BENCHMARK(BM_AggNull_AvgI64_Scalar)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
BENCHMARK(BM_AggNull_AvgI64_ClickHouse)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
BENCHMARK(BM_AggNull_AvgI64_DorisBitmap)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_AvgI64_Arrow)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
#endif

BENCHMARK(BM_AggNull_AvgF64_Scalar)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
BENCHMARK(BM_AggNull_AvgF64_ClickHouse)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
BENCHMARK(BM_AggNull_AvgF64_DorisBitmap)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_AggNull_AvgF64_Arrow)->Args({1048576, 0})->Args({1048576, 10})->Args({1048576, 50});
#endif

// Category 2: Filter, Take/Gather & SelectionVector
BENCHMARK(BM_FilterPredI32_Scalar)->Apply(ApplyFilterArgs);
BENCHMARK(BM_FilterPredI32_ClickHouse)->Apply(ApplyFilterArgs);
BENCHMARK(BM_FilterPredI32_DorisLUT)->Apply(ApplyFilterArgs);
BENCHMARK(BM_FilterPredI32_FusedDorisLUT)->Args({1048576, 1})->Args({1048576, 10})->Args({1048576, 50})->Args({1048576, 90});
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_FilterPredI32_Arrow)->Apply(ApplyFilterArgs);
#endif

BENCHMARK(BM_TakeGatherI32_Scalar)->Apply(ApplyTakeArgs);
BENCHMARK(BM_TakeGatherI32_Prefetch)->Apply(ApplyTakeArgs);
BENCHMARK(BM_TakeGatherI32_GatherSIMD)->Apply(ApplyTakeArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_TakeGatherI32_Arrow)->Apply(ApplyTakeArgs);
#endif

BENCHMARK(BM_TakeGatherI64_Scalar)->Apply(ApplyTakeArgs);
BENCHMARK(BM_TakeGatherI64_Prefetch)->Apply(ApplyTakeArgs);
BENCHMARK(BM_TakeGatherI64_GatherSIMD)->Apply(ApplyTakeArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_TakeGatherI64_Arrow)->Apply(ApplyTakeArgs);
#endif

BENCHMARK(BM_SelVec_Scalar)->Arg(1)->Arg(10)->Arg(50)->Arg(90);
BENCHMARK(BM_SelVec_DorisLUT)->Arg(1)->Arg(10)->Arg(50)->Arg(90);
BENCHMARK(BM_SelVec_Tzcnt)->Arg(1)->Arg(10)->Arg(50)->Arg(90);

// Category 3: Bitmap Operations
BENCHMARK(BM_BitmapOps_And_Scalar)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_And_SIMD)->Apply(ApplyBitmapSizeArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_BitmapOps_And_Arrow)->Apply(ApplyBitmapSizeArgs);
#endif

BENCHMARK(BM_BitmapOps_Or_Scalar)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_Or_SIMD)->Apply(ApplyBitmapSizeArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_BitmapOps_Or_Arrow)->Apply(ApplyBitmapSizeArgs);
#endif

BENCHMARK(BM_BitmapOps_Popcount_ScalarLUT)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_Popcount_HwU64)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_Popcount_SIMD)->Apply(ApplyBitmapSizeArgs);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_BitmapOps_Popcount_Arrow)->Apply(ApplyBitmapSizeArgs);
#endif

BENCHMARK(BM_BitmapOps_BytesToBits_Scalar)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_BytesToBits_SIMD)->Apply(ApplyBitmapSizeArgs);

BENCHMARK(BM_BitmapOps_BitsToBytes_Scalar)->Apply(ApplyBitmapSizeArgs);
BENCHMARK(BM_BitmapOps_BitsToBytes_SIMD)->Apply(ApplyBitmapSizeArgs);

BENCHMARK(BM_BitmapOps_BitsToIndexes_Scalar)->Apply(ApplyBitsToIdxArgs);
BENCHMARK(BM_BitmapOps_BitsToIndexes_Tzcnt)->Apply(ApplyBitsToIdxArgs);
BENCHMARK(BM_BitmapOps_BitsToIndexes_SimdLut)->Apply(ApplyBitsToIdxArgs);
BENCHMARK(BM_BitmapOps_BitsToIndexes_Bmi2)->Apply(ApplyBitsToIdxArgs);
