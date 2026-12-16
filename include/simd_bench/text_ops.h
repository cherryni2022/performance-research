#pragma once

#include <cstddef>
#include <cstdint>

namespace simd_bench {
namespace text_ops {

// Strict RFC 3629 UTF-8 scalar validation baseline (auto-vectorization disabled)
bool validate_utf8_scalar(const char* data, size_t len);

// Standard RFC 4648 Base64 scalar encode/decode baselines
size_t base64_encoded_size(size_t binary_len);
size_t base64_max_decoded_size(size_t b64_len);
size_t base64_encode_scalar(const uint8_t* src, size_t len, char* dst);
bool base64_decode_scalar(const char* src, size_t len, uint8_t* dst, size_t* out_len);

// Scalar RFC-4180 CSV parser (counts rows, fields, and sums integer column 0)
struct CsvParseStats {
    size_t rows = 0;
    size_t fields = 0;
    int64_t col0_sum = 0;
};
CsvParseStats csv_parse_scalar(const char* data, size_t len, bool has_header = true);

// CSV structural delimiter scanner: outputs byte offsets of all unquoted ',' and '\n'.
// Caller must allocate `out_offsets` with capacity >= len.
size_t csv_scan_structural_scalar(const char* data, size_t len, uint32_t* out_offsets);
size_t csv_scan_structural_simd(const char* data, size_t len, uint32_t* out_offsets);

}  // namespace text_ops
}  // namespace simd_bench
