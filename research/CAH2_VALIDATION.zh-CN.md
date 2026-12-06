# CAH2 本地验证 — v0.5

[English](CAH2_VALIDATION.md) · [简体中文](CAH2_VALIDATION.zh-CN.md) · [繁體中文](CAH2_VALIDATION.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。

环境：本地 Python、OpenSSL 3.5.5 CLI（pkg-config 开发库 3.5.7）、g++ 14.2.0、C++17 -O2。执行容器无法解析 GitHub DNS。共享编解码器、C++ 凭证生成器/验证器、Python 驱动及本地会话门控模块在本地编写和运行；发布前核对精确源码 SHA-256。未运行原仓库完整检出。

命令：`python3 shared/test_cah2.py`（上传前本地源码）。

| 检查 | 结果 |
|---|---|
| 真实 ML-DSA-65 + SLH-DSA-128s/f，并行或逆序链式 | 8 个有效凭证，两种语言均验证 |
| 截断/尾随、模式/magic/上下文/承诺/ID/签名变化 | 64 个变异案例，两种验证器均拒绝（128 次拒绝检查） |
| 错误长度/承诺不得调用 Python 密码学回调 | 16 项通过 |
| 模拟一个必需家族失效，另一家族真实验证 | 16 项 Python 检查通过 |
| 无效注册表选择 | 5 项 Python 拒绝 |
| 本地会话门控 | Python 拒绝错误消息、重复槽位、中止后请求；C++ 拒绝重复槽位、中止后请求 |

原始运行输出及源码 SHA-256（保持英文原样）：

```
py 3-0 13157 bytes PASS
py 3-1 13157 bytes PASS
py 4-0 22389 bytes PASS
py 4-1 22389 bytes PASS
cpp-fixtures 3-0 13157 bytes PASS
cpp-fixtures 3-1 13157 bytes PASS
cpp-fixtures 4-0 22389 bytes PASS
cpp-fixtures 4-1 22389 bytes PASS
Valid fixtures 8; dual-verifier mutation cases 64; early-reject checks 16; single-family failure simulations 16
Python local session gate PASS
C++ local session gate PASS
```

```
716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
6056eff826353fc5b65c978d91f5d4a3d7db73af857b222eb6aab6eff01d0a31  research/shared/cah2.hpp
21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py
d0d17c560482abf34ba0b877eda11ea479ca39ff30c0bdb1d581c69945d01f29  research/shared/test_cah2.cpp
ff6aa21f2e347438a512c20ec9a922325a089175fc0c2ae35c25d544c4e5060f  research/multi-algorithm-mpc/examples/approval_session.py
1b5c3bb364724c12f9fb9de347945ccc7029898a63eeb213f2d5120ee1c5816c  research/multi-algorithm-mpc/examples/approval_session.hpp
```

模拟失陷是让一个后端接受任意签名的策略语义测试，不是真实密码分析。8 个凭证仅覆盖两个 PQ 家族。独立 Schnorr/门限适配器和仓库完整脚本仍需检出后编译运行。未声称新的延迟或手续费测量、分布式 PQ MPC、共识验证或形式化安全证明。
