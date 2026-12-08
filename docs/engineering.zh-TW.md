# 工程研究：Bitcoin Core 與密碼學多元化

[English](engineering.md) · [简体中文](engineering.zh-CN.md) · [繁體中文](engineering.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。 本篇為逐章／逐版本導讀，非逐句全譯；精確規則、參數與歷史紀錄以英文原文為準。

**CipherAgora · v0.11 · 逐章研究導讀，非共識規範。** [主提案](../README.zh-TW.md) · [宣言](manifesto.zh-TW.md)。

## 1. 證據、範圍與基線

使命是保留自願去中心化貨幣、合法所有權、獨立驗證、網路連續性與貨幣完整性，非攻擊證據或安全保證。危機準備須公開依賴、評估簽章/PoW 備選、隔離網路演練遷移、資源/經濟/重組/復原與獨立審查；不能授權緊急裁量。原始碼固定 Bitcoin Core v30.0，下列是靜態檢查，非 Core 修補程式、編譯節點或稽核；未分配見證版本、操作碼、演算法套件或高度。

| 固定 v30.0 原始碼位置與 blob | 工程意義 |
|---|---|
| [`src/script/interpreter.cpp:346–383`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L346-L383), blob `07fda48c493f8973e67513aeb09af16df8f25ba7` | Tapscript 32 B Schnorr 與可升級未知公鑰類型；非新演算法已啟用。 |
| [`src/script/interpreter.cpp:1843–1865`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1843-L1865) and [`src/script/script.h:28`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/script.h#L28), blob `b556aae6060d61065638b22c7c9d403667e78f61` | 執行見證指令碼的 520 B 堆疊項限制。 |
| [`src/script/interpreter.cpp:1912–1997`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1912-L1997) | 見證版本分派，Taproot ECC key path 與保留組合的舊規則接受邊界。 |
| [`src/script/sigcache.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/sigcache.cpp), blob `77ffbabdf09246e451c71d13736abe2e58e98e03` | ECDSA/Schnorr 快取分離；新家族須域分離或暫不快取。 |
| [`src/policy/policy.h:48–56`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/policy/policy.h#L48-L56), blob `23993dd705e5fd637ead7d1a9330bd8383d326fd` | 標準性含 80 B Tapscript 堆疊項政策；非共識規則。 |
| [`src/validation.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/validation.cpp) (`MemPoolAccept::ConsensusScriptChecks`, `CheckInputScripts`, `ConnectBlock`, `CheckBlockHeader`, `ContextualCheckBlockHeader`) | mempool 與區塊驗證須一致；標頭 PoW 和上下文難度分別檢查。 |
| [`src/primitives/block.cpp:11–14`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/primitives/block.cpp#L11-L14), blob `27da161e1e5a134c49a5ecf9d1d25433d47b42a0`; [`src/hash.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/hash.h), blob `34486af64a1da0e4ee20714db0a92f4f310d5841` | 區塊識別碼與雙 SHA-256 工作雜湊耦合。 |
| [`src/pow.cpp:12–77`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/pow.cpp#L12-L77) and [`src/consensus/params.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/consensus/params.h), blob `6344349b8661ee2c1a55cf4491b8736879c7dcaf` | 目前全域目標/難度模型。 |
| [`src/chain.cpp:126–140`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/chain.cpp#L126-L140), blob `4e2d1bf0ac86b1ddf3045ae2df2851963a5ed29e` | 累計工作來源 floor(2^256/(T+1))，非經濟成本。 |
| [`src/node/blockstorage.cpp:230`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/blockstorage.cpp#L230), blob `3c01ff2e8d62c9439b4586a88299dba384dbe47c`; [`src/headerssync.cpp:209`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/headerssync.cpp#L209), blob `ae7187f48b211b106c07329a43bf448d1a7af28d` | 索引、標頭同步、重新載入依賴累計工作。 |
| [`src/node/miner.cpp:166–178`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/miner.cpp#L166-L178), blob `e75bc3a603b56cd2cbe6a61a151c5ec95c9950b8` | 模板使用一份補貼加手續費，不能按演算法數增加發行。 |

相關 BIP-141/340/341/342；BIP-360/361 於原檢查時為草案。精確連結及上下文見英文第 1 節。

## 2. S 路線：簽章多樣性

### S1. 新策略格式而非全網切換

探索無可花費 ECC 輸出金鑰的原生見證策略承諾或 P2MR 式指令碼承諾；版本未分配。限制舊節點已接受的花費可研究軟分叉，其他要求亦須相容。禁止為未啟用地址入金。示意策略及流程（非線格式/共識規則）：

```text
policy = (format_version, threshold, [(scheme_id, parameter_id, key_commitment), ...])
program = H_tagged("BCD/policy/v1", canonical_encode(policy))
witness = (policy, selected_key_material, selected_signatures)
```

```text
if not consensus_rule_active: apply pre-existing rules
else:
    decode the bounded witness canonically or reject
    match the committed policy or reject
    reject unknown algorithms, duplicate families and disallowed parameters
    compute reviewed, domain-separated transaction digest(s)
    validate distinct authorized key commitments and signatures
    enforce deterministic, bounded verification cost
    accept only if the declared threshold is met
```

固定域分離承諾、正規編碼、唯一排序 ID、長度與工作邊界；獨立家族按數學家族計數；本研究擬議封裝的未知啟用策略 ID 拒絕，不可自動降級或保留弱 EC key path。簽章綁定交易版本、輸入 outpoint、金額、指令碼、所有輸出、sequence、locktime、網路域及策略，禁止時鐘/浮點/外部服務。2-of-2 須擊敗兩獨立家族，但任一遺失阻止花費；2-of-3 容忍一個遺失、兩家族失陷可偽造。僅理想模型。Schnorr/ECDSA 同 secp256k1。

### S2. 為何額外 CHECKSIG 不足

520 B 堆疊項無法單項承載 ML-DSA-44 1312 B 公鑰與 2420 B 簽章；雙項見證 3739 WU（欄位 3732 B + 7 B 前綴），非真實交易容量。需新有界處理或分塊/承諾格式，不可僅修改 relay。FIPS 204/205 為標準非自動可用實作。評估低端驗證、惡意區塊成本、記憶體、傳播、磁碟、費用與遷移。共識成本不能由執行時基準或遠端 API 決定。

### S2a. 成本核算與服務邊界

應對齊安全服務：TLS 建立金鑰與保護傳輸紀錄，應用層簽章授權轉帳，兩者不同。同用 ML-DSA-44 時，銀行與擬議 Bitcoin 格式的裸簽章均為 2,420 B；重用連線能攤銷握手，不能消除另行要求的逐筆簽章。參見 [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final)、[TLS 1.3](https://www.rfc-editor.org/rfc/rfc9846.html) 與[交易授權指南](https://cheatsheetseries.owasp.org/cheatsheets/Transaction_Authorization_Cheat_Sheet.html)。

估算須固定工作負載、輸入及簽章數、編碼、保留方式與區塊權重規則，區分新增量和總量、單節點和全網複製量。簽章大小倍數不等於節點總成本倍數。若[區塊權重上限](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki)固定且已成為約束，更高的單筆交易權重會減少可容納數量，不能同時假定吞吐量不變和鏈資料無限擴張。驗證、頻寬、儲存、錢包適配與遷移須分別測量。長期硬體進步可能抵消部分成本，但不能據此承諾美元預算、固定倍數或獨立驗證門檻不變；低階設備與受限網路仍須評估。參見[銀行與 Bitcoin 抗量子成本研究](../research/post-quantum-costs-and-trust/README.zh-TW.md)，其中也區分密碼學安全、所有權、去中心化與貨幣價值。

### S3. 候選修改位置

interpreter/verifier：啟用管控與正規解析；sigcache：演算法/參數/格式/摘要隔離；params/deployment/validation：區塊、mempool、重組一致；policy、地址分類：正確部署後標準性；錢包、descriptor、PSBT：策略、獨立種子、備份、費用與硬體相容；單元/功能/fuzz：向量、畸形、上下文、啟用、資源、錢包往返。均未實作。

### S4. 統一地址格式

[地址架構](address-architecture.zh-TW.md)：探索 bc1、BIP 173/350、版本化承諾；區分網路識別與內部演算法，key_io/bech32/solver/descriptor/PSBT 為候選位置。地址語法不等於策略已啟用；擬議活躍封裝內未知演算法拒絕，區別於 Bitcoin 既有預留升級機制。C++ bcdemo、Bech32m、SHA-256 為非 Bitcoin 示例；原紀錄六組地址、九組生命週期測試通過，不代表實際簽章或主網。

## 3. M 路線：遷移、退役與復原

保留無限共存和自願遷移基線；可退役不等於必須退役。僅獨立採納限制後才討論 H_enable、H_no_new_legacy、H_sunset（無具體高度）。先提供安全目的地及可用錢包/託管遷移工具，按 UTXO 類型與大小估計壅塞和費用，不以挖礦變更為前提。限制建立舊輸出須明確共識，未來限制花費須涵蓋全部指令碼/公開金鑰/Taproot/多簽/替代分支；不得改歷史。復原須客觀證明原所有權，舊簽章被破不等於所有權；允許舊規則拒絕的花費通常硬分叉。禁止裁量轉帳或所有權 oracle。測試邊界、重組、mempool、舊節點、歷史重播、復原失敗。永久鎖定與暫時限制不同，不重複計算遺失幣；發行與可花費供給分離，價格非共識目標。

## 4. W 路線：多演算法 PoW

### W1. 雜湊切換不是一行改動

區塊標頭雜湊亦為區塊 ID；須分離身分與證明、防止循環承諾，規定目標/難度/累計工作/歷史/同步/模板及啟用邊界。均勻 256 位元雜湊期望 2^256/(T+1) 次，無法直接比較記憶體困難工作、能耗、租賃及經濟安全。禁止動態美元價格 oracle；任何轉換須確定且經攻擊評估。

### W2. 架構候選

| 候選 | 規則與邊界 |
|---|---|
| W0 | 現有 SHA-256d 基線 |
| W1 | 舊 SHA-256d AND 附加證明；可能限制型軟分叉，但仍依賴 SHA-256d |
| W2 | 多批准工作規則任一滿足；獨立難度、鏈選擇，通常硬分叉 |
| W3 | 視窗混合/限制工作家族；取決於精確規則，替換舊 PoW 通常硬分叉 |

附加證明非可退役方案；研究非循環模板、標頭用戶端可用性。配額可能損害活性，回退可能引入弱路徑；相同出塊占比不等於相同安全，不能自動切換最賺錢演算法。

### W3. 經濟模型與驗證

各家族誠實/惡意資源、租賃、能耗、硬體、延遲、切換、獎勵、難度與重組；統一總出塊節奏及每塊一份既有高度補貼加手續費。對比 W0、關聯故障及攻擊。候選 Core 位置 primitives/block、pow、params、chain、blockstorage、headerssync、validation、miner、序列化、模板及礦池；需重索引、預同步 DoS、孤塊、平手及歷史鏈工作邊界。不可僅因多演算法增加補貼。

## 4A. A 路線：跨共識部署擴展性

[生命週期實驗](../research/cpp/README.zh-TW.md) 僅假設排程、ID、門限、遷移、永久/暫時限制及高度發行；無實際簽章、PoW、動態難度、鏈選擇、序列化、UTXO、啟用信號或 Core。區分簽章退役造成條件存量收縮與 PoW 退役可能影響時間視窗發行流量；不得推導自動銷毀或減半規則變更。演練 A→A+B→A+B+C→繼續共存或獨立批准退役 A；無安全證據不啟用/退役。

[敏捷架構](agility.zh-TW.md)：活躍表由採納規則與候選鏈決定，不是動態外部外掛；ID 不可變，歷史語義保留；擬議活躍策略封裝的未知演算法須拒絕，區別於既有預留升級機制；新接受舊拒絕 ID 為放寬規則，須預留獨立升級點。BIP 9 信號不等於礦工單獨授權。精確編碼、資源、有效集合、重組、快取、降級和遷移需形式化；替換 PoW 通常硬分叉。

### A0. C++ 與未來 Core 整合

原紀錄 Release/UBSan 九組通過，只證明玩具模型。候選：script/interpreter、sigcache（真實驗證及快取）；params/versionbits/validation（啟用與重組）；pow/block/chain/validation（實際工作）；validation/錢包/功能測試（合法遷移及貨幣）。先規範、向量、regtest、資源分析、獨立審查；C++17 為實驗選擇，未聲稱 Core 使用同標準或已出修補程式。

### A1. 使用者選擇與互通

[演算法選擇](algorithm-choice.zh-TW.md)：節點接受全部共識有效策略，錢包不可自行啟用；獨立錢包/硬體/唯讀/服務 descriptor 與簽章資料往返、未知拒絕；簽章危機合法舊授權遷移，量測覆蓋/費用/暴露；PoW 獨立遷移量測剩餘算力、硬體、難度、累計工作、重組；持續引入新演算法並可共存。均為驗收目標非已完成測試。

## 5. 研究驗收矩陣

S0 規範/威脅/共同依賴審查；S1 單家族 regtest、正反向量、跨平台、fuzz、資源和 mempool 一致；S2 多家族正確性、缺失/重複/錯誤金鑰/上下文/未知 ID/弱路徑；M0 真實 UTXO、費用、錢包及復原/重組；W0 基線、多資源動態模擬、家族失效/集中/難度攻擊；W1 實驗網歷史重播、同步、重索引、分區、鏈選擇及礦機相容；全部公開負面結果及獨立審查。無供應變更、單方啟用或價格觸發。

首個里程碑為可審查簽章格式實驗，PoW 獨立長期研究。實作、形式證明、效能、UTXO 資料與完整模擬待完成。具體原始碼、逐項測試及完整論證以 [英文原文](engineering.md) 為準。
