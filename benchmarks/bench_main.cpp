#include <benchmark/benchmark.h>
#include "simd_bench/simd_config.h"

#include <cstdlib>
#include <iostream>

int main(int argc, char** argv) {
    benchmark::Initialize(&argc, argv);
    if (benchmark::ReportUnrecognizedArguments(argc, argv)) {
        return 1;
    }

    std::cout << "=== SIMD Performance Research Benchmark ===" << std::endl;
    std::cout << "Compiled ISA : " << simd_bench::detected_isa_summary() << std::endl;
    if (const char* simd_lvl = std::getenv("ARROW_USER_SIMD_LEVEL")) {
        std::cout << "ARROW_USER_SIMD_LEVEL=" << simd_lvl << std::endl;
    }

    benchmark::RunSpecifiedBenchmarks();
    benchmark::Shutdown();
    return 0;
}
