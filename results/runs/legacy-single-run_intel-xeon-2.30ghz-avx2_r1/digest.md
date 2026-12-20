# SIMD Benchmark Statistical Digest (1 Repetition)

## 1. Run Metadata & Execution Records

- **Run ID**: `legacy-single-run_intel-xeon-2.30ghz-avx2_r1` (schema `simd-bench-run/v1`, source `converted-console-log`)
- **Input directory**: `results/runs/legacy-single-run_intel-xeon-2.30ghz-avx2_r1` (`results/runs/legacy-single-run_intel-xeon-2.30ghz-avx2_r1/json`)
- **JSON files parsed**: 14 | **Total cases**: 539 | **Unique `(suite, case)`**: 539
- **Timing (UTC)**: `-` → `-` (total wall: `- s`)
- **Host / CPU**: `Intel(R) Xeon(R) CPU @ 2.30GHz` | ? cores @ ? MHz (`-`, `-`, `-`)
- **CPU SIMD flags**: `sse4_2 avx avx2 fma f16c bmi1 bmi2 popcnt pclmulqdq`
- **Build**: dir=`-` generator=`-` type=`-` compiler=`-` arrow=`-` compiled_isa=`x86_64 [AVX2 SSE4.2 FMA BMI2]`
- **CMake options**: `ENABLE_NATIVE_SIMD=None` `ENABLE_ARROW_BENCH=None` `ENABLE_EXT_SIMD_LIBS=None`
- **Benchmark library**: `unknown` (Google Benchmark `?`)
- **Benchmark args**: repetitions=`1` min_time=`None` filter=`None` pin_cpu=`None` | build_performed=`None` ctest=`None`
- **JSON custom context (first file)**: `{"simd_bench_compiled_isa": "x86_64 [AVX2 SSE4.2 FMA BMI2]", "simd_bench_arrow_user_simd_level": "unset"}`
- **Notes**:
  - Converted from console logs archived in commit 2f071dc (captured during commits 3a60fb0–41ee1cc); single run, no repetitions; originals in results/legacy/single_run_console/

### Suite Execution Records

| Suite | Binary | ARROW Level | Filter | Status | Exit | Wall s | User s | Sys s | Max RSS MiB | Cases | Expected | Coverage |
| :--- | :--- | :--- | :--- | :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :---: |
| `bench_arrow_none` | `bench_arrow` | `NONE` | - | `ok` | 0 | - | - | - | - | 25 | - | - |
| `bench_arrow_simd` | `bench_arrow` | `AVX2` | - | `ok` | 0 | - | - | - | - | 25 | - | - |
| `bench_compute` | `bench_compute` | `unset` | - | `ok` | 0 | - | - | - | - | 36 | - | - |
| `bench_filter_encoding` | `bench_filter_encoding` | `unset` | - | `ok` | 0 | - | - | - | - | 38 | - | - |
| `bench_hash` | `bench_hash` | `unset` | - | `ok` | 0 | - | - | - | - | 33 | - | - |
| `bench_hash_aggregate` | `bench_hash_aggregate` | `unset` | - | `ok` | 0 | - | - | - | - | 18 | - | - |
| `bench_hash_join` | `bench_hash_join` | `unset` | - | `ok` | 0 | - | - | - | - | 15 | - | - |
| `bench_hash_libs` | `bench_hash_libs` | `unset` | - | `ok` | 0 | - | - | - | - | 155 | - | - |
| `bench_hash_libs_batch512` | `bench_hash_libs` | `unset` | - | `ok` | 0 | - | - | - | - | 7 | - | - |
| `bench_hash_libs_batch_xxh3` | `bench_hash_libs` | `unset` | - | `ok` | 0 | - | - | - | - | 10 | - | - |
| `bench_memory` | `bench_memory` | `unset` | - | `ok` | 0 | - | - | - | - | 42 | - | - |
| `bench_string` | `bench_string` | `unset` | - | `ok` | 0 | - | - | - | - | 37 | - | - |
| `bench_text_parsing` | `bench_text_parsing` | `unset` | - | `ok` | 0 | - | - | - | - | 82 | - | - |
| `bench_text_parsing_arrow_none` | `bench_text_parsing` | `NONE` | - | `ok` | 0 | - | - | - | - | 16 | - | - |

### File Inventory

| JSON File | Cases | Reps | Median CPU CV% | Cases CPU CV > 5% | Median Real CV% |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `bench_compute.json` | 36 | 1 | - | 0 | - |
| `bench_memory.json` | 42 | 1 | - | 0 | - |
| `bench_string.json` | 37 | 1 | - | 0 | - |
| `bench_hash.json` | 33 | 1 | - | 0 | - |
| `bench_filter_encoding.json` | 38 | 1 | - | 0 | - |
| `bench_text_parsing.json` | 82 | 1 | - | 0 | - |
| `bench_hash_libs.json` | 155 | 1 | - | 0 | - |
| `bench_hash_aggregate.json` | 18 | 1 | - | 0 | - |
| `bench_hash_join.json` | 15 | 1 | - | 0 | - |
| `bench_arrow_simd.json` | 25 | 1 | - | 0 | - |
| `bench_arrow_none.json` | 25 | 1 | - | 0 | - |
| `bench_text_parsing_arrow_none.json` | 16 | 1 | - | 0 | - |
| `bench_hash_libs_batch512.json` | 7 | 1 | - | 0 | - |
| `bench_hash_libs_batch_xxh3.json` | 10 | 1 | - | 0 | - |

## 2. Coverage Check

- **`simd_bench_all` vs individual union**: not recorded for this run (migrated/imported).

## 3. Overall Stability Summary (CV% Distribution)

Single-repetition run (`repetitions=1`); CV% statistics are not applicable.

## 4. Apache Arrow Runtime Dispatch (`NONE` vs Default/SIMD)

### Arrow Runtime Dispatch: `bench_arrow` (`ARROW_USER_SIMD_LEVEL=NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_Arrow_SumInt64/65536` | 30.25 us | 12.61 us | **2.40x** | 16.14 GiB/s | 38.72 GiB/s | - / - |
| `BM_Arrow_SumInt64/1048576` | 448.9 us | 373.0 us | **1.20x** | 17.41 GiB/s | 20.94 GiB/s | - / - |
| `BM_Arrow_MinMaxInt32/65536` | 14.64 us | 13.54 us | **1.08x** | 16.68 GiB/s | 18.03 GiB/s | - / - |
| `BM_Arrow_MinMaxInt32/1048576` | 197.3 us | 193.7 us | **1.02x** | 19.80 GiB/s | 20.17 GiB/s | - / - |
| `BM_Arrow_AddFloat64/65536` | 66.18 us | 66.34 us | **1.00x** | 22.14 GiB/s | 22.08 GiB/s | - / - |
| `BM_Arrow_AddFloat64/1048576` | 2.028 ms | 1.888 ms | **1.07x** | 11.56 GiB/s | 12.41 GiB/s | - / - |
| `BM_Arrow_CompareGtInt32/65536` | 37.86 us | 38.46 us | **0.98x** | 6.45 GiB/s | 6.35 GiB/s | - / - |
| `BM_Arrow_CompareGtInt32/1048576` | 592.1 us | 578.4 us | **1.02x** | 6.60 GiB/s | 6.75 GiB/s | - / - |
| `BM_Arrow_FilterInt32/1` | 64.83 us | 62.16 us | **1.04x** | - | - | - / - |
| `BM_Arrow_FilterInt32/50` | 1.132 ms | 1.133 ms | **1.00x** | - | - | - / - |
| `BM_Arrow_FilterInt32/90` | 563.4 us | 548.4 us | **1.03x** | - | - | - / - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.906 ms | 3.788 ms | **1.03x** | - | - | - / - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.998 ms | 4.757 ms | **1.05x** | - | - | - / - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 24.40 ms | 20.21 ms | **1.21x** | - | - | - / - |
| `BM_Arrow_BitmapAndCount/65536` | 840.0 ns | 831.0 ns | **1.01x** | 27.26 GiB/s | 27.55 GiB/s | - / - |
| `BM_Arrow_BitmapAndCount/1048576` | 15.45 us | 15.20 us | **1.02x** | 23.71 GiB/s | 24.10 GiB/s | - / - |
| `BM_Arrow_ValidateUTF8/4096` | 430.0 ns | 415.0 ns | **1.04x** | 8.87 GiB/s | 9.19 GiB/s | - / - |
| `BM_Arrow_ValidateUTF8/262144` | 26.57 us | 25.84 us | **1.03x** | 9.19 GiB/s | 9.45 GiB/s | - / - |
| `BM_Arrow_Acero_HashAggregate/100` | 6.839 ms | 7.426 ms | **0.92x** | - | - | - / - |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.999 ms | 8.854 ms | **1.02x** | - | - | - / - |
| `BM_Arrow_Acero_HashAggregate/100000` | 25.76 ms | 22.51 ms | **1.14x** | - | - | - / - |
| `BM_Arrow_Acero_HashJoin/5/0` | 26.42 ms | 26.65 ms | **0.99x** | - | - | - / - |
| `BM_Arrow_Acero_HashJoin/5/1` | 30.45 ms | 27.57 ms | **1.10x** | - | - | - / - |
| `BM_Arrow_Acero_HashJoin/50/0` | 39.49 ms | 36.84 ms | **1.07x** | - | - | - / - |
| `BM_Arrow_Acero_HashJoin/50/1` | 39.46 ms | 35.93 ms | **1.10x** | - | - | - / - |

### Arrow Runtime Dispatch: `bench_text_parsing` Arrow Subset (`NONE` vs Default/SIMD)

| Benchmark | NONE CPU Median | SIMD/Default CPU Median | Speedup (NONE/SIMD) | NONE Throughput (median) | SIMD Throughput (median) | CPU CV% (NONE / SIMD) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 683.4 us | 634.6 us | **1.08x** | 365.86 MiB/s | 393.95 MiB/s | - / - |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 640.5 us | 619.2 us | **1.03x** | 390.34 MiB/s | 403.80 MiB/s | - / - |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 537.2 us | 521.6 us | **1.03x** | 465.53 MiB/s | 479.42 MiB/s | - / - |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 532.7 us | 532.5 us | **1.00x** | 469.42 MiB/s | 469.62 MiB/s | - / - |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.318 ms | 5.248 ms | **1.01x** | 376.07 MiB/s | 381.08 MiB/s | - / - |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.737 ms | 3.738 ms | **1.00x** | 535.26 MiB/s | 535.12 MiB/s | - / - |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.571 ms | 1.618 ms | **0.97x** | 159.13 MiB/s | 154.55 MiB/s | - / - |
| `BM_CSV_Arrow_TableReader/262144/1` | 1.024 ms | 1.002 ms | **1.02x** | 244.22 MiB/s | 249.63 MiB/s | - / - |
| `BM_CSV_Arrow_TableReader/2097152/0` | 12.01 ms | 11.92 ms | **1.01x** | 166.51 MiB/s | 167.81 MiB/s | - / - |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.919 ms | 6.623 ms | **1.04x** | 289.06 MiB/s | 301.98 MiB/s | - / - |
| `BM_UTF8_Validate_Arrow/4096/0` | 419.0 ns | 413.0 ns | **1.01x** | 9.10 GiB/s | 9.25 GiB/s | - / - |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,581.0 ns | 6,470.0 ns | **1.02x** | 9.27 GiB/s | 9.43 GiB/s | - / - |
| `BM_UTF8_Validate_Arrow/1048576/0` | 106.9 us | 106.5 us | **1.00x** | 9.13 GiB/s | 9.17 GiB/s | - / - |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,204.0 ns | 3,141.0 ns | **1.02x** | 1.19 GiB/s | 1.21 GiB/s | - / - |
| `BM_UTF8_Validate_Arrow/65536/1` | 50.95 us | 50.13 us | **1.02x** | 1.20 GiB/s | 1.22 GiB/s | - / - |
| `BM_UTF8_Validate_Arrow/1048576/1` | 833.8 us | 808.5 us | **1.03x** | 1.17 GiB/s | 1.21 GiB/s | - / - |

## 5. Automatic SIMD Speedup Analysis (Median CPU Time)

> Excludes `bench_arrow_*` and `*_arrow_none` suites (covered in Section 4). Speedup = `baseline CPU median / contender CPU median`. `⚠` indicates either baseline or contender has CPU CV > 5%.

### 5.1 Per-Suite Speedup Summary

| Suite | Paired Families | Comparisons | Geomean (Best Variant / Group) | Max Speedup (Case) | Unpaired Families |
| :--- | ---: | ---: | ---: | :--- | ---: |
| `bench_compute` | 6 | 18 | **4.29x** | **20.27x** (`BM_DotF32_SIMD/4096`) | 0 |
| `bench_memory` | 5 | 27 | **13.69x** | **76.45x** (`BM_Memchr_Libc/16384`) | 0 |
| `bench_string` | 6 | 20 | **23.21x** | **53.54x** (`BM_CountChar_SIMD/4096`) | 0 |
| `bench_hash` | 4 | 21 | **3.99x** | **7.62x** (`BM_HashBytes_SIMDStripe/4096`) | 0 |
| `bench_filter_encoding` | 5 | 19 | **5.73x** | **19.48x** (`BM_SelectionVector_SIMD/50`) | 0 |
| `bench_text_parsing` | 8 | 42 | **9.03x** | **51.80x** (`BM_UTF8_Validate_Simdutf_SIMD/65536/0`) | 4 |
| `bench_hash_libs` | 10 | 63 | **3.39x** | **11.79x** (`BM_BatchFixed_HighwayHash64_AVX2/32`) | 8 |
| `bench_hash_aggregate` | 2 | 11 | **5.80x** | **24.02x** (`BM_ConditionalSum_SIMD/50`) | 0 |
| `bench_hash_join` | 1 | 12 | **6.59x** | **13.03x** (`BM_HashJoin_Doris_WithSIMDBloom/1`) | 0 |
| `bench_hash_libs_batch512` | 3 | 3 | **2.44x** | **7.24x** (`BM_BatchFixed_HighwayHash64_AVX2/512`) | 1 |
| `bench_hash_libs_batch_xxh3` | 1 | 5 | **0.65x** | **0.90x** (`BM_BatchFixed_XXH3_64_AVX2/16`) | 0 |

### 5.2 Per-Suite & Family Speedup Tables

### `bench_compute` — 基础数值计算算子 — performance_simd.md §5.1

**`BM_CmpGtI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,449.0 ns | 243.0 ns (**10.08×**) |
| `65536` | 39.12 us | 6,242.0 ns (**6.27×**) |
| `1048576` | 663.7 us | 226.6 us (**2.93×**) |

**`BM_DotF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,385.0 ns | 315.0 ns (**20.27×**) |
| `65536` | 102.0 us | 7,470.0 ns (**13.65×**) |
| `1048576` | 1.681 ms | 370.1 us (**4.54×**) |

**`BM_MinMaxI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,250.0 ns | 428.0 ns (**7.59×**) |
| `65536` | 51.66 us | 11.09 us (**4.66×**) |
| `1048576` | 839.2 us | 221.6 us (**3.79×**) |

**`BM_PrefixSumI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,285.0 ns | 1,973.0 ns (**1.16×**) |
| `65536` | 39.12 us | 33.49 us (**1.17×**) |
| `1048576` | 707.8 us | 590.5 us (**1.20×**) |

**`BM_SaxpyF32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,297.0 ns | 428.0 ns (**7.70×**) |
| `65536` | 57.58 us | 9,810.0 ns (**5.87×**) |
| `1048576` | 1.048 ms | 367.1 us (**2.85×**) |

**`BM_SumI64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 2,060.0 ns | 411.0 ns (**5.01×**) |
| `65536` | 32.94 us | 7,008.0 ns (**4.70×**) |
| `1048576` | 594.7 us | 382.8 us (**1.55×**) |

### `bench_memory` — 内存块与位图算子 — performance_simd.md §5.2

**`BM_BitmapAndPopcount`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,753.0 ns | 210.0 ns (**17.87×**) |
| `65536` | 61.13 us | 3,890.0 ns (**15.71×**) |
| `1048576` | 989.1 us | 129.7 us (**7.63×**) |

**`BM_Memchr`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 214.0 ns | 8.740 ns (**24.49×**) | 8.600 ns (**24.88×**) |
| `16384` | 12.77 us | 422.0 ns (**30.25×**) | 167.0 ns (**76.45×**) |
| `262144` | 204.8 us | 6,533.0 ns (**31.34×**) | 3,835.0 ns (**53.39×**) |

**`BM_Memcmp`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 143.0 ns | 8.560 ns (**16.71×**) | 7.440 ns (**19.22×**) |
| `16384` | 8,127.0 ns | 410.0 ns (**19.82×**) | 220.0 ns (**36.94×**) |
| `262144` | 130.2 us | 7,575.0 ns (**17.19×**) | 7,936.0 ns (**16.40×**) |

**`BM_Memcpy`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 35.50 ns | 5.260 ns (**6.75×**) | 5.800 ns (**6.12×**) |
| `16384` | 1,623.0 ns | 318.0 ns (**5.10×**) | 179.0 ns (**9.07×**) |
| `1048576` | 108.2 us | 79.17 us (**1.37×**) | 58.54 us (**1.85×**) |

**`BM_Memset`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `256` | 37.10 ns | 4.470 ns (**8.30×**) | 4.750 ns (**7.81×**) |
| `16384` | 1,615.0 ns | 202.0 ns (**8.00×**) | 114.0 ns (**14.17×**) |
| `1048576` | 103.9 us | 33.13 us (**3.14×**) | 41.94 us (**2.48×**) |

### `bench_string` — 基础字符串与文本扫描 — performance_simd.md §5.3

**`BM_CountChar`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 4,840.0 ns | 90.40 ns (**53.54×**) |
| `65536` | 77.45 us | 1,645.0 ns (**47.08×**) |
| `1048576` | 1.253 ms | 31.29 us (**40.04×**) |

**`BM_HexEncode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 1,211.0 ns | 101.0 ns (**11.99×**) |
| `65536` | 76.76 us | 6,377.0 ns (**12.04×**) |

**`BM_IsAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 517.0 ns | 19.40 ns (**26.65×**) |
| `65536` | 32.48 us | 848.0 ns (**38.30×**) |
| `1048576` | 532.1 us | 21.21 us (**25.09×**) |

**`BM_Strlen`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` | `Libc` |
| :--- | ---: | ---: | ---: |
| `64` | 30.90 ns | 3.500 ns (**8.83×**) | 3.850 ns (**8.03×**) |
| `1024` | 522.0 ns | 17.50 ns (**29.83×**) | 13.70 ns (**38.10×**) |
| `65536` | 32.92 us | 1,203.0 ns (**27.36×**) | 838.0 ns (**39.28×**) |

**`BM_SubstrFind`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 773.0 ns | 47.20 ns (**16.38×**) |
| `65536` | 43.62 us | 3,216.0 ns (**13.56×**) |
| `1048576` | 702.2 us | 53.58 us (**13.11×**) |

**`BM_ToLowerAscii`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1024` | 1,208.0 ns | 44.90 ns (**26.90×**) |
| `65536` | 76.44 us | 2,870.0 ns (**26.64×**) |
| `1048576` | 1.248 ms | 78.02 us (**16.00×**) |

### `bench_hash` — 批量哈希与 256-bit Blocked Bloom Filter — performance_simd.md §5.4

**`BM_BatchHashU32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 7,462.0 ns | 1,248.0 ns (**5.98×**) |
| `65536` | 121.3 us | 24.71 us (**4.91×**) |
| `1048576` | 1.969 ms | 513.3 us (**3.84×**) |

**`BM_BatchHashU64`** (baseline: `MurmurScalar`)

| Args | `MurmurScalar` (baseline) | `CRC32HW` | `SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 7,578.0 ns | 3,916.0 ns (**1.94×**) | 3,320.0 ns (**2.28×**) |
| `65536` | 126.8 us | 65.26 us (**1.94×**) | 58.06 us (**2.18×**) |
| `1048576` | 2.213 ms | 1.437 ms (**1.54×**) | 1.217 ms (**1.82×**) |

**`BM_BlockedBloom`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `100000/1` | 4.392 ms | 764.6 us (**5.74×**) |
| `100000/50` | 3.218 ms | 755.3 us (**4.26×**) |
| `100000/100` | 1.972 ms | 759.1 us (**2.60×**) |

**`BM_HashBytes`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `CRC32HW` | `SIMDStripe` | `XXH3` |
| :--- | ---: | ---: | ---: | ---: |
| `256` | 61.00 ns | 13.60 ns (**4.49×**) | 22.30 ns (**2.74×**) | 32.60 ns (**1.87×**) |
| `4096` | 1,181.0 ns | 203.0 ns (**5.82×**) | 155.0 ns (**7.62×**) | 516.0 ns (**2.29×**) |
| `65536` | 19.21 us | 3,183.0 ns (**6.03×**) | 2,629.0 ns (**7.31×**) | 8,854.0 ns (**2.17×**) |

### `bench_filter_encoding` — 列式 Filter、SelectionVector 与 Parquet 编解码 — performance_simd.md §5.5

**`BM_BitUnpack`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4` | 858.4 us | 44.68 us (**19.21×**) |
| `8` | 863.5 us | 50.00 us (**17.27×**) |
| `12` | 856.6 us | 66.99 us (**12.79×**) |
| `16` | 859.2 us | 59.09 us (**14.54×**) |

**`BM_ByteStreamSplitDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 6,425.0 ns | 613.0 ns (**10.48×**) |
| `65536` | 113.8 us | 10.03 us (**11.34×**) |
| `262144` | 470.9 us | 82.97 us (**5.68×**) |

**`BM_DeltaDecode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `4096` | 3,093.0 ns | 2,220.0 ns (**1.39×**) |
| `65536` | 53.33 us | 40.10 us (**1.33×**) |
| `262144` | 256.0 us | 205.1 us (**1.25×**) |

**`BM_FilterI32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 397.0 us | 69.54 us (**5.71×**) |
| `10` | 613.3 us | 240.9 us (**2.55×**) |
| `50` | 1.492 ms | 108.3 us (**13.78×**) |
| `90` | 499.3 us | 253.9 us (**1.97×**) |
| `99` | 238.5 us | 103.4 us (**2.31×**) |

**`BM_SelectionVector`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `1` | 393.7 us | 59.59 us (**6.61×**) |
| `10` | 598.1 us | 188.7 us (**3.17×**) |
| `50` | 1.449 ms | 74.36 us (**19.48×**) |
| `90` | 517.3 us | 73.11 us (**7.08×**) |

### `bench_text_parsing` — 文本解析 JSON/CSV/UTF-8/Base64 (simdjson, simdutf, Arrow CSV) — performance_simd.md §5.8

#### JSON (simdjson / nlohmann)

**`BM_JSON_Simdjson_DOM`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 199.3 us | 87.92 us (**2.27×**) |
| `2097152` | 6.744 ms | 2.997 ms (**2.25×**) |

**`BM_JSON_Simdjson_Minify`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 124.4 us | 7,320.0 ns (**17.00×**) |
| `2097152` | 4.119 ms | 270.7 us (**15.22×**) |

**`BM_JSON_Simdjson_OnDemand`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536` | 108.2 us | 44.96 us (**2.41×**) |
| `2097152` | 3.566 ms | 1.410 ms (**2.53×**) |

#### CSV (Arrow CSV / 结构扫描)

**`BM_CSV_StructuralScan`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `262144/0` | 609.7 us | 76.40 us (**7.98×**) |
| `262144/1` | 444.6 us | 38.18 us (**11.65×**) |
| `2097152/0` | 4.875 ms | 716.4 us (**6.80×**) |
| `2097152/1` | 3.579 ms | 395.5 us (**9.05×**) |

#### UTF-8 校验与转码 (simdutf / Arrow)

**`BM_UTF8_ToUTF16_Simdutf`** (baseline: `Fallback`)

| Args | `Fallback` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `65536/0` | 31.07 us | 4,519.0 ns (**6.88×**) |
| `65536/1` | 138.5 us | 84.28 us (**1.64×**) |

**`BM_UTF8_Validate`** (baseline: `ScalarDFA`)

| Args | `ScalarDFA` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` | `Arrow` |
| :--- | ---: | ---: | ---: | ---: |
| `4096/0` | 3,204.0 ns | 240.0 ns (**13.35×**) | 68.00 ns (**47.12×**) | 413.0 ns (**7.76×**) |
| `4096/1` | 6,046.0 ns | 5,987.0 ns (**1.01×**) | 460.0 ns (**13.14×**) | 3,141.0 ns (**1.92×**) |
| `65536/0` | 51.18 us | 3,726.0 ns (**13.74×**) | 988.0 ns (**51.80×**) | 6,470.0 ns (**7.91×**) |
| `65536/1` | 96.92 us | 95.79 us (**1.01×**) | 7,100.0 ns (**13.65×**) | 50.13 us (**1.93×**) |
| `1048576/0` | 832.4 us | 62.69 us (**13.28×**) | 21.85 us (**38.10×**) | 106.5 us (**7.82×**) |
| `1048576/1` | 1.565 ms | 1.519 ms (**1.03×**) | 116.3 us (**13.46×**) | 808.5 us (**1.94×**) |

#### Base64 (simdutf)

**`BM_Base64_Decode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 4,552.0 ns | 2,225.0 ns (**2.05×**) | 454.0 ns (**10.03×**) |
| `65536` | 71.23 us | 35.29 us (**2.02×**) | 7,354.0 ns (**9.69×**) |
| `1048576` | 1.098 ms | 595.3 us (**1.84×**) | 130.9 us (**8.39×**) |

**`BM_Base64_Encode`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `Simdutf_Fallback` | `Simdutf_SIMD` |
| :--- | ---: | ---: | ---: |
| `4096` | 3,600.0 ns | 1,890.0 ns (**1.90×**) | 358.0 ns (**10.06×**) |
| `65536` | 57.22 us | 29.64 us (**1.93×**) | 5,606.0 ns (**10.21×**) |
| `1048576` | 929.1 us | 486.3 us (**1.91×**) | 105.7 us (**8.79×**) |

### `bench_hash_libs` — 哈希库 XXH3/HighwayHash/Arrow Hashing32/64 — performance_simd.md §5.9

#### 单块输入吞吐

**`BM_HashLib_HighwayHash256`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 588.0 ns | 74.60 ns (**7.88×**) |
| `4096` | 4,668.0 ns | 483.0 ns (**9.66×**) |
| `65536` | 70.75 us | 7,092.0 ns (**9.98×**) |
| `1048576` | 1.120 ms | 114.5 us (**9.78×**) |

**`BM_HashLib_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `SSE41` | `AVX2` | `Dispatch` |
| :--- | ---: | ---: | ---: | ---: |
| `16` | 201.0 ns | 23.80 ns (**8.45×**) | 18.70 ns (**10.75×**) | - |
| `64` | 223.0 ns | 28.20 ns (**7.91×**) | 20.20 ns (**11.04×**) | 21.90 ns (**10.18×**) |
| `256` | 419.0 ns | 59.10 ns (**7.09×**) | 41.30 ns (**10.15×**) | - |
| `1024` | 1,221.0 ns | 177.0 ns (**6.90×**) | 127.0 ns (**9.61×**) | - |
| `4096` | 4,381.0 ns | 674.0 ns (**6.50×**) | 462.0 ns (**9.48×**) | 459.0 ns (**9.54×**) |
| `65536` | 66.55 us | 10.29 us (**6.47×**) | 7,304.0 ns (**9.11×**) | 7,159.0 ns (**9.30×**) |
| `1048576` | 1.084 ms | 166.5 us (**6.51×**) | 121.5 us (**8.92×**) | - |

**`BM_HashLib_XXH3_128`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `256` | 49.30 ns | 29.40 ns (**1.68×**) |
| `4096` | 531.0 ns | 158.0 ns (**3.36×**) |
| `65536` | 8,238.0 ns | 2,420.0 ns (**3.40×**) |
| `1048576` | 132.7 us | 41.09 us (**3.23×**) |

**`BM_HashLib_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SSE2` | `AVX2` |
| :--- | ---: | ---: | ---: |
| `16` | 5.040 ns | 5.050 ns (**1.00×**) | 5.120 ns (**0.98×**) |
| `64` | 10.10 ns | 10.40 ns (**0.97×**) | 9.410 ns (**1.07×**) |
| `256` | 43.80 ns | 26.90 ns (**1.63×**) | 19.10 ns (**2.29×**) |
| `1024` | 133.0 ns | 77.60 ns (**1.71×**) | 45.00 ns (**2.96×**) |
| `4096` | 520.0 ns | 290.0 ns (**1.79×**) | 151.0 ns (**3.44×**) |
| `65536` | 8,196.0 ns | 4,537.0 ns (**1.81×**) | 2,411.0 ns (**3.40×**) |
| `1048576` | 132.7 us | 73.83 us (**1.80×**) | 42.02 us (**3.16×**) |

#### 定长批量键

**`BM_BatchFixed_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8` | 43.06 us | 44.63 us (**0.96×**) |
| `16` | 456.9 us | 173.1 us (**2.64×**) |
| `24` | 736.5 us | 258.2 us (**2.85×**) |
| `32` | 738.2 us | 263.3 us (**2.80×**) |
| `64` | 1.052 ms | 451.2 us (**2.33×**) |

**`BM_BatchFixed_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 13.71 ms | 1.228 ms (**11.16×**) |
| `16` | 13.34 ms | 1.253 ms (**10.65×**) |
| `24` | 13.43 ms | 1.269 ms (**10.58×**) |
| `32` | 12.58 ms | 1.068 ms (**11.79×**) |
| `64` | 15.01 ms | 1.346 ms (**11.15×**) |

**`BM_BatchFixed_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 206.5 us | 337.7 us (**0.61×**) |
| `16` | 172.0 us | 342.9 us (**0.50×**) |
| `24` | 238.3 us | 443.7 us (**0.54×**) |
| `32` | 241.2 us | 446.3 us (**0.54×**) |
| `64` | 449.3 us | 639.3 us (**0.70×**) |

#### 变长批量键

**`BM_BatchVarLen_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `8/32` | 1.412 ms | 693.3 us (**2.04×**) |
| `32/96` | 2.085 ms | 1.109 ms (**1.88×**) |
| `64/256` | 3.624 ms | 2.325 ms (**1.56×**) |

**`BM_BatchVarLen_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 14.00 ms | 1.549 ms (**9.04×**) |
| `32/96` | 18.70 ms | 2.055 ms (**9.10×**) |
| `64/256` | 26.07 ms | 2.910 ms (**8.96×**) |

**`BM_BatchVarLen_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8/32` | 608.1 us | 655.9 us (**0.93×**) |
| `32/96` | 1.047 ms | 1.037 ms (**1.01×**) |
| `64/256` | 2.302 ms | 2.185 ms (**1.05×**) |

### `bench_hash_aggregate` — HashAggregate 与条件聚合 — performance_simd.md §5.7

**`BM_ConditionalSum`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `10` | 2.415 ms | 243.0 us (**9.94×**) |
| `50` | 5.938 ms | 247.2 us (**24.02×**) |
| `90` | 2.099 ms | 238.0 us (**8.82×**) |

**`BM_HashAgg`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `ClickHouseStyle` | `DorisSwissStyle` |
| :--- | ---: | ---: | ---: |
| `1000/0` | 16.50 ms | 3.330 ms (**4.95×**) | 8.980 ms (**1.84×**) |
| `1000/1` | 17.00 ms | 16.00 ms (**1.06×**) | 9.060 ms (**1.88×**) |
| `50000/1` | 50.90 ms | 27.30 ms (**1.86×**) | 27.60 ms (**1.84×**) |
| `300000/1` | 428.0 ms | 78.30 ms (**5.47×**) | 70.50 ms (**6.07×**) |

### `bench_hash_join` — HashJoin (Doris/SwissTable + Bloom) — performance_simd.md §5.7

**`BM_HashJoin`** (baseline: `ScalarStdMap`)

| Args | `ScalarStdMap` (baseline) | `Doris_NoBloom` | `Doris_WithSIMDBloom` | `SwissSIMD_NoBloom` | `SwissSIMD_WithSIMDBloom` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `1` | 97.60 ms | 18.10 ms (**5.39×**) | 7.490 ms (**13.03×**) | 11.50 ms (**8.49×**) | 8.860 ms (**11.02×**) |
| `20` | 89.20 ms | 22.00 ms (**4.05×**) | 12.60 ms (**7.08×**) | 15.00 ms (**5.95×**) | 13.10 ms (**6.81×**) |
| `100` | 86.70 ms | 29.10 ms (**2.98×**) | 32.00 ms (**2.71×**) | 27.90 ms (**3.11×**) | 31.60 ms (**2.74×**) |

### `bench_hash_libs_batch512` — 哈希库 512B 批键补测 (legacy) — performance_simd.md §5.9

**`BM_BatchFixed_Arrow_Hashing32`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `SIMD` |
| :--- | ---: | ---: |
| `512` | 8.215 ms | 6.459 ms (**1.27×**) |

**`BM_BatchFixed_HighwayHash64`** (baseline: `Portable`)

| Args | `Portable` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `512` | 45.25 ms | 6.246 ms (**7.24×**) |

**`BM_BatchFixed_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `512` | 5.952 ms | 3.788 ms (**1.57×**) |

### `bench_hash_libs_batch_xxh3` — 哈希库 XXH3 批键补测 (legacy) — performance_simd.md §5.9

**`BM_BatchFixed_XXH3_64`** (baseline: `Scalar`)

| Args | `Scalar` (baseline) | `AVX2` |
| :--- | ---: | ---: |
| `8` | 188.6 us | 259.2 us (**0.73×**) |
| `16` | 210.3 us | 233.9 us (**0.90×**) |
| `24` | 226.5 us | 417.6 us (**0.54×**) |
| `32` | 196.3 us | 413.8 us (**0.47×**) |
| `64` | 407.8 us | 604.5 us (**0.67×**) |

### 5.3 Unpaired Families / Cases

- **`bench_text_parsing`** (4): `BM_CSV_Arrow_BlockParser`, `BM_CSV_Arrow_TableReader`, `BM_CSV_Scalar_Parse`, `BM_JSON_Nlohmann_ParseSum`
- **`bench_hash_libs`** (8): `BM_BatchFixed_Arrow_Hashing64_Scalar`, `BM_BatchVarLen_Arrow_ComputeStringHash`, `BM_BatchVarLen_Arrow_Hashing64_Scalar`, `BM_HashLib_Arrow_ComputeStringHash`, `BM_HashLib_CRC32C_HW`, `BM_HashLib_SipHash24_Scalar`, `BM_HashLib_XXH32`, `BM_HashLib_XXH64`
- **`bench_hash_libs_batch512`** (1): `BM_BatchFixed_Arrow_Hashing64_Scalar`

## 6. Full Per-Suite Statistical Tables

### `bench_compute` (36 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_SumI64_Scalar/4096` | 2,060.00 ns | 2,060.0 ns | - | 2,071.00 ns | - | 14.82 GiB/s | - | - |
| `BM_SumI64_Scalar/65536` | 32.94 us | 32.94 us | - | 32.98 us | - | 14.82 GiB/s | - | - |
| `BM_SumI64_Scalar/1048576` | 594.67 us | 594.7 us | - | 597.02 us | - | 13.14 GiB/s | - | - |
| `BM_SumI64_SIMD/4096` | 411.00 ns | 411.0 ns | - | 412.00 ns | - | 74.21 GiB/s | - | - |
| `BM_SumI64_SIMD/65536` | 7,008.00 ns | 7,008.0 ns | - | 7,039.00 ns | - | 69.67 GiB/s | - | - |
| `BM_SumI64_SIMD/1048576` | 382.75 us | 382.8 us | - | 384.40 us | - | 20.41 GiB/s | - | - |
| `BM_DotF32_Scalar/4096` | 6,385.00 ns | 6,385.0 ns | - | 6,392.00 ns | - | 4.78 GiB/s | - | - |
| `BM_DotF32_Scalar/65536` | 101.95 us | 102.0 us | - | 102.08 us | - | 4.79 GiB/s | - | - |
| `BM_DotF32_Scalar/1048576` | 1.68 ms | 1.681 ms | - | 1.71 ms | - | 4.65 GiB/s | - | - |
| `BM_DotF32_SIMD/4096` | 315.00 ns | 315.0 ns | - | 320.00 ns | - | 96.89 GiB/s | - | - |
| `BM_DotF32_SIMD/65536` | 7,470.00 ns | 7,470.0 ns | - | 7,487.00 ns | - | 65.36 GiB/s | - | - |
| `BM_DotF32_SIMD/1048576` | 370.06 us | 370.1 us | - | 381.65 us | - | 21.11 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/4096` | 3,250.00 ns | 3,250.0 ns | - | 3,329.00 ns | - | 4.69 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/65536` | 51.66 us | 51.66 us | - | 52.64 us | - | 4.73 GiB/s | - | - |
| `BM_MinMaxI32_Scalar/1048576` | 839.18 us | 839.2 us | - | 839.80 us | - | 4.65 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/4096` | 428.00 ns | 428.0 ns | - | 429.00 ns | - | 35.63 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/65536` | 11.09 us | 11.09 us | - | 11.10 us | - | 22.02 GiB/s | - | - |
| `BM_MinMaxI32_SIMD/1048576` | 221.62 us | 221.6 us | - | 231.43 us | - | 17.63 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/4096` | 3,297.00 ns | 3,297.0 ns | - | 3,406.00 ns | - | 13.88 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/65536` | 57.58 us | 57.58 us | - | 57.95 us | - | 12.72 GiB/s | - | - |
| `BM_SaxpyF32_Scalar/1048576` | 1.05 ms | 1.048 ms | - | 1.06 ms | - | 11.18 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/4096` | 428.00 ns | 428.0 ns | - | 457.00 ns | - | 106.96 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/65536` | 9,810.00 ns | 9,810.0 ns | - | 9,858.00 ns | - | 74.66 GiB/s | - | - |
| `BM_SaxpyF32_SIMD/1048576` | 367.12 us | 367.1 us | - | 367.58 us | - | 31.92 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/4096` | 2,449.00 ns | 2,449.0 ns | - | 2,450.00 ns | - | 7.79 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/65536` | 39.12 us | 39.12 us | - | 39.15 us | - | 7.80 GiB/s | - | - |
| `BM_CmpGtI32_Scalar/1048576` | 663.71 us | 663.7 us | - | 667.03 us | - | 7.36 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/4096` | 243.00 ns | 243.0 ns | - | 243.00 ns | - | 78.48 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/65536` | 6,242.00 ns | 6,242.0 ns | - | 6,245.00 ns | - | 48.89 GiB/s | - | - |
| `BM_CmpGtI32_SIMD/1048576` | 226.62 us | 226.6 us | - | 228.30 us | - | 21.55 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/4096` | 2,285.00 ns | 2,285.0 ns | - | 2,317.00 ns | - | 13.36 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/65536` | 39.12 us | 39.12 us | - | 40.13 us | - | 12.48 GiB/s | - | - |
| `BM_PrefixSumI32_Scalar/1048576` | 707.78 us | 707.8 us | - | 717.79 us | - | 11.04 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/4096` | 1,973.00 ns | 1,973.0 ns | - | 1,979.00 ns | - | 15.47 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/65536` | 33.49 us | 33.49 us | - | 33.77 us | - | 14.58 GiB/s | - | - |
| `BM_PrefixSumI32_SIMD/1048576` | 590.46 us | 590.5 us | - | 592.34 us | - | 13.23 GiB/s | - | - |

### `bench_memory` (42 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Memcpy_Scalar/256` | 35.50 ns | 35.50 ns | - | 35.80 ns | - | 6.71 GiB/s | - | - |
| `BM_Memcpy_Scalar/16384` | 1,623.00 ns | 1,623.0 ns | - | 1,624.00 ns | - | 9.40 GiB/s | - | - |
| `BM_Memcpy_Scalar/1048576` | 108.20 us | 108.2 us | - | 110.43 us | - | 9.03 GiB/s | - | - |
| `BM_Memcpy_SIMD/256` | 5.26 ns | 5.260 ns | - | 5.40 ns | - | 45.37 GiB/s | - | - |
| `BM_Memcpy_SIMD/16384` | 318.00 ns | 318.0 ns | - | 327.00 ns | - | 48.04 GiB/s | - | - |
| `BM_Memcpy_SIMD/1048576` | 79.17 us | 79.17 us | - | 79.44 us | - | 12.34 GiB/s | - | - |
| `BM_Memcpy_Libc/256` | 5.80 ns | 5.800 ns | - | 5.90 ns | - | 41.09 GiB/s | - | - |
| `BM_Memcpy_Libc/16384` | 179.00 ns | 179.0 ns | - | 179.00 ns | - | 85.46 GiB/s | - | - |
| `BM_Memcpy_Libc/1048576` | 58.54 us | 58.54 us | - | 58.92 us | - | 16.68 GiB/s | - | - |
| `BM_Memset_Scalar/256` | 37.10 ns | 37.10 ns | - | 37.60 ns | - | 6.43 GiB/s | - | - |
| `BM_Memset_Scalar/16384` | 1,615.00 ns | 1,615.0 ns | - | 1,616.00 ns | - | 9.45 GiB/s | - | - |
| `BM_Memset_Scalar/1048576` | 103.88 us | 103.9 us | - | 104.72 us | - | 9.40 GiB/s | - | - |
| `BM_Memset_SIMD/256` | 4.47 ns | 4.470 ns | - | 4.47 ns | - | 53.33 GiB/s | - | - |
| `BM_Memset_SIMD/16384` | 202.00 ns | 202.0 ns | - | 202.00 ns | - | 75.71 GiB/s | - | - |
| `BM_Memset_SIMD/1048576` | 33.13 us | 33.13 us | - | 33.43 us | - | 29.48 GiB/s | - | - |
| `BM_Memset_Libc/256` | 4.75 ns | 4.750 ns | - | 4.81 ns | - | 50.18 GiB/s | - | - |
| `BM_Memset_Libc/16384` | 114.00 ns | 114.0 ns | - | 115.00 ns | - | 133.65 GiB/s | - | - |
| `BM_Memset_Libc/1048576` | 41.94 us | 41.94 us | - | 42.14 us | - | 23.29 GiB/s | - | - |
| `BM_Memcmp_Scalar/256` | 143.00 ns | 143.0 ns | - | 144.00 ns | - | 3.34 GiB/s | - | - |
| `BM_Memcmp_Scalar/16384` | 8,127.00 ns | 8,127.0 ns | - | 8,214.00 ns | - | 3.76 GiB/s | - | - |
| `BM_Memcmp_Scalar/262144` | 130.18 us | 130.2 us | - | 131.57 us | - | 3.75 GiB/s | - | - |
| `BM_Memcmp_SIMD/256` | 8.56 ns | 8.560 ns | - | 8.57 ns | - | 55.70 GiB/s | - | - |
| `BM_Memcmp_SIMD/16384` | 410.00 ns | 410.0 ns | - | 410.00 ns | - | 74.51 GiB/s | - | - |
| `BM_Memcmp_SIMD/262144` | 7,575.00 ns | 7,575.0 ns | - | 7,584.00 ns | - | 64.46 GiB/s | - | - |
| `BM_Memcmp_Libc/256` | 7.44 ns | 7.440 ns | - | 7.48 ns | - | 64.13 GiB/s | - | - |
| `BM_Memcmp_Libc/16384` | 220.00 ns | 220.0 ns | - | 221.00 ns | - | 138.69 GiB/s | - | - |
| `BM_Memcmp_Libc/262144` | 7,936.00 ns | 7,936.0 ns | - | 7,965.00 ns | - | 61.53 GiB/s | - | - |
| `BM_Memchr_Scalar/256` | 214.00 ns | 214.0 ns | - | 214.00 ns | - | 1.12 GiB/s | - | - |
| `BM_Memchr_Scalar/16384` | 12.77 us | 12.77 us | - | 12.77 us | - | 1.20 GiB/s | - | - |
| `BM_Memchr_Scalar/262144` | 204.76 us | 204.8 us | - | 204.81 us | - | 1.19 GiB/s | - | - |
| `BM_Memchr_SIMD/256` | 8.74 ns | 8.740 ns | - | 8.74 ns | - | 27.28 GiB/s | - | - |
| `BM_Memchr_SIMD/16384` | 422.00 ns | 422.0 ns | - | 422.00 ns | - | 36.20 GiB/s | - | - |
| `BM_Memchr_SIMD/262144` | 6,533.00 ns | 6,533.0 ns | - | 6,538.00 ns | - | 37.37 GiB/s | - | - |
| `BM_Memchr_Libc/256` | 8.60 ns | 8.600 ns | - | 8.61 ns | - | 27.71 GiB/s | - | - |
| `BM_Memchr_Libc/16384` | 167.00 ns | 167.0 ns | - | 167.00 ns | - | 91.60 GiB/s | - | - |
| `BM_Memchr_Libc/262144` | 3,835.00 ns | 3,835.0 ns | - | 3,836.00 ns | - | 63.66 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/4096` | 3,753.00 ns | 3,753.0 ns | - | 3,755.00 ns | - | 3.05 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/65536` | 61.13 us | 61.13 us | - | 61.15 us | - | 3.00 GiB/s | - | - |
| `BM_BitmapAndPopcount_Scalar/1048576` | 989.14 us | 989.1 us | - | 990.25 us | - | 2.96 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/4096` | 210.00 ns | 210.0 ns | - | 211.00 ns | - | 54.37 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/65536` | 3,890.00 ns | 3,890.0 ns | - | 3,894.00 ns | - | 47.08 GiB/s | - | - |
| `BM_BitmapAndPopcount_SIMD/1048576` | 129.70 us | 129.7 us | - | 129.77 us | - | 22.59 GiB/s | - | - |

### `bench_string` (37 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Strlen_Scalar/64` | 30.90 ns | 30.90 ns | - | 30.90 ns | - | 1.93 GiB/s | - | - |
| `BM_Strlen_Scalar/1024` | 522.00 ns | 522.0 ns | - | 523.00 ns | - | 1.83 GiB/s | - | - |
| `BM_Strlen_Scalar/65536` | 32.92 us | 32.92 us | - | 32.93 us | - | 1.85 GiB/s | - | - |
| `BM_Strlen_SIMD/64` | 3.50 ns | 3.500 ns | - | 3.52 ns | - | 17.03 GiB/s | - | - |
| `BM_Strlen_SIMD/1024` | 17.50 ns | 17.50 ns | - | 17.50 ns | - | 54.63 GiB/s | - | - |
| `BM_Strlen_SIMD/65536` | 1,203.00 ns | 1,203.0 ns | - | 1,205.00 ns | - | 50.75 GiB/s | - | - |
| `BM_Strlen_Libc/64` | 3.85 ns | 3.850 ns | - | 3.85 ns | - | 15.47 GiB/s | - | - |
| `BM_Strlen_Libc/1024` | 13.70 ns | 13.70 ns | - | 13.70 ns | - | 69.79 GiB/s | - | - |
| `BM_Strlen_Libc/65536` | 838.00 ns | 838.0 ns | - | 847.00 ns | - | 72.84 GiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1024` | 1,208.00 ns | 1,208.0 ns | - | 1,209.00 ns | - | 808.45 MiB/s | - | - |
| `BM_ToLowerAscii_Scalar/65536` | 76.44 us | 76.44 us | - | 76.47 us | - | 817.61 MiB/s | - | - |
| `BM_ToLowerAscii_Scalar/1048576` | 1.25 ms | 1.248 ms | - | 1.25 ms | - | 801.01 MiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1024` | 44.90 ns | 44.90 ns | - | 45.00 ns | - | 21.22 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/65536` | 2,870.00 ns | 2,870.0 ns | - | 2,871.00 ns | - | 21.26 GiB/s | - | - |
| `BM_ToLowerAscii_SIMD/1048576` | 78.02 us | 78.02 us | - | 78.06 us | - | 12.52 GiB/s | - | - |
| `BM_IsAscii_Scalar/1024` | 517.00 ns | 517.0 ns | - | 518.00 ns | - | 1.84 GiB/s | - | - |
| `BM_IsAscii_Scalar/65536` | 32.48 us | 32.48 us | - | 32.49 us | - | 1.88 GiB/s | - | - |
| `BM_IsAscii_Scalar/1048576` | 532.14 us | 532.1 us | - | 532.48 us | - | 1.84 GiB/s | - | - |
| `BM_IsAscii_SIMD/1024` | 19.40 ns | 19.40 ns | - | 19.40 ns | - | 49.16 GiB/s | - | - |
| `BM_IsAscii_SIMD/65536` | 848.00 ns | 848.0 ns | - | 848.00 ns | - | 71.98 GiB/s | - | - |
| `BM_IsAscii_SIMD/1048576` | 21.21 us | 21.21 us | - | 21.22 us | - | 46.04 GiB/s | - | - |
| `BM_CountChar_Scalar/4096` | 4,840.00 ns | 4,840.0 ns | - | 4,868.00 ns | - | 807.13 MiB/s | - | - |
| `BM_CountChar_Scalar/65536` | 77.45 us | 77.45 us | - | 77.48 us | - | 806.97 MiB/s | - | - |
| `BM_CountChar_Scalar/1048576` | 1.25 ms | 1.253 ms | - | 1.25 ms | - | 798.10 MiB/s | - | - |
| `BM_CountChar_SIMD/4096` | 90.40 ns | 90.40 ns | - | 90.50 ns | - | 42.19 GiB/s | - | - |
| `BM_CountChar_SIMD/65536` | 1,645.00 ns | 1,645.0 ns | - | 1,647.00 ns | - | 37.09 GiB/s | - | - |
| `BM_CountChar_SIMD/1048576` | 31.29 us | 31.29 us | - | 31.34 us | - | 31.21 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1024` | 773.00 ns | 773.0 ns | - | 774.00 ns | - | 1.23 GiB/s | - | - |
| `BM_SubstrFind_Scalar/65536` | 43.62 us | 43.62 us | - | 43.64 us | - | 1.40 GiB/s | - | - |
| `BM_SubstrFind_Scalar/1048576` | 702.20 us | 702.2 us | - | 704.50 us | - | 1.39 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1024` | 47.20 ns | 47.20 ns | - | 47.50 ns | - | 20.21 GiB/s | - | - |
| `BM_SubstrFind_SIMD/65536` | 3,216.00 ns | 3,216.0 ns | - | 3,220.00 ns | - | 18.98 GiB/s | - | - |
| `BM_SubstrFind_SIMD/1048576` | 53.58 us | 53.58 us | - | 53.63 us | - | 18.23 GiB/s | - | - |
| `BM_HexEncode_Scalar/1024` | 1,211.00 ns | 1,211.0 ns | - | 1,212.00 ns | - | 806.41 MiB/s | - | - |
| `BM_HexEncode_Scalar/65536` | 76.76 us | 76.76 us | - | 76.89 us | - | 814.21 MiB/s | - | - |
| `BM_HexEncode_SIMD/1024` | 101.00 ns | 101.0 ns | - | 101.00 ns | - | 9.42 GiB/s | - | - |
| `BM_HexEncode_SIMD/65536` | 6,377.00 ns | 6,377.0 ns | - | 6,382.00 ns | - | 9.57 GiB/s | - | - |

### `bench_hash` (33 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BatchHashU64_MurmurScalar/4096` | 7,578.00 ns | 7,578.0 ns | - | 7,583.00 ns | - | 4.03 GiB/s | 540.48 M/s | - |
| `BM_BatchHashU64_MurmurScalar/65536` | 126.81 us | 126.8 us | - | 126.93 us | - | 3.85 GiB/s | 516.78 M/s | - |
| `BM_BatchHashU64_MurmurScalar/1048576` | 2.21 ms | 2.213 ms | - | 2.22 ms | - | 3.53 GiB/s | 473.76 M/s | - |
| `BM_BatchHashU64_CRC32HW/4096` | 3,916.00 ns | 3,916.0 ns | - | 3,919.00 ns | - | 7.79 GiB/s | 1.05 G/s | - |
| `BM_BatchHashU64_CRC32HW/65536` | 65.26 us | 65.26 us | - | 65.32 us | - | 7.48 GiB/s | 1.00 G/s | - |
| `BM_BatchHashU64_CRC32HW/1048576` | 1.44 ms | 1.437 ms | - | 1.44 ms | - | 5.44 GiB/s | 729.63 M/s | - |
| `BM_BatchHashU64_SIMD/4096` | 3,320.00 ns | 3,320.0 ns | - | 3,322.00 ns | - | 9.19 GiB/s | 1.23 G/s | - |
| `BM_BatchHashU64_SIMD/65536` | 58.06 us | 58.06 us | - | 58.10 us | - | 8.41 GiB/s | 1.13 G/s | - |
| `BM_BatchHashU64_SIMD/1048576` | 1.22 ms | 1.217 ms | - | 1.22 ms | - | 6.42 GiB/s | 861.50 M/s | - |
| `BM_BatchHashU32_Scalar/4096` | 7,462.00 ns | 7,462.0 ns | - | 7,557.00 ns | - | 2.04 GiB/s | 548.95 M/s | - |
| `BM_BatchHashU32_Scalar/65536` | 121.33 us | 121.3 us | - | 121.48 us | - | 2.01 GiB/s | 540.13 M/s | - |
| `BM_BatchHashU32_Scalar/1048576` | 1.97 ms | 1.969 ms | - | 1.97 ms | - | 1.98 GiB/s | 532.42 M/s | - |
| `BM_BatchHashU32_SIMD/4096` | 1,248.00 ns | 1,248.0 ns | - | 1,248.00 ns | - | 12.23 GiB/s | 3.28 G/s | - |
| `BM_BatchHashU32_SIMD/65536` | 24.71 us | 24.71 us | - | 24.74 us | - | 9.88 GiB/s | 2.65 G/s | - |
| `BM_BatchHashU32_SIMD/1048576` | 513.31 us | 513.3 us | - | 513.77 us | - | 7.61 GiB/s | 2.04 G/s | - |
| `BM_HashBytes_Scalar/256` | 61.00 ns | 61.00 ns | - | 61.10 ns | - | 3.91 GiB/s | - | - |
| `BM_HashBytes_Scalar/4096` | 1,181.00 ns | 1,181.0 ns | - | 1,181.00 ns | - | 3.23 GiB/s | - | - |
| `BM_HashBytes_Scalar/65536` | 19.21 us | 19.21 us | - | 19.23 us | - | 3.18 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/256` | 13.60 ns | 13.60 ns | - | 13.60 ns | - | 17.51 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/4096` | 203.00 ns | 203.0 ns | - | 203.00 ns | - | 18.79 GiB/s | - | - |
| `BM_HashBytes_CRC32HW/65536` | 3,183.00 ns | 3,183.0 ns | - | 3,184.00 ns | - | 19.18 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/256` | 22.30 ns | 22.30 ns | - | 22.30 ns | - | 10.69 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/4096` | 155.00 ns | 155.0 ns | - | 155.00 ns | - | 24.64 GiB/s | - | - |
| `BM_HashBytes_SIMDStripe/65536` | 2,629.00 ns | 2,629.0 ns | - | 2,637.00 ns | - | 23.22 GiB/s | - | - |
| `BM_HashBytes_XXH3/256` | 32.60 ns | 32.60 ns | - | 32.60 ns | - | 7.32 GiB/s | - | - |
| `BM_HashBytes_XXH3/4096` | 516.00 ns | 516.0 ns | - | 518.00 ns | - | 7.40 GiB/s | - | - |
| `BM_HashBytes_XXH3/65536` | 8,854.00 ns | 8,854.0 ns | - | 8,861.00 ns | - | 6.89 GiB/s | - | - |
| `BM_BlockedBloom_Scalar/100000/1` | 4.39 ms | 4.392 ms | - | 4.42 ms | - | - | 59.68 M/s | - |
| `BM_BlockedBloom_Scalar/100000/50` | 3.22 ms | 3.218 ms | - | 3.23 ms | - | - | 81.46 M/s | - |
| `BM_BlockedBloom_Scalar/100000/100` | 1.97 ms | 1.972 ms | - | 2.00 ms | - | - | 132.94 M/s | - |
| `BM_BlockedBloom_SIMD/100000/1` | 764.59 us | 764.6 us | - | 772.57 us | - | - | 342.86 M/s | - |
| `BM_BlockedBloom_SIMD/100000/50` | 755.30 us | 755.3 us | - | 757.02 us | - | - | 347.07 M/s | - |
| `BM_BlockedBloom_SIMD/100000/100` | 759.12 us | 759.1 us | - | 760.61 us | - | - | 345.33 M/s | - |

### `bench_filter_encoding` (38 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_FilterI32_Scalar/1` | 397.04 us | 397.0 us | - | 397.58 us | - | - | 660.25 M/s | - |
| `BM_FilterI32_Scalar/10` | 613.30 us | 613.3 us | - | 623.15 us | - | - | 427.43 M/s | - |
| `BM_FilterI32_Scalar/50` | 1.49 ms | 1.492 ms | - | 1.51 ms | - | - | 175.68 M/s | - |
| `BM_FilterI32_Scalar/90` | 499.35 us | 499.3 us | - | 499.80 us | - | - | 524.97 M/s | - |
| `BM_FilterI32_Scalar/99` | 238.51 us | 238.5 us | - | 239.67 us | - | - | 1.10 G/s | - |
| `BM_FilterI32_SIMD/1` | 69.54 us | 69.54 us | - | 69.58 us | - | - | 3.77 G/s | - |
| `BM_FilterI32_SIMD/10` | 240.88 us | 240.9 us | - | 241.06 us | - | - | 1.09 G/s | - |
| `BM_FilterI32_SIMD/50` | 108.29 us | 108.3 us | - | 108.37 us | - | - | 2.42 G/s | - |
| `BM_FilterI32_SIMD/90` | 253.89 us | 253.9 us | - | 254.36 us | - | - | 1.03 G/s | - |
| `BM_FilterI32_SIMD/99` | 103.39 us | 103.4 us | - | 103.47 us | - | - | 2.54 G/s | - |
| `BM_SelectionVector_Scalar/1` | 393.72 us | 393.7 us | - | 393.88 us | - | - | 665.82 M/s | - |
| `BM_SelectionVector_Scalar/10` | 598.09 us | 598.1 us | - | 598.44 us | - | - | 438.31 M/s | - |
| `BM_SelectionVector_Scalar/50` | 1.45 ms | 1.449 ms | - | 1.45 ms | - | - | 180.93 M/s | - |
| `BM_SelectionVector_Scalar/90` | 517.31 us | 517.3 us | - | 525.73 us | - | - | 506.75 M/s | - |
| `BM_SelectionVector_SIMD/1` | 59.59 us | 59.59 us | - | 62.51 us | - | - | 4.40 G/s | - |
| `BM_SelectionVector_SIMD/10` | 188.75 us | 188.7 us | - | 193.28 us | - | - | 1.39 G/s | - |
| `BM_SelectionVector_SIMD/50` | 74.36 us | 74.36 us | - | 76.17 us | - | - | 3.53 G/s | - |
| `BM_SelectionVector_SIMD/90` | 73.11 us | 73.11 us | - | 73.84 us | - | - | 3.59 G/s | - |
| `BM_BitUnpack_Scalar/4` | 858.38 us | 858.4 us | - | 874.61 us | - | - | 305.39 M/s | - |
| `BM_BitUnpack_Scalar/8` | 863.47 us | 863.5 us | - | 889.01 us | - | - | 303.60 M/s | - |
| `BM_BitUnpack_Scalar/12` | 856.57 us | 856.6 us | - | 870.07 us | - | - | 306.04 M/s | - |
| `BM_BitUnpack_Scalar/16` | 859.21 us | 859.2 us | - | 879.40 us | - | - | 305.10 M/s | - |
| `BM_BitUnpack_SIMD/4` | 44.68 us | 44.68 us | - | 45.04 us | - | - | 5.87 G/s | - |
| `BM_BitUnpack_SIMD/8` | 50.00 us | 50.00 us | - | 50.62 us | - | - | 5.24 G/s | - |
| `BM_BitUnpack_SIMD/12` | 66.99 us | 66.99 us | - | 69.06 us | - | - | 3.91 G/s | - |
| `BM_BitUnpack_SIMD/16` | 59.09 us | 59.09 us | - | 59.41 us | - | - | 4.44 G/s | - |
| `BM_ByteStreamSplitDecode_Scalar/4096` | 6,425.00 ns | 6,425.0 ns | - | 6,460.00 ns | - | 2.38 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/65536` | 113.78 us | 113.8 us | - | 113.87 us | - | 2.15 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_Scalar/262144` | 470.87 us | 470.9 us | - | 471.32 us | - | 2.07 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/4096` | 613.00 ns | 613.0 ns | - | 614.00 ns | - | 24.88 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/65536` | 10.03 us | 10.03 us | - | 10.04 us | - | 24.33 GiB/s | - | - |
| `BM_ByteStreamSplitDecode_SIMD/262144` | 82.97 us | 82.97 us | - | 83.50 us | - | 11.77 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/4096` | 3,093.00 ns | 3,093.0 ns | - | 3,099.00 ns | - | 4.93 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/65536` | 53.33 us | 53.33 us | - | 53.37 us | - | 4.58 GiB/s | - | - |
| `BM_DeltaDecode_Scalar/262144` | 255.98 us | 256.0 us | - | 256.14 us | - | 3.81 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/4096` | 2,220.00 ns | 2,220.0 ns | - | 2,223.00 ns | - | 6.87 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/65536` | 40.10 us | 40.10 us | - | 40.13 us | - | 6.09 GiB/s | - | - |
| `BM_DeltaDecode_SIMD/262144` | 205.13 us | 205.1 us | - | 205.23 us | - | 4.76 GiB/s | - | - |

### `bench_text_parsing` (82 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_JSON_Nlohmann_ParseSum/65536` | 1.83 ms | 1.827 ms | - | 1.84 ms | - | 34.29 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Nlohmann_ParseSum/2097152` | 73.93 ms | 73.93 ms | - | 74.05 ms | - | 27.05 MiB/s | - | nlohmann_scalar |
| `BM_JSON_Simdjson_DOM_Fallback/65536` | 199.32 us | 199.3 us | - | 199.94 us | - | 314.39 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_Fallback/2097152` | 6.74 ms | 6.744 ms | - | 6.75 ms | - | 296.59 MiB/s | - | fallback |
| `BM_JSON_Simdjson_DOM_SIMD/65536` | 87.92 us | 87.92 us | - | 88.13 us | - | 712.69 MiB/s | - | haswell |
| `BM_JSON_Simdjson_DOM_SIMD/2097152` | 3.00 ms | 2.997 ms | - | 3.00 ms | - | 667.38 MiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_Fallback/65536` | 108.25 us | 108.2 us | - | 109.85 us | - | 578.88 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_Fallback/2097152` | 3.57 ms | 3.566 ms | - | 3.58 ms | - | 560.82 MiB/s | - | fallback |
| `BM_JSON_Simdjson_OnDemand_SIMD/65536` | 44.96 us | 44.96 us | - | 46.80 us | - | 1.36 GiB/s | - | haswell |
| `BM_JSON_Simdjson_OnDemand_SIMD/2097152` | 1.41 ms | 1.410 ms | - | 1.41 ms | - | 1.39 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_Fallback/65536` | 124.42 us | 124.4 us | - | 125.15 us | - | 503.64 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_Fallback/2097152` | 4.12 ms | 4.119 ms | - | 4.13 ms | - | 485.55 MiB/s | - | fallback |
| `BM_JSON_Simdjson_Minify_SIMD/65536` | 7,320.00 ns | 7,320.0 ns | - | 7,366.00 ns | - | 8.36 GiB/s | - | haswell |
| `BM_JSON_Simdjson_Minify_SIMD/2097152` | 270.73 us | 270.7 us | - | 272.42 us | - | 7.21 GiB/s | - | haswell |
| `BM_CSV_Scalar_Parse/262144/0` | 669.71 us | 669.7 us | - | 672.01 us | - | 373.33 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/262144/1` | 302.82 us | 302.8 us | - | 304.17 us | - | 825.81 MiB/s | - | quoted |
| `BM_CSV_Scalar_Parse/2097152/0` | 5.31 ms | 5.308 ms | - | 5.31 ms | - | 376.77 MiB/s | - | numeric |
| `BM_CSV_Scalar_Parse/2097152/1` | 2.45 ms | 2.448 ms | - | 2.46 ms | - | 817.03 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/262144/0` | 609.69 us | 609.7 us | - | 627.40 us | - | 410.08 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/262144/1` | 444.58 us | 444.6 us | - | 451.05 us | - | 562.48 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_Scalar/2097152/0` | 4.88 ms | 4.875 ms | - | 4.90 ms | - | 410.26 MiB/s | - | numeric |
| `BM_CSV_StructuralScan_Scalar/2097152/1` | 3.58 ms | 3.579 ms | - | 3.62 ms | - | 558.83 MiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/262144/0` | 76.40 us | 76.40 us | - | 76.89 us | - | 3.20 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/262144/1` | 38.18 us | 38.18 us | - | 38.45 us | - | 6.40 GiB/s | - | quoted |
| `BM_CSV_StructuralScan_SIMD/2097152/0` | 716.39 us | 716.4 us | - | 718.41 us | - | 2.73 GiB/s | - | numeric |
| `BM_CSV_StructuralScan_SIMD/2097152/1` | 395.55 us | 395.5 us | - | 396.28 us | - | 4.94 GiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 634.64 us | 634.6 us | - | 637.14 us | - | 393.95 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 619.17 us | 619.2 us | - | 624.50 us | - | 403.80 MiB/s | - | numeric_nul_fallback |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 521.61 us | 521.6 us | - | 521.75 us | - | 479.42 MiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 532.50 us | 532.5 us | - | 544.67 us | - | 469.62 MiB/s | - | quoted_nul_fallback |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.25 ms | 5.248 ms | - | 5.27 ms | - | 381.08 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.74 ms | 3.738 ms | - | 3.75 ms | - | 535.12 MiB/s | - | quoted |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.62 ms | 1.618 ms | - | 1.87 ms | - | 154.55 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/262144/1` | 1.00 ms | 1.002 ms | - | 1.18 ms | - | 249.63 MiB/s | - | quoted_typed |
| `BM_CSV_Arrow_TableReader/2097152/0` | 11.92 ms | 11.92 ms | - | 12.25 ms | - | 167.81 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.62 ms | 6.623 ms | - | 6.83 ms | - | 301.98 MiB/s | - | quoted_typed |
| `BM_UTF8_Validate_ScalarDFA/4096/0` | 3,204.00 ns | 3,204.0 ns | - | 3,214.00 ns | - | 1.19 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/65536/0` | 51.18 us | 51.18 us | - | 51.62 us | - | 1.19 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/1048576/0` | 832.38 us | 832.4 us | - | 839.41 us | - | 1.17 GiB/s | - | ascii |
| `BM_UTF8_Validate_ScalarDFA/4096/1` | 6,046.00 ns | 6,046.0 ns | - | 6,319.00 ns | - | 646.05 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/65536/1` | 96.92 us | 96.92 us | - | 97.79 us | - | 644.84 MiB/s | - | multilingual |
| `BM_UTF8_Validate_ScalarDFA/1048576/1` | 1.56 ms | 1.565 ms | - | 1.58 ms | - | 639.13 MiB/s | - | multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/0` | 240.00 ns | 240.0 ns | - | 242.00 ns | - | 15.86 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/0` | 3,726.00 ns | 3,726.0 ns | - | 3,743.00 ns | - | 16.38 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/0` | 62.69 us | 62.69 us | - | 62.74 us | - | 15.58 GiB/s | - | fallback/ascii |
| `BM_UTF8_Validate_Simdutf_Fallback/4096/1` | 5,987.00 ns | 5,987.0 ns | - | 5,996.00 ns | - | 652.44 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/65536/1` | 95.79 us | 95.79 us | - | 95.91 us | - | 652.47 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_Fallback/1048576/1` | 1.52 ms | 1.519 ms | - | 1.52 ms | - | 658.39 MiB/s | - | fallback/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/0` | 68.00 ns | 68.00 ns | - | 68.10 ns | - | 56.08 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/0` | 988.00 ns | 988.0 ns | - | 989.00 ns | - | 61.77 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/0` | 21.85 us | 21.85 us | - | 22.01 us | - | 44.70 GiB/s | - | haswell/ascii |
| `BM_UTF8_Validate_Simdutf_SIMD/4096/1` | 460.00 ns | 460.0 ns | - | 477.00 ns | - | 8.30 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/65536/1` | 7,100.00 ns | 7,100.0 ns | - | 7,128.00 ns | - | 8.60 GiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Simdutf_SIMD/1048576/1` | 116.28 us | 116.3 us | - | 116.81 us | - | 8.40 GiB/s | - | haswell/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/0` | 31.07 us | 31.07 us | - | 31.63 us | - | 1.96 GiB/s | - | fallback/ascii |
| `BM_UTF8_ToUTF16_Simdutf_Fallback/65536/1` | 138.50 us | 138.5 us | - | 140.31 us | - | 451.25 MiB/s | - | fallback/multilingual |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/0` | 4,519.00 ns | 4,519.0 ns | - | 4,548.00 ns | - | 13.51 GiB/s | - | haswell/ascii |
| `BM_UTF8_ToUTF16_Simdutf_SIMD/65536/1` | 84.28 us | 84.28 us | - | 84.84 us | - | 741.54 MiB/s | - | haswell/multilingual |
| `BM_UTF8_Validate_Arrow/4096/0` | 413.00 ns | 413.0 ns | - | 414.00 ns | - | 9.25 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,470.00 ns | 6,470.0 ns | - | 6,482.00 ns | - | 9.43 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/1048576/0` | 106.50 us | 106.5 us | - | 106.67 us | - | 9.17 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,141.00 ns | 3,141.0 ns | - | 3,144.00 ns | - | 1.21 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/65536/1` | 50.13 us | 50.13 us | - | 50.47 us | - | 1.22 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/1048576/1` | 808.51 us | 808.5 us | - | 810.39 us | - | 1.21 GiB/s | - | arrow/multilingual |
| `BM_Base64_Encode_Scalar/4096` | 3,600.00 ns | 3,600.0 ns | - | 3,608.00 ns | - | 1.06 GiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/65536` | 57.22 us | 57.22 us | - | 57.66 us | - | 1.07 GiB/s | - | scalar |
| `BM_Base64_Encode_Scalar/1048576` | 929.11 us | 929.1 us | - | 929.60 us | - | 1.05 GiB/s | - | scalar |
| `BM_Base64_Encode_Simdutf_Fallback/4096` | 1,890.00 ns | 1,890.0 ns | - | 1,902.00 ns | - | 2.02 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/65536` | 29.64 us | 29.64 us | - | 29.73 us | - | 2.06 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_Fallback/1048576` | 486.33 us | 486.3 us | - | 486.57 us | - | 2.01 GiB/s | - | fallback |
| `BM_Base64_Encode_Simdutf_SIMD/4096` | 358.00 ns | 358.0 ns | - | 362.00 ns | - | 10.66 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/65536` | 5,606.00 ns | 5,606.0 ns | - | 5,680.00 ns | - | 10.89 GiB/s | - | haswell |
| `BM_Base64_Encode_Simdutf_SIMD/1048576` | 105.67 us | 105.7 us | - | 108.56 us | - | 9.24 GiB/s | - | haswell |
| `BM_Base64_Decode_Scalar/4096` | 4,552.00 ns | 4,552.0 ns | - | 5,068.00 ns | - | 1.12 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/65536` | 71.23 us | 71.23 us | - | 72.00 us | - | 1.14 GiB/s | - | scalar |
| `BM_Base64_Decode_Scalar/1048576` | 1.10 ms | 1.098 ms | - | 1.10 ms | - | 1.19 GiB/s | - | scalar |
| `BM_Base64_Decode_Simdutf_Fallback/4096` | 2,225.00 ns | 2,225.0 ns | - | 2,237.00 ns | - | 2.29 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/65536` | 35.29 us | 35.29 us | - | 35.37 us | - | 2.31 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_Fallback/1048576` | 595.33 us | 595.3 us | - | 597.40 us | - | 2.19 GiB/s | - | fallback |
| `BM_Base64_Decode_Simdutf_SIMD/4096` | 454.00 ns | 454.0 ns | - | 455.00 ns | - | 11.21 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/65536` | 7,354.00 ns | 7,354.0 ns | - | 7,417.00 ns | - | 11.07 GiB/s | - | haswell |
| `BM_Base64_Decode_Simdutf_SIMD/1048576` | 130.88 us | 130.9 us | - | 131.39 us | - | 9.95 GiB/s | - | haswell |

### `bench_hash_libs` (155 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashLib_CRC32C_HW/16` | 6.15 ns | 6.150 ns | - | 6.18 ns | - | 2.42 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/64` | 6.71 ns | 6.710 ns | - | 6.74 ns | - | 8.89 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/256` | 15.50 ns | 15.50 ns | - | 15.80 ns | - | 15.42 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1024` | 53.50 ns | 53.50 ns | - | 55.00 ns | - | 17.82 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/4096` | 215.00 ns | 215.0 ns | - | 219.00 ns | - | 17.77 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/65536` | 3,214.00 ns | 3,214.0 ns | - | 3,231.00 ns | - | 18.99 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_CRC32C_HW/1048576` | 53.50 us | 53.50 us | - | 54.32 us | - | 18.25 GiB/s | - | hw_scalar_crc32c |
| `BM_HashLib_XXH32/16` | 8.45 ns | 8.450 ns | - | 8.75 ns | - | 1.76 GiB/s | - | scalar |
| `BM_HashLib_XXH32/64` | 16.70 ns | 16.70 ns | - | 17.00 ns | - | 3.58 GiB/s | - | scalar |
| `BM_HashLib_XXH32/256` | 51.20 ns | 51.20 ns | - | 51.40 ns | - | 4.66 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1024` | 201.00 ns | 201.0 ns | - | 204.00 ns | - | 4.74 GiB/s | - | scalar |
| `BM_HashLib_XXH32/4096` | 834.00 ns | 834.0 ns | - | 854.00 ns | - | 4.57 GiB/s | - | scalar |
| `BM_HashLib_XXH32/65536` | 13.39 us | 13.39 us | - | 14.27 us | - | 4.56 GiB/s | - | scalar |
| `BM_HashLib_XXH32/1048576` | 208.46 us | 208.5 us | - | 210.93 us | - | 4.68 GiB/s | - | scalar |
| `BM_HashLib_XXH64/16` | 8.95 ns | 8.950 ns | - | 8.98 ns | - | 1.67 GiB/s | - | scalar |
| `BM_HashLib_XXH64/64` | 16.30 ns | 16.30 ns | - | 16.40 ns | - | 3.66 GiB/s | - | scalar |
| `BM_HashLib_XXH64/256` | 33.50 ns | 33.50 ns | - | 33.60 ns | - | 7.11 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1024` | 107.00 ns | 107.0 ns | - | 107.00 ns | - | 8.95 GiB/s | - | scalar |
| `BM_HashLib_XXH64/4096` | 410.00 ns | 410.0 ns | - | 411.00 ns | - | 9.31 GiB/s | - | scalar |
| `BM_HashLib_XXH64/65536` | 6,358.00 ns | 6,358.0 ns | - | 6,363.00 ns | - | 9.60 GiB/s | - | scalar |
| `BM_HashLib_XXH64/1048576` | 103.98 us | 104.0 us | - | 104.04 us | - | 9.39 GiB/s | - | scalar |
| `BM_HashLib_XXH3_64_Scalar/16` | 5.04 ns | 5.040 ns | - | 5.04 ns | - | 2.96 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/64` | 10.10 ns | 10.10 ns | - | 10.20 ns | - | 5.88 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/256` | 43.80 ns | 43.80 ns | - | 44.00 ns | - | 5.44 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1024` | 133.00 ns | 133.0 ns | - | 134.00 ns | - | 7.17 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/4096` | 520.00 ns | 520.0 ns | - | 521.00 ns | - | 7.34 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/65536` | 8,196.00 ns | 8,196.0 ns | - | 8,199.00 ns | - | 7.45 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_Scalar/1048576` | 132.72 us | 132.7 us | - | 132.80 us | - | 7.36 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_64_SSE2/16` | 5.05 ns | 5.050 ns | - | 5.05 ns | - | 2.95 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/64` | 10.40 ns | 10.40 ns | - | 10.40 ns | - | 5.71 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/256` | 26.90 ns | 26.90 ns | - | 26.90 ns | - | 8.88 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1024` | 77.60 ns | 77.60 ns | - | 79.30 ns | - | 12.29 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/4096` | 290.00 ns | 290.0 ns | - | 291.00 ns | - | 13.15 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/65536` | 4,537.00 ns | 4,537.0 ns | - | 4,539.00 ns | - | 13.45 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_SSE2/1048576` | 73.83 us | 73.83 us | - | 73.98 us | - | 13.23 GiB/s | - | XXH_SSE2 |
| `BM_HashLib_XXH3_64_AVX2/16` | 5.12 ns | 5.120 ns | - | 5.16 ns | - | 2.91 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/64` | 9.41 ns | 9.410 ns | - | 9.59 ns | - | 6.34 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/256` | 19.10 ns | 19.10 ns | - | 19.20 ns | - | 12.49 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1024` | 45.00 ns | 45.00 ns | - | 45.30 ns | - | 21.20 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/4096` | 151.00 ns | 151.0 ns | - | 154.00 ns | - | 25.24 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/65536` | 2,411.00 ns | 2,411.0 ns | - | 2,418.00 ns | - | 25.32 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_64_AVX2/1048576` | 42.02 us | 42.02 us | - | 42.28 us | - | 23.24 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_Scalar/256` | 49.30 ns | 49.30 ns | - | 49.50 ns | - | 4.84 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/4096` | 531.00 ns | 531.0 ns | - | 554.00 ns | - | 7.19 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/65536` | 8,238.00 ns | 8,238.0 ns | - | 8,334.00 ns | - | 7.41 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_Scalar/1048576` | 132.70 us | 132.7 us | - | 132.84 us | - | 7.36 GiB/s | - | XXH_SCALAR |
| `BM_HashLib_XXH3_128_AVX2/256` | 29.40 ns | 29.40 ns | - | 29.40 ns | - | 8.12 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/4096` | 158.00 ns | 158.0 ns | - | 159.00 ns | - | 24.11 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/65536` | 2,420.00 ns | 2,420.0 ns | - | 2,432.00 ns | - | 25.22 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_XXH3_128_AVX2/1048576` | 41.09 us | 41.09 us | - | 41.18 us | - | 23.77 GiB/s | - | XXH_AVX2 |
| `BM_HashLib_SipHash24_Scalar/16` | 26.90 ns | 26.90 ns | - | 26.90 ns | - | 566.65 MiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/64` | 52.80 ns | 52.80 ns | - | 52.80 ns | - | 1.13 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/256` | 158.00 ns | 158.0 ns | - | 158.00 ns | - | 1.51 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1024` | 577.00 ns | 577.0 ns | - | 581.00 ns | - | 1.65 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/4096` | 2,253.00 ns | 2,253.0 ns | - | 2,254.00 ns | - | 1.69 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/65536` | 35.74 us | 35.74 us | - | 35.80 us | - | 1.71 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_SipHash24_Scalar/1048576` | 580.33 us | 580.3 us | - | 583.80 us | - | 1.68 GiB/s | - | SipHash-2-4 |
| `BM_HashLib_HighwayHash64_Portable/16` | 201.00 ns | 201.0 ns | - | 202.00 ns | - | 76.01 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/64` | 223.00 ns | 223.0 ns | - | 227.00 ns | - | 273.20 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/256` | 419.00 ns | 419.0 ns | - | 421.00 ns | - | 582.20 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1024` | 1,221.00 ns | 1,221.0 ns | - | 1,225.00 ns | - | 800.04 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/4096` | 4,381.00 ns | 4,381.0 ns | - | 4,467.00 ns | - | 891.73 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/65536` | 66.55 us | 66.55 us | - | 67.03 us | - | 939.12 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_Portable/1048576` | 1.08 ms | 1.084 ms | - | 1.12 ms | - | 922.84 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash64_SSE41/16` | 23.80 ns | 23.80 ns | - | 24.20 ns | - | 639.89 MiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/64` | 28.20 ns | 28.20 ns | - | 29.00 ns | - | 2.11 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/256` | 59.10 ns | 59.10 ns | - | 59.70 ns | - | 4.04 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1024` | 177.00 ns | 177.0 ns | - | 179.00 ns | - | 5.37 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/4096` | 674.00 ns | 674.0 ns | - | 678.00 ns | - | 5.66 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/65536` | 10.29 us | 10.29 us | - | 10.31 us | - | 5.93 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_SSE41/1048576` | 166.54 us | 166.5 us | - | 166.64 us | - | 5.86 GiB/s | - | SSE4.1 |
| `BM_HashLib_HighwayHash64_AVX2/16` | 18.70 ns | 18.70 ns | - | 18.90 ns | - | 815.26 MiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/64` | 20.20 ns | 20.20 ns | - | 20.20 ns | - | 2.96 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/256` | 41.30 ns | 41.30 ns | - | 41.30 ns | - | 5.78 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1024` | 127.00 ns | 127.0 ns | - | 127.00 ns | - | 7.50 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/4096` | 462.00 ns | 462.0 ns | - | 463.00 ns | - | 8.25 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/65536` | 7,304.00 ns | 7,304.0 ns | - | 7,477.00 ns | - | 8.36 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_AVX2/1048576` | 121.49 us | 121.5 us | - | 121.73 us | - | 8.04 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_Portable/256` | 588.00 ns | 588.0 ns | - | 593.00 ns | - | 415.52 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/4096` | 4,668.00 ns | 4,668.0 ns | - | 4,802.00 ns | - | 836.87 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/65536` | 70.75 us | 70.75 us | - | 71.23 us | - | 883.33 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_Portable/1048576` | 1.12 ms | 1.120 ms | - | 1.12 ms | - | 892.86 MiB/s | - | Portable |
| `BM_HashLib_HighwayHash256_AVX2/256` | 74.60 ns | 74.60 ns | - | 74.70 ns | - | 3.19 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/4096` | 483.00 ns | 483.0 ns | - | 483.00 ns | - | 7.90 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/65536` | 7,092.00 ns | 7,092.0 ns | - | 7,108.00 ns | - | 8.61 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash256_AVX2/1048576` | 114.52 us | 114.5 us | - | 114.81 us | - | 8.53 GiB/s | - | AVX2 |
| `BM_HashLib_HighwayHash64_Dispatch/64` | 21.90 ns | 21.90 ns | - | 21.90 ns | - | 2.73 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/4096` | 459.00 ns | 459.0 ns | - | 462.00 ns | - | 8.31 GiB/s | - | runtime_dispatch |
| `BM_HashLib_HighwayHash64_Dispatch/65536` | 7,159.00 ns | 7,159.0 ns | - | 7,197.00 ns | - | 8.53 GiB/s | - | runtime_dispatch |
| `BM_HashLib_Arrow_ComputeStringHash/16` | 1.16 ns | 1.160 ns | - | 1.16 ns | - | 12.81 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/64` | 8.98 ns | 8.980 ns | - | 9.04 ns | - | 6.64 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/256` | 21.30 ns | 21.30 ns | - | 21.40 ns | - | 11.19 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1024` | 50.00 ns | 50.00 ns | - | 50.30 ns | - | 19.07 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/4096` | 163.00 ns | 163.0 ns | - | 166.00 ns | - | 23.47 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/65536` | 2,582.00 ns | 2,582.0 ns | - | 2,583.00 ns | - | 23.64 GiB/s | - | arrow_util_hashing |
| `BM_HashLib_Arrow_ComputeStringHash/1048576` | 43.31 us | 43.31 us | - | 43.34 us | - | 22.55 GiB/s | - | arrow_util_hashing |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/8` | 43.06 us | 43.06 us | - | 43.89 us | - | 11.34 GiB/s | 1.52 G/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/16` | 456.94 us | 456.9 us | - | 469.64 us | - | 2.14 GiB/s | 143.42 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/24` | 736.52 us | 736.5 us | - | 761.93 us | - | 1.99 GiB/s | 88.98 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/32` | 738.24 us | 738.2 us | - | 749.79 us | - | 2.65 GiB/s | 88.77 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/64` | 1.05 ms | 1.052 ms | - | 1.06 ms | - | 3.71 GiB/s | 62.32 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/8` | 44.63 us | 44.63 us | - | 44.71 us | - | 10.94 GiB/s | 1.47 G/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/16` | 173.12 us | 173.1 us | - | 173.73 us | - | 5.64 GiB/s | 378.55 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/24` | 258.19 us | 258.2 us | - | 258.38 us | - | 5.67 GiB/s | 253.83 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/32` | 263.34 us | 263.3 us | - | 263.45 us | - | 7.42 GiB/s | 248.87 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/64` | 451.24 us | 451.2 us | - | 459.12 us | - | 8.66 GiB/s | 145.24 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/8` | 69.88 us | 69.88 us | - | 70.16 us | - | 6.99 GiB/s | 937.83 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/16` | 753.99 us | 754.0 us | - | 754.97 us | - | 1.30 GiB/s | 86.92 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/24` | 756.75 us | 756.7 us | - | 757.07 us | - | 1.94 GiB/s | 86.60 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/32` | 757.19 us | 757.2 us | - | 762.05 us | - | 2.58 GiB/s | 86.55 M/s | scalar_only |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/64` | 1.06 ms | 1.056 ms | - | 1.06 ms | - | 3.70 GiB/s | 62.05 M/s | scalar_only |
| `BM_BatchFixed_XXH3_64_Scalar/8` | 206.49 us | 206.5 us | - | 206.73 us | - | 2.36 GiB/s | 317.38 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/16` | 171.95 us | 172.0 us | - | 173.61 us | - | 5.68 GiB/s | 381.12 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/24` | 238.33 us | 238.3 us | - | 238.84 us | - | 6.15 GiB/s | 274.99 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/32` | 241.15 us | 241.2 us | - | 242.26 us | - | 8.10 GiB/s | 271.76 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/64` | 449.30 us | 449.3 us | - | 450.96 us | - | 8.69 GiB/s | 145.86 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_AVX2/8` | 337.72 us | 337.7 us | - | 338.71 us | - | 1.45 GiB/s | 194.05 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/16` | 342.94 us | 342.9 us | - | 345.02 us | - | 2.85 GiB/s | 191.10 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/24` | 443.75 us | 443.7 us | - | 446.95 us | - | 3.30 GiB/s | 147.69 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/32` | 446.30 us | 446.3 us | - | 449.13 us | - | 4.38 GiB/s | 146.84 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/64` | 639.32 us | 639.3 us | - | 645.01 us | - | 6.11 GiB/s | 102.51 M/s | XXH_AVX2 |
| `BM_BatchFixed_HighwayHash64_Portable/8` | 13.71 ms | 13.71 ms | - | 13.91 ms | - | 36.47 MiB/s | 4.78 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/16` | 13.34 ms | 13.34 ms | - | 13.50 ms | - | 74.98 MiB/s | 4.91 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/24` | 13.43 ms | 13.43 ms | - | 13.48 ms | - | 111.69 MiB/s | 4.88 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/32` | 12.58 ms | 12.58 ms | - | 12.64 ms | - | 158.94 MiB/s | 5.21 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_Portable/64` | 15.01 ms | 15.01 ms | - | 15.29 ms | - | 266.50 MiB/s | 4.37 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_AVX2/8` | 1.23 ms | 1.228 ms | - | 1.23 ms | - | 407.05 MiB/s | 53.35 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/16` | 1.25 ms | 1.253 ms | - | 1.26 ms | - | 798.29 MiB/s | 52.32 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/24` | 1.27 ms | 1.269 ms | - | 1.27 ms | - | 1.15 GiB/s | 51.63 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/32` | 1.07 ms | 1.068 ms | - | 1.07 ms | - | 1.83 GiB/s | 61.39 M/s | AVX2 |
| `BM_BatchFixed_HighwayHash64_AVX2/64` | 1.35 ms | 1.346 ms | - | 1.35 ms | - | 2.90 GiB/s | 48.68 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/8/32` | 1.41 ms | 1.412 ms | - | 1.42 ms | - | 884.77 MiB/s | 46.41 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/32/96` | 2.08 ms | 2.085 ms | - | 2.09 ms | - | 1.87 GiB/s | 31.44 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_Scalar/64/256` | 3.62 ms | 3.624 ms | - | 3.64 ms | - | 2.69 GiB/s | 18.09 M/s | flags=0 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/8/32` | 693.27 us | 693.3 us | - | 702.89 us | - | 1.76 GiB/s | 94.53 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/32/96` | 1.11 ms | 1.109 ms | - | 1.11 ms | - | 3.52 GiB/s | 59.08 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing32_SIMD/64/256` | 2.33 ms | 2.325 ms | - | 2.37 ms | - | 4.20 GiB/s | 28.19 M/s | AVX2 |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/8/32` | 1.81 ms | 1.810 ms | - | 1.81 ms | - | 690.31 MiB/s | 36.21 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/32/96` | 2.39 ms | 2.391 ms | - | 2.41 ms | - | 1.63 GiB/s | 27.41 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_Hashing64_Scalar/64/256` | 3.47 ms | 3.468 ms | - | 3.48 ms | - | 2.81 GiB/s | 18.89 M/s | scalar_only |
| `BM_BatchVarLen_Arrow_ComputeStringHash/8/32` | 718.05 us | 718.1 us | - | 718.54 us | - | 1.70 GiB/s | 91.27 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/32/96` | 1.10 ms | 1.105 ms | - | 1.11 ms | - | 3.53 GiB/s | 59.31 M/s | arrow_util |
| `BM_BatchVarLen_Arrow_ComputeStringHash/64/256` | 2.36 ms | 2.361 ms | - | 2.36 ms | - | 4.13 GiB/s | 27.76 M/s | arrow_util |
| `BM_BatchVarLen_XXH3_64_Scalar/8/32` | 608.06 us | 608.1 us | - | 609.24 us | - | 2.01 GiB/s | 107.78 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/32/96` | 1.05 ms | 1.047 ms | - | 1.05 ms | - | 3.73 GiB/s | 62.57 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_Scalar/64/256` | 2.30 ms | 2.302 ms | - | 2.31 ms | - | 4.24 GiB/s | 28.46 M/s | XXH_SCALAR |
| `BM_BatchVarLen_XXH3_64_AVX2/8/32` | 655.91 us | 655.9 us | - | 656.46 us | - | 1.86 GiB/s | 99.92 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/32/96` | 1.04 ms | 1.037 ms | - | 1.04 ms | - | 3.77 GiB/s | 63.23 M/s | XXH_AVX2 |
| `BM_BatchVarLen_XXH3_64_AVX2/64/256` | 2.18 ms | 2.185 ms | - | 2.21 ms | - | 4.47 GiB/s | 30.00 M/s | XXH_AVX2 |
| `BM_BatchVarLen_HighwayHash64_Portable/8/32` | 14.00 ms | 14.00 ms | - | 14.04 ms | - | 89.25 MiB/s | 4.68 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/32/96` | 18.70 ms | 18.70 ms | - | 18.71 ms | - | 213.78 MiB/s | 3.50 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_Portable/64/256` | 26.07 ms | 26.07 ms | - | 26.12 ms | - | 383.37 MiB/s | 2.51 M/s | Portable |
| `BM_BatchVarLen_HighwayHash64_AVX2/8/32` | 1.55 ms | 1.549 ms | - | 1.55 ms | - | 806.60 MiB/s | 42.31 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/32/96` | 2.06 ms | 2.055 ms | - | 2.06 ms | - | 1.90 GiB/s | 31.89 M/s | AVX2 |
| `BM_BatchVarLen_HighwayHash64_AVX2/64/256` | 2.91 ms | 2.910 ms | - | 2.91 ms | - | 3.35 GiB/s | 22.52 M/s | AVX2 |

### `bench_hash_aggregate` (18 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashAgg_ScalarStdMap/1000/0` | 16.50 ms | 16.50 ms | - | 16.50 ms | - | - | 60.60 M/s | - |
| `BM_HashAgg_ScalarStdMap/1000/1` | 17.00 ms | 17.00 ms | - | 17.00 ms | - | - | 58.99 M/s | - |
| `BM_HashAgg_ScalarStdMap/50000/1` | 50.90 ms | 50.90 ms | - | 51.00 ms | - | - | 19.64 M/s | - |
| `BM_HashAgg_ScalarStdMap/300000/1` | 428.00 ms | 428.0 ms | - | 429.00 ms | - | - | 2.34 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/0` | 3.33 ms | 3.330 ms | - | 3.33 ms | - | - | 300.70 M/s | - |
| `BM_HashAgg_ClickHouseStyle/1000/1` | 16.00 ms | 16.00 ms | - | 16.00 ms | - | - | 62.60 M/s | - |
| `BM_HashAgg_ClickHouseStyle/50000/1` | 27.30 ms | 27.30 ms | - | 27.30 ms | - | - | 36.68 M/s | - |
| `BM_HashAgg_ClickHouseStyle/300000/1` | 78.30 ms | 78.30 ms | - | 78.30 ms | - | - | 12.77 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/0` | 8.98 ms | 8.980 ms | - | 8.99 ms | - | - | 111.36 M/s | - |
| `BM_HashAgg_DorisSwissStyle/1000/1` | 9.06 ms | 9.060 ms | - | 9.07 ms | - | - | 110.43 M/s | - |
| `BM_HashAgg_DorisSwissStyle/50000/1` | 27.60 ms | 27.60 ms | - | 27.60 ms | - | - | 36.26 M/s | - |
| `BM_HashAgg_DorisSwissStyle/300000/1` | 70.50 ms | 70.50 ms | - | 70.50 ms | - | - | 14.19 M/s | - |
| `BM_ConditionalSum_Scalar/10` | 2.42 ms | 2.415 ms | - | 2.42 ms | - | - | 434.11 M/s | - |
| `BM_ConditionalSum_Scalar/50` | 5.94 ms | 5.938 ms | - | 5.95 ms | - | - | 176.59 M/s | - |
| `BM_ConditionalSum_Scalar/90` | 2.10 ms | 2.099 ms | - | 2.11 ms | - | - | 499.44 M/s | - |
| `BM_ConditionalSum_SIMD/10` | 243.00 us | 243.0 us | - | 243.92 us | - | - | 4.32 G/s | - |
| `BM_ConditionalSum_SIMD/50` | 247.16 us | 247.2 us | - | 247.37 us | - | - | 4.24 G/s | - |
| `BM_ConditionalSum_SIMD/90` | 238.03 us | 238.0 us | - | 238.76 us | - | - | 4.41 G/s | - |

### `bench_hash_join` (15 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_HashJoin_ScalarStdMap/1` | 97.60 ms | 97.60 ms | - | 98.00 ms | - | - | 10.25 M/s | - |
| `BM_HashJoin_ScalarStdMap/20` | 89.20 ms | 89.20 ms | - | 89.60 ms | - | - | 11.21 M/s | - |
| `BM_HashJoin_ScalarStdMap/100` | 86.70 ms | 86.70 ms | - | 86.80 ms | - | - | 11.54 M/s | - |
| `BM_HashJoin_Doris_NoBloom/1` | 18.10 ms | 18.10 ms | - | 18.10 ms | - | - | 55.37 M/s | - |
| `BM_HashJoin_Doris_NoBloom/20` | 22.00 ms | 22.00 ms | - | 22.10 ms | - | - | 45.39 M/s | - |
| `BM_HashJoin_Doris_NoBloom/100` | 29.10 ms | 29.10 ms | - | 29.10 ms | - | - | 34.40 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/1` | 7.49 ms | 7.490 ms | - | 7.50 ms | - | - | 133.54 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/20` | 12.60 ms | 12.60 ms | - | 12.60 ms | - | - | 79.15 M/s | - |
| `BM_HashJoin_Doris_WithSIMDBloom/100` | 32.00 ms | 32.00 ms | - | 32.00 ms | - | - | 31.27 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/1` | 11.50 ms | 11.50 ms | - | 11.60 ms | - | - | 86.70 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/20` | 15.00 ms | 15.00 ms | - | 15.00 ms | - | - | 66.70 M/s | - |
| `BM_HashJoin_SwissSIMD_NoBloom/100` | 27.90 ms | 27.90 ms | - | 28.00 ms | - | - | 35.78 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/1` | 8.86 ms | 8.860 ms | - | 8.86 ms | - | - | 112.93 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/20` | 13.10 ms | 13.10 ms | - | 13.10 ms | - | - | 76.33 M/s | - |
| `BM_HashJoin_SwissSIMD_WithSIMDBloom/100` | 31.60 ms | 31.60 ms | - | 31.60 ms | - | - | 31.66 M/s | - |

### `bench_arrow_simd` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 12.61 us | 12.61 us | - | 12.63 us | - | 38.72 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 373.03 us | 373.0 us | - | 374.95 us | - | 20.94 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 13.54 us | 13.54 us | - | 13.56 us | - | 18.03 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 193.66 us | 193.7 us | - | 193.88 us | - | 20.17 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 66.34 us | 66.34 us | - | 66.43 us | - | 22.08 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 1.89 ms | 1.888 ms | - | 1.89 ms | - | 12.41 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 38.46 us | 38.46 us | - | 38.52 us | - | 6.35 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 578.43 us | 578.4 us | - | 579.04 us | - | 6.75 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 62.16 us | 62.16 us | - | 62.45 us | - | - | 4.22 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.13 ms | 1.133 ms | - | 1.14 ms | - | - | 231.36 M/s | - |
| `BM_Arrow_FilterInt32/90` | 548.42 us | 548.4 us | - | 549.14 us | - | - | 478.00 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.79 ms | 3.788 ms | - | 3.80 ms | - | - | 69.21 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 4.76 ms | 4.757 ms | - | 4.79 ms | - | - | 55.11 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 20.21 ms | 20.21 ms | - | 20.28 ms | - | - | 12.97 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 831.00 ns | 831.0 ns | - | 832.00 ns | - | 27.55 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 15.20 us | 15.20 us | - | 15.27 us | - | 24.10 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 415.00 ns | 415.0 ns | - | 416.00 ns | - | 9.19 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 25.84 us | 25.84 us | - | 25.87 us | - | 9.45 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 7.43 ms | 7.426 ms | - | 7.44 ms | - | - | 67.34 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 8.85 ms | 8.854 ms | - | 9.03 ms | - | - | 56.47 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 22.51 ms | 22.51 ms | - | 22.59 ms | - | - | 22.22 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 26.65 ms | 26.65 ms | - | 26.71 ms | - | - | 18.76 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 27.57 ms | 27.57 ms | - | 27.96 ms | - | - | 18.14 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 36.84 ms | 36.84 ms | - | 37.48 ms | - | - | 13.57 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 35.93 ms | 35.93 ms | - | 36.21 ms | - | - | 13.92 M/s | - |

### `bench_arrow_none` (25 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_Arrow_SumInt64/65536` | 30.25 us | 30.25 us | - | 30.97 us | - | 16.14 GiB/s | - | - |
| `BM_Arrow_SumInt64/1048576` | 448.86 us | 448.9 us | - | 450.72 us | - | 17.41 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/65536` | 14.64 us | 14.64 us | - | 15.02 us | - | 16.68 GiB/s | - | - |
| `BM_Arrow_MinMaxInt32/1048576` | 197.25 us | 197.3 us | - | 198.55 us | - | 19.80 GiB/s | - | - |
| `BM_Arrow_AddFloat64/65536` | 66.18 us | 66.18 us | - | 66.33 us | - | 22.14 GiB/s | - | - |
| `BM_Arrow_AddFloat64/1048576` | 2.03 ms | 2.028 ms | - | 2.06 ms | - | 11.56 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/65536` | 37.86 us | 37.86 us | - | 38.34 us | - | 6.45 GiB/s | - | - |
| `BM_Arrow_CompareGtInt32/1048576` | 592.07 us | 592.1 us | - | 607.34 us | - | 6.60 GiB/s | - | - |
| `BM_Arrow_FilterInt32/1` | 64.83 us | 64.83 us | - | 66.43 us | - | - | 4.04 G/s | - |
| `BM_Arrow_FilterInt32/50` | 1.13 ms | 1.132 ms | - | 1.15 ms | - | - | 231.59 M/s | - |
| `BM_Arrow_FilterInt32/90` | 563.43 us | 563.4 us | - | 564.44 us | - | - | 465.27 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100` | 3.91 ms | 3.906 ms | - | 3.94 ms | - | - | 67.12 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/10000` | 5.00 ms | 4.998 ms | - | 5.00 ms | - | - | 52.45 M/s | - |
| `BM_Arrow_DictionaryEncodeInt64/100000` | 24.40 ms | 24.40 ms | - | 24.58 ms | - | - | 10.74 M/s | - |
| `BM_Arrow_BitmapAndCount/65536` | 840.00 ns | 840.0 ns | - | 840.00 ns | - | 27.26 GiB/s | - | - |
| `BM_Arrow_BitmapAndCount/1048576` | 15.45 us | 15.45 us | - | 16.09 us | - | 23.71 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/4096` | 430.00 ns | 430.0 ns | - | 454.00 ns | - | 8.87 GiB/s | - | - |
| `BM_Arrow_ValidateUTF8/262144` | 26.57 us | 26.57 us | - | 27.13 us | - | 9.19 GiB/s | - | - |
| `BM_Arrow_Acero_HashAggregate/100` | 6.84 ms | 6.839 ms | - | 6.97 ms | - | - | 73.11 M/s | - |
| `BM_Arrow_Acero_HashAggregate/10000` | 9.00 ms | 8.999 ms | - | 9.21 ms | - | - | 55.56 M/s | - |
| `BM_Arrow_Acero_HashAggregate/100000` | 25.76 ms | 25.76 ms | - | 25.79 ms | - | - | 19.41 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/0` | 26.42 ms | 26.42 ms | - | 26.54 ms | - | - | 18.93 M/s | - |
| `BM_Arrow_Acero_HashJoin/5/1` | 30.45 ms | 30.45 ms | - | 30.54 ms | - | - | 16.42 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/0` | 39.49 ms | 39.49 ms | - | 39.57 ms | - | - | 12.66 M/s | - |
| `BM_Arrow_Acero_HashJoin/50/1` | 39.46 ms | 39.46 ms | - | 39.47 ms | - | - | 12.67 M/s | - |

### `bench_text_parsing_arrow_none` (16 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_CSV_Arrow_BlockParser/262144/0/0` | 683.39 us | 683.4 us | - | 686.61 us | - | 365.86 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/262144/0/1` | 640.52 us | 640.5 us | - | 641.07 us | - | 390.34 MiB/s | - | numeric_nul_fallback |
| `BM_CSV_Arrow_BlockParser/262144/1/0` | 537.17 us | 537.2 us | - | 546.80 us | - | 465.53 MiB/s | - | quoted |
| `BM_CSV_Arrow_BlockParser/262144/1/1` | 532.72 us | 532.7 us | - | 536.13 us | - | 469.42 MiB/s | - | quoted_nul_fallback |
| `BM_CSV_Arrow_BlockParser/2097152/0/0` | 5.32 ms | 5.318 ms | - | 5.38 ms | - | 376.07 MiB/s | - | numeric |
| `BM_CSV_Arrow_BlockParser/2097152/1/0` | 3.74 ms | 3.737 ms | - | 3.79 ms | - | 535.26 MiB/s | - | quoted |
| `BM_CSV_Arrow_TableReader/262144/0` | 1.57 ms | 1.571 ms | - | 1.74 ms | - | 159.13 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/262144/1` | 1.02 ms | 1.024 ms | - | 1.17 ms | - | 244.22 MiB/s | - | quoted_typed |
| `BM_CSV_Arrow_TableReader/2097152/0` | 12.01 ms | 12.01 ms | - | 12.25 ms | - | 166.51 MiB/s | - | numeric_typed |
| `BM_CSV_Arrow_TableReader/2097152/1` | 6.92 ms | 6.919 ms | - | 7.12 ms | - | 289.06 MiB/s | - | quoted_typed |
| `BM_UTF8_Validate_Arrow/4096/0` | 419.00 ns | 419.0 ns | - | 425.00 ns | - | 9.10 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/65536/0` | 6,581.00 ns | 6,581.0 ns | - | 6,607.00 ns | - | 9.27 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/1048576/0` | 106.90 us | 106.9 us | - | 107.09 us | - | 9.13 GiB/s | - | arrow/ascii |
| `BM_UTF8_Validate_Arrow/4096/1` | 3,204.00 ns | 3,204.0 ns | - | 3,217.00 ns | - | 1.19 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/65536/1` | 50.95 us | 50.95 us | - | 51.14 us | - | 1.20 GiB/s | - | arrow/multilingual |
| `BM_UTF8_Validate_Arrow/1048576/1` | 833.76 us | 833.8 us | - | 834.90 us | - | 1.17 GiB/s | - | arrow/multilingual |

### `bench_hash_libs_batch512` (7 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BatchFixed_Arrow_Hashing32_Scalar/512` | 8.22 ms | 8.215 ms | - | 8.63 ms | - | 3.80 GiB/s | 7.98 M/s | flags=0 |
| `BM_BatchFixed_Arrow_Hashing32_SIMD/512` | 6.46 ms | 6.459 ms | - | 6.61 ms | - | 4.84 GiB/s | 10.15 M/s | AVX2 |
| `BM_BatchFixed_Arrow_Hashing64_Scalar/512` | 5.94 ms | 5.942 ms | - | 6.01 ms | - | 5.26 GiB/s | 11.03 M/s | scalar_only |
| `BM_BatchFixed_XXH3_64_Scalar/512` | 5.95 ms | 5.952 ms | - | 5.96 ms | - | 5.25 GiB/s | 11.01 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_AVX2/512` | 3.79 ms | 3.788 ms | - | 3.79 ms | - | 8.25 GiB/s | 17.30 M/s | XXH_AVX2 |
| `BM_BatchFixed_HighwayHash64_Portable/512` | 45.25 ms | 45.25 ms | - | 45.29 ms | - | 707.13 MiB/s | 1.45 M/s | Portable |
| `BM_BatchFixed_HighwayHash64_AVX2/512` | 6.25 ms | 6.246 ms | - | 6.29 ms | - | 5.00 GiB/s | 10.49 M/s | AVX2 |

### `bench_hash_libs_batch_xxh3` (10 cases)

| Benchmark | CPU Mean ± StdDev | CPU Median | CPU CV% | Real Mean ± StdDev | Real CV% | Bytes/s (mean) | Items/s (mean) | Label |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | :--- |
| `BM_BatchFixed_XXH3_64_Scalar/8` | 188.59 us | 188.6 us | - | 188.88 us | - | 2.59 GiB/s | 347.50 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/16` | 210.31 us | 210.3 us | - | 210.81 us | - | 4.64 GiB/s | 311.61 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/24` | 226.51 us | 226.5 us | - | 226.81 us | - | 6.47 GiB/s | 289.33 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/32` | 196.31 us | 196.3 us | - | 196.80 us | - | 9.95 GiB/s | 333.84 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_Scalar/64` | 407.82 us | 407.8 us | - | 409.93 us | - | 9.58 GiB/s | 160.70 M/s | XXH_SCALAR |
| `BM_BatchFixed_XXH3_64_AVX2/8` | 259.17 us | 259.2 us | - | 261.12 us | - | 1.88 GiB/s | 252.87 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/16` | 233.91 us | 233.9 us | - | 234.24 us | - | 4.17 GiB/s | 280.17 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/24` | 417.63 us | 417.6 us | - | 424.43 us | - | 3.51 GiB/s | 156.93 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/32` | 413.75 us | 413.8 us | - | 414.01 us | - | 4.72 GiB/s | 158.39 M/s | XXH_AVX2 |
| `BM_BatchFixed_XXH3_64_AVX2/64` | 604.51 us | 604.5 us | - | 605.41 us | - | 6.46 GiB/s | 108.41 M/s | XXH_AVX2 |
