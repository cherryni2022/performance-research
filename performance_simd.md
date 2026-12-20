# 高性能数据存储与计算引擎中的 SIMD 优化深度调研与实测报告

> **测试与代码仓库**：本报告配套完整的跨平台 C++17/CMake SIMD Benchmark 套件（支持 Linux x86_64/ARM64 及 macOS Apple Silicon/Intel），包含底层原语、Apache Arrow C++ 实测，以及 ClickHouse / Apache Doris 风格的 `HashAggregate` 与 `HashJoin` 算子实现。

---

## 0. 执行摘要

现代 OLAP 数据库与高性能数据基础设施（glibc、xxHash、simdjson、RoaringBitmap、Apache Arrow、ClickHouse、Apache Doris、DuckDB、Velox 等）普遍通过 **SIMD（Single Instruction, Multiple Data）** 释放 CPU 的数据级并行能力（x86 SSE4.2 128-bit / AVX2 256-bit / AVX-512 512-bit，以及 ARM64 NEON 128-bit / SVE）。

本次调研与实测的核心结论如下：

1. **SIMD 加速具有鲜明的屋顶线（Roofline）分层特征**：在 L1/L2 缓存驻留的计算密集或分支密集型场景下，AVX2 可带来 **10x ~ 53x** 的加速（如 FMA 点积 **20.3x**、CSV 分隔符扫描 **53.5x**、ASCII 校验 **38.3x**、Parquet 4-bit Bit-Unpack **19.2x**、50% 选择率下无分支条件聚合 **24.0x** 与 SelectionVector **19.5x**）；而进入 DRAM 带宽受限区间（如 1M Int64 Sum）后，加速比收敛至 **1.55x ~ 2.9x**，此时优化重心必须转向 **Cache 局部性、软件预取（Prefetch）与列式紧凑内存布局**。
2. **消除分支预测惩罚（Branch Misprediction）往往比单纯加宽计算位宽收益更大**：在 50% 随机选择率下，标量 `Filter` 与 `ConditionalSum` 遭遇约 15~20 cycles/次的分支预测失败惩罚，吞吐骤降至 ~175M rows/s；切换为无分支 SIMD（`movemask` + 查表 `vpermd` 或掩码累加）后吞吐跃升至 **2.42G ~ 4.24G rows/s**（**13.8x ~ 24.0x**）。
3. **Apache Arrow C++ 26.0.1 采用“编译期基线 `xsimd` + 运行期动态分发 AVX2/AVX-512”混合策略（5 轮实测修正）**：在最新独占 CPU 5 轮对照（`ARROW_USER_SIMD_LEVEL=NONE` vs 默认 SIMD，详见 [`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md)）中，`bench_arrow` 的 `BM_Arrow_SumInt64/65536` 获 **2.21×** 加速（中位 `30.21 → 13.68 µs`），`bench_agg_filter_bitmap` 的 `BM_AggNull_SumI64_Arrow/65536/0` 获 **2.24×** 加速（中位 `29.77 → 13.31 µs`；均值 `29.68 → 13.47 µs` 为 **2.20×**），`ValidateUTF8(4K/256K)` 获 **1.44×~1.52×** 加速，`Acero::HashAggregate` 获 **1.45×~1.52×** 加速，`Acero::HashJoin(5%, no BF)` 获 **1.33×** 加速；而引入 10%/50% 随机 NULL 后，`MinMaxI64` / `AvgI64` 反而出现 **0.48× / 0.66×–0.67×** 动态分发倒挂，`DictionaryEncodeInt64(100K)` 剔除 rep-1 尖峰后中位数实际为 **1.00×**。
4. **ClickHouse / Doris 核心算子优化不是孤立的 SIMD 指令替换，而是“算法 + 内存结构 + 批量流水线 + SIMD + 预取”的系统工程**：
   - **HashAggregate（100 万行）**：高基数（30 万分组）下，`std::unordered_map` 因链表节点指针跳转耗时 **428 ms**（5 轮中位刷新 `391.8 ms`）；ClickHouse 风格（开放寻址 + 硬件 CRC32C + 批量预取 + SoA）降至 **78.3 ms（5.47x）**（5 轮中位 `69.26 ms`），Doris 风格（SwissTable 16 字节 SIMD 控制字节并行探测）降至 **70.5 ms（6.07x）**（5 轮中位 `64.66 ms` / **6.06×**）；低基数稠密键场景 ClickHouse `FixedHashTable` 直接数组寻址达 **3.33 ms（300.7M rows/s，4.96x）**（5 轮中位 `2.599 ms` / **6.00×**）。
   - **HashJoin（10 万 Build × 100 万 Probe）**：在 1% 低选择率（典型星型模型）下，Doris 风格（`first[]`/`next[]` 紧凑数组链 + 256-bit SIMD Blocked Bloom Runtime Filter + SIMD SelectionVector）从 `std::unordered_multimap` 的 **97.6 ms** 降至 **7.49 ms（133.5M rows/s，13.03x）**（5 轮中位 `5.992 ms` vs `80.52 ms` / **13.44×**）；而在 100% 选择率下，Bloom Filter 带来约 10%~16% 额外开销，定量验证了生产引擎引入 **自适应 Runtime Filter 旁路机制** 的必要性。
5. **业界主流文本解析与哈希库 SIMD 实测结论（见 5.8 / 5.9 节）**：
   - **文本解析**：`simdjson` v5.4.1（AVX2 + PCLMULQDQ）在纯 Stage 1 结构扫描（Minify）达 **8.36 GiB/s（17.0x vs fallback）**（5 轮中位 `8.83 GiB/s` / **17.48×**），On-Demand 模式解析求和达 **1.39 GiB/s（52.4x vs `nlohmann::json`）**（5 轮中位 `1.38 GiB/s` / **53.91×**）；`simdutf` v9.5.1 在纯 ASCII / 多语种 UTF-8 校验分别达 **61.77 GiB/s（51.8x vs 标量 DFA）** 与 **8.60 GiB/s（13.6x，7.06x vs Arrow）**，Base64 编解码均达 **10.9 ~ 11.2 GiB/s（~10x）**；Arrow CSV `BlockParser` 利用 8B `SSE42Filter` 达 **381 ~ 535 MiB/s**，而 64B AVX2+PCLMULQDQ 结构位图扫描可达 **3.20 ~ 6.40 GiB/s（8.0x ~ 11.7x）**。
   - **哈希库**：`XXH3_64bits` 在输入超过 `240B` SIMD 阈值后释放 AVX2 8-lane 累加器，64KB 吞吐飙升至 **25.32 GiB/s（3.40x vs Scalar、1.88x vs SSE2）**（5 轮中位 `25.11 GiB/s` / **3.80×**）；带密钥抗碰撞哈希 `HighwayHash64` 在 AVX2 下达 **8.36 GiB/s（9.11x vs Portable、4.89x vs SipHash-2-4）**；Apache Arrow 内部批量列哈希 `Hashing32`（AVX2 双键×4-lane）在 16~64B 定长键获 **2.33x ~ 2.85x** 加速（最高 **378.5M keys/s**），变长字符串批哈希获 **1.56x ~ 2.04x** 加速，而 `Hashing64` 因 AVX2 缺少 64×64 乘法指令 `vpmullq` 仅走标量路径，在 16B 键上比 `Hashing32` AVX2 慢 **4.36x**。
6. **8 大新增扩展分类 5 轮多轮统计实测结论（新增 5.10 节，完整报告见 [`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md)）**：
   - 17 个 JSON / **1,264 个用例 × 5 reps**（CPU CV% 中位数 **`1.17%`**，**94.1% ≤ 5%**）全面量化并揭示了多条反直觉微架构规律：**Doris 64-bit Bitmap 聚合**（`Count` 1M 达 `241.5 G/s`）、**Haswell `vpgather` 性能倒挂**（`Take/Gather` 慢 `2.32×–3.39×`、`DictDecode I64` 慢 `4.39×`）、**PR #46289 双字符子串 SIMD**（快 1-char `4.68×–7.32×`）与 **Volnitsky**（16B 达 `14.06 GiB/s`）、**SIMD 锚点预过滤 + RE2**（`2.55 GiB/s`，快 RE2 `3.84×`）、**`absl::flat_hash_map` 全面胜出**（高负载低命中快 `std::unordered_map` `3.86×`）、**Bloom Filter 预取 L2/L3 交叉点**（4MB 下 `VeloxDoris` 达 `7.87×`）、**Google Highway `VQSort`**（快 `std::sort` 最高 `26.23×`）、**`CRoaring and_cardinality`**（50% 稠密 **`2.21 µs / 396.75×`**）以及 **4 路 AVX2+FMA 向量核领先单累加器 `SimSIMD v6.5.16`**（`1.48×–2.77×`，1536D `DotF32` 达 **`122.02 GiB/s`**）。

---

## 1. 底层基础操作算子的 SIMD 分类体系与实现原理

业界底层库（glibc、xxHash、simdjson、RoaringBitmap、Abseil/Folly、FastPFor 等）和存储计算引擎中，SIMD 优化可系统划分为 **六大类别**：

| 类别 | 典型算子 / 函数 | 代表库与引擎 | 核心 SIMD 技术与指令 | 典型加速比 |
| :--- | :--- | :--- | :--- | :--- |
| **1. 基础数值计算** | `Sum`、`Min/Max`、FMA 点积、`SAXPY`、谓词比较、前缀和、向量数学函数 | glibc `libmvec` (SVML)、Eigen、Arrow、ClickHouse | 多路累加器消除指令延迟（`vpaddq`/`vfmadd231ps`）、`vpcmpgtd` + `vpackssdw`、Hillis-Steele 寄存器内 Scan | 4x ~ 20x（L1/L2）<br>1.5x ~ 4x（DRAM） |
| **2. 内存块与位图** | `memcpy`、`memmove`、`memset`、`memcmp`、`memchr`、Bitmap AND/OR/Popcount | glibc `multiarch` (IFUNC)、RoaringBitmap、Arrow | 非对齐 256/512-bit 批量拷贝、ERMS 混合策略、`vpcmpeqb` + `vpmovmskb` + `tzcnt`、Muła `vpshufb` 查表 Popcount / NEON `vcntq` | 5x ~ 70x |
| **3. 字符串与半结构化** | `strlen`、`strcmp`、`to_lower`/`to_upper`、`is_ascii`、UTF-8 校验、分隔符扫描、子串查找、`hex_encode`、JSON 解析 | glibc、simdjson、ClickHouse (`Volnitsky`)、Doris (`vstring_function.h`) | 页边界安全对齐加载、范围比较无分支掩码、首尾双字节 SIMD 过滤、`vpshufb` 16 字节查表、Carry-less 乘法（`pclmulqdq`）处理引号状态 | 10x ~ 53x |
| **4. 哈希与布隆过滤器** | 整型批量 Hash、字节流 Hash、SwissTable 探测、Blocked Bloom Filter | xxHash (XXH3)、Abseil SwissTable、Meta F14、Arrow Acero、ClickHouse、Doris | 硬件 CRC32C（`_mm_crc32_u64`/`__crc32cd`）+ 3~4 路 ILP、512-bit 多累加器 Stripe、`vpmulld` 批量 Avalanche、16B 控制字节 `_mm_cmpeq_epi8`、256-bit `_mm256_testc_si256` | 2x ~ 8x |
| **5. 列式过滤与编码解码** | Columnar Filter、SelectionVector、Bit-Unpacking、`BYTE_STREAM_SPLIT`、`DELTA`、RLE、字典 Gather | ClickHouse (`ColumnsCommon`)、Doris (`bits.h`/`selection.h`/`parquet_kernels`)、Arrow/Parquet、FastPFor | `bytes32/64MaskToBitsMask` 全 0/全 1 快路径、256 项查表 `vpermd`（AVX2）或 `vpcompressd`（AVX-512）、`vpunpcklbw`/`vperm2i128` 字节流转置、NEON `vst4q` | 6x ~ 20x |
| **6. 向量化排序与归并** | Block 内排序、Top-K、多路归并 | Google VQSort (Highway)、Intel x86-simd-sort、ClickHouse/Doris `pdqsort` | SIMD Sorting Network（Bitonic / Odd-Even Merge）、向量化 Partition（`vpcompress` 分区）、向量化归并 | 3x ~ 10x |

### 1.1 基础数值计算与向量数学库
- **多路累加器展开（Multi-Accumulator Unrolling）**：`vpaddq` / `vfmadd231ps` 虽然吞吐为 0.5~1 cycle，但执行延迟通常为 1~5 cycles。通过 4 路独立寄存器累加器（`acc0..acc3`）打破循环依赖链，可完全打满 Intel Haswell/Skylake 及 Apple Silicon 的双发射/三发射 SIMD 流水线。
- **谓词评估与打包（Predicate Evaluation）**：列式引擎对 `col > threshold` 产生 1 字节或 1 比特掩码。AVX2 中 `vpcmpgtd` 一次比较 8 个 `int32`，连续 4 组后使用 `vpackssdw` → `vpacksswb` → `vpermd`（修正 AVX2 跨 128-bit lane 顺序）即可一次输出 32 字节 0/1 掩码。
- **glibc `libmvec`**：自 glibc 2.22 引入（Intel SVML），并在 glibc 2.39 扩展至 AArch64（AdvSIMD/SVE），支持 `sin`、`cos`、`exp`、`log`、`pow` 等超越函数的向量 ABI，使编译器能够自动向量化包含数学函数的循环。
- **前缀和（Prefix Sum）的局限**：由于存在严格的串行数据依赖，寄存器内 Hillis-Steele 扫描虽减少跨元素依赖，但跨向量块仍需 `carry` 串行传递，因此实测加速比显著低于纯数据并行算子。

### 1.2 内存块处理与位图运算（glibc IFUNC 与 Bitmap）
- **glibc `sysdeps/x86_64/multiarch` 与 IFUNC 机制**：glibc 在动态链接阶段通过 `STT_GNU_IFUNC` 读取 `CPUID`，自动将 `memcpy`、`memmove`、`memset`、`memcmp`、`memchr`、`strlen`、`strcmp`、`strchr` 等绑定到当前 CPU 最优的汇编实现（例如 `memmove-avx-unaligned-erms.S`、`memcmp-avx2-movbe.S`、`memchr-evex.S`、`strlen-avx2.S`）。
  - 对于中等块（数 KB~数十 KB），glibc 采用 **4 路展开的 32B/64B 向量读写** 并对齐目标地址，避免 Cache Line Split；
  - 对于超大块，结合 x86 **ERMS (`rep movsb`)** 或非临时存储（Non-Temporal Store `vmovntdq`）绕过缓存污染。
- **Bitmap 位运算与 Popcount**：Arrow、RoaringBitmap、Doris 等大量使用位图表示空值（Validity Bitmap）或倒排/谓词结果。AVX2 缺乏原生 256-bit `vpopcnt`（直到 AVX-512 VPOPCNTDQ 才引入），业界标准方案为 **Wojciech Muła 的 `vpshufb` 查表法**（4-bit nibble 查表 + 每 8 次迭代一次 `vpsadbw` 归约）；而 ARM64 NEON 拥有原生单指令 `vcntq_u8`，实现更加简洁高效。

### 1.3 字符串与半结构化文本处理
- **页边界安全 `strlen`**：绝不能对未对齐字符串尾端盲目做跨 4KB 内存页的 32B 加载（否则触发 SIGSEGV）。标准做法（如 glibc `strlen-avx2.S`）是将首指针向下对齐到 32B 边界，读取后右移丢弃前导无关字节。
- **无分支 ASCII 校验与大小写转换**：
  - ASCII 快速校验：将 64 字节连续做按位 OR（`vpor`），循环结束仅检查一次 `vpmovmskb == 0`（无任何字节最高位为 1），成为 Arrow、Doris、simdjson 中 UTF-8 校验的核心快路径。
  - 大小写转换：利用 `('A'-1 < c) & (c < 'Z'+1)` 生成掩码，按位与 `0x20` 后 `vpor` 回原字符，零分支一次处理 32 字节。
- **子串搜索（Muła / ClickHouse `Volnitsky`）**：同时将 `needle` 的首字节与尾字节广播至两个 YMM 寄存器，并行比对 `haystack[i]` 与 `haystack[i + nlen - 1]`，仅对首尾同时命中的极少数候选位调用 `memcmp`，避免逐字节比较。
- **Hex 编码（Doris `vstring_function::hex_encode`）**：利用 `pshufb`（NEON 为 `vqtbl1q_u8`）把 16 字节 `"0123456789ABCDEF"` 载入向量寄存器作为硬件并行 LUT，拆分高低 4-bit 后一次完成 16 字节输入 → 32 字节 Hex 字符映射。
- **`simdjson` 两阶段解析**：Stage 1 利用 `vpshufb` 分类空白/结构字符、用 `pclmulqdq`（无进位乘法前缀异或）识别字符串引号内外区间，生成紧凑的结构索引流；Stage 2 仅按需解析数值。

### 1.4 哈希函数与布隆过滤器
- **硬件 CRC32C + 多路 ILP**：x86 SSE4.2 的 `_mm_crc32_u64` 与 ARMv8 的 `__crc32cd` 延迟仅 3 cycles、吞吐 1 cycle/条，ClickHouse（`intHashCRC32`）与 Doris（`HashCRC32`）将其作为 HashTable 默认整型哈希；处理大块字节流时采用 3 路独立 CRC 流可完全掩盖延迟，实测达 ~19 GiB/s。
- **SIMD 批量整型 Hash（Arrow `Hashing32`）**：在向量化引擎中，可以对 8 个 `uint32` 同时执行 `_mm256_mullo_epi32` 与移位异或雪崩（Avalanche），吞吐超 3.2G keys/s。
- **XXH3 512-bit SIMD Stripe**：维护 8 个 64-bit 累加器，每轮处理 64 字节 Stripe，利用 `_mm256_mul_epu32`（32×32→64）避免 AVX2 缺乏 64×64 乘法的短板。
- **SwissTable（Abseil / parallel-hashmap / Arrow Acero / Doris）**：将哈希高 7 位（`H2`）存入独立的 1 字节控制数组 `ctrl[]`，每次探测用单条 `_mm_cmpeq_epi8` + `_mm_movemask_epi8`（NEON 用 `vceqq_u8` + nibble 压缩）在 2 cycles 内并行比对 **16 个槽位**，大幅减少真实 Key 的 Cache Miss，并将安全负载因子提升至 75%~87.5%。
- **256-bit Blocked Bloom Filter（Impala / Arrow Acero / Doris）**：将一次查询所需的 8 个哈希位全部限定在 **同一个 256-bit（32 字节，半个 Cache Line）Block** 内，查询只需 **1 次 Cache 加载 + 1 条 `_mm256_testc_si256`** 即可无分支完成 8 位检测。

### 1.5 列式过滤、编码解码与排序
- **列式 Filter 与 SelectionVector**：
  - **全 0 / 全 1 块快路径**（ClickHouse `ColumnsCommon.cpp`、Doris `bits.h`）：将 32/64 个布尔字节压成 32/64-bit 掩码，若 `mask == 0` 整块跳过，若 `mask == ~0` 整块 `memcpy`。
  - **混合选择率无分支压缩**：在 AVX-512 上可直接使用单指令 `vpcompressd`；在广泛部署的 AVX2 上，则采用 **256 项预计算 8-lane 置换表 + `_mm256_permutevar8x32_epi32`**（或 Doris `SelectionLookupTable`），彻底消除随数据分布变化的分支预测失败。
- **Parquet 高频编码的 SIMD 解码**：
  - **Bit-Unpacking**（RLE/Dictionary 索引解码）：针对常见位宽（4/8/12/16-bit 等）通过 `vpmovzxbd`/`vpshufb`/`vpsrlvd` 一次解包 8~32 个整数。
  - **`BYTE_STREAM_SPLIT`**：将 float/double 的字节流按字节位拆分存储以提高压缩率，解码时用 AVX2 `vpunpcklbw`/`vpunpckhbw` + `vpunpcklwd` + `vperm2i128`（或 ARM NEON 原生四路交织指令 `vst4q_u8`）高速转置还原。
  - **`DELTA_BINARY_PACKED`**：等价于加上 `min_delta` 后的 SIMD 前缀和解码。

### 1.6 跨架构 SIMD 抽象与运行时分发机制对比

| 方案 / 引擎 | 抽象层 | 分发机制 | 支持的 ISA | 工程特点 |
| :--- | :--- | :--- | :--- | :--- |
| **glibc** | 手写汇编（`.S`） | 链接期 `STT_GNU_IFUNC` | SSE2/SSSE3/AVX2/EVEX(AVX-512)/NEON/SVE | 零调用开销，但维护成本极高 |
| **Apache Arrow C++** | `xsimd` + 手写 AVX2/AVX-512 intrinsics | `CpuInfo` + `DynamicDispatch` + 独立编译单元（`*_avx2.cc`） | Scalar / SSE4.2 / AVX2 / AVX-512 / NEON / SVE256 | 支持 `ARROW_USER_SIMD_LEVEL` 动态降级与调试 |
| **ClickHouse** | 编译器自动向量化为主 + 局部手写 intrinsics | `TargetSpecific.h` 宏生成多版本函数（`__attribute__((target(...)))`） | Default / `x86_64_v3`(AVX2) / `x86_64_v4`(AVX-512) / `ARM_SVE` | 极低代码重复，让 LLVM 自动为多 ISA 生成向量指令 |
| **Apache Doris** | `be/src/util/simd/` 统一封装 + `sse2neon` / 原生 NEON | 编译期宏 + 运行期探测（推荐 AVX2 / NEON 基线） | SSE4.2 / AVX2 / AVX-512 / ARM NEON / SVE | 贴近 OLAP 算子需求，x86 与 ARM 双端精细适配 |
| **Google Highway (`hwy`)** | 长度无关的可伸缩 SIMD C++ 模板 | `HWY_DYNAMIC_DISPATCH` | SSE4 / AVX2 / AVX-512 / NEON / SVE / RVV | 现代跨架构（含 RISC-V）首选框架，VQSort 底层 |

---

## 2. Apache Arrow C++ 底层 SIMD 函数全景梳理

基于对 `apache/arrow` 主干源码（`cpp/src/arrow/` 与 `cpp/src/parquet/`）的逐文件梳理，Arrow C++ 建立了两层 SIMD 加速体系：
- **编译期静态基线**：通过 `xsimd`（如 UTF-8 校验、部分压缩与比较）或编译器 `-msse4.2` / ARM NEON 提供默认向量化。
- **运行期动态分发**：通过 `arrow::internal::CpuInfo`（`cpp/src/arrow/util/cpu_info.cc`）与 `DynamicDispatch`（`cpp/src/arrow/util/dispatch_internal.h`），在 CMake 中将 `*_avx2.cc`、`*_avx512.cc`、`*_bmi2.cc`、`*_simd_128.cc`、`*_simd_256.cc` 单独附加 ISA 编译选项，运行时按 `SimdLevel` 选择最优实现，并支持环境变量 `ARROW_USER_SIMD_LEVEL`（`NONE` / `SSE4_2` / `AVX` / `AVX2` / `AVX512`）精细控制。

### 2.1 Arrow Core / Util 底层 SIMD 函数清单

| 源码路径 | 核心函数 / 类 | 使用的 SIMD / ISA | 功能与优化点 |
| :--- | :--- | :--- | :--- |
| `arrow/util/bpacking.cc`<br>`arrow/util/bpacking_simd_128.cc`<br>`arrow/util/bpacking_simd_256.cc`<br>`arrow/util/bpacking_simd_avx512.cc` | `bpacking::unpack<Uint>`<br>(`unpack_neon`, `unpack_sve256`, `unpack_sse4_2`, `unpack_avx2`, `unpack_avx512`) | `xsimd` 128/256 + AVX-512 + NEON + SVE256 | 按位宽代码生成（`bpacking_simd_codegen.py`），高速解包 bool/u8/u16/u32/u64 位压缩数组 |
| `arrow/util/byte_stream_split_internal.cc`<br>`byte_stream_split_internal_sse4_2.cc`<br>`byte_stream_split_internal_avx2.cc` | `ByteStreamSplitEncode*`<br>`ByteStreamSplitDecode*` | SSE4.2 / AVX2 (`xsimd` 迁移中) | Parquet `BYTE_STREAM_SPLIT` 浮点/定长类型字节流拆分与转置合并 |
| `arrow/util/utf8_internal.h`<br>`arrow/util/utf8.cc` | `ValidateUTF8Inline` / `ValidateUTF8` | `xsimd` 128-bit (SSE/NEON) | 双路 16 字节 `or1 \|= load; or2 \|= load` 批量扫描纯 ASCII 快路径，非 ASCII 才回落 DFA 状态机 |
| `arrow/util/bitmap_ops.cc` | `BitmapAnd`, `BitmapOr`, `BitmapXor`, `BitmapAndNot`, `InvertBitmap`, `CountSetBits`, `CountAndSetBits` | 64-bit 字对齐 + 硬件 `POPCNT` + 编译器自动向量化 | 零拷贝按 64-bit 字批量执行 Validity Bitmap 位逻辑与置位数统计 |
| `arrow/util/simdjson_internal.cc` | JSON 解析适配层 | 集成 `simdjson` (AVX2/AVX-512/NEON) | 加速 Arrow JSON Reader 的结构解析 |

### 2.2 Arrow Compute 计算内核 SIMD 函数清单

| 源码路径 | 核心函数 / 类 | 使用的 SIMD / ISA | 功能与优化点 |
| :--- | :--- | :--- | :--- |
| `arrow/compute/kernels/aggregate_basic_avx2.cc`<br>`aggregate_basic_avx512.cc`<br>`aggregate_basic.inc.cc` | `SumImplAvx2/512`, `MeanImplAvx2/512`, `MinMaxImplAvx2/512`, `AddSumAvx2AggKernels` | AVX2 / AVX-512 编译单元多版本化 | 针对 Signed/Unsigned/Float 数组的标量聚合（`sum`、`mean`、`min_max`），以多版本模板展开使编译器生成 AVX2/AVX-512 规约指令 |
| `arrow/compute/key_hash_internal_avx2.cc` | `Hashing32::Avalanche_avx2`<br>`Hashing32::HashFixedLenImp_avx2`<br>`Hashing32::HashVarLenImp_avx2`<br>`Hashing32::ProcessStripes_avx2`<br>`Hashing32::CombineHashesImp_avx2` | AVX2 (256-bit) | 向量化 32-bit Key 哈希：支持定长列、变长字符串列（按 16B Stripe 处理）与多列组合 Hash，供 `Grouper` 与 `SwissJoin` 共用 |
| `arrow/compute/key_map_internal_avx2.cc` | `SwissTable::early_filter_imp_avx2_x8`<br>`SwissTable::early_filter_imp_avx2_x32`<br>`SwissTable::extract_group_ids_avx2` | AVX2 (`_mm256_i32gather_epi64` + 字节比较) | SwissTable 批量过滤与 GroupID 提取：一次处理 8 或 32 个哈希，利用 AVX2 Gather 加载 8 字节 Stamp 块并行比对 |
| `arrow/compute/row/compare_internal_avx2.cc` | `KeyCompare::CompareBinaryColumnToRowImp_avx2`<br>`KeyCompare::CompareVarBinaryColumnToRowImp_avx2`<br>`KeyCompare::NullUpdateColumnToRowImp_avx2`<br>`KeyCompare::AndByteVectors_avx2` | AVX2 (`vpgather` + `vpcmpeq`) | 批量将列存 Key 与 RowTable 编码行比对，验证 Hash 碰撞，支持 Null 语义向量化更新 |
| `arrow/compute/row/encode_internal_avx2.cc`<br>`row_util_avx2_internal.h` | 行编码转换 AVX2 辅助内核 | AVX2 | 列存批（ExecBatch）转紧凑行格式（KeyRowArray）时的向量化搬运与空值掩码转换 |
| `arrow/compute/util_avx2.cc` | `bit_util::avx2::bits_to_indexes`<br>`bits_filter_indexes`, `bits_to_bytes`, `bytes_to_bits` | AVX2 + `BMI2` (`_pext_u64`) + `popcount` | 比特掩码与行号索引数组（Selection Vector）的双向高速转换 |

### 2.3 Arrow Acero 执行引擎与 Parquet SIMD 函数清单

| 源码路径 | 核心函数 / 类 | 使用的 SIMD / ISA | 功能与优化点 |
| :--- | :--- | :--- | :--- |
| `arrow/acero/bloom_filter_avx2.cc` | `BlockedBloomFilter::mask_avx2`<br>`BlockedBloomFilter::block_id_avx2`<br>`BlockedBloomFilter::FindImp_avx2`<br>`BlockedBloomFilter::InsertImp_avx2` | AVX2 (`_mm256_i64gather_epi64`) | Acero HashJoin 运行时下推的 64-bit Block Bloom Filter，AVX2 一次并行探测 4 个 Key 的块与掩码 |
| `arrow/acero/swiss_join_avx2.cc` | `RowArrayAccessor::Visit_avx2`<br>`RowArrayAccessor::VisitNulls_avx2`<br>`RowArray::DecodeFixedLength_avx2`<br>`RowArray::DecodeOffsets_avx2`<br>`RowArray::DecodeNulls_avx2` | AVX2 (`vpgather` + 32B Stripe Copy) | HashJoin Probe 命中后，批量从 Build 端 `RowTable` 随机 Gather 并物化输出列 |
| `parquet/bloom_filter_avx2.cc` | `BlockSplitBloomFilter::FindHashAvx2` | AVX2 (`_mm256_mullo_epi32` + `_mm256_sllv_epi32` + `_mm256_testc_si256`) | Parquet 文件级 Split-Block Bloom Filter（8×32-bit = 256-bit Block）行组剪枝 |
| `parquet/level_comparison_simd_128.cc`<br>`parquet/level_comparison_simd_256.cc` | `GreaterThanBitmap` / `MinMax` | `xsimd` 128/256 (SSE4.2/AVX2/NEON) | Parquet Definition/Repetition Level 比较生成 Validity Bitmap |
| `parquet/level_conversion_bmi2.cc` | `DefLevelsToBitmapBmi2` / `ExtractBits` | x86 BMI2 (`_pext_u64` / `_pdep_u64`) | 嵌套列 Definition Level 向紧凑空值位图的单指令位提取 |

---

## 3. 大数据 OLAP 计算与查询引擎中的 SIMD 关键优化点

现代分析型数据库（ClickHouse、Apache Doris、DuckDB、Meta Velox）均以 **向量化列式执行（Vectorized Columnar Execution，源自 MonetDB/X100）** 为基石：算子间以 **Block / DataChunk（通常 4,096 ~ 8,192 行，恰好驻留 L1/L2 Cache）** 为单位传递列数组，将虚函数调用开销分摊至千分之一，并为 SIMD 铺平连续内存条件。

### 3.1 ClickHouse 核心 SIMD 优化体系

1. **多目标运行时分发框架（`src/Common/TargetSpecific.h`）**：
   - ClickHouse 发行版以 `SSE4.2` 为便携基线，但通过 `DECLARE_X86_64_MULTITARGET_CODE` / `MULTITARGET_FUNCTION_X86_V4` 宏，利用编译器 `target` 属性自动为同一份 C++ 循环生成 `Default`、`x86_64_v3`（AVX2）、`x86_64_v4`（AVX-512）及 `ARM_SVE` 多个符号，运行时按 `CPUID` 派发。
   - 典型受益点：一元/二元算术函数（1.15x~2x，部分如 `roundDuration` 达 2x~7x）、聚合函数（`AggregateFunctionSum`/`Avg`/`MinMax` 提升 1.2x~1.6x）。
2. **列式过滤快路径（`src/Columns/ColumnsCommon.cpp`）**：
   - 提出经典的 **`bytes64MaskToBits64Mask`** 策略：一次加载 64 字节布尔过滤列转为 `uint64_t` 位掩码；全 0 直接跳过 64 行，全 1 直接 `memcpy` 整块（含字符串变长列 `filterArraysImpl` 整段拷贝 offsets + chars），稀疏位则用 `ctz64` + `mask &= mask - 1` 仅遍历命中位。
3. **HashAggregate 分层自适应哈希表（`src/Common/HashTable/`）**：
   - **特化路由**：根据 GroupBy Key 的类型与基数，在执行期自动切换 30+ 种 HashTable 变体：
     - `FixedHashTable`（UInt8 / UInt16 等小范围键直接以 Key 为数组下标，**完全消除哈希计算与冲突探测**，见后文实测 **300M rows/s**）；
     - `StringHashTable`（按字符串长度 `<=8B / <=16B / <=24B / >24B` 拆分为 4 张子表，短串直接塞入寄存器整型比较）；
     - `TwoLevelHashTable`（超过阈值自动分裂为 256 个桶，实现多线程无锁并行 Merge 并大幅改善 L2/L3 局部性）；
     - `GrowerWithRobinHood`（内存受限时原地切换 Robin Hood 探测降低尾延迟）。
   - **硬件哈希 + 批量预取**：默认使用 `intHashCRC32`（`_mm_crc32_u64` / `__crc32cd`），配合 `Prefetching.h` 在探测前 N 行提前发出 `__builtin_prefetch`。
   - **两阶段列式聚合**：`Aggregator::executeImplBatch` 先批量完成 HashTable 查找得到 `AggregateDataPtr places[]`，再按列调用聚合函数 `addBatch` / `addBatchSinglePlace`（以及带谓词的 `addManyConditional` 无分支 SIMD 累加）。
4. **字符串 SIMD（`Volnitsky.h`、`LowerUpperUTF8Impl.h`）**：
   - 长文本子串检索采用 **Volnitsky 算法**（2-byte 哈希跳转表 + SSE4.2/AVX2 快速确认）；大小写转换对 ASCII 块采用 16/32 字节全向量化范围掩码。

### 3.2 Apache Doris 核心 SIMD 优化体系

Apache Doris 自 2.0 起全面切换为向量化 Pipeline 执行引擎（Block 默认 4,096 行），其 SIMD 优化高度聚焦在执行与存储核心路径（`be/src/util/simd/`、`be/src/exec/`）：

1. **跨架构位掩码与无分支 SelectionVector（`be/src/util/simd/bits.h`, `selection.h`）**：
   - 在 x86_64 上使用 `_mm256_cmpgt_epi8` + `_mm256_movemask_epi8`（`bytes32_mask_to_bits32_mask`）；在 ARM64 NEON 上巧妙使用 `vshrn_n_u16(..., 4)` 生成每字节 4-bit 的 64-bit nibble 掩码（`bytes16_mask_to_bits64_mask`），避免 NEON 缺乏 `movemask` 的性能陷阱。
   - `append_selected_indices` 借助预计算 256 项 **`SelectionLookupTable`**，每次将 8 个候选偏移无分支写入输出索引数组并用 `counts[part]` 推进指针，极大加速低/中选择率下的延迟物化（Late Materialization）。
2. **HashAggregate：SwissTable（`PHHashMap`）+ Arena 内存池**：
   - Doris 在 `be/src/exec/common/hash_table/ph_hash_map.h` 引入基于 **SwissTable（parallel-hashmap）** 的开放寻址哈希表，利用 16 字节 SIMD 控制字节并行探测，在高基数聚合下相比传统线性探测显著减少探测步数与 Key 缓存失效，并结合线程本地 `Arena` 内存池零锁分配聚合状态。
3. **HashJoin：紧凑 `first[]`/`next[]` 数组链 + SIMD Runtime Filter**：
   - `be/src/exec/common/hash_table/join_hash_table.h` 摒弃指针链表，仅用两个紧凑 `uint32_t` 数组 `first[bucket_size]` 与 `next[build_rows]` 存储全部哈希桶链（单行仅占 4 字节开销，极大提升 L3 命中率），Probe 端先批量计算 CRC32C 哈希，再通过 `pre_build_idxs()` 批量加载桶头并软件预取。
   - **Runtime Filter 下推**：Build 端构建 MinMax / IN / **Blocked Bloom Filter**，下推至 Probe 端甚至存储扫描层（Segment Scan），在进入 HashTable 前通过 SIMD Bloom Filter + SelectionVector 过滤掉 80%~99% 无效探测行。
4. **字符串与 Parquet 存储层 SIMD（`vstring_function.h`, `parquet_kernels.cpp`）**：
   - `vstring_function.h` 实现 AVX2/SSE2/NEON/SVE 加速的 `validate_ascii_fast`、`ltrim`/`rtrim`、`hex_encode`、`to_lower`/`to_upper`、`get_char_len`（UTF-8 字符计数：统计非 `10xxxxxx` 续字节数）。
   - `parquet_kernels.cpp` 针对湖仓查询实现 SIMD 化的 `try_byte_stream_split_decode`、`delta_decode`、`dictionary_gather`、`expand_nullable_values` 以及 `raw_compare`（原始页上直接向量化谓词比较）。

### 3.3 主流 OLAP 引擎核心算子 SIMD 路线对比

| 优化维度 | ClickHouse | Apache Doris | Apache Arrow Acero | DuckDB / Velox |
| :--- | :--- | :--- | :--- | :--- |
| **HashAggregate 哈希表** | 自研开放寻址 + `FixedHashTable` + `StringHashTable` + `TwoLevel` + RobinHood | `PHHashMap` (SwissTable 16B SIMD 控制字节) + `FixedHashMap` + Arena | `SwissTable` (AVX2 Gather 8/32 路 Stamp 并行探测) | DuckDB: 开放寻址 + 16-bit Salt 预过滤<br>Velox: F14/SIMD Tag 探测 + Array Direct |
| **HashJoin 结构** | 开放寻址/链表 + 批量预取 + Full Sorting Merge Join | 紧凑 `first[]`/`next[]` uint32 数组链 + `pre_build_idxs` + Runtime Filter | `SwissJoin`（SwissTable + `RowTable` AVX2 Gather 物化 + `BlockedBloomFilter`） | DuckDB: Pointer-Tagging Bloom + 紧凑行链<br>Velox: VectorHashTable + SIMD 过滤 |
| **Hash 函数** | `intHashCRC32` (SSE4.2/ARM CRC32) + `CityHash`/`SipHash` | `HashCRC32` (硬件 CRC32C) + `XXHash` | `Hashing32` (AVX2 8 路向量化 Murmur/Stripe) | DuckDB: 向量化乘异或<br>Velox: 硬件 CRC32C + `xxHash` |
| **过滤与延迟物化** | `bytes64MaskToBits64Mask` + 全 0/全 1 快路径 | `bytes32_mask_to_bits32_mask` + `SelectionLookupTable` | `bits_to_indexes` (AVX2 + BMI2 `pext`) | SelectionVector 贯穿全流水线，延迟到输出才物化 |
| **SIMD 分发策略** | `TargetSpecific` 多版本自动向量化 | 编译基线 + `util/simd/` 手写 AVX2/NEON | `CpuInfo` 动态分发 + `xsimd` | DuckDB: 便携编译器自动向量化<br>Velox: `xsimd` + 运行时分发 |

---

## 4. Benchmark 架构设计与典型算子实现

为定量验证上述技术并满足 **Linux（x86_64/ARM64）与 macOS（Apple Silicon/Intel）跨平台一键复现**，本仓库实现了一套完整的 C++17 / CMake Benchmark 套件。

### 4.1 工程目录与跨平台设计

```text
performance-research/
├── CMakeLists.txt                   # CMake 3.18+，自动探测/FetchContent 集成 Google Benchmark、Arrow/Parquet、simdjson、simdutf、nlohmann_json、xxHash、HighwayHash、LZ4、Snappy、RE2、absl、SimSIMD、CRoaring、Highway
├── cmake/SimdFlags.cmake            # 跨平台 ISA 检测：Linux/macOS x86_64 (AVX2/SSE4.2/FMA/F16C/BMI2/PCLMUL) & ARM64 (NEON+CRC32)
├── include/simd_bench/
│   ├── simd_config.h                # 统一 ISA 宏、64B posix_memalign 对齐容器、Prefetch、禁止标量自动向量化屏障
│   ├── compute_ops.h                # Sum / FMA Dot / MinMax / SAXPY / CmpGt / PrefixSum
│   ├── memory_ops.h                 # memcpy / memset / memcmp / memchr / BitmapAndPopcount
│   ├── string_ops.h                 # strlen / to_lower / is_ascii / count_char / substr_find / hex_encode
│   ├── hash_ops.h                   # Murmur / HW CRC32C / AVX2 批量 Hash / Stripe Hash / 256-bit BlockedBloomFilter
│   ├── filter_encoding_ops.h        # ClickHouse Filter / Doris SelectionVector / Parquet BitUnpack, ByteStreamSplit, Delta
│   ├── text_ops.h                   # UTF-8 标量 DFA / Base64 标量基线 / RFC-4180 CSV 解析 / AVX2+PCLMULQDQ & NEON CSV 结构扫描
│   ├── xxh3_variants.h              # XXH3 多 ISA 独立编译单元接口（XXH_SCALAR / XXH_SSE2 / XXH_AVX2 / XXH_NEON）
│   ├── arrow_hashing32.h            # Apache Arrow Compute 导出符号 Hashing32 / Hashing64 ABI 绑定
│   ├── hash_aggregate.h             # ClickHouse 风格 & Doris SwissTable 风格 HashAggregate + 条件聚合
│   ├── hash_join.h                  # Doris 风格 (first/next + SIMD Bloom) & SwissTable SIMD HashJoin
│   ├── agg_filter_bitmap_ops.h      # Cat 1-3：含 NULL 聚合、Filter/Take/SelectionVector、Bitmap 运算与 bit→index
│   ├── codec_string_ops.h           # Cat 4-5：BitPack/BSS/Delta/Dict/RLE、定长/变长 Eq/Cmp、2-char/Volnitsky、split/LIKE/regex 预过滤
│   ├── hashtable_bloom_ops.h        # Cat 6：16B/32B Swiss & 14-slot F14 Tag Match、全哈希表探测、Parquet SBBF & Velox/Doris 预取 Bloom
│   └── sort_vector_ops.h            # Cat 7-8：AVX2 Quicksort/VQSort、Bitonic 归并、集合求交、FP32/INT8 向量距离与 1-to-N 批扫
├── src/                             # 全套核心内核 + 多 ISA XXH3 编译单元（Scalar + AVX2/SSE4.2 + ARM64 NEON 实现）
├── benchmarks/                      # 13 个独立 Benchmark 可执行文件（含 4 个 Wave 1/2 专项套件与 bench_arrow）+ 统一 simd_bench_all
├── tests/test_correctness.cpp       # 全算子与全外部库位级一致性单测（含 Scalar vs SIMD 对拍）
├── docs/benchmark_report_5reps.md   # 全类别 5 轮重复压测与微架构归因完整报告（17 JSON / 1,264 用例 × 5 reps）
└── scripts/
    ├── run_benchmarks.sh            # Linux/macOS 一键构建、单测、多轮 JSON 采集脚本（支持 --repetitions / --out-dir / --filter）
    └── analyze_benchmarks.py        # 纯标准库多轮 JSON 统计摘要生成器（CV%、离群尖峰、Arrow NONE vs SIMD）
```

**跨平台与公平测试关键细节**：
- **防止编译器“偷跑”自动向量化标量基线**：所有 `*_scalar` 参考函数标记了 `SIMD_NO_AUTOVEC_FN`（GCC `optimize("no-tree-vectorize")`）并在循环内植入零指令内联汇编屏障 `asm volatile("")`，`xxh3_scalar.cpp` 与 `hh_portable.cc` 单独附加 `-fno-tree-vectorize`，确保在 GCC 与 Clang/AppleClang 下标量基线均保持真实标量指令，客观反映 SIMD 加速比。
- **macOS 兼容细节**：使用 `posix_memalign` 替代 `aligned_alloc` 规避 macOS 严格尺寸对齐限制；CMake 自动追加 `/opt/homebrew` 与 `/usr/local` 至 `CMAKE_PREFIX_PATH`；所有 AVX2 代码均提供完整的 ARM64 NEON 与 ARMv8 CRC32 对等实现；外部库优先复用系统/Homebrew 安装包，缺失时通过 `FetchContent` 自动拉取锁定版本。
- **正确性验证**：已在 **GCC 13.3.0（原生 AVX2）**、**Clang 18.1.3（原生 AVX2）** 与 **GCC 纯标量回退（`-DENABLE_NATIVE_SIMD=OFF`）** 三种配置下均完成编译与 `ctest` 全量正确性验证（涵盖全部 8 大新增分类与既有 7 类原语、HashAggregate / HashJoin、UTF-8/Base64/CSV/JSON 跨库校验，以及 XXH3 / HighwayHash / Arrow `Hashing32` / Parquet / LZ4 / Snappy / RE2 / Abseil / SimSIMD / CRoaring / Highway `VQSort` 对拍）。

### 4.2 ClickHouse / Doris 典型算子实现流水线

```mermaid
flowchart LR
    subgraph Agg["HashAggregate 4096-Row 向量化流水线"]
        A1["Input Block (4096 rows)"] --> A2{"ClickHouse: 键域<=65536?"}
        A2 -- Yes --> A3["FixedHashTable 直接数组寻址"]
        A2 -- No --> A4["Batch HW CRC32C Hash (4-way ILP)"]
        A4 --> A5["软件预取 (提前16行) + HashTable探测<br/>ClickHouse: 线性探测 / Doris: SwissTable 16B SIMD"]
        A5 --> A6["生成稠密 group_ids[4096]"]
        A6 --> A7["SoA 列式状态批量更新 (sum/count/min/max)"]
    end
```

```mermaid
flowchart LR
    subgraph Join["Doris / SwissSIMD HashJoin 4096-Row Probe 流水线"]
        J1["Probe Block (4096 rows)"] --> J2["Batch HW CRC32C Hash"]
        J2 --> J3["256-bit SIMD Blocked Bloom Filter<br/>(_mm256_testc_si256 + 12行预取)"]
        J3 --> J4["Doris SIMD SelectionVector 压缩<br/>(movemask + 256项LUT)"]
        J4 --> J5["批量预取桶头 & 探测<br/>Doris: first[]/next[] / Acero: SwissTable 16B SIMD"]
        J5 --> J6["匹配输出与校验和物化"]
    end
```

---

## 5. 全场景 Benchmark 实测数据与深度性能分析

### 5.0 实测硬件与软件环境
- **CPU**：Intel Xeon CPU @ 2.30 GHz（4 逻辑核，Haswell 架构，无 AVX-512），支持 `SSE4.2 / AVX / AVX2 / FMA / F16C / BMI1 / BMI2 / POPCNT / PCLMULQDQ / ERMS`
- **缓存层级**：L1d `32 KiB`（`num_sharing=2`），L1i `32 KiB`（`num_sharing=2`），L2 `256 KiB`（`num_sharing=2`），L3 `45 MiB` 共享（`num_sharing=4`）
- **操作系统与编译器**：Ubuntu 24.04 LTS（Linux x86_64），GCC 13.3.0（Release `-O3 -msse4.2 -mpopcnt -mpclmul -mavx2 -mfma -mf16c -mbmi2`），同时通过 Clang 18.1.3 与纯标量回退（`-DENABLE_NATIVE_SIMD=OFF`）验证
- **依赖库版本**：Google Benchmark 1.8.3（系统包附带 DEBUG 标记提示，本套件目标均以 Release `-O3` 编译），**Apache Arrow / Parquet C++ 26.0.1**（含 ArrowCompute、ArrowAcero、Arrow CSV 与 `Hashing32/64`），**simdjson v5.4.1**，**simdutf v9.5.1**，**nlohmann_json 3.11.3**，**xxHash 0.8.2**（命中系统 `/usr/include/xxhash.h` 多 ISA 独立编译；无系统包时 `FetchContent` 回退 `v0.8.4`；5.4 节对比的系统 `libxxhash` 亦为 0.8.2），**google/highwayhash**（`f8381f3`），**liblz4 1.9.4**，**libsnappy 1.1.10**，**libre2 20230301**，**libabsl 20220623.1**，**SimSIMD v6.5.16**，**CRoaring v5.6.1**，**Google Highway 1.4.0**
- **数据口径说明**：5.1–5.9 节保留首轮单次专题探索表格（已转换归档至 `results/runs/legacy-single-run_intel-xeon-2.30ghz-avx2_r1/json/`，原始控制台日志保留于 `results/legacy/single_run_console/`）；**独占 CPU 5 轮重复压测（`results/runs/20261217T153510Z_intel-xeon-2.30ghz-avx2_r5/`，17 JSON / 1,264 用例 × 5 reps，CPU CV% 中位数 `1.17%`，以 Median 为主指标并修正 Arrow 分发口径）与 8 大新增扩展分类的完整归因分析详见新增 5.10 节及 [`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md)**。

---

### 5.1 基础数值计算算子（`bench_compute`）

测试数据规模跨越 **L1 Cache（4K 元素）**、**L2/L3 Cache（64K 元素）** 与 **L3/DRAM（1M 元素）**：

| 算子 | 规模 (elems) | Scalar 耗时 / 吞吐 | AVX2 SIMD 耗时 / 吞吐 | 加速比 | 瓶颈分析 |
| :--- | ---: | ---: | ---: | ---: | :--- |
| **`SumI64`** | 4,096 (32KB) | 2,060 ns (14.82 GiB/s) | 411 ns (**74.21 GiB/s**) | **5.01x** | L1 命中，4 路累加器打满双读端口 |
| **`SumI64`** | 65,536 (512KB) | 32,936 ns (14.83 GiB/s) | 7,008 ns (**69.67 GiB/s**) | **4.70x** | L2/L3 高带宽区 |
| **`SumI64`** | 1,048,576 (8MB) | 594,667 ns (13.14 GiB/s) | 382,751 ns (20.41 GiB/s) | **1.55x** | 受限于单核 L3/DRAM 读带宽上限 (~21 GiB/s) |
| **`DotF32` (FMA)** | 4,096 | 6,385 ns (4.78 GiB/s) | 315 ns (**96.89 GiB/s**) | **20.27x** | 标量单累加器受 5-cycle 浮加延迟制约；4 路 FMA 释放 8× 宽度 + ILP |
| **`DotF32` (FMA)** | 65,536 | 101,954 ns (4.79 GiB/s) | 7,470 ns (**65.36 GiB/s**) | **13.65x** | L2/L3 区间仍保持双位数加速 |
| **`DotF32` (FMA)** | 1,048,576 | 1,681,037 ns (4.65 GiB/s) | 370,059 ns (21.11 GiB/s) | **4.54x** | 触及单核内存带宽天花板 |
| **`MinMaxI32`** | 4,096 | 3,250 ns (4.69 GiB/s) | 428 ns (**35.63 GiB/s**) | **7.59x** | `vpminsd`/`vpmaxsd` 消除标量条件比较 |
| **`MinMaxI32`** | 1,048,576 | 839,178 ns (4.65 GiB/s) | 221,623 ns (17.63 GiB/s) | **3.79x** | 大数组依然近 4x 收益 |
| **`SaxpyF32`** | 4,096 | 3,297 ns (13.88 GiB/s) | 428 ns (**106.96 GiB/s**) | **7.70x** | 2 读 1 写，L1 峰值超 100 GiB/s |
| **`SaxpyF32`** | 1,048,576 | 1,048,116 ns (11.18 GiB/s) | 367,119 ns (31.92 GiB/s) | **2.85x** | 内存读写带宽主导 |
| **`CmpGtI32` (谓词)** | 4,096 | 2,449 ns (7.79 GiB/s) | 243 ns (**78.48 GiB/s**) | **10.08x** | 一次处理 32 个 `int32` 生成 32B 掩码 |
| **`CmpGtI32` (谓词)** | 1,048,576 | 663,714 ns (7.36 GiB/s) | 226,623 ns (21.55 GiB/s) | **2.93x** | 典型 OLAP 扫描过滤谓词 |
| **`PrefixSumI32`** | 4,096 | 2,285 ns (13.36 GiB/s) | 1,973 ns (15.47 GiB/s) | **1.16x** | 强循环依赖（carry 串行传递），限制 SIMD 收益 |

> **关键洞察**：OLAP 引擎将 Block 大小选为 **4,096 ~ 8,192 行**（单列 16KB~64KB）绝非偶然——恰好把算子工作集锚定在 L1/L2 缓存高加速区（5x~20x），避免落入 1M+ 规模的带宽墙。

---

### 5.2 内存块与位图算子（`bench_memory`：Scalar vs 手写 AVX2 vs glibc IFUNC）

| 算子 | 字节数 | Scalar | 手写 AVX2 | glibc (`libc`) | AVX2 / Scalar | glibc / Scalar |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| **`memcpy`** | 256 B | 6.71 GiB/s | **45.37 GiB/s** | 41.09 GiB/s | **6.76x** | 6.12x |
| **`memcpy`** | 16 KB | 9.40 GiB/s | 48.04 GiB/s | **85.46 GiB/s** | 5.11x | **9.09x** |
| **`memcpy`** | 1 MB | 9.03 GiB/s | 12.34 GiB/s | **16.68 GiB/s** | 1.37x | **1.85x** |
| **`memset`** | 16 KB | 9.45 GiB/s | 75.71 GiB/s | **133.65 GiB/s** | 8.01x | **14.15x** |
| **`memset`** | 1 MB | 9.40 GiB/s | **29.48 GiB/s** | 23.29 GiB/s | **3.14x** | 2.48x |
| **`memcmp`** | 16 KB | 3.76 GiB/s | 74.51 GiB/s | **138.69 GiB/s** | 19.84x | **36.93x** |
| **`memcmp`** | 256 KB | 3.75 GiB/s | **64.46 GiB/s** | 61.53 GiB/s | **17.19x** | 16.40x |
| **`memchr`** | 16 KB | 1.20 GiB/s | 36.20 GiB/s | **91.60 GiB/s** | 30.29x | **76.64x** |
| **`BitmapAnd+Popcount`** | 4 KB | 3.05 GiB/s | **54.37 GiB/s** | — | **17.83x** | — |
| **`BitmapAnd+Popcount`** | 64 KB | 3.00 GiB/s | **47.08 GiB/s** | — | **15.72x** | — |
| **`BitmapAnd+Popcount`** | 1 MB | 2.96 GiB/s | **22.59 GiB/s** | — | **7.63x** | — |

> **关键洞察**：在 16KB 常见缓冲区间，glibc 通过 IFUNC 调度的手写多架构汇编（4 路展开 + 目标地址对齐 + ERMS 微码协同）在 `memcpy`/`memcmp`/`memchr` 上甚至领先常规手写 C++ AVX2 **1.8x~2.5x**！工程上应优先直接调用标准库内存函数，仅在需要**算子融合**（如把 `Bitmap AND` 与 `Popcount` 融合为一次遍历，达 **54.4 GiB/s / 17.8x**）或固定极小尺寸内联拷贝时才自行编写 SIMD。

---

### 5.3 字符串与文本扫描算子（`bench_string`）

| 算子 | 长度 | Scalar | AVX2 SIMD | glibc (`libc`) | 加速比 (SIMD / Scalar) |
| :--- | ---: | ---: | ---: | ---: | ---: |
| **`strlen`** | 64 B | 1.93 GiB/s | **17.03 GiB/s** | 15.47 GiB/s | **8.83x** |
| **`strlen`** | 1 KB | 1.83 GiB/s | 54.63 GiB/s | **69.79 GiB/s** | **29.93x** (libc **38.23x**) |
| **`strlen`** | 64 KB | 1.85 GiB/s | 50.75 GiB/s | **72.84 GiB/s** | **27.37x** (libc **39.28x**) |
| **`to_lower_ascii`** | 64 KB | 817.6 MiB/s | **21.26 GiB/s** | — | **26.64x** |
| **`is_ascii` (UTF-8 快路径)** | 64 KB | 1.88 GiB/s | **71.98 GiB/s** | — | **38.30x** |
| **`count_char` (分隔符扫描)** | 4 KB | 807.1 MiB/s | **42.19 GiB/s** | — | **53.52x** |
| **`count_char` (分隔符扫描)** | 1 MB | 798.1 MiB/s | **31.21 GiB/s** | — | **40.04x** |
| **`substr_find` (首尾 SIMD)** | 64 KB | 1.40 GiB/s | **18.98 GiB/s** | — | **13.56x** |
| **`hex_encode` (Doris `pshufb`)** | 64 KB | 814.2 MiB/s | **9.57 GiB/s** | — | **12.04x** |

> **关键洞察**：字符串处理是字节粒度（1 byte/elem），单个 256-bit YMM 寄存器并行度高达 **32 路**，因此是所有算子类别中 SIMD 加速比最高的领域（**12x ~ 53.5x**）。这也是 `simdjson`、ClickHouse、Doris 在日志解析与文本查询中性能碾压传统逐字符解析器的根本原因。

---

### 5.4 哈希函数与 256-bit Blocked Bloom Filter（`bench_hash`）

#### (1) 批量整型哈希与块哈希
| 测试项 | 规模 | Scalar | 硬件 CRC32C | AVX2 SIMD | 第三方 `libxxhash` (XXH3) | 最高加速比 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: |
| **Batch `uint64` Hash** | 4,096 keys | 540.5 M/s | 1,045.9 M/s (1.94x) | **1,233.7 M/s** | — | **2.28x** |
| **Batch `uint64` Hash** | 1M keys | 473.8 M/s | 729.6 M/s (1.54x) | **861.5 M/s** | — | **1.82x** |
| **Batch `uint32` Hash (位一致)** | 4,096 keys | 548.9 M/s | — | **3,283.3 M/s** | — | **5.98x** |
| **Batch `uint32` Hash (位一致)** | 1M keys | 532.4 M/s | — | **2,042.8 M/s** | — | **3.84x** |
| **Bulk Bytes Hash** | 256 B | 3.91 GiB/s | **17.51 GiB/s** | 10.69 GiB/s | 7.32 GiB/s | **4.48x** |
| **Bulk Bytes Hash** | 4 KB | 3.23 GiB/s | 18.79 GiB/s | **24.64 GiB/s** | 7.40 GiB/s | **7.63x** |
| **Bulk Bytes Hash** | 64 KB | 3.18 GiB/s | 19.18 GiB/s | **23.22 GiB/s** | 6.89 GiB/s | **7.31x** |

> **工程踩坑实证**：Ubuntu 系统包 `libxxhash` 0.8.2 为追求 x86_64 通用兼容未启用 `-mavx2` 编译，导致其 `XXH3_64bits` 仅跑在 SSE2 路径（~7.4 GiB/s），反而落后于启用 AVX2 编译的 64B Stripe 哈希（**24.6 GiB/s**）和 3 路硬件 CRC32C（**19.2 GiB/s**）。这再次证明了 **运行时 CPU Dispatch（或头文件中启用目标 ISA 内联）** 对发行版性能的决定性意义。

#### (2) 256-bit Blocked Bloom Filter（10 万 Build Keys，26.2 万 Probes，实测假阳率 FPR=0.44%）
| 命中率 (Selectivity) | Scalar 耗时 / 吞吐 | AVX2 SIMD + Prefetch 耗时 / 吞吐 | 加速比 |
| ---: | ---: | ---: | ---: |
| **1%** | 4.39 ms (59.7 M/s) | **0.765 ms (342.9 M/s)** | **5.74x** |
| **50%** | 3.22 ms (81.5 M/s) | **0.755 ms (347.1 M/s)** | **4.26x** |
| **100%** | 1.97 ms (132.9 M/s) | **0.759 ms (345.3 M/s)** | **2.60x** |

> **关键洞察**：Scalar 版本在未命中时提前退出循环，但在 1%~50% 命中率下引发严重的分支预测失败；AVX2 版本用单条 `_mm256_testc_si256` 一次性检测全部 8 个 bit 并配合 12 步软件预取，实现 **完全无分支、对选择率免疫的恒定 ~345 M probes/s 吞吐**！

---

### 5.5 列式 Filter、SelectionVector 与 Parquet 编解码（`bench_filter_encoding`）

| 算子 | 场景参数 | Scalar | AVX2 SIMD | 加速比 |
| :--- | :--- | ---: | ---: | ---: |
| **Columnar `FilterI32` (ClickHouse 风格)** | Selectivity = 1% | 660.3 M/s | **3,769.7 M/s** | **5.71x** |
| **Columnar `FilterI32`** | Selectivity = 10% | 427.4 M/s | **1,088.3 M/s** | **2.55x** |
| **Columnar `FilterI32`** | **Selectivity = 50%** | **175.7 M/s** (分支灾难) | **2,420.8 M/s** | **13.78x** |
| **Columnar `FilterI32`** | Selectivity = 90% | 525.0 M/s | **1,032.5 M/s** | **1.97x** |
| **Columnar `FilterI32`** | Selectivity = 99% | 1,099.1 M/s | **2,535.4 M/s** | **2.31x** |
| **`SelectionVector` (Doris LUT 风格)** | Selectivity = 1% | 665.8 M/s | **4,399.2 M/s** | **6.61x** |
| **`SelectionVector`** | **Selectivity = 50%** | **180.9 M/s** | **3,525.1 M/s** | **19.48x** |
| **`SelectionVector`** | Selectivity = 90% | 506.7 M/s | **3,585.6 M/s** | **7.08x** |
| **Parquet `BitUnpack` (`uint32`)** | 4-bit | 305.4 M/s | **5,867.3 M/s** | **19.21x** |
| **Parquet `BitUnpack` (`uint32`)** | 8-bit | 303.6 M/s | **5,243.2 M/s** | **17.27x** |
| **Parquet `BitUnpack` (`uint32`)** | 12-bit (`pshufb`+`srlv`) | 306.0 M/s | **3,912.9 M/s** | **12.79x** |
| **Parquet `BitUnpack` (`uint32`)** | 16-bit | 305.1 M/s | **4,436.5 M/s** | **14.54x** |
| **Parquet `BYTE_STREAM_SPLIT` Decode** | 4,096 floats | 2.38 GiB/s | **24.88 GiB/s** | **10.48x** |
| **Parquet `BYTE_STREAM_SPLIT` Decode** | 65,536 floats | 2.15 GiB/s | **24.33 GiB/s** | **11.34x** |
| **Parquet `DELTA` Decode** | 4,096 ints | 4.93 GiB/s | **6.87 GiB/s** | **1.39x** |

---

### 5.6 Apache Arrow C++ 26.0.1 实测（`bench_arrow`：`NONE` vs `AVX2`）

通过环境变量 `ARROW_USER_SIMD_LEVEL=NONE` 对比 `ARROW_USER_SIMD_LEVEL=AVX2`，直接量化 Apache Arrow 内部运行期 SIMD 分发的真实收益：

| Arrow 算子 | 规模 / 参数 | `ARROW_USER_SIMD_LEVEL=NONE` | `ARROW_USER_SIMD_LEVEL=AVX2` | 加速比 | 底层调度机制解读 |
| :--- | :--- | ---: | ---: | ---: | :--- |
| **`compute::Sum` (Int64)** | 65,536 | 30.25 µs (16.14 GiB/s) | **12.61 µs (38.72 GiB/s)** | **2.40x** | 动态分发至 `SumImplAvx2` (`aggregate_basic_avx2.cc`) |
| **`compute::Sum` (Int64)** | 1,048,576 | 448.86 µs (17.41 GiB/s) | **373.03 µs (20.94 GiB/s)** | **1.20x** | 1M (8MB) 触及 L3/DRAM 带宽天花板 |
| **`compute::MinMax` (Int32)** | 65,536 | 14.64 µs (16.68 GiB/s) | **13.54 µs (18.03 GiB/s)** | **1.08x** | `NONE` 下基线已含 SSE4.2 自动向量化 |
| **`compute::Add` (Float64)** | 1,048,576 | 2.028 ms (11.56 GiB/s) | **1.888 ms (12.41 GiB/s)** | **1.07x** | 带宽受限 + 编译期静态 SSE4.2 |
| **`compute::Filter` (Int32)** | 262K, sel=1% | 64.83 µs (4.04 G/s) | **62.16 µs (4.22 G/s)** | **1.04x** | 位图块跳过（64-bit word scan） |
| **`compute::Filter` (Int32)** | 262K, sel=50% | 1,131.9 µs (231.6 M/s) | 1,133.1 µs (231.4 M/s) | 1.00x | Arrow 标量索引复制路径；相比本套件 AVX2 LUT `FilterI32` (2.42G/s) 仍有显著优化空间 |
| **`DictionaryEncode` (Int64)** | 262K, card=100K | 24.40 ms (10.74 M/s) | **20.21 ms (12.97 M/s)** | **1.21x** | 触发 `MemoTable` 向量化哈希路径 |
| **`BitmapAnd + CountSetBits`** | 1M bits | 15.45 µs (23.71 GiB/s) | **15.20 µs (24.10 GiB/s)** | 1.02x | 64-bit 字级运算 + 硬件 `POPCNT` |
| **`util::ValidateUTF8`** | 256 KB ASCII | 26.57 µs (9.19 GiB/s) | **25.84 µs (9.45 GiB/s)** | 1.03x | 编译期 `xsimd` 128-bit 已常驻开启，不经 `ARROW_USER_SIMD_LEVEL` 关闭 |
| **`Acero::HashAggregate`** | 500K, 100K groups | 25.76 ms (19.41 M/s) | **22.51 ms (22.22 M/s)** | **1.14x** | 触发 `Hashing32` AVX2 + `SwissTable` AVX2 + `KeyCompare` AVX2 |
| **`Acero::HashJoin`** | 100K×500K, sel=5%, BF ON | 26.42 ms (18.93 M/s) | 26.65 ms (18.76 M/s) | 0.99x | 开启 Bloom Filter 较关闭 (`30.45 ms`) 快 **15.3%** |
| **`Acero::HashJoin`** | 100K×500K, sel=50%, BF ON | 39.49 ms (12.66 M/s) | **36.84 ms (13.57 M/s)** | **1.07x** | AVX2 加速 `SwissJoin` 探测与 `RowArray::Decode*` 物化 |

---

### 5.7 ClickHouse & Doris 风格核心算子端到端实测

#### (1) HashAggregate（100 万行，`SUM + COUNT + MIN + MAX`，`bench_hash_aggregate`）

| 场景（基数 / 键分布） | Scalar `std::unordered_map` | ClickHouse 风格 | Doris SwissTable 风格 | 最优加速比 |
| :--- | ---: | ---: | ---: | ---: |
| **1,000 分组（稠密 `[0..999]`）** | 16.5 ms (60.6 M/s) | **3.33 ms (300.7 M/s)** | 8.98 ms (111.4 M/s) | **4.96x** (ClickHouse `FixedHashTable`) |
| **1,000 分组（稀疏 64-bit 键）** | 17.0 ms (59.0 M/s) | 16.0 ms (62.6 M/s) | **9.06 ms (110.4 M/s)** | **1.87x** (Doris SwissTable) |
| **50,000 分组（稀疏 64-bit 键）** | 50.9 ms (19.6 M/s) | **27.3 ms (36.7 M/s)** | 27.6 ms (36.3 M/s) | **1.87x** |
| **300,000 分组（高基数 L3 压力）** | 428.0 ms (2.34 M/s) | 78.3 ms (12.8 M/s, **5.47x**) | **70.5 ms (14.2 M/s)** | **6.07x** (Doris SwissTable) |

#### (2) ClickHouse 风格条件聚合（`conditional_sum_i32`，100 万行）
| 过滤选择率 | Scalar (`if (filter[i]) sum += v[i]`) | AVX2 无分支掩码宽累加 | 加速比 |
| ---: | ---: | ---: | ---: |
| **10%** | 2.42 ms (434.1 M/s) | **0.243 ms (4.32 G/s)** | **9.94x** |
| **50%** | **5.94 ms (176.6 M/s)** | **0.247 ms (4.24 G/s)** | **24.02x** |
| **90%** | 2.10 ms (499.4 M/s) | **0.238 ms (4.41 G/s)** | **8.82x** |

#### (3) HashJoin（10 万 Build 含 10% 重复键 × 100 万 Probe，`bench_hash_join`）

| Join 选择率 | Scalar `unordered_multimap` | Doris 无 Bloom | Doris + **SIMD Bloom** | SwissSIMD 无 Bloom | SwissSIMD + **SIMD Bloom** | 最优加速比 |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **1%** (星型过滤) | 97.6 ms (10.2 M/s) | 18.1 ms (55.4 M/s) | **7.49 ms (133.5 M/s)** | 11.5 ms (86.7 M/s) | 8.86 ms (112.9 M/s) | **13.03x** |
| **20%** (中等匹配) | 89.2 ms (11.2 M/s) | 22.0 ms (45.4 M/s) | **12.6 ms (79.2 M/s)** | 15.0 ms (66.7 M/s) | 13.1 ms (76.3 M/s) | **7.06x** |
| **100%** (全命中) | 86.7 ms (11.5 M/s) | 29.1 ms (34.4 M/s) | 32.0 ms (31.3 M/s) | **27.9 ms (35.8 M/s)** | 31.6 ms (31.7 M/s) | **3.11x** |

> **关键发现**：
> 1. **低选择率（1% ~ 20%）**：SIMD Blocked Bloom Filter + Doris SelectionVector 联合发力，把 80%~99% 的无效探针拦截在 L2/L3 友好的 128KB 位图内，彻底跳过主 HashTable 的随机访存，使 Doris 风格 Join 吞吐飙升至 **133.5M rows/s（13.03x）**。
> 2. **无 Bloom 时的 1% 选择率**：SwissTable SIMD（`11.5 ms`）大幅领先 Doris `first[]/next[]`（`18.1 ms`），因为 SwissTable 的 16 字节控制数组体积更小且一次 `_mm_cmpeq_epi8` 即可判定缺失，无需触碰 `build_keys[]`。
> 3. **100% 全命中场景**：开启 Bloom Filter 反而比关闭慢 ~10%（`32.0 ms` vs `29.1 ms`），因为所有行都穿透 Bloom Filter 并额外支付了 Bloom 构造与探测成本。这与 Apache Doris、Arrow Acero 引入 **运行时命中率监控与自适应禁用 Bloom Filter** 的架构演进完全吻合。

---

### 5.8 文本解析库 SIMD 实测：JSON / CSV / UTF-8 / Base64（`bench_text_parsing`）

文本解析类算子的核心 SIMD 范式是 **结构字符位图 + `vpshufb` 查表 + `PCLMULQDQ` 无进位乘法前缀异或**，对应业界三大代表库：`simdjson`（JSON）、`simdutf`（UTF-8 校验/转码与 Base64）、**Apache Arrow CSV**（`BlockParser` / `TableReader`）。

| 子类 | 代表库 | 核心 SIMD 机制 |
| :--- | :--- | :--- |
| **JSON** | `simdjson` v5.4.1 | 两阶段流水线：Stage 1 用 AVX2 64B 批量生成引号/转义/结构字符位图 + `PCLMULQDQ` 单指令前缀异或定位字符串内部；Stage 2 按需（On-Demand）或 Tape（DOM）解析数值与字段 |
| **CSV** | Arrow CSV 26.0.1 & AVX2+PCLMULQDQ | Arrow `csv/lexing_internal.h` 使用 `SSE42Filter`（`_mm_cmpistrc` 8B 跳读；若块含 NUL 字节则按 GH-50481 回退 `BloomFilter4B`）；对比自研 64B AVX2+`PCLMULQDQ` 引号屏蔽结构扫描 |
| **UTF-8 校验** | `simdutf` v9.5.1 & Arrow `ValidateUTF8` | `simdutf` 结合 AVX2 32B 纯 ASCII 快速通道 + Keiser–Lemire 三表 `vpshufb` nibble 分类查表；Arrow `utf8.cc` 使用编译期 SSE4.2/`xsimd` |
| **Base64** | `simdutf` v9.5.1 | 编码：AVX2 `vpshufb` 重排 24B→32B 6-bit 索引并查表映射字符；解码：`vpshufb` 范围校验非法字符 + `vpmaddubsw`/`vpmaddwd` 位打包 |

#### (1) JSON 解析与压缩（事件对象数组，含嵌套数组、浮点与转义引号 `\"`）

| 规模 | `nlohmann::json` (标量 DOM) | `simdjson` DOM (`fallback`) | `simdjson` DOM (`haswell` AVX2) | `simdjson` On-Demand (`fallback`) | `simdjson` On-Demand (`haswell` AVX2) | `simdjson` Minify (`fallback` → `haswell`) |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **64 KB** | 1.83 ms (34.3 MiB/s) | 199 us (314.4 MiB/s) | **87.9 us (712.7 MiB/s, 2.27x)** | 108 us (578.9 MiB/s) | **45.0 us (1.36 GiB/s, 40.6x vs nlohmann)** | 503.6 MiB/s → **8.36 GiB/s (17.0x)** |
| **2 MB** | 73.93 ms (27.1 MiB/s) | 6.74 ms (296.6 MiB/s) | **3.00 ms (667.4 MiB/s, 2.25x)** | 3.57 ms (560.8 MiB/s) | **1.41 ms (1.39 GiB/s, 52.4x vs nlohmann)** | 485.6 MiB/s → **7.21 GiB/s (15.2x)** |

> **分析**：
> - 纯 Stage 1 字节流扫描（`Minify`）中，`haswell`（AVX2 + PCLMULQDQ）比同库的标量 `fallback` 快 **15.2x ~ 17.0x**（达 **8.36 GiB/s**）；
> - 在完整 DOM 解析中，Stage 2 标量数字/字符串物化占大头，同库 SIMD 加速比收敛至 **2.25x**；
> - **On-Demand 模式** 仅对查询所需的 `id` / `qty` 字段执行 Stage 2 解析，跳过其余字段，吞吐跃升至 **1.39 GiB/s**，相对通用标量库 `nlohmann::json` 提升 **52.4x**（这正是 ClickHouse / Doris / StarRocks 用 `simdjson` On-Demand 抽取 JSON 列的原因）。

#### (2) CSV 解析与结构扫描（256 KB & 2 MB，数值密集 8 列 vs 引号长文本 6 列）

| 场景 / 规模 | 标量 RFC-4180 解析 | Arrow `BlockParser` (`SSE42Filter`) | Arrow `BlockParser` (含 NUL → `BloomFilter4B`) | Arrow `TableReader` (单线程含类型转换) | 标量结构扫描 → **AVX2+PCLMULQDQ 结构扫描** |
| :--- | ---: | ---: | ---: | ---: | ---: |
| **Numeric 256 KB** | 373.3 MiB/s | 394.0 MiB/s | 403.8 MiB/s | 154.5 MiB/s | 410.1 MiB/s → **3.20 GiB/s (7.98x)** |
| **Quoted 256 KB** | 825.8 MiB/s | 479.4 MiB/s | 469.6 MiB/s | 249.6 MiB/s | 562.5 MiB/s → **6.40 GiB/s (11.65x)** |
| **Numeric 2 MB** | 376.8 MiB/s | 381.1 MiB/s | — | 167.8 MiB/s | 410.3 MiB/s → **2.73 GiB/s (6.81x)** |
| **Quoted 2 MB** | 817.0 MiB/s | 535.1 MiB/s | — | 302.0 MiB/s | 558.8 MiB/s → **4.94 GiB/s (9.05x)** |

> **分析**：
> - **Arrow CSV `SSE42Filter` 的边界与 NUL 回退（GH-50481）**：Arrow CSV 使用 `_mm_cmpistrc` 每次跳过 8 字节普通字符；在 `Quoted` 长字段场景下命中特殊字符频率更低，`BlockParser` 从 381 MiB/s 提升至 **535 MiB/s**。当数据块注入 1 个 `\0` 字节时，Arrow 26 的 `CanUseOnBlock()` 检测并安全回退到 `BloomFilter4B`，在短字段（平均 ~8B）场景下两者吞吐接近（`394` vs `404 MiB/s`），而在长字段（`Quoted`）下回退略有下降（`479` → `470 MiB/s`）。此外，设置 `ARROW_USER_SIMD_LEVEL=NONE` 后 Arrow CSV 吞吐几乎不变（`535.3 MiB/s`），印证 `SSE42Filter` 属于 **编译期 SSE4.2 基线** 而非运行期 AVX2 分派。
> - **为什么 `TableReader` 仅 168 ~ 302 MiB/s**：端到端 CSV 导入中，词法切分（`BlockParser`）仅占约 40%，其余 55%~60% 消耗在字符串转 `int64/float64` 与列式 Buffer 构建上。
> - **宽位图结构扫描潜力**：参照 `simdjson` 思路用 AVX2 64B 批量比较 + `PCLMULQDQ` 屏蔽引号内逗号/换行，纯分隔符索引生成可达 **3.20 ~ 6.40 GiB/s（8.0x ~ 11.7x）**，是下一代向量化 CSV 解析器（如 DuckDB/Polars/simdcsv）的典型方向。

#### (3) UTF-8 校验与转码（`simdutf` v9.5.1 vs Arrow `ValidateUTF8` vs 标量 DFA）

| 负载 / 规模 | 标量 DFA | `simdutf` (`fallback`) | Arrow `ValidateUTF8` | **`simdutf` (`haswell` AVX2)** | AVX2 vs 标量 DFA / vs Arrow |
| :--- | ---: | ---: | ---: | ---: | ---: |
| **纯 ASCII · 4 KB** | 1.19 GiB/s | 15.86 GiB/s | 9.25 GiB/s | **56.08 GiB/s** | **47.1x** / 6.07x |
| **纯 ASCII · 64 KB** | 1.19 GiB/s | 16.38 GiB/s | 9.43 GiB/s | **61.77 GiB/s** | **51.8x** / **6.55x** |
| **纯 ASCII · 1 MB** | 1.17 GiB/s | 15.58 GiB/s | 9.17 GiB/s | **44.70 GiB/s** | **38.1x** / 4.88x |
| **多语种混合 · 4 KB** | 646 MiB/s | 652 MiB/s | 1.21 GiB/s | **8.30 GiB/s** | **13.2x** / 6.83x |
| **多语种混合 · 64 KB** | 645 MiB/s | 652 MiB/s | 1.22 GiB/s | **8.60 GiB/s** | **13.6x** / **7.06x** |
| **多语种混合 · 1 MB** | 639 MiB/s | 658 MiB/s | 1.21 GiB/s | **8.40 GiB/s** | **13.5x** / 6.95x |
| **UTF-8→UTF-16 · 64 KB (ASCII)** | — | 1.96 GiB/s | — | **13.51 GiB/s** | **6.88x** (vs fallback) |
| **UTF-8→UTF-16 · 64 KB (多语种)** | — | 451 MiB/s | — | **742 MiB/s** | **1.64x** (vs fallback) |

> **分析**：纯 ASCII 场景下，`simdutf` 的标量 `fallback` 已用 64-bit SWAR 掩码跳过 8B ASCII（16.4 GiB/s），而 AVX2 路径用 32B 向量按位 OR 批量检查最高位直达 **61.77 GiB/s（51.8x）**；而在含中文/俄文/Emoji 的多语种负载中，SWAR 快路径彻底失效（`fallback` 退回 652 MiB/s），但 `simdutf` 的 Keiser–Lemire `vpshufb` 三表查表算法仍维持 **8.60 GiB/s（13.6x）**，领先 Arrow `ValidateUTF8`（1.22 GiB/s）达 **7.06x**。

#### (4) Base64 编解码（`simdutf` v9.5.1 vs 标量查表）

| 操作 / 规模 | 标量查表实现 | `simdutf` (`fallback`) | **`simdutf` (`haswell` AVX2)** | AVX2 vs 标量 / vs fallback |
| :--- | ---: | ---: | ---: | ---: |
| **Encode · 4 KB** | 1.06 GiB/s | 2.02 GiB/s | **10.66 GiB/s** | **10.1x** / 5.28x |
| **Encode · 64 KB** | 1.07 GiB/s | 2.06 GiB/s | **10.89 GiB/s** | **10.2x** / 5.29x |
| **Encode · 1 MB** | 1.05 GiB/s | 2.01 GiB/s | **9.24 GiB/s** | **8.79x** / 4.60x |
| **Decode · 4 KB** | 1.12 GiB/s | 2.29 GiB/s | **11.21 GiB/s** | **10.0x** / 4.90x |
| **Decode · 64 KB** | 1.14 GiB/s | 2.31 GiB/s | **11.07 GiB/s** | **9.69x** / 4.80x |
| **Decode · 1 MB** | 1.19 GiB/s | 2.19 GiB/s | **9.95 GiB/s** | **8.39x** / 4.55x |

---

### 5.9 哈希库 SIMD 实测：`XXH3`、`HighwayHash`、`Arrow Hashing32/64`（`bench_hash_libs`）

哈希类 SIMD 优化存在两大完全不同的并行维度：
1. **单键长输入多 Lane 累加（Horizontal / Stripe Parallelism）**：
   - **XXH3（`xxHash`）**：对 `≤ 240B` 输入走标量短/中键快速路径；一旦 `> 240B`，启用 8 个 64-bit 累加器（512-bit Stripe），用 SSE2（4×128-bit）、AVX2（2×256-bit `vpmuludq`）或 NEON 并行吸收数据块，实测同一份 `xxhash.h` 通过独立编译单元强制指定 `XXH_VECTOR={XXH_SCALAR, XXH_SSE2, XXH_AVX2}` 实现完全公平的同版本对拍。
   - **HighwayHash**：Google 设计的 SIMD 友好带密钥强伪随机函数（256-bit Key，抗 Hash-Flooding DoS 攻击），内部状态为 4×64-bit 向量（AVX2 一条 YMM 寄存器），通过 `vpmuludq` + `ZipperMerge`（`vpshufb` 跨字节混合）实现单循环 32 字节并行吸收，对比同仓库标量密钥基线 **SipHash-2-4**。
   - **CRC32C 硬件指令对照**：SSE4.2 `_mm_crc32_u64` 属于 **标量专用硬件指令**（非 SIMD 向量指令），需配合 3~4 路独立指令级并行（ILP）才能打满流水线。
2. **列存批量键纵向并行（Vertical Batch Key Hashing）**：
   - **Apache Arrow `Hashing32`（`key_hash_internal_avx2.cc`）**：面向 HashJoin / HashAggregate 列批输入；`key_len ∈ {1,2,4,8}` 走标量 `HashInt` 快路径；其余定长/变长键在 AVX2 中将 **2 条 Key 的各 4 个 32-bit xxHash32 累加器** 打包进 1 个 YMM 寄存器（2×4 = 8 lanes `vpmulld` + 变量循环移位 `vpsllvd`/`vpsrlvd`），最后 `AvalancheAll_avx2` 再以 **8-lane 纵向并行** 完成雪崩混合。
   - **Apache Arrow `Hashing64`**：因 **AVX2 缺少 64×64→64 乘法指令**（`vpmullq` 直到 AVX-512DQ 才引入），Arrow 仅实现标量路径，本次直接链接 `libarrow_compute.so` 导出符号进行实测验证。

#### (1) 单块输入吞吐随长度变化（`16B ~ 1MB`，揭示 SIMD 生效阈值）

| 算法 / ISA 变体 | 16 B | 64 B | 256 B | 1 KB | 4 KB | 64 KB | 1 MB | 64KB 相对基线 |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| `CRC32C_HW` (SSE4.2 标量硬件指令) | 2.42 GiB/s | 8.89 GiB/s | 15.42 GiB/s | 17.82 GiB/s | 17.77 GiB/s | 18.99 GiB/s | 18.25 GiB/s | — |
| `XXH32` (标量) | 1.76 GiB/s | 3.58 GiB/s | 4.66 GiB/s | 4.74 GiB/s | 4.57 GiB/s | 4.56 GiB/s | 4.68 GiB/s | 1.00x |
| `XXH64` (标量) | 1.67 GiB/s | 3.66 GiB/s | 7.11 GiB/s | 8.95 GiB/s | 9.31 GiB/s | 9.60 GiB/s | 9.39 GiB/s | 2.11x |
| `XXH3_64` (`XXH_SCALAR`) | 2.96 GiB/s | 5.88 GiB/s | 5.44 GiB/s | 7.17 GiB/s | 7.34 GiB/s | 7.45 GiB/s | 7.36 GiB/s | 1.00x (XXH3基线) |
| `XXH3_64` (`XXH_SSE2`) | 2.95 GiB/s | 5.71 GiB/s | 8.88 GiB/s | 12.29 GiB/s | 13.15 GiB/s | 13.45 GiB/s | 13.23 GiB/s | **1.81x** |
| **`XXH3_64` (`XXH_AVX2`)** | 2.91 GiB/s | 6.34 GiB/s | **12.49 GiB/s** | **21.20 GiB/s** | **25.24 GiB/s** | **25.32 GiB/s** | **23.24 GiB/s** | **3.40x** (1.88x vs SSE2) |
| **`XXH3_128` (`SCALAR` → `AVX2`)** | — | — | 4.84 → 8.12 GiB/s | — | 7.19 → 24.11 GiB/s | 7.41 → **25.22 GiB/s** | 7.36 → **23.77 GiB/s** | **3.40x** |
| `Arrow ComputeStringHash` (vendored XXH3) | **12.81 GiB/s** (1.16ns) | 6.64 GiB/s | 11.19 GiB/s | 19.07 GiB/s | 23.47 GiB/s | 23.64 GiB/s | 22.55 GiB/s | 短键 ≤16B 最优 |
| `SipHash-2-4` (标量带密钥基线) | 567 MiB/s | 1.13 GiB/s | 1.51 GiB/s | 1.65 GiB/s | 1.69 GiB/s | 1.71 GiB/s | 1.68 GiB/s | 1.00x (密钥基线) |
| `HighwayHash64` (`Portable` 标量) | 76.0 MiB/s | 273 MiB/s | 582 MiB/s | 800 MiB/s | 892 MiB/s | 939 MiB/s | 923 MiB/s | 0.54x |
| `HighwayHash64` (`SSE4.1`) | 640 MiB/s | 2.11 GiB/s | 4.04 GiB/s | 5.37 GiB/s | 5.66 GiB/s | 5.93 GiB/s | 5.86 GiB/s | **6.47x** vs Portable |
| **`HighwayHash64` (`AVX2`)** | 815 MiB/s | **2.96 GiB/s** | **5.78 GiB/s** | **7.50 GiB/s** | **8.25 GiB/s** | **8.36 GiB/s** | **8.04 GiB/s** | **9.11x** vs Port / **4.89x** vs SipHash |
| `HighwayHash64` (`InstructionSets::Run`) | — | 2.73 GiB/s | — | — | 8.31 GiB/s | **8.53 GiB/s** | — | 运行时分派开销仅 ~1.7 ns |
| **`HighwayHash256` (`Port` → `AVX2`)** | — | — | 416M → 3.19G | — | 837M → 7.90G | 883M → **8.61 GiB/s** | 893M → **8.53 GiB/s** | **9.98x** |

#### (2) 列存批量定长键哈希（`65,536` Keys，直连 `libarrow_compute.so` `Hashing32/64`）

| 键长 | Arrow `Hashing32` (`flags=0` 标量) | **Arrow `Hashing32` (`AVX2`)** | `Hashing32` AVX2 加速比 | Arrow `Hashing64` (仅标量) | `XXH3_64` (`SCALAR` / `AVX2`) | `HighwayHash64` (`Port` → `AVX2`) |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **8 B** | **1.52 G/s** (11.34 GiB/s) | **1.47 G/s** (10.94 GiB/s) | 0.97x (`HashInt` 标量快路径) | 937.8 M/s (6.99 GiB/s) | 347.5 M/s / 252.9 M/s | 4.78M → 53.4 M/s (**11.2x**) |
| **16 B** | 143.4 M/s (2.14 GiB/s) | **378.5 M/s (5.64 GiB/s)** | **2.64x** (**4.36x** vs `Hashing64`) | 86.9 M/s (1.30 GiB/s) | 311.6 M/s / 280.2 M/s | 4.91M → 52.3 M/s (**10.6x**) |
| **24 B** | 89.0 M/s (1.99 GiB/s) | **253.8 M/s (5.67 GiB/s)** | **2.85x** | 86.6 M/s (1.94 GiB/s) | 289.3 M/s / 156.9 M/s | 4.88M → 51.6 M/s (**10.6x**) |
| **32 B** | 88.8 M/s (2.65 GiB/s) | **248.9 M/s (7.42 GiB/s)** | **2.80x** (**2.88x** vs `Hashing64`) | 86.6 M/s (2.58 GiB/s) | **333.8 M/s** / 158.4 M/s | 5.21M → 61.4 M/s (**11.8x**) |
| **64 B** | 62.3 M/s (3.71 GiB/s) | **145.2 M/s (8.66 GiB/s)** | **2.33x** | 62.1 M/s (3.70 GiB/s) | **160.7 M/s** / 108.4 M/s | 4.37M → 48.7 M/s (**11.1x**) |
| **512 B** | 7.98 M/s (3.80 GiB/s) | **10.15 M/s (4.84 GiB/s)** | **1.27x** | 11.03 M/s (5.26 GiB/s) | 11.01M → **17.30 M/s (8.25 GiB/s, 1.57x)** | 1.45M → 10.49 M/s (5.00 GiB/s, **7.24x**) |

#### (3) 列存批量变长字符串键哈希（`65,536` Keys，Arrow `offsets[] + data[]` 布局）

| 字符串长度分布 | Arrow `Hashing32` (`flags=0`) | **Arrow `Hashing32` (`AVX2`)** | AVX2 加速比 | Arrow `Hashing64` (标量) | Arrow `ComputeStringHash` | `XXH3_64` (`SCALAR` / `AVX2`) | `HighwayHash64` (`Port` → `AVX2`) |
| :--- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| **8~32 B (均 20B)** | 46.4 M/s (885 MiB/s) | **94.5 M/s (1.76 GiB/s)** | **2.04x** | 36.2 M/s (690 MiB/s) | 91.3 M/s (1.70 GiB/s) | **107.8 M/s** / 99.9 M/s | 4.68M → 42.3 M/s (**9.04x**) |
| **32~96 B (均 64B)** | 31.4 M/s (1.87 GiB/s) | **59.1 M/s (3.52 GiB/s)** | **1.88x** | 27.4 M/s (1.63 GiB/s) | 59.3 M/s (3.53 GiB/s) | 62.6 M/s / **63.2 M/s (3.77 GiB/s)** | 3.50M → 31.9 M/s (**9.10x**) |
| **64~256 B (均 160B)** | 18.1 M/s (2.69 GiB/s) | **28.2 M/s (4.20 GiB/s)** | **1.56x** | 18.9 M/s (2.81 GiB/s) | 27.8 M/s (4.13 GiB/s) | 28.5 M/s / **30.0 M/s (4.47 GiB/s)** | 2.51M → 22.5 M/s (**8.96x**) |

> **关键工程洞察**：
> 1. **长度区间的清晰分水岭**：
>    - **≤ 8B 整型键**：专用整型乘法/CRC32C 标量路径绝对领先（Arrow `Hashing32` 自动路由 `HashInt` 达 **1.52G keys/s**，Arrow `ComputeStringHash` 16B 内联特化仅 **1.16 ns**）；
>    - **16B ~ 64B 复合键/UUID/短串**：`XXH3` 尚未达到 `> 240B` 的 SIMD Stripe 门槛（且实测发现 GCC 13 在启用 `-mavx2` 编译 `XXH_INLINE_ALL` 时，因长输入 AVX2 代码体积增大触及内联预算上限，反使 24~64B 批量循环未内联而略慢于 `XXH_SCALAR`）；而 **Arrow `Hashing32`** 通过双键 × 4-lane AVX2 打包在此区间稳定获 **2.33x ~ 2.85x** 加速，16B 达 **378.5M keys/s**；
>    - **> 240B 长字段 / 文件块校验**：`XXH3` AVX2 8-lane 累加器全面发力，单块吞吐达 **25.32 GiB/s**（512B 批量亦达 **8.25 GiB/s**），且 128-bit 输出（`XXH3_128` 25.22 GiB/s）几乎零额外开销。
> 2. **为什么 Arrow 只向量化了 `Hashing32` 而非 `Hashing64`**：在 16B/32B 定长批哈希中，仅有标量实现的 `Hashing64`（86.9M/s）落后 `Hashing32` AVX2（378.5M/s）达 **2.88x ~ 4.36x**，核心硬件制约即 AVX2 缺少 64×64 位乘法指令 `vpmullq`；直到 512B 超长键，`Hashing64` 凭借每条纹 32B 步长（两倍于 32-bit 条纹）才在标量路径反超 `Hashing32` AVX2（5.26 vs 4.84 GiB/s）。
> 3. **安全性与速度的折衷选型**：内部可信数据的列式 HashJoin / 校验和首选 **Arrow `Hashing32`（短/中批键）** 或 **XXH3 AVX2（长块/非加密指纹）**；面对外部不可信输入需防范 Hash-Flooding 攻击时，**HighwayHash AVX2**（**8.36 GiB/s**，几乎与标量 XXH64 相当，**4.89x** 快于 SipHash-2-4）是最佳带密钥 SIMD 方案。

---

### 5.10 八大新增扩展分类 5 轮多轮压测总览（详见 [`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md)）

为消除单轮波动并补齐 OLAP 引擎与向量检索核心原语，套件在 Wave 1/2 新增了 **4 个基准二进制**（`bench_agg_filter_bitmap`、`bench_codec_string`、`bench_hashtable_bloom`、`bench_sort_vector`），连同既有 9 个二进制与 Arrow 运行期分发对照组，共采集 **17 个 JSON / 1,264 个唯一 `(file, case)` 用例 × 5 repetitions**（独占 CPU 535 s，CPU CV% 中位数 **`1.17%`**，**94.1% ≤ 5%**）。下表汇总 8 大分类的核心结论（全部为 **Median** 指标与中位数加速比）：

| 扩展分类 | 核心对比维度 | 5 轮 Median 关键实测结论 | 核心微架构 / 算法归因 |
| :--- | :--- | :--- | :--- |
| **1. 简单聚合（含 NULL）** | `sum`/`min_max`/`count`/`avg`（0/10/50% NULL） | `SumI64 65K/0%`：DorisBitmap **8.18 µs (59.72 GiB/s, 6.33×)**；Arrow `NONE→SIMD` **2.24×**（mean 2.20×）；但 10%/50% NULL 下 Arrow `MinMaxI64` 跌至 **0.48× / 0.62×**，`Count 1M/10%` Doris **4.34 µs (241.5 G/s)** | 64-bit 位图快路径内存仅为 1B null-map 的 1/8；Arrow 仅在连续无空 span 触发 `SumImplAvx2`，短段随机 NULL 导致 run-visitor 反复进出 AVX2 核产生负收益 |
| **2. 过滤与重排** | `Filter`、`Take/Gather`、`SelectionVector` | `Filter 1M/50%`：Fused Doris LUT **316.8 µs (3.31 G/s, 18.14×)**，快 Arrow **13.98×**；`Take I64 65K seq`：Scalar **57.56 µs** vs AVX2 Gather **195.3 µs (0.29×)**；`SelVec`：`1%` **`tzcnt` 142.1 µs (10.30×)**，`50%` **Doris LUT 203.9 µs (27.93×)** | 无分支置换表彻底消除 50% 分支预测悬崖；Haswell 上 `vpgatherdd/q` 微指令串行开销高昂，DRAM 随机访存下 Arrow `Take` 反超标量 **1.23×–1.34×** |
| **3. 位图操作** | `AND/OR`、`popcount`、`bit↔byte`、`bit→index` | `AND 8KB L1` **95.69 GiB/s (3.36×)** → `1MB` 收敛 **22.11 GiB/s (1.12×)**；Muła `vpshufb` `popcount` 快 HW `popcnt64` **1.83×–2.42×**；`BytesToBits` 最高 **146.92×**；`BitsToIndexes 524K/50%` `SimdLut` **102.5 µs (32.09×)** | 1 MB 位图操作触及内存带宽墙；L1 常驻 2 KiB 查表 `SimdLut` 关键路径短于 BMI2 `_pdep/_pext` 串行链（快 **1.12×–1.13×**） |
| **4. 编解码与压缩** | BitPack、`BSS`、Delta、Dict、RLE、`LZ4/Snappy` | `BitPack4` **42.41 GiB/s (6.72×)**；`BSS Decode F32 64K` **25.59 GiB/s (12.25×，快 Parquet 2.58×)**；`Delta Enc/Dec I32 64K` **5.52× / 2.12×**；`DictDecode I64/256` AVX2 Gather **0.23×** 倒挂；`DictEncode SwissSIMD` 快 Arrow **2.58×–4.60×**；`RLE Dec` `run=4` **1.43×** → `run=256` **2.89×**；`LZ4Frame` 较 `LZ4Raw` 慢 2%~9% | Delta 解码受 carry 依赖限制；`DictDecode` 同样踩中 Haswell `vpgatherqq` 陷阱；短游程频繁中断向量存储；`LZ4Frame` 含帧头与 XXH32 校验 |
| **5. 字符串扩展** | `Eq/Cmp`、`substr`、`split`、`LIKE`、`regex` | `Fixed16Eq` `memcmp` **98.64 µs** 略胜 SIMD（`105.6 µs`），但 `Fixed16Cmp` SIMD **4.69×** 快于 `memcmp`；`Substr` **PR #46289 2-char SIMD** 快 1-char **4.68×–7.32×**（`64K/8B` **13.81 GiB/s**，快 Arrow **49.38×**；`1M/8B` **46.05×**），`64K/16B` **Volnitsky 14.06 GiB/s**（快 Arrow **55.76×**；`1M/16B` **54.58×**）；`Regex` 预过滤+RE2 **132.3 µs (2.55 GiB/s，快 RE2 3.84× / std::regex 56.88×)** | 双字符过滤将随机假阳性率降至 `~p²`；Volnitsky 在长 needle 下每跳 `nlen-1` 字节；5% 命中率日志中 SIMD 锚点预过滤屏蔽 ~92% 无关行 |
| **6. 哈希表与 Bloom** | Tag 匹配、5 种哈希表、批量 Bloom | `32B Dual-Group` 匹配 **14.09×**；`262K/85% load/10% hit`：**`absl::flat_hash_map` 1.341 ms**（快 `std` **3.86×**、CH **2.98×**、自研 Swiss **1.17×**）；Bloom 探测 `64KB(L2)` 纯 **SBBF SIMD 322.2 µs (6.89×)** 最优，`4MB(L3)` **Velox/Doris 预取 424.8 µs (7.87×)** 反超 **1.35×** | 高负载低命中凸显 H2 控制字节过滤优势（CH 线性探测在 `4K/85/10` 聚集退化）；L2 驻留时预取增加指令开销，L3 规模下 16 步预取有效掩盖访存延迟 |
| **7. 排序与集合求交** | `Quicksort`、`Merge`、`Set Intersection` | `VQSort I32` `512K random` **3.727 ms (11.78× vs `std::sort` / 3.65× vs 自研 SIMD)**，`65K many_dups` **76.22 µs (26.23×)**；`Bitonic Merge` **5.55×–5.84×**；`CRoaring and_cardinality 65K 50%` **2.21 µs (396.75×)**；`1K∩256K` `Galloping` 快 `Lemire SIMD` **4.01×**，`CRoaring &` **17.43 µs** 最优 | `VQSort` 无分支分区与等值剔除消除重复键退化；Roaring Bitmap 容器将稠密求交化为位运算；偏斜集合须走指数跳跃而非全表向量扫描 |
| **8. 向量检索** | FP32/INT8 `L2`/`Dot`/`Cosine`、48 MiB 批扫 | 单对 `DotF32 1536D`：自研 4× AVX2+FMA **93.8 ns (122.02 GiB/s, 25.06×)**，快 `SimSIMD haswell` **2.77×**；`CosineF32 1536D` **75.62 GiB/s (15.79×)**；`DotI8 768D` **42.7 ns (10.83×)**；`48 MiB` 批扫骤降至 **9.37–10.55 GiB/s**，`SIMD4x` 仍赢普通 SIMD **5%** | 源码核查证实 `SimSIMD v6.5.16` Haswell FP32 核为单累加器（受 5-cycle FMA 延迟制约）；INT8 采用 `vpmovsxbw`+`vpmaddwd` 避开 `vpmaddubsw` 溢出；48 MiB 超 45 MiB L3 撞上 DRAM/L3 带宽墙 |

完整数据表格（全部 1,264 用例分布、离群尖峰逐轮原始值、Arrow 25 项完整中位数对照与五大实测证伪误区）请阅读 **[`docs/benchmark_report_5reps.md`](./docs/benchmark_report_5reps.md)**。

> **补充归档（不同硬件，独立保存）**：后续已在统一 19-Suite 流水线下完成新一轮 5 轮压测并独立归档于 [`results/runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5/`](./results/runs/20261220T132756Z_intel-xeon-2.00ghz-avx512_r5/)（`digest.md` / `manifest.json` / `summary.csv`）：`Intel(R) Xeon(R) CPU @ 2.00GHz`（AVX-512），`files=19`、`cases=1317`、`cpu_cv_median=0.68%`；不与上述 Haswell 2.30GHz 表格混用。

---

## 6. SIMD 工程落地最佳实践与避坑指南

1. **先做 Roofline 与 Perf 剖析，再决定是否手写 SIMD**：
   - 若热路径瓶颈是 **LLC Miss / DRAM 带宽**（如超大数组简单扫描、未预取的大表随机探针），单纯把 SSE 升级到 AVX2/AVX-512 往往只有 1.05x~1.2x 收益；应优先重构内存布局（SoA、紧凑 uint32 索引代替指针）、缩短批大小（4096 行驻留 L1/L2）并加 **软件预取（Software Prefetch）**。
   - 若瓶颈是 **分支预测失败（Branch Misprediction）** 或 **字节级计算**（Filter、SelectionVector、条件聚合、Bloom 探测、字符串/JSON 扫描、Parquet 解码），无分支 SIMD 往往能带来 **5x ~ 50x** 的数量级跨越。
2. **警惕便携发行版的指令集天花板**：
   - 如本次实测中系统 `libxxhash` 未启用 AVX2 导致性能折损 3 倍，生产基础软件必须采用 **运行时 CPU Dispatch**（如 ClickHouse `TargetSpecific`、Arrow `DynamicDispatch`、glibc IFUNC、Google Highway），在保持二进制可移植性的同时释放新代际硬件算力。
3. **审慎评估 AVX-512 降频与混合开销**：
   - 在较老的 Intel Skylake-X / Cascade Lake 处理器上，重度 AVX-512 指令会触发全核/单核睿频降频（License-based Frequency Throttling），ClickHouse 与 Arrow 社区均实践过仅在 Ice Lake / Rocket Lake / Zen4 及之后架构上白名单启用 AVX-512，且避免在高频短小函数中频繁混用 AVX2 与 AVX-512。
4. **重视尾部处理（Tail Handling）与内存越界安全**：
   - 向量加载（32B/64B）在缓冲区尾部极易触发 ASan/Valgrind 越界或跨页段错误。标准工程规范：输入缓冲区统一预留 64 字节 Padding（如 Arrow `RowTableImpl::kPaddingForVectors` 与 ClickHouse `PODArray` 的 15/64B right-padding），或如 `strlen` 一样向低地址对齐至 32B 边界后再加载。
5. **不重复造轮子，善用算子融合**：
   - 对于纯粹的 `memcpy`/`memset`/`memcmp`/`memchr`/`strlen`，现代 glibc / Apple libc 的多架构汇编已高度成熟；自定义 SIMD 的真正护城河在于 **跨算子融合（Operator Fusion）**（如 `Decode + Filter`、`Bitmap AND + Popcount`、`BloomFilter + SelectionVector`），减少中间结果写回内存的带宽消耗。

---

## 7. 复现指南

在 Linux 或 macOS 上一键复现本报告全部单测与全量 19 个 Suite Benchmark（含文本解析、哈希库、扩展 8 大类与 Arrow `NONE` 对照子集）：

```bash
chmod +x scripts/run_benchmarks.sh
./scripts/run_benchmarks.sh --repetitions 5 --min-time 0.05s
```

输出统一写入 `results/runs/<run_id>/`（`manifest.json`、`json/`、`logs/`、`digest.md`、`summary.csv`）；目录规范与历史运行清单见 [`results/README.md`](./results/README.md)，完整构建选项与依赖安装命令见 [`README.md`](./README.md)。
