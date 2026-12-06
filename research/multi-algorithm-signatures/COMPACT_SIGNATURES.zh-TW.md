# 緊湊型多演算法簽章與 MPC

[English](COMPACT_SIGNATURES.md) · [简体中文](COMPACT_SIGNATURES.zh-CN.md) · [繁體中文](COMPACT_SIGNATURES.zh-TW.md)

v0.7 研究路線，不改變 CAH2 註冊表。以完整公鑰、簽章、協定標頭大小為準，而非只計算簽章。

| 演算法 | 公鑰 B | 簽章 B |
| --- | ---: | ---: |
| Schnorr | 32 | 64 |
| ML-DSA-44 | 1312 | 2420 |
| ML-DSA-65 | 1952 | 3309 |
| Falcon-512（padded 假設） | 897 | 666 |
| SLH-DSA-128s | 32 | 7856 |
| SLH-DSA-128f | 32 | 17088 |

ML-DSA-44 與 Falcon 未接入 CAH2；FIPS 206 仍在開發，Falcon 不同編碼長度不同，不能將 666 B 視為通用上限。ML-DSA 與 Falcon 都屬格密碼學，不能自動視為完全獨立家族。關注 NIST 2026-05-14 第三輪候選 FAEST、HAWK、MAYO、MQOM、QR-UOV、SDitH、SNOVA、SQIsign、UOV，均需審查成熟度與安全性，不代表已標準化。

研究方向：小參數與緊湊家族（安全等級變化需明確）；嚴格編碼；跨輸入分攤、認證公鑰引用；安全原生聚合；抗量子證明聚合。批次驗證減少運算不等於壓縮位元組。證明系統新增共同安全假設，須綁定全部策略、公鑰、交易，並核算證明大小、驗證/產生成本及 DoS。公鑰雜湊承諾不會自動消除花費時的公鑰資料。不能用一般 Schnorr 聚合代表抗量子聯合安全。

雙演算法 1–3 KB、三演算法 2–5 KB 是中期目標；維持 400 萬 WU 下 3,000 筆簡化交易，完整憑證目標約 750–779 B。尚未實作。Schnorr + Falcon 假設憑證 1667 B，僅有一個抗量子家族；三演算法含 Falcon 與 SLH-DSA-128s 為 9556 B；CAH2 雙 PQ 為 13157 B。不可將減少演算法視為等價安全壓縮。門限簽章若與標準簽章相同，提高門限不會增加該家族的鏈上大小，但增加鏈下成本。

[擴容模型](../post-quantum-scaling/README.zh-TW.md)；[英文詳情與參考文獻](COMPACT_SIGNATURES.md)。本次沒有新增演算法實作或效能實測。
