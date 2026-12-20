#include <benchmark/benchmark.h>
#include "simd_bench/simd_config.h"

#include <cstdlib>
#include <iostream>
#include <string>

int main(int argc, char** argv) {
    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
        return 1;
    }

    const std::string compiled_isa = simd_bench::detected_isa_summary();
    const char* simd_lvl_env = std::getenv("ARROW_USER_SIMD_LEVEL");
    const std::string arrow_simd_level = (simd_lvl_env && simd_lvl_env[0] != '\0') ? simd_lvl_env : "unset";
#ifdef __VERSION__
    const std::string compiler_version = __VERSION__;
#else
    const std::string compiler_version = "unknown";
#endif
#ifdef NDEBUG
    const std::string assertions_mode = "disabled(NDEBUG)";
#else
    const std::string assertions_mode = "enabled";
#endif

    benchmark::AddCustomContext("simd_bench_compiled_isa", compiled_isa);
    benchmark::AddCustomContext("simd_bench_arrow_user_simd_level", arrow_simd_level);
    benchmark::AddCustomContext("simd_bench_compiler", compiler_version);
    benchmark::AddCustomContext("simd_bench_assertions", assertions_mode);

    std::cout << "=== SIMD Performance Research Benchmark ===" << std::endl;
    std::cout << "Compiled ISA : " << compiled_isa << std::endl;
    if (simd_lvl_env) {
        std::cout << "ARROW_USER_SIMD_LEVEL=" << simd_lvl_env << std::endl;
    }

    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
    return 0;
}
