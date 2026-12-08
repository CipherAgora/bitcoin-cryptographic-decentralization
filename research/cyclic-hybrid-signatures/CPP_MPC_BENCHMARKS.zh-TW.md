# C++ 與 MPC——實作及效能測試補充

[English](CPP_MPC_BENCHMARKS.md) · [简体中文](CPP_MPC_BENCHMARKS.zh-CN.md) · [繁體中文](CPP_MPC_BENCHMARKS.zh-TW.md) · [可行性報告](FEASIBILITY.zh-TW.md)

**2026-12-06｜僅供研究｜以英文版為準。** 本文沿用 v0.2 的兩種架構，均未部署至比特幣共識。C++ 程式碼是研究原型，並非正式環境錢包或完整分散式 MPC 系統。

> **歷史測量範圍：** 以下結果及紀錄中的雜湊對應 2026-12-06 實測版本。[歷史架構頁](README.zh-TW.md)說明了所連結範例的後續強化；這些修訂尚未重新測量耗時。此處是本機密碼學測量，並非手機、完整 TLS 連線、Bitcoin 節點或網路 MPC 的測量，不能據此推導硬體成本倍數。2026-12-08 文件審查保留原紀錄，未新增效能實測結果。

## 1. C++ 原生實測

Intel Xeon Platinum 8573C（5 個可見 CPU）、g++ 14.2.0、C++17 -O3、OpenSSL 執行階段 3.5.5。每種配置執行 11 次，取實際經過時間中位數，不含暫時金鑰產生。參見[原始碼](examples/bitcoin_hybrid_signature_demo.cpp)及[原始輸出](benchmarks/2026-12-06-cpp-mpc.txt)。該歷史執行取代了當時受測版本先前討論中的 C++ 數值；不同執行會有波動。

| 元件 | 簽章（ms） | 驗證（ms） | 簽章位元組數 |
| --- | ---: | ---: | ---: |
| 本地 Schnorr | 0.391 | 0.793 | 64 |
| 2-of-3 Schnorr 本地工作階段 | 5.235 | 0.760 | 64 |
| 本地 ML-DSA-65 | 0.635 | 0.200 | 3,309 |
| 本地 SLH-DSA-SHA2-128f | 17.626 | 1.079 | 17,088 |
| 本地 SLH-DSA-SHA2-128s | 365.322 | 0.471 | 7,856 |

| 配置 | 簽章（ms） | 驗證（ms） | 簽章總位元組數 |
| --- | ---: | ---: | ---: |
| 鏈式 / 128f | 18.935 | 2.154 | 20,461 |
| 鏈式 / 128s | 367.655 | 1.682 | 11,229 |
| 門檻 Schnorr 聯合原型 / 128f | 22.743 | 2.198 | 20,461 |
| 門檻 Schnorr 聯合原型 / 128s | 388.450 | 1.626 | 11,229 |

鏈式每個演算法只簽章一次，驗證全部三種簽章。聯合模式平行執行三個本地工作；僅 Schnorr 採用 2-of-3 分片計算，其餘兩種使用本地完整金鑰。耗時不含網路 MPC 通訊、分散式金鑰產生、預先計算、人工授權、比特幣序列化、節點共識驗證或確認時間。大小為元件簽章總和，並非完整見證或交易 vbytes。範例 ML-DSA-65 與 SLH-DSA-128 的 NIST 安全類別不同，不構成參數建議。

與先前 Python 鏈式實測（128f 簽章/驗證 90.86 / 32.95 ms；128s 為 443.70 / 29.82 ms）相比，C++ 分別約提速 4.80 / 15.30 倍及 1.21 / 17.73 倍。Python 已呼叫原生 OpenSSL 抗量子演算法；C++ 主要減少子程序、檔案讀寫與 Python 曲線運算開銷。C++ Schnorr 使用 OpenSSL EC 運算，尚非最佳化的 libsecp256k1 實作。

## 2. MPC 相關測試的真實範圍

2-of-3 Schnorr 實驗使用可信初始化方的 Shamir 分片、每參與者兩份全新 nonce 承諾、交易訊息/參與者/紀錄綁定、拉格朗日係數、BIP-340 公鑰與 nonce 奇偶調整、部分簽章校驗及最終 BIP-340 相容驗證。簽章計算合併部分簽章純量，不重建完整私鑰純量。但初始化方曾持有完整金鑰，所有分片及模擬參與方均位於同一程序，未實現實體隔離。這是 FROST 思路的教學算術原型，並非 RFC 9591 網路協定、經稽核的 BIP-340 門檻實作、抗惡意參與方實作或分散式金鑰產生。

通過測試：BIP-340 驗證向量 0；三種雙人組合（1,2）、（1,3）、（2,3）；拒絕單參與者請求及竄改訊息。四種混合配置均驗證正常簽章並拒絕竄改交易、竄改元件、缺失元件、順序錯誤及錯誤策略承諾。功能測試不是安全性證明。門檻耗時包含本地部分校驗與最終自檢，一般簽章耗時不含該自檢。

真正三演算法 MPC 必須將兩個完整 PQ 金鑰後端取代為門檻協定，隔離參與方、認證工作階段、防 nonce 重用與回滾、處理安全中止及惡意參與方，並在共識中繼續驗證全部簽章。22.743 / 388.450 ms **不是完整三演算法 MPC 實測**。

## 3. 外部抗量子 MPC 研究

| 研究 | 報告結果 | 邊界 |
| --- | --- | --- |
| Mithril 門檻 ML-DSA | 本地低於 20 ms，全球廣域網路低於 1 s | NIST 研討會報告，非本儲存庫實測 |
| Quorus 門檻 ML-DSA | 相容 FIPS 204 驗證；高效協定報告每方每線上拒絕取樣輪約 150 KB | 非整合錢包 |
| SPHINCS 類 2-of-3 MPC | 92.2 / 134.8 s | Project Eleven 兩種參數 |
| SPHINCS-G 2-of-3 MPC | 0.53 / 0.81 s | 64 個預先計算槽位、有限簽章預算的特化演算法，非標準 SLH-DSA |

SPHINCS-G 的公開測試同時報告金鑰產生 177.5 s，單槽準備 36.5 / 74.3 s，金鑰產生及 64 槽預先計算 44.5 / 84.8 分鐘，後一階段每方通訊量 305 / 620 GB。三台伺服器間延遲約 1 ms。不能只看快速線上簽章而忽略離線計算及頻寬。

已找到支援 ML-DSA-44/65/87 的 Mithril 上游程式碼。[重現腳本](examples/run_threshold_mldsa_upstream.sh) 固定上游提交，執行測試及 2-of-3 ML-DSA-65 基準。已檢查固定版本 CLI 參數格式，但本環境無法解析 GitHub 網域名稱以下載專案或取得相依套件，**尚未執行**。請在隔離的連網研究環境審查上游程式碼及相依套件後再執行；未複製第三方原始碼，也未完成混合後端整合。

先前雙演算法門檻 0.1–2 s、採用高效且經審查雜湊變體的三演算法門檻 1–5 s、一般高成本雜湊 MPC 可能超過一分鐘，均為條件性工程情境，而非完整系統實測或保證。標準 SLH-DSA 門檻仍未在本地實測。

## 4. 重現

在本目錄，使用 C++17、OpenSSL 3.5+ 開發標頭檔及支援兩種 PQ 演算法的執行階段：

    g++ -std=c++17 -O3 -pthread examples/bitcoin_hybrid_signature_demo.cpp -o /tmp/hybrid-demo $(pkg-config --cflags --libs openssl)
    /tmp/hybrid-demo 11

在隔離連網機器（Go 和 make）上可獨立嘗試：

    sh examples/run_threshold_mldsa_upstream.sh

下一步測量真實三方工作階段、金鑰產生、線上/離線通訊量與延遲、失敗復原、完整見證大小及共識驗證；分別評估門檻 ML-DSA 與雜湊後端，再整合共享策略。本測試不代表安全性證明或主網可用。

## 參考資料

- [BIP-340](https://bips.dev/340/) and [RFC 9591 (FROST)](https://www.rfc-editor.org/rfc/rfc9591.html)
- [FIPS 204 (ML-DSA)](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 (SLH-DSA)](https://csrc.nist.gov/pubs/fips/205/final)
- [Mithril — NIST MPTS 2026](https://csrc.nist.gov/Events/2026/mpts2026)
- [Threshold ML-DSA source, pinned upstream revision](https://github.com/Threshold-ML-DSA/Threshold-ML-DSA/tree/4b73be5fe54dd9e48f0339604e26cd9a60006523)
- [Quorus — USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
- [Project Eleven — SPHINCS-like and SPHINCS-G benchmarks](https://research.projecteleven.com/articles/sphincs-g-benchmarks)
