# SIMD Performance Research & C++ Benchmark Suite

本项目包含两大部分：
1. **深度调研与实测报告**：[`performance_simd.md`](./performance_simd.md) — 系统梳理底层库（glibc、xxHash、simdjson、RoaringBitmap）、Apache Arrow C++（Compute / Parquet / Acero）以及 ClickHouse / Apache Doris 等大数据 OLAP 引擎中的 SIMD 加速技术与实测数据。
2. **跨平台 C++ SIMD Benchmark 套件**（CMake 管理，支持 Linux x86_64/ARM64 与 macOS Apple Silicon/Intel）：
   - 基础计算 (`bench_compute`)：Int64 Sum、Float32 FMA Dot、MinMax、SAXPY、Predicate Compare、Prefix Sum
   - 内存块与位图 (`bench_memory`)：`memcpy`/`memset`/`memcmp`/`memchr`（对比 Scalar、显式 SIMD 与 glibc/libc）以及 Bitmap AND+Popcount
   - 字符串处理 (`bench_string`)：`strlen`、ASCII `to_lower`、`is_ascii`、分隔符计数、Muła/ClickHouse SIMD 子串查找、Doris `hex_encode`
   - 哈希与布隆过滤器 (`bench_hash`)：批量 64/32-bit Hash（Murmur、HW CRC32C、AVX2/NEON 向量化）、块哈希（对比 XXH3）、256-bit SIMD Blocked Bloom Filter
   - 列存过滤与编码解码 (`bench_filter_encoding`)：ClickHouse 风格列式 Filter、Doris 风格 `SelectionLookupTable`、Parquet Bit-Unpacking（4/8/12/16-bit）、`BYTE_STREAM_SPLIT`、`DELTA_BINARY_PACKED`
   - Apache Arrow C++ 实测 (`bench_arrow`)：Sum、MinMax、Add、Compare、Filter、DictionaryEncode、Bitmap、UTF8 校验，以及 Acero `HashAggregate` 与 `SwissHashJoin`（支持通过 `ARROW_USER_SIMD_LEVEL=NONE` vs `AVX2` 对比）
   - 典型 OLAP 引擎算子实现 (`bench_hash_aggregate`, `bench_hash_join`)：
     - **HashAggregate**：Scalar `std::unordered_map` vs **ClickHouse 风格**（`FixedHashTable` + 开放寻址 CRC32C + Batch Prefetch + SoA 状态）vs **Doris 风格**（SwissTable 16-byte SIMD 控制字节探测 + Batch Prefetch）+ 条件聚合 SIMD Sum
     - **HashJoin**：Scalar `std::unordered_multimap` vs **Doris 风格**（`first[]`/`next[]` 紧凑数组链 + SIMD Blocked Bloom Runtime Filter + SelectionVector）vs **SwissTable SIMD HashJoin**

---

## 环境准备

### Linux (Ubuntu / Debian)
```bash
sudo apt-get update
sudo apt-get install -y build-essential cmake libbenchmark-dev libxxhash-dev

# 可选但推荐：安装 Apache Arrow C++ 官方包（以 Ubuntu 24.04 Noble 为例）
wget -qO /tmp/apache-arrow-apt-source.deb \
  "https://packages.apache.org/artifactory/arrow/ubuntu/apache-arrow-apt-source-latest-$(lsb_release --codename --short).deb"
sudo apt-get install -y /tmp/apache-arrow-apt-source.deb
sudo apt-get update
sudo apt-get install -y libarrow-dev libarrow-compute-dev libarrow-acero-dev
```

### macOS (Apple Silicon M1/M2/M3/M4 或 Intel)
```bash
brew install cmake google-benchmark apache-arrow xxhash
```
> 若系统未安装 `google-benchmark`，CMake 会自动通过 `FetchContent` 拉取 `v1.8.3`；若未安装 `apache-arrow`，除 `bench_arrow` 外的全部 benchmark 与测试仍可正常编译运行。

---

## 编译与运行

```bash
# 1. 一键编译、运行正确性单测与全量 Benchmark
chmod +x scripts/run_benchmarks.sh
./scripts/run_benchmarks.sh

# 2. 或手动分步构建运行
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
ctest --test-dir build --output-on-failure

# 3. 单独运行某个模块
./build/bench_hash_aggregate
./build/bench_hash_join

# 4. 对比 Apache Arrow 内部 SIMD 开关 (x86_64)
ARROW_USER_SIMD_LEVEL=NONE ./build/bench_arrow
ARROW_USER_SIMD_LEVEL=AVX2 ./build/bench_arrow
```
