# 多演算法簽章：平行複合與單次鏈式簽章

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC 研究](../multi-algorithm-mpc/README.zh-TW.md)

**v0.3 獨立研究草案，英文為主，非正式 BIP 或主網實作。**

一個 UTXO 承諾完整授權策略，包括網路、版本、演算法 ID、參數、公鑰、順序及全部通過規則。示例：Schnorr/secp256k1、ML-DSA-65、SLH-DSA-128f/128s，各自獨立金鑰，每種演算法只簽一次。

- 平行：各演算法簽署綁定交易、完整策略與槽位的訊息，合併後全部驗證。
- 鏈式：A 簽交易及策略，B 再綁定 A 的簽章，C 再綁定前兩項。A→B→C，不回到 A；不是加密私鑰或公鑰派生。

節點必須從被花費輸出取得預期策略承諾，從實際交易及 prevout 構造訊息，驗證每個簽章，拒絕較弱的旁路。至少一個必要家族仍不可偽造、金鑰未洩漏且共用綁定與驗證安全時，破解其他演算法不足以授權新交易。安全位元不相加；鏈式並不自動優於平行。共同依賴與遺失必要金鑰仍有風險。

修正：嚴格演算法白名單、實際公鑰 DER OID 與長度、簽章長度、錯誤策略、交易竄改、額外/缺失/重排簽章及演算法冒充的負向測試。歷史 C++ 鏈式 128f 簽章/驗證 18.935/2.154 ms，128s 367.655/1.682 ms；簽章共 20,461/11,229 位元組，不含公鑰與編碼。舊結果非修訂版實測。

下一步：統一編碼、共識啟用、520 位元組限制、費用/區塊容量、正式證明、復原遷移及獨立稽核。真正跨演算法壓縮未實作。

## 執行

```sh
python3 examples/multi_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/multi_signature.cpp -o /tmp/multi_signature $(pkg-config --cflags --libs openssl)
/tmp/multi_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 及 C++17。修訂版未完成端到端重跑；兩種語言示範編碼尚不互通。非 Bitcoin 真實交易，不得用於真實資產。詳見[英文版](README.md)。
