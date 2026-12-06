# Multi-Algorithm Signatures — Parallel and Single-Pass Cascade

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC research](../multi-algorithm-mpc/README.md)

**v0.3 — Independent research only; English authoritative. Not a BIP, production wallet or deployed Bitcoin consensus.**

## Design

Bitcoin should outlive any algorithm; users should freely choose and combine independently reviewed, consensus-activated algorithms. Example: BIP-340 Schnorr/secp256k1, ML-DSA-65 (lattices), SLH-DSA-SHA2-128f/128s (hash-based), each with its own independently generated key. This is signing, not encryption or public-key-derived private keys.

Parallel: S_i = Sign_i(SK_i, Encode(domain, policy, M, slot_i)). Sign concurrently, then require A AND B AND C.

Single-pass cascade: T0 = Encode(domain, policy, M); S_i = Sign_i(SK_i, Encode(component, slot_i, T_(i-1))); T_i binds T_(i-1) and S_i. A → B → C, no circular dependency and each algorithm signs once. Witness is the ordered, canonically framed component signatures and policy opening. The verifier reconstructs the transcript and verifies every component, not just C.

Nested signatures bind earlier signature bytes but not necessarily later bytes, and do not automatically confer strong unforgeability, non-separability or stronger fresh-context security than correctly bound parallel all-of. Parallel is the reference baseline. A unified signature object is not a compact native aggregation.

## Size and historical performance

| Profile | Signature bytes (excluding public keys/framing) | Historical C++ cascade signing / verification |
| --- | ---: | ---: |
| 128f | 20,461 | 18.935 / 2.154 ms |
| 128s | 11,229 | 367.655 / 1.682 ms |

Historical v0.2, 11-run medians; no new timing. Ordinary parallel needs a like-for-like benchmark (old joint benchmark used threshold Schnorr). See [historical measurements](../cyclic-hybrid-signatures/CPP_MPC_BENCHMARKS.md).

## Validation and consensus

Commit the exact policy before funding: network/domain, protocol version, algorithm IDs and parameters, ordered keys and all-of rule. The verifier derives the expected commitment from the spent output and M from the actual transaction, prevouts, input index, amounts, scripts, outputs and other consensus-defined fields. No weaker path or unknown-key acceptance. Reject unsupported algorithms, wrong public-key type/OID, noncanonical DER, signature lengths, missing/extra/reordered signatures, modified transactions and commitment mismatch. A deliberately mislabeled ML-DSA key in an SLH slot is rejected even if a commitment to the malformed policy is supplied. Python uses exact SPKI DER prefixes and key lengths; C++ checks both those and OpenSSL's key type. Only the fixed demo profile is supported. Define a bounded canonical witness parser, resource accounting, block weight/fees, recovery/migration and interoperability before activation. New native validation is required; existing 520-byte stack element limit and Taproot key-path bypass need explicit design. No security proof, audit or mainnet support is claimed.

## Security assumptions

For a fresh unauthorized context, all required signatures must verify. If at least one required family remains unforgeable, its relevant secrets remain protected and transaction/policy binding and verifier are sound, that family still prevents unauthorized spending. This is a conditional reduction sketch, not a theorem for arbitrary correlated failures. Security bits are not additive. Shared hashes, entropy, hardware/software and backups can fail together. Losing a required key or quorum may lock funds. Migration must use valid authorization, never a silent weaker policy.

## Reproduction

Python 3.9+, OpenSSL 3.5+ (including PQ algorithms), C++17 and OpenSSL development headers.

```sh
python3 examples/multi_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/multi_signature.cpp -o /tmp/multi_signature $(pkg-config --cflags --libs openssl)
/tmp/multi_signature 3
```

Both examples sign synthetic contexts and use separate demonstration encodings, not a shared Bitcoin wire format. Revised full examples have not been compiled or executed in this update. Negative test code is included, not a claim of passing new tests. Never use the demo for real funds.

## References and next steps

[Security analysis](../cyclic-hybrid-signatures/SECURITY_ANALYSIS.md), [RFC 9794](https://www.rfc-editor.org/rfc/rfc9794.html), [BIP-340](https://bips.dev/340/), [BIP-342](https://bips.dev/342/), [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final). Next: formal combiner game, canonical shared wire/test vectors, adversarial failure simulations, invalid-input costs and fee/weight measurements.
