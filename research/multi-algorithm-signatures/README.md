# Multi-Algorithm Signatures — Parallel and Single-Pass Cascade

**v0.7 — Compact signatures and stable-key custody:** [Compact signature roadmap](COMPACT_SIGNATURES.md) · [Ordinary nonce security](NONCE_SECURITY.md) · [Scaling and hardware](../post-quantum-scaling/README.md). Design research; no new signature algorithm or production nonce implementation.

**v0.5 CAH2:** [Algorithm-choice and bounded-verification specification](../CAH2_SPEC.md) · [Local validation](../CAH2_VALIDATION.md) · [Python adapter](examples/cah2_demo.py) · [C++ adapter](examples/cah2_demo.cpp). CAH1 is retained. New profiles commit two or three distinct families before funding, including ordinary all-PQ policies. The shared codec and real two-PQ-family cross-language harness passed local tests; full repository adapter execution remains unverified. MPC-specific session discipline and PQ threshold limitations are documented in the spec.

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [MPC research](../multi-algorithm-mpc/README.md)

**Language scope:** English is the complete authoritative edition. The Chinese companions are condensed reading guides; consult this edition for the full technical detail, security conditions and test limitations.

**v0.4 — Independent research only; English authoritative. Not a BIP, production wallet or deployed Bitcoin consensus.**

## v0.4 optimization — shared on-chain verification

Both independent-key and MPC-generated component signatures now target the same [CAH1 research wire profile](../HYBRID_WIRE.md). Parallel is the reference baseline; cascade uses the same fixed-size SHA-512 transcript update. Each component message is 91 bytes, rather than passing a growing nested transcript. Fixed raw-key slots, strict signature lengths, policy commitment and bounded parsing eliminate ambiguous encodings. Complete demo payloads are 22,483 bytes (fast) or 13,251 bytes (small), excluding Bitcoin framing. The smaller parameter choice reduces payload by about 41.1%; it does not remove any required family. SHA-512 is a shared dependency, not a guarantee of additive strength. Python and C++ now target one format and include known-answer vectors, public fixture export/import and negative tests. [Cross-language test script](../test_hybrid_wire.sh) is supplied; full execution remains unverified. The local primitive/format check confirmed the three PQ signature sizes and digest vector, not new end-to-end performance. Existing v0.3 demo outputs are not compatible with CAH1. See the shared spec for exact bytes, migration and resource limits.


**Independent interoperability check:** a separately reconstructed local Python/C++ harness cross-verified 12 real CAH1 fixtures covering parallel, cascade, and local threshold Schnorr with both SLH variants. Six mutations were rejected per fixture. This is independent format/primitive evidence, not a direct run of the four complete repository files. See the [validation record](../CAH1_VALIDATION.md).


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

Both examples sign synthetic contexts using the shared CAH1 research format, not Bitcoin consensus serialization. Revised full examples have not been compiled or executed in this update. Negative test code is included, not a claim of passing new tests. Never use the demo for real funds.

## References and next steps

[Security analysis](../cyclic-hybrid-signatures/SECURITY_ANALYSIS.md), [RFC 9794](https://www.rfc-editor.org/rfc/rfc9794.html), [BIP-340](https://bips.dev/340/), [BIP-342](https://bips.dev/342/), [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final). Next: formal combiner game, canonical shared wire/test vectors, adversarial failure simulations, invalid-input costs and fee/weight measurements.
