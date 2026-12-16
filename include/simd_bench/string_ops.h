#pragma once

#include <cstddef>
#include <cstdint>

namespace simd_bench::string_ops {

// 1. strlen (scalar vs SIMD vs system libc strlen)
size_t strlen_scalar(const char* s);
size_t strlen_simd(const char* s);

// 2. ASCII to_lower (ClickHouse LowerUpperUTF8Impl / Doris vstring_function)
void to_lower_ascii_scalar(const char* src, char* dst, size_t n);
void to_lower_ascii_simd(const char* src, char* dst, size_t n);

// 3. ASCII validation (fast path for UTF-8 validation in Arrow / Doris / simdjson)
bool is_ascii_scalar(const char* s, size_t n);
bool is_ascii_simd(const char* s, size_t n);

// 4. Count occurrences of a delimiter byte (CSV/JSON structural scanning)
size_t count_char_scalar(const char* s, size_t n, char ch);
size_t count_char_simd(const char* s, size_t n, char ch);

// 5. Substring search (scalar naive vs SIMD first+last byte filter like ClickHouse/Mula)
size_t substr_find_scalar(const char* haystack, size_t hlen, const char* needle, size_t nlen);
size_t substr_find_simd(const char* haystack, size_t hlen, const char* needle, size_t nlen);

// 6. Hex encoding (Doris vstring_function::hex_encode using pshufb / vtbl)
void hex_encode_scalar(const uint8_t* src, size_t n, char* dst);
void hex_encode_simd(const uint8_t* src, size_t n, char* dst);

}  // namespace simd_bench::string_ops
