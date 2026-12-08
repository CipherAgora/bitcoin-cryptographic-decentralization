# 普通多算法签名：Nonce 与长期密钥安全

[English](NONCE_SECURITY.md) · [繁體中文](NONCE_SECURITY.zh-TW.md)

**语言范围：** 本页为简体中文浓缩导读，并非逐段完整译本。完整技术细节、安全前提及测试限制以[英文版](NONCE_SECURITY.md)为准。

v0.7，研究设计。普通 ECDSA/Schnorr 同密钥不同消息重复有效 nonce 或部分泄露可能导致私钥泄露。BIP-340 合成 nonce 绑定私钥、公钥、消息和辅助随机数；外部辅助输入相同不等于有效 nonce 相同。推荐使用标准确定性/增强随机化签名、审查过的恒定时间库，各家族独立密钥、独立随机数源；不跨算法共享秘密，不将单签 nonce 派生移植至 MPC。ML-DSA、SLH-DSA 需依各自 FIPS 标准防范采样、侧信道和故障问题。

允许长期稳定密钥；按风险迁移，旧 UTXO 必须合法迁移才受新密钥保护。计划优化普通 C++ Schnorr 随机标量实现，加入标准向量、恒定辅助输入、随机数故障、错误签名与中止测试；本次尚未修改签名代码或执行这些测试。

[完整英文方案](NONCE_SECURITY.md) · [MPC 与链上兼容性](../multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.zh-CN.md)。
