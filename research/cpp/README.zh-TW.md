# C++17 生命週期與貨幣會計實驗（v0.11）

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。

獨立 C++17 模型使用標準函式庫，選用地址實驗使用 OpenSSL libcrypto。展示獨立簽章和挖礦命名空間、多種同時活躍機制、重複引入/退役、明確授權及供應會計。不是 Core 修補程式、密碼學實作、測試網節點或可部署模組；無真實簽章驗證及挖礦。

## 建置與執行

儲存庫根目錄，C++17、CMake 3.16+、OpenSSL 開發標頭檔（單組態產生器）：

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

多組態產生器用 `cmake --build build/lifecycle --config Release` 與 `ctest --test-dir build/lifecycle -C Release`，執行檔可能位於對應子目錄。

## 檔案與實驗行為

退役可選；A→B/C 僅為受限示例，Algorithm 預設 std::nullopt 允許 A 無限期活躍。v0.11 無原始碼/測試變動或新執行。
[lifecycle.hpp](lifecycle.hpp)：不可變高度排程、獨立命名空間、門限、舊策略授權遷移、輸出分類、有界聰會計、高度補貼。
[lifecycle.cpp](lifecycle.cpp)：確定性示例及九組測試，含異常輸入與邊界。
[CMakeLists.txt](CMakeLists.txt)：執行目標和 CTest。

預期示例（假設值，非真實高度/餘額）：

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

已驗證清單的 ID 僅代表假設簽章成功；PoW ID 不是目標驗證。只按玩具策略區分可花費、限制、永久鎖定。無真實 UTXO、費用、復原、交易、鏈工作、難度、分叉選擇、啟用信號及重組模擬；歷史查詢不等於歷史區塊驗證。PoW 退役不自動鎖幣，接受區塊數為輸入不是預測；不改變補貼或歸屬。採有界有號 64 位元金額/高度，拒絕超過 MAX_MONEY 總額，檢查位移與溢位。

## 驗證及 Core 整合

原紀錄 GCC Release 九組測試通過（一個 CTest 目標）；警告視為錯誤及 UBSan 重建也通過。僅涵蓋獨立模型。見 [固定 v30.0 工程研究](../../docs/engineering.zh-TW.md)：實際簽章編碼、驗證、共識部署、遷移；PoW 獨立定義證明承諾、難度、累計工作及鏈選擇。隔離 regtest 單元與功能測試、獨立審查；不能把玩具 ID 檢查放入真實驗證路徑。

## 地址實驗（v0.9）

[address.cpp](address.cpp)：HRP bcdemo、玩具格式標記、Bech32m、正規填充、域分離長度限定 scheme/key 的 SHA-256。非 Bitcoin 地址；A/B/C 及公鑰位元組為虛擬資料，僅接受小寫固定格式；生命週期限制建立及策略資格，退役後舊地址語法仍有效。

```sh
./build/lifecycle/address_demo
./build/lifecycle/address_demo --test
```

六組測試：校驗和/SHA-256、同格式不同策略、啟用/退役、畸形編碼、金鑰/演算法綁定。原紀錄 GCC 14.2.0 Release、警告視為錯誤及 UBSan、OpenSSL 3.5.7 均通過，同時九組生命週期測試。CTest 兩目標；`cmake -S research/cpp -B build/lifecycle-only -DBUILD_ADDRESS_DEMO=OFF` 也曾通過。地址連結 OpenSSL::Crypto，無額外指令語言原始碼。
**禁止向示例地址轉帳。** 見 [地址架構](../../docs/address-architecture.zh-TW.md)。

## 演算法選擇研究（v0.11）

[自由選擇與快速互通](../../docs/algorithm-choice.zh-TW.md)。目前僅抽象識別碼及非 Bitcoin 地址格式；既往測試結果保留，本次文件版本無新程式、測試。真實錢包/礦機互通、密碼驗證與部署仍待研究。
