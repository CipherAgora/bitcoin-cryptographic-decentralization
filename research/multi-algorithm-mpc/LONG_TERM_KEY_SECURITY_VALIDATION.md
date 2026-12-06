# v0.6 Local validation: share refresh and public commitment journal

[English](LONG_TERM_KEY_SECURITY_VALIDATION.md) · [简体中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-CN.md) · [繁體中文](LONG_TERM_KEY_SECURITY_VALIDATION.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

**2026-12-06.** Python 3.13.5; g++ 14.2.0; OpenSSL CLI 3.5.5, development library pkg-config 3.5.7. Newly authored files ran locally; GitHub DNS unavailable for a full repository checkout. These are standalone models, not integrated threshold signing or distributed security tests.

Run from the MPC directory:

    python3 examples/refresh_model.py
    g++ -std=c++17 -O2 examples/refresh_model.cpp -o /tmp/cah-refresh $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh
    python3 examples/nonce_journal.py

Actual output (both refresh languages):

    5 refresh epochs; 15 public-key checks; 15 mixed-epoch rejects; 5 tamper rejects PASS

Both use real secp256k1 point arithmetic and fresh random scalar refresh contributions; all 3 two-party public interpolation combinations maintain the same original group point over 5 refreshes. The Python test passes a mixed old/current public-share set with different epoch labels; C++ checks rejection of different labels. These are honest-code epoch checks, not a security proof against a mobile attacker, and do not test post-refresh signatures. All secret material is in one process; trusted setup, no secure erasure guarantee. The simple degree-one mask is not secure under arbitrary observation of refresh transitions.

Python journal output:

    Persistent reserve/consume, cross-epoch duplicate, crash recovery burn PASS
    Rollback limitation reproduced: older state accepted old ID; independent anchor required

The SQLite test checks a duplicate reservation, wrong epoch, duplicate consumption, abrupt child exit after committed reservation, recovery burn, and rejection of reuse. A separate empty database models an older pre-reservation state and accepts the old ID, demonstrating the limitation of purely local persistence. No physical power loss, real secret nonce, rollback-resistant hardware, concurrent process stress, integrated signer or distributed authentication was tested.

SHA-256 of local tested sources:

    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  examples/nonce_journal.py

No new latency benchmark, full ML-DSA/SLH-DSA threshold implementation, proactive cryptographic proof or mainnet deployment is claimed.

## Additional executed tests — actual signatures and rotation

Commands (from the MPC research directory):

    python3 examples/test_refresh_signing.py
    g++ -std=c++17 -O2 examples/test_refresh_signing.cpp -o /tmp/cah-refresh-sign $(pkg-config --cflags --libs openssl)
    /tmp/cah-refresh-sign

The local authoring environment used PYTHONPATH pointing to the local SHA-256-matched copies of shared/cah2.py and shared/test_cah2.py; the repository script uses the repository-relative path.

Actual output:

    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected; 60 individual nonce records consumed; reserve and consume races: 1/8 each PASS
    2 real three-family CAH2 witnesses verified; 2 cross-policy rejections PASS (PQ full keys; no real UTXO migration)
    15 post-refresh BIP340 signatures verified; 15 wrong messages rejected PASS (no C++ durable journal)

Both signers verify BIP-340 test vector 0. Across five new refresh epochs per language, every one of the three 2-of-3 subsets generates a real signature under the unchanged group public key; all 30 altered-message checks reject. This is distinct from the earlier public interpolation tests. Python records four nonce-point identities per authorization, using x coordinates to conservatively identify opposite-point reuse, before partial responses. The race tests use eight competing threads with independent SQLite connections. An initial CAH2 integration run exposed a SQLite cross-thread connection error; fixed with a worker-owned connection, and the complete Python test was rerun successfully. The old/new policy tests sign synthetic authorization bytes, not a real spend or migration; no security proof, production availability, or distributed PQ threshold is asserted.

The upstream Mithril repository could not be resolved by the local execution environment (git ls-remote returned "Could not resolve host: github.com"). It was not built or benchmarked. C++ durable nonce journal, physical power-loss/anti-rollback testing, complete distributed proactive protocol, ML-DSA/SLH-DSA threshold and wallet integration remain open.

SHA-256 verified before publication (all seven exact tested source files, including the shared core dependencies):

    71de327d64257c1950313792d3e8af8c9181f20609cfb2890aac1378f0af006a  research/multi-algorithm-mpc/examples/test_refresh_signing.py
    83ae3d03bebe618f7749cd6802550f941f0f581343f78a2d7555f157e5f2cfd6  research/multi-algorithm-mpc/examples/test_refresh_signing.cpp
    a9b2838f3f47fe0ba8ca7db13c4b971e4e9327238df747ce9c4d52ddd0837cba  research/multi-algorithm-mpc/examples/refresh_model.py
    e1c2e4c0b654bf34ab6761c0795a995f0138adc6729c7c90cdef87ebee344076  research/multi-algorithm-mpc/examples/refresh_model.cpp
    5051ac4a26924d40cd32b0f2c0ee1db9863df117fcbd1e41e759596935d06765  research/multi-algorithm-mpc/examples/nonce_journal.py
    716efe83ae1579c7ffd296865037782fbfc7868b9354ea99906047c576dccf8e  research/shared/cah2.py
    21fafaa298a03136269e89e2348bc37a5077400eb621062bd1c3c602309d0735  research/shared/test_cah2.py

The reproducibility wrapper is supplied; its constituent model/compile/test commands ran locally, not a complete GitHub checkout. 
