# CAH2 local validation — v0.5

[English](CAH2_VALIDATION.md) · [简体中文](CAH2_VALIDATION.zh-CN.md) · [繁體中文](CAH2_VALIDATION.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

Environment: local Python, OpenSSL 3.5.5 CLI (pkg-config 3.5.7 development library), g++ 14.2.0, C++17 -O2. GitHub DNS unavailable in the execution container. The shared codec, C++ fixture generator/verifier, Python test driver and local gate modules were authored and exercised locally; the exact source SHA-256 digests below were verified before publishing. No original repository checkout was executed.

Command: python3 shared/test_cah2.py (run against the locally authored shared files before upload).

| Check | Result |
| --- | --- |
| Real ML-DSA-65 + SLH-DSA-128s/f, parallel or reversed-order cascade | 8 valid fixtures, both Python and C++ verify |
| Truncated/trailing witness, changed mode/magic/context/commitment/ID/signature | 64 mutation cases, both verifiers rejected (128 rejection checks) |
| Wrong length or commitment must not invoke Python cryptographic callback | 16 checks passed |
| Simulated failure of exactly one required family, other remains real | 16 Python checks passed |
| Invalid registry choices | five Python cases rejected |
| Local session gate | Python rejected wrong message, repeated slot and post-abort request; C++ rejected repeated slot and post-abort request |

Actual output:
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

The compromise simulation intentionally lets one backend accept any signature; it is a policy-semantics test, not real cryptanalysis. Real signatures in these eight fixtures cover only the two PQ families. The separate CAH2 Schnorr/threshold integration adapters and exact repository-wide script remain to be compiled/run in a checkout. No new latency or Bitcoin fee measurement, distributed PQ MPC, consensus validation or formal security proof is claimed.

Source hashes (SHA-256 of UTF-8 file bytes):

```
716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
6056eff826353fc5b65c978d91f5d4a3d7db73af857b222eb6aab6eff01d0a31  research/shared/cah2.hpp
21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py
d0d17c560482abf34ba0b877eda11ea479ca39ff30c0bdb1d581c69945d01f29  research/shared/test_cah2.cpp
ff6aa21f2e347438a512c20ec9a922325a089175fc0c2ae35c25d544c4e5060f  research/multi-algorithm-mpc/examples/approval_session.py
1b5c3bb364724c12f9fb9de347945ccc7029898a63eeb213f2d5120ee1c5816c  research/multi-algorithm-mpc/examples/approval_session.hpp
```
