# 比特币多算法签名——可行性、性能测试与原型

[English](FEASIBILITY.md) · [简体中文](FEASIBILITY.zh-CN.md) · [繁體中文](FEASIBILITY.zh-TW.md) · [架构 v0.2](README.zh-CN.md)

> **新增补充：** [C++ 原生及 MPC 相关测试、源码与复现说明](CPP_MPC_BENCHMARKS.zh-CN.md)。

**研究记录：** 2026-12-06 · 以英文版为准  
**状态：** 独立研究与链下概念验证；非正式 BIP、生产钱包、安全性证明、已激活共识规则或真实 MPC 实现。

> **历史测量范围：** 以下本地结果对应 2026-12-06 实测版本。[历史架构页](README.zh-CN.md)说明了所链接示例的后续加固；这些修订尚未重新测量耗时。签名字节数与本地运算耗时是不同量，单独一项都不能确定银行服务、Bitcoin 节点或抗量子迁移的成本。2026-12-08 文档审查保留原记录，未新增性能实测结果。系统层面的对比见[银行/BTC 成本与信任研究](../post-quantum-costs-and-trust/README.zh-CN.md)。

## 1. 可行性结论

v0.2 的两种架构均是可行的研究方向。每种选定算法在一次成功的输入授权中只生成一个最终组件签名，不需要 A → B → C → A 多轮循环。多个密码学体系保护同一承诺策略，所有必需体系均须验证。比特币通过签名授权交易，而非加密币本身。

- **方案一：单轮链式嵌套签名。** Schnorr（secp256k1）→ ML-DSA-65（模格）→ SLH-DSA-SHA2-128f 或 128s（哈希）。每层签署交易、策略及前序签名记录。真实链下原型已通过测试，仍须独立密码学及共识审查。
- **方案二：MPC 联合签名。** 各体系通过独立门限协议对共享、域分离的交易与策略上下文各生成一次组件签名。专用门限协议或通用 MPC 原则上可行；高效的标准 SLH-DSA 门限签名仍是重要工程研究问题。本研究尚未实现完整三算法 MPC。
- **组合方案：** 方案一的每层可由对应门限协议生成签名，同时分散数学依赖与密钥控制，但顺序依赖可能增加延迟。

若节点仅验证普通 64 字节 Schnorr 签名，则不能保留独立的链上抗量子授权。统一复合见证不等于新型紧凑多算法签名；证明压缩是独立研究方向，会引入自身可靠性假设和验证成本。全通过策略的安全目标依赖至少一种强制体系和必要秘密保持安全，以及可靠组合、绑定承诺、正确验证且无更弱绕过路径。重复算法或使用 MPC 本身不构成安全证明。

## 2. 可复现的本地性能测试

环境：Intel Xeon Platinum 8573C、Python 3.13.5、OpenSSL 3.5.5。原生 OpenSSL 测试以两秒墙钟时间窗口统计运算；Python 示例每种模式和参数测试五次签名与验证，取中位数，不含临时密钥生成。参见[原始记录](benchmarks/2026-12-06.txt)及[原型](examples/bitcoin_hybrid_signature_demo.py)。

| 签名算法 | 原生签名时间 | 原生验证时间 | 签名字节数 |
| --- | ---: | ---: | ---: |
| BIP-340 Schnorr | 本次原生测试未单独测量 | 未单独测量 | 64 |
| ML-DSA-65 | 1.080 ms | 0.202 ms | 3,309 |
| SLH-DSA-SHA2-128f（高速） | 18.692 ms | 1.157 ms | 17,088 |
| SLH-DSA-SHA2-128s（短签名） | 395.000 ms | 0.409 ms | 7,856 |

f 与 s 参数体现速度和大小的权衡。签名长度见 FIPS 204/205，ML-DSA-65 与 SLH-DSA-128 的 NIST 安全类别分别为 3 和 1；这里只是示例参数，并非推荐组合安全等级。优化后的桌面原生 Schnorr 通常低于一毫秒，但示例使用较慢的教学型 Python 运算，未独立测量原生 Schnorr。

| 模式 | SLH 参数 | 签名中位数 | 验证中位数 | 签名总字节数 |
| --- | --- | ---: | ---: | ---: |
| 链式嵌套 | 128f | 90.86 ms | 32.95 ms | 20,461 |
| 链式嵌套 | 128s | 443.70 ms | 29.82 ms | 11,229 |
| 本地并行替代示例 | 128f | 59.64 ms | 33.44 ms | 20,461 |
| 本地并行替代示例 | 128s | 444.86 ms | 37.41 ms | 11,229 |

此前五次测试报告的链式中位数为 65.36 ms 和 438.06 ms，本次复测结果以原始输出记录为准，存在运行波动。原型含进程启动、临时文件读写和非恒定时间的 Python Schnorr 运算，不等同于共识验证或优化库的吞吐量。本地并行模式使用三个本地完整私钥，**不是真实 MPC**。签名总字节数不包括公钥、策略开示、编码、交易字段及其他见证开销，不代表 vbytes、完整见证大小或手续费。

真实算法原型通过 BIP-340 测试向量 0，各模式与参数均正确接受正常上下文，并拒绝篡改交易、修改组件、缺失组件、乱序组件与不匹配的策略承诺。这些功能测试并非抗密码分析或抗恶意参与方的安全证明。

## 3. MPC 研究依据与时间估算

| 研究或组件 | 已报告结果 | 解释 |
| --- | --- | --- |
| Schnorr / FROST | RFC 9591 门限协议 | 需要 BIP-340 兼容适配，本地未实测门限耗时。 |
| ML-DSA / Mithril | 本地低于 20 ms，全球广域网低于 1 s | 作者报告的实验签名延迟，不代表整个混合方案。 |
| ML-DSA / Quorus | 门限签名兼容 FIPS 204 验证 | 提供可行性依据，具有特定协议假设，不代表比特币已经激活。 |
| SPHINCS 类 2-of-3 MPC | 两种签名预算下 92.2 s、134.8 s | Project Eleven 实验基线，不一定是标准 SLH-DSA。 |
| SPHINCS-G 2-of-3 MPC | 对应设置下 0.53 s、0.81 s | 特化预计算方案，受签名预算约束，不可直接替代 FIPS 205。 |

MPC 可先尝试 Schnorr + 门限 ML-DSA，再研究高效三体系架构。并行模式的时间大致由最慢必需组件加协调与验证开销决定；链式模式的依赖签名时间累加。分布式密钥生成、预计算、备份、人工批准、网络拓扑、重试和区块确认须另行计量。

| 配置 | 工作时间假设（非实测保证） |
| --- | --- |
| 优化原生 Schnorr + ML-DSA 链式 | 合适桌面硬件上 1–10 ms |
| 三算法链式 128f | 合适桌面硬件上 20–100 ms |
| 三算法链式 128s | 合适桌面硬件上 0.3–1 s |
| Schnorr + ML-DSA MPC | 0.1–2 s 的工程目标 |
| 三算法 MPC（经审查的高效哈希替代方案） | 有高效兼容后端时，1–5 s 的研究目标 |
| 三算法 MPC（高成本常规哈希 MPC） | 可能超过一分钟，外部组件实验支持这种可能性 |

三算法 MPC 尚无整套协议实测结果，以上是条件性场景，非通用耗时上限。须审查高效哈希方案的安全假设、预计算、签名次数限制及验证兼容性。

## 4. 为什么有人说抗量子签名要十几秒？

2026 年 12 月的 PQSB 实验研究的是无需软分叉、利用现有 Bitcoin Script 实现哈希授权。其专门的一次性锁及支出生成机制需要额外搜索，不是 ML-DSA 或 SLH-DSA 的原生实现。

PQSB-legacy 的约 124 位目标是其模型中的**经典抗伪造指标**，预期需 2^28.71 次搜索尝试（约 4.4 亿次），不是 124 位量子安全保证。

| PQSB-legacy（124 位目标） | 时间 | 依据 |
| --- | ---: | --- |
| Apple M3 GPU，较早版本 | 五次整体搜索均值 17.1 s | 公开实测；求解器均值 16.7 s，10.1–23.0 s |
| Apple M3 GPU | 24 s | 根据公开优化速率估算 |
| RTX 5090 | 求解器均值 0.76 s（30 次） | 公开实测 |
| 四个 x86 核心 | 41 s | 公开估算 |

Legacy 的更高安全目标在 M3 GPU 上预计约 12 分钟（132 位）、17 小时（140 位）。Legacy 交易对属于非标准交易，需要矿工直接处理；另一种 SegWit PQSB 可通过标准 P2WSH 策略传播，但安全与时间权衡不同。主网实验不等于通用安全证明或原生抗量子共识支持。

低性能硬件也是耗时数秒的原因。Project Eleven 在两种签名预算下报告 Ledger Nano S+ 的 SPHINCS 类签名时间为 19.52 s、41.24 s，笔记本为 0.078 s、0.128 s；其特化 SPHINCS-G 在计入额外证明成本后的 Ledger 总耗时为 4.35 s、15.06 s。这些不是通用标准 SLH-DSA 测试值。

因此，“抗量子签名需要 15 秒”不能跨协议、参数、硬件和签名环境一概而论。

## 5. 示例代码与复现

要求 Python 3.9+，PATH 中存在支持 ML-DSA 和 SLH-DSA 的 OpenSSL 3.5+。

    python3 examples/bitcoin_hybrid_signature_demo.py --iterations 5
    openssl speed -elapsed -seconds 2 -signature-algorithms ML-DSA-65 SLH-DSA-SHA2-128f SLH-DSA-SHA2-128s

原型使用模拟交易上下文、规范化长度前缀编码和策略承诺，并非有效比特币交易、地址或共识编码。未使用真实资金、生产密钥。Schnorr 实现不是恒定时间，禁止用于保护真实资产。

MPC 接口伪代码（不是可运行的门限实现）：

    async def mpc_hybrid_sign(transaction, committed_policy, backends):
        context = canonical_transaction_context(transaction, committed_policy)
        jobs = [
            backend.threshold_sign(component_message(context, slot))
            for slot, backend in enumerate(backends)
        ]
        signatures = await gather(*jobs)
        return encode_witness(committed_policy, signatures)

各后端须采用独立审查的门限协议。验证器须独立绑定预期策略与密钥、检查准确的算法成员及规范化编码、重建组件消息并验证所有签名。链下 MPC 会话成功不能替代链上各体系验证。

## 6. 比特币工程重点

原生支持可避免 PQSB 的特定兼容搜索，但需采纳共识规则。BIP-342 提供升级机制；BIP-360 为纯脚本输出草案，并非抗量子验证器。不得允许较弱的椭圆曲线密钥路径绕过全通过验证。较大的抗量子见证、堆栈与元素限制、区块权重、资源计量、拒绝服务防护、交易摘要、手续费、钱包支持、安全密钥生成及独立审查均是关键。签名速度本身不代表主网可用。

下一步测量优化库和真实门限协议、完整序列化见证与节点验证成本，定义组合安全性和对抗向量，再评估受控测试网络部署。禁止将演示用于真实资金。

## 参考资料（2026-12-06 核对）

- [IETF RFC 9794 — hybrid signature terminology](https://www.rfc-editor.org/rfc/rfc9794.html)
- [BIP-340](https://bips.dev/340/), [BIP-342](https://bips.dev/342/), [BIP-360 (draft)](https://bips.dev/360/)
- [NIST FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final)
- [NIST FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final)
- [RFC 9591 — FROST](https://www.rfc-editor.org/rfc/rfc9591.html)
- [NIST MPTS 2026 — Mithril and Quorus presentations](https://csrc.nist.gov/Events/2026/mpts2026)
- [Quorus — USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
- [Project Eleven — Benchmarking SPHINCS-like signatures on hardware wallets and MPC](https://research.projecteleven.com/articles/sphincs-g-benchmarks)
- [Practical Quantum Safe Bitcoin (PQSB) — project and parameter tables](https://github.com/EspressoSystems/PQSB)
- [PQSB benchmark records](https://github.com/EspressoSystems/PQSB/blob/main/pqai-btc-everything/BENCHMARKS.md)
- [PQSB discussion and mainnet demonstrations](https://delvingbitcoin.org/t/practical-quantum-safe-bitcoin/3228)
