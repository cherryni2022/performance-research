#pragma once

#include <cstddef>
#include <cstdint>
#include <vector>

namespace simd_bench::operators {

struct JoinOutputSummary {
    size_t match_count = 0;
    int64_t checksum = 0;  // sum of (probe_val + build_val) across all matched pairs
};

// 1. Baseline: std::unordered_multimap row-at-a-time HashJoin
JoinOutputSummary hash_join_scalar_stdmap(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n);

// 2. Apache Doris-style JoinHashTable (first[]/next[] array chaining + batch CRC32C + prefetch)
//    When enable_bloom_filter=true, builds a 256-bit SIMD Blocked Bloom Runtime Filter
//    and uses Doris SelectionVector compaction before probing!
JoinOutputSummary hash_join_doris_style(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n,
    bool enable_bloom_filter = true);

// 3. Arrow Acero SwissJoin / ClickHouse-style SIMD SwissTable HashJoin:
//    - 16-byte SIMD control-group probing + duplicate key chain
//    - Optional SIMD Blocked Bloom Runtime Filter + Selection Vector compaction
JoinOutputSummary hash_join_swiss_simd(
    const int64_t* build_keys, const int32_t* build_vals, size_t build_n,
    const int64_t* probe_keys, const int32_t* probe_vals, size_t probe_n,
    bool enable_bloom_filter = true);

}  // namespace simd_bench::operators
