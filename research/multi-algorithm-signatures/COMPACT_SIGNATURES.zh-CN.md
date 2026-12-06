# 紧凑型多算法签名与 MPC

[English](COMPACT_SIGNATURES.md) · [简体中文](COMPACT_SIGNATURES.zh-CN.md) · [繁體中文](COMPACT_SIGNATURES.zh-TW.md)

v0.7 研究路线，不改变 CAH2 注册表。以完整公钥、签名、协议头大小为准，而非只计算签名。

| 算法 | 公钥 B | 签名 B |
| --- | ---: | ---: |
| Schnorr | 32 | 64 |
| ML-DSA-44 | 1312 | 2420 |
| ML-DSA-65 | 1952 | 3309 |
| Falcon-512（padded 假设） | 897 | 666 |
| SLH-DSA-128s | 32 | 7856 |
| SLH-DSA-128f | 32 | 17088 |

ML-DSA-44 与 Falcon 未接入 CAH2；FIPS 206 尚在开发，Falcon 不同编码长度不同，不能把 666 B 视为通用上限。ML-DSA 与 Falcon 都属格密码学，不能自动视为完全独立家族。关注 NIST 2026-05-14 第三轮候选 FAEST、HAWK、MAYO、MQOM、QR-UOV、SDitH、SNOVA、SQIsign、UOV，均需审查成熟度与安全性，不代表已经标准化。

研究方向：小参数和紧凑家族（安全等级变化需明确）；严格编码；跨输入摊销、认证公钥引用；安全原生聚合；抗量子证明聚合。批量验证减少计算不等于压缩字节。证明系统新增共同安全假设，须绑定全部策略、公钥、交易，并核算证明大小、验证/生成成本及 DoS。公钥哈希承诺不会自动消除花费时公钥数据。不能用普通 Schnorr 聚合代表抗量子联合安全。

双算法 1–3 KB、三算法 2–5 KB 是中期目标；维持 400 万 WU 下 3,000 笔简化交易，完整凭证目标约 750–779 B。尚未实现。Schnorr + Falcon 假设凭证 1667 B，仅有一个抗量子家族；三算法含 Falcon 与 SLH-DSA-128s 为 9556 B；CAH2 双 PQ 为 13157 B。不可把减少算法视为等价安全压缩。门限签名若与标准签名相同，增大门限不会增加该家族的链上大小，但增加链下成本。

[扩容模型](../post-quantum-scaling/README.zh-CN.md)；[英文详情与参考文献](COMPACT_SIGNATURES.md)。本次没有新增算法实现或性能实测。
