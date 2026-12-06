# 多演算法 MPC：異構門限聯合授權

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [普通簽章研究](../multi-algorithm-signatures/README.zh-TW.md)

**v0.3 獨立研究草案，英文為主。** 分散私鑰控制權與密碼學安全假設。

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

## 執行

```sh
python3 examples/mpc_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/mpc_signature.cpp -o /tmp/mpc_signature $(pkg-config --cflags --libs openssl)
/tmp/mpc_signature 3
```

需要 Python 3.9+、OpenSSL 3.5+ 及 C++17。修訂版未完成端到端重跑；兩種語言示範編碼尚不互通。非 Bitcoin 真實交易，不得用於真實資產。詳見[英文版](README.md)。
