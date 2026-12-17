# SIMD Performance Research & C++ Benchmark Suite

本项目包含两大部分：
1. **深度调研与实测报告**：
   - [`performance_simd.md`](./performance_simd.md) — 系统梳理底层库（glibc、xxHash、simdjson、simdutf、RoaringBitmap）、Apache Arrow C++（Compute / Parquet / Acero）以及 ClickHouse / Apache Doris 等大数据 OLAP 引擎中的 SIMD 加速技术与实测数据。
   - [`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md) — **全类别 5 轮重复（17 JSON / 1,264 用例 × 5 reps）独占 CPU 实测与微架构归因报告**，完整覆盖 8 大新增分类（聚合含 NULL、过滤/Gather/SelectionVector、位图操作、编解码与压缩、字符串扩展、哈希表与 Bloom Filter、排序/归并/集合求交、向量检索）及 Arrow `NONE` vs `SIMD` 动态分发对照。
2. **跨平台 C++17/C++20 SIMD Benchmark 套件**（CMake 管理，支持 Linux x86_64/ARM64 与 macOS Apple Silicon/Intel；13 个独立基准二进制 + 统一 `simd_bench_all`）：
   - 基础计算 (`bench_compute`)：Int64 Sum、Float32 FMA Dot、MinMax、SAXPY、Predicate Compare、Prefix Sum
   - 内存块与位图 (`bench_memory`)：`memcpy`/`memset`/`memcmp`/`memchr`（对比 Scalar、显式 SIMD 与 glibc/libc）以及 Bitmap AND+Popcount
   - 字符串处理 (`bench_string`)：`strlen`、ASCII `to_lower`、`is_ascii`、分隔符计数、Muła/ClickHouse SIMD 子串查找、Doris `hex_encode`
   - 哈希与布隆过滤器 (`bench_hash`)：批量 64/32-bit Hash（Murmur、HW CRC32C、AVX2/NEON 向量化）、块哈希（对比 XXH3）、256-bit SIMD Blocked Bloom Filter
   - 列存过滤与编码解码 (`bench_filter_encoding`)：ClickHouse 风格列式 Filter、Doris 风格 `SelectionLookupTable`、Parquet Bit-Unpacking（4/8/12/16-bit）、`BYTE_STREAM_SPLIT`、`DELTA_BINARY_PACKED`
   - 文本解析库专项 (`bench_text_parsing`)：`simdjson`（DOM / On-Demand / Minify，对比 `fallback` 与 `nlohmann::json`）、Arrow CSV（`BlockParser` 含 NUL 回退与 `TableReader`）及 AVX2+PCLMULQDQ/NEON 结构扫描、`simdutf`（UTF-8 校验/转码与 Base64 编解码，对比 Arrow `ValidateUTF8` 与标量基线）
   - 哈希库专项 (`bench_hash_libs`)：`XXH3` 多 ISA 独立编译对比（`XXH_SCALAR` / `XXH_SSE2` / `XXH_AVX2` / `XXH_NEON` + `XXH32` / `XXH64` / `XXH3_128`）、`HighwayHash`（`Portable` / `SSE4.1` / `AVX2` / `NEON` / `InstructionSets::Run` + `SipHash-2-4`）、Apache Arrow Compute `Hashing32`（Scalar vs AVX2 批量定长/变长键）、`Hashing64` 与 `ComputeStringHash`
   - 简单聚合含 NULL、过滤重排与位图扩展 (`bench_agg_filter_bitmap`)：`sum`/`min_max`/`count`/`avg`（0%/10%/50% NULL，Scalar / ClickHouse 1B null-map / Doris 64-bit bitmap / Arrow）、`Filter`（含 Fused Doris LUT / Arrow）、`Take/Gather`（`int32`/`int64`，L2/DRAM，seq/clustered/random）、`SelectionVector`（Scalar / Doris LUT / `tzcnt`）、Bitmap `AND/OR`/`popcount`（Muła `vpshufb` / HW `popcnt64` / Arrow）、`bit↔byte`、`bit→index`（`tzcnt` / SIMD 2KB LUT / BMI2）
   - 编解码、压缩与字符串扩展 (`bench_codec_string`)：4/12-bit Bit-Pack/Unpack、`BYTE_STREAM_SPLIT`（对比真实 Parquet 编码器）、Delta、Dictionary 编解码（对比 Arrow `Take`/`DictionaryEncode`）、RLE（run=4/32/256）、`LZ4`/`Snappy`（系统库 vs Arrow Codec `LZ4Raw`/`LZ4Frame`/`Snappy`）、Fixed-16B/Varlen Eq/Cmp、子串搜索（1-char / PR #46289 2-char / Volnitsky / Arrow）、`split`、`LIKE`、`regex`（`std::regex` / `RE2` / SIMD 锚点预过滤 / Arrow）
   - 哈希表与布隆过滤器扩展 (`bench_hashtable_bloom`)：16B/32B SwissTable 与 14-slot Meta F14 tag 匹配微基准；L2/L3 × 负载率 `50%/85%` × 命中率 `10%/90%` 全哈希表探测（`std::unordered_map` / ClickHouse 线性探测 / SwissSIMD / F14 Chunk / `absl::flat_hash_map`）；Bloom Filter 批量插入与探测（Standard K=7 / Parquet SBBF Scalar & AVX2 / Velox-Doris 预取+4× 展开）
   - 排序、集合求交与向量检索 (`bench_sort_vector`)：向量化 Quicksort（`int32`/`int64`/`float`，对比 `std::sort` 与 Google Highway `VQSort`）、Bitonic 归并网络、有序集合求交（Scalar / Galloping / Lemire SIMD / SIMD+Galloping / `CRoaring`）；单对 FP32/INT8 距离（`L2Sq`/`Dot`/`Cosine`，对比 Faiss16 / 自研 4 路 AVX2+FMA / `SimSIMD`）与 1-to-N 48 MiB 批扫（含 `SIMD4x` 查询复用）
   - Apache Arrow C++ 实测 (`bench_arrow`)：Sum、MinMax、Add、Compare、Filter、DictionaryEncode、Bitmap、UTF8 校验，以及 Acero `HashAggregate` 与 `SwissHashJoin`（支持通过 `ARROW_USER_SIMD_LEVEL=NONE` vs `AVX2` 对比）
   - 典型 OLAP 引擎算子实现 (`bench_hash_aggregate`, `bench_hash_join`)：
     - **HashAggregate**：Scalar `std::unordered_map` vs **ClickHouse 风格**（`FixedHashTable` + 开放寻址 CRC32C + Batch Prefetch + SoA 状态）vs **Doris 风格**（SwissTable 16-byte SIMD 控制字节探测 + Batch Prefetch）+ 条件聚合 SIMD Sum
     - **HashJoin**：Scalar `std::unordered_multimap` vs **Doris 风格**（`first[]`/`next[]` 紧凑数组链 + SIMD Blocked Bloom Runtime Filter + SelectionVector）vs **SwissTable SIMD HashJoin**

---

## 环境准备

### Linux (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake libbenchmark-dev libxxhash-dev \
  nlohmann-json3-dev liblz4-dev libsnappy-dev libre2-dev libabsl-dev

# 可选但推荐：安装 Apache Arrow & Parquet C++ 官方包（以 Ubuntu 24.04 Noble 为例）
wget -qO /tmp/apache-arrow-apt-source.deb \
  "https://packages.apache.org/artifactory/arrow/ubuntu/apache-arrow-apt-source-latest-$(lsb_release --codename --short).deb"
sudo apt-get install -y /tmp/apache-arrow-apt-source.deb
sudo apt-get update
sudo apt-get install -y libarrow-dev libarrow-compute-dev libarrow-acero-dev libparquet-dev
```

### macOS (Apple Silicon M1/M2/M3/M4 或 Intel)
```bash
brew install cmake google-benchmark apache-arrow xxhash simdjson simdutf \
  nlohmann-json lz4 snappy re2 abseil
```
> **依赖自动回退策略**：若系统未安装 `google-benchmark`、`simdjson`、`simdutf`、`nlohmann-json`、`xxHash`、`Snappy`、`CRoaring`（锁定 `v5.6.1`）、`SimSIMD`（锁定 `v6.5.16`，勿升至 `v7.x`）或 `Google Highway`（锁定 `1.4.0`），CMake 会自动通过 `FetchContent` 拉取锁定版本（`google/highwayhash` 始终由 CMake 以多 ISA 目标源码编译）；`absl::flat_hash_map` 仅在系统已安装时自动启用（`SIMD_BENCH_HAS_ABSL=1`）；若未安装 `apache-arrow`/`parquet`，其余基准与测试仍可正常编译运行。

---

## 编译与运行

```bash
# 1. 一键编译、运行正确性单测与全量 Benchmark（默认 1 轮）
chmod +x scripts/run_benchmarks.sh
./scripts/run_benchmarks.sh

# 2. 推荐：多轮重复压测（5 reps）+ 自动生成统计摘要报告
./scripts/run_benchmarks.sh --repetitions 5 --min-time 0.05s --out-dir results/multi_run_5reps
python3 scripts/analyze_benchmarks.py results/multi_run_5reps -o results/benchmark_digest_5reps.md

#    如需跳过构建直接重跑、按正则过滤或指定构建目录：
./scripts/run_benchmarks.sh --skip-build --build-dir build --repetitions 5 \
  --filter "BM_SortI32_" --out-dir results/sort_only

# 3. 或手动分步构建运行
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure

# 4. 单独运行各类专项 Benchmark
./build/bench_agg_filter_bitmap
./build/bench_codec_string
./build/bench_hashtable_bloom
./build/bench_sort_vector
./build/bench_text_parsing
./build/bench_hash_libs
./build/bench_hash_aggregate
./build/bench_hash_join

# 5. 对比 Apache Arrow 内部运行期 SIMD 动态分发 (x86_64)
ARROW_USER_SIMD_LEVEL=NONE ./build/bench_arrow
ARROW_USER_SIMD_LEVEL=AVX2 ./build/bench_arrow

#    对新增套件中的 Arrow 子集采集 NONE 对照组 JSON
ARROW_USER_SIMD_LEVEL=NONE ./build/bench_agg_filter_bitmap \
  --benchmark_filter="_Arrow" --benchmark_repetitions=5 --benchmark_min_time=0.05s \
  --benchmark_out=results/multi_run_5reps/bench_agg_arrow_none.json --benchmark_out_format=json
ARROW_USER_SIMD_LEVEL=NONE ./build/bench_codec_string \
  --benchmark_filter="Arrow" --benchmark_repetitions=5 --benchmark_min_time=0.05s \
  --benchmark_out=results/multi_run_5reps/bench_codec_arrow_none.json --benchmark_out_format=json
```
