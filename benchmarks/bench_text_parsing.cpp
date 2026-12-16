#include <benchmark/benchmark.h>
#include "simd_bench/simd_config.h"
#include "simd_bench/text_ops.h"

#ifdef SIMD_BENCH_HAS_SIMDJSON
#  include <simdjson.h>
#endif

#ifdef SIMD_BENCH_HAS_NLOHMANN_JSON
#  include <nlohmann/json.hpp>
#endif

#ifdef SIMD_BENCH_HAS_SIMDUTF
#  include <simdutf.h>
#endif

#ifdef SIMD_BENCH_HAS_ARROW
#  include <arrow/api.h>
#  include <arrow/io/memory.h>
#  include <arrow/util/utf8.h>
#endif

#ifdef SIMD_BENCH_HAS_ARROW_CSV
#  include <arrow/csv/api.h>
#  include <arrow/csv/parser.h>
#endif

#include <cstdint>
#include <cstring>
#include <memory>
#include <random>
#include <string>
#include <string_view>
#include <vector>

namespace {

// ============================================================================
// Deterministic Synthetic Dataset Generators
// ============================================================================

std::string make_json_events(size_t target_bytes) {
    static const char* kRegions[] = {"us-east-1", "eu-west-1", "ap-southeast-1", "ap-northeast-1"};
    static const char* kEvents[]  = {"purchase_completed", "cart_updated", "page_view", "refund_issued"};

    std::string out;
    out.reserve(target_bytes + 512);
    out.push_back('[');
    size_t i = 0;
    while (out.size() < target_bytes) {
        if (i > 0) out.push_back(',');
        char buf[384];
        int n = std::snprintf(
            buf, sizeof(buf),
            "{\"id\":%zu,\"user\":\"user_%06zu\",\"region\":\"%s\",\"event\":\"%s\","
            "\"amount\":%.2f,\"qty\":%zu,\"ok\":%s,\"tags\":[\"vip\",\"mobile\",\"p%zu\"],"
            "\"note\":\"Order #%zu via \\\"express\\\" lane\"}",
            i + 1,
            static_cast<size_t>((static_cast<uint64_t>(i) * 2654435761ULL) % 1000000ULL),
            kRegions[i & 3],
            kEvents[(i >> 2) & 3],
            static_cast<double>((i * 37) % 10000) / 100.0 + 1.25,
            (i % 7) + 1,
            (i % 5 != 0) ? "true" : "false",
            i % 10,
            i + 1);
        out.append(buf, static_cast<size_t>(n));
        ++i;
    }
    out.push_back(']');
    return out;
}

std::string make_csv_dataset(size_t target_bytes, bool quoted_heavy, bool inject_nul = false) {
    static const char* kRegions[] = {"us-east-1", "eu-west-1", "ap-southeast-1", "ap-northeast-1"};
    static const char* kCats[]    = {"electronics", "books", "apparel", "grocery"};

    std::string out;
    out.reserve(target_bytes + 512);
    if (!quoted_heavy) {
        out += "id,user_id,price,qty,region,category,status,code\n";
    } else {
        out += "id,score,name,tags,description,city\n";
    }

    size_t i = 0;
    char buf[512];
    while (out.size() < target_bytes) {
        int n = 0;
        if (!quoted_heavy) {
            n = std::snprintf(
                buf, sizeof(buf),
                "%zu,%zu,%.2f,%zu,%s,%s,shipped,SKU-%08zu\n",
                i + 1,
                static_cast<size_t>((static_cast<uint64_t>(i) * 11400714819323198485ULL) % 10000000ULL),
                static_cast<double>((i * 53) % 50000) / 100.0 + 0.99,
                (i % 12) + 1,
                kRegions[i & 3],
                kCats[(i >> 2) & 3],
                i + 1);
        } else {
            n = std::snprintf(
                buf, sizeof(buf),
                "%zu,%.2f,\"User \"\"#%zu\"\" Name\",\"vip,gold,tier_%zu\","
                "\"Priority delivery, verified address, order #%zu (%s)\",\"Singapore, SG\"\n",
                i + 1,
                static_cast<double>((i * 17) % 10000) / 100.0,
                i + 1,
                i % 5,
                i + 1,
                kCats[i & 3]);
        }
        out.append(buf, static_cast<size_t>(n));
        ++i;
    }

    if (inject_nul && out.size() > 128) {
        // Place a single NUL inside a non-structural ASCII byte in the first data row.
        // Arrow CSV's SSE42Filter::CanUseOnBlock() detects this via memchr and falls back
        // to BloomFilter4B (GH-50481 fix).
        size_t nl = out.find('\n');
        if (nl != std::string::npos && nl + 24 < out.size()) {
            size_t pos = out.find("SKU-", nl);
            if (pos == std::string::npos) pos = out.find("Priority", nl);
            if (pos != std::string::npos) {
                out[pos + 2] = '\0';
            }
        }
    }
    return out;
}

std::string make_utf8_ascii(size_t n) {
    static constexpr std::string_view kLine =
        "2026-12-16T08:30:00Z INFO query_engine vectorized_scan rows=65536 selectivity=0.125 elapsed_ms=1.42\n";
    std::string out;
    out.reserve(n);
    while (out.size() < n) {
        size_t take = std::min(kLine.size(), n - out.size());
        out.append(kLine.data(), take);
    }
    return out;
}

std::string make_utf8_multilingual(size_t n) {
    // Mix of ASCII, 2-byte Latin/Cyrillic, 3-byte CJK, and 4-byte Emoji
    static constexpr std::string_view kChunk =
        "OLAP\xE5\x90\x91\xE9\x87\x8F\xE5\x8C\x96\xE5\xBC\x95\xE6\x93\x8E"  // OLAP向量化引擎
        " caf\xC3\xA9 \xD0\x9F\xD1\x80\xD0\xB8\xD0\xB2\xD0\xB5\xD1\x82 "    // café Привет
        "\xF0\x9F\x9A\x80SIMD\xE5\x8A\xA0\xE9\x80\x9F\xF0\x9F\x94\xA5 ";   // 🚀SIMD加速🔥
    std::string out;
    out.reserve(n + kChunk.size());
    while (out.size() + kChunk.size() <= n) {
        out.append(kChunk.data(), kChunk.size());
    }
    while (out.size() < n) out.push_back('a');
    return out;
}

std::vector<uint8_t> make_random_bytes(size_t n, uint32_t seed = 2026) {
    std::mt19937 rng(seed);
    std::vector<uint8_t> buf(n);
    for (size_t i = 0; i < n; ++i) {
        buf[i] = static_cast<uint8_t>(rng() & 0xFF);
    }
    return buf;
}

// ============================================================================
// 1. JSON Benchmarks: nlohmann::json vs simdjson (DOM & On-Demand, SIMD vs Fallback)
// ============================================================================
#ifdef SIMD_BENCH_HAS_NLOHMANN_JSON
void BM_JSON_Nlohmann_ParseSum(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const std::string json_str = make_json_events(target);
    for (auto _ : state) {
        auto doc = nlohmann::json::parse(json_str);
        int64_t sum = 0;
        for (const auto& item : doc) {
            sum += item["id"].get<int64_t>() + item["qty"].get<int64_t>();
        }
        benchmark::DoNotOptimize(sum);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(json_str.size()));
    state.SetLabel("nlohmann_scalar");
}
#endif

#ifdef SIMD_BENCH_HAS_SIMDJSON
struct SimdjsonImplGuard {
    const simdjson::implementation* saved = nullptr;
    explicit SimdjsonImplGuard(const char* name) {
        saved = simdjson::get_active_implementation();
        if (name != nullptr) {
            const auto* target = simdjson::get_available_implementations()[name];
            if (target != nullptr) {
                simdjson::get_active_implementation() = target;
            }
        }
    }
    ~SimdjsonImplGuard() {
        if (saved != nullptr) {
            simdjson::get_active_implementation() = saved;
        }
    }
};

void run_simdjson_dom(benchmark::State& state, const char* force_impl) {
    const size_t target = static_cast<size_t>(state.range(0));
    const std::string raw = make_json_events(target);
    simdjson::padded_string padded(raw);
    SimdjsonImplGuard guard(force_impl);
    const std::string impl_name = simdjson::get_active_implementation()->name();
    simdjson::dom::parser parser;

    for (auto _ : state) {
        simdjson::dom::element doc;
        auto err = parser.parse(padded).get(doc);
        if (err) { state.SkipWithError("simdjson DOM parse failed"); break; }
        int64_t sum = 0;
        for (simdjson::dom::element item : doc.get_array()) {
            sum += item["id"].get_int64().value() + item["qty"].get_int64().value();
        }
        benchmark::DoNotOptimize(sum);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(raw.size()));
    state.SetLabel(impl_name);
}

void run_simdjson_ondemand(benchmark::State& state, const char* force_impl) {
    const size_t target = static_cast<size_t>(state.range(0));
    const std::string raw = make_json_events(target);
    simdjson::padded_string padded(raw);
    SimdjsonImplGuard guard(force_impl);
    const std::string impl_name = simdjson::get_active_implementation()->name();
    simdjson::ondemand::parser parser;

    for (auto _ : state) {
        simdjson::ondemand::document doc;
        auto err = parser.iterate(padded).get(doc);
        if (err) { state.SkipWithError("simdjson On-Demand iterate failed"); break; }
        int64_t sum = 0;
        for (auto elem : doc.get_array()) {
            simdjson::ondemand::object obj = elem.get_object();
            int64_t id = obj["id"].get_int64().value();
            int64_t qty = obj["qty"].get_int64().value();
            sum += id + qty;
        }
        benchmark::DoNotOptimize(sum);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(raw.size()));
    state.SetLabel(impl_name);
}

void run_simdjson_minify(benchmark::State& state, const char* force_impl) {
    const size_t target = static_cast<size_t>(state.range(0));
    const std::string raw = make_json_events(target);
    std::vector<char> out(raw.size() + simdjson::SIMDJSON_PADDING);
    SimdjsonImplGuard guard(force_impl);
    const std::string impl_name = simdjson::get_active_implementation()->name();

    for (auto _ : state) {
        size_t new_len = 0;
        auto err = simdjson::get_active_implementation()->minify(
            reinterpret_cast<const uint8_t*>(raw.data()),
            raw.size(),
            reinterpret_cast<uint8_t*>(out.data()),
            new_len);
        if (err) { state.SkipWithError("simdjson minify failed"); break; }
        benchmark::DoNotOptimize(new_len);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(raw.size()));
    state.SetLabel(impl_name);
}

void BM_JSON_Simdjson_DOM_Fallback(benchmark::State& s)      { run_simdjson_dom(s, "fallback"); }
void BM_JSON_Simdjson_DOM_SIMD(benchmark::State& s)          { run_simdjson_dom(s, nullptr); }
void BM_JSON_Simdjson_OnDemand_Fallback(benchmark::State& s) { run_simdjson_ondemand(s, "fallback"); }
void BM_JSON_Simdjson_OnDemand_SIMD(benchmark::State& s)     { run_simdjson_ondemand(s, nullptr); }
void BM_JSON_Simdjson_Minify_Fallback(benchmark::State& s)   { run_simdjson_minify(s, "fallback"); }
void BM_JSON_Simdjson_Minify_SIMD(benchmark::State& s)       { run_simdjson_minify(s, nullptr); }
#endif

// ============================================================================
// 2. CSV Benchmarks: Scalar vs Arrow CSV (BlockParser / TableReader) vs SIMD Structural Scan
// ============================================================================
void BM_CSV_Scalar_Parse(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const bool quoted = (state.range(1) != 0);
    const std::string csv = make_csv_dataset(target, quoted, false);
    for (auto _ : state) {
        auto stats = simd_bench::text_ops::csv_parse_scalar(csv.data(), csv.size(), true);
        benchmark::DoNotOptimize(stats.col0_sum);
        benchmark::DoNotOptimize(stats.rows);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(csv.size()));
    state.SetLabel(quoted ? "quoted" : "numeric");
}

void BM_CSV_StructuralScan_Scalar(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const bool quoted = (state.range(1) != 0);
    const std::string csv = make_csv_dataset(target, quoted, false);
    std::vector<uint32_t> offsets(csv.size());
    for (auto _ : state) {
        size_t cnt = simd_bench::text_ops::csv_scan_structural_scalar(csv.data(), csv.size(), offsets.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(offsets.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(csv.size()));
    state.SetLabel(quoted ? "quoted" : "numeric");
}

void BM_CSV_StructuralScan_SIMD(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const bool quoted = (state.range(1) != 0);
    const std::string csv = make_csv_dataset(target, quoted, false);
    std::vector<uint32_t> offsets(csv.size());
    for (auto _ : state) {
        size_t cnt = simd_bench::text_ops::csv_scan_structural_simd(csv.data(), csv.size(), offsets.data());
        benchmark::DoNotOptimize(cnt);
        benchmark::DoNotOptimize(offsets.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(csv.size()));
    state.SetLabel(quoted ? "quoted" : "numeric");
}

#ifdef SIMD_BENCH_HAS_ARROW_CSV
// Arg0 = target bytes, Arg1 = quoted_heavy (0/1), Arg2 = inject_nul (0=SSE42Filter, 1=BloomFilter4B fallback)
void BM_CSV_Arrow_BlockParser(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const bool quoted = (state.range(1) != 0);
    const bool inject_nul = (state.range(2) != 0);
    const std::string csv = make_csv_dataset(target, quoted, inject_nul);
    const auto parse_opts = arrow::csv::ParseOptions::Defaults();

    for (auto _ : state) {
        arrow::csv::BlockParser parser(parse_opts, /*num_cols=*/-1, /*first_row=*/0, /*max_num_rows=*/1000000);
        uint32_t parsed_size = 0;
        auto st = parser.ParseFinal(csv, &parsed_size);
        if (!st.ok()) { state.SkipWithError(st.ToString()); break; }
        int32_t rows = parser.num_rows();
        benchmark::DoNotOptimize(rows);
        benchmark::DoNotOptimize(parsed_size);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(csv.size()));
    std::string label = quoted ? "quoted" : "numeric";
    if (inject_nul) label += "_nul_fallback";
    state.SetLabel(label);
}

// Arg0 = target bytes, Arg1 = quoted_heavy (0/1)
void BM_CSV_Arrow_TableReader(benchmark::State& state) {
    const size_t target = static_cast<size_t>(state.range(0));
    const bool quoted = (state.range(1) != 0);
    const std::string csv = make_csv_dataset(target, quoted, false);
    auto buf = std::make_shared<arrow::Buffer>(
        reinterpret_cast<const uint8_t*>(csv.data()), static_cast<int64_t>(csv.size()));

    auto read_opts = arrow::csv::ReadOptions::Defaults();
    read_opts.use_threads = false;
    read_opts.block_size = 1 << 20;
    auto parse_opts = arrow::csv::ParseOptions::Defaults();
    auto convert_opts = arrow::csv::ConvertOptions::Defaults();
    if (!quoted) {
        convert_opts.column_types = {
            {"id", arrow::int64()}, {"user_id", arrow::int64()},
            {"price", arrow::float64()}, {"qty", arrow::int64()},
            {"region", arrow::utf8()}, {"category", arrow::utf8()},
            {"status", arrow::utf8()}, {"code", arrow::utf8()}
        };
    } else {
        convert_opts.column_types = {
            {"id", arrow::int64()}, {"score", arrow::float64()},
            {"name", arrow::utf8()}, {"tags", arrow::utf8()},
            {"description", arrow::utf8()}, {"city", arrow::utf8()}
        };
    }

    for (auto _ : state) {
        auto input = std::make_shared<arrow::io::BufferReader>(buf);
        auto reader = arrow::csv::TableReader::Make(
            arrow::io::default_io_context(), input, read_opts, parse_opts, convert_opts).ValueOrDie();
        auto table = reader->Read().ValueOrDie();
        int64_t rows = table->num_rows();
        benchmark::DoNotOptimize(rows);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(csv.size()));
    state.SetLabel(quoted ? "quoted_typed" : "numeric_typed");
}
#endif

// ============================================================================
// 3. UTF-8 Validation & Transcoding: Scalar DFA vs simdutf vs Arrow ValidateUTF8
// ============================================================================
void BM_UTF8_Validate_ScalarDFA(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    const bool multi = (state.range(1) != 0);
    const std::string text = multi ? make_utf8_multilingual(n) : make_utf8_ascii(n);
    for (auto _ : state) {
        bool ok = simd_bench::text_ops::validate_utf8_scalar(text.data(), text.size());
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(text.size()));
    state.SetLabel(multi ? "multilingual" : "ascii");
}

#ifdef SIMD_BENCH_HAS_SIMDUTF
struct SimdutfImplGuard {
    const simdutf::implementation* saved = nullptr;
    explicit SimdutfImplGuard(const char* name) {
        saved = simdutf::get_active_implementation();
        if (name != nullptr) {
            const auto* target = simdutf::get_available_implementations()[name];
            if (target != nullptr) {
                simdutf::get_active_implementation() = target;
            }
        }
    }
    ~SimdutfImplGuard() {
        if (saved != nullptr) {
            simdutf::get_active_implementation() = saved;
        }
    }
};

void run_utf8_validate_simdutf(benchmark::State& state, const char* force_impl) {
    const size_t n = static_cast<size_t>(state.range(0));
    const bool multi = (state.range(1) != 0);
    const std::string text = multi ? make_utf8_multilingual(n) : make_utf8_ascii(n);
    SimdutfImplGuard guard(force_impl);
    const std::string impl_name(simdutf::get_active_implementation()->name());

    for (auto _ : state) {
        bool ok = simdutf::validate_utf8(text.data(), text.size());
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(text.size()));
    state.SetLabel(impl_name + (multi ? "/multilingual" : "/ascii"));
}

void BM_UTF8_Validate_Simdutf_Fallback(benchmark::State& s) { run_utf8_validate_simdutf(s, "fallback"); }
void BM_UTF8_Validate_Simdutf_SIMD(benchmark::State& s)     { run_utf8_validate_simdutf(s, nullptr); }

void run_utf8_to_utf16_simdutf(benchmark::State& state, const char* force_impl) {
    const size_t n = static_cast<size_t>(state.range(0));
    const bool multi = (state.range(1) != 0);
    const std::string text = multi ? make_utf8_multilingual(n) : make_utf8_ascii(n);
    SimdutfImplGuard guard(force_impl);
    const std::string impl_name(simdutf::get_active_implementation()->name());
    std::vector<char16_t> out(text.size() + 16);

    for (auto _ : state) {
        size_t written = simdutf::convert_utf8_to_utf16(text.data(), text.size(), out.data());
        benchmark::DoNotOptimize(written);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(text.size()));
    state.SetLabel(impl_name + (multi ? "/multilingual" : "/ascii"));
}

void BM_UTF8_ToUTF16_Simdutf_Fallback(benchmark::State& s) { run_utf8_to_utf16_simdutf(s, "fallback"); }
void BM_UTF8_ToUTF16_Simdutf_SIMD(benchmark::State& s)     { run_utf8_to_utf16_simdutf(s, nullptr); }
#endif

#ifdef SIMD_BENCH_HAS_ARROW
void BM_UTF8_Validate_Arrow(benchmark::State& state) {
    static bool utf8_inited = []() { arrow::util::InitializeUTF8(); return true; }();
    (void)utf8_inited;
    const size_t n = static_cast<size_t>(state.range(0));
    const bool multi = (state.range(1) != 0);
    const std::string text = multi ? make_utf8_multilingual(n) : make_utf8_ascii(n);
    for (auto _ : state) {
        bool ok = arrow::util::ValidateUTF8(
            reinterpret_cast<const uint8_t*>(text.data()), static_cast<int64_t>(text.size()));
        benchmark::DoNotOptimize(ok);
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(text.size()));
    state.SetLabel(multi ? "arrow/multilingual" : "arrow/ascii");
}
#endif

// ============================================================================
// 4. Base64 Encode & Decode: Scalar vs simdutf (Fallback & Active SIMD)
// ============================================================================
void BM_Base64_Encode_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_random_bytes(n);
    std::vector<char> out(simd_bench::text_ops::base64_encoded_size(n) + 16);
    for (auto _ : state) {
        size_t written = simd_bench::text_ops::base64_encode_scalar(raw.data(), raw.size(), out.data());
        benchmark::DoNotOptimize(written);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel("scalar");
}

void BM_Base64_Decode_Scalar(benchmark::State& state) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_random_bytes(n);
    std::vector<char> b64(simd_bench::text_ops::base64_encoded_size(n));
    size_t b64_len = simd_bench::text_ops::base64_encode_scalar(raw.data(), raw.size(), b64.data());
    std::vector<uint8_t> out(n + 16);
    for (auto _ : state) {
        size_t decoded_len = 0;
        bool ok = simd_bench::text_ops::base64_decode_scalar(b64.data(), b64_len, out.data(), &decoded_len);
        benchmark::DoNotOptimize(ok);
        benchmark::DoNotOptimize(decoded_len);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(b64_len));
    state.SetLabel("scalar");
}

#ifdef SIMD_BENCH_HAS_SIMDUTF
void run_b64_encode_simdutf(benchmark::State& state, const char* force_impl) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_random_bytes(n);
    SimdutfImplGuard guard(force_impl);
    const std::string impl_name(simdutf::get_active_implementation()->name());
    std::vector<char> out(simdutf::base64_length_from_binary(n) + 16);

    for (auto _ : state) {
        size_t written = simdutf::binary_to_base64(
            reinterpret_cast<const char*>(raw.data()), raw.size(), out.data());
        benchmark::DoNotOptimize(written);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(n));
    state.SetLabel(impl_name);
}

void run_b64_decode_simdutf(benchmark::State& state, const char* force_impl) {
    const size_t n = static_cast<size_t>(state.range(0));
    auto raw = make_random_bytes(n);
    std::vector<char> b64(simdutf::base64_length_from_binary(n));
    size_t b64_len = simdutf::binary_to_base64(
        reinterpret_cast<const char*>(raw.data()), raw.size(), b64.data());

    SimdutfImplGuard guard(force_impl);
    const std::string impl_name(simdutf::get_active_implementation()->name());
    std::vector<char> out(simdutf::maximal_binary_length_from_base64(b64.data(), b64_len) + 16);

    for (auto _ : state) {
        auto res = simdutf::base64_to_binary(b64.data(), b64_len, out.data());
        if (res.error != simdutf::SUCCESS) { state.SkipWithError("simdutf base64 decode failed"); break; }
        benchmark::DoNotOptimize(res.count);
        benchmark::DoNotOptimize(out.data());
    }
    state.SetBytesProcessed(static_cast<int64_t>(state.iterations()) * static_cast<int64_t>(b64_len));
    state.SetLabel(impl_name);
}

void BM_Base64_Encode_Simdutf_Fallback(benchmark::State& s) { run_b64_encode_simdutf(s, "fallback"); }
void BM_Base64_Encode_Simdutf_SIMD(benchmark::State& s)     { run_b64_encode_simdutf(s, nullptr); }
void BM_Base64_Decode_Simdutf_Fallback(benchmark::State& s) { run_b64_decode_simdutf(s, "fallback"); }
void BM_Base64_Decode_Simdutf_SIMD(benchmark::State& s)     { run_b64_decode_simdutf(s, nullptr); }
#endif

}  // namespace

// --- JSON Registrations ---
#ifdef SIMD_BENCH_HAS_NLOHMANN_JSON
BENCHMARK(BM_JSON_Nlohmann_ParseSum)->Arg(65536)->Arg(2097152);
#endif
#ifdef SIMD_BENCH_HAS_SIMDJSON
BENCHMARK(BM_JSON_Simdjson_DOM_Fallback)->Arg(65536)->Arg(2097152);
BENCHMARK(BM_JSON_Simdjson_DOM_SIMD)->Arg(65536)->Arg(2097152);
BENCHMARK(BM_JSON_Simdjson_OnDemand_Fallback)->Arg(65536)->Arg(2097152);
BENCHMARK(BM_JSON_Simdjson_OnDemand_SIMD)->Arg(65536)->Arg(2097152);
BENCHMARK(BM_JSON_Simdjson_Minify_Fallback)->Arg(65536)->Arg(2097152);
BENCHMARK(BM_JSON_Simdjson_Minify_SIMD)->Arg(65536)->Arg(2097152);
#endif

// --- CSV Registrations ---
BENCHMARK(BM_CSV_Scalar_Parse)->Args({262144, 0})->Args({262144, 1})->Args({2097152, 0})->Args({2097152, 1});
BENCHMARK(BM_CSV_StructuralScan_Scalar)->Args({262144, 0})->Args({262144, 1})->Args({2097152, 0})->Args({2097152, 1});
BENCHMARK(BM_CSV_StructuralScan_SIMD)->Args({262144, 0})->Args({262144, 1})->Args({2097152, 0})->Args({2097152, 1});
#ifdef SIMD_BENCH_HAS_ARROW_CSV
BENCHMARK(BM_CSV_Arrow_BlockParser)
    ->Args({262144, 0, 0})->Args({262144, 0, 1})
    ->Args({262144, 1, 0})->Args({262144, 1, 1})
    ->Args({2097152, 0, 0})->Args({2097152, 1, 0});
BENCHMARK(BM_CSV_Arrow_TableReader)->Args({262144, 0})->Args({262144, 1})->Args({2097152, 0})->Args({2097152, 1});
#endif

// --- UTF-8 Registrations (Arg0 = bytes, Arg1 = 0:ASCII / 1:Multilingual) ---
BENCHMARK(BM_UTF8_Validate_ScalarDFA)
    ->Args({4096, 0})->Args({65536, 0})->Args({1048576, 0})
    ->Args({4096, 1})->Args({65536, 1})->Args({1048576, 1});
#ifdef SIMD_BENCH_HAS_SIMDUTF
BENCHMARK(BM_UTF8_Validate_Simdutf_Fallback)
    ->Args({4096, 0})->Args({65536, 0})->Args({1048576, 0})
    ->Args({4096, 1})->Args({65536, 1})->Args({1048576, 1});
BENCHMARK(BM_UTF8_Validate_Simdutf_SIMD)
    ->Args({4096, 0})->Args({65536, 0})->Args({1048576, 0})
    ->Args({4096, 1})->Args({65536, 1})->Args({1048576, 1});
BENCHMARK(BM_UTF8_ToUTF16_Simdutf_Fallback)->Args({65536, 0})->Args({65536, 1});
BENCHMARK(BM_UTF8_ToUTF16_Simdutf_SIMD)->Args({65536, 0})->Args({65536, 1});
#endif
#ifdef SIMD_BENCH_HAS_ARROW
BENCHMARK(BM_UTF8_Validate_Arrow)
    ->Args({4096, 0})->Args({65536, 0})->Args({1048576, 0})
    ->Args({4096, 1})->Args({65536, 1})->Args({1048576, 1});
#endif

// --- Base64 Registrations ---
BENCHMARK(BM_Base64_Encode_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
#ifdef SIMD_BENCH_HAS_SIMDUTF
BENCHMARK(BM_Base64_Encode_Simdutf_Fallback)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Base64_Encode_Simdutf_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);
#endif
BENCHMARK(BM_Base64_Decode_Scalar)->Arg(4096)->Arg(65536)->Arg(1048576);
#ifdef SIMD_BENCH_HAS_SIMDUTF
BENCHMARK(BM_Base64_Decode_Simdutf_Fallback)->Arg(4096)->Arg(65536)->Arg(1048576);
BENCHMARK(BM_Base64_Decode_Simdutf_SIMD)->Arg(4096)->Arg(65536)->Arg(1048576);
#endif
