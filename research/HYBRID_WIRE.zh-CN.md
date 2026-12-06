# CAH1：共享混合授权研究线格式（v0.4）

[English](HYBRID_WIRE.md) · [简体中文](HYBRID_WIRE.zh-CN.md) · [繁體中文](HYBRID_WIRE.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。

**仅供研究；非 BIP、共识见证程序、安全证明或生产钱包。** 独立签名与门限签名使用相同链上授权语义；不承诺 MPC 标志，因为公开验证无法证明密钥托管拓扑。

## 紧凑规范格式

字节为字面值；所有帧整数为无符号大端。固定策略 P：

| 字段 | 字节 |
|---|---:|
| ASCII CAH1 magic/版本 | 4 |
| 模式：0 并行、1 链式 | 1 |
| 参数：0 ML-DSA-65 + SLH-SHA2-128f；1 ML-DSA-65 + SLH-SHA2-128s | 1 |
| BIP-340 x-only 公钥 | 32 |
| ML-DSA-65 原始公钥 | 1952 |
| SLH-DSA 原始公钥 | 32 |

P 长 2022 B；C = SHA-256(P)，未来由实际被花费输出独立取得。OpenSSL 本地接口使用精确 DER SPKI；线格式使用原始密钥，重建对应 OID 及不含参数的 DER 前缀。仅两个固定参数配置，未来增加需共识审核和新标识，不允许动态替换或可选组件。

W = P || Schnorr64 || ML-DSA3309 || SLH-DSA17088（0）或 SLH-DSA7856（1），精确 22483/13251 B。拒绝尾随、重复、无效版本/模式/参数、错误编码、错误承诺或任一签名不通过。先检查长度（演示交易上下文 ≤1 MiB、见证 ≤22483 B），后昂贵验证。权威承诺来自外部 UTXO，不能信任见证自行声明。

## 固定长度签名上下文

E(fields) 为每字段拼接 u32be(length(field)) || field。M 为独立构造的授权上下文；演示用合成字节。真实 Bitcoin 需绑定网络、prevouts、金额、脚本、输入索引、目的地、版本、sequence、locktime，不签见证自身。

```text
D0 = SHA-512(E("CAH1/context", P, M)).
For slot i=0,1,2, Mi = E("CAH1/component", one-byte i, Di) (91 bytes).
For parallel, Di = D0 throughout. For cascade, D(i+1) = SHA-512(E("CAH1/step", Di, one-byte i, Si)). Do not execute the unused last step.
```

每组件 Mi 长 91 B；并行共用 D0，链式前一签名进入下一摘要；最后未用步不执行。BIP-340 用标记 SHA-256 "BTC-hybrid-demo/BIP340" 处理 Mi，PQ 以 Mi 调纯标准签名 API（非 HashML-DSA/HashSLH-DSA）。每算法每次授权签一次。固定摘要降低复制成本，不压缩签名。SHA-512 和 SHA-256 是共同安全依赖，不可相加安全位数；分析量子碰撞/第二原像、密钥生成、实现和降级路径。改变承诺需合法迁移。并行为基线，链式绑定前签名，但未证明更安全。

## 已知答案向量（仅结构）

mode=1，profile=1，生成元 x-only 公钥，PQ 虚拟密钥为 1952 和 32 个零字节，M=ASCII wire-kat；不是有效密码学授权。原始向量：

- P length 2022; commitment: 53e5745c68f8ba32434b102fc1efd2f2c54b7af318039b2a8e22ba74271c6feb
- D0: ae786159c9a69693dd4f6a349a66876bc50e7d2244d9861afabbb041451eb3fc00731e3a69e4f981732f423eb26310e4d17b18afafafc2e430d644884521a826
- M0 length 91.
- D1 with S0=64 zero bytes: 19a5588dae15bb03bf843b1364bcb04afebe231a11b9cd0e83ea381b4c372e7afcedf16ee1bfac02d0054a89fde00caa4f8690a41707a118bbb8eec34c8b710d
- Profile 1 W length 13251.

本地 Python/OpenSSL 3.5.5 验证摘要与真实 PQ 签名长度 3309/17088/7856；非仓库四适配器实测。独立 Python/C++ 框架跨验 12 份凭证（各六），测试三种双人门限组合，拒绝单人及截断/尾随/模式/头部/上下文/承诺异常。详见 [独立记录](CAH1_VALIDATION.zh-CN.md)；示例提供向量和公开凭证导入/导出。

## Bitcoin 成本（假设、未部署）

| 参数 | 签名 B | 策略 B | 完整 B | 仅见证 vB（假设 1 WU/B） |
|---|---:|---:|---:|---:|
| 快速 | 20461 | 2022 | 22483 | 5621 |
| 小体积 | 11229 | 2022 | 13251 | 3313 |

小体积减少完整格式约 41.1%、签名约 45.1%。两个哈希参数均类别 1，操作性能及安全余量不同；不含真实交易、帧、脚本/承诺、其他输入等。10 sat/vB 的仅见证示例 56210/33130 sat，不是实际报价。原生格式须共识激活、确定性资源计量、无效输入成本边界、处理 520 B 栈项；禁止未知密钥/OP_SUCCESS 或弱 key path 绕过。评估公钥重复揭示、UTXO、吞吐及 DoS；不能为节省字节减少必需算法。跨家族证明聚合仍待研究。

## 互操作测试计划

研究目录执行 `sh test_hybrid_wire.sh`（Python 3.9+、C++17、OpenSSL 3.5+ 含头文件及 PQ provider）。构建两 C++ 示例，双语言生成公开凭证，两验证器验证有效凭证并拒绝错误上下文、承诺、格式。不导出私钥；MPC 和普通并行共用语义，链式承诺不同。未声称仓库完整运行。

## MPC 特定优化

缓存公开验证分片及固定 2-of-3 插值权重；不重构秘密、不复用 nonce、不预签交易。每会话重算承诺、绑定因子、挑战、部分签名及最终验证。分布式公开分片须经认证 VSS/DKG；权重公开。并行家族降低依赖延迟，本地时间不代表 WAN。真实实现需独立批准交易与会话、恶意安全、持久化单次 nonce、中止/回滚、刷新、备份、通信及单独审查的 PQ 门限后端。预处理需测内存、流量、有效期和防复用。SLH-DSA 标准门限及 ML-DSA 集成未实现；单独 Schnorr 不是 PQ 混合见证。
