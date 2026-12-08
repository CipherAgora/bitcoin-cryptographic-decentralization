# 多算法 MPC：异构门限联合授权

**v0.7 — [长期密钥与链上兼容性](CUSTODY_AND_COMPATIBILITY.zh-CN.md)：** 异构多签与每家族 MPC、按风险可选刷新轮换、链下兼容边界、普通签名 nonce 和紧凑扩容。不强制定期刷新，不自动降级。

**新增实测：** Python/C++ 共 30 份刷新后真实 Schnorr 签名、30 次错误消息拒绝，Python 60 条 nonce 记录、8 路竞争各单一成功；两份独立三算法 CAH2 策略凭证验证通过并拒绝交叉承诺。PQ 仍非门限。[测试记录](LONG_TERM_KEY_SECURITY_VALIDATION.md)。

**v0.6 — MPC 长期密钥安全：** [方案与可行性研究](LONG_TERM_KEY_SECURITY.zh-CN.md) · [本地测试](LONG_TERM_KEY_SECURITY_VALIDATION.md)。独立密钥、一次性会话、持久化 nonce、分片刷新与合法密钥轮换；Python/C++ 刷新数学及 Python 日志模型本地通过，未完成真正主动安全或分布式抗量子门限。

**v0.5 CAH2：** [可选择算法与有界验证](../CAH2_SPEC.zh-CN.md) · [本地测试](../CAH2_VALIDATION.md) · [Python](examples/cah2_demo.py) · [C++](examples/cah2_demo.cpp)。保留 CAH1；资金锁定前承诺两种或三种不同家族。真实双 PQ 签名共享核心的跨语言测试通过，仓库适配器整套运行尚未核实。MPC 会话与 PQ 门限限制详见规范。

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [普通签名研究](../multi-algorithm-signatures/README.zh-CN.md)

**语言范围：** 本页为简体中文浓缩导读，并非逐段完整译本。完整技术细节、安全前提及测试限制以[英文版](README.md)为准。

**v0.4 独立研究草案，英文为主。** 分散私钥控制权与密码学安全假设。

每个家族独立使用门限密钥，三个参与者持有 A1/B1/C1、A2/B2/C2、A3/B3/C3。示例各家族 2-of-3，分别产生一个标准签名，最终拼接，链上全部验证。不能跨数学结构相加分片，不能用普通 64 字节 Schnorr 签名代表抗量子授权。参与者需独立确认交易，绑定身份、密钥、会话、nonce 承诺与策略。

| 后端 | Python 与 C++ |
| --- | --- |
| Schnorr 2-of-3 | 同进程真实分片运算 |
| ML-DSA-65 | 完整本地密钥 |
| SLH-DSA | 完整本地密钥 |
| 三算法分布式 MPC | 未实现 |
| 跨算法原生压缩 | 未实现 |

Schnorr 示例采用可信发牌者 Shamir 分片、双 nonce 承诺、Lagrange 权重、奇偶校正及部分/最终验证；代码包含三个双人组合及单人拒绝测试。非正式 FROST、DKG、恶意安全或分布式实现。严格校验算法类型、参数、长度、策略、交易及全部签名，新增冒充和额外签名拒绝测试。

旧 C++ 部分门限 128f 签名/验证 22.743/2.198 ms，128s 388.450/1.626 ms，非完整网络 MPC。上游 ML-DSA 门限脚本未运行或集成；SLH-DSA 门限仍需研究。下一步：接入审查过的后端、DKG、认证通信、防 nonce 重用/回滚、分片刷新恢复、恶意参与者安全及实际网络性能测试。任一家族失去门限会阻止花费。聚合证明会新增安全依赖，尚未证明能压缩签名。

## v0.4 优化：统一链上验证

普通签名和 MPC 共享 [CAH1 研究格式](../HYBRID_WIRE.md)，链上无须区分私钥是否由 MPC 控制。并行为基线，链式使用固定长度 SHA-512 摘要，每个待签消息 91 字节，避免逐层累积原始消息。固定公钥槽位、严格签名长度、策略承诺及有界解析；快速/小体积完整示例载荷 22,483/13,251 字节，不含实际 BTC 编码开销，减少约 41.1%，不减少必需算法。SHA-512 是共同安全依赖。Python/C++ 目标统一格式，附公共测试凭证导出/导入和[跨语言测试脚本](../test_hybrid_wire.sh)。本地已验证 PQ 原语与摘要测试向量，尚未完整重跑仓库四份修订代码。v0.3 输出不兼容 CAH1，真实共识升级与迁移仍须独立研究。

Schnorr 示例还在可信初始化时缓存公开验证分片及固定子集的 Lagrange 权重。每次签名仍使用全新 nonce、绑定会话、部分及最终验证。各家族并行执行，预处理、流量、DKG、认证和防回滚的一次性状态须单独测试；两个 PQ 后端仍为本地完整密钥，并非完整分布式 MPC。链上不能从标准签名判断是否使用 MPC。


**独立交叉验证：** 本地另行重建 Python/C++ 测试工具，两种语言各生成六份真实 CAH1 凭证，覆盖并行、链式、本地门限 Schnorr 和两种 SLH 参数，跨语言共 12 份通过，并拒绝六类篡改。这是格式及算法逻辑的独立测试，不是仓库四份完整程序的直接运行。见[测试记录](../CAH1_VALIDATION.md)。


## 运行

```sh
python3 examples/mpc_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/mpc_signature.cpp -o /tmp/mpc_signature $(pkg-config --cflags --libs openssl)
/tmp/mpc_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 和 C++17。修订版未完成端到端重跑；两种语言均以 CAH1 为目标，互通测试尚未完整运行。非 Bitcoin 真实交易，不得用于真实资产。详见[英文版](README.md)。
