# 可复现研究实验（v0.11）

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。

## 后量子成本与信任 — 2026-12-08

[银行、Bitcoin、闪电网络与独立节点](post-quantum-costs-and-trust/README.zh-CN.md)（[English](post-quantum-costs-and-trust/README.md)、[繁體中文](post-quantum-costs-and-trust/README.zh-TW.md)）；[算术模型](post-quantum-costs-and-trust/cost_model.py) 和 [明确情景输出](post-quantum-costs-and-trust/scenario.json)。区分签名总量与净增、固定笔数需求与区块容量、硬件假设与基准实测。包含初步讨论的纠正，不声称节点成本倍数或主网部署。

## v0.8 容量演化与硬件

[Bitcoin 必须演化](post-quantum-scaling/CAPACITY_EVOLUTION.zh-CN.md) · [七种矿机与验证架构](post-quantum-scaling/MINER_ARCHITECTURES.zh-CN.md) · [测试记录](post-quantum-scaling/EXPANSION_VALIDATION.zh-CN.md)。原记录 13 项场景断言通过，无硬件或共识基准。

## v0.7 签名、密钥及扩容

[抗量子扩容](post-quantum-scaling/README.zh-CN.md) · [容量模型](post-quantum-scaling/capacity.py) · [紧凑签名](multi-algorithm-signatures/COMPACT_SIGNATURES.zh-CN.md) · [普通 nonce 安全](multi-algorithm-signatures/NONCE_SECURITY.zh-CN.md) · [异构授权与长期密钥兼容](multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.zh-CN.md)。可选按风险刷新与轮换；无新签名实现或共识变更。

## v0.6 MPC 安全

[长期泄露防护](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.zh-CN.md) · [本地刷新及持久化日志验证](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY_VALIDATION.zh-CN.md)。原记录包括 30 份刷新后 BIP-340 签名、日志竞争与三家族策略隔离（PQ 完整密钥）；非完整主动安全或 PQ MPC。

## v0.5 签名

[CAH2 注册表与有界验证](CAH2_SPEC.zh-CN.md) · [真实 PQ 验证记录](CAH2_VALIDATION.zh-CN.md) · [复现脚本](test_cah2.sh) · [Python](shared/cah2.py) / [C++](shared/cah2.hpp) 共享核心。CAH1 保留为独立历史格式。

## v0.4 签名

[CAH1 格式](HYBRID_WIRE.zh-CN.md) · [跨语言脚本](test_hybrid_wire.sh)。均采用全部验证；MPC 拓扑不影响格式。
[普通多算法](multi-algorithm-signatures/README.zh-CN.md) · [多算法 MPC](multi-algorithm-mpc/README.zh-CN.md) · [历史合并研究](cyclic-hybrid-signatures/README.zh-CN.md)。

独立 C++17 生命周期模型仅用标准库，可选地址目标用 OpenSSL libcrypto。见 [构建](cpp/README.zh-CN.md)、[模型](cpp/lifecycle.hpp)、[测试](cpp/lifecycle.cpp)。仓库根目录（CMake 3.16+、C++17、默认地址目标需 OpenSSL 头文件）：

```sh
cmake -S research/cpp -B build/lifecycle -DCMAKE_BUILD_TYPE=Release
cmake --build build/lifecycle
ctest --test-dir build/lifecycle --output-on-failure
./build/lifecycle/lifecycle
```

模型演示独立签名/PoW 调度、门限策略、合法迁移、条件永久锁定及高度发行会计。九组测试涵盖生命周期和整数边界。A/B/C 是假设标识，非真实签名、挖矿、分叉选择或 Core 共识。

## 统一地址实验

可选退役：A→B/C 仅为一种场景；C++ Algorithm 的默认 std::nullopt 允许 A 无限期与 B/C 共存。v0.11 无代码修改或新运行；[算法选择](../docs/algorithm-choice.zh-CN.md) 定义未来互操作测试，当前未实现。见 [address.cpp](cpp/address.cpp)、[构建](cpp/README.zh-CN.md)、[地址研究](../docs/address-architecture.zh-CN.md)。运行 `./build/lifecycle/address_demo` 得到三个共享 bcdemo1p 前缀的示例，禁止入金；加 `--test` 运行六组测试。CTest 运行生命周期和地址目标；`-DBUILD_ADDRESS_DEMO=OFF` 可不依赖 OpenSSL。

## 示例研究计算

- ML-DSA-44 公钥/签名 1312/2420 B，合计 3732 B；双项见证增加 1+3+3 B，为 3739 B，不含其他开销。
- 均匀独立 256 位哈希、包含目标 T，期望试验 2^256/(T+1)；T=2^246−1 时 1024 次。假设单次成本 0.001/0.1，边际成本 1.024/102.4，非可比较攻击成本。
- 每区块分配 200 万 WU、每输出 1000 WU，最多 2000 输出；100 万输出至少 500 块，为乐观界限。

非执行测试、安全证明、真实 UTXO 统计、硬件基准、价格预测或最终共识。见 [工程研究](../docs/engineering.zh-CN.md)。
