# Multi-Algorithm MPC — Heterogeneous Threshold Authorization

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [Ordinary signatures](../multi-algorithm-signatures/README.md)

**v0.3 — Independent research only; English authoritative. Not a BIP, production wallet or deployed Bitcoin consensus.**

## Design

Decentralize secret-key control and cryptographic assumptions. Each family has an independent 2-of-3 threshold key as an illustrative policy:

    Party 1: A1 B1 C1    Party 2: A2 B2 C2    Party 3: A3 B3 C3
                    approved shared transaction and policy
                    /                |                 \
            Threshold A        Threshold B        Threshold C
               Schnorr             ML-DSA             SLH-DSA
                  SA                  SB                 SC
                    composite witness: Verify A AND B AND C

Each family produces exactly one final standard signature. MPC rounds are not repeated signature layers. Never add private shares across unrelated algebraic structures. The coordinator combines signature bytes; nodes verify every family, not the private MPC transcript. Every party independently authorizes the full context; bind identities, keys, session, nonce commitments, transcript and policy. Use parallel sessions as baseline; optional cascade creates sequential dependencies.

## Actual implementation

| Backend | Python | C++ |
| --- | --- | --- |
| Schnorr 2-of-3 | Local share arithmetic | Local share arithmetic |
| ML-DSA-65 | Complete local key | Complete local key |
| SLH-DSA 128f/128s | Complete local key | Complete local key |
| Three-family distributed MPC | Not implemented | Not implemented |
| Native cross-family compression | Not implemented | Not implemented |

Both threshold examples use trusted-dealer Shamir shares, two fresh nonce commitments, transcript binding factors, Lagrange weights, parity handling, partial checks and final BIP-340 verification. Tests cover all three signer pairs and one-signer rejection. All parties live in one process; dealer knows the original key at setup. Educational FROST-inspired arithmetic, not RFC 9591 wire compatibility, DKG, malicious-secure protocol or physical isolation.

## Performance and PQ research

Historical C++ v0.2 local partial-threshold joint 128f sign/verify: 22.743/2.198 ms; 128s: 388.450/1.626 ms. NOT three-family network MPC latency. [Historical measurements](../cyclic-hybrid-signatures/CPP_MPC_BENCHMARKS.md). ML-DSA threshold research includes Quorus and Mithril; [optional upstream script](examples/run_threshold_mldsa_upstream.sh) is pinned, unexecuted and not integrated. Standard SLH-DSA threshold backend remains a research task. Measure online/offline computation, network traffic, DKG and abort/recovery separately.

An ordinary 64-byte Schnorr signature cannot prove independent PQ authorization if the verifier only checks Schnorr. A composite witness can be one serialized object, not a new compact primitive. Proof aggregation adds its own soundness assumptions and may be larger. No native cross-family algebra or compression claimed.

## Validation and consensus

Commit the exact policy before funding: network/domain, protocol version, algorithm IDs and parameters, ordered keys and all-of rule. The verifier derives the expected commitment from the spent output and M from the actual transaction, prevouts, input index, amounts, scripts, outputs and other consensus-defined fields. No weaker path or unknown-key acceptance. Reject unsupported algorithms, wrong public-key type/OID, noncanonical DER, signature lengths, missing/extra/reordered signatures, modified transactions and commitment mismatch. A deliberately mislabeled ML-DSA key in an SLH slot is rejected even if a commitment to the malformed policy is supplied. Python uses exact SPKI DER prefixes and key lengths; C++ checks both those and OpenSSL's key type. Only the fixed demo profile is supported. Define a bounded canonical witness parser, resource accounting, block weight/fees, recovery/migration and interoperability before activation. New native validation is required; existing 520-byte stack element limit and Taproot key-path bypass need explicit design. No security proof, audit or mainnet support is claimed.

## Security assumptions

For a fresh unauthorized context, all required signatures must verify. If at least one required family remains unforgeable, its relevant secrets remain protected and transaction/policy binding and verifier are sound, that family still prevents unauthorized spending. This is a conditional reduction sketch, not a theorem for arbitrary correlated failures. Security bits are not additive. Shared hashes, entropy, hardware/software and backups can fail together. Losing a required key or quorum may lock funds. Migration must use valid authorization, never a silent weaker policy.

## Reproduction

Python 3.9+, OpenSSL 3.5+ (including PQ algorithms), C++17 and OpenSSL development headers.

```sh
python3 examples/mpc_signature.py --iterations 3
g++ -std=c++17 -O3 -pthread examples/mpc_signature.cpp -o /tmp/mpc_signature $(pkg-config --cflags --libs openssl)
/tmp/mpc_signature 3
```

Both examples sign synthetic contexts and use separate demonstration encodings, not a shared Bitcoin wire format. Revised full examples have not been compiled or executed in this update. Negative test code is included, not a claim of passing new tests. Never use the demo for real funds.

## References and next steps

[RFC 9591](https://www.rfc-editor.org/rfc/rfc9591.html), [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final), [prior threshold research](../cyclic-hybrid-signatures/CPP_MPC_BENCHMARKS.md). Integrate reviewed PQ threshold backends, authenticated transport, DKG, malicious security, nonce lifecycle/rollback protection, refresh/recovery, independent approvals, true isolated participants and realistic latency tests.
