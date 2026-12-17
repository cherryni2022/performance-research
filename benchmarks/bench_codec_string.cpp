#include <benchmark/benchmark.h>
#include "simd_bench/codec_string_ops.h"
#include "simd_bench/simd_config.h"

#ifdef SIMD_BENCH_HAS_ARROW
#  include <arrow/api.h>
#  include <arrow/compute/api.h>
#  include <arrow/util/compression.h>
#endif

#ifdef SIMD_BENCH_HAS_PARQUET
#  include <parquet/encoding.h>
#  include <parquet/types.h>
#endif

#ifdef SIMD_BENCH_HAS_LZ4
#  include <lz4.h>
#endif

#ifdef SIMD_BENCH_HAS_SNAPPY
#  include <snappy.h>
#endif

#ifdef SIMD_BENCH_HAS_RE2
#  include <re2/re2.h>
#endif

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <iostream>
#include <memory>
#include <random>
#include <regex>
#include <string>
#include <vector>

using namespace simd_bench::codec_string;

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

std::shared_ptr<arrow::Array> MakeArrowStringArray(const uint32_t* offsets, const char* data, size_t n) {
    arrow::StringBuilder builder;
    (void)builder.Reserve(static_cast<int64_t>(n));
    (void)builder.ReserveData(static_cast<int64_t>(offsets[n]));
    for (size_t i = 0; i < n; ++i) {
        builder.UnsafeAppend(data + offsets[i], static_cast<int32_t>(offsets[i + 1] - offsets[i]));
    }
    return builder.Finish().ValueOrDie();
}
#endif

// Realistic structured JSON/log columnar payload for LZ4 & Snappy compression benchmarks.
std::string make_compressible_payload(size_t target_bytes) {
    static const char* kRegions[] = {"us-east-1", "eu-west-1", "ap-southeast-1", "us-west-2"};
    static const char* kServices[] = {"auth-svc", "order-api", "billing-worker", "search-gateway"};
    static const char* kLevels[] = {"INFO", "INFO", "INFO", "WARN", "DEBUG", "ERROR"};

    std::string out;
    out.reserve(target_bytes + 512);
    char buf[384];
    size_t i = 0;
    while (out.size() < target_bytes) {
        int n = std::snprintf(
            buf, sizeof(buf),
            "{\"ts\":1734400%05zu,\"svc\":\"%s\",\"region\":\"%s\",\"lvl\":\"%s\","
            "\"req_id\":\"req-%08zu\",\"latency_ms\":%.2f,\"bytes\":%zu,\"ok\":%s}\n",
            i % 90000,
            kServices[i & 3],
            kRegions[(i >> 2) & 3],
            kLevels[i % 6],
            static_cast<size_t>((i * 2654435761ULL) % 10000000ULL),
            static_cast<double>((i * 37) % 2500) / 10.0 + 0.5,
            ((i * 131) % 8192) + 64,
            (i % 10 != 0) ? "true" : "false");
        out.append(buf, static_cast<size_t>(n));
        ++i;
    }
    out.resize(target_bytes);
    return out;
}

// Realistic CSV/log string for String Split benchmarks.
std::string make_csv_payload(size_t target_bytes) {
    static const char* kRegions[] = {"us-east-1", "eu-west-1", "ap-southeast-1", "ap-northeast-1"};
    static const char* kCats[] = {"electronics", "books", "apparel", "grocery"};
    std::string out;
    out.reserve(target_bytes + 256);
    char buf[256];
    size_t i = 0;
    while (out.size() < target_bytes) {
        int n = std::snprintf(
            buf, sizeof(buf),
            "%zu,user_%06zu,%.2f,%zu,%s,%s,shipped,SKU-%06zu\n",
            i + 1,
            (i * 997) % 1000000,
            static_cast<double>((i * 53) % 50000) / 100.0,
            (i % 12) + 1,
            kRegions[i & 3],
            kCats[(i >> 2) & 3],
            i % 100000);
        out.append(buf, static_cast<size_t>(n));
        ++i;
    }
    out.resize(target_bytes);
    return out;
}

// Realistic log/English text haystack for substring search benchmarks.
// Uses realistic character frequencies ('e', 't', 's', etc. ~7-10% each) so 1-char SIMD
// incurs real false-positive checks while 2-char SIMD (ClickHouse PR #46289) and Volnitsky excel.
// Places `needle` near the end so every algorithm scans ~99.95% of bytes fairly.
std::string make_search_haystack(size_t n, const std::string& needle) {
    static const char* kLines[] = {
        "2026-12-17 info [service-alpha] request processed status=200 latency=14ms region=us-east-1 bytes=1024\n",
        "2026-12-17 info [service-beta]  session verified user_id=981273 cache=hit elapsed=3ms shard=07\n",
        "2026-12-17 warn [storage-node]  compaction delayed queue_depth=42 disk_util=78pct node=s-04\n",
        "2026-12-17 info [query-planner] vectorized scan completed rows=65536 selectivity=0.12 mode=avx2\n",
    };
    std::string s;
    s.reserve(n + 128);
    size_t idx = 0;
    while (s.size() < n) {
        s.append(kLines[idx & 3]);
        ++idx;
    }
    s.resize(n);
    if (n >= needle.size() + 32) {
        std::memcpy(s.data() + n - 32, needle.data(), needle.size());
    }
    return s;
}

std::string needle_for_len(int len) {
    if (len == 4) return "eval";
    if (len == 8) return "timeout=";
    return "exception_thrown";
}

struct ColumnarStrings {
    std::vector<uint32_t> offsets;
    std::string data;
};

ColumnarStrings make_like_dataset(size_t n) {
    ColumnarStrings col;
    col.offsets.resize(n + 1, 0);
    col.data.reserve(n * 52);
    static constexpr char kAlpha[] = "abcdefghijklmnopqrstuvwxyz0123456789_-/. ";
    std::mt19937 rng(2026);
    std::uniform_int_distribution<size_t> ch_dist(0, sizeof(kAlpha) - 2);
    std::uniform_int_distribution<size_t> len_dist(32, 64);

    for (size_t i = 0; i < n; ++i) {
        size_t len = len_dist(rng);
        std::string row(len, 'a');
        for (size_t k = 0; k < len; ++k) row[k] = kAlpha[ch_dist(rng)];
        // ~6% hits per pattern
        if (i % 16 == 0) {
            std::memcpy(row.data(), "prefix", 6);
        }
        if (i % 17 == 0) {
            std::memcpy(row.data() + len - 6, "suffix", 6);
        }
        if (i % 15 == 0) {
            std::memcpy(row.data() + len / 2, "needle", 6);
        }
        if (i % 19 == 0) {
            std::memcpy(row.data() + 4, "foo", 3);
            std::memcpy(row.data() + len - 6, "bar", 3);
        } else if (i % 23 == 0) {
            // Decoy: contains "foo" without "bar"
            std::memcpy(row.data() + 4, "foo", 3);
        }
        col.data.append(row);
        col.offsets[i + 1] = static_cast<uint32_t>(col.data.size());
    }
    return col;
}

const char* like_pattern_by_id(int id) {
    switch (id) {
        case 0: return "%needle%";
        case 1: return "prefix%";
        case 2: return "%suffix";
        default: return "%foo%bar%";
    }
}

ColumnarStrings make_regex_log_dataset(size_t n) {
    ColumnarStrings col;
    col.offsets.resize(n + 1, 0);
    col.data.reserve(n * 88);
    static const char* kSvcs[] = {"gateway", "planner", "storage", "compute"};
    char buf[160];
    for (size_t i = 0; i < n; ++i) {
        int len = 0;
        if (i % 20 == 0) {
            // 5% true regex match: ERROR.*timeout=[0-9]+
            len = std::snprintf(
                buf, sizeof(buf),
                "2026-12-17T04:18:%02zuZ ERROR [%s] req=%08zu upstream connection timeout=%zu ms",
                i % 60, kSvcs[i & 3], i * 17 + 1, 100 + (i % 9000));
        } else if (i % 33 == 0) {
            // ~3% anchor hit ("ERROR") that fails regex (no timeout=<digits>)
            len = std::snprintf(
                buf, sizeof(buf),
                "2026-12-17T04:18:%02zuZ ERROR [%s] req=%08zu checksum mismatch on block=%zu",
                i % 60, kSvcs[i & 3], i * 17 + 1, i % 4096);
        } else {
            // ~92% non-ERROR lines (avg ~80B)
            len = std::snprintf(
                buf, sizeof(buf),
                "2026-12-17T04:18:%02zuZ INFO  [%s] req=%08zu query completed rows=%zu elapsed=12ms",
                i % 60, kSvcs[i & 3], i * 17 + 1, (i * 31) % 50000);
        }
        col.data.append(buf, static_cast<size_t>(len));
        col.offsets[i + 1] = static_cast<uint32_t>(col.data.size());
    }
    return col;
}

std::vector<int32_t> make_rle_data(size_t n, int avg_run) {
    std::vector<int32_t> data(n);
    std::mt19937 rng(12345);
    std::uniform_int_distribution<size_t> dist(1, static_cast<size_t>(2 * avg_run - 1));
    size_t pos = 0;
    int32_t val = 1000;
    while (pos < n) {
        size_t len = std::min(dist(rng), n - pos);
        for (size_t k = 0; k < len; ++k) data[pos++] = val;
        val += 7;
    }
    return data;
}

// ============================================================================
// Category 4.1: Bit-Packing (4-bit & 12-bit Encode & Decode)
// ============================================================================

void BM_BitPack4_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<uint32_t>((i * 7 + 3) & 0x0Fu);
    simd_bench::AlignedVector<uint8_t> out((n * 4 + 7) / 8, 0);
    for (auto _ : state) {
        bit_pack_4bit_scalar(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitPack4_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<uint32_t>((i * 7 + 3) & 0x0Fu);
    simd_bench::AlignedVector<uint8_t> out((n * 4 + 7) / 8, 0);
    for (auto _ : state) {
        bit_pack_4bit_simd(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitUnpack4_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>((i * 7 + 3) & 0x0Fu);
    simd_bench::AlignedVector<uint8_t> packed((n * 4 + 7) / 8, 0);
    bit_pack_4bit_simd(orig.data(), n, packed.data());
    for (auto _ : state) {
        bit_unpack_4bit_scalar(packed.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitUnpack4_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>((i * 7 + 3) & 0x0Fu);
    simd_bench::AlignedVector<uint8_t> packed((n * 4 + 7) / 8, 0);
    bit_pack_4bit_simd(orig.data(), n, packed.data());
    for (auto _ : state) {
        bit_unpack_4bit_simd(packed.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitPack12_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<uint32_t>((i * 131 + 17) & 0x0FFFu);
    simd_bench::AlignedVector<uint8_t> out((n * 12 + 7) / 8, 0);
    for (auto _ : state) {
        bit_pack_12bit_scalar(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitPack12_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<uint32_t>((i * 131 + 17) & 0x0FFFu);
    simd_bench::AlignedVector<uint8_t> out((n * 12 + 7) / 8, 0);
    for (auto _ : state) {
        bit_pack_12bit_simd(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitUnpack12_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>((i * 131 + 17) & 0x0FFFu);
    simd_bench::AlignedVector<uint8_t> packed((n * 12 + 7) / 8, 0);
    bit_pack_12bit_simd(orig.data(), n, packed.data());
    for (auto _ : state) {
        bit_unpack_12bit_scalar(packed.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

void BM_BitUnpack12_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<uint32_t> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<uint32_t>((i * 131 + 17) & 0x0FFFu);
    simd_bench::AlignedVector<uint8_t> packed((n * 12 + 7) / 8, 0);
    bit_pack_12bit_simd(orig.data(), n, packed.data());
    for (auto _ : state) {
        bit_unpack_12bit_simd(packed.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(uint32_t)));
}

// ============================================================================
// Category 4.2: ByteStreamSplit (float 4B & double 8B, Encode & Decode)
// ============================================================================

void BM_ByteStreamSplitEncode_F32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<float> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<float>(i) * 0.125f - 10.0f;
    simd_bench::AlignedVector<uint8_t> out(n * sizeof(float));
    for (auto _ : state) {
        byte_stream_split_encode_f32_scalar(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_ByteStreamSplitEncode_F32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<float> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<float>(i) * 0.125f - 10.0f;
    simd_bench::AlignedVector<uint8_t> out(n * sizeof(float));
    for (auto _ : state) {
        byte_stream_split_encode_f32_simd(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_ByteStreamSplitDecode_F32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<float> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<float>(i) * 0.125f - 10.0f;
    simd_bench::AlignedVector<uint8_t> enc(n * sizeof(float));
    byte_stream_split_encode_f32_simd(orig.data(), n, enc.data());
    for (auto _ : state) {
        byte_stream_split_decode_f32_scalar(enc.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_ByteStreamSplitDecode_F32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<float> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<float>(i) * 0.125f - 10.0f;
    simd_bench::AlignedVector<uint8_t> enc(n * sizeof(float));
    byte_stream_split_encode_f32_simd(orig.data(), n, enc.data());
    for (auto _ : state) {
        byte_stream_split_decode_f32_simd(enc.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_ByteStreamSplitEncode_F64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<double> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<double>(i) * 0.375 - 1000.5;
    simd_bench::AlignedVector<uint8_t> out(n * sizeof(double));
    for (auto _ : state) {
        byte_stream_split_encode_f64_scalar(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
}

void BM_ByteStreamSplitEncode_F64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<double> in(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<double>(i) * 0.375 - 1000.5;
    simd_bench::AlignedVector<uint8_t> out(n * sizeof(double));
    for (auto _ : state) {
        byte_stream_split_encode_f64_simd(in.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
}

void BM_ByteStreamSplitDecode_F64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<double> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<double>(i) * 0.375 - 1000.5;
    simd_bench::AlignedVector<uint8_t> enc(n * sizeof(double));
    byte_stream_split_encode_f64_simd(orig.data(), n, enc.data());
    for (auto _ : state) {
        byte_stream_split_decode_f64_scalar(enc.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
}

void BM_ByteStreamSplitDecode_F64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<double> orig(n), out(n);
    for (size_t i = 0; i < n; ++i) orig[i] = static_cast<double>(i) * 0.375 - 1000.5;
    simd_bench::AlignedVector<uint8_t> enc(n * sizeof(double));
    byte_stream_split_encode_f64_simd(orig.data(), n, enc.data());
    for (auto _ : state) {
        byte_stream_split_decode_f64_simd(enc.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(double)));
}

#ifdef SIMD_BENCH_HAS_PARQUET
void BM_ByteStreamSplitEncode_F32_Parquet(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    simd_bench::AlignedVector<float> in(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) in[static_cast<size_t>(i)] = static_cast<float>(i) * 0.125f - 10.0f;
    auto encoder = parquet::MakeTypedEncoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    encoder->Put(in.data(), n);
    (void)encoder->FlushValues();
    for (auto _ : state) {
        encoder->Put(in.data(), n);
        auto buf = encoder->FlushValues();
        benchmark::DoNotOptimize(buf);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n) * 4);
}

void BM_ByteStreamSplitDecode_F32_Parquet(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    simd_bench::AlignedVector<float> in(static_cast<size_t>(n)), out(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) in[static_cast<size_t>(i)] = static_cast<float>(i) * 0.125f - 10.0f;
    auto encoder = parquet::MakeTypedEncoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    encoder->Put(in.data(), n);
    auto encoded = encoder->FlushValues();
    auto decoder = parquet::MakeTypedDecoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    for (auto _ : state) {
        decoder->SetData(n, encoded->data(), static_cast<int>(encoded->size()));
        int dec = decoder->Decode(out.data(), n);
        benchmark::DoNotOptimize(dec);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n) * 4);
}

void BM_ByteStreamSplitEncode_F64_Parquet(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    simd_bench::AlignedVector<double> in(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) in[static_cast<size_t>(i)] = static_cast<double>(i) * 0.375 - 1000.5;
    auto encoder = parquet::MakeTypedEncoder<parquet::DoubleType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    encoder->Put(in.data(), n);
    (void)encoder->FlushValues();
    for (auto _ : state) {
        encoder->Put(in.data(), n);
        auto buf = encoder->FlushValues();
        benchmark::DoNotOptimize(buf);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n) * 8);
}

void BM_ByteStreamSplitDecode_F64_Parquet(benchmark::State& state) {
    const int n = static_cast<int>(state.range(0));
    simd_bench::AlignedVector<double> in(static_cast<size_t>(n)), out(static_cast<size_t>(n));
    for (int i = 0; i < n; ++i) in[static_cast<size_t>(i)] = static_cast<double>(i) * 0.375 - 1000.5;
    auto encoder = parquet::MakeTypedEncoder<parquet::DoubleType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    encoder->Put(in.data(), n);
    auto encoded = encoder->FlushValues();
    auto decoder = parquet::MakeTypedDecoder<parquet::DoubleType>(parquet::Encoding::BYTE_STREAM_SPLIT);
    for (auto _ : state) {
        decoder->SetData(n, encoded->data(), static_cast<int>(encoded->size()));
        int dec = decoder->Decode(out.data(), n);
        benchmark::DoNotOptimize(dec);
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n) * 8);
}
#endif

// ============================================================================
// Category 4.3: Delta Encode & Decode (int32 & int64)
// ============================================================================

void BM_DeltaEncode_I32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int32_t> in(n), out(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<int32_t>(1000 + i * 3);
    for (auto _ : state) {
        delta_encode_i32_scalar(in.data(), out.data(), n, 1000);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_DeltaEncode_I32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int32_t> in(n), out(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<int32_t>(1000 + i * 3);
    for (auto _ : state) {
        delta_encode_i32_simd(in.data(), out.data(), n, 1000);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_DeltaDecode_I32_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int32_t> deltas(n, 3), out(n);
    for (auto _ : state) {
        delta_decode_i32_scalar(deltas.data(), out.data(), n, 1000);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_DeltaDecode_I32_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int32_t> deltas(n, 3), out(n);
    for (auto _ : state) {
        delta_decode_i32_simd(deltas.data(), out.data(), n, 1000);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_DeltaEncode_I64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int64_t> in(n), out(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<int64_t>(1734400000000LL + i * 15);
    for (auto _ : state) {
        delta_encode_i64_scalar(in.data(), out.data(), n, 1734400000000LL);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DeltaEncode_I64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int64_t> in(n), out(n);
    for (size_t i = 0; i < n; ++i) in[i] = static_cast<int64_t>(1734400000000LL + i * 15);
    for (auto _ : state) {
        delta_encode_i64_simd(in.data(), out.data(), n, 1734400000000LL);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DeltaDecode_I64_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int64_t> deltas(n, 15), out(n);
    for (auto _ : state) {
        delta_decode_i64_scalar(deltas.data(), out.data(), n, 1734400000000LL);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DeltaDecode_I64_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    simd_bench::AlignedVector<int64_t> deltas(n, 15), out(n);
    for (auto _ : state) {
        delta_decode_i64_simd(deltas.data(), out.data(), n, 1734400000000LL);
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

// ============================================================================
// Category 4.4: Dictionary Decode (Gather) & Dictionary Encode
// ============================================================================

void BM_DictDecode_I64_Scalar(benchmark::State& state) {
    const size_t dict_size = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937_64 rng(42);
    simd_bench::AlignedVector<int64_t> dict(dict_size), out(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < dict_size; ++i) dict[i] = static_cast<int64_t>(rng());
    for (size_t i = 0; i < n; ++i) codes[i] = static_cast<int32_t>(rng() % dict_size);
    for (auto _ : state) {
        dict_decode_i64_scalar(dict.data(), codes.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DictDecode_I64_SIMD(benchmark::State& state) {
    const size_t dict_size = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937_64 rng(42);
    simd_bench::AlignedVector<int64_t> dict(dict_size), out(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < dict_size; ++i) dict[i] = static_cast<int64_t>(rng());
    for (size_t i = 0; i < n; ++i) codes[i] = static_cast<int32_t>(rng() % dict_size);
    for (auto _ : state) {
        dict_decode_i64_simd(dict.data(), codes.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DictDecode_F32_Scalar(benchmark::State& state) {
    const size_t dict_size = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937 rng(42);
    simd_bench::AlignedVector<float> dict(dict_size), out(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < dict_size; ++i) dict[i] = static_cast<float>(i) * 0.25f;
    for (size_t i = 0; i < n; ++i) codes[i] = static_cast<int32_t>(rng() % dict_size);
    for (auto _ : state) {
        dict_decode_f32_scalar(dict.data(), codes.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

void BM_DictDecode_F32_SIMD(benchmark::State& state) {
    const size_t dict_size = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937 rng(42);
    simd_bench::AlignedVector<float> dict(dict_size), out(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < dict_size; ++i) dict[i] = static_cast<float>(i) * 0.25f;
    for (size_t i = 0; i < n; ++i) codes[i] = static_cast<int32_t>(rng() % dict_size);
    for (auto _ : state) {
        dict_decode_f32_simd(dict.data(), codes.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(float)));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_DictDecode_I64_ArrowTake(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t dict_size = state.range(0);
    const int64_t n = 262144;
    std::mt19937_64 rng(42);
    arrow::Int64Builder db;
    arrow::Int32Builder cb;
    (void)db.Reserve(dict_size);
    (void)cb.Reserve(n);
    for (int64_t i = 0; i < dict_size; ++i) db.UnsafeAppend(static_cast<int64_t>(rng()));
    for (int64_t i = 0; i < n; ++i) cb.UnsafeAppend(static_cast<int32_t>(rng() % static_cast<uint64_t>(dict_size)));
    auto dict_arr = db.Finish().ValueOrDie();
    auto codes_arr = cb.Finish().ValueOrDie();
    auto opts = arrow::compute::TakeOptions::NoBoundsCheck();

    for (auto _ : state) {
        auto res = arrow::compute::Take(dict_arr, codes_arr, opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(int64_t)));
}

void BM_DictDecode_F32_ArrowTake(benchmark::State& state) {
    EnsureArrowInitialized();
    const int64_t dict_size = state.range(0);
    const int64_t n = 262144;
    std::mt19937 rng(42);
    arrow::FloatBuilder db;
    arrow::Int32Builder cb;
    (void)db.Reserve(dict_size);
    (void)cb.Reserve(n);
    for (int64_t i = 0; i < dict_size; ++i) db.UnsafeAppend(static_cast<float>(i) * 0.25f);
    for (int64_t i = 0; i < n; ++i) cb.UnsafeAppend(static_cast<int32_t>(rng() % static_cast<uint32_t>(dict_size)));
    auto dict_arr = db.Finish().ValueOrDie();
    auto codes_arr = cb.Finish().ValueOrDie();
    auto opts = arrow::compute::TakeOptions::NoBoundsCheck();

    for (auto _ : state) {
        auto res = arrow::compute::Take(dict_arr, codes_arr, opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(float)));
}
#endif

void BM_DictEncode_I64_StdMap(benchmark::State& state) {
    const size_t card = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937_64 rng(77);
    simd_bench::AlignedVector<int64_t> in(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < n; ++i) {
        in[i] = static_cast<int64_t>((rng() % card) * 0x9e3779b97f4a7c15ULL);
    }
    std::vector<int64_t> dict;
    for (auto _ : state) {
        size_t u = dict_encode_i64_scalar_stdmap(in.data(), n, codes.data(), dict);
        benchmark::DoNotOptimize(u);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

void BM_DictEncode_I64_SwissSIMD(benchmark::State& state) {
    const size_t card = static_cast<size_t>(state.range(0));
    const size_t n = 262144;
    std::mt19937_64 rng(77);
    simd_bench::AlignedVector<int64_t> in(n);
    simd_bench::AlignedVector<int32_t> codes(n);
    for (size_t i = 0; i < n; ++i) {
        in[i] = static_cast<int64_t>((rng() % card) * 0x9e3779b97f4a7c15ULL);
    }
    std::vector<int64_t> dict;
    for (auto _ : state) {
        size_t u = dict_encode_i64_swiss_simd(in.data(), n, codes.data(), dict);
        benchmark::DoNotOptimize(u);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int64_t)));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_DictEncode_I64_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const uint64_t card = static_cast<uint64_t>(state.range(0));
    const int64_t n = 262144;
    std::mt19937_64 rng(77);
    arrow::Int64Builder b;
    (void)b.Reserve(n);
    for (int64_t i = 0; i < n; ++i) {
        b.UnsafeAppend(static_cast<int64_t>((rng() % card) * 0x9e3779b97f4a7c15ULL));
    }
    auto arr = b.Finish().ValueOrDie();
    auto opts = arrow::compute::DictionaryEncodeOptions::Defaults();
    for (auto _ : state) {
        auto res = arrow::compute::DictionaryEncode(arr, opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * n);
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * n * static_cast<int64_t>(sizeof(int64_t)));
}
#endif

// ============================================================================
// Category 4.5: RLE Encode & Decode (int32, avg run lengths 4 / 32 / 256)
// ============================================================================

void BM_RleEncode_I32_Scalar(benchmark::State& state) {
    const int avg_run = static_cast<int>(state.range(0));
    const size_t n = 262144;
    auto data = make_rle_data(n, avg_run);
    std::vector<RleRun> runs(n);
    size_t nruns = 0;
    for (auto _ : state) {
        nruns = rle_encode_i32_scalar(data.data(), n, runs.data());
        benchmark::DoNotOptimize(nruns);
        benchmark::ClobberMemory();
    }
    state.SetLabel("runs=" + std::to_string(nruns));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_RleEncode_I32_SIMD(benchmark::State& state) {
    const int avg_run = static_cast<int>(state.range(0));
    const size_t n = 262144;
    auto data = make_rle_data(n, avg_run);
    std::vector<RleRun> runs(n);
    size_t nruns = 0;
    for (auto _ : state) {
        nruns = rle_encode_i32_simd(data.data(), n, runs.data());
        benchmark::DoNotOptimize(nruns);
        benchmark::ClobberMemory();
    }
    state.SetLabel("runs=" + std::to_string(nruns));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_RleDecode_I32_Scalar(benchmark::State& state) {
    const int avg_run = static_cast<int>(state.range(0));
    const size_t n = 262144;
    auto data = make_rle_data(n, avg_run);
    std::vector<RleRun> runs(n);
    size_t nruns = rle_encode_i32_simd(data.data(), n, runs.data());
    simd_bench::AlignedVector<int32_t> out(n);
    for (auto _ : state) {
        size_t dec = rle_decode_i32_scalar(runs.data(), nruns, out.data());
        benchmark::DoNotOptimize(dec);
        benchmark::ClobberMemory();
    }
    state.SetLabel("runs=" + std::to_string(nruns));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

void BM_RleDecode_I32_SIMD(benchmark::State& state) {
    const int avg_run = static_cast<int>(state.range(0));
    const size_t n = 262144;
    auto data = make_rle_data(n, avg_run);
    std::vector<RleRun> runs(n);
    size_t nruns = rle_encode_i32_simd(data.data(), n, runs.data());
    simd_bench::AlignedVector<int32_t> out(n);
    for (auto _ : state) {
        size_t dec = rle_decode_i32_simd(runs.data(), nruns, out.data());
        benchmark::DoNotOptimize(dec);
        benchmark::ClobberMemory();
    }
    state.SetLabel("runs=" + std::to_string(nruns));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * sizeof(int32_t)));
}

// ============================================================================
// Category 4.6: LZ4 & Snappy Compress / Decompress (Direct + Arrow Codecs)
// ============================================================================

std::string format_ratio_label(size_t raw_bytes, size_t comp_bytes) {
    char buf[48];
    double ratio = comp_bytes > 0 ? static_cast<double>(raw_bytes) / static_cast<double>(comp_bytes) : 0.0;
    std::snprintf(buf, sizeof(buf), "ratio=%.2fx", ratio);
    return std::string(buf);
}

#ifdef SIMD_BENCH_HAS_LZ4
void BM_LZ4_Compress(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    int bound = LZ4_compressBound(static_cast<int>(n));
    std::vector<char> comp(static_cast<size_t>(bound));
    int csize = 0;
    for (auto _ : state) {
        csize = LZ4_compress_default(raw.data(), comp.data(), static_cast<int>(n), bound);
        benchmark::DoNotOptimize(csize);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, static_cast<size_t>(csize)));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_LZ4_Decompress(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    int bound = LZ4_compressBound(static_cast<int>(n));
    std::vector<char> comp(static_cast<size_t>(bound));
    int csize = LZ4_compress_default(raw.data(), comp.data(), static_cast<int>(n), bound);
    std::vector<char> out(n);
    for (auto _ : state) {
        int dsize = LZ4_decompress_safe(comp.data(), out.data(), csize, static_cast<int>(n));
        benchmark::DoNotOptimize(dsize);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, static_cast<size_t>(csize)));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}
#endif

#ifdef SIMD_BENCH_HAS_SNAPPY
void BM_Snappy_Compress(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    std::vector<char> comp(snappy::MaxCompressedLength(n));
    size_t csize = 0;
    for (auto _ : state) {
        snappy::RawCompress(raw.data(), n, comp.data(), &csize);
        benchmark::DoNotOptimize(csize);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, csize));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_Snappy_Decompress(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    std::vector<char> comp(snappy::MaxCompressedLength(n));
    size_t csize = 0;
    snappy::RawCompress(raw.data(), n, comp.data(), &csize);
    std::vector<char> out(n);
    for (auto _ : state) {
        bool ok = snappy::RawUncompress(comp.data(), csize, out.data());
        benchmark::DoNotOptimize(ok);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, csize));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}
#endif

#ifdef SIMD_BENCH_HAS_ARROW
void RunArrowCodecCompress(benchmark::State& state, arrow::Compression::type kind) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    auto codec = arrow::util::Codec::Create(kind).ValueOrDie();
    const auto* src = reinterpret_cast<const uint8_t*>(raw.data());
    int64_t max_len = codec->MaxCompressedLen(static_cast<int64_t>(n), src);
    std::vector<uint8_t> comp(static_cast<size_t>(max_len));
    int64_t csize = 0;
    for (auto _ : state) {
        csize = codec->Compress(static_cast<int64_t>(n), src, max_len, comp.data()).ValueOrDie();
        benchmark::DoNotOptimize(csize);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, static_cast<size_t>(csize)));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void RunArrowCodecDecompress(benchmark::State& state, arrow::Compression::type kind) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_compressible_payload(n);
    auto codec = arrow::util::Codec::Create(kind).ValueOrDie();
    const auto* src = reinterpret_cast<const uint8_t*>(raw.data());
    int64_t max_len = codec->MaxCompressedLen(static_cast<int64_t>(n), src);
    std::vector<uint8_t> comp(static_cast<size_t>(max_len));
    int64_t csize = codec->Compress(static_cast<int64_t>(n), src, max_len, comp.data()).ValueOrDie();
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        int64_t dsize = codec->Decompress(csize, comp.data(), static_cast<int64_t>(n), out.data()).ValueOrDie();
        benchmark::DoNotOptimize(dsize);
        benchmark::ClobberMemory();
    }
    state.SetLabel(format_ratio_label(n, static_cast<size_t>(csize)));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_ArrowCodec_LZ4Raw_Compress(benchmark::State& state) {
    RunArrowCodecCompress(state, arrow::Compression::LZ4);
}
void BM_ArrowCodec_LZ4Raw_Decompress(benchmark::State& state) {
    RunArrowCodecDecompress(state, arrow::Compression::LZ4);
}
void BM_ArrowCodec_LZ4Frame_Compress(benchmark::State& state) {
    RunArrowCodecCompress(state, arrow::Compression::LZ4_FRAME);
}
void BM_ArrowCodec_LZ4Frame_Decompress(benchmark::State& state) {
    RunArrowCodecDecompress(state, arrow::Compression::LZ4_FRAME);
}
void BM_ArrowCodec_Snappy_Compress(benchmark::State& state) {
    RunArrowCodecCompress(state, arrow::Compression::SNAPPY);
}
void BM_ArrowCodec_Snappy_Decompress(benchmark::State& state) {
    RunArrowCodecDecompress(state, arrow::Compression::SNAPPY);
}
#endif

// ============================================================================
// Category 5.1: Column String Equality & Compare (Fixed-16B & Varlen)
// ============================================================================

void make_fixed16_pairs(size_t n, std::vector<char>& a, std::vector<char>& b) {
    std::mt19937 rng(99);
    a.resize(n * 16);
    b.resize(n * 16);
    for (size_t i = 0; i < n; ++i) {
        for (size_t k = 0; k < 16; ++k) {
            a[i * 16 + k] = static_cast<char>('A' + (rng() % 26));
        }
        std::memcpy(b.data() + i * 16, a.data() + i * 16, 16);
        if ((i & 1) == 1) {
            // Mismatch near the end (bytes 8..15) — realistic UUID / key prefix sharing
            size_t pos = 8 + (i % 8);
            b[i * 16 + pos] = static_cast<char>(a[i * 16 + pos] ^ 1);
        }
    }
}

void BM_Fixed16Eq_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        fixed16_eq_scalar(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

void BM_Fixed16Eq_Memcmp(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        fixed16_eq_memcmp(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

void BM_Fixed16Eq_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        fixed16_eq_simd(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_Fixed16Eq_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    auto ftype = arrow::fixed_size_binary(16);
    arrow::FixedSizeBinaryBuilder ba(ftype), bb(ftype);
    (void)ba.Reserve(static_cast<int64_t>(n));
    (void)bb.Reserve(static_cast<int64_t>(n));
    for (size_t i = 0; i < n; ++i) {
        ba.UnsafeAppend(a.data() + i * 16);
        bb.UnsafeAppend(b.data() + i * 16);
    }
    auto arr_a = ba.Finish().ValueOrDie();
    auto arr_b = bb.Finish().ValueOrDie();
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("equal", {arr_a, arr_b}).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}
#endif

void BM_Fixed16Cmp_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<int8_t> out(n);
    for (auto _ : state) {
        fixed16_cmp_scalar(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

void BM_Fixed16Cmp_Memcmp(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<int8_t> out(n);
    for (auto _ : state) {
        fixed16_cmp_memcmp(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

void BM_Fixed16Cmp_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    std::vector<char> a, b;
    make_fixed16_pairs(n, a, b);
    std::vector<int8_t> out(n);
    for (auto _ : state) {
        fixed16_cmp_simd(a.data(), b.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n * 32));
}

void make_varlen_pairs(size_t n, ColumnarStrings& a, ColumnarStrings& b) {
    std::mt19937 rng(314);
    std::uniform_int_distribution<size_t> len_dist(12, 44);
    a.offsets.resize(n + 1, 0);
    b.offsets.resize(n + 1, 0);
    a.data.reserve(n * 30);
    b.data.reserve(n * 30);
    for (size_t i = 0; i < n; ++i) {
        size_t len = len_dist(rng);
        std::string sa(len, 'a');
        for (size_t k = 0; k < len; ++k) sa[k] = static_cast<char>('a' + (rng() % 26));
        std::string sb = sa;
        if (i % 4 == 1) {
            sb[len - 1] ^= 1;  // Same length, late mismatch
        } else if (i % 4 == 2) {
            sb.push_back('x');  // Different length
        }
        a.data.append(sa);
        b.data.append(sb);
        a.offsets[i + 1] = static_cast<uint32_t>(a.data.size());
        b.offsets[i + 1] = static_cast<uint32_t>(b.data.size());
    }
}

void BM_VarlenStrEq_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    ColumnarStrings a, b;
    make_varlen_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        varlen_str_eq_scalar(a.offsets.data(), a.data.data(), b.offsets.data(), b.data.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(a.data.size() + b.data.size()));
}

void BM_VarlenStrEq_Memcmp(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    ColumnarStrings a, b;
    make_varlen_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        varlen_str_eq_memcmp(a.offsets.data(), a.data.data(), b.offsets.data(), b.data.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(a.data.size() + b.data.size()));
}

void BM_VarlenStrEq_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    ColumnarStrings a, b;
    make_varlen_pairs(n, a, b);
    std::vector<uint8_t> out(n);
    for (auto _ : state) {
        varlen_str_eq_simd(a.offsets.data(), a.data.data(), b.offsets.data(), b.data.data(), n, out.data());
        benchmark::DoNotOptimize(out.data());
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(a.data.size() + b.data.size()));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_VarlenStrEq_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    ColumnarStrings a, b;
    make_varlen_pairs(n, a, b);
    auto arr_a = MakeArrowStringArray(a.offsets.data(), a.data.data(), n);
    auto arr_b = MakeArrowStringArray(b.offsets.data(), b.data.data(), n);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("equal", {arr_a, arr_b}).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) *
                            static_cast<int64_t>(a.data.size() + b.data.size()));
}
#endif

// ============================================================================
// Category 5.2: Substring Search (64 KB & 1 MB, Needles 4B / 8B / 16B)
// ============================================================================

void BM_SubstrSearch_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    for (auto _ : state) {
        size_t pos = substr_find_scalar_naive(hay.data(), hay.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrSearch_Memmem(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    for (auto _ : state) {
        size_t pos = substr_find_memmem(hay.data(), hay.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrSearch_SIMD_1Char(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    for (auto _ : state) {
        size_t pos = substr_find_simd_1char(hay.data(), hay.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrSearch_SIMD_2Char(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    for (auto _ : state) {
        size_t pos = substr_find_simd_2char(hay.data(), hay.size(), needle.data(), needle.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_SubstrSearch_Volnitsky(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    VolnitskySearcher searcher(needle.data(), needle.size());
    for (auto _ : state) {
        size_t pos = searcher.search(hay.data(), hay.size());
        benchmark::DoNotOptimize(pos);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_SubstrSearch_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    const std::string needle = needle_for_len(static_cast<int>(state.range(1)));
    const std::string hay = make_search_haystack(n, needle);
    arrow::StringBuilder sb;
    (void)sb.Append(hay);
    auto arr = sb.Finish().ValueOrDie();
    arrow::compute::MatchSubstringOptions opts(needle, /*ignore_case=*/false);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("match_substring", {arr}, &opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}
#endif

// ============================================================================
// Category 5.3: String Split (delimiter ',' on 64 KB & 1 MB CSV string)
// ============================================================================

void BM_StringSplit_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto csv = make_csv_payload(n);
    std::vector<StringSpan> spans(n + 1);
    size_t tokens = 0;
    for (auto _ : state) {
        tokens = string_split_scalar(csv.data(), csv.size(), ',', spans.data());
        benchmark::DoNotOptimize(tokens);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(tokens));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

void BM_StringSplit_SIMD(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto csv = make_csv_payload(n);
    std::vector<StringSpan> spans(n + 1);
    size_t tokens = 0;
    for (auto _ : state) {
        tokens = string_split_simd(csv.data(), csv.size(), ',', spans.data());
        benchmark::DoNotOptimize(tokens);
        benchmark::ClobberMemory();
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(tokens));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_StringSplit_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = static_cast<size_t>(state.range(0));
    auto csv = make_csv_payload(n);
    arrow::StringBuilder sb;
    (void)sb.Append(csv);
    auto arr = sb.Finish().ValueOrDie();
    arrow::compute::SplitPatternOptions opts(",", /*max_splits=*/-1, /*reverse=*/false);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("split_pattern", {arr}, &opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
}
#endif

// ============================================================================
// Category 5.4: LIKE Matching (16384 strings avg 48B)
// ============================================================================

void BM_LikeMatch_Scalar(benchmark::State& state) {
    const int pat_id = static_cast<int>(state.range(0));
    const char* pat = like_pattern_by_id(pat_id);
    const size_t plen = std::strlen(pat);
    const size_t n = 16384;
    auto col = make_like_dataset(n);
    std::vector<uint8_t> out(n);
    size_t hits = 0;
    for (auto _ : state) {
        hits = like_match_batch_scalar(col.offsets.data(), col.data.data(), n, pat, plen, out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::ClobberMemory();
    }
    state.SetLabel(std::string(pat) + " hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}

void BM_LikeMatch_SIMD(benchmark::State& state) {
    const int pat_id = static_cast<int>(state.range(0));
    const char* pat = like_pattern_by_id(pat_id);
    const size_t plen = std::strlen(pat);
    const size_t n = 16384;
    auto col = make_like_dataset(n);
    std::vector<uint8_t> out(n);
    size_t hits = 0;
    for (auto _ : state) {
        hits = like_match_batch_simd(col.offsets.data(), col.data.data(), n, pat, plen, out.data());
        benchmark::DoNotOptimize(hits);
        benchmark::ClobberMemory();
    }
    state.SetLabel(std::string(pat) + " hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}

#ifdef SIMD_BENCH_HAS_ARROW
void BM_LikeMatch_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const int pat_id = static_cast<int>(state.range(0));
    const char* pat = like_pattern_by_id(pat_id);
    const size_t n = 16384;
    auto col = make_like_dataset(n);
    auto arr = MakeArrowStringArray(col.offsets.data(), col.data.data(), n);
    arrow::compute::MatchSubstringOptions opts(pat, /*ignore_case=*/false);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("match_like", {arr}, &opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetLabel(pat);
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}
#endif

// ============================================================================
// Category 5.5: Regex Matching (4096 log lines avg 80B, `ERROR.*timeout=[0-9]+`)
// ============================================================================

void BM_RegexMatch_StdRegex(benchmark::State& state) {
    const size_t n = 4096;
    auto col = make_regex_log_dataset(n);
    const std::regex re("ERROR.*timeout=[0-9]+");
    size_t hits = 0;
    for (auto _ : state) {
        hits = 0;
        for (size_t i = 0; i < n; ++i) {
            const char* p = col.data.data() + col.offsets[i];
            const char* e = col.data.data() + col.offsets[i + 1];
            if (std::regex_search(p, e, re)) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
    state.SetLabel("hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}

void BM_RegexMatch_SIMDPrefilter_StdRegex(benchmark::State& state) {
    const size_t n = 4096;
    auto col = make_regex_log_dataset(n);
    const std::regex re("ERROR.*timeout=[0-9]+");
    std::vector<uint8_t> cand(n);
    size_t hits = 0;
    for (auto _ : state) {
        simd_prefilter_literal_batch(col.offsets.data(), col.data.data(), n, "ERROR", 5, cand.data());
        hits = 0;
        for (size_t i = 0; i < n; ++i) {
            if (cand[i]) {
                const char* p = col.data.data() + col.offsets[i];
                const char* e = col.data.data() + col.offsets[i + 1];
                if (std::regex_search(p, e, re)) ++hits;
            }
        }
        benchmark::DoNotOptimize(hits);
    }
    state.SetLabel("hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}

#ifdef SIMD_BENCH_HAS_RE2
void BM_RegexMatch_RE2(benchmark::State& state) {
    const size_t n = 4096;
    auto col = make_regex_log_dataset(n);
    const re2::RE2 re("ERROR.*timeout=[0-9]+");
    size_t hits = 0;
    for (auto _ : state) {
        hits = 0;
        for (size_t i = 0; i < n; ++i) {
            const char* p = col.data.data() + col.offsets[i];
            size_t len = col.offsets[i + 1] - col.offsets[i];
            if (re2::RE2::PartialMatch(re2::StringPiece(p, len), re)) ++hits;
        }
        benchmark::DoNotOptimize(hits);
    }
    state.SetLabel("hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}

void BM_RegexMatch_SIMDPrefilter_RE2(benchmark::State& state) {
    const size_t n = 4096;
    auto col = make_regex_log_dataset(n);
    const re2::RE2 re("ERROR.*timeout=[0-9]+");
    std::vector<uint8_t> cand(n);
    size_t hits = 0;
    for (auto _ : state) {
        simd_prefilter_literal_batch(col.offsets.data(), col.data.data(), n, "ERROR", 5, cand.data());
        hits = 0;
        for (size_t i = 0; i < n; ++i) {
            if (cand[i]) {
                const char* p = col.data.data() + col.offsets[i];
                size_t len = col.offsets[i + 1] - col.offsets[i];
                if (re2::RE2::PartialMatch(re2::StringPiece(p, len), re)) ++hits;
            }
        }
        benchmark::DoNotOptimize(hits);
    }
    state.SetLabel("hits=" + std::to_string(hits));
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}
#endif

#ifdef SIMD_BENCH_HAS_ARROW
void BM_RegexMatch_Arrow(benchmark::State& state) {
    EnsureArrowInitialized();
    const size_t n = 4096;
    auto col = make_regex_log_dataset(n);
    auto arr = MakeArrowStringArray(col.offsets.data(), col.data.data(), n);
    arrow::compute::MatchSubstringOptions opts("ERROR.*timeout=[0-9]+", /*ignore_case=*/false);
    for (auto _ : state) {
        auto res = arrow::compute::CallFunction("match_substring_regex", {arr}, &opts).ValueOrDie();
        benchmark::DoNotOptimize(res);
    }
    state.SetItemsProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(col.data.size()));
}
#endif

}  // namespace

// 4.1 Bit-Packing (4-bit & 12-bit, 65536 ints)
BENCHMARK(BM_BitPack4_Scalar)->Arg(65536);
BENCHMARK(BM_BitPack4_SIMD)->Arg(65536);
BENCHMARK(BM_BitUnpack4_Scalar)->Arg(65536);
BENCHMARK(BM_BitUnpack4_SIMD)->Arg(65536);
BENCHMARK(BM_BitPack12_Scalar)->Arg(65536);
BENCHMARK(BM_BitPack12_SIMD)->Arg(65536);
BENCHMARK(BM_BitUnpack12_Scalar)->Arg(65536);
BENCHMARK(BM_BitUnpack12_SIMD)->Arg(65536);

// 4.2 ByteStreamSplit (float32 & float64, 65536 & 262144 elems)
BENCHMARK(BM_ByteStreamSplitEncode_F32_Scalar)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitEncode_F32_SIMD)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F32_Scalar)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F32_SIMD)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitEncode_F64_Scalar)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitEncode_F64_SIMD)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F64_Scalar)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F64_SIMD)->Arg(65536)->Arg(262144);
#ifdef SIMD_BENCH_HAS_PARQUET
BENCHMARK(BM_ByteStreamSplitEncode_F32_Parquet)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F32_Parquet)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitEncode_F64_Parquet)->Arg(65536)->Arg(262144);
BENCHMARK(BM_ByteStreamSplitDecode_F64_Parquet)->Arg(65536)->Arg(262144);
#endif

// 4.3 Delta (int32 & int64, 65536 & 1048576 elems)
BENCHMARK(BM_DeltaEncode_I32_Scalar)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaEncode_I32_SIMD)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaDecode_I32_Scalar)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaDecode_I32_SIMD)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaEncode_I64_Scalar)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaEncode_I64_SIMD)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaDecode_I64_Scalar)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_DeltaDecode_I64_SIMD)->Arg(65536)->Arg(1048576);

// 4.4 Dictionary Decode (dict size 256 & 16384, 262144 rows) & Encode (card 100 & 10000)
BENCHMARK(BM_DictDecode_I64_Scalar)->Arg(256)->Arg(16384);
BENCHMARK(BM_DictDecode_I64_SIMD)->Arg(256)->Arg(16384);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_DictDecode_I64_ArrowTake)->Arg(256)->Arg(16384);
#endif
BENCHMARK(BM_DictDecode_F32_Scalar)->Arg(256)->Arg(16384);
BENCHMARK(BM_DictDecode_F32_SIMD)->Arg(256)->Arg(16384);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_DictDecode_F32_ArrowTake)->Arg(256)->Arg(16384);
#endif

BENCHMARK(BM_DictEncode_I64_StdMap)->Arg(100)->Arg(10000);
BENCHMARK(BM_DictEncode_I64_SwissSIMD)->Arg(100)->Arg(10000);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_DictEncode_I64_Arrow)->Arg(100)->Arg(10000);
#endif

// 4.5 RLE (int32, 262144 elems, avg run lengths 4 / 32 / 256)
BENCHMARK(BM_RleEncode_I32_Scalar)->Arg(4)->Arg(32)->Arg(256);
BENCHMARK(BM_RleEncode_I32_SIMD)->Arg(4)->Arg(32)->Arg(256);
BENCHMARK(BM_RleDecode_I32_Scalar)->Arg(4)->Arg(32)->Arg(256);
BENCHMARK(BM_RleDecode_I32_SIMD)->Arg(4)->Arg(32)->Arg(256);

// 4.6 LZ4 & Snappy (64 KB & 1 MB realistic JSON/log buffers)
#ifdef SIMD_BENCH_HAS_LZ4
BENCHMARK(BM_LZ4_Compress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_LZ4_Decompress)->Arg(65536)->Arg(1048576);
#endif
#ifdef SIMD_BENCH_HAS_SNAPPY
BENCHMARK(BM_Snappy_Compress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Snappy_Decompress)->Arg(65536)->Arg(1048576);
#endif
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_ArrowCodec_LZ4Raw_Compress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ArrowCodec_LZ4Raw_Decompress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ArrowCodec_LZ4Frame_Compress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ArrowCodec_LZ4Frame_Decompress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ArrowCodec_Snappy_Compress)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_ArrowCodec_Snappy_Decompress)->Arg(65536)->Arg(1048576);
#endif

// 5.1 Column String Equality & Compare (65536 pairs)
BENCHMARK(BM_Fixed16Eq_Scalar)->Arg(65536);
BENCHMARK(BM_Fixed16Eq_Memcmp)->Arg(65536);
BENCHMARK(BM_Fixed16Eq_SIMD)->Arg(65536);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_Fixed16Eq_Arrow)->Arg(65536);
#endif
BENCHMARK(BM_Fixed16Cmp_Scalar)->Arg(65536);
BENCHMARK(BM_Fixed16Cmp_Memcmp)->Arg(65536);
BENCHMARK(BM_Fixed16Cmp_SIMD)->Arg(65536);

BENCHMARK(BM_VarlenStrEq_Scalar)->Arg(65536);
BENCHMARK(BM_VarlenStrEq_Memcmp)->Arg(65536);
BENCHMARK(BM_VarlenStrEq_SIMD)->Arg(65536);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_VarlenStrEq_Arrow)->Arg(65536);
#endif

// 5.2 Substring Search (64 KB & 1 MB, needles 4B / 8B / 16B)
BENCHMARK(BM_SubstrSearch_Scalar)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
BENCHMARK(BM_SubstrSearch_Memmem)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
BENCHMARK(BM_SubstrSearch_SIMD_1Char)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
BENCHMARK(BM_SubstrSearch_SIMD_2Char)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
BENCHMARK(BM_SubstrSearch_Volnitsky)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_SubstrSearch_Arrow)
    ->Args({65536, 4})->Args({65536, 8})->Args({65536, 16})
    ->Args({1048576, 4})->Args({1048576, 8})->Args({1048576, 16});
#endif

// 5.3 String Split (delimiter ',' on 64 KB & 1 MB CSV string)
BENCHMARK(BM_StringSplit_Scalar)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_StringSplit_SIMD)->Arg(65536)->Arg(1048576);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_StringSplit_Arrow)->Arg(65536)->Arg(1048576);
#endif

// 5.4 LIKE Matching (16384 strings avg 48B; 0=%needle%, 1=prefix%, 2=%suffix, 3=%foo%bar%)
BENCHMARK(BM_LikeMatch_Scalar)->Arg(0)->Arg(1)->Arg(2)->Arg(3);
BENCHMARK(BM_LikeMatch_SIMD)->Arg(0)->Arg(1)->Arg(2)->Arg(3);
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_LikeMatch_Arrow)->Arg(0)->Arg(1)->Arg(2)->Arg(3);
#endif

// 5.5 Regex Matching (4096 log lines avg 80B, ERROR.*timeout=[0-9]+)
BENCHMARK(BM_RegexMatch_StdRegex);
BENCHMARK(BM_RegexMatch_SIMDPrefilter_StdRegex);
#ifdef SIMD_BENCH_HAS_RE2
BENCHMARK(BM_RegexMatch_RE2);
BENCHMARK(BM_RegexMatch_SIMDPrefilter_RE2);
#endif
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_RegexMatch_Arrow);
#endif
