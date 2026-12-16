#include <benchmark/benchmark.h>
#include "simd_bench/hash_ops.h"
#include "simd_bench/simd_config.h"

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
#  include "simd_bench/xxh3_variants.h"
#endif

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
#  include "highwayhash/highwayhash_target.h"
#  include "highwayhash/instruction_sets.h"
#  include "highwayhash/sip_hash.h"
#endif

#ifdef SIMD_BENCH_HAS_ARROW
#  include <arrow/util/cpu_info.h>
#  include <arrow/util/hashing.h>
#endif

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
#  include "simd_bench/arrow_hashing32.h"
#endif

#include <cstdint>
#include <cstring>
#include <random>
#include <vector>

namespace {

std::vector<uint8_t> make_payload(size_t n, uint32_t seed = 2026) {
    std::mt19937 rng(seed);
    std::vector<uint8_t> buf(n + 64, 0);
    for (size_t i = 0; i < n; ++i) {
        buf[i] = static_cast<uint8_t>(rng() & 0xFF);
    }
    return buf;
}

struct VarLenBatch {
    std::vector<uint32_t> offsets;
    std::vector<uint8_t> data;
    size_t num_keys = 0;
    size_t total_bytes = 0;
};

VarLenBatch make_varlen_batch(size_t num_keys, size_t min_len, size_t max_len, uint32_t seed = 1337) {
    std::mt19937 rng(seed);
    std::uniform_int_distribution<size_t> len_dist(min_len, max_len);

    VarLenBatch b;
    b.num_keys = num_keys;
    b.offsets.resize(num_keys + 1);
    size_t total = 0;
    for (size_t i = 0; i < num_keys; ++i) {
        b.offsets[i] = static_cast<uint32_t>(total);
        total += len_dist(rng);
    }
    b.offsets[num_keys] = static_cast<uint32_t>(total);
    b.total_bytes = total;
    b.data.resize(total + 64, 0);
    for (size_t i = 0; i < total; ++i) {
        b.data[i] = static_cast<uint8_t>(rng() & 0xFF);
    }
    return b;
}

// ============================================================================
// PART A: Single-Buffer Hashing across sizes (16B .. 1MB)
//         Compares XXH32/XXH64/XXH3 (Scalar/SSE2/AVX2/NEON),
//         SipHash-2-4, HighwayHash (Portable/SSE4.1/AVX2/NEON),
//         Arrow ComputeStringHash, and Hardware CRC32C.
// ============================================================================

void BM_HashLib_CRC32C_HW(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::hash_ops::hash_bytes_crc32_hw(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("hw_scalar_crc32c");
}

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
void BM_HashLib_XXH32(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint32_t h = simd_bench::xxh3_bench::xxh32(buf.data(), n, 0);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("scalar");
}

void BM_HashLib_XXH64(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::xxh3_bench::xxh64(buf.data(), n, 0);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("scalar");
}

void BM_HashLib_XXH3_64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::xxh3_bench::xxh3_64_scalar(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_SCALAR");
}

void BM_HashLib_XXH3_128_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        auto h = simd_bench::xxh3_bench::xxh3_128_scalar(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_SCALAR");
}

#  ifdef SIMD_BENCH_HAS_XXH3_SSE2
void BM_HashLib_XXH3_64_SSE2(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::xxh3_bench::xxh3_64_sse2(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_SSE2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
void BM_HashLib_XXH3_64_AVX2(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::xxh3_bench::xxh3_64_avx2(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_AVX2");
}

void BM_HashLib_XXH3_128_AVX2(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        auto h = simd_bench::xxh3_bench::xxh3_128_avx2(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_XXH3_NEON
void BM_HashLib_XXH3_64_NEON(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = simd_bench::xxh3_bench::xxh3_64_neon(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_NEON");
}

void BM_HashLib_XXH3_128_NEON(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        auto h = simd_bench::xxh3_bench::xxh3_128_neon(buf.data(), n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("XXH_NEON");
}
#  endif
#endif  // SIMD_BENCH_HAS_XXH3_MULTI_ISA

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
static const highwayhash::HHKey kHHKey HH_ALIGNAS(32) = {
    0x0706050403020100ULL, 0x0F0E0D0C0B0A0908ULL,
    0x1716151413121110ULL, 0x1F1E1D1C1B1A1918ULL
};
static const highwayhash::SipHashState::Key kSipKey HH_ALIGNAS(16) = {
    0x0706050403020100ULL, 0x0F0E0D0C0B0A0908ULL
};

void BM_HashLib_SipHash24_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    for (auto _ : state) {
        uint64_t h = highwayhash::SipHash(kSipKey, ptr, n);
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("SipHash-2-4");
}

void BM_HashLib_HighwayHash64_Portable(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_Portable> hasher;
    for (auto _ : state) {
        highwayhash::HHResult64 res = 0;
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("Portable");
}

void BM_HashLib_HighwayHash256_Portable(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_Portable> hasher;
    for (auto _ : state) {
        highwayhash::HHResult256 res{};
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("Portable");
}

#  ifdef SIMD_BENCH_HAS_HH_SSE41
void BM_HashLib_HighwayHash64_SSE41(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_SSE41> hasher;
    for (auto _ : state) {
        highwayhash::HHResult64 res = 0;
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("SSE4.1");
}
#  endif

#  ifdef SIMD_BENCH_HAS_HH_AVX2
void BM_HashLib_HighwayHash64_AVX2(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_AVX2> hasher;
    for (auto _ : state) {
        highwayhash::HHResult64 res = 0;
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("AVX2");
}

void BM_HashLib_HighwayHash256_AVX2(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_AVX2> hasher;
    for (auto _ : state) {
        highwayhash::HHResult256 res{};
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_HH_NEON
void BM_HashLib_HighwayHash64_NEON(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_NEON> hasher;
    for (auto _ : state) {
        highwayhash::HHResult64 res = 0;
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("NEON");
}

void BM_HashLib_HighwayHash256_NEON(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    highwayhash::HighwayHash<HH_TARGET_NEON> hasher;
    for (auto _ : state) {
        highwayhash::HHResult256 res{};
        hasher(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("NEON");
}
#  endif

void BM_HashLib_HighwayHash64_Dispatch(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    const char* ptr = reinterpret_cast<const char*>(buf.data());
    for (auto _ : state) {
        highwayhash::HHResult64 res = 0;
        highwayhash::InstructionSets::Run<highwayhash::HighwayHash>(kHHKey, ptr, n, &res);
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("runtime_dispatch");
}
#endif  // SIMD_BENCH_HAS_HIGHWAYHASH

#ifdef SIMD_BENCH_HAS_ARROW
void BM_HashLib_Arrow_ComputeStringHash(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto buf = make_payload(n);
    for (auto _ : state) {
        uint64_t h = arrow::internal::ComputeStringHash<0>(buf.data(), static_cast<int64_t>(n));
        benchmark::DoNotOptimize(h);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("arrow_util_hashing");
}
#endif

// ============================================================================
// PART B: Batch Column Key Hashing (Fixed-Length Keys, 65536 keys)
//         Directly tests Apache Arrow Compute Hashing32 (Scalar vs AVX2 8-lane)
//         & Hashing64 (scalar-only, AVX2 lacks 64x64 vpmullq) vs XXH3 & HighwayHash
// ============================================================================
static constexpr size_t kBatchKeys = 65536;

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
void BM_BatchFixed_Arrow_Hashing32_Scalar(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint32_t> hashes(kBatchKeys);
    std::vector<uint32_t> temp(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing32::HashFixed(
            /*hardware_flags=*/0, /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), key_len,
            keys.data(), hashes.data(), temp.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("flags=0");
}

void BM_BatchFixed_Arrow_Hashing32_SIMD(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    const int64_t hw_flags = arrow::internal::CpuInfo::GetInstance()->hardware_flags();
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint32_t> hashes(kBatchKeys);
    std::vector<uint32_t> temp(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing32::HashFixed(
            hw_flags, /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), key_len,
            keys.data(), hashes.data(), temp.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel((hw_flags & arrow::internal::CpuInfo::AVX2) ? "AVX2" : "scalar");
}

void BM_BatchFixed_Arrow_Hashing64_Scalar(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing64::HashFixed(
            /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), key_len,
            keys.data(), hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("scalar_only");
}
#endif  // SIMD_BENCH_HAS_ARROW_HASHING32

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
void BM_BatchFixed_XXH3_64_Scalar(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_fixed_xxh3_64_scalar(keys.data(), key_len, kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("XXH_SCALAR");
}

#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
void BM_BatchFixed_XXH3_64_AVX2(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_fixed_xxh3_64_avx2(keys.data(), key_len, kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("XXH_AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_XXH3_NEON
void BM_BatchFixed_XXH3_64_NEON(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_fixed_xxh3_64_neon(keys.data(), key_len, kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("XXH_NEON");
}
#  endif
#endif  // SIMD_BENCH_HAS_XXH3_MULTI_ISA

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
void BM_BatchFixed_HighwayHash64_Portable(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_Portable> hasher;
    const char* base = reinterpret_cast<const char*>(keys.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            hasher(kHHKey, base + i * key_len, key_len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("Portable");
}

#  ifdef SIMD_BENCH_HAS_HH_AVX2
void BM_BatchFixed_HighwayHash64_AVX2(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_AVX2> hasher;
    const char* base = reinterpret_cast<const char*>(keys.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            hasher(kHHKey, base + i * key_len, key_len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_HH_NEON
void BM_BatchFixed_HighwayHash64_NEON(benchmark::State& state) {
    const size_t key_len = static_cast<size_t>(state.range(0));
    auto keys = make_payload(kBatchKeys * key_len, 101);
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_NEON> hasher;
    const char* base = reinterpret_cast<const char*>(keys.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            hasher(kHHKey, base + i * key_len, key_len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys * key_len));
    state.SetLabel("NEON");
}
#  endif
#endif

// ============================================================================
// PART C: Batch Column Key Hashing (Variable-Length Binary/String Keys)
//         Arg0 = min_len, Arg1 = max_len (e.g. {8,32} avg 20B; {32,96} avg 64B)
// ============================================================================
#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
void BM_BatchVarLen_Arrow_Hashing32_Scalar(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint32_t> hashes(kBatchKeys);
    std::vector<uint32_t> temp(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing32::HashVarLen(
            /*hardware_flags=*/0, /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), batch.offsets.data(),
            batch.data.data(), hashes.data(), temp.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("flags=0");
}

void BM_BatchVarLen_Arrow_Hashing32_SIMD(benchmark::State& state) {
    const int64_t hw_flags = arrow::internal::CpuInfo::GetInstance()->hardware_flags();
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint32_t> hashes(kBatchKeys);
    std::vector<uint32_t> temp(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing32::HashVarLen(
            hw_flags, /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), batch.offsets.data(),
            batch.data.data(), hashes.data(), temp.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel((hw_flags & arrow::internal::CpuInfo::AVX2) ? "AVX2" : "scalar");
}

void BM_BatchVarLen_Arrow_Hashing64_Scalar(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        arrow::compute::Hashing64::HashVarLen(
            /*combine_hashes=*/false,
            static_cast<uint32_t>(kBatchKeys), batch.offsets.data(),
            batch.data.data(), hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("scalar_only");
}
#endif

#ifdef SIMD_BENCH_HAS_ARROW
void BM_BatchVarLen_Arrow_ComputeStringHash(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            uint32_t s = batch.offsets[i];
            uint32_t len = batch.offsets[i + 1] - s;
            hashes[i] = arrow::internal::ComputeStringHash<0>(batch.data.data() + s, static_cast<int64_t>(len));
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("arrow_util");
}
#endif

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
void BM_BatchVarLen_XXH3_64_Scalar(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_varlen_xxh3_64_scalar(batch.offsets.data(), batch.data.data(), kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("XXH_SCALAR");
}

#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
void BM_BatchVarLen_XXH3_64_AVX2(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_varlen_xxh3_64_avx2(batch.offsets.data(), batch.data.data(), kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("XXH_AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_XXH3_NEON
void BM_BatchVarLen_XXH3_64_NEON(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    for (auto _ : state) {
        simd_bench::xxh3_bench::batch_varlen_xxh3_64_neon(batch.offsets.data(), batch.data.data(), kBatchKeys, hashes.data());
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("XXH_NEON");
}
#  endif
#endif

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
void BM_BatchVarLen_HighwayHash64_Portable(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_Portable> hasher;
    const char* base = reinterpret_cast<const char*>(batch.data.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            uint32_t s = batch.offsets[i];
            uint32_t len = batch.offsets[i + 1] - s;
            hasher(kHHKey, base + s, len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("Portable");
}

#  ifdef SIMD_BENCH_HAS_HH_AVX2
void BM_BatchVarLen_HighwayHash64_AVX2(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_AVX2> hasher;
    const char* base = reinterpret_cast<const char*>(batch.data.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            uint32_t s = batch.offsets[i];
            uint32_t len = batch.offsets[i + 1] - s;
            hasher(kHHKey, base + s, len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("AVX2");
}
#  endif

#  ifdef SIMD_BENCH_HAS_HH_NEON
void BM_BatchVarLen_HighwayHash64_NEON(benchmark::State& state) {
    auto batch = make_varlen_batch(kBatchKeys, static_cast<size_t>(state.range(0)), static_cast<size_t>(state.range(1)));
    std::vector<uint64_t> hashes(kBatchKeys);
    highwayhash::HighwayHash<HH_TARGET_NEON> hasher;
    const char* base = reinterpret_cast<const char*>(batch.data.data());
    for (auto _ : state) {
        for (size_t i = 0; i < kBatchKeys; ++i) {
            uint32_t s = batch.offsets[i];
            uint32_t len = batch.offsets[i + 1] - s;
            hasher(kHHKey, base + s, len, &hashes[i]);
        }
        benchmark::DoNotOptimize(hashes.data());
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(kBatchKeys));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(batch.total_bytes));
    state.SetLabel("NEON");
}
#  endif
#endif

}  // namespace

// --- Part A: Single-buffer size sweep ---
#define HASH_BUF_SIZES ->Arg(16)->Arg(64)->Arg(256)->Arg(1024)->Arg(4096)->Arg(65536)->Arg(1048576)

BENCHMARK(BM_HashLib_CRC32C_HW) HASH_BUF_SIZES;

#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
BENCHMARK(BM_HashLib_XXH32) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_XXH64) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_XXH3_64_Scalar) HASH_BUF_SIZES;
#  ifdef SIMD_BENCH_HAS_XXH3_SSE2
BENCHMARK(BM_HashLib_XXH3_64_SSE2) HASH_BUF_SIZES;
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
BENCHMARK(BM_HashLib_XXH3_64_AVX2) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_XXH3_128_Scalar)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_HashLib_XXH3_128_AVX2)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_NEON
BENCHMARK(BM_HashLib_XXH3_64_NEON) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_XXH3_128_Scalar)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_HashLib_XXH3_128_NEON)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
#  endif
#endif

#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
BENCHMARK(BM_HashLib_SipHash24_Scalar) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_HighwayHash64_Portable) HASH_BUF_SIZES;
#  ifdef SIMD_BENCH_HAS_HH_SSE41
BENCHMARK(BM_HashLib_HighwayHash64_SSE41) HASH_BUF_SIZES;
#  endif
#  ifdef SIMD_BENCH_HAS_HH_AVX2
BENCHMARK(BM_HashLib_HighwayHash64_AVX2) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_HighwayHash256_Portable)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_HashLib_HighwayHash256_AVX2)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
#  endif
#  ifdef SIMD_BENCH_HAS_HH_NEON
BENCHMARK(BM_HashLib_HighwayHash64_NEON) HASH_BUF_SIZES;
BENCHMARK(BM_HashLib_HighwayHash256_Portable)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_HashLib_HighwayHash256_NEON)->Arg(256)->Arg(4096)->Arg(65536)->Arg(1048576);
#  endif
BENCHMARK(BM_HashLib_HighwayHash64_Dispatch)->Arg(64)->Arg(4096)->Arg(65536);
#endif

#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_HashLib_Arrow_ComputeStringHash) HASH_BUF_SIZES;
#endif

// --- Part B: Batch fixed-length column key hashing (65536 keys) ---
#define BATCH_KEY_SIZES ->Arg(8)->Arg(16)->Arg(24)->Arg(32)->Arg(64)->Arg(512)

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
BENCHMARK(BM_BatchFixed_Arrow_Hashing32_Scalar) BATCH_KEY_SIZES;
BENCHMARK(BM_BatchFixed_Arrow_Hashing32_SIMD) BATCH_KEY_SIZES;
BENCHMARK(BM_BatchFixed_Arrow_Hashing64_Scalar) BATCH_KEY_SIZES;
#endif
#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
BENCHMARK(BM_BatchFixed_XXH3_64_Scalar) BATCH_KEY_SIZES;
#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
BENCHMARK(BM_BatchFixed_XXH3_64_AVX2) BATCH_KEY_SIZES;
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_NEON
BENCHMARK(BM_BatchFixed_XXH3_64_NEON) BATCH_KEY_SIZES;
#  endif
#endif
#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
BENCHMARK(BM_BatchFixed_HighwayHash64_Portable) BATCH_KEY_SIZES;
#  ifdef SIMD_BENCH_HAS_HH_AVX2
BENCHMARK(BM_BatchFixed_HighwayHash64_AVX2) BATCH_KEY_SIZES;
#  endif
#  ifdef SIMD_BENCH_HAS_HH_NEON
BENCHMARK(BM_BatchFixed_HighwayHash64_NEON) BATCH_KEY_SIZES;
#  endif
#endif

// --- Part C: Batch variable-length string/binary key hashing (65536 keys) ---
#define VARLEN_RANGES ->Args({8, 32})->Args({32, 96})->Args({64, 256})

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32
BENCHMARK(BM_BatchVarLen_Arrow_Hashing32_Scalar) VARLEN_RANGES;
BENCHMARK(BM_BatchVarLen_Arrow_Hashing32_SIMD) VARLEN_RANGES;
BENCHMARK(BM_BatchVarLen_Arrow_Hashing64_Scalar) VARLEN_RANGES;
#endif
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_BatchVarLen_Arrow_ComputeStringHash) VARLEN_RANGES;
#endif
#ifdef SIMD_BENCH_HAS_XXH3_MULTI_ISA
BENCHMARK(BM_BatchVarLen_XXH3_64_Scalar) VARLEN_RANGES;
#  ifdef SIMD_BENCH_HAS_XXH3_AVX2
BENCHMARK(BM_BatchVarLen_XXH3_64_AVX2) VARLEN_RANGES;
#  endif
#  ifdef SIMD_BENCH_HAS_XXH3_NEON
BENCHMARK(BM_BatchVarLen_XXH3_64_NEON) VARLEN_RANGES;
#  endif
#endif
#ifdef SIMD_BENCH_HAS_HIGHWAYHASH
BENCHMARK(BM_BatchVarLen_HighwayHash64_Portable) VARLEN_RANGES;
#  ifdef SIMD_BENCH_HAS_HH_AVX2
BENCHMARK(BM_BatchVarLen_HighwayHash64_AVX2) VARLEN_RANGES;
#  endif
#  ifdef SIMD_BENCH_HAS_HH_NEON
BENCHMARK(BM_BatchVarLen_HighwayHash64_NEON) VARLEN_RANGES;
#  endif
#endif
