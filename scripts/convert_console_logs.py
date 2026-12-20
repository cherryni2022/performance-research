#!/usr/bin/env python3
"""Convert legacy Google Benchmark console logs (*.txt) into Google Benchmark JSON format.

Stdlib-only script. Supports multi-section logs (e.g. bench_results.txt separated by
`================ <section> ================`) and single-binary logs. Preserves
bytes_per_second / items_per_second counters and labels containing '='.
"""

from __future__ import annotations

import argparse
import json
import re
import sys
from pathlib import Path
from typing import Any


SECTION_RE = re.compile(r"^={8,}\s+(.+?)\s+={8,}\s*$")
ROW_RE = re.compile(r"^(BM_\S+)\s+([\d.]+)\s+(ns|us|ms|s)\s+([\d.]+)\s+(ns|us|ms|s)\s+(\d+)\s*(.*)$")
RATE_VALUE_RE = re.compile(r"^([\d.]+(?:[eE][+-]?\d+)?)(Ki|Mi|Gi|Ti|Pi|k|K|M|G|T|P|B)?(?:/s)?$")

UNIT_NS = {"ns": 1.0, "us": 1e3, "ms": 1e6, "s": 1e9}

SUFFIX_MULT = {
    None: 1.0,
    "": 1.0,
    "B": 1.0,
    "k": 1e3,
    "K": 1e3,
    "M": 1e6,
    "G": 1e9,
    "T": 1e12,
    "P": 1e15,
    "Ki": 1024.0,
    "Mi": 1024.0**2,
    "Gi": 1024.0**3,
    "Ti": 1024.0**4,
    "Pi": 1024.0**5,
}

FILE_SUITE_MAP = {
    "bench_text_parsing": "bench_text_parsing",
    "bench_text_parsing_arrow_none": "bench_text_parsing_arrow_none",
    "bench_hash_libs": "bench_hash_libs",
    "bench_hash_batch_512": "bench_hash_libs_batch512",
    "bench_hash_batch_xxh3": "bench_hash_libs_batch_xxh3",
}


def repo_root() -> Path:
    return Path(__file__).resolve().parent.parent


def rel_path(path: Path) -> str:
    root = repo_root()
    try:
        return str(path.resolve().relative_to(root))
    except ValueError:
        return str(path)


def parse_rate(raw: str) -> float | None:
    m = RATE_VALUE_RE.match(raw)
    if not m:
        return None
    val = float(m.group(1))
    mult = SUFFIX_MULT.get(m.group(2), 1.0)
    return val * mult


def section_to_suite(section_name: str) -> tuple[str, str | None]:
    m = re.match(r"^bench_arrow\s*\(\s*ARROW_USER_SIMD_LEVEL=(\S+)\s*\)$", section_name)
    if m:
        level = m.group(1)
        if level.upper() == "NONE":
            return "bench_arrow_none", level
        if level.upper() == "AVX2":
            return "bench_arrow_simd", level
        return f"bench_arrow_{level.lower()}", level
    return section_name.strip(), None


def make_section(suite: str, source_file: str, arrow_level: str | None = None) -> dict[str, Any]:
    return {
        "suite": suite,
        "source_file": source_file,
        "compiled_isa": None,
        "arrow_level": arrow_level,
        "benchmarks": [],
    }


def parse_console_log(path: Path, split_sections: bool) -> list[dict[str, Any]]:
    source_file = rel_path(path)
    default_suite = FILE_SUITE_MAP.get(path.stem, path.stem)
    sections: list[dict[str, Any]] = []
    current: dict[str, Any] | None = None

    def ensure_current() -> dict[str, Any]:
        nonlocal current
        if current is None:
            current = make_section(default_suite, source_file)
            sections.append(current)
        return current

    for line_no, raw_line in enumerate(path.read_text(encoding="utf-8", errors="replace").splitlines(), start=1):
        line = raw_line.strip()
        if not line:
            continue

        sec_m = SECTION_RE.match(line)
        if sec_m and split_sections:
            suite_name, sec_arrow = section_to_suite(sec_m.group(1))
            current = make_section(suite_name, source_file, sec_arrow)
            sections.append(current)
            continue

        if line.startswith("Compiled ISA"):
            parts = line.split(":", 1)
            if len(parts) == 2:
                ensure_current()["compiled_isa"] = parts[1].strip()
            continue

        if line.startswith("ARROW_USER_SIMD_LEVEL="):
            ensure_current()["arrow_level"] = line.split("=", 1)[1].strip()
            continue

        if line.startswith("BM_"):
            row_m = ROW_RE.match(line)
            if not row_m:
                print(f"Warning: skipping unparseable BM_ line {source_file}:{line_no}: {line}", file=sys.stderr)
                continue
            name, real_s, real_u, cpu_s, cpu_u, iters_s, rest = row_m.groups()
            real_val = float(real_s)
            cpu_val = float(cpu_s)
            if real_u != cpu_u:
                real_val = (real_val * UNIT_NS[real_u]) / UNIT_NS[cpu_u]

            entry: dict[str, Any] = {
                "name": name,
                "run_name": name,
                "run_type": "iteration",
                "repetitions": 1,
                "repetition_index": 0,
                "threads": 1,
                "iterations": int(iters_s),
                "real_time": real_val,
                "cpu_time": cpu_val,
                "time_unit": cpu_u,
            }

            label_tokens: list[str] = []
            for tok in rest.split():
                if tok.startswith("bytes_per_second="):
                    parsed = parse_rate(tok.split("=", 1)[1])
                    if parsed is not None:
                        entry["bytes_per_second"] = parsed
                    else:
                        label_tokens.append(tok)
                elif tok.startswith("items_per_second="):
                    parsed = parse_rate(tok.split("=", 1)[1])
                    if parsed is not None:
                        entry["items_per_second"] = parsed
                    else:
                        label_tokens.append(tok)
                else:
                    label_tokens.append(tok)
            if label_tokens:
                entry["label"] = " ".join(label_tokens)

            ensure_current()["benchmarks"].append(entry)

    return [sec for sec in sections if sec["benchmarks"]]


def main(argv: list[str]) -> int:
    parser = argparse.ArgumentParser(description="Convert Google Benchmark console logs to JSON.")
    parser.add_argument("inputs", nargs="+", type=Path, help="Input console log .txt files")
    parser.add_argument("--out-dir", type=Path, required=True, help="Output directory for *.json files")
    parser.add_argument(
        "--split-sections",
        action="store_true",
        default=True,
        help="Split multi-section logs delimited by `==== <name> ====` (enabled by default)",
    )
    args = parser.parse_args(argv)

    args.out_dir.mkdir(parents=True, exist_ok=True)
    total_rows = 0
    total_files = 0
    written_suites: dict[str, int] = {}

    for inp in args.inputs:
        if not inp.is_file():
            print(f"Error: input not found: {inp}", file=sys.stderr)
            return 1
        sections = parse_console_log(inp, args.split_sections)
        for sec in sections:
            suite = sec["suite"]
            if suite in written_suites:
                print(f"Warning: duplicate suite output '{suite}' from {inp}", file=sys.stderr)
            payload = {
                "context": {
                    "source": "console-log",
                    "source_file": sec["source_file"],
                    "date": None,
                    "executable": suite,
                    "simd_bench_compiled_isa": sec["compiled_isa"],
                    "simd_bench_arrow_user_simd_level": sec["arrow_level"] or "unset",
                },
                "benchmarks": sec["benchmarks"],
            }
            out_path = args.out_dir / f"{suite}.json"
            out_path.write_text(json.dumps(payload, indent=2, ensure_ascii=False) + "\n", encoding="utf-8")
            n = len(sec["benchmarks"])
            written_suites[suite] = n
            total_rows += n
            total_files += 1
            print(f"Converted {sec['source_file']} -> {out_path.name} ({n} rows)")

    print(f"Total converted: {total_files} JSON files, {total_rows} rows")
    return 0


if __name__ == "__main__":
    raise SystemExit(main(sys.argv[1:]))
