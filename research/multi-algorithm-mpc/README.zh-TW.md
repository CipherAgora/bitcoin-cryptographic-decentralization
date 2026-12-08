# 多演算法 MPC：異構門限聯合授權

**v0.7 — [長期金鑰與鏈上相容性](CUSTODY_AND_COMPATIBILITY.zh-TW.md)：** 異構多簽與每家族 MPC、按風險可選刷新輪換、鏈下相容邊界、一般簽章 nonce 與緊湊擴容。不強制定期刷新，不自動降級。

**新增實測：** Python/C++ 共 30 份刷新後真實 Schnorr 簽章、30 次錯誤訊息拒絕，Python 60 條 nonce 紀錄、8 路競爭各單一成功；兩份獨立三演算法 CAH2 策略憑證驗證通過並拒絕交叉承諾。PQ 仍非門限。[測試紀錄](LONG_TERM_KEY_SECURITY_VALIDATION.md)。

**v0.6 — MPC 長期金鑰安全：** [方案與可行性研究](LONG_TERM_KEY_SECURITY.zh-TW.md) · [本機測試](LONG_TERM_KEY_SECURITY_VALIDATION.md)。獨立金鑰、一次性會話、持久化 nonce、分片刷新及合法金鑰輪換；Python/C++ 刷新數學及 Python 日誌模型本機通過，未完成真正主動安全或分散式抗量子門限。

**v0.5 CAH2：** [可選擇演算法與有界驗證](../CAH2_SPEC.zh-TW.md) · [本機測試](../CAH2_VALIDATION.md) · [Python](examples/cah2_demo.py) · [C++](examples/cah2_demo.cpp)。保留 CAH1；資金鎖定前承諾兩種或三種不同家族。真實雙 PQ 簽章共用核心的跨語言測試通過，儲存庫轉接程式整套執行尚未核實。MPC 會話與 PQ 門限限制詳見規範。

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [普通簽章研究](../multi-algorithm-signatures/README.zh-TW.md)

**語言範圍：** 本頁為繁體中文濃縮導讀，並非逐段完整譯本。完整技術細節、安全前提及測試限制以[英文版](README.md)為準。

**v0.4 獨立研究草案，英文為主。** 分散私鑰控制權與密碼學安全假設。

每個家族獨立使用門限金鑰，三個參與者持有 A1/B1/C1、A2/B2/C2、A3/B3/C3。示例各家族 2-of-3，分別產生一個標準簽章，最終拼接，鏈上全部驗證。不能跨數學結構相加分片，不能用普通 64 位元組 Schnorr 簽章代表抗量子授權。參與者需獨立確認交易，綁定身分、金鑰、會話、nonce 承諾及策略。

| 後端 | Python 與 C++ |
| --- | --- |
| Schnorr 2-of-3 | 同行程真實分片運算 |
| ML-DSA-65 | 完整本機金鑰 |
| SLH-DSA | 完整本機金鑰 |
| 三演算法分散式 MPC | 未實作 |
| 跨演算法原生壓縮 | 未實作 |

Schnorr 示例採用可信發牌者 Shamir 分片、雙 nonce 承諾、Lagrange 權重、奇偶校正及部分/最終驗證；程式包含三個雙人組合及單人拒絕測試。非正式 FROST、DKG、惡意安全或分散式實作。嚴格檢查演算法類型、參數、長度、策略、交易及全部簽章，新增冒充及額外簽章拒絕測試。

舊 C++ 部分門限 128f 簽章/驗證 22.743/2.198 ms，128s 388.450/1.626 ms，非完整網路 MPC。上游 ML-DSA 門限指令碼未執行或整合；SLH-DSA 門限仍需研究。下一步：接入審查過的後端、DKG、認證通訊、防 nonce 重用/回滾、分片更新復原、惡意參與者安全及實際網路效能測試。任一家族失去門限會阻止花費。聚合證明會新增安全依賴，尚未證明能壓縮簽章。

## v0.4 優化：統一鏈上驗證

普通簽章與 MPC 共用 [CAH1 研究格式](../HYBRID_WIRE.md)，鏈上無須區分私鑰是否由 MPC 控制。平行為基線，鏈式使用固定長度 SHA-512 摘要，每個待簽訊息 91 位元組，避免逐層累積原始訊息。固定公鑰槽位、嚴格簽章長度、策略承諾及有界解析；快速/小體積完整示例酬載 22,483/13,251 位元組，不含實際 BTC 編碼開銷，減少約 41.1%，不減少必要演算法。SHA-512 是共同安全依賴。Python/C++ 目標統一格式，附公開測試憑證匯出/匯入及[跨語言測試指令碼](../test_hybrid_wire.sh)。本機已驗證 PQ 原語及摘要測試向量，尚未完整重跑儲存庫四份修訂程式。v0.3 輸出不相容 CAH1，真實共識升級與遷移仍須獨立研究。

Schnorr 示例還在可信初始化時快取公開驗證分片及固定子集的 Lagrange 權重。每次簽章仍使用全新 nonce、綁定會話、部分及最終驗證。各家族平行執行，預處理、流量、DKG、認證與防回滾的一次性狀態須單獨測試；兩個 PQ 後端仍為本機完整金鑰，並非完整分散式 MPC。鏈上不能從標準簽章判斷是否使用 MPC。


**獨立交叉驗證：** 本機另行重建 Python/C++ 測試工具，兩種語言各產生六份真實 CAH1 憑證，涵蓋平行、鏈式、本機門限 Schnorr 及兩種 SLH 參數，跨語言共 12 份通過，並拒絕六類竄改。此為格式與演算法邏輯的獨立測試，非儲存庫四份完整程式的直接執行。見[測試紀錄](../CAH1_VALIDATION.md)。


## 執行

```sh
python3 examples/mpc_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/mpc_signature.cpp -o /tmp/mpc_signature $(pkg-config --cflags --libs openssl)
/tmp/mpc_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 及 C++17。修訂版未完成端到端重跑；兩種語言均以 CAH1 為目標，互通測試尚未完整執行。非 Bitcoin 真實交易，不得用於真實資產。詳見[英文版](README.md)。
