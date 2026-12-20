#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "$0")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
cd "${REPO_ROOT}"

BUILD_DIR="build"
REPS="${REPS:-5}"
MIN_TIME="${MIN_TIME:-0.05s}"
RESULTS_ROOT="results/runs"
RUN_ID=""
OUT_DIR="${OUT_DIR:-}"
SKIP_BUILD="${SKIP_BUILD:-0}"
NO_ANALYZE=0
BENCH_FILTER="${BENCH_FILTER:-}"
SUITES_ARG=""
LIST_SUITES=0
PIN_CPU=""

# Suite format: suite|binary|arrow_user_simd_level|default_filter
# Suites 1-13: core, text parsing, hash libraries, OLAP operators & extended categories 1-8.
# Suites 14-19: Apache Arrow runtime SIMD dispatch (default vs NONE).
SUITE_SPECS=(
    "bench_compute|bench_compute||"
    "bench_memory|bench_memory||"
    "bench_string|bench_string||"
    "bench_hash|bench_hash||"
    "bench_filter_encoding|bench_filter_encoding||"
    "bench_text_parsing|bench_text_parsing||"
    "bench_hash_libs|bench_hash_libs||"
    "bench_hash_aggregate|bench_hash_aggregate||"
    "bench_hash_join|bench_hash_join||"
    "bench_agg_filter_bitmap|bench_agg_filter_bitmap||"
    "bench_codec_string|bench_codec_string||"
    "bench_hashtable_bloom|bench_hashtable_bloom||"
    "bench_sort_vector|bench_sort_vector||"
    "bench_arrow_simd|bench_arrow||"
    "bench_arrow_none|bench_arrow|NONE|"
    "bench_text_parsing_arrow_none|bench_text_parsing|NONE|Arrow"
    "bench_hash_libs_arrow_none|bench_hash_libs|NONE|Arrow"
    "bench_agg_arrow_none|bench_agg_filter_bitmap|NONE|Arrow"
    "bench_codec_arrow_none|bench_codec_string|NONE|Arrow"
)

# Binaries included in the simd_bench_all union coverage check
COVERAGE_BINS=(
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
    bench_arrow
)

usage() {
    cat <<EOF
Usage: $0 [BUILD_DIR] [OPTIONS]

Options:
  --build-dir DIR      CMake build directory (default: build)
  --repetitions|-r N   Google Benchmark repetitions (default: \$REPS or 5)
  --min-time T         Minimum time per benchmark (default: \$MIN_TIME or 0.05s)
  --results-root DIR   Root directory for timestamped runs (default: results/runs)
  --run-id ID          Explicit run_id under --results-root (default: auto)
  --out-dir DIR        Explicit run directory (overrides --results-root/--run-id;
                       JSON outputs land in DIR/json/)
  --filter REGEX       Optional --benchmark_filter regex (skips suites 16-19 that
                       already require their own filter)
  --suites a,b,c       Comma-separated subset of suite names to execute
  --list-suites        Print the suite table and exit
  --skip-build         Skip CMake configure/build/ctest steps
  --no-analyze         Skip running scripts/analyze_benchmarks.py
  --pin-cpu N          Pin benchmark processes via taskset -c N (if available)
  -h, --help           Show this help message
EOF
}

print_suites() {
    printf "%-32s %-25s %-12s %s\n" "SUITE" "BINARY" "ARROW_LEVEL" "DEFAULT_FILTER"
    printf "%-32s %-25s %-12s %s\n" "-----" "------" "-----------" "--------------"
    local spec suite bin arrow flt
    for spec in "${SUITE_SPECS[@]}"; do
        IFS='|' read -r suite bin arrow flt <<< "${spec}"
        printf "%-32s %-25s %-12s %s\n" "${suite}" "${bin}" "${arrow:-default}" "${flt:--}"
    done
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
        --results-root)
            RESULTS_ROOT="$2"; shift 2 ;;
        --results-root=*)
            RESULTS_ROOT="${1#*=}"; shift ;;
        --run-id)
            RUN_ID="$2"; shift 2 ;;
        --run-id=*)
            RUN_ID="${1#*=}"; shift ;;
        --out-dir)
            OUT_DIR="$2"; shift 2 ;;
        --out-dir=*)
            OUT_DIR="${1#*=}"; shift ;;
        --filter)
            BENCH_FILTER="$2"; shift 2 ;;
        --filter=*)
            BENCH_FILTER="${1#*=}"; shift ;;
        --suites)
            SUITES_ARG="$2"; shift 2 ;;
        --suites=*)
            SUITES_ARG="${1#*=}"; shift ;;
        --list-suites)
            LIST_SUITES=1; shift ;;
        --skip-build)
            SKIP_BUILD=1; shift ;;
        --no-analyze)
            NO_ANALYZE=1; shift ;;
        --pin-cpu)
            PIN_CPU="$2"; shift 2 ;;
        --pin-cpu=*)
            PIN_CPU="${1#*=}"; shift ;;
        -h|--help)
            usage; exit 0 ;;
        -*)
            echo "Unknown option: $1" >&2; usage >&2; exit 2 ;;
        *)
            BUILD_DIR="$1"; shift ;;
    esac
done

if [[ "${LIST_SUITES}" == "1" ]]; then
    print_suites
    exit 0
fi

now_utc() {
    date -u +"%Y-%m-%dT%H:%M:%SZ"
}

now_epoch() {
    python3 -c 'import time; print(f"{time.time():.3f}")'
}

read_loadavg() {
    if [[ -r /proc/loadavg ]]; then
        awk '{print $1, $2, $3}' /proc/loadavg
    elif command -v sysctl >/dev/null 2>&1; then
        sysctl -n vm.loadavg 2>/dev/null | tr -d '{}' | awk '{print $1, $2, $3}' || echo ""
    else
        echo ""
    fi
}

generate_cpu_tag() {
    python3 - <<'PY'
import platform, re, subprocess
from pathlib import Path

model = ""
flags = set()
cpuinfo = Path("/proc/cpuinfo")
if cpuinfo.is_file():
    for line in cpuinfo.read_text(encoding="utf-8", errors="replace").splitlines():
        if ":" not in line:
            continue
        k, v = line.split(":", 1)
        kl = k.strip().lower()
        if not model and kl in ("model name", "hardware"):
            model = v.strip()
        if kl in ("flags", "features"):
            flags.update(t.lower() for t in v.split())
elif platform.system() == "Darwin":
    try:
        model = subprocess.check_output(["sysctl", "-n", "machdep.cpu.brand_string"], text=True).strip()
    except Exception:
        model = ""
    for key in ("machdep.cpu.features", "machdep.cpu.leaf7_features"):
        try:
            out = subprocess.check_output(["sysctl", "-n", key], text=True)
            flags.update(t.lower() for t in out.split())
        except Exception:
            pass

tag = model or platform.machine() or "unknown"
tag = re.sub(r"\(r\)|\(tm\)", "", tag, flags=re.IGNORECASE)
tag = re.sub(r"\bcpu\b", "", tag, flags=re.IGNORECASE)
tag = tag.replace("@", " ").lower()
tag = re.sub(r"\s+", "-", tag)
tag = re.sub(r"[^a-z0-9.-]", "-", tag)
tag = re.sub(r"-+", "-", tag).strip("-") or "unknown"

arch = platform.machine().lower()
if "avx512f" in flags:
    isa = "avx512"
elif "avx2" in flags:
    isa = "avx2"
elif arch in ("arm64", "aarch64"):
    isa = "neon"
else:
    isa = "scalar"

print(f"{tag}-{isa}")
PY
}

is_suite_selected() {
    local target="$1"
    if [[ -z "${SUITES_ARG}" ]]; then
        return 0
    fi
    local IFS=','
    local item
    for item in ${SUITES_ARG}; do
        if [[ "${item}" == "${target}" ]]; then
            return 0
        fi
    done
    return 1
}

RUN_ID_EXPLICIT=0
if [[ -n "${RUN_ID}" ]]; then
    RUN_ID_EXPLICIT=1
fi
if [[ -z "${RUN_ID}" ]]; then
    TS_ID="$(date -u +"%Y%m%dT%H%M%SZ")"
    CPU_TAG="$(generate_cpu_tag)"
    RUN_ID="${TS_ID}_${CPU_TAG}_r${REPS}"
fi

if [[ -n "${OUT_DIR}" ]]; then
    RUN_DIR="${OUT_DIR}"
    if [[ "${RUN_ID_EXPLICIT}" != "1" ]]; then
        RUN_ID="$(basename "${RUN_DIR}")"
    fi
else
    RUN_DIR="${RESULTS_ROOT}/${RUN_ID}"
fi

JSON_DIR="${RUN_DIR}/json"
LOGS_DIR="${RUN_DIR}/logs"
mkdir -p "${JSON_DIR}" "${LOGS_DIR}"

STARTED_AT="$(now_utc)"
START_EPOCH="$(now_epoch)"
LOADAVG_START="$(read_loadavg)"
JOBS="$(nproc 2>/dev/null || sysctl -n hw.ncpu 2>/dev/null || echo 4)"

echo "=== SIMD Benchmark Suite ==="
echo "Run ID      : ${RUN_ID}"
echo "Run Dir     : ${RUN_DIR}"
echo "Build Dir   : ${BUILD_DIR}"
echo "Repetitions : ${REPS}, min-time: ${MIN_TIME}"
echo "Loadavg     : ${LOADAVG_START}"
if [[ -n "${BENCH_FILTER}" ]]; then
    echo "Filter      : ${BENCH_FILTER}"
fi
if [[ -n "${SUITES_ARG}" ]]; then
    echo "Suites      : ${SUITES_ARG}"
fi

BUILD_PERFORMED=0
CTEST_STATUS="skipped"

if [[ "${SKIP_BUILD}" != "1" ]]; then
    BUILD_PERFORMED=1
    echo "=== Configuring CMake (${BUILD_DIR}) ==="
    CMAKE_ARGS=(-S . -B "${BUILD_DIR}" -DCMAKE_BUILD_TYPE=Release)
    if command -v ninja >/dev/null 2>&1 && [[ ! -f "${BUILD_DIR}/CMakeCache.txt" ]]; then
        CMAKE_ARGS+=(-G Ninja)
    fi
    cmake "${CMAKE_ARGS[@]}" 2>&1 | tee "${LOGS_DIR}/build.log"

    echo "=== Building (${JOBS} threads) ==="
    cmake --build "${BUILD_DIR}" -j "${JOBS}" 2>&1 | tee -a "${LOGS_DIR}/build.log"

    echo "=== Running Correctness Tests ==="
    if ctest --test-dir "${BUILD_DIR}" --output-on-failure 2>&1 | tee "${LOGS_DIR}/ctest.log"; then
        CTEST_STATUS="ok"
    else
        CTEST_STATUS="failed"
        echo "Error: ctest failed (see ${LOGS_DIR}/ctest.log)" >&2
        exit 1
    fi
fi

# Coverage pre-check (no filter): compare simd_bench_all against union of individual binaries
echo "=== Collecting Coverage Listings ==="
ALL_COV_FILE="${LOGS_DIR}/coverage_simd_bench_all.txt"
UNION_COV_FILE="${LOGS_DIR}/coverage_union.txt"
: > "${ALL_COV_FILE}"
: > "${UNION_COV_FILE}"

if [[ -x "${BUILD_DIR}/simd_bench_all" ]]; then
    "${BUILD_DIR}/simd_bench_all" --benchmark_list_tests=true 2>/dev/null | grep '^BM_' > "${ALL_COV_FILE}" || true
fi
for cbin in "${COVERAGE_BINS[@]}"; do
    if [[ -x "${BUILD_DIR}/${cbin}" ]]; then
        "${BUILD_DIR}/${cbin}" --benchmark_list_tests=true 2>/dev/null | grep '^BM_' >> "${UNION_COV_FILE}" || true
    fi
done

PIN_PREFIX=()
if [[ -n "${PIN_CPU}" ]]; then
    if command -v taskset >/dev/null 2>&1; then
        PIN_PREFIX=(taskset -c "${PIN_CPU}")
        echo "CPU pinning : taskset -c ${PIN_CPU}"
    else
        echo "Warning: taskset not available; ignoring --pin-cpu ${PIN_CPU}" >&2
    fi
fi

HAS_GNU_TIME=0
if [[ -x /usr/bin/time ]] && /usr/bin/time --version 2>&1 | grep -q "GNU"; then
    HAS_GNU_TIME=1
fi

TSV_FILE="${LOGS_DIR}/suites.tsv"
printf "suite\tbinary\tarrow_level\tfilter\tstatus\texit_code\tstarted_at_utc\tfinished_at_utc\twall_seconds\tuser_seconds\tsys_seconds\tmax_rss_kb\tjson\tlog\n" > "${TSV_FILE}"

OK_COUNT=0
FAILED_COUNT=0
MISSING_COUNT=0
SKIPPED_COUNT=0

for spec in "${SUITE_SPECS[@]}"; do
    IFS='|' read -r suite bin arrow_level default_filter <<< "${spec}"
    if ! is_suite_selected "${suite}"; then
        continue
    fi

    bin_path="${BUILD_DIR}/${bin}"
    log_rel="logs/${suite}.log"
    json_rel="json/${suite}.json"
    log_path="${RUN_DIR}/${log_rel}"
    json_path="${RUN_DIR}/${json_rel}"
    arrow_label="${arrow_level:-unset}"

    if [[ ! -x "${bin_path}" ]]; then
        echo ">>> [${suite}] MISSING binary ${bin_path} <<<"
        printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" \
            "${suite}" "${bin}" "${arrow_label}" "${default_filter}" "missing" "" "" "" "" "" "" "" "" "" >> "${TSV_FILE}"
        MISSING_COUNT=$((MISSING_COUNT + 1))
        continue
    fi

    eff_filter=""
    if [[ -n "${BENCH_FILTER}" && -n "${default_filter}" ]]; then
        echo ">>> [${suite}] SKIPPED (user --filter cannot be combined with suite filter '${default_filter}') <<<"
        echo "skipped: user --filter '${BENCH_FILTER}' cannot be combined with suite filter '${default_filter}'" > "${log_path}"
        printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" \
            "${suite}" "${bin}" "${arrow_label}" "${default_filter}" "skipped" "" "" "" "" "" "" "" "" "${log_rel}" >> "${TSV_FILE}"
        SKIPPED_COUNT=$((SKIPPED_COUNT + 1))
        continue
    elif [[ -n "${BENCH_FILTER}" ]]; then
        eff_filter="${BENCH_FILTER}"
    else
        eff_filter="${default_filter}"
    fi

    cmd_args=("--benchmark_min_time=${MIN_TIME}")
    if [[ "${REPS}" -gt 1 ]]; then
        cmd_args+=("--benchmark_repetitions=${REPS}")
    fi
    if [[ -n "${eff_filter}" ]]; then
        cmd_args+=("--benchmark_filter=${eff_filter}")
    fi
    cmd_args+=("--benchmark_out=${json_path}" "--benchmark_out_format=json")

    env_prefix=()
    if [[ -n "${arrow_level}" ]]; then
        env_prefix=(env "ARROW_USER_SIMD_LEVEL=${arrow_level}")
    fi

    echo ""
    echo ">>> Running ${suite} (bin=${bin}, arrow=${arrow_label}, filter=${eff_filter:-none}, reps=${REPS}, min_time=${MIN_TIME}) <<<"

    s_started="$(now_utc)"
    s_t0="$(now_epoch)"
    user_s=""
    sys_s=""
    max_rss=""
    wall_s=""
    rc=0

    full_cmd=(
        ${PIN_PREFIX[@]+"${PIN_PREFIX[@]}"}
        ${env_prefix[@]+"${env_prefix[@]}"}
        "${bin_path}"
        "${cmd_args[@]}"
    )

    if [[ "${HAS_GNU_TIME}" == "1" ]]; then
        time_tmp="$(mktemp)"
        set +e
        /usr/bin/time -f '%e %U %S %M' -o "${time_tmp}" "${full_cmd[@]}" 2>&1 | tee "${log_path}"
        rc=$?
        set -e
        if [[ -s "${time_tmp}" ]]; then
            read -r wall_s user_s sys_s max_rss < "${time_tmp}" || true
        fi
        rm -f "${time_tmp}"
    else
        set +e
        "${full_cmd[@]}" 2>&1 | tee "${log_path}"
        rc=$?
        set -e
    fi

    s_finished="$(now_utc)"
    s_t1="$(now_epoch)"
    if [[ -z "${wall_s}" ]]; then
        wall_s="$(python3 -c "print(f'{${s_t1} - ${s_t0}:.3f}')")"
    fi

    if [[ "${rc}" -eq 0 ]]; then
        status="ok"
        OK_COUNT=$((OK_COUNT + 1))
    else
        status="failed"
        FAILED_COUNT=$((FAILED_COUNT + 1))
        echo "Warning: ${suite} exited with code ${rc}" >&2
    fi

    out_json_col=""
    if [[ -s "${json_path}" ]]; then
        out_json_col="${json_rel}"
    elif [[ -f "${json_path}" ]]; then
        rm -f "${json_path}"
    fi

    printf "%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\t%s\n" \
        "${suite}" "${bin}" "${arrow_label}" "${eff_filter}" "${status}" "${rc}" \
        "${s_started}" "${s_finished}" "${wall_s}" "${user_s}" "${sys_s}" "${max_rss}" \
        "${out_json_col}" "${log_rel}" >> "${TSV_FILE}"
done

FINISHED_AT="$(now_utc)"
END_EPOCH="$(now_epoch)"
TOTAL_WALL="$(python3 -c "print(f'{${END_EPOCH} - ${START_EPOCH}:.3f}')")"

echo ""
echo "=== Collecting Manifest ==="
manifest_args=(
    collect
    --run-dir "${RUN_DIR}"
    --build-dir "${BUILD_DIR}"
    --run-id "${RUN_ID}"
    --started-at "${STARTED_AT}"
    --finished-at "${FINISHED_AT}"
    --total-wall "${TOTAL_WALL}"
    --repetitions "${REPS}"
    --min-time "${MIN_TIME}"
    --loadavg-start "${LOADAVG_START}"
    --build-performed "${BUILD_PERFORMED}"
    --ctest-status "${CTEST_STATUS}"
)
if [[ -n "${BENCH_FILTER}" ]]; then
    manifest_args+=(--filter "${BENCH_FILTER}")
fi
if [[ -n "${PIN_CPU}" ]]; then
    manifest_args+=(--pin-cpu "${PIN_CPU}")
fi
python3 "${SCRIPT_DIR}/bench_manifest.py" "${manifest_args[@]}"

DIGEST_MSG="skipped (--no-analyze)"
if [[ "${NO_ANALYZE}" != "1" ]]; then
    echo "=== Analyzing Results ==="
    python3 "${SCRIPT_DIR}/analyze_benchmarks.py" "${RUN_DIR}"
    DIGEST_MSG="${RUN_DIR}/digest.md"
fi

# Update results/runs/LATEST if RUN_DIR is a direct child of default results/runs
abs_parent="$(python3 -c 'import os,sys; print(os.path.realpath(os.path.dirname(os.path.abspath(sys.argv[1]))))' "${RUN_DIR}")"
abs_default_root="$(python3 -c 'import os,sys; print(os.path.realpath(os.path.abspath(sys.argv[1])))' "${REPO_ROOT}/results/runs")"
if [[ "${abs_parent}" == "${abs_default_root}" ]]; then
    printf "%s\n" "${RUN_ID}" > "${REPO_ROOT}/results/runs/LATEST"
fi

echo ""
echo "=== Run Summary ==="
echo "Run Dir : ${RUN_DIR}"
echo "Total   : ${TOTAL_WALL}s"
echo "Suites  : ok=${OK_COUNT} failed=${FAILED_COUNT} missing=${MISSING_COUNT} skipped=${SKIPPED_COUNT}"
echo "Manifest: ${RUN_DIR}/manifest.json"
echo "Digest  : ${DIGEST_MSG}"

if [[ "${FAILED_COUNT}" -gt 0 ]]; then
    exit 1
fi
exit 0
