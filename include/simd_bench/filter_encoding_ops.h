#pragma once

#include <cstddef>
#include <cstdint>

namespace simd_bench::filter_enc {

// 1. Columnar Filter (ClickHouse ColumnsCommon::filterArraysImpl / Doris ColumnVector::filter)
// Copies data[i] to out when filter[i] != 0. Returns output count.
size_t filter_i32_scalar(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out);
size_t filter_i32_simd(const int32_t* data, const uint8_t* filter, size_t n, int32_t* out);

// 2. Selection Vector Generation (Doris simd::append_selected_indices using bytes_mask_to_bits_mask + LUT)
// Outputs indices i where filter[i] != 0. Returns count.
size_t build_selection_vector_scalar(const uint8_t* filter, size_t n, uint32_t* out_indices);
size_t build_selection_vector_simd(const uint8_t* filter, size_t n, uint32_t* out_indices);

// 3. Bit-Unpacking (Parquet / Arrow bpacking: unpack bit_width-bit packed integers into uint32_t)
// Supports bit_width in {4, 8, 12, 16} (common Parquet dictionary/RLE bit widths)
void bit_pack_u32(const uint32_t* in, size_t n, int bit_width, uint8_t* out);
void bit_unpack_u32_scalar(const uint8_t* in, size_t n, int bit_width, uint32_t* out);
void bit_unpack_u32_simd(const uint8_t* in, size_t n, int bit_width, uint32_t* out);

// 4. Parquet BYTE_STREAM_SPLIT Encode & Decode for float32 (Arrow byte_stream_split_internal / Doris parquet_kernels)
void byte_stream_split_encode_f32_scalar(const float* in, size_t n, uint8_t* out);
void byte_stream_split_decode_f32_scalar(const uint8_t* in, size_t n, float* out);
void byte_stream_split_decode_f32_simd(const uint8_t* in, size_t n, float* out);

// 5. Parquet DELTA_BINARY_PACKED Decode (Doris parquet_kernels::delta_decode / Lemire SIMD prefix-sum)
void delta_decode_i32_scalar(int32_t* values, size_t n, int32_t min_delta, int32_t init_value);
void delta_decode_i32_simd(int32_t* values, size_t n, int32_t min_delta, int32_t init_value);

}  // namespace simd_bench::filter_enc
