#!/usr/bin/env bash
set -euo pipefail

BUILD_DIR="build"
REPS="${REPS:-1}"
MIN_TIME="${MIN_TIME:-0.2s}"
OUT_DIR="${OUT_DIR:-}"
SKIP_BUILD="${SKIP_BUILD:-0}"
BENCH_FILTER="${BENCH_FILTER:-}"

usage() {
    cat <<EOF
Usage: $0 [BUILD_DIR] [OPTIONS]

Options:
  --build-dir DIR      CMake build directory (default: build)
  --repetitions N      Number of Google Benchmark repetitions (default: \$REPS or 1)
  --min-time T         Minimum time per benchmark (default: \$MIN_TIME or 0.2s)
  --out-dir DIR        Directory to write per-binary JSON output files (default: \$OUT_DIR)
  --filter REGEX       Optional --benchmark_filter regex
  --skip-build         Skip CMake configure/build/ctest steps
  -h, --help           Show this help message
EOF
}

while [[ $# -gt 0 ]]; do
    case "$1" in
        --build-dir)
            BUILD_DIR="$2"; shift 2 ;;
        --build-dir=*)
            BUILD_DIR="${1#*=}"; shift ;;
        --repetitions|-r)
            REPS="$2"; shift 2 ;;
        --repetitions=*)
            REPS="${1#*=}"; shift ;;
        --min-time)
            MIN_TIME="$2"; shift 2 ;;
        --min-time=*)
            MIN_TIME="${1#*=}"; shift ;;
        --out-dir)
            OUT_DIR="$2"; shift 2 ;;
        --out-dir=*)
            OUT_DIR="${1#*=}"; shift ;;
        --filter)
            BENCH_FILTER="$2"; shift 2 ;;
        --filter=*)
            BENCH_FILTER="${1#*=}"; shift ;;
        --skip-build)
            SKIP_BUILD=1; shift ;;
        -h|--help)
            usage; exit 0 ;;
        -*)
            echo "Unknown option: $1" >&2; usage >&2; exit 2 ;;
        *)
            BUILD_DIR="$1"; shift ;;
    esac
done

JOBS="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

if [[ "${SKIP_BUILD}" != "1" ]]; then
    echo "=== Configuring CMake (${BUILD_DIR}) ==="
    cmake -S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release

    echo "=== Building (${JOBS} threads) ==="
    cmake --build "${BUILD_DIR}" -j "${JOBS}"

    echo "=== Running Correctness Tests ==="
    ctest --test-dir "${BUILD_DIR}" --output-on-failure
fi

if [[ -n "${OUT_DIR}" ]]; then
    mkdir -p "${OUT_DIR}"
fi

COMMON_ARGS=("--benchmark_min_time=${MIN_TIME}")
if [[ "${REPS}" -gt 1 ]]; then
    COMMON_ARGS+=("--benchmark_repetitions=${REPS}")
fi
if [[ -n "${BENCH_FILTER}" ]]; then
    COMMON_ARGS+=("--benchmark_filter=${BENCH_FILTER}")
fi

run_bin() {
    local bin="$1"
    local out_name="${2:-$1}"
    local extra_args=("${COMMON_ARGS[@]}")
    if [[ -n "${OUT_DIR}" ]]; then
        extra_args+=("--benchmark_out=${OUT_DIR}/${out_name}.json" "--benchmark_out_format=json")
    fi
    "./${BUILD_DIR}/${bin}" "${extra_args[@]}"
}

echo "=== Running Core, Text Parsing, Hash Libraries, Operator & Extended OLAP/Vector Benchmarks ==="
BENCH_BINS=(
    bench_compute
    bench_memory
    bench_string
    bench_hash
    bench_filter_encoding
    bench_text_parsing
    bench_hash_libs
    bench_hash_aggregate
    bench_hash_join
    bench_agg_filter_bitmap
    bench_codec_string
    bench_hashtable_bloom
    bench_sort_vector
)

for bin in "${BENCH_BINS[@]}"; do
    if [[ -x "./${BUILD_DIR}/${bin}" ]]; then
        echo ""
        echo ">>> Running ${bin} (reps=${REPS}, min_time=${MIN_TIME}) <<<"
        run_bin "${bin}" "${bin}"
    fi
done

if [[ -x "./${BUILD_DIR}/bench_arrow" ]]; then
    echo ""
    echo ">>> Running bench_arrow (ARROW_USER_SIMD_LEVEL=NONE, reps=${REPS}) <<<"
    ARROW_USER_SIMD_LEVEL=NONE run_bin "bench_arrow" "bench_arrow_none"
    echo ""
    echo ">>> Running bench_arrow (ARROW_USER_SIMD_LEVEL=DEFAULT/MAX, reps=${REPS}) <<<"
    run_bin "bench_arrow" "bench_arrow_simd"
fi
