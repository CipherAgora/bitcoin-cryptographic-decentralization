# 多算法签名：并行复合与单次链式签名

**v0.7 — 紧凑签名与长期密钥：** [紧凑签名](COMPACT_SIGNATURES.zh-CN.md) · [普通签名 nonce 安全](NONCE_SECURITY.zh-CN.md) · [扩容及矿机](../post-quantum-scaling/README.zh-CN.md)。研究设计，未新增签名算法或生产 nonce 实现。

**v0.5 CAH2：** [可选择算法与有界验证](../CAH2_SPEC.zh-CN.md) · [本地测试](../CAH2_VALIDATION.md) · [Python](examples/cah2_demo.py) · [C++](examples/cah2_demo.cpp)。保留 CAH1；资金锁定前承诺两种或三种不同家族。真实双 PQ 签名共享核心的跨语言测试通过，仓库适配器整套运行尚未核实。MPC 会话与 PQ 门限限制详见规范。

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC 研究](../multi-algorithm-mpc/README.zh-CN.md)

**v0.4 独立研究草案，英文为主，非正式 BIP 或主网实现。**

一个 UTXO 承诺完整授权策略，包括网络、版本、算法 ID、参数、公钥、顺序及全部通过规则。示例：Schnorr/secp256k1、ML-DSA-65、SLH-DSA-128f/128s，各自独立密钥，每种算法只签一次。

- 并行：每种算法签署绑定交易、完整策略与槽位的消息，合并后全部验证。
- 链式：A 签交易和策略，B 再绑定 A 的签名，C 再绑定前两项。A→B→C，不回到 A；不是加密私钥或公钥派生。

节点必须从被花费输出取得预期策略承诺，从实际交易及 prevout 构造消息，验证每个签名，拒绝弱算法旁路。至少一个必需家族仍不可伪造、密钥未泄露且共享绑定与验证安全时，破解其他算法不足以授权新交易。安全位数不相加；链式并不自动优于并行。共同依赖与丢失必需密钥仍有风险。

修复：严格算法白名单、实际公钥 DER OID 与长度、签名长度、错误策略、交易篡改、额外/缺失/重排签名及算法冒充的负向测试。历史 C++ 链式 128f 签名/验证 18.935/2.154 ms，128s 367.655/1.682 ms；签名共 20,461/11,229 字节，不含公钥和编码。旧结果非修订版实测。

下一步：统一编码、共识激活、520 字节限制、费用/区块容量、正式证明、恢复迁移与独立审计。真正跨算法压缩未实现。

## v0.4 优化：统一链上验证

普通签名和 MPC 共享 [CAH1 研究格式](../HYBRID_WIRE.md)，链上无须区分私钥是否由 MPC 控制。并行为基线，链式使用固定长度 SHA-512 摘要，每个待签消息 91 字节，避免逐层累积原始消息。固定公钥槽位、严格签名长度、策略承诺及有界解析；快速/小体积完整示例载荷 22,483/13,251 字节，不含实际 BTC 编码开销，减少约 41.1%，不减少必需算法。SHA-512 是共同安全依赖。Python/C++ 目标统一格式，附公共测试凭证导出/导入和[跨语言测试脚本](../test_hybrid_wire.sh)。本地已验证 PQ 原语与摘要测试向量，尚未完整重跑仓库四份修订代码。v0.3 输出不兼容 CAH1，真实共识升级与迁移仍须独立研究。


**独立交叉验证：** 本地另行重建 Python/C++ 测试工具，两种语言各生成六份真实 CAH1 凭证，覆盖并行、链式、本地门限 Schnorr 和两种 SLH 参数，跨语言共 12 份通过，并拒绝六类篡改。这是格式及算法逻辑的独立测试，不是仓库四份完整程序的直接运行。见[测试记录](../CAH1_VALIDATION.md)。


## 运行

```sh
python3 examples/multi_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/multi_signature.cpp -o /tmp/multi_signature $(pkg-config --cflags --libs openssl)
/tmp/multi_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 和 C++17。修订版未完成端到端重跑；两种语言均以 CAH1 为目标，互通测试尚未完整运行。非 Bitcoin 真实交易，不得用于真实资产。详见[英文版](README.md)。
