#pragma once

#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <memory>
#include <string>
#include <vector>

#if defined(__x86_64__) || defined(_M_X64)
#  define SIMD_X86_64 1
#  include <immintrin.h>
#  if defined(__SSE4_2__)
#    include <nmmintrin.h>
#  endif
#else
#  define SIMD_X86_64 0
#endif

#if defined(__aarch64__) || defined(_M_ARM64)
#  define SIMD_ARM64 1
#  include <arm_neon.h>
#  if defined(__ARM_FEATURE_CRC32)
#    include <arm_acle.h>
#  endif
#else
#  define SIMD_ARM64 0
#endif

#if defined(__AVX512F__) && defined(__AVX512BW__)
#  define SIMD_HAS_AVX512 1
#else
#  define SIMD_HAS_AVX512 0
#endif

#if defined(__AVX2__)
#  define SIMD_HAS_AVX2 1
#else
#  define SIMD_HAS_AVX2 0
#endif

#if defined(__SSE4_2__)
#  define SIMD_HAS_SSE42 1
#else
#  define SIMD_HAS_SSE42 0
#endif

#if defined(__PCLMUL__)
#  define SIMD_HAS_PCLMUL 1
#else
#  define SIMD_HAS_PCLMUL 0
#endif

#if defined(__ARM_NEON) || defined(__aarch64__)
#  define SIMD_HAS_NEON 1
#else
#  define SIMD_HAS_NEON 0
#endif

#if defined(__GNUC__) || defined(__clang__)
#  define SIMD_ALWAYS_INLINE __attribute__((always_inline)) inline
#  define SIMD_NOINLINE __attribute__((noinline))
#  define SIMD_LIKELY(x) __builtin_expect(!!(x), 1)
#  define SIMD_UNLIKELY(x) __builtin_expect(!!(x), 0)
#  define SIMD_PREFETCH_R(addr) __builtin_prefetch((addr), 0, 3)
#  define SIMD_PREFETCH_W(addr) __builtin_prefetch((addr), 1, 3)
#  define SIMD_RESTRICT __restrict__
#else
#  define SIMD_ALWAYS_INLINE inline
#  define SIMD_NOINLINE
#  define SIMD_LIKELY(x) (x)
#  define SIMD_UNLIKELY(x) (x)
#  define SIMD_PREFETCH_R(addr) ((void)(addr))
#  define SIMD_PREFETCH_W(addr) ((void)(addr))
#  define SIMD_RESTRICT
#endif

// Prevent the compiler from auto-vectorizing scalar reference functions so
// scalar vs SIMD comparisons reflect true algorithmic & ISA speedups.
// An empty volatile asm inside the loop emits 0 machine instructions while
// preventing LLVM/GCC loop vectorizers from vectorizing the reference loop.
#if defined(__GNUC__) || defined(__clang__)
#  define SIMD_NO_AUTOVEC_LOOP asm volatile("");
#else
#  define SIMD_NO_AUTOVEC_LOOP
#endif

#if defined(__clang__)
#  define SIMD_NO_AUTOVEC_FN __attribute__((noinline))
#elif defined(__GNUC__)
#  define SIMD_NO_AUTOVEC_FN __attribute__((noinline, optimize("no-tree-vectorize")))
#else
#  define SIMD_NO_AUTOVEC_FN
#endif

namespace simd_bench {

inline std::string detected_isa_summary() {
    std::string s;
#if SIMD_X86_64
    s += "x86_64 [";
#  if SIMD_HAS_AVX512
    s += "AVX512 ";
#  endif
#  if SIMD_HAS_AVX2
    s += "AVX2 ";
#  endif
#  if SIMD_HAS_SSE42
    s += "SSE4.2 ";
#  endif
#  if defined(__FMA__)
    s += "FMA ";
#  endif
#  if defined(__BMI2__)
    s += "BMI2 ";
#  endif
#  if SIMD_HAS_PCLMUL
    s += "PCLMUL ";
#  endif
    if (!s.empty() && s.back() == ' ') s.pop_back();
    s += "]";
#elif SIMD_ARM64
    s += "arm64 [NEON";
#  if defined(__ARM_FEATURE_CRC32)
    s += " CRC32";
#  endif
    s += "]";
#else
    s += "generic [scalar]";
#endif
    return s;
}

// Portable 64-byte aligned buffer (works identically on Linux and macOS)
template <typename T, size_t Alignment = 64>
struct AlignedAllocator {
    using value_type = T;

    AlignedAllocator() noexcept = default;
    template <typename U>
    AlignedAllocator(const AlignedAllocator<U, Alignment>&) noexcept {}

    template <typename U>
    struct rebind {
        using other = AlignedAllocator<U, Alignment>;
    };

    T* allocate(size_t n) {
        if (n == 0) return nullptr;
        void* ptr = nullptr;
        size_t bytes = n * sizeof(T);
        // Add 64 bytes padding to safely support unaligned vector tail loads when needed
        if (posix_memalign(&ptr, Alignment, bytes + 64) != 0 || ptr == nullptr) {
            throw std::bad_alloc();
        }
        return static_cast<T*>(ptr);
    }

    void deallocate(T* p, size_t) noexcept {
        std::free(p);
    }

    bool operator==(const AlignedAllocator&) const noexcept { return true; }
    bool operator!=(const AlignedAllocator&) const noexcept { return false; }
};

template <typename T>
using AlignedVector = std::vector<T, AlignedAllocator<T, 64>>;

// Portable count trailing zeros
SIMD_ALWAYS_INLINE int ctz32(uint32_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_ctz(x);
#else
    int n = 0;
    while ((x & 1u) == 0) { x >>= 1; ++n; }
    return n;
#endif
}

SIMD_ALWAYS_INLINE int ctz64(uint64_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_ctzll(x);
#else
    int n = 0;
    while ((x & 1ull) == 0) { x >>= 1; ++n; }
    return n;
#endif
}

SIMD_ALWAYS_INLINE int popcount64(uint64_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_popcountll(x);
#else
    int c = 0;
    while (x) { x &= (x - 1); ++c; }
    return c;
#endif
}

SIMD_ALWAYS_INLINE int popcount32(uint32_t x) {
#if defined(__GNUC__) || defined(__clang__)
    return __builtin_popcount(x);
#else
    int c = 0;
    while (x) { x &= (x - 1); ++c; }
    return c;
#endif
}

}  // namespace simd_bench
