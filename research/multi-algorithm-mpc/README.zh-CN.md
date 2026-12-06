# 多算法 MPC：异构门限联合授权

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [普通签名研究](../multi-algorithm-signatures/README.zh-CN.md)

**v0.3 独立研究草案，英文为主。** 分散私钥控制权与密码学安全假设。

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

## 运行

```sh
python3 examples/mpc_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/mpc_signature.cpp -o /tmp/mpc_signature $(pkg-config --cflags --libs openssl)
/tmp/mpc_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 和 C++17。修订版未完成端到端重跑；两种语言演示编码尚不互通。非 Bitcoin 真实交易，不得用于真实资产。详见[英文版](README.md)。
