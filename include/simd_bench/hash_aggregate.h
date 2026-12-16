#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>
#include <unordered_map>
#include <vector>

namespace simd_bench::operators {

struct AggResultRow {
    int64_t key = 0;
    int64_t sum = 0;
    int64_t count = 0;
    int32_t min_val = std::numeric_limits<int32_t>::max();
    int32_t max_val = std::numeric_limits<int32_t>::min();
};

// Reference baseline: row-at-a-time std::unordered_map
std::vector<AggResultRow> hash_agg_scalar_stdmap(const int64_t* keys, const int32_t* vals, size_t n);

// ClickHouse-style HashAggregate:
// - Adaptive FixedHashTable direct lookup for small bounded keys (<= 65536)
// - Open-addressing linear-probing HashTable + HW CRC32C batch hash
// - 4096-row vectorized batching + software prefetching + SoA aggregate states
std::vector<AggResultRow> hash_agg_clickhouse_style(const int64_t* keys, const int32_t* vals, size_t n);

// Doris-style SwissTable (PHHashMap) HashAggregate:
// - 16-byte SIMD control group probing (_mm_cmpeq_epi8 + _mm_movemask_epi8 / NEON nibble mask)
// - 4096-row Block batching + batch CRC32C hashing + lookahead prefetch
// - Dense group_id mapping + SoA columnar state updates
std::vector<AggResultRow> hash_agg_doris_swiss_style(const int64_t* keys, const int32_t* vals, size_t n);

// ClickHouse-style conditional global aggregation (AggregateFunctionSum::addManyConditional):
// Computes SUM(vals[i]) for all i where filter[i] != 0
int64_t conditional_sum_i32_scalar(const int32_t* vals, const uint8_t* filter, size_t n);
int64_t conditional_sum_i32_simd(const int32_t* vals, const uint8_t* filter, size_t n);

}  // namespace simd_bench::operators
