# v0.6 本機驗證：分片刷新與公開承諾日誌

[English](LONG_TERM_KEY_SECURITY_VALIDATION.md) · [简体中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-CN.md) · [繁體中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。

**2026-12-06。** Python 3.13.5、g++ 14.2.0、OpenSSL CLI 3.5.5、pkg-config 開發函式庫 3.5.7。原紀錄為新編寫檔案本機執行，GitHub DNS 不可用，未完整檢出。獨立模型非整合門限或分散式安全測試。

## 初始刷新與日誌實驗

於 MPC 目錄執行刷新 Python/C++ 及 nonce 日誌示例，指令與輸出見下方原始紀錄。實際 secp256k1 點運算及新亂數純量；五個週期三種雙人組合公鑰不變，15 次公鑰檢查、15 次混合 epoch 拒絕、5 次竄改拒絕（每語言）。Python 混合新舊公開分片與不同標籤，C++ 拒絕不同標籤；非移動攻擊者安全證明，初始實驗未測刷新後簽章。秘密同行程，可信初始化，無安全抹除保證；一次遮罩在任意刷新觀察下不安全。

SQLite 檢查重複登記、錯誤 epoch、重複消耗、登記提交後子行程異常退出、復原銷毀及重複拒絕；獨立空資料庫模擬舊狀態仍接受舊 ID，說明純本機持久化不防回滾。未測試實體斷電、真實秘密 nonce、硬體防回滾、並行行程壓力、整合簽章或分散式認證。未聲稱新延遲、完整 PQ 門限、主動安全證明或主網部署。

## 新增實際簽章與輪換測試

本機 PYTHONPATH 指向 SHA-256 相符的 shared/cah2.py、shared/test_cah2.py；儲存庫指令碼使用相對路徑。兩種語言均驗證 BIP-340 向量 0，五個新週期各三種 2-of-3 組合實際產生簽章，合計 30 份；30 次訊息變更拒絕。Python 每次授權在部分簽章前登記/消耗四個 nonce 點身分，用 x 座標保守識別相反點重用，共 60 筆紀錄。八執行緒獨立 SQLite 連線競爭各僅一勝；初始整合出現跨執行緒連線錯誤，改為工作執行緒自有連線後重跑。兩套新舊獨立策略均驗證真實三家族憑證，交叉承諾均拒絕；合成授權，非真實 UTXO 遷移；PQ 完整金鑰，非 PQ 門限。C++ 未接持久化日誌。

Mithril 上游因 DNS 失敗未建置/量測；C++ 日誌、斷電防回滾、完整分散式主動協定、ML-DSA/SLH-DSA 門限及錢包仍待完成。重現封裝已提供，原紀錄稱組成指令本機執行，非完整檢出。

## 原始指令、輸出及 SHA-256（不翻譯）

```text
python3 examples/refresh_model.py
    g++ -std=c++17 -O2 examples/refresh_model.cpp -o /tmp/cah-refresh $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh
    python3 examples/nonce_journal.py
    5 refresh epochs; 15 public-key checks; 15 mixed-epoch rejects; 5 tamper rejects PASS
    Persistent reserve/consume, cross-epoch duplicate, crash recovery burn PASS
    Rollback limitation reproduced: older state accepted old ID; independent anchor required
    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  examples/nonce_journal.py
    python3 examples/test_refresh_signing.py
    g++ -std=c++17 -O2 examples/test_refresh_signing.cpp -o /tmp/cah-refresh-sign $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh-sign
    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected; 60 individual nonce records consumed; reserve and consume races: 1/8 each PASS
    2 real three-family CAH2 witnesses verified; 2 cross-policy rejections PASS (PQ full keys; no real UTXO migration)
    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected PASS (no C++ durable journal)
    71de327d64257c1950313792d3e8af8c9181f20609cfb2890aac1378f0af006a  research/multi-algorithm-mpc/examples/test_refresh_signing.py
    83ae3d03bebe618f7749cd6802550f941f0f581343f78a2d7555f157e5f2cfd6  research/multi-algorithm-mpc/examples/test_refresh_signing.cpp
    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  research/multi-algorithm-mpc/examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  research/multi-algorithm-mpc/examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  research/multi-algorithm-mpc/examples/nonce_journal.py
    716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
    21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py
```

以上保留既有實驗紀錄，並非本次翻譯重新執行。詳見 [英文完整紀錄](LONG_TERM_KEY_SECURITY_VALIDATION.md)；[安全設計](LONG_TERM_KEY_SECURITY.zh-TW.md)。
