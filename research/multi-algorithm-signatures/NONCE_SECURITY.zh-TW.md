# 一般多演算法簽章：Nonce 與長期金鑰安全

[English](NONCE_SECURITY.md) · [简体中文](NONCE_SECURITY.zh-CN.md)

**語言範圍：** 本頁為繁體中文濃縮導讀，並非逐段完整譯本。完整技術細節、安全前提及測試限制以[英文版](NONCE_SECURITY.md)為準。

v0.7，研究設計。一般 ECDSA/Schnorr 同金鑰不同訊息重複有效 nonce 或部分洩漏可能導致私鑰洩漏。BIP-340 合成 nonce 綁定私鑰、公鑰、訊息與輔助亂數；外部輔助輸入相同不等於有效 nonce 相同。建議使用標準確定性/增強亂數化簽章、審查過的恆定時間函式庫，各家族獨立金鑰、獨立亂數源；不跨演算法共用秘密，不將單簽 nonce 派生移植至 MPC。ML-DSA、SLH-DSA 須依各自 FIPS 標準防範取樣、側通道和故障問題。

允許長期穩定金鑰；按風險遷移，舊 UTXO 必須合法遷移才受新金鑰保護。計畫最佳化一般 C++ Schnorr 隨機純量實作，加入標準向量、恆定輔助輸入、亂數故障、錯誤簽章及中止測試；本次尚未修改簽章程式或執行上述測試。

[完整英文方案](NONCE_SECURITY.md) · [MPC 與鏈上相容性](../multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.zh-TW.md)。
