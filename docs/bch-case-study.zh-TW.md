# 比特幣現金（BCH）：密碼學敏捷性工程案例

**CipherAgora · v0.14 · 獨立案例研究**

[English](bch-case-study.md) · [简体中文](bch-case-study.zh-CN.md) · [繁體中文](bch-case-study.zh-TW.md) · [主文档](../README.zh-TW.md)

## 一、證據與成熟度（截至 2026 年 12 月 6 日）

| 機制 | 已報告或擬議能力 | 成熟度 |
|---|---|---|
| BCH 既有簽章驗證 | secp256k1 的 ECDSA 與 Schnorr | 主網既有規則，仍屬同一數學體系 |
| SPHINCS+ P2SH32 金庫 | 12 月 4 日，mainnet_pat 報告在既有腳本規則下建立並花費 1,243 位元組的雜湊簽章合約；二手報導交易約 9.3 KB、手續費 10,500 聰。[2,4,6] | 已報告主網實驗，非原生抗量子簽章啟用 |
| CHIP-2026-06 | 共識定義的簽章分派、獨立與混合簽章、重用 P2PKH。[1,5] | 草案與原型，已有混合簽章測試網報導，非原生主網啟用 |
| CHIP-2026-12 | 提前承諾與面向舊資產的挑戰式復原路徑。[3] | 草案，擬議未來共識規則 |

本研究核對了公開開發者報告及可檢索的提案文字，未自行重放交易、複驗完整驗證器或執行獨立安全稽核。區塊瀏覽器交易 ID、最新錢包與稽核涵蓋情況未獲獨立核實；主網實驗討論串及 12 月測試網貼文無法完整開啟，測試網資訊來自二手報導。不宣稱已確定啟用日期或正式錢包就緒。腳本實驗無需新增共識規則，但原生 CHIP-2026-06 和復原規則需要共識升級。實驗性合約不構成資金託管建議。

## 二、通用簽章分派與地址互操作

CHIP-2026-06 的重點是可擴展驗證介面，而非永久選定某種抗量子演算法。編碼公鑰首位元組標識獲共識核准的演算法，節點確定性地呼叫對應驗證器。草案考慮 secp256k1、基於雜湊的 SLH-DSA（SPHINCS+ 系列）及基於格的 Falcon/FN-DSA，傾向優先評估 SPHINCS+ 與混合授權。組合授權要求兩個組成簽章均通過驗證，可以重用普通 P2PKH 輸出語法及 HASH160 承諾。[1]

本研究的理解：統一地址格式不意味著不同公鑰使用同一個地址，也不意味著舊錢包自動相容。新演算法標識、準確參數、規範編碼、交易綁定、驗證資源限制與啟用規則均須由共識定義。共享承諾與摘要函式仍屬共同依賴；160 位元地址承諾需要獨立的抗量子安全評估。原生分派不是任意動態安裝密碼學驗證程式碼。

## 三、危機之前準備遷移

CHIP-2026-12 提議提前發布經簽章認證的鏈上承諾，在密碼學失效後透過挑戰機制優先考慮更早的有效承諾。該機制與演算法註冊機制結合，旨在因應量子突破及未來抗量子演算法本身失效的情況。[3]

本研究的理解：提前紀錄並認證的遷移目標或復原承諾，可以降低演算法失效後的搶先爭奪風險。但復原需要獲採用的共識規則、可靠的原所有權與目標綁定、防重放、防搶跑、阻斷服務及重組防護和合理的挑戰期。承諾時間早本身不證明所有權，市場訊號亦然。未準備適當承諾的資產並非自動可復原，應區別繼續保留、合法遷移、暫時限制與可選退役。

## 四、對密碼學去中心化的啟發

- **節點：** 同一套共識有效性規則，確定性驗證所有獲核准的演算法。
- **使用者：** 自由選擇已啟用的簽章策略，包括獨立審查的混合策略；不強制替換仍有效的演算法。
- **市場：** 促進開放實驗、獨立審查和跨鏈相互學習；費用、使用率與流行程度是研究訊號，不是安全證明。
- **協議：** 將新增演算法、錢包相容、既有資產遷移與可選退役分開設計；提前準備可用替代方案。

腳本驗證與原生註冊機制互補而非等價，可擴展虛擬機也是值得研究的架構。資源計價、抗阻斷服務限制、規範編碼、共同依賴、金鑰管理、簽章裝置與錢包支援、可重現的跨實作測試共同決定使用者是否擁有實際的選擇自由。AND 混合授權要求各組成簽章均可用，OR 授權則可能受最弱路徑影響。

BCH 兩項提案涉及簽章與資產遷移，不涉及多種挖礦演算法。這些進展不證明任何一種貨幣必然獲勝，也不證明橢圓曲線密碼學已破解。它們是獨立研究先例，而非對本計畫的背書或研究優先權主張。

## 五、對 Bitcoin 的專項研究問題

針對 Bitcoin，研究經共識啟用的驗證器註冊機制或版本化見證／腳本擴展，以及相容性與歷史驗證測試。BCH 的 P2SH32 執行環境、資源限制、P2PKH 行為與硬分叉政策並不等於 Bitcoin，不能將 BCH 腳本直接複製到 BTC。評估 Bitcoin 的見證和腳本限制、啟用語義、簽章快取域分離、PSBT 與描述符、已注資輸出的所有權保護遷移。保留獨立的多挖礦演算法研究方向。本案例不意味著 Bitcoin 已實作或部署相關功能。

## 參考資料

1. [CHIP-2026-06: Post-Quantum and Hybrid Signatures — draft specification](https://gitlab.com/mainnet-pat/chip-2026-06-generic-sigs), with [developer discussion](https://bitcoincashresearch.org/t/chip-2026-06-post-quantum-and-hybrid-signatures/1864) and [BCHN prototype branch](https://gitlab.com/mainnet-pat/bitcoin-cash-node/-/tree/generic_sig).
2. [December 4, 2026: developer's SPHINCS+ mainnet vault report](https://bitcoincashresearch.org/t/postquantum-vault-based-on-sphincs-possible-right-now/2735).
3. [CHIP-2026-12: Quantum-Resistant Bitcoin Cash — draft v0.2](https://gitlab.com/0353F40E/pqcm), with [developer discussion](https://bitcoincashresearch.org/t/chip-2026-12-quantum-resistant-bitcoin-cash-a-challenge-based-transition-protocol/2732).
4. [December 5, 2026: transaction size and fee report (secondary)](https://www.gate.com/news/detail/bch-developer-completes-quantum-resistant-signature-spending-on-mainnet-26097077).
5. [December 4, 2026: hybrid signature testnet report (secondary)](https://coinmarketcal.com/event/post-quantum-testnet-launch-55797805-1).
6. [December 5, 2026: CertiK migration changelog (secondary)](https://www.certik.com/post-quantum/changelog).
