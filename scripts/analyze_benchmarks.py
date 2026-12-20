#!/usr/bin/env python3
"""Analyze Google Benchmark JSON run directories into a Markdown digest and CSV summary.

Stdlib-only script. Accepts either a unified run directory (`<run_dir>/json/*.json`,
optional `manifest.json`) or a legacy flat directory containing `*.json` files.

Sections generated in digest.md:
  1. Run metadata & execution records (from manifest.json or JSON context)
  2. Coverage check (expected vs actual cases, simd_bench_all union check)
  3. Overall stability summary (CV% distribution & >5% CV outliers)
  4. Apache Arrow runtime dispatch (NONE vs Default/SIMD, Median CPU time)
  5. Automatic SIMD speedup analysis (baseline-matched families, Median CPU time)
  6. Cross-run comparison (optional, via --baseline OTHER_RUN_DIR)
  7. Full per-suite statistical tables
"""

from __future__ import annotations

import argparse
import csv
import json
import math
import re
import statistics
import sys
from collections import defaultdict
from dataclasses import dataclass, field
from pathlib import Path
from typing import Any


PREFERRED_ORDER = [
    "bench_compute",
    "bench_memory",
    "bench_string",
    "bench_hash",
    "bench_filter_encoding",
    "bench_text_parsing",
    "bench_hash_libs",
    "bench_hash_aggregate",
    "bench_hash_join",
    "bench_agg_filter_bitmap",
    "bench_codec_string",
    "bench_hashtable_bloom",
    "bench_sort_vector",
    "bench_arrow_simd",
    "bench_arrow_none",
    "bench_text_parsing_arrow_none",
    "bench_hash_libs_arrow_none",
    "bench_agg_arrow_none",
    "bench_codec_arrow_none",
    "bench_hash_libs_batch512",
    "bench_hash_libs_batch_xxh3",
]

BASELINE_VARIANTS = [
    "Scalar",
    "ScalarDFA",
    "ScalarLUT",
    "ScalarStdMap",
    "MurmurScalar",
    "StandardScalarK7",
    "StdUnorderedMap",
    "StdMap",
    "Std",
    "Portable",
    "Fallback",
]

FAMILY_BASELINE_OVERRIDES = {
    "BM_RegexMatch": "RE2",
}

SUITE_TITLES = {
    "bench_compute": "基础数值计算算子 — performance_simd.md §5.1",
    "bench_memory": "内存块与位图算子 — performance_simd.md §5.2",
    "bench_string": "基础字符串与文本扫描 — performance_simd.md §5.3",
    "bench_hash": "批量哈希与 256-bit Blocked Bloom Filter — performance_simd.md §5.4",
    "bench_filter_encoding": "列式 Filter、SelectionVector 与 Parquet 编解码 — performance_simd.md §5.5",
    "bench_text_parsing": "文本解析 JSON/CSV/UTF-8/Base64 (simdjson, simdutf, Arrow CSV) — performance_simd.md §5.8",
    "bench_hash_libs": "哈希库 XXH3/HighwayHash/Arrow Hashing32/64 — performance_simd.md §5.9",
    "bench_hash_aggregate": "HashAggregate 与条件聚合 — performance_simd.md §5.7",
    "bench_hash_join": "HashJoin (Doris/SwissTable + Bloom) — performance_simd.md §5.7",
    "bench_agg_filter_bitmap": "扩展分类 1–3：含 NULL 聚合 / 过滤重排 / 位图操作 — docs/benchmark_report_5reps.md §2.1–2.3",
    "bench_codec_string": "扩展分类 4–5：编解码与压缩 / 字符串扩展 — docs/benchmark_report_5reps.md §2.4–2.5",
    "bench_hashtable_bloom": "扩展分类 6：哈希表与 Bloom Filter — docs/benchmark_report_5reps.md §2.6",
    "bench_sort_vector": "扩展分类 7–8：排序与集合 / 向量检索 — docs/benchmark_report_5reps.md §2.7–2.8",
    "bench_arrow_simd": "Apache Arrow Compute/Acero 默认/SIMD — performance_simd.md §5.6",
    "bench_arrow_none": "Apache Arrow Compute/Acero NONE 基线 — performance_simd.md §5.6",
    "bench_text_parsing_arrow_none": "bench_text_parsing Arrow 子集 NONE 基线",
    "bench_hash_libs_arrow_none": "bench_hash_libs Arrow 子集 NONE 基线",
    "bench_agg_arrow_none": "bench_agg_filter_bitmap Arrow 子集 NONE 基线",
    "bench_codec_arrow_none": "bench_codec_string Arrow 子集 NONE 基线",
    "bench_hash_libs_batch512": "哈希库 512B 批键补测 (legacy) — performance_simd.md §5.9",
    "bench_hash_libs_batch_xxh3": "哈希库 XXH3 批键补测 (legacy) — performance_simd.md §5.9",
}

SUBCATEGORY_RULES: list[tuple[str, re.Pattern[str], str]] = [
    ("bench_text_parsing", re.compile(r"^BM_JSON_"), "JSON (simdjson / nlohmann)"),
    ("bench_text_parsing", re.compile(r"^BM_CSV_"), "CSV (Arrow CSV / 结构扫描)"),
    ("bench_text_parsing", re.compile(r"^BM_UTF8_"), "UTF-8 校验与转码 (simdutf / Arrow)"),
    ("bench_text_parsing", re.compile(r"^BM_Base64_"), "Base64 (simdutf)"),
    ("bench_hash_libs", re.compile(r"^BM_HashLib_"), "单块输入吞吐"),
    ("bench_hash_libs", re.compile(r"^BM_BatchFixed_"), "定长批量键"),
    ("bench_hash_libs", re.compile(r"^BM_BatchVarLen_"), "变长批量键"),
    ("bench_agg_filter_bitmap", re.compile(r"^BM_AggNull_"), "分类1 简单聚合 (含 NULL)"),
    ("bench_agg_filter_bitmap", re.compile(r"^BM_(FilterPred|TakeGather|SelVec)"), "分类2 过滤与重排"),
    ("bench_agg_filter_bitmap", re.compile(r"^BM_BitmapOps_"), "分类3 位图操作"),
    (
        "bench_codec_string",
        re.compile(r"^BM_(BitPack|BitUnpack|ByteStreamSplit|Delta|Dict|Rle|LZ4|Snappy|ArrowCodec)"),
        "分类4 编解码与压缩",
    ),
    ("bench_codec_string", re.compile(r"^BM_(Fixed16|VarlenStr|Substr|StringSplit|Like|Regex)"), "分类5 字符串扩展"),
    ("bench_hashtable_bloom", re.compile(r"^BM_"), "分类6 哈希表与 Bloom"),
    ("bench_sort_vector", re.compile(r"^BM_(Sort|Merge|Intersect)"), "分类7 排序与集合"),
    ("bench_sort_vector", re.compile(r"^BM_(Vec|Batch)"), "分类8 向量检索"),
]

ARROW_PAIRS = [
    ("Arrow Runtime Dispatch: `bench_arrow` (`ARROW_USER_SIMD_LEVEL=NONE` vs Default/SIMD)", "bench_arrow_none", "bench_arrow_simd"),
    ("Arrow Runtime Dispatch: `bench_text_parsing` Arrow Subset (`NONE` vs Default/SIMD)", "bench_text_parsing_arrow_none", "bench_text_parsing"),
    ("Arrow Runtime Dispatch: `bench_hash_libs` Arrow Subset (`NONE` vs Default/SIMD)", "bench_hash_libs_arrow_none", "bench_hash_libs"),
    ("Arrow Runtime Dispatch: `bench_agg_filter_bitmap` Arrow Subset (`NONE` vs Default/SIMD)", "bench_agg_arrow_none", "bench_agg_filter_bitmap"),
    ("Arrow Runtime Dispatch: `bench_codec_string` Arrow Subset (`NONE` vs Default/SIMD)", "bench_codec_arrow_none", "bench_codec_string"),
]


@dataclass
class CaseStats:
    name: str
    file_stem: str
    time_unit: str = "ns"
    label: str = ""
    repetitions: int = 0
    cpu_mean: float = math.nan
    cpu_median: float = math.nan
    cpu_stddev: float = math.nan
    cpu_cv_pct: float = math.nan
    real_mean: float = math.nan
    real_median: float = math.nan
    real_stddev: float = math.nan
    real_cv_pct: float = math.nan
    bps_mean: float = math.nan
    bps_median: float = math.nan
    ips_mean: float = math.nan
    ips_median: float = math.nan
    raw_cpu: list[float] = field(default_factory=list)
    raw_real: list[float] = field(default_factory=list)
    raw_bps: list[float] = field(default_factory=list)
    raw_ips: list[float] = field(default_factory=list)


@dataclass
class RunData:
    run_dir: Path
    json_dir: Path
    json_files: list[Path]
    manifest: dict[str, Any] | None
    contexts: dict[str, dict[str, Any]]
    per_file: dict[str, list[CaseStats]]
    all_cases: list[CaseStats]


def repo_root() -> Path:
    return Path(__file__).resolve().parent.parent


def display_path(path: Path) -> str:
    try:
        return str(path.resolve().relative_to(repo_root()))
    except ValueError:
        return str(path)


def strip_agg_suffix(full_name: str, agg_name: str) -> str:
    suffix = f"_{agg_name}"
    if full_name.endswith(suffix):
        return full_name[: -len(suffix)]
    return full_name


def percentile(sorted_vals: list[float], p: float) -> float:
    if not sorted_vals:
        return math.nan
    if len(sorted_vals) == 1:
        return sorted_vals[0]
    k = (len(sorted_vals) - 1) * (p / 100.0)
    lo = math.floor(k)
    hi = math.ceil(k)
    if lo == hi:
        return sorted_vals[lo]
    return sorted_vals[lo] + (sorted_vals[hi] - sorted_vals[lo]) * (k - lo)


def geomean(vals: list[float]) -> float:
    pos = [v for v in vals if math.isfinite(v) and v > 0]
    if not pos:
        return math.nan
    return math.exp(sum(math.log(v) for v in pos) / len(pos))


def fmt_time_val(val: float, unit: str) -> str:
    if not math.isfinite(val):
        return "-"
    abs_v = abs(val)
    if abs_v >= 1000.0:
        return f"{val:,.1f} {unit}"
    if abs_v >= 10.0:
        return f"{val:.2f} {unit}"
    return f"{val:.3f} {unit}"


def fmt_time_pair(mean: float, stddev: float, unit: str) -> str:
    if not math.isfinite(mean):
        return "-"
    scale = 1.0
    display_unit = unit
    if unit == "ns":
        if mean >= 1e6:
            scale = 1e-6
            display_unit = "ms"
        elif mean >= 1e4:
            scale = 1e-3
            display_unit = "us"
    elif unit == "us":
        if mean >= 1e4:
            scale = 1e-3
            display_unit = "ms"
    m = mean * scale
    if not math.isfinite(stddev):
        return f"{m:,.2f} {display_unit}"
    s = stddev * scale
    if abs(m) >= 100.0:
        return f"{m:,.1f} ± {s:,.1f} {display_unit}"
    if abs(m) >= 10.0:
        return f"{m:.2f} ± {s:.2f} {display_unit}"
    return f"{m:.3f} ± {s:.3f} {display_unit}"


def fmt_time_single_scaled(val: float, ref_mean: float, unit: str) -> str:
    if not math.isfinite(val):
        return "-"
    scale = 1.0
    display_unit = unit
    ref = ref_mean if math.isfinite(ref_mean) else val
    if unit == "ns":
        if ref >= 1e6:
            scale = 1e-6
            display_unit = "ms"
        elif ref >= 1e4:
            scale = 1e-3
            display_unit = "us"
    elif unit == "us":
        if ref >= 1e4:
            scale = 1e-3
            display_unit = "ms"
    v = val * scale
    if abs(v) >= 100.0:
        return f"{v:,.1f} {display_unit}"
    if abs(v) >= 10.0:
        return f"{v:.2f} {display_unit}"
    return f"{v:.3f} {display_unit}"


def fmt_bytes_per_sec(bps: float) -> str:
    if not math.isfinite(bps):
        return "-"
    if bps >= 1024.0**3:
        return f"{bps / (1024.0**3):.2f} GiB/s"
    if bps >= 1024.0**2:
        return f"{bps / (1024.0**2):.2f} MiB/s"
    if bps >= 1024.0:
        return f"{bps / 1024.0:.2f} KiB/s"
    return f"{bps:.1f} B/s"


def fmt_items_per_sec(ips: float) -> str:
    if not math.isfinite(ips):
        return "-"
    if ips >= 1e9:
        return f"{ips / 1e9:.2f} G/s"
    if ips >= 1e6:
        return f"{ips / 1e6:.2f} M/s"
    if ips >= 1e3:
        return f"{ips / 1e3:.2f} K/s"
    return f"{ips:.1f}/s"


def fmt_cv(cv_pct: float) -> str:
    if not math.isfinite(cv_pct):
        return "-"
    return f"{cv_pct:.2f}%"


def esc_md(text: str) -> str:
    return text.replace("|", "\\|").replace("\n", " ").strip()


def time_to_ns(val: float, unit: str) -> float:
    if not math.isfinite(val):
        return math.nan
    if unit == "ns":
        return val
    if unit == "us":
        return val * 1e3
    if unit == "ms":
        return val * 1e6
    if unit == "s":
        return val * 1e9
    return val


def load_benchmark_json(path: Path) -> tuple[dict[str, Any], list[CaseStats]]:
    with path.open("r", encoding="utf-8") as fh:
        data = json.load(fh)

    context = data.get("context", {}) if isinstance(data, dict) else {}
    rows = data.get("benchmarks", []) if isinstance(data, dict) else []
    cases: dict[str, CaseStats] = {}
    order: list[str] = []

    def get_case(name: str, unit: str) -> CaseStats:
        if name not in cases:
            cases[name] = CaseStats(name=name, file_stem=path.stem, time_unit=unit)
            order.append(name)
        return cases[name]

    for row in rows:
        run_type = row.get("run_type", "iteration")
        raw_name = row.get("name", "")
        unit = row.get("time_unit", "ns")
        label = row.get("label", "")

        if run_type == "aggregate":
            agg = row.get("aggregate_name", "")
            base_name = strip_agg_suffix(raw_name, agg)
            c = get_case(base_name, unit)
            if label and not c.label:
                c.label = label
            cpu_t = row.get("cpu_time", math.nan)
            real_t = row.get("real_time", math.nan)
            bps = row.get("bytes_per_second", math.nan)
            ips = row.get("items_per_second", math.nan)

            if agg == "mean":
                c.cpu_mean = float(cpu_t)
                c.real_mean = float(real_t)
                if math.isfinite(bps):
                    c.bps_mean = float(bps)
                if math.isfinite(ips):
                    c.ips_mean = float(ips)
                if "repetitions" in row:
                    c.repetitions = int(row["repetitions"])
            elif agg == "median":
                c.cpu_median = float(cpu_t)
                c.real_median = float(real_t)
                if math.isfinite(bps):
                    c.bps_median = float(bps)
                if math.isfinite(ips):
                    c.ips_median = float(ips)
            elif agg == "stddev":
                c.cpu_stddev = float(cpu_t)
                c.real_stddev = float(real_t)
            elif agg == "cv":
                c.cpu_cv_pct = float(cpu_t) * 100.0
                c.real_cv_pct = float(real_t) * 100.0
        else:
            c = get_case(raw_name, unit)
            if label and not c.label:
                c.label = label
            if "repetitions" in row:
                c.repetitions = max(c.repetitions, int(row["repetitions"]))
            if "cpu_time" in row:
                c.raw_cpu.append(float(row["cpu_time"]))
            if "real_time" in row:
                c.raw_real.append(float(row["real_time"]))
            if "bytes_per_second" in row:
                c.raw_bps.append(float(row["bytes_per_second"]))
            if "items_per_second" in row:
                c.raw_ips.append(float(row["items_per_second"]))

    result: list[CaseStats] = []
    for name in order:
        c = cases[name]
        if c.repetitions == 0:
            c.repetitions = max(len(c.raw_cpu), len(c.raw_real), 1)
        if not math.isfinite(c.cpu_mean) and c.raw_cpu:
            c.cpu_mean = statistics.fmean(c.raw_cpu)
        if not math.isfinite(c.cpu_median) and c.raw_cpu:
            c.cpu_median = statistics.median(c.raw_cpu)
        if not math.isfinite(c.cpu_stddev) and len(c.raw_cpu) >= 2:
            c.cpu_stddev = statistics.stdev(c.raw_cpu)
        if not math.isfinite(c.cpu_cv_pct) and math.isfinite(c.cpu_stddev) and c.cpu_mean > 0:
            c.cpu_cv_pct = (c.cpu_stddev / c.cpu_mean) * 100.0

        if not math.isfinite(c.real_mean) and c.raw_real:
            c.real_mean = statistics.fmean(c.raw_real)
        if not math.isfinite(c.real_median) and c.raw_real:
            c.real_median = statistics.median(c.raw_real)
        if not math.isfinite(c.real_stddev) and len(c.raw_real) >= 2:
            c.real_stddev = statistics.stdev(c.raw_real)
        if not math.isfinite(c.real_cv_pct) and math.isfinite(c.real_stddev) and c.real_mean > 0:
            c.real_cv_pct = (c.real_stddev / c.real_mean) * 100.0

        if not math.isfinite(c.bps_mean) and c.raw_bps:
            c.bps_mean = statistics.fmean(c.raw_bps)
        if not math.isfinite(c.bps_median) and c.raw_bps:
            c.bps_median = statistics.median(c.raw_bps)
        if not math.isfinite(c.ips_mean) and c.raw_ips:
            c.ips_mean = statistics.fmean(c.raw_ips)
        if not math.isfinite(c.ips_median) and c.raw_ips:
            c.ips_median = statistics.median(c.raw_ips)

        result.append(c)

    return context, result


def sort_json_files(paths: list[Path]) -> list[Path]:
    rank = {name: idx for idx, name in enumerate(PREFERRED_ORDER)}
    return sorted(paths, key=lambda p: (rank.get(p.stem, len(PREFERRED_ORDER)), p.stem))


def load_run_dir(run_dir: Path) -> RunData:
    json_dir = run_dir / "json" if (run_dir / "json").is_dir() else run_dir
    json_files = sort_json_files(
        [
            p
            for p in json_dir.glob("*.json")
            if p.name != "manifest.json" and p.stat().st_size > 0
        ]
    )
    if not json_files:
        raise FileNotFoundError(f"No non-empty benchmark .json files found in {json_dir}")

    manifest_path = run_dir / "manifest.json"
    manifest: dict[str, Any] | None = None
    if manifest_path.is_file():
        with manifest_path.open("r", encoding="utf-8") as fh:
            manifest = json.load(fh)

    per_file: dict[str, list[CaseStats]] = {}
    contexts: dict[str, dict[str, Any]] = {}
    all_cases: list[CaseStats] = []
    for path in json_files:
        ctx, cases = load_benchmark_json(path)
        contexts[path.stem] = ctx
        per_file[path.stem] = cases
        all_cases.extend(cases)

    return RunData(
        run_dir=run_dir,
        json_dir=json_dir,
        json_files=json_files,
        manifest=manifest,
        contexts=contexts,
        per_file=per_file,
        all_cases=all_cases,
    )


def split_case_name(name: str) -> tuple[str, str]:
    if "/" in name:
        base, args = name.split("/", 1)
        return base, args
    return name, ""


def args_sort_key(args: str) -> tuple[int, tuple[Any, ...], str]:
    if not args:
        return (0, (), "")
    parts = args.split("/")
    parsed: list[Any] = []
    all_num = True
    for p in parts:
        try:
            parsed.append(int(p))
        except ValueError:
            all_num = False
            parsed.append(p)
    if all_num:
        return (0, tuple(parsed), args)
    return (1, tuple(str(x) for x in parsed), args)


def resolve_suite_families(cases: list[CaseStats]) -> dict[str, tuple[str | None, str | None, str | None]]:
    """Map each base_name in a suite to (family, variant, baseline_variant)."""
    suite_bases = sorted({split_case_name(c.name)[0] for c in cases})
    mapping: dict[str, tuple[str | None, str | None, str | None]] = {}

    for base in suite_bases:
        tokens = base.split("_")
        found: tuple[str | None, str | None, str | None] = (None, None, None)
        for k in range(2, len(tokens)):
            prefix = "_".join(tokens[:k])
            prefix_sep = prefix + "_"
            members = [b for b in suite_bases if b.startswith(prefix_sep)]
            if len(members) < 2:
                continue
            variants = {b[len(prefix_sep) :] for b in members}
            baseline: str | None = None
            if prefix in FAMILY_BASELINE_OVERRIDES and FAMILY_BASELINE_OVERRIDES[prefix] in variants:
                baseline = FAMILY_BASELINE_OVERRIDES[prefix]
            else:
                for cand in BASELINE_VARIANTS:
                    if cand in variants:
                        baseline = cand
                        break
            if baseline is not None:
                found = (prefix, base[len(prefix_sep) :], baseline)
                break
        mapping[base] = found
    return mapping


def get_subcategory(suite: str, family_or_base: str) -> str:
    for rule_suite, pattern, label in SUBCATEGORY_RULES:
        if rule_suite == suite and pattern.search(family_or_base):
            return label
    return ""


def is_arrow_dispatch_suite(suite: str) -> bool:
    return suite.startswith("bench_arrow_") or suite.endswith("_arrow_none")


def case_median_ns(c: CaseStats) -> float:
    val = c.cpu_median if math.isfinite(c.cpu_median) else c.cpu_mean
    return time_to_ns(val, c.time_unit)


def case_mean_ns(c: CaseStats) -> float:
    return time_to_ns(c.cpu_mean, c.time_unit)


def case_stddev_ns(c: CaseStats) -> float:
    return time_to_ns(c.cpu_stddev, c.time_unit)


def case_real_median_ns(c: CaseStats) -> float:
    val = c.real_median if math.isfinite(c.real_median) else c.real_mean
    return time_to_ns(val, c.time_unit)


def case_bps_median(c: CaseStats) -> float:
    return c.bps_median if math.isfinite(c.bps_median) else c.bps_mean


def case_ips_median(c: CaseStats) -> float:
    return c.ips_median if math.isfinite(c.ips_median) else c.ips_mean


def cv_stats_line(label: str, vals: list[float]) -> str:
    if not vals:
        return f"| {label} | 0 | - | - | - | - | - | - | - | - |"
    s = sorted(vals)
    n = len(s)
    le2 = sum(1 for v in s if v <= 2.0)
    le5 = sum(1 for v in s if v <= 5.0)
    gt5 = n - le5
    gt10 = sum(1 for v in s if v > 10.0)
    return (
        f"| {label} | {n} | {s[0]:.2f}% | {percentile(s, 25):.2f}% | "
        f"**{percentile(s, 50):.2f}%** | {percentile(s, 75):.2f}% | "
        f"{percentile(s, 95):.2f}% | {s[-1]:.2f}% | "
        f"{le2} ({100.0*le2/n:.1f}%) / {le5} ({100.0*le5/n:.1f}%) | "
        f"{gt5} ({100.0*gt5/n:.1f}%) / {gt10} ({100.0*gt10/n:.1f}%) |"
    )


def high_cv(c: CaseStats) -> bool:
    return math.isfinite(c.cpu_cv_pct) and c.cpu_cv_pct > 5.0


def render_arrow_pair_table(
    lines: list[str],
    title: str,
    none_cases: list[CaseStats],
    simd_cases: list[CaseStats],
) -> None:
    simd_map = {c.name: c for c in simd_cases}
    matched = [(nc, simd_map[nc.name]) for nc in none_cases if nc.name in simd_map]
    if not matched:
        return
    lines.append(f"### {title}")
    lines.append("")
    lines.append(
        "| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | "
        "NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |"
    )
    lines.append("| :--- | ---: | ---: | ---: | ---: | ---: | ---: |")
    for nc, sc in matched:
        n_ns = case_median_ns(nc)
        s_ns = case_median_ns(sc)
        warn = " ⚠" if (high_cv(nc) or high_cv(sc)) else ""
        speedup = f"{n_ns / s_ns:.2f}x" if (math.isfinite(n_ns) and math.isfinite(s_ns) and s_ns > 0) else "-"
        n_med = nc.cpu_median if math.isfinite(nc.cpu_median) else nc.cpu_mean
        s_med = sc.cpu_median if math.isfinite(sc.cpu_median) else sc.cpu_mean
        lines.append(
            f"| `{esc_md(nc.name)}` "
            f"| {fmt_time_single_scaled(n_med, n_med, nc.time_unit)} "
            f"| {fmt_time_single_scaled(s_med, s_med, sc.time_unit)} "
            f"| **{speedup}**{warn} "
            f"| {fmt_bytes_per_sec(case_bps_median(nc))} "
            f"| {fmt_bytes_per_sec(case_bps_median(sc))} "
            f"| {fmt_cv(nc.cpu_cv_pct)} / {fmt_cv(sc.cpu_cv_pct)} |"
        )
    lines.append("")


def render_metadata_section(lines: list[str], run: RunData) -> None:
    lines.append("## 1. Run Metadata & Execution Records")
    lines.append("")
    first_ctx = run.contexts[run.json_files[0].stem]
    m = run.manifest
    unique_names = {(c.file_stem, c.name) for c in run.all_cases}

    if m:
        git = m.get("git") or {}
        host = m.get("host") or {}
        build = m.get("build") or {}
        bargs = m.get("benchmark_args") or {}
        caches = host.get("caches") or first_ctx.get("caches", [])
        cache_desc = ", ".join(
            f"L{c.get('level')}{c.get('type', '')[:1]} {c.get('size', 0) // 1024} KiB (x{c.get('num_sharing', '?')})"
            for c in caches
        )
        lines.append(f"- **Run ID**: `{m.get('run_id')}` (schema `{m.get('schema')}`, source `{m.get('source')}`)")
        lines.append(f"- **Input directory**: `{display_path(run.run_dir)}` (`{display_path(run.json_dir)}`)")
        lines.append(f"- **JSON files parsed**: {len(run.json_files)} | **Total cases**: {len(run.all_cases)} | **Unique `(suite, case)`**: {len(unique_names)}")
        if git.get("commit") or git.get("branch"):
            dirty_s = f", dirty={git.get('dirty')}" if git.get("dirty") is not None else ""
            lines.append(f"- **Git**: commit `{git.get('commit') or '-'}` (branch `{git.get('branch') or '-'}`{dirty_s})")
        lines.append(f"- **Timing (UTC)**: `{m.get('started_at_utc') or '-'}` → `{m.get('finished_at_utc') or '-'}` (total wall: `{m.get('total_wall_seconds') if m.get('total_wall_seconds') is not None else '-'} s`)")
        if m.get("loadavg_start"):
            lines.append(f"- **Load average (start)**: `{m.get('loadavg_start')}`")
        lines.append(
            f"- **Host / CPU**: `{host.get('cpu_model') or '-'}` | "
            f"{host.get('num_cpus') or '?'} cores @ {host.get('mhz_per_cpu') or '?'} MHz "
            f"(`{host.get('hostname') or '-'}`, `{host.get('os') or '-'}`, `{host.get('arch') or '-'}`)"
        )
        if host.get("cpu_simd_flags"):
            lines.append(f"- **CPU SIMD flags**: `{' '.join(host['cpu_simd_flags'])}`")
        if cache_desc:
            lines.append(f"- **Caches**: {cache_desc}")
        lines.append(
            f"- **Build**: dir=`{build.get('build_dir') or '-'}` generator=`{build.get('generator') or '-'}` "
            f"type=`{build.get('build_type') or '-'}` compiler=`{build.get('cxx_compiler_version') or build.get('cxx_compiler') or '-'}` "
            f"arrow=`{build.get('arrow_version') or '-'}` compiled_isa=`{build.get('compiled_isa') or '-'}`"
        )
        lines.append(
            f"- **CMake options**: `ENABLE_NATIVE_SIMD={build.get('enable_native_simd')}` "
            f"`ENABLE_ARROW_BENCH={build.get('enable_arrow_bench')}` `ENABLE_EXT_SIMD_LIBS={build.get('enable_ext_simd_libs')}`"
        )
        lines.append(
            f"- **Benchmark library**: `{build.get('benchmark_library_build_type') or first_ctx.get('library_build_type', 'unknown')}` "
            f"(Google Benchmark `{build.get('benchmark_library_version') or first_ctx.get('library_version', '?')}`)"
        )
        lines.append(
            f"- **Benchmark args**: repetitions=`{bargs.get('repetitions')}` min_time=`{bargs.get('min_time')}` "
            f"filter=`{bargs.get('filter')}` pin_cpu=`{bargs.get('pin_cpu')}` | "
            f"build_performed=`{m.get('build_performed')}` ctest=`{m.get('ctest_status')}`"
        )
        custom_keys = {k: v for k, v in first_ctx.items() if k.startswith("simd_bench_")}
        if custom_keys:
            lines.append(f"- **JSON custom context (first file)**: `{json.dumps(custom_keys, ensure_ascii=False)}`")
        notes = m.get("notes") or []
        if notes:
            lines.append("- **Notes**:")
            for n in notes:
                lines.append(f"  - {n}")
        lines.append("")

        suites = m.get("suites") or []
        if suites:
            lines.append("### Suite Execution Records")
            lines.append("")
            lines.append("| Suite | Binary | ARROW Level | Filter | Status | Exit | Wall s | User s | Sys s | Max RSS MiB | Cases | Expected | Coverage |")
            lines.append("| :--- | :--- | :--- | :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |")
            for s in suites:
                wall = f"{s['wall_seconds']:.2f}" if s.get("wall_seconds") is not None else "-"
                usr = f"{s['user_seconds']:.2f}" if s.get("user_seconds") is not None else "-"
                sy = f"{s['sys_seconds']:.2f}" if s.get("sys_seconds") is not None else "-"
                rss = f"{s['max_rss_kb'] / 1024.0:.1f}" if s.get("max_rss_kb") is not None else "-"
                exp = str(s["expected_cases"]) if s.get("expected_cases") is not None else "-"
                if s.get("expected_cases") is None:
                    cov = "-"
                elif s.get("cases") == s.get("expected_cases") and not s.get("missing_cases"):
                    cov = "✓"
                else:
                    cov = "✗"
                exit_s = str(s["exit_code"]) if s.get("exit_code") is not None else "-"
                filter_s = f"`{esc_md(str(s['filter']))}`" if s.get("filter") else "-"
                lines.append(
                    f"| `{s.get('suite')}` | `{s.get('binary')}` | `{s.get('arrow_user_simd_level') or '-'}` "
                    f"| {filter_s} "
                    f"| `{s.get('status')}` | {exit_s} | {wall} | {usr} | {sy} | {rss} "
                    f"| {s.get('cases', 0)} | {exp} | {cov} |"
                )
            lines.append("")
    else:
        caches = first_ctx.get("caches", [])
        cache_desc = ", ".join(
            f"L{c.get('level')}{c.get('type', '')[:1]} {c.get('size', 0) // 1024} KiB (x{c.get('num_sharing', '?')})"
            for c in caches
        )
        lines.append(f"- **Input directory**: `{display_path(run.json_dir)}`")
        lines.append(f"- **JSON files parsed**: {len(run.json_files)}")
        lines.append(f"- **Total benchmark cases**: {len(run.all_cases)}")
        lines.append(f"- **Unique `(file, case)` pairs**: {len(unique_names)}")
        lines.append(f"- **Host / CPU**: {first_ctx.get('num_cpus', '?')} cores @ {first_ctx.get('mhz_per_cpu', '?')} MHz ({first_ctx.get('host_name', 'unknown')})")
        if cache_desc:
            lines.append(f"- **Caches**: {cache_desc}")
        lines.append(f"- **Library build mode**: `{first_ctx.get('library_build_type', 'unknown')}` (Google Benchmark `{first_ctx.get('library_version', '?')}`)")
        lines.append(f"- **Load average (first file)**: `{first_ctx.get('load_avg', [])}`")
        lines.append(f"- **Date (first file)**: `{first_ctx.get('date', 'unknown')}`")
        lines.append("")

    # File Inventory table
    lines.append("### File Inventory")
    lines.append("")
    lines.append("| JSON File | Cases | Reps | Median CPU CV% | Cases CPU CV > 5% | Median Real CV% |")
    lines.append("| :--- | ---: | ---: | ---: | ---: | ---: |")
    for p in run.json_files:
        cs = run.per_file[p.stem]
        f_cpu_cvs = sorted(c.cpu_cv_pct for c in cs if math.isfinite(c.cpu_cv_pct))
        f_real_cvs = sorted(c.real_cv_pct for c in cs if math.isfinite(c.real_cv_pct))
        f_gt5 = sum(1 for v in f_cpu_cvs if v > 5.0)
        reps = max((c.repetitions for c in cs), default=0)
        med_cpu_cv = f"{percentile(f_cpu_cvs, 50):.2f}%" if f_cpu_cvs else "-"
        med_real_cv = f"{percentile(f_real_cvs, 50):.2f}%" if f_real_cvs else "-"
        lines.append(
            f"| `{p.name}` | {len(cs)} | {reps} | {med_cpu_cv} | {f_gt5} | {med_real_cv} |"
        )
    lines.append("")


def render_coverage_section(lines: list[str], run: RunData) -> None:
    lines.append("## 2. Coverage Check")
    lines.append("")
    m = run.manifest
    if not m:
        lines.append("No `manifest.json` present; coverage check unavailable.")
        lines.append("")
        return

    cov = m.get("coverage")
    if cov:
        status_label = "PASS" if cov.get("pass") else "FAIL"
        lines.append(f"- **`simd_bench_all` vs individual union**: **{status_label}**")
        lines.append(f"  - `simd_bench_all` unique cases: `{cov.get('simd_bench_all_cases')}`")
        lines.append(f"  - Union of individual binaries: `{cov.get('union_individual_cases')}`")
        lines.append(f"  - Duplicates in `simd_bench_all`: `{len(cov.get('duplicates_in_simd_bench_all') or [])}`")
        lines.append(f"  - Only in `simd_bench_all`: `{len(cov.get('only_in_simd_bench_all') or [])}`")
        lines.append(f"  - Only in individual binaries: `{len(cov.get('only_in_individual') or [])}`")
        for key in ("duplicates_in_simd_bench_all", "only_in_simd_bench_all", "only_in_individual"):
            items = cov.get(key) or []
            if items:
                lines.append(f"  - `{key}` (first 20): {', '.join(f'`{x}`' for x in items[:20])}")
        lines.append("")
    else:
        lines.append("- **`simd_bench_all` vs individual union**: not recorded for this run (migrated/imported).")
        lines.append("")

    suites = m.get("suites") or []
    has_expected = any(s.get("expected_cases") is not None for s in suites)
    if has_expected:
        lines.append("### Per-Suite Expected vs Actual")
        lines.append("")
        lines.append("| Suite | Status | Actual | Expected | Missing | Missing Cases (first 20) |")
        lines.append("| :--- | :--- | ---: | ---: | ---: | :--- |")
        for s in suites:
            missing = s.get("missing_cases") or []
            exp = str(s["expected_cases"]) if s.get("expected_cases") is not None else "-"
            preview = ", ".join(f"`{esc_md(x)}`" for x in missing[:20]) if missing else "-"
            lines.append(
                f"| `{s.get('suite')}` | `{s.get('status')}` | {s.get('cases', 0)} | {exp} | {len(missing)} | {preview} |"
            )
        lines.append("")


def render_speedup_section(
    lines: list[str],
    run: RunData,
    family_maps: dict[str, dict[str, tuple[str | None, str | None, str | None]]],
    speedup_lookup: dict[tuple[str, str], float],
) -> None:
    lines.append("## 5. Automatic SIMD Speedup Analysis (Median CPU Time)")
    lines.append("")
    lines.append(
        "> Excludes `bench_arrow_*` and `*_arrow_none` suites (covered in Section 4). "
        "Speedup = `baseline CPU median / contender CPU median`. "
        "`⚠` indicates either baseline or contender has CPU CV > 5%."
    )
    lines.append("")

    # Build paired groups per suite
    suite_order = [p.stem for p in run.json_files if not is_arrow_dispatch_suite(p.stem)]
    summary_rows: list[str] = []
    detail_blocks: list[str] = []
    unpaired_blocks: list[str] = []

    for suite in suite_order:
        cases = run.per_file[suite]
        fmap = family_maps[suite]
        by_family_args: dict[str, dict[str, dict[str, CaseStats]]] = defaultdict(lambda: defaultdict(dict))
        family_baseline: dict[str, str] = {}
        unpaired_bases: set[str] = set()

        for c in cases:
            base, args = split_case_name(c.name)
            fam, var, bvar = fmap.get(base, (None, None, None))
            if fam is None or var is None or bvar is None:
                unpaired_bases.add(base)
                continue
            family_baseline[fam] = bvar
            by_family_args[fam][args][var] = c

        # Identify families that have at least one valid paired args group
        paired_families: list[str] = []
        best_speedups: list[float] = []
        max_speedup = -1.0
        max_case_label = "-"
        comparisons = 0

        for fam, args_map in by_family_args.items():
            bvar = family_baseline[fam]
            valid_args = [a for a, vmap in args_map.items() if bvar in vmap and len(vmap) >= 2]
            if not valid_args:
                unpaired_bases.add(fam)
                continue
            paired_families.append(fam)
            for a in valid_args:
                vmap = args_map[a]
                bc = vmap[bvar]
                b_ns = case_median_ns(bc)
                best_for_group = math.nan
                for var, cc in vmap.items():
                    if var == bvar:
                        continue
                    c_ns = case_median_ns(cc)
                    if math.isfinite(b_ns) and math.isfinite(c_ns) and c_ns > 0:
                        sp = b_ns / c_ns
                        comparisons += 1
                        speedup_lookup[(suite, cc.name)] = sp
                        if not math.isfinite(best_for_group) or sp > best_for_group:
                            best_for_group = sp
                        if sp > max_speedup:
                            max_speedup = sp
                            max_case_label = cc.name
                if math.isfinite(best_for_group):
                    best_speedups.append(best_for_group)
                speedup_lookup[(suite, bc.name)] = 1.0

        gm = geomean(best_speedups)
        gm_s = f"{gm:.2f}x" if math.isfinite(gm) else "-"
        max_s = f"**{max_speedup:.2f}x** (`{esc_md(max_case_label)}`)" if max_speedup >= 0 else "-"
        summary_rows.append(
            f"| `{suite}` | {len(paired_families)} | {comparisons} | **{gm_s}** | {max_s} | {len(unpaired_bases)} |"
        )

        # Detailed per-suite tables grouped by sub-category
        title = SUITE_TITLES.get(suite, suite)
        detail_blocks.append(f"### `{suite}` — {title}")
        detail_blocks.append("")
        if not paired_families:
            detail_blocks.append("No baseline-paired families found in this suite.")
            detail_blocks.append("")
        else:
            subcat_fams: dict[str, list[str]] = defaultdict(list)
            for fam in sorted(paired_families):
                subcat_fams[get_subcategory(suite, fam)].append(fam)
            # Keep rule order for subcategories
            ordered_subcats: list[str] = []
            for rs, _, slabel in SUBCATEGORY_RULES:
                if rs == suite and slabel in subcat_fams and slabel not in ordered_subcats:
                    ordered_subcats.append(slabel)
            for sc in sorted(subcat_fams):
                if sc not in ordered_subcats:
                    ordered_subcats.append(sc)

            for sc in ordered_subcats:
                if sc:
                    detail_blocks.append(f"#### {sc}")
                    detail_blocks.append("")
                for fam in subcat_fams[sc]:
                    bvar = family_baseline[fam]
                    args_map = by_family_args[fam]
                    valid_args = sorted(
                        (a for a, vmap in args_map.items() if bvar in vmap and len(vmap) >= 2),
                        key=args_sort_key,
                    )
                    contenders: list[str] = []
                    for a in valid_args:
                        for var in args_map[a]:
                            if var != bvar and var not in contenders:
                                contenders.append(var)
                    detail_blocks.append(f"**`{fam}`** (baseline: `{bvar}`)")
                    detail_blocks.append("")
                    header = f"| Args | `{bvar}` (baseline) | " + " | ".join(f"`{esc_md(v)}`" for v in contenders) + " |"
                    sep = "| :--- | ---: | " + " | ".join("---:" for _ in contenders) + " |"
                    detail_blocks.append(header)
                    detail_blocks.append(sep)
                    for a in valid_args:
                        vmap = args_map[a]
                        bc = vmap[bvar]
                        b_med = bc.cpu_median if math.isfinite(bc.cpu_median) else bc.cpu_mean
                        b_ns = case_median_ns(bc)
                        cells = [fmt_time_single_scaled(b_med, b_med, bc.time_unit)]
                        for v in contenders:
                            if v not in vmap:
                                cells.append("-")
                                continue
                            cc = vmap[v]
                            c_med = cc.cpu_median if math.isfinite(cc.cpu_median) else cc.cpu_mean
                            c_ns = case_median_ns(cc)
                            sp_s = (
                                f"**{b_ns / c_ns:.2f}×**"
                                if (math.isfinite(b_ns) and math.isfinite(c_ns) and c_ns > 0)
                                else "-"
                            )
                            warn = " ⚠" if (high_cv(bc) or high_cv(cc)) else ""
                            cells.append(f"{fmt_time_single_scaled(c_med, c_med, cc.time_unit)} ({sp_s}){warn}")
                        detail_blocks.append(f"| `{esc_md(a) if a else '-'}` | " + " | ".join(cells) + " |")
                    detail_blocks.append("")

        if unpaired_bases:
            unpaired_blocks.append(f"- **`{suite}`** ({len(unpaired_bases)}): " + ", ".join(f"`{esc_md(x)}`" for x in sorted(unpaired_bases)))

    lines.append("### 5.1 Per-Suite Speedup Summary")
    lines.append("")
    lines.append("| Suite | Paired Families | Comparisons | Geomean (Best Variant / Group) | Max Speedup (Case) | Unpaired Families |")
    lines.append("| :--- | ---: | ---: | ---: | :--- | ---: |")
    lines.extend(summary_rows)
    lines.append("")

    lines.append("### 5.2 Per-Suite & Family Speedup Tables")
    lines.append("")
    lines.extend(detail_blocks)

    if unpaired_blocks:
        lines.append("### 5.3 Unpaired Families / Cases")
        lines.append("")
        lines.extend(unpaired_blocks)
        lines.append("")


def run_cpu_label(run: RunData) -> str:
    if run.manifest:
        host = run.manifest.get("host") or {}
        if host.get("cpu_model"):
            flags = host.get("cpu_simd_flags") or []
            isa = "AVX-512" if "avx512f" in flags else ("AVX2" if "avx2" in flags else ("NEON" if "asimd" in flags else ""))
            return f"{host['cpu_model']}" + (f" [{isa}]" if isa else "")
    ctx = run.contexts[run.json_files[0].stem]
    return f"{ctx.get('num_cpus', '?')} cores @ {ctx.get('mhz_per_cpu', '?')} MHz ({ctx.get('host_name', 'unknown')})"


def render_cross_run_section(lines: list[str], current: RunData, baseline: RunData) -> None:
    lines.append("## 6. Cross-Run Comparison (`--baseline`)")
    lines.append("")
    cur_id = current.manifest.get("run_id") if current.manifest else display_path(current.run_dir)
    base_id = baseline.manifest.get("run_id") if baseline.manifest else display_path(baseline.run_dir)
    lines.append(f"- **Current run**: `{cur_id}` — {run_cpu_label(current)}")
    lines.append(f"- **Baseline run**: `{base_id}` — {run_cpu_label(baseline)}")
    lines.append("- **Ratio definition**: `baseline CPU median / current CPU median` (`> 1.00×` = current faster)")
    lines.append("")
    lines.append("> **Caveat**: Hardware architecture, clock speed, compiler flags, or system load may differ between the two runs; interpret absolute ratios alongside each run's `manifest.json`.")
    lines.append("")

    base_map: dict[tuple[str, str], CaseStats] = {
        (c.file_stem, c.name): c for c in baseline.all_cases
    }
    ratios_by_suite: dict[str, list[float]] = defaultdict(list)
    all_diffs: list[tuple[float, str, str, CaseStats, CaseStats]] = []

    for c in current.all_cases:
        key = (c.file_stem, c.name)
        if key not in base_map:
            continue
        bc = base_map[key]
        b_ns = case_median_ns(bc)
        c_ns = case_median_ns(c)
        if math.isfinite(b_ns) and math.isfinite(c_ns) and c_ns > 0 and b_ns > 0:
            ratio = b_ns / c_ns
            ratios_by_suite[c.file_stem].append(ratio)
            all_diffs.append((ratio, c.file_stem, c.name, bc, c))

    if not all_diffs:
        lines.append("No matching `(suite, case)` pairs found between runs.")
        lines.append("")
        return

    lines.append("### Per-Suite Geomean Ratio")
    lines.append("")
    lines.append("| Suite | Matched Cases | Geomean Ratio (Baseline / Current) |")
    lines.append("| :--- | ---: | ---: |")
    suite_order = [p.stem for p in current.json_files if p.stem in ratios_by_suite]
    for s in suite_order:
        rs = ratios_by_suite[s]
        lines.append(f"| `{s}` | {len(rs)} | **{geomean(rs):.2f}×** |")
    lines.append(f"| **Overall** | **{len(all_diffs)}** | **{geomean([d[0] for d in all_diffs]):.2f}×** |")
    lines.append("")

    sorted_desc = sorted(all_diffs, key=lambda x: x[0], reverse=True)
    for heading, subset in [
        ("### Top 15 Improvements (Current Fastest vs Baseline)", sorted_desc[:15]),
        ("### Top 15 Regressions (Current Slowest vs Baseline)", list(reversed(sorted_desc[-15:]))),
    ]:
        lines.append(heading)
        lines.append("")
        lines.append("| Suite | Benchmark | Baseline Median | Current Median | Ratio (Base/Cur) |")
        lines.append("| :--- | :--- | ---: | ---: | ---: |")
        for ratio, suite, name, bc, cc in subset:
            b_med = bc.cpu_median if math.isfinite(bc.cpu_median) else bc.cpu_mean
            c_med = cc.cpu_median if math.isfinite(cc.cpu_median) else cc.cpu_mean
            lines.append(
                f"| `{suite}` | `{esc_md(name)}` "
                f"| {fmt_time_single_scaled(b_med, b_med, bc.time_unit)} "
                f"| {fmt_time_single_scaled(c_med, c_med, cc.time_unit)} "
                f"| **{ratio:.2f}×** |"
            )
        lines.append("")


def fmt_csv_num(val: float, digits: int = 3) -> str:
    if not math.isfinite(val):
        return ""
    return f"{val:.{digits}f}"


def write_summary_csv(
    csv_path: Path,
    run: RunData,
    family_maps: dict[str, dict[str, tuple[str | None, str | None, str | None]]],
    speedup_lookup: dict[tuple[str, str], float],
) -> None:
    csv_path.parent.mkdir(parents=True, exist_ok=True)
    fieldnames = [
        "suite",
        "name",
        "family",
        "variant",
        "args",
        "baseline_variant",
        "time_unit",
        "repetitions",
        "cpu_median_ns",
        "cpu_mean_ns",
        "cpu_stddev_ns",
        "cpu_cv_pct",
        "real_median_ns",
        "real_cv_pct",
        "bytes_per_second_median",
        "items_per_second_median",
        "speedup_vs_baseline",
        "label",
    ]
    with csv_path.open("w", encoding="utf-8", newline="") as fh:
        writer = csv.DictWriter(fh, fieldnames=fieldnames)
        writer.writeheader()
        for p in run.json_files:
            suite = p.stem
            fmap = family_maps.get(suite, {})
            for c in run.per_file[suite]:
                base, args = split_case_name(c.name)
                fam, var, bvar = fmap.get(base, (None, None, None))
                sp = speedup_lookup.get((suite, c.name), math.nan)
                writer.writerow(
                    {
                        "suite": suite,
                        "name": c.name,
                        "family": fam or "",
                        "variant": var or "",
                        "args": args,
                        "baseline_variant": bvar or "",
                        "time_unit": c.time_unit,
                        "repetitions": c.repetitions,
                        "cpu_median_ns": fmt_csv_num(case_median_ns(c)),
                        "cpu_mean_ns": fmt_csv_num(case_mean_ns(c)),
                        "cpu_stddev_ns": fmt_csv_num(case_stddev_ns(c)),
                        "cpu_cv_pct": fmt_csv_num(c.cpu_cv_pct, 4),
                        "real_median_ns": fmt_csv_num(case_real_median_ns(c)),
                        "real_cv_pct": fmt_csv_num(c.real_cv_pct, 4),
                        "bytes_per_second_median": fmt_csv_num(case_bps_median(c), 2),
                        "items_per_second_median": fmt_csv_num(case_ips_median(c), 2),
                        "speedup_vs_baseline": fmt_csv_num(sp, 4),
                        "label": c.label,
                    }
                )


def build_digest(run_dir: Path, baseline_dir: Path | None = None) -> tuple[str, dict[str, Any], RunData, dict[str, Any], dict[tuple[str, str], float]]:
    run = load_run_dir(run_dir)
    baseline = load_run_dir(baseline_dir) if baseline_dir else None

    cpu_cvs = [c.cpu_cv_pct for c in run.all_cases if math.isfinite(c.cpu_cv_pct)]
    real_cvs = [c.real_cv_pct for c in run.all_cases if math.isfinite(c.real_cv_pct)]
    high_cv_cases = [
        c
        for c in run.all_cases
        if (math.isfinite(c.cpu_cv_pct) and c.cpu_cv_pct > 5.0)
        or (math.isfinite(c.real_cv_pct) and c.real_cv_pct > 5.0)
    ]
    high_cv_cases.sort(
        key=lambda c: max(
            c.cpu_cv_pct if math.isfinite(c.cpu_cv_pct) else 0.0,
            c.real_cv_pct if math.isfinite(c.real_cv_pct) else 0.0,
        ),
        reverse=True,
    )

    reps_max = max((c.repetitions for c in run.all_cases), default=1)
    title_reps = f"{reps_max} Repetition{'s' if reps_max != 1 else ''}"
    lines: list[str] = [f"# SIMD Benchmark Statistical Digest ({title_reps})", ""]

    # Section 1: Metadata & Execution Records
    render_metadata_section(lines, run)

    # Section 2: Coverage Check
    render_coverage_section(lines, run)

    # Section 3: Stability (CV%)
    lines.append("## 3. Overall Stability Summary (CV% Distribution)")
    lines.append("")
    if cpu_cvs or real_cvs:
        lines.append("| Metric | N | Min | P25 | Median | P75 | P95 | Max | CV ≤ 2% / ≤ 5% | CV > 5% / > 10% |")
        lines.append("| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |")
        lines.append(cv_stats_line("CPU Time CV%", cpu_cvs))
        lines.append(cv_stats_line("Real Time CV%", real_cvs))
        lines.append("")
        lines.append(f"### High-Jitter Cases (CPU or Real Time CV > 5%: {len(high_cv_cases)} cases)")
        lines.append("")
        if high_cv_cases:
            lines.append("| Suite | Benchmark | CPU Mean ± StdDev | CPU CV% | Real Mean ± StdDev | Real CV% | Throughput | Label |")
            lines.append("| :--- | :--- | ---: | ---: | ---: | ---: | ---: | :--- |")
            for c in high_cv_cases:
                lines.append(
                    f"| `{c.file_stem}` | `{esc_md(c.name)}` "
                    f"| {fmt_time_pair(c.cpu_mean, c.cpu_stddev, c.time_unit)} "
                    f"| **{fmt_cv(c.cpu_cv_pct)}** "
                    f"| {fmt_time_pair(c.real_mean, c.real_stddev, c.time_unit)} "
                    f"| {fmt_cv(c.real_cv_pct)} "
                    f"| {fmt_bytes_per_sec(c.bps_mean)} "
                    f"| {esc_md(c.label) if c.label else '-'} |"
                )
        else:
            lines.append("All cases achieved CV ≤ 5.0%.")
    else:
        lines.append("Single-repetition run (`repetitions=1`); CV% statistics are not applicable.")
    lines.append("")

    # Section 4: Arrow runtime dispatch (Median CPU time)
    lines.append("## 4. Apache Arrow Runtime Dispatch (`NONE` vs Default/SIMD)")
    lines.append("")
    if any(a in run.per_file and b in run.per_file for _, a, b in ARROW_PAIRS):
        for title, none_stem, simd_stem in ARROW_PAIRS:
            if none_stem in run.per_file and simd_stem in run.per_file:
                render_arrow_pair_table(lines, title, run.per_file[none_stem], run.per_file[simd_stem])
    else:
        lines.append("No paired Arrow `NONE` vs Default/SIMD suites present in this run.")
        lines.append("")

    # Section 5: Automatic SIMD speedup analysis
    family_maps: dict[str, dict[str, tuple[str | None, str | None, str | None]]] = {}
    speedup_lookup: dict[tuple[str, str], float] = {}
    for p in run.json_files:
        if not is_arrow_dispatch_suite(p.stem):
            family_maps[p.stem] = resolve_suite_families(run.per_file[p.stem])
    render_speedup_section(lines, run, family_maps, speedup_lookup)

    # Section 6: Cross-run comparison (optional)
    if baseline is not None:
        render_cross_run_section(lines, run, baseline)

    # Section 7: Full per-suite statistical tables
    full_sec_num = 7 if baseline is not None else 6
    lines.append(f"## {full_sec_num}. Full Per-Suite Statistical Tables")
    lines.append("")
    for p in run.json_files:
        cs = run.per_file[p.stem]
        lines.append(f"### `{p.stem}` ({len(cs)} cases)")
        lines.append("")
        lines.append(
            "| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | "
            "Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |"
        )
        lines.append("| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |")
        for c in cs:
            lines.append(
                f"| `{esc_md(c.name)}` "
                f"| {fmt_time_pair(c.cpu_mean, c.cpu_stddev, c.time_unit)} "
                f"| {fmt_time_single_scaled(c.cpu_median, c.cpu_mean, c.time_unit)} "
                f"| {fmt_cv(c.cpu_cv_pct)} "
                f"| {fmt_time_pair(c.real_mean, c.real_stddev, c.time_unit)} "
                f"| {fmt_cv(c.real_cv_pct)} "
                f"| {fmt_bytes_per_sec(c.bps_mean)} "
                f"| {fmt_items_per_sec(c.ips_mean)} "
                f"| {esc_md(c.label) if c.label else '-'} |"
            )
        lines.append("")

    cpu_sorted = sorted(cpu_cvs)
    real_sorted = sorted(real_cvs)
    summary = {
        "num_files": len(run.json_files),
        "total_cases": len(run.all_cases),
        "cpu_cv_median": percentile(cpu_sorted, 50),
        "cpu_cv_p95": percentile(cpu_sorted, 95),
        "cpu_cv_max": cpu_sorted[-1] if cpu_sorted else math.nan,
        "cpu_cv_gt5": sum(1 for v in cpu_sorted if v > 5.0),
        "cpu_cv_gt10": sum(1 for v in cpu_sorted if v > 10.0),
        "real_cv_median": percentile(real_sorted, 50),
        "real_cv_p95": percentile(real_sorted, 95),
        "real_cv_max": real_sorted[-1] if real_sorted else math.nan,
        "real_cv_gt5": sum(1 for v in real_sorted if v > 5.0),
        "any_cv_gt5": len(high_cv_cases),
        "file_counts": {p.stem: len(run.per_file[p.stem]) for p in run.json_files},
    }
    return "\n".join(lines), summary, run, family_maps, speedup_lookup


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Analyze Google Benchmark JSON run directories.")
    parser.add_argument("run_dir", type=Path, help="Run directory (with json/*.json) or flat directory of *.json files")
    parser.add_argument("-o", "--output", type=Path, default=None, help="Output Markdown digest path (default: <run_dir>/digest.md)")
    parser.add_argument("--csv", type=Path, default=None, help="Output CSV summary path (default: <run_dir>/summary.csv)")
    parser.add_argument("--baseline", type=Path, default=None, help="Optional baseline run directory for cross-run comparison")
    args = parser.parse_args(argv)

    out_md = args.output if args.output is not None else (args.run_dir / "digest.md")
    out_csv = args.csv if args.csv is not None else (args.run_dir / "summary.csv")

    digest_md, summary, run, family_maps, speedup_lookup = build_digest(args.run_dir, args.baseline)
    out_md.parent.mkdir(parents=True, exist_ok=True)
    out_md.write_text(digest_md, encoding="utf-8")
    write_summary_csv(out_csv, run, family_maps, speedup_lookup)

    cpu_med_s = f"{summary['cpu_cv_median']:.2f}%" if math.isfinite(summary["cpu_cv_median"]) else "n/a"
    real_med_s = f"{summary['real_cv_median']:.2f}%" if math.isfinite(summary["real_cv_median"]) else "n/a"
    print(
        f"Wrote digest to {display_path(out_md)} and CSV to {display_path(out_csv)} "
        f"(files={summary['num_files']}, cases={summary['total_cases']}, "
        f"cpu_cv_median={cpu_med_s}, cpu_cv_gt5={summary['cpu_cv_gt5']}, "
        f"real_cv_median={real_med_s}, real_cv_gt5={summary['real_cv_gt5']}, "
        f"any_cv_gt5={summary['any_cv_gt5']})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
