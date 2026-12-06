# 多演算法簽章：平行複合與單次鏈式簽章

**v0.7 — 緊湊簽章與長期金鑰：** [緊湊簽章](COMPACT_SIGNATURES.zh-TW.md) · [一般簽章 nonce 安全](NONCE_SECURITY.zh-TW.md) · [擴容及礦機](../post-quantum-scaling/README.zh-TW.md)。研究設計，未新增簽章演算法或正式 nonce 實作。

**v0.5 CAH2：** [可選擇演算法與有界驗證](../CAH2_SPEC.zh-TW.md) · [本機測試](../CAH2_VALIDATION.md) · [Python](examples/cah2_demo.py) · [C++](examples/cah2_demo.cpp)。保留 CAH1；資金鎖定前承諾兩種或三種不同家族。真實雙 PQ 簽章共用核心的跨語言測試通過，儲存庫轉接程式整套執行尚未核實。MPC 會話與 PQ 門限限制詳見規範。

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC 研究](../multi-algorithm-mpc/README.zh-TW.md)

**v0.4 獨立研究草案，英文為主，非正式 BIP 或主網實作。**

一個 UTXO 承諾完整授權策略，包括網路、版本、演算法 ID、參數、公鑰、順序及全部通過規則。示例：Schnorr/secp256k1、ML-DSA-65、SLH-DSA-128f/128s，各自獨立金鑰，每種演算法只簽一次。

- 平行：各演算法簽署綁定交易、完整策略與槽位的訊息，合併後全部驗證。
- 鏈式：A 簽交易及策略，B 再綁定 A 的簽章，C 再綁定前兩項。A→B→C，不回到 A；不是加密私鑰或公鑰派生。

節點必須從被花費輸出取得預期策略承諾，從實際交易及 prevout 構造訊息，驗證每個簽章，拒絕較弱的旁路。至少一個必要家族仍不可偽造、金鑰未洩漏且共用綁定與驗證安全時，破解其他演算法不足以授權新交易。安全位元不相加；鏈式並不自動優於平行。共同依賴與遺失必要金鑰仍有風險。

修正：嚴格演算法白名單、實際公鑰 DER OID 與長度、簽章長度、錯誤策略、交易竄改、額外/缺失/重排簽章及演算法冒充的負向測試。歷史 C++ 鏈式 128f 簽章/驗證 18.935/2.154 ms，128s 367.655/1.682 ms；簽章共 20,461/11,229 位元組，不含公鑰與編碼。舊結果非修訂版實測。

下一步：統一編碼、共識啟用、520 位元組限制、費用/區塊容量、正式證明、復原遷移及獨立稽核。真正跨演算法壓縮未實作。

## v0.4 優化：統一鏈上驗證

普通簽章與 MPC 共用 [CAH1 研究格式](../HYBRID_WIRE.md)，鏈上無須區分私鑰是否由 MPC 控制。平行為基線，鏈式使用固定長度 SHA-512 摘要，每個待簽訊息 91 位元組，避免逐層累積原始訊息。固定公鑰槽位、嚴格簽章長度、策略承諾及有界解析；快速/小體積完整示例酬載 22,483/13,251 位元組，不含實際 BTC 編碼開銷，減少約 41.1%，不減少必要演算法。SHA-512 是共同安全依賴。Python/C++ 目標統一格式，附公開測試憑證匯出/匯入及[跨語言測試指令碼](../test_hybrid_wire.sh)。本機已驗證 PQ 原語及摘要測試向量，尚未完整重跑儲存庫四份修訂程式。v0.3 輸出不相容 CAH1，真實共識升級與遷移仍須獨立研究。


**獨立交叉驗證：** 本機另行重建 Python/C++ 測試工具，兩種語言各產生六份真實 CAH1 憑證，涵蓋平行、鏈式、本機門限 Schnorr 及兩種 SLH 參數，跨語言共 12 份通過，並拒絕六類竄改。此為格式與演算法邏輯的獨立測試，非儲存庫四份完整程式的直接執行。見[測試紀錄](../CAH1_VALIDATION.md)。


## 執行

```sh
python3 examples/multi_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/multi_signature.cpp -o /tmp/multi_signature $(pkg-config --cflags --libs openssl)
/tmp/multi_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 及 C++17。修訂版未完成端到端重跑；兩種語言均以 CAH1 為目標，互通測試尚未完整執行。非 Bitcoin 真實交易，不得用於真實資產。詳見[英文版](README.md)。
