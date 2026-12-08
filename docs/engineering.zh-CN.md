# 工程研究：Bitcoin Core 与密码学多元化

[English](engineering.md) · [简体中文](engineering.zh-CN.md) · [繁體中文](engineering.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。 本篇为逐章／逐版本导读，非逐句全译；精确规则、参数与历史记录以英文原文为准。

**CipherAgora · v0.11 · 逐章研究导读，非共识规范。** [主提案](../README.zh-CN.md) · [宣言](manifesto.zh-CN.md)。

## 1. 证据、范围与基线

使命是保留自愿去中心化货币、合法所有权、独立验证、网络连续性及货币完整性，不是攻击证据或安全保证。危机准备应公开依赖、评估签名/PoW 备选、隔离网络演练迁移、资源/经济/重组/恢复和独立审查；不能授权紧急裁量。源码固定 Bitcoin Core v30.0，以下是静态检查，不是 Core 补丁、编译节点或审计；未分配见证版本、操作码、算法套件或高度。

| 固定 v30.0 源码位置与 blob | 工程意义 |
|---|---|
| [`src/script/interpreter.cpp:346–383`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L346-L383), blob `07fda48c493f8973e67513aeb09af16df8f25ba7` | Tapscript 32 B Schnorr 与可升级未知公钥类型；非新算法已激活。 |
| [`src/script/interpreter.cpp:1843–1865`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1843-L1865) and [`src/script/script.h:28`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/script.h#L28), blob `b556aae6060d61065638b22c7c9d403667e78f61` | 执行见证脚本的 520 B 栈项限制。 |
| [`src/script/interpreter.cpp:1912–1997`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1912-L1997) | 见证版本分发，Taproot ECC key path 与保留组合的旧规则接受边界。 |
| [`src/script/sigcache.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/sigcache.cpp), blob `77ffbabdf09246e451c71d13736abe2e58e98e03` | ECDSA/Schnorr 缓存分离；新家族须域分离或暂不缓存。 |
| [`src/policy/policy.h:48–56`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/policy/policy.h#L48-L56), blob `23993dd705e5fd637ead7d1a9330bd8383d326fd` | 标准性含 80 B Tapscript 栈项政策；非共识规则。 |
| [`src/validation.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/validation.cpp) (`MemPoolAccept::ConsensusScriptChecks`, `CheckInputScripts`, `ConnectBlock`, `CheckBlockHeader`, `ContextualCheckBlockHeader`) | mempool 与区块验证须一致；头部 PoW 和上下文难度分别检查。 |
| [`src/primitives/block.cpp:11–14`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/primitives/block.cpp#L11-L14), blob `27da161e1e5a134c49a5ecf9d1d25433d47b42a0`; [`src/hash.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/hash.h), blob `34486af64a1da0e4ee20714db0a92f4f310d5841` | 区块标识与双 SHA-256 工作哈希耦合。 |
| [`src/pow.cpp:12–77`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/pow.cpp#L12-L77) and [`src/consensus/params.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/consensus/params.h), blob `6344349b8661ee2c1a55cf4491b8736879c7dcaf` | 当前全局目标/难度模型。 |
| [`src/chain.cpp:126–140`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/chain.cpp#L126-L140), blob `4e2d1bf0ac86b1ddf3045ae2df2851963a5ed29e` | 累计工作来源 floor(2^256/(T+1))，不是经济成本。 |
| [`src/node/blockstorage.cpp:230`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/blockstorage.cpp#L230), blob `3c01ff2e8d62c9439b4586a88299dba384dbe47c`; [`src/headerssync.cpp:209`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/headerssync.cpp#L209), blob `ae7187f48b211b106c07329a43bf448d1a7af28d` | 索引、头部同步、重新加载依赖累计工作。 |
| [`src/node/miner.cpp:166–178`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/miner.cpp#L166-L178), blob `e75bc3a603b56cd2cbe6a61a151c5ec95c9950b8` | 模板使用一个补贴加手续费，不能按算法数增加发行。 |

相关 BIP-141/340/341/342；BIP-360/361 在原检查时为草案。精确链接及上下文见英文第 1 节。

## 2. S 路线：签名多样性

### S1. 新策略格式而非全网切换

探索无可花费 ECC 输出密钥的原生见证策略承诺或 P2MR 式脚本承诺；版本未分配。限制旧节点已接受花费可研究软分叉，其他要求也须兼容。禁止为未激活地址入金。示意策略及流程（非线格式/共识规则）：

```text
policy = (format_version, threshold, [(scheme_id, parameter_id, key_commitment), ...])
program = H_tagged("BCD/policy/v1", canonical_encode(policy))
witness = (policy, selected_key_material, selected_signatures)
```

```text
if not consensus_rule_active: apply pre-existing rules
else:
    decode the bounded witness canonically or reject
    match the committed policy or reject
    reject unknown algorithms, duplicate families and disallowed parameters
    compute reviewed, domain-separated transaction digest(s)
    validate distinct authorized key commitments and signatures
    enforce deterministic, bounded verification cost
    accept only if the declared threshold is met
```

固定域分离承诺、规范编码、唯一排序 ID、长度与工作边界；独立家族按数学家族计数；本研究拟议封装的未知激活策略 ID 拒绝，不能自动降级或保留弱 EC key path。签名绑定交易版本、输入 outpoint、金额、脚本、所有输出、sequence、locktime、网络域和策略，禁止时钟/浮点/外部服务。2-of-2 需击败两独立家族，但任一丢失阻止花费；2-of-3 容忍一个丢失、两家族失陷可伪造。仅理想模型。Schnorr/ECDSA 同 secp256k1。

### S2. 为何额外 CHECKSIG 不足

520 B 栈项无法单项承载 ML-DSA-44 1312 B 公钥与 2420 B 签名；两项见证 3739 WU（字段 3732 B + 7 B 前缀），非真实交易容量。需新有界处理或分块/承诺格式，不能仅修改 relay。FIPS 204/205 是标准非自动可用实现。评估低端验证、恶意区块成本、内存、传播、磁盘、费用与迁移。共识成本不能由运行时基准或远程 API 决定。

### S2a. 成本核算与服务边界

应对齐安全服务：TLS 建立密钥与保护传输记录，应用层签名授权转账，两者不同。同用 ML-DSA-44 时，银行与拟议 Bitcoin 格式的裸签名均为 2,420 B；复用连接能摊销握手，不能消除另行要求的逐笔签名。参见 [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final)、[TLS 1.3](https://www.rfc-editor.org/rfc/rfc9846.html) 与[交易授权指南](https://cheatsheetseries.owasp.org/cheatsheets/Transaction_Authorization_Cheat_Sheet.html)。

估算须固定工作负载、输入及签名数、编码、保留方式与区块权重规则，区分新增量和总量、单节点和全网复制量。签名大小倍数不等于节点总成本倍数。若[区块权重上限](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki)固定且已成为约束，更高的单笔交易权重会减少可容纳数量，不能同时假定吞吐量不变和链数据无限扩张。验证、带宽、存储、钱包适配与迁移须分别测量。长期硬件进步可能抵消部分成本，但不能据此承诺美元预算、固定倍数或独立验证门槛不变；低端设备与受限网络仍须评估。参见[银行与 Bitcoin 抗量子成本研究](../research/post-quantum-costs-and-trust/README.zh-CN.md)，其中也区分密码学安全、所有权、去中心化与货币价值。

### S3. 候选修改位置

interpreter/verifier：激活门控与规范解析；sigcache：算法/参数/格式/摘要隔离；params/deployment/validation：区块、mempool、重组一致；policy、地址分类：正确部署后标准性；钱包、descriptor、PSBT：策略、独立种子、备份、费用与硬件兼容；单元/功能/fuzz：向量、畸形、上下文、激活、资源、钱包往返。均未实现。

### S4. 统一地址格式

[地址架构](address-architecture.zh-CN.md)：探索 bc1、BIP 173/350、版本化承诺；区分网络标识与内部算法，key_io/bech32/solver/descriptor/PSBT 为候选位置。地址语法不等于策略已激活；拟议活跃封装内未知算法拒绝，区别于 Bitcoin 既有预留升级机制。C++ bcdemo、Bech32m、SHA-256 为非 Bitcoin 演示；原记录六组地址、九组生命周期测试通过，不代表实际签名或主网。

## 3. M 路线：迁移、退役与恢复

保留无限共存和自愿迁移基线；可退役不等于必须退役。仅独立采纳限制后才讨论 H_enable、H_no_new_legacy、H_sunset（无具体高度）。先提供安全目的地及可用钱包/托管迁移工具，按 UTXO 类型和大小估计拥堵及费用，不以挖矿变更为前提。限制创建旧输出需明确共识，未来限制花费需覆盖所有脚本/公开密钥/Taproot/多签/替代分支；不得改历史。恢复需客观证明原所有权，旧签名被破不等于所有权；允许旧规则拒绝的花费通常硬分叉。禁止裁量转账或所有权 oracle。测试边界、重组、mempool、旧节点、历史回放、恢复失败。永久锁定与暂时限制不同，不重复计算丢失币；发行与可花费供给分离，价格非共识目标。

## 4. W 路线：多算法 PoW

### W1. 哈希切换不是一行改动

区块头哈希亦为区块 ID；需分离身份与证明、防止循环承诺，规定目标/难度/累计工作/历史/同步/模板及激活边界。均匀 256 位哈希期望 2^256/(T+1) 次，无法直接比较内存困难工作、能耗、租赁及经济安全。禁止动态美元价格 oracle；任何转换须确定且经攻击评估。

### W2. 架构候选

| 候选 | 规则与边界 |
|---|---|
| W0 | 现有 SHA-256d 基线 |
| W1 | 旧 SHA-256d AND 附加证明；可能限制型软分叉，但仍依赖 SHA-256d |
| W2 | 多批准工作规则任一满足；独立难度、链选择，通常硬分叉 |
| W3 | 窗口混合/限制工作家族；取决于精确规则，替换旧 PoW 通常硬分叉 |

附加证明不是可退役方案；研究非循环模板、头部客户端可用性。配额可能损害活性，回退可能引入弱路径；相同出块占比不等于相同安全，不能自动切换最赚钱算法。

### W3. 经济模型与验证

各家族诚实/恶意资源、租赁、能耗、硬件、延迟、切换、奖励、难度与重组；统一总出块节奏及每块一份既有高度补贴加手续费。对比 W0、关联故障和攻击。候选 Core 位置 primitives/block、pow、params、chain、blockstorage、headerssync、validation、miner、序列化、模板及矿池；需重索引、预同步 DoS、孤块、平局及历史链工作边界。不能仅因多算法增加补贴。

## 4A. A 路线：跨共识部署扩展性

[生命周期实验](../research/cpp/README.zh-CN.md) 仅假设调度、ID、门限、迁移、永久/暂时限制与高度发行；无实际签名、PoW、动态难度、链选择、序列化、UTXO、激活信号或 Core。区分签名退役造成条件存量缩减与 PoW 退役可能影响时间窗口发行流量；不得推导自动销毁或减半规则改变。演练 A→A+B→A+B+C→继续共存或独立批准退役 A；无安全证据不激活/退役。

[敏捷架构](agility.zh-CN.md)：活跃表由采纳规则和候选链决定，不是动态外部插件；ID 不可变，历史语义保留；拟议活跃策略封装的未知算法须拒绝，区别于既有预留升级机制；新接受旧拒绝 ID 是放宽规则，需预留独立升级点。BIP 9 信号不等于矿工单独授权。精确编码、资源、有效集合、重组、缓存、降级和迁移需形式化；替换 PoW 通常硬分叉。

### A0. C++ 与未来 Core 集成

原记录 Release/UBSan 九组通过，只证明玩具模型。候选：script/interpreter、sigcache（真实验证及缓存）；params/versionbits/validation（激活与重组）；pow/block/chain/validation（实际工作）；validation/钱包/功能测试（合法迁移与货币）。先规范、向量、regtest、资源分析、独立审查；C++17 是实验选择，未声称 Core 使用同标准或已出补丁。

### A1. 用户选择与互操作

[算法选择](algorithm-choice.zh-CN.md)：节点接受全部共识有效策略，钱包不能自行激活；独立钱包/硬件/只读/服务 descriptor 与签名数据往返、未知拒绝；签名危机合法旧授权迁移，测覆盖/费用/暴露；PoW 独立迁移测剩余算力、硬件、难度、累计工作、重组；继续引入新算法并可共存。均为验收目标非已完成测试。

## 5. 研究验收矩阵

S0 规范/威胁/共同依赖审查；S1 单家族 regtest、正反向量、跨平台、fuzz、资源和 mempool 一致；S2 多家族正确性、缺失/重复/错误密钥/上下文/未知 ID/弱路径；M0 真实 UTXO、费用、钱包及恢复/重组；W0 基线、多资源动态模拟、家族失效/集中/难度攻击；W1 实验网历史回放、同步、重索引、分区、链选择与矿机兼容；全部公开负面结果和独立审查。无供应变更、单方激活或价格触发。

首个里程碑为可审查签名格式实验，PoW 独立长期研究。实现、形式证明、性能、UTXO 数据和完整模拟待完成。具体源码、逐项测试及完整论证以 [英文原文](engineering.md) 为准。
