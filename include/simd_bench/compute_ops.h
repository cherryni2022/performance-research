#pragma once

#include <cstddef>
#include <cstdint>
#include <utility>

namespace simd_bench::compute {

// 1. Int64 reduction sum (horizontal aggregation)
int64_t sum_i64_scalar(const int64_t* data, size_t n);
int64_t sum_i64_simd(const int64_t* data, size_t n);

// 2. Float32 dot product (FMA / vector search / ML inner kernel)
float dot_f32_scalar(const float* a, const float* b, size_t n);
float dot_f32_simd(const float* a, const float* b, size_t n);

// 3. Int32 Min / Max reduction
std::pair<int32_t, int32_t> minmax_i32_scalar(const int32_t* data, size_t n);
std::pair<int32_t, int32_t> minmax_i32_simd(const int32_t* data, size_t n);

// 4. Float32 SAXPY: y[i] = a * x[i] + y[i] (memory-bandwidth bound vs compute)
void saxpy_f32_scalar(float a, const float* x, float* y, size_t n);
void saxpy_f32_simd(float a, const float* x, float* y, size_t n);

// 5. Int32 predicate evaluation: out_mask[i] = (data[i] > threshold) ? 1 : 0
void cmp_gt_i32_scalar(const int32_t* data, size_t n, int32_t threshold, uint8_t* out_mask);
void cmp_gt_i32_simd(const int32_t* data, size_t n, int32_t threshold, uint8_t* out_mask);

// 6. Int32 inclusive prefix sum (used in radix partitioning, delta decode, offset calculation)
void prefix_sum_i32_scalar(const int32_t* in, int32_t* out, size_t n);
void prefix_sum_i32_simd(const int32_t* in, int32_t* out, size_t n);

}  // namespace simd_bench::compute
