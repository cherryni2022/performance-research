#include <benchmark/benchmark.h>
#include "simd_bench/simd_config.h"
#include "simd_bench/sort_vector_ops.h"

#ifdef SIMD_BENCH_HAS_HWY_VQSORT
#  include <hwy/contrib/sort/vqsort.h>
#endif

#ifdef SIMD_BENCH_HAS_ROARING
#  include <roaring/roaring.hh>
#endif

#ifdef SIMD_BENCH_HAS_SIMSIMD
#  include <simsimd/simsimd.h>
#endif

#include <algorithm>
#include <cstdint>
#include <cstring>
#include <numeric>
#include <random>
#include <string>
#include <vector>

using namespace simd_bench;
using namespace simd_bench::sort_vector;

namespace {

// ============================================================================
// Deterministic Synthetic Dataset Generators
// ============================================================================

enum SortDist : int {
    kDistRandom         = 0,
    kDistNearlySorted   = 1,
    kDistManyDuplicates = 2,
};

const char* sort_dist_label(int dist) {
    switch (dist) {
        case kDistRandom:         return "random";
        case kDistNearlySorted:   return "nearly_sorted";
        case kDistManyDuplicates: return "many_duplicates";
        default:                  return "unknown";
    }
}

template <typename T>
AlignedVector<T> make_sort_data(size_t n, int dist_kind, uint32_t seed = 42) {
    AlignedVector<T> v(n);
    std::mt19937_64 rng(seed);
    if (dist_kind == kDistRandom) {
        if constexpr (std::is_same_v<T, int32_t>) {
            std::uniform_int_distribution<int32_t> d(-1000000000, 1000000000);
            for (size_t i = 0; i < n; ++i) v[i] = d(rng);
        } else if constexpr (std::is_same_v<T, int64_t>) {
            std::uniform_int_distribution<int64_t> d(-1000000000000000LL, 1000000000000000LL);
            for (size_t i = 0; i < n; ++i) v[i] = d(rng);
        } else {
            std::uniform_real_distribution<float> d(-100000.0f, 100000.0f);
            for (size_t i = 0; i < n; ++i) v[i] = d(rng);
        }
    } else if (dist_kind == kDistNearlySorted) {
        for (size_t i = 0; i < n; ++i) {
            if constexpr (std::is_floating_point_v<T>) {
                v[i] = static_cast<T>(i) * static_cast<T>(0.5);
            } else {
                v[i] = static_cast<T>(i);
            }
        }
        // Perform 5% local swaps within window +/-32
        const size_t swaps = n / 20;
        std::uniform_int_distribution<size_t> pos_dist(0, n > 1 ? n - 1 : 0);
        std::uniform_int_distribution<int> off_dist(-32, 32);
        for (size_t s = 0; s < swaps && n > 1; ++s) {
            size_t idx = pos_dist(rng);
            int delta = off_dist(rng);
            size_t j = (delta < 0 && static_cast<size_t>(-delta) > idx)
                           ? 0
                           : std::min(n - 1, static_cast<size_t>(static_cast<int64_t>(idx) + delta));
            std::swap(v[idx], v[j]);
        }
    } else {
        // Many duplicates: 16 distinct keys (low-cardinality OLAP ORDER BY)
        std::uniform_int_distribution<int> d(0, 15);
        for (size_t i = 0; i < n; ++i) {
            v[i] = static_cast<T>(d(rng));
        }
    }
    return v;
}

struct MergePair {
    AlignedVector<int32_t> a;
    AlignedVector<int32_t> b;
};

MergePair make_merge_pair(size_t total_n) {
    const size_t na = total_n / 2;
    const size_t nb = total_n - na;
    MergePair p;
    p.a = make_sort_data<int32_t>(na, kDistRandom, 101);
    p.b = make_sort_data<int32_t>(nb, kDistRandom, 202);
    std::sort(p.a.begin(), p.a.end());
    std::sort(p.b.begin(), p.b.end());
    return p;
}

enum IntersectScenario : int {
    kIntersectBalancedDense  = 0,  // 65536 ∩ 65536 (50% overlap)
    kIntersectBalancedSparse = 1,  // 65536 ∩ 65536 (5% overlap)
    kIntersectSkewed         = 2,  // 1024 ∩ 262144 (1:256 ratio)
};

const char* intersect_scenario_label(int scenario) {
    switch (scenario) {
        case kIntersectBalancedDense:  return "65536x65536_dense_50pct";
        case kIntersectBalancedSparse: return "65536x65536_sparse_5pct";
        case kIntersectSkewed:         return "1024x262144_skewed_1to256";
        default:                       return "unknown";
    }
}

struct IntersectPair {
    AlignedVector<uint32_t> a;
    AlignedVector<uint32_t> b;
};

// Generates strictly increasing unique uint32_t arrays with exact cardinality & overlap
IntersectPair make_intersect_pair(int scenario) {
    std::mt19937 rng(2026 + static_cast<uint32_t>(scenario));
    IntersectPair pair;

    size_t na = 0, nb = 0, overlap = 0;
    uint32_t universe = 0;
    if (scenario == kIntersectBalancedDense) {
        na = 65536; nb = 65536; overlap = 32768; universe = 524288;
    } else if (scenario == kIntersectBalancedSparse) {
        na = 65536; nb = 65536; overlap = 3276;  universe = 2097152;
    } else {
        na = 1024;  nb = 262144; overlap = 512;  universe = 4194304;
    }

    const size_t total_unique = na + nb - overlap;
    // Draw total_unique distinct values from [0, universe) via stride + jitter so
    // elements are well-spread (realistic inverted-index / doc-ID lists, not solid runs).
    std::vector<uint32_t> pool;
    pool.reserve(total_unique);
    const double step = static_cast<double>(universe) / static_cast<double>(total_unique);
    std::uniform_real_distribution<double> u01(0.0, 1.0);
    uint32_t prev = 0;
    for (size_t i = 0; i < total_unique; ++i) {
        uint32_t lo = static_cast<uint32_t>(static_cast<double>(i) * step);
        uint32_t hi = static_cast<uint32_t>(static_cast<double>(i + 1) * step);
        uint32_t val = (hi > lo) ? (lo + static_cast<uint32_t>(u01(rng) * static_cast<double>(hi - lo))) : lo;
        if (i > 0 && val <= prev) val = prev + 1;
        pool.push_back(val);
        prev = val;
    }

    // Randomly partition pool into: overlap (both), a_only, b_only
    std::vector<size_t> order(total_unique);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), rng);

    pair.a.reserve(na);
    pair.b.reserve(nb);
    size_t idx = 0;
    for (size_t k = 0; k < overlap; ++k, ++idx) {
        uint32_t val = pool[order[idx]];
        pair.a.push_back(val);
        pair.b.push_back(val);
    }
    for (size_t k = overlap; k < na; ++k, ++idx) {
        pair.a.push_back(pool[order[idx]]);
    }
    for (size_t k = overlap; k < nb; ++k, ++idx) {
        pair.b.push_back(pool[order[idx]]);
    }
    std::sort(pair.a.begin(), pair.a.end());
    std::sort(pair.b.begin(), pair.b.end());
    return pair;
}

AlignedVector<float> make_f32_vec(size_t n, uint32_t seed) {
    std::mt19937 rng(seed);
    std::uniform_real_distribution<float> dist(-1.0f, 1.0f);
    AlignedVector<float> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = dist(rng);
    return v;
}

AlignedVector<int8_t> make_i8_vec(size_t n, uint32_t seed) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<int> dist(-127, 127);
    AlignedVector<int8_t> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = static_cast<int8_t>(dist(rng));
    return v;
}

#ifdef SIMD_BENCH_HAS_SIMSIMD
inline const char* simsimd_backend_label() {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
    return "simsimd_haswell";
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
    return "simsimd_neon";
#  else
    return "simsimd_dispatch";
#  endif
}

inline const char* simsimd_i8_backend_label() {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
    return "simsimd_haswell";
#  elif defined(SIMSIMD_TARGET_NEON_I8) && SIMSIMD_TARGET_NEON_I8
    return "simsimd_neon_i8";
#  else
    return "simsimd_dispatch";
#  endif
}
#endif

// ============================================================================
// Category 7.1: Vectorized Quicksort Benchmarks
// ============================================================================

template <typename T, void (*SortFn)(T*, size_t)>
void run_sort_bench(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const int dist = static_cast<int>(state.range(1));
    auto orig = make_sort_data<T>(n, dist, 42);
    AlignedVector<T> work(n);

    for (auto _ : state) {
        state.PauseTiming();
        std::memcpy(work.data(), orig.data(), n * sizeof(T));
        state.ResumeTiming();

        SortFn(work.data(), n);
        benchmark::DoNotOptimize(work.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(T)));
    state.SetLabel(sort_dist_label(dist));
}

void BM_SortI32_Std(benchmark::State& state)  { run_sort_bench<int32_t, sort_i32_std>(state); }
void BM_SortI32_SIMD(benchmark::State& state) { run_sort_bench<int32_t, sort_i32_simd>(state); }

void BM_SortI64_Std(benchmark::State& state)  { run_sort_bench<int64_t, sort_i64_std>(state); }
void BM_SortI64_SIMD(benchmark::State& state) { run_sort_bench<int64_t, sort_i64_simd>(state); }

void BM_SortF32_Std(benchmark::State& state)  { run_sort_bench<float, sort_f32_std>(state); }
void BM_SortF32_SIMD(benchmark::State& state) { run_sort_bench<float, sort_f32_simd>(state); }

#ifdef SIMD_BENCH_HAS_HWY_VQSORT
void vqsort_i32_wrap(int32_t* p, size_t n) { hwy::VQSort(p, n, hwy::SortAscending()); }
void vqsort_i64_wrap(int64_t* p, size_t n) { hwy::VQSort(p, n, hwy::SortAscending()); }
void vqsort_f32_wrap(float* p, size_t n)   { hwy::VQSort(p, n, hwy::SortAscending()); }

void BM_SortI32_VQSort(benchmark::State& state) { run_sort_bench<int32_t, vqsort_i32_wrap>(state); }
void BM_SortI64_VQSort(benchmark::State& state) { run_sort_bench<int64_t, vqsort_i64_wrap>(state); }
void BM_SortF32_VQSort(benchmark::State& state) { run_sort_bench<float, vqsort_f32_wrap>(state); }
#endif

// ============================================================================
// Category 7.2: Bitonic Merge Network Benchmarks (int32_t)
// ============================================================================

template <void (*MergeFn)(const int32_t*, size_t, const int32_t*, size_t, int32_t*)>
void run_merge_bench(benchmark::State& state) {
    const size_t total_n = static_cast<size_t>(state.range(0));
    auto pair = make_merge_pair(total_n);
    AlignedVector<int32_t> out(total_n);

    for (auto _ : state) {
        MergeFn(pair.a.data(), pair.a.size(), pair.b.data(), pair.b.size(), out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(total_n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(2 * total_n * sizeof(int32_t)));
}

void BM_MergeI32_Std(benchmark::State& state)    { run_merge_bench<merge_i32_std>(state); }
void BM_MergeI32_Scalar(benchmark::State& state) { run_merge_bench<merge_i32_scalar>(state); }
void BM_MergeI32_SIMD(benchmark::State& state)   { run_merge_bench<merge_i32_simd>(state); }

// ============================================================================
// Category 7.3: Sorted Set Intersection Benchmarks (uint32_t)
// ============================================================================

template <size_t (*IntersectFn)(const uint32_t*, size_t, const uint32_t*, size_t, uint32_t*)>
void run_intersect_bench(benchmark::State& state) {
    const int scenario = static_cast<int>(state.range(0));
    auto pair = make_intersect_pair(scenario);
    AlignedVector<uint32_t> out(std::min(pair.a.size(), pair.b.size()));

    size_t last_cnt = 0;
    for (auto _ : state) {
        last_cnt = IntersectFn(pair.a.data(), pair.a.size(), pair.b.data(), pair.b.size(), out.data());
        benchmark::DoNotOptimize(last_cnt);
        benchmark::DoNotOptimize(out.data());
    }
    const size_t total_in = pair.a.size() + pair.b.size();
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(total_in));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(total_in * sizeof(uint32_t)));
    state.SetLabel(intersect_scenario_label(scenario));
}

void BM_IntersectU32_Scalar(benchmark::State& state)        { run_intersect_bench<intersect_u32_scalar>(state); }
void BM_IntersectU32_Galloping(benchmark::State& state)     { run_intersect_bench<intersect_u32_galloping>(state); }
void BM_IntersectU32_SIMD(benchmark::State& state)          { run_intersect_bench<intersect_u32_simd>(state); }
void BM_IntersectU32_SIMDGalloping(benchmark::State& state) { run_intersect_bench<intersect_u32_simd_galloping>(state); }

#ifdef SIMD_BENCH_HAS_ROARING
void BM_IntersectU32_CRoaring(benchmark::State& state) {
    const int scenario = static_cast<int>(state.range(0));
    auto pair = make_intersect_pair(scenario);
    roaring::Roaring ra(pair.a.size(), pair.a.data());
    roaring::Roaring rb(pair.b.size(), pair.b.data());
    ra.runOptimize();
    rb.runOptimize();

    for (auto _ : state) {
        roaring::Roaring res = ra & rb;
        uint64_t card = res.cardinality();
        benchmark::DoNotOptimize(card);
    }
    const size_t total_in = pair.a.size() + pair.b.size();
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(total_in));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(total_in * sizeof(uint32_t)));
    state.SetLabel(std::string("croaring_and_") + intersect_scenario_label(scenario));
}

void BM_IntersectU32_CRoaring_AndCard(benchmark::State& state) {
    const int scenario = static_cast<int>(state.range(0));
    auto pair = make_intersect_pair(scenario);
    roaring::Roaring ra(pair.a.size(), pair.a.data());
    roaring::Roaring rb(pair.b.size(), pair.b.data());
    ra.runOptimize();
    rb.runOptimize();

    for (auto _ : state) {
        uint64_t card = ra.and_cardinality(rb);
        benchmark::DoNotOptimize(card);
    }
    const size_t total_in = pair.a.size() + pair.b.size();
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(total_in));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(total_in * sizeof(uint32_t)));
    state.SetLabel(std::string("croaring_card_") + intersect_scenario_label(scenario));
}
#endif

// ============================================================================
// Category 8: Vector Search Distance Kernels
// ============================================================================

template <float (*DistFn)(const float*, const float*, size_t)>
void run_vec_f32_bench(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    for (auto _ : state) {
        float res = DistFn(a.data(), b.data(), dim);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(2 * dim * sizeof(float)));
}

void BM_VecL2SqF32_Scalar(benchmark::State& state)  { run_vec_f32_bench<l2sq_f32_scalar>(state); }
void BM_VecL2SqF32_Faiss16(benchmark::State& state) { run_vec_f32_bench<l2sq_f32_faiss16>(state); }
void BM_VecL2SqF32_SIMD(benchmark::State& state)    { run_vec_f32_bench<l2sq_f32_simd>(state); }

void BM_VecDotF32_Scalar(benchmark::State& state)   { run_vec_f32_bench<dot_f32_scalar>(state); }
void BM_VecDotF32_Faiss16(benchmark::State& state)  { run_vec_f32_bench<dot_f32_faiss16>(state); }
void BM_VecDotF32_SIMD(benchmark::State& state)     { run_vec_f32_bench<dot_f32_simd>(state); }

void BM_VecCosineF32_Scalar(benchmark::State& state) { run_vec_f32_bench<cosine_dist_f32_scalar>(state); }
void BM_VecCosineF32_SIMD(benchmark::State& state)   { run_vec_f32_bench<cosine_dist_f32_simd>(state); }

template <int32_t (*DistFn)(const int8_t*, const int8_t*, size_t)>
void run_vec_i8_bench(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_i8_vec(dim, 42);
    auto b = make_i8_vec(dim, 1337);
    for (auto _ : state) {
        int32_t res = DistFn(a.data(), b.data(), dim);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(2 * dim * sizeof(int8_t)));
}

void BM_VecDotI8_Scalar(benchmark::State& state)  { run_vec_i8_bench<dot_i8_scalar>(state); }
void BM_VecDotI8_SIMD(benchmark::State& state)    { run_vec_i8_bench<dot_i8_simd>(state); }
void BM_VecL2SqI8_Scalar(benchmark::State& state) { run_vec_i8_bench<l2sq_i8_scalar>(state); }
void BM_VecL2SqI8_SIMD(benchmark::State& state)   { run_vec_i8_bench<l2sq_i8_simd>(state); }

#ifdef SIMD_BENCH_HAS_SIMSIMD
void BM_VecL2SqF32_SimSIMD_Serial(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
        simsimd_l2sq_f32_serial(a.data(), b.data(), dim, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel("simsimd_serial");
}

void BM_VecL2SqF32_SimSIMD(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
        simsimd_l2sq_f32_haswell(a.data(), b.data(), dim, &res);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
        simsimd_l2sq_f32_neon(a.data(), b.data(), dim, &res);
#  else
        simsimd_l2sq_f32(a.data(), b.data(), dim, &res);
#  endif
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel(simsimd_backend_label());
}

void BM_VecDotF32_SimSIMD_Serial(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
        simsimd_dot_f32_serial(a.data(), b.data(), dim, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel("simsimd_serial");
}

void BM_VecDotF32_SimSIMD(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
        simsimd_dot_f32_haswell(a.data(), b.data(), dim, &res);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
        simsimd_dot_f32_neon(a.data(), b.data(), dim, &res);
#  else
        simsimd_dot_f32(a.data(), b.data(), dim, &res);
#  endif
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel(simsimd_backend_label());
}

void BM_VecCosineF32_SimSIMD_Serial(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
        simsimd_cos_f32_serial(a.data(), b.data(), dim, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel("simsimd_serial");
}

void BM_VecCosineF32_SimSIMD(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_f32_vec(dim, 42);
    auto b = make_f32_vec(dim, 1337);
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
        simsimd_cos_f32_haswell(a.data(), b.data(), dim, &res);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
        simsimd_cos_f32_neon(a.data(), b.data(), dim, &res);
#  else
        simsimd_cos_f32(a.data(), b.data(), dim, &res);
#  endif
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(float)));
    state.SetLabel(simsimd_backend_label());
}

void BM_VecDotI8_SimSIMD_Serial(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_i8_vec(dim, 42);
    auto b = make_i8_vec(dim, 1337);
    const auto* pa = reinterpret_cast<const simsimd_i8_t*>(a.data());
    const auto* pb = reinterpret_cast<const simsimd_i8_t*>(b.data());
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
        simsimd_dot_i8_serial(pa, pb, dim, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(int8_t)));
    state.SetLabel("simsimd_serial");
}

void BM_VecDotI8_SimSIMD(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_i8_vec(dim, 42);
    auto b = make_i8_vec(dim, 1337);
    const auto* pa = reinterpret_cast<const simsimd_i8_t*>(a.data());
    const auto* pb = reinterpret_cast<const simsimd_i8_t*>(b.data());
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
        simsimd_dot_i8_haswell(pa, pb, dim, &res);
#  elif defined(SIMSIMD_TARGET_NEON_I8) && SIMSIMD_TARGET_NEON_I8
        simsimd_dot_i8_neon(pa, pb, dim, &res);
#  else
        simsimd_dot_i8(pa, pb, dim, &res);
#  endif
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(int8_t)));
    state.SetLabel(simsimd_i8_backend_label());
}

void BM_VecL2SqI8_SimSIMD_Serial(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_i8_vec(dim, 42);
    auto b = make_i8_vec(dim, 1337);
    const auto* pa = reinterpret_cast<const simsimd_i8_t*>(a.data());
    const auto* pb = reinterpret_cast<const simsimd_i8_t*>(b.data());
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
        simsimd_l2sq_i8_serial(pa, pb, dim, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(int8_t)));
    state.SetLabel("simsimd_serial");
}

void BM_VecL2SqI8_SimSIMD(benchmark::State& state) {
    const size_t dim = static_cast<size_t>(state.range(0));
    auto a = make_i8_vec(dim, 42);
    auto b = make_i8_vec(dim, 1337);
    const auto* pa = reinterpret_cast<const simsimd_i8_t*>(a.data());
    const auto* pb = reinterpret_cast<const simsimd_i8_t*>(b.data());
    simsimd_distance_t res = 0.0;
    for (auto _ : state) {
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
        simsimd_l2sq_i8_haswell(pa, pb, dim, &res);
#  elif defined(SIMSIMD_TARGET_NEON_I8) && SIMSIMD_TARGET_NEON_I8
        simsimd_l2sq_i8_neon(pa, pb, dim, &res);
#  else
        simsimd_l2sq_i8(pa, pb, dim, &res);
#  endif
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(dim));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(2 * dim * sizeof(int8_t)));
    state.SetLabel(simsimd_i8_backend_label());
}
#endif  // SIMD_BENCH_HAS_SIMSIMD

// ============================================================================
// Category 8.5: 1-to-N Batch Vector Scan (N = 16384 x 768D FP32 = 48 MiB)
// ============================================================================

struct BatchVecFixture {
    static constexpr size_t kNumVecs = 16384;
    static constexpr size_t kDim     = 768;
    AlignedVector<float> query;
    AlignedVector<float> db;

    static const BatchVecFixture& instance() {
        static BatchVecFixture inst = []() {
            BatchVecFixture f;
            f.query = make_f32_vec(kDim, 999);
            f.db    = make_f32_vec(kNumVecs * kDim, 777);
            return f;
        }();
        return inst;
    }
};

template <void (*BatchFn)(const float*, const float*, size_t, size_t, float*)>
void run_batch_scan_bench(benchmark::State& state, const char* label) {
    const auto& fx = BatchVecFixture::instance();
    AlignedVector<float> out(BatchVecFixture::kNumVecs);
    for (auto _ : state) {
        BatchFn(fx.query.data(), fx.db.data(), BatchVecFixture::kNumVecs, BatchVecFixture::kDim, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs * BatchVecFixture::kDim * sizeof(float)));
    state.SetLabel(label);
}

void BM_BatchL2SqF32_Scalar(benchmark::State& state) {
    run_batch_scan_bench<batch_l2sq_f32_scalar>(state, "16384x768D_48MiB_scalar");
}
void BM_BatchL2SqF32_SIMD(benchmark::State& state) {
    run_batch_scan_bench<batch_l2sq_f32_simd>(state, "16384x768D_48MiB_simd");
}
void BM_BatchL2SqF32_SIMD4x(benchmark::State& state) {
    run_batch_scan_bench<batch_l2sq_f32_simd_4x>(state, "16384x768D_48MiB_simd4x_qreuse");
}

void BM_BatchDotF32_Scalar(benchmark::State& state) {
    run_batch_scan_bench<batch_dot_f32_scalar>(state, "16384x768D_48MiB_scalar");
}
void BM_BatchDotF32_SIMD(benchmark::State& state) {
    run_batch_scan_bench<batch_dot_f32_simd>(state, "16384x768D_48MiB_simd");
}
void BM_BatchDotF32_SIMD4x(benchmark::State& state) {
    run_batch_scan_bench<batch_dot_f32_simd_4x>(state, "16384x768D_48MiB_simd4x_qreuse");
}

void BM_BatchCosineF32_Scalar(benchmark::State& state) {
    run_batch_scan_bench<batch_cosine_dist_f32_scalar>(state, "16384x768D_48MiB_scalar");
}
void BM_BatchCosineF32_SIMD(benchmark::State& state) {
    run_batch_scan_bench<batch_cosine_dist_f32_simd>(state, "16384x768D_48MiB_simd");
}

#ifdef SIMD_BENCH_HAS_SIMSIMD
void BM_BatchL2SqF32_SimSIMD(benchmark::State& state) {
    const auto& fx = BatchVecFixture::instance();
    AlignedVector<float> out(BatchVecFixture::kNumVecs);
    for (auto _ : state) {
        const float* q = fx.query.data();
        const float* db = fx.db.data();
        for (size_t v = 0; v < BatchVecFixture::kNumVecs; ++v) {
            simsimd_distance_t d = 0.0;
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
            simsimd_l2sq_f32_haswell(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
            simsimd_l2sq_f32_neon(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  else
            simsimd_l2sq_f32(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  endif
            out[v] = static_cast<float>(d);
        }
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs * BatchVecFixture::kDim * sizeof(float)));
    state.SetLabel(std::string("16384x768D_48MiB_") + simsimd_backend_label());
}

void BM_BatchDotF32_SimSIMD(benchmark::State& state) {
    const auto& fx = BatchVecFixture::instance();
    AlignedVector<float> out(BatchVecFixture::kNumVecs);
    for (auto _ : state) {
        const float* q = fx.query.data();
        const float* db = fx.db.data();
        for (size_t v = 0; v < BatchVecFixture::kNumVecs; ++v) {
            simsimd_distance_t d = 0.0;
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
            simsimd_dot_f32_haswell(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
            simsimd_dot_f32_neon(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  else
            simsimd_dot_f32(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  endif
            out[v] = static_cast<float>(d);
        }
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs * BatchVecFixture::kDim * sizeof(float)));
    state.SetLabel(std::string("16384x768D_48MiB_") + simsimd_backend_label());
}

void BM_BatchCosineF32_SimSIMD(benchmark::State& state) {
    const auto& fx = BatchVecFixture::instance();
    AlignedVector<float> out(BatchVecFixture::kNumVecs);
    for (auto _ : state) {
        const float* q = fx.query.data();
        const float* db = fx.db.data();
        for (size_t v = 0; v < BatchVecFixture::kNumVecs; ++v) {
            simsimd_distance_t d = 0.0;
#  if defined(SIMSIMD_TARGET_HASWELL) && SIMSIMD_TARGET_HASWELL
            simsimd_cos_f32_haswell(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON
            simsimd_cos_f32_neon(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  else
            simsimd_cos_f32(q, db + v * BatchVecFixture::kDim, BatchVecFixture::kDim, &d);
#  endif
            out[v] = static_cast<float>(d);
        }
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(BatchVecFixture::kNumVecs * BatchVecFixture::kDim * sizeof(float)));
    state.SetLabel(std::string("16384x768D_48MiB_") + simsimd_backend_label());
}
#endif  // SIMD_BENCH_HAS_SIMSIMD

// Helpers to register sort parameter matrices cleanly
void apply_sort_i32_args(benchmark::internal::Benchmark* b) {
    for (int64_t n : {4096, 65536, 524288}) {
        b->Args({n, kDistRandom});
    }
    for (int64_t n : {4096, 65536, 524288}) {
        b->Args({n, kDistNearlySorted});
    }
    for (int64_t n : {4096, 65536, 524288}) {
        b->Args({n, kDistManyDuplicates});
    }
}

void apply_sort_typed_args(benchmark::internal::Benchmark* b) {
    for (int64_t n : {4096, 65536, 524288}) {
        b->Args({n, kDistRandom});
    }
    b->Args({65536, kDistNearlySorted});
    b->Args({65536, kDistManyDuplicates});
}

}  // namespace

// ============================================================================
// Benchmark Registrations
// ============================================================================

// Category 7.1: Vectorized Quicksort
BENCHMARK(BM_SortI32_Std)->Apply(apply_sort_i32_args);
BENCHMARK(BM_SortI32_SIMD)->Apply(apply_sort_i32_args);
#ifdef SIMD_BENCH_HAS_HWY_VQSORT
BENCHMARK(BM_SortI32_VQSort)->Apply(apply_sort_i32_args);
#endif

BENCHMARK(BM_SortI64_Std)->Apply(apply_sort_typed_args);
BENCHMARK(BM_SortI64_SIMD)->Apply(apply_sort_typed_args);
#ifdef SIMD_BENCH_HAS_HWY_VQSORT
BENCHMARK(BM_SortI64_VQSort)->Apply(apply_sort_typed_args);
#endif

BENCHMARK(BM_SortF32_Std)->Apply(apply_sort_typed_args);
BENCHMARK(BM_SortF32_SIMD)->Apply(apply_sort_typed_args);
#ifdef SIMD_BENCH_HAS_HWY_VQSORT
BENCHMARK(BM_SortF32_VQSort)->Apply(apply_sort_typed_args);
#endif

// Category 7.2: Bitonic Merge Network (SIMD Merge)
BENCHMARK(BM_MergeI32_Std)->Arg(4096)->Arg(65536)->Arg(524288);
BENCHMARK(BM_MergeI32_Scalar)->Arg(4096)->Arg(65536)->Arg(524288);
BENCHMARK(BM_MergeI32_SIMD)->Arg(4096)->Arg(65536)->Arg(524288);

// Category 7.3: Sorted Set Intersection
BENCHMARK(BM_IntersectU32_Scalar)->Arg(0)->Arg(1)->Arg(2);
BENCHMARK(BM_IntersectU32_Galloping)->Arg(0)->Arg(1)->Arg(2);
BENCHMARK(BM_IntersectU32_SIMD)->Arg(0)->Arg(1)->Arg(2);
BENCHMARK(BM_IntersectU32_SIMDGalloping)->Arg(0)->Arg(1)->Arg(2);
#ifdef SIMD_BENCH_HAS_ROARING
BENCHMARK(BM_IntersectU32_CRoaring)->Arg(0)->Arg(1)->Arg(2);
BENCHMARK(BM_IntersectU32_CRoaring_AndCard)->Arg(0)->Arg(1)->Arg(2);
#endif

// Category 8: Vector Search Distance Kernels (FP32: 128, 384, 768, 1536)
BENCHMARK(BM_VecL2SqF32_Scalar)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecL2SqF32_Faiss16)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecL2SqF32_SIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_VecL2SqF32_SimSIMD_Serial)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecL2SqF32_SimSIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#endif

BENCHMARK(BM_VecDotF32_Scalar)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecDotF32_Faiss16)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecDotF32_SIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_VecDotF32_SimSIMD_Serial)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecDotF32_SimSIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#endif

BENCHMARK(BM_VecCosineF32_Scalar)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecCosineF32_SIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_VecCosineF32_SimSIMD_Serial)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
BENCHMARK(BM_VecCosineF32_SimSIMD)->Arg(128)->Arg(384)->Arg(768)->Arg(1536);
#endif

// Category 8: Int8 Quantized Dot & L2 Squared (768D)
BENCHMARK(BM_VecDotI8_Scalar)->Arg(768);
BENCHMARK(BM_VecDotI8_SIMD)->Arg(768);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_VecDotI8_SimSIMD_Serial)->Arg(768);
BENCHMARK(BM_VecDotI8_SimSIMD)->Arg(768);
#endif

BENCHMARK(BM_VecL2SqI8_Scalar)->Arg(768);
BENCHMARK(BM_VecL2SqI8_SIMD)->Arg(768);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_VecL2SqI8_SimSIMD_Serial)->Arg(768);
BENCHMARK(BM_VecL2SqI8_SimSIMD)->Arg(768);
#endif

// Category 8: 1-to-N Batch Vector Scan (16384 x 768D FP32 = 48 MiB)
BENCHMARK(BM_BatchL2SqF32_Scalar);
BENCHMARK(BM_BatchL2SqF32_SIMD);
BENCHMARK(BM_BatchL2SqF32_SIMD4x);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_BatchL2SqF32_SimSIMD);
#endif

BENCHMARK(BM_BatchDotF32_Scalar);
BENCHMARK(BM_BatchDotF32_SIMD);
BENCHMARK(BM_BatchDotF32_SIMD4x);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_BatchDotF32_SimSIMD);
#endif

BENCHMARK(BM_BatchCosineF32_Scalar);
BENCHMARK(BM_BatchCosineF32_SIMD);
#ifdef SIMD_BENCH_HAS_SIMSIMD
BENCHMARK(BM_BatchCosineF32_SimSIMD);
#endif
