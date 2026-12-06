# C++17 生命周期与货币会计实验（v0.11）

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**语言说明：** 英文原版为权威技术版本。

独立 C++17 模型使用标准库，可选地址实验使用 OpenSSL libcrypto。展示独立签名和挖矿命名空间、多种同时活跃机制、重复引入/退役、明确授权及供应会计。不是 Core 补丁、密码学实现、测试网节点或可部署模块；无真实签名验证和挖矿。

## 构建与运行

仓库根目录，C++17、CMake 3.16+、OpenSSL 开发头文件（单配置生成器）：

```sh
cmake -S research/cpp -B build/lifecycle -DCMAKE_BUILD_TYPE=Release
cmake --build build/lifecycle
ctest --test-dir build/lifecycle --output-on-failure
./build/lifecycle/lifecycle --test
./build/lifecycle/lifecycle
```

不使用 CMake（GCC 或 Clang）：

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic research/cpp/lifecycle.cpp -o lifecycle
./lifecycle --test
./lifecycle
```

多配置生成器用 `cmake --build build/lifecycle --config Release` 和 `ctest --test-dir build/lifecycle -C Release`，可执行文件可能位于对应子目录。

## 文件和实验行为

退役可选；A→B/C 仅为受限演示，Algorithm 的默认 std::nullopt 允许 A 无限期活跃。v0.11 无源码/测试变动或新运行。
[lifecycle.hpp](lifecycle.hpp)：不可变高度调度、独立命名空间、门限、旧策略授权迁移、输出分类、有界聪会计、高度补贴。
[lifecycle.cpp](lifecycle.cpp)：确定性演示及九组测试，含异常输入与边界。
[CMakeLists.txt](CMakeLists.txt)：执行目标和 CTest。

预期演示（假设值，非真实高度/余额）：

```text
Height 0 signatures: A | PoW IDs: A
Height 10 signatures: A B | PoW IDs: A B
Height 20 signatures: A B C | PoW IDs: A B C
Height 30 signatures: B C | PoW IDs: B C
Height 29: eligible=1000 BTC, restricted=0 BTC, permanently locked=0 BTC
Height 30: eligible=800 BTC, restricted=0 BTC, permanently locked=200 BTC
Conditional stock contraction: 20% (hypothetical, not a price prediction).
144 vs 72 accepted blocks: 450 vs 225 BTC issuance.
```

已验证列表的 ID 仅表示假设签名成功；PoW ID 不是目标验证。只按玩具策略区分可花费、限制、永久锁定。无真实 UTXO、费用、恢复、交易、链工作、难度、分叉选择、激活信号和重组模拟；历史查询不等于历史区块验证。PoW 退役不自动锁币，接受区块数是输入不是预测；不改变补贴或归属。使用有界有符号 64 位金额/高度，拒绝超过 MAX_MONEY 总额，检查移位及溢出。

## 验证及 Core 集成

原记录 GCC Release 九组测试通过（一个 CTest 目标）；警告视为错误和 UBSan 重建也通过。只覆盖独立模型。见 [固定 v30.0 工程研究](../../docs/engineering.zh-CN.md)：实际签名编码、验证、共识部署、迁移；PoW 单独定义证明承诺、难度、累计工作和链选择。隔离 regtest 单元与功能测试、独立审查；不能把玩具 ID 检查放入真实验证路径。

## 地址实验（v0.9）

[address.cpp](address.cpp)：HRP bcdemo、玩具格式标记、Bech32m、规范填充、域分离长度限定 scheme/key 的 SHA-256。非 Bitcoin 地址；A/B/C 及公钥字节是虚拟数据，仅接受小写固定格式；生命周期限制创建及策略资格，退役后旧地址语法仍有效。

```sh
./build/lifecycle/address_demo
./build/lifecycle/address_demo --test
```

六组测试：校验和/SHA-256、同格式不同策略、激活/退役、畸形编码、密钥/算法绑定。原记录 GCC 14.2.0 Release、警告视为错误及 UBSan、OpenSSL 3.5.7 均通过，同时九组生命周期测试。CTest 两目标；`cmake -S research/cpp -B build/lifecycle-only -DBUILD_ADDRESS_DEMO=OFF` 也曾通过。地址链接 OpenSSL::Crypto，无额外脚本语言源。
**禁止向演示地址转账。** 见 [地址架构](../../docs/address-architecture.zh-CN.md)。

## 算法选择研究（v0.11）

[自由选择与快速互操作](../../docs/algorithm-choice.zh-CN.md)。当前仅抽象标识和非 Bitcoin 地址格式；既往测试结果保留，本次文档版本无新代码、测试。真实钱包/矿机互操作、密码验证与部署仍待研究。
