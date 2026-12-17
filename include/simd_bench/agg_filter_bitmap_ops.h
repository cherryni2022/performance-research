#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

namespace simd_bench::agg_filter_bitmap {

// ============================================================================
// Result Types for Nullable Simple Aggregations
// ============================================================================

struct AggResultI64 {
    int64_t value = 0;
    size_t count = 0;  // Number of valid (non-null) rows; 0 indicates SQL NULL
};

struct AggResultF64 {
    double value = 0.0;
    size_t count = 0;
};

struct MinMaxResultI64 {
    int64_t min_val = std::numeric_limits<int64_t>::max();
    int64_t max_val = std::numeric_limits<int64_t>::min();
    size_t count = 0;
};

struct MinMaxResultF64 {
    double min_val = std::numeric_limits<double>::infinity();
    double max_val = -std::numeric_limits<double>::infinity();
    size_t count = 0;
};

// ============================================================================
// Category 1: Simple Aggregation with NULLs (sum, min, max, minmax, count, avg)
//
// Conventions:
//   - Scalar & ClickHouse-style take a 1-byte-per-row validity array `valid`
//     where `valid[i] != 0` means VALID (non-null) and `valid[i] == 0` means NULL.
//   - Doris-style takes an LSB-packed 1-bit validity bitmap `valid_bits`
//     (matching Apache Arrow / Doris layout: bit (i & 7) of valid_bits[i >> 3]
//     is 1 for VALID and 0 for NULL), with 64-row all-null skip & all-valid
//     unmasked SIMD fast paths plus branchless SIMD on mixed 64-bit words.
//   - All implementations ignore arbitrary garbage (including NaN/Inf) at NULL slots.
// ============================================================================

// --- SUM (int64_t & double) ---
AggResultI64 sum_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 sum_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 sum_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n);

AggResultF64 sum_null_f64_scalar(const double* data, const uint8_t* valid, size_t n);
AggResultF64 sum_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n);
AggResultF64 sum_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n);

// --- MINMAX (combined single-pass min + max, comparable to arrow::compute::MinMax) ---
MinMaxResultI64 minmax_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n);
MinMaxResultI64 minmax_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n);
MinMaxResultI64 minmax_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n);

MinMaxResultF64 minmax_null_f64_scalar(const double* data, const uint8_t* valid, size_t n);
MinMaxResultF64 minmax_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n);
MinMaxResultF64 minmax_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n);

// --- Standalone MIN & MAX (int64_t & double) ---
AggResultI64 min_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 min_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 min_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n);

AggResultI64 max_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 max_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n);
AggResultI64 max_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n);

AggResultF64 min_null_f64_scalar(const double* data, const uint8_t* valid, size_t n);
AggResultF64 min_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n);
AggResultF64 min_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n);

AggResultF64 max_null_f64_scalar(const double* data, const uint8_t* valid, size_t n);
AggResultF64 max_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n);
AggResultF64 max_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n);

// --- COUNT (non-null row count) ---
size_t count_null_scalar(const uint8_t* valid, size_t n);
size_t count_null_clickhouse_simd(const uint8_t* valid, size_t n);
size_t count_null_doris_bitmap(const uint8_t* valid_bits, size_t n);

// --- AVG (single-pass sum + count -> double mean) ---
AggResultF64 avg_null_i64_scalar(const int64_t* data, const uint8_t* valid, size_t n);
AggResultF64 avg_null_i64_clickhouse_simd(const int64_t* data, const uint8_t* valid, size_t n);
AggResultF64 avg_null_i64_doris_bitmap(const int64_t* data, const uint8_t* valid_bits, size_t n);

AggResultF64 avg_null_f64_scalar(const double* data, const uint8_t* valid, size_t n);
AggResultF64 avg_null_f64_clickhouse_simd(const double* data, const uint8_t* valid, size_t n);
AggResultF64 avg_null_f64_doris_bitmap(const double* data, const uint8_t* valid_bits, size_t n);

// ============================================================================
// Category 2: Filter, Take/Gather & SelectionVector
// ============================================================================

// --- Filter from precomputed 1-byte filter mask (filter[i] != 0) ---
// Output buffer `out` must have capacity for at least `n` elements.
size_t filter_i32_scalar(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out);
// ClickHouse ColumnsCommon::filterArraysImpl style: bytes64MaskToBits64Mask + 64-row all-0/all-1 fast paths + tzcnt
size_t filter_i32_clickhouse(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out);
// Doris-style: AVX2 movemask + branchless 256-entry vpermd compress LUT (NEON fallback on ARM64)
size_t filter_i32_doris_lut(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out);

// --- Fused Predicate Filter (data[i] > threshold -> out) ---
size_t filter_gt_i32_scalar(const int32_t* data, size_t n, int32_t threshold, int32_t* out);
size_t filter_gt_i32_clickhouse(const int32_t* data, size_t n, int32_t threshold, int32_t* out);
size_t filter_gt_i32_doris_lut(const int32_t* data, size_t n, int32_t threshold, int32_t* out);

// --- Take / Gather (out[i] = table[indices[i]]) ---
void take_i32_scalar(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out);
void take_i32_prefetch(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out);
void take_i32_gather_simd(const int32_t* table, const int32_t* indices, size_t n_indices, int32_t* out);

void take_i64_scalar(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out);
void take_i64_prefetch(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out);
void take_i64_gather_simd(const int64_t* table, const int32_t* indices, size_t n_indices, int64_t* out);

// --- SelectionVector (uint8_t filter -> uint32_t indices where filter[i] != 0) ---
// Output buffer `out_indices` must have capacity for at least `n` elements.
size_t selection_vector_scalar(const uint8_t* filter, size_t n, uint32_t* out_indices);
size_t selection_vector_doris_lut(const uint8_t* filter, size_t n, uint32_t* out_indices);
size_t selection_vector_tzcnt(const uint8_t* filter, size_t n, uint32_t* out_indices);

// ============================================================================
// Category 3: Bitmap Operations (AND/OR, popcount, bit<->byte, bit->index)
// ============================================================================

// --- Bitmap AND & OR (byte-granular bitmaps) ---
void bitmap_and_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);
void bitmap_and_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);

void bitmap_or_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);
void bitmap_or_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);

// --- Popcount ---
// Scalar 16-entry nibble LUT (non-autovectorized baseline)
size_t popcount_scalar_lut(const uint8_t* data, size_t n_bytes);
// 4-way unrolled hardware popcnt64
size_t popcount_hw_u64(const uint8_t* data, size_t n_bytes);
// Muła AVX2 vpshufb + vpsadbw / ARM64 NEON vcntq / SSE4.2 pshufb
size_t popcount_simd(const uint8_t* data, size_t n_bytes);

// --- Bit <-> Byte Conversions (LSB-first bit order) ---
// Pack n byte flags (bytes[i] != 0 -> bit 1) into (n + 7) / 8 bytes (unused high bits zeroed).
void bytes_to_bits_scalar(const uint8_t* bytes, size_t n, uint8_t* out_bits);
void bytes_to_bits_simd(const uint8_t* bytes, size_t n, uint8_t* out_bits);

// Expand n bits from LSB-first bitmap into n bytes (0 or 1).
void bits_to_bytes_scalar(const uint8_t* bits, size_t n, uint8_t* out_bytes);
void bits_to_bytes_simd(const uint8_t* bits, size_t n, uint8_t* out_bytes);

// --- Bit -> Index Expansion (LSB-first bitmap -> uint32_t indices of set bits) ---
// Output buffer `out_indices` must have capacity for at least `n_bits` elements.
size_t bits_to_indexes_scalar(const uint8_t* bits, size_t n_bits, uint32_t* out_indices);
size_t bits_to_indexes_tzcnt(const uint8_t* bits, size_t n_bits, uint32_t* out_indices);
size_t bits_to_indexes_simd(const uint8_t* bits, size_t n_bits, uint32_t* out_indices);
size_t bits_to_indexes_bmi2(const uint8_t* bits, size_t n_bits, uint32_t* out_indices);

}  // namespace simd_bench::agg_filter_bitmap
