cmake_minimum_required(VERSION 3.18)
project(simd_performance_research LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(ENABLE_NATIVE_SIMD "Enable host SIMD ISA flags (AVX2/SSE4.2 on x86_64, NEON+CRC32 on ARM64)" ON)
option(ENABLE_ARROW_BENCH "Build Apache Arrow SIMD benchmarks when Arrow is available" ON)
option(BUILD_TESTING "Build correctness tests" ON)

# On macOS, automatically include Homebrew search paths (Apple Silicon & Intel)
if(APPLE)
    foreach(_brew_prefix "/opt/homebrew" "/usr/local")
        if(EXISTS "${_brew_prefix}")
            list(APPEND CMAKE_PREFIX_PATH "${_brew_prefix}")
        endif()
    endforeach()
endif()

list(APPEND CMAKE_MODULE_PATH "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
include(SimdFlags)

# ---------------------------------------------------------------------------
# Google Benchmark (system package first, FetchContent fallback)
# ---------------------------------------------------------------------------
find_package(benchmark QUIET)
if(NOT benchmark_FOUND)
    message(STATUS "[Deps] System google/benchmark not found; fetching v1.8.3 via FetchContent...")
    include(FetchContent)
    set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_GTEST_TESTS OFF CACHE BOOL "" FORCE)
    set(BENCHMARK_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    FetchContent_Declare(
        googlebenchmark
        GIT_REPOSITORY https://github.com/google/benchmark.git
        GIT_TAG        v1.8.3
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(googlebenchmark)
else()
    message(STATUS "[Deps] Found system google/benchmark: ${benchmark_VERSION}")
endif()

# ---------------------------------------------------------------------------
# Optional: Apache Arrow C++ (Core + Compute + Acero)
# ---------------------------------------------------------------------------
set(HAS_ARROW FALSE)
set(HAS_ARROW_ACERO FALSE)
set(ARROW_LINK_LIBS "")

if(ENABLE_ARROW_BENCH)
    find_package(Arrow QUIET)
    if(Arrow_FOUND)
        set(HAS_ARROW TRUE)
        message(STATUS "[Deps] Found Apache Arrow C++: ${Arrow_VERSION}")
        if(TARGET Arrow::arrow_shared)
            list(APPEND ARROW_LINK_LIBS Arrow::arrow_shared)
        elseif(TARGET Arrow::arrow_static)
            list(APPEND ARROW_LINK_LIBS Arrow::arrow_static)
        endif()

        # Arrow >= 21 splits compute into ArrowCompute package
        find_package(ArrowCompute QUIET)
        if(ArrowCompute_FOUND)
            message(STATUS "[Deps] Found Apache ArrowCompute: ${ArrowCompute_VERSION}")
            if(TARGET ArrowCompute::arrow_compute_shared)
                list(APPEND ARROW_LINK_LIBS ArrowCompute::arrow_compute_shared)
            elseif(TARGET ArrowCompute::arrow_compute_static)
                list(APPEND ARROW_LINK_LIBS ArrowCompute::arrow_compute_static)
            endif()
        endif()

        find_package(ArrowAcero QUIET)
        if(ArrowAcero_FOUND)
            set(HAS_ARROW_ACERO TRUE)
            message(STATUS "[Deps] Found Apache ArrowAcero: ${ArrowAcero_VERSION}")
            if(TARGET ArrowAcero::arrow_acero_shared)
                list(APPEND ARROW_LINK_LIBS ArrowAcero::arrow_acero_shared)
            elseif(TARGET ArrowAcero::arrow_acero_static)
                list(APPEND ARROW_LINK_LIBS ArrowAcero::arrow_acero_static)
            endif()
        endif()
    else()
        message(WARNING
            "[Deps] Apache Arrow C++ not found. Arrow benchmarks will be skipped.\n"
            "  Linux (Ubuntu/Debian): install apache-arrow-apt-source then `sudo apt install libarrow-dev libarrow-compute-dev libarrow-acero-dev`\n"
            "  macOS: `brew install apache-arrow`")
    endif()
endif()

# ---------------------------------------------------------------------------
# Optional: xxHash (for real XXH3 SIMD comparison alongside custom SIMD hash)
# ---------------------------------------------------------------------------
find_path(XXHASH_INCLUDE_DIR xxhash.h)
find_library(XXHASH_LIBRARY NAMES xxhash)
set(HAS_XXHASH FALSE)
if(XXHASH_INCLUDE_DIR AND XXHASH_LIBRARY)
    set(HAS_XXHASH TRUE)
    message(STATUS "[Deps] Found xxHash: ${XXHASH_LIBRARY}")
endif()

# ---------------------------------------------------------------------------
# Core SIMD Kernel & Operator Library
# ---------------------------------------------------------------------------
add_library(simd_bench_core STATIC
    src/compute_ops.cpp
    src/memory_ops.cpp
    src/string_ops.cpp
    src/hash_ops.cpp
    src/filter_encoding_ops.cpp
    src/hash_aggregate.cpp
    src/hash_join.cpp
)

target_include_directories(simd_bench_core PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_options(simd_bench_core PUBLIC
    $<$<CONFIG:Release>:-O3>
    -Wall -Wextra -Wno-unused-parameter -Wno-unused-function
)

configure_simd_flags(simd_bench_core)

if(HAS_XXHASH)
    target_compile_definitions(simd_bench_core PUBLIC SIMD_BENCH_HAS_XXHASH=1)
    target_include_directories(simd_bench_core PUBLIC ${XXHASH_INCLUDE_DIR})
    target_link_libraries(simd_bench_core PUBLIC ${XXHASH_LIBRARY})
endif()

# ---------------------------------------------------------------------------
# Helper macro to register benchmark executables
# ---------------------------------------------------------------------------
function(add_simd_benchmark name)
    add_executable(${name} ${ARGN} benchmarks/bench_main.cpp)
    target_link_libraries(${name} PRIVATE simd_bench_core benchmark::benchmark)
endfunction()

# Individual focused benchmark binaries
add_simd_benchmark(bench_compute benchmarks/bench_compute.cpp)
add_simd_benchmark(bench_memory benchmarks/bench_memory.cpp)
add_simd_benchmark(bench_string benchmarks/bench_string.cpp)
add_simd_benchmark(bench_hash benchmarks/bench_hash.cpp)
add_simd_benchmark(bench_filter_encoding benchmarks/bench_filter_encoding.cpp)
add_simd_benchmark(bench_hash_aggregate benchmarks/bench_hash_aggregate.cpp)
add_simd_benchmark(bench_hash_join benchmarks/bench_hash_join.cpp)

# Unified benchmark binary containing all core & operator benchmarks
set(ALL_BENCH_SOURCES
    benchmarks/bench_compute.cpp
    benchmarks/bench_memory.cpp
    benchmarks/bench_string.cpp
    benchmarks/bench_hash.cpp
    benchmarks/bench_filter_encoding.cpp
    benchmarks/bench_hash_aggregate.cpp
    benchmarks/bench_hash_join.cpp
)

if(HAS_ARROW)
    add_simd_benchmark(bench_arrow benchmarks/bench_arrow.cpp)
    target_link_libraries(bench_arrow PRIVATE ${ARROW_LINK_LIBS})
    target_compile_definitions(bench_arrow PRIVATE SIMD_BENCH_HAS_ARROW=1)
    if(HAS_ARROW_ACERO)
        target_compile_definitions(bench_arrow PRIVATE SIMD_BENCH_HAS_ARROW_ACERO=1)
    endif()

    list(APPEND ALL_BENCH_SOURCES benchmarks/bench_arrow.cpp)
endif()

add_simd_benchmark(simd_bench_all ${ALL_BENCH_SOURCES})
if(HAS_ARROW)
    target_link_libraries(simd_bench_all PRIVATE ${ARROW_LINK_LIBS})
    target_compile_definitions(simd_bench_all PRIVATE SIMD_BENCH_HAS_ARROW=1)
    if(HAS_ARROW_ACERO)
        target_compile_definitions(simd_bench_all PRIVATE SIMD_BENCH_HAS_ARROW_ACERO=1)
    endif()
endif()

# ---------------------------------------------------------------------------
# Correctness Tests
# ---------------------------------------------------------------------------
if(BUILD_TESTING)
    enable_testing()
    add_executable(test_correctness tests/test_correctness.cpp)
    target_link_libraries(test_correctness PRIVATE simd_bench_core)
    if(HAS_ARROW)
        target_link_libraries(test_correctness PRIVATE ${ARROW_LINK_LIBS})
        target_compile_definitions(test_correctness PRIVATE SIMD_BENCH_HAS_ARROW=1)
    endif()
    add_test(NAME simd_correctness COMMAND test_correctness)
endif()
