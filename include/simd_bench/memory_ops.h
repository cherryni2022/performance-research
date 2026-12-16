#pragma once

#include <cstddef>
#include <cstdint>

namespace simd_bench::memory {

// 1. Memory copy (scalar byte/word vs explicit SIMD vs system glibc/libc memcpy)
void memcpy_scalar(void* dst, const void* src, size_t n);
void memcpy_simd(void* dst, const void* src, size_t n);

// 2. Memory fill (scalar vs explicit SIMD vs system memset)
void memset_scalar(void* dst, uint8_t value, size_t n);
void memset_simd(void* dst, uint8_t value, size_t n);

// 3. Memory compare (scalar vs explicit SIMD vs system memcmp)
int memcmp_scalar(const void* a, const void* b, size_t n);
int memcmp_simd(const void* a, const void* b, size_t n);

// 4. Byte search memchr (scalar vs explicit SIMD vs system memchr)
const void* memchr_scalar(const void* ptr, uint8_t target, size_t n);
const void* memchr_simd(const void* ptr, uint8_t target, size_t n);

// 5. Bitmap bitwise AND + popcount (Arrow/RoaringBitmap validity & predicate bitmap intersection)
size_t bitmap_and_popcount_scalar(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);
size_t bitmap_and_popcount_simd(const uint8_t* a, const uint8_t* b, uint8_t* out, size_t n_bytes);

}  // namespace simd_bench::memory
