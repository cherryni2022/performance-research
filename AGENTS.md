# AGENTS.md — `performance-research` 协作与开发指南

本文件为 AI Coding Agent 与协作者提供项目目标、目录结构、运行环境、常用命令、已完成进度及强制规范。

---

## 1. 工作目标

本项目面向**高性能数据存储、底层基础库与 OLAP 查询计算引擎中的 SIMD 性能优化**，核心目标包括：

1. **体系化调研**：梳理底层函数库（`glibc`、`xxHash`、`HighwayHash`、`simdjson`、`simdutf`、`SimSIMD`、`CRoaring`、`Google Highway VQSort`、`Abseil`、`LZ4`、`Snappy`、`RE2`）、Apache Arrow / Parquet C++，以及 ClickHouse、Apache Doris、Velox、Meta F14 等引擎的 SIMD 加速点与工程边界。
2. **跨平台 C++ Benchmark 套件**：使用 CMake 管理（C++17 为主体；链接 Apache Arrow 26.0.1 头文件时使用 C++20），支持 Linux（x86_64 / ARM64）与 macOS（Intel / Apple Silicon），覆盖全类底层原语与典型 OLAP 算子（`HashAggregate`、`HashJoin`）。
3. **多轮实测与归因分析**：在独占 CPU 条件下执行多轮重复压测（`--benchmark_repetitions=5`），输出带统计分布（`median` / `mean ± stddev` / `CV%`）的对比报告与微架构级归因分析（Roofline 带宽墙、分支预测失败、Cache 局部性、`vpgather` / 缺少 `vpmullq` 等指令制约），并将原始结果持久化到 `results/`。

---

## 2. 必须遵守的规则（Rules）

1. **每次完成一次代码更新、分析或报告后，必须提交并推送到 GitHub**
   - 改动完成后先跑通对应构建 / `ctest` 或数据核验，清理临时文件（如 `__pycache__/`、`build-clang/`、`build-scalar/`），再执行 `git add`、`git commit` 与 `git push`。
   - 汇报时注明目标分支、commit hash 与 GitHub 链接；未获明确指令时，**不要强制推送或擅自覆盖/合并 `main`**（当前开发分支为 `wip/simd-wave1`）。
2. **保证公平基准与防编译器优化失真**
   - 所有 `*_scalar` 标量基线函数必须加 `SIMD_NO_AUTOVEC_FN`，热循环内必须加 `SIMD_NO_AUTOVEC_LOOP`（零指令 `asm volatile("")` 屏障）；独立标量第三方编译单元（如 `src/xxh3_scalar.cpp`、`hh_portable.cc`）必须加 `-fno-tree-vectorize`。
   - 所有写出局部缓冲区的 benchmark 循环必须显式调用 `benchmark::DoNotOptimize(<out>.data())`（不可仅依赖裸 `benchmark::ClobberMemory()`，防止 LTO 死存储消除 DCE），并正确调用 `SetBytesProcessed` / `SetItemsProcessed`。
   - 涉及原地修改输入（如 `BM_Sort*`）须在 `PauseTiming()` / `ResumeTiming()` 内恢复数据。
3. **跨平台可移植性与内存安全**
   - x86 intrinsics 必须置于 `#if SIMD_X86_64` / `#if SIMD_HAS_AVX2` 等宏守卫下，并提供 ARM64 NEON 与标量回退路径。
   - **禁止**使用 NEON 向量花括号初始化（如 `uint32x4_t x = {1,2,3,4};`），统一使用 `static constexpr` 数组 + `vld1q_*` 加载。
   - 对齐内存分配统一使用 `posix_memalign` / `AlignedVector`（带 64B right-padding），避免 `aligned_alloc`（macOS 对齐限制）和 Linux 专属头（如 `<malloc.h>`）。
4. **数据真实性与可溯源性**
   - 严禁编造、推算或混用不同数据集/规模的吞吐与加速比；报告中的每个数字必须可直接由 `results/runs/<run_id>/json/*.json`（及 `results/legacy/single_run_console/*.txt` 原始日志）复算核验。
   - 当存在 rep-1 冷启动或调度抢占尖峰（CV% 偏高）时，主指标统一采用 **Median** 并同时标明 **CV%**。
5. **构建与依赖红线**
   - **切勿删除 `build/_deps/` 缓存目录**（临时验证 `build-clang/`、`build-scalar/` 时请通过 `-DFETCHCONTENT_SOURCE_DIR_*` 复用 `build/_deps/*`）。
   - `CMakeLists.txt` 的 `link_optional_simd_libs()` 中，静态 FetchContent 库（`simdjson`、`simdutf`、`nlohmann_json`、`xxh3_multi_isa`、`highwayhash_core`）**必须排在 `Arrow` / `Parquet` 之前**，避免 Ubuntu `libparquet.so.2600` 导出的旧版 `simdjson::` 符号劫持链接并导致 `CAPACITY` / `SIGSEGV` 崩溃。
   - `SimSIMD` 必须锁定 **`v6.5.16`**（`v7.x` 已改名 `numkong` 并移除 `include/simsimd/`）；x86_64 启用 `_haswell` 需要 `-mf16c` 与 `-DSIMSIMD_TARGET_HASWELL=1`；Int8 NEON 符号须使用 `SIMSIMD_TARGET_NEON_I8` 守卫（而非 `SIMSIMD_TARGET_NEON`）。
   - 新增 benchmark 后必须校验 `simd_bench_all` 无重复 `BENCHMARK(...)` 名称。
6. **文档同步与并发边界**
   - 若使用 `/swarm` 或多 Agent 并行开发，遵循“一人一文件/一目标”原则，避免多 Worker 同时编辑同一文件；Verifier 默认只读。
   - 代码、脚本、结论变更后同步更新 `README.md`、`performance_simd.md` 或 `docs/benchmark_report_5reps.md`。

---

## 3. 代码结构组织

```text
performance-research/
├── AGENTS.md                        # 本文件：Agent 规则、结构与运行指南
├── CMakeLists.txt                   # CMake 3.18+，依赖探测/FetchContent、库与全部 benchmark/test 目标
├── cmake/
│   └── SimdFlags.cmake              # 跨平台 ISA 探测（x86_64: SSE4.2/POPCNT/PCLMUL/F16C/AVX2/FMA/BMI2；ARM64: NEON+CRC32）
├── include/simd_bench/              # 15 个公共头文件
│   ├── simd_config.h                # ISA 宏、AlignedVector(64B+padding)、prefetch、防自动向量化宏、ctz/popcount
│   ├── compute_ops.h                # 基础计算（Sum/Dot/MinMax/SAXPY/CmpGt/PrefixSum）
│   ├── memory_ops.h                 # 内存块与位图 AND+Popcount
│   ├── string_ops.h                 # 基础字符串（strlen/to_lower/is_ascii/count_char/substr_find/hex_encode）
│   ├── hash_ops.h                   # 批量 Hash（Murmur/HW CRC32C/SIMD）、Stripe Hash、BlockedBloomFilter
│   ├── filter_encoding_ops.h        # Filter、SelectionVector、Parquet BitUnpack/BSS/Delta
│   ├── text_ops.h                   # UTF-8 标量 DFA、Base64 标量、CSV 解析、AVX2+PCLMULQDQ/NEON CSV 结构扫描
│   ├── xxh3_variants.h              # XXH3 多 ISA 独立编译单元接口（Scalar/SSE2/AVX2/NEON）
│   ├── arrow_hashing32.h            # Apache Arrow Compute 导出符号 Hashing32/Hashing64 ABI 绑定
│   ├── hash_aggregate.h             # ClickHouse 风格 & Doris SwissTable 风格 HashAggregate + 条件聚合
│   ├── hash_join.h                  # Doris 风格 (first/next + SIMD Bloom) & SwissTable SIMD HashJoin
│   ├── agg_filter_bitmap_ops.h      # 扩展 Cat 1-3：含 NULL 简单聚合、Filter/Take/SelVec、完整位图操作
│   ├── codec_string_ops.h           # 扩展 Cat 4-5：BitPack/BSS/Delta/Dict/RLE/LZ4/Snappy 与字符串/LIKE/Regex
│   ├── hashtable_bloom_ops.h        # 扩展 Cat 6：SwissTable/F14 Tag 匹配、5 种哈希表、Parquet SBBF Bloom
│   └── sort_vector_ops.h            # 扩展 Cat 7-8：SIMD Quicksort、Bitonic Merge、集合求交、向量距离检索
├── src/                             # 16 个实现源文件（12 个 *_ops/算子实现 + 4 个 xxh3_{scalar,sse2,avx2,neon}.cpp）
├── benchmarks/                      # 15 个文件（bench_main.cpp + 14 个独立 benchmark 源码，均汇总进 simd_bench_all）
│   ├── bench_compute.cpp            ├── bench_text_parsing.cpp       ├── bench_agg_filter_bitmap.cpp
│   ├── bench_memory.cpp             ├── bench_hash_libs.cpp          ├── bench_codec_string.cpp
│   ├── bench_string.cpp             ├── bench_hash_aggregate.cpp     ├── bench_hashtable_bloom.cpp
│   ├── bench_hash.cpp               ├── bench_hash_join.cpp          ├── bench_sort_vector.cpp
│   └── bench_filter_encoding.cpp    └── bench_arrow.cpp
├── tests/
│   └── test_correctness.cpp         # 15 组位级一致性与外部库对拍单测（CTest: simd_correctness）
├── scripts/
│   ├── run_benchmarks.sh            # 19 个 Suite（含 Arrow NONE 子集）一键构建、单测、采集与分析脚本
│   ├── bench_manifest.py            # simd-bench-run/v1 manifest.json 生成与历史数据导入工具
│   ├── convert_console_logs.py      # 旧控制台日志（*.txt）转统一 Google Benchmark JSON 工具
│   └── analyze_benchmarks.py        # 纯标准库 Python：覆盖校验、Arrow 分发、自动 SIMD 加速比、跨运行对比与 CSV 导出
├── docs/
│   ├── benchmark_report_5reps.md    # 8 大类 1,264 用例 × 5 轮压测统计分布与微架构归因报告
│   └── swarm_wave1_handoff.md       # Wave 1→2 交接历史记录（已标记完成）
├── results/                         # 统一归档目录（见 results/README.md）
│   ├── README.md                    # 结果目录规范、manifest schema、Suite 清单与运行索引
│   ├── runs/
│   │   ├── LATEST                   # 最新一次 run_benchmarks.sh 产出的 run_id
│   │   └── <run_id>/                # manifest.json、json/*.json、logs/*、digest.md、summary.csv
│   └── legacy/single_run_console/   # 6 份早期单轮控制台原始日志（已同步转换为 legacy JSON run）
├── performance_simd.md              # 项目总调研与实测报告
└── README.md                        # 环境安装、构建与运行说明
```

---

## 4. 运行环境与依赖

### 4.1 已验证参考环境
- **硬件**：Intel Xeon @ 2.30 GHz（4 cores，Haswell），L1d 32 KiB（×2）、L2 256 KiB（×2）、L3 45 MiB 共享；支持 `SSE4.2 / AVX / AVX2 / FMA / F16C / BMI1 / BMI2 / POPCNT / PCLMULQDQ`（无 AVX-512）。
- **工具链**：Ubuntu 24.04 LTS，GCC `13.3.0`，Clang `18.1.3`，CMake `3.28.3`，Ninja，Python `3.12`。
- **提示**：系统 `libbenchmark` 1.8.3 会打印 `Library was built as DEBUG` 提示，但本项目全部目标与静态内核均以 Release `-O3` 编译。

### 4.2 外部依赖（系统优先，缺失自动 `FetchContent`）
- **系统已装/可 apt 安装**：Apache Arrow & Parquet `26.0.1`（**需要 C++20**；`ARROW_WITH_RE2` 与 `LZ4`/`LZ4_FRAME`/`SNAPPY`/`ZSTD` Codec 均可用；无 `arrow::compute::Equal` 包装，须用 `CallFunction("equal", ...)`）、`libbenchmark-dev` `1.8.3`、`libxxhash-dev` `0.8.2`、`nlohmann-json3-dev` `3.11.3`、`liblz4-dev` `1.9.4`、`libsnappy-dev` `1.1.10`、`libre2-dev` `10.0.0`、`libabsl-dev` `20220623.1`（**不走 FetchContent**，仅系统存在时启用 `SIMD_BENCH_HAS_ABSL`）。
- **`FetchContent` 锁定版本**：`google/benchmark v1.8.3`、`simdjson v5.4.1`、`simdutf v9.5.1`（`SIMDUTF_ALWAYS_INCLUDE_FALLBACK=ON`）、`nlohmann/json v3.11.3`、`xxHash v0.8.4`（系统无 `xxhash.h` 时使用）、`google/highwayhash f8381f3331d9c56a9792f9b4a35f61c41108c39e`、`google/snappy 1.3.1`、`ashvardanian/SimSIMD v6.5.16`、`RoaringBitmap/CRoaring v5.6.1`、`google/highway 1.4.0`（`hwy_contrib`）。

### 4.3 CMake 选项
- `ENABLE_NATIVE_SIMD`（默认 `ON`）：启用宿主 SIMD 指令集标志；设 `OFF` 用于验证纯标量回退。
- `ENABLE_ARROW_BENCH`（默认 `ON`）：探测并启用 Apache Arrow / Parquet 相关基准与单测。
- `ENABLE_EXT_SIMD_LIBS`（默认 `ON`）：启用外部文本/哈希/压缩/Roaring/VQSort/SimSIMD 依赖。
- `BUILD_TESTING`（默认 `ON`）：构建 `test_correctness` 并注册 CTest。

---

## 5. 常用脚本与命令

```bash
# 1. 标准 Release 构建（GCC + Ninja）与全量正确性单测
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build -j "$(nproc)"
ctest --test-dir build --output-on-failure --verbose

# 2. Clang 18 验证（复用 build/_deps/* 缓存，避免重拉依赖）
cmake -S . -B build-clang -G Ninja -DCMAKE_BUILD_TYPE=Release \
  -DCMAKE_C_COMPILER=clang -DCMAKE_CXX_COMPILER=clang++ \
  -DFETCHCONTENT_SOURCE_DIR_SIMDJSON="$PWD/build/_deps/simdjson-src" \
  -DFETCHCONTENT_SOURCE_DIR_SIMDUTF="$PWD/build/_deps/simdutf-src" \
  -DFETCHCONTENT_SOURCE_DIR_HIGHWAYHASH_SRC="$PWD/build/_deps/highwayhash_src-src" \
  -DFETCHCONTENT_SOURCE_DIR_SIMSIMD="$PWD/build/_deps/simsimd-src" \
  -DFETCHCONTENT_SOURCE_DIR_CROARING="$PWD/build/_deps/croaring-src" \
  -DFETCHCONTENT_SOURCE_DIR_HIGHWAY="$PWD/build/_deps/highway-src"
cmake --build build-clang -j "$(nproc)" && ctest --test-dir build-clang --output-on-failure
rm -rf build-clang

# 3. 纯标量回退构建验证（同样可加上述 -DFETCHCONTENT_SOURCE_DIR_*）
cmake -S . -B build-scalar -G Ninja -DCMAKE_BUILD_TYPE=Release -DENABLE_NATIVE_SIMD=OFF
cmake --build build-scalar -j "$(nproc)" && ctest --test-dir build-scalar --output-on-failure
rm -rf build-scalar

# 4. 独占 CPU 全量 19 个 Suite × 5 轮压测（含 Arrow NONE 子集、覆盖校验、manifest 与自动分析）
./scripts/run_benchmarks.sh --skip-build --repetitions 5 --min-time 0.05s

# 5. 按子集 / 过滤 / 绑定 CPU 运行（JSON 写入 results/runs/<run_id>/json/）
./scripts/run_benchmarks.sh --skip-build --suites bench_text_parsing,bench_text_parsing_arrow_none
./scripts/run_benchmarks.sh --skip-build --list-suites

# 6. 重新生成统计摘要 Markdown 与 summary.csv（可选 --baseline 跨运行对比）
python3 scripts/analyze_benchmarks.py results/runs/<run_id>
python3 scripts/analyze_benchmarks.py results/runs/<new_run_id> \
  --baseline results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5

# 7. 检查 benchmark 重名与标量基线无自动向量化泄漏
./build/simd_bench_all --benchmark_list_tests=true | grep '^BM_' | sort | uniq -d
objdump -d -C build/libsimd_bench_core.a | less
```

`scripts/run_benchmarks.sh` 支持参数：`--build-dir DIR`、`--repetitions|-r N`（默认 `5`）、`--min-time T`（默认 `0.05s`）、`--results-root DIR`（默认 `results/runs`）、`--run-id ID`、`--out-dir DIR`、`--filter REGEX`、`--suites a,b,c`、`--list-suites`、`--skip-build`、`--no-analyze`、`--pin-cpu N`。

---

## 6. 已完成工作与仓库状态

### 6.1 覆盖范围与验证结果
- **14 个独立 benchmark 可执行文件 + 统一 `simd_bench_all`**，共 **1,151 个**无重名用例；连同 Arrow `NONE` 对照运行，历史 Haswell 5 轮归档包含 **17 份 JSON / 1,264 个 `(file, case)` × 5 轮**（CPU Time CV% 中位数 **`1.17%`**，**94.1% ≤ 5%**）。统一 runner 已纳入全部 **19 个 Suite**（13 核心 + `bench_arrow` 默认/NONE + `bench_text_parsing`/`bench_hash_libs`/`bench_agg_filter_bitmap`/`bench_codec_string` 各自的 Arrow NONE 子集），并已完成 AVX-512 环境全量 **19 份 JSON / 1,317 用例 × 5 轮**采集（CPU CV% 中位数 **`0.68%`**）。
- **核心与扩展全分类**：基础计算（`bench_compute`）、内存块与位图（`bench_memory`）、基础字符串（`bench_string`）、基础哈希与 Bloom（`bench_hash`）、基础过滤与编码（`bench_filter_encoding`）、文本解析 `simdjson`/`simdutf`/Arrow CSV（`bench_text_parsing`）、哈希库 `XXH3`/`HighwayHash`/Arrow `Hashing32/64`（`bench_hash_libs`）、Arrow Compute/Acero（`bench_arrow`）、ClickHouse/Doris `HashAggregate`/`HashJoin`（`bench_hash_aggregate`/`bench_hash_join`），以及 Wave 1/2 新增的 8 大类专项（`bench_agg_filter_bitmap`、`bench_codec_string`、`bench_hashtable_bloom`、`bench_sort_vector`）。
- **质量与安全验证**：GCC `13.3` AVX2、Clang `18.1.3` AVX2 与 `-DENABLE_NATIVE_SIMD=OFF` 三配置均 **0 warning**；`ctest` 15 组单测 **100% PASS**；`objdump -d` 审计 67 个新增标量内核确认 **0 自动向量化泄漏**。
- **报告与数据归档**：
  - 总报告：[performance_simd.md](./performance_simd.md)
  - 5 轮专项统计与微架构归因报告：[docs/benchmark_report_5reps.md](./docs/benchmark_report_5reps.md)
  - 统一结果目录索引：[results/README.md](./results/README.md)（历史 Haswell 5 轮：`results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5/`；最新 AVX-512 19-Suite 5 轮：`results/runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5/`；单轮控制台日志及转换后 JSON：`results/legacy/single_run_console/` 与 `results/runs/legacy-single-run_intel-xeon-2.30ghz-avx2_r1/`）。

### 6.2 Git 分支与关键提交记录
- **`origin/main`**：`41ee1cc`（文本解析与哈希库专项合入）；本地 `main` 领先 1 个提交 `bdeda37`（Wave 1 交接文档）。
- **`wip/simd-wave1`**（当前活跃分支，已追踪 `origin/wip/simd-wave1`）：
  - `3a60fb0` — 初始 SIMD 调研报告与跨平台 C++ Benchmark 套件
  - `41ee1cc` — 新增 `simdjson`、`simdutf`、Arrow CSV、`XXH3`、`HighwayHash`、Arrow `Hashing32/64` 专项
  - `bdeda37` — 新增 `docs/swarm_wave1_handoff.md` 交接文档
  - `269338b` — Wave 1 8 大类算子与 Benchmark 阶段性快照
  - `48aa01f` — 修复 `libparquet.so` `simdjson` 符号冲突、37 处 `DoNotOptimize`、`SIMSIMD_TARGET_NEON_I8` 守卫；完成三配置验证、5 轮压测、`scripts/analyze_benchmarks.py` 与 `docs/benchmark_report_5reps.md`
  - `2f071dc` — 归档 6 份 `results/bench_*.txt` 单轮原始日志
  - `44011cd` — 归档 17 份 `results/multi_run_5reps/*.json` 与 `results/benchmark_digest_5reps.md`
  - `91cd360` — 新增 `AGENTS.md` 协作与开发指南
  - `fbde317` — 统一 19-Suite `run_benchmarks.sh`、`bench_manifest.py`、`convert_console_logs.py`、增强 `analyze_benchmarks.py`（覆盖率/Arrow 分发 Median/自动加速比/跨运行对比/CSV），并迁移归档历史数据

### 6.3 后续可选方向
- 经确认后可将 `wip/simd-wave1` 发起 PR 或合并至 `main` 并推送。
- 若有 ARM64（Apple Silicon M 系列 / Graviton）或 AVX-512（Ice Lake / Zen 4）硬件，可运行 `run_benchmarks.sh --repetitions 5` 新增跨架构实测与归因章节。
