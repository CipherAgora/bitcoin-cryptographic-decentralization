# 比特币现金（BCH）：密码学敏捷性工程案例

**CipherAgora · v0.14 · 独立案例研究**

[English](bch-case-study.md) · [简体中文](bch-case-study.zh-CN.md) · [繁體中文](bch-case-study.zh-TW.md) · [主文档](../README.zh-CN.md)

## 一、证据与成熟度（截至 2026 年 12 月 8 日）

| 机制 | 已报告或拟议能力 | 成熟度 |
|---|---|---|
| BCH 既有签名验证 | secp256k1 的 ECDSA 与 Schnorr | 主网既有规则，仍属于同一数学体系 |
| SPHINCS+ P2SH32 金库 | 12 月 4 日，mainnet_pat 报告在既有脚本规则下创建并花费 1,243 字节的合约。这是报告的合约大小，不是签名大小或交易总大小。[2] | 开发者报告的主网实验，非原生抗量子签名激活 |
| 脚本层混合变体 | 12 月 5–6 日，bitcoincashautist 发布 Schnorr + SPHINCS+ 变体及主网交易链接；讨论仍涉及合约与密钥派生的后续工作。[2] | 实验性脚本设计，本研究未确认独立审计 |
| CHIP-2026-06 | 共识定义的签名分派、独立与混合签名、复用 P2PKH。[1] | 草案及其链接的原型分支；这些来源未证明原生主网激活 |
| CHIP-2026-12 | 提前承诺与面向旧资产的挑战式恢复路径。[3] | 草案，拟议未来共识规则 |

本次更新重新核对了开发者的一手讨论。未独立重放链接中的交易、审计验证器实现、固定一份完整的当前规范版本或确认生产钱包覆盖。早先二手报道的交易大小和手续费不作为已验证的性能基准。不宣称已确定激活日期或生产就绪。脚本层主网实验报告不证明独立的原生分派或恢复提案已经激活。实验性合约不构成资金托管建议。

## 二、通用签名分派与地址互操作

CHIP-2026-06 的重点是可扩展验证接口，而非永久选定某种抗量子算法。编码公钥首字节标识获共识批准的算法，节点确定性地调用对应验证器。草案考虑 secp256k1、基于哈希的 SLH-DSA（SPHINCS+ 系列）及基于格的 Falcon/FN-DSA，倾向优先评估 SPHINCS+ 与混合授权。组合授权要求两个组成签名均通过验证，可以复用普通 P2PKH 输出语法和 HASH160 承诺。[1]

本研究的理解：统一地址格式不意味着不同公钥使用同一个地址，也不意味着旧钱包自动兼容。新算法标识、准确参数、规范编码、交易绑定、验证资源限制与激活规则均须由共识定义。共享承诺与摘要函数仍属于共同依赖；160 位地址承诺需要独立的抗量子安全评估。原生分派不是任意动态安装密码学验证代码。SPHINCS+ 或 Falcon 等家族名称本身不能证明符合某个准确的标准参数集或编码。

## 三、危机之前准备迁移

CHIP-2026-12 提议提前发布经签名认证的链上承诺，在密码学失效后通过挑战机制优先考虑更早的有效承诺。该机制与算法注册机制结合，旨在应对量子突破以及未来抗量子算法本身失效的情况。[3]

本研究的理解：提前记录并认证的迁移目标或恢复承诺，可以降低算法失效后的抢先争夺风险。但恢复需要获采用的共识规则、可靠的原所有权与目标绑定、防重放、防抢跑、拒绝服务及重组防护和合理的挑战期。承诺时间早本身不证明所有权，市场信号亦然。未准备适当承诺的资产并非自动可恢复，应区别继续保留、合法迁移、临时限制与可选退役。

## 四、对密码学去中心化的启发

- **节点：** 同一套共识有效性规则，确定性验证所有获批准的算法。
- **用户：** 自由选择已激活的签名策略，包括独立审查的混合策略；不强制替换仍有效的算法。
- **市场：** 促进开放实验、独立审查和跨链相互学习；费用、使用率与流行程度是研究信号，不是安全证明。
- **协议：** 将新增算法、钱包兼容、既有资产迁移和可选退役分开设计；提前准备可用替代方案。

脚本验证与原生注册机制互补而非等价，可扩展虚拟机也是值得研究的架构。资源计价、抗拒绝服务限制、规范编码、共同依赖、密钥管理、签名设备和钱包支持、可复现的跨实现测试共同决定用户是否拥有实际的选择自由。AND 混合授权要求各组成签名均可用，OR 授权则可能受最弱路径影响。

BCH 两项提案涉及签名及资产迁移，不涉及多种挖矿算法。这些进展不证明任何一种货币必然获胜，也不证明椭圆曲线密码学已破解。它们是独立研究先例，而非对本项目的背书或研究优先权主张。

## 五、对 Bitcoin 的专项研究问题

针对 Bitcoin，研究经共识激活的验证器注册机制或版本化见证/脚本扩展，以及兼容性与历史验证测试。BCH 的 P2SH32 执行环境、资源限制、P2PKH 行为与硬分叉政策并不等于 Bitcoin，不能将 BCH 脚本直接复制到 BTC。评估 Bitcoin 的见证和脚本限制、激活语义、签名缓存域分离、PSBT 与描述符、已注资输出的所有权保护迁移。保留独立的多挖矿算法研究方向。本案例不意味着 Bitcoin 已实现或部署相关功能。

## 参考资料

1. [CHIP-2026-06: Post-Quantum and Hybrid Signatures — developer discussion](https://bitcoincashresearch.org/t/chip-2026-06-post-quantum-and-hybrid-signatures/1864), with links to the [draft repository](https://gitlab.com/mainnet-pat/chip-2026-06-generic-sigs) and [BCHN prototype branch](https://gitlab.com/mainnet-pat/bitcoin-cash-node/-/tree/generic_sig).
2. [December 4–6, 2026: developer reports of SPHINCS+ and hybrid script-level mainnet experiments](https://bitcoincashresearch.org/t/postquantum-vault-based-on-sphincs-possible-right-now/2735).
3. [CHIP-2026-12: Quantum-Resistant Bitcoin Cash — developer discussion](https://bitcoincashresearch.org/t/chip-2026-12-quantum-resistant-bitcoin-cash-a-challenge-based-transition-protocol/2732), with the linked [draft repository](https://gitlab.com/0353F40E/pqcm).
