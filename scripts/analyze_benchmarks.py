#!/usr/bin/env python3
"""Parse Google Benchmark multi-repetition JSON files into a statistical Markdown digest.

Stdlib-only script. Reads all *.json files in an input directory, extracts
Google Benchmark aggregate rows (_mean, _median, _stddev, _cv) — or computes
them from raw iteration rows if aggregates are absent — reports overall CV%
stability statistics and >5% CV outliers, prints full tables per binary, and
adds Arrow runtime-dispatch comparison tables (ARROW_USER_SIMD_LEVEL=NONE vs
default/SIMD) when paired JSON files are present.
"""

from __future__ import annotations

import argparse
import json
import math
import statistics
import sys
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
    "bench_agg_arrow_none",
    "bench_codec_string",
    "bench_codec_arrow_none",
    "bench_hashtable_bloom",
    "bench_sort_vector",
    "bench_arrow_none",
    "bench_arrow_simd",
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
    # Auto-scale unit for readability while keeping mean and stddev in the same unit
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

    context = data.get("context", {})
    rows = data.get("benchmarks", [])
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
        "| Benchmark | NONE CPU Mean | SIMD/Default CPU Mean | Speedup (NONE/SIMD) | "
        "NONE Throughput | SIMD Throughput | CPU CV% (NONE / SIMD) |"
    )
    lines.append("| :--- | ---: | ---: | ---: | ---: | ---: | ---: |")
    for nc, sc in matched:
        n_ns = time_to_ns(nc.cpu_mean, nc.time_unit)
        s_ns = time_to_ns(sc.cpu_mean, sc.time_unit)
        speedup = f"{n_ns / s_ns:.2f}x" if (math.isfinite(n_ns) and math.isfinite(s_ns) and s_ns > 0) else "-"
        lines.append(
            f"| `{esc_md(nc.name)}` "
            f"| {fmt_time_single_scaled(nc.cpu_mean, nc.cpu_mean, nc.time_unit)} "
            f"| {fmt_time_single_scaled(sc.cpu_mean, sc.cpu_mean, sc.time_unit)} "
            f"| **{speedup}** "
            f"| {fmt_bytes_per_sec(nc.bps_mean)} "
            f"| {fmt_bytes_per_sec(sc.bps_mean)} "
            f"| {fmt_cv(nc.cpu_cv_pct)} / {fmt_cv(sc.cpu_cv_pct)} |"
        )
    lines.append("")


def build_digest(input_dir: Path) -> tuple[str, dict[str, Any]]:
    json_files = sort_json_files(list(input_dir.glob("*.json")))
    if not json_files:
        raise FileNotFoundError(f"No .json files found in {input_dir}")

    per_file: dict[str, list[CaseStats]] = {}
    contexts: dict[str, dict[str, Any]] = {}
    all_cases: list[CaseStats] = []

    for path in json_files:
        ctx, cases = load_benchmark_json(path)
        contexts[path.stem] = ctx
        per_file[path.stem] = cases
        all_cases.extend(cases)

    first_ctx = contexts[json_files[0].stem]
    caches = first_ctx.get("caches", [])
    cache_desc = ", ".join(
        f"L{c.get('level')}{c.get('type', '')[:1]} {c.get('size', 0) // 1024} KiB (x{c.get('num_sharing', '?')})"
        for c in caches
    )

    cpu_cvs = [c.cpu_cv_pct for c in all_cases if math.isfinite(c.cpu_cv_pct)]
    real_cvs = [c.real_cv_pct for c in all_cases if math.isfinite(c.real_cv_pct)]
    high_cv_cases = [
        c
        for c in all_cases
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

    lines: list[str] = []
    lines.append("# SIMD Multi-Repetition Benchmark Statistical Digest (5 Repetitions)")
    lines.append("")
    lines.append("## 1. Environment & Run Metadata")
    lines.append("")
    lines.append(f"- **Input directory**: `{input_dir}`")
    lines.append(f"- **JSON files parsed**: {len(json_files)}")
    lines.append(f"- **Total benchmark cases (incl. Arrow NONE comparison suites)**: {len(all_cases)}")
    unique_names = {(c.file_stem, c.name) for c in all_cases}
    lines.append(f"- **Unique `(file, case)` pairs**: {len(unique_names)}")
    lines.append(f"- **Host / CPU**: {first_ctx.get('num_cpus', '?')} cores @ {first_ctx.get('mhz_per_cpu', '?')} MHz ({first_ctx.get('host_name', 'unknown')})")
    if cache_desc:
        lines.append(f"- **Caches**: {cache_desc}")
    lines.append(f"- **Library build mode**: `{first_ctx.get('library_build_type', 'unknown')}` (Google Benchmark `{first_ctx.get('library_version', '?')}`)")
    lines.append(f"- **Load average (first file)**: `{first_ctx.get('load_avg', [])}`")
    lines.append(f"- **Date (first file)**: `{first_ctx.get('date', 'unknown')}`")
    lines.append("")

    # File inventory
    lines.append("### File Inventory")
    lines.append("")
    lines.append("| JSON File | Cases | Reps | Median CPU CV% | Cases CPU CV > 5% | Median Real CV% |")
    lines.append("| :--- | ---: | ---: | ---: | ---: | ---: |")
    for p in json_files:
        cs = per_file[p.stem]
        f_cpu_cvs = sorted(c.cpu_cv_pct for c in cs if math.isfinite(c.cpu_cv_pct))
        f_real_cvs = sorted(c.real_cv_pct for c in cs if math.isfinite(c.real_cv_pct))
        f_gt5 = sum(1 for v in f_cpu_cvs if v > 5.0)
        reps = max((c.repetitions for c in cs), default=0)
        lines.append(
            f"| `{p.name}` | {len(cs)} | {reps} | {percentile(f_cpu_cvs, 50):.2f}% | "
            f"{f_gt5} | {percentile(f_real_cvs, 50):.2f}% |"
        )
    lines.append("")

    # Overall CV% distribution
    lines.append("## 2. Overall Stability Summary (CV% Distribution)")
    lines.append("")
    lines.append("| Metric | N | Min | P25 | Median | P75 | P95 | Max | CV ≤ 2% / ≤ 5% | CV > 5% / > 10% |")
    lines.append("| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |")
    lines.append(cv_stats_line("CPU Time CV%", cpu_cvs))
    lines.append(cv_stats_line("Real Time CV%", real_cvs))
    lines.append("")

    # High CV outliers
    lines.append(f"### High-Jitter Cases (CPU or Real Time CV > 5%: {len(high_cv_cases)} cases)")
    lines.append("")
    if high_cv_cases:
        lines.append("| File | Benchmark | CPU Mean ± StdDev | CPU CV% | Real Mean ± StdDev | Real CV% | Throughput | Label |")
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
    lines.append("")

    # Arrow runtime dispatch comparison tables
    arrow_pairs = [
        ("Arrow Runtime Dispatch: `bench_arrow` (`ARROW_USER_SIMD_LEVEL=NONE` vs Default/SIMD)", "bench_arrow_none", "bench_arrow_simd"),
        ("Arrow Runtime Dispatch: `bench_agg_filter_bitmap` Arrow Subset (`NONE` vs Default/SIMD)", "bench_agg_arrow_none", "bench_agg_filter_bitmap"),
        ("Arrow Runtime Dispatch: `bench_codec_string` Arrow Subset (`NONE` vs Default/SIMD)", "bench_codec_arrow_none", "bench_codec_string"),
    ]
    if any(a in per_file and b in per_file for _, a, b in arrow_pairs):
        lines.append("## 3. Apache Arrow Runtime Dispatch (`NONE` vs Default/SIMD)")
        lines.append("")
        for title, none_stem, simd_stem in arrow_pairs:
            if none_stem in per_file and simd_stem in per_file:
                render_arrow_pair_table(lines, title, per_file[none_stem], per_file[simd_stem])

    # Detailed tables per binary
    lines.append("## 4. Full Per-Binary Statistical Tables")
    lines.append("")
    for p in json_files:
        cs = per_file[p.stem]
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

    # Sanity check: summarize per-file counts for caller
    cpu_sorted = sorted(cpu_cvs)
    real_sorted = sorted(real_cvs)
    summary = {
        "num_files": len(json_files),
        "total_cases": len(all_cases),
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
        "file_counts": {p.stem: len(per_file[p.stem]) for p in json_files},
    }
    return "\n".join(lines), summary


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Analyze Google Benchmark multi-repetition JSON outputs.")
    parser.add_argument("input_dir", type=Path, help="Directory containing *.json benchmark output files")
    parser.add_argument("-o", "--output", type=Path, required=True, help="Output Markdown digest file path")
    args = parser.parse_args(argv)

    digest_md, summary = build_digest(args.input_dir)
    args.output.parent.mkdir(parents=True, exist_ok=True)
    args.output.write_text(digest_md, encoding="utf-8")

    print(
        f"Wrote digest to {args.output} "
        f"(files={summary['num_files']}, cases={summary['total_cases']}, "
        f"cpu_cv_median={summary['cpu_cv_median']:.2f}%, cpu_cv_gt5={summary['cpu_cv_gt5']}, "
        f"real_cv_median={summary['real_cv_median']:.2f}%, real_cv_gt5={summary['real_cv_gt5']}, "
        f"any_cv_gt5={summary['any_cv_gt5']})"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
