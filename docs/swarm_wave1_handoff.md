# Swarm Wave 1 交接状态文档（Full-Category SIMD Benchmark 扩展）

> [!NOTE]
> **最新状态更新（Wave 2 已完成）**：下文记录的 Wave 1 审计与单测阻塞项已在分支 `wip/simd-wave1` 上完成闭环修复、GCC 13.3 / Clang 18.1 / `-DENABLE_NATIVE_SIMD=OFF` 三配置验证，并完成独占 CPU **5 轮重复压测**（17 个 JSON / **1,264 个** `(file, case)` 用例 × 5 reps，CPU CV% 中位数 `1.17%`）。完整多轮实测数据与微架构归因报告请查阅 **[`docs/benchmark_report_5reps.md`](./benchmark_report_5reps.md)**；主调研报告摘要同步更新见 **[`performance_simd.md`](../performance_simd.md)**。以下保留 Wave 1 原始交接快照供历史溯源。

> **交接日期**：2026-12-17  
> **仓库路径**：`/home/antigravity/cherryni2022/performance-research`（分支 `main`，当前 `HEAD`：`41ee1cc`）  
> **中断原因**：Swarm Worker（`codec-string-author`、`sort-vector-author`）触发 `resource_exhausted`（Individual quota reached），配额刷新时间：**12/17/2026, 5:16:46 PM**（用户原话记录；请启动前按当前时区核对是否已刷新）。  
> **文档目的**：完整固化 Wave 1 成果、磁盘真实状态、`@code-verifier` 审计发现、实测阻塞项与 Wave 2 恢复指令，**新会话仅需阅读本文件即可恢复全部上下文，无需依赖临时的 Swarm 面板状态**。

---

## 0. 当前仓库与构建快照（磁盘实查）

- **Git 已提交基线**：`41ee1cc`（`Add SIMD benchmarks for text parsing (simdjson, simdutf, Arrow CSV) and hash libraries (XXH3, HighwayHash, Arrow Hashing32)`）
- **当前未提交变更（共 16 个代码/构建文件，均留在工作区等待 Wave 2 验证后统一提交）**：
  - 已修改跟踪文件（4 个，`@integrator` 改动，共 `+1707 / -25` 行）：
    - `CMakeLists.txt`（`+273` 行）
    - `cmake/SimdFlags.cmake`（`+25` 行，新增 `-mf16c` 探测）
    - `scripts/run_benchmarks.sh`（`+128` 行，新增 `--repetitions`/`--out-dir`/`--min-time`/`--filter`/`--skip-build`）
    - `tests/test_correctness.cpp`（`+1306` 行，新增 4 组测试函数）
  - 新增未跟踪文件（12 个，来自 4 个 Author Worker）：
    - `include/simd_bench/agg_filter_bitmap_ops.h`、`src/agg_filter_bitmap_ops.cpp`、`benchmarks/bench_agg_filter_bitmap.cpp`
    - `include/simd_bench/codec_string_ops.h`、`src/codec_string_ops.cpp`、`benchmarks/bench_codec_string.cpp`
    - `include/simd_bench/hashtable_bloom_ops.h`、`src/hashtable_bloom_ops.cpp`、`benchmarks/bench_hashtable_bloom.cpp`
    - `include/simd_bench/sort_vector_ops.h`、`src/sort_vector_ops.cpp`、`benchmarks/bench_sort_vector.cpp`
- **构建目录 `build/` 状态**：
  - `CMAKE_BUILD_TYPE=Release`，GCC `13.3.0`（`/usr/bin/c++`），Ninja 生成器。
  - `ENABLE_NATIVE_SIMD=ON`、`ENABLE_ARROW_BENCH=ON`、`ENABLE_EXT_SIMD_LIBS=ON`。
  - `build/_deps/` 已缓存拉取的依赖源码：**`croaring`、`highway`、`highwayhash_src`、`simdjson`、`simdutf`、`simsimd`**（**恢复时切勿删除 `build/_deps/`**，可离线复用）。
  - 全部 15 个目标二进制文件（含 `bench_agg_filter_bitmap`、`bench_codec_string`、`bench_hashtable_bloom`、`bench_sort_vector`、`bench_arrow`、`simd_bench_all`、`test_correctness`）已于 `2026-12-17 04:55 UTC` 链接完成，**但 `src/agg_filter_bitmap_ops.cpp` 于 `04:54:57 UTC` 更新，晚于 `build/libsimd_bench_core.a`（`04:51:59 UTC`）**，`ninja -C build -n` 显示仍有 **18 个增量重编/重链步骤待执行**。
  - 实测 `./build/test_correctness` **当前中止（Exit 134）**，详见第 2.4 节阻塞项。

### Swarm 各 Worker 最终状态（供参考，恢复时不依赖面板）

| Worker | 角色 | 状态 | 备注 |
| :--- | :--- | :--- | :--- |
| `deps-researcher` | 依赖与 Arrow API 调研（只读） | `killed`（已完成 `#6`） | 产出全部环境/库版本/API 结论 |
| `core-ops-author` | 分类 1、2、3 作者 | `waiting`（已完成 `#11`，且在 `#16` 后已改磁盘修复 NEON brace-init） | 未发复核回复，需重编并请 verifier 确认 |
| `codec-string-author` | 分类 4、5 作者 | `waiting`（已完成 `#9`，处理 `#16` 时撞 quota） | 37 处 `DoNotOptimize(out.data())` **待修复** |
| `hashtable-bloom-author` | 分类 6 作者 | `waiting`（已完成 `#7`，`#16` 无发现） | 审计通过 |
| `sort-vector-author` | 分类 7、8 作者 | `waiting`（已完成 `#14`，处理 `#16` 时撞 quota） | 2 处 `SIMSIMD_TARGET_NEON_I8` 守卫 **待修复** |
| `integrator` | CMake / 单测 / 脚本集成 | `waiting`（已改 4 文件并编出 `build/`，未发 `[done]`） | `test_correctness` 崩溃未排查，且需在作者修复后重编 |
| `code-verifier` | 代码质量与可移植性审计（只读） | `waiting`（已发 `#16` 审计结果，未发 `[done]`） | 需在 B/C 修复及 A 重编后复审关闭 |

---

## 1. 已完成（Wave 1）

### 1.1 `@deps-researcher`（`#6`）环境与依赖调研结论

**宿主环境**：Ubuntu 24.04 x86_64 Intel Xeon（支持 `SSE4.2 / AVX2 / FMA / F16C / BMI2 / POPCNT / PCLMULQDQ`，无 AVX-512）；GCC `13.3.0`；Clang `18.1.3`；CMake `3.28.3`。

1. **已安装系统库（直接可用）**：
   - **Apache Arrow + Parquet `26.0.1`**（`Arrow::arrow_shared`、`ArrowCompute::arrow_compute_shared`、`ArrowAcero::arrow_acero_shared`、`Parquet::parquet_shared`）。
     - **关键约束**：Arrow 26.0.1 头文件**要求 C++20**（使用 `std::span`、`std::popcount`、`requires`）。
     - **Codec**（`<arrow/util/compression.h>`）：`LZ4`、`LZ4_FRAME`、`LZ4_HADOOP`、`SNAPPY`、`ZSTD` 均已启用。
     - **Aggregate / Vector**（`api_aggregate.h` / `api_vector.h`）：`Sum`、`Mean`、`MinMax`、`Count`、`Filter`、`Take`、`DictionaryEncode`。
     - **Scalar / String**（`api_scalar.h` + `exec.h`）：Arrow 26.0.1 **无** `arrow::compute::Equal(...)` C++ 包装，须统一用 `CallFunction`（已验证 `ARROW_WITH_RE2` 开启）：`"equal"`、`"match_substring"`、`"match_like"`、`"match_substring_regex"`（配 `MatchSubstringOptions`）、`"split_pattern"`（配 `SplitPatternOptions`）。
     - **Bitmap**（`<arrow/util/bitmap_ops.h>`，`namespace arrow::internal`）：`BitmapAnd`、`BitmapOr`、`CountSetBits`。
     - **ByteStreamSplit**：无 Arrow 公开头，仅 Parquet 提供 `<parquet/encoding.h>` 的 `parquet::MakeTypedEncoder<parquet::FloatType>(parquet::Encoding::BYTE_STREAM_SPLIT)`。
   - **`liblz4-dev` `1.9.4`**（`/usr/include/lz4.h`，`LZ4_compress_default` / `LZ4_decompress_safe`）。
   - **`libsnappy-dev` `1.1.10`**（`/usr/include/snappy.h`，`find_package(Snappy)` -> `Snappy::snappy`；macOS/无系统包回退 `FetchContent` `google/snappy` `1.3.1`）。
   - **`libre2-dev` `20230301`**（pkg-config `re2` `10.0.0`，`/usr/include/re2/re2.h`，`RE2::PartialMatch`）。
   - **`libabsl-dev` `20220623.1`**（`/usr/include/absl/container/flat_hash_map.h`，`find_package(absl)` -> `absl::flat_hash_map`；**不走 FetchContent**，过重，仅在系统存在时启用 `SIMD_BENCH_HAS_ABSL=1`）。
   - **`libzstd-dev` `1.5.5`**（可选）。
   - **未装或 apt 版本过旧（改走 FetchContent）**：`libfaiss-dev`（apt 无）、`libhnswlib-dev`（无需）、`libroaring-dev`（apt 为 `0.2.66` 过旧）、`libhwy-dev`（apt 为 `1.0.7` 较旧）。

2. **FetchContent 锁定版本与关键踩坑点（Linux & macOS 通用）**：
   - **`ashvardanian/SimSIMD` -> 锁定 `v6.5.16`**（**不可升至 `v7.x`**，`v7.x` 已改名为 `numkong` 并移除了 `include/simsimd/`）。
     - **关键编译标志陷阱**：`types.h` 仅在 `__AVX2__ && __FMA__ && __F16C__` 全满足时才开启 `SIMSIMD_TARGET_HASWELL`；须在 `cmake/SimdFlags.cmake` 开启 `-mf16c` 并定义 `SIMSIMD_DYNAMIC_DISPATCH=0` + `SIMSIMD_TARGET_HASWELL=1`（x86_64 有 AVX2+F16C 时）。
     - 头文件 `<simsimd/simsimd.h>`，返回值 `simsimd_distance_t` 为 `double`，`simsimd_cos_f32` 返回**余弦距离** `max(0, 1 - cos_sim)`。
   - **`RoaringBitmap/CRoaring` -> 锁定 `v5.6.1`**：目标 `roaring::roaring`，选项 `ENABLE_ROARING_TESTS=OFF`、`ENABLE_ROARING_BENCHMARKS=OFF`、`ENABLE_ROARING_MICROBENCHMARKS=OFF`、`ROARING_USE_CPM=OFF`、`ROARING_BUILD_STATIC=ON`，头文件 `<roaring/roaring.hh>`。
   - **`google/highway` -> 锁定 `1.4.0`**：目标 `hwy_contrib`（FetchContent 无 `hwy::` 命名空间别名），选项 `HWY_ENABLE_TESTS=OFF`、`HWY_ENABLE_EXAMPLES=OFF`、`HWY_ENABLE_INSTALL=OFF`、`HWY_ENABLE_CONTRIB=ON`，头文件 `<hwy/contrib/sort/vqsort.h>`。
   - 既有依赖沿用：`google/benchmark` `v1.8.3`、`simdjson` `v5.4.1`、`simdutf` `v9.5.1`、`nlohmann/json` `v3.11.3`、`xxHash` `v0.8.4`、`google/highwayhash` `f8381f3331d9c56a9792f9b4a35f61c41108c39e`。

---

### 1.2 八大类算子实现与 Benchmark 文件总览（12 个新增文件，共 14,386 行）

| 分类 | 负责 Worker | 文件与行数 | 主要内容与对比方案 |
| :--- | :--- | :--- | :--- |
| **1. 简单聚合（含 NULL）**<br>**2. 过滤与重排**<br>**3. 位图操作** | `@core-ops-author`<br>（board `#11`） | - `include/simd_bench/agg_filter_bitmap_ops.h` (164)<br>- `src/agg_filter_bitmap_ops.cpp` (2813)<br>- `benchmarks/bench_agg_filter_bitmap.cpp` (1344) | 命名空间 `simd_bench::agg_filter_bitmap`：<br>- **Cat 1**：`Sum/Min/Max/MinMax/Count/Avg`（`int64`/`double`，`65536`/`1048576`，NULL 率 `0/10/50%`），对比 `Scalar`、`ClickHouse`（1B null-map 无分支）、`DorisBitmap`（64-bit 词快路径）、`Arrow`。<br>- **Cat 2**：`Filter`（`Scalar`/`ClickHouse`/`DorisLUT`/`FusedDorisLUT`/`Arrow`）；`Take/Gather`（`int32`/`int64`，L2/DRAM，seq/clustered/random，`Scalar`/`Prefetch`/`GatherSIMD`/`Arrow`）；`SelectionVector`（`Scalar`/`DorisLUT`/`Tzcnt`）。<br>- **Cat 3**：`BitmapAnd`/`Or`（vs Arrow）、`Popcount`（LUT / HW `popcnt` / Muła AVX2 / NEON / Arrow）、`BytesToBits`/`BitsToBytes`、`BitsToIndexes`（Scalar / `tzcnt` / SIMD LUT / BMI2）。<br>- **Benchmark 前缀**：`BM_AggNull_*`、`BM_FilterPredI32_*`、`BM_TakeGather{I32,I64}_*`、`BM_SelVec_*`、`BM_BitmapOps_*`。 |
| **4. 编解码与压缩**<br>**5. 字符串扩展** | `@codec-string-author`<br>（board `#9`） | - `include/simd_bench/codec_string_ops.h` (151)<br>- `src/codec_string_ops.cpp` (2346)<br>- `benchmarks/bench_codec_string.cpp` (1640) | 命名空间 `simd_bench::codec_string`（共 79 个 `BM_*` 函数）：<br>- **Cat 4**：`Bit-Packing`（4/12-bit 编解码）、`ByteStreamSplit`（f32/f64 编解码，可选 Parquet 对比）、`Delta`（i32/i64 编解码）、`Dictionary` 解码（vs Arrow `Take`）与编码（`StdMap`/`SwissSIMD`/Arrow `DictionaryEncode`）、`RLE`（run len `4/32/256`）、`LZ4`/`Snappy`（系统库 vs Arrow Codec `LZ4Raw`/`LZ4Frame`/`Snappy`）。<br>- **Cat 5**：`Fixed16Eq/Cmp` & `VarlenStrEq`（vs `memcmp`/Arrow `CallFunction("equal")`）、子串搜索（Scalar / `memmem` / ClickHouse 1-char & PR #46289 2-char / `Volnitsky` / Arrow `match_substring`）、`StringSplit`（vs Arrow `split_pattern`）、`LIKE`（4 模式 vs Arrow `match_like`）、正则（`std::regex` / `RE2` / SIMD 字面量预过滤 + regex / Arrow `match_substring_regex`）。<br>- **Benchmark 前缀**：`BM_BitPack*`/`BM_BitUnpack*`、`BM_ByteStreamSplit*`、`BM_Delta*`、`BM_Dict{Decode,Encode}_*`、`BM_Rle*`、`BM_{LZ4,Snappy,ArrowCodec}_*`、`BM_Fixed16*`/`BM_VarlenStrEq_*`、`BM_SubstrSearch_*`、`BM_StringSplit_*`、`BM_LikeMatch_*`、`BM_RegexMatch_*`。 |
| **6. 哈希表与 Bloom Filter** | `@hashtable-bloom-author`<br>（board `#7`） | - `include/simd_bench/hashtable_bloom_ops.h` (306)<br>- `src/hashtable_bloom_ops.cpp` (1332)<br>- `benchmarks/bench_hashtable_bloom.cpp` (540) | 命名空间 `simd_bench::hashtable_bloom`：<br>- **Tag 匹配微基准**：16B SwissTable 组（Scalar / SSE2-NEON / AVX2 32B 双组）、14-slot F14 chunk。<br>- **哈希表探测**（`4096`/`262144`，负载率 `50%`/`85%`，命中率 `10%`/`90%`）：`std::unordered_map`、`ClickHouseHashTable`（线性探测+CRC32C）、`SwissHashTable`、`F14HashTable`、`AbslFlatHashMapTable`（`SIMD_BENCH_HAS_ABSL`）。<br>- **Bloom Filter 插入与探测**（`64KB`/`4MB`，命中率 `1/50/100%`）：`StandardScalarBloomFilter`（K=7）、`ParquetSplitBlockBloomFilter`（官方 8 个 SALT，Scalar / SIMD AVX2 / Velox-Doris 预取展开）。<br>- **Benchmark 前缀**：`BM_CtrlTagMatch*`、`BM_F14TagMatch14_*`、`BM_HashTableProbe_*`、`BM_Bloom{Insert,Probe}_*`。 |
| **7. 排序与集合求交**<br>**8. 向量检索** | `@sort-vector-author`<br>（board `#14`） | - `include/simd_bench/sort_vector_ops.h` (81)<br>- `src/sort_vector_ops.cpp` (2824)<br>- `benchmarks/bench_sort_vector.cpp` (845) | 命名空间 `simd_bench::sort_vector`：<br>- **Cat 7**：向量化 Quicksort（`i32`/`i64`/`f32`，`4096`/`65536`/`524288`，random/nearly_sorted/many_dups：`std::sort` / 自研 SIMD / Highway `VQSort`）；Bitonic Merge Network（`std::merge` / Scalar / AVX2 8+8→16 & NEON 4+4→8）；有序集合求交（65K∩65K 50%/5%、1K∩256K 偏斜：Scalar / Galloping / Lemire SIMD / SIMD+Galloping / `CRoaring` `&` 与 `and_cardinality`）。<br>- **Cat 8**：单对距离 FP32（`128/384/768/1536D` `L2Sq`/`Dot`/`Cosine`）与 INT8（`768D` `Dot`/`L2Sq`），1-to-N 批扫（`16384 × 768D` = 48 MiB），对比 `Scalar` / `Faiss16` / `SIMD` / `SimSIMD_Serial` / `SimSIMD`（Haswell/NEON）。<br>- **Benchmark 前缀**：`BM_Sort{I32,I64,F32}_*`、`BM_MergeI32_*`、`BM_IntersectU32_*`、`BM_Vec{L2Sq,Dot,Cosine}F32_*`、`BM_Vec{Dot,L2Sq}I8_*`、`BM_Batch{L2Sq,Dot,Cosine}F32_*`。 |

> 说明：此前 `41ee1cc` 已覆盖并实测了**内存块处理**（`bench_memory`）、**基础计算**（`bench_compute`）、**基础字符串**（`bench_string`）、**基础哈希/Bloom**（`bench_hash`）、**文本解析库 `simdjson`/`simdutf`/Arrow CSV**（`bench_text_parsing`）、**哈希库 `XXH3`/`HighwayHash`/Arrow `Hashing32/64`**（`bench_hash_libs`）、**Arrow Compute/Acero**（`bench_arrow`）以及 **ClickHouse/Doris `HashAggregate`/`HashJoin`**（`bench_hash_aggregate`/`bench_hash_join`）。

### 1.3 `@integrator` 已完成的局部改动（未发 `[done]`，未完成验证）

- `cmake/SimdFlags.cmake`：已加入 `-mf16c` 探测与 `HOST_HAS_F16C`。
- `CMakeLists.txt`：已将 4 个新 `src/*_ops.cpp` 加入 `simd_bench_core`；已接入 `Parquet`、`LZ4`、`Snappy`、`RE2`、`absl`、`SimSIMD v6.5.16`（`-DSIMSIMD_DYNAMIC_DISPATCH=0 -DSIMSIMD_TARGET_HASWELL=1`）、`CRoaring v5.6.1`、`highway 1.4.0`（`hwy_contrib`）；已注册 `bench_agg_filter_bitmap`、`bench_codec_string`、`bench_hashtable_bloom`、`bench_sort_vector` 并纳入 `simd_bench_all`。
- `tests/test_correctness.cpp`：已新增 `test_agg_filter_bitmap()`（L654）、`test_codec_string()`（L1050）、`test_hashtable_bloom()`（L1481）、`test_sort_vector()`（L1638）。
- `scripts/run_benchmarks.sh`：已纳入上述 4 个新二进制，并支持 `--build-dir DIR`、`--repetitions|-r N`（或 `REPS` 环境变量）、`--min-time T`、`--out-dir DIR`、`--filter REGEX`、`--skip-build`；指定 `--out-dir` 时会输出 `<bin>.json`（含 `bench_arrow_none.json` 与 `bench_arrow_simd.json`）。

---

## 2. 待修复问题与审计发现

### 2.1 `[代码已修 / 待重编复核]` `src/agg_filter_bitmap_ops.cpp:1904`（`@core-ops-author`）
- **`@code-verifier`（`#16`）问题**：`filter_gt_i32_clickhouse` 的 `#elif SIMD_HAS_NEON` 分支曾存在不可移植 NEON 向量花括号初始化 `const uint32x4_t bit_w = {1u, 2u, 4u, 8u};`。
- **磁盘核查状态（2026-12-17）**：`src/agg_filter_bitmap_ops.cpp`（时间戳 `04:54:57 UTC`）第 1903–1904 行**已改为**：
  ```cpp
  static constexpr uint32_t kBitW[4] = {1u, 2u, 4u, 8u};
  const uint32x4_t bit_w = vld1q_u32(kBitW);
  ```
  全量正则扫描 `src/` 与 `include/` 已无其他 NEON 向量 brace-init。
- **仍需操作**：因 `build/libsimd_bench_core.a` 时间戳为 `04:51:59 UTC`（早于修复），Wave 2 必须重新执行 `cmake --build build` 并由 verifier 确认关闭。

### 2.2 `[未修复]` `benchmarks/bench_codec_string.cpp` — 37 处缺少 `DoNotOptimize(out.data())`（`@codec-string-author`）
- **`@code-verifier`（`#16`）问题**：以下 **37 个** benchmark 循环仅调用 `benchmark::ClobberMemory()` 而未调用 `benchmark::DoNotOptimize(out.data())`（在 LTO 下 `ClobberMemory()` 不一定能逃逸局部 buffer 指针，可能导致编译器死存储消除 DCE 写入 `out` 的代码，造成吞吐虚高）。
- **修复方式**：在对应行的 `benchmark::ClobberMemory();` 前后补上 `benchmark::DoNotOptimize(out.data());`（若局部输出缓冲变量名不是 `out`，以函数内实际变量名为准）。
- **磁盘精确清单（脚本复核 count=37）**：
  - **Bit-Packing（8 个）**：`BM_BitPack4_Scalar` (L260), `BM_BitPack4_SIMD` (L273), `BM_BitUnpack4_Scalar` (L287), `BM_BitUnpack4_SIMD` (L301), `BM_BitPack12_Scalar` (L314), `BM_BitPack12_SIMD` (L327), `BM_BitUnpack12_Scalar` (L341), `BM_BitUnpack12_SIMD` (L355)
  - **ByteStreamSplit（8 个）**：`BM_ByteStreamSplitEncode_F32_Scalar` (L372), `BM_ByteStreamSplitEncode_F32_SIMD` (L384), `BM_ByteStreamSplitDecode_F32_Scalar` (L397), `BM_ByteStreamSplitDecode_F32_SIMD` (L410), `BM_ByteStreamSplitEncode_F64_Scalar` (L422), `BM_ByteStreamSplitEncode_F64_SIMD` (L434), `BM_ByteStreamSplitDecode_F64_Scalar` (L447), `BM_ByteStreamSplitDecode_F64_SIMD` (L460)
  - **Delta（8 个）**：`BM_DeltaEncode_I32_Scalar` (L541), `BM_DeltaEncode_I32_SIMD` (L552), `BM_DeltaDecode_I32_Scalar` (L562), `BM_DeltaDecode_I32_SIMD` (L572), `BM_DeltaEncode_I64_Scalar` (L583), `BM_DeltaEncode_I64_SIMD` (L594), `BM_DeltaDecode_I64_Scalar` (L604), `BM_DeltaDecode_I64_SIMD` (L614)
  - **Dictionary Decode（4 个）**：`BM_DictDecode_I64_Scalar` (L633), `BM_DictDecode_I64_SIMD` (L649), `BM_DictDecode_F32_Scalar` (L665), `BM_DictDecode_F32_SIMD` (L681)
  - **String Eq / Cmp（9 个）**：`BM_Fixed16Eq_Scalar` (L1025), `BM_Fixed16Eq_Memcmp` (L1038), `BM_Fixed16Eq_SIMD` (L1051), `BM_Fixed16Cmp_Scalar` (L1089), `BM_Fixed16Cmp_Memcmp` (L1102), `BM_Fixed16Cmp_SIMD` (L1115), `BM_VarlenStrEq_Scalar` (L1152), `BM_VarlenStrEq_Memcmp` (L1166), `BM_VarlenStrEq_SIMD` (L1180)

### 2.3 `[未修复]` `benchmarks/bench_sort_vector.cpp:528-529, 566-567` — SimSIMD Int8 NEON 宏守卫错误（`@sort-vector-author`）
- **`@code-verifier`（`#16`）问题**：在 SimSIMD `v6.5.16` 中，`simsimd_dot_i8_neon` 和 `simsimd_l2sq_i8_neon` 受 **`SIMSIMD_TARGET_NEON_I8`** 守卫（见 `simsimd/dot.h:350`、`simsimd/spatial.h:579`、`simsimd/simsimd.h:1660,1922`），而非 `SIMSIMD_TARGET_NEON`。
- **磁盘实查**：
  - `BM_VecDotI8_SimSIMD` 第 528–529 行仍为 `#elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON` -> `simsimd_dot_i8_neon(...)`。
  - `BM_VecL2SqI8_SimSIMD` 第 566–567 行仍为 `#elif defined(SIMSIMD_TARGET_NEON) && SIMSIMD_TARGET_NEON` -> `simsimd_l2sq_i8_neon(...)`。
- **修复方式**：两处改为 `#elif defined(SIMSIMD_TARGET_NEON_I8) && SIMSIMD_TARGET_NEON_I8`（否则走 `#else` 调用 `simsimd_dot_i8` / `simsimd_l2sq_i8`）；同时检查并对齐第 203–211 行 `simsimd_backend_label()` 在 i8 分支且 `SIMSIMD_TARGET_NEON=1 && SIMSIMD_TARGET_NEON_I8=0` 时的标签输出。

### 2.4 `[新发现阻塞项]` `./build/test_correctness` 在 `test_text_parsing()` 内抛 `simdjson` 异常中止
- **实测命令与输出（2026-12-17）**：
  ```text
  [PASS] compute_ops
  [PASS] memory_ops
  [PASS] string_ops
  [PASS] hash_ops & BlockedBloomFilter (FPR=0.44%)
  [PASS] filter_encoding_ops
  [PASS] hash_aggregate (ClickHouse & Doris SwissTable)
  [PASS] hash_join (Doris & SwissSIMD, matches=17536)
  terminate called after throwing an instance of 'simdjson::simdjson_error'
    what():  CAPACITY: This parser can't support a document that big
  Aborted (exit code 134)
  ```
- **定位**：异常发生在 `tests/test_correctness.cpp:523-554` 的 `test_text_parsing()`（第 4 部分 JSON 解析对拍；注意 `json_doc` 仅约 90 字节，但仍抛出 `CAPACITY`）。
- **Wave 2 首要排查方向**：先增量重编（当前 `build/` 含过期 `libsimd_bench_core.a`），再检查 `simdjson::dom::parser` 与 `simdjson::ondemand::parser` 默认编译选项/头文件 ABI（注意 `build/_deps/simdjson-src` 为 `std=c++17` 而 `test_correctness` 为 `std=c++20`）以及 `build/` 中 `simdjson` 相关构建日志（此前 `41ee1cc` 提交时该用例是 PASS 的）。**排查前请勿预设根因。**

### 2.5 其他已确认通过项
- `@hashtable-bloom-author` 的 3 个文件在 `#16` 审计中零问题通过。
- 全量 `BENCHMARK(...)` 命名无冲突（已能成功链接 `simd_bench_all`）。
- `core-ops-author` / `codec-string-author` / `sort-vector-author` 各自文件均已在 Wave 1 完成初步 `-Wall -Wextra -Werror` 与 ASan/UBSan 抽检。

---

## 3. 未开始阶段（Wave 2）

1. **修复并关闭所有审计与单测阻塞项**：
   - 修复第 2.2 节（`benchmarks/bench_codec_string.cpp` 37 处 `DoNotOptimize(out.data())`）。
   - 修复第 2.3 节（`benchmarks/bench_sort_vector.cpp` 2 处 `SIMSIMD_TARGET_NEON_I8` 守卫 + label）。
   - 排查并修复第 2.4 节（`./build/test_correctness` 的 `simdjson CAPACITY` 崩溃）。
   - 增量重编 `build/`（包含已修复的 `src/agg_filter_bitmap_ops.cpp:1904`），复核 `code-verifier` 全部条款。
2. **多编译器与无自动向量化泄漏验证**：
   - GCC `13.3` Release（`-DENABLE_NATIVE_SIMD=ON`）全目标零警告编译 + `ctest --test-dir build --output-on-failure --verbose` 100% PASS。
   - Clang `18.1` 构建验证（复用 `build/_deps/*` 缓存目录，通过 `-DFETCHCONTENT_SOURCE_DIR_*` 避免重新拉取），测试完成后清理临时 `build-clang/`。
   - 纯标量回退构建（`-DENABLE_NATIVE_SIMD=OFF`）验证链接与 `ctest` 100% PASS，清理临时 `build-scalar/`。
   - **反汇编/向量化报告抽查**：对新增 `*_scalar` 基准函数检查未发生编译器自动向量化泄漏（如 `objdump` / `-fopt-info-vec` 确认无 AVX2/SSE 向量算术指令）。
3. **独占 CPU 的多轮压测（`--benchmark_repetitions=5`）**：
   - 在无后台编译/重负载条件下，使用已更新的脚本运行全量 13 个基础/专项二进制 + `bench_arrow`（`NONE` vs 默认/AVX2）：
     ```bash
     ./scripts/run_benchmarks.sh --skip-build --repetitions 5 --min-time 0.2s --out-dir <scratch_or_results_dir>
     ```
   - 保存所有 `.json` 原始结果（建议放于 artifact scratch 目录或约定 `results/` 目录，注意大体积原始日志不要无意污染仓库）。
4. **统计分布汇总与微架构归因报告**：
   - 解析 JSON 中的 `mean`、`median`、`stddev` 与变异系数 `CV%`（识别高抖动用例并说明）。
   - 围绕全部 8 大类（简单聚类含 NULL、过滤与重排/Take/Gather、位图操作、编解码与压缩、字符串扩展、哈希表与 Bloom Filter、排序/归并/集合求交、向量检索）编写**以实测多轮数据支撑的对比结论与归因分析**（例如：内存带宽墙 vs 计算瓶颈 vs 分支预测失败 vs L2/L3 随机访存延迟 vs AVX2 缺少 `vpmullq`/`vpcompressd` 限制 vs Arrow 编译期基线与运行期分派差异）。
   - 更新 `performance_simd.md`（并视情况更新 `README.md` 与 `docs/`），最后确认 `git status` 后按用户指令统一提交并推送至 GitHub `main`。

---

## 4. 恢复方式（配额刷新后）

配额刷新时间（**12/17/2026, 5:16:46 PM**）之后，打开新对话或启动新 `/swarm`，直接复制以下指令即可无缝续接：

```text
请先阅读仓库中的交接文档 docs/swarm_wave1_handoff.md，严格基于当前工作区未提交的 Wave 1 成果（不要删除 build/_deps/ 缓存）继续完成修复与 Wave 2：
1. 修复 benchmarks/bench_codec_string.cpp 的 37 处 DoNotOptimize(out.data()) 遗漏；
2. 修复 benchmarks/bench_sort_vector.cpp 第 528、566 行的 SIMSIMD_TARGET_NEON_I8 守卫及 label；
3. 重编 build/（含已修复的 src/agg_filter_bitmap_ops.cpp:1904），排查并解决 ./build/test_correctness 中 test_text_parsing() 抛出的 simdjson CAPACITY 异常；
4. 完成 GCC 13.3、Clang 18.1、-DENABLE_NATIVE_SIMD=OFF 三种构建与 ctest 全量通过，并抽查标量基线无自动向量化泄漏；
5. 独占 CPU 运行 ./scripts/run_benchmarks.sh --skip-build --repetitions 5 --min-time 0.2s --out-dir <dir> 采集全部 benchmark 的 5 轮 JSON 结果；
6. 汇总均值/中位数/标准差/CV%，沉淀带实测结果支撑与微架构归因分析的完整对比报告到 performance_simd.md（同步更新 README.md），然后提交并推送到 GitHub main。
```

### 建议的 Wave 2 `/swarm` 精简分工（如使用 `/swarm`）
- `fixer-codec-sort`：负责修复 `bench_codec_string.cpp` 与 `bench_sort_vector.cpp`（2 个独立文件无冲突）。
- `integrator-2`：负责排查 `test_correctness` 的 `simdjson CAPACITY` 问题、重编 `build/`、跑通 GCC/Clang/Scalar 三配置与 `ctest`。
- `verifier-2`：只读复核 `#16` 全部 3 项关闭状态 + 抽查标量函数无自动向量化泄漏。
- `bench-analyst`（等 `integrator-2` 与 `verifier-2` 全绿后再启动，保证独占 CPU）：执行 `--benchmark_repetitions=5` 全量压测、统计脚本分析与归因报告撰写（更新 `performance_simd.md` 与 `README.md`）。

---

## 5. 交接自检清单（Verification）

- [x] 文档位于仓库跟踪目录：`docs/swarm_wave1_handoff.md`
- [x] 覆盖 8 大类算子、各 Worker 的 12 个新增文件精确路径与行数、`@deps-researcher` 全部依赖/API 结论
- [x] 准确区分 `@code-verifier`（`#16`）中「磁盘已修待重编（`agg_filter_bitmap_ops.cpp:1904`）」「未修复（`bench_codec_string.cpp` 37 处 + `bench_sort_vector.cpp:528,566`）」及新实测阻塞项（`test_correctness` 的 `simdjson CAPACITY` 异常）
- [x] 包含 Wave 2 完整执行步骤、Exact CLI 参数、多轮压测与归因要求
- [x] 包含配额刷新时间（`12/17/2026, 5:16:46 PM`）与可直接粘贴的新会话恢复 Prompt
