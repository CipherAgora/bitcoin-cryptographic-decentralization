# 多算法签名：并行复合与单次链式签名

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC 研究](../multi-algorithm-mpc/README.zh-CN.md)

**v0.3 独立研究草案，英文为主，非正式 BIP 或主网实现。**

一个 UTXO 承诺完整授权策略，包括网络、版本、算法 ID、参数、公钥、顺序及全部通过规则。示例：Schnorr/secp256k1、ML-DSA-65、SLH-DSA-128f/128s，各自独立密钥，每种算法只签一次。

- 并行：每种算法签署绑定交易、完整策略与槽位的消息，合并后全部验证。
- 链式：A 签交易和策略，B 再绑定 A 的签名，C 再绑定前两项。A→B→C，不回到 A；不是加密私钥或公钥派生。

节点必须从被花费输出取得预期策略承诺，从实际交易及 prevout 构造消息，验证每个签名，拒绝弱算法旁路。至少一个必需家族仍不可伪造、密钥未泄露且共享绑定与验证安全时，破解其他算法不足以授权新交易。安全位数不相加；链式并不自动优于并行。共同依赖与丢失必需密钥仍有风险。

修复：严格算法白名单、实际公钥 DER OID 与长度、签名长度、错误策略、交易篡改、额外/缺失/重排签名及算法冒充的负向测试。历史 C++ 链式 128f 签名/验证 18.935/2.154 ms，128s 367.655/1.682 ms；签名共 20,461/11,229 字节，不含公钥和编码。旧结果非修订版实测。

下一步：统一编码、共识激活、520 字节限制、费用/区块容量、正式证明、恢复迁移与独立审计。真正跨算法压缩未实现。

## 运行

```sh
python3 examples/multi_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/multi_signature.cpp -o /tmp/multi_signature $(pkg-config --cflags --libs openssl)
/tmp/multi_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 和 C++17。修订版未完成端到端重跑；两种语言演示编码尚不互通。非 Bitcoin 真实交易，不得用于真实资产。详见[英文版](README.md)。
