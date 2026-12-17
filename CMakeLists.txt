cmake_minimum_required(VERSION 3.18)
project(simd_performance_research LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

option(ENABLE_NATIVE_SIMD "Enable host SIMD ISA flags (AVX2/SSE4.2 on x86_64, NEON+CRC32 on ARM64)" ON)
option(ENABLE_ARROW_BENCH "Build Apache Arrow/Parquet SIMD benchmarks when Arrow is available" ON)
option(ENABLE_EXT_SIMD_LIBS "Build external SIMD library benchmarks (simdjson, simdutf, XXH3, HighwayHash, LZ4, Snappy, RE2, Abseil, SimSIMD, CRoaring, Highway VQSort)" ON)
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
include(FetchContent)
include(CheckCXXSourceCompiles)

string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _PROC_LOWER)
set(IS_X86_64 FALSE)
set(IS_ARM64 FALSE)
if(_PROC_LOWER MATCHES "^(x86_64|amd64)$")
    set(IS_X86_64 TRUE)
elseif(_PROC_LOWER MATCHES "^(arm64|aarch64)$")
    set(IS_ARM64 TRUE)
endif()

# Detect host AVX2 and F16C capabilities independently for multi-ISA libraries (XXH3, HighwayHash, SimSIMD)
set(HOST_SUPPORTS_AVX2 FALSE)
set(HOST_SUPPORTS_F16C FALSE)
if(IS_X86_64 AND ENABLE_NATIVE_SIMD)
    if(APPLE)
        execute_process(
            COMMAND sysctl -n hw.optional.avx2_0
            OUTPUT_VARIABLE _SYSCTL_AVX2
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        execute_process(
            COMMAND sysctl -n hw.optional.f16c
            OUTPUT_VARIABLE _SYSCTL_F16C
            OUTPUT_STRIP_TRAILING_WHITESPACE
            ERROR_QUIET
        )
        if("${_SYSCTL_AVX2}" STREQUAL "1")
            set(HOST_SUPPORTS_AVX2 TRUE)
            set(HOST_SUPPORTS_F16C TRUE)
        endif()
        if("${_SYSCTL_F16C}" STREQUAL "1")
            set(HOST_SUPPORTS_F16C TRUE)
        endif()
    elseif(EXISTS "/proc/cpuinfo")
        file(READ "/proc/cpuinfo" _CPUINFO)
        if(_CPUINFO MATCHES "avx2")
            set(HOST_SUPPORTS_AVX2 TRUE)
        endif()
        if(_CPUINFO MATCHES "f16c")
            set(HOST_SUPPORTS_F16C TRUE)
        endif()
    else()
        set(HOST_SUPPORTS_AVX2 TRUE)
        set(HOST_SUPPORTS_F16C TRUE)
    endif()
endif()

# ---------------------------------------------------------------------------
# Google Benchmark (system package first, FetchContent fallback)
# ---------------------------------------------------------------------------
find_package(benchmark QUIET)
if(NOT benchmark_FOUND)
    message(STATUS "[Deps] System google/benchmark not found; fetching v1.8.3 via FetchContent...")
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
# Optional: Apache Arrow C++ (Core + Compute + Acero + Parquet + CSV + Hashing32)
# ---------------------------------------------------------------------------
set(HAS_ARROW FALSE)
set(HAS_ARROW_ACERO FALSE)
set(HAS_ARROW_CSV FALSE)
set(HAS_ARROW_HASHING32 FALSE)
set(HAS_PARQUET FALSE)
set(ARROW_LINK_LIBS "")
set(PARQUET_TARGET "")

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

        find_package(Parquet QUIET)
        if(Parquet_FOUND)
            if(TARGET Parquet::parquet_shared)
                set(PARQUET_TARGET Parquet::parquet_shared)
                set(HAS_PARQUET TRUE)
                message(STATUS "[Deps] Found Apache Parquet: ${Parquet_VERSION} (Parquet::parquet_shared)")
            elseif(TARGET Parquet::parquet_static)
                set(PARQUET_TARGET Parquet::parquet_static)
                set(HAS_PARQUET TRUE)
                message(STATUS "[Deps] Found Apache Parquet: ${Parquet_VERSION} (Parquet::parquet_static)")
            endif()
        endif()

        # Check Arrow CSV API availability
        set(_SAVED_REQ_LIBS "${CMAKE_REQUIRED_LIBRARIES}")
        set(_SAVED_REQ_FLAGS "${CMAKE_REQUIRED_FLAGS}")
        set(CMAKE_REQUIRED_LIBRARIES ${ARROW_LINK_LIBS})
        set(CMAKE_REQUIRED_FLAGS "-std=c++17")
        check_cxx_source_compiles("
            #include <arrow/csv/api.h>
            #include <arrow/csv/parser.h>
            int main() {
                auto opts = arrow::csv::ParseOptions::Defaults();
                arrow::csv::BlockParser parser(opts);
                return parser.num_rows();
            }
        " ARROW_CSV_WORKS)
        if(ARROW_CSV_WORKS)
            set(HAS_ARROW_CSV TRUE)
            message(STATUS "[Deps] Apache Arrow CSV reader & BlockParser: AVAILABLE")
        endif()

        # Check exported Arrow Compute Hashing32 / Hashing64 symbols
        check_cxx_source_compiles("
            #include <cstdint>
            namespace arrow { namespace compute {
            class Hashing32 {
             public:
              static void HashFixed(int64_t, bool, uint32_t, uint64_t, const uint8_t*, uint32_t*, uint32_t*);
              static void HashVarLen(int64_t, bool, uint32_t, const uint32_t*, const uint8_t*, uint32_t*, uint32_t*);
            };
            class Hashing64 {
             public:
              static void HashFixed(bool, uint32_t, uint64_t, const uint8_t*, uint64_t*);
              static void HashVarLen(bool, uint32_t, const uint32_t*, const uint8_t*, uint64_t*);
            };
            }}
            int main() {
                uint8_t k[16] = {}; uint32_t h32[1] = {}; uint64_t h64[1] = {}; uint32_t off[2] = {0, 16};
                arrow::compute::Hashing32::HashFixed(0, false, 1, 16, k, h32, nullptr);
                arrow::compute::Hashing32::HashVarLen(0, false, 1, off, k, h32, nullptr);
                arrow::compute::Hashing64::HashFixed(false, 1, 16, k, h64);
                arrow::compute::Hashing64::HashVarLen(false, 1, off, k, h64);
                return static_cast<int>(h32[0] ^ h64[0]);
            }
        " ARROW_HASHING32_WORKS)
        if(ARROW_HASHING32_WORKS)
            set(HAS_ARROW_HASHING32 TRUE)
            message(STATUS "[Deps] Apache Arrow Compute Hashing32/Hashing64 symbols: AVAILABLE")
        else()
            message(STATUS "[Deps] Apache Arrow Compute Hashing32 symbols not exported in this Arrow build")
        endif()
        set(CMAKE_REQUIRED_LIBRARIES "${_SAVED_REQ_LIBS}")
        set(CMAKE_REQUIRED_FLAGS "${_SAVED_REQ_FLAGS}")
    else()
        message(WARNING
            "[Deps] Apache Arrow C++ not found. Arrow benchmarks will be skipped.\n"
            "  Linux (Ubuntu/Debian): install apache-arrow-apt-source then `sudo apt install libarrow-dev libarrow-compute-dev libarrow-acero-dev`\n"
            "  macOS: `brew install apache-arrow`")
    endif()
endif()

# ---------------------------------------------------------------------------
# Optional: xxHash (system header or FetchContent v0.8.4)
# ---------------------------------------------------------------------------
find_path(XXHASH_INCLUDE_DIR xxhash.h)
find_library(XXHASH_LIBRARY NAMES xxhash)
set(HAS_XXHASH FALSE)
if(XXHASH_INCLUDE_DIR AND XXHASH_LIBRARY)
    set(HAS_XXHASH TRUE)
    message(STATUS "[Deps] Found system xxHash: ${XXHASH_LIBRARY}")
endif()

# ---------------------------------------------------------------------------
# External SIMD & OLAP/Vector Libraries
# ---------------------------------------------------------------------------
set(HAS_SIMDJSON FALSE)
set(HAS_SIMDUTF FALSE)
set(HAS_NLOHMANN_JSON FALSE)
set(HAS_XXH3_MULTI_ISA FALSE)
set(HAS_HIGHWAYHASH FALSE)
set(HAS_LZ4 FALSE)
set(HAS_SNAPPY FALSE)
set(HAS_RE2 FALSE)
set(HAS_ABSL FALSE)
set(HAS_SIMSIMD FALSE)
set(HAS_ROARING FALSE)
set(HAS_HWY_VQSORT FALSE)

set(SIMDJSON_TARGET "")
set(SIMDUTF_TARGET "")
set(NLOHMANN_TARGET "")
set(LZ4_TARGET "")
set(SNAPPY_TARGET "")
set(RE2_TARGET "")
set(ABSL_TARGET "")
set(SIMSIMD_INCLUDE_DIR "")
set(ROARING_TARGET "")
set(HWY_VQSORT_TARGET "")

if(ENABLE_EXT_SIMD_LIBS)
    # 1. simdjson (system package first, FetchContent v5.4.1 fallback)
    find_package(simdjson QUIET)
    if(simdjson_FOUND)
        set(SIMDJSON_TARGET simdjson::simdjson)
        set(HAS_SIMDJSON TRUE)
        message(STATUS "[Deps] Found system simdjson: ${simdjson_VERSION}")
    else()
        message(STATUS "[Deps] Fetching simdjson v5.4.1 via FetchContent...")
        set(SIMDJSON_DEVELOPER_MODE OFF CACHE BOOL "" FORCE)
        set(SIMDJSON_BUILD_TOOLS OFF CACHE BOOL "" FORCE)
        set(SIMDJSON_SINGLEHEADER OFF CACHE BOOL "" FORCE)
        set(SIMDJSON_INSTALL OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(
            simdjson
            GIT_REPOSITORY https://github.com/simdjson/simdjson.git
            GIT_TAG        v5.4.1
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(simdjson)
        set(SIMDJSON_TARGET simdjson::simdjson)
        set(HAS_SIMDJSON TRUE)
    endif()

    # 2. simdutf (system package first, FetchContent v9.5.1 fallback)
    find_package(simdutf QUIET)
    if(simdutf_FOUND)
        if(TARGET simdutf::simdutf)
            set(SIMDUTF_TARGET simdutf::simdutf)
        else()
            set(SIMDUTF_TARGET simdutf)
        endif()
        set(HAS_SIMDUTF TRUE)
        message(STATUS "[Deps] Found system simdutf: ${simdutf_VERSION}")
    else()
        message(STATUS "[Deps] Fetching simdutf v9.5.1 via FetchContent...")
        set(SIMDUTF_TESTS OFF CACHE BOOL "" FORCE)
        set(SIMDUTF_TOOLS OFF CACHE BOOL "" FORCE)
        set(SIMDUTF_BENCHMARKS OFF CACHE BOOL "" FORCE)
        set(SIMDUTF_ICONV OFF CACHE BOOL "" FORCE)
        set(SIMDUTF_ALWAYS_INCLUDE_FALLBACK ON CACHE BOOL "" FORCE)
        FetchContent_Declare(
            simdutf
            GIT_REPOSITORY https://github.com/simdutf/simdutf.git
            GIT_TAG        v9.5.1
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(simdutf)
        if(TARGET simdutf::simdutf)
            set(SIMDUTF_TARGET simdutf::simdutf)
        else()
            set(SIMDUTF_TARGET simdutf)
        endif()
        set(HAS_SIMDUTF TRUE)
    endif()

    # 3. nlohmann_json (scalar JSON baseline)
    find_package(nlohmann_json QUIET)
    if(nlohmann_json_FOUND)
        set(NLOHMANN_TARGET nlohmann_json::nlohmann_json)
        set(HAS_NLOHMANN_JSON TRUE)
        message(STATUS "[Deps] Found system nlohmann_json: ${nlohmann_json_VERSION}")
    else()
        message(STATUS "[Deps] Fetching nlohmann/json v3.11.3 via FetchContent...")
        set(JSON_BuildTests OFF CACHE BOOL "" FORCE)
        set(JSON_Install OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(
            nlohmann_json
            GIT_REPOSITORY https://github.com/nlohmann/json.git
            GIT_TAG        v3.11.3
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(nlohmann_json)
        set(NLOHMANN_TARGET nlohmann_json::nlohmann_json)
        set(HAS_NLOHMANN_JSON TRUE)
    endif()

    # 4. xxHash multi-ISA library (XXH_SCALAR / XXH_SSE2 / XXH_AVX2 / XXH_NEON)
    if(NOT XXHASH_INCLUDE_DIR)
        message(STATUS "[Deps] Fetching xxHash v0.8.4 headers via FetchContent...")
        FetchContent_Declare(
            xxhash_src
            GIT_REPOSITORY https://github.com/Cyan4973/xxHash.git
            GIT_TAG        v0.8.4
            GIT_SHALLOW    TRUE
        )
        FetchContent_GetProperties(xxhash_src)
        if(NOT xxhash_src_POPULATED)
            FetchContent_Populate(xxhash_src)
        endif()
        set(XXH3_HEADER_DIR "${xxhash_src_SOURCE_DIR}")
    else()
        set(XXH3_HEADER_DIR "${XXHASH_INCLUDE_DIR}")
    endif()

    set(XXH3_SOURCES src/xxh3_scalar.cpp)
    set(XXH3_DEFS SIMD_BENCH_HAS_XXH3_MULTI_ISA=1)
    set_source_files_properties(src/xxh3_scalar.cpp PROPERTIES COMPILE_OPTIONS "-O3;-fno-tree-vectorize")
    if(IS_X86_64)
        list(APPEND XXH3_SOURCES src/xxh3_sse2.cpp)
        list(APPEND XXH3_DEFS SIMD_BENCH_HAS_XXH3_SSE2=1)
        set_source_files_properties(src/xxh3_sse2.cpp PROPERTIES COMPILE_OPTIONS "-O3;-msse2")
        if(HOST_SUPPORTS_AVX2)
            list(APPEND XXH3_SOURCES src/xxh3_avx2.cpp)
            list(APPEND XXH3_DEFS SIMD_BENCH_HAS_XXH3_AVX2=1)
            set_source_files_properties(src/xxh3_avx2.cpp PROPERTIES COMPILE_OPTIONS "-O3;-mavx2")
        endif()
    elseif(IS_ARM64)
        list(APPEND XXH3_SOURCES src/xxh3_neon.cpp)
        list(APPEND XXH3_DEFS SIMD_BENCH_HAS_XXH3_NEON=1)
        set_source_files_properties(src/xxh3_neon.cpp PROPERTIES COMPILE_OPTIONS "-O3")
    endif()

    add_library(xxh3_multi_isa STATIC ${XXH3_SOURCES})
    target_include_directories(xxh3_multi_isa
        PUBLIC  ${CMAKE_CURRENT_SOURCE_DIR}/include
        PRIVATE ${XXH3_HEADER_DIR}
    )
    target_compile_definitions(xxh3_multi_isa PUBLIC ${XXH3_DEFS})
    set(HAS_XXH3_MULTI_ISA TRUE)
    message(STATUS "[Deps] Configured xxh3_multi_isa (${XXH3_DEFS})")

    # 5. Google HighwayHash (Portable + SSE4.1 + AVX2 / NEON + SipHash baseline)
    message(STATUS "[Deps] Fetching google/highwayhash via FetchContent...")
    FetchContent_Declare(
        highwayhash_src
        GIT_REPOSITORY https://github.com/google/highwayhash.git
        GIT_TAG        f8381f3331d9c56a9792f9b4a35f61c41108c39e
    )
    FetchContent_GetProperties(highwayhash_src)
    if(NOT highwayhash_src_POPULATED)
        FetchContent_Populate(highwayhash_src)
    endif()

    set(HH_DIR "${highwayhash_src_SOURCE_DIR}/highwayhash")
    set(HH_SRCS
        ${HH_DIR}/arch_specific.cc
        ${HH_DIR}/instruction_sets.cc
        ${HH_DIR}/hh_portable.cc
        ${HH_DIR}/sip_hash.cc
        ${HH_DIR}/sip_tree_hash.cc
        ${HH_DIR}/scalar_sip_tree_hash.cc
    )
    set(HH_DEFS SIMD_BENCH_HAS_HIGHWAYHASH=1)
    set_source_files_properties(${HH_DIR}/hh_portable.cc PROPERTIES COMPILE_OPTIONS "-O3;-fno-tree-vectorize")

    if(IS_X86_64)
        # Compile SSE4.1 and AVX2 targets unconditionally on x86_64 so HighwayHash's
        # runtime CPUID dispatcher (InstructionSets::Run) always links cleanly, even
        # when ENABLE_NATIVE_SIMD=OFF. Direct AVX2 benchmarks remain gated on HOST_SUPPORTS_AVX2.
        list(APPEND HH_SRCS ${HH_DIR}/hh_sse41.cc ${HH_DIR}/hh_avx2.cc)
        list(APPEND HH_DEFS SIMD_BENCH_HAS_HH_SSE41=1)
        set_source_files_properties(${HH_DIR}/hh_sse41.cc PROPERTIES COMPILE_OPTIONS "-O3;-msse4.1")
        set_source_files_properties(${HH_DIR}/hh_avx2.cc PROPERTIES COMPILE_OPTIONS "-O3;-mavx2")
        if(HOST_SUPPORTS_AVX2)
            list(APPEND HH_DEFS SIMD_BENCH_HAS_HH_AVX2=1)
        endif()
    elseif(IS_ARM64)
        list(APPEND HH_SRCS ${HH_DIR}/hh_neon.cc)
        list(APPEND HH_DEFS SIMD_BENCH_HAS_HH_NEON=1)
        set_source_files_properties(${HH_DIR}/hh_neon.cc PROPERTIES COMPILE_OPTIONS "-O3")
    endif()

    add_library(highwayhash_core STATIC ${HH_SRCS})
    target_include_directories(highwayhash_core PUBLIC ${highwayhash_src_SOURCE_DIR})
    target_compile_options(highwayhash_core PRIVATE -O3 -Wno-unused-parameter -Wno-sign-compare -Wno-missing-field-initializers -Wno-deprecated-declarations)
    target_compile_definitions(highwayhash_core PUBLIC ${HH_DEFS})
    set(HAS_HIGHWAYHASH TRUE)
    message(STATUS "[Deps] Configured highwayhash_core (${HH_DEFS})")

    find_package(PkgConfig QUIET)

    # 6. LZ4 (system library / pkg-config)
    find_path(LZ4_INCLUDE_DIR lz4.h)
    find_library(LZ4_LIBRARY NAMES lz4)
    if(LZ4_INCLUDE_DIR AND LZ4_LIBRARY)
        set(HAS_LZ4 TRUE)
        message(STATUS "[Deps] Found system LZ4: ${LZ4_LIBRARY}")
    elseif(PkgConfig_FOUND)
        pkg_check_modules(PC_LZ4 QUIET IMPORTED_TARGET liblz4)
        if(PC_LZ4_FOUND)
            set(LZ4_TARGET PkgConfig::PC_LZ4)
            set(HAS_LZ4 TRUE)
            message(STATUS "[Deps] Found system LZ4 via pkg-config: ${PC_LZ4_VERSION}")
        endif()
    endif()

    # 7. Snappy (system package first, FetchContent google/snappy 1.3.1 fallback)
    find_package(Snappy QUIET)
    if(Snappy_FOUND AND TARGET Snappy::snappy)
        set(SNAPPY_TARGET Snappy::snappy)
        set(HAS_SNAPPY TRUE)
        message(STATUS "[Deps] Found system Snappy: ${Snappy_VERSION}")
    else()
        message(STATUS "[Deps] System Snappy not found; fetching google/snappy 1.3.1 via FetchContent...")
        set(SNAPPY_BUILD_TESTS OFF CACHE BOOL "" FORCE)
        set(SNAPPY_BUILD_BENCHMARKS OFF CACHE BOOL "" FORCE)
        set(SNAPPY_INSTALL OFF CACHE BOOL "" FORCE)
        FetchContent_Declare(
            snappy
            GIT_REPOSITORY https://github.com/google/snappy.git
            GIT_TAG        1.3.1
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(snappy)
        if(TARGET Snappy::snappy)
            set(SNAPPY_TARGET Snappy::snappy)
        else()
            set(SNAPPY_TARGET snappy)
        endif()
        set(HAS_SNAPPY TRUE)
        message(STATUS "[Deps] Configured Snappy 1.3.1 (${SNAPPY_TARGET})")
    endif()

    # 8. RE2 (system CMake package, pkg-config, or header+lib)
    find_package(re2 QUIET)
    if(re2_FOUND AND TARGET re2::re2)
        set(RE2_TARGET re2::re2)
        set(HAS_RE2 TRUE)
        message(STATUS "[Deps] Found system RE2: ${re2_VERSION}")
    else()
        if(PkgConfig_FOUND)
            pkg_check_modules(PC_RE2 QUIET IMPORTED_TARGET re2)
        endif()
        if(PC_RE2_FOUND)
            set(RE2_TARGET PkgConfig::PC_RE2)
            set(HAS_RE2 TRUE)
            message(STATUS "[Deps] Found system RE2 via pkg-config: ${PC_RE2_VERSION}")
        else()
            find_path(RE2_INCLUDE_DIR re2/re2.h)
            find_library(RE2_LIBRARY NAMES re2)
            if(RE2_INCLUDE_DIR AND RE2_LIBRARY)
                set(HAS_RE2 TRUE)
                message(STATUS "[Deps] Found system RE2: ${RE2_LIBRARY}")
            endif()
        endif()
    endif()

    # 9. Abseil (system package only; do NOT FetchContent abseil-cpp)
    find_package(absl QUIET)
    if(absl_FOUND AND TARGET absl::flat_hash_map)
        set(ABSL_TARGET absl::flat_hash_map)
        set(HAS_ABSL TRUE)
        message(STATUS "[Deps] Found system Abseil: ${absl_VERSION} (absl::flat_hash_map)")
    else()
        message(STATUS "[Deps] System Abseil not found; skipping absl::flat_hash_map benchmarks")
    endif()

    # 10. SimSIMD v6.5.16 (header-only; PIN v6.5.16 because v7.x renamed to numkong)
    message(STATUS "[Deps] Fetching ashvardanian/SimSIMD v6.5.16 via FetchContent...")
    FetchContent_Declare(
        simsimd
        GIT_REPOSITORY https://github.com/ashvardanian/SimSIMD.git
        GIT_TAG        v6.5.16
        GIT_SHALLOW    TRUE
    )
    FetchContent_GetProperties(simsimd)
    if(NOT simsimd_POPULATED)
        FetchContent_Populate(simsimd)
    endif()
    set(SIMSIMD_INCLUDE_DIR "${simsimd_SOURCE_DIR}/include")
    set(HAS_SIMSIMD TRUE)
    message(STATUS "[Deps] Configured SimSIMD v6.5.16 header-only (${SIMSIMD_INCLUDE_DIR})")

    # 11. CRoaring (system package first, FetchContent v5.6.1 fallback)
    find_package(roaring QUIET)
    if(roaring_FOUND AND TARGET roaring::roaring)
        set(ROARING_TARGET roaring::roaring)
        set(HAS_ROARING TRUE)
        message(STATUS "[Deps] Found system CRoaring: ${roaring_VERSION}")
    else()
        message(STATUS "[Deps] Fetching RoaringBitmap/CRoaring v5.6.1 via FetchContent...")
        set(ENABLE_ROARING_TESTS OFF CACHE BOOL "" FORCE)
        set(ENABLE_ROARING_BENCHMARKS OFF CACHE BOOL "" FORCE)
        set(ENABLE_ROARING_MICROBENCHMARKS OFF CACHE BOOL "" FORCE)
        set(ROARING_USE_CPM OFF CACHE BOOL "" FORCE)
        set(ROARING_BUILD_STATIC ON CACHE BOOL "" FORCE)
        FetchContent_Declare(
            croaring
            GIT_REPOSITORY https://github.com/RoaringBitmap/CRoaring.git
            GIT_TAG        v5.6.1
            GIT_SHALLOW    TRUE
        )
        FetchContent_MakeAvailable(croaring)
        if(TARGET roaring::roaring)
            set(ROARING_TARGET roaring::roaring)
        else()
            set(ROARING_TARGET roaring)
        endif()
        set(HAS_ROARING TRUE)
        message(STATUS "[Deps] Configured CRoaring v5.6.1 (${ROARING_TARGET})")
    endif()

    # 12. Google Highway VQSort (FetchContent PIN 1.4.0)
    message(STATUS "[Deps] Fetching google/highway 1.4.0 via FetchContent...")
    set(HWY_ENABLE_TESTS OFF CACHE BOOL "" FORCE)
    set(HWY_ENABLE_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(HWY_ENABLE_INSTALL OFF CACHE BOOL "" FORCE)
    set(HWY_ENABLE_CONTRIB ON CACHE BOOL "" FORCE)
    FetchContent_Declare(
        highway
        GIT_REPOSITORY https://github.com/google/highway.git
        GIT_TAG        1.4.0
        GIT_SHALLOW    TRUE
    )
    FetchContent_MakeAvailable(highway)
    if(TARGET hwy::hwy_contrib)
        set(HWY_VQSORT_TARGET hwy::hwy_contrib)
    else()
        set(HWY_VQSORT_TARGET hwy_contrib)
    endif()
    set(HAS_HWY_VQSORT TRUE)
    message(STATUS "[Deps] Configured Google Highway VQSort 1.4.0 (${HWY_VQSORT_TARGET})")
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
    src/text_ops.cpp
    src/agg_filter_bitmap_ops.cpp
    src/codec_string_ops.cpp
    src/hashtable_bloom_ops.cpp
    src/sort_vector_ops.cpp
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

# Helper to attach optional Arrow + External SIMD library dependencies to a target.
# Static FetchContent libraries (especially simdjson) MUST be linked BEFORE Arrow/Parquet
# shared libraries: Ubuntu's libparquet.so.2600 bundles and exports older simdjson symbols
# that otherwise hijack v5.4.1 calls and cause ABI crashes (CAPACITY / SIGSEGV).
function(link_optional_simd_libs target_name)
    if(HAS_SIMDJSON)
        target_link_libraries(${target_name} PRIVATE ${SIMDJSON_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_SIMDJSON=1)
    endif()
    if(HAS_SIMDUTF)
        target_link_libraries(${target_name} PRIVATE ${SIMDUTF_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_SIMDUTF=1)
    endif()
    if(HAS_NLOHMANN_JSON)
        target_link_libraries(${target_name} PRIVATE ${NLOHMANN_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_NLOHMANN_JSON=1)
    endif()
    if(HAS_XXH3_MULTI_ISA)
        target_link_libraries(${target_name} PRIVATE xxh3_multi_isa)
    endif()
    if(HAS_HIGHWAYHASH)
        target_link_libraries(${target_name} PRIVATE highwayhash_core)
    endif()
    if(HAS_ARROW)
        target_link_libraries(${target_name} PRIVATE ${ARROW_LINK_LIBS})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ARROW=1)
        if(HAS_ARROW_ACERO)
            target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ARROW_ACERO=1)
        endif()
        if(HAS_ARROW_CSV)
            target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ARROW_CSV=1)
        endif()
        if(HAS_ARROW_HASHING32)
            target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ARROW_HASHING32=1)
        endif()
    endif()
    if(HAS_PARQUET)
        target_link_libraries(${target_name} PRIVATE ${PARQUET_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_PARQUET=1)
    endif()
    if(HAS_LZ4)
        if(LZ4_TARGET)
            target_link_libraries(${target_name} PRIVATE ${LZ4_TARGET})
        else()
            target_include_directories(${target_name} SYSTEM PRIVATE ${LZ4_INCLUDE_DIR})
            target_link_libraries(${target_name} PRIVATE ${LZ4_LIBRARY})
        endif()
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_LZ4=1)
    endif()
    if(HAS_SNAPPY)
        target_link_libraries(${target_name} PRIVATE ${SNAPPY_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_SNAPPY=1)
    endif()
    if(HAS_RE2)
        if(RE2_TARGET)
            target_link_libraries(${target_name} PRIVATE ${RE2_TARGET})
        else()
            target_include_directories(${target_name} SYSTEM PRIVATE ${RE2_INCLUDE_DIR})
            target_link_libraries(${target_name} PRIVATE ${RE2_LIBRARY})
        endif()
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_RE2=1)
    endif()
    if(HAS_ABSL)
        target_link_libraries(${target_name} PRIVATE ${ABSL_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ABSL=1)
    endif()
    if(HAS_SIMSIMD)
        target_include_directories(${target_name} SYSTEM PRIVATE ${SIMSIMD_INCLUDE_DIR})
        target_compile_definitions(${target_name} PRIVATE
            SIMD_BENCH_HAS_SIMSIMD=1
            SIMSIMD_DYNAMIC_DISPATCH=0
        )
        if(IS_X86_64 AND HOST_SUPPORTS_AVX2 AND HOST_SUPPORTS_F16C)
            target_compile_definitions(${target_name} PRIVATE SIMSIMD_TARGET_HASWELL=1)
        endif()
    endif()
    if(HAS_ROARING)
        target_link_libraries(${target_name} PRIVATE ${ROARING_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_ROARING=1)
    endif()
    if(HAS_HWY_VQSORT)
        target_link_libraries(${target_name} PRIVATE ${HWY_VQSORT_TARGET})
        target_compile_definitions(${target_name} PRIVATE SIMD_BENCH_HAS_HWY_VQSORT=1)
    endif()
endfunction()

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

# Text parsing benchmarks (simdjson, simdutf, Arrow CSV, scalar & AVX2/PCLMULQDQ)
add_simd_benchmark(bench_text_parsing benchmarks/bench_text_parsing.cpp)
link_optional_simd_libs(bench_text_parsing)

# Production hash library benchmarks (XXH3 multi-ISA, HighwayHash, Arrow Hashing32/64)
add_simd_benchmark(bench_hash_libs benchmarks/bench_hash_libs.cpp)
link_optional_simd_libs(bench_hash_libs)

# Extended OLAP & Vector benchmarks (Categories 1-8)
add_simd_benchmark(bench_agg_filter_bitmap benchmarks/bench_agg_filter_bitmap.cpp)
link_optional_simd_libs(bench_agg_filter_bitmap)

add_simd_benchmark(bench_codec_string benchmarks/bench_codec_string.cpp)
link_optional_simd_libs(bench_codec_string)

add_simd_benchmark(bench_hashtable_bloom benchmarks/bench_hashtable_bloom.cpp)
link_optional_simd_libs(bench_hashtable_bloom)

add_simd_benchmark(bench_sort_vector benchmarks/bench_sort_vector.cpp)
link_optional_simd_libs(bench_sort_vector)

# Unified benchmark binary containing all core, operator, Arrow, text-parsing, hash-lib & OLAP/vector benchmarks
set(ALL_BENCH_SOURCES
    benchmarks/bench_compute.cpp
    benchmarks/bench_memory.cpp
    benchmarks/bench_string.cpp
    benchmarks/bench_hash.cpp
    benchmarks/bench_filter_encoding.cpp
    benchmarks/bench_hash_aggregate.cpp
    benchmarks/bench_hash_join.cpp
    benchmarks/bench_text_parsing.cpp
    benchmarks/bench_hash_libs.cpp
    benchmarks/bench_agg_filter_bitmap.cpp
    benchmarks/bench_codec_string.cpp
    benchmarks/bench_hashtable_bloom.cpp
    benchmarks/bench_sort_vector.cpp
)

if(HAS_ARROW)
    add_simd_benchmark(bench_arrow benchmarks/bench_arrow.cpp)
    link_optional_simd_libs(bench_arrow)
    list(APPEND ALL_BENCH_SOURCES benchmarks/bench_arrow.cpp)
endif()

add_simd_benchmark(simd_bench_all ${ALL_BENCH_SOURCES})
link_optional_simd_libs(simd_bench_all)

# ---------------------------------------------------------------------------
# Correctness Tests
# ---------------------------------------------------------------------------
if(BUILD_TESTING)
    enable_testing()
    add_executable(test_correctness tests/test_correctness.cpp)
    target_link_libraries(test_correctness PRIVATE simd_bench_core)
    link_optional_simd_libs(test_correctness)
    add_test(NAME simd_correctness COMMAND test_correctness)
endif()
