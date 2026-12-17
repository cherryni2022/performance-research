#include <benchmark/benchmark.h>
#include "simd_bench/hashtable_bloom_ops.h"
#include "simd_bench/simd_config.h"

#include <cstdint>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>

using namespace simd_bench::hashtable_bloom;

namespace {

constexpr size_t kTagMatchGroups = 65536;
constexpr size_t kHashProbeBatch = 65536;
constexpr size_t kBloomBatch = 131072;

// Fast deterministic 64-bit mixer for generating high-entropy keys & hashes in benchmark setup
SIMD_ALWAYS_INLINE uint64_t splitmix64(uint64_t x) {
    x += 0x9e3779b97f4a7c15ULL;
    x = (x ^ (x >> 30)) * 0xbf58476d1ce4e5b9ULL;
    x = (x ^ (x >> 27)) * 0x94d049bb133111ebULL;
    return x ^ (x >> 31);
}

// ============================================================================
// 1. Control Tag Matching Micro-Kernel Benchmarks
// ============================================================================

std::vector<uint8_t> make_swiss_ctrl_groups(size_t num_groups, uint64_t seed = 42) {
    std::mt19937_64 rng(seed);
    std::vector<uint8_t> ctrl(num_groups * 16);
    // ~85% occupied with 7-bit H2 tags [0x00..0x7F], ~15% empty (0x80)
    for (size_t i = 0; i < ctrl.size(); ++i) {
        uint64_t r = rng();
        if ((r % 100) < 15) {
            ctrl[i] = kSwissCtrlEmpty;
        } else {
            ctrl[i] = static_cast<uint8_t>((r >> 8) & 0x7Fu);
        }
    }
    return ctrl;
}

std::vector<uint8_t> make_f14_chunk_headers(size_t num_chunks, uint64_t seed = 142) {
    std::mt19937_64 rng(seed);
    std::vector<uint8_t> headers(num_chunks * 16, 0);
    // Bytes 0..13: ~85% occupied (0x80..0xFF), ~15% empty (0x00); bytes 14..15: metadata/overflow
    for (size_t c = 0; c < num_chunks; ++c) {
        uint8_t occ = 0;
        for (size_t j = 0; j < 14; ++j) {
            uint64_t r = rng();
            if ((r % 100) < 15) {
                headers[c * 16 + j] = 0x00u;
            } else {
                headers[c * 16 + j] = static_cast<uint8_t>(((r >> 8) & 0x7Fu) | kF14TagOccupiedBit);
                ++occ;
            }
        }
        headers[c * 16 + 14] = occ;
        headers[c * 16 + 15] = (occ == 14) ? 1u : 0u;
    }
    return headers;
}

void BM_CtrlTagMatch16_Scalar(benchmark::State& state) {
    const size_t num_groups = static_cast<size_t>(state.range(0));
    auto ctrl = make_swiss_ctrl_groups(num_groups);
    std::vector<uint16_t> out_match(num_groups);
    std::vector<uint16_t> out_empty(num_groups);
    constexpr uint8_t kTargetH2 = 0x3Au;

    for (auto _ : state) {
        size_t hits = match_ctrl_groups_16_scalar(ctrl.data(), num_groups, kTargetH2,
                                                  out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups * 16));
    state.SetLabel("16B-group");
}

void BM_CtrlTagMatch16_SwissSIMD(benchmark::State& state) {
    const size_t num_groups = static_cast<size_t>(state.range(0));
    auto ctrl = make_swiss_ctrl_groups(num_groups);
    std::vector<uint16_t> out_match(num_groups);
    std::vector<uint16_t> out_empty(num_groups);
    constexpr uint8_t kTargetH2 = 0x3Au;

    for (auto _ : state) {
        size_t hits = match_ctrl_groups_16_simd(ctrl.data(), num_groups, kTargetH2,
                                                out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups * 16));
    state.SetLabel("16B-group");
}

void BM_CtrlTagMatch32_AVX2DualGroup(benchmark::State& state) {
    const size_t num_groups = static_cast<size_t>(state.range(0));
    auto ctrl = make_swiss_ctrl_groups(num_groups);
    std::vector<uint16_t> out_match(num_groups);
    std::vector<uint16_t> out_empty(num_groups);
    constexpr uint8_t kTargetH2 = 0x3Au;

    for (auto _ : state) {
        size_t hits = match_ctrl_groups_32_avx2(ctrl.data(), num_groups, kTargetH2,
                                                out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_groups * 16));
    state.SetLabel("32B-dual-group");
}

void BM_F14TagMatch14_Scalar(benchmark::State& state) {
    const size_t num_chunks = static_cast<size_t>(state.range(0));
    auto headers = make_f14_chunk_headers(num_chunks);
    std::vector<uint16_t> out_match(num_chunks);
    std::vector<uint16_t> out_empty(num_chunks);
    constexpr uint8_t kTargetTag = 0xBAu;  // 0x3A | 0x80

    for (auto _ : state) {
        size_t hits = match_f14_chunks_scalar(headers.data(), num_chunks, kTargetTag,
                                              out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks * 16));
    state.SetLabel("14-slot-F14");
}

void BM_F14TagMatch14_SIMD(benchmark::State& state) {
    const size_t num_chunks = static_cast<size_t>(state.range(0));
    auto headers = make_f14_chunk_headers(num_chunks);
    std::vector<uint16_t> out_match(num_chunks);
    std::vector<uint16_t> out_empty(num_chunks);
    constexpr uint8_t kTargetTag = 0xBAu;

    for (auto _ : state) {
        size_t hits = match_f14_chunks_simd(headers.data(), num_chunks, kTargetTag,
                                            out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks * 16));
    state.SetLabel("14-slot-F14");
}

void BM_F14TagMatch14_AVX2DualChunk(benchmark::State& state) {
    const size_t num_chunks = static_cast<size_t>(state.range(0));
    auto headers = make_f14_chunk_headers(num_chunks);
    std::vector<uint16_t> out_match(num_chunks);
    std::vector<uint16_t> out_empty(num_chunks);
    constexpr uint8_t kTargetTag = 0xBAu;

    for (auto _ : state) {
        size_t hits = match_f14_chunks_dual_avx2(headers.data(), num_chunks, kTargetTag,
                                                 out_match.data(), out_empty.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_match.data());
        benchmark::DoNotOptimize(out_empty.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(num_chunks * 16));
    state.SetLabel("14-slot-F14-dual");
}

// ============================================================================
// 2. Hash Table Lookup / Probe Architecture Comparison Benchmarks
//    Args: {table_capacity (4096 | 262144), load_pct (50 | 85), hit_pct (10 | 90)}
// ============================================================================

struct HashTableDataset {
    std::vector<uint64_t> build_keys;
    std::vector<uint64_t> build_vals;
    std::vector<uint64_t> probe_keys;
};

const HashTableDataset& get_ht_dataset(size_t table_cap, int load_pct, int hit_pct) {
    using Key = std::tuple<size_t, int, int>;
    static std::map<Key, HashTableDataset> cache;
    Key k{table_cap, load_pct, hit_pct};
    auto it = cache.find(k);
    if (it != cache.end()) {
        return it->second;
    }

    HashTableDataset ds;
    const size_t num_entries = (table_cap * static_cast<size_t>(load_pct)) / 100;
    ds.build_keys.resize(num_entries);
    ds.build_vals.resize(num_entries);

    // Bijective odd multiplier guarantees all build keys are unique and non-zero
    constexpr uint64_t kOddMul = 0x9e3779b97f4a7c15ULL;
    for (size_t i = 0; i < num_entries; ++i) {
        ds.build_keys[i] = (static_cast<uint64_t>(i) + 1ULL) * kOddMul;
        ds.build_vals[i] = (static_cast<uint64_t>(i) * 17ULL) ^ 0x55AA55AAULL;
    }

    ds.probe_keys.resize(kHashProbeBatch);
    std::mt19937_64 rng(202600ULL + table_cap + static_cast<uint64_t>(load_pct) * 13ULL +
                        static_cast<uint64_t>(hit_pct) * 97ULL);
    for (size_t i = 0; i < kHashProbeBatch; ++i) {
        if (static_cast<int>(rng() % 100) < hit_pct) {
            ds.probe_keys[i] = ds.build_keys[rng() % num_entries];
        } else {
            uint64_t miss_id = static_cast<uint64_t>(num_entries) + 1000000ULL + (rng() % 50000000ULL);
            ds.probe_keys[i] = (miss_id + 1ULL) * kOddMul;
        }
    }

    auto [ins_it, _] = cache.emplace(k, std::move(ds));
    return ins_it->second;
}

template <typename TableType>
void run_ht_probe_benchmark(benchmark::State& state, bool reserve_by_entries = false) {
    const size_t table_cap = static_cast<size_t>(state.range(0));
    const int load_pct = static_cast<int>(state.range(1));
    const int hit_pct = static_cast<int>(state.range(2));

    const auto& ds = get_ht_dataset(table_cap, load_pct, hit_pct);
    const size_t init_arg = reserve_by_entries ? ds.build_keys.size() : table_cap;
    TableType table(init_arg);
    for (size_t i = 0; i < ds.build_keys.size(); ++i) {
        table.insert(ds.build_keys[i], ds.build_vals[i]);
    }

    std::vector<uint64_t> out_vals(ds.probe_keys.size());
    std::vector<uint8_t> out_found(ds.probe_keys.size());

    for (auto _ : state) {
        size_t hits = table.find_batch(ds.probe_keys.data(), ds.probe_keys.size(),
                                       out_vals.data(), out_found.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out_vals.data());
        benchmark::DoNotOptimize(out_found.data());
    }

    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(ds.probe_keys.size()));
    const char* tier = (table_cap <= 4096) ? "L2" : "L3";
    state.SetLabel(std::string(tier) + " load=" + std::to_string(load_pct) +
                   "% hit=" + std::to_string(hit_pct) + "%");
}

void BM_HashTableProbe_StdUnorderedMap(benchmark::State& state) {
    run_ht_probe_benchmark<StdUnorderedMapTable>(state, false);
}

void BM_HashTableProbe_ClickHouseOpenAddr(benchmark::State& state) {
    run_ht_probe_benchmark<ClickHouseHashTable>(state, false);
}

void BM_HashTableProbe_SwissTableSIMD(benchmark::State& state) {
    run_ht_probe_benchmark<SwissHashTable>(state, false);
}

void BM_HashTableProbe_MetaF14Chunk(benchmark::State& state) {
    run_ht_probe_benchmark<F14HashTable>(state, false);
}

#ifdef SIMD_BENCH_HAS_ABSL
void BM_HashTableProbe_AbslFlatHashMap(benchmark::State& state) {
    // absl::flat_hash_map reserve(num_entries) yields exact 4095/262143 buckets for both 50% and 85%
    run_ht_probe_benchmark<AbslFlatHashMapTable>(state, true);
}
#endif

void ApplyHashTableArgs(benchmark::internal::Benchmark* b) {
    for (int64_t cap : {int64_t(4096), int64_t(262144)}) {
        for (int64_t load : {int64_t(50), int64_t(85)}) {
            for (int64_t hit : {int64_t(10), int64_t(90)}) {
                b->Args({cap, load, hit});
            }
        }
    }
}

// ============================================================================
// 3. Bloom Filter Insert & Probe Comparison Benchmarks
//    Sizes: 64 KB (65536 B, ~50K keys, L2) & 4 MB (4194304 B, ~3.2M keys, L3)
//    Batch: 131072 keys; Probe hit rates: 1%, 50%, 100%
// ============================================================================

size_t bloom_build_key_count(size_t filter_bytes) {
    // ~10.48 bits/key: 50,000 keys for 64 KB, 3,200,000 keys for 4 MB
    return (filter_bytes <= 65536) ? 50000 : 3200000;
}

const std::vector<uint64_t>& get_bloom_insert_hashes() {
    static std::vector<uint64_t> hashes = [] {
        std::vector<uint64_t> v(kBloomBatch);
        for (size_t i = 0; i < kBloomBatch; ++i) {
            v[i] = splitmix64(0x123456789ABCDEF0ULL + i);
        }
        return v;
    }();
    return hashes;
}

const std::vector<uint64_t>& get_bloom_build_hashes(size_t filter_bytes) {
    static std::map<size_t, std::vector<uint64_t>> cache;
    auto it = cache.find(filter_bytes);
    if (it != cache.end()) {
        return it->second;
    }
    const size_t n = bloom_build_key_count(filter_bytes);
    std::vector<uint64_t> v(n);
    for (size_t i = 0; i < n; ++i) {
        v[i] = splitmix64(0xCAFEBABE00000000ULL + i);
    }
    auto [ins_it, _] = cache.emplace(filter_bytes, std::move(v));
    return ins_it->second;
}

const std::vector<uint64_t>& get_bloom_probe_hashes(size_t filter_bytes, int hit_pct) {
    static std::map<std::pair<size_t, int>, std::vector<uint64_t>> cache;
    std::pair<size_t, int> key{filter_bytes, hit_pct};
    auto it = cache.find(key);
    if (it != cache.end()) {
        return it->second;
    }
    const auto& build = get_bloom_build_hashes(filter_bytes);
    std::vector<uint64_t> probe(kBloomBatch);
    std::mt19937_64 rng(77777ULL + filter_bytes + static_cast<uint64_t>(hit_pct) * 31ULL);
    for (size_t i = 0; i < kBloomBatch; ++i) {
        if (static_cast<int>(rng() % 100) < hit_pct) {
            probe[i] = build[rng() % build.size()];
        } else {
            probe[i] = splitmix64(0xDEADBEEF00000000ULL + static_cast<uint64_t>(hit_pct) * 1000000ULL + i);
        }
    }
    auto [ins_it, _] = cache.emplace(key, std::move(probe));
    return ins_it->second;
}

std::string bloom_size_label(size_t filter_bytes) {
    return (filter_bytes <= 65536) ? "64KB(L2)" : "4MB(L3)";
}

// --- Batch Insert Benchmarks ---

void BM_BloomInsert_StandardScalarK7(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const auto& hashes = get_bloom_insert_hashes();
    StandardScalarBloomFilter bf(filter_bytes);

    for (auto _ : state) {
        bf.insert_batch_scalar(hashes.data(), hashes.size());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(hashes.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(hashes.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes));
}

void BM_BloomInsert_ParquetSBBF_Scalar(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const auto& hashes = get_bloom_insert_hashes();
    ParquetSplitBlockBloomFilter bf(filter_bytes);

    for (auto _ : state) {
        bf.insert_batch_scalar(hashes.data(), hashes.size());
        benchmark::DoNotOptimize(bf.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(hashes.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(hashes.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes));
}

void BM_BloomInsert_ParquetSBBF_SIMD(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const auto& hashes = get_bloom_insert_hashes();
    ParquetSplitBlockBloomFilter bf(filter_bytes);

    for (auto _ : state) {
        bf.insert_batch_simd(hashes.data(), hashes.size());
        benchmark::DoNotOptimize(bf.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(hashes.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(hashes.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes));
}

void BM_BloomInsert_VeloxDoris_PrefetchUnrolled(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const auto& hashes = get_bloom_insert_hashes();
    ParquetSplitBlockBloomFilter bf(filter_bytes);

    for (auto _ : state) {
        bf.insert_batch_prefetch_unrolled(hashes.data(), hashes.size());
        benchmark::DoNotOptimize(bf.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(hashes.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(hashes.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes));
}

// --- Batch Probe Benchmarks ---

void BM_BloomProbe_StandardScalarK7(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const auto& build = get_bloom_build_hashes(filter_bytes);
    const auto& probe = get_bloom_probe_hashes(filter_bytes, hit_pct);

    StandardScalarBloomFilter bf(filter_bytes);
    bf.insert_batch_scalar(build.data(), build.size());
    std::vector<uint8_t> out(probe.size());

    for (auto _ : state) {
        size_t hits = bf.probe_batch_scalar(probe.data(), probe.size(), out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(probe.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes) + " hit=" + std::to_string(hit_pct) + "%");
}

void BM_BloomProbe_ParquetSBBF_Scalar(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const auto& build = get_bloom_build_hashes(filter_bytes);
    const auto& probe = get_bloom_probe_hashes(filter_bytes, hit_pct);

    ParquetSplitBlockBloomFilter bf(filter_bytes);
    bf.insert_batch_prefetch_unrolled(build.data(), build.size());
    std::vector<uint8_t> out(probe.size());

    for (auto _ : state) {
        size_t hits = bf.probe_batch_scalar(probe.data(), probe.size(), out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(probe.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes) + " hit=" + std::to_string(hit_pct) + "%");
}

void BM_BloomProbe_ParquetSBBF_SIMD(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const auto& build = get_bloom_build_hashes(filter_bytes);
    const auto& probe = get_bloom_probe_hashes(filter_bytes, hit_pct);

    ParquetSplitBlockBloomFilter bf(filter_bytes);
    bf.insert_batch_prefetch_unrolled(build.data(), build.size());
    std::vector<uint8_t> out(probe.size());

    for (auto _ : state) {
        size_t hits = bf.probe_batch_simd(probe.data(), probe.size(), out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(probe.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes) + " hit=" + std::to_string(hit_pct) + "%");
}

void BM_BloomProbe_VeloxDoris_PrefetchUnrolled(benchmark::State& state) {
    const size_t filter_bytes = static_cast<size_t>(state.range(0));
    const int hit_pct = static_cast<int>(state.range(1));
    const auto& build = get_bloom_build_hashes(filter_bytes);
    const auto& probe = get_bloom_probe_hashes(filter_bytes, hit_pct);

    ParquetSplitBlockBloomFilter bf(filter_bytes);
    bf.insert_batch_prefetch_unrolled(build.data(), build.size());
    std::vector<uint8_t> out(probe.size());

    for (auto _ : state) {
        size_t hits = bf.probe_batch_prefetch_unrolled(probe.data(), probe.size(), out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(probe.size()));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(probe.size() * sizeof(uint64_t)));
    state.SetLabel(bloom_size_label(filter_bytes) + " hit=" + std::to_string(hit_pct) + "%");
}

void ApplyBloomProbeArgs(benchmark::internal::Benchmark* b) {
    for (int64_t bytes : {int64_t(65536), int64_t(4194304)}) {
        for (int64_t hit : {int64_t(1), int64_t(50), int64_t(100)}) {
            b->Args({bytes, hit});
        }
    }
}

}  // namespace

// 1. Control Tag Matching Micro-Kernels (65,536 groups / chunks)
BENCHMARK(BM_CtrlTagMatch16_Scalar)->Arg(kTagMatchGroups);
BENCHMARK(BM_CtrlTagMatch16_SwissSIMD)->Arg(kTagMatchGroups);
BENCHMARK(BM_CtrlTagMatch32_AVX2DualGroup)->Arg(kTagMatchGroups);
BENCHMARK(BM_F14TagMatch14_Scalar)->Arg(kTagMatchGroups);
BENCHMARK(BM_F14TagMatch14_SIMD)->Arg(kTagMatchGroups);
BENCHMARK(BM_F14TagMatch14_AVX2DualChunk)->Arg(kTagMatchGroups);

// 2. Hash Table Lookup / Probe Architecture Comparison
BENCHMARK(BM_HashTableProbe_StdUnorderedMap)->Apply(ApplyHashTableArgs);
BENCHMARK(BM_HashTableProbe_ClickHouseOpenAddr)->Apply(ApplyHashTableArgs);
BENCHMARK(BM_HashTableProbe_SwissTableSIMD)->Apply(ApplyHashTableArgs);
BENCHMARK(BM_HashTableProbe_MetaF14Chunk)->Apply(ApplyHashTableArgs);
#ifdef SIMD_BENCH_HAS_ABSL
BENCHMARK(BM_HashTableProbe_AbslFlatHashMap)->Apply(ApplyHashTableArgs);
#endif

// 3. Bloom Filter Batch Insert & Batch Probe Comparison
BENCHMARK(BM_BloomInsert_StandardScalarK7)->Arg(65536)->Arg(4194304);
BENCHMARK(BM_BloomInsert_ParquetSBBF_Scalar)->Arg(65536)->Arg(4194304);
BENCHMARK(BM_BloomInsert_ParquetSBBF_SIMD)->Arg(65536)->Arg(4194304);
BENCHMARK(BM_BloomInsert_VeloxDoris_PrefetchUnrolled)->Arg(65536)->Arg(4194304);

BENCHMARK(BM_BloomProbe_StandardScalarK7)->Apply(ApplyBloomProbeArgs);
BENCHMARK(BM_BloomProbe_ParquetSBBF_Scalar)->Apply(ApplyBloomProbeArgs);
BENCHMARK(BM_BloomProbe_ParquetSBBF_SIMD)->Apply(ApplyBloomProbeArgs);
BENCHMARK(BM_BloomProbe_VeloxDoris_PrefetchUnrolled)->Apply(ApplyBloomProbeArgs);
