#pragma once

#include <cstdint>

// Direct ABI binding to Apache Arrow Compute's exported Hashing32 / Hashing64
// symbols (defined in cpp/src/arrow/compute/key_hash_internal.cc and
// key_hash_internal_avx2.cc, exported from libarrow_compute).
// Only compiled when CMake link check confirms SIMD_BENCH_HAS_ARROW_HASHING32=1.

#ifdef SIMD_BENCH_HAS_ARROW_HASHING32

namespace arrow {
namespace compute {

class Hashing32 {
 public:
  static void HashFixed(int64_t hardware_flags, bool combine_hashes, uint32_t num_keys,
                        uint64_t key_length, const uint8_t* keys, uint32_t* hashes,
                        uint32_t* temp_hashes_for_combine);

  static void HashVarLen(int64_t hardware_flags, bool combine_hashes, uint32_t num_rows,
                         const uint32_t* offsets, const uint8_t* concatenated_keys,
                         uint32_t* hashes, uint32_t* temp_hashes_for_combine);

  static void HashVarLen(int64_t hardware_flags, bool combine_hashes, uint32_t num_rows,
                         const uint64_t* offsets, const uint8_t* concatenated_keys,
                         uint32_t* hashes, uint32_t* temp_hashes_for_combine);
};

class Hashing64 {
 public:
  static void HashFixed(bool combine_hashes, uint32_t num_keys, uint64_t key_length,
                        const uint8_t* keys, uint64_t* hashes);

  static void HashVarLen(bool combine_hashes, uint32_t num_rows, const uint32_t* offsets,
                         const uint8_t* concatenated_keys, uint64_t* hashes);

  static void HashVarLen(bool combine_hashes, uint32_t num_rows, const uint64_t* offsets,
                         const uint8_t* concatenated_keys, uint64_t* hashes);
};

}  // namespace compute
}  // namespace arrow

#endif  // SIMD_BENCH_HAS_ARROW_HASHING32
