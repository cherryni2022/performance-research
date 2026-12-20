# SIMD Benchmark Statistical Digest (5 Repetitions)

## 1. Run Metadata & Execution Records

- **Run ID**: `20261217T153510Z_intel-xeon-2.30ghz-avx2_r5` (schema `simd-bench-run/v1`, source `migrated`)
- **Input directory**: `results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5` (`results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5/json`)
- **JSON files parsed**: 17 | **Total cases**: 1264 | **Unique `(suite, case)`**: 1264
- **Git**: commit `48aa01f` (branch `-`)
- **Timing (UTC)**: `2026-12-17T15:35:10+00:00` → `2026-12-17T15:43:52+00:00` (total wall: `- s`)
- **Load average (start)**: `[1.00439, 1.2959, 1.49316]`
- **Host / CPU**: `Intel(R) Xeon(R) CPU @ 2.30GHz` | 4 cores @ 2300 MHz (`devbox`, `-`, `-`)
- **CPU SIMD flags**: `sse4_2 avx avx2 fma f16c bmi1 bmi2 popcnt pclmulqdq`
- **Caches**: L1D 32 KiB (x2), L1I 32 KiB (x2), L2U 256 KiB (x2), L3U 46080 KiB (x4)
- **Build**: dir=`-` generator=`-` type=`-` compiler=`-` arrow=`-` compiled_isa=`-`
- **CMake options**: `ENABLE_NATIVE_SIMD=None` `ENABLE_ARROW_BENCH=None` `ENABLE_EXT_SIMD_LIBS=None`
- **Benchmark library**: `debug` (Google Benchmark `?`)
- **Benchmark args**: repetitions=`5` min_time=`None` filter=`None` pin_cpu=`None` | build_performed=`None` ctest=`None`
- **Notes**:
  - Originally archived at results/multi_run_5reps (commit 44011cd); exclusive-CPU total 535 s per docs/benchmark_report_5reps.md; GCC 13.3.0 Release -O3 AVX2; Arrow 26.0.1

### Suite Execution Records

| Suite | Binary | ARROW Level | Filter | Status | Exit | Wall s | User s | Sys s | Max RSS MiB | Cases | Expected | Coverage |
| :--- | :--- | :--- | :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |
| `bench_agg_arrow_none` | `bench_agg_filter_bitmap` | `NONE` | - | `ok` | 0 | - | - | - | - | 55 | - | - |
| `bench_agg_filter_bitmap` | `bench_agg_filter_bitmap` | `unset` | - | `ok` | 0 | - | - | - | - | 258 | - | - |
| `bench_arrow_none` | `bench_arrow` | `NONE` | - | `ok` | 0 | - | - | - | - | 25 | - | - |
| `bench_arrow_simd` | `bench_arrow` | `unset` | - | `ok` | 0 | - | - | - | - | 25 | - | - |
| `bench_codec_arrow_none` | `bench_codec_string` | `NONE` | - | `ok` | 0 | - | - | - | - | 33 | - | - |
| `bench_codec_string` | `bench_codec_string` | `unset` | - | `ok` | 0 | - | - | - | - | 168 | - | - |
| `bench_compute` | `bench_compute` | `unset` | - | `ok` | 0 | - | - | - | - | 36 | - | - |
| `bench_filter_encoding` | `bench_filter_encoding` | `unset` | - | `ok` | 0 | - | - | - | - | 38 | - | - |
| `bench_hash` | `bench_hash` | `unset` | - | `ok` | 0 | - | - | - | - | 33 | - | - |
| `bench_hash_aggregate` | `bench_hash_aggregate` | `unset` | - | `ok` | 0 | - | - | - | - | 18 | - | - |
| `bench_hash_join` | `bench_hash_join` | `unset` | - | `ok` | 0 | - | - | - | - | 15 | - | - |
| `bench_hash_libs` | `bench_hash_libs` | `unset` | - | `ok` | 0 | - | - | - | - | 162 | - | - |
| `bench_hashtable_bloom` | `bench_hashtable_bloom` | `unset` | - | `ok` | 0 | - | - | - | - | 78 | - | - |
| `bench_memory` | `bench_memory` | `unset` | - | `ok` | 0 | - | - | - | - | 42 | - | - |
| `bench_sort_vector` | `bench_sort_vector` | `unset` | - | `ok` | 0 | - | - | - | - | 159 | - | - |
| `bench_string` | `bench_string` | `unset` | - | `ok` | 0 | - | - | - | - | 37 | - | - |
| `bench_text_parsing` | `bench_text_parsing` | `unset` | - | `ok` | 0 | - | - | - | - | 82 | - | - |

### File Inventory

| JSON File | Cases | Reps | Median CPU CV% | Cases CPU CV > 5% | Median Real CV% |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `bench_compute.json` | 36 | 5 | 0.88% | 5 | 1.06% |
| `bench_memory.json` | 42 | 5 | 1.05% | 2 | 1.27% |
| `bench_string.json` | 37 | 5 | 0.96% | 0 | 1.33% |
| `bench_hash.json` | 33 | 5 | 1.49% | 2 | 2.43% |
| `bench_filter_encoding.json` | 38 | 5 | 1.31% | 1 | 2.31% |
| `bench_text_parsing.json` | 82 | 5 | 1.70% | 7 | 2.70% |
| `bench_hash_libs.json` | 162 | 5 | 0.88% | 6 | 1.29% |
| `bench_hash_aggregate.json` | 18 | 5 | 1.60% | 1 | 2.19% |
| `bench_hash_join.json` | 15 | 5 | 2.30% | 2 | 3.35% |
| `bench_agg_filter_bitmap.json` | 258 | 5 | 1.12% | 13 | 1.65% |
| `bench_codec_string.json` | 168 | 5 | 1.36% | 12 | 1.97% |
| `bench_hashtable_bloom.json` | 78 | 5 | 0.92% | 2 | 1.39% |
| `bench_sort_vector.json` | 159 | 5 | 1.08% | 0 | 1.37% |
| `bench_arrow_simd.json` | 25 | 5 | 2.82% | 9 | 3.62% |
| `bench_arrow_none.json` | 25 | 5 | 3.02% | 9 | 3.63% |
| `bench_agg_arrow_none.json` | 55 | 5 | 1.22% | 2 | 1.84% |
| `bench_codec_arrow_none.json` | 33 | 5 | 1.69% | 2 | 2.61% |

## 2. Coverage Check

- **`simd_bench_all` vs individual union**: not recorded for this run (migrated/imported).

## 3. Overall Stability Summary (CV% Distribution)

| Metric | N | Min | P25 | Median | P75 | P95 | Max | CV ≤ 2% / ≤ 5% | CV > 5% / > 10% |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| CPU Time CV% | 1264 | 0.16% | 0.75% | **1.17%** | 2.15% | 5.43% | 214.85% | 912 (72.2%) / 1189 (94.1%) | 75 (5.9%) / 25 (2.0%) |
| Real Time CV% | 1264 | 0.10% | 0.95% | **1.70%** | 3.22% | 7.73% | 214.84% | 729 (57.7%) / 1109 (87.7%) | 155 (12.3%) / 42 (3.3%) |

### High-Jitter Cases (CPU or Real Time CV > 5%: 155 cases)

| Suite | Benchmark | CPU Mean ± StdDev | CPU CV% | Real Mean ± StdDev | Real CV% | Throughput | Label |
| :--- | :--- | ---: | ---: | ---: | ---: | ---: | :--- |
| `bench_text_parsing` | `BM_CSV_Arrow_BlockParser/262144/0/0` | 16.89 ± 36.29 ms | **214.85%** | 16.91 ± 36.33 ms | 214.84% | 303.64 MiB/s | numeric |
| `bench_arrow_simd` | `BM_Arrow_AddFloat64/1048576` | 13.87 ± 25.96 ms | **187.18%** | 13.96 ± 26.15 ms | 187.40% | 8.39 GiB/s | - |
| `bench_arrow_none` | `BM_Arrow_AddFloat64/1048576` | 14.32 ± 25.82 ms | **180.24%** | 14.33 ± 25.82 ms | 180.24% | 7.46 GiB/s | - |
| `bench_arrow_none` | `BM_Arrow_DictionaryEncodeInt64/100000` | 36.25 ± 40.09 ms | **110.58%** | 36.30 ± 40.10 ms | 110.49% | - | - |
| `bench_arrow_none` | `BM_Arrow_Acero_HashAggregate/100000` | 105.2 ± 76.3 ms | **72.46%** | 105.8 ± 76.1 ms | 71.88% | - | - |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashAggregate/100000` | 72.29 ± 50.92 ms | **70.43%** | 77.32 ± 49.12 ms | 63.53% | - | - |
| `bench_arrow_none` | `BM_Arrow_BitmapAndCount/1048576` | 19.11 ± 4.51 us | **23.59%** | 19.17 ± 4.52 us | 23.57% | 20.07 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.097 ± 0.242 ms | **22.04%** | 1.099 ± 0.242 ms | 21.99% | 7.39 GiB/s | null=0% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_SIMD/8388608` | 541.1 ± 78.5 us | **14.51%** | 573.9 ± 122.9 us | 21.41% | 16.49 GiB/s | 1MB_L3_DRAM |
| `bench_compute` | `BM_SumI64_SIMD/4096` | 372.4 ± 78.8 ns | **21.15%** | 373.8 ± 79.6 ns | 21.29% | 86.26 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgF64_DorisBitmap/1048576/0` | 537.7 ± 114.1 us | **21.22%** | 543.6 ± 112.1 us | 20.63% | 15.11 GiB/s | null=0% |
| `bench_hash_libs` | `BM_HashLib_XXH64/65536` | 7,452.3 ± 1,474.7 ns | **19.79%** | 7,628.7 ± 1,590.1 ns | 20.84% | 8.43 GiB/s | scalar |
| `bench_compute` | `BM_MinMaxI32_SIMD/65536` | 9,933.4 ± 1,910.2 ns | **19.23%** | 9,936.0 ± 1,911.4 ns | 19.24% | 25.60 GiB/s | - |
| `bench_arrow_none` | `BM_Arrow_Acero_HashJoin/5/1` | 32.12 ± 5.62 ms | **17.50%** | 32.67 ± 5.70 ms | 17.46% | - | - |
| `bench_codec_string` | `BM_SubstrSearch_SIMD_2Char/1048576/16` | 116.5 ± 17.6 us | **15.12%** | 118.3 ± 19.6 us | 16.59% | 8.52 GiB/s | - |
| `bench_hash_libs` | `BM_HashLib_XXH3_64_Scalar/256` | 53.47 ± 8.65 ns | **16.17%** | 53.87 ± 8.57 ns | 15.91% | 4.55 GiB/s | XXH_SCALAR |
| `bench_codec_string` | `BM_DeltaDecode_I32_SIMD/65536` | 18.72 ± 0.22 us | **1.16%** | 20.03 ± 3.05 us | 15.21% | 13.04 GiB/s | - |
| `bench_hashtable_bloom` | `BM_HashTableProbe_StdUnorderedMap/262144/85/90` | 3.821 ± 0.508 ms | **13.30%** | 3.849 ± 0.564 ms | 14.65% | - | L3 load=85% hit=90% |
| `bench_codec_string` | `BM_BitPack12_SIMD/65536` | 13.56 ± 0.44 us | **3.26%** | 14.99 ± 2.19 us | 14.59% | 18.01 GiB/s | - |
| `bench_hash_libs` | `BM_HashLib_XXH3_64_Scalar/65536` | 9,769.4 ± 1,374.6 ns | **14.07%** | 9,968.8 ± 1,331.7 ns | 13.36% | 6.35 GiB/s | XXH_SCALAR |
| `bench_arrow_none` | `BM_Arrow_DictionaryEncodeInt64/100` | 3.763 ± 0.190 ms | **5.05%** | 3.915 ± 0.509 ms | 13.01% | - | - |
| `bench_hash_aggregate` | `BM_HashAgg_DorisSwissStyle/50000/1` | 28.48 ± 0.96 ms | **3.36%** | 30.92 ± 3.83 ms | 12.38% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Or_Scalar/524288` | 6,898.3 ± 228.2 ns | **3.31%** | 7,209.5 ± 865.5 ns | 12.01% | 26.57 GiB/s | 64KB_L2 |
| `bench_arrow_simd` | `BM_Arrow_DictionaryEncodeInt64/100000` | 19.98 ± 2.37 ms | **11.86%** | 20.33 ± 2.37 ms | 11.66% | - | - |
| `bench_agg_filter_bitmap` | `BM_SelVec_DorisLUT/50` | 205.6 ± 7.9 us | **3.83%** | 216.5 ± 25.5 us | 11.80% | 4.76 GiB/s | sel=50% |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_ClickHouse/65536/0` | 13.95 ± 1.47 us | **10.50%** | 14.16 ± 1.66 us | 11.74% | 35.27 GiB/s | null=0% |
| `bench_codec_string` | `BM_DictEncode_I64_Arrow/100` | 6.868 ± 0.169 ms | **2.45%** | 7.342 ± 0.861 ms | 11.73% | 291.35 MiB/s | - |
| `bench_compute` | `BM_CmpGtI32_SIMD/65536` | 5,848.4 ± 678.2 ns | **11.60%** | 5,862.0 ± 672.9 ns | 11.48% | 52.85 GiB/s | - |
| `bench_codec_string` | `BM_SubstrSearch_Volnitsky/1048576/16` | 71.73 ± 3.80 us | **5.30%** | 76.35 ± 8.73 us | 11.44% | 13.64 GiB/s | - |
| `bench_text_parsing` | `BM_JSON_Simdjson_DOM_SIMD/65536` | 92.08 ± 6.86 us | **7.45%** | 94.61 ± 10.77 us | 11.38% | 683.26 MiB/s | haswell |
| `bench_codec_string` | `BM_StringSplit_SIMD/65536` | 18.78 ± 2.09 us | **11.13%** | 18.82 ± 2.12 us | 11.25% | 3.29 GiB/s | - |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashJoin/50/1` | 35.68 ± 1.01 ms | **2.82%** | 37.93 ± 4.23 ms | 11.15% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_DorisBitmap/1048576/10` | 429.0 ± 21.3 us | **4.96%** | 450.2 ± 50.2 us | 11.14% | 18.25 GiB/s | null=10% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BytesToBits_SIMD/8388608` | 452.5 ± 8.7 us | **1.92%** | 475.0 ± 52.8 us | 11.11% | 19.43 GiB/s | 1MB_L3_DRAM |
| `bench_hash_libs` | `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 205.4 ± 11.1 us | **5.40%** | 216.2 ± 23.9 us | 11.06% | 4.77 GiB/s | AVX2 |
| `bench_text_parsing` | `BM_UTF8_Validate_Simdutf_Fallback/65536/0` | 3,977.3 ± 426.9 ns | **10.73%** | 4,066.4 ± 449.1 ns | 11.04% | 15.47 GiB/s | fallback/ascii |
| `bench_arrow_none` | `BM_Arrow_Acero_HashAggregate/10000` | 12.23 ± 1.33 ms | **10.88%** | 12.23 ± 1.33 ms | 10.90% | - | - |
| `bench_agg_filter_bitmap` | `BM_FilterPredI32_Scalar/65536/50` | 351.6 ± 6.1 us | **1.72%** | 367.6 ± 39.7 us | 10.79% | 711.14 MiB/s | sel=50% |
| `bench_hash_aggregate` | `BM_HashAgg_ClickHouseStyle/300000/1` | 74.49 ± 7.96 ms | **10.68%** | 74.76 ± 7.85 ms | 10.51% | - | - |
| `bench_hash_aggregate` | `BM_HashAgg_DorisSwissStyle/300000/1` | 65.16 ± 2.34 ms | **3.59%** | 69.30 ± 7.24 ms | 10.45% | - | - |
| `bench_hash_join` | `BM_HashJoin_Doris_WithSIMDBloom/20` | 11.87 ± 0.76 ms | **6.43%** | 12.10 ± 1.22 ms | 10.04% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_Scalar/1048576/10` | 2.347 ± 0.208 ms | **8.86%** | 2.371 ± 0.238 ms | 10.02% | 3.35 GiB/s | null=10% |
| `bench_hash` | `BM_BatchHashU64_MurmurScalar/65536` | 132.3 ± 7.4 us | **5.57%** | 136.6 ± 13.4 us | 9.83% | 3.70 GiB/s | - |
| `bench_codec_arrow_none` | `BM_RegexMatch_Arrow` | 631.4 ± 42.1 us | **6.68%** | 661.4 ± 63.6 us | 9.61% | 548.18 MiB/s | - |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_WithSIMDBloom/20` | 13.04 ± 1.00 ms | **7.64%** | 13.20 ± 1.26 ms | 9.52% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_Scalar/1048576/0` | 902.0 ± 68.6 us | **7.61%** | 919.1 ± 87.4 us | 9.51% | 8.70 GiB/s | null=0% |
| `bench_arrow_simd` | `BM_Arrow_DictionaryEncodeInt64/100` | 4.131 ± 0.346 ms | **8.37%** | 4.217 ± 0.393 ms | 9.32% | - | - |
| `bench_agg_arrow_none` | `BM_FilterPredI32_Arrow/1048576/90` | 2.384 ± 0.193 ms | **8.09%** | 2.416 ± 0.222 ms | 9.18% | 1.65 GiB/s | sel=90% |
| `bench_arrow_simd` | `BM_Arrow_SumInt64/65536` | 14.09 ± 1.06 us | **7.54%** | 14.21 ± 1.30 us | 9.12% | 34.80 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgF64_ClickHouse/1048576/10` | 685.8 ± 59.2 us | **8.64%** | 690.5 ± 62.9 us | 9.11% | 11.46 GiB/s | null=10% |
| `bench_codec_string` | `BM_RleDecode_I32_Scalar/4` | 768.5 ± 27.0 us | **3.52%** | 802.7 ± 71.9 us | 8.96% | 1.27 GiB/s | runs=65578 |
| `bench_codec_string` | `BM_DeltaEncode_I64_Scalar/65536` | 54.32 ± 0.92 us | **1.69%** | 56.35 ± 4.99 us | 8.86% | 8.99 GiB/s | - |
| `bench_hash_libs` | `BM_BatchFixed_XXH3_64_AVX2/512` | 3.901 ± 0.161 ms | **4.12%** | 4.032 ± 0.352 ms | 8.73% | 8.02 GiB/s | XXH_AVX2 |
| `bench_memory` | `BM_Memset_Scalar/1048576` | 63.83 ± 5.37 us | **8.41%** | 64.08 ± 5.58 us | 8.71% | 15.38 GiB/s | - |
| `bench_hash` | `BM_HashBytes_SIMDStripe/65536` | 2,698.8 ± 229.4 ns | **8.50%** | 2,699.0 ± 229.3 ns | 8.50% | 22.73 GiB/s | - |
| `bench_hashtable_bloom` | `BM_CtrlTagMatch16_Scalar/65536` | 936.9 ± 3.6 us | **0.38%** | 991.1 ± 82.8 us | 8.35% | 1.04 GiB/s | 16B-group |
| `bench_codec_string` | `BM_LikeMatch_Arrow/1` | 118.1 ± 5.3 us | **4.49%** | 120.6 ± 10.0 us | 8.28% | 6.22 GiB/s | prefix% |
| `bench_text_parsing` | `BM_UTF8_Validate_Simdutf_Fallback/1048576/1` | 1.585 ± 0.108 ms | **6.82%** | 1.603 ± 0.131 ms | 8.19% | 633.20 MiB/s | fallback/multilingual |
| `bench_hashtable_bloom` | `BM_HashTableProbe_StdUnorderedMap/262144/85/10` | 5.172 ± 0.417 ms | **8.06%** | 5.175 ± 0.418 ms | 8.07% | - | L3 load=85% hit=10% |
| `bench_arrow_none` | `BM_Arrow_Acero_HashJoin/50/1` | 38.62 ± 2.97 ms | **7.70%** | 38.89 ± 3.13 ms | 8.06% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Scalar/524288/50` | 3.353 ± 0.234 ms | **6.98%** | 3.418 ± 0.270 ms | 7.88% | 18.71 MiB/s | 64KB_L2 density=50% |
| `bench_agg_arrow_none` | `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.102 ± 0.037 ms | **3.40%** | 1.126 ± 0.088 ms | 7.86% | 7.09 GiB/s | null=0% |
| `bench_filter_encoding` | `BM_FilterI32_Scalar/50` | 1.549 ± 0.092 ms | **5.96%** | 1.579 ± 0.123 ms | 7.80% | - | - |
| `bench_agg_filter_bitmap` | `BM_SelVec_Tzcnt/10` | 348.6 ± 14.9 us | **4.28%** | 354.5 ± 27.4 us | 7.73% | 2.81 GiB/s | sel=10% |
| `bench_text_parsing` | `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/1` | 142.0 ± 5.7 us | **4.01%** | 148.5 ± 11.4 us | 7.70% | 440.71 MiB/s | fallback/multilingual |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Bmi2/524288/10` | 117.6 ± 4.2 us | **3.56%** | 123.2 ± 9.3 us | 7.53% | 532.21 MiB/s | 64KB_L2 density=10% |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_Scalar/65536/0` | 52.03 ± 1.04 us | **2.00%** | 55.00 ± 4.13 us | 7.50% | 9.39 GiB/s | null=0% |
| `bench_text_parsing` | `BM_UTF8_Validate_Arrow/4096/0` | 424.5 ± 8.6 ns | **2.02%** | 443.4 ± 33.0 ns | 7.44% | 8.99 GiB/s | arrow/ascii |
| `bench_agg_arrow_none` | `BM_TakeGatherI32_Arrow/65536/0` | 59.44 ± 4.04 us | **6.79%** | 59.80 ± 4.45 us | 7.43% | 12.37 GiB/s | L2_L3_sequential |
| `bench_codec_string` | `BM_RegexMatch_Arrow` | 566.9 ± 10.0 us | **1.77%** | 596.5 ± 44.2 us | 7.41% | 608.67 MiB/s | - |
| `bench_codec_string` | `BM_SubstrSearch_Volnitsky/65536/4` | 13.30 ± 0.86 us | **6.46%** | 13.53 ± 1.00 us | 7.37% | 4.60 GiB/s | - |
| `bench_arrow_simd` | `BM_Arrow_FilterInt32/90` | 560.9 ± 36.7 us | **6.54%** | 566.4 ± 41.4 us | 7.31% | - | - |
| `bench_memory` | `BM_Memcpy_Libc/16384` | 183.1 ± 13.1 ns | **7.13%** | 183.5 ± 13.3 ns | 7.24% | 83.67 GiB/s | - |
| `bench_codec_string` | `BM_LikeMatch_SIMD/1` | 34.88 ± 0.68 us | **1.94%** | 36.31 ± 2.63 us | 7.24% | 21.03 GiB/s | prefix% hits=928 |
| `bench_hash_libs` | `BM_HashLib_HighwayHash64_SSE41/1048576` | 171.8 ± 9.1 us | **5.30%** | 178.0 ± 12.9 us | 7.22% | 5.70 GiB/s | SSE4.1 |
| `bench_hash_libs` | `BM_HashLib_XXH64/16` | 9.048 ± 0.347 ns | **3.84%** | 9.384 ± 0.677 ns | 7.22% | 1.65 GiB/s | scalar |
| `bench_arrow_simd` | `BM_Arrow_BitmapAndCount/1048576` | 15.07 ± 0.82 us | **5.44%** | 15.40 ± 1.11 us | 7.19% | 24.35 GiB/s | - |
| `bench_codec_string` | `BM_DictEncode_I64_SwissSIMD/10000` | 2.176 ± 0.070 ms | **3.23%** | 2.223 ± 0.157 ms | 7.05% | 919.87 MiB/s | - |
| `bench_hash_libs` | `BM_BatchFixed_HighwayHash64_AVX2/512` | 6.590 ± 0.363 ms | **5.50%** | 6.758 ± 0.472 ms | 6.98% | 4.75 GiB/s | AVX2 |
| `bench_text_parsing` | `BM_CSV_Scalar_Parse/262144/1` | 307.0 ± 4.0 us | **1.32%** | 329.0 ± 22.7 us | 6.90% | 814.76 MiB/s | quoted |
| `bench_arrow_none` | `BM_Arrow_Acero_HashJoin/5/0` | 34.30 ± 2.25 ms | **6.57%** | 34.41 ± 2.35 ms | 6.84% | - | - |
| `bench_text_parsing` | `BM_Base64_Decode_Simdutf_SIMD/4096` | 473.4 ± 10.1 ns | **2.14%** | 484.1 ± 32.7 ns | 6.75% | 10.75 GiB/s | haswell |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Scalar/8388608/10` | 20.19 ± 1.19 ms | **5.90%** | 20.32 ± 1.37 ms | 6.75% | 49.67 MiB/s | 1MB_L3_DRAM density=10% |
| `bench_codec_string` | `BM_SubstrSearch_SIMD_1Char/65536/16` | 41.74 ± 2.78 us | **6.67%** | 41.81 ± 2.82 us | 6.73% | 1.47 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_FilterPredI32_Arrow/65536/50` | 273.6 ± 16.0 us | **5.86%** | 274.8 ± 18.5 us | 6.73% | 916.22 MiB/s | sel=50% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_And_SIMD/8388608` | 130.1 ± 8.5 us | **6.57%** | 130.6 ± 8.7 us | 6.69% | 22.60 GiB/s | 1MB_L3_DRAM |
| `bench_codec_string` | `BM_BitUnpack12_SIMD/65536` | 11.89 ± 0.51 us | **4.25%** | 12.18 ± 0.78 us | 6.44% | 20.56 GiB/s | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumI64_Arrow/65536/10` | 189.7 ± 12.2 us | **6.41%** | 190.0 ± 12.0 us | 6.32% | 2.58 GiB/s | null=10% |
| `bench_text_parsing` | `BM_Base64_Encode_Simdutf_SIMD/4096` | 364.6 ± 21.0 ns | **5.77%** | 368.8 ± 23.5 ns | 6.38% | 10.49 GiB/s | haswell |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashJoin/5/1` | 26.61 ± 1.59 ms | **5.99%** | 26.90 ± 1.71 ms | 6.35% | - | - |
| `bench_filter_encoding` | `BM_BitUnpack_SIMD/8` | 52.67 ± 2.24 us | **4.26%** | 53.24 ± 3.38 us | 6.35% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToIndexes_Bmi2/524288/1` | 91.85 ± 1.48 us | **1.61%** | 96.10 ± 6.07 us | 6.32% | 680.56 MiB/s | 64KB_L2 density=1% |
| `bench_agg_filter_bitmap` | `BM_FilterPredI32_DorisLUT/1048576/10` | 270.8 ± 12.8 us | **4.73%** | 272.9 ± 17.1 us | 6.28% | 14.45 GiB/s | sel=10% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_SIMD/8388608` | 44.05 ± 1.39 us | **3.16%** | 45.06 ± 2.79 us | 6.19% | 22.19 GiB/s | 1MB_L3_DRAM |
| `bench_compute` | `BM_SaxpyF32_SIMD/4096` | 456.5 ± 28.2 ns | **6.18%** | 456.9 ± 28.2 ns | 6.17% | 100.57 GiB/s | - |
| `bench_codec_arrow_none` | `BM_LikeMatch_Arrow/1` | 132.8 ± 5.0 us | **3.80%** | 135.8 ± 8.4 us | 6.16% | 5.53 GiB/s | prefix% |
| `bench_hash_libs` | `BM_HashLib_XXH3_64_Scalar/1024` | 185.5 ± 6.1 ns | **3.30%** | 190.0 ± 11.6 ns | 6.13% | 5.14 GiB/s | XXH_SCALAR |
| `bench_codec_string` | `BM_SubstrSearch_SIMD_2Char/1048576/8` | 74.63 ± 3.90 us | **5.23%** | 75.76 ± 4.60 us | 6.07% | 13.11 GiB/s | - |
| `bench_codec_string` | `BM_LikeMatch_Arrow/0` | 2.725 ± 0.164 ms | **6.01%** | 2.750 ± 0.159 ms | 5.79% | 276.26 MiB/s | %needle% |
| `bench_agg_arrow_none` | `BM_AggNull_Count_Arrow/1048576/10` | 8,890.3 ± 359.3 ns | **4.04%** | 8,998.1 ± 539.5 ns | 6.00% | - | null=10% |
| `bench_text_parsing` | `BM_JSON_Simdjson_Minify_SIMD/2097152` | 252.3 ± 13.1 us | **5.18%** | 253.4 ± 15.1 us | 5.96% | 7.76 GiB/s | haswell |
| `bench_arrow_simd` | `BM_Arrow_DictionaryEncodeInt64/10000` | 5.364 ± 0.274 ms | **5.10%** | 5.506 ± 0.326 ms | 5.92% | - | - |
| `bench_codec_arrow_none` | `BM_ArrowCodec_Snappy_Compress/65536` | 67.06 ± 2.95 us | **4.41%** | 68.12 ± 4.03 us | 5.91% | 933.36 MiB/s | ratio=4.33x |
| `bench_text_parsing` | `BM_UTF8_Validate_Arrow/1048576/0` | 107.7 ± 3.0 us | **2.76%** | 111.2 ± 6.5 us | 5.81% | 9.08 GiB/s | arrow/ascii |
| `bench_text_parsing` | `BM_JSON_Nlohmann_ParseSum/2097152` | 77.93 ± 4.35 ms | **5.58%** | 80.42 ± 4.66 ms | 5.80% | 25.73 MiB/s | nlohmann_scalar |
| `bench_codec_string` | `BM_DictEncode_I64_Arrow/10000` | 5.722 ± 0.314 ms | **5.48%** | 5.749 ± 0.333 ms | 5.78% | 350.36 MiB/s | - |
| `bench_codec_string` | `BM_LikeMatch_Scalar/3` | 1.648 ± 0.095 ms | **5.76%** | 1.658 ± 0.095 ms | 5.73% | 456.81 MiB/s | %foo%bar% hits=864 |
| `bench_hashtable_bloom` | `BM_HashTableProbe_AbslFlatHashMap/262144/85/10` | 1.360 ± 0.041 ms | **3.00%** | 1.378 ± 0.079 ms | 5.75% | - | L3 load=85% hit=10% |
| `bench_agg_filter_bitmap` | `BM_AggNull_SumF64_ClickHouse/1048576/10` | 462.0 ± 26.5 us | **5.74%** | 470.2 ± 24.8 us | 5.27% | 16.95 GiB/s | null=10% |
| `bench_codec_string` | `BM_Fixed16Cmp_SIMD/65536` | 119.5 ± 6.4 us | **5.33%** | 120.6 ± 6.9 us | 5.70% | 16.38 GiB/s | - |
| `bench_hash_libs` | `BM_HashLib_XXH3_64_Scalar/64` | 14.94 ± 0.65 ns | **4.32%** | 15.53 ± 0.89 ns | 5.70% | 4.00 GiB/s | XXH_SCALAR |
| `bench_agg_arrow_none` | `BM_AggNull_SumI64_Arrow/65536/10` | 169.1 ± 3.5 us | **2.05%** | 174.6 ± 9.9 us | 5.70% | 2.89 GiB/s | null=10% |
| `bench_hash` | `BM_BatchHashU64_CRC32HW/1048576` | 1.365 ± 0.037 ms | **2.75%** | 1.411 ± 0.080 ms | 5.67% | 5.73 GiB/s | - |
| `bench_sort_vector` | `BM_SortI32_VQSort/4096/0` | 21.60 ± 1.07 us | **4.96%** | 21.77 ± 1.23 us | 5.63% | 724.90 MiB/s | random |
| `bench_hash_libs` | `BM_BatchFixed_XXH3_64_AVX2/64` | 620.5 ± 19.6 us | **3.16%** | 652.6 ± 36.7 us | 5.63% | 6.30 GiB/s | XXH_AVX2 |
| `bench_hash_join` | `BM_HashJoin_ScalarStdMap/20` | 81.06 ± 3.38 ms | **4.16%** | 81.92 ± 4.60 ms | 5.62% | - | - |
| `bench_codec_string` | `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.135 ± 0.032 ms | **2.80%** | 1.155 ± 0.065 ms | 5.60% | 881.57 MiB/s | ratio=4.30x |
| `bench_codec_string` | `BM_SubstrSearch_SIMD_1Char/65536/8` | 21.12 ± 1.18 us | **5.59%** | 21.14 ± 1.17 us | 5.56% | 2.90 GiB/s | - |
| `bench_filter_encoding` | `BM_BitUnpack_Scalar/8` | 852.9 ± 38.0 us | **4.46%** | 863.6 ± 47.9 us | 5.55% | - | - |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_BitsToBytes_Scalar/524288` | 237.5 ± 10.4 us | **4.39%** | 238.8 ± 13.2 us | 5.54% | 2.32 GiB/s | 64KB_L2 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Or_Arrow/524288` | 5,023.1 ± 63.7 ns | **1.27%** | 5,371.0 ± 297.2 ns | 5.53% | 36.46 GiB/s | 64KB_L2 |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_HwU64/8388608` | 80.47 ± 3.05 us | **3.79%** | 82.68 ± 4.57 us | 5.53% | 12.15 GiB/s | 1MB_L3_DRAM |
| `bench_text_parsing` | `BM_CSV_StructuralScan_SIMD/2097152/0` | 634.0 ± 30.8 us | **4.85%** | 636.1 ± 35.2 us | 5.53% | 3.09 GiB/s | numeric |
| `bench_codec_string` | `BM_ArrowCodec_Snappy_Compress/1048576` | 1.319 ± 0.046 ms | **3.50%** | 1.339 ± 0.074 ms | 5.53% | 758.89 MiB/s | ratio=4.30x |
| `bench_codec_arrow_none` | `BM_StringSplit_Arrow/65536` | 285.3 ± 3.7 us | **1.29%** | 296.2 ± 16.4 us | 5.52% | 219.07 MiB/s | - |
| `bench_hash_libs` | `BM_BatchFixed_HighwayHash64_Portable/32` | 12.69 ± 0.36 ms | **2.86%** | 12.96 ± 0.71 ms | 5.50% | 157.71 MiB/s | Portable |
| `bench_hashtable_bloom` | `BM_BloomProbe_StandardScalarK7/65536/1` | 2.256 ± 0.091 ms | **4.03%** | 2.293 ± 0.125 ms | 5.46% | 443.89 MiB/s | 64KB(L2) hit=1% |
| `bench_agg_filter_bitmap` | `BM_BitmapOps_Popcount_ScalarLUT/524288` | 79.86 ± 3.98 us | **4.99%** | 80.84 ± 4.41 us | 5.46% | 784.13 MiB/s | 64KB_L2 |
| `bench_hash_join` | `BM_HashJoin_Doris_NoBloom/20` | 21.03 ± 0.99 ms | **4.70%** | 21.20 ± 1.15 ms | 5.44% | - | - |
| `bench_hashtable_bloom` | `BM_BloomProbe_ParquetSBBF_Scalar/4194304/50` | 2.618 ± 0.075 ms | **2.85%** | 2.669 ± 0.144 ms | 5.40% | 382.29 MiB/s | 4MB(L3) hit=50% |
| `bench_arrow_simd` | `BM_Arrow_Acero_HashJoin/50/0` | 35.53 ± 1.47 ms | **4.12%** | 35.94 ± 1.94 ms | 5.39% | - | - |
| `bench_hash_libs` | `BM_BatchFixed_XXH3_64_Scalar/32` | 208.6 ± 8.0 us | **3.83%** | 211.7 ± 11.4 us | 5.39% | 9.37 GiB/s | XXH_SCALAR |
| `bench_codec_arrow_none` | `BM_SubstrSearch_Arrow/1048576/4` | 3.945 ± 0.204 ms | **5.18%** | 3.982 ± 0.214 ms | 5.39% | 254.02 MiB/s | - |
| `bench_codec_string` | `BM_BitUnpack12_Scalar/65536` | 52.48 ± 0.78 us | **1.49%** | 55.47 ± 2.99 us | 5.38% | 4.65 GiB/s | - |
| `bench_hash_libs` | `BM_HashLib_HighwayHash64_Portable/1048576` | 1.089 ± 0.049 ms | **4.49%** | 1.094 ± 0.059 ms | 5.37% | 919.83 MiB/s | Portable |
| `bench_hashtable_bloom` | `BM_BloomProbe_StandardScalarK7/4194304/50` | 3.152 ± 0.111 ms | **3.51%** | 3.186 ± 0.171 ms | 5.35% | 317.60 MiB/s | 4MB(L3) hit=50% |
| `bench_string` | `BM_HexEncode_SIMD/1024` | 103.4 ± 2.6 ns | **2.49%** | 108.3 ± 5.8 ns | 5.35% | 9.23 GiB/s | - |
| `bench_codec_string` | `BM_DictEncode_I64_StdMap/100` | 4.344 ± 0.126 ms | **2.90%** | 4.414 ± 0.236 ms | 5.34% | 460.76 MiB/s | - |
| `bench_codec_string` | `BM_DeltaDecode_I32_SIMD/1048576` | 434.7 ± 10.5 us | **2.41%** | 452.4 ± 24.1 us | 5.33% | 8.99 GiB/s | - |
| `bench_codec_arrow_none` | `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 343.4 ± 9.6 us | **2.80%** | 370.6 ± 19.7 us | 5.30% | 2.85 GiB/s | ratio=4.58x |
| `bench_filter_encoding` | `BM_BitUnpack_Scalar/16` | 864.4 ± 34.2 us | **3.95%** | 881.8 ± 46.8 us | 5.30% | - | - |
| `bench_codec_string` | `BM_VarlenStrEq_SIMD/65536` | 536.8 ± 25.2 us | **4.70%** | 541.2 ± 28.7 us | 5.30% | 6.42 GiB/s | - |
| `bench_text_parsing` | `BM_CSV_StructuralScan_Scalar/262144/1` | 461.0 ± 11.6 us | **2.51%** | 470.2 ± 24.9 us | 5.30% | 542.76 MiB/s | quoted |
| `bench_codec_string` | `BM_DeltaEncode_I64_Scalar/1048576` | 1.083 ± 0.055 ms | **5.04%** | 1.091 ± 0.058 ms | 5.28% | 7.23 GiB/s | - |
| `bench_text_parsing` | `BM_Base64_Decode_Simdutf_Fallback/65536` | 37.06 ± 1.78 us | **4.79%** | 37.29 ± 1.97 us | 5.27% | 2.20 GiB/s | fallback |
| `bench_hash_join` | `BM_HashJoin_SwissSIMD_NoBloom/100` | 27.25 ± 1.11 ms | **4.07%** | 27.64 ± 1.45 ms | 5.26% | - | - |
| `bench_agg_filter_bitmap` | `BM_AggNull_MinMaxI64_Scalar/1048576/10` | 2.384 ± 0.091 ms | **3.80%** | 2.408 ± 0.126 ms | 5.21% | 3.28 GiB/s | null=10% |
| `bench_codec_string` | `BM_Fixed16Cmp_Scalar/65536` | 538.9 ± 15.2 us | **2.82%** | 553.2 ± 28.5 us | 5.16% | 3.63 GiB/s | - |
| `bench_sort_vector` | `BM_MergeI32_Std/524288` | 2.984 ± 0.137 ms | **4.58%** | 2.994 ± 0.154 ms | 5.15% | 1.31 GiB/s | - |
| `bench_codec_string` | `BM_RleEncode_I32_SIMD/256` | 41.86 ± 0.69 us | **1.64%** | 43.79 ± 2.25 us | 5.14% | 23.33 GiB/s | runs=1012 |
| `bench_agg_filter_bitmap` | `BM_AggNull_AvgI64_Arrow/1048576/50` | 11.13 ± 0.18 ms | **1.59%** | 11.63 ± 0.59 ms | 5.08% | 718.98 MiB/s | null=50% |
| `bench_memory` | `BM_Memset_Libc/1048576` | 41.12 ± 1.87 us | **4.54%** | 41.35 ± 2.09 us | 5.06% | 23.79 GiB/s | - |
| `bench_compute` | `BM_CmpGtI32_Scalar/4096` | 3,202.3 ± 25.1 ns | **0.78%** | 3,276.4 ± 165.4 ns | 5.05% | 5.96 GiB/s | - |
| `bench_compute` | `BM_MinMaxI32_SIMD/1048576` | 201.7 ± 10.1 us | **5.02%** | 201.7 ± 10.1 us | 5.03% | 19.41 GiB/s | - |
| `bench_hash_join` | `BM_HashJoin_ScalarStdMap/1` | 80.63 ± 3.65 ms | **4.53%** | 81.52 ± 4.08 ms | 5.00% | - | - |

## 4. Apache Arrow Runtime Dispatch (`NONE` vs Default/SIMD)

### Arrow Runtime Dispatch: `bench_arrow` (`ARROW_USER_SIMD_LEVEL=NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_Arrow_SumInt64/65536` | 30.21 us | 13.68 us | **2.21x** ⚠ | 16.16 GiB/s | 35.69 GiB/s | 2.39% / 7.54% |
| `BM_Arrow_SumInt64/1048576` | 440.1 us | 378.4 us | **1.16x** | 17.75 GiB/s | 20.65 GiB/s | 1.02% / 1.28% |
| `BM_Arrow_MinMaxInt32/65536` | 13.99 us | 13.07 us | **1.07x** | 17.45 GiB/s | 18.67 GiB/s | 0.94% / 1.38% |
| `BM_Arrow_MinMaxInt32/1048576` | 198.3 us | 201.8 us | **0.98x** | 19.70 GiB/s | 19.36 GiB/s | 1.63% / 2.85% |
| `BM_Arrow_AddFloat64/65536` | 66.66 us | 69.72 us | **0.96x** | 21.97 GiB/s | 21.01 GiB/s | 4.64% / 1.60% |
| `BM_Arrow_AddFloat64/1048576` | 2.275 ms | 2.280 ms | **1.00x** ⚠ | 10.30 GiB/s | 10.28 GiB/s | 180.24% / 187.18% |
| `BM_Arrow_CompareGtInt32/65536` | 37.52 us | 37.27 us | **1.01x** | 6.51 GiB/s | 6.55 GiB/s | 0.79% / 0.99% |
| `BM_Arrow_CompareGtInt32/1048576` | 572.0 us | 564.5 us | **1.01x** | 6.83 GiB/s | 6.92 GiB/s | 0.71% / 0.85% |
| `BM_Arrow_FilterInt32/1` | 59.80 us | 59.76 us | **1.00x** | - | - | 0.87% / 2.18% |
| `BM_Arrow_FilterInt32/50` | 1.084 ms | 1.071 ms | **1.01x** | - | - | 0.96% / 1.09% |
| `BM_Arrow_FilterInt32/90` | 541.0 us | 549.5 us | **0.98x** ⚠ | - | - | 1.35% / 6.54% |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.690 ms | 4.092 ms | **0.90x** ⚠ | - | - | 5.05% / 8.37% |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.482 ms | 5.384 ms | **0.83x** ⚠ | - | - | 1.81% / 5.10% |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 18.93 ms | 18.86 ms | **1.00x** ⚠ | - | - | 110.58% / 11.86% |
| `BM_Arrow_BitmapAndCount/65536` | 834.4 ns | 828.2 ns | **1.01x** | 27.43 GiB/s | 27.63 GiB/s | 0.50% / 2.48% |
| `BM_Arrow_BitmapAndCount/1048576` | 19.45 us | 15.02 us | **1.29x** ⚠ | 18.83 GiB/s | 24.38 GiB/s | 23.59% / 5.44% |
| `BM_Arrow_ValidateUTF8/4096` | 624.3 ns | 411.0 ns | **1.52x** | 6.11 GiB/s | 9.28 GiB/s | 3.02% / 1.48% |
| `BM_Arrow_ValidateUTF8/262144` | 36.69 us | 25.53 us | **1.44x** | 6.65 GiB/s | 9.56 GiB/s | 3.97% / 0.58% |
| `BM_Arrow_Acero_HashAggregate/100` | 10.28 ms | 7.108 ms | **1.45x** | - | - | 2.04% / 1.34% |
| `BM_Arrow_Acero_HashAggregate/10000` | 12.78 ms | 8.675 ms | **1.47x** ⚠ | - | - | 10.88% / 2.91% |
| `BM_Arrow_Acero_HashAggregate/100000` | 81.03 ms | 53.16 ms | **1.52x** ⚠ | - | - | 72.46% / 70.43% |
| `BM_Arrow_Acero_HashJoin/5/0` | 34.26 ms | 25.84 ms | **1.33x** ⚠ | - | - | 6.57% / 2.13% |
| `BM_Arrow_Acero_HashJoin/5/1` | 29.40 ms | 26.07 ms | **1.13x** ⚠ | - | - | 17.50% / 5.99% |
| `BM_Arrow_Acero_HashJoin/50/0` | 36.26 ms | 34.91 ms | **1.04x** | - | - | 3.51% / 4.12% |
| `BM_Arrow_Acero_HashJoin/50/1` | 38.11 ms | 35.75 ms | **1.07x** ⚠ | - | - | 7.70% / 2.82% |

### Arrow Runtime Dispatch: `bench_agg_filter_bitmap` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_AggNull_SumI64_Arrow/65536/0` | 29.77 us | 13.31 us | **2.24x** | 16.40 GiB/s | 36.70 GiB/s | 1.33% / 3.08% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 169.1 us | 182.7 us | **0.93x** ⚠ | 2.89 GiB/s | 2.67 GiB/s | 2.05% / 6.41% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 312.4 us | 284.6 us | **1.10x** | 1.56 GiB/s | 1.72 GiB/s | 3.17% / 1.11% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 439.9 us | 378.7 us | **1.16x** | 17.76 GiB/s | 20.63 GiB/s | 1.23% / 1.17% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 2.831 ms | 3.014 ms | **0.94x** | 2.76 GiB/s | 2.59 GiB/s | 1.50% / 0.95% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 4.925 ms | 4.667 ms | **1.06x** | 1.59 GiB/s | 1.67 GiB/s | 2.50% / 1.18% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 229.8 us | 270.3 us | **0.85x** | 2.12 GiB/s | 1.81 GiB/s | 1.55% / 2.20% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 607.7 us | 595.6 us | **1.02x** | 12.86 GiB/s | 13.12 GiB/s | 1.30% / 0.94% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 3.697 ms | 4.399 ms | **0.84x** | 2.11 GiB/s | 1.78 GiB/s | 0.65% / 1.33% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.002 ms | 6.870 ms | **0.87x** | 1.30 GiB/s | 1.14 GiB/s | 1.18% / 0.82% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 176.5 us | 369.9 us | **0.48x** | 2.77 GiB/s | 1.32 GiB/s | 0.81% / 1.75% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 991.6 us | 577.2 us | **1.72x** | 7.88 GiB/s | 13.54 GiB/s | 1.06% / 0.56% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 2.885 ms | 5.988 ms | **0.48x** | 2.71 GiB/s | 1.30 GiB/s | 1.72% / 0.42% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 6.633 ms | 10.73 ms | **0.62x** | 1.18 GiB/s | 745.61 MiB/s | 1.04% / 1.11% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 536.0 us | 539.3 us | **0.99x** | 932.82 MiB/s | 927.07 MiB/s | 0.97% / 0.84% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.741 ms | 6.788 ms | **0.99x** | 1.16 GiB/s | 1.15 GiB/s | 1.04% / 0.95% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.528 ms | 8.709 ms | **0.98x** | 938.05 MiB/s | 918.59 MiB/s | 1.24% / 0.80% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.31 ms | 11.34 ms | **1.00x** | 707.33 MiB/s | 705.55 MiB/s | 1.28% / 1.08% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,517.4 ns | 2,521.0 ns | **1.00x** | - | - | 0.24% / 2.09% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,143.5 ns | 2,049.3 ns | **1.05x** | - | - | 2.28% / 1.02% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,773.7 ns | 8,705.8 ns | **1.01x** | - | - | 4.04% / 0.19% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,803.6 ns | 8,725.4 ns | **1.01x** | - | - | 0.88% / 1.55% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.090 ms | 972.0 us | **1.12x** ⚠ | 7.17 GiB/s | 8.04 GiB/s | 3.40% / 22.04% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 4.199 ms | 6.251 ms | **0.67x** | 1.86 GiB/s | 1.25 GiB/s | 1.52% / 2.98% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 7.297 ms | 11.09 ms | **0.66x** | 1.07 GiB/s | 721.07 MiB/s | 1.12% / 1.59% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 621.0 us | 593.5 us | **1.05x** | 12.58 GiB/s | 13.16 GiB/s | 1.20% / 1.06% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 3.723 ms | 4.417 ms | **0.84x** | 2.10 GiB/s | 1.77 GiB/s | 0.56% / 0.89% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 5.960 ms | 6.926 ms | **0.86x** | 1.31 GiB/s | 1.13 GiB/s | 1.95% / 1.26% |
| `BM_FilterPredI32_Arrow/65536/10` | 79.10 us | 77.58 us | **1.02x** | 3.09 GiB/s | 3.15 GiB/s | 1.22% / 1.02% |
| `BM_FilterPredI32_Arrow/65536/50` | 266.7 us | 267.8 us | **1.00x** ⚠ | 937.35 MiB/s | 933.40 MiB/s | 2.15% / 5.86% |
| `BM_FilterPredI32_Arrow/1048576/1` | 265.6 us | 267.6 us | **0.99x** | 14.70 GiB/s | 14.60 GiB/s | 2.20% / 1.00% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.275 ms | 1.276 ms | **1.00x** | 3.06 GiB/s | 3.06 GiB/s | 1.62% / 0.75% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.292 ms | 4.429 ms | **0.97x** | 931.94 MiB/s | 903.12 MiB/s | 1.12% / 0.33% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.414 ms | 2.138 ms | **1.13x** ⚠ | 1.62 GiB/s | 1.83 GiB/s | 8.09% / 1.82% |
| `BM_TakeGatherI32_Arrow/65536/0` | 58.19 us | 56.38 us | **1.03x** ⚠ | 12.59 GiB/s | 12.99 GiB/s | 6.79% / 0.98% |
| `BM_TakeGatherI32_Arrow/65536/1` | 56.87 us | 55.82 us | **1.02x** | 12.88 GiB/s | 13.12 GiB/s | 2.22% / 0.74% |
| `BM_TakeGatherI32_Arrow/65536/2` | 62.16 us | 61.48 us | **1.01x** | 11.78 GiB/s | 11.91 GiB/s | 0.66% / 1.23% |
| `BM_TakeGatherI32_Arrow/4194304/0` | 57.24 us | 57.18 us | **1.00x** | 12.80 GiB/s | 12.81 GiB/s | 0.64% / 1.77% |
| `BM_TakeGatherI32_Arrow/4194304/1` | 71.37 us | 72.99 us | **0.98x** | 10.26 GiB/s | 10.03 GiB/s | 0.90% / 0.87% |
| `BM_TakeGatherI32_Arrow/4194304/2` | 453.5 us | 491.9 us | **0.92x** | 1.62 GiB/s | 1.49 GiB/s | 2.08% / 1.01% |
| `BM_TakeGatherI64_Arrow/65536/0` | 63.75 us | 67.64 us | **0.94x** | 19.15 GiB/s | 18.05 GiB/s | 2.59% / 1.05% |
| `BM_TakeGatherI64_Arrow/65536/1` | 69.81 us | 66.25 us | **1.05x** | 17.49 GiB/s | 18.43 GiB/s | 0.79% / 3.14% |
| `BM_TakeGatherI64_Arrow/65536/2` | 85.59 us | 86.66 us | **0.99x** | 14.26 GiB/s | 14.09 GiB/s | 0.55% / 0.30% |
| `BM_TakeGatherI64_Arrow/4194304/0` | 69.76 us | 64.55 us | **1.08x** | 17.50 GiB/s | 18.91 GiB/s | 1.42% / 3.35% |
| `BM_TakeGatherI64_Arrow/4194304/1` | 107.1 us | 112.5 us | **0.95x** | 11.40 GiB/s | 10.85 GiB/s | 0.67% / 3.78% |
| `BM_TakeGatherI64_Arrow/4194304/2` | 615.7 us | 614.2 us | **1.00x** | 1.98 GiB/s | 1.99 GiB/s | 1.60% / 0.63% |
| `BM_BitmapOps_And_Arrow/65536` | 488.9 ns | 490.3 ns | **1.00x** | 46.81 GiB/s | 46.68 GiB/s | 0.27% / 0.52% |
| `BM_BitmapOps_And_Arrow/524288` | 4,970.6 ns | 5,070.1 ns | **0.98x** | 36.84 GiB/s | 36.11 GiB/s | 0.34% / 2.22% |
| `BM_BitmapOps_And_Arrow/8388608` | 134.2 us | 136.7 us | **0.98x** | 21.82 GiB/s | 21.42 GiB/s | 0.36% / 0.80% |
| `BM_BitmapOps_Or_Arrow/65536` | 486.9 ns | 498.8 ns | **0.98x** | 47.01 GiB/s | 45.88 GiB/s | 3.61% / 1.59% |
| `BM_BitmapOps_Or_Arrow/524288` | 4,916.1 ns | 5,005.2 ns | **0.98x** | 37.25 GiB/s | 36.58 GiB/s | 0.41% / 1.27% |
| `BM_BitmapOps_Or_Arrow/8388608` | 132.7 us | 134.8 us | **0.98x** | 22.08 GiB/s | 21.73 GiB/s | 1.14% / 1.63% |
| `BM_BitmapOps_Popcount_Arrow/65536` | 417.4 ns | 420.8 ns | **0.99x** | 18.28 GiB/s | 18.13 GiB/s | 0.27% / 1.02% |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,190.0 ns | 3,186.7 ns | **1.00x** | 19.13 GiB/s | 19.15 GiB/s | 0.79% / 0.96% |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 54.26 us | 54.39 us | **1.00x** | 18.00 GiB/s | 17.96 GiB/s | 0.67% / 1.38% |

### Arrow Runtime Dispatch: `bench_codec_string` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_DictDecode_I64_ArrowTake/256` | 198.1 us | 195.8 us | **1.01x** | 9.86 GiB/s | 9.98 GiB/s | 2.49% / 2.32% |
| `BM_DictDecode_I64_ArrowTake/16384` | 252.2 us | 254.9 us | **0.99x** | 7.75 GiB/s | 7.66 GiB/s | 2.56% / 1.07% |
| `BM_DictDecode_F32_ArrowTake/256` | 220.6 us | 223.5 us | **0.99x** | 4.43 GiB/s | 4.37 GiB/s | 2.73% / 2.32% |
| `BM_DictDecode_F32_ArrowTake/16384` | 221.4 us | 226.8 us | **0.98x** | 4.41 GiB/s | 4.31 GiB/s | 0.51% / 0.82% |
| `BM_DictEncode_I64_Arrow/100` | 6.623 ms | 6.802 ms | **0.97x** | 301.99 MiB/s | 294.03 MiB/s | 4.66% / 2.45% |
| `BM_DictEncode_I64_Arrow/10000` | 5.615 ms | 5.514 ms | **1.02x** ⚠ | 356.16 MiB/s | 362.72 MiB/s | 3.45% / 5.48% |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 66.71 us | 66.95 us | **1.00x** | 936.82 MiB/s | 933.57 MiB/s | 1.07% / 1.21% |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.540 ms | 1.514 ms | **1.02x** | 649.33 MiB/s | 660.51 MiB/s | 0.58% / 2.72% |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.44 us | 20.31 us | **1.01x** | 2.99 GiB/s | 3.01 GiB/s | 1.69% / 0.85% |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 319.4 us | 319.3 us | **1.00x** | 3.06 GiB/s | 3.06 GiB/s | 0.77% / 0.46% |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 72.70 us | 72.65 us | **1.00x** | 859.69 MiB/s | 860.29 MiB/s | 1.02% / 3.20% |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.572 ms | 1.553 ms | **1.01x** | 636.29 MiB/s | 643.73 MiB/s | 0.99% / 1.45% |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 20.87 us | 20.89 us | **1.00x** | 2.92 GiB/s | 2.92 GiB/s | 1.98% / 0.71% |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 338.5 us | 333.1 us | **1.02x** | 2.89 GiB/s | 2.93 GiB/s | 2.80% / 0.70% |
| `BM_ArrowCodec_Snappy_Compress/65536` | 65.96 us | 64.97 us | **1.02x** | 947.53 MiB/s | 962.02 MiB/s | 4.41% / 1.09% |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.296 ms | 1.301 ms | **1.00x** | 771.64 MiB/s | 768.91 MiB/s | 1.85% / 3.50% |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 67.86 us | 68.10 us | **1.00x** | 921.05 MiB/s | 917.81 MiB/s | 0.73% / 0.86% |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.125 ms | 1.130 ms | **1.00x** | 888.84 MiB/s | 884.99 MiB/s | 1.16% / 2.80% |
| `BM_Fixed16Eq_Arrow/65536` | 406.6 us | 413.8 us | **0.98x** | 4.80 GiB/s | 4.72 GiB/s | 1.26% / 0.88% |
| `BM_VarlenStrEq_Arrow/65536` | 626.5 us | 695.2 us | **0.90x** | 5.49 GiB/s | 4.94 GiB/s | 0.38% / 4.23% |
| `BM_SubstrSearch_Arrow/65536/4` | 238.5 us | 241.0 us | **0.99x** | 262.07 MiB/s | 259.28 MiB/s | 0.84% / 0.78% |
| `BM_SubstrSearch_Arrow/65536/8` | 217.7 us | 218.2 us | **1.00x** | 287.14 MiB/s | 286.47 MiB/s | 3.52% / 0.27% |
| `BM_SubstrSearch_Arrow/65536/16` | 239.3 us | 242.1 us | **0.99x** | 261.20 MiB/s | 258.11 MiB/s | 0.96% / 1.11% |
| `BM_SubstrSearch_Arrow/1048576/4` | 3.834 ms | 3.846 ms | **1.00x** ⚠ | 260.81 MiB/s | 260.04 MiB/s | 5.18% / 1.51% |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.402 ms | 3.411 ms | **1.00x** | 293.97 MiB/s | 293.15 MiB/s | 0.78% / 0.98% |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.815 ms | 3.855 ms | **0.99x** | 262.11 MiB/s | 259.42 MiB/s | 0.47% / 1.03% |
| `BM_StringSplit_Arrow/65536` | 284.4 us | 287.1 us | **0.99x** | 219.75 MiB/s | 217.66 MiB/s | 1.29% / 2.53% |
| `BM_StringSplit_Arrow/1048576` | 4.316 ms | 4.463 ms | **0.97x** | 231.70 MiB/s | 224.09 MiB/s | 1.58% / 0.93% |
| `BM_LikeMatch_Arrow/0` | 2.795 ms | 2.662 ms | **1.05x** ⚠ | 268.64 MiB/s | 282.10 MiB/s | 2.44% / 6.01% |
| `BM_LikeMatch_Arrow/1` | 130.3 us | 116.0 us | **1.12x** | 5.63 GiB/s | 6.32 GiB/s | 3.80% / 4.49% |
| `BM_LikeMatch_Arrow/2` | 175.0 us | 155.7 us | **1.12x** | 4.19 GiB/s | 4.71 GiB/s | 2.70% / 0.39% |
| `BM_LikeMatch_Arrow/3` | 4.446 ms | 4.063 ms | **1.09x** | 168.91 MiB/s | 184.80 MiB/s | 1.79% / 1.24% |
| `BM_RegexMatch_Arrow` | 615.7 us | 562.1 us | **1.10x** ⚠ | 560.23 MiB/s | 613.71 MiB/s | 6.68% / 1.77% |

## 5. Automatic SIMD Speedup Analysis (Median CPU Time)

> Excludes `bench_arrow_*` and `*_arrow_none` suites (covered in Section 4). Speedup = `baseline CPU median / contender CPU median`. `⚠` indicates either baseline or contender has CPU CV > 5%.

### 5.1 Per-Suite Speedup Summary

| Suite | Paired Families | Comparisons | Geomean (Best Variant / Group) | Max Speedup (Case) | Unpaired Families |
| :--- | ---: | ---: | ---: | :--- | ---: |
| `bench_compute` | 6 | 18 | **4.37x** | **18.21x** (`BM_DotF32_SIMD/4096`) | 0 |
| `bench_memory` | 5 | 27 | **10.42x** | **38.58x** (`BM_Memchr_Libc/16384`) | 0 |
| `bench_string` | 6 | 20 | **19.53x** | **39.52x** (`BM_Strlen_Libc/65536`) | 0 |
| `bench_hash` | 4 | 21 | **3.97x** | **7.59x** (`BM_HashBytes_SIMDStripe/4096`) | 0 |
| `bench_filter_encoding` | 5 | 19 | **5.23x** | **18.84x** (`BM_SelectionVector_SIMD/50`) | 0 |
| `bench_text_parsing` | 8 | 42 | **9.25x** | **50.82x** (`BM_UTF8_Validate_Simdutf_SIMD/65536/0`) | 4 |
| `bench_hash_libs` | 10 | 66 | **3.40x** | **11.83x** (`BM_BatchFixed_HighwayHash64_AVX2/32`) | 8 |
| `bench_hash_aggregate` | 2 | 11 | **5.65x** | **21.88x** (`BM_ConditionalSum_SIMD/50`) | 0 |
| `bench_hash_join` | 1 | 12 | **6.53x** | **13.44x** (`BM_HashJoin_Doris_WithSIMDBloom/1`) | 0 |
| `bench_agg_filter_bitmap` | 17 | 189 | **7.09x** | **270.84x** (`BM_AggNull_Count_Arrow/1048576/0`) | 0 |
| `bench_codec_string` | 24 | 100 | **3.84x** | **37.52x** (`BM_LikeMatch_SIMD/2`) | 10 |
| `bench_hashtable_bloom` | 5 | 59 | **4.62x** | **10.79x** (`BM_F14TagMatch14_AVX2DualChunk/65536`) | 1 |
| `bench_sort_vector` | 13 | 117 | **9.86x** | **396.75x** (`BM_IntersectU32_CRoaring_AndCard/0`) | 0 |

### 5.2 Per-Suite & Family Speedup Tables

### `bench_compute` — 基础数值计算算子 — performance_simd.md §5.1

**`BM_CmpGtI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,191.4 ns | 235.7 ns (**13.54×**) |
| `65536` | 51.17 us | 6,130.0 ns (**8.35×**) ⚠ |
| `1048576` | 841.5 us | 224.4 us (**3.75×**) |

**`BM_DotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,251.6 ns | 343.3 ns (**18.21×**) |
| `65536` | 102.0 us | 8,235.5 ns (**12.38×**) |
| `1048576` | 1.662 ms | 389.0 us (**4.27×**) |

**`BM_MinMaxI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,196.1 ns | 417.0 ns (**7.66×**) |
| `65536` | 51.11 us | 10.81 us (**4.73×**) ⚠ |
| `1048576` | 836.0 us | 206.3 us (**4.05×**) ⚠ |

**`BM_PrefixSumI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,215.6 ns | 1,941.4 ns (**1.14×**) |
| `65536` | 36.09 us | 31.77 us (**1.14×**) |
| `1048576` | 655.0 us | 574.6 us (**1.14×**) |

**`BM_SaxpyF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,182.7 ns | 444.2 ns (**7.16×**) ⚠ |
| `65536` | 54.81 us | 10.45 us (**5.24×**) |
| `1048576` | 969.9 us | 394.2 us (**2.46×**) |

**`BM_SumI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,119.6 ns | 406.6 ns (**5.21×**) ⚠ |
| `65536` | 33.42 us | 6,879.5 ns (**4.86×**) |
| `1048576` | 613.3 us | 372.4 us (**1.65×**) |

### `bench_memory` — 内存块与位图算子 — performance_simd.md §5.2

**`BM_BitmapAndPopcount`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,614.3 ns | 204.5 ns (**17.68×**) |
| `65536` | 58.77 us | 3,807.0 ns (**15.44×**) |
| `1048576` | 946.4 us | 134.0 us (**7.07×**) |

**`BM_Memchr`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 129.0 ns | 12.41 ns (**10.39×**) | 8.496 ns (**15.18×**) |
| `16384` | 6,352.2 ns | 801.9 ns (**7.92×**) | 164.7 ns (**38.58×**) |
| `262144` | 103.3 us | 12.75 us (**8.10×**) | 3,746.6 ns (**27.58×**) |

**`BM_Memcmp`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 135.7 ns | 12.33 ns (**11.01×**) | 7.304 ns (**18.58×**) |
| `16384` | 8,022.2 ns | 798.3 ns (**10.05×**) | 216.0 ns (**37.13×**) |
| `262144` | 129.8 us | 12.61 us (**10.29×**) | 7,821.1 ns (**16.60×**) |

**`BM_Memcpy`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 28.36 ns | 5.562 ns (**5.10×**) | 5.637 ns (**5.03×**) |
| `16384` | 1,016.5 ns | 304.6 ns (**3.34×**) | 188.3 ns (**5.40×**) ⚠ |
| `1048576` | 102.1 us | 89.86 us (**1.14×**) | 60.80 us (**1.68×**) |

**`BM_Memset`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 32.85 ns | 5.797 ns (**5.67×**) | 4.629 ns (**7.10×**) |
| `16384` | 875.3 ns | 201.4 ns (**4.35×**) | 114.4 ns (**7.65×**) |
| `1048576` | 62.02 us | 30.08 us (**2.06×**) ⚠ | 41.70 us (**1.49×**) ⚠ |

### `bench_string` — 基础字符串与文本扫描 — performance_simd.md §5.3

**`BM_CountChar`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,813.9 ns | 100.8 ns (**27.91×**) |
| `65536` | 46.56 us | 1,767.0 ns (**26.35×**) |
| `1048576` | 793.3 us | 33.78 us (**23.48×**) |

**`BM_HexEncode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 1,133.9 ns | 102.1 ns (**11.10×**) |
| `65536` | 70.54 us | 6,428.9 ns (**10.97×**) |

**`BM_IsAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 518.3 ns | 15.16 ns (**34.20×**) |
| `65536` | 32.43 us | 829.8 ns (**39.09×**) |
| `1048576` | 520.6 us | 22.23 us (**23.41×**) |

**`BM_Strlen`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `64` | 30.87 ns | 3.510 ns (**8.79×**) | 3.793 ns (**8.14×**) |
| `1024` | 519.9 ns | 27.13 ns (**19.16×**) | 13.59 ns (**38.26×**) |
| `65536` | 32.60 us | 1,611.4 ns (**20.23×**) | 824.9 ns (**39.52×**) |

**`BM_SubstrFind`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 910.3 ns | 71.11 ns (**12.80×**) |
| `65536` | 59.75 us | 3,495.7 ns (**17.09×**) |
| `1048576` | 966.0 us | 58.45 us (**16.53×**) |

**`BM_ToLowerAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 913.2 ns | 62.59 ns (**14.59×**) |
| `65536` | 57.38 us | 3,192.7 ns (**17.97×**) |
| `1048576` | 948.9 us | 89.70 us (**10.58×**) |

### `bench_hash` — 批量哈希与 256-bit Blocked Bloom Filter — performance_simd.md §5.4

**`BM_BatchHashU32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 9,187.1 ns | 1,373.4 ns (**6.69×**) |
| `65536` | 128.3 us | 24.11 us (**5.32×**) |
| `1048576` | 2.121 ms | 532.3 us (**3.98×**) |

**`BM_BatchHashU64`** (baseline: `MurmurScalar`)

| Args | `MurmurScalar` (baseline) | `CRC32HW` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 6,409.8 ns | 4,044.5 ns (**1.58×**) | 3,636.2 ns (**1.76×**) |
| `65536` | 130.2 us | 67.32 us (**1.93×**) ⚠ | 63.50 us (**2.05×**) ⚠ |
| `1048576` | 2.231 ms | 1.368 ms (**1.63×**) | 1.339 ms (**1.67×**) |

**`BM_BlockedBloom`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `100000/1` | 4.592 ms | 760.6 us (**6.04×**) |
| `100000/50` | 3.424 ms | 760.8 us (**4.50×**) |
| `100000/100` | 2.173 ms | 756.0 us (**2.87×**) |

**`BM_HashBytes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `CRC32HW` | `SIMDStripe` | `XXH3` |
| :--- | ---: | ---: | ---: | ---: |
| `256` | 63.69 ns | 15.48 ns (**4.11×**) | 21.91 ns (**2.91×**) | 32.87 ns (**1.94×**) |
| `4096` | 1,196.9 ns | 212.9 ns (**5.62×**) | 157.6 ns (**7.59×**) | 515.5 ns (**2.32×**) |
| `65536` | 19.21 us | 3,203.8 ns (**6.00×**) | 2,583.5 ns (**7.44×**) ⚠ | 8,874.4 ns (**2.16×**) |

### `bench_filter_encoding` — 列式 Filter、SelectionVector 与 Parquet 编解码 — performance_simd.md §5.5

**`BM_BitUnpack`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 837.2 us | 47.11 us (**17.77×**) |
| `8` | 834.4 us | 51.77 us (**16.12×**) |
| `12` | 861.2 us | 59.57 us (**14.46×**) |
| `16` | 842.6 us | 66.64 us (**12.64×**) |

**`BM_ByteStreamSplitDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,441.2 ns | 608.0 ns (**10.59×**) |
| `65536` | 113.4 us | 10.14 us (**11.19×**) |
| `262144` | 476.4 us | 90.85 us (**5.24×**) |

**`BM_DeltaDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,163.9 ns | 2,221.2 ns (**1.42×**) |
| `65536` | 54.75 us | 40.01 us (**1.37×**) |
| `262144` | 262.6 us | 206.2 us (**1.27×**) |

**`BM_FilterI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 239.4 us | 79.00 us (**3.03×**) |
| `10` | 528.0 us | 233.1 us (**2.27×**) |
| `50` | 1.541 ms | 107.5 us (**14.33×**) ⚠ |
| `90` | 514.9 us | 249.1 us (**2.07×**) |
| `99` | 238.2 us | 102.2 us (**2.33×**) |

**`BM_SelectionVector`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 235.1 us | 65.52 us (**3.59×**) |
| `10` | 519.3 us | 195.8 us (**2.65×**) |
| `50` | 1.417 ms | 75.18 us (**18.84×**) |
| `90` | 492.0 us | 75.09 us (**6.55×**) |

### `bench_text_parsing` — 文本解析 JSON/CSV/UTF-8/Base64 (simdjson, simdutf, Arrow CSV) — performance_simd.md §5.8

#### JSON (simdjson / nlohmann)

**`BM_JSON_Simdjson_DOM`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 199.7 us | 89.41 us (**2.23×**) ⚠ |
| `2097152` | 6.759 ms | 3.082 ms (**2.19×**) |

**`BM_JSON_Simdjson_Minify`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 121.1 us | 6,930.8 ns (**17.48×**) |
| `2097152` | 3.980 ms | 247.8 us (**16.06×**) ⚠ |

**`BM_JSON_Simdjson_OnDemand`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 107.6 us | 42.14 us (**2.55×**) |
| `2097152` | 3.540 ms | 1.411 ms (**2.51×**) |

#### CSV (Arrow CSV / 结构扫描)

**`BM_CSV_StructuralScan`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `262144/0` | 602.0 us | 75.83 us (**7.94×**) |
| `262144/1` | 454.2 us | 38.12 us (**11.91×**) |
| `2097152/0` | 4.905 ms | 622.0 us (**7.89×**) |
| `2097152/1` | 3.663 ms | 307.5 us (**11.91×**) |

#### UTF-8 校验与转码 (simdutf / Arrow)

**`BM_UTF8_ToUTF16_Simdutf`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536/0` | 31.09 us | 3,704.0 ns (**8.39×**) |
| `65536/1` | 139.9 us | 84.20 us (**1.66×**) |

**`BM_UTF8_Validate`** (baseline: `ScalarDFA`)

| Args | `ScalarDFA` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `4096/0` | 3,191.2 ns | 239.8 ns (**13.31×**) | 68.73 ns (**46.43×**) | 419.6 ns (**7.60×**) |
| `4096/1` | 6,034.0 ns | 6,027.1 ns (**1.00×**) | 453.3 ns (**13.31×**) | 3,124.3 ns (**1.93×**) |
| `65536/0` | 50.74 us | 3,800.8 ns (**13.35×**) ⚠ | 998.5 ns (**50.82×**) | 6,722.6 ns (**7.55×**) |
| `65536/1` | 95.81 us | 95.91 us (**1.00×**) | 7,112.3 ns (**13.47×**) | 50.31 us (**1.90×**) |
| `1048576/0` | 825.3 us | 62.81 us (**13.14×**) | 22.81 us (**36.17×**) | 108.4 us (**7.61×**) |
| `1048576/1` | 1.559 ms | 1.533 ms (**1.02×**) ⚠ | 119.6 us (**13.03×**) | 812.8 us (**1.92×**) |

#### Base64 (simdutf)

**`BM_Base64_Decode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 4,296.5 ns | 2,360.4 ns (**1.82×**) | 469.8 ns (**9.15×**) |
| `65536` | 67.67 us | 37.66 us (**1.80×**) | 6,576.6 ns (**10.29×**) |
| `1048576` | 1.168 ms | 568.4 us (**2.05×**) | 126.6 us (**9.23×**) |

**`BM_Base64_Encode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 3,625.1 ns | 1,951.5 ns (**1.86×**) | 359.9 ns (**10.07×**) ⚠ |
| `65536` | 57.24 us | 29.52 us (**1.94×**) | 5,390.4 ns (**10.62×**) |
| `1048576` | 931.0 us | 481.6 us (**1.93×**) | 120.8 us (**7.71×**) |

### `bench_hash_libs` — 哈希库 XXH3/HighwayHash/Arrow Hashing32/64 — performance_simd.md §5.9

#### 单块输入吞吐

**`BM_HashLib_HighwayHash256`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 579.0 ns | 68.15 ns (**8.50×**) |
| `4096` | 4,580.4 ns | 475.6 ns (**9.63×**) |
| `65536` | 67.84 us | 7,048.2 ns (**9.63×**) |
| `1048576` | 1.094 ms | 113.6 us (**9.63×**) |

**`BM_HashLib_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `SSE41` | `AVX2` | `Dispatch` |
| :--- | ---: | ---: | ---: | ---: |
| `16` | 200.6 ns | 23.37 ns (**8.58×**) | 18.65 ns (**10.76×**) | - |
| `64` | 223.6 ns | 26.67 ns (**8.39×**) | 19.95 ns (**11.21×**) | 21.27 ns (**10.51×**) |
| `256` | 416.2 ns | 56.79 ns (**7.33×**) | 40.59 ns (**10.25×**) | - |
| `1024` | 1,193.5 ns | 177.5 ns (**6.72×**) | 125.0 ns (**9.55×**) | - |
| `4096` | 4,298.5 ns | 654.7 ns (**6.57×**) | 466.7 ns (**9.21×**) | 463.8 ns (**9.27×**) |
| `65536` | 65.96 us | 10.22 us (**6.46×**) | 7,296.7 ns (**9.04×**) | 7,174.0 ns (**9.19×**) |
| `1048576` | 1.071 ms | 170.2 us (**6.29×**) ⚠ | 118.8 us (**9.01×**) | - |

**`BM_HashLib_XXH3_128`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 48.92 ns | 28.36 ns (**1.72×**) |
| `4096` | 521.8 ns | 157.6 ns (**3.31×**) |
| `65536` | 8,175.9 ns | 2,438.5 ns (**3.35×**) |
| `1048576` | 132.7 us | 41.09 us (**3.23×**) |

**`BM_HashLib_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SSE2` | `AVX2` |
| :--- | ---: | ---: | ---: |
| `16` | 7.150 ns | 4.191 ns (**1.71×**) | 4.324 ns (**1.65×**) |
| `64` | 14.67 ns | 10.14 ns (**1.45×**) | 9.785 ns (**1.50×**) |
| `256` | 51.81 ns | 26.62 ns (**1.95×**) ⚠ | 20.38 ns (**2.54×**) ⚠ |
| `1024` | 184.6 ns | 76.74 ns (**2.41×**) | 43.73 ns (**4.22×**) |
| `4096` | 720.8 ns | 290.8 ns (**2.48×**) | 149.6 ns (**4.82×**) |
| `65536` | 9,231.7 ns | 4,556.9 ns (**2.03×**) ⚠ | 2,430.9 ns (**3.80×**) ⚠ |
| `1048576` | 132.0 us | 73.30 us (**1.80×**) | 41.15 us (**3.21×**) |

#### 定长批量键

**`BM_BatchFixed_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8` | 42.87 us | 43.41 us (**0.99×**) |
| `16` | 432.8 us | 213.1 us (**2.03×**) ⚠ |
| `24` | 725.4 us | 317.1 us (**2.29×**) |
| `32` | 738.6 us | 312.0 us (**2.37×**) |
| `64` | 1.010 ms | 549.9 us (**1.84×**) |
| `512` | 8.013 ms | 6.485 ms (**1.24×**) |

**`BM_BatchFixed_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 13.40 ms | 1.218 ms (**11.00×**) |
| `16` | 13.40 ms | 1.242 ms (**10.79×**) |
| `24` | 13.63 ms | 1.269 ms (**10.74×**) |
| `32` | 12.55 ms | 1.061 ms (**11.83×**) |
| `64` | 14.85 ms | 1.313 ms (**11.31×**) |
| `512` | 45.37 ms | 6.548 ms (**6.93×**) ⚠ |

**`BM_BatchFixed_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 179.4 us | 259.3 us (**0.69×**) |
| `16` | 207.6 us | 233.7 us (**0.89×**) |
| `24` | 241.2 us | 423.4 us (**0.57×**) |
| `32` | 211.3 us | 417.7 us (**0.51×**) |
| `64` | 411.2 us | 611.6 us (**0.67×**) |
| `512` | 6.026 ms | 3.921 ms (**1.54×**) |

#### 变长批量键

**`BM_BatchVarLen_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8/32` | 1.400 ms | 796.8 us (**1.76×**) |
| `32/96` | 2.093 ms | 1.235 ms (**1.70×**) |
| `64/256` | 3.770 ms | 2.488 ms (**1.52×**) |

**`BM_BatchVarLen_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 14.16 ms | 1.551 ms (**9.13×**) |
| `32/96` | 18.40 ms | 2.158 ms (**8.53×**) |
| `64/256` | 25.78 ms | 3.027 ms (**8.52×**) |

**`BM_BatchVarLen_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 626.4 us | 655.0 us (**0.96×**) |
| `32/96` | 1.086 ms | 1.048 ms (**1.04×**) |
| `64/256` | 2.353 ms | 2.161 ms (**1.09×**) |

### `bench_hash_aggregate` — HashAggregate 与条件聚合 — performance_simd.md §5.7

**`BM_ConditionalSum`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `10` | 2.350 ms | 261.6 us (**8.98×**) |
| `50` | 5.728 ms | 261.7 us (**21.88×**) |
| `90` | 2.079 ms | 268.4 us (**7.75×**) |

**`BM_HashAgg`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `ClickHouseStyle` | `DorisSwissStyle` |
| :--- | ---: | ---: | ---: |
| `1000/0` | 15.59 ms | 2.599 ms (**6.00×**) | 9.040 ms (**1.72×**) |
| `1000/1` | 16.11 ms | 16.97 ms (**0.95×**) | 9.119 ms (**1.77×**) |
| `50000/1` | 52.58 ms | 27.89 ms (**1.89×**) | 28.49 ms (**1.85×**) |
| `300000/1` | 391.8 ms | 69.26 ms (**5.66×**) ⚠ | 64.66 ms (**6.06×**) |

### `bench_hash_join` — HashJoin (Doris/SwissTable + Bloom) — performance_simd.md §5.7

**`BM_HashJoin`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `Doris_NoBloom` | `Doris_WithSIMDBloom` | `SwissSIMD_NoBloom` | `SwissSIMD_WithSIMDBloom` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `1` | 80.52 ms | 16.97 ms (**4.75×**) | 5.992 ms (**13.44×**) | 11.27 ms (**7.14×**) | 8.125 ms (**9.91×**) |
| `20` | 81.88 ms | 20.68 ms (**3.96×**) | 11.51 ms (**7.11×**) ⚠ | 14.33 ms (**5.72×**) | 12.68 ms (**6.46×**) ⚠ |
| `100` | 76.55 ms | 26.32 ms (**2.91×**) | 30.48 ms (**2.51×**) | 26.90 ms (**2.85×**) | 30.45 ms (**2.51×**) |

### `bench_agg_filter_bitmap` — 扩展分类 1–3：含 NULL 聚合 / 过滤重排 / 位图操作 — docs/benchmark_report_5reps.md §2.1–2.3

#### 分类1 简单聚合 (含 NULL)

**`BM_AggNull_AvgF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `1048576/0` | 2.454 ms | 669.4 us (**3.67×**) | 593.4 us (**4.14×**) ⚠ | 593.5 us (**4.14×**) |
| `1048576/10` | 3.785 ms | 703.2 us (**5.38×**) ⚠ | 421.4 us (**8.98×**) | 4.417 ms (**0.86×**) |
| `1048576/50` | 10.10 ms | 666.4 us (**15.16×**) | 409.0 us (**24.70×**) | 6.926 ms (**1.46×**) |

**`BM_AggNull_AvgI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `1048576/0` | 854.3 us | 416.4 us (**2.05×**) | 392.2 us (**2.18×**) | 972.0 us (**0.88×**) ⚠ |
| `1048576/10` | 2.257 ms | 426.4 us (**5.29×**) | 389.7 us (**5.79×**) | 6.251 ms (**0.36×**) |
| `1048576/50` | 5.795 ms | 428.9 us (**13.51×**) | 390.9 us (**14.82×**) | 11.09 ms (**0.52×**) |

**`BM_AggNull_Count`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 33.97 us | 1,212.6 ns (**28.01×**) | 253.8 ns (**133.84×**) | 2,521.0 ns (**13.47×**) |
| `1048576/0` | 555.0 us | 24.69 us (**22.48×**) | 4,311.4 ns (**128.74×**) | 2,049.3 ns (**270.84×**) |
| `1048576/10` | 554.1 us | 23.55 us (**23.53×**) | 4,342.9 ns (**127.59×**) | 8,705.8 ns (**63.65×**) |
| `1048576/50` | 550.6 us | 24.03 us (**22.91×**) | 4,329.7 ns (**127.17×**) | 8,725.4 ns (**63.10×**) |

**`BM_AggNull_MinMaxF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 127.2 us | 30.71 us (**4.14×**) | 30.02 us (**4.24×**) | 539.3 us (**0.24×**) |
| `1048576/0` | 1.679 ms | 555.4 us (**3.02×**) | 398.5 us (**4.21×**) | 6.788 ms (**0.25×**) |
| `1048576/10` | 2.173 ms | 562.4 us (**3.86×**) | 550.3 us (**3.95×**) | 8.709 ms (**0.25×**) |
| `1048576/50` | 5.828 ms | 562.1 us (**10.37×**) | 564.4 us (**10.33×**) | 11.34 ms (**0.51×**) |

**`BM_AggNull_MinMaxI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 139.2 us | 47.03 us (**2.96×**) | 46.49 us (**2.99×**) | 369.9 us (**0.38×**) |
| `1048576/0` | 1.253 ms | 793.5 us (**1.58×**) | 486.6 us (**2.57×**) | 577.2 us (**2.17×**) |
| `1048576/10` | 2.344 ms | 804.5 us (**2.91×**) | 815.2 us (**2.88×**) | 5.988 ms (**0.39×**) |
| `1048576/50` | 5.972 ms | 810.5 us (**7.37×**) | 798.4 us (**7.48×**) | 10.73 ms (**0.56×**) |

**`BM_AggNull_SumF64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/10` | 142.5 us | 14.89 us (**9.57×**) | 14.98 us (**9.51×**) | 270.3 us (**0.53×**) |
| `1048576/0` | 1.657 ms | 436.6 us (**3.80×**) | 395.6 us (**4.19×**) | 595.6 us (**2.78×**) |
| `1048576/10` | 2.411 ms | 448.7 us (**5.37×**) ⚠ | 430.9 us (**5.59×**) | 4.399 ms (**0.55×**) |
| `1048576/50` | 6.747 ms | 434.5 us (**15.53×**) | 423.6 us (**15.93×**) | 6.870 ms (**0.98×**) |

**`BM_AggNull_SumI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisBitmap` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 51.71 us | 13.39 us (**3.86×**) ⚠ | 8,175.7 ns (**6.33×**) | 13.31 us (**3.89×**) |
| `65536/10` | 133.4 us | 13.24 us (**10.08×**) | 13.22 us (**10.10×**) | 182.7 us (**0.73×**) ⚠ |
| `65536/50` | 360.7 us | 13.54 us (**26.64×**) | 13.34 us (**27.04×**) | 284.6 us (**1.27×**) |
| `1048576/0` | 866.1 us | 442.2 us (**1.96×**) ⚠ | 386.0 us (**2.24×**) ⚠ | 378.7 us (**2.29×**) ⚠ |
| `1048576/10` | 2.260 ms | 452.6 us (**4.99×**) ⚠ | 417.7 us (**5.41×**) ⚠ | 3.014 ms (**0.75×**) ⚠ |
| `1048576/50` | 5.893 ms | 437.4 us (**13.47×**) | 443.5 us (**13.29×**) | 4.667 ms (**1.26×**) |

#### 分类2 过滤与重排

**`BM_FilterPredI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `ClickHouse` | `DorisLUT` | `Arrow` | `FusedDorisLUT` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `65536/10` | 137.3 us | 13.93 us (**9.86×**) | 13.91 us (**9.87×**) | 77.58 us (**1.77×**) | - |
| `65536/50` | 350.5 us | 50.86 us (**6.89×**) | 14.10 us (**24.86×**) | 267.8 us (**1.31×**) ⚠ | - |
| `1048576/1` | 1.026 ms | 188.6 us (**5.44×**) | 226.5 us (**4.53×**) | 267.6 us (**3.83×**) | 278.3 us (**3.69×**) |
| `1048576/10` | 2.290 ms | 385.9 us (**5.93×**) | 264.5 us (**8.66×**) | 1.276 ms (**1.80×**) | 277.5 us (**8.25×**) |
| `1048576/50` | 5.745 ms | 874.7 us (**6.57×**) | 329.2 us (**17.45×**) | 4.429 ms (**1.30×**) | 316.8 us (**18.14×**) |
| `1048576/90` | 2.076 ms | 1.327 ms (**1.56×**) | 400.3 us (**5.19×**) | 2.138 ms (**0.97×**) | 382.7 us (**5.42×**) |

**`BM_SelVec`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `DorisLUT` | `Tzcnt` |
| :--- | ---: | ---: | ---: |
| `1` | 1.464 ms | 192.0 us (**7.62×**) | 142.1 us (**10.30×**) |
| `10` | 2.306 ms | 204.3 us (**11.29×**) | 342.2 us (**6.74×**) |
| `50` | 5.694 ms | 203.9 us (**27.93×**) | 740.9 us (**7.69×**) |
| `90` | 2.046 ms | 238.0 us (**8.60×**) | 1.145 ms (**1.79×**) |

**`BM_TakeGatherI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Prefetch` | `GatherSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 41.75 us | 64.46 us (**0.65×**) | 96.92 us (**0.43×**) | 56.38 us (**0.74×**) |
| `65536/1` | 44.18 us | 64.92 us (**0.68×**) | 96.47 us (**0.46×**) | 55.82 us (**0.79×**) |
| `65536/2` | 59.26 us | 68.83 us (**0.86×**) | 98.07 us (**0.60×**) | 61.48 us (**0.96×**) |
| `4194304/0` | 39.96 us | 64.65 us (**0.62×**) | 95.08 us (**0.42×**) | 57.18 us (**0.70×**) |
| `4194304/1` | 56.22 us | 71.60 us (**0.79×**) | 98.98 us (**0.57×**) | 72.99 us (**0.77×**) |
| `4194304/2` | 606.1 us | 599.7 us (**1.01×**) | 649.4 us (**0.93×**) | 491.9 us (**1.23×**) |

**`BM_TakeGatherI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Prefetch` | `GatherSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/0` | 57.56 us | 67.08 us (**0.86×**) | 195.3 us (**0.29×**) | 67.64 us (**0.85×**) |
| `65536/1` | 56.23 us | 67.99 us (**0.83×**) | 194.6 us (**0.29×**) | 66.25 us (**0.85×**) |
| `65536/2` | 74.99 us | 84.92 us (**0.88×**) | 198.4 us (**0.38×**) | 86.66 us (**0.87×**) |
| `4194304/0` | 49.66 us | 65.66 us (**0.76×**) | 194.5 us (**0.26×**) | 64.55 us (**0.77×**) |
| `4194304/1` | 101.8 us | 104.6 us (**0.97×**) | 204.6 us (**0.50×**) | 112.5 us (**0.90×**) |
| `4194304/2` | 821.8 us | 788.8 us (**1.04×**) | 864.1 us (**0.95×**) | 614.2 us (**1.34×**) |

#### 分类3 位图操作

**`BM_BitmapOps_And`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 803.8 ns | 239.2 ns (**3.36×**) | 490.3 ns (**1.64×**) |
| `524288` | 6,534.5 ns | 3,218.7 ns (**2.03×**) | 5,070.1 ns (**1.29×**) |
| `8388608` | 148.3 us | 132.5 us (**1.12×**) ⚠ | 136.7 us (**1.08×**) |

**`BM_BitmapOps_BitsToBytes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 29.04 us | 1,960.2 ns (**14.81×**) |
| `524288` | 232.2 us | 15.84 us (**14.66×**) |
| `8388608` | 3.910 ms | 523.1 us (**7.47×**) ⚠ |

**`BM_BitmapOps_BitsToIndexes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Tzcnt` | `SimdLut` | `Bmi2` |
| :--- | ---: | ---: | ---: | ---: |
| `524288/1` | 874.6 us | 54.91 us (**15.93×**) | 90.16 us (**9.70×**) | 91.59 us (**9.55×**) |
| `524288/10` | 1.342 ms | 142.0 us (**9.45×**) | 103.0 us (**13.03×**) | 116.6 us (**11.51×**) |
| `524288/50` | 3.290 ms | 368.3 us (**8.93×**) ⚠ | 102.5 us (**32.09×**) ⚠ | 115.1 us (**28.59×**) ⚠ |
| `8388608/10` | 19.41 ms | 2.420 ms (**8.02×**) ⚠ | 1.741 ms (**11.15×**) ⚠ | 1.955 ms (**9.93×**) ⚠ |

**`BM_BitmapOps_BytesToBits`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 278.7 us | 2,082.0 ns (**133.86×**) |
| `524288` | 2.416 ms | 16.44 us (**146.92×**) |
| `8388608` | 39.17 ms | 453.8 us (**86.33×**) |

**`BM_BitmapOps_Or`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 818.2 ns | 241.3 ns (**3.39×**) | 498.8 ns (**1.64×**) |
| `524288` | 6,835.9 ns | 3,214.8 ns (**2.13×**) | 5,005.2 ns (**1.37×**) |
| `8388608` | 152.6 us | 133.9 us (**1.14×**) | 134.8 us (**1.13×**) |

**`BM_BitmapOps_Popcount`** (baseline: `ScalarLUT`)

| Args | `ScalarLUT` (baseline) | `HwU64` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 9,685.0 ns | 613.4 ns (**15.79×**) | 253.1 ns (**38.27×**) | 420.8 ns (**23.02×**) |
| `524288` | 78.49 us | 4,905.9 ns (**16.00×**) | 2,188.3 ns (**35.87×**) | 3,186.7 ns (**24.63×**) |
| `8388608` | 1.255 ms | 79.38 us (**15.81×**) | 43.31 us (**28.98×**) | 54.39 us (**23.08×**) |

### `bench_codec_string` — 扩展分类 4–5：编解码与压缩 / 字符串扩展 — docs/benchmark_report_5reps.md §2.4–2.5

#### 分类4 编解码与压缩

**`BM_BitPack12`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 51.49 us | 13.43 us (**3.83×**) |

**`BM_BitPack4`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 38.71 us | 5,756.2 ns (**6.72×**) |

**`BM_BitUnpack12`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 52.49 us | 11.78 us (**4.46×**) |

**`BM_BitUnpack4`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 35.35 us | 7,276.3 ns (**4.86×**) |

**`BM_ByteStreamSplitDecode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 116.9 us | 9,541.7 ns (**12.25×**) | 24.58 us (**4.76×**) |
| `262144` | 473.5 us | 88.14 us (**5.37×**) | 119.3 us (**3.97×**) |

**`BM_ByteStreamSplitDecode_F64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 233.5 us | 30.39 us (**7.68×**) | 84.49 us (**2.76×**) |
| `262144` | 954.0 us | 182.1 us (**5.24×**) | 341.8 us (**2.79×**) |

**`BM_ByteStreamSplitEncode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 129.5 us | 15.21 us (**8.51×**) | 47.24 us (**2.74×**) |
| `262144` | 525.5 us | 94.64 us (**5.55×**) | 257.8 us (**2.04×**) |

**`BM_ByteStreamSplitEncode_F64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Parquet` |
| :--- | ---: | ---: | ---: |
| `65536` | 348.5 us | 58.46 us (**5.96×**) | 162.9 us (**2.14×**) |
| `262144` | 1.408 ms | 256.4 us (**5.49×**) | 717.8 us (**1.96×**) |

**`BM_DeltaDecode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 39.49 us | 18.66 us (**2.12×**) |
| `1048576` | 702.3 us | 432.6 us (**1.62×**) |

**`BM_DeltaDecode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 51.38 us | 35.08 us (**1.46×**) |
| `1048576` | 1.005 ms | 900.4 us (**1.12×**) |

**`BM_DeltaEncode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 51.89 us | 9,393.9 ns (**5.52×**) |
| `1048576` | 870.0 us | 383.3 us (**2.27×**) |

**`BM_DeltaEncode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 54.09 us | 24.73 us (**2.19×**) |
| `1048576` | 1.053 ms | 838.3 us (**1.26×**) ⚠ |

**`BM_DictDecode_F32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `ArrowTake` |
| :--- | ---: | ---: | ---: |
| `256` | 163.9 us | 388.2 us (**0.42×**) | 223.5 us (**0.73×**) |
| `16384` | 209.4 us | 400.5 us (**0.52×**) | 226.8 us (**0.92×**) |

**`BM_DictDecode_I64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `ArrowTake` |
| :--- | ---: | ---: | ---: |
| `256` | 177.9 us | 781.4 us (**0.23×**) | 195.8 us (**0.91×**) |
| `16384` | 239.1 us | 789.7 us (**0.30×**) | 254.9 us (**0.94×**) |

**`BM_DictEncode_I64`** (baseline: `StdMap`)

| Args | `StdMap` (baseline) | `SwissSIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `100` | 4.269 ms | 1.479 ms (**2.89×**) | 6.802 ms (**0.63×**) |
| `10000` | 5.985 ms | 2.137 ms (**2.80×**) | 5.514 ms (**1.09×**) ⚠ |

**`BM_RleDecode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 760.2 us | 530.3 us (**1.43×**) |
| `32` | 206.1 us | 117.4 us (**1.76×**) |
| `256` | 120.3 us | 41.69 us (**2.89×**) |

**`BM_RleEncode_I32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 797.8 us | 236.8 us (**3.37×**) |
| `32` | 274.3 us | 97.67 us (**2.81×**) |
| `256` | 152.6 us | 41.87 us (**3.65×**) |

#### 分类5 字符串扩展

**`BM_Fixed16Cmp`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `65536` | 534.2 us | 567.5 us (**0.94×**) | 121.0 us (**4.41×**) ⚠ |

**`BM_Fixed16Eq`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 438.0 us | 98.64 us (**4.44×**) | 105.6 us (**4.15×**) | 413.8 us (**1.06×**) |

**`BM_LikeMatch`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `0` | 1.517 ms | 123.3 us (**12.30×**) | 2.662 ms (**0.57×**) ⚠ |
| `1` | 118.6 us | 34.43 us (**3.44×**) | 116.0 us (**1.02×**) |
| `2` | 1.514 ms | 40.36 us (**37.52×**) | 155.7 us (**9.72×**) |
| `3` | 1.626 ms | 264.9 us (**6.14×**) ⚠ | 4.063 ms (**0.40×**) ⚠ |

**`BM_RegexMatch`** (baseline: `RE2`)

| Args | `RE2` (baseline) | `StdRegex` | `SIMDPrefilter_StdRegex` | `SIMDPrefilter_RE2` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `-` | 507.3 us | 7.523 ms (**0.07×**) | 837.4 us (**0.61×**) | 132.3 us (**3.84×**) | 562.1 us (**0.90×**) |

**`BM_StringSplit`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: |
| `65536` | 97.30 us | 19.76 us (**4.92×**) ⚠ | 287.1 us (**0.34×**) |
| `1048576` | 1.581 ms | 255.9 us (**6.18×**) | 4.463 ms (**0.35×**) |

**`BM_SubstrSearch`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memmem` | `SIMD_1Char` | `SIMD_2Char` | `Volnitsky` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `65536/4` | 42.78 us | 29.24 us (**1.46×**) | 43.93 us (**0.97×**) | 6,002.7 ns (**7.13×**) | 13.28 us (**3.22×**) ⚠ | 241.0 us (**0.18×**) |
| `65536/8` | 35.78 us | 13.22 us (**2.71×**) | 20.69 us (**1.73×**) ⚠ | 4,418.1 ns (**8.10×**) | 6,591.1 ns (**5.43×**) | 218.2 us (**0.16×**) |
| `65536/16` | 42.00 us | 6,042.1 ns (**6.95×**) | 42.61 us (**0.99×**) ⚠ | 6,899.5 ns (**6.09×**) | 4,342.4 ns (**9.67×**) | 242.1 us (**0.17×**) |
| `1048576/4` | 695.8 us | 514.0 us (**1.35×**) | 664.2 us (**1.05×**) | 97.53 us (**7.13×**) | 196.2 us (**3.55×**) | 3.846 ms (**0.18×**) |
| `1048576/8` | 563.1 us | 230.3 us (**2.44×**) | 405.1 us (**1.39×**) | 74.07 us (**7.60×**) ⚠ | 109.2 us (**5.16×**) | 3.411 ms (**0.17×**) |
| `1048576/16` | 660.2 us | 101.0 us (**6.53×**) | 694.3 us (**0.95×**) | 111.0 us (**5.95×**) ⚠ | 70.62 us (**9.35×**) ⚠ | 3.855 ms (**0.17×**) |

**`BM_VarlenStrEq`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Memcmp` | `SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 1.985 ms | 628.5 us (**3.16×**) | 547.0 us (**3.63×**) | 695.2 us (**2.86×**) |

### `bench_hashtable_bloom` — 扩展分类 6：哈希表与 Bloom Filter — docs/benchmark_report_5reps.md §2.6

#### 分类6 哈希表与 Bloom

**`BM_BloomInsert`** (baseline: `StandardScalarK7`)

| Args | `StandardScalarK7` (baseline) | `ParquetSBBF_Scalar` | `ParquetSBBF_SIMD` | `VeloxDoris_PrefetchUnrolled` |
| :--- | ---: | ---: | ---: | ---: |
| `65536` | 917.8 us | 857.7 us (**1.07×**) | 228.1 us (**4.02×**) | 248.2 us (**3.70×**) |
| `4194304` | 2.215 ms | 1.727 ms (**1.28×**) | 418.0 us (**5.30×**) | 392.4 us (**5.65×**) |

**`BM_BloomProbe`** (baseline: `StandardScalarK7`)

| Args | `StandardScalarK7` (baseline) | `ParquetSBBF_Scalar` | `ParquetSBBF_SIMD` | `VeloxDoris_PrefetchUnrolled` |
| :--- | ---: | ---: | ---: | ---: |
| `65536/1` | 2.219 ms | 2.193 ms (**1.01×**) | 322.2 us (**6.89×**) | 399.3 us (**5.56×**) |
| `65536/50` | 1.908 ms | 1.783 ms (**1.07×**) | 325.6 us (**5.86×**) | 394.7 us (**4.83×**) |
| `65536/100` | 1.104 ms | 982.4 us (**1.12×**) | 320.5 us (**3.44×**) | 397.0 us (**2.78×**) |
| `4194304/1` | 3.343 ms | 2.666 ms (**1.25×**) | 573.9 us (**5.82×**) | 424.8 us (**7.87×**) |
| `4194304/50` | 3.122 ms | 2.619 ms (**1.19×**) | 568.2 us (**5.49×**) | 418.5 us (**7.46×**) |
| `4194304/100` | 2.155 ms | 1.554 ms (**1.39×**) | 562.8 us (**3.83×**) | 420.9 us (**5.12×**) |

**`BM_CtrlTagMatch16`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SwissSIMD` |
| :--- | ---: | ---: |
| `65536` | 937.7 us | 98.62 us (**9.51×**) |

**`BM_F14TagMatch14`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `AVX2DualChunk` |
| :--- | ---: | ---: | ---: |
| `65536` | 794.9 us | 126.3 us (**6.29×**) | 73.68 us (**10.79×**) |

**`BM_HashTableProbe`** (baseline: `StdUnorderedMap`)

| Args | `StdUnorderedMap` (baseline) | `ClickHouseOpenAddr` | `SwissTableSIMD` | `MetaF14Chunk` | `AbslFlatHashMap` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `4096/50/10` | 1.777 ms | 1.296 ms (**1.37×**) | 485.6 us (**3.66×**) | 569.7 us (**3.12×**) | 443.6 us (**4.01×**) |
| `4096/50/90` | 944.3 us | 922.4 us (**1.02×**) | 470.0 us (**2.01×**) | 577.2 us (**1.64×**) | 421.9 us (**2.24×**) |
| `4096/85/10` | 2.252 ms | 2.894 ms (**0.78×**) | 1.200 ms (**1.88×**) | 1.186 ms (**1.90×**) | 1.027 ms (**2.19×**) |
| `4096/85/90` | 1.574 ms | 1.561 ms (**1.01×**) | 641.3 us (**2.45×**) | 822.0 us (**1.92×**) | 552.4 us (**2.85×**) |
| `262144/50/10` | 2.756 ms | 1.581 ms (**1.74×**) | 667.5 us (**4.13×**) | 671.9 us (**4.10×**) | 630.8 us (**4.37×**) |
| `262144/50/90` | 1.793 ms | 1.051 ms (**1.71×**) | 770.4 us (**2.33×**) | 787.3 us (**2.28×**) | 704.9 us (**2.54×**) |
| `262144/85/10` | 5.176 ms | 3.991 ms (**1.30×**) ⚠ | 1.570 ms (**3.30×**) ⚠ | 1.501 ms (**3.45×**) ⚠ | 1.341 ms (**3.86×**) ⚠ |
| `262144/85/90` | 3.639 ms | 2.010 ms (**1.81×**) ⚠ | 989.2 us (**3.68×**) ⚠ | 1.157 ms (**3.14×**) ⚠ | 918.9 us (**3.96×**) ⚠ |

### `bench_sort_vector` — 扩展分类 7–8：排序与集合 / 向量检索 — docs/benchmark_report_5reps.md §2.7–2.8

#### 分类7 排序与集合

**`BM_IntersectU32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Galloping` | `SIMD` | `SIMDGalloping` | `CRoaring` | `CRoaring_AndCard` |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `0` | 876.0 us | 897.9 us (**0.98×**) | 133.8 us (**6.55×**) | 834.2 us (**1.05×**) | 28.06 us (**31.21×**) | 2,207.9 ns (**396.75×**) |
| `1` | 889.3 us | 823.8 us (**1.08×**) | 159.6 us (**5.57×**) | 429.1 us (**2.07×**) | 86.60 us (**10.27×**) | 64.44 us (**13.80×**) |
| `2` | 630.6 us | 46.53 us (**13.55×**) | 186.6 us (**3.38×**) | 43.22 us (**14.59×**) | 17.43 us (**36.18×**) | 33.81 us (**18.65×**) |

**`BM_MergeI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Std` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 20.61 us | 17.23 us (**1.20×**) | 3,915.8 ns (**5.26×**) |
| `65536` | 345.0 us | 363.6 us (**0.95×**) | 62.22 us (**5.55×**) |
| `524288` | 2.860 ms | 2.917 ms (**0.98×**) | 511.4 us (**5.59×**) |

**`BM_SortF32`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 253.8 us | 43.19 us (**5.87×**) | 24.37 us (**10.41×**) |
| `65536/0` | 5.651 ms | 1.580 ms (**3.58×**) | 470.9 us (**12.00×**) |
| `65536/1` | 1.012 ms | 1.032 ms (**0.98×**) | 486.3 us (**2.08×**) |
| `65536/2` | 2.473 ms | 286.7 us (**8.62×**) | 108.0 us (**22.89×**) |
| `524288/0` | 53.89 ms | 14.09 ms (**3.82×**) | 4.300 ms (**12.53×**) |

**`BM_SortI32`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 209.1 us | 36.27 us (**5.77×**) | 21.47 us (**9.74×**) |
| `4096/1` | 40.64 us | 28.13 us (**1.44×**) | 22.32 us (**1.82×**) |
| `4096/2` | 102.3 us | 9,838.4 ns (**10.40×**) | 7,269.2 ns (**14.07×**) |
| `65536/0` | 4.658 ms | 1.472 ms (**3.16×**) | 412.6 us (**11.29×**) |
| `65536/1` | 980.0 us | 983.5 us (**1.00×**) | 411.3 us (**2.38×**) |
| `65536/2` | 1.999 ms | 268.8 us (**7.44×**) | 76.22 us (**26.23×**) |
| `524288/0` | 43.91 ms | 13.59 ms (**3.23×**) | 3.727 ms (**11.78×**) |
| `524288/1` | 8.806 ms | 8.651 ms (**1.02×**) | 3.812 ms (**2.31×**) |
| `524288/2` | 17.45 ms | 2.208 ms (**7.90×**) | 679.4 us (**25.69×**) |

**`BM_SortI64`** (baseline: `Std`)

| Args | `Std` (baseline) | `SIMD` | `VQSort` |
| :--- | ---: | ---: | ---: |
| `4096/0` | 211.8 us | 108.1 us (**1.96×**) | 56.12 us (**3.77×**) |
| `65536/0` | 4.820 ms | 2.825 ms (**1.71×**) | 1.077 ms (**4.48×**) |
| `65536/1` | 1.008 ms | 1.820 ms (**0.55×**) | 1.078 ms (**0.93×**) |
| `65536/2` | 1.989 ms | 620.3 us (**3.21×**) | 165.7 us (**12.00×**) |
| `524288/0` | 45.43 ms | 27.25 ms (**1.67×**) | 9.783 ms (**4.64×**) |

#### 分类8 向量检索

**`BM_BatchCosineF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD` |
| :--- | ---: | ---: | ---: |
| `-` | 19.82 ms | 5.003 ms (**3.96×**) | 5.561 ms (**3.56×**) |

**`BM_BatchDotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SIMD4x` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `-` | 19.69 ms | 4.671 ms (**4.21×**) | 4.443 ms (**4.43×**) | 4.784 ms (**4.11×**) |

**`BM_BatchL2SqF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SIMD4x` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `-` | 19.96 ms | 4.984 ms (**4.00×**) | 4.745 ms (**4.21×**) | 5.109 ms (**3.91×**) |

**`BM_VecCosineF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `128` | 189.2 ns | 28.06 ns (**6.74×**) | 215.9 ns (**0.88×**) | 38.34 ns (**4.93×**) |
| `384` | 581.7 ns | 60.06 ns (**9.69×**) | 648.7 ns (**0.90×**) | 93.70 ns (**6.21×**) |
| `768` | 1,167.2 ns | 90.58 ns (**12.89×**) | 1,184.9 ns (**0.99×**) | 179.0 ns (**6.52×**) |
| `1536` | 2,389.0 ns | 151.3 ns (**15.79×**) | 2,376.8 ns (**1.01×**) | 344.2 ns (**6.94×**) |

**`BM_VecDotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Faiss16` | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `128` | 167.8 ns | 12.26 ns (**13.69×**) | 10.76 ns (**15.60×**) | 122.9 ns (**1.37×**) | 15.90 ns (**10.55×**) |
| `384` | 567.9 ns | 36.49 ns (**15.56×**) | 28.87 ns (**19.67×**) | 519.1 ns (**1.09×**) | 51.74 ns (**10.98×**) |
| `768` | 1,170.1 ns | 72.84 ns (**16.06×**) | 49.06 ns (**23.85×**) | 1,121.2 ns (**1.04×**) | 114.7 ns (**10.21×**) |
| `1536` | 2,350.1 ns | 158.1 ns (**14.86×**) | 93.79 ns (**25.06×**) | 2,303.2 ns (**1.02×**) | 260.2 ns (**9.03×**) |

**`BM_VecDotI8`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `768` | 463.0 ns | 42.74 ns (**10.83×**) | 222.4 ns (**2.08×**) | 58.09 ns (**7.97×**) |

**`BM_VecL2SqF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Faiss16` | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `128` | 179.2 ns | 14.27 ns (**12.56×**) | 13.38 ns (**13.39×**) | 128.2 ns (**1.40×**) | 19.87 ns (**9.02×**) |
| `384` | 580.7 ns | 40.42 ns (**14.37×**) | 34.98 ns (**16.60×**) | 525.4 ns (**1.11×**) | 61.24 ns (**9.48×**) |
| `768` | 1,196.2 ns | 76.68 ns (**15.60×**) | 61.11 ns (**19.58×**) | 1,120.3 ns (**1.07×**) | 135.3 ns (**8.84×**) |
| `1536` | 2,348.0 ns | 164.9 ns (**14.24×**) | 114.2 ns (**20.56×**) | 2,321.4 ns (**1.01×**) | 303.1 ns (**7.75×**) |

**`BM_VecL2SqI8`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `SimSIMD_Serial` | `SimSIMD` |
| :--- | ---: | ---: | ---: | ---: |
| `768` | 609.7 ns | 50.64 ns (**12.04×**) | 59.09 ns (**10.32×**) | 58.63 ns (**10.40×**) |

### 5.3 Unpaired Families / Cases

- **`bench_text_parsing`** (4): `BM_CSV_Arrow_BlockParser`, `BM_CSV_Arrow_TableReader`, `BM_CSV_Scalar_Parse`, `BM_JSON_Nlohmann_ParseSum`
- **`bench_hash_libs`** (8): `BM_BatchFixed_Arrow_Hashing64_Scalar`, `BM_BatchVarLen_Arrow_ComputeStringHash`, `BM_BatchVarLen_Arrow_Hashing64_Scalar`, `BM_HashLib_Arrow_ComputeStringHash`, `BM_HashLib_CRC32C_HW`, `BM_HashLib_SipHash24_Scalar`, `BM_HashLib_XXH32`, `BM_HashLib_XXH64`
- **`bench_codec_string`** (10): `BM_ArrowCodec_LZ4Frame_Compress`, `BM_ArrowCodec_LZ4Frame_Decompress`, `BM_ArrowCodec_LZ4Raw_Compress`, `BM_ArrowCodec_LZ4Raw_Decompress`, `BM_ArrowCodec_Snappy_Compress`, `BM_ArrowCodec_Snappy_Decompress`, `BM_LZ4_Compress`, `BM_LZ4_Decompress`, `BM_Snappy_Compress`, `BM_Snappy_Decompress`
- **`bench_hashtable_bloom`** (1): `BM_CtrlTagMatch32_AVX2DualGroup`

## 6. Full Per-Suite Statistical Tables

### `bench_compute` (36 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_SumI64_Scalar/4096` | 2,105.6 ± 39.7 ns | 2,119.6 ns | 1.89% | 2,148.6 ± 70.1 ns | 3.26% | 14.50 GiB/s | - | - |
| `BM_SumI64_Scalar/65536` | 33.38 ± 0.32 us | 33.42 us | 0.95% | 33.65 ± 0.53 us | 1.58% | 14.63 GiB/s | - | - |
| `BM_SumI64_Scalar/1048576` | 608.1 ± 9.2 us | 613.3 us | 1.51% | 612.8 ± 14.9 us | 2.43% | 12.85 GiB/s | - | - |
| `BM_SumI64_SIMD/4096` | 372.4 ± 78.8 ns | 406.6 ns | 21.15% | 373.8 ± 79.6 ns | 21.29% | 86.26 GiB/s | - | - |
| `BM_SumI64_SIMD/65536` | 6,861.0 ± 57.6 ns | 6,879.5 ns | 0.84% | 6,876.8 ± 66.1 ns | 0.96% | 71.17 GiB/s | - | - |
| `BM_SumI64_SIMD/1048576` | 372.6 ± 3.1 us | 372.4 us | 0.83% | 372.8 ± 3.2 us | 0.85% | 20.97 GiB/s | - | - |
| `BM_DotF32_Scalar/4096` | 6,265.3 ± 57.2 ns | 6,251.6 ns | 0.91% | 6,269.7 ± 59.2 ns | 0.94% | 4.87 GiB/s | - | - |
| `BM_DotF32_Scalar/65536` | 103.8 ± 5.2 us | 102.0 us | 4.99% | 103.8 ± 5.2 us | 4.97% | 4.71 GiB/s | - | - |
| `BM_DotF32_Scalar/1048576` | 1.665 ± 0.013 ms | 1.662 ms | 0.77% | 1.667 ± 0.013 ms | 0.78% | 4.69 GiB/s | - | - |
| `BM_DotF32_SIMD/4096` | 343.1 ± 1.4 ns | 343.3 ns | 0.40% | 343.5 ± 2.1 ns | 0.60% | 88.94 GiB/s | - | - |
| `BM_DotF32_SIMD/65536` | 8,233.2 ± 60.8 ns | 8,235.5 ns | 0.74% | 8,253.6 ± 68.9 ns | 0.83% | 59.31 GiB/s | - | - |
| `BM_DotF32_SIMD/1048576` | 388.0 ± 2.0 us | 389.0 us | 0.52% | 388.7 ± 1.0 us | 0.25% | 20.14 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/4096` | 3,195.4 ± 9.5 ns | 3,196.1 ns | 0.30% | 3,196.2 ± 9.8 ns | 0.31% | 4.78 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/65536` | 51.09 ± 0.49 us | 51.11 us | 0.95% | 51.14 ± 0.49 us | 0.97% | 4.78 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/1048576` | 838.4 ± 9.5 us | 836.0 us | 1.13% | 838.7 ± 9.6 us | 1.14% | 4.66 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/4096` | 417.7 ± 2.4 ns | 417.0 ns | 0.57% | 417.7 ± 2.3 ns | 0.56% | 36.53 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/65536` | 9,933.4 ± 1,910.2 ns | 10,813.3 ns | 19.23% | 9,936.0 ± 1,911.4 ns | 19.24% | 25.60 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/1048576` | 201.7 ± 10.1 us | 206.3 us | 5.02% | 201.7 ± 10.1 us | 5.03% | 19.41 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/4096` | 3,187.5 ± 25.5 ns | 3,182.7 ns | 0.80% | 3,191.8 ± 26.6 ns | 0.83% | 14.36 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/65536` | 54.85 ± 0.16 us | 54.81 us | 0.29% | 54.88 ± 0.16 us | 0.29% | 13.35 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/1048576` | 970.6 ± 6.2 us | 969.9 us | 0.64% | 972.9 ± 9.9 us | 1.01% | 12.07 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/4096` | 456.5 ± 28.2 ns | 444.2 ns | 6.18% | 456.9 ± 28.2 ns | 6.17% | 100.57 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/65536` | 10.53 ± 0.29 us | 10.45 us | 2.74% | 10.60 ± 0.30 us | 2.87% | 69.62 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/1048576` | 394.1 ± 3.1 us | 394.2 us | 0.79% | 394.9 ± 3.9 us | 0.98% | 29.73 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/4096` | 3,202.3 ± 25.1 ns | 3,191.4 ns | 0.78% | 3,276.4 ± 165.4 ns | 5.05% | 5.96 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/65536` | 51.06 ± 0.31 us | 51.17 us | 0.60% | 51.18 ± 0.41 us | 0.79% | 5.98 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/1048576` | 839.1 ± 5.1 us | 841.5 us | 0.61% | 841.0 ± 7.0 us | 0.83% | 5.82 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/4096` | 235.9 ± 1.9 ns | 235.7 ns | 0.81% | 236.1 ± 1.9 ns | 0.81% | 80.86 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/65536` | 5,848.4 ± 678.2 ns | 6,130.0 ns | 11.60% | 5,862.0 ± 672.9 ns | 11.48% | 52.85 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/1048576` | 222.9 ± 4.8 us | 224.4 us | 2.15% | 223.5 ± 5.1 us | 2.27% | 21.92 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/4096` | 2,222.2 ± 10.6 ns | 2,215.6 ns | 0.48% | 2,238.8 ± 40.5 ns | 1.81% | 13.73 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/65536` | 36.07 ± 0.24 us | 36.09 us | 0.67% | 36.14 ± 0.33 us | 0.91% | 13.54 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/1048576` | 655.4 ± 7.7 us | 655.0 us | 1.17% | 656.2 ± 7.3 us | 1.11% | 11.92 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/4096` | 1,955.1 ± 58.4 ns | 1,941.4 ns | 2.98% | 1,957.7 ± 61.0 ns | 3.12% | 15.62 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/65536` | 32.12 ± 0.54 us | 31.77 us | 1.69% | 32.62 ± 1.52 us | 4.66% | 15.21 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/1048576` | 580.2 ± 11.9 us | 574.6 us | 2.06% | 581.9 ± 15.0 us | 2.57% | 13.47 GiB/s | - | - |

### `bench_memory` (42 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Memcpy_Scalar/256` | 28.31 ± 0.27 ns | 28.36 ns | 0.95% | 28.49 ± 0.48 ns | 1.70% | 8.42 GiB/s | - | - |
| `BM_Memcpy_Scalar/16384` | 1,012.4 ± 8.0 ns | 1,016.5 ns | 0.79% | 1,014.4 ± 9.5 ns | 0.93% | 15.07 GiB/s | - | - |
| `BM_Memcpy_Scalar/1048576` | 102.0 ± 0.8 us | 102.1 us | 0.81% | 102.6 ± 1.3 us | 1.23% | 9.57 GiB/s | - | - |
| `BM_Memcpy_SIMD/256` | 5.558 ± 0.065 ns | 5.562 ns | 1.18% | 5.560 ± 0.067 ns | 1.21% | 42.90 GiB/s | - | - |
| `BM_Memcpy_SIMD/16384` | 307.6 ± 7.8 ns | 304.6 ns | 2.55% | 308.2 ± 8.4 ns | 2.73% | 49.62 GiB/s | - | - |
| `BM_Memcpy_SIMD/1048576` | 90.07 ± 2.74 us | 89.86 us | 3.05% | 90.65 ± 2.84 us | 3.14% | 10.85 GiB/s | - | - |
| `BM_Memcpy_Libc/256` | 5.596 ± 0.074 ns | 5.637 ns | 1.31% | 5.598 ± 0.074 ns | 1.32% | 42.61 GiB/s | - | - |
| `BM_Memcpy_Libc/16384` | 183.1 ± 13.1 ns | 188.3 ns | 7.13% | 183.5 ± 13.3 ns | 7.24% | 83.67 GiB/s | - | - |
| `BM_Memcpy_Libc/1048576` | 61.31 ± 1.06 us | 60.80 us | 1.72% | 61.68 ± 0.75 us | 1.22% | 15.93 GiB/s | - | - |
| `BM_Memset_Scalar/256` | 32.88 ± 0.16 ns | 32.85 ns | 0.50% | 33.11 ± 0.32 ns | 0.97% | 7.25 GiB/s | - | - |
| `BM_Memset_Scalar/16384` | 872.3 ± 9.2 ns | 875.3 ns | 1.05% | 881.5 ± 11.8 ns | 1.34% | 17.49 GiB/s | - | - |
| `BM_Memset_Scalar/1048576` | 63.83 ± 5.37 us | 62.02 us | 8.41% | 64.08 ± 5.58 us | 8.71% | 15.38 GiB/s | - | - |
| `BM_Memset_SIMD/256` | 5.799 ± 0.027 ns | 5.797 ns | 0.47% | 5.803 ± 0.030 ns | 0.52% | 41.11 GiB/s | - | - |
| `BM_Memset_SIMD/16384` | 202.8 ± 4.6 ns | 201.4 ns | 2.27% | 204.8 ± 5.8 ns | 2.83% | 75.27 GiB/s | - | - |
| `BM_Memset_SIMD/1048576` | 30.15 ± 0.29 us | 30.08 us | 0.96% | 30.17 ± 0.29 us | 0.95% | 32.39 GiB/s | - | - |
| `BM_Memset_Libc/256` | 4.641 ± 0.075 ns | 4.629 ns | 1.62% | 4.675 ± 0.129 ns | 2.77% | 51.38 GiB/s | - | - |
| `BM_Memset_Libc/16384` | 113.9 ± 0.9 ns | 114.4 ns | 0.80% | 114.7 ± 0.5 ns | 0.47% | 134.01 GiB/s | - | - |
| `BM_Memset_Libc/1048576` | 41.12 ± 1.87 us | 41.70 us | 4.54% | 41.35 ± 2.09 us | 5.06% | 23.79 GiB/s | - | - |
| `BM_Memcmp_Scalar/256` | 135.7 ± 1.1 ns | 135.7 ns | 0.82% | 135.8 ± 1.1 ns | 0.81% | 3.51 GiB/s | - | - |
| `BM_Memcmp_Scalar/16384` | 7,986.2 ± 113.5 ns | 8,022.2 ns | 1.42% | 8,017.4 ± 134.0 ns | 1.67% | 3.82 GiB/s | - | - |
| `BM_Memcmp_Scalar/262144` | 130.2 ± 1.4 us | 129.8 us | 1.10% | 130.2 ± 1.4 us | 1.10% | 3.75 GiB/s | - | - |
| `BM_Memcmp_SIMD/256` | 12.33 ± 0.05 ns | 12.33 ns | 0.40% | 12.36 ± 0.05 ns | 0.37% | 38.66 GiB/s | - | - |
| `BM_Memcmp_SIMD/16384` | 799.9 ± 10.1 ns | 798.3 ns | 1.26% | 802.7 ± 11.4 ns | 1.42% | 38.16 GiB/s | - | - |
| `BM_Memcmp_SIMD/262144` | 12.63 ± 0.13 us | 12.61 us | 1.05% | 12.64 ± 0.14 us | 1.08% | 38.67 GiB/s | - | - |
| `BM_Memcmp_Libc/256` | 7.313 ± 0.023 ns | 7.304 ns | 0.31% | 7.326 ± 0.019 ns | 0.26% | 65.20 GiB/s | - | - |
| `BM_Memcmp_Libc/16384` | 217.2 ± 2.6 ns | 216.0 ns | 1.21% | 218.2 ± 3.4 ns | 1.56% | 140.54 GiB/s | - | - |
| `BM_Memcmp_Libc/262144` | 7,890.2 ± 261.2 ns | 7,821.1 ns | 3.31% | 7,908.4 ± 293.2 ns | 3.71% | 61.94 GiB/s | - | - |
| `BM_Memchr_Scalar/256` | 128.8 ± 0.4 ns | 129.0 ns | 0.35% | 128.8 ± 0.4 ns | 0.34% | 1.85 GiB/s | - | - |
| `BM_Memchr_Scalar/16384` | 6,361.9 ± 39.6 ns | 6,352.2 ns | 0.62% | 6,372.0 ± 51.4 ns | 0.81% | 2.40 GiB/s | - | - |
| `BM_Memchr_Scalar/262144` | 102.9 ± 0.9 us | 103.3 us | 0.84% | 104.1 ± 1.6 us | 1.54% | 2.37 GiB/s | - | - |
| `BM_Memchr_SIMD/256` | 12.47 ± 0.19 ns | 12.41 ns | 1.51% | 12.53 ± 0.29 ns | 2.30% | 19.12 GiB/s | - | - |
| `BM_Memchr_SIMD/16384` | 803.1 ± 6.7 ns | 801.9 ns | 0.84% | 803.4 ± 6.3 ns | 0.79% | 19.00 GiB/s | - | - |
| `BM_Memchr_SIMD/262144` | 12.74 ± 0.04 us | 12.75 us | 0.28% | 12.81 ± 0.11 us | 0.87% | 19.16 GiB/s | - | - |
| `BM_Memchr_Libc/256` | 8.496 ± 0.078 ns | 8.496 ns | 0.92% | 8.537 ± 0.121 ns | 1.42% | 28.07 GiB/s | - | - |
| `BM_Memchr_Libc/16384` | 163.4 ± 2.2 ns | 164.7 ns | 1.33% | 163.6 ± 2.2 ns | 1.33% | 93.37 GiB/s | - | - |
| `BM_Memchr_Libc/262144` | 3,759.7 ± 61.8 ns | 3,746.6 ns | 1.64% | 3,767.8 ± 63.4 ns | 1.68% | 64.95 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/4096` | 3,604.7 ± 35.2 ns | 3,614.3 ns | 0.98% | 3,605.6 ± 35.6 ns | 0.99% | 3.17 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/65536` | 58.64 ± 0.34 us | 58.77 us | 0.59% | 58.65 ± 0.36 us | 0.62% | 3.12 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/1048576` | 947.2 ± 5.2 us | 946.4 us | 0.55% | 948.4 ± 5.0 us | 0.53% | 3.09 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/4096` | 204.0 ± 1.4 ns | 204.5 ns | 0.70% | 204.3 ± 1.3 ns | 0.65% | 56.11 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/65536` | 3,801.3 ± 46.2 ns | 3,807.0 ns | 1.22% | 3,827.7 ± 66.6 ns | 1.74% | 48.17 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/1048576` | 133.1 ± 3.6 us | 134.0 us | 2.67% | 133.2 ± 3.6 us | 2.67% | 22.03 GiB/s | - | - |

### `bench_string` (37 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Strlen_Scalar/64` | 30.69 ± 0.40 ns | 30.87 ns | 1.30% | 30.71 ± 0.41 ns | 1.32% | 1.94 GiB/s | - | - |
| `BM_Strlen_Scalar/1024` | 519.6 ± 2.1 ns | 519.9 ns | 0.40% | 520.0 ± 2.0 ns | 0.38% | 1.84 GiB/s | - | - |
| `BM_Strlen_Scalar/65536` | 32.65 ± 0.24 us | 32.60 us | 0.74% | 32.70 ± 0.26 us | 0.80% | 1.87 GiB/s | - | - |
| `BM_Strlen_SIMD/64` | 3.507 ± 0.009 ns | 3.510 ns | 0.24% | 3.520 ± 0.023 ns | 0.66% | 16.99 GiB/s | - | - |
| `BM_Strlen_SIMD/1024` | 27.25 ± 0.28 ns | 27.13 ns | 1.03% | 27.34 ± 0.41 ns | 1.50% | 35.00 GiB/s | - | - |
| `BM_Strlen_SIMD/65536` | 1,625.5 ± 36.0 ns | 1,611.4 ns | 2.21% | 1,638.2 ± 61.8 ns | 3.77% | 37.56 GiB/s | - | - |
| `BM_Strlen_Libc/64` | 3.795 ± 0.034 ns | 3.793 ns | 0.90% | 3.805 ± 0.042 ns | 1.10% | 15.71 GiB/s | - | - |
| `BM_Strlen_Libc/1024` | 13.58 ± 0.13 ns | 13.59 ns | 0.96% | 13.60 ± 0.16 ns | 1.15% | 70.22 GiB/s | - | - |
| `BM_Strlen_Libc/65536` | 825.9 ± 5.6 ns | 824.9 ns | 0.68% | 826.5 ± 5.9 ns | 0.71% | 73.90 GiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1024` | 914.9 ± 8.8 ns | 913.2 ns | 0.96% | 917.3 ± 12.5 ns | 1.36% | 1.04 GiB/s | - | - |
| `BM_ToLowerAscii_Scalar/65536` | 57.32 ± 0.41 us | 57.38 us | 0.71% | 57.39 ± 0.51 us | 0.89% | 1.06 GiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1048576` | 937.0 ± 21.8 us | 948.9 us | 2.33% | 947.6 ± 32.3 us | 3.41% | 1.04 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1024` | 62.62 ± 0.26 ns | 62.59 ns | 0.42% | 63.09 ± 0.77 ns | 1.23% | 15.23 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/65536` | 3,193.0 ± 7.0 ns | 3,192.7 ns | 0.22% | 3,194.7 ± 6.8 ns | 0.21% | 19.12 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1048576` | 89.50 ± 1.19 us | 89.70 us | 1.33% | 89.54 ± 1.19 us | 1.33% | 10.91 GiB/s | - | - |
| `BM_IsAscii_Scalar/1024` | 519.8 ± 4.3 ns | 518.3 ns | 0.83% | 519.9 ± 4.3 ns | 0.83% | 1.83 GiB/s | - | - |
| `BM_IsAscii_Scalar/65536` | 32.43 ± 0.27 us | 32.43 us | 0.83% | 32.52 ± 0.36 us | 1.11% | 1.88 GiB/s | - | - |
| `BM_IsAscii_Scalar/1048576` | 523.9 ± 8.7 us | 520.6 us | 1.67% | 526.0 ± 12.8 us | 2.44% | 1.86 GiB/s | - | - |
| `BM_IsAscii_SIMD/1024` | 15.15 ± 0.09 ns | 15.16 ns | 0.61% | 15.17 ± 0.10 ns | 0.63% | 62.94 GiB/s | - | - |
| `BM_IsAscii_SIMD/65536` | 826.1 ± 6.9 ns | 829.8 ns | 0.83% | 827.8 ± 8.1 ns | 0.97% | 73.89 GiB/s | - | - |
| `BM_IsAscii_SIMD/1048576` | 22.01 ± 0.79 us | 22.23 us | 3.59% | 22.03 ± 0.80 us | 3.65% | 44.41 GiB/s | - | - |
| `BM_CountChar_Scalar/4096` | 2,818.5 ± 12.7 ns | 2,813.9 ns | 0.45% | 2,824.3 ± 12.5 ns | 0.44% | 1.35 GiB/s | - | - |
| `BM_CountChar_Scalar/65536` | 46.55 ± 0.24 us | 46.56 us | 0.51% | 47.02 ± 1.00 us | 2.13% | 1.31 GiB/s | - | - |
| `BM_CountChar_Scalar/1048576` | 806.7 ± 22.9 us | 793.3 us | 2.84% | 823.8 ± 35.9 us | 4.35% | 1.21 GiB/s | - | - |
| `BM_CountChar_SIMD/4096` | 100.7 ± 2.9 ns | 100.8 ns | 2.85% | 102.0 ± 3.5 ns | 3.40% | 37.89 GiB/s | - | - |
| `BM_CountChar_SIMD/65536` | 1,772.0 ± 26.5 ns | 1,767.0 ns | 1.49% | 1,783.7 ± 33.2 ns | 1.86% | 34.45 GiB/s | - | - |
| `BM_CountChar_SIMD/1048576` | 33.73 ± 0.70 us | 33.78 us | 2.08% | 33.90 ± 0.87 us | 2.56% | 28.97 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1024` | 913.6 ± 25.1 ns | 910.3 ns | 2.75% | 924.2 ± 29.7 ns | 3.22% | 1.04 GiB/s | - | - |
| `BM_SubstrFind_Scalar/65536` | 59.77 ± 0.38 us | 59.75 us | 0.63% | 59.88 ± 0.35 us | 0.58% | 1.02 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1048576` | 973.9 ± 18.1 us | 966.0 us | 1.86% | 976.8 ± 19.9 us | 2.03% | 1.00 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1024` | 71.24 ± 0.34 ns | 71.11 ns | 0.48% | 71.31 ± 0.45 ns | 0.63% | 13.39 GiB/s | - | - |
| `BM_SubstrFind_SIMD/65536` | 3,479.3 ± 34.3 ns | 3,495.7 ns | 0.99% | 3,496.0 ± 53.3 ns | 1.52% | 17.54 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1048576` | 58.65 ± 0.38 us | 58.45 us | 0.65% | 60.41 ± 2.02 us | 3.35% | 16.65 GiB/s | - | - |
| `BM_HexEncode_Scalar/1024` | 1,135.1 ± 27.0 ns | 1,133.9 ns | 2.38% | 1,149.9 ± 45.1 ns | 3.92% | 860.72 MiB/s | - | - |
| `BM_HexEncode_Scalar/65536` | 70.47 ± 0.37 us | 70.54 us | 0.52% | 70.53 ± 0.42 us | 0.59% | 886.94 MiB/s | - | - |
| `BM_HexEncode_SIMD/1024` | 103.4 ± 2.6 ns | 102.1 ns | 2.49% | 108.3 ± 5.8 ns | 5.35% | 9.23 GiB/s | - | - |
| `BM_HexEncode_SIMD/65536` | 6,447.7 ± 68.9 ns | 6,428.9 ns | 1.07% | 6,472.3 ± 105.4 ns | 1.63% | 9.47 GiB/s | - | - |

### `bench_hash` (33 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BatchHashU64_MurmurScalar/4096` | 6,408.3 ± 92.7 ns | 6,409.8 ns | 1.45% | 6,447.5 ± 133.9 ns | 2.08% | 4.76 GiB/s | 639.27 M/s | - |
| `BM_BatchHashU64_MurmurScalar/65536` | 132.3 ± 7.4 us | 130.2 us | 5.57% | 136.6 ± 13.4 us | 9.83% | 3.70 GiB/s | 496.34 M/s | - |
| `BM_BatchHashU64_MurmurScalar/1048576` | 2.220 ± 0.062 ms | 2.231 ms | 2.79% | 2.238 ± 0.067 ms | 3.01% | 3.52 GiB/s | 472.73 M/s | - |
| `BM_BatchHashU64_CRC32HW/4096` | 4,032.1 ± 40.7 ns | 4,044.5 ns | 1.01% | 4,037.1 ± 45.8 ns | 1.14% | 7.57 GiB/s | 1.02 G/s | - |
| `BM_BatchHashU64_CRC32HW/65536` | 67.38 ± 0.64 us | 67.32 us | 0.95% | 67.83 ± 1.01 us | 1.49% | 7.25 GiB/s | 972.69 M/s | - |
| `BM_BatchHashU64_CRC32HW/1048576` | 1.365 ± 0.037 ms | 1.368 ms | 2.75% | 1.411 ± 0.080 ms | 5.67% | 5.73 GiB/s | 768.71 M/s | - |
| `BM_BatchHashU64_SIMD/4096` | 3,633.6 ± 89.3 ns | 3,636.2 ns | 2.46% | 3,683.4 ± 99.1 ns | 2.69% | 8.40 GiB/s | 1.13 G/s | - |
| `BM_BatchHashU64_SIMD/65536` | 62.78 ± 2.02 us | 63.50 us | 3.22% | 63.81 ± 2.88 us | 4.51% | 7.78 GiB/s | 1.04 G/s | - |
| `BM_BatchHashU64_SIMD/1048576` | 1.343 ± 0.055 ms | 1.339 ms | 4.11% | 1.352 ± 0.065 ms | 4.83% | 5.82 GiB/s | 781.66 M/s | - |
| `BM_BatchHashU32_Scalar/4096` | 9,205.6 ± 154.3 ns | 9,187.1 ns | 1.68% | 9,528.6 ± 441.0 ns | 4.63% | 1.66 GiB/s | 445.04 M/s | - |
| `BM_BatchHashU32_Scalar/65536` | 128.4 ± 0.6 us | 128.3 us | 0.50% | 128.5 ± 0.6 us | 0.49% | 1.90 GiB/s | 510.32 M/s | - |
| `BM_BatchHashU32_Scalar/1048576` | 2.131 ± 0.032 ms | 2.121 ms | 1.49% | 2.134 ± 0.037 ms | 1.75% | 1.83 GiB/s | 492.20 M/s | - |
| `BM_BatchHashU32_SIMD/4096` | 1,396.1 ± 60.0 ns | 1,373.4 ns | 4.29% | 1,415.3 ± 67.4 ns | 4.76% | 10.95 GiB/s | 2.94 G/s | - |
| `BM_BatchHashU32_SIMD/65536` | 24.30 ± 0.38 us | 24.11 us | 1.55% | 24.75 ± 0.39 us | 1.57% | 10.05 GiB/s | 2.70 G/s | - |
| `BM_BatchHashU32_SIMD/1048576` | 539.6 ± 12.3 us | 532.3 us | 2.28% | 550.8 ± 21.5 us | 3.90% | 7.24 GiB/s | 1.94 G/s | - |
| `BM_HashBytes_Scalar/256` | 63.45 ± 0.65 ns | 63.69 ns | 1.02% | 65.85 ± 2.29 ns | 3.48% | 3.76 GiB/s | - | - |
| `BM_HashBytes_Scalar/4096` | 1,200.4 ± 11.1 ns | 1,196.9 ns | 0.92% | 1,226.8 ± 29.9 ns | 2.43% | 3.18 GiB/s | - | - |
| `BM_HashBytes_Scalar/65536` | 19.21 ± 0.05 us | 19.21 us | 0.25% | 19.27 ± 0.11 us | 0.55% | 3.18 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/256` | 15.52 ± 0.21 ns | 15.48 ns | 1.35% | 15.57 ± 0.26 ns | 1.67% | 15.36 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/4096` | 212.6 ± 0.5 ns | 212.9 ns | 0.25% | 215.8 ± 6.8 ns | 3.15% | 17.94 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/65536` | 3,208.7 ± 13.1 ns | 3,203.8 ns | 0.41% | 3,209.9 ± 12.7 ns | 0.40% | 19.02 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/256` | 22.05 ± 0.36 ns | 21.91 ns | 1.64% | 22.05 ± 0.36 ns | 1.63% | 10.81 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/4096` | 159.4 ± 4.4 ns | 157.6 ns | 2.76% | 159.4 ± 4.4 ns | 2.76% | 23.94 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/65536` | 2,698.8 ± 229.4 ns | 2,583.5 ns | 8.50% | 2,699.0 ± 229.3 ns | 8.50% | 22.73 GiB/s | - | - |
| `BM_HashBytes_XXH3/256` | 32.86 ± 0.07 ns | 32.87 ns | 0.23% | 32.94 ± 0.23 ns | 0.70% | 7.26 GiB/s | - | - |
| `BM_HashBytes_XXH3/4096` | 516.3 ± 2.8 ns | 515.5 ns | 0.54% | 518.8 ± 4.8 ns | 0.93% | 7.39 GiB/s | - | - |
| `BM_HashBytes_XXH3/65536` | 8,874.4 ± 27.3 ns | 8,874.4 ns | 0.31% | 8,892.6 ± 22.6 ns | 0.25% | 6.88 GiB/s | - | - |
| `BM_BlockedBloom_Scalar/100000/1` | 4.604 ± 0.029 ms | 4.592 ms | 0.63% | 4.629 ± 0.056 ms | 1.20% | - | 56.94 M/s | - |
| `BM_BlockedBloom_Scalar/100000/50` | 3.439 ± 0.031 ms | 3.424 ms | 0.91% | 3.439 ± 0.032 ms | 0.92% | - | 76.23 M/s | - |
| `BM_BlockedBloom_Scalar/100000/100` | 2.173 ± 0.019 ms | 2.173 ms | 0.85% | 2.183 ± 0.029 ms | 1.33% | - | 120.66 M/s | - |
| `BM_BlockedBloom_SIMD/100000/1` | 769.9 ± 23.3 us | 760.6 us | 3.03% | 775.3 ± 22.1 us | 2.86% | - | 340.73 M/s | - |
| `BM_BlockedBloom_SIMD/100000/50` | 771.5 ± 28.1 us | 760.8 us | 3.64% | 771.8 ± 28.3 us | 3.66% | - | 340.14 M/s | - |
| `BM_BlockedBloom_SIMD/100000/100` | 765.9 ± 24.8 us | 756.0 us | 3.24% | 766.7 ± 24.6 us | 3.21% | - | 342.56 M/s | - |

### `bench_filter_encoding` (38 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_FilterI32_Scalar/1` | 240.4 ± 3.4 us | 239.4 us | 1.40% | 243.0 ± 6.0 us | 2.47% | - | 1.09 G/s | - |
| `BM_FilterI32_Scalar/10` | 528.7 ± 4.3 us | 528.0 us | 0.81% | 532.5 ± 5.7 us | 1.06% | - | 495.89 M/s | - |
| `BM_FilterI32_Scalar/50` | 1.549 ± 0.092 ms | 1.541 ms | 5.96% | 1.579 ± 0.123 ms | 7.80% | - | 169.66 M/s | - |
| `BM_FilterI32_Scalar/90` | 516.7 ± 13.2 us | 514.9 us | 2.55% | 525.0 ± 18.4 us | 3.51% | - | 507.63 M/s | - |
| `BM_FilterI32_Scalar/99` | 239.1 ± 2.5 us | 238.2 us | 1.04% | 239.7 ± 3.0 us | 1.25% | - | 1.10 G/s | - |
| `BM_FilterI32_SIMD/1` | 78.74 ± 0.58 us | 79.00 us | 0.74% | 79.06 ± 0.85 us | 1.07% | - | 3.33 G/s | - |
| `BM_FilterI32_SIMD/10` | 235.6 ± 9.1 us | 233.1 us | 3.85% | 237.6 ± 10.9 us | 4.58% | - | 1.11 G/s | - |
| `BM_FilterI32_SIMD/50` | 108.1 ± 1.0 us | 107.5 us | 0.93% | 108.4 ± 1.4 us | 1.25% | - | 2.43 G/s | - |
| `BM_FilterI32_SIMD/90` | 249.2 ± 6.0 us | 249.1 us | 2.40% | 252.8 ± 10.7 us | 4.23% | - | 1.05 G/s | - |
| `BM_FilterI32_SIMD/99` | 102.4 ± 0.6 us | 102.2 us | 0.62% | 102.5 ± 0.8 us | 0.76% | - | 2.56 G/s | - |
| `BM_SelectionVector_Scalar/1` | 234.9 ± 1.4 us | 235.1 us | 0.61% | 235.6 ± 2.5 us | 1.04% | - | 1.12 G/s | - |
| `BM_SelectionVector_Scalar/10` | 524.0 ± 9.1 us | 519.3 us | 1.74% | 530.8 ± 22.0 us | 4.15% | - | 500.40 M/s | - |
| `BM_SelectionVector_Scalar/50` | 1.415 ± 0.005 ms | 1.417 ms | 0.38% | 1.418 ± 0.009 ms | 0.65% | - | 185.28 M/s | - |
| `BM_SelectionVector_Scalar/90` | 492.3 ± 2.8 us | 492.0 us | 0.58% | 499.2 ± 15.5 us | 3.11% | - | 532.53 M/s | - |
| `BM_SelectionVector_SIMD/1` | 66.87 ± 2.91 us | 65.52 us | 4.35% | 67.03 ± 2.84 us | 4.23% | - | 3.93 G/s | - |
| `BM_SelectionVector_SIMD/10` | 195.7 ± 0.5 us | 195.8 us | 0.28% | 197.9 ± 1.9 us | 0.97% | - | 1.34 G/s | - |
| `BM_SelectionVector_SIMD/50` | 74.92 ± 0.75 us | 75.18 us | 1.00% | 75.04 ± 0.79 us | 1.05% | - | 3.50 G/s | - |
| `BM_SelectionVector_SIMD/90` | 75.35 ± 1.33 us | 75.09 us | 1.77% | 76.08 ± 2.02 us | 2.65% | - | 3.48 G/s | - |
| `BM_BitUnpack_Scalar/4` | 838.5 ± 8.6 us | 837.2 us | 1.03% | 840.4 ± 9.6 us | 1.14% | - | 312.65 M/s | - |
| `BM_BitUnpack_Scalar/8` | 852.9 ± 38.0 us | 834.4 us | 4.46% | 863.6 ± 47.9 us | 5.55% | - | 307.81 M/s | - |
| `BM_BitUnpack_Scalar/12` | 863.5 ± 29.3 us | 861.2 us | 3.39% | 870.6 ± 34.4 us | 3.95% | - | 303.85 M/s | - |
| `BM_BitUnpack_Scalar/16` | 864.4 ± 34.2 us | 842.6 us | 3.95% | 881.8 ± 46.8 us | 5.30% | - | 303.64 M/s | - |
| `BM_BitUnpack_SIMD/4` | 47.22 ± 1.03 us | 47.11 us | 2.19% | 48.31 ± 1.13 us | 2.34% | - | 5.55 G/s | - |
| `BM_BitUnpack_SIMD/8` | 52.67 ± 2.24 us | 51.77 us | 4.26% | 53.24 ± 3.38 us | 6.35% | - | 4.98 G/s | - |
| `BM_BitUnpack_SIMD/12` | 59.49 ± 0.30 us | 59.57 us | 0.50% | 59.75 ± 0.53 us | 0.89% | - | 4.41 G/s | - |
| `BM_BitUnpack_SIMD/16` | 66.30 ± 1.10 us | 66.64 us | 1.66% | 66.65 ± 1.53 us | 2.29% | - | 3.95 G/s | - |
| `BM_ByteStreamSplitDecode_Scalar/4096` | 6,449.0 ± 36.5 ns | 6,441.2 ns | 0.57% | 6,450.7 ± 35.8 ns | 0.55% | 2.37 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/65536` | 113.5 ± 1.2 us | 113.4 us | 1.04% | 113.8 ± 1.5 us | 1.33% | 2.15 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/262144` | 480.1 ± 13.0 us | 476.4 us | 2.71% | 484.6 ± 13.2 us | 2.73% | 2.04 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/4096` | 610.8 ± 6.9 ns | 608.0 ns | 1.12% | 616.4 ± 14.1 ns | 2.28% | 24.98 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/65536` | 10.28 ± 0.29 us | 10.14 us | 2.86% | 10.42 ± 0.47 us | 4.47% | 23.78 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/262144` | 91.92 ± 2.97 us | 90.85 us | 3.23% | 93.16 ± 3.32 us | 3.57% | 10.63 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/4096` | 3,152.2 ± 38.2 ns | 3,163.9 ns | 1.21% | 3,186.1 ± 67.7 ns | 2.12% | 4.84 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/65536` | 55.00 ± 1.28 us | 54.75 us | 2.33% | 55.62 ± 1.79 us | 3.22% | 4.44 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/262144` | 260.9 ± 4.8 us | 262.6 us | 1.84% | 261.6 ± 5.4 us | 2.05% | 3.74 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/4096` | 2,222.5 ± 14.7 ns | 2,221.2 ns | 0.66% | 2,226.7 ± 20.0 ns | 0.90% | 6.87 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/65536` | 40.05 ± 0.48 us | 40.01 us | 1.20% | 40.22 ± 0.63 us | 1.57% | 6.10 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/262144` | 206.2 ± 2.3 us | 206.2 us | 1.12% | 208.6 ± 6.8 us | 3.27% | 4.74 GiB/s | - | - |

### `bench_text_parsing` (82 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_JSON_Nlohmann_ParseSum/65536` | 1.837 ± 0.053 ms | 1.831 ms | 2.87% | 1.860 ± 0.079 ms | 4.23% | 34.13 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Nlohmann_ParseSum/2097152` | 77.93 ± 4.35 ms | 76.05 ms | 5.58% | 80.42 ± 4.66 ms | 5.80% | 25.73 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Simdjson_DOM_Fallback/65536` | 200.3 ± 3.4 us | 199.7 us | 1.72% | 202.5 ± 5.1 us | 2.52% | 312.90 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_Fallback/2097152` | 6.804 ± 0.213 ms | 6.759 ms | 3.13% | 6.804 ± 0.213 ms | 3.13% | 294.20 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_SIMD/65536` | 92.08 ± 6.86 us | 89.41 us | 7.45% | 94.61 ± 10.77 us | 11.38% | 683.26 MiB/s | - | haswell |
| `BM_JSON_Simdjson_DOM_SIMD/2097152` | 3.088 ± 0.055 ms | 3.082 ms | 1.78% | 3.117 ± 0.078 ms | 2.50% | 647.93 MiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_Fallback/65536` | 107.3 ± 1.1 us | 107.6 us | 1.01% | 107.7 ± 1.4 us | 1.33% | 583.99 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_Fallback/2097152` | 3.550 ± 0.042 ms | 3.540 ms | 1.18% | 3.647 ± 0.129 ms | 3.53% | 563.46 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_SIMD/65536` | 42.35 ± 0.64 us | 42.14 us | 1.50% | 42.68 ± 0.68 us | 1.60% | 1.45 GiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_SIMD/2097152` | 1.407 ± 0.016 ms | 1.411 ms | 1.11% | 1.420 ± 0.020 ms | 1.38% | 1.39 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_Fallback/65536` | 121.0 ± 1.3 us | 121.1 us | 1.10% | 121.3 ± 1.6 us | 1.28% | 518.08 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_Fallback/2097152` | 3.995 ± 0.046 ms | 3.980 ms | 1.15% | 4.026 ± 0.095 ms | 2.36% | 500.66 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_SIMD/65536` | 6,956.1 ± 95.2 ns | 6,930.8 ns | 1.37% | 7,102.0 ± 195.3 ns | 2.75% | 8.80 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_SIMD/2097152` | 252.3 ± 13.1 us | 247.8 us | 5.18% | 253.4 ± 15.1 us | 5.96% | 7.76 GiB/s | - | haswell |
| `BM_CSV_Scalar_Parse/262144/0` | 675.2 ± 11.7 us | 672.1 us | 1.74% | 681.4 ± 18.1 us | 2.65% | 370.38 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/262144/1` | 307.0 ± 4.0 us | 306.2 us | 1.32% | 329.0 ± 22.7 us | 6.90% | 814.76 MiB/s | - | quoted |
| `BM_CSV_Scalar_Parse/2097152/0` | 5.393 ± 0.064 ms | 5.368 ms | 1.19% | 5.450 ± 0.178 ms | 3.26% | 370.91 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/2097152/1` | 2.438 ± 0.031 ms | 2.435 ms | 1.26% | 2.445 ± 0.042 ms | 1.72% | 820.63 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/262144/0` | 601.9 ± 6.7 us | 602.0 us | 1.11% | 602.5 ± 6.6 us | 1.09% | 415.43 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/262144/1` | 461.0 ± 11.6 us | 454.2 us | 2.51% | 470.2 ± 24.9 us | 5.30% | 542.76 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/2097152/0` | 4.944 ± 0.106 ms | 4.905 ms | 2.15% | 4.956 ± 0.115 ms | 2.32% | 404.69 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/2097152/1` | 3.673 ± 0.071 ms | 3.663 ms | 1.94% | 3.736 ± 0.139 ms | 3.72% | 544.64 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/262144/0` | 75.87 ± 0.80 us | 75.83 us | 1.06% | 75.90 ± 0.84 us | 1.10% | 3.22 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/262144/1` | 38.18 ± 0.27 us | 38.12 us | 0.71% | 38.28 ± 0.29 us | 0.75% | 6.40 GiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/2097152/0` | 634.0 ± 30.8 us | 622.0 us | 4.85% | 636.1 ± 35.2 us | 5.53% | 3.09 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/2097152/1` | 306.6 ± 2.1 us | 307.5 us | 0.70% | 306.6 ± 2.2 us | 0.71% | 6.37 GiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 16.89 ± 36.29 ms | 0.671 ms | 214.85% | 16.91 ± 36.33 ms | 214.84% | 303.64 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 623.0 ± 2.8 us | 623.9 us | 0.44% | 623.2 ± 2.5 us | 0.41% | 401.31 MiB/s | - | numeric_nul_fallback |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 525.2 ± 4.0 us | 524.6 us | 0.77% | 525.3 ± 4.0 us | 0.77% | 476.12 MiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 528.3 ± 14.6 us | 522.3 us | 2.76% | 537.8 ± 25.0 us | 4.65% | 473.64 MiB/s | - | quoted_nul_fallback |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.302 ± 0.039 ms | 5.293 ms | 0.74% | 5.329 ± 0.087 ms | 1.64% | 377.26 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.770 ± 0.061 ms | 3.773 ms | 1.62% | 3.805 ± 0.096 ms | 2.52% | 530.69 MiB/s | - | quoted |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.612 ± 0.048 ms | 1.633 ms | 2.95% | 1.798 ± 0.050 ms | 2.76% | 155.24 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/262144/1` | 1.023 ± 0.013 ms | 1.027 ms | 1.24% | 1.195 ± 0.021 ms | 1.76% | 244.38 MiB/s | - | quoted_typed |
| `BM_CSV_Arrow_TableReader/2097152/0` | 11.90 ± 0.21 ms | 11.84 ms | 1.78% | 12.14 ± 0.23 ms | 1.90% | 168.08 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.765 ± 0.143 ms | 6.819 ms | 2.12% | 7.084 ± 0.326 ms | 4.60% | 295.76 MiB/s | - | quoted_typed |
| `BM_UTF8_Validate_ScalarDFA/4096/0` | 3,187.9 ± 9.3 ns | 3,191.2 ns | 0.29% | 3,188.2 ± 9.1 ns | 0.29% | 1.20 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/65536/0` | 50.81 ± 0.40 us | 50.74 us | 0.78% | 51.08 ± 0.63 us | 1.23% | 1.20 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/1048576/0` | 825.9 ± 5.6 us | 825.3 us | 0.67% | 829.3 ± 12.6 us | 1.51% | 1.18 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/4096/1` | 6,029.5 ± 38.7 ns | 6,034.0 ns | 0.64% | 6,097.0 ± 66.7 ns | 1.09% | 647.88 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/65536/1` | 95.60 ± 0.78 us | 95.81 us | 0.82% | 95.92 ± 1.21 us | 1.26% | 653.78 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/1048576/1` | 1.572 ± 0.038 ms | 1.559 ms | 2.39% | 1.583 ± 0.050 ms | 3.17% | 636.51 MiB/s | - | multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/0` | 239.5 ± 1.1 ns | 239.8 ns | 0.47% | 239.8 ± 0.8 ns | 0.31% | 15.93 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/0` | 3,977.3 ± 426.9 ns | 3,800.8 ns | 10.73% | 4,066.4 ± 449.1 ns | 11.04% | 15.47 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/0` | 62.85 ± 0.43 us | 62.81 us | 0.69% | 63.66 ± 1.23 us | 1.94% | 15.54 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/1` | 6,015.7 ± 59.1 ns | 6,027.1 ns | 0.98% | 6,079.2 ± 81.6 ns | 1.34% | 649.40 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/1` | 96.34 ± 0.98 us | 95.91 us | 1.02% | 98.38 ± 3.63 us | 3.69% | 648.81 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/1` | 1.585 ± 0.108 ms | 1.533 ms | 6.82% | 1.603 ± 0.131 ms | 8.19% | 633.20 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/0` | 68.30 ± 0.92 ns | 68.73 ns | 1.35% | 69.00 ± 1.53 ns | 2.22% | 55.86 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/0` | 999.9 ± 5.3 ns | 998.5 ns | 0.53% | 1,001.2 ± 5.3 ns | 0.53% | 61.04 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/0` | 22.92 ± 0.33 us | 22.81 us | 1.42% | 23.01 ± 0.38 us | 1.64% | 42.62 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/1` | 454.8 ± 3.5 ns | 453.3 ns | 0.77% | 470.2 ± 18.1 ns | 3.85% | 8.39 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/1` | 7,121.2 ± 54.2 ns | 7,112.3 ns | 0.76% | 7,320.7 ± 236.5 ns | 3.23% | 8.57 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/1` | 119.0 ± 1.6 us | 119.6 us | 1.37% | 122.0 ± 3.9 us | 3.20% | 8.21 GiB/s | - | haswell/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/0` | 31.43 ± 1.12 us | 31.09 us | 3.56% | 31.76 ± 1.53 us | 4.81% | 1.94 GiB/s | - | fallback/ascii |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/1` | 142.0 ± 5.7 us | 139.9 us | 4.01% | 148.5 ± 11.4 us | 7.70% | 440.71 MiB/s | - | fallback/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/0` | 3,719.4 ± 71.1 ns | 3,704.0 ns | 1.91% | 3,757.5 ± 81.6 ns | 2.17% | 16.41 GiB/s | - | haswell/ascii |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/1` | 85.32 ± 2.20 us | 84.20 us | 2.58% | 85.73 ± 2.60 us | 3.03% | 732.87 MiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Arrow/4096/0` | 424.5 ± 8.6 ns | 419.6 ns | 2.02% | 443.4 ± 33.0 ns | 7.44% | 8.99 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,746.8 ± 157.5 ns | 6,722.6 ns | 2.33% | 7,079.2 ± 274.4 ns | 3.88% | 9.05 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/1048576/0` | 107.7 ± 3.0 us | 108.4 us | 2.76% | 111.2 ± 6.5 us | 5.81% | 9.08 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,139.9 ± 34.1 ns | 3,124.3 ns | 1.09% | 3,159.6 ± 61.2 ns | 1.94% | 1.22 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/65536/1` | 50.78 ± 1.34 us | 50.31 us | 2.65% | 51.30 ± 1.80 us | 3.51% | 1.20 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/1048576/1` | 821.0 ± 16.2 us | 812.8 us | 1.97% | 827.8 ± 20.0 us | 2.41% | 1.19 GiB/s | - | arrow/multilingual |
| `BM_Base64_Encode_Scalar/4096` | 3,640.5 ± 96.3 ns | 3,625.1 ns | 2.65% | 3,674.9 ± 141.0 ns | 3.84% | 1.05 GiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/65536` | 57.81 ± 1.26 us | 57.24 us | 2.19% | 58.66 ± 2.47 us | 4.20% | 1.06 GiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/1048576` | 939.2 ± 20.6 us | 931.0 us | 2.20% | 953.7 ± 36.0 us | 3.78% | 1.04 GiB/s | - | scalar |
| `BM_Base64_Encode_Simdutf_Fallback/4096` | 1,952.5 ± 62.9 ns | 1,951.5 ns | 3.22% | 1,978.3 ± 81.9 ns | 4.14% | 1.96 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/65536` | 29.64 ± 0.60 us | 29.52 us | 2.01% | 29.66 ± 0.64 us | 2.15% | 2.06 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/1048576` | 487.6 ± 10.3 us | 481.6 us | 2.11% | 492.2 ± 19.7 us | 4.00% | 2.00 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_SIMD/4096` | 364.6 ± 21.0 ns | 359.9 ns | 5.77% | 368.8 ± 23.5 ns | 6.38% | 10.49 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/65536` | 5,357.5 ± 77.4 ns | 5,390.4 ns | 1.45% | 5,430.5 ± 142.5 ns | 2.62% | 11.39 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/1048576` | 121.0 ± 2.0 us | 120.8 us | 1.69% | 124.6 ± 4.3 us | 3.42% | 8.07 GiB/s | - | haswell |
| `BM_Base64_Decode_Scalar/4096` | 4,318.1 ± 71.2 ns | 4,296.5 ns | 1.65% | 4,346.9 ± 80.1 ns | 1.84% | 1.18 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/65536` | 68.27 ± 1.78 us | 67.67 us | 2.61% | 68.42 ± 1.96 us | 2.86% | 1.19 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/1048576` | 1.175 ± 0.043 ms | 1.168 ms | 3.64% | 1.185 ± 0.048 ms | 4.07% | 1.11 GiB/s | - | scalar |
| `BM_Base64_Decode_Simdutf_Fallback/4096` | 2,358.3 ± 43.7 ns | 2,360.4 ns | 1.85% | 2,388.7 ± 60.6 ns | 2.54% | 2.16 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/65536` | 37.06 ± 1.78 us | 37.66 us | 4.79% | 37.29 ± 1.97 us | 5.27% | 2.20 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/1048576` | 567.9 ± 6.7 us | 568.4 us | 1.17% | 570.8 ± 11.9 us | 2.09% | 2.29 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_SIMD/4096` | 473.4 ± 10.1 ns | 469.8 ns | 2.14% | 484.1 ± 32.7 ns | 6.75% | 10.75 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/65536` | 6,593.2 ± 61.9 ns | 6,576.6 ns | 0.94% | 6,604.1 ± 64.9 ns | 0.98% | 12.34 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/1048576` | 126.6 ± 0.9 us | 126.6 us | 0.69% | 126.7 ± 0.9 us | 0.68% | 10.28 GiB/s | - | haswell |

### `bench_hash_libs` (162 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashLib_CRC32C_HW/16` | 6.044 ± 0.048 ns | 6.050 ns | 0.79% | 6.082 ± 0.059 ns | 0.97% | 2.47 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/64` | 6.577 ± 0.031 ns | 6.565 ns | 0.48% | 6.594 ± 0.061 ns | 0.93% | 9.06 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/256` | 14.99 ± 0.13 ns | 15.03 ns | 0.89% | 15.07 ± 0.26 ns | 1.75% | 15.90 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1024` | 52.42 ± 0.36 ns | 52.31 ns | 0.68% | 52.49 ± 0.38 ns | 0.72% | 18.19 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/4096` | 212.4 ± 1.5 ns | 212.3 ns | 0.73% | 214.2 ± 4.8 ns | 2.24% | 17.96 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/65536` | 3,250.0 ± 110.3 ns | 3,194.3 ns | 3.39% | 3,277.6 ± 125.3 ns | 3.82% | 18.80 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1048576` | 53.35 ± 0.40 us | 53.22 us | 0.75% | 53.64 ± 0.97 us | 1.81% | 18.31 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_XXH32/16` | 8.143 ± 0.072 ns | 8.164 ns | 0.88% | 8.146 ± 0.074 ns | 0.91% | 1.83 GiB/s | - | scalar |
| `BM_HashLib_XXH32/64` | 16.29 ± 0.08 ns | 16.30 ns | 0.47% | 16.30 ± 0.09 ns | 0.55% | 3.66 GiB/s | - | scalar |
| `BM_HashLib_XXH32/256` | 50.69 ± 0.29 ns | 50.53 ns | 0.57% | 50.69 ± 0.29 ns | 0.57% | 4.70 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1024` | 200.0 ± 1.1 ns | 199.7 ns | 0.53% | 200.2 ± 1.3 ns | 0.64% | 4.77 GiB/s | - | scalar |
| `BM_HashLib_XXH32/4096` | 801.8 ± 1.5 ns | 801.7 ns | 0.19% | 802.7 ± 0.8 ns | 0.10% | 4.76 GiB/s | - | scalar |
| `BM_HashLib_XXH32/65536` | 12.79 ± 0.07 us | 12.77 us | 0.58% | 12.89 ± 0.23 us | 1.76% | 4.77 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1048576` | 206.5 ± 2.0 us | 206.5 us | 0.98% | 206.9 ± 2.7 us | 1.30% | 4.73 GiB/s | - | scalar |
| `BM_HashLib_XXH64/16` | 9.048 ± 0.347 ns | 8.876 ns | 3.84% | 9.384 ± 0.677 ns | 7.22% | 1.65 GiB/s | - | scalar |
| `BM_HashLib_XXH64/64` | 16.41 ± 0.11 ns | 16.37 ns | 0.66% | 16.81 ± 0.29 ns | 1.70% | 3.63 GiB/s | - | scalar |
| `BM_HashLib_XXH64/256` | 33.32 ± 0.22 ns | 33.26 ns | 0.65% | 33.54 ± 0.38 ns | 1.12% | 7.16 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1024` | 107.0 ± 1.2 ns | 107.4 ns | 1.11% | 108.2 ± 2.8 ns | 2.54% | 8.91 GiB/s | - | scalar |
| `BM_HashLib_XXH64/4096` | 411.0 ± 3.1 ns | 411.0 ns | 0.75% | 415.9 ± 6.4 ns | 1.54% | 9.28 GiB/s | - | scalar |
| `BM_HashLib_XXH64/65536` | 7,452.3 ± 1,474.7 ns | 6,441.4 ns | 19.79% | 7,628.7 ± 1,590.1 ns | 20.84% | 8.43 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1048576` | 154.7 ± 3.7 us | 154.6 us | 2.40% | 156.2 ± 4.6 us | 2.93% | 6.32 GiB/s | - | scalar |
| `BM_HashLib_XXH3_64_Scalar/16` | 7.146 ± 0.177 ns | 7.150 ns | 2.48% | 7.227 ± 0.222 ns | 3.08% | 2.09 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/64` | 14.94 ± 0.65 ns | 14.67 ns | 4.32% | 15.53 ± 0.89 ns | 5.70% | 4.00 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/256` | 53.47 ± 8.65 ns | 51.81 ns | 16.17% | 53.87 ± 8.57 ns | 15.91% | 4.55 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1024` | 185.5 ± 6.1 ns | 184.6 ns | 3.30% | 190.0 ± 11.6 ns | 6.13% | 5.14 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/4096` | 717.2 ± 10.2 ns | 720.8 ns | 1.42% | 736.9 ± 29.1 ns | 3.95% | 5.32 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/65536` | 9,769.4 ± 1,374.6 ns | 9,231.7 ns | 14.07% | 9,968.8 ± 1,331.7 ns | 13.36% | 6.35 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1048576` | 132.1 ± 0.9 us | 132.0 us | 0.67% | 132.7 ± 1.6 us | 1.22% | 7.39 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_SSE2/16` | 4.226 ± 0.112 ns | 4.191 ns | 2.65% | 4.286 ± 0.202 ns | 4.72% | 3.53 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/64` | 10.20 ± 0.09 ns | 10.14 ns | 0.92% | 10.25 ± 0.19 ns | 1.89% | 5.84 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/256` | 26.60 ± 0.15 ns | 26.62 ns | 0.57% | 26.61 ± 0.15 ns | 0.58% | 8.96 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1024` | 76.94 ± 0.34 ns | 76.74 ns | 0.45% | 76.99 ± 0.36 ns | 0.46% | 12.39 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/4096` | 291.5 ± 1.9 ns | 290.8 ns | 0.65% | 291.5 ± 1.9 ns | 0.65% | 13.09 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/65536` | 4,554.6 ± 21.7 ns | 4,556.9 ns | 0.48% | 4,556.6 ± 21.6 ns | 0.47% | 13.40 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1048576` | 73.53 ± 0.54 us | 73.30 us | 0.73% | 73.55 ± 0.52 us | 0.71% | 13.28 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_AVX2/16` | 4.333 ± 0.030 ns | 4.324 ns | 0.69% | 4.380 ± 0.068 ns | 1.55% | 3.44 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/64` | 9.775 ± 0.058 ns | 9.785 ns | 0.59% | 9.779 ± 0.054 ns | 0.55% | 6.10 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/256` | 20.43 ± 0.20 ns | 20.38 ns | 1.00% | 20.47 ± 0.24 ns | 1.20% | 11.67 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1024` | 44.27 ± 1.10 ns | 43.73 ns | 2.49% | 44.40 ± 1.18 ns | 2.66% | 21.55 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/4096` | 150.0 ± 0.6 ns | 149.6 ns | 0.41% | 150.0 ± 0.6 ns | 0.40% | 25.44 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/65536` | 2,431.4 ± 4.2 ns | 2,430.9 ns | 0.17% | 2,431.6 ± 4.4 ns | 0.18% | 25.10 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1048576` | 41.17 ± 0.42 us | 41.15 us | 1.02% | 41.37 ± 0.82 us | 1.99% | 23.72 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_Scalar/256` | 48.71 ± 0.41 ns | 48.92 ns | 0.85% | 48.76 ± 0.44 ns | 0.91% | 4.90 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/4096` | 520.3 ± 5.1 ns | 521.8 ns | 0.98% | 520.4 ± 5.1 ns | 0.97% | 7.33 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/65536` | 8,154.9 ± 50.1 ns | 8,175.9 ns | 0.61% | 8,155.2 ± 50.2 ns | 0.62% | 7.48 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/1048576` | 132.8 ± 1.1 us | 132.7 us | 0.83% | 132.8 ± 1.1 us | 0.83% | 7.35 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_AVX2/256` | 28.30 ± 0.21 ns | 28.36 ns | 0.74% | 28.38 ± 0.32 ns | 1.14% | 8.42 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/4096` | 157.3 ± 0.8 ns | 157.6 ns | 0.49% | 157.3 ± 0.8 ns | 0.50% | 24.25 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/65536` | 2,436.8 ± 5.0 ns | 2,438.5 ns | 0.21% | 2,437.4 ± 5.6 ns | 0.23% | 25.05 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/1048576` | 41.06 ± 0.08 us | 41.09 us | 0.18% | 41.07 ± 0.08 us | 0.20% | 23.78 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_SipHash24_Scalar/16` | 26.97 ± 0.22 ns | 26.95 ns | 0.82% | 26.98 ± 0.22 ns | 0.80% | 565.74 MiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/64` | 52.71 ± 0.40 ns | 52.72 ns | 0.75% | 52.74 ± 0.41 ns | 0.78% | 1.13 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/256` | 158.1 ± 1.4 ns | 157.7 ns | 0.89% | 158.8 ± 2.9 ns | 1.82% | 1.51 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1024` | 580.2 ± 3.5 ns | 577.8 ns | 0.60% | 580.3 ± 3.4 ns | 0.58% | 1.64 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/4096` | 2,253.0 ± 7.0 ns | 2,251.2 ns | 0.31% | 2,253.4 ± 7.1 ns | 0.31% | 1.69 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/65536` | 35.70 ± 0.12 us | 35.70 us | 0.33% | 35.71 ± 0.12 us | 0.35% | 1.71 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1048576` | 578.8 ± 3.5 us | 579.0 us | 0.61% | 579.0 ± 3.4 us | 0.59% | 1.69 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_HighwayHash64_Portable/16` | 201.0 ± 1.2 ns | 200.6 ns | 0.60% | 201.1 ± 1.4 ns | 0.71% | 75.93 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/64` | 224.6 ± 2.5 ns | 223.6 ns | 1.12% | 225.5 ± 3.8 ns | 1.70% | 271.77 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/256` | 417.0 ± 2.5 ns | 416.2 ns | 0.60% | 417.3 ± 2.5 ns | 0.59% | 585.43 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1024` | 1,189.6 ± 6.8 ns | 1,193.5 ns | 0.58% | 1,190.4 ± 7.3 ns | 0.61% | 820.92 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/4096` | 4,308.6 ± 30.4 ns | 4,298.5 ns | 0.71% | 4,309.8 ± 30.2 ns | 0.70% | 906.66 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/65536` | 65.89 ± 0.18 us | 65.96 us | 0.27% | 65.92 ± 0.15 us | 0.22% | 948.50 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1048576` | 1.089 ± 0.049 ms | 1.071 ms | 4.49% | 1.094 ± 0.059 ms | 5.37% | 919.83 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_SSE41/16` | 23.43 ± 0.23 ns | 23.37 ns | 1.00% | 23.61 ± 0.46 ns | 1.95% | 651.23 MiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/64` | 26.70 ± 0.15 ns | 26.67 ns | 0.56% | 26.71 ± 0.14 ns | 0.52% | 2.23 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/256` | 56.88 ± 0.31 ns | 56.79 ns | 0.55% | 56.89 ± 0.31 ns | 0.54% | 4.19 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1024` | 178.4 ± 2.6 ns | 177.5 ns | 1.46% | 181.5 ± 6.6 ns | 3.65% | 5.35 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/4096` | 655.3 ± 5.3 ns | 654.7 ns | 0.80% | 656.3 ± 5.4 ns | 0.82% | 5.82 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/65536` | 10.21 ± 0.04 us | 10.22 us | 0.35% | 10.22 ± 0.03 us | 0.32% | 5.98 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1048576` | 171.8 ± 9.1 us | 170.2 us | 5.30% | 178.0 ± 12.9 us | 7.22% | 5.70 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_AVX2/16` | 18.66 ± 0.03 ns | 18.65 ns | 0.18% | 18.66 ± 0.04 ns | 0.19% | 817.88 MiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/64` | 20.08 ± 0.39 ns | 19.95 ns | 1.92% | 20.09 ± 0.41 ns | 2.05% | 2.97 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/256` | 40.65 ± 0.35 ns | 40.59 ns | 0.85% | 40.76 ± 0.52 ns | 1.28% | 5.87 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1024` | 124.8 ± 0.6 ns | 125.0 ns | 0.46% | 125.0 ± 0.3 ns | 0.24% | 7.64 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/4096` | 466.7 ± 1.4 ns | 466.7 ns | 0.29% | 466.8 ± 1.5 ns | 0.33% | 8.17 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/65536` | 7,381.9 ± 173.9 ns | 7,296.7 ns | 2.36% | 7,481.3 ± 335.9 ns | 4.49% | 8.27 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1048576` | 118.7 ± 0.9 us | 118.8 us | 0.72% | 118.7 ± 0.9 us | 0.73% | 8.23 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_Portable/256` | 575.5 ± 6.0 ns | 579.0 ns | 1.05% | 575.7 ± 6.1 ns | 1.06% | 424.29 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/4096` | 4,570.3 ± 24.7 ns | 4,580.4 ns | 0.54% | 4,571.4 ± 24.7 ns | 0.54% | 854.72 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/65536` | 67.79 ± 0.33 us | 67.84 us | 0.48% | 67.96 ± 0.47 us | 0.69% | 922.04 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/1048576` | 1.094 ± 0.006 ms | 1.094 ms | 0.51% | 1.094 ± 0.005 ms | 0.49% | 914.24 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_AVX2/256` | 68.16 ± 0.69 ns | 68.15 ns | 1.01% | 68.40 ± 0.95 ns | 1.39% | 3.50 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/4096` | 474.9 ± 4.2 ns | 475.6 ns | 0.89% | 475.1 ± 4.2 ns | 0.89% | 8.03 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/65536` | 7,102.8 ± 149.6 ns | 7,048.2 ns | 2.11% | 7,129.7 ± 179.6 ns | 2.52% | 8.60 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/1048576` | 113.6 ± 0.3 us | 113.6 us | 0.29% | 113.7 ± 0.3 us | 0.27% | 8.59 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_Dispatch/64` | 21.39 ± 0.22 ns | 21.27 ns | 1.02% | 21.41 ± 0.24 ns | 1.13% | 2.79 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/4096` | 463.4 ± 1.7 ns | 463.8 ns | 0.37% | 463.5 ± 1.8 ns | 0.39% | 8.23 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/65536` | 7,175.2 ± 50.9 ns | 7,174.0 ns | 0.71% | 7,216.7 ± 103.3 ns | 1.43% | 8.51 GiB/s | - | runtime_dispatch |
| `BM_HashLib_Arrow_ComputeStringHash/16` | 1.161 ± 0.005 ns | 1.160 ns | 0.47% | 1.162 ± 0.006 ns | 0.48% | 12.83 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/64` | 8.860 ± 0.056 ns | 8.841 ns | 0.63% | 8.864 ± 0.059 ns | 0.67% | 6.73 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/256` | 20.44 ± 0.11 ns | 20.43 ns | 0.54% | 20.48 ± 0.13 ns | 0.63% | 11.66 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1024` | 48.36 ± 1.95 ns | 47.58 ns | 4.04% | 48.42 ± 2.03 ns | 4.20% | 19.74 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/4096` | 156.3 ± 0.9 ns | 155.9 ns | 0.58% | 156.3 ± 0.9 ns | 0.59% | 24.41 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/65536` | 2,525.5 ± 34.6 ns | 2,517.9 ns | 1.37% | 2,541.6 ± 67.6 ns | 2.66% | 24.17 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1048576` | 41.61 ± 0.32 us | 41.55 us | 0.78% | 41.74 ± 0.52 us | 1.25% | 23.47 GiB/s | - | arrow_util_hashing |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/8` | 42.77 ± 0.38 us | 42.87 us | 0.89% | 42.83 ± 0.40 us | 0.93% | 11.42 GiB/s | 1.53 G/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 432.4 ± 2.2 us | 432.8 us | 0.50% | 432.7 ± 2.3 us | 0.53% | 2.26 GiB/s | 151.57 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/24` | 724.9 ± 4.7 us | 725.4 us | 0.64% | 731.3 ± 12.7 us | 1.74% | 2.02 GiB/s | 90.40 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/32` | 744.0 ± 25.3 us | 738.6 us | 3.40% | 753.0 ± 35.2 us | 4.68% | 2.63 GiB/s | 88.17 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/64` | 1.008 ± 0.011 ms | 1.010 ms | 1.08% | 1.020 ± 0.020 ms | 1.98% | 3.88 GiB/s | 65.05 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/512` | 8.077 ± 0.148 ms | 8.013 ms | 1.83% | 8.187 ± 0.263 ms | 3.21% | 3.87 GiB/s | 8.12 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/8` | 43.43 ± 0.79 us | 43.41 us | 1.81% | 43.85 ± 1.34 us | 3.06% | 11.25 GiB/s | 1.51 G/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 205.4 ± 11.1 us | 213.1 us | 5.40% | 216.2 ± 23.9 us | 11.06% | 4.77 GiB/s | 319.88 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/24` | 316.2 ± 4.7 us | 317.1 us | 1.48% | 317.1 ± 5.2 us | 1.65% | 4.63 GiB/s | 207.28 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/32` | 312.2 ± 2.8 us | 312.0 us | 0.89% | 313.0 ± 3.1 us | 0.98% | 6.26 GiB/s | 209.94 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 549.3 ± 10.7 us | 549.9 us | 1.94% | 556.3 ± 17.0 us | 3.05% | 7.11 GiB/s | 119.34 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/512` | 6.559 ± 0.163 ms | 6.485 ms | 2.48% | 6.595 ± 0.183 ms | 2.77% | 4.77 GiB/s | 10.00 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/8` | 70.71 ± 1.94 us | 69.91 us | 2.75% | 70.96 ± 2.28 us | 3.22% | 6.91 GiB/s | 927.41 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/16` | 745.5 ± 6.5 us | 745.4 us | 0.88% | 747.8 ± 7.6 us | 1.01% | 1.31 GiB/s | 87.92 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/24` | 758.6 ± 7.2 us | 755.3 us | 0.95% | 758.9 ± 7.3 us | 0.96% | 1.93 GiB/s | 86.39 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/32` | 752.9 ± 6.0 us | 753.9 us | 0.80% | 753.2 ± 6.2 us | 0.82% | 2.59 GiB/s | 87.05 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/64` | 1.044 ± 0.011 ms | 1.044 ms | 1.01% | 1.049 ± 0.013 ms | 1.26% | 3.74 GiB/s | 62.75 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/512` | 5.928 ± 0.052 ms | 5.899 ms | 0.87% | 5.953 ± 0.093 ms | 1.57% | 5.27 GiB/s | 11.06 M/s | scalar_only |
| `BM_BatchFixed_XXH3_64_Scalar/8` | 179.9 ± 1.3 us | 179.4 us | 0.70% | 180.1 ± 1.3 us | 0.73% | 2.71 GiB/s | 364.24 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/16` | 212.2 ± 9.2 us | 207.6 us | 4.33% | 212.6 ± 9.0 us | 4.21% | 4.61 GiB/s | 309.24 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/24` | 240.9 ± 1.6 us | 241.2 us | 0.66% | 241.3 ± 1.9 us | 0.77% | 6.08 GiB/s | 272.03 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/32` | 208.6 ± 8.0 us | 211.3 us | 3.83% | 211.7 ± 11.4 us | 5.39% | 9.37 GiB/s | 314.52 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/64` | 410.9 ± 3.3 us | 411.2 us | 0.81% | 412.4 ± 5.1 us | 1.23% | 9.51 GiB/s | 159.49 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/512` | 6.026 ± 0.209 ms | 6.026 ms | 3.46% | 6.041 ± 0.220 ms | 3.65% | 5.19 GiB/s | 10.89 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_AVX2/8` | 263.4 ± 7.0 us | 259.3 us | 2.64% | 268.1 ± 13.1 us | 4.87% | 1.85 GiB/s | 248.93 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/16` | 233.7 ± 2.0 us | 233.7 us | 0.84% | 234.7 ± 2.9 us | 1.23% | 4.18 GiB/s | 280.42 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/24` | 424.2 ± 8.7 us | 423.4 us | 2.06% | 430.3 ± 14.0 us | 3.26% | 3.45 GiB/s | 154.55 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/32` | 417.4 ± 5.0 us | 417.7 us | 1.21% | 420.5 ± 7.3 us | 1.74% | 4.68 GiB/s | 157.04 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/64` | 620.5 ± 19.6 us | 611.6 us | 3.16% | 652.6 ± 36.7 us | 5.63% | 6.30 GiB/s | 105.70 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/512` | 3.901 ± 0.161 ms | 3.921 ms | 4.12% | 4.032 ± 0.352 ms | 8.73% | 8.02 GiB/s | 16.82 M/s | XXH_AVX2 |
| `BM_BatchFixed_HighwayHash64_Portable/8` | 13.39 ± 0.11 ms | 13.40 ms | 0.85% | 13.44 ± 0.16 ms | 1.20% | 37.34 MiB/s | 4.89 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/16` | 13.40 ± 0.09 ms | 13.40 ms | 0.65% | 13.43 ± 0.10 ms | 0.75% | 74.65 MiB/s | 4.89 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/24` | 13.65 ± 0.28 ms | 13.63 ms | 2.08% | 13.71 ± 0.39 ms | 2.85% | 109.91 MiB/s | 4.80 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/32` | 12.69 ± 0.36 ms | 12.55 ms | 2.86% | 12.96 ± 0.71 ms | 5.50% | 157.71 MiB/s | 5.17 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/64` | 14.91 ± 0.36 ms | 14.85 ms | 2.44% | 15.00 ± 0.45 ms | 2.99% | 268.44 MiB/s | 4.40 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/512` | 45.31 ± 0.33 ms | 45.37 ms | 0.73% | 45.53 ± 0.58 ms | 1.27% | 706.21 MiB/s | 1.45 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_AVX2/8` | 1.219 ± 0.009 ms | 1.218 ms | 0.75% | 1.220 ± 0.010 ms | 0.79% | 410.18 MiB/s | 53.76 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/16` | 1.235 ± 0.009 ms | 1.242 ms | 0.77% | 1.237 ± 0.011 ms | 0.91% | 809.63 MiB/s | 53.06 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/24` | 1.271 ± 0.015 ms | 1.269 ms | 1.16% | 1.273 ± 0.017 ms | 1.35% | 1.15 GiB/s | 51.58 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/32` | 1.065 ± 0.010 ms | 1.061 ms | 0.91% | 1.074 ± 0.020 ms | 1.83% | 1.83 GiB/s | 61.55 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/64` | 1.334 ± 0.034 ms | 1.313 ms | 2.58% | 1.350 ± 0.055 ms | 4.04% | 2.93 GiB/s | 49.16 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/512` | 6.590 ± 0.363 ms | 6.548 ms | 5.50% | 6.758 ± 0.472 ms | 6.98% | 4.75 GiB/s | 9.97 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/8/32` | 1.403 ± 0.027 ms | 1.400 ms | 1.95% | 1.409 ± 0.030 ms | 2.14% | 890.85 MiB/s | 46.73 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/32/96` | 2.088 ± 0.032 ms | 2.093 ms | 1.53% | 2.102 ± 0.035 ms | 1.67% | 1.87 GiB/s | 31.40 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.704 ± 0.146 ms | 3.770 ms | 3.95% | 3.720 ± 0.147 ms | 3.95% | 2.64 GiB/s | 17.71 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/8/32` | 792.3 ± 13.5 us | 796.8 us | 1.71% | 802.7 ± 20.4 us | 2.54% | 1.54 GiB/s | 82.74 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/32/96` | 1.234 ± 0.024 ms | 1.235 ms | 1.98% | 1.247 ± 0.037 ms | 2.96% | 3.17 GiB/s | 53.15 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/64/256` | 2.500 ± 0.072 ms | 2.488 ms | 2.87% | 2.569 ± 0.122 ms | 4.74% | 3.91 GiB/s | 26.24 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/8/32` | 1.775 ± 0.030 ms | 1.764 ms | 1.71% | 1.801 ± 0.047 ms | 2.58% | 704.14 MiB/s | 36.93 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/32/96` | 2.475 ± 0.074 ms | 2.446 ms | 2.97% | 2.532 ± 0.096 ms | 3.81% | 1.58 GiB/s | 26.50 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/64/256` | 3.539 ± 0.125 ms | 3.513 ms | 3.54% | 3.567 ± 0.164 ms | 4.60% | 2.76 GiB/s | 18.54 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_ComputeStringHash/8/32` | 709.1 ± 5.3 us | 708.4 us | 0.74% | 717.7 ± 13.9 us | 1.94% | 1.72 GiB/s | 92.42 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/32/96` | 1.121 ± 0.016 ms | 1.122 ms | 1.42% | 1.133 ± 0.030 ms | 2.65% | 3.48 GiB/s | 58.46 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/64/256` | 2.395 ± 0.065 ms | 2.426 ms | 2.72% | 2.404 ± 0.064 ms | 2.65% | 4.08 GiB/s | 27.38 M/s | arrow_util |
| `BM_BatchVarLen_XXH3_64_Scalar/8/32` | 625.7 ± 1.9 us | 626.4 us | 0.31% | 627.0 ± 3.0 us | 0.48% | 1.95 GiB/s | 104.73 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/32/96` | 1.087 ± 0.014 ms | 1.086 ms | 1.32% | 1.099 ± 0.021 ms | 1.91% | 3.59 GiB/s | 60.32 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/64/256` | 2.345 ± 0.032 ms | 2.353 ms | 1.37% | 2.354 ± 0.039 ms | 1.67% | 4.16 GiB/s | 27.95 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_AVX2/8/32` | 656.2 ± 3.3 us | 655.0 us | 0.50% | 656.3 ± 3.3 us | 0.51% | 1.86 GiB/s | 99.88 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/32/96` | 1.044 ± 0.017 ms | 1.048 ms | 1.64% | 1.051 ± 0.027 ms | 2.59% | 3.74 GiB/s | 62.77 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/64/256` | 2.166 ± 0.050 ms | 2.161 ms | 2.29% | 2.171 ± 0.056 ms | 2.59% | 4.51 GiB/s | 30.27 M/s | XXH_AVX2 |
| `BM_BatchVarLen_HighwayHash64_Portable/8/32` | 14.14 ± 0.07 ms | 14.16 ms | 0.52% | 14.16 ± 0.08 ms | 0.60% | 88.35 MiB/s | 4.63 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/32/96` | 18.44 ± 0.24 ms | 18.40 ms | 1.32% | 18.50 ± 0.27 ms | 1.47% | 216.79 MiB/s | 3.55 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/64/256` | 25.83 ± 0.22 ms | 25.78 ms | 0.86% | 25.92 ± 0.23 ms | 0.87% | 387.01 MiB/s | 2.54 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_AVX2/8/32` | 1.558 ± 0.018 ms | 1.551 ms | 1.17% | 1.583 ± 0.056 ms | 3.54% | 802.25 MiB/s | 42.08 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/32/96` | 2.158 ± 0.017 ms | 2.158 ms | 0.79% | 2.160 ± 0.017 ms | 0.78% | 1.81 GiB/s | 30.36 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/64/256` | 3.054 ± 0.092 ms | 3.027 ms | 3.01% | 3.057 ± 0.092 ms | 3.01% | 3.20 GiB/s | 21.47 M/s | AVX2 |

### `bench_hash_aggregate` (18 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashAgg_ScalarStdMap/1000/0` | 15.49 ± 0.20 ms | 15.59 ms | 1.30% | 15.58 ± 0.30 ms | 1.95% | - | 64.56 M/s | - |
| `BM_HashAgg_ScalarStdMap/1000/1` | 16.17 ± 0.40 ms | 16.11 ms | 2.46% | 16.23 ± 0.40 ms | 2.46% | - | 61.86 M/s | - |
| `BM_HashAgg_ScalarStdMap/50000/1` | 52.81 ± 1.31 ms | 52.58 ms | 2.47% | 53.20 ± 1.50 ms | 2.83% | - | 18.95 M/s | - |
| `BM_HashAgg_ScalarStdMap/300000/1` | 398.9 ± 16.3 ms | 391.8 ms | 4.08% | 403.9 ± 17.1 ms | 4.22% | - | 2.51 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/0` | 2.602 ± 0.053 ms | 2.599 ms | 2.04% | 2.629 ± 0.074 ms | 2.80% | - | 384.48 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/1` | 16.85 ± 0.33 ms | 16.97 ms | 1.97% | 17.19 ± 0.54 ms | 3.14% | - | 59.37 M/s | - |
| `BM_HashAgg_ClickHouseStyle/50000/1` | 27.93 ± 0.45 ms | 27.89 ms | 1.59% | 28.19 ± 0.63 ms | 2.25% | - | 35.82 M/s | - |
| `BM_HashAgg_ClickHouseStyle/300000/1` | 74.49 ± 7.96 ms | 69.26 ms | 10.68% | 74.76 ± 7.85 ms | 10.51% | - | 13.54 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/0` | 9.057 ± 0.146 ms | 9.040 ms | 1.61% | 9.129 ± 0.194 ms | 2.13% | - | 110.43 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/1` | 9.124 ± 0.058 ms | 9.119 ms | 0.64% | 9.184 ± 0.094 ms | 1.03% | - | 109.60 M/s | - |
| `BM_HashAgg_DorisSwissStyle/50000/1` | 28.48 ± 0.96 ms | 28.49 ms | 3.36% | 30.92 ± 3.83 ms | 12.38% | - | 35.15 M/s | - |
| `BM_HashAgg_DorisSwissStyle/300000/1` | 65.16 ± 2.34 ms | 64.66 ms | 3.59% | 69.30 ± 7.24 ms | 10.45% | - | 15.36 M/s | - |
| `BM_ConditionalSum_Scalar/10` | 2.353 ± 0.031 ms | 2.350 ms | 1.31% | 2.361 ± 0.034 ms | 1.43% | - | 445.66 M/s | - |
| `BM_ConditionalSum_Scalar/50` | 5.707 ± 0.046 ms | 5.728 ms | 0.81% | 5.710 ± 0.045 ms | 0.79% | - | 183.73 M/s | - |
| `BM_ConditionalSum_Scalar/90` | 2.080 ± 0.020 ms | 2.079 ms | 0.96% | 2.081 ± 0.020 ms | 0.94% | - | 504.26 M/s | - |
| `BM_ConditionalSum_SIMD/10` | 260.6 ± 2.1 us | 261.6 us | 0.82% | 260.9 ± 2.2 us | 0.86% | - | 4.02 G/s | - |
| `BM_ConditionalSum_SIMD/50` | 261.4 ± 1.3 us | 261.7 us | 0.50% | 261.9 ± 1.1 us | 0.41% | - | 4.01 G/s | - |
| `BM_ConditionalSum_SIMD/90` | 267.9 ± 2.3 us | 268.4 us | 0.87% | 268.0 ± 2.3 us | 0.87% | - | 3.91 G/s | - |

### `bench_hash_join` (15 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashJoin_ScalarStdMap/1` | 80.63 ± 3.65 ms | 80.52 ms | 4.53% | 81.52 ± 4.08 ms | 5.00% | - | 12.42 M/s | - |
| `BM_HashJoin_ScalarStdMap/20` | 81.06 ± 3.38 ms | 81.88 ms | 4.16% | 81.92 ± 4.60 ms | 5.62% | - | 12.35 M/s | - |
| `BM_HashJoin_ScalarStdMap/100` | 77.73 ± 2.61 ms | 76.55 ms | 3.35% | 77.97 ± 2.78 ms | 3.57% | - | 12.88 M/s | - |
| `BM_HashJoin_Doris_NoBloom/1` | 17.06 ± 0.39 ms | 16.97 ms | 2.30% | 17.12 ± 0.44 ms | 2.59% | - | 58.63 M/s | - |
| `BM_HashJoin_Doris_NoBloom/20` | 21.03 ± 0.99 ms | 20.68 ms | 4.70% | 21.20 ± 1.15 ms | 5.44% | - | 47.64 M/s | - |
| `BM_HashJoin_Doris_NoBloom/100` | 26.43 ± 0.39 ms | 26.32 ms | 1.47% | 26.48 ± 0.39 ms | 1.49% | - | 37.84 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/1` | 6.058 ± 0.124 ms | 5.992 ms | 2.04% | 6.077 ± 0.146 ms | 2.40% | - | 165.12 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/20` | 11.87 ± 0.76 ms | 11.51 ms | 6.43% | 12.10 ± 1.22 ms | 10.04% | - | 84.53 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/100` | 30.41 ± 0.22 ms | 30.48 ms | 0.71% | 30.51 ± 0.27 ms | 0.87% | - | 32.88 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/1` | 11.21 ± 0.20 ms | 11.27 ms | 1.82% | 11.23 ± 0.22 ms | 1.95% | - | 89.26 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/20` | 14.31 ± 0.16 ms | 14.33 ms | 1.12% | 14.33 ± 0.16 ms | 1.12% | - | 69.91 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/100` | 27.25 ± 1.11 ms | 26.90 ms | 4.07% | 27.64 ± 1.45 ms | 5.26% | - | 36.74 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/1` | 8.027 ± 0.161 ms | 8.125 ms | 2.00% | 8.138 ± 0.273 ms | 3.35% | - | 124.62 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/20` | 13.04 ± 1.00 ms | 12.68 ms | 7.64% | 13.20 ± 1.26 ms | 9.52% | - | 77.01 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/100` | 30.50 ± 0.39 ms | 30.45 ms | 1.27% | 30.53 ± 0.42 ms | 1.38% | - | 32.79 M/s | - |

### `bench_agg_filter_bitmap` (258 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_AggNull_SumI64_Scalar/65536/0` | 52.03 ± 1.04 us | 51.71 us | 2.00% | 55.00 ± 4.13 us | 7.50% | 9.39 GiB/s | 1.26 G/s | null=0% |
| `BM_AggNull_SumI64_Scalar/65536/10` | 133.8 ± 1.6 us | 133.4 us | 1.19% | 135.2 ± 2.4 us | 1.77% | 3.65 GiB/s | 489.83 M/s | null=10% |
| `BM_AggNull_SumI64_Scalar/65536/50` | 363.5 ± 6.2 us | 360.7 us | 1.70% | 366.5 ± 8.7 us | 2.37% | 1.34 GiB/s | 180.32 M/s | null=50% |
| `BM_AggNull_SumI64_Scalar/1048576/0` | 902.0 ± 68.6 us | 866.1 us | 7.61% | 919.1 ± 87.4 us | 9.51% | 8.70 GiB/s | 1.17 G/s | null=0% |
| `BM_AggNull_SumI64_Scalar/1048576/10` | 2.347 ± 0.208 ms | 2.260 ms | 8.86% | 2.371 ± 0.238 ms | 10.02% | 3.35 GiB/s | 449.30 M/s | null=10% |
| `BM_AggNull_SumI64_Scalar/1048576/50` | 5.927 ± 0.094 ms | 5.893 ms | 1.59% | 5.968 ± 0.095 ms | 1.59% | 1.32 GiB/s | 176.95 M/s | null=50% |
| `BM_AggNull_SumI64_ClickHouse/65536/0` | 13.95 ± 1.47 us | 13.39 us | 10.50% | 14.16 ± 1.66 us | 11.74% | 35.27 GiB/s | 4.73 G/s | null=0% |
| `BM_AggNull_SumI64_ClickHouse/65536/10` | 13.23 ± 0.06 us | 13.24 us | 0.45% | 13.24 ± 0.06 us | 0.46% | 36.91 GiB/s | 4.95 G/s | null=10% |
| `BM_AggNull_SumI64_ClickHouse/65536/50` | 13.50 ± 0.33 us | 13.54 us | 2.47% | 13.58 ± 0.47 us | 3.48% | 36.19 GiB/s | 4.86 G/s | null=50% |
| `BM_AggNull_SumI64_ClickHouse/1048576/0` | 440.5 ± 12.2 us | 442.2 us | 2.76% | 441.2 ± 12.2 us | 2.75% | 17.75 GiB/s | 2.38 G/s | null=0% |
| `BM_AggNull_SumI64_ClickHouse/1048576/10` | 449.7 ± 9.1 us | 452.6 us | 2.02% | 450.5 ± 7.8 us | 1.74% | 17.38 GiB/s | 2.33 G/s | null=10% |
| `BM_AggNull_SumI64_ClickHouse/1048576/50` | 439.5 ± 9.4 us | 437.4 us | 2.14% | 440.4 ± 9.3 us | 2.10% | 17.78 GiB/s | 2.39 G/s | null=50% |
| `BM_AggNull_SumI64_DorisBitmap/65536/0` | 8,189.4 ± 95.0 ns | 8,175.7 ns | 1.16% | 8,191.9 ± 94.0 ns | 1.15% | 59.63 GiB/s | 8.00 G/s | null=0% |
| `BM_AggNull_SumI64_DorisBitmap/65536/10` | 13.22 ± 0.15 us | 13.22 us | 1.15% | 13.28 ± 0.25 us | 1.89% | 36.95 GiB/s | 4.96 G/s | null=10% |
| `BM_AggNull_SumI64_DorisBitmap/65536/50` | 13.55 ± 0.57 us | 13.34 us | 4.22% | 13.63 ± 0.67 us | 4.95% | 36.09 GiB/s | 4.84 G/s | null=50% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/0` | 386.3 ± 1.6 us | 386.0 us | 0.40% | 386.6 ± 1.6 us | 0.41% | 20.23 GiB/s | 2.71 G/s | null=0% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/10` | 429.0 ± 21.3 us | 417.7 us | 4.96% | 450.2 ± 50.2 us | 11.14% | 18.25 GiB/s | 2.45 G/s | null=10% |
| `BM_AggNull_SumI64_DorisBitmap/1048576/50` | 442.7 ± 3.6 us | 443.5 us | 0.81% | 442.8 ± 3.5 us | 0.79% | 17.65 GiB/s | 2.37 G/s | null=50% |
| `BM_AggNull_SumI64_Arrow/65536/0` | 13.47 ± 0.42 us | 13.31 us | 3.08% | 13.48 ± 0.41 us | 3.03% | 36.28 GiB/s | 4.87 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 189.7 ± 12.2 us | 182.7 us | 6.41% | 190.0 ± 12.0 us | 6.32% | 2.58 GiB/s | 346.56 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 283.8 ± 3.1 us | 284.6 us | 1.11% | 285.4 ± 5.6 us | 1.98% | 1.72 GiB/s | 230.92 M/s | null=50% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 380.4 ± 4.5 us | 378.7 us | 1.17% | 380.8 ± 4.6 us | 1.20% | 20.54 GiB/s | 2.76 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 3.019 ± 0.029 ms | 3.014 ms | 0.95% | 3.025 ± 0.028 ms | 0.94% | 2.59 GiB/s | 347.30 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 4.657 ± 0.055 ms | 4.667 ms | 1.18% | 4.677 ± 0.075 ms | 1.60% | 1.68 GiB/s | 225.21 M/s | null=50% |
| `BM_AggNull_SumF64_Scalar/65536/10` | 142.4 ± 1.0 us | 142.5 us | 0.70% | 143.4 ± 2.3 us | 1.58% | 3.43 GiB/s | 460.38 M/s | null=10% |
| `BM_AggNull_SumF64_Scalar/1048576/0` | 1.657 ± 0.020 ms | 1.657 ms | 1.20% | 1.662 ± 0.028 ms | 1.66% | 4.71 GiB/s | 632.70 M/s | null=0% |
| `BM_AggNull_SumF64_Scalar/1048576/10` | 2.398 ± 0.028 ms | 2.411 ms | 1.17% | 2.426 ± 0.049 ms | 2.03% | 3.26 GiB/s | 437.27 M/s | null=10% |
| `BM_AggNull_SumF64_Scalar/1048576/50` | 6.738 ± 0.033 ms | 6.747 ms | 0.49% | 6.783 ± 0.110 ms | 1.62% | 1.16 GiB/s | 155.62 M/s | null=50% |
| `BM_AggNull_SumF64_ClickHouse/65536/10` | 14.93 ± 0.21 us | 14.89 us | 1.38% | 15.20 ± 0.47 us | 3.07% | 32.70 GiB/s | 4.39 G/s | null=10% |
| `BM_AggNull_SumF64_ClickHouse/1048576/0` | 439.6 ± 8.1 us | 436.6 us | 1.84% | 443.5 ± 10.3 us | 2.33% | 17.78 GiB/s | 2.39 G/s | null=0% |
| `BM_AggNull_SumF64_ClickHouse/1048576/10` | 462.0 ± 26.5 us | 448.7 us | 5.74% | 470.2 ± 24.8 us | 5.27% | 16.95 GiB/s | 2.28 G/s | null=10% |
| `BM_AggNull_SumF64_ClickHouse/1048576/50` | 434.1 ± 4.8 us | 434.5 us | 1.11% | 436.1 ± 6.3 us | 1.44% | 18.00 GiB/s | 2.42 G/s | null=50% |
| `BM_AggNull_SumF64_DorisBitmap/65536/10` | 14.92 ± 0.30 us | 14.98 us | 2.03% | 15.19 ± 0.43 us | 2.82% | 32.73 GiB/s | 4.39 G/s | null=10% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/0` | 394.2 ± 3.3 us | 395.6 us | 0.84% | 397.3 ± 7.2 us | 1.81% | 19.82 GiB/s | 2.66 G/s | null=0% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/10` | 424.6 ± 11.3 us | 430.9 us | 2.67% | 425.1 ± 11.7 us | 2.76% | 18.41 GiB/s | 2.47 G/s | null=10% |
| `BM_AggNull_SumF64_DorisBitmap/1048576/50` | 424.1 ± 1.7 us | 423.6 us | 0.40% | 424.3 ± 2.0 us | 0.47% | 18.42 GiB/s | 2.47 G/s | null=50% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 273.0 ± 6.0 us | 270.3 us | 2.20% | 277.4 ± 9.0 us | 3.25% | 1.79 GiB/s | 240.17 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 593.6 ± 5.6 us | 595.6 us | 0.94% | 595.5 ± 8.1 us | 1.36% | 13.16 GiB/s | 1.77 G/s | null=0% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 4.423 ± 0.059 ms | 4.399 ms | 1.33% | 4.438 ± 0.083 ms | 1.86% | 1.77 GiB/s | 237.12 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.884 ± 0.056 ms | 6.870 ms | 0.82% | 6.885 ± 0.057 ms | 0.83% | 1.13 GiB/s | 152.33 M/s | null=50% |
| `BM_AggNull_MinMaxI64_Scalar/65536/10` | 139.2 ± 0.5 us | 139.2 us | 0.39% | 140.0 ± 1.9 us | 1.32% | 3.51 GiB/s | 470.88 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/0` | 1.256 ± 0.015 ms | 1.253 ms | 1.19% | 1.256 ± 0.015 ms | 1.17% | 6.22 GiB/s | 835.25 M/s | null=0% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/10` | 2.384 ± 0.091 ms | 2.344 ms | 3.80% | 2.408 ± 0.126 ms | 5.21% | 3.28 GiB/s | 440.40 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Scalar/1048576/50` | 5.994 ± 0.060 ms | 5.972 ms | 1.00% | 6.032 ± 0.103 ms | 1.70% | 1.30 GiB/s | 174.96 M/s | null=50% |
| `BM_AggNull_MinMaxI64_ClickHouse/65536/10` | 47.04 ± 0.20 us | 47.03 us | 0.43% | 47.21 ± 0.35 us | 0.73% | 10.38 GiB/s | 1.39 G/s | null=10% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/0` | 792.6 ± 8.2 us | 793.5 us | 1.03% | 792.8 ± 8.2 us | 1.04% | 9.86 GiB/s | 1.32 G/s | null=0% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/10` | 804.4 ± 5.5 us | 804.5 us | 0.69% | 807.2 ± 5.1 us | 0.63% | 9.71 GiB/s | 1.30 G/s | null=10% |
| `BM_AggNull_MinMaxI64_ClickHouse/1048576/50` | 812.8 ± 8.6 us | 810.5 us | 1.06% | 818.2 ± 17.1 us | 2.09% | 9.61 GiB/s | 1.29 G/s | null=50% |
| `BM_AggNull_MinMaxI64_DorisBitmap/65536/10` | 46.44 ± 0.80 us | 46.49 us | 1.73% | 46.92 ± 1.39 us | 2.95% | 10.52 GiB/s | 1.41 G/s | null=10% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/0` | 491.6 ± 15.2 us | 486.6 us | 3.08% | 493.5 ± 16.5 us | 3.35% | 15.90 GiB/s | 2.13 G/s | null=0% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/10` | 815.2 ± 20.7 us | 815.2 us | 2.53% | 828.3 ± 38.2 us | 4.62% | 9.59 GiB/s | 1.29 G/s | null=10% |
| `BM_AggNull_MinMaxI64_DorisBitmap/1048576/50` | 802.4 ± 8.2 us | 798.4 us | 1.02% | 802.7 ± 8.2 us | 1.03% | 9.74 GiB/s | 1.31 G/s | null=50% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 372.5 ± 6.5 us | 369.9 us | 1.75% | 375.0 ± 9.1 us | 2.42% | 1.31 GiB/s | 176.00 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 577.3 ± 3.2 us | 577.2 us | 0.56% | 579.2 ± 4.1 us | 0.71% | 13.53 GiB/s | 1.82 G/s | null=0% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 5.979 ± 0.025 ms | 5.988 ms | 0.42% | 6.076 ± 0.142 ms | 2.33% | 1.31 GiB/s | 175.38 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 10.80 ± 0.12 ms | 10.73 ms | 1.11% | 10.83 ± 0.14 ms | 1.32% | 740.80 MiB/s | 97.10 M/s | null=50% |
| `BM_AggNull_MinMaxF64_Scalar/65536/10` | 127.4 ± 0.5 us | 127.2 us | 0.38% | 129.0 ± 3.7 us | 2.89% | 3.83 GiB/s | 514.46 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/0` | 1.668 ± 0.023 ms | 1.679 ms | 1.40% | 1.668 ± 0.024 ms | 1.42% | 4.69 GiB/s | 628.88 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/10` | 2.179 ± 0.018 ms | 2.173 ms | 0.81% | 2.187 ± 0.032 ms | 1.47% | 3.58 GiB/s | 481.14 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Scalar/1048576/50` | 5.817 ± 0.050 ms | 5.828 ms | 0.85% | 5.850 ± 0.106 ms | 1.80% | 1.34 GiB/s | 180.28 M/s | null=50% |
| `BM_AggNull_MinMaxF64_ClickHouse/65536/10` | 30.76 ± 0.31 us | 30.71 us | 1.01% | 30.81 ± 0.39 us | 1.26% | 15.88 GiB/s | 2.13 G/s | null=10% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/0` | 556.8 ± 14.1 us | 555.4 us | 2.53% | 557.1 ± 14.3 us | 2.56% | 14.04 GiB/s | 1.88 G/s | null=0% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/10` | 561.6 ± 3.9 us | 562.4 us | 0.70% | 561.7 ± 4.0 us | 0.72% | 13.91 GiB/s | 1.87 G/s | null=10% |
| `BM_AggNull_MinMaxF64_ClickHouse/1048576/50` | 566.4 ± 11.2 us | 562.1 us | 1.98% | 569.2 ± 16.8 us | 2.95% | 13.80 GiB/s | 1.85 G/s | null=50% |
| `BM_AggNull_MinMaxF64_DorisBitmap/65536/10` | 30.02 ± 0.14 us | 30.02 us | 0.48% | 30.04 ± 0.16 us | 0.54% | 16.27 GiB/s | 2.18 G/s | null=10% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/0` | 399.0 ± 1.2 us | 398.5 us | 0.30% | 399.7 ± 2.0 us | 0.51% | 19.58 GiB/s | 2.63 G/s | null=0% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/10` | 548.8 ± 3.6 us | 550.3 us | 0.65% | 549.6 ± 3.9 us | 0.71% | 14.23 GiB/s | 1.91 G/s | null=10% |
| `BM_AggNull_MinMaxF64_DorisBitmap/1048576/50` | 563.4 ± 8.5 us | 564.4 us | 1.51% | 563.8 ± 8.7 us | 1.55% | 13.87 GiB/s | 1.86 G/s | null=50% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 539.5 ± 4.5 us | 539.3 us | 0.84% | 540.4 ± 5.7 us | 1.05% | 926.79 MiB/s | 121.48 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.789 ± 0.064 ms | 6.788 ms | 0.95% | 6.909 ± 0.170 ms | 2.45% | 1.15 GiB/s | 154.46 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.704 ± 0.070 ms | 8.709 ms | 0.80% | 8.742 ± 0.100 ms | 1.14% | 919.19 MiB/s | 120.48 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.38 ± 0.12 ms | 11.34 ms | 1.08% | 11.56 ± 0.28 ms | 2.44% | 703.07 MiB/s | 92.15 M/s | null=50% |
| `BM_AggNull_Count_Scalar/65536/10` | 33.94 ± 0.39 us | 33.97 us | 1.14% | 33.99 ± 0.37 us | 1.10% | - | 1.93 G/s | null=10% |
| `BM_AggNull_Count_Scalar/1048576/0` | 555.3 ± 5.0 us | 555.0 us | 0.91% | 558.5 ± 9.6 us | 1.71% | - | 1.89 G/s | null=0% |
| `BM_AggNull_Count_Scalar/1048576/10` | 553.4 ± 2.7 us | 554.1 us | 0.49% | 554.7 ± 3.4 us | 0.61% | - | 1.89 G/s | null=10% |
| `BM_AggNull_Count_Scalar/1048576/50` | 550.6 ± 1.4 us | 550.6 us | 0.26% | 552.6 ± 2.4 us | 0.43% | - | 1.90 G/s | null=50% |
| `BM_AggNull_Count_ClickHouse/65536/10` | 1,210.0 ± 10.0 ns | 1,212.6 ns | 0.82% | 1,212.1 ± 11.1 ns | 0.91% | - | 54.17 G/s | null=10% |
| `BM_AggNull_Count_ClickHouse/1048576/0` | 24.71 ± 0.17 us | 24.69 us | 0.68% | 24.73 ± 0.17 us | 0.67% | - | 42.43 G/s | null=0% |
| `BM_AggNull_Count_ClickHouse/1048576/10` | 23.71 ± 0.37 us | 23.55 us | 1.57% | 23.72 ± 0.37 us | 1.57% | - | 44.24 G/s | null=10% |
| `BM_AggNull_Count_ClickHouse/1048576/50` | 24.09 ± 0.20 us | 24.03 us | 0.84% | 24.20 ± 0.37 us | 1.51% | - | 43.54 G/s | null=50% |
| `BM_AggNull_Count_DorisBitmap/65536/10` | 253.4 ± 1.0 ns | 253.8 ns | 0.41% | 253.8 ± 1.4 ns | 0.54% | - | 258.67 G/s | null=10% |
| `BM_AggNull_Count_DorisBitmap/1048576/0` | 4,309.6 ± 15.9 ns | 4,311.4 ns | 0.37% | 4,309.8 ± 15.9 ns | 0.37% | - | 243.31 G/s | null=0% |
| `BM_AggNull_Count_DorisBitmap/1048576/10` | 4,342.0 ± 21.8 ns | 4,342.9 ns | 0.50% | 4,343.0 ± 22.7 ns | 0.52% | - | 241.50 G/s | null=10% |
| `BM_AggNull_Count_DorisBitmap/1048576/50` | 4,307.2 ± 56.8 ns | 4,329.7 ns | 1.32% | 4,313.4 ± 61.9 ns | 1.44% | - | 243.48 G/s | null=50% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,520.3 ± 52.7 ns | 2,521.0 ns | 2.09% | 2,531.9 ± 67.9 ns | 2.68% | - | 26.01 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,052.3 ± 20.9 ns | 2,049.3 ns | 1.02% | 2,053.4 ± 21.8 ns | 1.06% | - | 510.97 G/s | null=0% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,701.6 ± 16.6 ns | 8,705.8 ns | 0.19% | 8,707.0 ± 20.6 ns | 0.24% | - | 120.50 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,688.2 ± 134.5 ns | 8,725.4 ns | 1.55% | 8,699.3 ± 133.1 ns | 1.53% | - | 120.71 G/s | null=50% |
| `BM_AggNull_AvgI64_Scalar/1048576/0` | 852.7 ± 9.8 us | 854.3 us | 1.15% | 854.0 ± 9.3 us | 1.09% | 9.16 GiB/s | 1.23 G/s | null=0% |
| `BM_AggNull_AvgI64_Scalar/1048576/10` | 2.245 ± 0.038 ms | 2.257 ms | 1.68% | 2.253 ± 0.042 ms | 1.86% | 3.48 GiB/s | 467.10 M/s | null=10% |
| `BM_AggNull_AvgI64_Scalar/1048576/50` | 5.819 ± 0.037 ms | 5.795 ms | 0.64% | 5.823 ± 0.037 ms | 0.64% | 1.34 GiB/s | 180.19 M/s | null=50% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/0` | 417.3 ± 3.7 us | 416.4 us | 0.89% | 418.2 ± 3.9 us | 0.93% | 18.72 GiB/s | 2.51 G/s | null=0% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/10` | 425.8 ± 6.3 us | 426.4 us | 1.48% | 427.3 ± 7.0 us | 1.64% | 18.35 GiB/s | 2.46 G/s | null=10% |
| `BM_AggNull_AvgI64_ClickHouse/1048576/50` | 430.9 ± 7.7 us | 428.9 us | 1.78% | 434.2 ± 9.1 us | 2.11% | 18.13 GiB/s | 2.43 G/s | null=50% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/0` | 389.0 ± 8.2 us | 392.2 us | 2.10% | 392.9 ± 12.2 us | 3.09% | 20.09 GiB/s | 2.70 G/s | null=0% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/10` | 396.9 ± 15.3 us | 389.7 us | 3.86% | 399.2 ± 19.4 us | 4.85% | 19.71 GiB/s | 2.65 G/s | null=10% |
| `BM_AggNull_AvgI64_DorisBitmap/1048576/50` | 392.3 ± 9.6 us | 390.9 us | 2.45% | 393.4 ± 10.1 us | 2.56% | 19.93 GiB/s | 2.67 G/s | null=50% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.097 ± 0.242 ms | 0.972 ms | 22.04% | 1.099 ± 0.242 ms | 21.99% | 7.39 GiB/s | 992.05 M/s | null=0% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 6.343 ± 0.189 ms | 6.251 ms | 2.98% | 6.422 ± 0.159 ms | 2.48% | 1.23 GiB/s | 165.43 M/s | null=10% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 11.13 ± 0.18 ms | 11.09 ms | 1.59% | 11.63 ± 0.59 ms | 5.08% | 718.98 MiB/s | 94.24 M/s | null=50% |
| `BM_AggNull_AvgF64_Scalar/1048576/0` | 2.419 ± 0.087 ms | 2.454 ms | 3.59% | 2.425 ± 0.086 ms | 3.53% | 3.23 GiB/s | 433.90 M/s | null=0% |
| `BM_AggNull_AvgF64_Scalar/1048576/10` | 3.754 ± 0.137 ms | 3.785 ms | 3.65% | 3.778 ± 0.125 ms | 3.31% | 2.08 GiB/s | 279.65 M/s | null=10% |
| `BM_AggNull_AvgF64_Scalar/1048576/50` | 10.13 ± 0.29 ms | 10.10 ms | 2.90% | 10.17 ± 0.30 ms | 2.99% | 790.25 MiB/s | 103.58 M/s | null=50% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/0` | 669.1 ± 10.5 us | 669.4 us | 1.57% | 691.6 ± 26.2 us | 3.78% | 11.68 GiB/s | 1.57 G/s | null=0% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/10` | 685.8 ± 59.2 us | 703.2 us | 8.64% | 690.5 ± 62.9 us | 9.11% | 11.46 GiB/s | 1.54 G/s | null=10% |
| `BM_AggNull_AvgF64_ClickHouse/1048576/50` | 673.2 ± 21.9 us | 666.4 us | 3.26% | 678.3 ± 25.6 us | 3.78% | 11.62 GiB/s | 1.56 G/s | null=50% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/0` | 537.7 ± 114.1 us | 593.4 us | 21.22% | 543.6 ± 112.1 us | 20.63% | 15.11 GiB/s | 2.03 G/s | null=0% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/10` | 418.1 ± 5.1 us | 421.4 us | 1.21% | 424.3 ± 8.2 us | 1.94% | 18.69 GiB/s | 2.51 G/s | null=10% |
| `BM_AggNull_AvgF64_DorisBitmap/1048576/50` | 407.3 ± 4.5 us | 409.0 us | 1.11% | 410.8 ± 7.3 us | 1.78% | 19.18 GiB/s | 2.57 G/s | null=50% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 596.3 ± 6.3 us | 593.5 us | 1.06% | 598.3 ± 5.6 us | 0.94% | 13.10 GiB/s | 1.76 G/s | null=0% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 4.423 ± 0.040 ms | 4.417 ms | 0.89% | 4.455 ± 0.100 ms | 2.24% | 1.77 GiB/s | 237.10 M/s | null=10% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 6.892 ± 0.087 ms | 6.926 ms | 1.26% | 6.894 ± 0.085 ms | 1.24% | 1.13 GiB/s | 152.15 M/s | null=50% |
| `BM_FilterPredI32_Scalar/65536/10` | 137.6 ± 1.6 us | 137.3 us | 1.14% | 137.7 ± 1.6 us | 1.14% | 1.77 GiB/s | 476.30 M/s | sel=10% |
| `BM_FilterPredI32_Scalar/65536/50` | 351.6 ± 6.1 us | 350.5 us | 1.72% | 367.6 ± 39.7 us | 10.79% | 711.14 MiB/s | 186.42 M/s | sel=50% |
| `BM_FilterPredI32_Scalar/1048576/1` | 1.024 ± 0.017 ms | 1.026 ms | 1.65% | 1.029 ± 0.018 ms | 1.76% | 3.81 GiB/s | 1.02 G/s | sel=1% |
| `BM_FilterPredI32_Scalar/1048576/10` | 2.300 ± 0.065 ms | 2.290 ms | 2.83% | 2.305 ± 0.066 ms | 2.87% | 1.70 GiB/s | 456.21 M/s | sel=10% |
| `BM_FilterPredI32_Scalar/1048576/50` | 5.749 ± 0.065 ms | 5.745 ms | 1.13% | 5.764 ± 0.062 ms | 1.07% | 695.90 MiB/s | 182.43 M/s | sel=50% |
| `BM_FilterPredI32_Scalar/1048576/90` | 2.070 ± 0.022 ms | 2.076 ms | 1.07% | 2.074 ± 0.027 ms | 1.29% | 1.89 GiB/s | 506.64 M/s | sel=90% |
| `BM_FilterPredI32_ClickHouse/65536/10` | 13.99 ± 0.15 us | 13.93 us | 1.09% | 14.00 ± 0.17 us | 1.20% | 17.46 GiB/s | 4.69 G/s | sel=10% |
| `BM_FilterPredI32_ClickHouse/65536/50` | 50.75 ± 0.38 us | 50.86 us | 0.74% | 50.79 ± 0.41 us | 0.81% | 4.81 GiB/s | 1.29 G/s | sel=50% |
| `BM_FilterPredI32_ClickHouse/1048576/1` | 188.8 ± 2.2 us | 188.6 us | 1.19% | 189.0 ± 2.3 us | 1.20% | 20.69 GiB/s | 5.55 G/s | sel=1% |
| `BM_FilterPredI32_ClickHouse/1048576/10` | 384.7 ± 2.4 us | 385.9 us | 0.61% | 385.0 ± 2.4 us | 0.63% | 10.15 GiB/s | 2.73 G/s | sel=10% |
| `BM_FilterPredI32_ClickHouse/1048576/50` | 873.3 ± 4.9 us | 874.7 us | 0.56% | 873.8 ± 4.9 us | 0.56% | 4.47 GiB/s | 1.20 G/s | sel=50% |
| `BM_FilterPredI32_ClickHouse/1048576/90` | 1.323 ± 0.023 ms | 1.327 ms | 1.74% | 1.324 ± 0.023 ms | 1.71% | 2.95 GiB/s | 792.61 M/s | sel=90% |
| `BM_FilterPredI32_DorisLUT/65536/10` | 13.93 ± 0.13 us | 13.91 us | 0.92% | 13.95 ± 0.13 us | 0.96% | 17.52 GiB/s | 4.70 G/s | sel=10% |
| `BM_FilterPredI32_DorisLUT/65536/50` | 14.09 ± 0.08 us | 14.10 us | 0.55% | 14.11 ± 0.08 us | 0.54% | 17.32 GiB/s | 4.65 G/s | sel=50% |
| `BM_FilterPredI32_DorisLUT/1048576/1` | 226.2 ± 1.6 us | 226.5 us | 0.69% | 226.3 ± 1.5 us | 0.67% | 17.27 GiB/s | 4.64 G/s | sel=1% |
| `BM_FilterPredI32_DorisLUT/1048576/10` | 270.8 ± 12.8 us | 264.5 us | 4.73% | 272.9 ± 17.1 us | 6.28% | 14.45 GiB/s | 3.88 G/s | sel=10% |
| `BM_FilterPredI32_DorisLUT/1048576/50` | 331.2 ± 5.3 us | 329.2 us | 1.59% | 334.1 ± 9.9 us | 2.95% | 11.80 GiB/s | 3.17 G/s | sel=50% |
| `BM_FilterPredI32_DorisLUT/1048576/90` | 400.6 ± 2.4 us | 400.3 us | 0.59% | 401.1 ± 2.6 us | 0.65% | 9.75 GiB/s | 2.62 G/s | sel=90% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/1` | 280.2 ± 6.1 us | 278.3 us | 2.18% | 281.3 ± 7.3 us | 2.58% | 13.95 GiB/s | 3.74 G/s | fused_gt sel=1% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/10` | 279.5 ± 4.2 us | 277.5 us | 1.51% | 280.3 ± 4.8 us | 1.71% | 13.98 GiB/s | 3.75 G/s | fused_gt sel=10% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/50` | 316.3 ± 2.0 us | 316.8 us | 0.62% | 317.6 ± 2.1 us | 0.65% | 12.35 GiB/s | 3.31 G/s | fused_gt sel=50% |
| `BM_FilterPredI32_FusedDorisLUT/1048576/90` | 384.7 ± 6.2 us | 382.7 us | 1.60% | 388.4 ± 12.2 us | 3.15% | 10.16 GiB/s | 2.73 G/s | fused_gt sel=90% |
| `BM_FilterPredI32_Arrow/65536/10` | 77.84 ± 0.80 us | 77.58 us | 1.02% | 78.28 ± 1.63 us | 2.09% | 3.14 GiB/s | 842.01 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/65536/50` | 273.6 ± 16.0 us | 267.8 us | 5.86% | 274.8 ± 18.5 us | 6.73% | 916.22 MiB/s | 240.18 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/1` | 266.1 ± 2.7 us | 267.6 us | 1.00% | 266.4 ± 2.6 us | 0.98% | 14.68 GiB/s | 3.94 G/s | sel=1% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.282 ± 0.010 ms | 1.276 ms | 0.75% | 1.283 ± 0.010 ms | 0.79% | 3.05 GiB/s | 818.13 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.430 ± 0.015 ms | 4.429 ms | 0.33% | 4.439 ± 0.016 ms | 0.35% | 902.97 MiB/s | 236.71 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.137 ± 0.039 ms | 2.138 ms | 1.82% | 2.146 ± 0.046 ms | 2.14% | 1.83 GiB/s | 490.70 M/s | sel=90% |
| `BM_TakeGatherI32_Scalar/65536/0` | 41.82 ± 0.52 us | 41.75 us | 1.25% | 41.87 ± 0.55 us | 1.31% | 17.52 GiB/s | 1.57 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Scalar/65536/1` | 44.22 ± 0.34 us | 44.18 us | 0.76% | 44.25 ± 0.33 us | 0.75% | 16.56 GiB/s | 1.48 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Scalar/65536/2` | 59.10 ± 0.31 us | 59.26 us | 0.52% | 59.20 ± 0.36 us | 0.62% | 12.39 GiB/s | 1.11 G/s | L2_L3_random |
| `BM_TakeGatherI32_Scalar/4194304/0` | 39.87 ± 0.30 us | 39.96 us | 0.75% | 39.89 ± 0.29 us | 0.74% | 18.37 GiB/s | 1.64 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Scalar/4194304/1` | 56.04 ± 0.32 us | 56.22 us | 0.57% | 56.08 ± 0.32 us | 0.57% | 13.07 GiB/s | 1.17 G/s | DRAM_clustered |
| `BM_TakeGatherI32_Scalar/4194304/2` | 608.1 ± 6.5 us | 606.1 us | 1.07% | 608.5 ± 6.3 us | 1.04% | 1.20 GiB/s | 107.78 M/s | DRAM_random |
| `BM_TakeGatherI32_Prefetch/65536/0` | 64.61 ± 0.39 us | 64.46 us | 0.61% | 64.66 ± 0.40 us | 0.62% | 11.34 GiB/s | 1.01 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Prefetch/65536/1` | 64.94 ± 0.67 us | 64.92 us | 1.03% | 64.99 ± 0.67 us | 1.03% | 11.28 GiB/s | 1.01 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Prefetch/65536/2` | 68.68 ± 0.31 us | 68.83 us | 0.46% | 68.71 ± 0.31 us | 0.46% | 10.67 GiB/s | 954.30 M/s | L2_L3_random |
| `BM_TakeGatherI32_Prefetch/4194304/0` | 64.75 ± 0.42 us | 64.65 us | 0.65% | 64.79 ± 0.41 us | 0.63% | 11.31 GiB/s | 1.01 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Prefetch/4194304/1` | 71.35 ± 0.52 us | 71.60 us | 0.73% | 71.42 ± 0.54 us | 0.75% | 10.27 GiB/s | 918.61 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Prefetch/4194304/2` | 598.8 ± 5.6 us | 599.7 us | 0.94% | 599.7 ± 6.2 us | 1.04% | 1.22 GiB/s | 109.45 M/s | DRAM_random |
| `BM_TakeGatherI32_GatherSIMD/65536/0` | 96.97 ± 2.01 us | 96.92 us | 2.07% | 97.01 ± 1.99 us | 2.05% | 7.56 GiB/s | 676.09 M/s | L2_L3_sequential |
| `BM_TakeGatherI32_GatherSIMD/65536/1` | 96.51 ± 0.58 us | 96.47 us | 0.60% | 96.56 ± 0.58 us | 0.60% | 7.59 GiB/s | 679.11 M/s | L2_L3_clustered |
| `BM_TakeGatherI32_GatherSIMD/65536/2` | 97.87 ± 1.11 us | 98.07 us | 1.13% | 97.95 ± 1.13 us | 1.15% | 7.48 GiB/s | 669.69 M/s | L2_L3_random |
| `BM_TakeGatherI32_GatherSIMD/4194304/0` | 96.32 ± 2.18 us | 95.08 us | 2.26% | 96.95 ± 2.98 us | 3.08% | 7.61 GiB/s | 680.66 M/s | DRAM_sequential |
| `BM_TakeGatherI32_GatherSIMD/4194304/1` | 98.54 ± 0.97 us | 98.98 us | 0.99% | 98.58 ± 0.94 us | 0.95% | 7.43 GiB/s | 665.15 M/s | DRAM_clustered |
| `BM_TakeGatherI32_GatherSIMD/4194304/2` | 647.2 ± 6.8 us | 649.4 us | 1.05% | 647.5 ± 6.7 us | 1.03% | 1.13 GiB/s | 101.27 M/s | DRAM_random |
| `BM_TakeGatherI32_Arrow/65536/0` | 56.37 ± 0.55 us | 56.38 us | 0.98% | 56.56 ± 0.87 us | 1.54% | 12.99 GiB/s | 1.16 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Arrow/65536/1` | 55.79 ± 0.41 us | 55.82 us | 0.74% | 55.83 ± 0.41 us | 0.74% | 13.13 GiB/s | 1.17 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Arrow/65536/2` | 61.79 ± 0.76 us | 61.48 us | 1.23% | 61.82 ± 0.74 us | 1.20% | 11.86 GiB/s | 1.06 G/s | L2_L3_random |
| `BM_TakeGatherI32_Arrow/4194304/0` | 56.73 ± 1.00 us | 57.18 us | 1.77% | 56.77 ± 0.99 us | 1.74% | 12.91 GiB/s | 1.16 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Arrow/4194304/1` | 73.11 ± 0.63 us | 72.99 us | 0.87% | 73.18 ± 0.66 us | 0.90% | 10.02 GiB/s | 896.40 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Arrow/4194304/2` | 489.6 ± 4.9 us | 491.9 us | 1.01% | 490.0 ± 5.0 us | 1.01% | 1.50 GiB/s | 133.87 M/s | DRAM_random |
| `BM_TakeGatherI64_Scalar/65536/0` | 57.92 ± 1.38 us | 57.56 us | 2.38% | 57.94 ± 1.39 us | 2.40% | 21.09 GiB/s | 1.13 G/s | L2_L3_sequential |
| `BM_TakeGatherI64_Scalar/65536/1` | 56.59 ± 0.70 us | 56.23 us | 1.24% | 56.62 ± 0.72 us | 1.27% | 21.58 GiB/s | 1.16 G/s | L2_L3_clustered |
| `BM_TakeGatherI64_Scalar/65536/2` | 74.84 ± 0.77 us | 74.99 us | 1.03% | 74.97 ± 0.94 us | 1.25% | 16.31 GiB/s | 875.74 M/s | L2_L3_random |
| `BM_TakeGatherI64_Scalar/4194304/0` | 49.68 ± 1.05 us | 49.66 us | 2.12% | 49.81 ± 1.24 us | 2.49% | 24.58 GiB/s | 1.32 G/s | DRAM_sequential |
| `BM_TakeGatherI64_Scalar/4194304/1` | 101.2 ± 1.9 us | 101.8 us | 1.89% | 101.4 ± 2.1 us | 2.03% | 12.07 GiB/s | 647.80 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Scalar/4194304/2` | 823.3 ± 13.0 us | 821.8 us | 1.58% | 828.4 ± 21.8 us | 2.63% | 1.48 GiB/s | 79.62 M/s | DRAM_random |
| `BM_TakeGatherI64_Prefetch/65536/0` | 67.10 ± 0.42 us | 67.08 us | 0.63% | 67.41 ± 0.61 us | 0.90% | 18.19 GiB/s | 976.66 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_Prefetch/65536/1` | 68.00 ± 0.26 us | 67.99 us | 0.38% | 68.26 ± 0.59 us | 0.87% | 17.95 GiB/s | 963.71 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Prefetch/65536/2` | 84.88 ± 0.19 us | 84.92 us | 0.23% | 84.93 ± 0.19 us | 0.23% | 14.38 GiB/s | 772.12 M/s | L2_L3_random |
| `BM_TakeGatherI64_Prefetch/4194304/0` | 65.43 ± 1.24 us | 65.66 us | 1.90% | 65.47 ± 1.23 us | 1.88% | 18.66 GiB/s | 1.00 G/s | DRAM_sequential |
| `BM_TakeGatherI64_Prefetch/4194304/1` | 104.6 ± 0.6 us | 104.6 us | 0.56% | 104.7 ± 0.6 us | 0.58% | 11.67 GiB/s | 626.63 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Prefetch/4194304/2` | 790.8 ± 8.8 us | 788.8 us | 1.12% | 791.5 ± 9.3 us | 1.18% | 1.54 GiB/s | 82.88 M/s | DRAM_random |
| `BM_TakeGatherI64_GatherSIMD/65536/0` | 195.0 ± 0.7 us | 195.3 us | 0.34% | 195.3 ± 0.6 us | 0.33% | 6.26 GiB/s | 336.08 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_GatherSIMD/65536/1` | 194.7 ± 0.3 us | 194.6 us | 0.18% | 194.7 ± 0.4 us | 0.20% | 6.27 GiB/s | 336.66 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_GatherSIMD/65536/2` | 198.3 ± 2.1 us | 198.4 us | 1.04% | 198.7 ± 2.4 us | 1.20% | 6.16 GiB/s | 330.50 M/s | L2_L3_random |
| `BM_TakeGatherI64_GatherSIMD/4194304/0` | 194.1 ± 1.8 us | 194.5 us | 0.92% | 195.0 ± 2.8 us | 1.46% | 6.29 GiB/s | 337.62 M/s | DRAM_sequential |
| `BM_TakeGatherI64_GatherSIMD/4194304/1` | 206.1 ± 3.1 us | 204.6 us | 1.51% | 206.5 ± 3.7 us | 1.77% | 5.92 GiB/s | 318.04 M/s | DRAM_clustered |
| `BM_TakeGatherI64_GatherSIMD/4194304/2` | 863.8 ± 6.9 us | 864.1 us | 0.79% | 865.4 ± 7.2 us | 0.83% | 1.41 GiB/s | 75.87 M/s | DRAM_random |
| `BM_TakeGatherI64_Arrow/65536/0` | 67.34 ± 0.70 us | 67.64 us | 1.05% | 67.38 ± 0.71 us | 1.05% | 18.13 GiB/s | 973.33 M/s | L2_L3_sequential |
| `BM_TakeGatherI64_Arrow/65536/1` | 66.84 ± 2.10 us | 66.25 us | 3.14% | 67.01 ± 2.13 us | 3.19% | 18.28 GiB/s | 981.26 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Arrow/65536/2` | 86.63 ± 0.26 us | 86.66 us | 0.30% | 86.68 ± 0.29 us | 0.33% | 14.09 GiB/s | 756.55 M/s | L2_L3_random |
| `BM_TakeGatherI64_Arrow/4194304/0` | 64.47 ± 2.16 us | 64.55 us | 3.35% | 64.51 ± 2.16 us | 3.35% | 18.95 GiB/s | 1.02 G/s | DRAM_sequential |
| `BM_TakeGatherI64_Arrow/4194304/1` | 111.2 ± 4.2 us | 112.5 us | 3.78% | 111.3 ± 4.2 us | 3.76% | 10.99 GiB/s | 589.99 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Arrow/4194304/2` | 615.4 ± 3.9 us | 614.2 us | 0.63% | 616.2 ± 3.7 us | 0.60% | 1.98 GiB/s | 106.50 M/s | DRAM_random |
| `BM_SelVec_Scalar/1` | 1.467 ± 0.016 ms | 1.464 ms | 1.06% | 1.486 ± 0.020 ms | 1.35% | 681.81 MiB/s | 714.93 M/s | sel=1% |
| `BM_SelVec_Scalar/10` | 2.308 ± 0.021 ms | 2.306 ms | 0.93% | 2.339 ± 0.040 ms | 1.72% | 433.23 MiB/s | 454.27 M/s | sel=10% |
| `BM_SelVec_Scalar/50` | 5.700 ± 0.066 ms | 5.694 ms | 1.17% | 5.770 ± 0.119 ms | 2.06% | 175.46 MiB/s | 183.99 M/s | sel=50% |
| `BM_SelVec_Scalar/90` | 2.037 ± 0.028 ms | 2.046 ms | 1.35% | 2.043 ± 0.031 ms | 1.53% | 491.05 MiB/s | 514.90 M/s | sel=90% |
| `BM_SelVec_DorisLUT/1` | 195.3 ± 6.9 us | 192.0 us | 3.53% | 196.5 ± 9.1 us | 4.62% | 5.01 GiB/s | 5.37 G/s | sel=1% |
| `BM_SelVec_DorisLUT/10` | 203.1 ± 1.9 us | 204.3 us | 0.95% | 205.1 ± 3.7 us | 1.78% | 4.81 GiB/s | 5.16 G/s | sel=10% |
| `BM_SelVec_DorisLUT/50` | 205.6 ± 7.9 us | 203.9 us | 3.83% | 216.5 ± 25.5 us | 11.80% | 4.76 GiB/s | 5.11 G/s | sel=50% |
| `BM_SelVec_DorisLUT/90` | 237.9 ± 2.5 us | 238.0 us | 1.04% | 243.9 ± 5.6 us | 2.31% | 4.11 GiB/s | 4.41 G/s | sel=90% |
| `BM_SelVec_Tzcnt/1` | 141.9 ± 0.7 us | 142.1 us | 0.47% | 142.7 ± 1.6 us | 1.09% | 6.88 GiB/s | 7.39 G/s | sel=1% |
| `BM_SelVec_Tzcnt/10` | 348.6 ± 14.9 us | 342.2 us | 4.28% | 354.5 ± 27.4 us | 7.73% | 2.81 GiB/s | 3.01 G/s | sel=10% |
| `BM_SelVec_Tzcnt/50` | 741.8 ± 7.1 us | 740.9 us | 0.96% | 746.7 ± 12.5 us | 1.67% | 1.32 GiB/s | 1.41 G/s | sel=50% |
| `BM_SelVec_Tzcnt/90` | 1.146 ± 0.005 ms | 1.145 ms | 0.39% | 1.150 ± 0.011 ms | 0.94% | 872.87 MiB/s | 915.27 M/s | sel=90% |
| `BM_BitmapOps_And_Scalar/65536` | 805.8 ± 6.8 ns | 803.8 ns | 0.85% | 808.9 ± 12.6 ns | 1.55% | 28.41 GiB/s | 81.33 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Scalar/524288` | 6,550.9 ± 62.8 ns | 6,534.5 ns | 0.96% | 6,562.3 ± 78.4 ns | 1.20% | 27.95 GiB/s | 80.04 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Scalar/8388608` | 148.5 ± 1.3 us | 148.3 us | 0.86% | 149.9 ± 2.4 us | 1.58% | 19.73 GiB/s | 56.50 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_And_SIMD/65536` | 239.2 ± 0.5 ns | 239.2 ns | 0.20% | 239.3 ± 0.5 ns | 0.21% | 95.70 GiB/s | 274.02 G/s | 8KB_L1 |
| `BM_BitmapOps_And_SIMD/524288` | 3,209.8 ± 25.2 ns | 3,218.7 ns | 0.79% | 3,261.3 ± 79.6 ns | 2.44% | 57.05 GiB/s | 163.35 G/s | 64KB_L2 |
| `BM_BitmapOps_And_SIMD/8388608` | 130.1 ± 8.5 us | 132.5 us | 6.57% | 130.6 ± 8.7 us | 6.69% | 22.60 GiB/s | 64.71 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_And_Arrow/65536` | 491.5 ± 2.5 ns | 490.3 ns | 0.52% | 493.5 ± 4.0 ns | 0.81% | 46.56 GiB/s | 133.33 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Arrow/524288` | 5,105.8 ± 113.4 ns | 5,070.1 ns | 2.22% | 5,144.9 ± 166.2 ns | 3.23% | 35.88 GiB/s | 102.73 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Arrow/8388608` | 136.9 ± 1.1 us | 136.7 us | 0.80% | 137.8 ± 1.8 us | 1.31% | 21.40 GiB/s | 61.28 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Scalar/65536` | 816.5 ± 3.4 ns | 818.2 ns | 0.41% | 824.4 ± 14.7 ns | 1.78% | 28.03 GiB/s | 80.26 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Scalar/524288` | 6,898.3 ± 228.2 ns | 6,835.9 ns | 3.31% | 7,209.5 ± 865.5 ns | 12.01% | 26.57 GiB/s | 76.07 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Scalar/8388608` | 154.7 ± 5.2 us | 152.6 us | 3.37% | 158.1 ± 5.6 us | 3.54% | 18.95 GiB/s | 54.27 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_SIMD/65536` | 242.0 ± 2.3 ns | 241.3 ns | 0.97% | 243.3 ± 3.5 ns | 1.42% | 94.60 GiB/s | 270.86 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_SIMD/524288` | 3,218.0 ± 42.0 ns | 3,214.8 ns | 1.31% | 3,224.1 ± 51.6 ns | 1.60% | 56.91 GiB/s | 162.95 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_SIMD/8388608` | 133.8 ± 0.6 us | 133.9 us | 0.47% | 134.9 ± 1.8 us | 1.36% | 21.90 GiB/s | 62.71 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Arrow/65536` | 496.6 ± 7.9 ns | 498.8 ns | 1.59% | 502.4 ± 9.1 ns | 1.82% | 46.10 GiB/s | 132.00 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Arrow/524288` | 5,023.1 ± 63.7 ns | 5,005.2 ns | 1.27% | 5,371.0 ± 297.2 ns | 5.53% | 36.46 GiB/s | 104.39 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Arrow/8388608` | 134.7 ± 2.2 us | 134.8 us | 1.63% | 139.2 ± 6.3 us | 4.50% | 21.76 GiB/s | 62.29 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_ScalarLUT/65536` | 9,695.6 ± 148.4 ns | 9,685.0 ns | 1.53% | 9,776.3 ± 200.9 ns | 2.05% | 805.93 MiB/s | 6.76 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_ScalarLUT/524288` | 79.86 ± 3.98 us | 78.49 us | 4.99% | 80.84 ± 4.41 us | 5.46% | 784.13 MiB/s | 6.58 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_ScalarLUT/8388608` | 1.261 ± 0.017 ms | 1.255 ms | 1.31% | 1.277 ± 0.044 ms | 3.43% | 793.08 MiB/s | 6.65 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_HwU64/65536` | 614.4 ± 5.0 ns | 613.4 ns | 0.82% | 619.6 ± 12.3 ns | 1.98% | 12.42 GiB/s | 106.67 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_HwU64/524288` | 4,888.8 ± 99.8 ns | 4,905.9 ns | 2.04% | 4,978.3 ± 195.4 ns | 3.93% | 12.49 GiB/s | 107.28 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_HwU64/8388608` | 80.47 ± 3.05 us | 79.38 us | 3.79% | 82.68 ± 4.57 us | 5.53% | 12.15 GiB/s | 104.35 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_SIMD/65536` | 254.2 ± 2.5 ns | 253.1 ns | 0.99% | 260.4 ± 9.0 ns | 3.44% | 30.02 GiB/s | 257.86 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_SIMD/524288` | 2,188.3 ± 6.7 ns | 2,188.3 ns | 0.31% | 2,194.0 ± 11.3 ns | 0.51% | 27.89 GiB/s | 239.59 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_SIMD/8388608` | 44.05 ± 1.39 us | 43.31 us | 3.16% | 45.06 ± 2.79 us | 6.19% | 22.19 GiB/s | 190.58 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_Arrow/65536` | 420.3 ± 4.3 ns | 420.8 ns | 1.02% | 422.8 ± 7.4 ns | 1.74% | 18.15 GiB/s | 155.94 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,184.5 ± 30.6 ns | 3,186.7 ns | 0.96% | 3,186.1 ± 32.1 ns | 1.01% | 19.17 GiB/s | 164.65 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 54.37 ± 0.75 us | 54.39 us | 1.38% | 54.79 ± 1.29 us | 2.36% | 17.96 GiB/s | 154.32 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BytesToBits_Scalar/65536` | 278.1 ± 2.1 us | 278.7 us | 0.76% | 279.0 ± 2.1 us | 0.76% | 252.89 MiB/s | 235.71 M/s | 8KB_L1 |
| `BM_BitmapOps_BytesToBits_Scalar/524288` | 2.413 ± 0.010 ms | 2.416 ms | 0.43% | 2.427 ± 0.018 ms | 0.73% | 233.10 MiB/s | 217.26 M/s | 64KB_L2 |
| `BM_BitmapOps_BytesToBits_Scalar/8388608` | 39.20 ± 0.40 ms | 39.17 ms | 1.02% | 39.54 ± 0.71 ms | 1.81% | 229.64 MiB/s | 214.04 M/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BytesToBits_SIMD/65536` | 2,067.5 ± 30.7 ns | 2,082.0 ns | 1.48% | 2,098.0 ± 55.3 ns | 2.64% | 33.22 GiB/s | 31.70 G/s | 8KB_L1 |
| `BM_BitmapOps_BytesToBits_SIMD/524288` | 16.71 ± 0.49 us | 16.44 us | 2.95% | 16.91 ± 0.55 us | 3.24% | 32.89 GiB/s | 31.40 G/s | 64KB_L2 |
| `BM_BitmapOps_BytesToBits_SIMD/8388608` | 452.5 ± 8.7 us | 453.8 us | 1.92% | 475.0 ± 52.8 us | 11.11% | 19.43 GiB/s | 18.54 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToBytes_Scalar/65536` | 29.12 ± 0.29 us | 29.04 us | 0.98% | 29.24 ± 0.40 us | 1.36% | 2.36 GiB/s | 2.25 G/s | 8KB_L1 |
| `BM_BitmapOps_BitsToBytes_Scalar/524288` | 237.5 ± 10.4 us | 232.2 us | 4.39% | 238.8 ± 13.2 us | 5.54% | 2.32 GiB/s | 2.21 G/s | 64KB_L2 |
| `BM_BitmapOps_BitsToBytes_Scalar/8388608` | 3.901 ± 0.019 ms | 3.910 ms | 0.48% | 3.905 ± 0.017 ms | 0.44% | 2.25 GiB/s | 2.15 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToBytes_SIMD/65536` | 1,965.7 ± 19.7 ns | 1,960.2 ns | 1.00% | 1,974.4 ± 27.5 ns | 1.39% | 34.93 GiB/s | 33.34 G/s | 8KB_L1 |
| `BM_BitmapOps_BitsToBytes_SIMD/524288` | 15.86 ± 0.15 us | 15.84 us | 0.95% | 15.89 ± 0.17 us | 1.08% | 34.63 GiB/s | 33.06 G/s | 64KB_L2 |
| `BM_BitmapOps_BitsToBytes_SIMD/8388608` | 541.1 ± 78.5 us | 523.1 us | 14.51% | 573.9 ± 122.9 us | 21.41% | 16.49 GiB/s | 15.74 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/1` | 876.8 ± 29.1 us | 874.6 us | 3.32% | 894.0 ± 35.2 us | 3.94% | 71.34 MiB/s | 598.48 M/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/10` | 1.337 ± 0.039 ms | 1.342 ms | 2.88% | 1.364 ± 0.049 ms | 3.61% | 46.76 MiB/s | 392.29 M/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Scalar/524288/50` | 3.353 ± 0.234 ms | 3.290 ms | 6.98% | 3.418 ± 0.270 ms | 7.88% | 18.71 MiB/s | 156.96 M/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Scalar/8388608/10` | 20.19 ± 1.19 ms | 19.41 ms | 5.90% | 20.32 ± 1.37 ms | 6.75% | 49.67 MiB/s | 416.66 M/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/1` | 54.82 ± 0.59 us | 54.91 us | 1.07% | 54.87 ± 0.63 us | 1.15% | 1.11 GiB/s | 9.57 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/10` | 144.4 ± 4.2 us | 142.0 us | 2.94% | 146.0 ± 6.5 us | 4.45% | 433.19 MiB/s | 3.63 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/524288/50` | 370.3 ± 6.8 us | 368.3 us | 1.84% | 371.9 ± 6.7 us | 1.80% | 168.82 MiB/s | 1.42 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Tzcnt/8388608/10` | 2.450 ± 0.076 ms | 2.420 ms | 3.09% | 2.478 ± 0.117 ms | 4.71% | 408.45 MiB/s | 3.43 G/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/1` | 90.21 ± 0.40 us | 90.16 us | 0.44% | 90.68 ± 0.82 us | 0.91% | 692.83 MiB/s | 5.81 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/10` | 103.3 ± 1.0 us | 103.0 us | 0.93% | 103.4 ± 1.0 us | 1.01% | 604.98 MiB/s | 5.07 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/524288/50` | 102.9 ± 1.7 us | 102.5 us | 1.63% | 104.2 ± 4.2 us | 3.99% | 607.38 MiB/s | 5.10 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_SimdLut/8388608/10` | 1.765 ± 0.054 ms | 1.741 ms | 3.05% | 1.819 ± 0.087 ms | 4.78% | 567.06 MiB/s | 4.76 G/s | 1MB_L3_DRAM density=10% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/1` | 91.85 ± 1.48 us | 91.59 us | 1.61% | 96.10 ± 6.07 us | 6.32% | 680.56 MiB/s | 5.71 G/s | 64KB_L2 density=1% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/10` | 117.6 ± 4.2 us | 116.6 us | 3.56% | 123.2 ± 9.3 us | 7.53% | 532.21 MiB/s | 4.46 G/s | 64KB_L2 density=10% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/524288/50` | 115.2 ± 1.0 us | 115.1 us | 0.83% | 115.6 ± 1.0 us | 0.91% | 542.77 MiB/s | 4.55 G/s | 64KB_L2 density=50% |
| `BM_BitmapOps_BitsToIndexes_Bmi2/8388608/10` | 1.953 ± 0.039 ms | 1.955 ms | 2.02% | 1.994 ± 0.075 ms | 3.74% | 512.32 MiB/s | 4.30 G/s | 1MB_L3_DRAM density=10% |

### `bench_codec_string` (168 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BitPack4_Scalar/65536` | 38.80 ± 0.56 us | 38.71 us | 1.44% | 39.67 ± 1.78 us | 4.48% | 6.29 GiB/s | 1.69 G/s | - |
| `BM_BitPack4_SIMD/65536` | 5,757.4 ± 44.6 ns | 5,756.2 ns | 0.78% | 5,782.4 ± 52.4 ns | 0.91% | 42.41 GiB/s | 11.38 G/s | - |
| `BM_BitUnpack4_Scalar/65536` | 35.46 ± 0.44 us | 35.35 us | 1.24% | 36.45 ± 1.12 us | 3.08% | 6.89 GiB/s | 1.85 G/s | - |
| `BM_BitUnpack4_SIMD/65536` | 7,297.8 ± 69.3 ns | 7,276.3 ns | 0.95% | 7,310.2 ± 94.9 ns | 1.30% | 33.46 GiB/s | 8.98 G/s | - |
| `BM_BitPack12_Scalar/65536` | 51.78 ± 0.61 us | 51.49 us | 1.18% | 53.00 ± 1.61 us | 3.05% | 4.72 GiB/s | 1.27 G/s | - |
| `BM_BitPack12_SIMD/65536` | 13.56 ± 0.44 us | 13.43 us | 3.26% | 14.99 ± 2.19 us | 14.59% | 18.01 GiB/s | 4.84 G/s | - |
| `BM_BitUnpack12_Scalar/65536` | 52.48 ± 0.78 us | 52.49 us | 1.49% | 55.47 ± 2.99 us | 5.38% | 4.65 GiB/s | 1.25 G/s | - |
| `BM_BitUnpack12_SIMD/65536` | 11.89 ± 0.51 us | 11.78 us | 4.25% | 12.18 ± 0.78 us | 6.44% | 20.56 GiB/s | 5.52 G/s | - |
| `BM_ByteStreamSplitEncode_F32_Scalar/65536` | 129.6 ± 1.2 us | 129.5 us | 0.89% | 130.1 ± 1.2 us | 0.95% | 1.88 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Scalar/262144` | 528.7 ± 9.9 us | 525.5 us | 1.88% | 536.5 ± 20.2 us | 3.76% | 1.85 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_SIMD/65536` | 15.23 ± 0.19 us | 15.21 us | 1.23% | 15.32 ± 0.24 us | 1.59% | 16.04 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_SIMD/262144` | 95.56 ± 1.78 us | 94.64 us | 1.87% | 96.98 ± 3.15 us | 3.25% | 10.22 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Scalar/65536` | 115.9 ± 1.8 us | 116.9 us | 1.51% | 117.6 ± 2.6 us | 2.23% | 2.11 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Scalar/262144` | 473.7 ± 5.7 us | 473.5 us | 1.19% | 475.4 ± 7.6 us | 1.59% | 2.06 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_SIMD/65536` | 9,553.0 ± 45.5 ns | 9,541.7 ns | 0.48% | 9,556.6 ± 45.8 ns | 0.48% | 25.56 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_SIMD/262144` | 87.90 ± 2.43 us | 88.14 us | 2.77% | 88.14 ± 2.66 us | 3.02% | 11.12 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Scalar/65536` | 347.4 ± 4.7 us | 348.5 us | 1.36% | 347.4 ± 4.7 us | 1.35% | 1.41 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Scalar/262144` | 1.411 ± 0.015 ms | 1.408 ms | 1.09% | 1.413 ± 0.019 ms | 1.33% | 1.38 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_SIMD/65536` | 58.48 ± 0.33 us | 58.46 us | 0.57% | 58.59 ± 0.44 us | 0.75% | 8.35 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_SIMD/262144` | 257.3 ± 2.6 us | 256.4 us | 1.00% | 257.3 ± 2.6 us | 0.99% | 7.59 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Scalar/65536` | 233.8 ± 1.5 us | 233.5 us | 0.64% | 233.9 ± 1.5 us | 0.64% | 2.09 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Scalar/262144` | 954.4 ± 8.4 us | 954.0 us | 0.89% | 955.0 ± 8.6 us | 0.90% | 2.05 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_SIMD/65536` | 30.46 ± 0.21 us | 30.39 us | 0.69% | 30.48 ± 0.22 us | 0.71% | 16.03 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_SIMD/262144` | 181.7 ± 0.7 us | 182.1 us | 0.38% | 182.0 ± 0.9 us | 0.51% | 10.75 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Parquet/65536` | 47.39 ± 0.47 us | 47.24 us | 0.99% | 47.41 ± 0.46 us | 0.97% | 5.15 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F32_Parquet/262144` | 257.4 ± 2.0 us | 257.8 us | 0.77% | 258.1 ± 3.0 us | 1.15% | 3.79 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Parquet/65536` | 24.59 ± 0.13 us | 24.58 us | 0.54% | 24.60 ± 0.13 us | 0.54% | 9.93 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F32_Parquet/262144` | 119.4 ± 0.2 us | 119.3 us | 0.16% | 119.4 ± 0.2 us | 0.16% | 8.18 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Parquet/65536` | 162.3 ± 1.1 us | 162.9 us | 0.68% | 162.5 ± 1.3 us | 0.82% | 3.01 GiB/s | - | - |
| `BM_ByteStreamSplitEncode_F64_Parquet/262144` | 720.8 ± 8.8 us | 717.8 us | 1.23% | 724.4 ± 13.4 us | 1.85% | 2.71 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Parquet/65536` | 84.19 ± 0.88 us | 84.49 us | 1.04% | 84.66 ± 1.16 us | 1.36% | 5.80 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_F64_Parquet/262144` | 346.2 ± 6.6 us | 341.8 us | 1.90% | 350.6 ± 10.2 us | 2.91% | 5.64 GiB/s | - | - |
| `BM_DeltaEncode_I32_Scalar/65536` | 51.69 ± 0.71 us | 51.89 us | 1.37% | 52.19 ± 1.11 us | 2.12% | 4.72 GiB/s | - | - |
| `BM_DeltaEncode_I32_Scalar/1048576` | 875.1 ± 20.3 us | 870.0 us | 2.33% | 884.1 ± 26.8 us | 3.03% | 4.47 GiB/s | - | - |
| `BM_DeltaEncode_I32_SIMD/65536` | 9,394.8 ± 31.9 ns | 9,393.9 ns | 0.34% | 9,399.4 ± 36.2 ns | 0.39% | 25.99 GiB/s | - | - |
| `BM_DeltaEncode_I32_SIMD/1048576` | 383.0 ± 1.5 us | 383.3 us | 0.39% | 383.5 ± 2.1 us | 0.54% | 10.20 GiB/s | - | - |
| `BM_DeltaDecode_I32_Scalar/65536` | 39.48 ± 0.26 us | 39.49 us | 0.67% | 39.66 ± 0.46 us | 1.15% | 6.18 GiB/s | - | - |
| `BM_DeltaDecode_I32_Scalar/1048576` | 704.8 ± 5.5 us | 702.3 us | 0.78% | 706.1 ± 6.7 us | 0.94% | 5.54 GiB/s | - | - |
| `BM_DeltaDecode_I32_SIMD/65536` | 18.72 ± 0.22 us | 18.66 us | 1.16% | 20.03 ± 3.05 us | 15.21% | 13.04 GiB/s | - | - |
| `BM_DeltaDecode_I32_SIMD/1048576` | 434.7 ± 10.5 us | 432.6 us | 2.41% | 452.4 ± 24.1 us | 5.33% | 8.99 GiB/s | - | - |
| `BM_DeltaEncode_I64_Scalar/65536` | 54.32 ± 0.92 us | 54.09 us | 1.69% | 56.35 ± 4.99 us | 8.86% | 8.99 GiB/s | - | - |
| `BM_DeltaEncode_I64_Scalar/1048576` | 1.083 ± 0.055 ms | 1.053 ms | 5.04% | 1.091 ± 0.058 ms | 5.28% | 7.23 GiB/s | - | - |
| `BM_DeltaEncode_I64_SIMD/65536` | 24.85 ± 0.41 us | 24.73 us | 1.65% | 24.94 ± 0.44 us | 1.77% | 19.65 GiB/s | - | - |
| `BM_DeltaEncode_I64_SIMD/1048576` | 837.7 ± 29.2 us | 838.3 us | 3.48% | 839.7 ± 29.7 us | 3.54% | 9.34 GiB/s | - | - |
| `BM_DeltaDecode_I64_Scalar/65536` | 51.43 ± 0.25 us | 51.38 us | 0.49% | 51.46 ± 0.26 us | 0.51% | 9.49 GiB/s | - | - |
| `BM_DeltaDecode_I64_Scalar/1048576` | 1.005 ± 0.024 ms | 1.005 ms | 2.42% | 1.012 ± 0.027 ms | 2.65% | 7.78 GiB/s | - | - |
| `BM_DeltaDecode_I64_SIMD/65536` | 34.99 ± 0.25 us | 35.08 us | 0.71% | 35.09 ± 0.33 us | 0.93% | 13.96 GiB/s | - | - |
| `BM_DeltaDecode_I64_SIMD/1048576` | 891.6 ± 16.8 us | 900.4 us | 1.88% | 893.4 ± 17.8 us | 1.99% | 8.77 GiB/s | - | - |
| `BM_DictDecode_I64_Scalar/256` | 177.7 ± 3.7 us | 177.9 us | 2.08% | 180.5 ± 9.0 us | 4.97% | 11.00 GiB/s | 1.48 G/s | - |
| `BM_DictDecode_I64_Scalar/16384` | 239.6 ± 1.9 us | 239.1 us | 0.79% | 240.0 ± 2.6 us | 1.08% | 8.15 GiB/s | 1.09 G/s | - |
| `BM_DictDecode_I64_SIMD/256` | 780.3 ± 4.2 us | 781.4 us | 0.54% | 781.8 ± 5.7 us | 0.73% | 2.50 GiB/s | 335.94 M/s | - |
| `BM_DictDecode_I64_SIMD/16384` | 789.6 ± 4.9 us | 789.7 us | 0.62% | 790.8 ± 5.3 us | 0.68% | 2.47 GiB/s | 332.01 M/s | - |
| `BM_DictDecode_I64_ArrowTake/256` | 194.8 ± 4.5 us | 195.8 us | 2.32% | 196.7 ± 5.0 us | 2.53% | 10.03 GiB/s | 1.35 G/s | - |
| `BM_DictDecode_I64_ArrowTake/16384` | 254.5 ± 2.7 us | 254.9 us | 1.07% | 258.9 ± 7.0 us | 2.70% | 7.67 GiB/s | 1.03 G/s | - |
| `BM_DictDecode_F32_Scalar/256` | 165.4 ± 2.9 us | 163.9 us | 1.74% | 170.5 ± 6.1 us | 3.60% | 5.90 GiB/s | 1.58 G/s | - |
| `BM_DictDecode_F32_Scalar/16384` | 207.9 ± 2.3 us | 209.4 us | 1.13% | 209.3 ± 3.2 us | 1.53% | 4.70 GiB/s | 1.26 G/s | - |
| `BM_DictDecode_F32_SIMD/256` | 388.3 ± 1.9 us | 388.2 us | 0.48% | 391.1 ± 4.4 us | 1.12% | 2.52 GiB/s | 675.13 M/s | - |
| `BM_DictDecode_F32_SIMD/16384` | 401.8 ± 3.5 us | 400.5 us | 0.88% | 403.1 ± 3.6 us | 0.90% | 2.43 GiB/s | 652.53 M/s | - |
| `BM_DictDecode_F32_ArrowTake/256` | 223.6 ± 5.2 us | 223.5 us | 2.32% | 224.4 ± 5.4 us | 2.39% | 4.37 GiB/s | 1.17 G/s | - |
| `BM_DictDecode_F32_ArrowTake/16384` | 227.4 ± 1.9 us | 226.8 us | 0.82% | 229.2 ± 4.9 us | 2.15% | 4.29 GiB/s | 1.15 G/s | - |
| `BM_DictEncode_I64_StdMap/100` | 4.344 ± 0.126 ms | 4.269 ms | 2.90% | 4.414 ± 0.236 ms | 5.34% | 460.76 MiB/s | 60.39 M/s | - |
| `BM_DictEncode_I64_StdMap/10000` | 5.992 ± 0.063 ms | 5.985 ms | 1.05% | 6.005 ± 0.070 ms | 1.16% | 333.81 MiB/s | 43.75 M/s | - |
| `BM_DictEncode_I64_SwissSIMD/100` | 1.481 ± 0.006 ms | 1.479 ms | 0.44% | 1.485 ± 0.013 ms | 0.90% | 1.32 GiB/s | 176.99 M/s | - |
| `BM_DictEncode_I64_SwissSIMD/10000` | 2.176 ± 0.070 ms | 2.137 ms | 3.23% | 2.223 ± 0.157 ms | 7.05% | 919.87 MiB/s | 120.57 M/s | - |
| `BM_DictEncode_I64_Arrow/100` | 6.868 ± 0.169 ms | 6.802 ms | 2.45% | 7.342 ± 0.861 ms | 11.73% | 291.35 MiB/s | 38.19 M/s | - |
| `BM_DictEncode_I64_Arrow/10000` | 5.722 ± 0.314 ms | 5.514 ms | 5.48% | 5.749 ± 0.333 ms | 5.78% | 350.36 MiB/s | 45.92 M/s | - |
| `BM_RleEncode_I32_Scalar/4` | 795.3 ± 7.3 us | 797.8 us | 0.91% | 801.0 ± 12.4 us | 1.55% | 1.23 GiB/s | 329.63 M/s | runs=65578 |
| `BM_RleEncode_I32_Scalar/32` | 276.8 ± 6.8 us | 274.3 us | 2.47% | 282.4 ± 12.4 us | 4.39% | 3.53 GiB/s | 947.47 M/s | runs=8175 |
| `BM_RleEncode_I32_Scalar/256` | 152.4 ± 0.9 us | 152.6 us | 0.59% | 153.8 ± 1.4 us | 0.94% | 6.41 GiB/s | 1.72 G/s | runs=1012 |
| `BM_RleEncode_I32_SIMD/4` | 238.5 ± 5.7 us | 236.8 us | 2.39% | 241.9 ± 6.4 us | 2.64% | 4.10 GiB/s | 1.10 G/s | runs=65578 |
| `BM_RleEncode_I32_SIMD/32` | 98.82 ± 3.87 us | 97.67 us | 3.92% | 100.0 ± 4.6 us | 4.57% | 9.89 GiB/s | 2.66 G/s | runs=8175 |
| `BM_RleEncode_I32_SIMD/256` | 41.86 ± 0.69 us | 41.87 us | 1.64% | 43.79 ± 2.25 us | 5.14% | 23.33 GiB/s | 6.26 G/s | runs=1012 |
| `BM_RleDecode_I32_Scalar/4` | 768.5 ± 27.0 us | 760.2 us | 3.52% | 802.7 ± 71.9 us | 8.96% | 1.27 GiB/s | 341.42 M/s | runs=65578 |
| `BM_RleDecode_I32_Scalar/32` | 208.7 ± 9.3 us | 206.1 us | 4.44% | 211.1 ± 9.9 us | 4.68% | 4.69 GiB/s | 1.26 G/s | runs=8175 |
| `BM_RleDecode_I32_Scalar/256` | 120.4 ± 2.0 us | 120.3 us | 1.64% | 121.3 ± 2.3 us | 1.86% | 8.11 GiB/s | 2.18 G/s | runs=1012 |
| `BM_RleDecode_I32_SIMD/4` | 531.5 ± 3.5 us | 530.3 us | 0.66% | 531.9 ± 3.6 us | 0.68% | 1.84 GiB/s | 493.28 M/s | runs=65578 |
| `BM_RleDecode_I32_SIMD/32` | 117.3 ± 1.2 us | 117.4 us | 0.99% | 117.4 ± 1.2 us | 1.00% | 8.33 GiB/s | 2.24 G/s | runs=8175 |
| `BM_RleDecode_I32_SIMD/256` | 42.51 ± 1.29 us | 41.69 us | 3.03% | 42.95 ± 1.75 us | 4.06% | 22.99 GiB/s | 6.17 G/s | runs=1012 |
| `BM_LZ4_Compress/65536` | 66.59 ± 0.36 us | 66.47 us | 0.54% | 66.69 ± 0.40 us | 0.59% | 938.58 MiB/s | - | ratio=4.13x |
| `BM_LZ4_Compress/1048576` | 1.535 ± 0.014 ms | 1.530 ms | 0.91% | 1.552 ± 0.024 ms | 1.52% | 651.65 MiB/s | - | ratio=4.59x |
| `BM_LZ4_Decompress/65536` | 20.19 ± 0.28 us | 20.07 us | 1.41% | 20.27 ± 0.31 us | 1.51% | 3.02 GiB/s | - | ratio=4.13x |
| `BM_LZ4_Decompress/1048576` | 320.6 ± 1.1 us | 320.2 us | 0.34% | 321.4 ± 1.5 us | 0.45% | 3.05 GiB/s | - | ratio=4.59x |
| `BM_Snappy_Compress/65536` | 64.86 ± 1.54 us | 64.05 us | 2.38% | 65.27 ± 2.07 us | 3.17% | 964.00 MiB/s | - | ratio=4.33x |
| `BM_Snappy_Compress/1048576` | 1.303 ± 0.014 ms | 1.295 ms | 1.06% | 1.306 ± 0.015 ms | 1.18% | 767.64 MiB/s | - | ratio=4.30x |
| `BM_Snappy_Decompress/65536` | 69.49 ± 0.86 us | 69.65 us | 1.23% | 70.55 ± 1.92 us | 2.72% | 899.56 MiB/s | - | ratio=4.33x |
| `BM_Snappy_Decompress/1048576` | 1.137 ± 0.037 ms | 1.123 ms | 3.29% | 1.141 ± 0.040 ms | 3.49% | 880.62 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 67.31 ± 0.82 us | 66.95 us | 1.21% | 67.53 ± 1.05 us | 1.56% | 928.68 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.537 ± 0.042 ms | 1.514 ms | 2.72% | 1.544 ± 0.052 ms | 3.36% | 650.93 MiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.22 ± 0.17 us | 20.31 us | 0.85% | 20.42 ± 0.38 us | 1.85% | 3.02 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 319.5 ± 1.5 us | 319.3 us | 0.46% | 320.0 ± 1.7 us | 0.54% | 3.06 GiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 73.91 ± 2.36 us | 72.65 us | 3.20% | 74.26 ± 2.98 us | 4.01% | 846.29 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.547 ± 0.022 ms | 1.553 ms | 1.45% | 1.551 ± 0.025 ms | 1.62% | 646.45 MiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 20.90 ± 0.15 us | 20.89 us | 0.71% | 20.99 ± 0.26 us | 1.22% | 2.92 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 334.0 ± 2.3 us | 333.1 us | 0.70% | 335.6 ± 2.5 us | 0.73% | 2.92 GiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_Snappy_Compress/65536` | 64.74 ± 0.71 us | 64.97 us | 1.09% | 65.26 ± 0.95 us | 1.46% | 965.51 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.319 ± 0.046 ms | 1.301 ms | 3.50% | 1.339 ± 0.074 ms | 5.53% | 758.89 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 67.91 ± 0.59 us | 68.10 us | 0.86% | 68.30 ± 0.88 us | 1.29% | 920.38 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.135 ± 0.032 ms | 1.130 ms | 2.80% | 1.155 ± 0.065 ms | 5.60% | 881.57 MiB/s | - | ratio=4.30x |
| `BM_Fixed16Eq_Scalar/65536` | 438.4 ± 2.2 us | 438.0 us | 0.50% | 439.3 ± 1.9 us | 0.42% | 4.46 GiB/s | 149.50 M/s | - |
| `BM_Fixed16Eq_Memcmp/65536` | 98.86 ± 0.90 us | 98.64 us | 0.91% | 99.08 ± 1.05 us | 1.06% | 19.76 GiB/s | 662.93 M/s | - |
| `BM_Fixed16Eq_SIMD/65536` | 105.5 ± 1.1 us | 105.6 us | 1.05% | 105.8 ± 1.3 us | 1.26% | 18.52 GiB/s | 621.52 M/s | - |
| `BM_Fixed16Eq_Arrow/65536` | 412.0 ± 3.6 us | 413.8 us | 0.88% | 418.1 ± 4.5 us | 1.09% | 4.74 GiB/s | 159.07 M/s | - |
| `BM_Fixed16Cmp_Scalar/65536` | 538.9 ± 15.2 us | 534.2 us | 2.82% | 553.2 ± 28.5 us | 5.16% | 3.63 GiB/s | 121.68 M/s | - |
| `BM_Fixed16Cmp_Memcmp/65536` | 565.2 ± 9.9 us | 567.5 us | 1.76% | 566.2 ± 10.3 us | 1.82% | 3.46 GiB/s | 115.99 M/s | - |
| `BM_Fixed16Cmp_SIMD/65536` | 119.5 ± 6.4 us | 121.0 us | 5.33% | 120.6 ± 6.9 us | 5.70% | 16.38 GiB/s | 549.77 M/s | - |
| `BM_VarlenStrEq_Scalar/65536` | 2.001 ± 0.036 ms | 1.985 ms | 1.82% | 2.053 ± 0.079 ms | 3.83% | 1.72 GiB/s | 32.76 M/s | - |
| `BM_VarlenStrEq_Memcmp/65536` | 636.0 ± 15.3 us | 628.5 us | 2.40% | 640.0 ± 13.8 us | 2.16% | 5.41 GiB/s | 103.09 M/s | - |
| `BM_VarlenStrEq_SIMD/65536` | 536.8 ± 25.2 us | 547.0 us | 4.70% | 541.2 ± 28.7 us | 5.30% | 6.42 GiB/s | 122.31 M/s | - |
| `BM_VarlenStrEq_Arrow/65536` | 701.1 ± 29.7 us | 695.2 us | 4.23% | 701.3 ± 29.6 us | 4.22% | 4.91 GiB/s | 93.61 M/s | - |
| `BM_SubstrSearch_Scalar/65536/4` | 42.69 ± 0.99 us | 42.78 us | 2.32% | 43.53 ± 1.54 us | 3.55% | 1.43 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/65536/8` | 35.16 ± 1.17 us | 35.78 us | 3.34% | 36.07 ± 1.05 us | 2.92% | 1.74 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/65536/16` | 41.89 ± 0.50 us | 42.00 us | 1.19% | 42.99 ± 0.42 us | 0.99% | 1.46 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/4` | 696.0 ± 4.4 us | 695.8 us | 0.63% | 705.4 ± 8.6 us | 1.22% | 1.40 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/8` | 564.8 ± 9.4 us | 563.1 us | 1.67% | 581.6 ± 15.6 us | 2.69% | 1.73 GiB/s | - | - |
| `BM_SubstrSearch_Scalar/1048576/16` | 660.8 ± 17.4 us | 660.2 us | 2.63% | 669.8 ± 27.3 us | 4.08% | 1.48 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/4` | 29.31 ± 0.60 us | 29.24 us | 2.06% | 29.42 ± 0.70 us | 2.38% | 2.08 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/8` | 13.16 ± 0.27 us | 13.22 us | 2.01% | 13.17 ± 0.27 us | 2.07% | 4.64 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/65536/16` | 6,061.2 ± 102.5 ns | 6,042.1 ns | 1.69% | 6,129.4 ± 111.6 ns | 1.82% | 10.07 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/4` | 512.0 ± 6.8 us | 514.0 us | 1.32% | 515.0 ± 9.4 us | 1.83% | 1.91 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/8` | 229.3 ± 3.4 us | 230.3 us | 1.49% | 234.0 ± 7.4 us | 3.17% | 4.26 GiB/s | - | - |
| `BM_SubstrSearch_Memmem/1048576/16` | 101.4 ± 0.6 us | 101.0 us | 0.59% | 102.6 ± 2.4 us | 2.37% | 9.63 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/4` | 43.74 ± 0.49 us | 43.93 us | 1.11% | 44.05 ± 0.91 us | 2.07% | 1.40 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/8` | 21.12 ± 1.18 us | 20.69 us | 5.59% | 21.14 ± 1.17 us | 5.56% | 2.90 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/65536/16` | 41.74 ± 2.78 us | 42.61 us | 6.67% | 41.81 ± 2.82 us | 6.73% | 1.47 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/4` | 669.4 ± 13.9 us | 664.2 us | 2.08% | 671.3 ± 16.8 us | 2.50% | 1.46 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/8` | 402.4 ± 7.9 us | 405.1 us | 1.96% | 412.9 ± 14.2 us | 3.45% | 2.43 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_1Char/1048576/16` | 688.3 ± 13.3 us | 694.3 us | 1.93% | 696.3 ± 14.7 us | 2.11% | 1.42 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/4` | 5,969.7 ± 86.0 ns | 6,002.7 ns | 1.44% | 6,063.8 ± 78.0 ns | 1.29% | 10.23 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/8` | 4,415.1 ± 68.1 ns | 4,418.1 ns | 1.54% | 4,568.3 ± 196.4 ns | 4.30% | 13.83 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/65536/16` | 6,971.1 ± 193.8 ns | 6,899.5 ns | 2.78% | 7,013.2 ± 280.2 ns | 4.00% | 8.76 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/4` | 96.60 ± 2.17 us | 97.53 us | 2.24% | 97.85 ± 0.92 us | 0.94% | 10.11 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/8` | 74.63 ± 3.90 us | 74.07 us | 5.23% | 75.76 ± 4.60 us | 6.07% | 13.11 GiB/s | - | - |
| `BM_SubstrSearch_SIMD_2Char/1048576/16` | 116.5 ± 17.6 us | 111.0 us | 15.12% | 118.3 ± 19.6 us | 16.59% | 8.52 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/4` | 13.30 ± 0.86 us | 13.28 us | 6.46% | 13.53 ± 1.00 us | 7.37% | 4.60 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/8` | 6,647.6 ± 110.7 ns | 6,591.1 ns | 1.67% | 6,677.6 ± 110.6 ns | 1.66% | 9.18 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/65536/16` | 4,354.6 ± 32.9 ns | 4,342.4 ns | 0.75% | 4,372.8 ± 40.2 ns | 0.92% | 14.02 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/4` | 195.8 ± 1.3 us | 196.2 us | 0.68% | 196.1 ± 1.5 us | 0.78% | 4.99 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/8` | 109.9 ± 3.6 us | 109.2 us | 3.24% | 110.8 ± 5.1 us | 4.58% | 8.90 GiB/s | - | - |
| `BM_SubstrSearch_Volnitsky/1048576/16` | 71.73 ± 3.80 us | 70.62 us | 5.30% | 76.35 ± 8.73 us | 11.44% | 13.64 GiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/4` | 242.2 ± 1.9 us | 241.0 us | 0.78% | 243.4 ± 2.4 us | 1.00% | 258.08 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/8` | 218.2 ± 0.6 us | 218.2 us | 0.27% | 218.9 ± 0.7 us | 0.32% | 286.42 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/16` | 243.0 ± 2.7 us | 242.1 us | 1.11% | 243.8 ± 3.5 us | 1.43% | 257.20 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/4` | 3.864 ± 0.058 ms | 3.846 ms | 1.51% | 3.940 ± 0.084 ms | 2.14% | 258.85 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.429 ± 0.034 ms | 3.411 ms | 0.98% | 3.491 ± 0.134 ms | 3.85% | 291.64 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.877 ± 0.040 ms | 3.855 ms | 1.03% | 3.900 ± 0.040 ms | 1.02% | 257.93 MiB/s | - | - |
| `BM_StringSplit_Scalar/65536` | 97.59 ± 0.88 us | 97.30 us | 0.90% | 97.98 ± 1.51 us | 1.54% | 640.46 MiB/s | 72.48 M/s | - |
| `BM_StringSplit_Scalar/1048576` | 1.583 ± 0.012 ms | 1.581 ms | 0.74% | 1.584 ± 0.012 ms | 0.77% | 631.62 MiB/s | 69.90 M/s | - |
| `BM_StringSplit_SIMD/65536` | 18.78 ± 2.09 us | 19.76 us | 11.13% | 18.82 ± 2.12 us | 11.25% | 3.29 GiB/s | 381.05 M/s | - |
| `BM_StringSplit_SIMD/1048576` | 257.4 ± 3.5 us | 255.9 us | 1.36% | 260.0 ± 9.0 us | 3.47% | 3.79 GiB/s | 430.06 M/s | - |
| `BM_StringSplit_Arrow/65536` | 288.8 ± 7.3 us | 287.1 us | 2.53% | 294.6 ± 10.5 us | 3.57% | 216.56 MiB/s | - | - |
| `BM_StringSplit_Arrow/1048576` | 4.453 ± 0.041 ms | 4.463 ms | 0.93% | 4.472 ± 0.054 ms | 1.20% | 224.58 MiB/s | - | - |
| `BM_LikeMatch_Scalar/0` | 1.519 ± 0.013 ms | 1.517 ms | 0.84% | 1.520 ± 0.013 ms | 0.88% | 494.43 MiB/s | 10.79 M/s | %needle% hits=1093 |
| `BM_LikeMatch_Scalar/1` | 119.8 ± 3.8 us | 118.6 us | 3.18% | 121.0 ± 5.3 us | 4.38% | 6.12 GiB/s | 136.84 M/s | prefix% hits=928 |
| `BM_LikeMatch_Scalar/2` | 1.516 ± 0.007 ms | 1.514 ms | 0.49% | 1.519 ± 0.008 ms | 0.53% | 495.20 MiB/s | 10.80 M/s | %suffix hits=913 |
| `BM_LikeMatch_Scalar/3` | 1.648 ± 0.095 ms | 1.626 ms | 5.76% | 1.658 ± 0.095 ms | 5.73% | 456.81 MiB/s | 9.97 M/s | %foo%bar% hits=864 |
| `BM_LikeMatch_SIMD/0` | 123.5 ± 2.0 us | 123.3 us | 1.64% | 124.0 ± 2.4 us | 1.94% | 5.94 GiB/s | 132.69 M/s | %needle% hits=1093 |
| `BM_LikeMatch_SIMD/1` | 34.88 ± 0.68 us | 34.43 us | 1.94% | 36.31 ± 2.63 us | 7.24% | 21.03 GiB/s | 469.80 M/s | prefix% hits=928 |
| `BM_LikeMatch_SIMD/2` | 40.33 ± 0.33 us | 40.36 us | 0.81% | 40.86 ± 0.91 us | 2.22% | 18.18 GiB/s | 406.26 M/s | %suffix hits=913 |
| `BM_LikeMatch_SIMD/3` | 265.2 ± 1.1 us | 264.9 us | 0.40% | 266.1 ± 2.2 us | 0.81% | 2.76 GiB/s | 61.78 M/s | %foo%bar% hits=864 |
| `BM_LikeMatch_Arrow/0` | 2.725 ± 0.164 ms | 2.662 ms | 6.01% | 2.750 ± 0.159 ms | 5.79% | 276.26 MiB/s | 6.03 M/s | %needle% |
| `BM_LikeMatch_Arrow/1` | 118.1 ± 5.3 us | 116.0 us | 4.49% | 120.6 ± 10.0 us | 8.28% | 6.22 GiB/s | 138.96 M/s | prefix% |
| `BM_LikeMatch_Arrow/2` | 155.9 ± 0.6 us | 155.7 us | 0.39% | 156.2 ± 0.7 us | 0.42% | 4.71 GiB/s | 105.13 M/s | %suffix |
| `BM_LikeMatch_Arrow/3` | 4.067 ± 0.050 ms | 4.063 ms | 1.24% | 4.113 ± 0.076 ms | 1.84% | 184.66 MiB/s | 4.03 M/s | %foo%bar% |
| `BM_RegexMatch_StdRegex` | 7.541 ± 0.042 ms | 7.523 ms | 0.55% | 7.560 ± 0.064 ms | 0.84% | 45.74 MiB/s | 543.17 K/s | hits=205 |
| `BM_RegexMatch_SIMDPrefilter_StdRegex` | 836.8 ± 5.6 us | 837.4 us | 0.67% | 844.5 ± 11.2 us | 1.33% | 412.25 MiB/s | 4.90 M/s | hits=205 |
| `BM_RegexMatch_RE2` | 509.1 ± 8.0 us | 507.3 us | 1.58% | 515.8 ± 20.6 us | 3.99% | 677.69 MiB/s | 8.05 M/s | hits=205 |
| `BM_RegexMatch_SIMDPrefilter_RE2` | 132.2 ± 1.3 us | 132.3 us | 1.02% | 133.8 ± 2.5 us | 1.90% | 2.55 GiB/s | 30.99 M/s | hits=205 |
| `BM_RegexMatch_Arrow` | 566.9 ± 10.0 us | 562.1 us | 1.77% | 596.5 ± 44.2 us | 7.41% | 608.67 MiB/s | 7.23 M/s | - |

### `bench_hashtable_bloom` (78 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_CtrlTagMatch16_Scalar/65536` | 936.9 ± 3.6 us | 937.7 us | 0.38% | 991.1 ± 82.8 us | 8.35% | 1.04 GiB/s | 69.95 M/s | 16B-group |
| `BM_CtrlTagMatch16_SwissSIMD/65536` | 98.33 ± 2.23 us | 98.62 us | 2.27% | 100.6 ± 4.1 us | 4.10% | 9.94 GiB/s | 666.76 M/s | 16B-group |
| `BM_CtrlTagMatch32_AVX2DualGroup/65536` | 67.00 ± 1.52 us | 66.57 us | 2.27% | 67.17 ± 1.89 us | 2.81% | 14.58 GiB/s | 978.55 M/s | 32B-dual-group |
| `BM_F14TagMatch14_Scalar/65536` | 795.4 ± 2.7 us | 794.9 us | 0.34% | 796.4 ± 3.5 us | 0.44% | 1.23 GiB/s | 82.39 M/s | 14-slot-F14 |
| `BM_F14TagMatch14_SIMD/65536` | 126.0 ± 2.4 us | 126.3 us | 1.87% | 128.5 ± 3.5 us | 2.70% | 7.76 GiB/s | 520.45 M/s | 14-slot-F14 |
| `BM_F14TagMatch14_AVX2DualChunk/65536` | 73.53 ± 0.46 us | 73.68 us | 0.62% | 73.94 ± 0.62 us | 0.83% | 13.28 GiB/s | 891.32 M/s | 14-slot-F14-dual |
| `BM_HashTableProbe_StdUnorderedMap/4096/50/10` | 1.777 ± 0.012 ms | 1.777 ms | 0.70% | 1.787 ± 0.018 ms | 1.01% | - | 36.88 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/4096/50/90` | 944.2 ± 5.7 us | 944.3 us | 0.60% | 944.2 ± 5.7 us | 0.60% | - | 69.41 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/4096/85/10` | 2.262 ± 0.021 ms | 2.252 ms | 0.94% | 2.265 ± 0.028 ms | 1.24% | - | 28.98 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/4096/85/90` | 1.585 ± 0.032 ms | 1.574 ms | 2.02% | 1.589 ± 0.036 ms | 2.26% | - | 41.37 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/262144/50/10` | 2.781 ± 0.062 ms | 2.756 ms | 2.21% | 2.784 ± 0.062 ms | 2.23% | - | 23.57 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/262144/50/90` | 1.792 ± 0.012 ms | 1.793 ms | 0.66% | 1.794 ± 0.012 ms | 0.66% | - | 36.56 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_StdUnorderedMap/262144/85/10` | 5.172 ± 0.417 ms | 5.176 ms | 8.06% | 5.175 ± 0.418 ms | 8.07% | - | 12.73 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_StdUnorderedMap/262144/85/90` | 3.821 ± 0.508 ms | 3.639 ms | 13.30% | 3.849 ± 0.564 ms | 14.65% | - | 17.36 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/50/10` | 1.296 ± 0.008 ms | 1.296 ms | 0.60% | 1.297 ± 0.008 ms | 0.58% | - | 50.56 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/50/90` | 922.4 ± 3.3 us | 922.4 us | 0.35% | 923.0 ± 3.5 us | 0.38% | - | 71.05 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/85/10` | 2.908 ± 0.023 ms | 2.894 ms | 0.78% | 2.912 ± 0.024 ms | 0.82% | - | 22.53 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/4096/85/90` | 1.557 ± 0.010 ms | 1.561 ms | 0.63% | 1.559 ± 0.012 ms | 0.74% | - | 42.09 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/50/10` | 1.585 ± 0.015 ms | 1.581 ms | 0.97% | 1.598 ± 0.034 ms | 2.13% | - | 41.35 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/50/90` | 1.054 ± 0.010 ms | 1.051 ms | 0.94% | 1.061 ± 0.013 ms | 1.26% | - | 62.20 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/85/10` | 3.991 ± 0.007 ms | 3.991 ms | 0.18% | 4.000 ± 0.007 ms | 0.18% | - | 16.42 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_ClickHouseOpenAddr/262144/85/90` | 2.006 ± 0.017 ms | 2.010 ms | 0.87% | 2.012 ± 0.021 ms | 1.04% | - | 32.67 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/4096/50/10` | 485.2 ± 1.9 us | 485.6 us | 0.40% | 485.5 ± 2.0 us | 0.40% | - | 135.06 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/4096/50/90` | 469.8 ± 4.9 us | 470.0 us | 1.05% | 480.2 ± 13.6 us | 2.84% | - | 139.50 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/4096/85/10` | 1.195 ± 0.009 ms | 1.200 ms | 0.74% | 1.208 ± 0.027 ms | 2.20% | - | 54.83 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/4096/85/90` | 641.1 ± 5.7 us | 641.3 us | 0.89% | 645.1 ± 6.6 us | 1.03% | - | 102.22 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/262144/50/10` | 666.2 ± 2.5 us | 667.5 us | 0.38% | 667.9 ± 3.9 us | 0.59% | - | 98.37 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/262144/50/90` | 772.2 ± 3.8 us | 770.4 us | 0.49% | 772.7 ± 4.2 us | 0.54% | - | 84.87 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_SwissTableSIMD/262144/85/10` | 1.573 ± 0.011 ms | 1.570 ms | 0.71% | 1.582 ± 0.015 ms | 0.97% | - | 41.67 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_SwissTableSIMD/262144/85/90` | 989.7 ± 17.3 us | 989.2 us | 1.75% | 1.007 ± 0.039 ms | 3.84% | - | 66.23 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/4096/50/10` | 570.0 ± 2.4 us | 569.7 us | 0.41% | 570.1 ± 2.4 us | 0.42% | - | 114.99 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/4096/50/90` | 580.6 ± 6.8 us | 577.2 us | 1.17% | 584.0 ± 9.0 us | 1.54% | - | 112.88 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/4096/85/10` | 1.183 ± 0.010 ms | 1.186 ms | 0.82% | 1.190 ± 0.019 ms | 1.56% | - | 55.41 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/4096/85/90` | 821.4 ± 3.8 us | 822.0 us | 0.47% | 821.6 ± 3.9 us | 0.48% | - | 79.78 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/262144/50/10` | 674.4 ± 5.1 us | 671.9 us | 0.75% | 674.5 ± 5.0 us | 0.75% | - | 97.18 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/262144/50/90` | 786.7 ± 10.7 us | 787.3 us | 1.35% | 787.7 ± 11.1 us | 1.41% | - | 83.31 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_MetaF14Chunk/262144/85/10` | 1.514 ± 0.018 ms | 1.501 ms | 1.19% | 1.515 ± 0.018 ms | 1.17% | - | 43.29 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_MetaF14Chunk/262144/85/90` | 1.161 ± 0.013 ms | 1.157 ms | 1.11% | 1.165 ± 0.020 ms | 1.75% | - | 56.46 M/s | L3 load=85% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/50/10` | 443.2 ± 0.8 us | 443.6 us | 0.19% | 443.5 ± 0.9 us | 0.20% | - | 147.86 M/s | L2 load=50% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/50/90` | 422.9 ± 6.2 us | 421.9 us | 1.47% | 425.9 ± 12.3 us | 2.89% | - | 154.98 M/s | L2 load=50% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/85/10` | 1.030 ± 0.006 ms | 1.027 ms | 0.57% | 1.031 ± 0.008 ms | 0.73% | - | 63.63 M/s | L2 load=85% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/4096/85/90` | 553.8 ± 5.6 us | 552.4 us | 1.01% | 554.8 ± 7.2 us | 1.30% | - | 118.34 M/s | L2 load=85% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/50/10` | 634.1 ± 8.6 us | 630.8 us | 1.36% | 636.3 ± 11.4 us | 1.79% | - | 103.37 M/s | L3 load=50% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/50/90` | 707.8 ± 9.2 us | 704.9 us | 1.30% | 708.9 ± 10.6 us | 1.49% | - | 92.61 M/s | L3 load=50% hit=90% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/85/10` | 1.360 ± 0.041 ms | 1.341 ms | 3.00% | 1.378 ± 0.079 ms | 5.75% | - | 48.22 M/s | L3 load=85% hit=10% |
| `BM_HashTableProbe_AbslFlatHashMap/262144/85/90` | 918.1 ± 12.2 us | 918.9 us | 1.32% | 919.6 ± 14.0 us | 1.53% | - | 71.39 M/s | L3 load=85% hit=90% |
| `BM_BloomInsert_StandardScalarK7/65536` | 919.8 ± 5.0 us | 917.8 us | 0.54% | 925.1 ± 12.8 us | 1.38% | 1.06 GiB/s | 142.50 M/s | 64KB(L2) |
| `BM_BloomInsert_StandardScalarK7/4194304` | 2.220 ± 0.016 ms | 2.215 ms | 0.70% | 2.221 ± 0.015 ms | 0.70% | 450.46 MiB/s | 59.04 M/s | 4MB(L3) |
| `BM_BloomInsert_ParquetSBBF_Scalar/65536` | 856.9 ± 6.2 us | 857.7 us | 0.73% | 857.4 ± 6.0 us | 0.70% | 1.14 GiB/s | 152.96 M/s | 64KB(L2) |
| `BM_BloomInsert_ParquetSBBF_Scalar/4194304` | 1.738 ± 0.069 ms | 1.727 ms | 3.96% | 1.810 ± 0.077 ms | 4.26% | 576.06 MiB/s | 75.50 M/s | 4MB(L3) |
| `BM_BloomInsert_ParquetSBBF_SIMD/65536` | 228.7 ± 2.1 us | 228.1 us | 0.91% | 229.6 ± 3.1 us | 1.34% | 4.27 GiB/s | 573.17 M/s | 64KB(L2) |
| `BM_BloomInsert_ParquetSBBF_SIMD/4194304` | 417.7 ± 3.7 us | 418.0 us | 0.89% | 421.3 ± 6.8 us | 1.61% | 2.34 GiB/s | 313.84 M/s | 4MB(L3) |
| `BM_BloomInsert_VeloxDoris_PrefetchUnrolled/65536` | 248.5 ± 3.9 us | 248.2 us | 1.57% | 250.0 ± 4.2 us | 1.66% | 3.93 GiB/s | 527.49 M/s | 64KB(L2) |
| `BM_BloomInsert_VeloxDoris_PrefetchUnrolled/4194304` | 393.5 ± 4.1 us | 392.4 us | 1.04% | 398.7 ± 5.7 us | 1.42% | 2.48 GiB/s | 333.12 M/s | 4MB(L3) |
| `BM_BloomProbe_StandardScalarK7/65536/1` | 2.256 ± 0.091 ms | 2.219 ms | 4.03% | 2.293 ± 0.125 ms | 5.46% | 443.89 MiB/s | 58.18 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_StandardScalarK7/65536/50` | 1.903 ± 0.027 ms | 1.908 ms | 1.41% | 1.921 ± 0.041 ms | 2.15% | 525.69 MiB/s | 68.90 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_StandardScalarK7/65536/100` | 1.097 ± 0.013 ms | 1.104 ms | 1.22% | 1.106 ± 0.017 ms | 1.50% | 911.65 MiB/s | 119.49 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_StandardScalarK7/4194304/1` | 3.340 ± 0.023 ms | 3.343 ms | 0.68% | 3.356 ± 0.027 ms | 0.82% | 299.41 MiB/s | 39.24 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_StandardScalarK7/4194304/50` | 3.152 ± 0.111 ms | 3.122 ms | 3.51% | 3.186 ± 0.171 ms | 5.35% | 317.60 MiB/s | 41.63 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_StandardScalarK7/4194304/100` | 2.177 ± 0.084 ms | 2.155 ms | 3.88% | 2.186 ± 0.084 ms | 3.82% | 459.81 MiB/s | 60.27 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/1` | 2.203 ± 0.028 ms | 2.193 ms | 1.28% | 2.225 ± 0.067 ms | 3.02% | 453.94 MiB/s | 59.50 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/50` | 1.788 ± 0.013 ms | 1.783 ms | 0.74% | 1.792 ± 0.017 ms | 0.96% | 559.46 MiB/s | 73.33 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_ParquetSBBF_Scalar/65536/100` | 983.8 ± 7.5 us | 982.4 us | 0.76% | 984.5 ± 7.8 us | 0.80% | 1016.47 MiB/s | 133.23 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/1` | 2.669 ± 0.048 ms | 2.666 ms | 1.81% | 2.699 ± 0.066 ms | 2.43% | 374.80 MiB/s | 49.13 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/50` | 2.618 ± 0.075 ms | 2.619 ms | 2.85% | 2.669 ± 0.144 ms | 5.40% | 382.29 MiB/s | 50.11 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_ParquetSBBF_Scalar/4194304/100` | 1.556 ± 0.009 ms | 1.554 ms | 0.59% | 1.559 ± 0.011 ms | 0.68% | 642.82 MiB/s | 84.26 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/1` | 323.0 ± 2.6 us | 322.2 us | 0.81% | 324.8 ± 3.4 us | 1.05% | 3.02 GiB/s | 405.87 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/50` | 324.7 ± 2.9 us | 325.6 us | 0.88% | 331.9 ± 9.0 us | 2.72% | 3.01 GiB/s | 403.68 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_ParquetSBBF_SIMD/65536/100` | 320.3 ± 1.5 us | 320.5 us | 0.46% | 320.5 ± 1.5 us | 0.45% | 3.05 GiB/s | 409.29 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/1` | 570.8 ± 9.8 us | 573.9 us | 1.71% | 571.6 ± 8.4 us | 1.48% | 1.71 GiB/s | 229.68 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/50` | 571.9 ± 6.0 us | 568.2 us | 1.04% | 574.1 ± 8.5 us | 1.47% | 1.71 GiB/s | 229.21 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_ParquetSBBF_SIMD/4194304/100` | 558.8 ± 16.7 us | 562.8 us | 2.98% | 561.7 ± 18.2 us | 3.24% | 1.75 GiB/s | 234.73 M/s | 4MB(L3) hit=100% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/1` | 399.8 ± 2.0 us | 399.3 us | 0.50% | 400.6 ± 2.8 us | 0.69% | 2.44 GiB/s | 327.81 M/s | 64KB(L2) hit=1% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/50` | 396.8 ± 4.4 us | 394.7 us | 1.12% | 397.5 ± 5.4 us | 1.35% | 2.46 GiB/s | 330.35 M/s | 64KB(L2) hit=50% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/65536/100` | 396.9 ± 3.3 us | 397.0 us | 0.83% | 397.8 ± 4.7 us | 1.17% | 2.46 GiB/s | 330.25 M/s | 64KB(L2) hit=100% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/1` | 422.0 ± 6.5 us | 424.8 us | 1.53% | 429.8 ± 13.7 us | 3.19% | 2.31 GiB/s | 310.69 M/s | 4MB(L3) hit=1% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/50` | 416.3 ± 3.5 us | 418.5 us | 0.85% | 416.9 ± 3.5 us | 0.83% | 2.35 GiB/s | 314.90 M/s | 4MB(L3) hit=50% |
| `BM_BloomProbe_VeloxDoris_PrefetchUnrolled/4194304/100` | 422.9 ± 10.9 us | 420.9 us | 2.58% | 423.3 ± 11.0 us | 2.60% | 2.31 GiB/s | 310.11 M/s | 4MB(L3) hit=100% |

### `bench_sort_vector` (159 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_SortI32_Std/4096/0` | 209.0 ± 1.0 us | 209.1 us | 0.48% | 209.2 ± 1.0 us | 0.47% | 74.75 MiB/s | 19.60 M/s | random |
| `BM_SortI32_Std/65536/0` | 4.691 ± 0.067 ms | 4.658 ms | 1.44% | 4.702 ± 0.074 ms | 1.58% | 53.30 MiB/s | 13.97 M/s | random |
| `BM_SortI32_Std/524288/0` | 44.10 ± 0.36 ms | 43.91 ms | 0.83% | 44.53 ± 0.97 ms | 2.17% | 45.35 MiB/s | 11.89 M/s | random |
| `BM_SortI32_Std/4096/1` | 40.71 ± 0.52 us | 40.64 us | 1.29% | 41.02 ± 1.13 us | 2.75% | 383.87 MiB/s | 100.63 M/s | nearly_sorted |
| `BM_SortI32_Std/65536/1` | 994.6 ± 28.7 us | 980.0 us | 2.88% | 1.010 ± 0.048 ms | 4.71% | 251.53 MiB/s | 65.94 M/s | nearly_sorted |
| `BM_SortI32_Std/524288/1` | 8.751 ± 0.086 ms | 8.806 ms | 0.98% | 8.754 ± 0.086 ms | 0.98% | 228.56 MiB/s | 59.92 M/s | nearly_sorted |
| `BM_SortI32_Std/4096/2` | 102.3 ± 3.1 us | 102.3 us | 3.03% | 103.7 ± 3.9 us | 3.75% | 152.88 MiB/s | 40.08 M/s | many_duplicates |
| `BM_SortI32_Std/65536/2` | 2.005 ± 0.030 ms | 1.999 ms | 1.50% | 2.018 ± 0.054 ms | 2.70% | 124.74 MiB/s | 32.70 M/s | many_duplicates |
| `BM_SortI32_Std/524288/2` | 17.34 ± 0.20 ms | 17.45 ms | 1.16% | 17.41 ± 0.25 ms | 1.46% | 115.36 MiB/s | 30.24 M/s | many_duplicates |
| `BM_SortI32_SIMD/4096/0` | 36.51 ± 0.56 us | 36.27 us | 1.54% | 36.65 ± 0.50 us | 1.36% | 428.06 MiB/s | 112.21 M/s | random |
| `BM_SortI32_SIMD/65536/0` | 1.469 ± 0.008 ms | 1.472 ms | 0.55% | 1.471 ± 0.007 ms | 0.46% | 170.15 MiB/s | 44.60 M/s | random |
| `BM_SortI32_SIMD/524288/0` | 13.58 ± 0.07 ms | 13.59 ms | 0.51% | 13.78 ± 0.26 ms | 1.88% | 147.27 MiB/s | 38.60 M/s | random |
| `BM_SortI32_SIMD/4096/1` | 28.05 ± 0.25 us | 28.13 us | 0.88% | 28.17 ± 0.34 us | 1.20% | 557.00 MiB/s | 146.02 M/s | nearly_sorted |
| `BM_SortI32_SIMD/65536/1` | 982.3 ± 6.5 us | 983.5 us | 0.66% | 983.8 ± 3.7 us | 0.38% | 254.51 MiB/s | 66.72 M/s | nearly_sorted |
| `BM_SortI32_SIMD/524288/1` | 8.638 ± 0.033 ms | 8.651 ms | 0.38% | 8.646 ± 0.035 ms | 0.40% | 231.54 MiB/s | 60.70 M/s | nearly_sorted |
| `BM_SortI32_SIMD/4096/2` | 9,841.8 ± 112.1 ns | 9,838.4 ns | 1.14% | 9,931.4 ± 188.3 ns | 1.90% | 1.55 GiB/s | 416.23 M/s | many_duplicates |
| `BM_SortI32_SIMD/65536/2` | 268.4 ± 1.4 us | 268.8 us | 0.54% | 268.5 ± 1.7 us | 0.63% | 931.48 MiB/s | 244.18 M/s | many_duplicates |
| `BM_SortI32_SIMD/524288/2` | 2.215 ± 0.028 ms | 2.208 ms | 1.27% | 2.216 ± 0.029 ms | 1.29% | 902.88 MiB/s | 236.68 M/s | many_duplicates |
| `BM_SortI32_VQSort/4096/0` | 21.60 ± 1.07 us | 21.47 us | 4.96% | 21.77 ± 1.23 us | 5.63% | 724.90 MiB/s | 190.03 M/s | random |
| `BM_SortI32_VQSort/65536/0` | 416.6 ± 7.6 us | 412.6 us | 1.83% | 420.0 ± 8.0 us | 1.90% | 600.23 MiB/s | 157.35 M/s | random |
| `BM_SortI32_VQSort/524288/0` | 3.765 ± 0.096 ms | 3.727 ms | 2.56% | 3.817 ± 0.113 ms | 2.95% | 531.53 MiB/s | 139.34 M/s | random |
| `BM_SortI32_VQSort/4096/1` | 22.30 ± 0.12 us | 22.32 us | 0.54% | 22.42 ± 0.13 us | 0.59% | 700.59 MiB/s | 183.66 M/s | nearly_sorted |
| `BM_SortI32_VQSort/65536/1` | 411.3 ± 2.9 us | 411.3 us | 0.71% | 412.2 ± 3.2 us | 0.78% | 607.81 MiB/s | 159.33 M/s | nearly_sorted |
| `BM_SortI32_VQSort/524288/1` | 3.820 ± 0.052 ms | 3.812 ms | 1.37% | 3.856 ± 0.108 ms | 2.79% | 523.67 MiB/s | 137.28 M/s | nearly_sorted |
| `BM_SortI32_VQSort/4096/2` | 7,261.0 ± 34.2 ns | 7,269.2 ns | 0.47% | 7,333.2 ± 27.6 ns | 0.38% | 2.10 GiB/s | 564.12 M/s | many_duplicates |
| `BM_SortI32_VQSort/65536/2` | 76.33 ± 0.29 us | 76.22 us | 0.39% | 76.62 ± 0.43 us | 0.56% | 3.20 GiB/s | 858.57 M/s | many_duplicates |
| `BM_SortI32_VQSort/524288/2` | 684.0 ± 26.8 us | 679.4 us | 3.91% | 696.0 ± 27.4 us | 3.94% | 2.86 GiB/s | 767.47 M/s | many_duplicates |
| `BM_SortI64_Std/4096/0` | 212.9 ± 5.4 us | 211.8 us | 2.53% | 213.3 ± 5.9 us | 2.75% | 146.85 MiB/s | 19.25 M/s | random |
| `BM_SortI64_Std/65536/0` | 4.885 ± 0.149 ms | 4.820 ms | 3.05% | 4.945 ± 0.168 ms | 3.40% | 102.42 MiB/s | 13.42 M/s | random |
| `BM_SortI64_Std/524288/0` | 45.53 ± 0.66 ms | 45.43 ms | 1.44% | 45.87 ± 1.03 ms | 2.25% | 87.88 MiB/s | 11.52 M/s | random |
| `BM_SortI64_Std/65536/1` | 1.008 ± 0.004 ms | 1.008 ms | 0.35% | 1.013 ± 0.009 ms | 0.87% | 496.18 MiB/s | 65.04 M/s | nearly_sorted |
| `BM_SortI64_Std/65536/2` | 1.994 ± 0.043 ms | 1.989 ms | 2.15% | 2.025 ± 0.072 ms | 3.53% | 250.89 MiB/s | 32.88 M/s | many_duplicates |
| `BM_SortI64_SIMD/4096/0` | 108.2 ± 0.4 us | 108.1 us | 0.41% | 108.3 ± 0.5 us | 0.42% | 288.95 MiB/s | 37.87 M/s | random |
| `BM_SortI64_SIMD/65536/0` | 2.828 ± 0.029 ms | 2.825 ms | 1.01% | 2.837 ± 0.034 ms | 1.20% | 176.80 MiB/s | 23.17 M/s | random |
| `BM_SortI64_SIMD/524288/0` | 27.30 ± 0.42 ms | 27.25 ms | 1.54% | 27.56 ± 0.51 ms | 1.86% | 146.55 MiB/s | 19.21 M/s | random |
| `BM_SortI64_SIMD/65536/1` | 1.834 ± 0.029 ms | 1.820 ms | 1.60% | 1.838 ± 0.033 ms | 1.79% | 272.73 MiB/s | 35.75 M/s | nearly_sorted |
| `BM_SortI64_SIMD/65536/2` | 620.3 ± 6.5 us | 620.3 us | 1.05% | 623.5 ± 10.9 us | 1.75% | 806.11 MiB/s | 105.66 M/s | many_duplicates |
| `BM_SortI64_VQSort/4096/0` | 56.64 ± 1.06 us | 56.12 us | 1.87% | 57.08 ± 1.75 us | 3.07% | 551.90 MiB/s | 72.34 M/s | random |
| `BM_SortI64_VQSort/65536/0` | 1.079 ± 0.007 ms | 1.077 ms | 0.66% | 1.082 ± 0.009 ms | 0.87% | 463.22 MiB/s | 60.72 M/s | random |
| `BM_SortI64_VQSort/524288/0` | 9.801 ± 0.046 ms | 9.783 ms | 0.47% | 9.830 ± 0.056 ms | 0.57% | 408.14 MiB/s | 53.50 M/s | random |
| `BM_SortI64_VQSort/65536/1` | 1.079 ± 0.006 ms | 1.078 ms | 0.52% | 1.082 ± 0.009 ms | 0.85% | 463.50 MiB/s | 60.75 M/s | nearly_sorted |
| `BM_SortI64_VQSort/65536/2` | 165.8 ± 0.4 us | 165.7 us | 0.23% | 166.4 ± 0.4 us | 0.21% | 2.94 GiB/s | 395.18 M/s | many_duplicates |
| `BM_SortF32_Std/4096/0` | 255.9 ± 6.0 us | 253.8 us | 2.36% | 258.6 ± 10.5 us | 4.05% | 61.09 MiB/s | 16.01 M/s | random |
| `BM_SortF32_Std/65536/0` | 5.660 ± 0.047 ms | 5.651 ms | 0.83% | 5.677 ± 0.049 ms | 0.86% | 44.17 MiB/s | 11.58 M/s | random |
| `BM_SortF32_Std/524288/0` | 53.97 ± 0.57 ms | 53.89 ms | 1.05% | 54.50 ± 1.51 ms | 2.77% | 37.06 MiB/s | 9.72 M/s | random |
| `BM_SortF32_Std/65536/1` | 1.013 ± 0.013 ms | 1.012 ms | 1.31% | 1.017 ± 0.016 ms | 1.59% | 246.78 MiB/s | 64.69 M/s | nearly_sorted |
| `BM_SortF32_Std/65536/2` | 2.469 ± 0.018 ms | 2.473 ms | 0.71% | 2.481 ± 0.026 ms | 1.06% | 101.28 MiB/s | 26.55 M/s | many_duplicates |
| `BM_SortF32_SIMD/4096/0` | 43.39 ± 0.61 us | 43.19 us | 1.42% | 43.48 ± 0.73 us | 1.67% | 360.17 MiB/s | 94.42 M/s | random |
| `BM_SortF32_SIMD/65536/0` | 1.587 ± 0.023 ms | 1.580 ms | 1.47% | 1.601 ± 0.050 ms | 3.15% | 157.52 MiB/s | 41.29 M/s | random |
| `BM_SortF32_SIMD/524288/0` | 14.15 ± 0.10 ms | 14.09 ms | 0.73% | 14.18 ± 0.10 ms | 0.70% | 141.35 MiB/s | 37.05 M/s | random |
| `BM_SortF32_SIMD/65536/1` | 1.032 ± 0.010 ms | 1.032 ms | 0.94% | 1.032 ± 0.010 ms | 0.93% | 242.26 MiB/s | 63.51 M/s | nearly_sorted |
| `BM_SortF32_SIMD/65536/2` | 286.4 ± 1.3 us | 286.7 us | 0.45% | 286.5 ± 1.4 us | 0.48% | 872.77 MiB/s | 228.79 M/s | many_duplicates |
| `BM_SortF32_VQSort/4096/0` | 24.36 ± 0.51 us | 24.37 us | 2.09% | 24.44 ± 0.54 us | 2.21% | 641.65 MiB/s | 168.21 M/s | random |
| `BM_SortF32_VQSort/65536/0` | 469.7 ± 3.3 us | 470.9 us | 0.71% | 470.4 ± 3.2 us | 0.68% | 532.29 MiB/s | 139.54 M/s | random |
| `BM_SortF32_VQSort/524288/0` | 4.341 ± 0.070 ms | 4.300 ms | 1.62% | 4.370 ± 0.110 ms | 2.53% | 460.85 MiB/s | 120.81 M/s | random |
| `BM_SortF32_VQSort/65536/1` | 488.1 ± 7.0 us | 486.3 us | 1.44% | 488.0 ± 7.3 us | 1.50% | 512.32 MiB/s | 134.30 M/s | nearly_sorted |
| `BM_SortF32_VQSort/65536/2` | 107.6 ± 0.7 us | 108.0 us | 0.69% | 107.5 ± 0.8 us | 0.78% | 2.27 GiB/s | 609.10 M/s | many_duplicates |
| `BM_MergeI32_Std/4096` | 17.41 ± 0.56 us | 17.23 us | 3.23% | 17.42 ± 0.56 us | 3.24% | 1.75 GiB/s | 235.51 M/s | - |
| `BM_MergeI32_Std/65536` | 362.0 ± 3.0 us | 363.6 us | 0.82% | 362.6 ± 3.2 us | 0.89% | 1.35 GiB/s | 181.03 M/s | - |
| `BM_MergeI32_Std/524288` | 2.984 ± 0.137 ms | 2.917 ms | 4.58% | 2.994 ± 0.154 ms | 5.15% | 1.31 GiB/s | 175.97 M/s | - |
| `BM_MergeI32_Scalar/4096` | 20.63 ± 0.28 us | 20.61 us | 1.38% | 20.66 ± 0.29 us | 1.39% | 1.48 GiB/s | 198.56 M/s | - |
| `BM_MergeI32_Scalar/65536` | 345.5 ± 2.5 us | 345.0 us | 0.73% | 346.1 ± 3.0 us | 0.87% | 1.41 GiB/s | 189.68 M/s | - |
| `BM_MergeI32_Scalar/524288` | 2.848 ± 0.028 ms | 2.860 ms | 0.97% | 2.865 ± 0.047 ms | 1.66% | 1.37 GiB/s | 184.09 M/s | - |
| `BM_MergeI32_SIMD/4096` | 3,924.5 ± 73.5 ns | 3,915.8 ns | 1.87% | 3,935.6 ± 74.5 ns | 1.89% | 7.78 GiB/s | 1.04 G/s | - |
| `BM_MergeI32_SIMD/65536` | 62.20 ± 0.32 us | 62.22 us | 0.52% | 62.43 ± 0.35 us | 0.56% | 7.85 GiB/s | 1.05 G/s | - |
| `BM_MergeI32_SIMD/524288` | 510.8 ± 1.7 us | 511.4 us | 0.33% | 513.7 ± 5.4 us | 1.05% | 7.65 GiB/s | 1.03 G/s | - |
| `BM_IntersectU32_Scalar/0` | 878.3 ± 12.0 us | 876.0 us | 1.36% | 882.2 ± 14.9 us | 1.69% | 569.35 MiB/s | 149.25 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_Scalar/1` | 885.6 ± 8.7 us | 889.3 us | 0.99% | 889.0 ± 11.0 us | 1.23% | 564.66 MiB/s | 148.02 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_Scalar/2` | 632.3 ± 9.1 us | 630.6 us | 1.44% | 636.8 ± 12.2 us | 1.91% | 1.55 GiB/s | 416.26 M/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_Galloping/0` | 896.3 ± 10.6 us | 897.9 us | 1.18% | 903.9 ± 18.2 us | 2.02% | 557.91 MiB/s | 146.25 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_Galloping/1` | 822.9 ± 12.6 us | 823.8 us | 1.53% | 824.1 ± 12.4 us | 1.50% | 607.70 MiB/s | 159.31 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_Galloping/2` | 46.42 ± 0.38 us | 46.53 us | 0.82% | 46.45 ± 0.38 us | 0.83% | 21.12 GiB/s | 5.67 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_SIMD/0` | 133.6 ± 0.8 us | 133.8 us | 0.56% | 133.8 ± 1.0 us | 0.72% | 3.65 GiB/s | 980.83 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_SIMD/1` | 160.9 ± 2.4 us | 159.6 us | 1.51% | 161.4 ± 2.4 us | 1.51% | 3.04 GiB/s | 814.97 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_SIMD/2` | 187.3 ± 1.5 us | 186.6 us | 0.81% | 187.5 ± 1.6 us | 0.88% | 5.23 GiB/s | 1.41 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_SIMDGalloping/0` | 832.9 ± 5.2 us | 834.2 us | 0.63% | 833.4 ± 5.3 us | 0.63% | 600.32 MiB/s | 157.37 M/s | 65536x65536_dense_50pct |
| `BM_IntersectU32_SIMDGalloping/1` | 429.1 ± 5.7 us | 429.1 us | 1.33% | 430.2 ± 7.3 us | 1.71% | 1.14 GiB/s | 305.48 M/s | 65536x65536_sparse_5pct |
| `BM_IntersectU32_SIMDGalloping/2` | 43.37 ± 0.47 us | 43.22 us | 1.10% | 43.59 ± 0.83 us | 1.90% | 22.61 GiB/s | 6.07 G/s | 1024x262144_skewed_1to256 |
| `BM_IntersectU32_CRoaring/0` | 28.03 ± 0.18 us | 28.06 us | 0.63% | 28.05 ± 0.18 us | 0.63% | 17.42 GiB/s | 4.68 G/s | croaring_and_65536x65536_dense_50pct |
| `BM_IntersectU32_CRoaring/1` | 86.43 ± 1.05 us | 86.60 us | 1.21% | 86.62 ± 1.33 us | 1.53% | 5.65 GiB/s | 1.52 G/s | croaring_and_65536x65536_sparse_5pct |
| `BM_IntersectU32_CRoaring/2` | 17.41 ± 0.16 us | 17.43 us | 0.91% | 17.43 ± 0.17 us | 0.99% | 56.30 GiB/s | 15.11 G/s | croaring_and_1024x262144_skewed_1to256 |
| `BM_IntersectU32_CRoaring_AndCard/0` | 2,208.1 ± 23.2 ns | 2,207.9 ns | 1.05% | 2,213.9 ± 32.4 ns | 1.46% | 221.16 GiB/s | 59.37 G/s | croaring_card_65536x65536_dense_50pct |
| `BM_IntersectU32_CRoaring_AndCard/1` | 64.56 ± 0.71 us | 64.44 us | 1.10% | 64.64 ± 0.75 us | 1.16% | 7.56 GiB/s | 2.03 G/s | croaring_card_65536x65536_sparse_5pct |
| `BM_IntersectU32_CRoaring_AndCard/2` | 33.84 ± 0.33 us | 33.81 us | 0.99% | 34.26 ± 0.51 us | 1.48% | 28.97 GiB/s | 7.78 G/s | croaring_card_1024x262144_skewed_1to256 |
| `BM_VecL2SqF32_Scalar/128` | 179.3 ± 1.3 ns | 179.2 ns | 0.74% | 181.1 ± 2.7 ns | 1.52% | 5.32 GiB/s | 713.97 M/s | - |
| `BM_VecL2SqF32_Scalar/384` | 577.9 ± 12.7 ns | 580.7 ns | 2.19% | 597.2 ± 28.0 ns | 4.69% | 4.95 GiB/s | 664.72 M/s | - |
| `BM_VecL2SqF32_Scalar/768` | 1,189.2 ± 16.2 ns | 1,196.2 ns | 1.36% | 1,207.2 ± 22.5 ns | 1.86% | 4.81 GiB/s | 645.89 M/s | - |
| `BM_VecL2SqF32_Scalar/1536` | 2,351.5 ± 32.8 ns | 2,348.0 ns | 1.39% | 2,366.2 ± 41.6 ns | 1.76% | 4.87 GiB/s | 653.31 M/s | - |
| `BM_VecL2SqF32_Faiss16/128` | 14.41 ± 0.29 ns | 14.27 ns | 1.98% | 14.66 ± 0.46 ns | 3.15% | 66.20 GiB/s | 8.88 G/s | - |
| `BM_VecL2SqF32_Faiss16/384` | 40.26 ± 0.32 ns | 40.42 ns | 0.80% | 40.62 ± 0.53 ns | 1.30% | 71.07 GiB/s | 9.54 G/s | - |
| `BM_VecL2SqF32_Faiss16/768` | 77.24 ± 1.01 ns | 76.68 ns | 1.31% | 77.30 ± 1.00 ns | 1.29% | 74.10 GiB/s | 9.94 G/s | - |
| `BM_VecL2SqF32_Faiss16/1536` | 165.4 ± 2.6 ns | 164.9 ns | 1.59% | 165.5 ± 2.8 ns | 1.69% | 69.20 GiB/s | 9.29 G/s | - |
| `BM_VecL2SqF32_SIMD/128` | 13.45 ± 0.13 ns | 13.38 ns | 1.00% | 13.46 ± 0.13 ns | 1.00% | 70.90 GiB/s | 9.52 G/s | - |
| `BM_VecL2SqF32_SIMD/384` | 34.96 ± 0.37 ns | 34.98 ns | 1.05% | 34.98 ± 0.37 ns | 1.06% | 81.83 GiB/s | 10.98 G/s | - |
| `BM_VecL2SqF32_SIMD/768` | 61.42 ± 0.83 ns | 61.11 ns | 1.34% | 61.47 ± 0.85 ns | 1.38% | 93.17 GiB/s | 12.50 G/s | - |
| `BM_VecL2SqF32_SIMD/1536` | 113.8 ± 0.7 ns | 114.2 ns | 0.58% | 113.9 ± 0.6 ns | 0.53% | 100.53 GiB/s | 13.49 G/s | - |
| `BM_VecL2SqF32_SimSIMD_Serial/128` | 128.5 ± 1.1 ns | 128.2 ns | 0.83% | 130.0 ± 4.1 ns | 3.18% | 7.42 GiB/s | 995.79 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/384` | 528.6 ± 8.9 ns | 525.4 ns | 1.68% | 530.2 ± 11.4 ns | 2.15% | 5.41 GiB/s | 726.58 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/768` | 1,123.7 ± 7.7 ns | 1,120.3 ns | 0.68% | 1,125.8 ± 8.3 ns | 0.73% | 5.09 GiB/s | 683.48 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD_Serial/1536` | 2,339.4 ± 32.2 ns | 2,321.4 ns | 1.38% | 2,349.7 ± 42.6 ns | 1.81% | 4.89 GiB/s | 656.67 M/s | simsimd_serial |
| `BM_VecL2SqF32_SimSIMD/128` | 19.92 ± 0.22 ns | 19.87 ns | 1.11% | 19.97 ± 0.24 ns | 1.19% | 47.89 GiB/s | 6.43 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/384` | 61.55 ± 1.46 ns | 61.24 ns | 2.38% | 62.18 ± 2.72 ns | 4.38% | 46.50 GiB/s | 6.24 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/768` | 136.2 ± 1.7 ns | 135.3 ns | 1.22% | 136.3 ± 1.7 ns | 1.21% | 42.02 GiB/s | 5.64 G/s | simsimd_haswell |
| `BM_VecL2SqF32_SimSIMD/1536` | 301.9 ± 4.5 ns | 303.1 ns | 1.49% | 302.6 ± 5.3 ns | 1.75% | 37.91 GiB/s | 5.09 G/s | simsimd_haswell |
| `BM_VecDotF32_Scalar/128` | 167.6 ± 1.0 ns | 167.8 ns | 0.60% | 167.7 ± 1.0 ns | 0.60% | 5.69 GiB/s | 763.60 M/s | - |
| `BM_VecDotF32_Scalar/384` | 567.3 ± 4.3 ns | 567.9 ns | 0.76% | 570.0 ± 6.8 ns | 1.20% | 5.04 GiB/s | 676.93 M/s | - |
| `BM_VecDotF32_Scalar/768` | 1,167.7 ± 7.5 ns | 1,170.1 ns | 0.65% | 1,173.5 ± 14.1 ns | 1.20% | 4.90 GiB/s | 657.70 M/s | - |
| `BM_VecDotF32_Scalar/1536` | 2,362.1 ± 35.7 ns | 2,350.1 ns | 1.51% | 2,399.0 ± 113.6 ns | 4.74% | 4.85 GiB/s | 650.40 M/s | - |
| `BM_VecDotF32_Faiss16/128` | 12.30 ± 0.12 ns | 12.26 ns | 0.96% | 12.43 ± 0.29 ns | 2.33% | 77.57 GiB/s | 10.41 G/s | - |
| `BM_VecDotF32_Faiss16/384` | 36.59 ± 0.28 ns | 36.49 ns | 0.78% | 36.66 ± 0.30 ns | 0.82% | 78.19 GiB/s | 10.50 G/s | - |
| `BM_VecDotF32_Faiss16/768` | 72.37 ± 1.25 ns | 72.84 ns | 1.72% | 72.48 ± 1.28 ns | 1.77% | 79.08 GiB/s | 10.61 G/s | - |
| `BM_VecDotF32_Faiss16/1536` | 158.9 ± 2.3 ns | 158.1 ns | 1.48% | 159.4 ± 2.8 ns | 1.76% | 72.01 GiB/s | 9.67 G/s | - |
| `BM_VecDotF32_SIMD/128` | 10.81 ± 0.17 ns | 10.76 ns | 1.59% | 10.85 ± 0.20 ns | 1.83% | 88.24 GiB/s | 11.84 G/s | - |
| `BM_VecDotF32_SIMD/384` | 28.86 ± 0.31 ns | 28.87 ns | 1.09% | 28.91 ± 0.35 ns | 1.20% | 99.16 GiB/s | 13.31 G/s | - |
| `BM_VecDotF32_SIMD/768` | 49.48 ± 0.78 ns | 49.06 ns | 1.59% | 49.71 ± 1.07 ns | 2.16% | 115.67 GiB/s | 15.52 G/s | - |
| `BM_VecDotF32_SIMD/1536` | 93.47 ± 1.17 ns | 93.79 ns | 1.26% | 93.99 ± 2.09 ns | 2.23% | 122.45 GiB/s | 16.44 G/s | - |
| `BM_VecDotF32_SimSIMD_Serial/128` | 122.5 ± 1.6 ns | 122.9 ns | 1.30% | 122.6 ± 1.7 ns | 1.37% | 7.79 GiB/s | 1.05 G/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/384` | 517.6 ± 5.6 ns | 519.1 ns | 1.08% | 518.5 ± 6.3 ns | 1.21% | 5.53 GiB/s | 741.99 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/768` | 1,116.3 ± 9.8 ns | 1,121.2 ns | 0.88% | 1,120.7 ± 15.3 ns | 1.36% | 5.13 GiB/s | 688.02 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD_Serial/1536` | 2,295.1 ± 19.2 ns | 2,303.2 ns | 0.84% | 2,298.7 ± 19.1 ns | 0.83% | 4.99 GiB/s | 669.30 M/s | simsimd_serial |
| `BM_VecDotF32_SimSIMD/128` | 15.90 ± 0.11 ns | 15.90 ns | 0.67% | 16.00 ± 0.22 ns | 1.37% | 59.99 GiB/s | 8.05 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/384` | 51.66 ± 0.60 ns | 51.74 ns | 1.17% | 51.73 ± 0.55 ns | 1.06% | 55.39 GiB/s | 7.43 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/768` | 114.5 ± 1.1 ns | 114.7 ns | 0.97% | 114.8 ± 1.2 ns | 1.06% | 49.97 GiB/s | 6.71 G/s | simsimd_haswell |
| `BM_VecDotF32_SimSIMD/1536` | 260.4 ± 1.1 ns | 260.2 ns | 0.43% | 260.5 ± 1.2 ns | 0.45% | 43.95 GiB/s | 5.90 G/s | simsimd_haswell |
| `BM_VecCosineF32_Scalar/128` | 190.4 ± 2.7 ns | 189.2 ns | 1.39% | 191.1 ± 2.6 ns | 1.35% | 5.01 GiB/s | 672.50 M/s | - |
| `BM_VecCosineF32_Scalar/384` | 582.8 ± 6.3 ns | 581.7 ns | 1.07% | 583.3 ± 6.3 ns | 1.08% | 4.91 GiB/s | 658.91 M/s | - |
| `BM_VecCosineF32_Scalar/768` | 1,167.2 ± 16.0 ns | 1,167.2 ns | 1.37% | 1,169.7 ± 19.9 ns | 1.71% | 4.90 GiB/s | 658.08 M/s | - |
| `BM_VecCosineF32_Scalar/1536` | 2,411.4 ± 44.3 ns | 2,389.0 ns | 1.84% | 2,411.9 ± 44.4 ns | 1.84% | 4.75 GiB/s | 637.15 M/s | - |
| `BM_VecCosineF32_SIMD/128` | 28.04 ± 0.08 ns | 28.06 ns | 0.27% | 28.04 ± 0.08 ns | 0.28% | 34.01 GiB/s | 4.57 G/s | - |
| `BM_VecCosineF32_SIMD/384` | 60.01 ± 0.34 ns | 60.06 ns | 0.56% | 60.04 ± 0.34 ns | 0.56% | 47.68 GiB/s | 6.40 G/s | - |
| `BM_VecCosineF32_SIMD/768` | 89.98 ± 1.31 ns | 90.58 ns | 1.46% | 90.16 ± 1.38 ns | 1.53% | 63.60 GiB/s | 8.54 G/s | - |
| `BM_VecCosineF32_SIMD/1536` | 152.2 ± 1.6 ns | 151.3 ns | 1.07% | 152.3 ± 1.8 ns | 1.20% | 75.22 GiB/s | 10.10 G/s | - |
| `BM_VecCosineF32_SimSIMD_Serial/128` | 215.1 ± 2.2 ns | 215.9 ns | 1.01% | 215.3 ± 2.2 ns | 1.01% | 4.43 GiB/s | 595.01 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/384` | 648.0 ± 1.3 ns | 648.7 ns | 0.20% | 648.3 ± 1.3 ns | 0.21% | 4.42 GiB/s | 592.58 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/768` | 1,189.7 ± 12.7 ns | 1,184.9 ns | 1.07% | 1,192.2 ± 16.5 ns | 1.38% | 4.81 GiB/s | 645.59 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD_Serial/1536` | 2,382.6 ± 8.7 ns | 2,376.8 ns | 0.37% | 2,384.1 ± 8.9 ns | 0.37% | 4.80 GiB/s | 644.68 M/s | simsimd_serial |
| `BM_VecCosineF32_SimSIMD/128` | 38.45 ± 0.21 ns | 38.34 ns | 0.55% | 38.47 ± 0.23 ns | 0.59% | 24.80 GiB/s | 3.33 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/384` | 93.42 ± 1.44 ns | 93.70 ns | 1.54% | 93.50 ± 1.47 ns | 1.57% | 30.63 GiB/s | 4.11 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/768` | 179.2 ± 2.3 ns | 179.0 ns | 1.27% | 179.3 ± 2.4 ns | 1.34% | 31.94 GiB/s | 4.29 G/s | simsimd_haswell |
| `BM_VecCosineF32_SimSIMD/1536` | 344.6 ± 3.4 ns | 344.2 ns | 0.97% | 344.9 ± 3.4 ns | 0.99% | 33.21 GiB/s | 4.46 G/s | simsimd_haswell |
| `BM_VecDotI8_Scalar/768` | 467.7 ± 13.3 ns | 463.0 ns | 2.84% | 469.2 ± 16.1 ns | 3.43% | 3.06 GiB/s | 1.64 G/s | - |
| `BM_VecDotI8_SIMD/768` | 42.80 ± 0.53 ns | 42.74 ns | 1.24% | 42.85 ± 0.51 ns | 1.20% | 33.43 GiB/s | 17.95 G/s | - |
| `BM_VecDotI8_SimSIMD_Serial/768` | 222.3 ± 2.5 ns | 222.4 ns | 1.11% | 222.6 ± 2.8 ns | 1.26% | 6.44 GiB/s | 3.46 G/s | simsimd_serial |
| `BM_VecDotI8_SimSIMD/768` | 58.33 ± 0.60 ns | 58.09 ns | 1.02% | 59.33 ± 2.18 ns | 3.67% | 24.53 GiB/s | 13.17 G/s | simsimd_haswell |
| `BM_VecL2SqI8_Scalar/768` | 609.1 ± 2.9 ns | 609.7 ns | 0.47% | 613.8 ± 8.2 ns | 1.33% | 2.35 GiB/s | 1.26 G/s | - |
| `BM_VecL2SqI8_SIMD/768` | 50.68 ± 0.19 ns | 50.64 ns | 0.37% | 50.97 ± 0.25 ns | 0.50% | 28.23 GiB/s | 15.15 G/s | - |
| `BM_VecL2SqI8_SimSIMD_Serial/768` | 59.12 ± 0.29 ns | 59.09 ns | 0.49% | 59.17 ± 0.28 ns | 0.47% | 24.20 GiB/s | 12.99 G/s | simsimd_serial |
| `BM_VecL2SqI8_SimSIMD/768` | 58.63 ± 0.18 ns | 58.63 ns | 0.30% | 59.03 ± 0.87 ns | 1.47% | 24.40 GiB/s | 13.10 G/s | simsimd_haswell |
| `BM_BatchL2SqF32_Scalar` | 19.95 ± 0.14 ms | 19.96 ms | 0.69% | 19.96 ± 0.14 ms | 0.69% | 2.35 GiB/s | 821.24 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchL2SqF32_SIMD` | 5.019 ± 0.086 ms | 4.984 ms | 1.71% | 5.027 ± 0.081 ms | 1.60% | 9.34 GiB/s | 3.26 M/s | 16384x768D_48MiB_simd |
| `BM_BatchL2SqF32_SIMD4x` | 4.746 ± 0.049 ms | 4.745 ms | 1.03% | 4.753 ± 0.044 ms | 0.93% | 9.88 GiB/s | 3.45 M/s | 16384x768D_48MiB_simd4x_qreuse |
| `BM_BatchL2SqF32_SimSIMD` | 5.092 ± 0.069 ms | 5.109 ms | 1.36% | 5.095 ± 0.071 ms | 1.40% | 9.21 GiB/s | 3.22 M/s | 16384x768D_48MiB_simsimd_haswell |
| `BM_BatchDotF32_Scalar` | 19.70 ± 0.10 ms | 19.69 ms | 0.50% | 19.70 ± 0.10 ms | 0.50% | 2.38 GiB/s | 831.78 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchDotF32_SIMD` | 4.618 ± 0.127 ms | 4.671 ms | 2.75% | 4.621 ± 0.126 ms | 2.73% | 10.16 GiB/s | 3.55 M/s | 16384x768D_48MiB_simd |
| `BM_BatchDotF32_SIMD4x` | 4.492 ± 0.136 ms | 4.443 ms | 3.02% | 4.504 ± 0.154 ms | 3.41% | 10.44 GiB/s | 3.65 M/s | 16384x768D_48MiB_simd4x_qreuse |
| `BM_BatchDotF32_SimSIMD` | 4.815 ± 0.087 ms | 4.784 ms | 1.80% | 4.821 ± 0.087 ms | 1.80% | 9.74 GiB/s | 3.40 M/s | 16384x768D_48MiB_simsimd_haswell |
| `BM_BatchCosineF32_Scalar` | 19.88 ± 0.17 ms | 19.82 ms | 0.84% | 19.89 ± 0.17 ms | 0.88% | 2.36 GiB/s | 824.15 K/s | 16384x768D_48MiB_scalar |
| `BM_BatchCosineF32_SIMD` | 5.084 ± 0.133 ms | 5.003 ms | 2.62% | 5.097 ± 0.127 ms | 2.50% | 9.23 GiB/s | 3.22 M/s | 16384x768D_48MiB_simd |
| `BM_BatchCosineF32_SimSIMD` | 5.551 ± 0.117 ms | 5.561 ms | 2.10% | 5.568 ± 0.125 ms | 2.24% | 8.45 GiB/s | 2.95 M/s | 16384x768D_48MiB_simsimd_haswell |

### `bench_arrow_simd` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 14.09 ± 1.06 us | 13.68 us | 7.54% | 14.21 ± 1.30 us | 9.12% | 34.80 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 377.1 ± 4.8 us | 378.4 us | 1.28% | 382.0 ± 13.0 us | 3.41% | 20.72 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 13.07 ± 0.18 us | 13.07 us | 1.38% | 13.17 ± 0.26 us | 2.01% | 18.68 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 200.6 ± 5.7 us | 201.8 us | 2.85% | 203.6 ± 7.5 us | 3.69% | 19.49 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 69.32 ± 1.11 us | 69.72 us | 1.60% | 69.68 ± 1.28 us | 1.83% | 21.14 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 13.87 ± 25.96 ms | 2.280 ms | 187.18% | 13.96 ± 26.15 ms | 187.40% | 8.39 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 37.37 ± 0.37 us | 37.27 us | 0.99% | 37.48 ± 0.50 us | 1.34% | 6.53 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 565.3 ± 4.8 us | 564.5 us | 0.85% | 571.5 ± 7.6 us | 1.33% | 6.91 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 60.09 ± 1.31 us | 59.76 us | 2.18% | 60.21 ± 1.34 us | 2.22% | - | 4.36 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.074 ± 0.012 ms | 1.071 ms | 1.09% | 1.076 ± 0.014 ms | 1.29% | - | 244.07 M/s | - |
| `BM_Arrow_FilterInt32/90` | 560.9 ± 36.7 us | 549.5 us | 6.54% | 566.4 ± 41.4 us | 7.31% | - | 468.92 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 4.131 ± 0.346 ms | 4.092 ms | 8.37% | 4.217 ± 0.393 ms | 9.32% | - | 63.82 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 5.364 ± 0.274 ms | 5.384 ms | 5.10% | 5.506 ± 0.326 ms | 5.92% | - | 48.98 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 19.98 ± 2.37 ms | 18.86 ms | 11.86% | 20.33 ± 2.37 ms | 11.66% | - | 13.26 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 838.9 ± 20.8 ns | 828.2 ns | 2.48% | 844.6 ± 26.3 ns | 3.11% | 27.30 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 15.07 ± 0.82 us | 15.02 us | 5.44% | 15.40 ± 1.11 us | 7.19% | 24.35 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 412.6 ± 6.1 ns | 411.0 ns | 1.48% | 417.8 ± 15.1 ns | 3.61% | 9.25 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 25.50 ± 0.15 us | 25.53 us | 0.58% | 25.68 ± 0.17 us | 0.67% | 9.57 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 7.153 ± 0.096 ms | 7.108 ms | 1.34% | 7.244 ± 0.164 ms | 2.27% | - | 69.91 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.744 ± 0.255 ms | 8.675 ms | 2.91% | 8.878 ± 0.321 ms | 3.62% | - | 57.22 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 72.29 ± 50.92 ms | 53.16 ms | 70.43% | 77.32 ± 49.12 ms | 63.53% | - | 10.77 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 25.93 ± 0.55 ms | 25.84 ms | 2.13% | 26.45 ± 0.65 ms | 2.46% | - | 19.29 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 26.61 ± 1.59 ms | 26.07 ms | 5.99% | 26.90 ± 1.71 ms | 6.35% | - | 18.84 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 35.53 ± 1.47 ms | 34.91 ms | 4.12% | 35.94 ± 1.94 ms | 5.39% | - | 14.09 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 35.68 ± 1.01 ms | 35.75 ms | 2.82% | 37.93 ± 4.23 ms | 11.15% | - | 14.02 M/s | - |

### `bench_arrow_none` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 30.48 ± 0.73 us | 30.21 us | 2.39% | 30.85 ± 1.12 us | 3.63% | 16.03 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 442.0 ± 4.5 us | 440.1 us | 1.02% | 444.3 ± 6.5 us | 1.46% | 17.68 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 13.99 ± 0.13 us | 13.99 us | 0.94% | 14.13 ± 0.33 us | 2.33% | 17.45 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 198.4 ± 3.2 us | 198.3 us | 1.63% | 199.2 ± 3.7 us | 1.88% | 19.69 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 65.98 ± 3.06 us | 66.66 us | 4.64% | 66.53 ± 2.83 us | 4.26% | 22.24 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 14.32 ± 25.82 ms | 2.275 ms | 180.24% | 14.33 ± 25.82 ms | 180.24% | 7.46 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 37.48 ± 0.30 us | 37.52 us | 0.79% | 37.63 ± 0.48 us | 1.27% | 6.51 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 570.7 ± 4.1 us | 572.0 us | 0.71% | 571.1 ± 4.3 us | 0.75% | 6.84 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 59.91 ± 0.52 us | 59.80 us | 0.87% | 60.48 ± 1.70 us | 2.81% | - | 4.38 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.084 ± 0.010 ms | 1.084 ms | 0.96% | 1.086 ± 0.012 ms | 1.07% | - | 241.92 M/s | - |
| `BM_Arrow_FilterInt32/90` | 542.0 ± 7.3 us | 541.0 us | 1.35% | 544.9 ± 9.8 us | 1.81% | - | 483.73 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.763 ± 0.190 ms | 3.690 ms | 5.05% | 3.915 ± 0.509 ms | 13.01% | - | 69.80 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.490 ± 0.081 ms | 4.482 ms | 1.81% | 4.510 ± 0.109 ms | 2.41% | - | 58.40 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 36.25 ± 40.09 ms | 18.93 ms | 110.58% | 36.30 ± 40.10 ms | 110.49% | - | 11.95 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 834.3 ± 4.2 ns | 834.4 ns | 0.50% | 836.7 ± 4.8 ns | 0.57% | 27.44 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 19.11 ± 4.51 us | 19.45 us | 23.59% | 19.17 ± 4.52 us | 23.57% | 20.07 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 616.9 ± 18.6 ns | 624.3 ns | 3.02% | 625.5 ± 20.2 ns | 3.24% | 6.19 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 36.58 ± 1.45 us | 36.69 us | 3.97% | 36.65 ± 1.38 us | 3.77% | 6.68 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 10.24 ± 0.21 ms | 10.28 ms | 2.04% | 10.24 ± 0.21 ms | 2.07% | - | 48.87 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 12.23 ± 1.33 ms | 12.78 ms | 10.88% | 12.23 ± 1.33 ms | 10.90% | - | 41.33 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 105.2 ± 76.3 ms | 81.03 ms | 72.46% | 105.8 ± 76.1 ms | 71.88% | - | 7.83 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 34.30 ± 2.25 ms | 34.26 ms | 6.57% | 34.41 ± 2.35 ms | 6.84% | - | 14.63 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 32.12 ± 5.62 ms | 29.40 ms | 17.50% | 32.67 ± 5.70 ms | 17.46% | - | 15.88 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 36.55 ± 1.28 ms | 36.26 ms | 3.51% | 36.66 ± 1.42 ms | 3.88% | - | 13.69 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 38.62 ± 2.97 ms | 38.11 ms | 7.70% | 38.89 ± 3.13 ms | 8.06% | - | 13.01 M/s | - |

### `bench_agg_arrow_none` (55 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_AggNull_SumI64_Arrow/65536/0` | 29.68 ± 0.39 us | 29.77 us | 1.33% | 29.86 ± 0.55 us | 1.84% | 16.46 GiB/s | 2.21 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/65536/10` | 169.1 ± 3.5 us | 169.1 us | 2.05% | 174.6 ± 9.9 us | 5.70% | 2.89 GiB/s | 387.80 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/65536/50` | 312.3 ± 9.9 us | 312.4 us | 3.17% | 316.0 ± 15.3 us | 4.84% | 1.56 GiB/s | 210.03 M/s | null=50% |
| `BM_AggNull_SumI64_Arrow/1048576/0` | 439.7 ± 5.4 us | 439.9 us | 1.23% | 444.3 ± 9.4 us | 2.12% | 17.77 GiB/s | 2.39 G/s | null=0% |
| `BM_AggNull_SumI64_Arrow/1048576/10` | 2.845 ± 0.043 ms | 2.831 ms | 1.50% | 2.851 ± 0.048 ms | 1.67% | 2.75 GiB/s | 368.65 M/s | null=10% |
| `BM_AggNull_SumI64_Arrow/1048576/50` | 4.942 ± 0.124 ms | 4.925 ms | 2.50% | 4.955 ± 0.124 ms | 2.50% | 1.58 GiB/s | 212.28 M/s | null=50% |
| `BM_AggNull_SumF64_Arrow/65536/10` | 231.8 ± 3.6 us | 229.8 us | 1.55% | 232.9 ± 4.5 us | 1.94% | 2.11 GiB/s | 282.84 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/0` | 606.2 ± 7.9 us | 607.7 us | 1.30% | 607.2 ± 8.5 us | 1.40% | 12.89 GiB/s | 1.73 G/s | null=0% |
| `BM_AggNull_SumF64_Arrow/1048576/10` | 3.706 ± 0.024 ms | 3.697 ms | 0.65% | 3.722 ± 0.028 ms | 0.76% | 2.11 GiB/s | 282.92 M/s | null=10% |
| `BM_AggNull_SumF64_Arrow/1048576/50` | 6.031 ± 0.071 ms | 6.002 ms | 1.18% | 6.038 ± 0.076 ms | 1.25% | 1.30 GiB/s | 173.87 M/s | null=50% |
| `BM_AggNull_MinMaxI64_Arrow/65536/10` | 177.1 ± 1.4 us | 176.5 us | 0.81% | 177.8 ± 1.8 us | 1.02% | 2.76 GiB/s | 369.98 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/0` | 991.2 ± 10.5 us | 991.6 us | 1.06% | 994.4 ± 11.5 us | 1.16% | 7.88 GiB/s | 1.06 G/s | null=0% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/10` | 2.905 ± 0.050 ms | 2.885 ms | 1.72% | 2.917 ± 0.067 ms | 2.28% | 2.69 GiB/s | 361.06 M/s | null=10% |
| `BM_AggNull_MinMaxI64_Arrow/1048576/50` | 6.613 ± 0.069 ms | 6.633 ms | 1.04% | 6.675 ± 0.134 ms | 2.01% | 1.18 GiB/s | 158.57 M/s | null=50% |
| `BM_AggNull_MinMaxF64_Arrow/65536/10` | 535.1 ± 5.2 us | 536.0 us | 0.97% | 536.1 ± 6.1 us | 1.13% | 934.39 MiB/s | 122.47 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/0` | 6.741 ± 0.070 ms | 6.741 ms | 1.04% | 6.752 ± 0.070 ms | 1.03% | 1.16 GiB/s | 155.56 M/s | null=0% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/10` | 8.569 ± 0.106 ms | 8.528 ms | 1.24% | 8.579 ± 0.112 ms | 1.30% | 933.67 MiB/s | 122.38 M/s | null=10% |
| `BM_AggNull_MinMaxF64_Arrow/1048576/50` | 11.29 ± 0.14 ms | 11.31 ms | 1.28% | 11.30 ± 0.16 ms | 1.38% | 708.96 MiB/s | 92.92 M/s | null=50% |
| `BM_AggNull_Count_Arrow/65536/10` | 2,515.2 ± 6.0 ns | 2,517.4 ns | 0.24% | 2,530.6 ± 21.1 ns | 0.83% | - | 26.06 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/0` | 2,136.8 ± 48.8 ns | 2,143.5 ns | 2.28% | 2,160.6 ± 84.7 ns | 3.92% | - | 490.92 G/s | null=0% |
| `BM_AggNull_Count_Arrow/1048576/10` | 8,890.3 ± 359.3 ns | 8,773.7 ns | 4.04% | 8,998.1 ± 539.5 ns | 6.00% | - | 118.09 G/s | null=10% |
| `BM_AggNull_Count_Arrow/1048576/50` | 8,826.8 ± 77.3 ns | 8,803.6 ns | 0.88% | 8,930.1 ± 113.9 ns | 1.28% | - | 118.80 G/s | null=50% |
| `BM_AggNull_AvgI64_Arrow/1048576/0` | 1.102 ± 0.037 ms | 1.090 ms | 3.40% | 1.126 ± 0.088 ms | 7.86% | 7.09 GiB/s | 952.23 M/s | null=0% |
| `BM_AggNull_AvgI64_Arrow/1048576/10` | 4.224 ± 0.064 ms | 4.199 ms | 1.52% | 4.288 ± 0.117 ms | 2.74% | 1.85 GiB/s | 248.28 M/s | null=10% |
| `BM_AggNull_AvgI64_Arrow/1048576/50` | 7.298 ± 0.082 ms | 7.297 ms | 1.12% | 7.366 ± 0.160 ms | 2.18% | 1.07 GiB/s | 143.69 M/s | null=50% |
| `BM_AggNull_AvgF64_Arrow/1048576/0` | 621.3 ± 7.5 us | 621.0 us | 1.20% | 631.7 ± 27.4 us | 4.34% | 12.58 GiB/s | 1.69 G/s | null=0% |
| `BM_AggNull_AvgF64_Arrow/1048576/10` | 3.716 ± 0.021 ms | 3.723 ms | 0.56% | 3.729 ± 0.034 ms | 0.90% | 2.10 GiB/s | 282.18 M/s | null=10% |
| `BM_AggNull_AvgF64_Arrow/1048576/50` | 5.947 ± 0.116 ms | 5.960 ms | 1.95% | 5.965 ± 0.132 ms | 2.22% | 1.31 GiB/s | 176.36 M/s | null=50% |
| `BM_FilterPredI32_Arrow/65536/10` | 79.21 ± 0.96 us | 79.10 us | 1.22% | 80.52 ± 2.14 us | 2.66% | 3.08 GiB/s | 827.45 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/65536/50` | 265.9 ± 5.7 us | 266.7 us | 2.15% | 266.5 ± 6.5 us | 2.42% | 940.46 MiB/s | 246.54 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/1` | 267.7 ± 5.9 us | 265.6 us | 2.20% | 268.2 ± 6.5 us | 2.43% | 14.60 GiB/s | 3.92 G/s | sel=1% |
| `BM_FilterPredI32_Arrow/1048576/10` | 1.280 ± 0.021 ms | 1.275 ms | 1.62% | 1.281 ± 0.020 ms | 1.59% | 3.05 GiB/s | 819.11 M/s | sel=10% |
| `BM_FilterPredI32_Arrow/1048576/50` | 4.306 ± 0.048 ms | 4.292 ms | 1.12% | 4.312 ± 0.045 ms | 1.04% | 929.04 MiB/s | 243.54 M/s | sel=50% |
| `BM_FilterPredI32_Arrow/1048576/90` | 2.384 ± 0.193 ms | 2.414 ms | 8.09% | 2.416 ± 0.222 ms | 9.18% | 1.65 GiB/s | 442.15 M/s | sel=90% |
| `BM_TakeGatherI32_Arrow/65536/0` | 59.44 ± 4.04 us | 58.19 us | 6.79% | 59.80 ± 4.45 us | 7.43% | 12.37 GiB/s | 1.11 G/s | L2_L3_sequential |
| `BM_TakeGatherI32_Arrow/65536/1` | 56.81 ± 1.26 us | 56.87 us | 2.22% | 56.93 ± 1.41 us | 2.47% | 12.90 GiB/s | 1.15 G/s | L2_L3_clustered |
| `BM_TakeGatherI32_Arrow/65536/2` | 62.23 ± 0.41 us | 62.16 us | 0.66% | 62.26 ± 0.42 us | 0.67% | 11.77 GiB/s | 1.05 G/s | L2_L3_random |
| `BM_TakeGatherI32_Arrow/4194304/0` | 57.14 ± 0.37 us | 57.24 us | 0.64% | 57.18 ± 0.39 us | 0.68% | 12.82 GiB/s | 1.15 G/s | DRAM_sequential |
| `BM_TakeGatherI32_Arrow/4194304/1` | 71.64 ± 0.64 us | 71.37 us | 0.90% | 72.17 ± 1.44 us | 1.99% | 10.22 GiB/s | 914.87 M/s | DRAM_clustered |
| `BM_TakeGatherI32_Arrow/4194304/2` | 452.4 ± 9.4 us | 453.5 us | 2.08% | 454.9 ± 11.1 us | 2.44% | 1.62 GiB/s | 144.91 M/s | DRAM_random |
| `BM_TakeGatherI64_Arrow/65536/0` | 64.14 ± 1.66 us | 63.75 us | 2.59% | 66.12 ± 2.27 us | 3.43% | 19.04 GiB/s | 1.02 G/s | L2_L3_sequential |
| `BM_TakeGatherI64_Arrow/65536/1` | 69.68 ± 0.55 us | 69.81 us | 0.79% | 70.58 ± 1.29 us | 1.82% | 17.52 GiB/s | 940.56 M/s | L2_L3_clustered |
| `BM_TakeGatherI64_Arrow/65536/2` | 85.70 ± 0.47 us | 85.59 us | 0.55% | 85.97 ± 0.88 us | 1.02% | 14.24 GiB/s | 764.73 M/s | L2_L3_random |
| `BM_TakeGatherI64_Arrow/4194304/0` | 69.58 ± 0.99 us | 69.76 us | 1.42% | 70.75 ± 2.13 us | 3.01% | 17.55 GiB/s | 942.02 M/s | DRAM_sequential |
| `BM_TakeGatherI64_Arrow/4194304/1` | 106.7 ± 0.7 us | 107.1 us | 0.67% | 107.2 ± 1.1 us | 1.03% | 11.44 GiB/s | 614.23 M/s | DRAM_clustered |
| `BM_TakeGatherI64_Arrow/4194304/2` | 620.0 ± 9.9 us | 615.7 us | 1.60% | 622.7 ± 14.1 us | 2.26% | 1.97 GiB/s | 105.73 M/s | DRAM_random |
| `BM_BitmapOps_And_Arrow/65536` | 488.5 ± 1.3 ns | 488.9 ns | 0.27% | 489.3 ± 1.4 ns | 0.29% | 46.86 GiB/s | 134.16 G/s | 8KB_L1 |
| `BM_BitmapOps_And_Arrow/524288` | 4,976.4 ± 16.9 ns | 4,970.6 ns | 0.34% | 4,979.9 ± 19.3 ns | 0.39% | 36.79 GiB/s | 105.35 G/s | 64KB_L2 |
| `BM_BitmapOps_And_Arrow/8388608` | 134.0 ± 0.5 us | 134.2 us | 0.36% | 134.1 ± 0.5 us | 0.37% | 21.87 GiB/s | 62.61 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Or_Arrow/65536` | 475.5 ± 17.2 ns | 486.9 ns | 3.61% | 476.9 ± 15.9 ns | 3.33% | 48.18 GiB/s | 137.96 G/s | 8KB_L1 |
| `BM_BitmapOps_Or_Arrow/524288` | 4,918.0 ± 20.1 ns | 4,916.1 ns | 0.41% | 4,921.3 ± 19.8 ns | 0.40% | 37.23 GiB/s | 106.61 G/s | 64KB_L2 |
| `BM_BitmapOps_Or_Arrow/8388608` | 132.9 ± 1.5 us | 132.7 us | 1.14% | 133.8 ± 3.0 us | 2.24% | 22.04 GiB/s | 63.11 G/s | 1MB_L3_DRAM |
| `BM_BitmapOps_Popcount_Arrow/65536` | 416.8 ± 1.1 ns | 417.4 ns | 0.27% | 417.9 ± 1.8 ns | 0.43% | 18.31 GiB/s | 157.24 G/s | 8KB_L1 |
| `BM_BitmapOps_Popcount_Arrow/524288` | 3,203.1 ± 25.4 ns | 3,190.0 ns | 0.79% | 3,211.9 ± 33.1 ns | 1.03% | 19.06 GiB/s | 163.69 G/s | 64KB_L2 |
| `BM_BitmapOps_Popcount_Arrow/8388608` | 54.32 ± 0.37 us | 54.26 us | 0.67% | 54.45 ± 0.50 us | 0.92% | 17.98 GiB/s | 154.43 G/s | 1MB_L3_DRAM |

### `bench_codec_arrow_none` (33 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_DictDecode_I64_ArrowTake/256` | 195.9 ± 4.9 us | 198.1 us | 2.49% | 197.2 ± 5.3 us | 2.68% | 9.98 GiB/s | 1.34 G/s | - |
| `BM_DictDecode_I64_ArrowTake/16384` | 254.0 ± 6.5 us | 252.2 us | 2.56% | 255.9 ± 9.3 us | 3.62% | 7.69 GiB/s | 1.03 G/s | - |
| `BM_DictDecode_F32_ArrowTake/256` | 222.9 ± 6.1 us | 220.6 us | 2.73% | 226.0 ± 8.1 us | 3.60% | 4.38 GiB/s | 1.18 G/s | - |
| `BM_DictDecode_F32_ArrowTake/16384` | 221.9 ± 1.1 us | 221.4 us | 0.51% | 222.6 ± 1.0 us | 0.46% | 4.40 GiB/s | 1.18 G/s | - |
| `BM_DictEncode_I64_Arrow/100` | 6.769 ± 0.315 ms | 6.623 ms | 4.66% | 6.851 ± 0.337 ms | 4.91% | 295.93 MiB/s | 38.79 M/s | - |
| `BM_DictEncode_I64_Arrow/10000` | 5.637 ± 0.195 ms | 5.615 ms | 3.45% | 5.664 ± 0.229 ms | 4.04% | 355.17 MiB/s | 46.55 M/s | - |
| `BM_ArrowCodec_LZ4Raw_Compress/65536` | 67.05 ± 0.71 us | 66.71 us | 1.07% | 67.29 ± 1.02 us | 1.52% | 932.22 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Compress/1048576` | 1.540 ± 0.009 ms | 1.540 ms | 0.58% | 1.559 ± 0.019 ms | 1.19% | 649.49 MiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Raw_Decompress/65536` | 20.52 ± 0.35 us | 20.44 us | 1.69% | 21.12 ± 1.04 us | 4.94% | 2.98 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Raw_Decompress/1048576` | 318.9 ± 2.5 us | 319.4 us | 0.77% | 319.6 ± 2.8 us | 0.89% | 3.06 GiB/s | - | ratio=4.59x |
| `BM_ArrowCodec_LZ4Frame_Compress/65536` | 73.10 ± 0.74 us | 72.70 us | 1.02% | 73.18 ± 0.84 us | 1.15% | 855.06 MiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Compress/1048576` | 1.571 ± 0.016 ms | 1.572 ms | 0.99% | 1.581 ± 0.017 ms | 1.09% | 636.55 MiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_LZ4Frame_Decompress/65536` | 21.11 ± 0.42 us | 20.87 us | 1.98% | 21.32 ± 0.67 us | 3.13% | 2.89 GiB/s | - | ratio=4.13x |
| `BM_ArrowCodec_LZ4Frame_Decompress/1048576` | 343.4 ± 9.6 us | 338.5 us | 2.80% | 370.6 ± 19.7 us | 5.30% | 2.85 GiB/s | - | ratio=4.58x |
| `BM_ArrowCodec_Snappy_Compress/65536` | 67.06 ± 2.95 us | 65.96 us | 4.41% | 68.12 ± 4.03 us | 5.91% | 933.36 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Compress/1048576` | 1.305 ± 0.024 ms | 1.296 ms | 1.85% | 1.323 ± 0.050 ms | 3.79% | 766.68 MiB/s | - | ratio=4.30x |
| `BM_ArrowCodec_Snappy_Decompress/65536` | 67.93 ± 0.49 us | 67.86 us | 0.73% | 68.25 ± 1.06 us | 1.55% | 920.07 MiB/s | - | ratio=4.33x |
| `BM_ArrowCodec_Snappy_Decompress/1048576` | 1.126 ± 0.013 ms | 1.125 ms | 1.16% | 1.135 ± 0.023 ms | 1.99% | 888.39 MiB/s | - | ratio=4.30x |
| `BM_Fixed16Eq_Arrow/65536` | 408.0 ± 5.1 us | 406.6 us | 1.26% | 409.0 ± 4.7 us | 1.14% | 4.79 GiB/s | 160.65 M/s | - |
| `BM_VarlenStrEq_Arrow/65536` | 627.2 ± 2.4 us | 626.5 us | 0.38% | 628.5 ± 2.7 us | 0.43% | 5.48 GiB/s | 104.50 M/s | - |
| `BM_SubstrSearch_Arrow/65536/4` | 237.9 ± 2.0 us | 238.5 us | 0.84% | 238.3 ± 2.5 us | 1.03% | 262.76 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/8` | 219.9 ± 7.7 us | 217.7 us | 3.52% | 222.2 ± 8.0 us | 3.61% | 284.55 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/65536/16` | 240.3 ± 2.3 us | 239.3 us | 0.96% | 240.9 ± 2.7 us | 1.11% | 260.10 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/4` | 3.945 ± 0.204 ms | 3.834 ms | 5.18% | 3.982 ± 0.214 ms | 5.39% | 254.02 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/8` | 3.405 ± 0.027 ms | 3.402 ms | 0.78% | 3.435 ± 0.062 ms | 1.80% | 293.70 MiB/s | - | - |
| `BM_SubstrSearch_Arrow/1048576/16` | 3.813 ± 0.018 ms | 3.815 ms | 0.47% | 3.822 ± 0.022 ms | 0.57% | 262.27 MiB/s | - | - |
| `BM_StringSplit_Arrow/65536` | 285.3 ± 3.7 us | 284.4 us | 1.29% | 296.2 ± 16.4 us | 5.52% | 219.07 MiB/s | - | - |
| `BM_StringSplit_Arrow/1048576` | 4.348 ± 0.069 ms | 4.316 ms | 1.58% | 4.389 ± 0.115 ms | 2.61% | 230.02 MiB/s | - | - |
| `BM_LikeMatch_Arrow/0` | 2.766 ± 0.068 ms | 2.795 ms | 2.44% | 2.773 ± 0.055 ms | 1.98% | 271.58 MiB/s | 5.93 M/s | %needle% |
| `BM_LikeMatch_Arrow/1` | 132.8 ± 5.0 us | 130.3 us | 3.80% | 135.8 ± 8.4 us | 6.16% | 5.53 GiB/s | 123.55 M/s | prefix% |
| `BM_LikeMatch_Arrow/2` | 178.3 ± 4.8 us | 175.0 us | 2.70% | 180.6 ± 6.7 us | 3.70% | 4.11 GiB/s | 91.92 M/s | %suffix |
| `BM_LikeMatch_Arrow/3` | 4.432 ± 0.079 ms | 4.446 ms | 1.79% | 4.606 ± 0.099 ms | 2.16% | 169.45 MiB/s | 3.70 M/s | %foo%bar% |
| `BM_RegexMatch_Arrow` | 631.4 ± 42.1 us | 615.7 us | 6.68% | 661.4 ± 63.6 us | 9.61% | 548.18 MiB/s | 6.51 M/s | - |
