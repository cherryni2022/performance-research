# SIMD Benchmark Statistical Digest (5 Repetitions)

## 1. Run Metadata & Execution Records

- **Run ID**: `20261220T132756Z_intel-xeon-2.00ghz-avx512_r5` (schema `simd-bench-run/v1`, source `run_benchmarks.sh`)
- **Input directory**: `results/runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5` (`results/runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5/json`)
- **JSON files parsed**: 19 | **Total cases**: 1317 | **Unique `(suite, case)`**: 1317
- **Git**: commit `fbde317ef0e07fe4912356ffce168667e8d265ce` (branch `wip/simd-wave1`, dirty=False)
- **Timing (UTC)**: `2026-12-20T13:27:56Z` → `2026-12-20T13:37:31Z` (total wall: `574.891 s`)
- **Load average (start)**: `1.42 1.95 1.01`
- **Host / CPU**: `Intel(R) Xeon(R) CPU @ 2.00GHz` | 4 cores @ 2000 MHz (`devbox`, `Linux-6.18.65-x86_64-with-glibc2.39`, `x86_64`)
- **CPU SIMD flags**: `sse4_2 avx avx2 fma f16c bmi1 bmi2 popcnt pclmulqdq avx512f avx512cd avx512bw avx512dq avx512vl`
- **Caches**: L1D 32 KiB (x2), L1I 32 KiB (x2), L2U 1024 KiB (x2), L3U 39424 KiB (x4)
- **Build**: dir=`build` generator=`Ninja` type=`Release` compiler=`c++ (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0` arrow=`26.0.1` compiled_isa=`x86_64 [AVX2 SSE4.2 FMA BMI2 PCLMUL]`
- **CMake options**: `ENABLE_NATIVE_SIMD=ON` `ENABLE_ARROW_BENCH=ON` `ENABLE_EXT_SIMD_LIBS=ON`
- **Benchmark library**: `debug` (Google Benchmark `?`)
- **Benchmark args**: repetitions=`5` min_time=`0.05s` filter=`None` pin_cpu=`None` | build_performed=`False` ctest=`skipped`
- **JSON custom context (first file)**: `{"simd_bench_arrow_user_simd_level": "unset", "simd_bench_assertions": "disabled(NDEBUG)", "simd_bench_compiled_isa": "x86_64 [AVX2 SSE4.2 FMA BMI2 PCLMUL]", "simd_bench_compiler": "13.3.0"}`

### Suite Execution Records

| Suite | Binary | ARROW Level | Filter | Status | Exit | Wall s | User s | Sys s | Max RSS MiB | Cases | Expected | Coverage |
| :--- | :--- | :--- | :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |
| `bench_compute` | `bench_compute` | `unset` | - | `ok` | 0 | 14.44 | 14.25 | 0.01 | 10.8 | 36 | 36 | ✓ |
| `bench_memory` | `bench_memory` | `unset` | - | `ok` | 0 | 15.84 | 15.72 | 0.05 | 5.4 | 42 | 42 | ✓ |
| `bench_string` | `bench_string` | `unset` | - | `ok` | 0 | 14.20 | 14.05 | 0.01 | 4.2 | 37 | 37 | ✓ |
| `bench_hash` | `bench_hash` | `unset` | - | `ok` | 0 | 12.78 | 12.56 | 0.19 | 18.5 | 33 | 33 | ✓ |
| `bench_filter_encoding` | `bench_filter_encoding` | `unset` | - | `ok` | 0 | 14.80 | 14.46 | 0.20 | 5.4 | 38 | 38 | ✓ |
| `bench_text_parsing` | `bench_text_parsing` | `unset` | - | `ok` | 0 | 32.75 | 32.22 | 0.30 | 62.7 | 82 | 82 | ✓ |
| `bench_hash_libs` | `bench_hash_libs` | `unset` | - | `ok` | 0 | 70.49 | 69.08 | 0.96 | 55.0 | 162 | 162 | ✓ |
| `bench_hash_aggregate` | `bench_hash_aggregate` | `unset` | - | `ok` | 0 | 9.41 | 9.23 | 0.11 | 62.9 | 18 | 18 | ✓ |
| `bench_hash_join` | `bench_hash_join` | `unset` | - | `ok` | 0 | 6.20 | 6.12 | 0.03 | 20.9 | 15 | 15 | ✓ |
| `bench_agg_filter_bitmap` | `bench_agg_filter_bitmap` | `unset` | - | `ok` | 0 | 121.22 | 116.72 | 3.41 | 113.7 | 258 | 258 | ✓ |
| `bench_codec_string` | `bench_codec_string` | `unset` | - | `ok` | 0 | 65.97 | 64.90 | 0.61 | 47.4 | 168 | 168 | ✓ |
| `bench_hashtable_bloom` | `bench_hashtable_bloom` | `unset` | - | `ok` | 0 | 33.70 | 33.00 | 0.08 | 55.3 | 78 | 78 | ✓ |
| `bench_sort_vector` | `bench_sort_vector` | `unset` | - | `ok` | 0 | 65.49 | 64.48 | 0.57 | 56.5 | 159 | 159 | ✓ |
| `bench_arrow_simd` | `bench_arrow` | `unset` | - | `ok` | 0 | 10.16 | 9.53 | 0.51 | 87.0 | 25 | 25 | ✓ |
| `bench_arrow_none` | `bench_arrow` | `NONE` | - | `ok` | 0 | 10.14 | 9.54 | 0.48 | 86.5 | 25 | 25 | ✓ |
| `bench_text_parsing_arrow_none` | `bench_text_parsing` | `NONE` | `Arrow` | `ok` | 0 | 6.80 | 6.53 | 0.20 | 43.3 | 16 | 16 | ✓ |
| `bench_hash_libs_arrow_none` | `bench_hash_libs` | `NONE` | `Arrow` | `ok` | 0 | 18.47 | 17.82 | 0.41 | 54.9 | 37 | 37 | ✓ |
| `bench_agg_arrow_none` | `bench_agg_filter_bitmap` | `NONE` | `Arrow` | `ok` | 0 | 27.13 | 25.93 | 1.05 | 113.4 | 55 | 55 | ✓ |
| `bench_codec_arrow_none` | `bench_codec_string` | `NONE` | `Arrow` | `ok` | 0 | 13.26 | 13.10 | 0.11 | 47.2 | 33 | 33 | ✓ |

### File Inventory

| JSON File | Cases | Reps | Median CPU CV% | Cases CPU CV > 5% | Median Real CV% |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `bench_compute.json` | 36 | 5 | 1.53% | 7 | 2.47% |
| `bench_memory.json` | 42 | 5 | 0.62% | 2 | 0.88% |
| `bench_string.json` | 37 | 5 | 0.68% | 1 | 1.05% |
| `bench_hash.json` | 33 | 5 | 0.64% | 1 | 0.93% |
| `bench_filter_encoding.json` | 38 | 5 | 0.39% | 0 | 0.49% |
| `bench_text_parsing.json` | 82 | 5 | 0.57% | 3 | 0.97% |
| `bench_hash_libs.json` | 162 | 5 | 0.60% | 0 | 0.95% |
| `bench_hash_aggregate.json` | 18 | 5 | 1.13% | 2 | 1.96% |
| `bench_hash_join.json` | 15 | 5 | 1.80% | 0 | 2.31% |
| `bench_agg_filter_bitmap.json` | 258 | 5 | 0.79% | 26 | 1.13% |
| `bench_codec_string.json` | 168 | 5 | 0.69% | 6 | 1.17% |
| `bench_hashtable_bloom.json` | 78 | 5 | 0.77% | 3 | 1.51% |
| `bench_sort_vector.json` | 159 | 5 | 0.51% | 3 | 0.82% |
| `bench_arrow_simd.json` | 25 | 5 | 1.27% | 3 | 2.09% |
| `bench_arrow_none.json` | 25 | 5 | 1.43% | 5 | 2.17% |
| `bench_text_parsing_arrow_none.json` | 16 | 5 | 0.83% | 1 | 1.66% |
| `bench_hash_libs_arrow_none.json` | 37 | 5 | 1.22% | 2 | 2.01% |
| `bench_agg_arrow_none.json` | 55 | 5 | 0.48% | 1 | 0.58% |
| `bench_codec_arrow_none.json` | 33 | 5 | 0.82% | 0 | 0.91% |

## 2. Coverage Check

- **`simd_bench_all` vs individual union**: **PASS**
  - `simd_bench_all` unique cases: `1151`
  - Union of individual binaries: `1151`
  - Duplicates in `simd_bench_all`: `0`
  - Only in `simd_bench_all`: `0`
  - Only in individual binaries: `0`

### Per-Suite Expected vs Actual

| Suite | Status | Actual | Expected | Missing | Missing Cases (first 20) |
| :--- | :--- | ---: | ---: | ---: | :--- |
| `bench_compute` | `ok` | 36 | 36 | 0 | - |
| `bench_memory` | `ok` | 42 | 42 | 0 | - |
| `bench_string` | `ok` | 37 | 37 | 0 | - |
| `bench_hash` | `ok` | 33 | 33 | 0 | - |
| `bench_filter_encoding` | `ok` | 38 | 38 | 0 | - |
| `bench_text_parsing` | `ok` | 82 | 82 | 0 | - |
| `bench_hash_libs` | `ok` | 162 | 162 | 0 | - |
| `bench_hash_aggregate` | `ok` | 18 | 18 | 0 | - |
| `bench_hash_join` | `ok` | 15 | 15 | 0 | - |
| `bench_agg_filter_bitmap` | `ok` | 258 | 258 | 0 | - |
| `bench_codec_string` | `ok` | 168 | 168 | 0 | - |
| `bench_hashtable_bloom` | `ok` | 78 | 78 | 0 | - |
| `bench_sort_vector` | `ok` | 159 | 159 | 0 | - |
| `bench_arrow_simd` | `ok` | 25 | 25 | 0 | - |
| `bench_arrow_none` | `ok` | 25 | 25 | 0 | - |
| `bench_text_parsing_arrow_none` | `ok` | 16 | 16 | 0 | - |
| `bench_hash_libs_arrow_none` | `ok` | 37 | 37 | 0 | - |
| `bench_agg_arrow_none` | `ok` | 55 | 55 | 0 | - |
| `bench_codec_arrow_none` | `ok` | 33 | 33 | 0 | - |

## 3. Overall Stability Summary (CV% Distribution)

| Metric | N | Min | P25 | Median | P75 | P95 | Max | CV ≤ 2% / ≤ 5% | CV > 5% / > 10% |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| CPU Time CV% | 1317 | 0.03% | 0.38% | **0.68%** | 1.45% | 4.99% | 213.51% | 1086 (82.5%) / 1251 (95.0%) | 66 (5.0%) / 14 (1.1%) |
| Real Time CV% | 1317 | 0.05% | 0.51% | **1.10%** | 2.46% | 6.99% | 213.92% | 905 (68.7%) / 1197 (90.9%) | 120 (9.1%) / 29 (2.2%) |

### High-Jitter Cases (CPU or Real Time CV > 5%: 120 cases)

| Suite | Benchmark | CPU Mean ± StdDev | CPU CV% | Real Mean ± StdDev | Real CV% | Throughput | Label |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| `bench_text_parsing` | `BM_CSV_Arrow_BlockParser/262144/0/0` | 14.04 ± 29.97 ms | **213.51%** | 14.64 ± 31.32 ms | 213.92% | 316.36 MiB/s | numeric |
| `bench_arrow_none` | `BM_Arrow_AddFloat64/1048576` | 14.39 ± 27.29 ms | **189.63%** | 14.39 ± 27.29 ms | 189.62% | 8.66 GiB/s | - |
| `bench_arrow_simd` | `BM_Arrow_AddFloat64/1048576` | 13.18 ± 24.48 ms | **185.81%** | 13.83 ± 25.94 ms | 187.58% | 8.51 GiB/s | - |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashAggregate/100000` | 65.39 ± 48.34 ms | **73.92%** | 65.61 ± 48.44 ms | 73.83% | - | - |
| `bench_arrow_none` | `BM_Arrow_Acero_HashAggregate/100000` | 65.89 ± 45.49 ms | **69.03%** | 65.93 ± 45.53 ms | 69.06% | - | - |
| `bench_compute` | `BM_SumI64_SIMD/4096` | 265.3 ± 79.0 ns | **29.79%** | 265.8 ± 79.5 ns | 29.92% | 121.20 GiB/s | - |
| `bench_sort_vector` | `BM_VecL2SqF32_SimSIMD/1536` | 280.5 ± 6.6 ns | **2.34%** | 329.5 ± 85.3 ns | 25.90% | 40.81 GiB/s | simsimd_haswell |
| `bench_compute` | `BM_MinMaxI32_SIMD/65536` | 7,479.1 ± 1,905.3 ns | **25.48%** | 7,494.6 ± 1,906.0 ns | 25.43% | 33.96 GiB/s | - |
| `bench_compute` | `BM_PrefixSumI32_SIMD/65536` | 33.74 ± 2.92 us | **8.66%** | 37.09 ± 8.95 us | 24.13% | 14.56 GiB/s | - |
| `bench_arrow_none` | `BM_Arrow_Acero_HashJoin/50/0` | 36.70 ± 2.22 ms | **6.05%** | 39.91 ± 9.23 ms | 23.14% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_ClickHouse/1048576/10` | 545.9 ± 124.5 us | **22.82%** | 577.6 ± 119.9 us | 20.77% | 14.89 GiB/s | null=10% |
| `bench_compute` | `BM_DotF32_SIMD/4096` | 334.8 ± 68.5 ns | **20.45%** | 335.1 ± 68.3 ns | 20.40% | 93.60 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_Arrow/524288` | 3,986.6 ± 742.3 ns | **18.62%** | 4,004.9 ± 737.8 ns | 18.42% | 15.73 GiB/s | 64KB_L2 |
| `bench_hashtable_bloom` | `BM_HashTableProbe_ClickHouseOpenAddr/4096/50/10` | 1.194 ± 0.083 ms | **6.95%** | 1.289 ± 0.203 ms | 15.73% | - | L2 load=50% hit=10% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_Arrow/65536` | 474.4 ± 53.0 ns | **11.17%** | 490.9 ± 71.2 ns | 14.50% | 16.24 GiB/s | 8KB_L1 |
| `bench_agg_filter_bitmap` | `BM_AggNull_Count_DorisBitmap/65536/10` | 279.1 ± 2.3 ns | **0.84%** | 299.2 ± 41.0 ns | 13.69% | - | null=10% |
| `bench_sort_vector` | `BM_VecCosineF32_SIMD/768` | 86.03 ± 1.93 ns | **2.25%** | 94.51 ± 12.79 ns | 13.53% | 66.54 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BytesToBits_SIMD/8388608` | 604.1 ± 77.4 us | **12.81%** | 611.8 ± 77.9 us | 12.73% | 14.73 GiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/65536` | 17.34 ± 0.86 us | **4.98%** | 19.30 ± 2.38 us | 12.31% | 451.41 MiB/s | 8KB_L1 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_Arrow/8388608` | 68.83 ± 8.05 us | **11.70%** | 68.97 ± 8.27 us | 11.99% | 14.33 GiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_SIMD/65536` | 297.9 ± 27.5 ns | **9.22%** | 307.1 ± 36.1 ns | 11.75% | 25.77 GiB/s | 8KB_L1 |
| `bench_hash_libs_arrow_none` | `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 463.5 ± 32.0 us | **6.89%** | 486.6 ± 56.1 us | 11.53% | 2.11 GiB/s | scalar |
| `bench_agg_arrow_none` | `BM_TakeGatherI64_Arrow/4194304/1` | 104.9 ± 2.6 us | **2.47%** | 109.5 ± 12.3 us | 11.25% | 11.64 GiB/s | DRAM_clustered |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BytesToBits_SIMD/524288` | 18.74 ± 1.78 us | **9.51%** | 19.26 ± 2.17 us | 11.24% | 29.51 GiB/s | 64KB_L2 |
| `bench_hash_libs` | `BM_HashLib_HighwayHash64_SSE41/4096` | 661.1 ± 4.0 ns | **0.60%** | 698.3 ± 75.4 ns | 10.80% | 5.77 GiB/s | SSE4.1 |
| `bench_text_parsing` | `BM_UTF8_Validate_Simdutf_SIMD/1048576/1` | 121.9 ± 4.9 us | **4.06%** | 136.4 ± 14.4 us | 10.55% | 8.02 GiB/s | haswell/multilingual |
| `bench_hash_aggregate` | `BM_HashAgg_ClickHouseStyle/300000/1` | 76.08 ± 7.98 ms | **10.49%** | 76.25 ± 8.04 ms | 10.54% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Or_SIMD/65536` | 241.9 ± 1.7 ns | **0.70%** | 266.6 ± 27.4 ns | 10.29% | 94.61 GiB/s | 8KB_L1 |
| `bench_string` | `BM_Strlen_Libc/65536` | 854.8 ± 29.8 ns | **3.48%** | 918.6 ± 94.4 ns | 10.28% | 71.48 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_SIMD/8388608` | 51.29 ± 5.02 us | **9.79%** | 51.57 ± 4.98 us | 9.66% | 19.19 GiB/s | 1MB_L3_DRAM |
| `bench_text_parsing` | `BM_JSON_Simdjson_DOM_Fallback/2097152` | 6.918 ± 0.526 ms | **7.60%** | 7.000 ± 0.682 ms | 9.75% | 290.33 MiB/s | fallback |
| `bench_codec_string` | `BM_StringSplit_Scalar/65536` | 110.3 ± 10.4 us | **9.44%** | 111.8 ± 10.9 us | 9.75% | 570.99 MiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_SIMD/524288` | 2,663.6 ± 257.2 ns | **9.66%** | 2,669.4 ± 255.6 ns | 9.58% | 23.08 GiB/s | 64KB_L2 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_HwU64/8388608` | 58.04 ± 4.53 us | **7.81%** | 59.48 ± 5.34 us | 8.97% | 16.90 GiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_ClickHouse/1048576/50` | 446.8 ± 25.2 us | **5.65%** | 460.7 ± 41.1 us | 8.93% | 17.53 GiB/s | null=50% |
| `bench_hash_libs` | `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 436.8 ± 6.3 us | **1.45%** | 458.5 ± 40.6 us | 8.85% | 2.24 GiB/s | flags=0 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Or_Scalar/8388608` | 151.9 ± 8.7 us | **5.75%** | 158.7 ± 13.8 us | 8.71% | 19.34 GiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/524288` | 141.9 ± 8.1 us | **5.74%** | 152.0 ± 13.1 us | 8.64% | 441.76 MiB/s | 64KB_L2 |
| `bench_sort_vector` | `BM_VecDotF32_SimSIMD_Serial/128` | 134.7 ± 5.7 ns | **4.23%** | 137.5 ± 11.9 ns | 8.62% | 7.09 GiB/s | simsimd_serial |
| `bench_hash_aggregate` | `BM_HashAgg_ScalarStdMap/300000/1` | 305.4 ± 25.6 ms | **8.38%** | 306.8 ± 26.4 ms | 8.62% | - | - |
| `bench_hashtable_bloom` | `BM_HashTableProbe_ClickHouseOpenAddr/4096/85/90` | 1.427 ± 0.106 ms | **7.45%** | 1.443 ± 0.123 ms | 8.55% | - | L2 load=85% hit=90% |
| `bench_arrow_none` | `BM_Arrow_Acero_HashJoin/50/1` | 42.97 ± 3.17 ms | **7.37%** | 43.86 ± 3.71 ms | 8.45% | - | - |
| `bench_arrow_none` | `BM_Arrow_AddFloat64/65536` | 65.85 ± 4.74 us | **7.20%** | 66.82 ± 5.62 us | 8.41% | 22.35 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_Scalar/1048576/50` | 5.855 ± 0.125 ms | **2.13%** | 6.067 ± 0.499 ms | 8.23% | 1.33 GiB/s | null=50% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BytesToBits_SIMD/65536` | 2,293.7 ± 148.7 ns | **6.48%** | 2,364.1 ± 191.2 ns | 8.09% | 30.04 GiB/s | 8KB_L1 |
| `bench_sort_vector` | `BM_VecCosineF32_SIMD/128` | 29.87 ± 2.28 ns | **7.62%** | 29.99 ± 2.40 ns | 8.00% | 32.08 GiB/s | - |
| `bench_arrow_simd` | `BM_Arrow_DictionaryEncodeInt64/100000` | 20.01 ± 1.45 ms | **7.26%** | 20.16 ± 1.61 ms | 7.97% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_HwU64/524288` | 3,449.6 ± 182.3 ns | **5.28%** | 3,561.9 ± 283.0 ns | 7.95% | 17.73 GiB/s | 64KB_L2 |
| `bench_hashtable_bloom` | `BM_HashTableProbe_MetaF14Chunk/4096/50/90` | 576.2 ± 8.2 us | **1.43%** | 634.8 ± 50.2 us | 7.91% | - | L2 load=50% hit=90% |
| `bench_hash_libs_arrow_none` | `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 445.6 ± 9.7 us | **2.18%** | 469.3 ± 37.0 us | 7.88% | 2.19 GiB/s | flags=0 |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashAggregate/100` | 7.406 ± 0.105 ms | **1.41%** | 7.672 ± 0.599 ms | 7.80% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgF64_DorisBitmap/1048576/10` | 403.5 ± 7.3 us | **1.81%** | 425.2 ± 33.0 us | 7.75% | 19.37 GiB/s | null=10% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_Scalar/65536` | 30.58 ± 1.88 us | **6.14%** | 31.15 ± 2.39 us | 7.69% | 2.25 GiB/s | 8KB_L1 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Scalar/524288/50` | 3.209 ± 0.224 ms | **6.98%** | 3.242 ± 0.248 ms | 7.63% | 19.55 MiB/s | 64KB_L2 density=50% |
| `bench_sort_vector` | `BM_VecL2SqF32_Scalar/128` | 189.2 ± 5.0 ns | **2.66%** | 197.4 ± 15.0 ns | 7.62% | 5.04 GiB/s | - |
| `bench_sort_vector` | `BM_VecDotF32_SIMD/128` | 10.29 ± 0.72 ns | **6.97%** | 10.46 ± 0.80 ns | 7.62% | 93.05 GiB/s | - |
| `bench_compute` | `BM_SumI64_Scalar/1048576` | 580.2 ± 33.1 us | **5.70%** | 589.8 ± 44.3 us | 7.52% | 13.50 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Scalar/524288/1` | 716.6 ± 38.1 us | **5.32%** | 728.9 ± 53.6 us | 7.36% | 87.42 MiB/s | 64KB_L2 density=1% |
| `bench_memory` | `BM_Memcmp_Libc/16384` | 227.8 ± 16.4 ns | **7.19%** | 228.4 ± 16.8 ns | 7.36% | 134.49 GiB/s | - |
| `bench_codec_string` | `BM_StringSplit_Scalar/1048576` | 1.694 ± 0.118 ms | **6.95%** | 1.767 ± 0.129 ms | 7.32% | 592.37 MiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_Count_DorisBitmap/1048576/50` | 4,652.9 ± 304.4 ns | **6.54%** | 4,673.0 ± 341.3 ns | 7.30% | - | null=50% |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_WithSIMDBloom/20` | 11.60 ± 0.44 ms | **3.78%** | 11.86 ± 0.86 ms | 7.25% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_SIMD/8388608` | 598.1 ± 42.5 us | **7.10%** | 600.9 ± 42.0 us | 6.98% | 14.76 GiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.724 ± 0.176 ms | **2.02%** | 9.169 ± 0.647 ms | 7.05% | 917.27 MiB/s | null=10% |
| `bench_agg_filter_bitmap` | `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 9.623 ± 0.071 ms | **0.74%** | 10.00 ± 0.71 ms | 7.05% | 831.39 MiB/s | null=50% |
| `bench_codec_string` | `BM_LikeMatch_Scalar/1` | 151.3 ± 6.6 us | **4.35%** | 154.2 ± 10.8 us | 7.00% | 4.85 GiB/s | prefix% hits=928 |
| `bench_arrow_none` | `BM_Arrow_ValidateUTF8/4096` | 420.5 ± 13.6 ns | **3.25%** | 430.2 ± 30.1 ns | 7.00% | 9.08 GiB/s | - |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_WithSIMDBloom/100` | 29.63 ± 0.83 ms | **2.82%** | 30.26 ± 2.11 ms | 6.99% | - | - |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_NoBloom/20` | 13.34 ± 0.50 ms | **3.75%** | 13.67 ± 0.94 ms | 6.87% | - | - |
| `bench_compute` | `BM_PrefixSumI32_SIMD/4096` | 1,984.9 ± 39.8 ns | **2.00%** | 2,089.4 ± 142.9 ns | 6.84% | 15.38 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BytesToBits_Scalar/8388608` | 40.40 ± 2.17 ms | **5.38%** | 40.92 ± 2.80 ms | 6.84% | 223.32 MiB/s | 1MB_L3_DRAM |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/8388608` | 2.283 ± 0.142 ms | **6.21%** | 2.305 ± 0.156 ms | 6.78% | 439.33 MiB/s | 1MB_L3_DRAM |
| `bench_string` | `BM_HexEncode_Scalar/65536` | 76.77 ± 0.52 us | **0.68%** | 79.72 ± 5.38 us | 6.75% | 814.19 MiB/s | - |
| `bench_hash_libs` | `BM_HashLib_CRC32C_HW/256` | 13.98 ± 0.23 ns | **1.67%** | 14.50 ± 0.98 ns | 6.73% | 17.06 GiB/s | hw_scalar_crc32c |
| `bench_compute` | `BM_PrefixSumI32_Scalar/4096` | 2,290.7 ± 145.0 ns | **6.33%** | 2,299.8 ± 153.9 ns | 6.69% | 13.36 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_HwU64/65536` | 451.0 ± 27.8 ns | **6.15%** | 454.7 ± 30.0 ns | 6.61% | 16.97 GiB/s | 8KB_L1 |
| `bench_agg_arrow_none` | `BM_AggNull_MinMaxF64_Arrow/65536/10` | 550.3 ± 10.4 us | **1.90%** | 577.7 ± 38.1 us | 6.60% | 908.92 MiB/s | null=10% |
| `bench_hash_libs_arrow_none` | `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 1.065 ± 0.045 ms | **4.25%** | 1.119 ± 0.074 ms | 6.59% | 3.67 GiB/s | scalar |
| `bench_hashtable_bloom` | `BM_HashTableProbe_StdUnorderedMap/262144/85/10` | 5.600 ± 0.320 ms | **5.71%** | 5.646 ± 0.371 ms | 6.57% | - | L3 load=85% hit=10% |
| `bench_agg_filter_bitmap` | `BM_TakeGatherI32_Scalar/4194304/1` | 58.96 ± 2.01 us | **3.42%** | 59.97 ± 3.92 us | 6.54% | 12.43 GiB/s | DRAM_clustered |
| `bench_hashtable_bloom` | `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/50` | 397.0 ± 12.8 us | **3.22%** | 420.1 ± 27.4 us | 6.52% | 2.46 GiB/s | 4MB(L3) hit=50% |
| `bench_hash_libs_arrow_none` | `BM_HashLib_Arrow_ComputeStringHash/1024` | 53.25 ± 3.45 ns | **6.49%** | 54.00 ± 3.36 ns | 6.22% | 17.97 GiB/s | arrow_util_hashing |
| `bench_arrow_none` | `BM_Arrow_DictionaryEncodeInt64/100000` | 17.73 ± 0.82 ms | **4.60%** | 18.13 ± 1.17 ms | 6.46% | - | - |
| `bench_string` | `BM_ToLowerAscii_Scalar/1048576` | 1.327 ± 0.079 ms | **5.94%** | 1.339 ± 0.084 ms | 6.30% | 755.79 MiB/s | - |
| `bench_codec_string` | `BM_DeltaDecode_I64_SIMD/1048576` | 848.2 ± 35.2 us | **4.16%** | 857.9 ± 54.0 us | 6.29% | 9.22 GiB/s | - |
| `bench_text_parsing_arrow_none` | `BM_CSV_Arrow_BlockParser/262144/0/0` | 641.6 ± 35.6 us | **5.55%** | 650.5 ± 40.9 us | 6.29% | 390.57 MiB/s | numeric |
| `bench_agg_arrow_none` | `BM_AggNull_MinMaxI64_Arrow/65536/10` | 182.4 ± 11.4 us | **6.24%** | 182.7 ± 11.4 us | 6.24% | 2.68 GiB/s | null=10% |
| `bench_hashtable_bloom` | `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/100` | 406.5 ± 5.4 us | **1.32%** | 425.7 ± 26.4 us | 6.20% | 2.40 GiB/s | 4MB(L3) hit=100% |
| `bench_codec_string` | `BM_ByteStreamSplitEncode_F32_Parquet/65536` | 48.38 ± 0.99 us | **2.04%** | 50.10 ± 3.09 us | 6.16% | 5.05 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Scalar/524288/10` | 1.187 ± 0.065 ms | **5.49%** | 1.208 ± 0.074 ms | 6.13% | 52.78 MiB/s | 64KB_L2 density=10% |
| `bench_sort_vector` | `BM_VecDotF32_Faiss16/1536` | 144.5 ± 1.1 ns | **0.78%** | 151.0 ± 9.2 ns | 6.11% | 79.20 GiB/s | - |
| `bench_sort_vector` | `BM_MergeI32_Std/4096` | 19.26 ± 0.40 us | **2.09%** | 19.86 ± 1.21 us | 6.10% | 1.58 GiB/s | - |
| `bench_sort_vector` | `BM_VecL2SqF32_SimSIMD_Serial/128` | 144.8 ± 5.1 ns | **3.52%** | 148.3 ± 9.0 ns | 6.09% | 6.59 GiB/s | simsimd_serial |
| `bench_text_parsing` | `BM_JSON_Nlohmann_ParseSum/2097152` | 71.69 ± 4.09 ms | **5.70%** | 72.03 ± 4.38 ms | 6.09% | 27.97 MiB/s | nlohmann_scalar |
| `bench_hashtable_bloom` | `BM_BloomProbe_ParquetSBBF_SIMD/4194304/50` | 561.4 ± 9.6 us | **1.70%** | 603.3 ± 36.4 us | 6.04% | 1.74 GiB/s | 4MB(L3) hit=50% |
| `bench_codec_string` | `BM_SubstrSearch_Arrow/1048576/16` | 3.966 ± 0.170 ms | **4.28%** | 4.122 ± 0.249 ms | 6.03% | 252.50 MiB/s | - |
| `bench_sort_vector` | `BM_BatchL2SqF32_SIMD4x` | 5.839 ± 0.207 ms | **3.54%** | 5.979 ± 0.359 ms | 6.00% | 8.04 GiB/s | 16384x768D_48MiB_simd4x_qreuse |
| `bench_filter_encoding` | `BM_SelectionVector_SIMD/10` | 181.2 ± 1.0 us | **0.55%** | 190.4 ± 11.4 us | 5.98% | - | - |
| `bench_text_parsing` | `BM_UTF8_Validate_Arrow/1048576/0` | 105.7 ± 2.7 us | **2.57%** | 109.0 ± 6.5 us | 5.96% | 9.25 GiB/s | arrow/ascii |
| `bench_memory` | `BM_Memcmp_Scalar/16384` | 13.05 ± 0.75 us | **5.76%** | 13.09 ± 0.77 us | 5.92% | 2.34 GiB/s | - |
| `bench_codec_string` | `BM_SubstrSearch_Arrow/65536/4` | 261.2 ± 15.3 us | **5.87%** | 261.5 ± 15.1 us | 5.78% | 239.94 MiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_Scalar/524288` | 248.7 ± 14.5 us | **5.82%** | 252.3 ± 14.7 us | 5.83% | 2.21 GiB/s | 64KB_L2 |
| `bench_sort_vector` | `BM_VecCosineF32_SimSIMD/768` | 159.1 ± 2.8 ns | **1.74%** | 165.1 ± 9.6 ns | 5.81% | 35.97 GiB/s | simsimd_haswell |
| `bench_compute` | `BM_SumI64_SIMD/1048576` | 377.9 ± 6.5 us | **1.71%** | 397.7 ± 22.7 us | 5.70% | 20.68 GiB/s | - |
| `bench_filter_encoding` | `BM_DeltaDecode_Scalar/262144` | 321.4 ± 13.5 us | **4.21%** | 338.0 ± 18.6 us | 5.52% | 3.04 GiB/s | - |
| `bench_arrow_none` | `BM_Arrow_SumInt64/65536` | 30.14 ± 1.45 us | **4.82%** | 30.26 ± 1.66 us | 5.49% | 16.23 GiB/s | - |
| `bench_hash` | `BM_HashBytes_SIMDStripe/65536` | 3,101.3 ± 167.9 ns | **5.41%** | 3,102.9 ± 168.3 ns | 5.43% | 19.73 GiB/s | - |
| `bench_codec_string` | `BM_RegexMatch_Arrow` | 568.5 ± 9.1 us | **1.61%** | 605.9 ± 32.8 us | 5.42% | 606.86 MiB/s | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_SIMD/65536` | 2,050.9 ± 111.1 ns | **5.42%** | 2,059.8 ± 109.9 ns | 5.34% | 33.55 GiB/s | 8KB_L1 |
| `bench_compute` | `BM_MinMaxI32_SIMD/1048576` | 181.7 ± 9.7 us | **5.34%** | 181.8 ± 9.7 us | 5.35% | 21.55 GiB/s | - |
| `bench_hash_libs_arrow_none` | `BM_HashLib_Arrow_ComputeStringHash/1048576` | 46.70 ± 2.08 us | **4.46%** | 47.63 ± 2.55 us | 5.34% | 20.94 GiB/s | arrow_util_hashing |
| `bench_codec_string` | `BM_ByteStreamSplitDecode_F32_Parquet/262144` | 120.9 ± 6.3 us | **5.20%** | 121.3 ± 6.5 us | 5.33% | 8.09 GiB/s | - |
| `bench_hash_libs` | `BM_HashLib_CRC32C_HW/1024` | 50.89 ± 0.87 ns | **1.71%** | 52.21 ± 2.72 ns | 5.21% | 18.74 GiB/s | hw_scalar_crc32c |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_NoBloom/100` | 25.55 ± 0.56 ms | **2.20%** | 26.19 ± 1.36 ms | 5.21% | - | - |
| `bench_codec_string` | `BM_SubstrSearch_SIMD_1Char/1048576/4` | 581.4 ± 29.3 us | **5.05%** | 582.2 ± 30.3 us | 5.20% | 1.68 GiB/s | - |
| `bench_sort_vector` | `BM_SortI32_Std/4096/1` | 47.37 ± 2.41 us | **5.09%** | 47.58 ± 2.47 us | 5.19% | 330.50 MiB/s | nearly_sorted |
| `bench_codec_string` | `BM_ByteStreamSplitDecode_F32_SIMD/262144` | 85.86 ± 4.32 us | **5.03%** | 86.03 ± 4.41 us | 5.12% | 11.40 GiB/s | - |
| `bench_hash_libs_arrow_none` | `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.678 ± 0.120 ms | **3.27%** | 3.726 ± 0.189 ms | 5.06% | 2.66 GiB/s | flags=0 |
| `bench_agg_filter_bitmap` | `BM_AggNull_Count_Scalar/1048576/0` | 569.8 ± 24.7 us | **4.33%** | 573.9 ± 29.0 us | 5.05% | - | null=0% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_And_Scalar/65536` | 667.9 ± 32.8 ns | **4.90%** | 669.1 ± 33.6 ns | 5.02% | 34.34 GiB/s | 8KB_L1 |

## 4. Apache Arrow Runtime Dispatch (`NONE` vs Default/SIMD)

### Arrow Runtime Dispatch: `bench_arrow` (`ARROW_USER_SIMD_LEVEL=NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_Arrow_SumInt64/65536` | 29.54 us | 12.47 us | **2.37x** | 16.53 GiB/s | 39.16 GiB/s | 4.82% / 0.15% |
| `BM_Arrow_SumInt64/1048576` | 434.5 us | 374.2 us | **1.16x** | 17.98 GiB/s | 20.88 GiB/s | 0.88% / 0.82% |
| `BM_Arrow_MinMaxInt32/65536` | 13.80 us | 10.64 us | **1.30x** | 17.69 GiB/s | 22.96 GiB/s | 0.31% / 2.27% |
| `BM_Arrow_MinMaxInt32/1048576` | 197.2 us | 192.8 us | **1.02x** | 19.81 GiB/s | 20.26 GiB/s | 0.55% / 2.85% |
| `BM_Arrow_AddFloat64/65536` | 67.12 us | 67.43 us | **1.00x** ⚠ | 21.83 GiB/s | 21.72 GiB/s | 7.20% / 1.77% |
| `BM_Arrow_AddFloat64/1048576` | 2.185 ms | 2.211 ms | **0.99x** ⚠ | 10.72 GiB/s | 10.60 GiB/s | 189.63% / 185.81% |
| `BM_Arrow_CompareGtInt32/65536` | 37.06 us | 37.36 us | **0.99x** | 6.59 GiB/s | 6.53 GiB/s | 0.45% / 0.76% |
| `BM_Arrow_CompareGtInt32/1048576` | 562.4 us | 576.3 us | **0.98x** | 6.95 GiB/s | 6.78 GiB/s | 0.31% / 0.61% |
| `BM_Arrow_FilterInt32/1` | 60.47 us | 62.10 us | **0.97x** | - | - | 1.14% / 1.27% |
| `BM_Arrow_FilterInt32/50` | 1.093 ms | 1.100 ms | **0.99x** | - | - | 0.59% / 0.69% |
| `BM_Arrow_FilterInt32/90` | 530.7 us | 534.6 us | **0.99x** | - | - | 1.49% / 0.55% |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.628 ms | 3.658 ms | **0.99x** | - | - | 0.55% / 0.35% |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.385 ms | 4.413 ms | **0.99x** | - | - | 1.09% / 1.17% |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 17.67 ms | 19.19 ms | **0.92x** ⚠ | - | - | 4.60% / 7.26% |
| `BM_Arrow_BitmapAndCount/65536` | 829.4 ns | 826.1 ns | **1.00x** | 27.60 GiB/s | 27.71 GiB/s | 0.59% / 0.96% |
| `BM_Arrow_BitmapAndCount/1048576` | 14.49 us | 14.31 us | **1.01x** | 25.27 GiB/s | 25.59 GiB/s | 2.07% / 0.23% |
| `BM_Arrow_ValidateUTF8/4096` | 416.1 ns | 411.8 ns | **1.01x** | 9.17 GiB/s | 9.26 GiB/s | 3.25% / 0.36% |
| `BM_Arrow_ValidateUTF8/262144` | 25.30 us | 25.33 us | **1.00x** | 9.65 GiB/s | 9.64 GiB/s | 0.14% / 0.27% |
| `BM_Arrow_Acero_HashAggregate/100` | 6.482 ms | 7.363 ms | **0.88x** | - | - | 1.43% / 1.41% |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.445 ms | 8.727 ms | **0.97x** | - | - | 1.30% / 2.13% |
| `BM_Arrow_Acero_HashAggregate/100000` | 53.11 ms | 49.62 ms | **1.07x** ⚠ | - | - | 69.03% / 73.92% |
| `BM_Arrow_Acero_HashJoin/5/0` | 24.35 ms | 25.53 ms | **0.95x** | - | - | 2.73% / 1.50% |
| `BM_Arrow_Acero_HashJoin/5/1` | 28.57 ms | 25.61 ms | **1.12x** | - | - | 2.47% / 3.88% |
| `BM_Arrow_Acero_HashJoin/50/0` | 35.68 ms | 35.17 ms | **1.01x** ⚠ | - | - | 6.05% / 1.35% |
| `BM_Arrow_Acero_HashJoin/50/1` | 41.87 ms | 32.89 ms | **1.27x** ⚠ | - | - | 7.37% / 3.65% |

### Arrow Runtime Dispatch: `bench_text_parsing` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 626.8 us | 640.8 us | **0.98x** ⚠ | 398.91 MiB/s | 390.19 MiB/s | 5.55% / 213.51% |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 615.6 us | 619.0 us | **0.99x** | 406.13 MiB/s | 403.90 MiB/s | 2.87% / 0.55% |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 522.5 us | 522.5 us | **1.00x** | 478.59 MiB/s | 478.64 MiB/s | 0.83% / 0.21% |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 518.8 us | 519.4 us | **1.00x** | 482.04 MiB/s | 481.47 MiB/s | 0.44% / 0.28% |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.101 ms | 5.040 ms | **1.01x** | 392.10 MiB/s | 396.80 MiB/s | 1.47% / 1.24% |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.659 ms | 3.622 ms | **1.01x** | 546.65 MiB/s | 552.23 MiB/s | 0.80% / 0.98% |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.542 ms | 1.554 ms | **0.99x** | 162.11 MiB/s | 160.90 MiB/s | 0.61% / 1.33% |
| `BM_CSV_Arrow_TableReader/262144/1` | 981.0 us | 972.1 us | **1.01x** | 254.90 MiB/s | 257.26 MiB/s | 1.43% / 0.51% |
| `BM_CSV_Arrow_TableReader/2097152/0` | 11.61 ms | 11.25 ms | **1.03x** | 172.33 MiB/s | 177.81 MiB/s | 1.10% / 0.99% |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.612 ms | 6.308 ms | **1.05x** | 302.48 MiB/s | 317.09 MiB/s | 1.01% / 0.76% |
| `BM_UTF8_Validate_Arrow/4096/0` | 413.7 ns | 410.4 ns | **1.01x** | 9.22 GiB/s | 9.29 GiB/s | 0.80% / 0.17% |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,407.4 ns | 6,403.3 ns | **1.00x** | 9.53 GiB/s | 9.53 GiB/s | 1.77% / 0.96% |
| `BM_UTF8_Validate_Arrow/1048576/0` | 102.8 us | 104.6 us | **0.98x** | 9.50 GiB/s | 9.33 GiB/s | 0.46% / 2.57% |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,097.2 ns | 3,120.5 ns | **0.99x** | 1.23 GiB/s | 1.22 GiB/s | 0.32% / 1.34% |
| `BM_UTF8_Validate_Arrow/65536/1` | 49.72 us | 50.23 us | **0.99x** | 1.23 GiB/s | 1.22 GiB/s | 0.84% / 4.53% |
| `BM_UTF8_Validate_Arrow/1048576/1` | 803.7 us | 807.4 us | **1.00x** | 1.22 GiB/s | 1.21 GiB/s | 0.11% / 0.64% |

### Arrow Runtime Dispatch: `bench_hash_libs` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_HashLib_Arrow_ComputeStringHash/16` | 1.172 ns | 1.161 ns | **1.01x** | 12.71 GiB/s | 12.83 GiB/s | 0.83% / 0.42% |
| `BM_HashLib_Arrow_ComputeStringHash/64` | 8.956 ns | 8.895 ns | **1.01x** | 6.65 GiB/s | 6.70 GiB/s | 0.34% / 0.22% |
| `BM_HashLib_Arrow_ComputeStringHash/256` | 20.51 ns | 21.05 ns | **0.97x** | 11.62 GiB/s | 11.33 GiB/s | 0.48% / 0.55% |
| `BM_HashLib_Arrow_ComputeStringHash/1024` | 53.82 ns | 50.84 ns | **1.06x** ⚠ | 17.72 GiB/s | 18.76 GiB/s | 6.49% / 3.56% |
| `BM_HashLib_Arrow_ComputeStringHash/4096` | 178.6 ns | 179.2 ns | **1.00x** | 21.36 GiB/s | 21.29 GiB/s | 3.91% / 4.14% |
| `BM_HashLib_Arrow_ComputeStringHash/65536` | 2,741.4 ns | 2,743.5 ns | **1.00x** | 22.26 GiB/s | 22.25 GiB/s | 2.49% / 4.08% |
| `BM_HashLib_Arrow_ComputeStringHash/1048576` | 46.41 us | 45.91 us | **1.01x** | 21.04 GiB/s | 21.27 GiB/s | 4.46% / 2.60% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/8` | 45.55 us | 44.79 us | **1.02x** | 10.72 GiB/s | 10.90 GiB/s | 1.79% / 1.77% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 442.4 us | 435.0 us | **1.02x** | 2.21 GiB/s | 2.24 GiB/s | 2.18% / 1.45% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/24` | 731.8 us | 717.0 us | **1.02x** | 2.00 GiB/s | 2.04 GiB/s | 1.66% / 0.25% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/32` | 724.3 us | 718.3 us | **1.01x** | 2.70 GiB/s | 2.72 GiB/s | 2.05% / 0.60% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/64` | 1.017 ms | 1.001 ms | **1.02x** | 3.84 GiB/s | 3.90 GiB/s | 1.79% / 0.62% |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/512` | 8.525 ms | 8.179 ms | **1.04x** | 3.67 GiB/s | 3.82 GiB/s | 0.87% / 3.58% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/8` | 43.97 us | 42.68 us | **1.03x** | 11.10 GiB/s | 11.44 GiB/s | 1.80% / 0.29% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 450.8 us | 173.7 us | **2.60x** ⚠ | 2.17 GiB/s | 5.62 GiB/s | 6.89% / 1.10% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/24` | 727.5 us | 256.9 us | **2.83x** | 2.01 GiB/s | 5.70 GiB/s | 0.44% / 3.58% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/32` | 729.6 us | 261.9 us | **2.79x** | 2.68 GiB/s | 7.46 GiB/s | 1.63% / 2.16% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 1.053 ms | 452.5 us | **2.33x** | 3.71 GiB/s | 8.63 GiB/s | 4.25% / 0.48% |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/512` | 8.656 ms | 6.458 ms | **1.34x** | 3.61 GiB/s | 4.84 GiB/s | 1.21% / 2.85% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/8` | 68.62 us | 68.24 us | **1.01x** | 7.12 GiB/s | 7.16 GiB/s | 0.45% / 0.61% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/16` | 749.4 us | 745.0 us | **1.01x** | 1.30 GiB/s | 1.31 GiB/s | 0.27% / 0.19% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/24` | 748.1 us | 749.7 us | **1.00x** | 1.96 GiB/s | 1.95 GiB/s | 1.80% / 0.60% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/32` | 754.0 us | 746.2 us | **1.01x** | 2.59 GiB/s | 2.62 GiB/s | 0.28% / 0.13% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/64` | 1.043 ms | 1.030 ms | **1.01x** | 3.75 GiB/s | 3.79 GiB/s | 0.35% / 0.19% |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/512` | 6.569 ms | 6.163 ms | **1.07x** | 4.76 GiB/s | 5.07 GiB/s | 1.30% / 4.13% |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/8/32` | 1.429 ms | 1.408 ms | **1.01x** | 874.53 MiB/s | 887.39 MiB/s | 0.62% / 0.47% |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/32/96` | 2.068 ms | 2.051 ms | **1.01x** | 1.89 GiB/s | 1.90 GiB/s | 1.22% / 0.18% |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.697 ms | 3.504 ms | **1.06x** | 2.64 GiB/s | 2.79 GiB/s | 3.27% / 1.01% |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/8/32` | 1.408 ms | 689.4 us | **2.04x** | 887.39 MiB/s | 1.77 GiB/s | 0.29% / 0.62% |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/32/96` | 2.069 ms | 1.096 ms | **1.89x** | 1.89 GiB/s | 3.56 GiB/s | 0.60% / 0.51% |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/64/256` | 3.561 ms | 2.249 ms | **1.58x** | 2.74 GiB/s | 4.34 GiB/s | 1.26% / 0.47% |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/8/32` | 1.732 ms | 1.725 ms | **1.00x** | 721.35 MiB/s | 724.49 MiB/s | 0.73% / 0.60% |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/32/96` | 2.354 ms | 2.351 ms | **1.00x** | 1.66 GiB/s | 1.66 GiB/s | 0.20% / 0.62% |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/64/256` | 3.350 ms | 3.241 ms | **1.03x** | 2.91 GiB/s | 3.01 GiB/s | 2.06% / 0.65% |
| `BM_BatchVarLen_Arrow_ComputeStringHash/8/32` | 722.9 us | 717.4 us | **1.01x** | 1.69 GiB/s | 1.70 GiB/s | 0.32% / 0.26% |
| `BM_BatchVarLen_Arrow_ComputeStringHash/32/96` | 1.150 ms | 1.149 ms | **1.00x** | 3.40 GiB/s | 3.40 GiB/s | 0.24% / 0.33% |
| `BM_BatchVarLen_Arrow_ComputeStringHash/64/256` | 2.228 ms | 2.267 ms | **0.98x** | 4.38 GiB/s | 4.31 GiB/s | 0.47% / 0.59% |

### Arrow Runtime Dispatch: `bench_agg_filter_bitmap` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_AggNull_SumI64_Arrow/65536/0` | 30.34 us | 15.55 us | **1.95x** | 16.09 GiB/s | 31.40 GiB/s | 2.02% / 0.28% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 168.2 us | 182.3 us | **0.92x** | 2.90 GiB/s | 2.68 GiB/s | 0.62% / 0.35% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 308.3 us | 285.8 us | **1.08x** | 1.58 GiB/s | 1.71 GiB/s | 1.40% / 4.83% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 437.4 us | 370.7 us | **1.18x** | 17.86 GiB/s | 21.07 GiB/s | 0.52% / 0.27% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 2.861 ms | 2.929 ms | **0.98x** | 2.73 GiB/s | 2.67 GiB/s | 0.44% / 0.27% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 5.020 ms | 4.578 ms | **1.10x** | 1.56 GiB/s | 1.71 GiB/s | 1.16% / 0.55% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 230.7 us | 262.5 us | **0.88x** | 2.12 GiB/s | 1.86 GiB/s | 0.37% / 0.29% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 614.1 us | 585.2 us | **1.05x** | 12.72 GiB/s | 13.35 GiB/s | 1.03% / 0.97% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 3.712 ms | 4.233 ms | **0.88x** | 2.10 GiB/s | 1.85 GiB/s | 0.48% / 0.94% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.019 ms | 6.757 ms | **0.89x** | 1.30 GiB/s | 1.16 GiB/s | 0.62% / 0.65% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 177.7 us | 451.2 us | **0.39x** ⚠ | 2.75 GiB/s | 1.08 GiB/s | 6.24% / 0.23% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 984.4 us | 386.0 us | **2.55x** | 7.94 GiB/s | 20.24 GiB/s | 0.79% / 0.29% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 2.856 ms | 7.232 ms | **0.39x** | 2.74 GiB/s | 1.08 GiB/s | 1.02% / 0.89% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 6.520 ms | 9.611 ms | **0.68x** | 1.20 GiB/s | 832.36 MiB/s | 0.19% / 0.74% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 549.0 us | 539.2 us | **1.02x** | 910.74 MiB/s | 927.22 MiB/s | 1.90% / 1.69% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.753 ms | 6.625 ms | **1.02x** | 1.16 GiB/s | 1.18 GiB/s | 0.58% / 0.67% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.671 ms | 8.698 ms | **1.00x** | 922.66 MiB/s | 919.71 MiB/s | 0.71% / 2.02% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.27 ms | 11.09 ms | **1.02x** | 709.75 MiB/s | 721.08 MiB/s | 0.38% / 0.74% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,514.8 ns | 2,527.2 ns | **1.00x** | - | - | 2.65% / 0.34% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,047.5 ns | 2,115.1 ns | **0.97x** | - | - | 0.34% / 0.72% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,760.6 ns | 8,740.5 ns | **1.00x** | - | - | 0.96% / 1.68% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,734.8 ns | 8,744.0 ns | **1.00x** | - | - | 0.99% / 0.31% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.103 ms | 754.7 us | **1.46x** | 7.08 GiB/s | 10.35 GiB/s | 1.38% / 3.33% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 4.216 ms | 4.608 ms | **0.92x** | 1.85 GiB/s | 1.70 GiB/s | 0.36% / 0.48% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 7.410 ms | 7.169 ms | **1.03x** | 1.05 GiB/s | 1.09 GiB/s | 0.70% / 0.69% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 619.4 us | 595.6 us | **1.04x** | 12.61 GiB/s | 13.12 GiB/s | 0.37% / 0.80% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 3.699 ms | 4.264 ms | **0.87x** | 2.11 GiB/s | 1.83 GiB/s | 0.31% / 0.25% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 6.064 ms | 6.692 ms | **0.91x** | 1.29 GiB/s | 1.17 GiB/s | 0.50% / 1.51% |
| `BM_FilterPredI32_Arrow/65536/10` | 77.43 us | 77.66 us | **1.00x** | 3.15 GiB/s | 3.14 GiB/s | 0.14% / 0.93% |
| `BM_FilterPredI32_Arrow/65536/50` | 268.0 us | 267.8 us | **1.00x** | 932.76 MiB/s | 933.56 MiB/s | 0.25% / 0.50% |
| `BM_FilterPredI32_Arrow/1048576/1` | 266.6 us | 267.3 us | **1.00x** | 14.65 GiB/s | 14.61 GiB/s | 0.26% / 0.38% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.271 ms | 1.275 ms | **1.00x** | 3.07 GiB/s | 3.06 GiB/s | 0.29% / 0.33% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.364 ms | 4.311 ms | **1.01x** | 916.66 MiB/s | 927.81 MiB/s | 0.32% / 0.66% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.136 ms | 2.123 ms | **1.01x** | 1.83 GiB/s | 1.84 GiB/s | 0.42% / 1.11% |
| `BM_TakeGatherI32_Arrow/65536/0` | 56.74 us | 56.54 us | **1.00x** | 12.91 GiB/s | 12.95 GiB/s | 0.12% / 0.36% |
| `BM_TakeGatherI32_Arrow/65536/1` | 56.66 us | 56.23 us | **1.01x** | 12.93 GiB/s | 13.03 GiB/s | 0.26% / 0.22% |
| `BM_TakeGatherI32_Arrow/65536/2` | 61.91 us | 61.50 us | **1.01x** | 11.83 GiB/s | 11.91 GiB/s | 0.15% / 0.67% |
| `BM_TakeGatherI32_Arrow/4194304/0` | 57.29 us | 57.51 us | **1.00x** | 12.79 GiB/s | 12.74 GiB/s | 0.59% / 0.74% |
| `BM_TakeGatherI32_Arrow/4194304/1` | 69.74 us | 72.35 us | **0.96x** | 10.50 GiB/s | 10.12 GiB/s | 0.86% / 1.99% |
| `BM_TakeGatherI32_Arrow/4194304/2` | 466.1 us | 507.8 us | **0.92x** | 1.57 GiB/s | 1.44 GiB/s | 0.30% / 0.72% |
| `BM_TakeGatherI64_Arrow/65536/0` | 63.58 us | 73.03 us | **0.87x** | 19.20 GiB/s | 16.71 GiB/s | 0.55% / 1.03% |
| `BM_TakeGatherI64_Arrow/65536/1` | 65.65 us | 76.21 us | **0.86x** | 18.59 GiB/s | 16.02 GiB/s | 0.45% / 0.87% |
| `BM_TakeGatherI64_Arrow/65536/2` | 83.56 us | 99.58 us | **0.84x** | 14.61 GiB/s | 12.26 GiB/s | 0.31% / 1.45% |
| `BM_TakeGatherI64_Arrow/4194304/0` | 64.26 us | 72.25 us | **0.89x** | 19.00 GiB/s | 16.90 GiB/s | 1.20% / 1.70% |
| `BM_TakeGatherI64_Arrow/4194304/1` | 105.4 us | 126.8 us | **0.83x** | 11.58 GiB/s | 9.63 GiB/s | 2.47% / 0.52% |
| `BM_TakeGatherI64_Arrow/4194304/2` | 604.7 us | 658.5 us | **0.92x** | 2.02 GiB/s | 1.85 GiB/s | 0.38% / 0.49% |
| `BM_BitmapOps_And_Arrow/65536` | 485.7 ns | 511.5 ns | **0.95x** | 47.12 GiB/s | 44.75 GiB/s | 0.15% / 4.78% |
| `BM_BitmapOps_And_Arrow/524288` | 4,963.8 ns | 5,033.9 ns | **0.99x** | 36.89 GiB/s | 36.37 GiB/s | 0.44% / 1.40% |
| `BM_BitmapOps_And_Arrow/8388608` | 130.1 us | 131.0 us | **0.99x** | 22.51 GiB/s | 22.37 GiB/s | 3.64% / 1.38% |
| `BM_BitmapOps_Or_Arrow/65536` | 486.6 ns | 486.1 ns | **1.00x** | 47.03 GiB/s | 47.09 GiB/s | 0.12% / 0.07% |
| `BM_BitmapOps_Or_Arrow/524288` | 4,917.8 ns | 4,934.9 ns | **1.00x** | 37.23 GiB/s | 37.10 GiB/s | 0.08% / 0.35% |
| `BM_BitmapOps_Or_Arrow/8388608` | 130.3 us | 133.4 us | **0.98x** | 22.49 GiB/s | 21.96 GiB/s | 4.85% / 1.30% |
| `BM_BitmapOps_Popcount_Arrow/65536` | 412.7 ns | 482.7 ns | **0.85x** ⚠ | 18.49 GiB/s | 15.80 GiB/s | 0.15% / 11.17% |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,200.0 ns | 3,637.3 ns | **0.88x** ⚠ | 19.07 GiB/s | 16.78 GiB/s | 0.58% / 18.62% |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 54.27 us | 66.48 us | **0.82x** ⚠ | 17.99 GiB/s | 14.69 GiB/s | 0.19% / 11.70% |

### Arrow Runtime Dispatch: `bench_codec_string` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_DictDecode_I64_ArrowTake/256` | 196.8 us | 194.9 us | **1.01x** | 9.92 GiB/s | 10.02 GiB/s | 0.61% / 0.19% |
| `BM_DictDecode_I64_ArrowTake/16384` | 251.5 us | 252.7 us | **1.00x** | 7.76 GiB/s | 7.73 GiB/s | 1.21% / 0.30% |
| `BM_DictDecode_F32_ArrowTake/256` | 220.5 us | 219.2 us | **1.01x** | 4.43 GiB/s | 4.46 GiB/s | 0.35% / 0.67% |
| `BM_DictDecode_F32_ArrowTake/16384` | 222.1 us | 223.5 us | **0.99x** | 4.40 GiB/s | 4.37 GiB/s | 3.86% / 0.18% |
| `BM_DictEncode_I64_Arrow/100` | 6.612 ms | 6.731 ms | **0.98x** | 302.47 MiB/s | 297.15 MiB/s | 0.39% / 0.61% |
| `BM_DictEncode_I64_Arrow/10000` | 5.096 ms | 5.450 ms | **0.94x** | 392.46 MiB/s | 366.96 MiB/s | 1.01% / 1.67% |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 66.12 us | 66.73 us | **0.99x** | 945.29 MiB/s | 936.65 MiB/s | 0.63% / 0.42% |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.509 ms | 1.513 ms | **1.00x** | 662.65 MiB/s | 660.95 MiB/s | 0.24% / 0.40% |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.00 us | 20.08 us | **1.00x** | 3.05 GiB/s | 3.04 GiB/s | 0.67% / 0.95% |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 317.3 us | 318.6 us | **1.00x** | 3.08 GiB/s | 3.07 GiB/s | 0.10% / 0.47% |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 72.49 us | 73.09 us | **0.99x** | 862.24 MiB/s | 855.15 MiB/s | 0.38% / 0.60% |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.540 ms | 1.537 ms | **1.00x** | 649.15 MiB/s | 650.50 MiB/s | 0.17% / 1.32% |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 20.41 us | 20.53 us | **0.99x** | 2.99 GiB/s | 2.97 GiB/s | 0.34% / 0.56% |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 333.0 us | 333.1 us | **1.00x** | 2.93 GiB/s | 2.93 GiB/s | 1.16% / 0.90% |
| `BM_ArrowCodec_Snappy_Compress/65536` | 63.22 us | 63.49 us | **1.00x** | 988.69 MiB/s | 984.39 MiB/s | 0.19% / 0.48% |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.289 ms | 1.294 ms | **1.00x** | 775.51 MiB/s | 773.05 MiB/s | 0.31% / 0.29% |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 66.12 us | 66.37 us | **1.00x** | 945.27 MiB/s | 941.67 MiB/s | 0.19% / 0.53% |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.101 ms | 1.106 ms | **1.00x** | 908.18 MiB/s | 904.51 MiB/s | 0.18% / 0.16% |
| `BM_Fixed16Eq_Arrow/65536` | 352.4 us | 362.1 us | **0.97x** | 5.54 GiB/s | 5.39 GiB/s | 0.26% / 0.56% |
| `BM_VarlenStrEq_Arrow/65536` | 495.5 us | 492.4 us | **1.01x** | 6.94 GiB/s | 6.98 GiB/s | 1.15% / 1.52% |
| `BM_SubstrSearch_Arrow/65536/4` | 245.5 us | 268.7 us | **0.91x** ⚠ | 254.63 MiB/s | 232.57 MiB/s | 1.96% / 5.87% |
| `BM_SubstrSearch_Arrow/65536/8` | 220.3 us | 248.1 us | **0.89x** | 283.73 MiB/s | 251.90 MiB/s | 2.67% / 1.05% |
| `BM_SubstrSearch_Arrow/65536/16` | 246.4 us | 271.2 us | **0.91x** | 253.69 MiB/s | 230.46 MiB/s | 0.65% / 0.69% |
| `BM_SubstrSearch_Arrow/1048576/4` | 3.817 ms | 4.229 ms | **0.90x** | 261.99 MiB/s | 236.44 MiB/s | 0.94% / 0.65% |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.473 ms | 3.861 ms | **0.90x** | 287.93 MiB/s | 259.03 MiB/s | 1.22% / 0.63% |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.886 ms | 3.859 ms | **1.01x** | 257.35 MiB/s | 259.12 MiB/s | 1.22% / 4.28% |
| `BM_StringSplit_Arrow/65536` | 279.3 us | 279.4 us | **1.00x** | 223.78 MiB/s | 223.70 MiB/s | 0.87% / 1.00% |
| `BM_StringSplit_Arrow/1048576` | 4.356 ms | 4.307 ms | **1.01x** | 229.56 MiB/s | 232.17 MiB/s | 2.33% / 1.79% |
| `BM_LikeMatch_Arrow/0` | 2.675 ms | 2.601 ms | **1.03x** | 280.72 MiB/s | 288.73 MiB/s | 0.97% / 0.51% |
| `BM_LikeMatch_Arrow/1` | 106.4 us | 104.9 us | **1.01x** | 6.89 GiB/s | 6.99 GiB/s | 2.62% / 0.57% |
| `BM_LikeMatch_Arrow/2` | 140.1 us | 143.4 us | **0.98x** | 5.23 GiB/s | 5.11 GiB/s | 1.50% / 0.40% |
| `BM_LikeMatch_Arrow/3` | 3.977 ms | 3.968 ms | **1.00x** | 188.81 MiB/s | 189.26 MiB/s | 0.97% / 0.53% |
| `BM_RegexMatch_Arrow` | 553.3 us | 569.2 us | **0.97x** | 623.49 MiB/s | 606.06 MiB/s | 0.82% / 1.61% |

## 5. Automatic SIMD Speedup Analysis (Median CPU Time)

> Excludes `bench_arrow_*` and `*_arrow_none` suites (covered in Section 4). Speedup = `baseline CPU median / contender CPU median`. `⚠` indicates either baseline or contender has CPU CV > 5%.

### 5.1 Per-Suite Speedup Summary

| Suite | Paired Families | Comparisons | Geomean (Best Variant / Group) | Max Speedup (Case) | Unpaired Families |
| :--- | ---: | ---: | ---: | :--- | ---: |
| `bench_compute` | 6 | 18 | **4.49x** | **20.87x** (`BM_DotF32_SIMD/4096`) | 0 |
| `bench_memory` | 5 | 27 | **14.70x** | **81.94x** (`BM_Memchr_Libc/16384`) | 0 |
| `bench_string` | 6 | 20 | **22.70x** | **52.02x** (`BM_CountChar_SIMD/4096`) | 0 |
| `bench_hash` | 4 | 21 | **3.84x** | **6.59x** (`BM_HashBytes_SIMDStripe/4096`) | 0 |
| `bench_filter_encoding` | 5 | 19 | **5.79x** | **19.69x** (`BM_SelectionVector_SIMD/50`) | 0 |
| `bench_text_parsing` | 8 | 42 | **7.61x** | **25.29x** (`BM_UTF8_Validate_Simdutf_SIMD/65536/0`) | 4 |
| `bench_hash_libs` | 10 | 66 | **3.24x** | **11.59x** (`BM_BatchFixed_HighwayHash64_AVX2/32`) | 8 |
| `bench_hash_aggregate` | 2 | 11 | **5.41x** | **22.36x** (`BM_ConditionalSum_SIMD/50`) | 0 |
| `bench_hash_join` | 1 | 12 | **6.13x** | **12.02x** (`BM_HashJoin_Doris_WithSIMDBloom/1`) | 0 |
| `bench_agg_filter_bitmap` | 17 | 189 | **7.02x** | **263.06x** (`BM_AggNull_Count_Arrow/1048576/0`) | 0 |
| `bench_codec_string` | 24 | 100 | **4.15x** | **58.89x** (`BM_LikeMatch_SIMD/2`) | 10 |
| `bench_hashtable_bloom` | 5 | 59 | **4.39x** | **9.51x** (`BM_F14TagMatch14_AVX2DualChunk/65536`) | 1 |
| `bench_sort_vector` | 13 | 117 | **12.64x** | **290.13x** (`BM_IntersectU32_CRoaring_AndCard/0`) | 0 |

### 5.2 Per-Suite & Family Speedup Tables

### `bench_compute` — 基础数值计算算子 — performance_simd.md §5.1

**`BM_CmpGtI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,393.6 ns | 253.8 ns (**9.43×**) |
| `65536` | 38.28 us | 6,028.5 ns (**6.35×**) |
| `1048576` | 635.1 us | 220.2 us (**2.88×**) |

**`BM_DotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,358.1 ns | 304.6 ns (**20.87×**) ⚠ |
| `65536` | 101.3 us | 7,183.6 ns (**14.09×**) |
| `1048576` | 1.649 ms | 358.3 us (**4.60×**) |

**`BM_MinMaxI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,162.9 ns | 420.3 ns (**7.53×**) |
| `65536` | 50.82 us | 6,664.9 ns (**7.63×**) ⚠ |
| `1048576` | 827.0 us | 177.2 us (**4.67×**) ⚠ |

**`BM_PrefixSumI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,228.3 ns | 1,982.3 ns (**1.12×**) ⚠ |
| `65536` | 37.47 us | 32.12 us (**1.17×**) ⚠ |
| `1048576` | 693.0 us | 611.9 us (**1.13×**) |

**`BM_SaxpyF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,180.2 ns | 513.5 ns (**6.19×**) |
| `65536` | 54.75 us | 9,798.9 ns (**5.59×**) |
| `1048576` | 969.8 us | 368.3 us (**2.63×**) |

**`BM_SumI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,060.8 ns | 230.3 ns (**8.95×**) ⚠ |
| `65536` | 32.87 us | 6,791.5 ns (**4.84×**) |
| `1048576` | 568.3 us | 375.6 us (**1.51×**) ⚠ |

### `bench_memory` — 内存块与位图算子 — performance_simd.md §5.2

**`BM_BitmapAndPopcount`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,608.6 ns | 206.2 ns (**17.50×**) |
| `65536` | 59.84 us | 3,802.5 ns (**15.74×**) |
| `1048576` | 978.5 us | 132.1 us (**7.41×**) |

**`BM_Memchr`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 218.0 ns | 10.04 ns (**21.71×**) | 6.917 ns (**31.52×**) |
| `16384` | 12.69 us | 407.7 ns (**31.12×**) | 154.9 ns (**81.94×**) |
| `262144` | 202.2 us | 6,327.6 ns (**31.96×**) | 3,460.8 ns (**58.44×**) |

**`BM_Memcmp`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 215.2 ns | 10.41 ns (**20.66×**) | 9.244 ns (**23.27×**) |
| `16384` | 12.76 us | 409.4 ns (**31.18×**) ⚠ | 220.7 ns (**57.83×**) ⚠ |
| `262144` | 203.0 us | 7,301.9 ns (**27.81×**) | 7,790.0 ns (**26.06×**) |

**`BM_Memcpy`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 32.24 ns | 4.617 ns (**6.98×**) | 4.644 ns (**6.94×**) |
| `16384` | 1,005.4 ns | 302.6 ns (**3.32×**) | 174.2 ns (**5.77×**) |
| `1048576` | 101.6 us | 86.39 us (**1.18×**) | 62.61 us (**1.62×**) |

**`BM_Memset`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 37.04 ns | 5.841 ns (**6.34×**) | 4.269 ns (**8.68×**) |
| `16384` | 1,592.5 ns | 200.6 ns (**7.94×**) | 111.9 ns (**14.23×**) |
| `1048576` | 102.9 us | 29.48 us (**3.49×**) | 40.52 us (**2.54×**) |

### `bench_string` — 基础字符串与文本扫描 — performance_simd.md §5.3

**`BM_CountChar`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 4,748.4 ns | 91.29 ns (**52.02×**) |
| `65536` | 75.83 us | 1,762.8 ns (**43.02×**) |
| `1048576` | 1.223 ms | 33.10 us (**36.94×**) |

**`BM_HexEncode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 1,197.3 ns | 101.0 ns (**11.86×**) |
| `65536` | 76.62 us | 6,393.1 ns (**11.98×**) |

**`BM_IsAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 517.8 ns | 15.24 ns (**33.98×**) |
| `65536` | 32.28 us | 835.8 ns (**38.62×**) |
| `1048576` | 520.9 us | 20.85 us (**24.98×**) |

**`BM_Strlen`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `64` | 30.66 ns | 3.469 ns (**8.84×**) | 3.831 ns (**8.00×**) |
| `1024` | 520.3 ns | 17.11 ns (**30.42×**) | 12.92 ns (**40.27×**) |
| `65536` | 32.68 us | 1,180.1 ns (**27.69×**) | 847.9 ns (**38.54×**) |

**`BM_SubstrFind`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 783.7 ns | 57.16 ns (**13.71×**) |
| `65536` | 43.24 us | 3,491.4 ns (**12.39×**) |
| `1048576` | 697.7 us | 57.80 us (**12.07×**) |

**`BM_ToLowerAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 1,205.6 ns | 44.51 ns (**27.09×**) |
| `65536` | 76.04 us | 2,979.3 ns (**25.52×**) |
| `1048576` | 1.347 ms | 89.19 us (**15.10×**) ⚠ |

### `bench_hash` — 批量哈希与 256-bit Blocked Bloom Filter — performance_simd.md §5.4

**`BM_BatchHashU32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 7,504.5 ns | 1,326.6 ns (**5.66×**) |
| `65536` | 118.8 us | 23.85 us (**4.98×**) |
| `1048576` | 1.892 ms | 495.2 us (**3.82×**) |

**`BM_BatchHashU64`** (baseline: `MurmurScalar`)

| Args | `MurmurScalar` (baseline) | `CRC32HW` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 7,501.1 ns | 3,905.0 ns (**1.92×**) | 3,317.8 ns (**2.26×**) |
| `65536` | 124.9 us | 63.47 us (**1.97×**) | 57.47 us (**2.17×**) |
| `1048576` | 2.104 ms | 1.262 ms (**1.67×**) | 1.097 ms (**1.92×**) |

**`BM_BlockedBloom`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `100000/1` | 4.464 ms | 802.1 us (**5.57×**) |
| `100000/50` | 3.273 ms | 805.5 us (**4.06×**) |
| `100000/100` | 1.957 ms | 807.0 us (**2.43×**) |

**`BM_HashBytes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `CRC32HW` | `SIMDStripe` | `XXH3` |
| :--- | ---: | ---: | ---: | ---: |
| `256` | 61.75 ns | 13.21 ns (**4.67×**) | 22.90 ns (**2.70×**) | 34.25 ns (**1.80×**) |
| `4096` | 1,175.1 ns | 204.0 ns (**5.76×**) | 178.4 ns (**6.59×**) | 513.8 ns (**2.29×**) |
| `65536` | 19.00 us | 3,167.1 ns (**6.00×**) | 3,172.8 ns (**5.99×**) ⚠ | 8,761.8 ns (**2.17×**) |

### `bench_filter_encoding` — 列式 Filter、SelectionVector 与 Parquet 编解码 — performance_simd.md §5.5

**`BM_BitUnpack`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 823.3 us | 43.88 us (**18.76×**) |
| `8` | 827.4 us | 52.42 us (**15.78×**) |
| `12` | 822.5 us | 61.86 us (**13.30×**) |
| `16` | 820.8 us | 66.03 us (**12.43×**) |

**`BM_ByteStreamSplitDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,385.0 ns | 601.5 ns (**10.62×**) |
| `65536` | 112.9 us | 9,980.5 ns (**11.31×**) |
| `262144` | 467.3 us | 86.77 us (**5.39×**) |

**`BM_DeltaDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,500.0 ns | 2,351.1 ns (**1.49×**) |
| `65536` | 61.07 us | 41.39 us (**1.48×**) |
| `262144` | 325.8 us | 215.4 us (**1.51×**) |

**`BM_FilterI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 392.2 us | 66.63 us (**5.89×**) |
| `10` | 598.2 us | 237.6 us (**2.52×**) |
| `50` | 1.466 ms | 107.9 us (**13.59×**) |
| `90` | 499.2 us | 252.7 us (**1.98×**) |
| `99` | 237.3 us | 104.0 us (**2.28×**) |

**`BM_SelectionVector`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 392.0 us | 55.60 us (**7.05×**) |
| `10` | 593.9 us | 181.3 us (**3.28×**) |
| `50` | 1.438 ms | 73.05 us (**19.69×**) |
| `90` | 501.9 us | 71.57 us (**7.01×**) |

### `bench_text_parsing` — 文本解析 JSON/CSV/UTF-8/Base64 (simdjson, simdutf, Arrow CSV) — performance_simd.md §5.8

#### JSON (simdjson / nlohmann)

**`BM_JSON_Simdjson_DOM`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 203.7 us | 86.14 us (**2.36×**) |
| `2097152` | 6.687 ms | 2.937 ms (**2.28×**) ⚠ |

**`BM_JSON_Simdjson_Minify`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 108.3 us | 6,928.8 ns (**15.64×**) |
| `2097152` | 3.558 ms | 247.6 us (**14.37×**) |

**`BM_JSON_Simdjson_OnDemand`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 117.8 us | 42.65 us (**2.76×**) |
| `2097152` | 3.781 ms | 1.395 ms (**2.71×**) |

#### CSV (Arrow CSV / 结构扫描)

**`BM_CSV_StructuralScan`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `262144/0` | 403.5 us | 75.73 us (**5.33×**) |
| `262144/1` | 244.0 us | 40.85 us (**5.97×**) |
| `2097152/0` | 3.223 ms | 625.7 us (**5.15×**) |
| `2097152/1` | 1.942 ms | 324.1 us (**5.99×**) |

#### UTF-8 校验与转码 (simdutf / Arrow)

**`BM_UTF8_ToUTF16_Simdutf`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536/0` | 30.80 us | 4,419.7 ns (**6.97×**) |
| `65536/1` | 136.4 us | 72.48 us (**1.88×**) |

**`BM_UTF8_Validate`** (baseline: `ScalarDFA`)

| Args | `ScalarDFA` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `4096/0` | 1,604.6 ns | 215.7 ns (**7.44×**) | 65.34 ns (**24.56×**) | 410.4 ns (**3.91×**) |
| `4096/1` | 4,476.5 ns | 6,033.3 ns (**0.74×**) | 442.0 ns (**10.13×**) | 3,120.5 ns (**1.43×**) |
| `65536/0` | 25.29 us | 3,317.9 ns (**7.62×**) | 1,000.2 ns (**25.29×**) | 6,403.3 ns (**3.95×**) |
| `65536/1` | 71.05 us | 96.87 us (**0.73×**) | 8,285.0 ns (**8.58×**) | 50.23 us (**1.41×**) |
| `1048576/0` | 410.0 us | 55.56 us (**7.38×**) | 24.83 us (**16.52×**) | 104.6 us (**3.92×**) |
| `1048576/1` | 1.156 ms | 1.562 ms (**0.74×**) | 119.9 us (**9.64×**) | 807.4 us (**1.43×**) |

#### Base64 (simdutf)

**`BM_Base64_Decode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 4,783.0 ns | 2,218.6 ns (**2.16×**) | 491.0 ns (**9.74×**) |
| `65536` | 75.99 us | 35.27 us (**2.15×**) | 7,212.3 ns (**10.54×**) |
| `1048576` | 1.233 ms | 573.4 us (**2.15×**) | 125.6 us (**9.82×**) |

**`BM_Base64_Encode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 4,234.8 ns | 1,871.7 ns (**2.26×**) | 344.7 ns (**12.29×**) |
| `65536` | 67.38 us | 29.76 us (**2.26×**) | 5,673.8 ns (**11.88×**) |
| `1048576` | 1.098 ms | 481.3 us (**2.28×**) | 113.5 us (**9.67×**) |

### `bench_hash_libs` — 哈希库 XXH3/HighwayHash/Arrow Hashing32/64 — performance_simd.md §5.9

#### 单块输入吞吐

**`BM_HashLib_HighwayHash256`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 582.5 ns | 67.93 ns (**8.58×**) |
| `4096` | 4,556.8 ns | 478.4 ns (**9.52×**) |
| `65536` | 68.51 us | 7,019.4 ns (**9.76×**) |
| `1048576` | 1.091 ms | 114.1 us (**9.56×**) |

**`BM_HashLib_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `SSE41` | `AVX2` | `Dispatch` |
| :--- | ---: | ---: | ---: | ---: |
| `16` | 200.0 ns | 23.78 ns (**8.41×**) | 18.79 ns (**10.64×**) | - |
| `64` | 220.9 ns | 27.02 ns (**8.17×**) | 20.12 ns (**10.98×**) | 21.71 ns (**10.18×**) |
| `256` | 411.5 ns | 56.41 ns (**7.30×**) | 41.05 ns (**10.02×**) | - |
| `1024` | 1,195.6 ns | 176.6 ns (**6.77×**) | 126.4 ns (**9.46×**) | - |
| `4096` | 4,289.7 ns | 660.2 ns (**6.50×**) | 469.9 ns (**9.13×**) | 454.2 ns (**9.45×**) |
| `65536` | 66.08 us | 10.27 us (**6.43×**) | 7,314.0 ns (**9.04×**) | 7,060.7 ns (**9.36×**) |
| `1048576` | 1.063 ms | 168.5 us (**6.31×**) | 119.4 us (**8.90×**) | - |

**`BM_HashLib_XXH3_128`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 49.54 ns | 28.92 ns (**1.71×**) |
| `4096` | 523.1 ns | 164.4 ns (**3.18×**) |
| `65536` | 8,171.6 ns | 2,540.3 ns (**3.22×**) |
| `1048576` | 132.1 us | 46.47 us (**2.84×**) |

**`BM_HashLib_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SSE2` | `AVX2` |
| :--- | ---: | ---: | ---: |
| `16` | 3.877 ns | 4.995 ns (**0.78×**) | 5.003 ns (**0.77×**) |
| `64` | 9.751 ns | 10.40 ns (**0.94×**) | 9.318 ns (**1.05×**) |
| `256` | 46.79 ns | 31.77 ns (**1.47×**) | 19.00 ns (**2.46×**) |
| `1024` | 136.5 ns | 88.75 ns (**1.54×**) | 46.38 ns (**2.94×**) |
| `4096` | 514.8 ns | 340.4 ns (**1.51×**) | 160.7 ns (**3.20×**) |
| `65536` | 8,191.9 ns | 5,443.8 ns (**1.50×**) | 2,567.0 ns (**3.19×**) |
| `1048576` | 132.3 us | 87.62 us (**1.51×**) | 46.66 us (**2.84×**) |

#### 定长批量键

**`BM_BatchFixed_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8` | 44.79 us | 42.68 us (**1.05×**) |
| `16` | 435.0 us | 173.7 us (**2.50×**) |
| `24` | 717.0 us | 256.9 us (**2.79×**) |
| `32` | 718.3 us | 261.9 us (**2.74×**) |
| `64` | 1.001 ms | 452.5 us (**2.21×**) |
| `512` | 8.179 ms | 6.458 ms (**1.27×**) |

**`BM_BatchFixed_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 13.31 ms | 1.234 ms (**10.78×**) |
| `16` | 13.29 ms | 1.282 ms (**10.37×**) |
| `24` | 13.26 ms | 1.292 ms (**10.26×**) |
| `32` | 12.52 ms | 1.080 ms (**11.59×**) |
| `64` | 14.74 ms | 1.340 ms (**11.00×**) |
| `512` | 44.99 ms | 6.800 ms (**6.62×**) |

**`BM_BatchFixed_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 158.9 us | 306.8 us (**0.52×**) |
| `16` | 155.9 us | 308.9 us (**0.50×**) |
| `24` | 224.5 us | 399.8 us (**0.56×**) |
| `32` | 194.5 us | 407.6 us (**0.48×**) |
| `64` | 401.3 us | 573.9 us (**0.70×**) |
| `512` | 6.504 ms | 4.173 ms (**1.56×**) |

#### 变长批量键

**`BM_BatchVarLen_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8/32` | 1.408 ms | 689.4 us (**2.04×**) |
| `32/96` | 2.051 ms | 1.096 ms (**1.87×**) |
| `64/256` | 3.504 ms | 2.249 ms (**1.56×**) |

**`BM_BatchVarLen_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 13.77 ms | 1.569 ms (**8.78×**) |
| `32/96` | 18.35 ms | 2.052 ms (**8.94×**) |
| `64/256` | 25.85 ms | 2.868 ms (**9.01×**) |

**`BM_BatchVarLen_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 598.7 us | 639.4 us (**0.94×**) |
| `32/96` | 1.052 ms | 1.014 ms (**1.04×**) |
| `64/256` | 2.361 ms | 2.087 ms (**1.13×**) |

### `bench_hash_aggregate` — HashAggregate 与条件聚合 — performance_simd.md §5.7

**`BM_ConditionalSum`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `10` | 2.451 ms | 262.7 us (**9.33×**) |
| `50` | 5.797 ms | 259.2 us (**22.36×**) |
| `90` | 2.027 ms | 277.3 us (**7.31×**) |

**`BM_HashAgg`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `ClickHouseStyle` | `DorisSwissStyle` |
| :--- | ---: | ---: | ---: |
| `1000/0` | 15.41 ms | 2.494 ms (**6.18×**) | 9.218 ms (**1.67×**) |
| `1000/1` | 15.99 ms | 16.01 ms (**1.00×**) | 9.247 ms (**1.73×**) |
| `50000/1` | 49.57 ms | 28.18 ms (**1.76×**) | 28.81 ms (**1.72×**) |
| `300000/1` | 307.7 ms | 71.90 ms (**4.28×**) ⚠ | 64.88 ms (**4.74×**) ⚠ |

### `bench_hash_join` — HashJoin (Doris/SwissTable + Bloom) — performance_simd.md §5.7

**`BM_HashJoin`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `Doris_NoBloom` | `Doris_WithSIMDBloom` | `SwissSIMD_NoBloom` | `SwissSIMD_WithSIMDBloom` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `1` | 72.59 ms | 17.77 ms (**4.08×**) | 6.037 ms (**12.02×**) | 9.624 ms (**7.54×**) | 6.954 ms (**10.44×**) |
| `20` | 73.83 ms | 21.33 ms (**3.46×**) | 11.09 ms (**6.66×**) | 13.42 ms (**5.50×**) | 11.39 ms (**6.48×**) |
| `100` | 73.79 ms | 25.86 ms (**2.85×**) | 29.77 ms (**2.48×**) | 25.66 ms (**2.88×**) | 29.70 ms (**2.48×**) |

### `bench_agg_filter_bitmap` — 扩展分类 1–3：含 NULL 聚合 / 过滤重排 / 位图操作 — docs/benchmark_report_5reps.md §2.1–2.3

#### 分类1 简单聚合 (含 NULL)

**`BM_AggNull_AvgF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `1048576/0` | 1.650 ms | 443.1 us (**3.72×**) | 375.9 us (**4.39×**) | 595.6 us (**2.77×**) |
| `1048576/10` | 1.993 ms | 429.6 us (**4.64×**) | 402.4 us (**4.95×**) | 4.264 ms (**0.47×**) |
| `1048576/50` | 5.757 ms | 421.8 us (**13.65×**) | 422.4 us (**13.63×**) | 6.692 ms (**0.86×**) |

**`BM_AggNull_AvgI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `1048576/0` | 843.9 us | 707.1 us (**1.19×**) | 368.3 us (**2.29×**) | 754.7 us (**1.12×**) |
| `1048576/10` | 2.057 ms | 474.3 us (**4.34×**) ⚠ | 402.5 us (**5.11×**) | 4.608 ms (**0.45×**) |
| `1048576/50` | 5.817 ms | 440.7 us (**13.20×**) ⚠ | 400.6 us (**14.52×**) | 7.169 ms (**0.81×**) |

**`BM_AggNull_Count`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 34.24 us | 1,038.2 ns (**32.98×**) | 278.9 ns (**122.79×**) | 2,527.2 ns (**13.55×**) |
| `1048576/0` | 556.4 us | 26.78 us (**20.78×**) | 4,512.6 ns (**123.30×**) | 2,115.1 ns (**263.06×**) |
| `1048576/10` | 552.5 us | 26.83 us (**20.60×**) | 4,539.1 ns (**121.73×**) | 8,740.5 ns (**63.22×**) |
| `1048576/50` | 549.3 us | 27.43 us (**20.03×**) | 4,516.2 ns (**121.63×**) ⚠ | 8,744.0 ns (**62.82×**) |

**`BM_AggNull_MinMaxF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 131.2 us | 27.24 us (**4.82×**) | 27.70 us (**4.74×**) | 539.2 us (**0.24×**) |
| `1048576/0` | 1.709 ms | 523.8 us (**3.26×**) | 377.6 us (**4.53×**) | 6.625 ms (**0.26×**) |
| `1048576/10` | 2.209 ms | 525.2 us (**4.21×**) | 545.6 us (**4.05×**) | 8.698 ms (**0.25×**) |
| `1048576/50` | 5.977 ms | 535.7 us (**11.16×**) | 544.6 us (**10.98×**) | 11.09 ms (**0.54×**) |

**`BM_AggNull_MinMaxI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 139.1 us | 41.42 us (**3.36×**) | 40.97 us (**3.39×**) | 451.2 us (**0.31×**) |
| `1048576/0` | 1.262 ms | 700.5 us (**1.80×**) | 534.2 us (**2.36×**) | 386.0 us (**3.27×**) |
| `1048576/10` | 2.364 ms | 707.6 us (**3.34×**) | 741.3 us (**3.19×**) | 7.232 ms (**0.33×**) |
| `1048576/50` | 5.981 ms | 710.0 us (**8.42×**) | 726.8 us (**8.23×**) | 9.611 ms (**0.62×**) |

**`BM_AggNull_SumF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 118.2 us | 13.44 us (**8.79×**) | 12.71 us (**9.29×**) | 262.5 us (**0.45×**) |
| `1048576/0` | 1.651 ms | 435.1 us (**3.80×**) | 389.9 us (**4.23×**) | 585.2 us (**2.82×**) |
| `1048576/10` | 1.993 ms | 427.1 us (**4.67×**) | 417.0 us (**4.78×**) | 4.233 ms (**0.47×**) |
| `1048576/50` | 5.732 ms | 422.9 us (**13.56×**) | 415.7 us (**13.79×**) | 6.757 ms (**0.85×**) |

**`BM_AggNull_SumI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 50.97 us | 13.43 us (**3.80×**) | 8,265.9 ns (**6.17×**) | 15.55 us (**3.28×**) |
| `65536/10` | 120.7 us | 13.48 us (**8.96×**) | 13.30 us (**9.08×**) | 182.3 us (**0.66×**) |
| `65536/50` | 354.2 us | 13.26 us (**26.71×**) | 13.16 us (**26.91×**) | 285.8 us (**1.24×**) |
| `1048576/0` | 843.8 us | 448.9 us (**1.88×**) | 380.1 us (**2.22×**) | 370.7 us (**2.28×**) |
| `1048576/10` | 2.058 ms | 451.3 us (**4.56×**) | 390.2 us (**5.28×**) | 2.929 ms (**0.70×**) |
| `1048576/50` | 5.813 ms | 451.2 us (**12.88×**) | 388.3 us (**14.97×**) | 4.578 ms (**1.27×**) |

#### 分类2 过滤与重排

**`BM_FilterPredI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisLUT` | `Arrow` | `FusedDorisLUT` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `65536/10` | 147.5 us | 13.39 us (**11.01×**) | 13.97 us (**10.56×**) | 77.66 us (**1.90×**) | - |
| `65536/50` | 360.8 us | 50.14 us (**7.20×**) | 14.19 us (**25.43×**) | 267.8 us (**1.35×**) | - |
| `1048576/1` | 1.591 ms | 180.0 us (**8.84×**) | 235.9 us (**6.74×**) | 267.3 us (**5.95×**) | 308.8 us (**5.15×**) |
| `1048576/10` | 2.401 ms | 359.8 us (**6.67×**) | 261.2 us (**9.19×**) | 1.275 ms (**1.88×**) | 283.1 us (**8.48×**) |
| `1048576/50` | 5.876 ms | 857.5 us (**6.85×**) | 325.9 us (**18.03×**) | 4.311 ms (**1.36×**) | 314.0 us (**18.72×**) |
| `1048576/90` | 2.043 ms | 1.325 ms (**1.54×**) | 395.0 us (**5.17×**) | 2.123 ms (**0.96×**) | 388.6 us (**5.26×**) |

**`BM_SelVec`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `DorisLUT` | `Tzcnt` |
| :--- | ---: | ---: | ---: |
| `1` | 1.097 ms | 236.3 us (**4.64×**) | 198.9 us (**5.51×**) |
| `10` | 2.276 ms | 244.4 us (**9.31×**) | 392.2 us (**5.80×**) |
| `50` | 5.922 ms | 239.0 us (**24.78×**) | 865.8 us (**6.84×**) |
| `90` | 2.124 ms | 281.6 us (**7.54×**) | 1.305 ms (**1.63×**) |

**`BM_TakeGatherI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Prefetch` | `GatherSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 42.23 us | 64.32 us (**0.66×**) | 98.61 us (**0.43×**) | 56.54 us (**0.75×**) |
| `65536/1` | 43.61 us | 64.30 us (**0.68×**) | 96.25 us (**0.45×**) | 56.23 us (**0.78×**) |
| `65536/2` | 58.80 us | 67.96 us (**0.87×**) | 99.12 us (**0.59×**) | 61.50 us (**0.96×**) |
| `4194304/0` | 40.88 us | 64.10 us (**0.64×**) | 96.03 us (**0.43×**) | 57.51 us (**0.71×**) |
| `4194304/1` | 58.63 us | 72.40 us (**0.81×**) | 100.0 us (**0.59×**) | 72.35 us (**0.81×**) |
| `4194304/2` | 596.0 us | 588.3 us (**1.01×**) | 646.0 us (**0.92×**) | 507.8 us (**1.17×**) |

**`BM_TakeGatherI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Prefetch` | `GatherSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 58.53 us | 74.95 us (**0.78×**) | 200.8 us (**0.29×**) | 73.03 us (**0.80×**) |
| `65536/1` | 58.05 us | 75.35 us (**0.77×**) | 201.0 us (**0.29×**) | 76.21 us (**0.76×**) |
| `65536/2` | 86.67 us | 97.18 us (**0.89×**) | 206.6 us (**0.42×**) | 99.58 us (**0.87×**) |
| `4194304/0` | 61.27 us | 74.20 us (**0.83×**) | 201.6 us (**0.30×**) | 72.25 us (**0.85×**) |
| `4194304/1` | 110.6 us | 118.8 us (**0.93×**) | 222.0 us (**0.50×**) | 126.8 us (**0.87×**) |
| `4194304/2` | 927.3 us | 911.3 us (**1.02×**) | 964.0 us (**0.96×**) | 658.5 us (**1.41×**) |

#### 分类3 位图操作

**`BM_BitmapOps_And`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 682.5 ns | 256.7 ns (**2.66×**) | 511.5 ns (**1.33×**) |
| `524288` | 7,124.8 ns | 3,317.0 ns (**2.15×**) | 5,033.9 ns (**1.42×**) |
| `8388608` | 158.7 us | 134.9 us (**1.18×**) | 131.0 us (**1.21×**) |

**`BM_BitmapOps_BitsToBytes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 29.53 us | 1,989.9 ns (**14.84×**) ⚠ |
| `524288` | 251.7 us | 17.00 us (**14.81×**) ⚠ |
| `8388608` | 4.299 ms | 603.5 us (**7.12×**) ⚠ |

**`BM_BitmapOps_BitsToIndexes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Tzcnt` | `SimdLut` | `Bmi2` |
| :--- | ---: | ---: | ---: | ---: |
| `524288/1` | 712.5 us | 33.15 us (**21.49×**) ⚠ | 81.80 us (**8.71×**) ⚠ | 110.1 us (**6.47×**) ⚠ |
| `524288/10` | 1.165 ms | 131.8 us (**8.84×**) ⚠ | 102.7 us (**11.33×**) ⚠ | 141.3 us (**8.24×**) ⚠ |
| `524288/50` | 3.057 ms | 349.7 us (**8.74×**) ⚠ | 100.9 us (**30.30×**) ⚠ | 140.8 us (**21.70×**) ⚠ |
| `8388608/10` | 18.37 ms | 2.229 ms (**8.24×**) | 1.686 ms (**10.89×**) | 2.316 ms (**7.93×**) |

**`BM_BitmapOps_BytesToBits`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 289.7 us | 2,328.5 ns (**124.40×**) ⚠ |
| `524288` | 2.681 ms | 17.91 us (**149.73×**) ⚠ |
| `8388608` | 40.53 ms | 596.4 us (**67.96×**) ⚠ |

**`BM_BitmapOps_Or`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 627.1 ns | 242.3 ns (**2.59×**) | 486.1 ns (**1.29×**) |
| `524288` | 6,630.7 ns | 3,173.5 ns (**2.09×**) | 4,934.9 ns (**1.34×**) |
| `8388608` | 147.5 us | 132.4 us (**1.11×**) ⚠ | 133.4 us (**1.11×**) ⚠ |

**`BM_BitmapOps_Popcount`** (baseline: `ScalarLUT`)

| Args | `ScalarLUT` (baseline) | `HwU64` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 17.34 us | 444.9 ns (**38.97×**) ⚠ | 285.3 ns (**60.78×**) ⚠ | 482.7 ns (**35.92×**) ⚠ |
| `524288` | 143.9 us | 3,384.7 ns (**42.51×**) ⚠ | 2,602.5 ns (**55.28×**) ⚠ | 3,637.3 ns (**39.56×**) ⚠ |
| `8388608` | 2.256 ms | 56.01 us (**40.29×**) ⚠ | 52.75 us (**42.78×**) ⚠ | 66.48 us (**33.94×**) ⚠ |

### `bench_codec_string` — 扩展分类 4–5：编解码与压缩 / 字符串扩展 — docs/benchmark_report_5reps.md §2.4–2.5

#### 分类4 编解码与压缩

**`BM_BitPack12`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 50.64 us | 13.02 us (**3.89×**) |

**`BM_BitPack4`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 38.04 us | 5,795.3 ns (**6.56×**) |

**`BM_BitUnpack12`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 51.29 us | 11.27 us (**4.55×**) |

**`BM_BitUnpack4`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 35.24 us | 6,902.5 ns (**5.11×**) |

**`BM_ByteStreamSplitDecode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 112.5 us | 9,591.6 ns (**11.73×**) | 25.32 us (**4.44×**) |
| `262144` | 465.9 us | 86.25 us (**5.40×**) ⚠ | 119.5 us (**3.90×**) ⚠ |

**`BM_ByteStreamSplitDecode_F64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 232.7 us | 29.18 us (**7.98×**) | 82.34 us (**2.83×**) |
| `262144` | 948.9 us | 178.9 us (**5.30×**) | 336.4 us (**2.82×**) |

**`BM_ByteStreamSplitEncode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 127.8 us | 14.96 us (**8.54×**) | 48.42 us (**2.64×**) |
| `262144` | 501.8 us | 90.43 us (**5.55×**) | 253.7 us (**1.98×**) |

**`BM_ByteStreamSplitEncode_F64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 343.1 us | 59.20 us (**5.80×**) | 161.2 us (**2.13×**) |
| `262144` | 1.404 ms | 256.8 us (**5.47×**) | 698.9 us (**2.01×**) |

**`BM_DeltaDecode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 38.71 us | 18.40 us (**2.10×**) |
| `1048576` | 696.2 us | 419.1 us (**1.66×**) |

**`BM_DeltaDecode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 51.77 us | 36.71 us (**1.41×**) |
| `1048576` | 957.3 us | 827.6 us (**1.16×**) |

**`BM_DeltaEncode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 50.59 us | 8,710.3 ns (**5.81×**) |
| `1048576` | 853.1 us | 369.3 us (**2.31×**) |

**`BM_DeltaEncode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 54.32 us | 28.03 us (**1.94×**) |
| `1048576` | 1.014 ms | 794.7 us (**1.28×**) |

**`BM_DictDecode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `ArrowTake` |
| :--- | ---: | ---: | ---: |
| `256` | 160.4 us | 386.3 us (**0.42×**) | 219.2 us (**0.73×**) |
| `16384` | 204.7 us | 396.7 us (**0.52×**) | 223.5 us (**0.92×**) |

**`BM_DictDecode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `ArrowTake` |
| :--- | ---: | ---: | ---: |
| `256` | 206.4 us | 775.0 us (**0.27×**) | 194.9 us (**1.06×**) |
| `16384` | 235.5 us | 783.4 us (**0.30×**) | 252.7 us (**0.93×**) |

**`BM_DictEncode_I64`** (baseline: `StdMap`)

| Args | `StdMap` (baseline) | `SwissSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `100` | 4.201 ms | 1.492 ms (**2.82×**) | 6.731 ms (**0.62×**) |
| `10000` | 5.877 ms | 2.175 ms (**2.70×**) | 5.450 ms (**1.08×**) |

**`BM_RleDecode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 738.6 us | 536.8 us (**1.38×**) |
| `32` | 201.4 us | 115.4 us (**1.75×**) |
| `256` | 118.2 us | 41.27 us (**2.86×**) |

**`BM_RleEncode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 770.2 us | 230.9 us (**3.34×**) |
| `32` | 272.7 us | 98.79 us (**2.76×**) |
| `256` | 151.0 us | 44.87 us (**3.37×**) |

#### 分类5 字符串扩展

**`BM_Fixed16Cmp`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `65536` | 535.3 us | 496.1 us (**1.08×**) | 110.2 us (**4.86×**) |

**`BM_Fixed16Eq`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 441.2 us | 97.66 us (**4.52×**) | 118.1 us (**3.74×**) | 362.1 us (**1.22×**) |

**`BM_LikeMatch`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `0` | 2.332 ms | 120.3 us (**19.38×**) | 2.601 ms (**0.90×**) |
| `1` | 149.5 us | 34.09 us (**4.39×**) | 104.9 us (**1.43×**) |
| `2` | 2.346 ms | 39.83 us (**58.89×**) | 143.4 us (**16.36×**) |
| `3` | 2.410 ms | 257.1 us (**9.37×**) | 3.968 ms (**0.61×**) |

**`BM_RegexMatch`** (baseline: `RE2`)

| Args | `RE2` (baseline) | `StdRegex` | `SIMDPrefilter_StdRegex` | `SIMDPrefilter_RE2` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `-` | 500.8 us | 8.211 ms (**0.06×**) | 1.395 ms (**0.36×**) | 131.8 us (**3.80×**) | 569.2 us (**0.88×**) |

**`BM_StringSplit`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 116.5 us | 14.56 us (**8.00×**) ⚠ | 279.4 us (**0.42×**) ⚠ |
| `1048576` | 1.650 ms | 254.6 us (**6.48×**) ⚠ | 4.307 ms (**0.38×**) ⚠ |

**`BM_SubstrSearch`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memmem` | `SIMD_1Char` | `SIMD_2Char` | `Volnitsky` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `65536/4` | 44.03 us | 28.70 us (**1.53×**) | 34.59 us (**1.27×**) | 5,041.6 ns (**8.73×**) | 11.86 us (**3.71×**) | 268.7 us (**0.16×**) ⚠ |
| `65536/8` | 43.29 us | 12.55 us (**3.45×**) | 18.31 us (**2.36×**) | 4,041.9 ns (**10.71×**) | 6,064.6 ns (**7.14×**) | 248.1 us (**0.17×**) |
| `65536/16` | 43.25 us | 5,786.3 ns (**7.47×**) | 34.81 us (**1.24×**) | 6,082.8 ns (**7.11×**) | 3,940.3 ns (**10.98×**) | 271.2 us (**0.16×**) |
| `1048576/4` | 699.4 us | 494.9 us (**1.41×**) | 562.3 us (**1.24×**) ⚠ | 80.69 us (**8.67×**) | 192.1 us (**3.64×**) | 4.229 ms (**0.17×**) |
| `1048576/8` | 703.0 us | 203.7 us (**3.45×**) | 294.3 us (**2.39×**) | 64.27 us (**10.94×**) | 100.7 us (**6.98×**) | 3.861 ms (**0.18×**) |
| `1048576/16` | 720.3 us | 96.02 us (**7.50×**) | 559.2 us (**1.29×**) | 98.57 us (**7.31×**) | 65.67 us (**10.97×**) | 3.859 ms (**0.19×**) |

**`BM_VarlenStrEq`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 1.796 ms | 428.0 us (**4.20×**) | 475.4 us (**3.78×**) | 492.4 us (**3.65×**) |

### `bench_hashtable_bloom` — 扩展分类 6：哈希表与 Bloom Filter — docs/benchmark_report_5reps.md §2.6

#### 分类6 哈希表与 Bloom

**`BM_BloomInsert`** (baseline: `StandardScalarK7`)

| Args | `StandardScalarK7` (baseline) | `ParquetSBBF_Scalar` | `ParquetSBBF_SIMD` | `VeloxDoris_PrefetchUnrolled` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 918.8 us | 850.6 us (**1.08×**) | 225.9 us (**4.07×**) | 244.6 us (**3.76×**) |
| `4194304` | 2.331 ms | 1.604 ms (**1.45×**) | 441.3 us (**5.28×**) | 359.6 us (**6.48×**) |

**`BM_BloomProbe`** (baseline: `StandardScalarK7`)

| Args | `StandardScalarK7` (baseline) | `ParquetSBBF_Scalar` | `ParquetSBBF_SIMD` | `VeloxDoris_PrefetchUnrolled` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/1` | 1.877 ms | 2.071 ms (**0.91×**) | 324.9 us (**5.78×**) | 350.2 us (**5.36×**) |
| `65536/50` | 1.584 ms | 1.678 ms (**0.94×**) | 324.0 us (**4.89×**) | 348.2 us (**4.55×**) |
| `65536/100` | 843.8 us | 927.7 us (**0.91×**) | 322.9 us (**2.61×**) | 348.5 us (**2.42×**) |
| `4194304/1` | 2.824 ms | 2.496 ms (**1.13×**) | 559.2 us (**5.05×**) | 415.4 us (**6.80×**) |
| `4194304/50` | 2.828 ms | 2.490 ms (**1.14×**) | 561.5 us (**5.04×**) | 394.6 us (**7.17×**) |
| `4194304/100` | 2.210 ms | 1.564 ms (**1.41×**) | 546.6 us (**4.04×**) | 407.0 us (**5.43×**) |

**`BM_CtrlTagMatch16`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SwissSIMD` |
| :--- | ---: | ---: |
| `65536` | 745.1 us | 95.45 us (**7.81×**) |

**`BM_F14TagMatch14`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `AVX2DualChunk` |
| :--- | ---: | ---: | ---: |
| `65536` | 747.9 us | 156.8 us (**4.77×**) | 78.65 us (**9.51×**) |

**`BM_HashTableProbe`** (baseline: `StdUnorderedMap`)

| Args | `StdUnorderedMap` (baseline) | `ClickHouseOpenAddr` | `SwissTableSIMD` | `MetaF14Chunk` | `AbslFlatHashMap` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `4096/50/10` | 1.746 ms | 1.144 ms (**1.53×**) ⚠ | 523.9 us (**3.33×**) | 579.9 us (**3.01×**) | 453.7 us (**3.85×**) |
| `4096/50/90` | 914.4 us | 834.4 us (**1.10×**) | 489.2 us (**1.87×**) | 577.9 us (**1.58×**) | 421.7 us (**2.17×**) |
| `4096/85/10` | 2.241 ms | 2.153 ms (**1.04×**) | 1.278 ms (**1.75×**) | 1.226 ms (**1.83×**) | 1.096 ms (**2.04×**) |
| `4096/85/90` | 1.549 ms | 1.361 ms (**1.14×**) ⚠ | 684.4 us (**2.26×**) | 812.9 us (**1.91×**) | 584.6 us (**2.65×**) |
| `262144/50/10` | 2.839 ms | 1.377 ms (**2.06×**) | 690.6 us (**4.11×**) | 671.9 us (**4.23×**) | 670.1 us (**4.24×**) |
| `262144/50/90` | 1.845 ms | 948.7 us (**1.94×**) | 749.6 us (**2.46×**) | 762.1 us (**2.42×**) | 688.7 us (**2.68×**) |
| `262144/85/10` | 5.652 ms | 3.270 ms (**1.73×**) ⚠ | 1.640 ms (**3.45×**) ⚠ | 1.518 ms (**3.72×**) ⚠ | 1.309 ms (**4.32×**) ⚠ |
| `262144/85/90` | 3.667 ms | 1.793 ms (**2.04×**) | 983.1 us (**3.73×**) | 1.103 ms (**3.32×**) | 861.4 us (**4.26×**) |

### `bench_sort_vector` — 扩展分类 7–8：排序与集合 / 向量检索 — docs/benchmark_report_5reps.md §2.7–2.8

#### 分类7 排序与集合

**`BM_IntersectU32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Galloping` | `SIMD` | `SIMDGalloping` | `CRoaring` | `CRoaring_AndCard` |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `0` | 765.6 us | 878.9 us (**0.87×**) | 148.3 us (**5.16×**) | 839.1 us (**0.91×**) | 32.47 us (**23.58×**) | 2,638.8 ns (**290.13×**) |
| `1` | 801.0 us | 856.9 us (**0.93×**) | 175.3 us (**4.57×**) | 428.7 us (**1.87×**) | 84.00 us (**9.54×**) | 67.13 us (**11.93×**) |
| `2` | 467.4 us | 50.28 us (**9.30×**) | 214.7 us (**2.18×**) | 45.72 us (**10.22×**) | 19.36 us (**24.14×**) | 33.99 us (**13.75×**) |

**`BM_MergeI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Std` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 14.59 us | 19.25 us (**0.76×**) | 4,072.3 ns (**3.58×**) |
| `65536` | 358.0 us | 423.1 us (**0.85×**) | 67.89 us (**5.27×**) |
| `524288` | 2.895 ms | 3.435 ms (**0.84×**) | 557.7 us (**5.19×**) |

**`BM_SortF32`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 233.4 us | 50.91 us (**4.58×**) | 14.28 us (**16.35×**) |
| `65536/0` | 5.130 ms | 1.658 ms (**3.09×**) | 266.0 us (**19.29×**) |
| `65536/1` | 984.3 us | 1.120 ms (**0.88×**) | 279.0 us (**3.53×**) |
| `65536/2` | 2.070 ms | 306.0 us (**6.76×**) | 64.00 us (**32.34×**) |
| `524288/0` | 48.54 ms | 15.10 ms (**3.22×**) | 2.525 ms (**19.23×**) |

**`BM_SortI32`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 222.8 us | 41.82 us (**5.33×**) | 12.39 us (**17.99×**) |
| `4096/1` | 46.48 us | 30.25 us (**1.54×**) ⚠ | 13.12 us (**3.54×**) ⚠ |
| `4096/2` | 109.4 us | 10.71 us (**10.21×**) | 5,514.6 ns (**19.83×**) |
| `65536/0` | 5.114 ms | 1.534 ms (**3.33×**) | 227.0 us (**22.53×**) |
| `65536/1` | 1.096 ms | 1.034 ms (**1.06×**) | 237.2 us (**4.62×**) |
| `65536/2` | 2.320 ms | 301.5 us (**7.69×**) | 47.89 us (**48.44×**) |
| `524288/0` | 48.55 ms | 13.89 ms (**3.49×**) | 2.146 ms (**22.63×**) |
| `524288/1` | 10.03 ms | 9.082 ms (**1.10×**) | 2.263 ms (**4.43×**) |
| `524288/2` | 20.12 ms | 2.382 ms (**8.45×**) | 430.5 us (**46.74×**) |

**`BM_SortI64`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 210.1 us | 118.2 us (**1.78×**) | 25.09 us (**8.37×**) |
| `65536/0` | 4.666 ms | 3.053 ms (**1.53×**) | 482.1 us (**9.68×**) |
| `65536/1` | 985.3 us | 2.019 ms (**0.49×**) | 496.0 us (**1.99×**) |
| `65536/2` | 1.983 ms | 675.8 us (**2.94×**) | 99.12 us (**20.01×**) |
| `524288/0` | 44.20 ms | 28.52 ms (**1.55×**) | 4.503 ms (**9.82×**) |

#### 分类8 向量检索

**`BM_BatchCosineF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD` |
| :--- | ---: | ---: | ---: |
| `-` | 20.08 ms | 6.031 ms (**3.33×**) | 6.370 ms (**3.15×**) |

**`BM_BatchDotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SIMD4x` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `-` | 20.03 ms | 5.607 ms (**3.57×**) | 5.307 ms (**3.77×**) | 5.803 ms (**3.45×**) |

**`BM_BatchL2SqF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SIMD4x` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `-` | 20.09 ms | 5.678 ms (**3.54×**) | 5.945 ms (**3.38×**) | 5.888 ms (**3.41×**) |

**`BM_VecCosineF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `128` | 189.7 ns | 30.49 ns (**6.22×**) ⚠ | 197.9 ns (**0.96×**) | 36.01 ns (**5.27×**) |
| `384` | 585.5 ns | 56.60 ns (**10.34×**) | 597.2 ns (**0.98×**) | 84.15 ns (**6.96×**) |
| `768` | 1,178.6 ns | 86.03 ns (**13.70×**) | 1,192.7 ns (**0.99×**) | 157.5 ns (**7.48×**) |
| `1536` | 2,378.5 ns | 141.5 ns (**16.80×**) | 2,383.5 ns (**1.00×**) | 307.0 ns (**7.75×**) |

**`BM_VecDotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Faiss16` | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `128` | 174.7 ns | 12.02 ns (**14.54×**) | 9.804 ns (**17.82×**) ⚠ | 132.0 ns (**1.32×**) | 16.05 ns (**10.89×**) |
| `384` | 572.5 ns | 33.91 ns (**16.88×**) | 25.77 ns (**22.22×**) | 528.7 ns (**1.08×**) | 51.81 ns (**11.05×**) |
| `768` | 1,162.5 ns | 65.31 ns (**17.80×**) | 46.11 ns (**25.21×**) | 1,128.3 ns (**1.03×**) | 113.5 ns (**10.24×**) |
| `1536` | 2,352.2 ns | 144.2 ns (**16.31×**) | 84.14 ns (**27.96×**) | 2,324.0 ns (**1.01×**) | 261.1 ns (**9.01×**) |

**`BM_VecDotI8`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `768` | 600.9 ns | 44.09 ns (**13.63×**) | 224.5 ns (**2.68×**) | 58.79 ns (**10.22×**) |

**`BM_VecL2SqF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Faiss16` | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `128` | 191.6 ns | 13.60 ns (**14.09×**) | 13.64 ns (**14.05×**) | 148.1 ns (**1.29×**) | 18.41 ns (**10.41×**) |
| `384` | 577.3 ns | 36.63 ns (**15.76×**) | 32.70 ns (**17.65×**) | 532.3 ns (**1.08×**) | 58.42 ns (**9.88×**) |
| `768` | 1,168.8 ns | 72.86 ns (**16.04×**) | 56.34 ns (**20.74×**) | 1,134.7 ns (**1.03×**) | 127.7 ns (**9.15×**) |
| `1536` | 2,349.8 ns | 151.5 ns (**15.51×**) | 102.3 ns (**22.97×**) | 2,325.8 ns (**1.01×**) | 279.0 ns (**8.42×**) |

**`BM_VecL2SqI8`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `768` | 613.0 ns | 52.42 ns (**11.69×**) | 61.40 ns (**9.98×**) | 60.68 ns (**10.10×**) |

### 5.3 Unpaired Families / Cases

- **`bench_text_parsing`** (4): `BM_CSV_Arrow_BlockParser`, `BM_CSV_Arrow_TableReader`, `BM_CSV_Scalar_Parse`, `BM_JSON_Nlohmann_ParseSum`
- **`bench_hash_libs`** (8): `BM_BatchFixed_Arrow_Hashing64_Scalar`, `BM_BatchVarLen_Arrow_ComputeStringHash`, `BM_BatchVarLen_Arrow_Hashing64_Scalar`, `BM_HashLib_Arrow_ComputeStringHash`, `BM_HashLib_CRC32C_HW`, `BM_HashLib_SipHash24_Scalar`, `BM_HashLib_XXH32`, `BM_HashLib_XXH64`
- **`bench_codec_string`** (10): `BM_ArrowCodec_LZ4Frame_Compress`, `BM_ArrowCodec_LZ4Frame_Decompress`, `BM_ArrowCodec_LZ4Raw_Compress`, `BM_ArrowCodec_LZ4Raw_Decompress`, `BM_ArrowCodec_Snappy_Compress`, `BM_ArrowCodec_Snappy_Decompress`, `BM_LZ4_Compress`, `BM_LZ4_Decompress`, `BM_Snappy_Compress`, `BM_Snappy_Decompress`
- **`bench_hashtable_bloom`** (1): `BM_CtrlTagMatch32_AVX2DualGroup`

## 6. Cross-Run Comparison (`--baseline`)

- **Current run**: `20261220T132756Z_intel-xeon-2.00ghz-avx512_r5` — Intel(R) Xeon(R) CPU @ 2.00GHz [AVX-512]
- **Baseline run**: `20261217T153510Z_intel-xeon-2.30ghz-avx2_r5` — Intel(R) Xeon(R) CPU @ 2.30GHz [AVX2]
- **Ratio definition**: `baseline CPU median / current CPU median` (`> 1.00×` = current faster)

> **Caveat**: Hardware architecture, clock speed, compiler flags, or system load may differ between the two runs; interpret absolute ratios alongside each run's `manifest.json`.

### Per-Suite Geomean Ratio

| Suite | Matched Cases | Geomean Ratio (Baseline / Current) |
| :--- | ---: | ---: |
| `bench_compute` | 36 | **1.07×** |
| `bench_memory` | 42 | **0.98×** |
| `bench_string` | 37 | **1.00×** |
| `bench_hash` | 33 | **1.03×** |
| `bench_filter_encoding` | 38 | **0.97×** |
| `bench_text_parsing` | 82 | **1.06×** |
| `bench_hash_libs` | 162 | **1.01×** |
| `bench_hash_aggregate` | 18 | **1.01×** |
| `bench_hash_join` | 15 | **1.05×** |
| `bench_agg_filter_bitmap` | 258 | **1.00×** |
| `bench_codec_string` | 168 | **1.01×** |
| `bench_hashtable_bloom` | 78 | **1.04×** |
| `bench_sort_vector` | 159 | **1.05×** |
| `bench_arrow_simd` | 25 | **1.03×** |
| `bench_arrow_none` | 25 | **1.12×** |
| `bench_agg_arrow_none` | 55 | **1.01×** |
| `bench_codec_arrow_none` | 33 | **1.04×** |
| **Overall** | **1264** | **1.02×** |

### Top 15 Improvements (Current Fastest vs Baseline)

| Suite | Benchmark | Baseline Median | Current Median | Ratio (Base/Cur) |
| :--- | :--- | ---: | ---: | ---: |
| `bench_sort_vector` | `BM_SortI64_VQSort/4096/0` | 56.12 us | 25.09 us | **2.24×** |
| `bench_sort_vector` | `BM_SortI64_VQSort/65536/0` | 1.077 ms | 482.1 us | **2.23×** |
| `bench_sort_vector` | `BM_SortI64_VQSort/65536/1` | 1.078 ms | 496.0 us | **2.17×** |
| `bench_sort_vector` | `BM_SortI64_VQSort/524288/0` | 9.783 ms | 4.503 ms | **2.17×** |
| `bench_memory` | `BM_Memchr_SIMD/262144` | 12.75 us | 6,327.6 ns | **2.02×** |
| `bench_text_parsing` | `BM_UTF8_Validate_ScalarDFA/1048576/0` | 825.3 us | 410.0 us | **2.01×** |
| `bench_text_parsing` | `BM_UTF8_Validate_ScalarDFA/65536/0` | 50.74 us | 25.29 us | **2.01×** |
| `bench_text_parsing` | `BM_UTF8_Validate_ScalarDFA/4096/0` | 3,191.2 ns | 1,604.6 ns | **1.99×** |
| `bench_memory` | `BM_Memchr_SIMD/16384` | 801.9 ns | 407.7 ns | **1.97×** |
| `bench_memory` | `BM_Memcmp_SIMD/16384` | 798.3 ns | 409.4 ns | **1.95×** |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgF64_Scalar/1048576/10` | 3.785 ms | 1.993 ms | **1.90×** |
| `bench_text_parsing` | `BM_CSV_StructuralScan_Scalar/2097152/1` | 3.663 ms | 1.942 ms | **1.89×** |
| `bench_text_parsing` | `BM_CSV_StructuralScan_Scalar/262144/1` | 454.2 us | 244.0 us | **1.86×** |
| `bench_hash_libs` | `BM_HashLib_XXH3_64_Scalar/16` | 7.150 ns | 3.877 ns | **1.84×** |
| `bench_sort_vector` | `BM_SortI32_VQSort/65536/0` | 412.6 us | 227.0 us | **1.82×** |

### Top 15 Regressions (Current Slowest vs Baseline)

| Suite | Benchmark | Baseline Median | Current Median | Ratio (Base/Cur) |
| :--- | :--- | ---: | ---: | ---: |
| `bench_memory` | `BM_Memchr_Scalar/16384` | 6,352.2 ns | 12.69 us | **0.50×** |
| `bench_memory` | `BM_Memchr_Scalar/262144` | 103.3 us | 202.2 us | **0.51×** |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/524288` | 78.49 us | 143.9 us | **0.55×** |
| `bench_memory` | `BM_Memset_Scalar/16384` | 875.3 ns | 1,592.5 ns | **0.55×** |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/8388608` | 1.255 ms | 2.256 ms | **0.56×** |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/65536` | 9,685.0 ns | 17.34 us | **0.56×** |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_ClickHouse/1048576/0` | 416.4 us | 707.1 us | **0.59×** |
| `bench_memory` | `BM_Memchr_Scalar/256` | 129.0 ns | 218.0 ns | **0.59×** |
| `bench_string` | `BM_CountChar_Scalar/4096` | 2,813.9 ns | 4,748.4 ns | **0.59×** |
| `bench_filter_encoding` | `BM_SelectionVector_Scalar/1` | 235.1 us | 392.0 us | **0.60×** |
| `bench_codec_string` | `BM_RegexMatch_SIMDPrefilter_StdRegex` | 837.4 us | 1.395 ms | **0.60×** |
| `bench_memory` | `BM_Memset_Scalar/1048576` | 62.02 us | 102.9 us | **0.60×** |
| `bench_filter_encoding` | `BM_FilterI32_Scalar/1` | 239.4 us | 392.2 us | **0.61×** |
| `bench_string` | `BM_CountChar_Scalar/65536` | 46.56 us | 75.83 us | **0.61×** |
| `bench_memory` | `BM_Memcmp_Scalar/16384` | 8,022.2 ns | 12.76 us | **0.63×** |

## 7. Full Per-Suite Statistical Tables

### `bench_compute` (36 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_SumI64_Scalar/4096` | 2,061.8 ± 16.9 ns | 2,060.8 ns | 0.82% | 2,089.6 ± 41.3 ns | 1.98% | 14.80 GiB/s | - | - |
| `BM_SumI64_Scalar/65536` | 32.96 ± 0.24 us | 32.87 us | 0.74% | 33.64 ± 0.80 us | 2.39% | 14.82 GiB/s | - | - |
| `BM_SumI64_Scalar/1048576` | 580.2 ± 33.1 us | 568.3 us | 5.70% | 589.8 ± 44.3 us | 7.52% | 13.50 GiB/s | - | - |
| `BM_SumI64_SIMD/4096` | 265.3 ± 79.0 ns | 230.3 ns | 29.79% | 265.8 ± 79.5 ns | 29.92% | 121.20 GiB/s | - | - |
| `BM_SumI64_SIMD/65536` | 6,783.7 ± 16.5 ns | 6,791.5 ns | 0.24% | 6,812.2 ± 41.7 ns | 0.61% | 71.98 GiB/s | - | - |
| `BM_SumI64_SIMD/1048576` | 377.9 ± 6.5 us | 375.6 us | 1.71% | 397.7 ± 22.7 us | 5.70% | 20.68 GiB/s | - | - |
| `BM_DotF32_Scalar/4096` | 6,350.4 ± 54.7 ns | 6,358.1 ns | 0.86% | 6,472.5 ± 176.7 ns | 2.73% | 4.81 GiB/s | - | - |
| `BM_DotF32_Scalar/65536` | 101.2 ± 0.3 us | 101.3 us | 0.30% | 101.4 ± 0.4 us | 0.35% | 4.82 GiB/s | - | - |
| `BM_DotF32_Scalar/1048576` | 1.651 ± 0.007 ms | 1.649 ms | 0.45% | 1.656 ± 0.008 ms | 0.50% | 4.73 GiB/s | - | - |
| `BM_DotF32_SIMD/4096` | 334.8 ± 68.5 ns | 304.6 ns | 20.45% | 335.1 ± 68.3 ns | 20.40% | 93.60 GiB/s | - | - |
| `BM_DotF32_SIMD/65536` | 7,196.5 ± 55.3 ns | 7,183.6 ns | 0.77% | 7,345.2 ± 155.2 ns | 2.11% | 67.85 GiB/s | - | - |
| `BM_DotF32_SIMD/1048576` | 358.5 ± 1.7 us | 358.3 us | 0.47% | 367.7 ± 8.4 us | 2.28% | 21.79 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/4096` | 3,169.7 ± 15.9 ns | 3,162.9 ns | 0.50% | 3,173.0 ± 17.4 ns | 0.55% | 4.81 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/65536` | 50.68 ± 0.28 us | 50.82 us | 0.55% | 50.77 ± 0.36 us | 0.72% | 4.82 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/1048576` | 827.4 ± 1.4 us | 827.0 us | 0.17% | 827.4 ± 1.4 us | 0.17% | 4.72 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/4096` | 422.2 ± 5.7 ns | 420.3 ns | 1.34% | 429.3 ± 11.0 ns | 2.55% | 36.15 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/65536` | 7,479.1 ± 1,905.3 ns | 6,664.9 ns | 25.48% | 7,494.6 ± 1,906.0 ns | 25.43% | 33.96 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/1048576` | 181.7 ± 9.7 us | 177.2 us | 5.34% | 181.8 ± 9.7 us | 5.35% | 21.55 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/4096` | 3,183.4 ± 11.2 ns | 3,180.2 ns | 0.35% | 3,191.4 ± 21.1 ns | 0.66% | 14.38 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/65536` | 55.70 ± 1.53 us | 54.75 us | 2.74% | 56.73 ± 2.33 us | 4.11% | 13.16 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/1048576` | 981.6 ± 19.8 us | 969.8 us | 2.02% | 983.2 ± 19.3 us | 1.97% | 11.94 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/4096` | 511.8 ± 5.9 ns | 513.5 ns | 1.16% | 513.1 ± 6.2 ns | 1.22% | 89.45 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/65536` | 9,727.0 ± 345.8 ns | 9,798.9 ns | 3.55% | 9,735.4 ± 352.1 ns | 3.62% | 75.38 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/1048576` | 369.5 ± 2.0 us | 368.3 us | 0.54% | 369.9 ± 2.1 us | 0.56% | 31.72 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/4096` | 2,425.9 ± 70.6 ns | 2,393.6 ns | 2.91% | 2,428.1 ± 70.7 ns | 2.91% | 7.87 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/65536` | 38.40 ± 0.37 us | 38.28 us | 0.97% | 38.53 ± 0.37 us | 0.97% | 7.95 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/1048576` | 634.4 ± 3.1 us | 635.1 us | 0.50% | 634.8 ± 3.8 us | 0.60% | 7.70 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/4096` | 257.8 ± 10.5 ns | 253.8 ns | 4.07% | 258.3 ± 10.3 ns | 3.97% | 74.09 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/65536` | 6,087.5 ± 202.6 ns | 6,028.5 ns | 3.33% | 6,115.7 ± 259.7 ns | 4.25% | 50.17 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/1048576` | 220.3 ± 0.3 us | 220.2 us | 0.11% | 220.4 ± 0.3 us | 0.14% | 22.17 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/4096` | 2,290.7 ± 145.0 ns | 2,228.3 ns | 6.33% | 2,299.8 ± 153.9 ns | 6.69% | 13.36 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/65536` | 37.41 ± 0.70 us | 37.47 us | 1.88% | 37.61 ± 0.81 us | 2.16% | 13.05 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/1048576` | 695.1 ± 27.8 us | 693.0 us | 3.99% | 705.1 ± 27.4 us | 3.89% | 11.25 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/4096` | 1,984.9 ± 39.8 ns | 1,982.3 ns | 2.00% | 2,089.4 ± 142.9 ns | 6.84% | 15.38 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/65536` | 33.74 ± 2.92 us | 32.12 us | 8.66% | 37.09 ± 8.95 us | 24.13% | 14.56 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/1048576` | 605.5 ± 14.6 us | 611.9 us | 2.41% | 616.7 ± 28.8 us | 4.67% | 12.91 GiB/s | - | - |

### `bench_memory` (42 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Memcpy_Scalar/256` | 32.19 ± 0.47 ns | 32.24 ns | 1.47% | 32.72 ± 1.49 ns | 4.57% | 7.41 GiB/s | - | - |
| `BM_Memcpy_Scalar/16384` | 1,018.9 ± 28.0 ns | 1,005.4 ns | 2.75% | 1,022.1 ± 30.3 ns | 2.96% | 14.98 GiB/s | - | - |
| `BM_Memcpy_Scalar/1048576` | 100.6 ± 2.1 us | 101.6 us | 2.14% | 102.3 ± 1.2 us | 1.21% | 9.71 GiB/s | - | - |
| `BM_Memcpy_SIMD/256` | 4.628 ± 0.024 ns | 4.617 ns | 0.52% | 4.642 ± 0.045 ns | 0.97% | 51.52 GiB/s | - | - |
| `BM_Memcpy_SIMD/16384` | 303.0 ± 4.2 ns | 302.6 ns | 1.39% | 305.4 ± 4.9 ns | 1.60% | 50.36 GiB/s | - | - |
| `BM_Memcpy_SIMD/1048576` | 86.82 ± 0.70 us | 86.39 us | 0.81% | 87.13 ± 0.77 us | 0.89% | 11.25 GiB/s | - | - |
| `BM_Memcpy_Libc/256` | 4.641 ± 0.012 ns | 4.644 ns | 0.26% | 4.692 ± 0.044 ns | 0.94% | 51.38 GiB/s | - | - |
| `BM_Memcpy_Libc/16384` | 175.1 ± 5.4 ns | 174.2 ns | 3.06% | 175.3 ± 5.3 ns | 3.04% | 87.19 GiB/s | - | - |
| `BM_Memcpy_Libc/1048576` | 61.52 ± 2.11 us | 62.61 us | 3.42% | 61.54 ± 2.11 us | 3.42% | 15.89 GiB/s | - | - |
| `BM_Memset_Scalar/256` | 37.04 ± 0.09 ns | 37.04 ns | 0.24% | 37.04 ± 0.09 ns | 0.25% | 6.44 GiB/s | - | - |
| `BM_Memset_Scalar/16384` | 1,593.1 ± 5.0 ns | 1,592.5 ns | 0.32% | 1,616.7 ± 37.6 ns | 2.33% | 9.58 GiB/s | - | - |
| `BM_Memset_Scalar/1048576` | 102.9 ± 0.2 us | 102.9 us | 0.17% | 103.0 ± 0.2 us | 0.22% | 9.49 GiB/s | - | - |
| `BM_Memset_SIMD/256` | 5.895 ± 0.094 ns | 5.841 ns | 1.59% | 5.912 ± 0.103 ns | 1.74% | 40.46 GiB/s | - | - |
| `BM_Memset_SIMD/16384` | 201.4 ± 2.1 ns | 200.6 ns | 1.02% | 202.4 ± 1.9 ns | 0.94% | 75.76 GiB/s | - | - |
| `BM_Memset_SIMD/1048576` | 29.40 ± 0.24 us | 29.48 us | 0.83% | 29.42 ± 0.24 us | 0.82% | 33.22 GiB/s | - | - |
| `BM_Memset_Libc/256` | 4.295 ± 0.074 ns | 4.269 ns | 1.73% | 4.346 ± 0.166 ns | 3.82% | 55.52 GiB/s | - | - |
| `BM_Memset_Libc/16384` | 112.1 ± 0.5 ns | 111.9 ns | 0.48% | 112.4 ± 0.6 ns | 0.50% | 136.15 GiB/s | - | - |
| `BM_Memset_Libc/1048576` | 39.83 ± 1.49 us | 40.52 us | 3.75% | 40.00 ± 1.38 us | 3.44% | 24.55 GiB/s | - | - |
| `BM_Memcmp_Scalar/256` | 214.9 ± 1.5 ns | 215.2 ns | 0.72% | 217.3 ± 3.2 ns | 1.46% | 2.22 GiB/s | - | - |
| `BM_Memcmp_Scalar/16384` | 13.05 ± 0.75 us | 12.76 us | 5.76% | 13.09 ± 0.77 us | 5.92% | 2.34 GiB/s | - | - |
| `BM_Memcmp_Scalar/262144` | 203.5 ± 0.9 us | 203.0 us | 0.43% | 204.0 ± 1.3 us | 0.64% | 2.40 GiB/s | - | - |
| `BM_Memcmp_SIMD/256` | 10.42 ± 0.05 ns | 10.41 ns | 0.46% | 10.44 ± 0.06 ns | 0.54% | 45.74 GiB/s | - | - |
| `BM_Memcmp_SIMD/16384` | 411.6 ± 5.3 ns | 409.4 ns | 1.29% | 412.2 ± 5.4 ns | 1.31% | 74.15 GiB/s | - | - |
| `BM_Memcmp_SIMD/262144` | 7,310.1 ± 56.6 ns | 7,301.9 ns | 0.77% | 7,319.9 ± 60.5 ns | 0.83% | 66.80 GiB/s | - | - |
| `BM_Memcmp_Libc/256` | 9.260 ± 0.030 ns | 9.244 ns | 0.32% | 9.268 ± 0.030 ns | 0.33% | 51.49 GiB/s | - | - |
| `BM_Memcmp_Libc/16384` | 227.8 ± 16.4 ns | 220.7 ns | 7.19% | 228.4 ± 16.8 ns | 7.36% | 134.49 GiB/s | - | - |
| `BM_Memcmp_Libc/262144` | 7,784.9 ± 18.7 ns | 7,790.0 ns | 0.24% | 7,798.0 ± 19.1 ns | 0.25% | 62.72 GiB/s | - | - |
| `BM_Memchr_Scalar/256` | 217.0 ± 1.9 ns | 218.0 ns | 0.88% | 217.4 ± 1.8 ns | 0.82% | 1.10 GiB/s | - | - |
| `BM_Memchr_Scalar/16384` | 12.68 ± 0.04 us | 12.69 us | 0.35% | 12.71 ± 0.04 us | 0.35% | 1.20 GiB/s | - | - |
| `BM_Memchr_Scalar/262144` | 202.6 ± 0.9 us | 202.2 us | 0.44% | 202.8 ± 0.9 us | 0.42% | 1.20 GiB/s | - | - |
| `BM_Memchr_SIMD/256` | 10.04 ± 0.03 ns | 10.04 ns | 0.35% | 10.05 ± 0.04 ns | 0.44% | 23.76 GiB/s | - | - |
| `BM_Memchr_SIMD/16384` | 408.6 ± 1.9 ns | 407.7 ns | 0.46% | 408.9 ± 2.5 ns | 0.62% | 37.35 GiB/s | - | - |
| `BM_Memchr_SIMD/262144` | 6,326.5 ± 4.2 ns | 6,327.6 ns | 0.07% | 6,327.8 ± 3.7 ns | 0.06% | 38.59 GiB/s | - | - |
| `BM_Memchr_Libc/256` | 6.918 ± 0.003 ns | 6.917 ns | 0.05% | 6.919 ± 0.003 ns | 0.05% | 34.46 GiB/s | - | - |
| `BM_Memchr_Libc/16384` | 155.0 ± 0.6 ns | 154.9 ns | 0.38% | 155.0 ± 0.6 ns | 0.37% | 98.43 GiB/s | - | - |
| `BM_Memchr_Libc/262144` | 3,494.2 ± 75.2 ns | 3,460.8 ns | 2.15% | 3,499.6 ± 82.9 ns | 2.37% | 69.90 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/4096` | 3,613.6 ± 14.1 ns | 3,608.6 ns | 0.39% | 3,629.4 ± 29.2 ns | 0.81% | 3.17 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/65536` | 59.79 ± 0.19 us | 59.84 us | 0.33% | 60.00 ± 0.53 us | 0.88% | 3.06 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/1048576` | 977.0 ± 4.4 us | 978.5 us | 0.45% | 979.6 ± 7.3 us | 0.74% | 3.00 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/4096` | 207.0 ± 2.5 ns | 206.2 ns | 1.23% | 207.1 ± 2.5 ns | 1.21% | 55.28 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/65536` | 3,798.0 ± 13.9 ns | 3,802.5 ns | 0.37% | 3,800.9 ± 15.6 ns | 0.41% | 48.21 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/1048576` | 129.5 ± 4.2 us | 132.1 us | 3.24% | 129.8 ± 4.3 us | 3.34% | 22.64 GiB/s | - | - |

### `bench_string` (37 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Strlen_Scalar/64` | 30.66 ± 0.10 ns | 30.66 ns | 0.32% | 30.71 ± 0.17 ns | 0.55% | 1.94 GiB/s | - | - |
| `BM_Strlen_Scalar/1024` | 520.1 ± 0.8 ns | 520.3 ns | 0.16% | 520.4 ± 0.6 ns | 0.11% | 1.83 GiB/s | - | - |
| `BM_Strlen_Scalar/65536` | 32.68 ± 0.08 us | 32.68 us | 0.24% | 32.74 ± 0.13 us | 0.40% | 1.87 GiB/s | - | - |
| `BM_Strlen_SIMD/64` | 3.471 ± 0.003 ns | 3.469 ns | 0.08% | 3.476 ± 0.003 ns | 0.08% | 17.17 GiB/s | - | - |
| `BM_Strlen_SIMD/1024` | 17.10 ± 0.04 ns | 17.11 ns | 0.21% | 17.15 ± 0.08 ns | 0.47% | 55.76 GiB/s | - | - |
| `BM_Strlen_SIMD/65536` | 1,175.5 ± 8.2 ns | 1,180.1 ns | 0.70% | 1,177.5 ± 9.2 ns | 0.78% | 51.93 GiB/s | - | - |
| `BM_Strlen_Libc/64` | 3.846 ± 0.027 ns | 3.831 ns | 0.71% | 3.851 ± 0.034 ns | 0.89% | 15.50 GiB/s | - | - |
| `BM_Strlen_Libc/1024` | 12.92 ± 0.00 ns | 12.92 ns | 0.03% | 12.93 ± 0.01 ns | 0.09% | 73.83 GiB/s | - | - |
| `BM_Strlen_Libc/65536` | 854.8 ± 29.8 ns | 847.9 ns | 3.48% | 918.6 ± 94.4 ns | 10.28% | 71.48 GiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1024` | 1,214.4 ± 19.1 ns | 1,205.6 ns | 1.57% | 1,222.5 ± 24.6 ns | 2.01% | 804.31 MiB/s | - | - |
| `BM_ToLowerAscii_Scalar/65536` | 75.92 ± 0.27 us | 76.04 us | 0.35% | 76.15 ± 0.25 us | 0.33% | 823.23 MiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1048576` | 1.327 ± 0.079 ms | 1.347 ms | 5.94% | 1.339 ± 0.084 ms | 6.30% | 755.79 MiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1024` | 44.72 ± 0.62 ns | 44.51 ns | 1.38% | 45.05 ± 1.00 ns | 2.22% | 21.33 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/65536` | 2,979.2 ± 25.5 ns | 2,979.3 ns | 0.86% | 3,002.9 ± 40.6 ns | 1.35% | 20.49 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1048576` | 89.62 ± 0.69 us | 89.19 us | 0.77% | 90.12 ± 0.95 us | 1.05% | 10.90 GiB/s | - | - |
| `BM_IsAscii_Scalar/1024` | 517.8 ± 5.3 ns | 517.8 ns | 1.02% | 520.1 ± 7.3 ns | 1.40% | 1.84 GiB/s | - | - |
| `BM_IsAscii_Scalar/65536` | 32.32 ± 0.22 us | 32.28 us | 0.69% | 32.45 ± 0.33 us | 1.02% | 1.89 GiB/s | - | - |
| `BM_IsAscii_Scalar/1048576` | 521.1 ± 0.7 us | 520.9 us | 0.14% | 522.9 ± 3.3 us | 0.64% | 1.87 GiB/s | - | - |
| `BM_IsAscii_SIMD/1024` | 15.35 ± 0.24 ns | 15.24 ns | 1.58% | 15.45 ± 0.28 ns | 1.84% | 62.13 GiB/s | - | - |
| `BM_IsAscii_SIMD/65536` | 841.6 ± 20.2 ns | 835.8 ns | 2.40% | 855.4 ± 26.4 ns | 3.09% | 72.56 GiB/s | - | - |
| `BM_IsAscii_SIMD/1048576` | 20.65 ± 0.52 us | 20.85 us | 2.52% | 20.81 ± 0.62 us | 2.96% | 47.31 GiB/s | - | - |
| `BM_CountChar_Scalar/4096` | 4,756.7 ± 26.3 ns | 4,748.4 ns | 0.55% | 4,791.7 ± 59.7 ns | 1.25% | 821.23 MiB/s | - | - |
| `BM_CountChar_Scalar/65536` | 75.89 ± 0.39 us | 75.83 us | 0.52% | 76.91 ± 1.89 us | 2.46% | 823.60 MiB/s | - | - |
| `BM_CountChar_Scalar/1048576` | 1.223 ± 0.002 ms | 1.223 ms | 0.14% | 1.228 ± 0.007 ms | 0.53% | 817.40 MiB/s | - | - |
| `BM_CountChar_SIMD/4096` | 90.85 ± 1.26 ns | 91.29 ns | 1.38% | 91.23 ± 1.38 ns | 1.51% | 42.00 GiB/s | - | - |
| `BM_CountChar_SIMD/65536` | 1,757.8 ± 11.9 ns | 1,762.8 ns | 0.68% | 1,760.7 ± 13.8 ns | 0.78% | 34.72 GiB/s | - | - |
| `BM_CountChar_SIMD/1048576` | 33.18 ± 0.50 us | 33.10 us | 1.51% | 34.11 ± 1.56 us | 4.57% | 29.44 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1024` | 783.5 ± 3.8 ns | 783.7 ns | 0.49% | 809.3 ± 19.5 ns | 2.41% | 1.22 GiB/s | - | - |
| `BM_SubstrFind_Scalar/65536` | 43.52 ± 0.48 us | 43.24 us | 1.09% | 43.99 ± 0.72 us | 1.63% | 1.40 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1048576` | 704.1 ± 10.4 us | 697.7 us | 1.48% | 712.0 ± 18.6 us | 2.62% | 1.39 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1024` | 57.10 ± 0.34 ns | 57.16 ns | 0.60% | 57.16 ± 0.30 ns | 0.52% | 16.70 GiB/s | - | - |
| `BM_SubstrFind_SIMD/65536` | 3,499.5 ± 20.0 ns | 3,491.4 ns | 0.57% | 3,501.6 ± 21.1 ns | 0.60% | 17.44 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1048576` | 57.85 ± 0.23 us | 57.80 us | 0.39% | 57.91 ± 0.20 us | 0.35% | 16.88 GiB/s | - | - |
| `BM_HexEncode_Scalar/1024` | 1,198.0 ± 5.1 ns | 1,197.3 ns | 0.43% | 1,198.1 ± 5.1 ns | 0.42% | 815.18 MiB/s | - | - |
| `BM_HexEncode_Scalar/65536` | 76.77 ± 0.52 us | 76.62 us | 0.68% | 79.72 ± 5.38 us | 6.75% | 814.19 MiB/s | - | - |
| `BM_HexEncode_SIMD/1024` | 100.9 ± 0.6 ns | 101.0 ns | 0.58% | 101.4 ± 1.2 ns | 1.21% | 9.45 GiB/s | - | - |
| `BM_HexEncode_SIMD/65536` | 6,380.0 ± 30.5 ns | 6,393.1 ns | 0.48% | 6,383.6 ± 33.3 ns | 0.52% | 9.57 GiB/s | - | - |

### `bench_hash` (33 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BatchHashU64_MurmurScalar/4096` | 7,471.8 ± 74.4 ns | 7,501.1 ns | 1.00% | 7,472.6 ± 74.7 ns | 1.00% | 4.08 GiB/s | 548.24 M/s | - |
| `BM_BatchHashU64_MurmurScalar/65536` | 125.0 ± 1.0 us | 124.9 us | 0.77% | 125.2 ± 1.2 us | 0.96% | 3.91 GiB/s | 524.17 M/s | - |
| `BM_BatchHashU64_MurmurScalar/1048576` | 2.113 ± 0.031 ms | 2.104 ms | 1.45% | 2.187 ± 0.105 ms | 4.82% | 3.70 GiB/s | 496.41 M/s | - |
| `BM_BatchHashU64_CRC32HW/4096` | 3,898.1 ± 15.6 ns | 3,905.0 ns | 0.40% | 3,921.1 ± 36.4 ns | 0.93% | 7.83 GiB/s | 1.05 G/s | - |
| `BM_BatchHashU64_CRC32HW/65536` | 63.51 ± 0.25 us | 63.47 us | 0.39% | 63.64 ± 0.43 us | 0.68% | 7.69 GiB/s | 1.03 G/s | - |
| `BM_BatchHashU64_CRC32HW/1048576` | 1.244 ± 0.026 ms | 1.262 ms | 2.08% | 1.246 ± 0.028 ms | 2.21% | 6.28 GiB/s | 842.95 M/s | - |
| `BM_BatchHashU64_SIMD/4096` | 3,316.5 ± 6.1 ns | 3,317.8 ns | 0.18% | 3,319.6 ± 6.6 ns | 0.20% | 9.20 GiB/s | 1.24 G/s | - |
| `BM_BatchHashU64_SIMD/65536` | 57.42 ± 0.29 us | 57.47 us | 0.50% | 57.49 ± 0.28 us | 0.49% | 8.50 GiB/s | 1.14 G/s | - |
| `BM_BatchHashU64_SIMD/1048576` | 1.114 ± 0.047 ms | 1.097 ms | 4.21% | 1.114 ± 0.047 ms | 4.20% | 7.02 GiB/s | 942.53 M/s | - |
| `BM_BatchHashU32_Scalar/4096` | 7,521.0 ± 28.6 ns | 7,504.5 ns | 0.38% | 7,527.3 ± 29.3 ns | 0.39% | 2.03 GiB/s | 544.62 M/s | - |
| `BM_BatchHashU32_Scalar/65536` | 118.9 ± 0.5 us | 118.8 us | 0.38% | 119.0 ± 0.4 us | 0.34% | 2.05 GiB/s | 551.36 M/s | - |
| `BM_BatchHashU32_Scalar/1048576` | 1.891 ± 0.007 ms | 1.892 ms | 0.40% | 1.892 ± 0.006 ms | 0.31% | 2.07 GiB/s | 554.59 M/s | - |
| `BM_BatchHashU32_SIMD/4096` | 1,309.4 ± 25.4 ns | 1,326.6 ns | 1.94% | 1,310.3 ± 24.4 ns | 1.86% | 11.66 GiB/s | 3.13 G/s | - |
| `BM_BatchHashU32_SIMD/65536` | 24.06 ± 0.33 us | 23.85 us | 1.37% | 24.08 ± 0.36 us | 1.51% | 10.15 GiB/s | 2.72 G/s | - |
| `BM_BatchHashU32_SIMD/1048576` | 494.0 ± 5.0 us | 495.2 us | 1.01% | 494.3 ± 4.6 us | 0.94% | 7.91 GiB/s | 2.12 G/s | - |
| `BM_HashBytes_Scalar/256` | 62.27 ± 1.03 ns | 61.75 ns | 1.66% | 62.33 ± 1.06 ns | 1.70% | 3.83 GiB/s | - | - |
| `BM_HashBytes_Scalar/4096` | 1,176.6 ± 4.9 ns | 1,175.1 ns | 0.42% | 1,178.8 ± 6.3 ns | 0.53% | 3.24 GiB/s | - | - |
| `BM_HashBytes_Scalar/65536` | 19.00 ± 0.03 us | 19.00 us | 0.14% | 19.05 ± 0.08 us | 0.41% | 3.21 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/256` | 13.21 ± 0.02 ns | 13.21 ns | 0.14% | 13.23 ± 0.03 ns | 0.22% | 18.05 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/4096` | 204.1 ± 0.6 ns | 204.0 ns | 0.27% | 204.3 ± 0.9 ns | 0.44% | 18.69 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/65536` | 3,194.0 ± 62.3 ns | 3,167.1 ns | 1.95% | 3,199.5 ± 60.0 ns | 1.88% | 19.12 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/256` | 22.98 ± 0.13 ns | 22.90 ns | 0.55% | 23.01 ± 0.11 ns | 0.49% | 10.38 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/4096` | 175.5 ± 6.8 ns | 178.4 ns | 3.89% | 175.6 ± 6.9 ns | 3.93% | 21.77 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/65536` | 3,101.3 ± 167.9 ns | 3,172.8 ns | 5.41% | 3,102.9 ± 168.3 ns | 5.43% | 19.73 GiB/s | - | - |
| `BM_HashBytes_XXH3/256` | 34.25 ± 0.03 ns | 34.25 ns | 0.08% | 34.30 ± 0.06 ns | 0.18% | 6.96 GiB/s | - | - |
| `BM_HashBytes_XXH3/4096` | 514.4 ± 1.7 ns | 513.8 ns | 0.32% | 514.7 ± 2.4 ns | 0.47% | 7.42 GiB/s | - | - |
| `BM_HashBytes_XXH3/65536` | 8,769.0 ± 24.9 ns | 8,761.8 ns | 0.28% | 8,774.6 ± 25.4 ns | 0.29% | 6.96 GiB/s | - | - |
| `BM_BlockedBloom_Scalar/100000/1` | 4.459 ± 0.011 ms | 4.464 ms | 0.25% | 4.459 ± 0.011 ms | 0.25% | - | 58.80 M/s | - |
| `BM_BlockedBloom_Scalar/100000/50` | 3.278 ± 0.021 ms | 3.273 ms | 0.64% | 3.278 ± 0.021 ms | 0.65% | - | 79.98 M/s | - |
| `BM_BlockedBloom_Scalar/100000/100` | 1.955 ± 0.022 ms | 1.957 ms | 1.10% | 1.957 ± 0.023 ms | 1.17% | - | 134.09 M/s | - |
| `BM_BlockedBloom_SIMD/100000/1` | 792.8 ± 25.2 us | 802.1 us | 3.18% | 793.1 ± 25.0 us | 3.15% | - | 330.96 M/s | - |
| `BM_BlockedBloom_SIMD/100000/50` | 799.5 ± 25.7 us | 805.5 us | 3.21% | 799.9 ± 25.5 us | 3.19% | - | 328.15 M/s | - |
| `BM_BlockedBloom_SIMD/100000/100` | 797.4 ± 24.2 us | 807.0 us | 3.03% | 800.1 ± 26.5 us | 3.31% | - | 329.02 M/s | - |

### `bench_filter_encoding` (38 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_FilterI32_Scalar/1` | 392.6 ± 1.0 us | 392.2 us | 0.25% | 394.7 ± 1.7 us | 0.42% | - | 667.67 M/s | - |
| `BM_FilterI32_Scalar/10` | 598.1 ± 1.6 us | 598.2 us | 0.27% | 602.8 ± 3.7 us | 0.62% | - | 438.30 M/s | - |
| `BM_FilterI32_Scalar/50` | 1.466 ± 0.004 ms | 1.466 ms | 0.29% | 1.473 ± 0.010 ms | 0.67% | - | 178.82 M/s | - |
| `BM_FilterI32_Scalar/90` | 498.9 ± 1.3 us | 499.2 us | 0.25% | 500.5 ± 1.9 us | 0.38% | - | 525.47 M/s | - |
| `BM_FilterI32_Scalar/99` | 236.7 ± 1.5 us | 237.3 us | 0.61% | 236.9 ± 1.6 us | 0.67% | - | 1.11 G/s | - |
| `BM_FilterI32_SIMD/1` | 66.59 ± 0.13 us | 66.63 us | 0.20% | 66.68 ± 0.22 us | 0.33% | - | 3.94 G/s | - |
| `BM_FilterI32_SIMD/10` | 238.0 ± 0.7 us | 237.6 us | 0.29% | 238.2 ± 0.8 us | 0.34% | - | 1.10 G/s | - |
| `BM_FilterI32_SIMD/50` | 108.1 ± 0.6 us | 107.9 us | 0.53% | 108.2 ± 0.7 us | 0.60% | - | 2.43 G/s | - |
| `BM_FilterI32_SIMD/90` | 252.5 ± 1.5 us | 252.7 us | 0.59% | 252.8 ± 1.2 us | 0.48% | - | 1.04 G/s | - |
| `BM_FilterI32_SIMD/99` | 104.1 ± 0.3 us | 104.0 us | 0.34% | 104.2 ± 0.4 us | 0.35% | - | 2.52 G/s | - |
| `BM_SelectionVector_Scalar/1` | 392.7 ± 1.9 us | 392.0 us | 0.48% | 393.1 ± 2.0 us | 0.50% | - | 667.62 M/s | - |
| `BM_SelectionVector_Scalar/10` | 595.0 ± 3.4 us | 593.9 us | 0.57% | 595.8 ± 2.9 us | 0.49% | - | 440.57 M/s | - |
| `BM_SelectionVector_Scalar/50` | 1.440 ± 0.003 ms | 1.438 ms | 0.21% | 1.442 ± 0.002 ms | 0.16% | - | 182.08 M/s | - |
| `BM_SelectionVector_Scalar/90` | 501.6 ± 1.0 us | 501.9 us | 0.19% | 502.2 ± 1.3 us | 0.27% | - | 522.64 M/s | - |
| `BM_SelectionVector_SIMD/1` | 55.66 ± 0.20 us | 55.60 us | 0.35% | 55.78 ± 0.27 us | 0.48% | - | 4.71 G/s | - |
| `BM_SelectionVector_SIMD/10` | 181.2 ± 1.0 us | 181.3 us | 0.55% | 190.4 ± 11.4 us | 5.98% | - | 1.45 G/s | - |
| `BM_SelectionVector_SIMD/50` | 73.27 ± 1.04 us | 73.05 us | 1.42% | 74.58 ± 1.70 us | 2.28% | - | 3.58 G/s | - |
| `BM_SelectionVector_SIMD/90` | 72.09 ± 0.87 us | 71.57 us | 1.20% | 73.33 ± 2.52 us | 3.44% | - | 3.64 G/s | - |
| `BM_BitUnpack_Scalar/4` | 823.8 ± 2.2 us | 823.3 us | 0.27% | 823.9 ± 2.2 us | 0.26% | - | 318.21 M/s | - |
| `BM_BitUnpack_Scalar/8` | 827.1 ± 4.3 us | 827.4 us | 0.52% | 827.7 ± 4.0 us | 0.49% | - | 316.95 M/s | - |
| `BM_BitUnpack_Scalar/12` | 822.8 ± 2.6 us | 822.5 us | 0.31% | 823.1 ± 2.7 us | 0.33% | - | 318.60 M/s | - |
| `BM_BitUnpack_Scalar/16` | 825.1 ± 7.4 us | 820.8 us | 0.89% | 825.8 ± 7.9 us | 0.96% | - | 317.74 M/s | - |
| `BM_BitUnpack_SIMD/4` | 43.67 ± 0.76 us | 43.88 us | 1.75% | 44.39 ± 1.19 us | 2.67% | - | 6.00 G/s | - |
| `BM_BitUnpack_SIMD/8` | 51.96 ± 0.75 us | 52.42 us | 1.44% | 53.15 ± 1.45 us | 2.74% | - | 5.05 G/s | - |
| `BM_BitUnpack_SIMD/12` | 61.78 ± 0.18 us | 61.86 us | 0.30% | 61.82 ± 0.20 us | 0.33% | - | 4.24 G/s | - |
| `BM_BitUnpack_SIMD/16` | 65.98 ± 0.35 us | 66.03 us | 0.53% | 66.04 ± 0.32 us | 0.48% | - | 3.97 G/s | - |
| `BM_ByteStreamSplitDecode_Scalar/4096` | 6,382.6 ± 16.4 ns | 6,385.0 ns | 0.26% | 6,387.9 ± 19.2 ns | 0.30% | 2.39 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/65536` | 112.9 ± 0.2 us | 112.9 us | 0.17% | 113.1 ± 0.3 us | 0.27% | 2.16 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/262144` | 467.4 ± 1.9 us | 467.3 us | 0.41% | 467.8 ± 2.2 us | 0.46% | 2.09 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/4096` | 602.0 ± 1.9 ns | 601.5 ns | 0.31% | 602.1 ± 1.8 ns | 0.30% | 25.35 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/65536` | 9,980.7 ± 48.2 ns | 9,980.5 ns | 0.48% | 9,988.4 ± 53.6 ns | 0.54% | 24.46 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/262144` | 86.93 ± 0.33 us | 86.77 us | 0.38% | 87.94 ± 2.05 us | 2.33% | 11.23 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/4096` | 3,504.4 ± 13.0 ns | 3,500.0 ns | 0.37% | 3,506.1 ± 12.8 ns | 0.36% | 4.35 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/65536` | 60.89 ± 0.66 us | 61.07 us | 1.08% | 63.13 ± 2.20 us | 3.48% | 4.01 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/262144` | 321.4 ± 13.5 us | 325.8 us | 4.21% | 338.0 ± 18.6 us | 5.52% | 3.04 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/4096` | 2,350.0 ± 13.9 ns | 2,351.1 ns | 0.59% | 2,366.3 ± 14.8 ns | 0.62% | 6.49 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/65536` | 41.38 ± 0.13 us | 41.39 us | 0.31% | 41.67 ± 0.50 us | 1.19% | 5.90 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/262144` | 215.5 ± 0.9 us | 215.4 us | 0.43% | 216.9 ± 1.4 us | 0.66% | 4.53 GiB/s | - | - |

### `bench_text_parsing` (82 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_JSON_Nlohmann_ParseSum/65536` | 1.766 ± 0.009 ms | 1.764 ms | 0.51% | 1.794 ± 0.022 ms | 1.24% | 35.49 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Nlohmann_ParseSum/2097152` | 71.69 ± 4.09 ms | 72.07 ms | 5.70% | 72.03 ± 4.38 ms | 6.09% | 27.97 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Simdjson_DOM_Fallback/65536` | 203.6 ± 1.3 us | 203.7 us | 0.66% | 206.9 ± 6.7 us | 3.23% | 307.86 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_Fallback/2097152` | 6.918 ± 0.526 ms | 6.687 ms | 7.60% | 7.000 ± 0.682 ms | 9.75% | 290.33 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_SIMD/65536` | 87.30 ± 1.77 us | 86.14 us | 2.03% | 87.94 ± 2.72 us | 3.10% | 718.04 MiB/s | - | haswell |
| `BM_JSON_Simdjson_DOM_SIMD/2097152` | 2.934 ± 0.010 ms | 2.937 ms | 0.35% | 2.970 ± 0.037 ms | 1.24% | 681.67 MiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_Fallback/65536` | 118.2 ± 0.9 us | 117.8 us | 0.77% | 119.0 ± 2.0 us | 1.66% | 530.32 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_Fallback/2097152` | 3.792 ± 0.026 ms | 3.781 ms | 0.68% | 3.814 ± 0.023 ms | 0.60% | 527.42 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_SIMD/65536` | 42.84 ± 0.72 us | 42.65 us | 1.69% | 43.33 ± 0.93 us | 2.14% | 1.43 GiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_SIMD/2097152` | 1.397 ± 0.005 ms | 1.395 ms | 0.34% | 1.404 ± 0.011 ms | 0.78% | 1.40 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_Fallback/65536` | 108.3 ± 0.2 us | 108.3 us | 0.16% | 109.1 ± 1.1 us | 0.97% | 578.56 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_Fallback/2097152` | 3.566 ± 0.019 ms | 3.558 ms | 0.52% | 3.574 ± 0.025 ms | 0.71% | 560.87 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_SIMD/65536` | 6,931.5 ± 34.5 ns | 6,928.8 ns | 0.50% | 6,967.1 ± 73.3 ns | 1.05% | 8.83 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_SIMD/2097152` | 247.6 ± 1.9 us | 247.6 us | 0.75% | 248.0 ± 2.4 us | 0.98% | 7.89 GiB/s | - | haswell |
| `BM_CSV_Scalar_Parse/262144/0` | 675.4 ± 8.7 us | 672.1 us | 1.29% | 678.3 ± 13.5 us | 1.99% | 370.22 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/262144/1` | 314.7 ± 2.1 us | 314.1 us | 0.66% | 316.0 ± 3.7 us | 1.18% | 794.69 MiB/s | - | quoted |
| `BM_CSV_Scalar_Parse/2097152/0` | 5.439 ± 0.022 ms | 5.433 ms | 0.41% | 5.473 ± 0.045 ms | 0.81% | 367.71 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/2097152/1` | 2.524 ± 0.015 ms | 2.515 ms | 0.60% | 2.543 ± 0.053 ms | 2.08% | 792.53 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/262144/0` | 404.7 ± 3.4 us | 403.5 us | 0.85% | 405.5 ± 3.6 us | 0.89% | 617.82 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/262144/1` | 243.8 ± 2.5 us | 244.0 us | 1.01% | 244.3 ± 2.7 us | 1.10% | 1.00 GiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/2097152/0` | 3.224 ± 0.010 ms | 3.223 ms | 0.30% | 3.243 ± 0.031 ms | 0.97% | 620.34 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/2097152/1` | 1.947 ± 0.021 ms | 1.942 ms | 1.06% | 1.983 ± 0.092 ms | 4.64% | 1.00 GiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/262144/0` | 75.74 ± 0.40 us | 75.73 us | 0.53% | 75.86 ± 0.48 us | 0.64% | 3.22 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/262144/1` | 41.01 ± 0.31 us | 40.85 us | 0.76% | 41.41 ± 0.55 us | 1.32% | 5.95 GiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/2097152/0` | 625.2 ± 2.7 us | 625.7 us | 0.43% | 632.6 ± 10.7 us | 1.70% | 3.12 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/2097152/1` | 324.9 ± 2.7 us | 324.1 us | 0.83% | 326.7 ± 5.8 us | 1.79% | 6.01 GiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 14.04 ± 29.97 ms | 0.641 ms | 213.51% | 14.64 ± 31.32 ms | 213.92% | 316.36 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 619.7 ± 3.4 us | 619.0 us | 0.55% | 621.8 ± 7.1 us | 1.14% | 403.44 MiB/s | - | numeric_nul_fallback |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 523.1 ± 1.1 us | 522.5 us | 0.21% | 524.7 ± 1.5 us | 0.28% | 478.10 MiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 519.0 ± 1.5 us | 519.4 us | 0.28% | 520.2 ± 2.6 us | 0.50% | 481.87 MiB/s | - | quoted_nul_fallback |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.061 ± 0.063 ms | 5.040 ms | 1.24% | 5.074 ± 0.068 ms | 1.35% | 395.23 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.636 ± 0.036 ms | 3.622 ms | 0.98% | 3.640 ± 0.036 ms | 0.99% | 550.16 MiB/s | - | quoted |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.560 ± 0.021 ms | 1.554 ms | 1.33% | 1.709 ± 0.059 ms | 3.48% | 160.32 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/262144/1` | 974.0 ± 5.0 us | 972.1 us | 0.51% | 1.087 ± 0.007 ms | 0.65% | 256.75 MiB/s | - | quoted_typed |
| `BM_CSV_Arrow_TableReader/2097152/0` | 11.26 ± 0.11 ms | 11.25 ms | 0.99% | 11.41 ± 0.13 ms | 1.11% | 177.63 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.299 ± 0.048 ms | 6.308 ms | 0.76% | 6.438 ± 0.063 ms | 0.97% | 317.56 MiB/s | - | quoted_typed |
| `BM_UTF8_Validate_ScalarDFA/4096/0` | 1,607.5 ± 9.1 ns | 1,604.6 ns | 0.57% | 1,610.1 ± 9.2 ns | 0.57% | 2.37 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/65536/0` | 25.37 ± 0.17 us | 25.29 us | 0.69% | 25.41 ± 0.18 us | 0.72% | 2.41 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/1048576/0` | 411.4 ± 2.3 us | 410.0 us | 0.57% | 412.2 ± 2.6 us | 0.62% | 2.37 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/4096/1` | 4,535.0 ± 160.0 ns | 4,476.5 ns | 3.53% | 4,549.1 ± 174.7 ns | 3.84% | 862.17 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/65536/1` | 71.07 ± 0.29 us | 71.05 us | 0.41% | 71.09 ± 0.29 us | 0.41% | 879.42 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/1048576/1` | 1.162 ± 0.023 ms | 1.156 ms | 2.00% | 1.171 ± 0.037 ms | 3.16% | 861.08 MiB/s | - | multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/0` | 215.7 ± 0.3 ns | 215.7 ns | 0.12% | 215.9 ± 0.3 ns | 0.12% | 17.68 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/0` | 3,318.5 ± 7.0 ns | 3,317.9 ns | 0.21% | 3,318.6 ± 7.0 ns | 0.21% | 18.39 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/0` | 55.57 ± 0.15 us | 55.56 us | 0.26% | 55.62 ± 0.17 us | 0.31% | 17.57 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/1` | 6,038.8 ± 13.8 ns | 6,033.3 ns | 0.23% | 6,042.0 ± 15.4 ns | 0.25% | 646.86 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/1` | 96.87 ± 0.18 us | 96.87 us | 0.19% | 96.92 ± 0.25 us | 0.25% | 645.22 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/1` | 1.563 ± 0.006 ms | 1.562 ms | 0.41% | 1.567 ± 0.011 ms | 0.71% | 639.69 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/0` | 65.35 ± 0.23 ns | 65.34 ns | 0.35% | 65.47 ± 0.28 ns | 0.43% | 58.37 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/0` | 1,000.6 ± 2.6 ns | 1,000.2 ns | 0.26% | 1,003.0 ± 3.7 ns | 0.37% | 61.00 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/0` | 24.80 ± 0.09 us | 24.83 us | 0.37% | 24.88 ± 0.15 us | 0.59% | 39.38 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/1` | 441.5 ± 4.9 ns | 442.0 ns | 1.10% | 443.2 ± 5.2 ns | 1.18% | 8.64 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/1` | 8,300.0 ± 105.6 ns | 8,285.0 ns | 1.27% | 8,349.6 ± 185.8 ns | 2.23% | 7.35 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/1` | 121.9 ± 4.9 us | 119.9 us | 4.06% | 136.4 ± 14.4 us | 10.55% | 8.02 GiB/s | - | haswell/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/0` | 30.82 ± 0.09 us | 30.80 us | 0.29% | 30.91 ± 0.11 us | 0.37% | 1.98 GiB/s | - | fallback/ascii |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/1` | 139.3 ± 5.8 us | 136.4 us | 4.18% | 139.9 ± 6.2 us | 4.40% | 449.40 MiB/s | - | fallback/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/0` | 4,424.8 ± 13.5 ns | 4,419.7 ns | 0.31% | 4,440.6 ± 35.8 ns | 0.81% | 13.79 GiB/s | - | haswell/ascii |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/1` | 72.55 ± 0.17 us | 72.48 us | 0.24% | 72.80 ± 0.52 us | 0.72% | 861.48 MiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Arrow/4096/0` | 410.8 ± 0.7 ns | 410.4 ns | 0.17% | 412.4 ± 1.4 ns | 0.35% | 9.29 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,407.3 ± 61.8 ns | 6,403.3 ns | 0.96% | 6,432.2 ± 73.7 ns | 1.15% | 9.53 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/1048576/0` | 105.7 ± 2.7 us | 104.6 us | 2.57% | 109.0 ± 6.5 us | 5.96% | 9.25 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,137.3 ± 42.0 ns | 3,120.5 ns | 1.34% | 3,157.5 ± 62.0 ns | 1.96% | 1.22 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/65536/1` | 51.20 ± 2.32 us | 50.23 us | 4.53% | 51.32 ± 2.53 us | 4.93% | 1.19 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/1048576/1` | 810.4 ± 5.2 us | 807.4 us | 0.64% | 813.1 ± 6.9 us | 0.84% | 1.21 GiB/s | - | arrow/multilingual |
| `BM_Base64_Encode_Scalar/4096` | 4,237.4 ± 6.1 ns | 4,234.8 ns | 0.14% | 4,245.9 ± 14.2 ns | 0.34% | 921.85 MiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/65536` | 67.44 ± 0.11 us | 67.38 us | 0.16% | 67.59 ± 0.20 us | 0.30% | 926.72 MiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/1048576` | 1.097 ± 0.005 ms | 1.098 ms | 0.48% | 1.103 ± 0.010 ms | 0.91% | 911.61 MiB/s | - | scalar |
| `BM_Base64_Encode_Simdutf_Fallback/4096` | 1,871.9 ± 3.2 ns | 1,871.7 ns | 0.17% | 1,873.8 ± 2.2 ns | 0.12% | 2.04 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/65536` | 30.28 ± 0.88 us | 29.76 us | 2.91% | 30.38 ± 0.94 us | 3.09% | 2.02 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/1048576` | 481.1 ± 1.9 us | 481.3 us | 0.39% | 484.6 ± 6.9 us | 1.42% | 2.03 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_SIMD/4096` | 345.4 ± 1.4 ns | 344.7 ns | 0.40% | 346.3 ± 1.5 ns | 0.44% | 11.05 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/65536` | 5,679.1 ± 14.2 ns | 5,673.8 ns | 0.25% | 5,682.4 ± 12.7 ns | 0.22% | 10.75 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/1048576` | 113.4 ± 0.5 us | 113.5 us | 0.41% | 113.5 ± 0.4 us | 0.37% | 8.61 GiB/s | - | haswell |
| `BM_Base64_Decode_Scalar/4096` | 4,789.6 ± 51.3 ns | 4,783.0 ns | 1.07% | 4,868.0 ± 139.0 ns | 2.85% | 1.06 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/65536` | 76.02 ± 0.10 us | 75.99 us | 0.13% | 76.15 ± 0.24 us | 0.32% | 1.07 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/1048576` | 1.233 ± 0.005 ms | 1.233 ms | 0.40% | 1.235 ± 0.005 ms | 0.39% | 1.06 GiB/s | - | scalar |
| `BM_Base64_Decode_Simdutf_Fallback/4096` | 2,219.4 ± 18.0 ns | 2,218.6 ns | 0.81% | 2,255.4 ± 33.7 ns | 1.49% | 2.29 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/65536` | 35.44 ± 0.39 us | 35.27 us | 1.11% | 36.89 ± 0.92 us | 2.49% | 2.30 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/1048576` | 573.9 ± 2.9 us | 573.4 us | 0.51% | 574.6 ± 3.6 us | 0.62% | 2.27 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_SIMD/4096` | 492.0 ± 3.3 ns | 491.0 ns | 0.66% | 492.7 ± 2.9 ns | 0.59% | 10.34 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/65536` | 7,216.2 ± 65.2 ns | 7,212.3 ns | 0.90% | 7,281.5 ± 157.8 ns | 2.17% | 11.28 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/1048576` | 125.9 ± 0.7 us | 125.6 us | 0.56% | 126.0 ± 0.7 us | 0.52% | 10.35 GiB/s | - | haswell |

### `bench_hash_libs` (162 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashLib_CRC32C_HW/16` | 6.538 ± 0.128 ns | 6.460 ns | 1.95% | 6.603 ± 0.109 ns | 1.65% | 2.28 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/64` | 7.479 ± 0.199 ns | 7.414 ns | 2.66% | 7.628 ± 0.339 ns | 4.45% | 7.97 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/256` | 13.98 ± 0.23 ns | 13.87 ns | 1.67% | 14.50 ± 0.98 ns | 6.73% | 17.06 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1024` | 50.89 ± 0.87 ns | 50.61 ns | 1.71% | 52.21 ± 2.72 ns | 5.21% | 18.74 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/4096` | 200.6 ± 0.5 ns | 200.5 ns | 0.26% | 202.2 ± 2.1 ns | 1.02% | 19.01 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/65536` | 3,180.4 ± 15.7 ns | 3,173.1 ns | 0.49% | 3,205.2 ± 35.8 ns | 1.12% | 19.19 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1048576` | 51.76 ± 0.10 us | 51.76 us | 0.19% | 51.85 ± 0.21 us | 0.41% | 18.87 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_XXH32/16` | 9.120 ± 0.309 ns | 8.948 ns | 3.39% | 9.409 ± 0.456 ns | 4.84% | 1.64 GiB/s | - | scalar |
| `BM_HashLib_XXH32/64` | 16.23 ± 0.15 ns | 16.19 ns | 0.92% | 16.31 ± 0.23 ns | 1.42% | 3.67 GiB/s | - | scalar |
| `BM_HashLib_XXH32/256` | 50.75 ± 0.11 ns | 50.70 ns | 0.21% | 50.82 ± 0.16 ns | 0.31% | 4.70 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1024` | 198.4 ± 0.4 ns | 198.4 ns | 0.19% | 198.8 ± 0.4 ns | 0.20% | 4.81 GiB/s | - | scalar |
| `BM_HashLib_XXH32/4096` | 799.8 ± 6.3 ns | 797.5 ns | 0.79% | 803.5 ± 12.4 ns | 1.54% | 4.77 GiB/s | - | scalar |
| `BM_HashLib_XXH32/65536` | 12.64 ± 0.05 us | 12.62 us | 0.41% | 12.68 ± 0.07 us | 0.58% | 4.83 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1048576` | 205.1 ± 1.0 us | 204.7 us | 0.49% | 205.3 ± 0.9 us | 0.44% | 4.76 GiB/s | - | scalar |
| `BM_HashLib_XXH64/16` | 9.718 ± 0.046 ns | 9.709 ns | 0.47% | 9.752 ± 0.081 ns | 0.83% | 1.53 GiB/s | - | scalar |
| `BM_HashLib_XXH64/64` | 16.29 ± 0.18 ns | 16.21 ns | 1.11% | 16.31 ± 0.19 ns | 1.17% | 3.66 GiB/s | - | scalar |
| `BM_HashLib_XXH64/256` | 34.14 ± 0.19 ns | 34.10 ns | 0.56% | 34.39 ± 0.59 ns | 1.73% | 6.98 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1024` | 106.2 ± 0.8 ns | 106.1 ns | 0.75% | 106.7 ± 1.3 ns | 1.23% | 8.98 GiB/s | - | scalar |
| `BM_HashLib_XXH64/4096` | 408.7 ± 0.8 ns | 408.8 ns | 0.20% | 409.2 ± 0.9 ns | 0.21% | 9.33 GiB/s | - | scalar |
| `BM_HashLib_XXH64/65536` | 6,346.9 ± 14.8 ns | 6,343.0 ns | 0.23% | 6,368.4 ± 36.5 ns | 0.57% | 9.62 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1048576` | 102.9 ± 0.3 us | 102.9 us | 0.27% | 103.0 ± 0.3 us | 0.27% | 9.49 GiB/s | - | scalar |
| `BM_HashLib_XXH3_64_Scalar/16` | 3.874 ± 0.011 ns | 3.877 ns | 0.28% | 3.903 ± 0.021 ns | 0.55% | 3.85 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/64` | 9.753 ± 0.083 ns | 9.751 ns | 0.85% | 9.849 ± 0.128 ns | 1.30% | 6.11 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/256` | 46.82 ± 0.19 ns | 46.79 ns | 0.41% | 46.90 ± 0.25 ns | 0.54% | 5.09 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1024` | 136.3 ± 1.2 ns | 136.5 ns | 0.87% | 138.3 ± 2.8 ns | 2.01% | 7.00 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/4096` | 515.1 ± 0.9 ns | 514.8 ns | 0.17% | 515.6 ± 0.7 ns | 0.14% | 7.41 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/65536` | 8,177.0 ± 47.0 ns | 8,191.9 ns | 0.57% | 8,184.1 ± 42.5 ns | 0.52% | 7.46 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1048576` | 132.5 ± 1.1 us | 132.3 us | 0.81% | 132.7 ± 0.9 us | 0.71% | 7.37 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_SSE2/16` | 4.997 ± 0.011 ns | 4.995 ns | 0.21% | 5.000 ± 0.011 ns | 0.23% | 2.98 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/64` | 10.41 ± 0.03 ns | 10.40 ns | 0.32% | 10.42 ± 0.03 ns | 0.32% | 5.73 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/256` | 31.71 ± 0.19 ns | 31.77 ns | 0.59% | 31.79 ± 0.18 ns | 0.57% | 7.52 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1024` | 88.87 ± 0.23 ns | 88.75 ns | 0.26% | 88.95 ± 0.25 ns | 0.28% | 10.73 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/4096` | 338.4 ± 6.1 ns | 340.4 ns | 1.81% | 338.6 ± 6.3 ns | 1.86% | 11.28 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/65536` | 5,435.5 ± 50.6 ns | 5,443.8 ns | 0.93% | 5,448.7 ± 54.0 ns | 0.99% | 11.23 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1048576` | 88.00 ± 0.58 us | 87.62 us | 0.66% | 88.13 ± 0.58 us | 0.66% | 11.10 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_AVX2/16` | 5.020 ± 0.026 ns | 5.003 ns | 0.52% | 5.023 ± 0.024 ns | 0.47% | 2.97 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/64` | 9.312 ± 0.024 ns | 9.318 ns | 0.26% | 9.319 ± 0.029 ns | 0.32% | 6.40 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/256` | 19.05 ± 0.12 ns | 19.00 ns | 0.62% | 19.08 ± 0.14 ns | 0.72% | 12.52 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1024` | 46.22 ± 1.12 ns | 46.38 ns | 2.42% | 46.25 ± 1.06 ns | 2.30% | 20.64 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/4096` | 163.4 ± 7.1 ns | 160.7 ns | 4.34% | 165.8 ± 8.0 ns | 4.84% | 23.38 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/65536` | 2,620.6 ± 116.3 ns | 2,567.0 ns | 4.44% | 2,625.6 ± 117.2 ns | 4.46% | 23.33 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1048576` | 46.15 ± 0.99 us | 46.66 us | 2.14% | 46.15 ± 0.98 us | 2.13% | 21.17 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_Scalar/256` | 49.56 ± 0.30 ns | 49.54 ns | 0.61% | 49.64 ± 0.33 ns | 0.66% | 4.81 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/4096` | 522.7 ± 2.2 ns | 523.1 ns | 0.42% | 523.7 ± 2.4 ns | 0.45% | 7.30 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/65536` | 8,175.4 ± 63.3 ns | 8,171.6 ns | 0.77% | 8,188.2 ± 64.6 ns | 0.79% | 7.47 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/1048576` | 131.9 ± 0.9 us | 132.1 us | 0.67% | 132.0 ± 0.9 us | 0.67% | 7.40 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_AVX2/256` | 29.01 ± 0.31 ns | 28.92 ns | 1.06% | 29.02 ± 0.30 ns | 1.03% | 8.22 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/4096` | 165.4 ± 3.5 ns | 164.4 ns | 2.09% | 166.8 ± 6.1 ns | 3.68% | 23.07 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/65536` | 2,586.1 ± 84.5 ns | 2,540.3 ns | 3.27% | 2,592.5 ± 87.1 ns | 3.36% | 23.62 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/1048576` | 45.16 ± 1.92 us | 46.47 us | 4.25% | 45.37 ± 2.09 us | 4.61% | 21.66 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_SipHash24_Scalar/16` | 27.21 ± 0.14 ns | 27.17 ns | 0.50% | 27.54 ± 0.52 ns | 1.91% | 560.81 MiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/64` | 53.36 ± 0.46 ns | 53.37 ns | 0.86% | 53.54 ± 0.72 ns | 1.35% | 1.12 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/256` | 157.7 ± 0.5 ns | 157.9 ns | 0.31% | 157.9 ± 0.5 ns | 0.29% | 1.51 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1024` | 579.6 ± 3.0 ns | 578.5 ns | 0.53% | 580.4 ± 3.5 ns | 0.60% | 1.65 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/4096` | 2,271.1 ± 19.9 ns | 2,278.2 ns | 0.88% | 2,282.3 ± 33.0 ns | 1.45% | 1.68 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/65536` | 35.89 ± 0.21 us | 35.82 us | 0.58% | 35.94 ± 0.23 us | 0.64% | 1.70 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1048576` | 577.3 ± 2.7 us | 577.8 us | 0.47% | 578.2 ± 2.8 us | 0.49% | 1.69 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_HighwayHash64_Portable/16` | 199.9 ± 0.6 ns | 200.0 ns | 0.31% | 200.0 ± 0.6 ns | 0.31% | 76.35 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/64` | 220.8 ± 1.3 ns | 220.9 ns | 0.61% | 221.1 ± 1.7 ns | 0.76% | 276.43 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/256` | 412.1 ± 1.3 ns | 411.5 ns | 0.31% | 412.9 ± 2.2 ns | 0.54% | 592.50 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1024` | 1,195.0 ± 4.7 ns | 1,195.6 ns | 0.39% | 1,197.6 ± 3.8 ns | 0.32% | 817.24 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/4096` | 4,284.8 ± 15.3 ns | 4,289.7 ns | 0.36% | 4,290.9 ± 16.7 ns | 0.39% | 911.66 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/65536` | 66.14 ± 0.28 us | 66.08 us | 0.42% | 66.21 ± 0.27 us | 0.40% | 945.01 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1048576` | 1.065 ± 0.005 ms | 1.063 ms | 0.44% | 1.068 ± 0.006 ms | 0.53% | 939.41 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_SSE41/16` | 24.00 ± 0.45 ns | 23.78 ns | 1.88% | 24.06 ± 0.49 ns | 2.04% | 635.92 MiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/64` | 27.01 ± 0.20 ns | 27.02 ns | 0.75% | 27.06 ± 0.20 ns | 0.74% | 2.21 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/256` | 56.30 ± 0.20 ns | 56.41 ns | 0.36% | 56.43 ± 0.29 ns | 0.51% | 4.23 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1024` | 176.6 ± 1.2 ns | 176.6 ns | 0.66% | 177.3 ± 1.8 ns | 1.00% | 5.40 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/4096` | 661.1 ± 4.0 ns | 660.2 ns | 0.60% | 698.3 ± 75.4 ns | 10.80% | 5.77 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/65536` | 10.28 ± 0.05 us | 10.27 us | 0.51% | 10.39 ± 0.12 us | 1.12% | 5.94 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1048576` | 168.4 ± 1.6 us | 168.5 us | 0.93% | 171.4 ± 3.3 us | 1.95% | 5.80 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_AVX2/16` | 18.77 ± 0.11 ns | 18.79 ns | 0.58% | 18.99 ± 0.20 ns | 1.07% | 813.14 MiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/64` | 20.16 ± 0.11 ns | 20.12 ns | 0.54% | 20.51 ± 0.27 ns | 1.33% | 2.96 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/256` | 41.39 ± 0.68 ns | 41.05 ns | 1.64% | 42.32 ± 1.38 ns | 3.27% | 5.76 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1024` | 126.9 ± 0.8 ns | 126.4 ns | 0.63% | 127.4 ± 1.6 ns | 1.22% | 7.51 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/4096` | 470.5 ± 2.9 ns | 469.9 ns | 0.61% | 470.8 ± 2.8 ns | 0.59% | 8.11 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/65536` | 7,310.6 ± 17.2 ns | 7,314.0 ns | 0.24% | 7,338.9 ± 52.8 ns | 0.72% | 8.35 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1048576` | 119.4 ± 0.7 us | 119.4 us | 0.55% | 120.5 ± 1.3 us | 1.09% | 8.18 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_Portable/256` | 582.3 ± 4.3 ns | 582.5 ns | 0.73% | 583.6 ± 4.2 ns | 0.72% | 419.28 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/4096` | 4,566.8 ± 52.0 ns | 4,556.8 ns | 1.14% | 4,586.8 ± 77.9 ns | 1.70% | 855.45 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/65536` | 69.31 ± 2.02 us | 68.51 us | 2.92% | 69.58 ± 2.08 us | 2.99% | 902.33 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/1048576` | 1.092 ± 0.006 ms | 1.091 ms | 0.57% | 1.099 ± 0.009 ms | 0.85% | 915.99 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_AVX2/256` | 67.91 ± 0.28 ns | 67.93 ns | 0.41% | 68.31 ± 0.53 ns | 0.78% | 3.51 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/4096` | 478.9 ± 2.8 ns | 478.4 ns | 0.58% | 481.5 ± 4.8 ns | 0.99% | 7.97 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/65536` | 7,032.1 ± 30.7 ns | 7,019.4 ns | 0.44% | 7,053.8 ± 28.4 ns | 0.40% | 8.68 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/1048576` | 114.6 ± 1.4 us | 114.1 us | 1.19% | 115.2 ± 1.6 us | 1.35% | 8.52 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_Dispatch/64` | 21.73 ± 0.11 ns | 21.71 ns | 0.49% | 21.77 ± 0.17 ns | 0.78% | 2.74 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/4096` | 454.0 ± 1.1 ns | 454.2 ns | 0.24% | 460.6 ± 8.0 ns | 1.74% | 8.40 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/65536` | 7,059.2 ± 5.7 ns | 7,060.7 ns | 0.08% | 7,068.7 ± 11.7 ns | 0.17% | 8.65 GiB/s | - | runtime_dispatch |
| `BM_HashLib_Arrow_ComputeStringHash/16` | 1.161 ± 0.005 ns | 1.161 ns | 0.42% | 1.166 ± 0.007 ns | 0.59% | 12.83 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/64` | 8.887 ± 0.019 ns | 8.895 ns | 0.22% | 8.921 ± 0.043 ns | 0.48% | 6.71 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/256` | 21.07 ± 0.12 ns | 21.05 ns | 0.55% | 21.12 ± 0.12 ns | 0.58% | 11.32 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1024` | 50.97 ± 1.82 ns | 50.84 ns | 3.56% | 51.40 ± 1.80 ns | 3.50% | 18.73 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/4096` | 175.6 ± 7.3 ns | 179.2 ns | 4.14% | 176.7 ± 7.1 ns | 4.00% | 21.76 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/65536` | 2,782.5 ± 113.6 ns | 2,743.5 ns | 4.08% | 2,826.9 ± 140.4 ns | 4.97% | 21.96 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1048576` | 45.97 ± 1.20 us | 45.91 us | 2.60% | 46.19 ± 1.21 us | 2.63% | 21.25 GiB/s | - | arrow_util_hashing |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/8` | 44.41 ± 0.79 us | 44.79 us | 1.77% | 45.60 ± 1.18 us | 2.58% | 11.00 GiB/s | 1.48 G/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 436.8 ± 6.3 us | 435.0 us | 1.45% | 458.5 ± 40.6 us | 8.85% | 2.24 GiB/s | 150.05 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/24` | 717.6 ± 1.8 us | 717.0 us | 0.25% | 718.9 ± 2.1 us | 0.30% | 2.04 GiB/s | 91.33 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/32` | 720.2 ± 4.3 us | 718.3 us | 0.60% | 721.3 ± 4.5 us | 0.62% | 2.71 GiB/s | 91.00 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/64` | 1.001 ± 0.006 ms | 1.001 ms | 0.62% | 1.018 ± 0.023 ms | 2.25% | 3.90 GiB/s | 65.49 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/512` | 8.185 ± 0.293 ms | 8.179 ms | 3.58% | 8.306 ± 0.392 ms | 4.73% | 3.82 GiB/s | 8.02 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/8` | 42.72 ± 0.12 us | 42.68 us | 0.29% | 42.79 ± 0.24 us | 0.56% | 11.43 GiB/s | 1.53 G/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 173.1 ± 1.9 us | 173.7 us | 1.10% | 173.3 ± 1.8 us | 1.06% | 5.64 GiB/s | 378.62 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/24` | 261.0 ± 9.3 us | 256.9 us | 3.58% | 261.3 ± 9.3 us | 3.55% | 5.62 GiB/s | 251.36 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/32` | 262.0 ± 5.6 us | 261.9 us | 2.16% | 262.5 ± 5.5 us | 2.11% | 7.46 GiB/s | 250.24 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 452.3 ± 2.2 us | 452.5 us | 0.48% | 453.1 ± 2.8 us | 0.62% | 8.64 GiB/s | 144.89 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/512` | 6.459 ± 0.184 ms | 6.458 ms | 2.85% | 6.464 ± 0.188 ms | 2.90% | 4.84 GiB/s | 10.15 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/8` | 68.46 ± 0.42 us | 68.24 us | 0.61% | 69.00 ± 1.36 us | 1.98% | 7.13 GiB/s | 957.34 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/16` | 745.4 ± 1.4 us | 745.0 us | 0.19% | 749.0 ± 5.8 us | 0.77% | 1.31 GiB/s | 87.92 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/24` | 751.3 ± 4.5 us | 749.7 us | 0.60% | 756.5 ± 8.9 us | 1.17% | 1.95 GiB/s | 87.23 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/32` | 746.3 ± 1.0 us | 746.2 us | 0.13% | 747.2 ± 1.7 us | 0.23% | 2.62 GiB/s | 87.82 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/64` | 1.030 ± 0.002 ms | 1.030 ms | 0.19% | 1.031 ± 0.002 ms | 0.20% | 3.79 GiB/s | 63.62 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/512` | 6.167 ± 0.255 ms | 6.163 ms | 4.13% | 6.244 ± 0.310 ms | 4.96% | 5.07 GiB/s | 10.64 M/s | scalar_only |
| `BM_BatchFixed_XXH3_64_Scalar/8` | 158.9 ± 1.6 us | 158.9 us | 1.00% | 161.8 ± 3.5 us | 2.15% | 3.07 GiB/s | 412.40 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/16` | 155.6 ± 0.6 us | 155.9 us | 0.36% | 157.9 ± 3.0 us | 1.90% | 6.28 GiB/s | 421.20 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/24` | 223.7 ± 2.1 us | 224.5 us | 0.96% | 228.1 ± 6.1 us | 2.65% | 6.55 GiB/s | 293.02 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/32` | 194.8 ± 0.5 us | 194.5 us | 0.26% | 196.6 ± 2.2 us | 1.12% | 10.03 GiB/s | 336.44 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/64` | 407.5 ± 11.4 us | 401.3 us | 2.81% | 408.5 ± 11.7 us | 2.86% | 9.59 GiB/s | 160.94 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/512` | 6.513 ± 0.063 ms | 6.504 ms | 0.97% | 6.559 ± 0.135 ms | 2.06% | 4.80 GiB/s | 10.06 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_AVX2/8` | 306.8 ± 0.5 us | 306.8 us | 0.18% | 312.6 ± 8.6 us | 2.74% | 1.59 GiB/s | 213.61 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/16` | 309.2 ± 1.4 us | 308.9 us | 0.45% | 310.2 ± 2.3 us | 0.73% | 3.16 GiB/s | 211.93 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/24` | 400.3 ± 1.1 us | 399.8 us | 0.27% | 400.6 ± 1.7 us | 0.42% | 3.66 GiB/s | 163.73 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/32` | 406.6 ± 3.7 us | 407.6 us | 0.90% | 406.8 ± 3.7 us | 0.92% | 4.80 GiB/s | 161.21 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/64` | 574.1 ± 4.3 us | 573.9 us | 0.75% | 574.1 ± 4.3 us | 0.75% | 6.80 GiB/s | 114.17 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/512` | 4.163 ± 0.195 ms | 4.173 ms | 4.68% | 4.167 ± 0.194 ms | 4.67% | 7.52 GiB/s | 15.77 M/s | XXH_AVX2 |
| `BM_BatchFixed_HighwayHash64_Portable/8` | 13.29 ± 0.13 ms | 13.31 ms | 0.97% | 13.53 ± 0.44 ms | 3.24% | 37.61 MiB/s | 4.93 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/16` | 13.50 ± 0.36 ms | 13.29 ms | 2.68% | 13.85 ± 0.33 ms | 2.35% | 74.14 MiB/s | 4.86 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/24` | 13.33 ± 0.24 ms | 13.26 ms | 1.78% | 13.36 ± 0.26 ms | 1.91% | 112.54 MiB/s | 4.92 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/32` | 12.61 ± 0.18 ms | 12.52 ms | 1.42% | 12.64 ± 0.22 ms | 1.72% | 158.65 MiB/s | 5.20 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/64` | 14.74 ± 0.02 ms | 14.74 ms | 0.13% | 14.76 ± 0.02 ms | 0.15% | 271.32 MiB/s | 4.45 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/512` | 45.99 ± 1.61 ms | 44.99 ms | 3.50% | 46.19 ± 1.61 ms | 3.49% | 696.40 MiB/s | 1.43 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_AVX2/8` | 1.234 ± 0.013 ms | 1.234 ms | 1.06% | 1.236 ± 0.013 ms | 1.06% | 405.34 MiB/s | 53.13 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/16` | 1.273 ± 0.017 ms | 1.282 ms | 1.35% | 1.279 ± 0.013 ms | 1.01% | 785.68 MiB/s | 51.49 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/24` | 1.285 ± 0.017 ms | 1.292 ms | 1.29% | 1.289 ± 0.019 ms | 1.47% | 1.14 GiB/s | 51.00 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/32` | 1.081 ± 0.004 ms | 1.080 ms | 0.32% | 1.081 ± 0.004 ms | 0.37% | 1.81 GiB/s | 60.65 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/64` | 1.341 ± 0.005 ms | 1.340 ms | 0.37% | 1.342 ± 0.006 ms | 0.43% | 2.91 GiB/s | 48.86 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/512` | 6.818 ± 0.114 ms | 6.800 ms | 1.67% | 6.854 ± 0.147 ms | 2.14% | 4.58 GiB/s | 9.61 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/8/32` | 1.409 ± 0.007 ms | 1.408 ms | 0.47% | 1.434 ± 0.032 ms | 2.20% | 886.93 MiB/s | 46.52 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/32/96` | 2.051 ± 0.004 ms | 2.051 ms | 0.18% | 2.052 ± 0.005 ms | 0.23% | 1.90 GiB/s | 31.95 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.505 ± 0.036 ms | 3.504 ms | 1.01% | 3.508 ± 0.041 ms | 1.15% | 2.79 GiB/s | 18.70 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/8/32` | 690.1 ± 4.3 us | 689.4 us | 0.62% | 692.1 ± 7.4 us | 1.06% | 1.77 GiB/s | 94.97 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/32/96` | 1.096 ± 0.006 ms | 1.096 ms | 0.51% | 1.098 ± 0.008 ms | 0.71% | 3.56 GiB/s | 59.80 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/64/256` | 2.252 ± 0.010 ms | 2.249 ms | 0.47% | 2.253 ± 0.010 ms | 0.45% | 4.33 GiB/s | 29.10 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/8/32` | 1.729 ± 0.010 ms | 1.725 ms | 0.60% | 1.731 ± 0.012 ms | 0.71% | 722.48 MiB/s | 37.90 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/32/96` | 2.356 ± 0.015 ms | 2.351 ms | 0.62% | 2.360 ± 0.016 ms | 0.67% | 1.66 GiB/s | 27.81 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/64/256` | 3.242 ± 0.021 ms | 3.241 ms | 0.65% | 3.245 ± 0.019 ms | 0.60% | 3.01 GiB/s | 20.21 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_ComputeStringHash/8/32` | 717.9 ± 1.9 us | 717.4 us | 0.26% | 718.6 ± 1.9 us | 0.26% | 1.70 GiB/s | 91.29 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/32/96` | 1.149 ± 0.004 ms | 1.149 ms | 0.33% | 1.150 ± 0.004 ms | 0.39% | 3.40 GiB/s | 57.05 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/64/256` | 2.268 ± 0.013 ms | 2.267 ms | 0.59% | 2.271 ± 0.011 ms | 0.50% | 4.30 GiB/s | 28.90 M/s | arrow_util |
| `BM_BatchVarLen_XXH3_64_Scalar/8/32` | 596.9 ± 3.4 us | 598.7 us | 0.57% | 603.3 ± 9.8 us | 1.62% | 2.04 GiB/s | 109.79 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/32/96` | 1.052 ± 0.004 ms | 1.052 ms | 0.39% | 1.079 ± 0.007 ms | 0.61% | 3.71 GiB/s | 62.28 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/64/256` | 2.362 ± 0.014 ms | 2.361 ms | 0.60% | 2.422 ± 0.021 ms | 0.85% | 4.13 GiB/s | 27.75 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_AVX2/8/32` | 641.6 ± 5.4 us | 639.4 us | 0.85% | 648.1 ± 15.1 us | 2.33% | 1.90 GiB/s | 102.15 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/32/96` | 1.014 ± 0.002 ms | 1.014 ms | 0.19% | 1.015 ± 0.003 ms | 0.26% | 3.85 GiB/s | 64.64 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/64/256` | 2.079 ± 0.020 ms | 2.087 ms | 0.98% | 2.090 ± 0.029 ms | 1.41% | 4.69 GiB/s | 31.52 M/s | XXH_AVX2 |
| `BM_BatchVarLen_HighwayHash64_Portable/8/32` | 13.76 ± 0.05 ms | 13.77 ms | 0.35% | 13.78 ± 0.07 ms | 0.54% | 90.79 MiB/s | 4.76 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/32/96` | 18.37 ± 0.11 ms | 18.35 ms | 0.62% | 18.38 ± 0.11 ms | 0.59% | 217.66 MiB/s | 3.57 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/64/256` | 25.82 ± 0.19 ms | 25.85 ms | 0.75% | 25.87 ± 0.21 ms | 0.83% | 387.15 MiB/s | 2.54 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_AVX2/8/32` | 1.568 ± 0.003 ms | 1.569 ms | 0.18% | 1.570 ± 0.003 ms | 0.20% | 796.69 MiB/s | 41.79 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/32/96` | 2.055 ± 0.007 ms | 2.052 ms | 0.32% | 2.056 ± 0.006 ms | 0.31% | 1.90 GiB/s | 31.90 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/64/256` | 2.867 ± 0.028 ms | 2.868 ms | 0.96% | 2.871 ± 0.029 ms | 1.01% | 3.40 GiB/s | 22.86 M/s | AVX2 |

### `bench_hash_aggregate` (18 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashAgg_ScalarStdMap/1000/0` | 15.37 ± 0.22 ms | 15.41 ms | 1.46% | 15.40 ± 0.23 ms | 1.52% | - | 65.07 M/s | - |
| `BM_HashAgg_ScalarStdMap/1000/1` | 15.98 ± 0.16 ms | 15.99 ms | 1.00% | 16.44 ± 0.68 ms | 4.14% | - | 62.58 M/s | - |
| `BM_HashAgg_ScalarStdMap/50000/1` | 50.15 ± 1.66 ms | 49.57 ms | 3.31% | 50.31 ± 1.61 ms | 3.19% | - | 19.96 M/s | - |
| `BM_HashAgg_ScalarStdMap/300000/1` | 305.4 ± 25.6 ms | 307.7 ms | 8.38% | 306.8 ± 26.4 ms | 8.62% | - | 3.29 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/0` | 2.493 ± 0.016 ms | 2.494 ms | 0.63% | 2.500 ± 0.011 ms | 0.45% | - | 401.11 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/1` | 16.00 ± 0.13 ms | 16.01 ms | 0.83% | 16.03 ± 0.10 ms | 0.65% | - | 62.49 M/s | - |
| `BM_HashAgg_ClickHouseStyle/50000/1` | 28.08 ± 0.64 ms | 28.18 ms | 2.28% | 28.13 ± 0.67 ms | 2.39% | - | 35.63 M/s | - |
| `BM_HashAgg_ClickHouseStyle/300000/1` | 76.08 ± 7.98 ms | 71.90 ms | 10.49% | 76.25 ± 8.04 ms | 10.54% | - | 13.26 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/0` | 9.209 ± 0.058 ms | 9.218 ms | 0.63% | 9.266 ± 0.060 ms | 0.65% | - | 108.59 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/1` | 9.254 ± 0.023 ms | 9.247 ms | 0.24% | 9.321 ± 0.051 ms | 0.55% | - | 108.07 M/s | - |
| `BM_HashAgg_DorisSwissStyle/50000/1` | 28.79 ± 0.17 ms | 28.81 ms | 0.60% | 29.52 ± 0.61 ms | 2.08% | - | 34.73 M/s | - |
| `BM_HashAgg_DorisSwissStyle/300000/1` | 64.77 ± 1.00 ms | 64.88 ms | 1.54% | 65.24 ± 1.33 ms | 2.03% | - | 15.44 M/s | - |
| `BM_ConditionalSum_Scalar/10` | 2.448 ± 0.019 ms | 2.451 ms | 0.78% | 2.502 ± 0.093 ms | 3.73% | - | 428.42 M/s | - |
| `BM_ConditionalSum_Scalar/50` | 5.796 ± 0.014 ms | 5.797 ms | 0.24% | 5.816 ± 0.038 ms | 0.65% | - | 180.92 M/s | - |
| `BM_ConditionalSum_Scalar/90` | 2.030 ± 0.006 ms | 2.027 ms | 0.31% | 2.036 ± 0.014 ms | 0.70% | - | 516.52 M/s | - |
| `BM_ConditionalSum_SIMD/10` | 263.0 ± 3.3 us | 262.7 us | 1.25% | 265.2 ± 5.6 us | 2.13% | - | 3.99 G/s | - |
| `BM_ConditionalSum_SIMD/50` | 260.0 ± 4.3 us | 259.2 us | 1.65% | 260.7 ± 4.9 us | 1.89% | - | 4.03 G/s | - |
| `BM_ConditionalSum_SIMD/90` | 275.9 ± 4.8 us | 277.3 us | 1.73% | 276.1 ± 4.6 us | 1.67% | - | 3.80 G/s | - |

### `bench_hash_join` (15 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashJoin_ScalarStdMap/1` | 72.72 ± 1.14 ms | 72.59 ms | 1.57% | 72.80 ± 1.11 ms | 1.52% | - | 13.75 M/s | - |
| `BM_HashJoin_ScalarStdMap/20` | 73.84 ± 0.52 ms | 73.83 ms | 0.71% | 73.98 ± 0.58 ms | 0.79% | - | 13.54 M/s | - |
| `BM_HashJoin_ScalarStdMap/100` | 73.69 ± 1.16 ms | 73.79 ms | 1.58% | 73.88 ± 1.20 ms | 1.63% | - | 13.57 M/s | - |
| `BM_HashJoin_Doris_NoBloom/1` | 17.74 ± 0.48 ms | 17.77 ms | 2.72% | 17.86 ± 0.70 ms | 3.91% | - | 56.42 M/s | - |
| `BM_HashJoin_Doris_NoBloom/20` | 21.25 ± 0.24 ms | 21.33 ms | 1.12% | 21.31 ± 0.29 ms | 1.36% | - | 47.07 M/s | - |
| `BM_HashJoin_Doris_NoBloom/100` | 25.94 ± 0.20 ms | 25.86 ms | 0.76% | 26.08 ± 0.32 ms | 1.23% | - | 38.55 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/1` | 6.059 ± 0.109 ms | 6.037 ms | 1.80% | 6.070 ± 0.110 ms | 1.82% | - | 165.10 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/20` | 11.21 ± 0.22 ms | 11.09 ms | 1.95% | 11.22 ± 0.21 ms | 1.89% | - | 89.25 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/100` | 29.93 ± 0.53 ms | 29.77 ms | 1.77% | 30.09 ± 0.85 ms | 2.81% | - | 33.42 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/1` | 9.588 ± 0.214 ms | 9.624 ms | 2.24% | 9.598 ± 0.222 ms | 2.31% | - | 104.34 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/20` | 13.34 ± 0.50 ms | 13.42 ms | 3.75% | 13.67 ± 0.94 ms | 6.87% | - | 75.02 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/100` | 25.55 ± 0.56 ms | 25.66 ms | 2.20% | 26.19 ± 1.36 ms | 5.21% | - | 39.16 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/1` | 6.952 ± 0.097 ms | 6.954 ms | 1.40% | 7.061 ± 0.280 ms | 3.97% | - | 143.87 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/20` | 11.60 ± 0.44 ms | 11.39 ms | 3.78% | 11.86 ± 0.86 ms | 7.25% | - | 86.30 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/100` | 29.63 ± 0.83 ms | 29.70 ms | 2.82% | 30.26 ± 2.11 ms | 6.99% | - | 33.77 M/s | - |

### `bench_agg_filter_bitmap` (258 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_AggNull_SumI64_Scalar/65536/0` | 51.07 ± 0.28 us | 50.97 us | 0.55% | 51.15 ± 0.39 us | 0.76% | 9.56 GiB/s | 1.28 G/s | null=0% |
| `BM_AggNull_SumI64_Scalar/65536/10` | 120.7 ± 0.2 us | 120.7 us | 0.13% | 120.7 ± 0.2 us | 0.14% | 4.05 GiB/s | 542.99 M/s | null=10% |
| `BM_AggNull_SumI64_Scalar/65536/50` | 354.3 ± 1.6 us | 354.2 us | 0.46% | 355.4 ± 2.5 us | 0.69% | 1.38 GiB/s | 184.99 M/s | null=50% |
| `BM_AggNull_SumI64_Scalar/1048576/0` | 845.0 ± 7.2 us | 843.8 us | 0.85% | 848.7 ± 9.8 us | 1.15% | 9.25 GiB/s | 1.24 G/s | null=0% |
| `BM_AggNull_SumI64_Scalar/1048576/10` | 2.058 ± 0.011 ms | 2.058 ms | 0.52% | 2.063 ± 0.020 ms | 0.97% | 3.80 GiB/s | 509.59 M/s | null=10% |
| `BM_AggNull_SumI64_Scalar/1048576/50` | 5.809 ± 0.054 ms | 5.813 ms | 0.94% | 5.878 ± 0.067 ms | 1.13% | 1.34 GiB/s | 180.51 M/s | null=50% |
| `BM_AggNull_SumI64_ClickHouse/65536/0` | 13.44 ± 0.15 us | 13.43 us | 1.15% | 13.61 ± 0.27 us | 2.01% | 36.33 GiB/s | 4.88 G/s | null=0% |
| `BM_AggNull_SumI64_ClickHouse/65536/10` | 13.46 ± 0.05 us | 13.48 us | 0.37% | 13.81 ± 0.55 us | 3.97% | 36.28 GiB/s | 4.87 G/s | null=10% |
| `BM_AggNull_SumI64_ClickHouse/65536/50` | 13.28 ± 0.09 us | 13.26 us | 0.66% | 13.29 ± 0.08 us | 0.63% | 36.77 GiB/s | 4.94 G/s | null=50% |
| `BM_AggNull_SumI64_ClickHouse/1048576/0` | 448.8 ± 2.9 us | 448.9 us | 0.65% | 449.9 ± 3.0 us | 0.66% | 17.41 GiB/s | 2.34 G/s | null=0% |
| `BM_AggNull_SumI64_ClickHouse/1048576/10` | 452.6 ± 3.6 us | 451.3 us | 0.79% | 453.6 ± 3.5 us | 0.77% | 17.26 GiB/s | 2.32 G/s | null=10% |
| `BM_AggNull_SumI64_ClickHouse/1048576/50` | 450.6 ± 2.0 us | 451.2 us | 0.45% | 451.0 ± 2.2 us | 0.48% | 17.34 GiB/s | 2.33 G/s | null=50% |
| `BM_AggNull_SumI64_DorisBitmap/65536/0` | 8,265.0 ± 8.9 ns | 8,265.9 ns | 0.11% | 8,343.0 ± 169.5 ns | 2.03% | 59.08 GiB/s | 7.93 G/s | null=0% |
| `BM_AggNull_SumI64_DorisBitmap/65536/10` | 13.26 ± 0.09 us | 13.30 us | 0.68% | 13.27 ± 0.10 us | 0.72% | 36.82 GiB/s | 4.94 G/s | null=10% |
| `BM_AggNull_SumI64_DorisBitmap/65536/50` | 13.19 ± 0.08 us | 13.16 us | 0.64% | 13.22 ± 0.12 us | 0.89% | 37.01 GiB/s | 4.97 G/s | null=50% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/0` | 383.6 ± 9.9 us | 380.1 us | 2.58% | 386.3 ± 15.0 us | 3.88% | 20.38 GiB/s | 2.74 G/s | null=0% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/10` | 390.0 ± 1.4 us | 390.2 us | 0.37% | 390.7 ± 2.1 us | 0.54% | 20.03 GiB/s | 2.69 G/s | null=10% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/50` | 388.4 ± 3.7 us | 388.3 us | 0.95% | 390.1 ± 5.0 us | 1.28% | 20.12 GiB/s | 2.70 G/s | null=50% |
| `BM_AggNull_SumI64_Arrow/65536/0` | 15.56 ± 0.04 us | 15.55 us | 0.28% | 15.58 ± 0.05 us | 0.33% | 31.38 GiB/s | 4.21 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 182.2 ± 0.6 us | 182.3 us | 0.35% | 182.6 ± 0.5 us | 0.25% | 2.68 GiB/s | 359.71 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 293.0 ± 14.2 us | 285.8 us | 4.83% | 293.2 ± 14.2 us | 4.84% | 1.67 GiB/s | 224.08 M/s | null=50% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 371.1 ± 1.0 us | 370.7 us | 0.27% | 371.4 ± 1.2 us | 0.32% | 21.05 GiB/s | 2.83 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 2.932 ± 0.008 ms | 2.929 ms | 0.27% | 2.934 ± 0.007 ms | 0.23% | 2.67 GiB/s | 357.69 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 4.589 ± 0.025 ms | 4.578 ms | 0.55% | 4.595 ± 0.028 ms | 0.62% | 1.70 GiB/s | 228.50 M/s | null=50% |
| `BM_AggNull_SumF64_Scalar/65536/10` | 118.3 ± 0.3 us | 118.2 us | 0.28% | 118.4 ± 0.3 us | 0.28% | 4.13 GiB/s | 553.75 M/s | null=10% |
| `BM_AggNull_SumF64_Scalar/1048576/0` | 1.653 ± 0.004 ms | 1.651 ms | 0.23% | 1.653 ± 0.004 ms | 0.23% | 4.73 GiB/s | 634.43 M/s | null=0% |
| `BM_AggNull_SumF64_Scalar/1048576/10` | 1.994 ± 0.004 ms | 1.993 ms | 0.19% | 1.996 ± 0.004 ms | 0.22% | 3.92 GiB/s | 525.98 M/s | null=10% |
| `BM_AggNull_SumF64_Scalar/1048576/50` | 5.739 ± 0.022 ms | 5.732 ms | 0.39% | 5.744 ± 0.021 ms | 0.36% | 1.36 GiB/s | 182.73 M/s | null=50% |
| `BM_AggNull_SumF64_ClickHouse/65536/10` | 13.45 ± 0.05 us | 13.44 us | 0.36% | 13.46 ± 0.05 us | 0.37% | 36.31 GiB/s | 4.87 G/s | null=10% |
| `BM_AggNull_SumF64_ClickHouse/1048576/0` | 435.2 ± 3.9 us | 435.1 us | 0.90% | 435.4 ± 4.2 us | 0.96% | 17.95 GiB/s | 2.41 G/s | null=0% |
| `BM_AggNull_SumF64_ClickHouse/1048576/10` | 429.3 ± 5.0 us | 427.1 us | 1.16% | 429.9 ± 5.1 us | 1.19% | 18.20 GiB/s | 2.44 G/s | null=10% |
| `BM_AggNull_SumF64_ClickHouse/1048576/50` | 423.5 ± 3.6 us | 422.9 us | 0.85% | 424.4 ± 3.0 us | 0.71% | 18.45 GiB/s | 2.48 G/s | null=50% |
| `BM_AggNull_SumF64_DorisBitmap/65536/10` | 12.72 ± 0.04 us | 12.71 us | 0.29% | 12.80 ± 0.14 us | 1.08% | 38.37 GiB/s | 5.15 G/s | null=10% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/0` | 389.8 ± 2.0 us | 389.9 us | 0.52% | 390.1 ± 1.9 us | 0.48% | 20.04 GiB/s | 2.69 G/s | null=0% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/10` | 417.0 ± 2.0 us | 417.0 us | 0.49% | 417.7 ± 2.4 us | 0.57% | 18.73 GiB/s | 2.51 G/s | null=10% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/50` | 416.3 ± 1.6 us | 415.7 us | 0.38% | 416.5 ± 1.6 us | 0.38% | 18.76 GiB/s | 2.52 G/s | null=50% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 262.6 ± 0.8 us | 262.5 us | 0.29% | 262.7 ± 0.6 us | 0.22% | 1.86 GiB/s | 249.61 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 587.9 ± 5.7 us | 585.2 us | 0.97% | 588.4 ± 6.4 us | 1.08% | 13.29 GiB/s | 1.78 G/s | null=0% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 4.256 ± 0.040 ms | 4.233 ms | 0.94% | 4.262 ± 0.051 ms | 1.19% | 1.84 GiB/s | 246.42 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.744 ± 0.044 ms | 6.757 ms | 0.65% | 6.962 ± 0.327 ms | 4.69% | 1.16 GiB/s | 155.49 M/s | null=50% |
| `BM_AggNull_MinMaxI64_Scalar/65536/10` | 140.1 ± 3.4 us | 139.1 us | 2.44% | 142.5 ± 6.1 us | 4.25% | 3.49 GiB/s | 468.07 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/0` | 1.258 ± 0.011 ms | 1.262 ms | 0.84% | 1.267 ± 0.019 ms | 1.48% | 6.21 GiB/s | 833.60 M/s | null=0% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/10` | 2.362 ± 0.014 ms | 2.364 ms | 0.61% | 2.362 ± 0.014 ms | 0.61% | 3.31 GiB/s | 443.99 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/50` | 5.975 ± 0.014 ms | 5.981 ms | 0.24% | 5.977 ± 0.014 ms | 0.24% | 1.31 GiB/s | 175.50 M/s | null=50% |
| `BM_AggNull_MinMaxI64_ClickHouse/65536/10` | 42.38 ± 1.87 us | 41.42 us | 4.41% | 42.39 ± 1.87 us | 4.42% | 11.54 GiB/s | 1.55 G/s | null=10% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/0` | 701.5 ± 6.8 us | 700.5 us | 0.97% | 704.5 ± 12.1 us | 1.72% | 11.14 GiB/s | 1.49 G/s | null=0% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/10` | 711.2 ± 10.3 us | 707.6 us | 1.44% | 720.0 ± 18.6 us | 2.58% | 10.99 GiB/s | 1.47 G/s | null=10% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/50` | 706.9 ± 6.4 us | 710.0 us | 0.91% | 728.0 ± 25.7 us | 3.53% | 11.05 GiB/s | 1.48 G/s | null=50% |
| `BM_AggNull_MinMaxI64_DorisBitmap/65536/10` | 41.05 ± 0.24 us | 40.97 us | 0.60% | 41.09 ± 0.32 us | 0.78% | 11.89 GiB/s | 1.60 G/s | null=10% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/0` | 536.1 ± 3.5 us | 534.2 us | 0.66% | 536.5 ± 3.7 us | 0.68% | 14.57 GiB/s | 1.96 G/s | null=0% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/10` | 741.1 ± 5.6 us | 741.3 us | 0.76% | 741.4 ± 5.5 us | 0.74% | 10.54 GiB/s | 1.41 G/s | null=10% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/50` | 728.1 ± 2.5 us | 726.8 us | 0.34% | 728.7 ± 2.2 us | 0.30% | 10.73 GiB/s | 1.44 G/s | null=50% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 451.1 ± 1.0 us | 451.2 us | 0.23% | 454.4 ± 6.0 us | 1.31% | 1.08 GiB/s | 145.27 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 386.5 ± 1.1 us | 386.0 us | 0.29% | 386.6 ± 1.1 us | 0.29% | 20.22 GiB/s | 2.71 G/s | null=0% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 7.246 ± 0.065 ms | 7.232 ms | 0.89% | 7.425 ± 0.204 ms | 2.75% | 1.08 GiB/s | 144.72 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 9.623 ± 0.071 ms | 9.611 ms | 0.74% | 10.00 ± 0.71 ms | 7.05% | 831.39 MiB/s | 108.97 M/s | null=50% |
| `BM_AggNull_MinMaxF64_Scalar/65536/10` | 131.3 ± 1.9 us | 131.2 us | 1.45% | 132.0 ± 1.8 us | 1.34% | 3.72 GiB/s | 499.39 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/0` | 1.699 ± 0.028 ms | 1.709 ms | 1.65% | 1.726 ± 0.053 ms | 3.04% | 4.60 GiB/s | 617.13 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/10` | 2.229 ± 0.072 ms | 2.209 ms | 3.22% | 2.246 ± 0.088 ms | 3.92% | 3.51 GiB/s | 470.71 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/50` | 5.983 ± 0.048 ms | 5.977 ms | 0.80% | 6.096 ± 0.221 ms | 3.62% | 1.31 GiB/s | 175.26 M/s | null=50% |
| `BM_AggNull_MinMaxF64_ClickHouse/65536/10` | 27.42 ± 0.40 us | 27.24 us | 1.47% | 27.63 ± 0.59 us | 2.15% | 17.81 GiB/s | 2.39 G/s | null=10% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/0` | 527.3 ± 6.5 us | 523.8 us | 1.24% | 529.7 ± 6.9 us | 1.30% | 14.82 GiB/s | 1.99 G/s | null=0% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/10` | 527.2 ± 6.8 us | 525.2 us | 1.29% | 529.4 ± 7.8 us | 1.46% | 14.82 GiB/s | 1.99 G/s | null=10% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/50` | 539.8 ± 16.2 us | 535.7 us | 2.99% | 551.1 ± 23.1 us | 4.19% | 14.48 GiB/s | 1.94 G/s | null=50% |
| `BM_AggNull_MinMaxF64_DorisBitmap/65536/10` | 27.98 ± 0.53 us | 27.70 us | 1.89% | 28.09 ± 0.63 us | 2.25% | 17.45 GiB/s | 2.34 G/s | null=10% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/0` | 377.6 ± 0.9 us | 377.6 us | 0.25% | 378.4 ± 1.5 us | 0.40% | 20.69 GiB/s | 2.78 G/s | null=0% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/10` | 547.4 ± 4.3 us | 545.6 us | 0.79% | 551.0 ± 6.5 us | 1.18% | 14.27 GiB/s | 1.92 G/s | null=10% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/50` | 543.6 ± 4.0 us | 544.6 us | 0.74% | 546.2 ± 6.1 us | 1.11% | 14.37 GiB/s | 1.93 G/s | null=50% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 541.8 ± 9.1 us | 539.2 us | 1.69% | 543.7 ± 8.4 us | 1.54% | 923.02 MiB/s | 120.98 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.643 ± 0.044 ms | 6.625 ms | 0.67% | 6.720 ± 0.109 ms | 1.62% | 1.18 GiB/s | 157.85 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.724 ± 0.176 ms | 8.698 ms | 2.02% | 9.169 ± 0.647 ms | 7.05% | 917.27 MiB/s | 120.23 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.15 ± 0.08 ms | 11.09 ms | 0.74% | 11.17 ± 0.08 ms | 0.75% | 717.56 MiB/s | 94.05 M/s | null=50% |
| `BM_AggNull_Count_Scalar/65536/10` | 34.24 ± 0.18 us | 34.24 us | 0.53% | 34.42 ± 0.31 us | 0.91% | - | 1.91 G/s | null=10% |
| `BM_AggNull_Count_Scalar/1048576/0` | 569.8 ± 24.7 us | 556.4 us | 4.33% | 573.9 ± 29.0 us | 5.05% | - | 1.84 G/s | null=0% |
| `BM_AggNull_Count_Scalar/1048576/10` | 551.0 ± 2.5 us | 552.5 us | 0.45% | 551.4 ± 2.9 us | 0.53% | - | 1.90 G/s | null=10% |
| `BM_AggNull_Count_Scalar/1048576/50` | 549.2 ± 1.8 us | 549.3 us | 0.32% | 549.4 ± 2.1 us | 0.39% | - | 1.91 G/s | null=50% |
| `BM_AggNull_Count_ClickHouse/65536/10` | 1,039.1 ± 1.8 ns | 1,038.2 ns | 0.17% | 1,039.2 ± 1.8 ns | 0.17% | - | 63.07 G/s | null=10% |
| `BM_AggNull_Count_ClickHouse/1048576/0` | 26.75 ± 0.10 us | 26.78 us | 0.37% | 26.78 ± 0.12 us | 0.46% | - | 39.20 G/s | null=0% |
| `BM_AggNull_Count_ClickHouse/1048576/10` | 26.90 ± 0.90 us | 26.83 us | 3.36% | 26.93 ± 0.93 us | 3.46% | - | 39.01 G/s | null=10% |
| `BM_AggNull_Count_ClickHouse/1048576/50` | 27.48 ± 0.13 us | 27.43 us | 0.49% | 27.52 ± 0.14 us | 0.51% | - | 38.15 G/s | null=50% |
| `BM_AggNull_Count_DorisBitmap/65536/10` | 279.1 ± 2.3 ns | 278.9 ns | 0.84% | 299.2 ± 41.0 ns | 13.69% | - | 234.81 G/s | null=10% |
| `BM_AggNull_Count_DorisBitmap/1048576/0` | 4,513.3 ± 11.5 ns | 4,512.6 ns | 0.26% | 4,521.2 ± 19.1 ns | 0.42% | - | 232.33 G/s | null=0% |
| `BM_AggNull_Count_DorisBitmap/1048576/10` | 4,545.1 ± 39.0 ns | 4,539.1 ns | 0.86% | 4,600.8 ± 84.9 ns | 1.85% | - | 230.72 G/s | null=10% |
| `BM_AggNull_Count_DorisBitmap/1048576/50` | 4,652.9 ± 304.4 ns | 4,516.2 ns | 6.54% | 4,673.0 ± 341.3 ns | 7.30% | - | 226.07 G/s | null=50% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,528.4 ± 8.6 ns | 2,527.2 ns | 0.34% | 2,529.9 ± 10.2 ns | 0.41% | - | 25.92 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,119.8 ± 15.3 ns | 2,115.1 ns | 0.72% | 2,120.0 ± 15.4 ns | 0.73% | - | 494.67 G/s | null=0% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,812.6 ± 147.8 ns | 8,740.5 ns | 1.68% | 8,835.2 ± 181.0 ns | 2.05% | - | 119.01 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,755.2 ± 26.8 ns | 8,744.0 ns | 0.31% | 8,759.1 ± 24.7 ns | 0.28% | - | 119.77 G/s | null=50% |
| `BM_AggNull_AvgI64_Scalar/1048576/0` | 844.5 ± 5.2 us | 843.9 us | 0.62% | 846.6 ± 5.2 us | 0.61% | 9.25 GiB/s | 1.24 G/s | null=0% |
| `BM_AggNull_AvgI64_Scalar/1048576/10` | 2.067 ± 0.026 ms | 2.057 ms | 1.26% | 2.096 ± 0.083 ms | 3.95% | 3.78 GiB/s | 507.38 M/s | null=10% |
| `BM_AggNull_AvgI64_Scalar/1048576/50` | 5.855 ± 0.125 ms | 5.817 ms | 2.13% | 6.067 ± 0.499 ms | 8.23% | 1.33 GiB/s | 179.14 M/s | null=50% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/0` | 710.8 ± 16.0 us | 707.1 us | 2.26% | 725.6 ± 14.4 us | 1.99% | 11.00 GiB/s | 1.48 G/s | null=0% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/10` | 545.9 ± 124.5 us | 474.3 us | 22.82% | 577.6 ± 119.9 us | 20.77% | 14.89 GiB/s | 2.00 G/s | null=10% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/50` | 446.8 ± 25.2 us | 440.7 us | 5.65% | 460.7 ± 41.1 us | 8.93% | 17.53 GiB/s | 2.35 G/s | null=50% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/0` | 369.1 ± 3.5 us | 368.3 us | 0.94% | 369.8 ± 3.7 us | 0.99% | 21.17 GiB/s | 2.84 G/s | null=0% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/10` | 402.9 ± 4.1 us | 402.5 us | 1.02% | 411.9 ± 15.8 us | 3.83% | 19.39 GiB/s | 2.60 G/s | null=10% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/50` | 399.5 ± 4.9 us | 400.6 us | 1.23% | 399.9 ± 4.8 us | 1.20% | 19.56 GiB/s | 2.63 G/s | null=50% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 758.2 ± 25.2 us | 754.7 us | 3.33% | 760.7 ± 24.3 us | 3.19% | 10.31 GiB/s | 1.38 G/s | null=0% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 4.602 ± 0.022 ms | 4.608 ms | 0.48% | 4.630 ± 0.055 ms | 1.19% | 1.70 GiB/s | 227.83 M/s | null=10% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 7.167 ± 0.049 ms | 7.169 ms | 0.69% | 7.196 ± 0.088 ms | 1.23% | 1.09 GiB/s | 146.32 M/s | null=50% |
| `BM_AggNull_AvgF64_Scalar/1048576/0` | 1.649 ± 0.002 ms | 1.650 ms | 0.13% | 1.653 ± 0.004 ms | 0.21% | 4.74 GiB/s | 635.83 M/s | null=0% |
| `BM_AggNull_AvgF64_Scalar/1048576/10` | 1.994 ± 0.014 ms | 1.993 ms | 0.69% | 1.997 ± 0.013 ms | 0.66% | 3.92 GiB/s | 525.81 M/s | null=10% |
| `BM_AggNull_AvgF64_Scalar/1048576/50` | 5.763 ± 0.051 ms | 5.757 ms | 0.89% | 5.821 ± 0.092 ms | 1.58% | 1.36 GiB/s | 181.96 M/s | null=50% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/0` | 433.9 ± 14.9 us | 443.1 us | 3.43% | 438.5 ± 17.3 us | 3.94% | 18.02 GiB/s | 2.42 G/s | null=0% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/10` | 435.0 ± 11.7 us | 429.6 us | 2.68% | 437.7 ± 10.0 us | 2.29% | 17.97 GiB/s | 2.41 G/s | null=10% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/50` | 421.5 ± 1.8 us | 421.8 us | 0.42% | 424.5 ± 2.2 us | 0.52% | 18.53 GiB/s | 2.49 G/s | null=50% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/0` | 376.9 ± 5.9 us | 375.9 us | 1.56% | 382.3 ± 3.8 us | 0.99% | 20.73 GiB/s | 2.78 G/s | null=0% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/10` | 403.5 ± 7.3 us | 402.4 us | 1.81% | 425.2 ± 33.0 us | 7.75% | 19.37 GiB/s | 2.60 G/s | null=10% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/50` | 420.0 ± 9.3 us | 422.4 us | 2.22% | 423.4 ± 10.7 us | 2.53% | 18.61 GiB/s | 2.50 G/s | null=50% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 595.2 ± 4.8 us | 595.6 us | 0.80% | 597.5 ± 5.4 us | 0.91% | 13.13 GiB/s | 1.76 G/s | null=0% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 4.263 ± 0.011 ms | 4.264 ms | 0.25% | 4.264 ± 0.011 ms | 0.26% | 1.83 GiB/s | 245.99 M/s | null=10% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 6.726 ± 0.102 ms | 6.692 ms | 1.51% | 6.760 ± 0.152 ms | 2.25% | 1.16 GiB/s | 155.93 M/s | null=50% |
| `BM_FilterPredI32_Scalar/65536/10` | 148.6 ± 2.8 us | 147.5 us | 1.86% | 148.7 ± 2.7 us | 1.79% | 1.64 GiB/s | 441.27 M/s | sel=10% |
| `BM_FilterPredI32_Scalar/65536/50` | 360.8 ± 0.6 us | 360.8 us | 0.17% | 360.9 ± 0.7 us | 0.19% | 692.99 MiB/s | 181.66 M/s | sel=50% |
| `BM_FilterPredI32_Scalar/1048576/1` | 1.590 ± 0.003 ms | 1.591 ms | 0.16% | 1.592 ± 0.003 ms | 0.20% | 2.46 GiB/s | 659.59 M/s | sel=1% |
| `BM_FilterPredI32_Scalar/1048576/10` | 2.403 ± 0.010 ms | 2.401 ms | 0.40% | 2.411 ± 0.013 ms | 0.56% | 1.63 GiB/s | 436.44 M/s | sel=10% |
| `BM_FilterPredI32_Scalar/1048576/50` | 5.878 ± 0.019 ms | 5.876 ms | 0.33% | 5.921 ± 0.048 ms | 0.81% | 680.48 MiB/s | 178.38 M/s | sel=50% |
| `BM_FilterPredI32_Scalar/1048576/90` | 2.046 ± 0.012 ms | 2.043 ms | 0.60% | 2.051 ± 0.015 ms | 0.71% | 1.91 GiB/s | 512.62 M/s | sel=90% |
| `BM_FilterPredI32_ClickHouse/65536/10` | 13.41 ± 0.13 us | 13.39 us | 0.95% | 13.42 ± 0.14 us | 1.04% | 18.20 GiB/s | 4.89 G/s | sel=10% |
| `BM_FilterPredI32_ClickHouse/65536/50` | 50.09 ± 0.10 us | 50.14 us | 0.19% | 50.35 ± 0.43 us | 0.86% | 4.87 GiB/s | 1.31 G/s | sel=50% |
| `BM_FilterPredI32_ClickHouse/1048576/1` | 179.8 ± 1.1 us | 180.0 us | 0.59% | 180.5 ± 2.2 us | 1.21% | 21.72 GiB/s | 5.83 G/s | sel=1% |
| `BM_FilterPredI32_ClickHouse/1048576/10` | 360.0 ± 1.1 us | 359.8 us | 0.32% | 360.4 ± 1.2 us | 0.32% | 10.85 GiB/s | 2.91 G/s | sel=10% |
| `BM_FilterPredI32_ClickHouse/1048576/50` | 860.8 ± 8.0 us | 857.5 us | 0.93% | 862.1 ± 8.8 us | 1.03% | 4.54 GiB/s | 1.22 G/s | sel=50% |
| `BM_FilterPredI32_ClickHouse/1048576/90` | 1.325 ± 0.003 ms | 1.325 ms | 0.23% | 1.327 ± 0.004 ms | 0.34% | 2.95 GiB/s | 791.63 M/s | sel=90% |
| `BM_FilterPredI32_DorisLUT/65536/10` | 13.98 ± 0.06 us | 13.97 us | 0.40% | 14.00 ± 0.06 us | 0.44% | 17.46 GiB/s | 4.69 G/s | sel=10% |
| `BM_FilterPredI32_DorisLUT/65536/50` | 14.17 ± 0.09 us | 14.19 us | 0.65% | 14.19 ± 0.10 us | 0.68% | 17.24 GiB/s | 4.63 G/s | sel=50% |
| `BM_FilterPredI32_DorisLUT/1048576/1` | 237.3 ± 3.7 us | 235.9 us | 1.54% | 238.6 ± 5.2 us | 2.20% | 16.47 GiB/s | 4.42 G/s | sel=1% |
| `BM_FilterPredI32_DorisLUT/1048576/10` | 261.0 ± 0.8 us | 261.2 us | 0.32% | 261.3 ± 1.1 us | 0.41% | 14.97 GiB/s | 4.02 G/s | sel=10% |
| `BM_FilterPredI32_DorisLUT/1048576/50` | 326.1 ± 1.1 us | 325.9 us | 0.32% | 326.9 ± 1.2 us | 0.36% | 11.98 GiB/s | 3.22 G/s | sel=50% |
| `BM_FilterPredI32_DorisLUT/1048576/90` | 394.4 ± 1.8 us | 395.0 us | 0.46% | 394.5 ± 1.8 us | 0.45% | 9.90 GiB/s | 2.66 G/s | sel=90% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/1` | 308.8 ± 1.6 us | 308.8 us | 0.53% | 309.1 ± 1.8 us | 0.59% | 12.65 GiB/s | 3.40 G/s | fused_gt sel=1% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/10` | 283.9 ± 2.5 us | 283.1 us | 0.87% | 284.2 ± 2.7 us | 0.96% | 13.76 GiB/s | 3.69 G/s | fused_gt sel=10% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/50` | 315.0 ± 2.8 us | 314.0 us | 0.89% | 315.2 ± 2.8 us | 0.90% | 12.40 GiB/s | 3.33 G/s | fused_gt sel=50% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/90` | 387.7 ± 3.3 us | 388.6 us | 0.86% | 388.1 ± 3.5 us | 0.90% | 10.08 GiB/s | 2.70 G/s | fused_gt sel=90% |
| `BM_FilterPredI32_Arrow/65536/10` | 77.78 ± 0.73 us | 77.66 us | 0.93% | 77.88 ± 0.66 us | 0.85% | 3.14 GiB/s | 842.67 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/65536/50` | 268.2 ± 1.3 us | 267.8 us | 0.50% | 268.6 ± 1.4 us | 0.54% | 932.16 MiB/s | 244.36 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/1` | 267.6 ± 1.0 us | 267.3 us | 0.38% | 268.3 ± 1.6 us | 0.61% | 14.60 GiB/s | 3.92 G/s | sel=1% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.275 ± 0.004 ms | 1.275 ms | 0.33% | 1.276 ± 0.005 ms | 0.37% | 3.06 GiB/s | 822.55 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.318 ± 0.028 ms | 4.311 ms | 0.66% | 4.334 ± 0.058 ms | 1.33% | 926.29 MiB/s | 242.82 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.130 ± 0.024 ms | 2.123 ms | 1.11% | 2.131 ± 0.023 ms | 1.09% | 1.83 GiB/s | 492.26 M/s | sel=90% |
| `BM_TakeGatherI32_Scalar/65536/0` | 42.16 ± 0.18 us | 42.23 us | 0.44% | 42.19 ± 0.18 us | 0.43% | 17.37 GiB/s | 1.55 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Scalar/65536/1` | 43.74 ± 0.65 us | 43.61 us | 1.48% | 43.76 ± 0.66 us | 1.50% | 16.75 GiB/s | 1.50 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Scalar/65536/2` | 59.08 ± 0.80 us | 58.80 us | 1.35% | 59.14 ± 0.77 us | 1.29% | 12.40 GiB/s | 1.11 G/s | L2_L3_random |
| `BM_TakeGatherI32_Scalar/4194304/0` | 40.93 ± 0.19 us | 40.88 us | 0.46% | 41.04 ± 0.39 us | 0.96% | 17.89 GiB/s | 1.60 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Scalar/4194304/1` | 58.96 ± 2.01 us | 58.63 us | 3.42% | 59.97 ± 3.92 us | 6.54% | 12.43 GiB/s | 1.11 G/s | DRAM_clustered |
| `BM_TakeGatherI32_Scalar/4194304/2` | 598.0 ± 5.1 us | 596.0 us | 0.86% | 598.5 ± 5.3 us | 0.88% | 1.22 GiB/s | 109.59 M/s | DRAM_random |
| `BM_TakeGatherI32_Prefetch/65536/0` | 64.89 ± 1.17 us | 64.32 us | 1.80% | 65.09 ± 1.23 us | 1.89% | 11.29 GiB/s | 1.01 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Prefetch/65536/1` | 64.58 ± 0.42 us | 64.30 us | 0.66% | 64.71 ± 0.51 us | 0.79% | 11.34 GiB/s | 1.01 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Prefetch/65536/2` | 68.34 ± 0.70 us | 67.96 us | 1.02% | 68.40 ± 0.65 us | 0.95% | 10.72 GiB/s | 958.98 M/s | L2_L3_random |
| `BM_TakeGatherI32_Prefetch/4194304/0` | 64.18 ± 0.16 us | 64.10 us | 0.26% | 64.29 ± 0.20 us | 0.32% | 11.41 GiB/s | 1.02 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Prefetch/4194304/1` | 72.59 ± 0.52 us | 72.40 us | 0.72% | 72.76 ± 0.46 us | 0.64% | 10.09 GiB/s | 902.84 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Prefetch/4194304/2` | 592.5 ± 16.5 us | 588.3 us | 2.78% | 593.2 ± 17.3 us | 2.91% | 1.24 GiB/s | 110.68 M/s | DRAM_random |
| `BM_TakeGatherI32_GatherSIMD/65536/0` | 98.57 ± 1.32 us | 98.61 us | 1.34% | 101.3 ± 4.0 us | 3.99% | 7.43 GiB/s | 664.96 M/s | L2_L3_sequential |
| `BM_TakeGatherI32_GatherSIMD/65536/1` | 96.51 ± 0.86 us | 96.25 us | 0.90% | 98.54 ± 1.19 us | 1.20% | 7.59 GiB/s | 679.08 M/s | L2_L3_clustered |
| `BM_TakeGatherI32_GatherSIMD/65536/2` | 99.13 ± 0.54 us | 99.12 us | 0.54% | 100.2 ± 1.1 us | 1.12% | 7.39 GiB/s | 661.14 M/s | L2_L3_random |
| `BM_TakeGatherI32_GatherSIMD/4194304/0` | 96.10 ± 0.34 us | 96.03 us | 0.36% | 97.46 ± 2.33 us | 2.39% | 7.62 GiB/s | 681.98 M/s | DRAM_sequential |
| `BM_TakeGatherI32_GatherSIMD/4194304/1` | 99.65 ± 0.53 us | 100.0 us | 0.53% | 99.80 ± 0.69 us | 0.70% | 7.35 GiB/s | 657.69 M/s | DRAM_clustered |
| `BM_TakeGatherI32_GatherSIMD/4194304/2` | 646.0 ± 6.9 us | 646.0 us | 1.07% | 646.7 ± 8.1 us | 1.25% | 1.13 GiB/s | 101.46 M/s | DRAM_random |
| `BM_TakeGatherI32_Arrow/65536/0` | 56.60 ± 0.20 us | 56.54 us | 0.36% | 56.60 ± 0.20 us | 0.36% | 12.94 GiB/s | 1.16 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Arrow/65536/1` | 56.23 ± 0.12 us | 56.23 us | 0.22% | 56.24 ± 0.12 us | 0.22% | 13.02 GiB/s | 1.17 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Arrow/65536/2` | 61.71 ± 0.41 us | 61.50 us | 0.67% | 61.74 ± 0.40 us | 0.64% | 11.87 GiB/s | 1.06 G/s | L2_L3_random |
| `BM_TakeGatherI32_Arrow/4194304/0` | 57.69 ± 0.42 us | 57.51 us | 0.74% | 57.80 ± 0.43 us | 0.74% | 12.70 GiB/s | 1.14 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Arrow/4194304/1` | 72.13 ± 1.44 us | 72.35 us | 1.99% | 73.15 ± 2.18 us | 2.98% | 10.16 GiB/s | 908.93 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Arrow/4194304/2` | 507.7 ± 3.6 us | 507.8 us | 0.72% | 518.5 ± 14.0 us | 2.70% | 1.44 GiB/s | 129.09 M/s | DRAM_random |
| `BM_TakeGatherI64_Scalar/65536/0` | 58.81 ± 0.65 us | 58.53 us | 1.11% | 59.77 ± 1.54 us | 2.58% | 20.76 GiB/s | 1.11 G/s | L2_L3_sequential |
| `BM_TakeGatherI64_Scalar/65536/1` | 57.76 ± 0.89 us | 58.05 us | 1.54% | 58.70 ± 1.72 us | 2.93% | 21.14 GiB/s | 1.13 G/s | L2_L3_clustered |
| `BM_TakeGatherI64_Scalar/65536/2` | 85.73 ± 1.58 us | 86.67 us | 1.84% | 88.21 ± 2.66 us | 3.02% | 14.24 GiB/s | 764.65 M/s | L2_L3_random |
| `BM_TakeGatherI64_Scalar/4194304/0` | 61.48 ± 1.04 us | 61.27 us | 1.70% | 61.95 ± 1.15 us | 1.86% | 19.86 GiB/s | 1.07 G/s | DRAM_sequential |
| `BM_TakeGatherI64_Scalar/4194304/1` | 111.0 ± 1.3 us | 110.6 us | 1.18% | 112.1 ± 1.0 us | 0.91% | 11.00 GiB/s | 590.32 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Scalar/4194304/2` | 926.7 ± 8.8 us | 927.3 us | 0.95% | 931.7 ± 12.9 us | 1.38% | 1.32 GiB/s | 70.72 M/s | DRAM_random |
| `BM_TakeGatherI64_Prefetch/65536/0` | 74.97 ± 0.55 us | 74.95 us | 0.73% | 75.22 ± 0.47 us | 0.63% | 16.28 GiB/s | 874.17 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_Prefetch/65536/1` | 75.52 ± 0.24 us | 75.35 us | 0.32% | 76.48 ± 1.35 us | 1.77% | 16.16 GiB/s | 867.84 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Prefetch/65536/2` | 97.50 ± 0.64 us | 97.18 us | 0.66% | 97.86 ± 0.76 us | 0.78% | 12.52 GiB/s | 672.16 M/s | L2_L3_random |
| `BM_TakeGatherI64_Prefetch/4194304/0` | 74.43 ± 0.97 us | 74.20 us | 1.31% | 75.39 ± 1.92 us | 2.54% | 16.40 GiB/s | 880.68 M/s | DRAM_sequential |
| `BM_TakeGatherI64_Prefetch/4194304/1` | 118.4 ± 1.2 us | 118.8 us | 1.05% | 124.0 ± 6.1 us | 4.96% | 10.31 GiB/s | 553.55 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Prefetch/4194304/2` | 910.9 ± 5.3 us | 911.3 us | 0.58% | 911.5 ± 5.9 us | 0.64% | 1.34 GiB/s | 71.95 M/s | DRAM_random |
| `BM_TakeGatherI64_GatherSIMD/65536/0` | 200.8 ± 0.3 us | 200.8 us | 0.16% | 201.3 ± 0.6 us | 0.30% | 6.08 GiB/s | 326.30 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_GatherSIMD/65536/1` | 201.3 ± 0.6 us | 201.0 us | 0.31% | 201.4 ± 0.6 us | 0.29% | 6.06 GiB/s | 325.60 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_GatherSIMD/65536/2` | 206.4 ± 0.5 us | 206.6 us | 0.26% | 207.6 ± 1.5 us | 0.74% | 5.91 GiB/s | 317.46 M/s | L2_L3_random |
| `BM_TakeGatherI64_GatherSIMD/4194304/0` | 201.5 ± 0.4 us | 201.6 us | 0.19% | 202.5 ± 1.3 us | 0.65% | 6.06 GiB/s | 325.30 M/s | DRAM_sequential |
| `BM_TakeGatherI64_GatherSIMD/4194304/1` | 221.5 ± 1.5 us | 222.0 us | 0.67% | 222.4 ± 2.1 us | 0.94% | 5.51 GiB/s | 295.88 M/s | DRAM_clustered |
| `BM_TakeGatherI64_GatherSIMD/4194304/2` | 963.6 ± 8.5 us | 964.0 us | 0.88% | 966.9 ± 11.3 us | 1.17% | 1.27 GiB/s | 68.02 M/s | DRAM_random |
| `BM_TakeGatherI64_Arrow/65536/0` | 72.98 ± 0.75 us | 73.03 us | 1.03% | 75.02 ± 3.22 us | 4.29% | 16.73 GiB/s | 898.06 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_Arrow/65536/1` | 76.21 ± 0.67 us | 76.21 us | 0.87% | 77.54 ± 2.10 us | 2.71% | 16.02 GiB/s | 859.94 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Arrow/65536/2` | 99.26 ± 1.43 us | 99.58 us | 1.45% | 99.64 ± 1.50 us | 1.51% | 12.30 GiB/s | 660.34 M/s | L2_L3_random |
| `BM_TakeGatherI64_Arrow/4194304/0` | 72.17 ± 1.22 us | 72.25 us | 1.70% | 72.57 ± 1.39 us | 1.91% | 16.92 GiB/s | 908.33 M/s | DRAM_sequential |
| `BM_TakeGatherI64_Arrow/4194304/1` | 126.9 ± 0.7 us | 126.8 us | 0.52% | 127.4 ± 0.7 us | 0.57% | 9.62 GiB/s | 516.47 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Arrow/4194304/2` | 656.8 ± 3.2 us | 658.5 us | 0.49% | 660.9 ± 5.8 us | 0.88% | 1.86 GiB/s | 99.78 M/s | DRAM_random |
| `BM_SelVec_Scalar/1` | 1.096 ± 0.008 ms | 1.097 ms | 0.71% | 1.109 ± 0.007 ms | 0.60% | 912.70 MiB/s | 957.04 M/s | sel=1% |
| `BM_SelVec_Scalar/10` | 2.273 ± 0.013 ms | 2.276 ms | 0.59% | 2.276 ± 0.014 ms | 0.63% | 439.99 MiB/s | 461.36 M/s | sel=10% |
| `BM_SelVec_Scalar/50` | 5.923 ± 0.013 ms | 5.922 ms | 0.23% | 5.935 ± 0.011 ms | 0.18% | 168.83 MiB/s | 177.03 M/s | sel=50% |
| `BM_SelVec_Scalar/90` | 2.114 ± 0.025 ms | 2.124 ms | 1.20% | 2.159 ± 0.102 ms | 4.74% | 473.10 MiB/s | 496.08 M/s | sel=90% |
| `BM_SelVec_DorisLUT/1` | 235.6 ± 5.2 us | 236.3 us | 2.22% | 236.3 ± 4.8 us | 2.01% | 4.15 GiB/s | 4.45 G/s | sel=1% |
| `BM_SelVec_DorisLUT/10` | 244.7 ± 0.6 us | 244.4 us | 0.25% | 245.0 ± 0.7 us | 0.30% | 3.99 GiB/s | 4.29 G/s | sel=10% |
| `BM_SelVec_DorisLUT/50` | 239.5 ± 1.1 us | 239.0 us | 0.45% | 239.9 ± 1.2 us | 0.51% | 4.08 GiB/s | 4.38 G/s | sel=50% |
| `BM_SelVec_DorisLUT/90` | 278.0 ± 9.4 us | 281.6 us | 3.37% | 284.6 ± 6.0 us | 2.10% | 3.52 GiB/s | 3.78 G/s | sel=90% |
| `BM_SelVec_Tzcnt/1` | 199.1 ± 1.1 us | 198.9 us | 0.55% | 199.7 ± 1.0 us | 0.48% | 4.90 GiB/s | 5.27 G/s | sel=1% |
| `BM_SelVec_Tzcnt/10` | 392.9 ± 2.0 us | 392.2 us | 0.52% | 393.3 ± 2.0 us | 0.50% | 2.49 GiB/s | 2.67 G/s | sel=10% |
| `BM_SelVec_Tzcnt/50` | 867.9 ± 4.5 us | 865.8 us | 0.52% | 870.4 ± 4.5 us | 0.52% | 1.13 GiB/s | 1.21 G/s | sel=50% |
| `BM_SelVec_Tzcnt/90` | 1.290 ± 0.033 ms | 1.305 ms | 2.53% | 1.293 ± 0.031 ms | 2.37% | 775.71 MiB/s | 813.39 M/s | sel=90% |
| `BM_BitmapOps_And_Scalar/65536` | 667.9 ± 32.8 ns | 682.5 ns | 4.90% | 669.1 ± 33.6 ns | 5.02% | 34.34 GiB/s | 98.32 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Scalar/524288` | 7,135.8 ± 39.2 ns | 7,124.8 ns | 0.55% | 7,151.8 ± 46.3 ns | 0.65% | 25.66 GiB/s | 73.47 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Scalar/8388608` | 158.2 ± 1.6 us | 158.7 us | 1.00% | 158.4 ± 1.5 us | 0.95% | 18.52 GiB/s | 53.02 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_And_SIMD/65536` | 256.5 ± 1.0 ns | 256.7 ns | 0.40% | 257.3 ± 1.5 ns | 0.59% | 89.24 GiB/s | 255.52 G/s | 8KB_L1 |
| `BM_BitmapOps_And_SIMD/524288` | 3,321.0 ± 7.3 ns | 3,317.0 ns | 0.22% | 3,330.9 ± 11.9 ns | 0.36% | 55.14 GiB/s | 157.87 G/s | 64KB_L2 |
| `BM_BitmapOps_And_SIMD/8388608` | 134.9 ± 0.1 us | 134.9 us | 0.09% | 135.1 ± 0.1 us | 0.08% | 21.71 GiB/s | 62.17 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_And_Arrow/65536` | 510.9 ± 24.4 ns | 511.5 ns | 4.78% | 513.0 ± 23.4 ns | 4.57% | 44.88 GiB/s | 128.52 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Arrow/524288` | 5,069.2 ± 70.8 ns | 5,033.9 ns | 1.40% | 5,107.6 ± 79.6 ns | 1.56% | 36.13 GiB/s | 103.44 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Arrow/8388608` | 131.9 ± 1.8 us | 131.0 us | 1.38% | 133.3 ± 2.0 us | 1.50% | 22.21 GiB/s | 63.61 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Scalar/65536` | 624.2 ± 5.5 ns | 627.1 ns | 0.89% | 628.2 ± 7.6 ns | 1.21% | 36.67 GiB/s | 105.00 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Scalar/524288` | 6,662.1 ± 92.0 ns | 6,630.7 ns | 1.38% | 6,844.2 ± 254.6 ns | 3.72% | 27.49 GiB/s | 78.71 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Scalar/8388608` | 151.9 ± 8.7 us | 147.5 us | 5.75% | 158.7 ± 13.8 us | 8.71% | 19.34 GiB/s | 55.38 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_SIMD/65536` | 241.9 ± 1.7 ns | 242.3 ns | 0.70% | 266.6 ± 27.4 ns | 10.29% | 94.61 GiB/s | 270.91 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_SIMD/524288` | 3,185.8 ± 23.5 ns | 3,173.5 ns | 0.74% | 3,257.6 ± 73.0 ns | 2.24% | 57.48 GiB/s | 164.58 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_SIMD/8388608` | 132.4 ± 0.1 us | 132.4 us | 0.11% | 132.9 ± 0.5 us | 0.37% | 22.12 GiB/s | 63.35 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Arrow/65536` | 486.1 ± 0.3 ns | 486.1 ns | 0.07% | 489.6 ± 6.3 ns | 1.29% | 47.08 GiB/s | 134.81 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Arrow/524288` | 4,930.4 ± 17.2 ns | 4,934.9 ns | 0.35% | 4,955.8 ± 35.5 ns | 0.72% | 37.14 GiB/s | 106.34 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Arrow/8388608` | 134.2 ± 1.7 us | 133.4 us | 1.30% | 140.0 ± 4.7 us | 3.39% | 21.84 GiB/s | 62.53 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_ScalarLUT/65536` | 17.34 ± 0.86 us | 17.34 us | 4.98% | 19.30 ± 2.38 us | 12.31% | 451.41 MiB/s | 3.79 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_ScalarLUT/524288` | 141.9 ± 8.1 us | 143.9 us | 5.74% | 152.0 ± 13.1 us | 8.64% | 441.76 MiB/s | 3.71 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_ScalarLUT/8388608` | 2.283 ± 0.142 ms | 2.256 ms | 6.21% | 2.305 ± 0.156 ms | 6.78% | 439.33 MiB/s | 3.69 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_HwU64/65536` | 451.0 ± 27.8 ns | 444.9 ns | 6.15% | 454.7 ± 30.0 ns | 6.61% | 16.97 GiB/s | 145.74 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_HwU64/524288` | 3,449.6 ± 182.3 ns | 3,384.7 ns | 5.28% | 3,561.9 ± 283.0 ns | 7.95% | 17.73 GiB/s | 152.31 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_HwU64/8388608` | 58.04 ± 4.53 us | 56.01 us | 7.81% | 59.48 ± 5.34 us | 8.97% | 16.90 GiB/s | 145.18 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_SIMD/65536` | 297.9 ± 27.5 ns | 285.3 ns | 9.22% | 307.1 ± 36.1 ns | 11.75% | 25.77 GiB/s | 221.38 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_SIMD/524288` | 2,663.6 ± 257.2 ns | 2,602.5 ns | 9.66% | 2,669.4 ± 255.6 ns | 9.58% | 23.08 GiB/s | 198.27 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_SIMD/8388608` | 51.29 ± 5.02 us | 52.75 us | 9.79% | 51.57 ± 4.98 us | 9.66% | 19.19 GiB/s | 164.85 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_Arrow/65536` | 474.4 ± 53.0 ns | 482.7 ns | 11.17% | 490.9 ± 71.2 ns | 14.50% | 16.24 GiB/s | 139.51 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,986.6 ± 742.3 ns | 3,637.3 ns | 18.62% | 4,004.9 ± 737.8 ns | 18.42% | 15.73 GiB/s | 135.08 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 68.83 ± 8.05 us | 66.48 us | 11.70% | 68.97 ± 8.27 us | 11.99% | 14.33 GiB/s | 123.09 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BytesToBits_Scalar/65536` | 294.5 ± 10.7 us | 289.7 us | 3.62% | 295.1 ± 10.4 us | 3.51% | 238.97 MiB/s | 222.74 M/s | 8KB_L1 |
| `BM_BitmapOps_BytesToBits_Scalar/524288` | 2.737 ± 0.118 ms | 2.681 ms | 4.30% | 2.746 ± 0.117 ms | 4.27% | 205.83 MiB/s | 191.85 M/s | 64KB_L2 |
| `BM_BitmapOps_BytesToBits_Scalar/8388608` | 40.40 ± 2.17 ms | 40.53 ms | 5.38% | 40.92 ± 2.80 ms | 6.84% | 223.32 MiB/s | 208.15 M/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BytesToBits_SIMD/65536` | 2,293.7 ± 148.7 ns | 2,328.5 ns | 6.48% | 2,364.1 ± 191.2 ns | 8.09% | 30.04 GiB/s | 28.68 G/s | 8KB_L1 |
| `BM_BitmapOps_BytesToBits_SIMD/524288` | 18.74 ± 1.78 us | 17.91 us | 9.51% | 19.26 ± 2.17 us | 11.24% | 29.51 GiB/s | 28.17 G/s | 64KB_L2 |
| `BM_BitmapOps_BytesToBits_SIMD/8388608` | 604.1 ± 77.4 us | 596.4 us | 12.81% | 611.8 ± 77.9 us | 12.73% | 14.73 GiB/s | 14.06 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToBytes_Scalar/65536` | 30.58 ± 1.88 us | 29.53 us | 6.14% | 31.15 ± 2.39 us | 7.69% | 2.25 GiB/s | 2.15 G/s | 8KB_L1 |
| `BM_BitmapOps_BitsToBytes_Scalar/524288` | 248.7 ± 14.5 us | 251.7 us | 5.82% | 252.3 ± 14.7 us | 5.83% | 2.21 GiB/s | 2.11 G/s | 64KB_L2 |
| `BM_BitmapOps_BitsToBytes_Scalar/8388608` | 4.276 ± 0.160 ms | 4.299 ms | 3.74% | 4.339 ± 0.187 ms | 4.32% | 2.06 GiB/s | 1.96 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToBytes_SIMD/65536` | 2,050.9 ± 111.1 ns | 1,989.9 ns | 5.42% | 2,059.8 ± 109.9 ns | 5.34% | 33.55 GiB/s | 32.02 G/s | 8KB_L1 |
| `BM_BitmapOps_BitsToBytes_SIMD/524288` | 16.82 ± 0.49 us | 17.00 us | 2.90% | 16.94 ± 0.47 us | 2.77% | 32.68 GiB/s | 31.19 G/s | 64KB_L2 |
| `BM_BitmapOps_BitsToBytes_SIMD/8388608` | 598.1 ± 42.5 us | 603.5 us | 7.10% | 600.9 ± 42.0 us | 6.98% | 14.76 GiB/s | 14.09 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/1` | 716.6 ± 38.1 us | 712.5 us | 5.32% | 728.9 ± 53.6 us | 7.36% | 87.42 MiB/s | 733.32 M/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/10` | 1.187 ± 0.065 ms | 1.165 ms | 5.49% | 1.208 ± 0.074 ms | 6.13% | 52.78 MiB/s | 442.78 M/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/50` | 3.209 ± 0.224 ms | 3.057 ms | 6.98% | 3.242 ± 0.248 ms | 7.63% | 19.55 MiB/s | 164.02 M/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Scalar/8388608/10` | 18.39 ± 0.08 ms | 18.37 ms | 0.42% | 18.46 ± 0.12 ms | 0.64% | 54.39 MiB/s | 456.26 M/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/1` | 33.21 ± 0.16 us | 33.15 us | 0.49% | 33.38 ± 0.36 us | 1.08% | 1.84 GiB/s | 15.79 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/10` | 132.0 ± 1.2 us | 131.8 us | 0.90% | 134.7 ± 2.3 us | 1.70% | 473.63 MiB/s | 3.97 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/50` | 350.1 ± 1.5 us | 349.7 us | 0.43% | 351.9 ± 2.5 us | 0.72% | 178.50 MiB/s | 1.50 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/8388608/10` | 2.233 ± 0.006 ms | 2.229 ms | 0.27% | 2.235 ± 0.007 ms | 0.31% | 447.87 MiB/s | 3.76 G/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/1` | 81.97 ± 0.40 us | 81.80 us | 0.49% | 82.08 ± 0.52 us | 0.63% | 762.48 MiB/s | 6.40 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/10` | 102.8 ± 1.1 us | 102.7 us | 1.06% | 102.9 ± 1.1 us | 1.10% | 608.30 MiB/s | 5.10 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/50` | 101.6 ± 1.4 us | 100.9 us | 1.36% | 101.8 ± 1.6 us | 1.60% | 615.34 MiB/s | 5.16 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/8388608/10` | 1.687 ± 0.008 ms | 1.686 ms | 0.50% | 1.751 ± 0.082 ms | 4.67% | 592.83 MiB/s | 4.97 G/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/1` | 110.1 ± 0.7 us | 110.1 us | 0.59% | 111.9 ± 2.3 us | 2.04% | 567.82 MiB/s | 4.76 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/10` | 141.6 ± 0.5 us | 141.3 us | 0.38% | 141.8 ± 0.5 us | 0.39% | 441.47 MiB/s | 3.70 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/50` | 141.0 ± 0.3 us | 140.8 us | 0.22% | 141.1 ± 0.3 us | 0.24% | 443.41 MiB/s | 3.72 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/8388608/10` | 2.317 ± 0.003 ms | 2.316 ms | 0.14% | 2.318 ± 0.005 ms | 0.20% | 431.55 MiB/s | 3.62 G/s | 1MB_L3_DRAM density=10% |

### `bench_codec_string` (168 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BitPack4_Scalar/65536` | 38.08 ± 0.13 us | 38.04 us | 0.34% | 38.16 ± 0.11 us | 0.28% | 6.41 GiB/s | 1.72 G/s | - |
| `BM_BitPack4_SIMD/65536` | 5,821.6 ± 56.3 ns | 5,795.3 ns | 0.97% | 5,843.4 ± 82.8 ns | 1.42% | 41.94 GiB/s | 11.26 G/s | - |
| `BM_BitUnpack4_Scalar/65536` | 35.30 ± 0.47 us | 35.24 us | 1.33% | 35.56 ± 0.63 us | 1.78% | 6.92 GiB/s | 1.86 G/s | - |
| `BM_BitUnpack4_SIMD/65536` | 6,990.9 ± 242.5 ns | 6,902.5 ns | 3.47% | 7,039.9 ± 268.7 ns | 3.82% | 34.95 GiB/s | 9.38 G/s | - |
| `BM_BitPack12_Scalar/65536` | 50.76 ± 0.38 us | 50.64 us | 0.75% | 51.68 ± 2.24 us | 4.33% | 4.81 GiB/s | 1.29 G/s | - |
| `BM_BitPack12_SIMD/65536` | 13.04 ± 0.13 us | 13.02 us | 1.03% | 13.06 ± 0.16 us | 1.23% | 18.72 GiB/s | 5.03 G/s | - |
| `BM_BitUnpack12_Scalar/65536` | 51.11 ± 0.41 us | 51.29 us | 0.81% | 52.28 ± 1.83 us | 3.50% | 4.78 GiB/s | 1.28 G/s | - |
| `BM_BitUnpack12_SIMD/65536` | 11.31 ± 0.06 us | 11.27 us | 0.57% | 11.46 ± 0.34 us | 2.97% | 21.59 GiB/s | 5.80 G/s | - |
| `BM_ByteStreamSplitEncode_F32_Scalar/65536` | 125.7 ± 3.5 us | 127.8 us | 2.79% | 125.8 ± 3.4 us | 2.67% | 1.94 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Scalar/262144` | 502.8 ± 3.5 us | 501.8 us | 0.70% | 503.8 ± 3.5 us | 0.69% | 1.94 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_SIMD/65536` | 15.09 ± 0.25 us | 14.96 us | 1.65% | 15.13 ± 0.28 us | 1.85% | 16.18 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_SIMD/262144` | 90.36 ± 0.29 us | 90.43 us | 0.32% | 90.53 ± 0.45 us | 0.50% | 10.81 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Scalar/65536` | 112.5 ± 0.2 us | 112.5 us | 0.16% | 112.6 ± 0.2 us | 0.14% | 2.17 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Scalar/262144` | 466.2 ± 1.6 us | 465.9 us | 0.35% | 467.9 ± 2.5 us | 0.53% | 2.09 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_SIMD/65536` | 9,622.4 ± 52.9 ns | 9,591.6 ns | 0.55% | 9,643.2 ± 49.2 ns | 0.51% | 25.37 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_SIMD/262144` | 85.86 ± 4.32 us | 86.25 us | 5.03% | 86.03 ± 4.41 us | 5.12% | 11.40 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Scalar/65536` | 342.5 ± 1.3 us | 343.1 us | 0.38% | 343.2 ± 1.4 us | 0.40% | 1.43 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Scalar/262144` | 1.404 ± 0.009 ms | 1.404 ms | 0.61% | 1.407 ± 0.010 ms | 0.70% | 1.39 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_SIMD/65536` | 59.25 ± 1.01 us | 59.20 us | 1.70% | 59.36 ± 1.09 us | 1.83% | 8.24 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_SIMD/262144` | 256.3 ± 1.9 us | 256.8 us | 0.75% | 257.6 ± 4.2 us | 1.62% | 7.62 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Scalar/65536` | 233.3 ± 1.0 us | 232.7 us | 0.43% | 234.4 ± 2.9 us | 1.23% | 2.09 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Scalar/262144` | 949.1 ± 2.6 us | 948.9 us | 0.27% | 949.7 ± 2.9 us | 0.31% | 2.06 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_SIMD/65536` | 29.20 ± 0.20 us | 29.18 us | 0.68% | 29.24 ± 0.17 us | 0.59% | 16.72 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_SIMD/262144` | 177.4 ± 2.5 us | 178.9 us | 1.40% | 177.7 ± 2.6 us | 1.48% | 11.01 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Parquet/65536` | 48.38 ± 0.99 us | 48.42 us | 2.04% | 50.10 ± 3.09 us | 6.16% | 5.05 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Parquet/262144` | 254.3 ± 1.9 us | 253.7 us | 0.75% | 255.4 ± 2.5 us | 0.98% | 3.84 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Parquet/65536` | 25.15 ± 0.69 us | 25.32 us | 2.73% | 25.33 ± 0.88 us | 3.46% | 9.71 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Parquet/262144` | 120.9 ± 6.3 us | 119.5 us | 5.20% | 121.3 ± 6.5 us | 5.33% | 8.09 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Parquet/65536` | 161.6 ± 0.8 us | 161.2 us | 0.51% | 161.7 ± 0.8 us | 0.51% | 3.02 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Parquet/262144` | 701.7 ± 4.8 us | 698.9 us | 0.69% | 707.2 ± 13.3 us | 1.88% | 2.78 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Parquet/65536` | 82.53 ± 0.43 us | 82.34 us | 0.52% | 83.33 ± 0.96 us | 1.15% | 5.92 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Parquet/262144` | 337.1 ± 1.2 us | 336.4 us | 0.36% | 337.8 ± 1.7 us | 0.49% | 5.79 GiB/s | - | - |
| `BM_DeltaEncode_I32_Scalar/65536` | 50.63 ± 0.11 us | 50.59 us | 0.22% | 50.65 ± 0.12 us | 0.23% | 4.82 GiB/s | - | - |
| `BM_DeltaEncode_I32_Scalar/1048576` | 855.5 ± 5.2 us | 853.1 us | 0.61% | 857.6 ± 5.4 us | 0.63% | 4.57 GiB/s | - | - |
| `BM_DeltaEncode_I32_SIMD/65536` | 8,705.3 ± 15.6 ns | 8,710.3 ns | 0.18% | 8,713.1 ± 20.8 ns | 0.24% | 28.05 GiB/s | - | - |
| `BM_DeltaEncode_I32_SIMD/1048576` | 368.7 ± 2.5 us | 369.3 us | 0.67% | 370.3 ± 1.7 us | 0.46% | 10.59 GiB/s | - | - |
| `BM_DeltaDecode_I32_Scalar/65536` | 38.82 ± 0.21 us | 38.71 us | 0.54% | 39.08 ± 0.59 us | 1.51% | 6.29 GiB/s | - | - |
| `BM_DeltaDecode_I32_Scalar/1048576` | 709.4 ± 21.4 us | 696.2 us | 3.02% | 714.9 ± 24.9 us | 3.48% | 5.51 GiB/s | - | - |
| `BM_DeltaDecode_I32_SIMD/65536` | 18.45 ± 0.17 us | 18.40 us | 0.92% | 18.46 ± 0.18 us | 0.95% | 13.24 GiB/s | - | - |
| `BM_DeltaDecode_I32_SIMD/1048576` | 419.8 ± 4.6 us | 419.1 us | 1.10% | 420.5 ± 5.0 us | 1.19% | 9.30 GiB/s | - | - |
| `BM_DeltaEncode_I64_Scalar/65536` | 54.48 ± 0.41 us | 54.32 us | 0.75% | 55.03 ± 0.70 us | 1.27% | 8.96 GiB/s | - | - |
| `BM_DeltaEncode_I64_Scalar/1048576` | 1.020 ± 0.016 ms | 1.014 ms | 1.55% | 1.023 ± 0.019 ms | 1.82% | 7.66 GiB/s | - | - |
| `BM_DeltaEncode_I64_SIMD/65536` | 28.07 ± 0.14 us | 28.03 us | 0.50% | 28.24 ± 0.22 us | 0.78% | 17.40 GiB/s | - | - |
| `BM_DeltaEncode_I64_SIMD/1048576` | 794.9 ± 7.6 us | 794.7 us | 0.96% | 797.7 ± 9.2 us | 1.15% | 9.83 GiB/s | - | - |
| `BM_DeltaDecode_I64_Scalar/65536` | 51.77 ± 0.16 us | 51.77 us | 0.30% | 51.86 ± 0.20 us | 0.39% | 9.43 GiB/s | - | - |
| `BM_DeltaDecode_I64_Scalar/1048576` | 962.7 ± 16.9 us | 957.3 us | 1.75% | 964.0 ± 17.5 us | 1.81% | 8.12 GiB/s | - | - |
| `BM_DeltaDecode_I64_SIMD/65536` | 36.72 ± 0.22 us | 36.71 us | 0.59% | 37.00 ± 0.44 us | 1.18% | 13.30 GiB/s | - | - |
| `BM_DeltaDecode_I64_SIMD/1048576` | 848.2 ± 35.2 us | 827.6 us | 4.16% | 857.9 ± 54.0 us | 6.29% | 9.22 GiB/s | - | - |
| `BM_DictDecode_I64_Scalar/256` | 206.5 ± 0.9 us | 206.4 us | 0.44% | 210.3 ± 8.4 us | 3.99% | 9.46 GiB/s | 1.27 G/s | - |
| `BM_DictDecode_I64_Scalar/16384` | 235.6 ± 0.6 us | 235.5 us | 0.25% | 235.9 ± 0.8 us | 0.35% | 8.29 GiB/s | 1.11 G/s | - |
| `BM_DictDecode_I64_SIMD/256` | 773.7 ± 5.1 us | 775.0 us | 0.66% | 774.5 ± 4.4 us | 0.57% | 2.52 GiB/s | 338.82 M/s | - |
| `BM_DictDecode_I64_SIMD/16384` | 784.3 ± 2.2 us | 783.4 us | 0.27% | 784.8 ± 2.3 us | 0.29% | 2.49 GiB/s | 334.25 M/s | - |
| `BM_DictDecode_I64_ArrowTake/256` | 194.9 ± 0.4 us | 194.9 us | 0.19% | 195.1 ± 0.3 us | 0.17% | 10.02 GiB/s | 1.35 G/s | - |
| `BM_DictDecode_I64_ArrowTake/16384` | 252.6 ± 0.8 us | 252.7 us | 0.30% | 252.9 ± 0.8 us | 0.33% | 7.73 GiB/s | 1.04 G/s | - |
| `BM_DictDecode_F32_Scalar/256` | 160.3 ± 0.5 us | 160.4 us | 0.30% | 160.4 ± 0.5 us | 0.29% | 6.09 GiB/s | 1.64 G/s | - |
| `BM_DictDecode_F32_Scalar/16384` | 204.8 ± 0.8 us | 204.7 us | 0.39% | 205.3 ± 0.6 us | 0.28% | 4.77 GiB/s | 1.28 G/s | - |
| `BM_DictDecode_F32_SIMD/256` | 387.1 ± 1.8 us | 386.3 us | 0.46% | 387.9 ± 1.8 us | 0.47% | 2.52 GiB/s | 677.22 M/s | - |
| `BM_DictDecode_F32_SIMD/16384` | 397.5 ± 1.8 us | 396.7 us | 0.45% | 398.1 ± 1.5 us | 0.37% | 2.46 GiB/s | 659.57 M/s | - |
| `BM_DictDecode_F32_ArrowTake/256` | 219.9 ± 1.5 us | 219.2 us | 0.67% | 220.5 ± 1.8 us | 0.82% | 4.44 GiB/s | 1.19 G/s | - |
| `BM_DictDecode_F32_ArrowTake/16384` | 223.3 ± 0.4 us | 223.5 us | 0.18% | 224.0 ± 1.0 us | 0.45% | 4.37 GiB/s | 1.17 G/s | - |
| `BM_DictEncode_I64_StdMap/100` | 4.202 ± 0.015 ms | 4.201 ms | 0.36% | 4.225 ± 0.021 ms | 0.50% | 475.92 MiB/s | 62.38 M/s | - |
| `BM_DictEncode_I64_StdMap/10000` | 5.866 ± 0.019 ms | 5.877 ms | 0.33% | 5.884 ± 0.034 ms | 0.58% | 340.98 MiB/s | 44.69 M/s | - |
| `BM_DictEncode_I64_SwissSIMD/100` | 1.499 ± 0.022 ms | 1.492 ms | 1.45% | 1.549 ± 0.069 ms | 4.42% | 1.30 GiB/s | 174.88 M/s | - |
| `BM_DictEncode_I64_SwissSIMD/10000` | 2.181 ± 0.014 ms | 2.175 ms | 0.65% | 2.197 ± 0.014 ms | 0.64% | 917.03 MiB/s | 120.20 M/s | - |
| `BM_DictEncode_I64_Arrow/100` | 6.719 ± 0.041 ms | 6.731 ms | 0.61% | 6.760 ± 0.049 ms | 0.73% | 297.67 MiB/s | 39.02 M/s | - |
| `BM_DictEncode_I64_Arrow/10000` | 5.412 ± 0.090 ms | 5.450 ms | 1.67% | 5.535 ± 0.169 ms | 3.05% | 369.65 MiB/s | 48.45 M/s | - |
| `BM_RleEncode_I32_Scalar/4` | 771.6 ± 4.4 us | 770.2 us | 0.57% | 781.9 ± 8.7 us | 1.11% | 1.27 GiB/s | 339.77 M/s | runs=65578 |
| `BM_RleEncode_I32_Scalar/32` | 273.8 ± 2.3 us | 272.7 us | 0.85% | 276.7 ± 3.7 us | 1.35% | 3.57 GiB/s | 957.46 M/s | runs=8175 |
| `BM_RleEncode_I32_Scalar/256` | 150.9 ± 1.5 us | 151.0 us | 0.97% | 154.4 ± 3.9 us | 2.50% | 6.47 GiB/s | 1.74 G/s | runs=1012 |
| `BM_RleEncode_I32_SIMD/4` | 230.9 ± 1.2 us | 230.9 us | 0.51% | 231.9 ± 2.0 us | 0.87% | 4.23 GiB/s | 1.14 G/s | runs=65578 |
| `BM_RleEncode_I32_SIMD/32` | 98.94 ± 0.54 us | 98.79 us | 0.55% | 103.7 ± 4.8 us | 4.61% | 9.87 GiB/s | 2.65 G/s | runs=8175 |
| `BM_RleEncode_I32_SIMD/256` | 44.73 ± 0.48 us | 44.87 us | 1.08% | 45.57 ± 1.31 us | 2.88% | 21.83 GiB/s | 5.86 G/s | runs=1012 |
| `BM_RleDecode_I32_Scalar/4` | 741.5 ± 6.4 us | 738.6 us | 0.87% | 750.3 ± 20.9 us | 2.79% | 1.32 GiB/s | 353.55 M/s | runs=65578 |
| `BM_RleDecode_I32_Scalar/32` | 201.7 ± 1.7 us | 201.4 us | 0.86% | 205.5 ± 9.3 us | 4.52% | 4.84 GiB/s | 1.30 G/s | runs=8175 |
| `BM_RleDecode_I32_Scalar/256` | 118.4 ± 0.7 us | 118.2 us | 0.63% | 119.5 ± 2.3 us | 1.93% | 8.25 GiB/s | 2.21 G/s | runs=1012 |
| `BM_RleDecode_I32_SIMD/4` | 536.4 ± 2.7 us | 536.8 us | 0.50% | 545.1 ± 7.3 us | 1.34% | 1.82 GiB/s | 488.71 M/s | runs=65578 |
| `BM_RleDecode_I32_SIMD/32` | 115.5 ± 0.3 us | 115.4 us | 0.30% | 115.8 ± 0.6 us | 0.53% | 8.45 GiB/s | 2.27 G/s | runs=8175 |
| `BM_RleDecode_I32_SIMD/256` | 41.26 ± 0.25 us | 41.27 us | 0.62% | 41.86 ± 0.58 us | 1.39% | 23.67 GiB/s | 6.35 G/s | runs=1012 |
| `BM_LZ4_Compress/65536` | 67.15 ± 0.43 us | 66.87 us | 0.64% | 67.98 ± 1.25 us | 1.83% | 930.84 MiB/s | - | ratio=4.13x |
| `BM_LZ4_Compress/1048576` | 1.512 ± 0.012 ms | 1.507 ms | 0.82% | 1.523 ± 0.019 ms | 1.24% | 661.48 MiB/s | - | ratio=4.59x |
| `BM_LZ4_Decompress/65536` | 20.00 ± 0.06 us | 20.01 us | 0.32% | 20.03 ± 0.04 us | 0.22% | 3.05 GiB/s | - | ratio=4.13x |
| `BM_LZ4_Decompress/1048576` | 318.7 ± 1.6 us | 318.7 us | 0.51% | 320.0 ± 3.2 us | 0.99% | 3.06 GiB/s | - | ratio=4.59x |
| `BM_Snappy_Compress/65536` | 63.86 ± 0.44 us | 63.92 us | 0.69% | 64.71 ± 1.13 us | 1.74% | 978.76 MiB/s | - | ratio=4.33x |
| `BM_Snappy_Compress/1048576` | 1.296 ± 0.007 ms | 1.294 ms | 0.54% | 1.298 ± 0.007 ms | 0.53% | 771.38 MiB/s | - | ratio=4.30x |
| `BM_Snappy_Decompress/65536` | 66.77 ± 0.35 us | 66.79 us | 0.52% | 66.80 ± 0.35 us | 0.53% | 936.01 MiB/s | - | ratio=4.33x |
| `BM_Snappy_Decompress/1048576` | 1.106 ± 0.006 ms | 1.104 ms | 0.51% | 1.109 ± 0.008 ms | 0.75% | 904.02 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 66.81 ± 0.28 us | 66.73 us | 0.42% | 66.88 ± 0.33 us | 0.49% | 935.54 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.515 ± 0.006 ms | 1.513 ms | 0.40% | 1.517 ± 0.007 ms | 0.43% | 660.09 MiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.10 ± 0.19 us | 20.08 us | 0.95% | 20.12 ± 0.18 us | 0.88% | 3.04 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 319.0 ± 1.5 us | 318.6 us | 0.47% | 319.1 ± 1.5 us | 0.46% | 3.06 GiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 73.06 ± 0.43 us | 73.09 us | 0.60% | 73.10 ± 0.43 us | 0.59% | 855.54 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.550 ± 0.020 ms | 1.537 ms | 1.32% | 1.555 ± 0.027 ms | 1.72% | 645.22 MiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 20.60 ± 0.12 us | 20.53 us | 0.56% | 20.62 ± 0.13 us | 0.64% | 2.96 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 333.4 ± 3.0 us | 333.1 us | 0.90% | 334.1 ± 3.2 us | 0.97% | 2.93 GiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_Snappy_Compress/65536` | 63.51 ± 0.30 us | 63.49 us | 0.48% | 63.54 ± 0.32 us | 0.51% | 984.13 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.294 ± 0.004 ms | 1.294 ms | 0.29% | 1.296 ± 0.005 ms | 0.39% | 772.84 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 66.46 ± 0.35 us | 66.37 us | 0.53% | 67.35 ± 1.45 us | 2.15% | 940.50 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.106 ± 0.002 ms | 1.106 ms | 0.16% | 1.108 ± 0.003 ms | 0.29% | 903.98 MiB/s | - | ratio=4.30x |
| `BM_Fixed16Eq_Scalar/65536` | 441.9 ± 6.9 us | 441.2 us | 1.55% | 443.1 ± 7.1 us | 1.60% | 4.42 GiB/s | 148.32 M/s | - |
| `BM_Fixed16Eq_Memcmp/65536` | 97.53 ± 0.75 us | 97.66 us | 0.77% | 97.78 ± 0.74 us | 0.76% | 20.03 GiB/s | 671.98 M/s | - |
| `BM_Fixed16Eq_SIMD/65536` | 118.4 ± 1.7 us | 118.1 us | 1.45% | 118.6 ± 1.9 us | 1.56% | 16.49 GiB/s | 553.42 M/s | - |
| `BM_Fixed16Eq_Arrow/65536` | 361.8 ± 2.0 us | 362.1 us | 0.56% | 362.2 ± 1.7 us | 0.47% | 5.40 GiB/s | 181.13 M/s | - |
| `BM_Fixed16Cmp_Scalar/65536` | 535.7 ± 2.2 us | 535.3 us | 0.41% | 535.9 ± 2.3 us | 0.43% | 3.65 GiB/s | 122.33 M/s | - |
| `BM_Fixed16Cmp_Memcmp/65536` | 496.6 ± 2.4 us | 496.1 us | 0.47% | 496.9 ± 2.4 us | 0.49% | 3.93 GiB/s | 131.97 M/s | - |
| `BM_Fixed16Cmp_SIMD/65536` | 111.5 ± 2.2 us | 110.2 us | 1.97% | 111.6 ± 2.1 us | 1.90% | 17.52 GiB/s | 587.72 M/s | - |
| `BM_VarlenStrEq_Scalar/65536` | 1.799 ± 0.014 ms | 1.796 ms | 0.77% | 1.801 ± 0.015 ms | 0.85% | 1.91 GiB/s | 36.43 M/s | - |
| `BM_VarlenStrEq_Memcmp/65536` | 433.8 ± 8.7 us | 428.0 us | 2.00% | 435.2 ± 9.2 us | 2.12% | 7.93 GiB/s | 151.12 M/s | - |
| `BM_VarlenStrEq_SIMD/65536` | 474.1 ± 4.7 us | 475.4 us | 0.98% | 474.2 ± 4.6 us | 0.96% | 7.25 GiB/s | 138.25 M/s | - |
| `BM_VarlenStrEq_Arrow/65536` | 495.4 ± 7.5 us | 492.4 us | 1.52% | 495.7 ± 8.0 us | 1.62% | 6.94 GiB/s | 132.32 M/s | - |
| `BM_SubstrSearch_Scalar/65536/4` | 44.09 ± 1.58 us | 44.03 us | 3.59% | 44.11 ± 1.58 us | 3.59% | 1.39 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/65536/8` | 43.37 ± 0.24 us | 43.29 us | 0.55% | 43.41 ± 0.21 us | 0.49% | 1.41 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/65536/16` | 43.38 ± 0.28 us | 43.25 us | 0.65% | 43.43 ± 0.28 us | 0.64% | 1.41 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/4` | 700.7 ± 4.1 us | 699.4 us | 0.59% | 703.1 ± 2.9 us | 0.42% | 1.39 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/8` | 701.0 ± 4.3 us | 703.0 us | 0.62% | 702.9 ± 6.8 us | 0.96% | 1.39 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/16` | 719.4 ± 14.4 us | 720.3 us | 2.01% | 720.4 ± 14.2 us | 1.98% | 1.36 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/4` | 28.83 ± 0.33 us | 28.70 us | 1.13% | 28.89 ± 0.35 us | 1.20% | 2.12 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/8` | 12.53 ± 0.07 us | 12.55 us | 0.53% | 12.54 ± 0.06 us | 0.48% | 4.87 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/16` | 5,783.1 ± 27.1 ns | 5,786.3 ns | 0.47% | 5,791.2 ± 33.5 ns | 0.58% | 10.55 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/4` | 490.2 ± 17.9 us | 494.9 us | 3.66% | 497.7 ± 24.0 us | 4.83% | 1.99 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/8` | 203.8 ± 1.6 us | 203.7 us | 0.80% | 204.5 ± 1.5 us | 0.74% | 4.79 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/16` | 95.57 ± 0.98 us | 96.02 us | 1.02% | 97.26 ± 3.10 us | 3.19% | 10.22 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/4` | 34.75 ± 0.48 us | 34.59 us | 1.39% | 35.33 ± 1.16 us | 3.28% | 1.76 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/8` | 18.41 ± 0.38 us | 18.31 us | 2.05% | 18.61 ± 0.41 us | 2.23% | 3.32 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/16` | 34.69 ± 0.47 us | 34.81 us | 1.36% | 35.41 ± 1.73 us | 4.89% | 1.76 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/4` | 581.4 ± 29.3 us | 562.3 us | 5.05% | 582.2 ± 30.3 us | 5.20% | 1.68 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/8` | 296.3 ± 4.2 us | 294.3 us | 1.40% | 297.0 ± 4.3 us | 1.44% | 3.30 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/16` | 561.6 ± 7.3 us | 559.2 us | 1.30% | 563.7 ± 7.2 us | 1.28% | 1.74 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/4` | 5,045.1 ± 47.5 ns | 5,041.6 ns | 0.94% | 5,061.4 ± 66.1 ns | 1.31% | 12.10 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/8` | 4,063.9 ± 52.3 ns | 4,041.9 ns | 1.29% | 4,138.4 ± 121.4 ns | 2.93% | 15.02 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/16` | 6,062.0 ± 58.6 ns | 6,082.8 ns | 0.97% | 6,106.1 ± 93.8 ns | 1.54% | 10.07 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/4` | 80.78 ± 0.22 us | 80.69 us | 0.27% | 80.88 ± 0.30 us | 0.37% | 12.09 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/8` | 64.50 ± 0.54 us | 64.27 us | 0.83% | 64.67 ± 0.56 us | 0.87% | 15.14 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/16` | 98.49 ± 0.85 us | 98.57 us | 0.87% | 99.14 ± 1.17 us | 1.18% | 9.92 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/4` | 11.85 ± 0.03 us | 11.86 us | 0.25% | 11.90 ± 0.05 us | 0.43% | 5.15 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/8` | 6,072.7 ± 24.7 ns | 6,064.6 ns | 0.41% | 6,089.6 ± 22.2 ns | 0.36% | 10.05 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/16` | 3,962.8 ± 45.5 ns | 3,940.3 ns | 1.15% | 3,975.6 ± 64.3 ns | 1.62% | 15.40 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/4` | 192.7 ± 1.5 us | 192.1 us | 0.78% | 193.9 ± 3.1 us | 1.60% | 5.07 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/8` | 100.8 ± 1.1 us | 100.7 us | 1.11% | 101.4 ± 1.9 us | 1.87% | 9.69 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/16` | 66.05 ± 1.08 us | 65.67 us | 1.64% | 66.59 ± 1.34 us | 2.01% | 14.79 GiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/4` | 261.2 ± 15.3 us | 268.7 us | 5.87% | 261.5 ± 15.1 us | 5.78% | 239.94 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/8` | 247.7 ± 2.6 us | 248.1 us | 1.05% | 248.1 ± 2.8 us | 1.12% | 252.30 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/16` | 271.2 ± 1.9 us | 271.2 us | 0.69% | 271.4 ± 1.8 us | 0.66% | 230.44 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/4` | 4.239 ± 0.028 ms | 4.229 ms | 0.65% | 4.244 ± 0.035 ms | 0.82% | 235.93 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.871 ± 0.025 ms | 3.861 ms | 0.63% | 3.947 ± 0.112 ms | 2.84% | 258.31 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.966 ± 0.170 ms | 3.859 ms | 4.28% | 4.122 ± 0.249 ms | 6.03% | 252.50 MiB/s | - | - |
| `BM_StringSplit_Scalar/65536` | 110.3 ± 10.4 us | 116.5 us | 9.44% | 111.8 ± 10.9 us | 9.75% | 570.99 MiB/s | 64.62 M/s | - |
| `BM_StringSplit_Scalar/1048576` | 1.694 ± 0.118 ms | 1.650 ms | 6.95% | 1.767 ± 0.129 ms | 7.32% | 592.37 MiB/s | 65.56 M/s | - |
| `BM_StringSplit_SIMD/65536` | 14.67 ± 0.26 us | 14.56 us | 1.79% | 14.86 ± 0.57 us | 3.85% | 4.16 GiB/s | 482.11 M/s | - |
| `BM_StringSplit_SIMD/1048576` | 257.3 ± 4.7 us | 254.6 us | 1.84% | 257.7 ± 5.3 us | 2.04% | 3.80 GiB/s | 430.19 M/s | - |
| `BM_StringSplit_Arrow/65536` | 279.4 ± 2.8 us | 279.4 us | 1.00% | 280.0 ± 3.0 us | 1.06% | 223.72 MiB/s | - | - |
| `BM_StringSplit_Arrow/1048576` | 4.331 ± 0.078 ms | 4.307 ms | 1.79% | 4.372 ± 0.162 ms | 3.70% | 230.94 MiB/s | - | - |
| `BM_LikeMatch_Scalar/0` | 2.343 ± 0.025 ms | 2.332 ms | 1.09% | 2.355 ± 0.045 ms | 1.90% | 320.56 MiB/s | 6.99 M/s | %needle% hits=1093 |
| `BM_LikeMatch_Scalar/1` | 151.3 ± 6.6 us | 149.5 us | 4.35% | 154.2 ± 10.8 us | 7.00% | 4.85 GiB/s | 108.42 M/s | prefix% hits=928 |
| `BM_LikeMatch_Scalar/2` | 2.384 ± 0.082 ms | 2.346 ms | 3.46% | 2.397 ± 0.092 ms | 3.82% | 315.24 MiB/s | 6.88 M/s | %suffix hits=913 |
| `BM_LikeMatch_Scalar/3` | 2.428 ± 0.051 ms | 2.410 ms | 2.08% | 2.439 ± 0.059 ms | 2.40% | 309.34 MiB/s | 6.75 M/s | %foo%bar% hits=864 |
| `BM_LikeMatch_SIMD/0` | 120.8 ± 0.8 us | 120.3 us | 0.65% | 120.9 ± 0.7 us | 0.60% | 6.07 GiB/s | 135.68 M/s | %needle% hits=1093 |
| `BM_LikeMatch_SIMD/1` | 34.15 ± 0.15 us | 34.09 us | 0.43% | 34.19 ± 0.14 us | 0.40% | 21.48 GiB/s | 479.84 M/s | prefix% hits=928 |
| `BM_LikeMatch_SIMD/2` | 40.10 ± 0.75 us | 39.83 us | 1.87% | 40.15 ± 0.78 us | 1.94% | 18.29 GiB/s | 408.74 M/s | %suffix hits=913 |
| `BM_LikeMatch_SIMD/3` | 257.9 ± 2.2 us | 257.1 us | 0.86% | 258.2 ± 2.3 us | 0.88% | 2.84 GiB/s | 63.52 M/s | %foo%bar% hits=864 |
| `BM_LikeMatch_Arrow/0` | 2.605 ± 0.013 ms | 2.601 ms | 0.51% | 2.605 ± 0.013 ms | 0.50% | 288.30 MiB/s | 6.29 M/s | %needle% |
| `BM_LikeMatch_Arrow/1` | 105.0 ± 0.6 us | 104.9 us | 0.57% | 105.4 ± 0.6 us | 0.52% | 6.99 GiB/s | 156.09 M/s | prefix% |
| `BM_LikeMatch_Arrow/2` | 143.3 ± 0.6 us | 143.4 us | 0.40% | 143.6 ± 0.6 us | 0.42% | 5.12 GiB/s | 114.35 M/s | %suffix |
| `BM_LikeMatch_Arrow/3` | 3.977 ± 0.021 ms | 3.968 ms | 0.53% | 3.985 ± 0.032 ms | 0.81% | 188.80 MiB/s | 4.12 M/s | %foo%bar% |
| `BM_RegexMatch_StdRegex` | 8.229 ± 0.068 ms | 8.211 ms | 0.83% | 8.251 ± 0.102 ms | 1.24% | 41.92 MiB/s | 497.75 K/s | hits=205 |
| `BM_RegexMatch_SIMDPrefilter_StdRegex` | 1.394 ± 0.002 ms | 1.395 ms | 0.16% | 1.395 ± 0.003 ms | 0.18% | 247.41 MiB/s | 2.94 M/s | hits=205 |
| `BM_RegexMatch_RE2` | 502.4 ± 4.1 us | 500.8 us | 0.81% | 509.0 ± 15.8 us | 3.10% | 686.64 MiB/s | 8.15 M/s | hits=205 |
| `BM_RegexMatch_SIMDPrefilter_RE2` | 131.8 ± 0.8 us | 131.8 us | 0.60% | 137.9 ± 4.8 us | 3.50% | 2.56 GiB/s | 31.09 M/s | hits=205 |
| `BM_RegexMatch_Arrow` | 568.5 ± 9.1 us | 569.2 us | 1.61% | 605.9 ± 32.8 us | 5.42% | 606.86 MiB/s | 7.21 M/s | - |

### `bench_hashtable_bloom` (78 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_CtrlTagMatch16_Scalar/65536` | 745.0 ± 5.1 us | 745.1 us | 0.68% | 752.5 ± 8.3 us | 1.10% | 1.31 GiB/s | 87.97 M/s | 16B-group |
| `BM_CtrlTagMatch16_SwissSIMD/65536` | 95.66 ± 0.77 us | 95.45 us | 0.81% | 96.41 ± 1.12 us | 1.16% | 10.21 GiB/s | 685.12 M/s | 16B-group |
| `BM_CtrlTagMatch32_AVX2DualGroup/65536` | 60.08 ± 0.59 us | 60.45 us | 0.98% | 60.66 ± 0.67 us | 1.11% | 16.26 GiB/s | 1.09 G/s | 32B-dual-group |
| `BM_F14TagMatch14_Scalar/65536` | 751.7 ± 8.1 us | 747.9 us | 1.07% | 764.9 ± 16.1 us | 2.10% | 1.30 GiB/s | 87.19 M/s | 14-slot-F14 |
| `BM_F14TagMatch14_SIMD/65536` | 156.7 ± 1.6 us | 156.8 us | 1.01% | 159.6 ± 5.0 us | 3.11% | 6.23 GiB/s | 418.35 M/s | 14-slot-F14 |
| `BM_F14TagMatch14_AVX2DualChunk/65536` | 78.86 ± 0.44 us | 78.65 us | 0.55% | 79.22 ± 0.59 us | 0.74% | 12.38 GiB/s | 831.05 M/s | 14-slot-F14-dual |
| `BM_HashTableProbe_StdUnorderedMap/4096/50/10` | 1.749 ± 0.008 ms | 1.746 ms | 0.48% | 1.753 ± 0.009 ms | 0.53% | - | 37.47 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/4096/50/90` | 913.7 ± 1.4 us | 914.4 us | 0.16% | 915.2 ± 2.2 us | 0.24% | - | 71.73 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/4096/85/10` | 2.245 ± 0.009 ms | 2.241 ms | 0.39% | 2.259 ± 0.029 ms | 1.30% | - | 29.19 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/4096/85/90` | 1.551 ± 0.005 ms | 1.549 ms | 0.35% | 1.553 ± 0.008 ms | 0.49% | - | 42.26 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/262144/50/10` | 2.843 ± 0.048 ms | 2.839 ms | 1.70% | 2.858 ± 0.054 ms | 1.91% | - | 23.05 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/262144/50/90` | 1.848 ± 0.021 ms | 1.845 ms | 1.12% | 1.849 ± 0.021 ms | 1.15% | - | 35.47 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/262144/85/10` | 5.600 ± 0.320 ms | 5.652 ms | 5.71% | 5.646 ± 0.371 ms | 6.57% | - | 11.74 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/262144/85/90` | 3.659 ± 0.067 ms | 3.667 ms | 1.84% | 3.663 ± 0.068 ms | 1.84% | - | 17.91 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/50/10` | 1.194 ± 0.083 ms | 1.144 ms | 6.95% | 1.289 ± 0.203 ms | 15.73% | - | 55.09 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/50/90` | 850.2 ± 35.3 us | 834.4 us | 4.15% | 854.8 ± 40.5 us | 4.74% | - | 77.18 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/85/10` | 2.145 ± 0.019 ms | 2.153 ms | 0.89% | 2.152 ± 0.026 ms | 1.21% | - | 30.56 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/85/90` | 1.427 ± 0.106 ms | 1.361 ms | 7.45% | 1.443 ± 0.123 ms | 8.55% | - | 46.13 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/50/10` | 1.376 ± 0.010 ms | 1.377 ms | 0.70% | 1.398 ± 0.035 ms | 2.48% | - | 47.62 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/50/90` | 950.8 ± 5.1 us | 948.7 us | 0.54% | 987.6 ± 15.6 us | 1.58% | - | 68.93 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/85/10` | 3.275 ± 0.019 ms | 3.270 ms | 0.58% | 3.280 ± 0.023 ms | 0.72% | - | 20.01 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/85/90` | 1.810 ± 0.040 ms | 1.793 ms | 2.20% | 1.814 ± 0.039 ms | 2.15% | - | 36.22 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/4096/50/10` | 523.8 ± 0.6 us | 523.9 us | 0.12% | 527.6 ± 2.3 us | 0.44% | - | 125.13 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/4096/50/90` | 489.8 ± 3.0 us | 489.2 us | 0.60% | 492.1 ± 5.2 us | 1.06% | - | 133.80 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/4096/85/10` | 1.278 ± 0.004 ms | 1.278 ms | 0.32% | 1.292 ± 0.012 ms | 0.90% | - | 51.27 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/4096/85/90` | 685.1 ± 4.4 us | 684.4 us | 0.64% | 691.9 ± 11.2 us | 1.62% | - | 95.66 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/262144/50/10` | 689.8 ± 6.5 us | 690.6 us | 0.95% | 693.2 ± 8.5 us | 1.23% | - | 95.01 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/262144/50/90` | 766.5 ± 24.5 us | 749.6 us | 3.19% | 772.9 ± 29.7 us | 3.84% | - | 85.56 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/262144/85/10` | 1.652 ± 0.022 ms | 1.640 ms | 1.35% | 1.660 ± 0.019 ms | 1.16% | - | 39.67 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/262144/85/90` | 986.1 ± 10.8 us | 983.1 us | 1.10% | 994.6 ± 14.8 us | 1.49% | - | 66.47 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/4096/50/10` | 580.9 ± 2.9 us | 579.9 us | 0.50% | 593.3 ± 16.0 us | 2.70% | - | 112.82 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/4096/50/90` | 576.2 ± 8.2 us | 577.9 us | 1.43% | 634.8 ± 50.2 us | 7.91% | - | 113.76 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/4096/85/10` | 1.226 ± 0.002 ms | 1.226 ms | 0.15% | 1.227 ± 0.003 ms | 0.24% | - | 53.46 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/4096/85/90` | 812.8 ± 2.3 us | 812.9 us | 0.28% | 813.0 ± 2.4 us | 0.30% | - | 80.63 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/262144/50/10` | 672.0 ± 1.0 us | 671.9 us | 0.15% | 673.1 ± 1.6 us | 0.24% | - | 97.53 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/262144/50/90` | 767.5 ± 15.9 us | 762.1 us | 2.07% | 768.0 ± 15.9 us | 2.07% | - | 85.42 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/262144/85/10` | 1.516 ± 0.004 ms | 1.518 ms | 0.28% | 1.517 ± 0.005 ms | 0.33% | - | 43.22 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/262144/85/90` | 1.107 ± 0.010 ms | 1.103 ms | 0.95% | 1.108 ± 0.011 ms | 1.00% | - | 59.19 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/50/10` | 455.3 ± 4.6 us | 453.7 us | 1.02% | 455.4 ± 4.6 us | 1.00% | - | 143.94 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/50/90` | 421.8 ± 2.1 us | 421.7 us | 0.51% | 422.1 ± 2.2 us | 0.51% | - | 155.38 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/85/10` | 1.097 ± 0.002 ms | 1.096 ms | 0.22% | 1.099 ± 0.005 ms | 0.44% | - | 59.74 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/85/90` | 586.2 ± 3.3 us | 584.6 us | 0.57% | 586.7 ± 3.3 us | 0.57% | - | 111.80 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/50/10` | 672.0 ± 20.5 us | 670.1 us | 3.05% | 674.6 ± 22.9 us | 3.40% | - | 97.60 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/50/90` | 693.8 ± 13.4 us | 688.7 us | 1.93% | 698.9 ± 22.5 us | 3.22% | - | 94.49 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/85/10` | 1.312 ± 0.010 ms | 1.309 ms | 0.74% | 1.313 ± 0.012 ms | 0.91% | - | 49.97 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/85/90` | 862.9 ± 6.9 us | 861.4 us | 0.80% | 864.5 ± 8.5 us | 0.98% | - | 75.95 M/s | L3 load=85% hit=90% |
| `BM_BloomInsert_StandardScalarK7/65536` | 917.9 ± 2.8 us | 918.8 us | 0.30% | 920.0 ± 4.4 us | 0.48% | 1.06 GiB/s | 142.80 M/s | 64KB(L2) |
| `BM_BloomInsert_StandardScalarK7/4194304` | 2.329 ± 0.078 ms | 2.331 ms | 3.37% | 2.330 ± 0.078 ms | 3.33% | 429.82 MiB/s | 56.34 M/s | 4MB(L3) |
| `BM_BloomInsert_ParquetSBBF_Scalar/65536` | 852.2 ± 3.8 us | 850.6 us | 0.45% | 852.9 ± 3.5 us | 0.42% | 1.15 GiB/s | 153.80 M/s | 64KB(L2) |
| `BM_BloomInsert_ParquetSBBF_Scalar/4194304` | 1.622 ± 0.049 ms | 1.604 ms | 3.00% | 1.623 ± 0.050 ms | 3.07% | 616.84 MiB/s | 80.85 M/s | 4MB(L3) |
| `BM_BloomInsert_ParquetSBBF_SIMD/65536` | 225.6 ± 0.6 us | 225.9 us | 0.28% | 225.8 ± 0.6 us | 0.29% | 4.33 GiB/s | 581.02 M/s | 64KB(L2) |
| `BM_BloomInsert_ParquetSBBF_SIMD/4194304` | 441.1 ± 1.2 us | 441.3 us | 0.28% | 441.4 ± 1.3 us | 0.28% | 2.21 GiB/s | 297.18 M/s | 4MB(L3) |
| `BM_BloomInsert_VeloxDoris_PrefetchUnrolled/65536` | 244.9 ± 1.0 us | 244.6 us | 0.41% | 246.1 ± 3.5 us | 1.41% | 3.99 GiB/s | 535.20 M/s | 64KB(L2) |
| `BM_BloomInsert_VeloxDoris_PrefetchUnrolled/4194304` | 364.0 ± 7.7 us | 359.6 us | 2.11% | 364.3 ± 7.4 us | 2.04% | 2.68 GiB/s | 360.18 M/s | 4MB(L3) |
| `BM_BloomProbe_StandardScalarK7/65536/1` | 1.875 ± 0.007 ms | 1.877 ms | 0.37% | 1.875 ± 0.008 ms | 0.40% | 533.48 MiB/s | 69.92 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_StandardScalarK7/65536/50` | 1.593 ± 0.015 ms | 1.584 ms | 0.93% | 1.601 ± 0.027 ms | 1.67% | 627.83 MiB/s | 82.29 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_StandardScalarK7/65536/100` | 842.3 ± 7.5 us | 843.8 us | 0.89% | 876.3 ± 26.5 us | 3.03% | 1.16 GiB/s | 155.63 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_StandardScalarK7/4194304/1` | 2.829 ± 0.032 ms | 2.824 ms | 1.12% | 2.869 ± 0.028 ms | 0.97% | 353.50 MiB/s | 46.33 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_StandardScalarK7/4194304/50` | 2.833 ± 0.036 ms | 2.828 ms | 1.28% | 2.870 ± 0.044 ms | 1.53% | 352.97 MiB/s | 46.26 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_StandardScalarK7/4194304/100` | 2.215 ± 0.069 ms | 2.210 ms | 3.11% | 2.225 ± 0.065 ms | 2.93% | 451.76 MiB/s | 59.21 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/1` | 2.072 ± 0.017 ms | 2.071 ms | 0.80% | 2.090 ± 0.038 ms | 1.81% | 482.74 MiB/s | 63.27 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/50` | 1.683 ± 0.010 ms | 1.678 ms | 0.59% | 1.696 ± 0.032 ms | 1.87% | 594.17 MiB/s | 77.88 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/100` | 929.5 ± 4.7 us | 927.7 us | 0.50% | 995.9 ± 12.4 us | 1.25% | 1.05 GiB/s | 141.02 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/1` | 2.500 ± 0.016 ms | 2.496 ms | 0.64% | 2.502 ± 0.017 ms | 0.70% | 399.98 MiB/s | 52.43 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/50` | 2.493 ± 0.009 ms | 2.490 ms | 0.34% | 2.496 ± 0.008 ms | 0.30% | 401.06 MiB/s | 52.57 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/100` | 1.565 ± 0.013 ms | 1.564 ms | 0.86% | 1.588 ± 0.025 ms | 1.59% | 639.03 MiB/s | 83.76 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/1` | 324.8 ± 4.6 us | 324.9 us | 1.43% | 348.2 ± 17.2 us | 4.93% | 3.01 GiB/s | 403.58 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/50` | 323.7 ± 1.6 us | 324.0 us | 0.50% | 328.4 ± 7.7 us | 2.35% | 3.02 GiB/s | 404.87 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/100` | 322.9 ± 1.2 us | 322.9 us | 0.38% | 338.9 ± 11.4 us | 3.38% | 3.02 GiB/s | 405.94 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/1` | 559.5 ± 2.1 us | 559.2 us | 0.38% | 610.7 ± 12.5 us | 2.04% | 1.75 GiB/s | 234.27 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/50` | 561.4 ± 9.6 us | 561.5 us | 1.70% | 603.3 ± 36.4 us | 6.04% | 1.74 GiB/s | 233.53 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/100` | 548.0 ± 4.0 us | 546.6 us | 0.73% | 566.3 ± 25.2 us | 4.46% | 1.78 GiB/s | 239.17 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/1` | 349.4 ± 2.9 us | 350.2 us | 0.83% | 371.4 ± 16.1 us | 4.33% | 2.80 GiB/s | 375.14 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/50` | 348.3 ± 0.7 us | 348.2 us | 0.19% | 374.5 ± 4.1 us | 1.09% | 2.80 GiB/s | 376.35 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/100` | 349.4 ± 1.7 us | 348.5 us | 0.50% | 392.2 ± 6.6 us | 1.69% | 2.80 GiB/s | 375.19 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/1` | 416.3 ± 1.4 us | 415.4 us | 0.34% | 460.2 ± 11.9 us | 2.59% | 2.35 GiB/s | 314.85 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/50` | 397.0 ± 12.8 us | 394.6 us | 3.22% | 420.1 ± 27.4 us | 6.52% | 2.46 GiB/s | 330.43 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/100` | 406.5 ± 5.4 us | 407.0 us | 1.32% | 425.7 ± 26.4 us | 6.20% | 2.40 GiB/s | 322.50 M/s | 4MB(L3) hit=100% |

### `bench_sort_vector` (159 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_SortI32_Std/4096/0` | 222.9 ± 0.4 us | 222.8 us | 0.17% | 226.0 ± 5.8 us | 2.55% | 70.09 MiB/s | 18.37 M/s | random |
| `BM_SortI32_Std/65536/0` | 5.123 ± 0.035 ms | 5.114 ms | 0.69% | 5.178 ± 0.080 ms | 1.55% | 48.80 MiB/s | 12.79 M/s | random |
| `BM_SortI32_Std/524288/0` | 48.57 ± 0.10 ms | 48.55 ms | 0.20% | 48.59 ± 0.10 ms | 0.20% | 41.17 MiB/s | 10.79 M/s | random |
| `BM_SortI32_Std/4096/1` | 47.37 ± 2.41 us | 46.48 us | 5.09% | 47.58 ± 2.47 us | 5.19% | 330.50 MiB/s | 86.64 M/s | nearly_sorted |
| `BM_SortI32_Std/65536/1` | 1.102 ± 0.011 ms | 1.096 ms | 1.03% | 1.107 ± 0.022 ms | 1.96% | 226.79 MiB/s | 59.45 M/s | nearly_sorted |
| `BM_SortI32_Std/524288/1` | 10.04 ± 0.03 ms | 10.03 ms | 0.26% | 10.05 ± 0.02 ms | 0.23% | 199.14 MiB/s | 52.20 M/s | nearly_sorted |
| `BM_SortI32_Std/4096/2` | 109.7 ± 0.6 us | 109.4 us | 0.54% | 109.8 ± 0.7 us | 0.66% | 142.42 MiB/s | 37.33 M/s | many_duplicates |
| `BM_SortI32_Std/65536/2` | 2.322 ± 0.007 ms | 2.320 ms | 0.31% | 2.325 ± 0.009 ms | 0.40% | 107.66 MiB/s | 28.22 M/s | many_duplicates |
| `BM_SortI32_Std/524288/2` | 20.16 ± 0.09 ms | 20.12 ms | 0.44% | 20.17 ± 0.10 ms | 0.48% | 99.22 MiB/s | 26.01 M/s | many_duplicates |
| `BM_SortI32_SIMD/4096/0` | 41.95 ± 0.60 us | 41.82 us | 1.43% | 42.08 ± 0.57 us | 1.35% | 372.51 MiB/s | 97.65 M/s | random |
| `BM_SortI32_SIMD/65536/0` | 1.533 ± 0.005 ms | 1.534 ms | 0.31% | 1.534 ± 0.005 ms | 0.34% | 163.09 MiB/s | 42.75 M/s | random |
| `BM_SortI32_SIMD/524288/0` | 13.91 ± 0.04 ms | 13.89 ms | 0.30% | 13.91 ± 0.04 ms | 0.31% | 143.81 MiB/s | 37.70 M/s | random |
| `BM_SortI32_SIMD/4096/1` | 30.45 ± 0.46 us | 30.25 us | 1.53% | 30.46 ± 0.46 us | 1.52% | 513.18 MiB/s | 134.53 M/s | nearly_sorted |
| `BM_SortI32_SIMD/65536/1` | 1.034 ± 0.002 ms | 1.034 ms | 0.21% | 1.035 ± 0.002 ms | 0.24% | 241.75 MiB/s | 63.37 M/s | nearly_sorted |
| `BM_SortI32_SIMD/524288/1` | 9.087 ± 0.038 ms | 9.082 ms | 0.41% | 9.095 ± 0.031 ms | 0.34% | 220.10 MiB/s | 57.70 M/s | nearly_sorted |
| `BM_SortI32_SIMD/4096/2` | 10.72 ± 0.05 us | 10.71 us | 0.45% | 10.75 ± 0.05 us | 0.42% | 1.42 GiB/s | 382.17 M/s | many_duplicates |
| `BM_SortI32_SIMD/65536/2` | 301.4 ± 1.3 us | 301.5 us | 0.43% | 301.8 ± 1.9 us | 0.63% | 829.39 MiB/s | 217.42 M/s | many_duplicates |
| `BM_SortI32_SIMD/524288/2` | 2.384 ± 0.012 ms | 2.382 ms | 0.51% | 2.385 ± 0.013 ms | 0.56% | 839.07 MiB/s | 219.96 M/s | many_duplicates |
| `BM_SortI32_VQSort/4096/0` | 12.38 ± 0.04 us | 12.39 us | 0.32% | 12.44 ± 0.06 us | 0.44% | 1.23 GiB/s | 330.74 M/s | random |
| `BM_SortI32_VQSort/65536/0` | 227.0 ± 0.4 us | 227.0 us | 0.16% | 227.0 ± 0.4 us | 0.19% | 1.08 GiB/s | 288.76 M/s | random |
| `BM_SortI32_VQSort/524288/0` | 2.145 ± 0.002 ms | 2.146 ms | 0.09% | 2.147 ± 0.002 ms | 0.11% | 932.39 MiB/s | 244.42 M/s | random |
| `BM_SortI32_VQSort/4096/1` | 13.13 ± 0.09 us | 13.12 us | 0.67% | 13.27 ± 0.27 us | 2.05% | 1.16 GiB/s | 311.89 M/s | nearly_sorted |
| `BM_SortI32_VQSort/65536/1` | 237.4 ± 0.8 us | 237.2 us | 0.32% | 237.6 ± 1.0 us | 0.44% | 1.03 GiB/s | 276.06 M/s | nearly_sorted |
| `BM_SortI32_VQSort/524288/1` | 2.269 ± 0.010 ms | 2.263 ms | 0.43% | 2.272 ± 0.009 ms | 0.42% | 881.48 MiB/s | 231.07 M/s | nearly_sorted |
| `BM_SortI32_VQSort/4096/2` | 5,520.0 ± 22.5 ns | 5,514.6 ns | 0.41% | 5,560.5 ± 24.3 ns | 0.44% | 2.76 GiB/s | 742.03 M/s | many_duplicates |
| `BM_SortI32_VQSort/65536/2` | 47.96 ± 0.17 us | 47.89 us | 0.35% | 48.01 ± 0.23 us | 0.47% | 5.09 GiB/s | 1.37 G/s | many_duplicates |
| `BM_SortI32_VQSort/524288/2` | 430.4 ± 3.4 us | 430.5 us | 0.78% | 430.8 ± 3.4 us | 0.78% | 4.54 GiB/s | 1.22 G/s | many_duplicates |
| `BM_SortI64_Std/4096/0` | 210.1 ± 0.6 us | 210.1 us | 0.29% | 210.3 ± 0.7 us | 0.35% | 148.77 MiB/s | 19.50 M/s | random |
| `BM_SortI64_Std/65536/0` | 4.677 ± 0.020 ms | 4.666 ms | 0.43% | 4.680 ± 0.026 ms | 0.56% | 106.90 MiB/s | 14.01 M/s | random |
| `BM_SortI64_Std/524288/0` | 44.20 ± 0.06 ms | 44.20 ms | 0.14% | 44.25 ± 0.09 ms | 0.21% | 90.50 MiB/s | 11.86 M/s | random |
| `BM_SortI64_Std/65536/1` | 985.5 ± 3.8 us | 985.3 us | 0.39% | 985.6 ± 4.0 us | 0.40% | 507.36 MiB/s | 66.50 M/s | nearly_sorted |
| `BM_SortI64_Std/65536/2` | 1.987 ± 0.006 ms | 1.983 ms | 0.31% | 1.991 ± 0.009 ms | 0.44% | 251.58 MiB/s | 32.97 M/s | many_duplicates |
| `BM_SortI64_SIMD/4096/0` | 118.4 ± 1.8 us | 118.2 us | 1.55% | 119.5 ± 4.1 us | 3.46% | 263.99 MiB/s | 34.60 M/s | random |
| `BM_SortI64_SIMD/65536/0` | 3.054 ± 0.015 ms | 3.053 ms | 0.50% | 3.085 ± 0.039 ms | 1.28% | 163.75 MiB/s | 21.46 M/s | random |
| `BM_SortI64_SIMD/524288/0` | 28.54 ± 0.14 ms | 28.52 ms | 0.49% | 28.55 ± 0.15 ms | 0.51% | 140.16 MiB/s | 18.37 M/s | random |
| `BM_SortI64_SIMD/65536/1` | 2.020 ± 0.005 ms | 2.019 ms | 0.27% | 2.023 ± 0.005 ms | 0.25% | 247.48 MiB/s | 32.44 M/s | nearly_sorted |
| `BM_SortI64_SIMD/65536/2` | 677.4 ± 2.9 us | 675.8 us | 0.44% | 677.3 ± 3.5 us | 0.51% | 738.09 MiB/s | 96.74 M/s | many_duplicates |
| `BM_SortI64_VQSort/4096/0` | 25.07 ± 0.05 us | 25.09 us | 0.20% | 25.13 ± 0.08 us | 0.31% | 1.22 GiB/s | 163.36 M/s | random |
| `BM_SortI64_VQSort/65536/0` | 482.8 ± 3.6 us | 482.1 us | 0.75% | 483.4 ± 4.4 us | 0.91% | 1.01 GiB/s | 135.76 M/s | random |
| `BM_SortI64_VQSort/524288/0` | 4.564 ± 0.137 ms | 4.503 ms | 3.00% | 4.578 ± 0.150 ms | 3.27% | 877.08 MiB/s | 114.96 M/s | random |
| `BM_SortI64_VQSort/65536/1` | 496.7 ± 1.9 us | 496.0 us | 0.38% | 497.2 ± 2.2 us | 0.44% | 1006.62 MiB/s | 131.94 M/s | nearly_sorted |
| `BM_SortI64_VQSort/65536/2` | 99.16 ± 0.27 us | 99.12 us | 0.28% | 99.33 ± 0.50 us | 0.50% | 4.92 GiB/s | 660.93 M/s | many_duplicates |
| `BM_SortF32_Std/4096/0` | 233.7 ± 1.9 us | 233.4 us | 0.80% | 234.0 ± 2.0 us | 0.85% | 66.86 MiB/s | 17.53 M/s | random |
| `BM_SortF32_Std/65536/0` | 5.139 ± 0.015 ms | 5.130 ms | 0.29% | 5.144 ± 0.018 ms | 0.34% | 48.64 MiB/s | 12.75 M/s | random |
| `BM_SortF32_Std/524288/0` | 48.69 ± 0.29 ms | 48.54 ms | 0.59% | 48.79 ± 0.39 ms | 0.81% | 41.08 MiB/s | 10.77 M/s | random |
| `BM_SortF32_Std/65536/1` | 983.7 ± 4.2 us | 984.3 us | 0.43% | 983.6 ± 4.3 us | 0.44% | 254.16 MiB/s | 66.63 M/s | nearly_sorted |
| `BM_SortF32_Std/65536/2` | 2.069 ± 0.005 ms | 2.070 ms | 0.24% | 2.073 ± 0.006 ms | 0.28% | 120.83 MiB/s | 31.67 M/s | many_duplicates |
| `BM_SortF32_SIMD/4096/0` | 51.02 ± 0.56 us | 50.91 us | 1.10% | 51.15 ± 0.53 us | 1.04% | 306.27 MiB/s | 80.29 M/s | random |
| `BM_SortF32_SIMD/65536/0` | 1.657 ± 0.003 ms | 1.658 ms | 0.18% | 1.658 ± 0.003 ms | 0.16% | 150.87 MiB/s | 39.55 M/s | random |
| `BM_SortF32_SIMD/524288/0` | 15.12 ± 0.09 ms | 15.10 ms | 0.62% | 15.15 ± 0.11 ms | 0.74% | 132.26 MiB/s | 34.67 M/s | random |
| `BM_SortF32_SIMD/65536/1` | 1.124 ± 0.006 ms | 1.120 ms | 0.53% | 1.124 ± 0.007 ms | 0.59% | 222.50 MiB/s | 58.33 M/s | nearly_sorted |
| `BM_SortF32_SIMD/65536/2` | 307.7 ± 3.0 us | 306.0 us | 0.98% | 307.9 ± 3.2 us | 1.05% | 812.45 MiB/s | 212.98 M/s | many_duplicates |
| `BM_SortF32_VQSort/4096/0` | 14.30 ± 0.07 us | 14.28 us | 0.46% | 14.39 ± 0.08 us | 0.57% | 1.07 GiB/s | 286.37 M/s | random |
| `BM_SortF32_VQSort/65536/0` | 266.1 ± 2.0 us | 266.0 us | 0.77% | 270.4 ± 3.6 us | 1.34% | 939.61 MiB/s | 246.31 M/s | random |
| `BM_SortF32_VQSort/524288/0` | 2.537 ± 0.022 ms | 2.525 ms | 0.86% | 2.552 ± 0.033 ms | 1.31% | 788.50 MiB/s | 206.70 M/s | random |
| `BM_SortF32_VQSort/65536/1` | 278.6 ± 1.7 us | 279.0 us | 0.62% | 279.6 ± 2.9 us | 1.03% | 897.36 MiB/s | 235.24 M/s | nearly_sorted |
| `BM_SortF32_VQSort/65536/2` | 64.05 ± 0.80 us | 64.00 us | 1.25% | 64.03 ± 0.81 us | 1.26% | 3.81 GiB/s | 1.02 G/s | many_duplicates |
| `BM_MergeI32_Std/4096` | 19.26 ± 0.40 us | 19.25 us | 2.09% | 19.86 ± 1.21 us | 6.10% | 1.58 GiB/s | 212.73 M/s | - |
| `BM_MergeI32_Std/65536` | 423.5 ± 0.8 us | 423.1 us | 0.18% | 423.8 ± 0.8 us | 0.20% | 1.15 GiB/s | 154.74 M/s | - |
| `BM_MergeI32_Std/524288` | 3.444 ± 0.026 ms | 3.435 ms | 0.75% | 3.448 ± 0.026 ms | 0.75% | 1.13 GiB/s | 152.24 M/s | - |
| `BM_MergeI32_Scalar/4096` | 14.58 ± 0.06 us | 14.59 us | 0.38% | 14.58 ± 0.06 us | 0.38% | 2.09 GiB/s | 280.89 M/s | - |
| `BM_MergeI32_Scalar/65536` | 357.8 ± 0.9 us | 358.0 us | 0.24% | 358.0 ± 0.9 us | 0.25% | 1.36 GiB/s | 183.16 M/s | - |
| `BM_MergeI32_Scalar/524288` | 2.896 ± 0.010 ms | 2.895 ms | 0.33% | 2.902 ± 0.012 ms | 0.40% | 1.35 GiB/s | 181.05 M/s | - |
| `BM_MergeI32_SIMD/4096` | 4,071.0 ± 9.8 ns | 4,072.3 ns | 0.24% | 4,083.7 ± 36.0 ns | 0.88% | 7.50 GiB/s | 1.01 G/s | - |
| `BM_MergeI32_SIMD/65536` | 67.99 ± 0.69 us | 67.89 us | 1.01% | 68.11 ± 0.79 us | 1.17% | 7.18 GiB/s | 963.98 M/s | - |
| `BM_MergeI32_SIMD/524288` | 556.7 ± 1.8 us | 557.7 us | 0.33% | 557.4 ± 1.4 us | 0.25% | 7.02 GiB/s | 941.73 M/s | - |
| `BM_IntersectU32_Scalar/0` | 767.7 ± 4.4 us | 765.6 us | 0.58% | 778.5 ± 20.9 us | 2.68% | 651.31 MiB/s | 170.74 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_Scalar/1` | 802.2 ± 2.7 us | 801.0 us | 0.34% | 808.5 ± 16.0 us | 1.99% | 623.27 MiB/s | 163.39 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_Scalar/2` | 467.7 ± 2.9 us | 467.4 us | 0.61% | 472.0 ± 8.3 us | 1.77% | 2.10 GiB/s | 562.66 M/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_Galloping/0` | 881.7 ± 7.6 us | 878.9 us | 0.86% | 884.1 ± 10.8 us | 1.22% | 567.10 MiB/s | 148.66 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_Galloping/1` | 857.1 ± 2.8 us | 856.9 us | 0.32% | 858.2 ± 3.9 us | 0.45% | 583.37 MiB/s | 152.93 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_Galloping/2` | 50.31 ± 0.20 us | 50.28 us | 0.39% | 50.36 ± 0.23 us | 0.46% | 19.49 GiB/s | 5.23 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_SIMD/0` | 148.2 ± 0.6 us | 148.3 us | 0.42% | 148.3 ± 0.7 us | 0.48% | 3.29 GiB/s | 884.36 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_SIMD/1` | 175.3 ± 0.8 us | 175.3 us | 0.48% | 175.6 ± 1.0 us | 0.58% | 2.79 GiB/s | 747.68 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_SIMD/2` | 214.9 ± 0.8 us | 214.7 us | 0.36% | 215.5 ± 0.6 us | 0.28% | 4.56 GiB/s | 1.22 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_SIMDGalloping/0` | 839.5 ± 2.1 us | 839.1 us | 0.25% | 840.6 ± 1.6 us | 0.19% | 595.57 MiB/s | 156.12 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_SIMDGalloping/1` | 429.2 ± 2.0 us | 428.7 us | 0.47% | 429.7 ± 2.0 us | 0.47% | 1.14 GiB/s | 305.39 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_SIMDGalloping/2` | 45.80 ± 0.17 us | 45.72 us | 0.38% | 45.99 ± 0.14 us | 0.31% | 21.40 GiB/s | 5.75 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_CRoaring/0` | 32.45 ± 0.32 us | 32.47 us | 0.99% | 32.59 ± 0.51 us | 1.57% | 15.05 GiB/s | 4.04 G/s | croaring_and_65536x65536_dense_50pct |
| `BM_IntersectU32_CRoaring/1` | 84.15 ± 1.70 us | 84.00 us | 2.03% | 84.24 ± 1.79 us | 2.13% | 5.80 GiB/s | 1.56 G/s | croaring_and_65536x65536_sparse_5pct |
| `BM_IntersectU32_CRoaring/2` | 19.37 ± 0.02 us | 19.36 us | 0.13% | 19.40 ± 0.02 us | 0.09% | 50.61 GiB/s | 13.59 G/s | croaring_and_1024x262144_skewed_1to256 |
| `BM_IntersectU32_CRoaring_AndCard/0` | 2,639.1 ± 9.4 ns | 2,638.8 ns | 0.36% | 2,644.7 ± 12.5 ns | 0.47% | 185.02 GiB/s | 49.67 G/s | croaring_card_65536x65536_dense_50pct |
| `BM_IntersectU32_CRoaring_AndCard/1` | 67.18 ± 0.57 us | 67.13 us | 0.85% | 67.25 ± 0.55 us | 0.82% | 7.27 GiB/s | 1.95 G/s | croaring_card_65536x65536_sparse_5pct |
| `BM_IntersectU32_CRoaring_AndCard/2` | 34.21 ± 0.66 us | 33.99 us | 1.93% | 34.39 ± 1.00 us | 2.90% | 28.67 GiB/s | 7.70 G/s | croaring_card_1024x262144_skewed_1to256 |
| `BM_VecL2SqF32_Scalar/128` | 189.2 ± 5.0 ns | 191.6 ns | 2.66% | 197.4 ± 15.0 ns | 7.62% | 5.04 GiB/s | 676.88 M/s | - |
| `BM_VecL2SqF32_Scalar/384` | 577.6 ± 1.2 ns | 577.3 ns | 0.20% | 581.0 ± 3.5 ns | 0.60% | 4.95 GiB/s | 664.81 M/s | - |
| `BM_VecL2SqF32_Scalar/768` | 1,169.3 ± 1.3 ns | 1,168.8 ns | 0.11% | 1,179.6 ± 5.8 ns | 0.49% | 4.89 GiB/s | 656.78 M/s | - |
| `BM_VecL2SqF32_Scalar/1536` | 2,349.6 ± 3.5 ns | 2,349.8 ns | 0.15% | 2,361.5 ± 13.6 ns | 0.58% | 4.87 GiB/s | 653.72 M/s | - |
| `BM_VecL2SqF32_Faiss16/128` | 13.87 ± 0.46 ns | 13.60 ns | 3.29% | 13.90 ± 0.43 ns | 3.11% | 68.83 GiB/s | 9.24 G/s | - |
| `BM_VecL2SqF32_Faiss16/384` | 36.64 ± 0.23 ns | 36.63 ns | 0.64% | 36.71 ± 0.35 ns | 0.97% | 78.09 GiB/s | 10.48 G/s | - |
| `BM_VecL2SqF32_Faiss16/768` | 73.63 ± 1.24 ns | 72.86 ns | 1.68% | 73.88 ± 1.63 ns | 2.21% | 77.73 GiB/s | 10.43 G/s | - |
| `BM_VecL2SqF32_Faiss16/1536` | 151.4 ± 0.2 ns | 151.5 ns | 0.15% | 151.8 ± 0.3 ns | 0.19% | 75.57 GiB/s | 10.14 G/s | - |
| `BM_VecL2SqF32_SIMD/128` | 13.61 ± 0.48 ns | 13.64 ns | 3.56% | 13.64 ± 0.48 ns | 3.52% | 70.14 GiB/s | 9.41 G/s | - |
| `BM_VecL2SqF32_SIMD/384` | 33.04 ± 0.65 ns | 32.70 ns | 1.95% | 33.09 ± 0.67 ns | 2.03% | 86.61 GiB/s | 11.62 G/s | - |
| `BM_VecL2SqF32_SIMD/768` | 56.60 ± 0.58 ns | 56.34 ns | 1.02% | 56.94 ± 0.78 ns | 1.38% | 101.11 GiB/s | 13.57 G/s | - |
| `BM_VecL2SqF32_SIMD/1536` | 102.3 ± 0.3 ns | 102.3 ns | 0.29% | 102.6 ± 0.8 ns | 0.76% | 111.84 GiB/s | 15.01 G/s | - |
| `BM_VecL2SqF32_SimSIMD_Serial/128` | 144.8 ± 5.1 ns | 148.1 ns | 3.52% | 148.3 ± 9.0 ns | 6.09% | 6.59 GiB/s | 884.72 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/384` | 532.4 ± 0.7 ns | 532.3 ns | 0.14% | 534.8 ± 3.6 ns | 0.68% | 5.37 GiB/s | 721.31 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/768` | 1,137.7 ± 6.7 ns | 1,134.7 ns | 0.59% | 1,158.6 ± 10.7 ns | 0.92% | 5.03 GiB/s | 675.08 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/1536` | 2,323.6 ± 8.1 ns | 2,325.8 ns | 0.35% | 2,342.3 ± 22.5 ns | 0.96% | 4.93 GiB/s | 661.04 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD/128` | 18.61 ± 0.43 ns | 18.41 ns | 2.29% | 18.73 ± 0.43 ns | 2.29% | 51.26 GiB/s | 6.88 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/384` | 57.93 ± 0.75 ns | 58.42 ns | 1.29% | 57.98 ± 0.70 ns | 1.20% | 49.40 GiB/s | 6.63 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/768` | 130.4 ± 5.5 ns | 127.7 ns | 4.24% | 131.1 ± 6.5 ns | 4.94% | 43.93 GiB/s | 5.90 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/1536` | 280.5 ± 6.6 ns | 279.0 ns | 2.34% | 329.5 ± 85.3 ns | 25.90% | 40.81 GiB/s | 5.48 G/s | simsimd_haswell |
| `BM_VecDotF32_Scalar/128` | 175.1 ± 0.8 ns | 174.7 ns | 0.46% | 175.5 ± 1.1 ns | 0.62% | 5.45 GiB/s | 730.84 M/s | - |
| `BM_VecDotF32_Scalar/384` | 571.9 ± 2.7 ns | 572.5 ns | 0.47% | 573.1 ± 2.3 ns | 0.40% | 5.00 GiB/s | 671.44 M/s | - |
| `BM_VecDotF32_Scalar/768` | 1,165.3 ± 5.7 ns | 1,162.5 ns | 0.49% | 1,165.7 ± 5.3 ns | 0.45% | 4.91 GiB/s | 659.07 M/s | - |
| `BM_VecDotF32_Scalar/1536` | 2,353.4 ± 6.7 ns | 2,352.2 ns | 0.28% | 2,358.1 ± 8.2 ns | 0.35% | 4.86 GiB/s | 652.69 M/s | - |
| `BM_VecDotF32_Faiss16/128` | 12.02 ± 0.18 ns | 12.02 ns | 1.54% | 12.08 ± 0.20 ns | 1.67% | 79.33 GiB/s | 10.65 G/s | - |
| `BM_VecDotF32_Faiss16/384` | 33.46 ± 0.65 ns | 33.91 ns | 1.94% | 33.51 ± 0.66 ns | 1.97% | 85.54 GiB/s | 11.48 G/s | - |
| `BM_VecDotF32_Faiss16/768` | 65.50 ± 1.36 ns | 65.31 ns | 2.08% | 67.13 ± 2.90 ns | 4.33% | 87.39 GiB/s | 11.73 G/s | - |
| `BM_VecDotF32_Faiss16/1536` | 144.5 ± 1.1 ns | 144.2 ns | 0.78% | 151.0 ± 9.2 ns | 6.11% | 79.20 GiB/s | 10.63 G/s | - |
| `BM_VecDotF32_SIMD/128` | 10.29 ± 0.72 ns | 9.804 ns | 6.97% | 10.46 ± 0.80 ns | 7.62% | 93.05 GiB/s | 12.49 G/s | - |
| `BM_VecDotF32_SIMD/384` | 25.73 ± 0.12 ns | 25.77 ns | 0.46% | 25.73 ± 0.12 ns | 0.46% | 111.21 GiB/s | 14.93 G/s | - |
| `BM_VecDotF32_SIMD/768` | 45.91 ± 1.17 ns | 46.11 ns | 2.55% | 45.97 ± 1.19 ns | 2.59% | 124.69 GiB/s | 16.74 G/s | - |
| `BM_VecDotF32_SIMD/1536` | 83.58 ± 0.94 ns | 84.14 ns | 1.13% | 84.16 ± 1.52 ns | 1.80% | 136.94 GiB/s | 18.38 G/s | - |
| `BM_VecDotF32_SimSIMD_Serial/128` | 134.7 ± 5.7 ns | 132.0 ns | 4.23% | 137.5 ± 11.9 ns | 8.62% | 7.09 GiB/s | 951.68 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/384` | 529.8 ± 3.1 ns | 528.7 ns | 0.59% | 531.9 ± 4.9 ns | 0.91% | 5.40 GiB/s | 724.77 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/768` | 1,128.7 ± 5.8 ns | 1,128.3 ns | 0.51% | 1,129.4 ± 6.0 ns | 0.53% | 5.07 GiB/s | 680.45 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/1536` | 2,326.2 ± 4.4 ns | 2,324.0 ns | 0.19% | 2,333.8 ± 8.6 ns | 0.37% | 4.92 GiB/s | 660.31 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD/128` | 16.24 ± 0.51 ns | 16.05 ns | 3.13% | 16.27 ± 0.51 ns | 3.12% | 58.78 GiB/s | 7.89 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/384` | 51.80 ± 0.04 ns | 51.81 ns | 0.08% | 51.80 ± 0.04 ns | 0.08% | 55.23 GiB/s | 7.41 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/768` | 113.6 ± 0.4 ns | 113.5 ns | 0.33% | 114.1 ± 1.0 ns | 0.88% | 50.35 GiB/s | 6.76 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/1536` | 261.3 ± 0.6 ns | 261.1 ns | 0.23% | 261.6 ± 1.1 ns | 0.43% | 43.79 GiB/s | 5.88 G/s | simsimd_haswell |
| `BM_VecCosineF32_Scalar/128` | 189.8 ± 0.3 ns | 189.7 ns | 0.15% | 190.0 ± 0.4 ns | 0.22% | 5.02 GiB/s | 674.26 M/s | - |
| `BM_VecCosineF32_Scalar/384` | 587.5 ± 3.3 ns | 585.5 ns | 0.56% | 587.6 ± 3.4 ns | 0.57% | 4.87 GiB/s | 653.65 M/s | - |
| `BM_VecCosineF32_Scalar/768` | 1,191.1 ± 19.8 ns | 1,178.6 ns | 1.66% | 1,192.1 ± 19.3 ns | 1.62% | 4.80 GiB/s | 644.90 M/s | - |
| `BM_VecCosineF32_Scalar/1536` | 2,405.8 ± 75.3 ns | 2,378.5 ns | 3.13% | 2,410.1 ± 79.6 ns | 3.30% | 4.76 GiB/s | 638.93 M/s | - |
| `BM_VecCosineF32_SIMD/128` | 29.87 ± 2.28 ns | 30.49 ns | 7.62% | 29.99 ± 2.40 ns | 8.00% | 32.08 GiB/s | 4.31 G/s | - |
| `BM_VecCosineF32_SIMD/384` | 56.09 ± 0.95 ns | 56.60 ns | 1.69% | 57.07 ± 2.39 ns | 4.19% | 51.02 GiB/s | 6.85 G/s | - |
| `BM_VecCosineF32_SIMD/768` | 86.03 ± 1.93 ns | 86.03 ns | 2.25% | 94.51 ± 12.79 ns | 13.53% | 66.54 GiB/s | 8.93 G/s | - |
| `BM_VecCosineF32_SIMD/1536` | 143.2 ± 3.3 ns | 141.5 ns | 2.30% | 145.0 ± 3.8 ns | 2.65% | 79.96 GiB/s | 10.73 G/s | - |
| `BM_VecCosineF32_SimSIMD_Serial/128` | 199.4 ± 2.9 ns | 197.9 ns | 1.44% | 203.8 ± 9.5 ns | 4.67% | 4.78 GiB/s | 641.97 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/384` | 600.7 ± 7.4 ns | 597.2 ns | 1.23% | 607.5 ± 13.3 ns | 2.18% | 4.76 GiB/s | 639.30 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/768` | 1,193.5 ± 7.1 ns | 1,192.7 ns | 0.60% | 1,203.7 ± 10.4 ns | 0.87% | 4.79 GiB/s | 643.53 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/1536` | 2,392.0 ± 16.4 ns | 2,383.5 ns | 0.69% | 2,437.3 ± 73.5 ns | 3.01% | 4.78 GiB/s | 642.17 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD/128` | 35.93 ± 0.32 ns | 36.01 ns | 0.89% | 36.26 ± 0.28 ns | 0.78% | 26.54 GiB/s | 3.56 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/384` | 84.30 ± 0.24 ns | 84.15 ns | 0.29% | 85.35 ± 0.76 ns | 0.89% | 33.94 GiB/s | 4.56 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/768` | 159.1 ± 2.8 ns | 157.5 ns | 1.74% | 165.1 ± 9.6 ns | 5.81% | 35.97 GiB/s | 4.83 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/1536` | 307.2 ± 1.5 ns | 307.0 ns | 0.47% | 313.1 ± 8.2 ns | 2.63% | 37.25 GiB/s | 5.00 G/s | simsimd_haswell |
| `BM_VecDotI8_Scalar/768` | 601.2 ± 3.0 ns | 600.9 ns | 0.49% | 610.5 ± 13.2 ns | 2.17% | 2.38 GiB/s | 1.28 G/s | - |
| `BM_VecDotI8_SIMD/768` | 44.37 ± 0.39 ns | 44.09 ns | 0.88% | 44.69 ± 0.62 ns | 1.38% | 32.24 GiB/s | 17.31 G/s | - |
| `BM_VecDotI8_SimSIMD_Serial/768` | 225.3 ± 1.6 ns | 224.5 ns | 0.73% | 229.2 ± 5.2 ns | 2.29% | 6.35 GiB/s | 3.41 G/s | simsimd_serial |
| `BM_VecDotI8_SimSIMD/768` | 59.17 ± 1.10 ns | 58.79 ns | 1.85% | 59.66 ± 1.45 ns | 2.43% | 24.18 GiB/s | 12.98 G/s | simsimd_haswell |
| `BM_VecL2SqI8_Scalar/768` | 612.3 ± 1.8 ns | 613.0 ns | 0.29% | 620.5 ± 4.4 ns | 0.72% | 2.34 GiB/s | 1.25 G/s | - |
| `BM_VecL2SqI8_SIMD/768` | 53.22 ± 1.27 ns | 52.42 ns | 2.38% | 53.85 ± 2.26 ns | 4.19% | 26.89 GiB/s | 14.44 G/s | - |
| `BM_VecL2SqI8_SimSIMD_Serial/768` | 61.45 ± 0.10 ns | 61.40 ns | 0.16% | 61.55 ± 0.28 ns | 0.46% | 23.28 GiB/s | 12.50 G/s | simsimd_serial |
| `BM_VecL2SqI8_SimSIMD/768` | 60.67 ± 0.19 ns | 60.68 ns | 0.31% | 60.79 ± 0.28 ns | 0.47% | 23.58 GiB/s | 12.66 G/s | simsimd_haswell |
| `BM_BatchL2SqF32_Scalar` | 20.08 ± 0.03 ms | 20.09 ms | 0.17% | 20.12 ± 0.09 ms | 0.45% | 2.33 GiB/s | 815.95 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchL2SqF32_SIMD` | 5.714 ± 0.178 ms | 5.678 ms | 3.12% | 5.727 ± 0.174 ms | 3.05% | 8.21 GiB/s | 2.87 M/s | 16384x768D_48MiB_simd |
| `BM_BatchL2SqF32_SIMD4x` | 5.839 ± 0.207 ms | 5.945 ms | 3.54% | 5.979 ± 0.359 ms | 6.00% | 8.04 GiB/s | 2.81 M/s | 16384x768D_48MiB_simd4x_qreuse |
| `BM_BatchL2SqF32_SimSIMD` | 5.852 ± 0.078 ms | 5.888 ms | 1.33% | 5.853 ± 0.079 ms | 1.34% | 8.01 GiB/s | 2.80 M/s | 16384x768D_48MiB_simsimd_haswell |
| `BM_BatchDotF32_Scalar` | 19.99 ± 0.07 ms | 20.03 ms | 0.37% | 20.02 ± 0.09 ms | 0.47% | 2.34 GiB/s | 819.51 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchDotF32_SIMD` | 5.578 ± 0.155 ms | 5.607 ms | 2.77% | 5.586 ± 0.151 ms | 2.71% | 8.41 GiB/s | 2.94 M/s | 16384x768D_48MiB_simd |
| `BM_BatchDotF32_SIMD4x` | 5.283 ± 0.098 ms | 5.307 ms | 1.86% | 5.289 ± 0.102 ms | 1.92% | 8.88 GiB/s | 3.10 M/s | 16384x768D_48MiB_simd4x_qreuse |
| `BM_BatchDotF32_SimSIMD` | 5.815 ± 0.078 ms | 5.803 ms | 1.34% | 5.822 ± 0.074 ms | 1.27% | 8.06 GiB/s | 2.82 M/s | 16384x768D_48MiB_simsimd_haswell |
| `BM_BatchCosineF32_Scalar` | 20.07 ± 0.07 ms | 20.08 ms | 0.34% | 20.10 ± 0.09 ms | 0.44% | 2.34 GiB/s | 816.29 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchCosineF32_SIMD` | 6.026 ± 0.076 ms | 6.031 ms | 1.26% | 6.035 ± 0.081 ms | 1.35% | 7.78 GiB/s | 2.72 M/s | 16384x768D_48MiB_simd |
| `BM_BatchCosineF32_SimSIMD` | 6.367 ± 0.091 ms | 6.370 ms | 1.43% | 6.391 ± 0.104 ms | 1.63% | 7.36 GiB/s | 2.57 M/s | 16384x768D_48MiB_simsimd_haswell |

### `bench_arrow_simd` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 12.47 ± 0.02 us | 12.47 us | 0.15% | 12.52 ± 0.04 us | 0.35% | 39.17 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 373.8 ± 3.1 us | 374.2 us | 0.82% | 376.3 ± 6.0 us | 1.60% | 20.90 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 10.74 ± 0.24 us | 10.64 us | 2.27% | 10.85 ± 0.29 us | 2.66% | 22.73 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 190.7 ± 5.4 us | 192.8 us | 2.85% | 195.5 ± 9.3 us | 4.77% | 20.50 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 67.97 ± 1.20 us | 67.43 us | 1.77% | 68.71 ± 1.43 us | 2.09% | 21.56 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 13.18 ± 24.48 ms | 2.211 ms | 185.81% | 13.83 ± 25.94 ms | 187.58% | 8.51 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 37.50 ± 0.29 us | 37.36 us | 0.76% | 37.80 ± 0.63 us | 1.67% | 6.51 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 575.0 ± 3.5 us | 576.3 us | 0.61% | 591.5 ± 14.2 us | 2.41% | 6.79 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 62.07 ± 0.79 us | 62.10 us | 1.27% | 62.82 ± 1.32 us | 2.10% | - | 4.22 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.100 ± 0.008 ms | 1.100 ms | 0.69% | 1.106 ± 0.011 ms | 0.97% | - | 238.24 M/s | - |
| `BM_Arrow_FilterInt32/90` | 535.2 ± 3.0 us | 534.6 us | 0.55% | 539.9 ± 6.3 us | 1.16% | - | 489.77 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.657 ± 0.013 ms | 3.658 ms | 0.35% | 3.665 ± 0.023 ms | 0.62% | - | 71.69 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.407 ± 0.051 ms | 4.413 ms | 1.17% | 4.414 ± 0.055 ms | 1.25% | - | 59.49 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 20.01 ± 1.45 ms | 19.19 ms | 7.26% | 20.16 ± 1.61 ms | 7.97% | - | 13.15 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 828.1 ± 8.0 ns | 826.1 ns | 0.96% | 833.3 ± 13.7 ns | 1.64% | 27.64 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 14.30 ± 0.03 us | 14.31 us | 0.23% | 14.33 ± 0.06 us | 0.41% | 25.60 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 411.5 ± 1.5 ns | 411.8 ns | 0.36% | 414.7 ± 3.6 ns | 0.86% | 9.27 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 25.35 ± 0.07 us | 25.33 us | 0.27% | 25.40 ± 0.10 us | 0.40% | 9.63 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 7.406 ± 0.105 ms | 7.363 ms | 1.41% | 7.672 ± 0.599 ms | 7.80% | - | 67.53 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.789 ± 0.187 ms | 8.727 ms | 2.13% | 8.938 ± 0.328 ms | 3.66% | - | 56.91 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 65.39 ± 48.34 ms | 49.62 ms | 73.92% | 65.61 ± 48.44 ms | 73.83% | - | 12.87 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 25.44 ± 0.38 ms | 25.53 ms | 1.50% | 26.60 ± 0.59 ms | 2.20% | - | 19.66 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 26.02 ± 1.01 ms | 25.61 ms | 3.88% | 26.44 ± 1.15 ms | 4.34% | - | 19.24 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 35.46 ± 0.48 ms | 35.17 ms | 1.35% | 35.70 ± 0.47 ms | 1.32% | - | 14.10 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 33.36 ± 1.22 ms | 32.89 ms | 3.65% | 33.38 ± 1.21 ms | 3.63% | - | 15.01 M/s | - |

### `bench_arrow_none` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 30.14 ± 1.45 us | 29.54 us | 4.82% | 30.26 ± 1.66 us | 5.49% | 16.23 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 437.1 ± 3.8 us | 434.5 us | 0.88% | 439.2 ± 5.0 us | 1.15% | 17.88 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 13.80 ± 0.04 us | 13.80 us | 0.31% | 13.80 ± 0.04 us | 0.32% | 17.69 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 197.7 ± 1.1 us | 197.2 us | 0.55% | 199.3 ± 3.1 us | 1.55% | 19.76 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 65.85 ± 4.74 us | 67.12 us | 7.20% | 66.82 ± 5.62 us | 8.41% | 22.35 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 14.39 ± 27.29 ms | 2.185 ms | 189.63% | 14.39 ± 27.29 ms | 189.62% | 8.66 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 37.13 ± 0.17 us | 37.06 us | 0.45% | 37.19 ± 0.21 us | 0.57% | 6.58 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 563.2 ± 1.7 us | 562.4 us | 0.31% | 563.4 ± 1.9 us | 0.34% | 6.94 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 60.88 ± 0.70 us | 60.47 us | 1.14% | 60.94 ± 0.71 us | 1.16% | - | 4.31 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.093 ± 0.006 ms | 1.093 ms | 0.59% | 1.105 ± 0.022 ms | 1.98% | - | 239.95 M/s | - |
| `BM_Arrow_FilterInt32/90` | 534.2 ± 8.0 us | 530.7 us | 1.49% | 537.0 ± 11.7 us | 2.17% | - | 490.81 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.637 ± 0.020 ms | 3.628 ms | 0.55% | 3.641 ± 0.024 ms | 0.66% | - | 72.08 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.372 ± 0.048 ms | 4.385 ms | 1.09% | 4.509 ± 0.189 ms | 4.19% | - | 59.96 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 17.73 ± 0.82 ms | 17.67 ms | 4.60% | 18.13 ± 1.17 ms | 6.46% | - | 14.81 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 831.7 ± 4.9 ns | 829.4 ns | 0.59% | 840.8 ± 8.5 ns | 1.01% | 27.52 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 14.59 ± 0.30 us | 14.49 us | 2.07% | 15.00 ± 0.59 us | 3.96% | 25.10 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 420.5 ± 13.6 ns | 416.1 ns | 3.25% | 430.2 ± 30.1 ns | 7.00% | 9.08 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 25.32 ± 0.04 us | 25.30 us | 0.14% | 25.36 ± 0.10 us | 0.38% | 9.64 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 6.498 ± 0.093 ms | 6.482 ms | 1.43% | 6.499 ± 0.094 ms | 1.45% | - | 76.96 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.450 ± 0.110 ms | 8.445 ms | 1.30% | 8.453 ± 0.112 ms | 1.32% | - | 59.18 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 65.89 ± 45.49 ms | 53.11 ms | 69.03% | 65.93 ± 45.53 ms | 69.06% | - | 11.91 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 24.61 ± 0.67 ms | 24.35 ms | 2.73% | 24.63 ± 0.71 ms | 2.88% | - | 20.33 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 28.92 ± 0.72 ms | 28.57 ms | 2.47% | 28.95 ± 0.77 ms | 2.66% | - | 17.30 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 36.70 ± 2.22 ms | 35.68 ms | 6.05% | 39.91 ± 9.23 ms | 23.14% | - | 13.66 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 42.97 ± 3.17 ms | 41.87 ms | 7.37% | 43.86 ± 3.71 ms | 8.45% | - | 11.69 M/s | - |

### `bench_text_parsing_arrow_none` (16 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 641.6 ± 35.6 us | 626.8 us | 5.55% | 650.5 ± 40.9 us | 6.29% | 390.57 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 625.5 ± 18.0 us | 615.6 us | 2.87% | 633.7 ± 30.1 us | 4.75% | 399.95 MiB/s | - | numeric_nul_fallback |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 524.7 ± 4.4 us | 522.5 us | 0.83% | 527.3 ± 4.1 us | 0.79% | 476.65 MiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 519.7 ± 2.3 us | 518.8 us | 0.44% | 526.1 ± 3.6 us | 0.67% | 481.17 MiB/s | - | quoted_nul_fallback |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.133 ± 0.075 ms | 5.101 ms | 1.47% | 5.183 ± 0.092 ms | 1.77% | 389.72 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.669 ± 0.029 ms | 3.659 ms | 0.80% | 3.725 ± 0.045 ms | 1.21% | 545.09 MiB/s | - | quoted |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.546 ± 0.009 ms | 1.542 ms | 0.61% | 1.711 ± 0.056 ms | 3.27% | 161.74 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/262144/1` | 984.0 ± 14.1 us | 981.0 us | 1.43% | 1.109 ± 0.026 ms | 2.35% | 254.17 MiB/s | - | quoted_typed |
| `BM_CSV_Arrow_TableReader/2097152/0` | 11.59 ± 0.13 ms | 11.61 ms | 1.10% | 11.92 ± 0.19 ms | 1.55% | 172.64 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.612 ± 0.067 ms | 6.612 ms | 1.01% | 6.936 ± 0.089 ms | 1.28% | 302.53 MiB/s | - | quoted_typed |
| `BM_UTF8_Validate_Arrow/4096/0` | 415.1 ± 3.3 ns | 413.7 ns | 0.80% | 426.4 ± 13.0 ns | 3.04% | 9.19 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,434.8 ± 113.8 ns | 6,407.4 ns | 1.77% | 6,588.4 ± 276.8 ns | 4.20% | 9.49 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/1048576/0` | 102.7 ± 0.5 us | 102.8 us | 0.46% | 103.0 ± 0.6 us | 0.61% | 9.51 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,098.5 ± 9.9 ns | 3,097.2 ns | 0.32% | 3,104.9 ± 18.3 ns | 0.59% | 1.23 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/65536/1` | 49.92 ± 0.42 us | 49.72 us | 0.84% | 50.49 ± 1.49 us | 2.94% | 1.22 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/1048576/1` | 804.2 ± 0.9 us | 803.7 us | 0.11% | 804.2 ± 0.9 us | 0.11% | 1.21 GiB/s | - | arrow/multilingual |

### `bench_hash_libs_arrow_none` (37 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashLib_Arrow_ComputeStringHash/16` | 1.175 ± 0.010 ns | 1.172 ns | 0.83% | 1.190 ± 0.014 ns | 1.19% | 12.68 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/64` | 8.969 ± 0.031 ns | 8.956 ns | 0.34% | 9.266 ± 0.309 ns | 3.33% | 6.65 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/256` | 20.53 ± 0.10 ns | 20.51 ns | 0.48% | 21.01 ± 0.87 ns | 4.16% | 11.61 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1024` | 53.25 ± 3.45 ns | 53.82 ns | 6.49% | 54.00 ± 3.36 ns | 6.22% | 17.97 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/4096` | 175.9 ± 6.9 ns | 178.6 ns | 3.91% | 179.0 ± 7.8 ns | 4.34% | 21.72 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/65536` | 2,715.5 ± 67.5 ns | 2,741.4 ns | 2.49% | 2,750.2 ± 87.1 ns | 3.17% | 22.49 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1048576` | 46.70 ± 2.08 us | 46.41 us | 4.46% | 47.63 ± 2.55 us | 5.34% | 20.94 GiB/s | - | arrow_util_hashing |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/8` | 46.08 ± 0.82 us | 45.55 us | 1.79% | 46.73 ± 1.50 us | 3.21% | 10.60 GiB/s | 1.42 G/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 445.6 ± 9.7 us | 442.4 us | 2.18% | 469.3 ± 37.0 us | 7.88% | 2.19 GiB/s | 147.14 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/24` | 732.8 ± 12.1 us | 731.8 us | 1.66% | 734.6 ± 13.1 us | 1.78% | 2.00 GiB/s | 89.46 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/32` | 731.5 ± 15.0 us | 724.3 us | 2.05% | 733.2 ± 17.3 us | 2.36% | 2.67 GiB/s | 89.63 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/64` | 1.019 ± 0.018 ms | 1.017 ms | 1.79% | 1.035 ± 0.045 ms | 4.37% | 3.83 GiB/s | 64.32 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/512` | 8.541 ± 0.074 ms | 8.525 ms | 0.87% | 8.568 ± 0.095 ms | 1.11% | 3.66 GiB/s | 7.67 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/8` | 44.38 ± 0.80 us | 43.97 us | 1.80% | 44.57 ± 1.02 us | 2.28% | 11.01 GiB/s | 1.48 G/s | scalar |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 463.5 ± 32.0 us | 450.8 us | 6.89% | 486.6 ± 56.1 us | 11.53% | 2.11 GiB/s | 141.90 M/s | scalar |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/24` | 726.5 ± 3.2 us | 727.5 us | 0.44% | 740.2 ± 11.5 us | 1.56% | 2.02 GiB/s | 90.20 M/s | scalar |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/32` | 734.2 ± 12.0 us | 729.6 us | 1.63% | 751.9 ± 26.0 us | 3.46% | 2.66 GiB/s | 89.28 M/s | scalar |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 1.065 ± 0.045 ms | 1.053 ms | 4.25% | 1.119 ± 0.074 ms | 6.59% | 3.67 GiB/s | 61.65 M/s | scalar |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/512` | 8.649 ± 0.105 ms | 8.656 ms | 1.21% | 8.751 ± 0.213 ms | 2.44% | 3.61 GiB/s | 7.58 M/s | scalar |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/8` | 68.62 ± 0.31 us | 68.62 us | 0.45% | 68.65 ± 0.30 us | 0.44% | 7.12 GiB/s | 955.08 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/16` | 748.6 ± 2.0 us | 749.4 us | 0.27% | 748.6 ± 2.0 us | 0.26% | 1.30 GiB/s | 87.55 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/24` | 753.8 ± 13.6 us | 748.1 us | 1.80% | 754.8 ± 14.4 us | 1.91% | 1.94 GiB/s | 86.96 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/32` | 755.1 ± 2.1 us | 754.0 us | 0.28% | 763.3 ± 11.6 us | 1.52% | 2.59 GiB/s | 86.80 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/64` | 1.042 ± 0.004 ms | 1.043 ms | 0.35% | 1.050 ± 0.012 ms | 1.18% | 3.75 GiB/s | 62.88 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/512` | 6.563 ± 0.085 ms | 6.569 ms | 1.30% | 6.615 ± 0.088 ms | 1.34% | 4.76 GiB/s | 9.99 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/8/32` | 1.426 ± 0.009 ms | 1.429 ms | 0.62% | 1.458 ± 0.040 ms | 2.77% | 876.13 MiB/s | 45.96 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/32/96` | 2.083 ± 0.025 ms | 2.068 ms | 1.22% | 2.122 ± 0.089 ms | 4.20% | 1.87 GiB/s | 31.47 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.678 ± 0.120 ms | 3.697 ms | 3.27% | 3.726 ± 0.189 ms | 5.06% | 2.66 GiB/s | 17.83 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/8/32` | 1.407 ± 0.004 ms | 1.408 ms | 0.29% | 1.416 ± 0.010 ms | 0.70% | 888.19 MiB/s | 46.59 M/s | scalar |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/32/96` | 2.064 ± 0.012 ms | 2.069 ms | 0.60% | 2.070 ± 0.020 ms | 0.96% | 1.89 GiB/s | 31.75 M/s | scalar |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/64/256` | 3.581 ± 0.045 ms | 3.561 ms | 1.26% | 3.581 ± 0.045 ms | 1.26% | 2.73 GiB/s | 18.30 M/s | scalar |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/8/32` | 1.734 ± 0.013 ms | 1.732 ms | 0.73% | 1.735 ± 0.011 ms | 0.66% | 720.55 MiB/s | 37.79 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/32/96` | 2.353 ± 0.005 ms | 2.354 ms | 0.20% | 2.353 ± 0.005 ms | 0.20% | 1.66 GiB/s | 27.85 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/64/256` | 3.385 ± 0.070 ms | 3.350 ms | 2.06% | 3.387 ± 0.068 ms | 2.01% | 2.88 GiB/s | 19.37 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_ComputeStringHash/8/32` | 722.0 ± 2.3 us | 722.9 us | 0.32% | 725.1 ± 8.0 us | 1.10% | 1.69 GiB/s | 90.77 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/32/96` | 1.151 ± 0.003 ms | 1.150 ms | 0.24% | 1.151 ± 0.002 ms | 0.20% | 3.39 GiB/s | 56.96 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/64/256` | 2.233 ± 0.011 ms | 2.228 ms | 0.47% | 2.233 ± 0.010 ms | 0.46% | 4.37 GiB/s | 29.35 M/s | arrow_util |

### `bench_agg_arrow_none` (55 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_AggNull_SumI64_Arrow/65536/0` | 30.29 ± 0.61 us | 30.34 us | 2.02% | 30.91 ± 1.22 us | 3.95% | 16.12 GiB/s | 2.16 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 168.8 ± 1.1 us | 168.2 us | 0.62% | 169.5 ± 1.5 us | 0.89% | 2.89 GiB/s | 388.24 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 310.0 ± 4.3 us | 308.3 us | 1.40% | 314.6 ± 10.5 us | 3.34% | 1.58 GiB/s | 211.43 M/s | null=50% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 437.6 ± 2.3 us | 437.4 us | 0.52% | 444.3 ± 13.4 us | 3.02% | 17.85 GiB/s | 2.40 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 2.864 ± 0.013 ms | 2.861 ms | 0.44% | 2.873 ± 0.019 ms | 0.67% | 2.73 GiB/s | 366.11 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 5.056 ± 0.059 ms | 5.020 ms | 1.16% | 5.193 ± 0.182 ms | 3.50% | 1.55 GiB/s | 207.40 M/s | null=50% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 230.8 ± 0.9 us | 230.7 us | 0.37% | 231.2 ± 1.2 us | 0.51% | 2.12 GiB/s | 283.98 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 614.7 ± 6.4 us | 614.1 us | 1.03% | 616.6 ± 7.8 us | 1.26% | 12.71 GiB/s | 1.71 G/s | null=0% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 3.706 ± 0.018 ms | 3.712 ms | 0.48% | 3.712 ± 0.016 ms | 0.43% | 2.11 GiB/s | 282.96 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.029 ± 0.037 ms | 6.019 ms | 0.62% | 6.033 ± 0.038 ms | 0.63% | 1.30 GiB/s | 173.94 M/s | null=50% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 182.4 ± 11.4 us | 177.7 us | 6.24% | 182.7 ± 11.4 us | 6.24% | 2.68 GiB/s | 360.32 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 986.9 ± 7.8 us | 984.4 us | 0.79% | 987.2 ± 7.9 us | 0.80% | 7.92 GiB/s | 1.06 G/s | null=0% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 2.864 ± 0.029 ms | 2.856 ms | 1.02% | 2.900 ± 0.053 ms | 1.84% | 2.73 GiB/s | 366.19 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 6.522 ± 0.013 ms | 6.520 ms | 0.19% | 6.534 ± 0.017 ms | 0.26% | 1.20 GiB/s | 160.77 M/s | null=50% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 550.3 ± 10.4 us | 549.0 us | 1.90% | 577.7 ± 38.1 us | 6.60% | 908.92 MiB/s | 119.13 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.763 ± 0.039 ms | 6.753 ms | 0.58% | 6.900 ± 0.125 ms | 1.81% | 1.16 GiB/s | 155.06 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.668 ± 0.061 ms | 8.671 ms | 0.71% | 8.832 ± 0.116 ms | 1.32% | 922.97 MiB/s | 120.98 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.26 ± 0.04 ms | 11.27 ms | 0.38% | 11.39 ± 0.10 ms | 0.84% | 710.70 MiB/s | 93.15 M/s | null=50% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,550.4 ± 67.7 ns | 2,514.8 ns | 2.65% | 2,636.8 ± 102.1 ns | 3.87% | - | 25.71 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,049.9 ± 6.9 ns | 2,047.5 ns | 0.34% | 2,050.1 ± 6.9 ns | 0.34% | - | 511.52 G/s | null=0% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,747.0 ± 84.3 ns | 8,760.6 ns | 0.96% | 8,821.0 ± 183.9 ns | 2.09% | - | 119.89 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,773.2 ± 86.8 ns | 8,734.8 ns | 0.99% | 8,956.2 ± 171.8 ns | 1.92% | - | 119.53 G/s | null=50% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.112 ± 0.015 ms | 1.103 ms | 1.38% | 1.122 ± 0.024 ms | 2.16% | 7.03 GiB/s | 942.97 M/s | null=0% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 4.221 ± 0.015 ms | 4.216 ms | 0.36% | 4.222 ± 0.014 ms | 0.34% | 1.85 GiB/s | 248.42 M/s | null=10% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 7.386 ± 0.052 ms | 7.410 ms | 0.70% | 7.388 ± 0.054 ms | 0.73% | 1.06 GiB/s | 141.97 M/s | null=50% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 620.2 ± 2.3 us | 619.4 us | 0.37% | 620.3 ± 2.3 us | 0.36% | 12.60 GiB/s | 1.69 G/s | null=0% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 3.701 ± 0.012 ms | 3.699 ms | 0.31% | 3.703 ± 0.012 ms | 0.31% | 2.11 GiB/s | 283.35 M/s | null=10% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 6.064 ± 0.030 ms | 6.064 ms | 0.50% | 6.069 ± 0.039 ms | 0.64% | 1.29 GiB/s | 172.92 M/s | null=50% |
| `BM_FilterPredI32_Arrow/65536/10` | 77.45 ± 0.11 us | 77.43 us | 0.14% | 77.47 ± 0.14 us | 0.18% | 3.15 GiB/s | 846.13 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/65536/50` | 268.3 ± 0.7 us | 268.0 us | 0.25% | 268.4 ± 0.7 us | 0.27% | 931.75 MiB/s | 244.25 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/1` | 266.7 ± 0.7 us | 266.6 us | 0.26% | 266.8 ± 0.6 us | 0.24% | 14.65 GiB/s | 3.93 G/s | sel=1% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.271 ± 0.004 ms | 1.271 ms | 0.29% | 1.271 ± 0.004 ms | 0.30% | 3.07 GiB/s | 824.82 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.369 ± 0.014 ms | 4.364 ms | 0.32% | 4.370 ± 0.013 ms | 0.31% | 915.65 MiB/s | 240.03 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.138 ± 0.009 ms | 2.136 ms | 0.42% | 2.138 ± 0.010 ms | 0.47% | 1.83 GiB/s | 490.56 M/s | sel=90% |
| `BM_TakeGatherI32_Arrow/65536/0` | 56.75 ± 0.07 us | 56.74 us | 0.12% | 56.76 ± 0.07 us | 0.13% | 12.91 GiB/s | 1.15 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Arrow/65536/1` | 56.68 ± 0.15 us | 56.66 us | 0.26% | 56.72 ± 0.20 us | 0.36% | 12.92 GiB/s | 1.16 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Arrow/65536/2` | 61.92 ± 0.09 us | 61.91 us | 0.15% | 61.92 ± 0.09 us | 0.15% | 11.83 GiB/s | 1.06 G/s | L2_L3_random |
| `BM_TakeGatherI32_Arrow/4194304/0` | 57.36 ± 0.34 us | 57.29 us | 0.59% | 57.49 ± 0.54 us | 0.94% | 12.77 GiB/s | 1.14 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Arrow/4194304/1` | 69.83 ± 0.60 us | 69.74 us | 0.86% | 69.89 ± 0.62 us | 0.89% | 10.49 GiB/s | 938.59 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Arrow/4194304/2` | 465.8 ± 1.4 us | 466.1 us | 0.30% | 465.9 ± 1.3 us | 0.29% | 1.57 GiB/s | 140.70 M/s | DRAM_random |
| `BM_TakeGatherI64_Arrow/65536/0` | 63.49 ± 0.35 us | 63.58 us | 0.55% | 63.50 ± 0.36 us | 0.56% | 19.23 GiB/s | 1.03 G/s | L2_L3_sequential |
| `BM_TakeGatherI64_Arrow/65536/1` | 65.61 ± 0.30 us | 65.65 us | 0.45% | 65.65 ± 0.35 us | 0.54% | 18.60 GiB/s | 998.81 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Arrow/65536/2` | 83.62 ± 0.26 us | 83.56 us | 0.31% | 83.71 ± 0.25 us | 0.29% | 14.60 GiB/s | 783.72 M/s | L2_L3_random |
| `BM_TakeGatherI64_Arrow/4194304/0` | 64.34 ± 0.77 us | 64.26 us | 1.20% | 64.56 ± 1.05 us | 1.62% | 18.97 GiB/s | 1.02 G/s | DRAM_sequential |
| `BM_TakeGatherI64_Arrow/4194304/1` | 104.9 ± 2.6 us | 105.4 us | 2.47% | 109.5 ± 12.3 us | 11.25% | 11.64 GiB/s | 625.02 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Arrow/4194304/2` | 605.2 ± 2.3 us | 604.7 us | 0.38% | 605.5 ± 2.5 us | 0.41% | 2.02 GiB/s | 108.29 M/s | DRAM_random |
| `BM_BitmapOps_And_Arrow/65536` | 485.9 ± 0.7 ns | 485.7 ns | 0.15% | 485.9 ± 0.8 ns | 0.16% | 47.11 GiB/s | 134.88 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Arrow/524288` | 4,958.2 ± 22.0 ns | 4,963.8 ns | 0.44% | 4,960.9 ± 25.5 ns | 0.51% | 36.93 GiB/s | 105.74 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Arrow/8388608` | 127.9 ± 4.6 us | 130.1 us | 3.64% | 127.9 ± 4.6 us | 3.63% | 22.94 GiB/s | 65.68 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Arrow/65536` | 486.7 ± 0.6 ns | 486.6 ns | 0.12% | 486.7 ± 0.6 ns | 0.12% | 47.03 GiB/s | 134.67 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Arrow/524288` | 4,918.1 ± 3.7 ns | 4,917.8 ns | 0.08% | 4,918.4 ± 4.0 ns | 0.08% | 37.23 GiB/s | 106.60 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Arrow/8388608` | 127.2 ± 6.2 us | 130.3 us | 4.85% | 127.3 ± 6.2 us | 4.89% | 23.07 GiB/s | 66.07 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_Arrow/65536` | 412.9 ± 0.6 ns | 412.7 ns | 0.15% | 412.9 ± 0.6 ns | 0.15% | 18.48 GiB/s | 158.73 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,200.0 ± 18.5 ns | 3,200.0 ns | 0.58% | 3,202.5 ± 18.7 ns | 0.58% | 19.07 GiB/s | 163.84 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 54.22 ± 0.10 us | 54.27 us | 0.19% | 54.24 ± 0.11 us | 0.20% | 18.01 GiB/s | 154.72 G/s | 1MB_L3_DRAM |

### `bench_codec_arrow_none` (33 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_DictDecode_I64_ArrowTake/256` | 196.3 ± 1.2 us | 196.8 us | 0.61% | 196.4 ± 1.2 us | 0.63% | 9.95 GiB/s | 1.34 G/s | - |
| `BM_DictDecode_I64_ArrowTake/16384` | 252.3 ± 3.1 us | 251.5 us | 1.21% | 252.3 ± 3.1 us | 1.23% | 7.74 GiB/s | 1.04 G/s | - |
| `BM_DictDecode_F32_ArrowTake/256` | 220.5 ± 0.8 us | 220.5 us | 0.35% | 220.5 ± 0.8 us | 0.35% | 4.43 GiB/s | 1.19 G/s | - |
| `BM_DictDecode_F32_ArrowTake/16384` | 226.4 ± 8.7 us | 222.1 us | 3.86% | 227.3 ± 10.6 us | 4.66% | 4.32 GiB/s | 1.16 G/s | - |
| `BM_DictEncode_I64_Arrow/100` | 6.615 ± 0.026 ms | 6.612 ms | 0.39% | 6.617 ± 0.028 ms | 0.43% | 302.35 MiB/s | 39.63 M/s | - |
| `BM_DictEncode_I64_Arrow/10000` | 5.114 ± 0.052 ms | 5.096 ms | 1.01% | 5.114 ± 0.052 ms | 1.02% | 391.14 MiB/s | 51.27 M/s | - |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 66.28 ± 0.42 us | 66.12 us | 0.63% | 66.28 ± 0.41 us | 0.62% | 942.96 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.508 ± 0.004 ms | 1.509 ms | 0.24% | 1.509 ± 0.005 ms | 0.30% | 662.98 MiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.03 ± 0.13 us | 20.00 us | 0.67% | 20.03 ± 0.13 us | 0.67% | 3.05 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 317.3 ± 0.3 us | 317.3 us | 0.10% | 317.6 ± 0.5 us | 0.15% | 3.08 GiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 72.46 ± 0.28 us | 72.49 us | 0.38% | 72.46 ± 0.28 us | 0.38% | 862.51 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.540 ± 0.003 ms | 1.540 ms | 0.17% | 1.541 ± 0.002 ms | 0.13% | 649.41 MiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 20.43 ± 0.07 us | 20.41 us | 0.34% | 20.45 ± 0.07 us | 0.36% | 2.99 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 333.2 ± 3.9 us | 333.0 us | 1.16% | 333.2 ± 3.9 us | 1.16% | 2.93 GiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_Snappy_Compress/65536` | 63.25 ± 0.12 us | 63.22 us | 0.19% | 63.29 ± 0.13 us | 0.20% | 988.07 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.291 ± 0.004 ms | 1.289 ms | 0.31% | 1.291 ± 0.004 ms | 0.31% | 774.70 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 66.11 ± 0.12 us | 66.12 us | 0.19% | 66.13 ± 0.15 us | 0.22% | 945.46 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.102 ± 0.002 ms | 1.101 ms | 0.18% | 1.103 ± 0.002 ms | 0.14% | 907.44 MiB/s | - | ratio=4.30x |
| `BM_Fixed16Eq_Arrow/65536` | 352.9 ± 0.9 us | 352.4 us | 0.26% | 352.9 ± 0.9 us | 0.26% | 5.53 GiB/s | 185.71 M/s | - |
| `BM_VarlenStrEq_Arrow/65536` | 495.7 ± 5.7 us | 495.5 us | 1.15% | 499.7 ± 8.9 us | 1.78% | 6.94 GiB/s | 132.23 M/s | - |
| `BM_SubstrSearch_Arrow/65536/4` | 247.0 ± 4.8 us | 245.5 us | 1.96% | 248.0 ± 5.4 us | 2.17% | 253.07 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/8` | 222.7 ± 5.9 us | 220.3 us | 2.67% | 223.6 ± 7.0 us | 3.12% | 280.86 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/16` | 245.7 ± 1.6 us | 246.4 us | 0.65% | 247.2 ± 2.3 us | 0.91% | 254.42 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/4` | 3.820 ± 0.036 ms | 3.817 ms | 0.94% | 3.843 ± 0.055 ms | 1.43% | 261.83 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.462 ± 0.042 ms | 3.473 ms | 1.22% | 3.484 ± 0.068 ms | 1.95% | 288.87 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.892 ± 0.047 ms | 3.886 ms | 1.22% | 3.985 ± 0.094 ms | 2.36% | 257.00 MiB/s | - | - |
| `BM_StringSplit_Arrow/65536` | 280.3 ± 2.4 us | 279.3 us | 0.87% | 281.7 ± 2.4 us | 0.85% | 222.99 MiB/s | - | - |
| `BM_StringSplit_Arrow/1048576` | 4.390 ± 0.102 ms | 4.356 ms | 2.33% | 4.453 ± 0.134 ms | 3.02% | 227.91 MiB/s | - | - |
| `BM_LikeMatch_Arrow/0` | 2.658 ± 0.026 ms | 2.675 ms | 0.97% | 2.687 ± 0.039 ms | 1.45% | 282.52 MiB/s | 6.16 M/s | %needle% |
| `BM_LikeMatch_Arrow/1` | 107.1 ± 2.8 us | 106.4 us | 2.62% | 108.2 ± 3.0 us | 2.82% | 6.85 GiB/s | 153.06 M/s | prefix% |
| `BM_LikeMatch_Arrow/2` | 139.8 ± 2.1 us | 140.1 us | 1.50% | 141.6 ± 3.8 us | 2.66% | 5.25 GiB/s | 117.20 M/s | %suffix |
| `BM_LikeMatch_Arrow/3` | 3.992 ± 0.039 ms | 3.977 ms | 0.97% | 4.006 ± 0.043 ms | 1.08% | 188.09 MiB/s | 4.10 M/s | %foo%bar% |
| `BM_RegexMatch_Arrow` | 554.2 ± 4.6 us | 553.3 us | 0.82% | 561.2 ± 15.7 us | 2.81% | 622.44 MiB/s | 7.39 M/s | - |
