#!/usr/bin/env python3
"""Generate and import simd-bench-run/v1 manifest.json files (stdlib only).

Subcommands:
  collect  Build manifest.json after a run_benchmarks.sh execution using logs/suites.tsv,
           logs/coverage_*.txt, JSON outputs, CMakeCache.txt, and live host/git metadata.
  import   Build manifest.json for migrated or console-log-converted runs using json/*.json.
"""

from __future__ import annotations

import argparse
import csv
import json
import platform
import re
import socket
import subprocess
import sys
from collections import Counter
from pathlib import Path
from typing import Any


SCHEMA_VERSION = "simd-bench-run/v1"

RELEVANT_SIMD_FLAGS = [
    "sse4_2",
    "avx",
    "avx2",
    "fma",
    "f16c",
    "bmi1",
    "bmi2",
    "popcnt",
    "pclmulqdq",
    "avx512f",
    "avx512cd",
    "avx512bw",
    "avx512dq",
    "avx512vl",
    "avx512_vnni",
    "avx512vnni",
    "asimd",
    "sve",
    "crc32",
]

SUITE_TO_BINARY = {
    "bench_arrow_none": "bench_arrow",
    "bench_arrow_simd": "bench_arrow",
    "bench_text_parsing_arrow_none": "bench_text_parsing",
    "bench_hash_libs_arrow_none": "bench_hash_libs",
    "bench_agg_arrow_none": "bench_agg_filter_bitmap",
    "bench_codec_arrow_none": "bench_codec_string",
    "bench_hash_libs_batch512": "bench_hash_libs",
    "bench_hash_libs_batch_xxh3": "bench_hash_libs",
}


def repo_root() -> Path:
    return Path(__file__).resolve().parent.parent


def rel_path(path: Path, base: Path) -> str:
    try:
        return str(path.resolve().relative_to(base.resolve()))
    except ValueError:
        return str(path)


def run_cmd(cmd: list[str], cwd: Path | None = None, env: dict[str, str] | None = None) -> tuple[int, str]:
    try:
        proc = subprocess.run(
            cmd,
            cwd=str(cwd) if cwd else None,
            env=env,
            stdout=subprocess.PIPE,
            stderr=subprocess.STDOUT,
            text=True,
            check=False,
        )
        return proc.returncode, proc.stdout
    except OSError as exc:
        return 127, str(exc)


def parse_float(val: str | None) -> float | None:
    if val is None or val.strip() == "":
        return None
    try:
        return float(val)
    except ValueError:
        return None


def parse_int(val: str | None) -> int | None:
    if val is None or val.strip() == "":
        return None
    try:
        return int(val)
    except ValueError:
        return None


def detect_cpu_model() -> str | None:
    cpuinfo = Path("/proc/cpuinfo")
    if cpuinfo.is_file():
        for line in cpuinfo.read_text(encoding="utf-8", errors="replace").splitlines():
            if ":" in line:
                key, val = line.split(":", 1)
                if key.strip().lower() in ("model name", "hardware"):
                    if val.strip():
                        return val.strip()
    if platform.system() == "Darwin":
        rc, out = run_cmd(["sysctl", "-n", "machdep.cpu.brand_string"])
        if rc == 0 and out.strip():
            return out.strip()
    return platform.processor() or None


def detect_cpu_simd_flags() -> list[str]:
    cpuinfo = Path("/proc/cpuinfo")
    raw_flags: set[str] = set()
    if cpuinfo.is_file():
        for line in cpuinfo.read_text(encoding="utf-8", errors="replace").splitlines():
            if ":" in line:
                key, val = line.split(":", 1)
                if key.strip().lower() in ("flags", "features"):
                    raw_flags.update(tok.lower() for tok in val.split())
    elif platform.system() == "Darwin":
        for sysctl_key in ("machdep.cpu.features", "machdep.cpu.leaf7_features"):
            rc, out = run_cmd(["sysctl", "-n", sysctl_key])
            if rc == 0:
                raw_flags.update(tok.lower() for tok in out.split())
        if platform.machine().lower() in ("arm64", "aarch64"):
            raw_flags.add("asimd")
    return [flag for flag in RELEVANT_SIMD_FLAGS if flag in raw_flags]


def parse_cmake_cache(build_dir: Path) -> dict[str, str]:
    cache_path = build_dir / "CMakeCache.txt"
    result: dict[str, str] = {}
    if not cache_path.is_file():
        return result
    line_re = re.compile(r"^([A-Za-z0-9_]+):[A-Z]+=(.*)$")
    for line in cache_path.read_text(encoding="utf-8", errors="replace").splitlines():
        m = line_re.match(line)
        if m:
            result[m.group(1)] = m.group(2)
    return result


def get_git_info(root: Path) -> dict[str, Any]:
    rc_c, commit = run_cmd(["git", "rev-parse", "HEAD"], cwd=root)
    rc_b, branch = run_cmd(["git", "rev-parse", "--abbrev-ref", "HEAD"], cwd=root)
    rc_s, status = run_cmd(["git", "status", "--porcelain", "--", ".", ":!results"], cwd=root)
    return {
        "commit": commit.strip() if rc_c == 0 else None,
        "branch": branch.strip() if rc_b == 0 else None,
        "dirty": bool(status.strip()) if rc_s == 0 else None,
    }


def load_json_cases(json_path: Path) -> tuple[dict[str, Any], set[str], int]:
    """Return (context, unique_case_names, max_repetitions)."""
    if not json_path.is_file() or json_path.stat().st_size == 0:
        return {}, set(), 0
    with json_path.open("r", encoding="utf-8") as fh:
        raw = fh.read().strip()
    if not raw:
        return {}, set(), 0
    data = json.loads(raw)
    ctx = data.get("context", {}) if isinstance(data, dict) else {}
    rows = data.get("benchmarks", []) if isinstance(data, dict) else []
    names: set[str] = set()
    max_reps = 0
    for row in rows:
        if row.get("run_type") == "aggregate":
            continue
        name = row.get("run_name") or row.get("name")
        if name:
            names.add(str(name))
        reps = row.get("repetitions")
        if isinstance(reps, int):
            max_reps = max(max_reps, reps)
    return ctx, names, max_reps or (1 if names else 0)


def list_binary_cases(binary_path: Path, arrow_level: str, bench_filter: str) -> set[str] | None:
    if not binary_path.is_file():
        return None
    import os

    env = os.environ.copy()
    if arrow_level and arrow_level not in ("unset", "default"):
        env["ARROW_USER_SIMD_LEVEL"] = arrow_level
    else:
        env.pop("ARROW_USER_SIMD_LEVEL", None)
    cmd = [str(binary_path), "--benchmark_list_tests=true"]
    if bench_filter:
        cmd.append(f"--benchmark_filter={bench_filter}")
    rc, out = run_cmd(cmd, env=env)
    if rc != 0:
        return None
    return {line.strip() for line in out.splitlines() if line.startswith("BM_")}


def compute_coverage(logs_dir: Path) -> dict[str, Any] | None:
    all_path = logs_dir / "coverage_simd_bench_all.txt"
    union_path = logs_dir / "coverage_union.txt"
    if not all_path.is_file() or not union_path.is_file():
        return None
    all_lines = [ln.strip() for ln in all_path.read_text(encoding="utf-8").splitlines() if ln.strip().startswith("BM_")]
    union_lines = [ln.strip() for ln in union_path.read_text(encoding="utf-8").splitlines() if ln.strip().startswith("BM_")]
    counts = Counter(all_lines)
    duplicates = sorted(name for name, cnt in counts.items() if cnt > 1)
    all_set = set(all_lines)
    union_set = set(union_lines)
    only_in_all = sorted(all_set - union_set)
    only_in_ind = sorted(union_set - all_set)
    passed = (not duplicates) and (not only_in_all) and (not only_in_ind) and bool(all_set)
    return {
        "simd_bench_all_cases": len(all_set),
        "union_individual_cases": len(union_set),
        "duplicates_in_simd_bench_all": duplicates,
        "only_in_simd_bench_all": only_in_all,
        "only_in_individual": only_in_ind,
        "pass": passed,
    }


def write_manifest(run_dir: Path, manifest: dict[str, Any]) -> Path:
    out_path = run_dir / "manifest.json"
    out_path.write_text(json.dumps(manifest, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
    return out_path


def cmd_collect(args: argparse.Namespace) -> int:
    root = repo_root()
    run_dir = args.run_dir
    build_dir = args.build_dir
    logs_dir = run_dir / "logs"
    tsv_path = logs_dir / "suites.tsv"
    if not tsv_path.is_file():
        print(f"Error: missing {tsv_path}", file=sys.stderr)
        return 1

    suites: list[dict[str, Any]] = []
    first_ctx: dict[str, Any] = {}
    with tsv_path.open("r", encoding="utf-8") as fh:
        reader = csv.DictReader(fh, delimiter="\t")
        for row in reader:
            suite = row["suite"]
            binary = row["binary"]
            arrow_level = row.get("arrow_level") or "unset"
            bench_filter = row.get("filter") or ""
            status = row.get("status") or "unknown"
            exit_code = parse_int(row.get("exit_code"))
            json_rel = row.get("json") or ""
            log_rel = row.get("log") or ""

            json_path = run_dir / json_rel if json_rel else None
            ctx: dict[str, Any] = {}
            actual_cases: set[str] = set()
            if json_path and json_path.is_file():
                ctx, actual_cases, _ = load_json_cases(json_path)
                if not first_ctx and ctx:
                    first_ctx = ctx

            if exit_code == 0 and status == "ok" and len(actual_cases) == 0:
                status = "no_match"

            expected_cases: int | None = None
            missing_cases: list[str] = []
            if status in ("ok", "no_match", "failed"):
                expected_set = list_binary_cases(build_dir / binary, arrow_level, bench_filter)
                if expected_set is not None:
                    expected_cases = len(expected_set)
                    missing_cases = sorted(expected_set - actual_cases)

            suites.append(
                {
                    "suite": suite,
                    "binary": binary,
                    "arrow_user_simd_level": arrow_level,
                    "filter": bench_filter or None,
                    "status": status,
                    "exit_code": exit_code,
                    "started_at_utc": row.get("started_at_utc") or None,
                    "finished_at_utc": row.get("finished_at_utc") or None,
                    "wall_seconds": parse_float(row.get("wall_seconds")),
                    "user_seconds": parse_float(row.get("user_seconds")),
                    "sys_seconds": parse_float(row.get("sys_seconds")),
                    "max_rss_kb": parse_int(row.get("max_rss_kb")),
                    "cases": len(actual_cases),
                    "expected_cases": expected_cases,
                    "missing_cases": missing_cases,
                    "json": json_rel or None,
                    "log": log_rel or None,
                }
            )

    cache = parse_cmake_cache(build_dir)
    cxx_compiler = cache.get("CMAKE_CXX_COMPILER")
    cxx_compiler_version: str | None = None
    if cxx_compiler:
        rc, out = run_cmd([cxx_compiler, "--version"])
        if rc == 0 and out.strip():
            cxx_compiler_version = out.splitlines()[0].strip()

    rc_arrow, arrow_ver_out = run_cmd(["pkg-config", "--modversion", "arrow"])
    arrow_version = arrow_ver_out.strip() if rc_arrow == 0 and arrow_ver_out.strip() else None

    num_cpus = first_ctx.get("num_cpus")
    if num_cpus is None:
        import os

        num_cpus = os.cpu_count()

    manifest: dict[str, Any] = {
        "schema": SCHEMA_VERSION,
        "run_id": args.run_id,
        "source": "run_benchmarks.sh",
        "git": get_git_info(root),
        "started_at_utc": args.started_at,
        "finished_at_utc": args.finished_at,
        "total_wall_seconds": round(args.total_wall, 3) if args.total_wall is not None else None,
        "loadavg_start": args.loadavg_start or None,
        "host": {
            "hostname": first_ctx.get("host_name") or socket.gethostname(),
            "os": platform.platform(),
            "arch": platform.machine(),
            "cpu_model": detect_cpu_model(),
            "num_cpus": num_cpus,
            "mhz_per_cpu": first_ctx.get("mhz_per_cpu"),
            "cpu_simd_flags": detect_cpu_simd_flags(),
            "caches": first_ctx.get("caches", []),
        },
        "build": {
            "build_dir": rel_path(build_dir, root),
            "generator": cache.get("CMAKE_GENERATOR"),
            "build_type": cache.get("CMAKE_BUILD_TYPE"),
            "cxx_compiler": cxx_compiler,
            "cxx_compiler_version": cxx_compiler_version,
            "cxx_flags_release": cache.get("CMAKE_CXX_FLAGS_RELEASE"),
            "enable_native_simd": cache.get("ENABLE_NATIVE_SIMD"),
            "enable_arrow_bench": cache.get("ENABLE_ARROW_BENCH"),
            "enable_ext_simd_libs": cache.get("ENABLE_EXT_SIMD_LIBS"),
            "arrow_version": arrow_version,
            "benchmark_library_version": first_ctx.get("library_version"),
            "benchmark_library_build_type": first_ctx.get("library_build_type"),
            "compiled_isa": first_ctx.get("simd_bench_compiled_isa"),
        },
        "benchmark_args": {
            "repetitions": args.repetitions,
            "min_time": args.min_time,
            "filter": args.filter or None,
            "pin_cpu": args.pin_cpu or None,
        },
        "build_performed": bool(args.build_performed),
        "ctest_status": args.ctest_status,
        "coverage": compute_coverage(logs_dir),
        "suites": suites,
        "notes": list(args.note or []),
    }

    out_path = write_manifest(run_dir, manifest)
    print(f"Wrote manifest to {rel_path(out_path, root)} (suites={len(suites)})")
    return 0


def cmd_import(args: argparse.Namespace) -> int:
    root = repo_root()
    run_dir = args.run_dir
    json_dir = run_dir / "json"
    if not json_dir.is_dir():
        print(f"Error: missing {json_dir}", file=sys.stderr)
        return 1
    json_files = sorted(json_dir.glob("*.json"))
    if not json_files:
        print(f"Error: no *.json files in {json_dir}", file=sys.stderr)
        return 1

    suites: list[dict[str, Any]] = []
    first_ctx: dict[str, Any] = {}
    dates: list[str] = []
    max_reps = 0

    for jp in json_files:
        stem = jp.stem
        ctx, actual_cases, reps = load_json_cases(jp)
        if not first_ctx and ctx:
            first_ctx = ctx
        max_reps = max(max_reps, reps)
        date = ctx.get("date")
        if isinstance(date, str) and date:
            dates.append(date)

        binary = SUITE_TO_BINARY.get(stem, stem)
        arrow_level = ctx.get("simd_bench_arrow_user_simd_level")
        if not arrow_level:
            arrow_level = "NONE" if stem.endswith("_none") else "unset"

        suites.append(
            {
                "suite": stem,
                "binary": binary,
                "arrow_user_simd_level": arrow_level,
                "filter": None,
                "status": "ok" if actual_cases else "no_match",
                "exit_code": 0,
                "started_at_utc": date if isinstance(date, str) else None,
                "finished_at_utc": None,
                "wall_seconds": None,
                "user_seconds": None,
                "sys_seconds": None,
                "max_rss_kb": None,
                "cases": len(actual_cases),
                "expected_cases": None,
                "missing_cases": [],
                "json": f"json/{jp.name}",
                "log": None,
            }
        )

    dates_sorted = sorted(dates)
    started_at = args.started_at or (dates_sorted[0] if dates_sorted else None)
    finished_at = args.finished_at or (dates_sorted[-1] if dates_sorted else None)
    cpu_flags = args.cpu_flags.split() if args.cpu_flags else []
    reps_out = args.repetitions if args.repetitions is not None else (max_reps or None)

    manifest: dict[str, Any] = {
        "schema": SCHEMA_VERSION,
        "run_id": args.run_id,
        "source": args.source,
        "git": {
            "commit": args.git_commit or None,
            "branch": args.git_branch or None,
            "dirty": None,
        },
        "started_at_utc": started_at,
        "finished_at_utc": finished_at,
        "total_wall_seconds": None,
        "loadavg_start": str(first_ctx.get("load_avg")) if first_ctx.get("load_avg") else None,
        "host": {
            "hostname": first_ctx.get("host_name"),
            "os": None,
            "arch": None,
            "cpu_model": args.cpu_model or None,
            "num_cpus": first_ctx.get("num_cpus"),
            "mhz_per_cpu": first_ctx.get("mhz_per_cpu"),
            "cpu_simd_flags": cpu_flags,
            "caches": first_ctx.get("caches", []),
        },
        "build": {
            "build_dir": None,
            "generator": None,
            "build_type": None,
            "cxx_compiler": None,
            "cxx_compiler_version": None,
            "cxx_flags_release": None,
            "enable_native_simd": None,
            "enable_arrow_bench": None,
            "enable_ext_simd_libs": None,
            "arrow_version": None,
            "benchmark_library_version": first_ctx.get("library_version"),
            "benchmark_library_build_type": first_ctx.get("library_build_type"),
            "compiled_isa": first_ctx.get("simd_bench_compiled_isa"),
        },
        "benchmark_args": {
            "repetitions": reps_out,
            "min_time": args.min_time or None,
            "filter": None,
            "pin_cpu": None,
        },
        "build_performed": None,
        "ctest_status": None,
        "coverage": None,
        "suites": suites,
        "notes": list(args.note or []),
    }

    out_path = write_manifest(run_dir, manifest)
    print(f"Wrote manifest to {rel_path(out_path, root)} (suites={len(suites)})")
    return 0


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Create simd-bench-run/v1 manifest.json files.")
    sub = parser.add_subparsers(dest="command", required=True)

    p_collect = sub.add_parser("collect", help="Collect manifest after run_benchmarks.sh")
    p_collect.add_argument("--run-dir", type=Path, required=True)
    p_collect.add_argument("--build-dir", type=Path, default=Path("build"))
    p_collect.add_argument("--run-id", required=True)
    p_collect.add_argument("--started-at", required=True)
    p_collect.add_argument("--finished-at", required=True)
    p_collect.add_argument("--total-wall", type=float, default=None)
    p_collect.add_argument("--repetitions", type=int, default=5)
    p_collect.add_argument("--min-time", default="0.05s")
    p_collect.add_argument("--filter", default="")
    p_collect.add_argument("--pin-cpu", default="")
    p_collect.add_argument("--loadavg-start", default="")
    p_collect.add_argument("--build-performed", type=int, choices=[0, 1], default=0)
    p_collect.add_argument("--ctest-status", choices=["ok", "failed", "skipped"], default="skipped")
    p_collect.add_argument("--note", action="append", default=[])
    p_collect.set_defaults(func=cmd_collect)

    p_import = sub.add_parser("import", help="Import manifest for migrated or converted JSON runs")
    p_import.add_argument("--run-dir", type=Path, required=True)
    p_import.add_argument("--run-id", required=True)
    p_import.add_argument("--source", required=True, choices=["migrated", "converted-console-log"])
    p_import.add_argument("--git-commit", default="")
    p_import.add_argument("--git-branch", default="")
    p_import.add_argument("--cpu-model", default="")
    p_import.add_argument("--cpu-flags", default="")
    p_import.add_argument("--repetitions", type=int, default=None)
    p_import.add_argument("--min-time", default="")
    p_import.add_argument("--started-at", default="")
    p_import.add_argument("--finished-at", default="")
    p_import.add_argument("--note", action="append", default=[])
    p_import.set_defaults(func=cmd_import)

    args = parser.parse_args(argv)
    return args.func(args)


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
