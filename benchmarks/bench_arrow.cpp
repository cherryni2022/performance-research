#ifdef SIMD_BENCH_HAS_ARROW

#include <benchmark/benchmark.h>

#include <arrow/api.h>
#include <arrow/compute/api.h>
#include <arrow/util/bitmap_ops.h>
#include <arrow/util/utf8.h>

#ifdef SIMD_BENCH_HAS_ARROW_ACERO
#  include <arrow/acero/exec_plan.h>
#  include <arrow/acero/options.h>
#endif

#include <cstdlib>
#include <iostream>
#include <memory>
#include <random>
#include <string>
#include <vector>

namespace {

void EnsureArrowInitialized() {
    static bool initialized = []() {
        auto st = arrow::compute::Initialize();
        if (!st.ok()) {
            std::cerr << "Arrow compute init warning: " << st.ToString() << std::endl;
        }
        arrow::util::InitializeUTF8();
        return true;
    }();
    (void)initialized;
}

std::shared_ptr<arrow::Array> MakeInt64Array(int64_t n, int64_t mod = 0, uint64_t seed = 42) {
    arrow::Int64Builder builder;
    (void)builder.Reserve(n);
    std::mt19937_64 rng(seed);
    for (int64_t i = 0; i < n; ++i) {
        int64_t v = static_cast<int64_t>(rng() & 0x7FFFFFFFULL);
        if (mod > 0) v %= mod;
        builder.UnsafeAppend(v);
    }
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeInt32Array(int64_t n, int32_t low = -100000, int32_t high = 100000, uint32_t seed = 42) {
    arrow::Int32Builder builder;
    (void)builder.Reserve(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int32_t> dist(low, high);
    for (int64_t i = 0; i < n; ++i) {
        builder.UnsafeAppend(dist(rng));
    }
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeDoubleArray(int64_t n, uint32_t seed = 42) {
    arrow::DoubleBuilder builder;
    (void)builder.Reserve(n);
    std::mt19937 rng(seed);
    std::uniform_real_distribution<double> dist(-100.0, 100.0);
    for (int64_t i = 0; i < n; ++i) {
        builder.UnsafeAppend(dist(rng));
    }
    return builder.Finish().ValueOrDie();
}

std::shared_ptr<arrow::Array> MakeBooleanMask(int64_t n, int selectivity_pct, uint32_t seed = 42) {
    arrow::BooleanBuilder builder;
    (void)builder.Reserve(n);
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(0, 99);
    for (int64_t i = 0; i < n; ++i) {
        builder.UnsafeAppend(dist(rng) < selectivity_pct);
    }
    return builder.Finish().ValueOrDie();
}

// 1. Arrow Sum Int64 (dispatches to aggregate_basic_avx2.cc / SumImplAvx2)
void BM_Arrow_SumInt64(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = state.range(0);
    auto arr = MakeInt64Array(n);
    for (auto _ : state) {
        auto res = arrow::compute::Sum(arr).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(int64_t)));
}

// 2. Arrow MinMax Int32 (dispatches to MinMaxImplAvx2 / AVX512)
void BM_Arrow_MinMaxInt32(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = state.range(0);
    auto arr = MakeInt32Array(n);
    for (auto _ : state) {
        auto res = arrow::compute::MinMax(arr).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(int32_t)));
}

// 3. Arrow Scalar Arithmetic Add Float64
void BM_Arrow_AddFloat64(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = state.range(0);
    auto a = MakeDoubleArray(n, 42);
    auto b = MakeDoubleArray(n, 99);
    for (auto _ : state) {
        auto res = arrow::compute::Add(a, b).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * 3 * n * static_cast<int64_t>(sizeof(double)));
}

// 4. Arrow Compare Greater Int32 (vectorized predicate -> bit-packed BooleanArray)
void BM_Arrow_CompareGtInt32(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = state.range(0);
    auto arr = MakeInt32Array(n);
    auto thresh = arrow::MakeScalar<int32_t>(0);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("greater", {arr, thresh}).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(int32_t)));
}

// 5. Arrow Filter Int32 across selectivities (1%, 50%, 90%)
void BM_Arrow_FilterInt32(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = 262144;
    const int sel = static_cast<int>(state.range(0));
    auto arr = MakeInt32Array(n);
    auto mask = MakeBooleanMask(n, sel);
    for (auto _ : state) {
        auto res = arrow::compute::Filter(arr, mask).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
}

// 6. Arrow DictionaryEncode Int64 (MemoTable hashing)
void BM_Arrow_DictionaryEncodeInt64(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = 262144;
    const int64_t cardinality = state.range(0);
    auto arr = MakeInt64Array(n, cardinality);
    for (auto _ : state) {
        auto res = arrow::compute::DictionaryEncode(arr).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
}

// 7. Arrow Bitmap AND + CountSetBits
void BM_Arrow_BitmapAndCount(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n_bits = state.range(0);
    const int64_t n_bytes = (n_bits + 7) / 8;
    auto buf_a = arrow::AllocateBuffer(n_bytes).ValueOrDie();
    auto buf_b = arrow::AllocateBuffer(n_bytes).ValueOrDie();
    auto buf_out = arrow::AllocateBuffer(n_bytes).ValueOrDie();
    std::mt19937 rng(42);
    for (int64_t i = 0; i < n_bytes; ++i) {
        buf_a->mutable_data()[i] = static_cast<uint8_t>(rng());
        buf_b->mutable_data()[i] = static_cast<uint8_t>(rng());
    }
    for (auto _ : state) {
        arrow::internal::BitmapAnd(buf_a->data(), 0, buf_b->data(), 0, n_bits, 0, buf_out->mutable_data());
        int64_t set_bits = arrow::internal::CountSetBits(buf_out->data(), 0, n_bits);
        benchmark::DoNotOptimize(set_bits);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * 3 * n_bytes);
}

// 8. Arrow UTF-8 Validation (xsimd 16/32-byte ASCII fast-path)
void BM_Arrow_ValidateUTF8(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    std::string text(n, 'A');
    for (size_t i = 0; i < n; ++i) {
        text[i] = static_cast<char>(' ' + (i % 90));
    }
    for (auto _ : state) {
        bool ok = arrow::util::ValidateUTF8(reinterpret_cast<const uint8_t*>(text.data()),
                                            static_cast<int64_t>(text.size()));
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

#ifdef SIMD_BENCH_HAS_ARROW_ACERO
// 9. Arrow Acero HashAggregate (uses SwissTable + Hashing32 AVX2 + KeyCompare AVX2)
void BM_Arrow_Acero_HashAggregate(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t n = 500000;
    const int64_t num_groups = state.range(0);

    auto keys = MakeInt64Array(n, num_groups, 42);
    auto vals = MakeInt64Array(n, 1000, 123);
    auto schema = arrow::schema({arrow::field("key", arrow::int64()), arrow::field("val", arrow::int64())});
    auto table = arrow::Table::Make(schema, {keys, vals});

    for (auto _ : state) {
        arrow::acero::Declaration plan = arrow::acero::Declaration::Sequence({
            {"table_source", arrow::acero::TableSourceNodeOptions(table, 65536)},
            {"aggregate", arrow::acero::AggregateNodeOptions(
                              {arrow::compute::Aggregate("hash_sum", nullptr, "val", "sum_val")},
                              {"key"})}
        });
        auto out = arrow::acero::DeclarationToTable(std::move(plan), /*use_threads=*/false).ValueOrDie();
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
}

// 10. Arrow Acero SwissHashJoin (with vs without BlockedBloomFilter AVX2)
// Arg0 = selectivity_pct (10 vs 100), Arg1 = disable_bloom_filter (0 = enabled, 1 = disabled)
void BM_Arrow_Acero_HashJoin(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t build_n = 100000;
    const int64_t probe_n = 500000;
    const int sel_pct = static_cast<int>(state.range(0));
    const bool disable_bf = (state.range(1) != 0);

    // Build table: unique keys [0, build_n)
    arrow::Int64Builder bk_b, bv_b;
    (void)bk_b.Reserve(build_n);
    (void)bv_b.Reserve(build_n);
    for (int64_t i = 0; i < build_n; ++i) {
        bk_b.UnsafeAppend(i);
        bv_b.UnsafeAppend(i * 3);
    }
    auto build_schema = arrow::schema({arrow::field("b_key", arrow::int64()), arrow::field("b_val", arrow::int64())});
    auto build_table = arrow::Table::Make(build_schema, {bk_b.Finish().ValueOrDie(), bv_b.Finish().ValueOrDie()});

    // Probe table: sel_pct% hit build_table, rest miss
    arrow::Int64Builder pk_b, pv_b;
    (void)pk_b.Reserve(probe_n);
    (void)pv_b.Reserve(probe_n);
    std::mt19937_64 rng(777);
    for (int64_t i = 0; i < probe_n; ++i) {
        int64_t k = (static_cast<int>(i % 100) < sel_pct)
                        ? static_cast<int64_t>(rng() % static_cast<uint64_t>(build_n))
                        : static_cast<int64_t>(build_n + 1000 + (rng() % 10000000ULL));
        pk_b.UnsafeAppend(k);
        pv_b.UnsafeAppend(i);
    }
    auto probe_schema = arrow::schema({arrow::field("p_key", arrow::int64()), arrow::field("p_val", arrow::int64())});
    auto probe_table = arrow::Table::Make(probe_schema, {pk_b.Finish().ValueOrDie(), pv_b.Finish().ValueOrDie()});

    for (auto _ : state) {
        arrow::acero::Declaration left{"table_source", arrow::acero::TableSourceNodeOptions(probe_table, 65536)};
        arrow::acero::Declaration right{"table_source", arrow::acero::TableSourceNodeOptions(build_table, 65536)};
        arrow::acero::HashJoinNodeOptions join_opts(
            arrow::acero::JoinType::INNER,
            {"p_key"},
            {"b_key"},
            arrow::compute::literal(true),
            "_l",
            "_r",
            disable_bf);
        arrow::acero::Declaration join{"hashjoin", {std::move(left), std::move(right)}, std::move(join_opts)};
        auto out = arrow::acero::DeclarationToTable(std::move(join), /*use_threads=*/false).ValueOrDie();
        benchmark::DoNotOptimize(out);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * probe_n);
}
#endif

}  // namespace

BENCHMARK(BM_Arrow_SumInt64)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Arrow_MinMaxInt32)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Arrow_AddFloat64)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Arrow_CompareGtInt32)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Arrow_FilterInt32)->Arg(1)->Arg(50)->Arg(90);
BENCHMARK(BM_Arrow_DictionaryEncodeInt64)->Arg(100)->Arg(10000)->Arg(100000);
BENCHMARK(BM_Arrow_BitmapAndCount)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Arrow_ValidateUTF8)->Arg(4096)->Arg(262144);

#ifdef SIMD_BENCH_HAS_ARROW_ACERO
BENCHMARK(BM_Arrow_Acero_HashAggregate)->Arg(100)->Arg(10000)->Arg(100000);
BENCHMARK(BM_Arrow_Acero_HashJoin)->Args({5, 0})->Args({5, 1})->Args({50, 0})->Args({50, 1});
#endif

#endif  // SIMD_BENCH_HAS_ARROW
