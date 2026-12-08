# 可重現研究實驗（v0.11）

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。

## 後量子成本與信任 — 2026-12-08

[銀行、Bitcoin、閃電網路與獨立節點](post-quantum-costs-and-trust/README.zh-TW.md)（[English](post-quantum-costs-and-trust/README.md)、[简体中文](post-quantum-costs-and-trust/README.zh-CN.md)）；[算術模型](post-quantum-costs-and-trust/cost_model.py) 與 [明確情境輸出](post-quantum-costs-and-trust/scenario.json)。區分簽章總量與淨增、固定筆數需求與區塊容量、硬體假設與基準實測。包含初步討論的修正，不宣稱節點成本倍數或主網部署。

## v0.8 容量演化與硬體

[Bitcoin 必須演化](post-quantum-scaling/CAPACITY_EVOLUTION.zh-TW.md) · [七種礦機與驗證架構](post-quantum-scaling/MINER_ARCHITECTURES.zh-TW.md) · [測試紀錄](post-quantum-scaling/EXPANSION_VALIDATION.zh-TW.md)。原紀錄 13 項情境斷言通過，無硬體或共識基準。

## v0.7 簽章、金鑰及擴容

[抗量子擴容](post-quantum-scaling/README.zh-TW.md) · [容量模型](post-quantum-scaling/capacity.py) · [緊湊簽章](multi-algorithm-signatures/COMPACT_SIGNATURES.zh-TW.md) · [一般 nonce 安全](multi-algorithm-signatures/NONCE_SECURITY.zh-TW.md) · [異構授權與長期金鑰相容](multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.zh-TW.md)。依風險選用刷新與輪換；無新簽章實作或共識變更。

## v0.6 MPC 安全

[長期洩漏防護](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.zh-TW.md) · [本機刷新及持久化日誌驗證](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY_VALIDATION.zh-TW.md)。原紀錄包括 30 份刷新後 BIP-340 簽章、日誌競爭與三家族策略隔離（PQ 完整金鑰）；非完整主動安全或 PQ MPC。

## v0.5 簽章

[CAH2 註冊表與有界驗證](CAH2_SPEC.zh-TW.md) · [真實 PQ 驗證紀錄](CAH2_VALIDATION.zh-TW.md) · [重現指令碼](test_cah2.sh) · [Python](shared/cah2.py) / [C++](shared/cah2.hpp) 共用核心。CAH1 保留為獨立歷史格式。

## v0.4 簽章

[CAH1 格式](HYBRID_WIRE.zh-TW.md) · [跨語言指令碼](test_hybrid_wire.sh)。均採全部驗證；MPC 拓撲不影響格式。
[一般多演算法](multi-algorithm-signatures/README.zh-TW.md) · [多演算法 MPC](multi-algorithm-mpc/README.zh-TW.md) · [歷史合併研究](cyclic-hybrid-signatures/README.zh-TW.md)。

獨立 C++17 生命週期模型僅用標準函式庫，選用地址目標用 OpenSSL libcrypto。見 [建置](cpp/README.zh-TW.md)、[模型](cpp/lifecycle.hpp)、[測試](cpp/lifecycle.cpp)。儲存庫根目錄（CMake 3.16+、C++17、預設地址目標需 OpenSSL 標頭檔）：

```sh
cmake -S research/cpp -B build/lifecycle -DCMAKE_BUILD_TYPE=Release
cmake --build build/lifecycle
ctest --test-dir build/lifecycle --output-on-failure
./build/lifecycle/lifecycle
```

模型展示獨立簽章/PoW 排程、門限策略、合法遷移、條件永久鎖定及高度發行會計。九組測試涵蓋生命週期與整數邊界。A/B/C 為假設識別碼，非真實簽章、挖礦、分叉選擇或 Core 共識。

## 統一地址實驗

選用退役：A→B/C 僅為一種情境；C++ Algorithm 預設 std::nullopt 允許 A 無限期與 B/C 共存。v0.11 無程式修改或新執行；[演算法選擇](../docs/algorithm-choice.zh-TW.md) 定義未來互通測試，目前未實作。見 [address.cpp](cpp/address.cpp)、[建置](cpp/README.zh-TW.md)、[地址研究](../docs/address-architecture.zh-TW.md)。執行 `./build/lifecycle/address_demo` 得三個共用 bcdemo1p 前綴的示例，禁止入金；加 `--test` 執行六組測試。CTest 執行生命週期與地址目標；`-DBUILD_ADDRESS_DEMO=OFF` 可不依賴 OpenSSL。

## 示例研究計算

- ML-DSA-44 公鑰/簽章 1312/2420 B，合計 3732 B；雙項見證增加 1+3+3 B，共 3739 B，不含其他開銷。
- 均勻獨立 256 位元雜湊、包含目標 T，期望試驗 2^256/(T+1)；T=2^246−1 時 1024 次。假設單次成本 0.001/0.1，邊際成本 1.024/102.4，非可比較攻擊成本。
- 每區塊分配 200 萬 WU、每輸出 1000 WU，最多 2000 輸出；100 萬輸出至少 500 塊，為樂觀界限。

非執行測試、安全證明、真實 UTXO 統計、硬體基準、價格預測或最終共識。見 [工程研究](../docs/engineering.zh-TW.md)。
