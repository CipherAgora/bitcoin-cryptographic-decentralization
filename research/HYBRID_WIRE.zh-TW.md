# CAH1：共用混合授權研究線格式（v0.4）

[English](HYBRID_WIRE.md) · [简体中文](HYBRID_WIRE.zh-CN.md) · [繁體中文](HYBRID_WIRE.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。

**僅供研究；非 BIP、共識見證程式、安全證明或正式錢包。** 獨立簽章與門限簽章採相同鏈上授權語義；不承諾 MPC 旗標，因為公開驗證無法證明金鑰託管拓撲。

## 緊湊正規格式

位元組為字面值；所有框架整數為無號大端序。固定策略 P：

| 欄位 | 位元組 |
|---|---:|
| ASCII CAH1 magic/版本 | 4 |
| 模式：0 平行、1 鏈式 | 1 |
| 參數：0 ML-DSA-65 + SLH-SHA2-128f；1 ML-DSA-65 + SLH-SHA2-128s | 1 |
| BIP-340 x-only 公鑰 | 32 |
| ML-DSA-65 原始公鑰 | 1952 |
| SLH-DSA 原始公鑰 | 32 |

P 長 2022 B；C = SHA-256(P)，未來由實際被花費輸出獨立取得。OpenSSL 本機介面採精確 DER SPKI；線格式用原始金鑰重建對應 OID 及不含參數的 DER 前綴。僅兩個固定參數組態，未來增加需共識審查與新識別碼，不允許動態替換或選用組件。

W = P || Schnorr64 || ML-DSA3309 || SLH-DSA17088（0）或 SLH-DSA7856（1），精確 22483/13251 B。拒絕尾隨、重複、無效版本/模式/參數、錯誤編碼、錯誤承諾或任一簽章未通過。先檢查長度（示例交易上下文 ≤1 MiB、見證 ≤22483 B），後昂貴驗證。權威承諾來自外部 UTXO，不可信任見證自行宣告。

## 固定長度簽章上下文

E(fields) 對每欄位串接 u32be(length(field)) || field。M 為獨立建構的授權上下文；示例用合成位元組。真實 Bitcoin 須綁定網路、prevouts、金額、指令碼、輸入索引、目的地、版本、sequence、locktime，不簽署見證本身。

```text
D0 = SHA-512(E("CAH1/context", P, M)).
For slot i=0,1,2, Mi = E("CAH1/component", one-byte i, Di) (91 bytes).
For parallel, Di = D0 throughout. For cascade, D(i+1) = SHA-512(E("CAH1/step", Di, one-byte i, Si)). Do not execute the unused last step.
```

每組件 Mi 長 91 B；平行共用 D0，鏈式前一簽章進入下一摘要；末尾未用步驟不執行。BIP-340 用標記 SHA-256 "BTC-hybrid-demo/BIP340" 處理 Mi，PQ 以 Mi 呼叫純標準簽章 API（非 HashML-DSA/HashSLH-DSA）。各演算法每次授權簽一次。固定摘要降低複製成本，不壓縮簽章。SHA-512 和 SHA-256 是共同安全依賴，不可相加安全位元；分析量子碰撞/第二原像、金鑰產生、實作和降級路徑。變更承諾需合法遷移。平行為基線，鏈式綁定前簽章但未證明更安全。

## 已知答案向量（僅結構）

mode=1，profile=1，生成元 x-only 公鑰，PQ 虛擬金鑰為 1952 和 32 個零位元組，M=ASCII wire-kat；非有效密碼學授權。原始向量：

- P length 2022; commitment: 53e5745c68f8ba32434b102fc1efd2f2c54b7af318039b2a8e22ba74271c6feb
- D0: ae786159c9a69693dd4f6a349a66876bc50e7d2244d9861afabbb041451eb3fc00731e3a69e4f981732f423eb26310e4d17b18afafafc2e430d644884521a826
- M0 length 91.
- D1 with S0=64 zero bytes: 19a5588dae15bb03bf843b1364bcb04afebe231a11b9cd0e83ea381b4c372e7afcedf16ee1bfac02d0054a89fde00caa4f8690a41707a118bbb8eec34c8b710d
- Profile 1 W length 13251.

本機 Python/OpenSSL 3.5.5 驗證摘要與真實 PQ 簽章長度 3309/17088/7856；非儲存庫四轉接程式實測。獨立 Python/C++ 框架跨驗 12 份憑證（各六），測試三種雙人門限組合，拒絕單人及截斷/尾隨/模式/標頭/上下文/承諾異常。詳見 [獨立紀錄](CAH1_VALIDATION.zh-TW.md)；示例提供向量與公開憑證匯入/匯出。

## Bitcoin 成本（假設、未部署）

| 參數 | 簽章 B | 策略 B | 完整 B | 僅見證 vB（假設 1 WU/B） |
|---|---:|---:|---:|---:|
| 快速 | 20461 | 2022 | 22483 | 5621 |
| 小體積 | 11229 | 2022 | 13251 | 3313 |

小體積減少完整格式約 41.1%、簽章約 45.1%。兩個雜湊參數均類別 1，操作效能及安全餘裕不同；不含真實交易、框架、指令碼/承諾、其他輸入等。10 sat/vB 的僅見證示例 56210/33130 sat，非實際報價。原生格式須共識啟用、確定性資源計量、無效輸入成本邊界、處理 520 B 堆疊項；禁止未知金鑰/OP_SUCCESS 或弱 key path 繞過。評估公鑰重複揭露、UTXO、吞吐及 DoS；不可為節省位元組減少必要演算法。跨家族證明聚合仍待研究。

## 互通測試計畫

研究目錄執行 `sh test_hybrid_wire.sh`（Python 3.9+、C++17、OpenSSL 3.5+ 含標頭檔及 PQ provider）。建置兩 C++ 示例，雙語言產生公開憑證，兩驗證器驗證有效憑證並拒絕錯誤上下文、承諾、格式。不匯出私鑰；MPC 和一般平行共用語義，鏈式承諾不同。未聲稱儲存庫完整執行。

## MPC 特定最佳化

快取公開驗證分片及固定 2-of-3 插值權重；不重建秘密、不重用 nonce、不預簽交易。每會話重算承諾、綁定因子、挑戰、部分簽章及最終驗證。分散式公開分片須經認證 VSS/DKG；權重公開。平行家族降低依賴延遲，本機時間不代表 WAN。真實實作需獨立批准交易與會話、惡意安全、持久化單次 nonce、中止/回滾、刷新、備份、通訊及獨立審查的 PQ 門限後端。預處理須量測記憶體、流量、有效期及防重用。SLH-DSA 標準門限及 ML-DSA 整合未實作；單獨 Schnorr 不是 PQ 混合見證。
