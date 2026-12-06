# v0.6 本地验证：分片刷新与公开承诺日志

[English](LONG_TERM_KEY_SECURITY_VALIDATION.md) · [简体中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-CN.md) · [繁體中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。

**2026-12-06。** Python 3.13.5、g++ 14.2.0、OpenSSL CLI 3.5.5、pkg-config 开发库 3.5.7。原记录为新编写文件本地运行，GitHub DNS 不可用，未完整检出。独立模型不是集成门限或分布式安全测试。

## 初始刷新与日志实验

在 MPC 目录运行刷新 Python/C++ 和 nonce 日志示例，命令及输出见下方原始记录。实际 secp256k1 点运算和新随机标量；五个周期三种双人组合公钥不变，15 次公钥检查、15 次混合 epoch 拒绝、5 次篡改拒绝（每语言）。Python 混合新旧公开分片及不同标签，C++ 拒绝不同标签；不是移动攻击者安全证明，初始实验未测刷新后签名。秘密同进程，可信初始化，无安全擦除保证；一次掩码在任意刷新观察下不安全。

SQLite 检查重复登记、错误 epoch、重复消耗、登记提交后子进程异常退出、恢复烧毁及重复拒绝；独立空库模拟旧状态仍接受旧 ID，说明纯本地持久化不防回滚。未测试物理断电、真实秘密 nonce、硬件防回滚、并发进程压力、集成签名或分布式认证。未声称新延迟、完整 PQ 门限、主动安全证明或主网部署。

## 新增实际签名与轮换测试

本地 PYTHONPATH 指向 SHA-256 匹配的 shared/cah2.py、shared/test_cah2.py；仓库脚本使用相对路径。两种语言均验证 BIP-340 向量 0，五个新周期各三种 2-of-3 组合实际生成签名，合计 30 份；30 次消息修改拒绝。Python 每次授权在部分签名前登记/消耗四个 nonce 点身份，用 x 坐标保守识别相反点复用，共 60 条记录。八线程独立 SQLite 连接竞争各仅一胜；初始集成出现跨线程连接错误，改为工作线程自有连接后重跑。两套新旧独立策略均验证真实三家族凭证，交叉承诺均拒绝；合成授权，非真实 UTXO 迁移；PQ 完整密钥，非 PQ 门限。C++ 未接持久化日志。

Mithril 上游因 DNS 失败未构建/测量；C++ 日志、断电防回滚、完整分布式主动协议、ML-DSA/SLH-DSA 门限和钱包仍待完成。复现封装已提供，原记录称组成命令本地运行，非完整检出。

## 原始命令、输出及 SHA-256（不翻译）

```text
python3 examples/refresh_model.py
    g++ -std=c++17 -O2 examples/refresh_model.cpp -o /tmp/cah-refresh $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh
    python3 examples/nonce_journal.py
    5 refresh epochs; 15 public-key checks; 15 mixed-epoch rejects; 5 tamper rejects PASS
    Persistent reserve/consume, cross-epoch duplicate, crash recovery burn PASS
    Rollback limitation reproduced: older state accepted old ID; independent anchor required
    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  examples/nonce_journal.py
    python3 examples/test_refresh_signing.py
    g++ -std=c++17 -O2 examples/test_refresh_signing.cpp -o /tmp/cah-refresh-sign $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh-sign
    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected; 60 individual nonce records consumed; reserve and consume races: 1/8 each PASS
    2 real three-family CAH2 witnesses verified; 2 cross-policy rejections PASS (PQ full keys; no real UTXO migration)
    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected PASS (no C++ durable journal)
    71de327d64257c1950313792d3e8af8c9181f20609cfb2890aac1378f0af006a  research/multi-algorithm-mpc/examples/test_refresh_signing.py
    83ae3d03bebe618f7749cd6802550f941f0f581343f78a2d7555f157e5f2cfd6  research/multi-algorithm-mpc/examples/test_refresh_signing.cpp
    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  research/multi-algorithm-mpc/examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  research/multi-algorithm-mpc/examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  research/multi-algorithm-mpc/examples/nonce_journal.py
    716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
    21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py
```

以上保留既有实验记录，并非本次翻译重新运行。详见 [英文完整记录](LONG_TERM_KEY_SECURITY_VALIDATION.md)；[安全设计](LONG_TERM_KEY_SECURITY.zh-CN.md)。
