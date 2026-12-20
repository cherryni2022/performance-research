# Benchmark Results Layout & Index

本目录采用统一的 `simd-bench-run/v1` 归档格式，所有新运行（`scripts/run_benchmarks.sh`）与历史数据（已迁移的 5 轮 JSON、已转换的早期单轮控制台日志）均按独立 `run_id` 存放在 `results/runs/` 下，避免不同硬件/编译器/指令集的数据混用或相互覆盖。

## 目录结构

```text
results/
  README.md                                  # 本文件
  runs/
    LATEST                                   # 最新一次由 run_benchmarks.sh 产出的 run_id
    <run_id>/
      manifest.json                          # 运行元数据、构建配置、主机/ISA、覆盖率与逐 Suite 耗时/RSS（schema: simd-bench-run/v1）
      json/<suite>.json                      # Google Benchmark JSON（含 simd_bench_* 自定义上下文）
      logs/<suite>.log                       # 各 Suite 控制台 stdout+stderr（新运行）
      logs/suites.tsv                        # 逐 Suite 退出码、UTC 起止时间、wall/user/sys/maxRSS_KB（新运行）
      logs/build.log                         # CMake 配置与构建日志（未加 --skip-build 时）
      logs/ctest.log                         # CTest 正确性测试日志（未加 --skip-build 时）
      logs/coverage_simd_bench_all.txt       # simd_bench_all --benchmark_list_tests 输出
      logs/coverage_union.txt                # 各独立可执行文件 --benchmark_list_tests 汇总
      digest.md                              # scripts/analyze_benchmarks.py 生成的统计与加速比报告
      summary.csv                            # 扁平化逐用例统计与加速比 CSV（便于二次分析）
  legacy/
    single_run_console/*.txt                 # 6 份原始早期控制台日志（保留原始证据链）
```

### `run_id` 命名规范

`<UTC yyyymmddTHHMMSSZ>_<cpu-tag>_r<reps>`

`<cpu-tag>` 由 CPU 型号去除 `(R)` / `(TM)` / `CPU` / `@`、转小写、空白转 `-` 并按指令集追加 `-avx512` / `-avx2` / `-neon` / `-scalar` 生成。例如：

- `20261217T153510Z_intel-xeon-2.30ghz-avx2_r5`
- `legacy-single-run_intel-xeon-2.30ghz-avx2_r1`

## 19 个标准 Suite 清单

| # | Suite 名 | 可执行文件 | `ARROW_USER_SIMD_LEVEL` | 默认 Filter | 对应报告章节 |
| ---: | :--- | :--- | :--- | :--- | :--- |
| 1 | `bench_compute` | `bench_compute` | `unset` | - | `performance_simd.md` §5.1 |
| 2 | `bench_memory` | `bench_memory` | `unset` | - | `performance_simd.md` §5.2 |
| 3 | `bench_string` | `bench_string` | `unset` | - | `performance_simd.md` §5.3 |
| 4 | `bench_hash` | `bench_hash` | `unset` | - | `performance_simd.md` §5.4 |
| 5 | `bench_filter_encoding` | `bench_filter_encoding` | `unset` | - | `performance_simd.md` §5.5 |
| 6 | `bench_text_parsing` | `bench_text_parsing` | `unset` | - | `performance_simd.md` §5.8（JSON / CSV / UTF-8 / Base64：`simdjson`、`simdutf`、Arrow CSV） |
| 7 | `bench_hash_libs` | `bench_hash_libs` | `unset` | - | `performance_simd.md` §5.9（`XXH3`、`HighwayHash`、Arrow `Hashing32/64`） |
| 8 | `bench_hash_aggregate` | `bench_hash_aggregate` | `unset` | - | `performance_simd.md` §5.7 |
| 9 | `bench_hash_join` | `bench_hash_join` | `unset` | - | `performance_simd.md` §5.7 |
| 10 | `bench_agg_filter_bitmap` | `bench_agg_filter_bitmap` | `unset` | - | `docs/benchmark_report_5reps.md` §2.1–2.3（分类 1–3） |
| 11 | `bench_codec_string` | `bench_codec_string` | `unset` | - | `docs/benchmark_report_5reps.md` §2.4–2.5（分类 4–5） |
| 12 | `bench_hashtable_bloom` | `bench_hashtable_bloom` | `unset` | - | `docs/benchmark_report_5reps.md` §2.6（分类 6） |
| 13 | `bench_sort_vector` | `bench_sort_vector` | `unset` | - | `docs/benchmark_report_5reps.md` §2.7–2.8（分类 7–8） |
| 14 | `bench_arrow_simd` | `bench_arrow` | `unset` (default/SIMD) | - | `performance_simd.md` §5.6、`docs/benchmark_report_5reps.md` §3.2 |
| 15 | `bench_arrow_none` | `bench_arrow` | `NONE` | - | `performance_simd.md` §5.6、`docs/benchmark_report_5reps.md` §3.2 |
| 16 | `bench_text_parsing_arrow_none` | `bench_text_parsing` | `NONE` | `Arrow` | Arrow 运行期分发对照（CSV / `ValidateUTF8`） |
| 17 | `bench_hash_libs_arrow_none` | `bench_hash_libs` | `NONE` | `Arrow` | Arrow 运行期分发对照（`Hashing32/64` / `ComputeStringHash`） |
| 18 | `bench_agg_arrow_none` | `bench_agg_filter_bitmap` | `NONE` | `Arrow` | Arrow 运行期分发对照（分类 1–3） |
| 19 | `bench_codec_arrow_none` | `bench_codec_string` | `NONE` | `Arrow` | Arrow 运行期分发对照（分类 4–5） |

> 传入自定义 `--filter REGEX` 时，Suite 16–19 因自身已带 `Arrow` 过滤正则且 Google Benchmark 不支持正则 `AND`，会被自动标记为 `skipped` 并写入日志说明。

## `manifest.json` Schema（`simd-bench-run/v1`）

- `schema`: 固定 `"simd-bench-run/v1"`
- `run_id`, `source` (`run_benchmarks.sh` / `migrated` / `converted-console-log`)
- `git`: `{ commit, branch, dirty }`（`dirty` 计算排除 `results/`）
- `started_at_utc`, `finished_at_utc`, `total_wall_seconds`, `loadavg_start`
- `host`: `{ hostname, os, arch, cpu_model, num_cpus, mhz_per_cpu, cpu_simd_flags, caches }`
- `build`: `{ build_dir, generator, build_type, cxx_compiler, cxx_compiler_version, cxx_flags_release, enable_native_simd, enable_arrow_bench, enable_ext_simd_libs, arrow_version, benchmark_library_version, benchmark_library_build_type, compiled_isa }`
- `benchmark_args`: `{ repetitions, min_time, filter, pin_cpu }`
- `build_performed`, `ctest_status`
- `coverage`: `{ simd_bench_all_cases, union_individual_cases, duplicates_in_simd_bench_all, only_in_simd_bench_all, only_in_individual, pass }`
- `suites[]`: `{ suite, binary, arrow_user_simd_level, filter, status, exit_code, started_at_utc, finished_at_utc, wall_seconds, user_seconds, sys_seconds, max_rss_kb, cases, expected_cases, missing_cases, json, log }`
- `notes[]`: 说明字符串列表

## 常用命令

```bash
# 全量 19 个 Suite × 5 轮（输出自动写入 results/runs/<run_id>/ 并更新 LATEST）
./scripts/run_benchmarks.sh --repetitions 5 --min-time 0.05s

# 仅跑指定 Suite 或跳过构建
./scripts/run_benchmarks.sh --skip-build --suites bench_text_parsing,bench_text_parsing_arrow_none
./scripts/run_benchmarks.sh --list-suites

# 单独重生成 digest.md 与 summary.csv，或与基线 run 做跨运行对比
python3 scripts/analyze_benchmarks.py results/runs/<run_id>
python3 scripts/analyze_benchmarks.py results/runs/<new_run_id> \
  --baseline results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5

# 转换早期控制台文本日志为统一 JSON 格式
python3 scripts/convert_console_logs.py results/legacy/single_run_console/*.txt \
  --out-dir results/runs/<run_id>/json
```

## 已归档运行索引

| `run_id` | 来源 | 硬件 / ISA | 文件数 | 用例数 | Reps | CPU CV% 中位数 | 说明 |
| :--- | :--- | :--- | ---: | ---: | ---: | ---: | :--- |
| [`legacy-single-run_intel-xeon-2.30ghz-avx2_r1`](./runs/legacy-single-run_intel-xeon-2.30ghz-avx2_r1/) | `converted-console-log` | Intel Xeon @ 2.30GHz (AVX2) | 14 | 539 | 1 | n/a | 支撑 `performance_simd.md` §5.1–5.9；原始 `.txt` 保留于 [`legacy/single_run_console/`](./legacy/single_run_console/) |
| [`20261217T153510Z_intel-xeon-2.30ghz-avx2_r5`](./runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5/) | `migrated` | Intel Xeon @ 2.30GHz (AVX2) | 17 | 1,264 | 5 | `1.17%` | 迁移自旧 `results/multi_run_5reps`（commit `44011cd`），支撑 `docs/benchmark_report_5reps.md` |
| [`20261220T132756Z_intel-xeon-2.00ghz-avx512_r5`](./runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5/) | `run_benchmarks.sh` | Intel(R) Xeon(R) CPU @ 2.00GHz (AVX-512) | 19 | 1,317 | 5 | `0.68%` | `LATEST`；全量 19 Suite 覆盖校验 PASS（总耗时 `574.891s`），`digest.md` 含相对 Haswell 5 轮 run 的 `--baseline` 跨运行对比 |

> `summary.csv` 字段：`suite,name,family,variant,args,baseline_variant,time_unit,repetitions,cpu_median_ns,cpu_mean_ns,cpu_stddev_ns,cpu_cv_pct,real_median_ns,real_cv_pct,bytes_per_second_median,items_per_second_median,speedup_vs_baseline,label`。
