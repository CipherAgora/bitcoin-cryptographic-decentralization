# CAH1 local independent validation record

[English](CAH1_VALIDATION.md) · [简体中文](CAH1_VALIDATION.zh-CN.md) · [繁體中文](CAH1_VALIDATION.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

**Scope:** independent local reconstruction of the CAH1 encoding, signing and verification logic, not a clone/build of the revised repository files, not a benchmark or audit. GitHub DNS was unavailable in the local execution environment. Python and C++ harnesses used the same published format and real OpenSSL 3.5.5 ML-DSA/SLH-DSA operations; C++ was compiled with C++17 -O3. Python used independent educational curve arithmetic. Trusted-dealer Schnorr 2-of-3 only; PQ signatures used complete local keys. No private keys or live funds were used beyond ephemeral test keys.

## Results

- Canonical DER SPKI sizes: ML-DSA-65 = 1974 bytes; SLH-DSA-128f/s = 50 bytes. Signature lengths verified: 3309, 17088, 7856 bytes respectively.
- Structural/hash vector in [CAH1 spec](HYBRID_WIRE.md) reproduced using local Python SHA-256/SHA-512.
- Python generated six valid fixtures; C++ generated six valid fixtures.
- Each generator tested all three Schnorr 2-of-3 signer subsets and rejected a one-signer request.
- Opposite-language verifier accepted every fixture: 12/12.
- For each fixture, opposite-language verifier rejected six mutations: truncation, extra byte, mode substitution, wrong magic, changed context, and wrong expected commitment (72/72 rejection checks).
- The generated policy+signature payload sizes matched exactly.

| Generator | Verifier | Mode | 128f bytes | 128s bytes | Result |
| --- | --- | --- | ---: | ---: | --- |
| Python | C++ | Parallel | 22483 | 13251 | PASS both |
| Python | C++ | Cascade | 22483 | 13251 | PASS both |
| Python | C++ | Local threshold Schnorr + full-key PQ | 22483 | 13251 | PASS both |
| C++ | Python | Parallel | 22483 | 13251 | PASS both |
| C++ | Python | Cascade | 22483 | 13251 | PASS both |
| C++ | Python | Local threshold Schnorr + full-key PQ | 22483 | 13251 | PASS both |

These checks validate the specified byte layout and compatible primitive use in an independent harness. They do not establish that every line in the four repository examples compiles/runs or that the proposed cryptography is formally secure. The [repository cross-language test script](test_hybrid_wire.sh) is the reproducible next check against the exact committed code. No new measured signing latency, full distributed MPC, Bitcoin consensus compatibility, or production security is claimed.
