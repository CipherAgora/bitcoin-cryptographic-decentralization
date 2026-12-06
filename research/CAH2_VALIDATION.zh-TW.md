# CAH2 本機驗證 — v0.5

[English](CAH2_VALIDATION.md) · [简体中文](CAH2_VALIDATION.zh-CN.md) · [繁體中文](CAH2_VALIDATION.zh-TW.md)

**語言說明：** 英文原版為權威技術版本。

環境：本機 Python、OpenSSL 3.5.5 CLI（pkg-config 開發函式庫 3.5.7）、g++ 14.2.0、C++17 -O2。執行容器無法解析 GitHub DNS。共用編解碼器、C++ 憑證產生器/驗證器、Python 驅動及本機會話管控模組於本機編寫執行；發布前核對精確原始碼 SHA-256。未執行原儲存庫完整檢出。

指令：`python3 shared/test_cah2.py`（上傳前本機原始碼）。

| 檢查 | 結果 |
|---|---|
| 真實 ML-DSA-65 + SLH-DSA-128s/f，平行或逆序鏈式 | 8 個有效憑證，兩種語言均驗證 |
| 截斷/尾隨、模式/magic/上下文/承諾/ID/簽章變更 | 64 個變異案例，兩種驗證器均拒絕（128 次拒絕檢查） |
| 錯誤長度/承諾不得呼叫 Python 密碼學回呼 | 16 項通過 |
| 模擬一個必要家族失效，另一家族真實驗證 | 16 項 Python 檢查通過 |
| 無效註冊表選擇 | 5 項 Python 拒絕 |
| 本機會話管控 | Python 拒絕錯誤訊息、重複槽位、中止後請求；C++ 拒絕重複槽位、中止後請求 |

原始執行輸出及原始碼 SHA-256（保留英文原樣）：

```
py 3-0 13157 bytes PASS
py 3-1 13157 bytes PASS
py 4-0 22389 bytes PASS
py 4-1 22389 bytes PASS
cpp-fixtures 3-0 13157 bytes PASS
cpp-fixtures 3-1 13157 bytes PASS
cpp-fixtures 4-0 22389 bytes PASS
cpp-fixtures 4-1 22389 bytes PASS
Valid fixtures 8; dual-verifier mutation cases 64; early-reject checks 16; single-family failure simulations 16
Python local session gate PASS
C++ local session gate PASS
```

```
716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
6056eff826353fc5b65c978d91f5d4a3d7db73af857b222eb6aab6eff01d0a31  research/shared/cah2.hpp
21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py
d0d17c560482abf34ba0b877eda11ea479ca39ff30c0bdb1d581c69945d01f29  research/shared/test_cah2.cpp
ff6aa21f2e347438a512c20ec9a922325a089175fc0c2ae35c25d544c4e5060f  research/multi-algorithm-mpc/examples/approval_session.py
1b5c3bb364724c12f9fb9de347945ccc7029898a63eeb213f2d5120ee1c5816c  research/multi-algorithm-mpc/examples/approval_session.hpp
```

模擬失陷是讓一個後端接受任意簽章的策略語義測試，不是真實密碼分析。8 個憑證僅涵蓋兩個 PQ 家族。獨立 Schnorr/門限轉接程式及儲存庫完整指令碼仍須檢出後編譯執行。未聲稱新的延遲或手續費量測、分散式 PQ MPC、共識驗證或形式化安全證明。
