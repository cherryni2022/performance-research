#pragma once

#include <cstddef>
#include <cstdint>

namespace simd_bench::sort_vector {

// ============================================================================
// Category 7.1: Vectorized Quicksort (int32_t, int64_t, float)
// ============================================================================
// Baseline std::sort wrappers (libstdc++/libc++ Introsort)
void sort_i32_std(int32_t* data, size_t n);
void sort_i64_std(int64_t* data, size_t n);
void sort_f32_std(float* data, size_t n);

// Custom SIMD Quicksort:
// - Double-pumped in-place AVX2/SSE4.2/NEON vectorized partition
//   (cmpgt + movemask + 256-entry vpermd / 16-entry LUT left/right compression)
// - Duplicate-stripping equality pass + Introsort depth fallback (worst-case O(N log N))
// - In-register Bitonic Sorting Network for tiny subarrays (<= 16 for 32-bit, <= 8 for 64-bit)
void sort_i32_simd(int32_t* data, size_t n);
void sort_i64_simd(int64_t* data, size_t n);
void sort_f32_simd(float* data, size_t n);

// ============================================================================
// Category 7.2: Bitonic Merge Network (SIMD Merge, int32_t)
// ============================================================================
// Merges two sorted ascending arrays a[0..na) and b[0..nb) into out[0..na+nb).
void merge_i32_std(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out);
void merge_i32_scalar(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out);
void merge_i32_simd(const int32_t* a, size_t na, const int32_t* b, size_t nb, int32_t* out);

// ============================================================================
// Category 7.3: Sorted Set Intersection (uint32_t strictly increasing arrays)
// ============================================================================
// Computes intersection of strictly increasing arrays a[0..na) and b[0..nb).
// Caller must allocate `out` with capacity >= min(na, nb). Returns output count.
size_t intersect_u32_scalar(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out);
size_t intersect_u32_galloping(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out);
size_t intersect_u32_simd(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out);
size_t intersect_u32_simd_galloping(const uint32_t* a, size_t na, const uint32_t* b, size_t nb, uint32_t* out);

// ============================================================================
// Category 8: Vector Search Distance Kernels
// ============================================================================
// Float32 L2 Squared Distance: sum_i (a[i] - b[i])^2
float l2sq_f32_scalar(const float* a, const float* b, size_t dim);
float l2sq_f32_faiss16(const float* a, const float* b, size_t dim);
float l2sq_f32_simd(const float* a, const float* b, size_t dim);

// Float32 Inner Product (Dot Product): sum_i a[i] * b[i]
float dot_f32_scalar(const float* a, const float* b, size_t dim);
float dot_f32_faiss16(const float* a, const float* b, size_t dim);
float dot_f32_simd(const float* a, const float* b, size_t dim);

// Float32 Cosine Distance: 1.0f - (a . b) / (||a||_2 * ||b||_2)
// Returns 1.0f if either vector has zero norm.
float cosine_dist_f32_scalar(const float* a, const float* b, size_t dim);
float cosine_dist_f32_simd(const float* a, const float* b, size_t dim);

// Int8 Quantized Dot Product & L2 Squared Distance (exact int32_t accumulation)
int32_t dot_i8_scalar(const int8_t* a, const int8_t* b, size_t dim);
int32_t dot_i8_simd(const int8_t* a, const int8_t* b, size_t dim);

int32_t l2sq_i8_scalar(const int8_t* a, const int8_t* b, size_t dim);
int32_t l2sq_i8_simd(const int8_t* a, const int8_t* b, size_t dim);

// 1-to-N Batch Vector Scan: computes distances between 1 query[dim] and N database
// vectors stored contiguously in db[n_vecs * dim], writing out_dists[n_vecs].
void batch_l2sq_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);
void batch_l2sq_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);
void batch_l2sq_f32_simd_4x(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);

void batch_dot_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);
void batch_dot_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);
void batch_dot_f32_simd_4x(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);

void batch_cosine_dist_f32_scalar(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);
void batch_cosine_dist_f32_simd(const float* query, const float* db, size_t n_vecs, size_t dim, float* out_dists);

}  // namespace simd_bench::sort_vector
