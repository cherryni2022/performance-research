#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace simd_bench::codec_string {

// ============================================================================
// Category 4: Encoding, Decoding & Compression Kernels
// ============================================================================

// 4.1 Bit-Packing & Bit-Unpacking (Parquet/Arrow LSB-first bit layout)
// Required output buffer sizes:
//   4-bit:  (n * 4 + 7) / 8 bytes
//   12-bit: (n * 12 + 7) / 8 bytes
void bit_pack_4bit_scalar(const uint32_t* in, size_t n, uint8_t* out);
void bit_pack_4bit_simd(const uint32_t* in, size_t n, uint8_t* out);
void bit_unpack_4bit_scalar(const uint8_t* in, size_t n, uint32_t* out);
void bit_unpack_4bit_simd(const uint8_t* in, size_t n, uint32_t* out);

void bit_pack_12bit_scalar(const uint32_t* in, size_t n, uint8_t* out);
void bit_pack_12bit_simd(const uint32_t* in, size_t n, uint8_t* out);
void bit_unpack_12bit_scalar(const uint8_t* in, size_t n, uint32_t* out);
void bit_unpack_12bit_simd(const uint8_t* in, size_t n, uint32_t* out);

// 4.2 Parquet BYTE_STREAM_SPLIT Encode & Decode (float 4B & double 8B)
void byte_stream_split_encode_f32_scalar(const float* in, size_t n, uint8_t* out);
void byte_stream_split_encode_f32_simd(const float* in, size_t n, uint8_t* out);
void byte_stream_split_decode_f32_scalar(const uint8_t* in, size_t n, float* out);
void byte_stream_split_decode_f32_simd(const uint8_t* in, size_t n, float* out);

void byte_stream_split_encode_f64_scalar(const double* in, size_t n, uint8_t* out);
void byte_stream_split_encode_f64_simd(const double* in, size_t n, uint8_t* out);
void byte_stream_split_decode_f64_scalar(const uint8_t* in, size_t n, double* out);
void byte_stream_split_decode_f64_simd(const uint8_t* in, size_t n, double* out);

// 4.3 Delta Encoding & Decoding (int32 & int64, wrapping two's-complement arithmetic)
// Encode: out[0] = in[0] - init_value; out[i] = in[i] - in[i - 1]
// Decode: out[0] = init_value + in[0]; out[i] = out[i - 1] + in[i]
void delta_encode_i32_scalar(const int32_t* in, int32_t* out, size_t n, int32_t init_value);
void delta_encode_i32_simd(const int32_t* in, int32_t* out, size_t n, int32_t init_value);
void delta_decode_i32_scalar(const int32_t* in, int32_t* out, size_t n, int32_t init_value);
void delta_decode_i32_simd(const int32_t* in, int32_t* out, size_t n, int32_t init_value);

void delta_encode_i64_scalar(const int64_t* in, int64_t* out, size_t n, int64_t init_value);
void delta_encode_i64_simd(const int64_t* in, int64_t* out, size_t n, int64_t init_value);
void delta_decode_i64_scalar(const int64_t* in, int64_t* out, size_t n, int64_t init_value);
void delta_decode_i64_simd(const int64_t* in, int64_t* out, size_t n, int64_t init_value);

// 4.4 Dictionary Decode (Gather) & Encode (std::unordered_map vs SwissTable SIMD)
void dict_decode_i64_scalar(const int64_t* dict, const int32_t* codes, size_t n, int64_t* out);
void dict_decode_i64_simd(const int64_t* dict, const int32_t* codes, size_t n, int64_t* out);

void dict_decode_f32_scalar(const float* dict, const int32_t* codes, size_t n, float* out);
void dict_decode_f32_simd(const float* dict, const int32_t* codes, size_t n, float* out);

// Assigns dense codes [0 .. cardinality - 1] in first-seen order.
// Returns cardinality (= dict_out.size()).
size_t dict_encode_i64_scalar_stdmap(const int64_t* in, size_t n, int32_t* codes_out,
                                     std::vector<int64_t>& dict_out);
size_t dict_encode_i64_swiss_simd(const int64_t* in, size_t n, int32_t* codes_out,
                                  std::vector<int64_t>& dict_out);

// 4.5 Run-Length Encoding (Parquet / OLAP RLE on int32)
struct RleRun {
    int32_t value;
    uint32_t length;
};

// `out` must have capacity >= n. Returns number of runs written.
size_t rle_encode_i32_scalar(const int32_t* in, size_t n, RleRun* out);
size_t rle_encode_i32_simd(const int32_t* in, size_t n, RleRun* out);

// Returns total number of elements decoded.
size_t rle_decode_i32_scalar(const RleRun* runs, size_t num_runs, int32_t* out);
size_t rle_decode_i32_simd(const RleRun* runs, size_t num_runs, int32_t* out);

// ============================================================================
// Category 5: String Operations (Equality, Substring, Split, LIKE, Prefilter)
// ============================================================================

// 5.1 Column String Equality & Lexicographical Compare
// Fixed-16B pairs: `a` and `b` each store `n * 16` bytes.
void fixed16_eq_scalar(const char* a, const char* b, size_t n, uint8_t* out);
void fixed16_eq_memcmp(const char* a, const char* b, size_t n, uint8_t* out);
void fixed16_eq_simd(const char* a, const char* b, size_t n, uint8_t* out);

// 3-way unsigned byte compare: writes -1, 0, or +1 per pair.
void fixed16_cmp_scalar(const char* a, const char* b, size_t n, int8_t* out);
void fixed16_cmp_memcmp(const char* a, const char* b, size_t n, int8_t* out);
void fixed16_cmp_simd(const char* a, const char* b, size_t n, int8_t* out);

// Varlen columnar strings: Arrow/ClickHouse/Doris offsets[0..n] + flat data buffer.
void varlen_str_eq_scalar(const uint32_t* off_a, const char* data_a,
                          const uint32_t* off_b, const char* data_b,
                          size_t n, uint8_t* out);
void varlen_str_eq_memcmp(const uint32_t* off_a, const char* data_a,
                          const uint32_t* off_b, const char* data_b,
                          size_t n, uint8_t* out);
void varlen_str_eq_simd(const uint32_t* off_a, const char* data_a,
                        const uint32_t* off_b, const char* data_b,
                        size_t n, uint8_t* out);

// 5.2 Substring Search
// All return the first match index, or std::string::npos if not found.
size_t substr_find_scalar_naive(const char* haystack, size_t hlen, const char* needle, size_t nlen);
size_t substr_find_memmem(const char* haystack, size_t hlen, const char* needle, size_t nlen);
size_t substr_find_simd_1char(const char* haystack, size_t hlen, const char* needle, size_t nlen);
size_t substr_find_simd_2char(const char* haystack, size_t hlen, const char* needle, size_t nlen);
size_t substr_find_volnitsky(const char* haystack, size_t hlen, const char* needle, size_t nlen);

// ClickHouse-style Volnitsky searcher with reusable 2-byte ngram hash table.
class VolnitskySearcher {
public:
    VolnitskySearcher(const char* needle, size_t nlen);
    size_t search(const char* haystack, size_t hlen) const;

private:
    static constexpr size_t kHashSize = 65536;
    std::string needle_;
    std::vector<uint8_t> hash_;
    bool use_volnitsky_ = false;
};

// 5.3 String Split (delimiter -> token (offset, length) spans)
struct StringSpan {
    uint32_t offset;
    uint32_t length;
};

// `out` must have capacity >= n + 1. Returns number of tokens emitted.
// Emits 1 empty span {0, 0} when n == 0 (matching Arrow split_pattern).
size_t string_split_scalar(const char* s, size_t n, char delim, StringSpan* out);
size_t string_split_simd(const char* s, size_t n, char delim, StringSpan* out);

// 5.4 SQL LIKE Matching (batch of offset-encoded columnar strings)
// Supports '%' and '_'. Writes 0 or 1 to out[0..n-1] and returns match count.
size_t like_match_batch_scalar(const uint32_t* offsets, const char* data, size_t n,
                               const char* pattern, size_t plen, uint8_t* out);
size_t like_match_batch_simd(const uint32_t* offsets, const char* data, size_t n,
                             const char* pattern, size_t plen, uint8_t* out);

// 5.5 SIMD Literal Prefilter for Regex / Batch Substring Scanning
// Whole-column 2-char SIMD scan marking out[row] = 1 iff row contains `anchor`.
// Returns count of candidate rows passing the prefilter.
size_t simd_prefilter_literal_batch(const uint32_t* offsets, const char* data, size_t n,
                                    const char* anchor, size_t alen, uint8_t* out);

}  // namespace simd_bench::codec_string
