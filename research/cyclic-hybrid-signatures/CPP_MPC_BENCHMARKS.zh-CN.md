# C++ 与 MPC——实现及性能测试补充

[English](CPP_MPC_BENCHMARKS.md) · [简体中文](CPP_MPC_BENCHMARKS.zh-CN.md) · [繁體中文](CPP_MPC_BENCHMARKS.zh-TW.md) · [可行性报告](FEASIBILITY.zh-CN.md)

**2026-12-06｜仅供研究｜以英文版为准。** 本文沿用 v0.2 的两种架构，均未部署至比特币共识。C++ 代码是研究原型，不是生产钱包或完整分布式 MPC 系统。

> **历史测量范围：** 以下结果及记录中的哈希对应 2026-12-06 实测版本。[历史架构页](README.zh-CN.md)说明了所链接示例的后续加固；这些修订尚未重新测量耗时。这里是本地密码学测量，不是手机、完整 TLS 连接、Bitcoin 节点或网络 MPC 的测量，不能据此推导硬件成本倍数。2026-12-08 文档审查保留原记录，未新增性能实测结果。

## 1. C++ 原生实测

Intel Xeon Platinum 8573C（5 个可见 CPU）、g++ 14.2.0、C++17 -O3、OpenSSL 运行时 3.5.5。每种配置运行 11 次，取墙钟时间中位数，不含临时密钥生成。参见[源码](examples/bitcoin_hybrid_signature_demo.cpp)和[原始输出](benchmarks/2026-12-06-cpp-mpc.txt)。该历史运行替代了当时受测版本此前讨论中的 C++ 数值；不同运行会有波动。

| 组件 | 签名（ms） | 验证（ms） | 签名字节数 |
| --- | ---: | ---: | ---: |
| 本地 Schnorr | 0.391 | 0.793 | 64 |
| 2-of-3 Schnorr 本地会话 | 5.235 | 0.760 | 64 |
| 本地 ML-DSA-65 | 0.635 | 0.200 | 3,309 |
| 本地 SLH-DSA-SHA2-128f | 17.626 | 1.079 | 17,088 |
| 本地 SLH-DSA-SHA2-128s | 365.322 | 0.471 | 7,856 |

| 配置 | 签名（ms） | 验证（ms） | 签名总字节数 |
| --- | ---: | ---: | ---: |
| 链式 / 128f | 18.935 | 2.154 | 20,461 |
| 链式 / 128s | 367.655 | 1.682 | 11,229 |
| 门限 Schnorr 联合原型 / 128f | 22.743 | 2.198 | 20,461 |
| 门限 Schnorr 联合原型 / 128s | 388.450 | 1.626 | 11,229 |

链式每个算法只签名一次，验证全部三种签名。联合模式并行运行三个本地任务；仅 Schnorr 采用 2-of-3 分片计算，其余两种使用本地完整密钥。耗时不含网络 MPC 通信、分布式密钥生成、预计算、人工授权、比特币序列化、节点共识验证或确认时间。大小为组件签名总和，并非完整见证或交易 vbytes。示例 ML-DSA-65 与 SLH-DSA-128 的 NIST 安全类别不同，不构成参数推荐。

与此前 Python 链式实测（128f 签名/验证 90.86 / 32.95 ms；128s 为 443.70 / 29.82 ms）相比，C++ 分别约提速 4.80 / 15.30 倍及 1.21 / 17.73 倍。Python 已经调用原生 OpenSSL 抗量子算法；C++ 主要减少子进程、文件读写和 Python 曲线运算开销。C++ Schnorr 使用 OpenSSL EC 运算，尚非优化的 libsecp256k1 实现。

## 2. MPC 相关测试的真实范围

2-of-3 Schnorr 实验使用可信初始化方的 Shamir 分片、每参与者两份新鲜 nonce 承诺、交易消息/参与者/记录绑定、拉格朗日系数、BIP-340 公钥和 nonce 奇偶调整、部分签名校验及最终 BIP-340 兼容验证。签名计算合并部分签名标量，不重建完整私钥标量。但初始化方曾持有完整密钥，所有分片与模拟参与方都处于同一进程，未实现物理隔离。这是 FROST 思路的教学算术原型，不是 RFC 9591 的网络协议、经审计的 BIP-340 门限实现、抗恶意参与方实现或分布式密钥生成。

通过测试：BIP-340 验证向量 0；三种双人组合（1,2）、（1,3）、（2,3）；拒绝单参与者请求及篡改消息。四种混合配置均验证正常签名并拒绝篡改交易、篡改组件、缺失组件、顺序错误及错误策略承诺。功能测试不是安全性证明。门限耗时包括本地部分校验与最终自检，普通签名耗时不含该自检。

真正三算法 MPC 必须将两个完整 PQ 密钥后端替换为门限协议，隔离参与方、认证会话、防 nonce 复用和回滚、处理安全中止与恶意参与方，并在共识中继续验证全部签名。22.743 / 388.450 ms **不是完整三算法 MPC 实测**。

## 3. 外部抗量子 MPC 研究

| 研究 | 报告结果 | 边界 |
| --- | --- | --- |
| Mithril 门限 ML-DSA | 本地低于 20 ms，全球广域网低于 1 s | NIST 研讨会报告，非本仓库实测 |
| Quorus 门限 ML-DSA | 兼容 FIPS 204 验证；高效协议报告每方每在线拒绝采样轮约 150 KB | 非集成钱包 |
| SPHINCS 类 2-of-3 MPC | 92.2 / 134.8 s | Project Eleven 两种参数 |
| SPHINCS-G 2-of-3 MPC | 0.53 / 0.81 s | 64 个预计算槽位、有限签名预算的特化算法，非标准 SLH-DSA |

SPHINCS-G 的公开测试同时报告密钥生成 177.5 s，单槽准备 36.5 / 74.3 s，密钥生成及 64 槽预计算 44.5 / 84.8 分钟，后一阶段每方通信量 305 / 620 GB。三台服务器间延迟约 1 ms。不能只看快速在线签名而忽略离线计算及带宽。

已找到支持 ML-DSA-44/65/87 的 Mithril 上游代码。[复现脚本](examples/run_threshold_mldsa_upstream.sh) 固定上游提交，执行测试及 2-of-3 ML-DSA-65 基准。已检查固定版本 CLI 参数格式，但本环境无法解析 GitHub 域名下载项目或获取依赖，**尚未运行**。请在隔离的联网研究环境审查上游代码及依赖后再执行；未复制第三方源码，也未完成混合后端集成。

此前的双算法门限 0.1–2 s、采用高效且经审查的哈希变体的三算法门限 1–5 s、常规高成本哈希 MPC 可能超过一分钟，均为条件性工程场景，不是完整系统实测或保证。标准 SLH-DSA 门限仍未在本地实测。

## 4. 复现

在本目录，使用 C++17、OpenSSL 3.5+ 开发头文件及支持两种 PQ 算法的运行时：

    g++ -std=c++17 -O3 -pthread examples/bitcoin_hybrid_signature_demo.cpp -o /tmp/hybrid-demo $(pkg-config --cflags --libs openssl)
    /tmp/hybrid-demo 11

在隔离联网机器（Go 和 make）上可独立尝试：

    sh examples/run_threshold_mldsa_upstream.sh

下一步测量真实三方会话、密钥生成、在线/离线通信量与延迟、失败恢复、完整见证大小及共识验证；分别评估门限 ML-DSA 与哈希后端，再整合共享策略。本测试不代表安全性证明或主网可用。

## 参考资料

- [BIP-340](https://bips.dev/340/) and [RFC 9591 (FROST)](https://www.rfc-editor.org/rfc/rfc9591.html)
- [FIPS 204 (ML-DSA)](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 (SLH-DSA)](https://csrc.nist.gov/pubs/fips/205/final)
- [Mithril — NIST MPTS 2026](https://csrc.nist.gov/Events/2026/mpts2026)
- [Threshold ML-DSA source, pinned upstream revision](https://github.com/Threshold-ML-DSA/Threshold-ML-DSA/tree/4b73be5fe54dd9e48f0339604e26cd9a60006523)
- [Quorus — USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
- [Project Eleven — SPHINCS-like and SPHINCS-G benchmarks](https://research.projecteleven.com/articles/sphincs-g-benchmarks)
