#include <benchmark/benchmark.h>
#include "simd_bench/hash_ops.h"
#include "simd_bench/simd_config.h"

#ifdef SIMD_BENCH_HAS_XXHASH
#  include <xxhash.h>
#endif

#include <random>
#include <vector>

using namespace simd_bench::hash_ops;

namespace {

std::vector<uint64_t> make_u64_keys(size_t n, uint64_t seed = 42) {
    std::mt19937_64 rng(seed);
    std::vector<uint64_t> v(n);
    for (auto& x : v) x = rng();
    return v;
}

std::vector<uint32_t> make_u32_keys(size_t n, uint32_t seed = 42) {
    std::mt19937 rng(seed);
    std::vector<uint32_t> v(n);
    for (auto& x : v) x = rng();
    return v;
}

void BM_BatchHashU64_MurmurScalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto keys = make_u64_keys(n);
    std::vector<uint64_t> hashes(n);
    for (auto _ : state) {
        batch_hash_u64_murmur_scalar(keys.data(), hashes.data(), n);
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint64_t)));
}

void BM_BatchHashU64_CRC32HW(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto keys = make_u64_keys(n);
    std::vector<uint64_t> hashes(n);
    for (auto _ : state) {
        batch_hash_u64_crc32_hw(keys.data(), hashes.data(), n);
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint64_t)));
}

void BM_BatchHashU64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto keys = make_u64_keys(n);
    std::vector<uint64_t> hashes(n);
    for (auto _ : state) {
        batch_hash_u64_simd(keys.data(), hashes.data(), n);
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint64_t)));
}

void BM_BatchHashU32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto keys = make_u32_keys(n);
    std::vector<uint32_t> hashes(n);
    for (auto _ : state) {
        batch_hash_u32_scalar(keys.data(), hashes.data(), n);
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BatchHashU32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto keys = make_u32_keys(n);
    std::vector<uint32_t> hashes(n);
    for (auto _ : state) {
        batch_hash_u32_simd(keys.data(), hashes.data(), n);
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_HashBytes_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> buf(n, 0x7B);
    for (auto _ : state) {
        uint64_t h = hash_bytes_scalar(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HashBytes_CRC32HW(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> buf(n, 0x7B);
    for (auto _ : state) {
        uint64_t h = hash_bytes_crc32_hw(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_HashBytes_SIMDStripe(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> buf(n, 0x7B);
    for (auto _ : state) {
        uint64_t h = hash_bytes_simd_stripe(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

#ifdef SIMD_BENCH_HAS_XXHASH
void BM_HashBytes_XXH3(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<uint8_t> buf(n, 0x7B);
    for (auto _ : state) {
        uint64_t h = XXH3_64bits(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}
#endif

// Blocked Bloom Filter: Arg0 = build keys, Arg1 = hit percentage (1%, 50%, 100%)
void BM_BlockedBloom_Scalar(benchmark::State& state) {
    const size_t build_n = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const size_t probe_n = 262144;

    BlockedBloomFilter bf(build_n, 10.0);
    auto build_hashes = make_u64_keys(build_n, 100);
    bf.insert_batch(build_hashes.data(), build_n);

    std::vector<uint64_t> probe_hashes(probe_n);
    std::mt19937_64 rng(999);
    for (size_t i = 0; i < probe_n; ++i) {
        if (static_cast<int>(i % 100) < hit_pct) {
            probe_hashes[i] = build_hashes[rng() % build_n];
        } else {
            probe_hashes[i] = rng();
        }
    }
    std::vector<uint8_t> out(probe_n);

    for (auto _ : state) {
        size_t hits = bf.find_batch_scalar(probe_hashes.data(), probe_n, out.data());
        benchmark::DoNotOptimize(hits);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

void BM_BlockedBloom_SIMD(benchmark::State& state) {
    const size_t build_n = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const size_t probe_n = 262144;

    BlockedBloomFilter bf(build_n, 10.0);
    auto build_hashes = make_u64_keys(build_n, 100);
    bf.insert_batch(build_hashes.data(), build_n);

    std::vector<uint64_t> probe_hashes(probe_n);
    std::mt19937_64 rng(999);
    for (size_t i = 0; i < probe_n; ++i) {
        if (static_cast<int>(i % 100) < hit_pct) {
            probe_hashes[i] = build_hashes[rng() % build_n];
        } else {
            probe_hashes[i] = rng();
        }
    }
    std::vector<uint8_t> out(probe_n);

    for (auto _ : state) {
        size_t hits = bf.find_batch_simd(probe_hashes.data(), probe_n, out.data());
        benchmark::DoNotOptimize(hits);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe_n));
}

}  // namespace

BENCHMARK(BM_BatchHashU64_MurmurScalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_BatchHashU64_CRC32HW)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_BatchHashU64_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_BatchHashU32_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_BatchHashU32_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);

BENCHMARK(BM_HashBytes_Scalar)->Arg(256)->Arg(4096)->Arg(65536);
BENCHMARK(BM_HashBytes_CRC32HW)->Arg(256)->Arg(4096)->Arg(65536);
BENCHMARK(BM_HashBytes_SIMDStripe)->Arg(256)->Arg(4096)->Arg(65536);
#ifdef SIMD_BENCH_HAS_XXHASH
BENCHMARK(BM_HashBytes_XXH3)->Arg(256)->Arg(4096)->Arg(65536);
#endif

BENCHMARK(BM_BlockedBloom_Scalar)->Args({100000, 1})->Args({100000, 50})->Args({100000, 100});
BENCHMARK(BM_BlockedBloom_SIMD)->Args({100000, 1})->Args({100000, 50})->Args({100000, 100});
