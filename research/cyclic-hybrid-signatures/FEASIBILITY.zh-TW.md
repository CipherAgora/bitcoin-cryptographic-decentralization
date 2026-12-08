# 比特幣多演算法簽章——可行性、效能測試與原型

[English](FEASIBILITY.md) · [简体中文](FEASIBILITY.zh-CN.md) · [繁體中文](FEASIBILITY.zh-TW.md) · [架構 v0.2](README.zh-TW.md)

> **新增補充：** [C++ 原生及 MPC 相關測試、原始碼與重現說明](CPP_MPC_BENCHMARKS.zh-TW.md)。

**研究紀錄：** 2026-12-06 · 以英文版為準  
**狀態：** 獨立研究與鏈下概念驗證；非正式 BIP、正式環境錢包、安全性證明、已啟用共識規則或真實 MPC 實作。

> **歷史測量範圍：** 以下本機結果對應 2026-12-06 實測版本。[歷史架構頁](README.zh-TW.md)說明了所連結範例的後續強化；這些修訂尚未重新測量耗時。簽章位元組數與本機運算耗時是不同量，單獨一項都不能確定銀行服務、Bitcoin 節點或抗量子遷移的成本。2026-12-08 文件審查保留原紀錄，未新增效能實測結果。系統層面的比較見[銀行/BTC 成本與信任研究](../post-quantum-costs-and-trust/README.zh-TW.md)。

## 1. 可行性結論

v0.2 的兩種架構均為可行的研究方向。每種選定演算法在一次成功的輸入授權中只產生一個最終元件簽章，不需要 A → B → C → A 多輪循環。多個密碼學體系保護同一承諾策略，所有必要體系均須驗證。比特幣透過簽章授權交易，而非加密幣本身。

- **方案一：單輪鏈式巢狀簽章。** Schnorr（secp256k1）→ ML-DSA-65（模格）→ SLH-DSA-SHA2-128f 或 128s（雜湊）。每層簽署交易、策略及前序簽章紀錄。真實鏈下原型已通過測試，仍須獨立密碼學及共識審查。
- **方案二：MPC 聯合簽章。** 各體系透過獨立門檻協定對共享、域分離的交易與策略上下文各產生一次元件簽章。專用門檻協定或通用 MPC 原則上可行；高效的標準 SLH-DSA 門檻簽章仍是重要工程研究問題。本研究尚未實作完整三演算法 MPC。
- **組合方案：** 方案一的每層可由對應門檻協定產生簽章，同時分散數學相依性與金鑰控制，但循序相依可能增加延遲。

若節點僅驗證一般 64 位元組 Schnorr 簽章，便不能保留獨立的鏈上抗量子授權。統一複合見證不等於新型緊湊多演算法簽章；證明壓縮是獨立研究方向，會引入自身可靠性假設和驗證成本。全數通過策略的安全目標依賴至少一種強制體系和必要秘密保持安全，以及可靠組合、綁定承諾、正確驗證且無較弱繞過路徑。重複演算法或使用 MPC 本身不構成安全性證明。

## 2. 可重現的本地效能測試

環境：Intel Xeon Platinum 8573C、Python 3.13.5、OpenSSL 3.5.5。原生 OpenSSL 測試以兩秒實際經過時間區間統計運算；Python 範例每種模式及參數測試五次簽章與驗證，取中位數，不含暫時金鑰產生。參見[原始紀錄](benchmarks/2026-12-06.txt)及[原型](examples/bitcoin_hybrid_signature_demo.py)。

| 簽章演算法 | 原生簽章時間 | 原生驗證時間 | 簽章位元組數 |
| --- | ---: | ---: | ---: |
| BIP-340 Schnorr | 本次原生測試未單獨測量 | 未單獨測量 | 64 |
| ML-DSA-65 | 1.080 ms | 0.202 ms | 3,309 |
| SLH-DSA-SHA2-128f（高速） | 18.692 ms | 1.157 ms | 17,088 |
| SLH-DSA-SHA2-128s（短簽章） | 395.000 ms | 0.409 ms | 7,856 |

f 與 s 參數體現速度及大小的權衡。簽章長度見 FIPS 204/205，ML-DSA-65 與 SLH-DSA-128 的 NIST 安全類別分別為 3 和 1；僅為範例參數，並非推薦組合安全等級。最佳化的桌面原生 Schnorr 通常低於一毫秒，但範例使用較慢的教學型 Python 運算，未獨立測量原生 Schnorr。

| 模式 | SLH 參數 | 簽章中位數 | 驗證中位數 | 簽章總位元組數 |
| --- | --- | ---: | ---: | ---: |
| 鏈式巢狀 | 128f | 90.86 ms | 32.95 ms | 20,461 |
| 鏈式巢狀 | 128s | 443.70 ms | 29.82 ms | 11,229 |
| 本地平行替代範例 | 128f | 59.64 ms | 33.44 ms | 20,461 |
| 本地平行替代範例 | 128s | 444.86 ms | 37.41 ms | 11,229 |

先前五次測試報告的鏈式中位數為 65.36 ms 和 438.06 ms，本次複測結果以原始輸出紀錄為準，存在執行波動。原型包含程序啟動、暫存檔案讀寫及非恆定時間的 Python Schnorr 運算，不等同於共識驗證或最佳化程式庫的吞吐量。本地平行模式使用三個本地完整私鑰，**不是真實 MPC**。簽章總位元組數不包括公鑰、策略開示、編碼、交易欄位及其他見證開銷，不代表 vbytes、完整見證大小或手續費。

真實演算法原型通過 BIP-340 測試向量 0，各模式與參數均正確接受正常上下文，並拒絕竄改交易、修改元件、缺失元件、順序錯誤元件及不相符的策略承諾。這些功能測試並非抗密碼分析或抗惡意參與方的安全性證明。

## 3. MPC 研究依據與時間估算

| 研究或元件 | 已報告結果 | 解釋 |
| --- | --- | --- |
| Schnorr / FROST | RFC 9591 門檻協定 | 需要 BIP-340 相容調整，本地未實測門檻耗時。 |
| ML-DSA / Mithril | 本地低於 20 ms，全球廣域網路低於 1 s | 作者報告的實驗簽章延遲，不代表整個混合方案。 |
| ML-DSA / Quorus | 門檻簽章相容 FIPS 204 驗證 | 提供可行性依據，具有特定協定假設，不代表比特幣已啟用。 |
| SPHINCS 類 2-of-3 MPC | 兩種簽章預算下 92.2 s、134.8 s | Project Eleven 實驗基準，不一定是標準 SLH-DSA。 |
| SPHINCS-G 2-of-3 MPC | 對應設定下 0.53 s、0.81 s | 特化預先計算方案，受簽章預算限制，不可直接取代 FIPS 205。 |

MPC 可先嘗試 Schnorr + 門檻 ML-DSA，再研究高效三體系架構。平行模式時間大致由最慢必要元件加協調與驗證開銷決定；鏈式模式的相依簽章時間累加。分散式金鑰產生、預先計算、備份、人工核准、網路拓撲、重試及區塊確認須另行計量。

| 配置 | 工作時間假設（非實測保證） |
| --- | --- |
| 最佳化原生 Schnorr + ML-DSA 鏈式 | 合適桌面硬體上 1–10 ms |
| 三演算法鏈式 128f | 合適桌面硬體上 20–100 ms |
| 三演算法鏈式 128s | 合適桌面硬體上 0.3–1 s |
| Schnorr + ML-DSA MPC | 0.1–2 s 的工程目標 |
| 三演算法 MPC（經審查的高效雜湊替代方案） | 有高效相容後端時，1–5 s 的研究目標 |
| 三演算法 MPC（高成本一般雜湊 MPC） | 可能超過一分鐘，外部元件實驗支持此可能性 |

三演算法 MPC 尚無整套協定實測結果，以上是條件性情境，非通用耗時上限。須審查高效雜湊方案的安全假設、預先計算、簽章次數限制及驗證相容性。

## 4. 為何有人說抗量子簽章要十幾秒？

2026 年 12 月的 PQSB 實驗研究的是無須軟分叉、利用現有 Bitcoin Script 實現雜湊授權。其專門的一次性鎖及支出產生機制需要額外搜尋，而非 ML-DSA 或 SLH-DSA 的原生實作。

PQSB-legacy 的約 124 位元目標是其模型中的**經典抗偽造指標**，預期須 2^28.71 次搜尋嘗試（約 4.4 億次），並非 124 位元量子安全保證。

| PQSB-legacy（124 位元目標） | 時間 | 依據 |
| --- | ---: | --- |
| Apple M3 GPU，較早版本 | 五次整體搜尋平均 17.1 s | 公開實測；求解器平均 16.7 s，10.1–23.0 s |
| Apple M3 GPU | 24 s | 根據公開最佳化速率估算 |
| RTX 5090 | 求解器平均 0.76 s（30 次） | 公開實測 |
| 四個 x86 核心 | 41 s | 公開估算 |

Legacy 的更高安全目標在 M3 GPU 上預計約 12 分鐘（132 位元）、17 小時（140 位元）。Legacy 交易對屬於非標準交易，需要礦工直接處理；另一種 SegWit PQSB 可透過標準 P2WSH 策略傳播，但安全與時間權衡不同。主網實驗不等於通用安全性證明或原生抗量子共識支援。

低效能硬體也是耗時數秒的原因。Project Eleven 在兩種簽章預算下報告 Ledger Nano S+ 的 SPHINCS 類簽章時間為 19.52 s、41.24 s，筆記型電腦為 0.078 s、0.128 s；其特化 SPHINCS-G 在計入額外證明成本後的 Ledger 總耗時為 4.35 s、15.06 s。這些並非通用標準 SLH-DSA 測試值。

因此，「抗量子簽章需要 15 秒」不能跨協定、參數、硬體及簽章環境一概而論。

## 5. 範例程式碼與重現

需求為 Python 3.9+，PATH 中存在支援 ML-DSA 與 SLH-DSA 的 OpenSSL 3.5+。

    python3 examples/bitcoin_hybrid_signature_demo.py --iterations 5
    openssl speed -elapsed -seconds 2 -signature-algorithms ML-DSA-65 SLH-DSA-SHA2-128f SLH-DSA-SHA2-128s

原型使用模擬交易上下文、規範化長度前綴編碼及策略承諾，並非有效比特幣交易、地址或共識編碼。未使用真實資金、正式環境金鑰。Schnorr 實作並非恆定時間，禁止用於保護真實資產。

MPC 介面虛擬碼（並非可執行的門檻實作）：

    async def mpc_hybrid_sign(transaction, committed_policy, backends):
        context = canonical_transaction_context(transaction, committed_policy)
        jobs = [
            backend.threshold_sign(component_message(context, slot))
            for slot, backend in enumerate(backends)
        ]
        signatures = await gather(*jobs)
        return encode_witness(committed_policy, signatures)

各後端須採用經獨立審查的門檻協定。驗證器須獨立綁定預期策略與金鑰、檢查精確演算法成員及規範化編碼、重建元件訊息並驗證所有簽章。鏈下 MPC 工作階段成功不能取代鏈上各體系驗證。

## 6. 比特幣工程重點

原生支援可避免 PQSB 的特定相容搜尋，但須採納共識規則。BIP-342 提供升級機制；BIP-360 為純腳本輸出草案，並非抗量子驗證器。不得允許較弱的橢圓曲線金鑰路徑繞過全數通過驗證。較大的抗量子見證、堆疊與元素限制、區塊權重、資源計量、阻斷服務防護、交易摘要、手續費、錢包支援、安全金鑰產生及獨立審查均為關鍵。簽章速度本身不代表主網可用。

下一步測量最佳化程式庫與真實門檻協定、完整序列化見證與節點驗證成本，定義組合安全性與對抗向量，再評估受控測試網路部署。禁止將展示用於真實資金。

## 參考資料（2026-12-06 核對）

- [IETF RFC 9794 — hybrid signature terminology](https://www.rfc-editor.org/rfc/rfc9794.html)
- [BIP-340](https://bips.dev/340/), [BIP-342](https://bips.dev/342/), [BIP-360 (draft)](https://bips.dev/360/)
- [NIST FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final)
- [NIST FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final)
- [RFC 9591 — FROST](https://www.rfc-editor.org/rfc/rfc9591.html)
- [NIST MPTS 2026 — Mithril and Quorus presentations](https://csrc.nist.gov/Events/2026/mpts2026)
- [Quorus — USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
- [Project Eleven — Benchmarking SPHINCS-like signatures on hardware wallets and MPC](https://research.projecteleven.com/articles/sphincs-g-benchmarks)
- [Practical Quantum Safe Bitcoin (PQSB) — project and parameter tables](https://github.com/EspressoSystems/PQSB)
- [PQSB benchmark records](https://github.com/EspressoSystems/PQSB/blob/main/pqai-btc-everything/BENCHMARKS.md)
- [PQSB discussion and mainnet demonstrations](https://delvingbitcoin.org/t/practical-quantum-safe-bitcoin/3228)
