#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="${1:-build}"
JOBS="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

echo "=== Configuring CMake (${BUILD_DIR}) ==="
cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release

echo "=== Building (${JOBS} threads) ==="
cmake --build "${BUILD_DIR}" -j "${JOBS}"

echo "=== Running Correctness Tests ==="
ctest --test-dir "${BUILD_DIR}" --output-on-failure

echo "=== Running Core, Text Parsing, Hash Libraries & Operator Benchmarks ==="
for bin in bench_compute bench_memory bench_string bench_hash bench_filter_encoding bench_text_parsing bench_hash_libs bench_hash_aggregate bench_hash_join; do
    echo ""
    echo ">>> Running ${bin} <<<"
    "./${BUILD_DIR}/${bin}" --benchmark_min_time=0.2s
done

if [[ -x "./${BUILD_DIR}/bench_arrow" ]]; then
    echo ""
    echo ">>> Running bench_arrow (ARROW_USER_SIMD_LEVEL=NONE) <<<"
    ARROW_USER_SIMD_LEVEL=NONE "./${BUILD_DIR}/bench_arrow" --benchmark_min_time=0.2s
    echo ""
    echo ">>> Running bench_arrow (ARROW_USER_SIMD_LEVEL=DEFAULT/MAX) <<<"
    "./${BUILD_DIR}/bench_arrow" --benchmark_min_time=0.2s
fi
