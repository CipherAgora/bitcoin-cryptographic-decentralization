# Compact Multi-Algorithm Signatures & MPC

[English](COMPACT_SIGNATURES.md) · [简体中文](COMPACT_SIGNATURES.zh-CN.md) · [繁體中文](COMPACT_SIGNATURES.zh-TW.md)

**v0.7 — research roadmap, not a new CAH2 profile.** The goal is to reduce the full on-chain authorization footprint without weakening the user's committed security policy.

## Candidate sizes and status

| Scheme | Mathematical family | Raw public key B | Signature B | Status |
| --- | --- | ---: | ---: | --- |
| BIP-340 Schnorr | ECC | 32 | 64 | Bitcoin deployed; not PQ |
| ML-DSA-44 | Module lattice | 1312 | 2420 | FIPS 204; not in CAH2 |
| ML-DSA-65 | Module lattice | 1952 | 3309 | FIPS 204; CAH2 |
| Falcon-512 (padded illustration) | NTRU lattice | 897 | 666 | Selected by NIST, FIPS 206 in development at review; not CAH2 |
| SLH-DSA-SHA2-128s | Hash | 32 | 7856 | FIPS 205; CAH2 |
| SLH-DSA-SHA2-128f | Hash | 32 | 17088 | FIPS 205; CAH2 |

Falcon encodings differ; the 666-byte padded example is not a universal maximum for every Falcon serialization or a finalized FN-DSA standard. Review concrete specification, strict canonical parsing, signing implementation, side-channel security, worst-case verification cost, parameter categories and threshold compatibility. Falcon/ML-DSA both rely on lattice assumptions; different parameter sets or related mathematical families do not automatically count as independent families. CAH2's existing registry stays unchanged.

NIST's May 14, 2026 additional signature round-3 announcement lists FAEST, HAWK, MAYO, MQOM, QR-UOV, SDitH, SNOVA, SQIsign and UOV. Research compactness, diverse assumptions, maturity and implementation costs; candidates are not approved merely by advancing a round. HAWK is also lattice-based; SQIsign uses isogenies; MAYO/SNOVA are multivariate; FAEST uses symmetric primitives. No candidate activated here.

## Optimization paths and limits

- Prefer smaller parameter profiles only when their independently reviewed security fits the user's new policy; it is a different choice, not equivalent-strength compression. Never weaken an already committed all-of policy.
- A two-family ECC + Falcon hypothetical credential (1667 B including both public keys and header) is compact relative to CAH2, but only one PQ family remains if ECC breaks. Three-family ECC + Falcon + SLH-DSA-128s is 9556 B, still large. ML-DSA + SLH-DSA avoids ECC and retains two PQ families, but the current small profile is 13157 B.
- Fixed canonical encodings, compact registry IDs and bounded framing avoid redundant bytes. A hash commitment to a public key does not by itself remove the need to reveal that key at spending; amortization, authenticated references, output commitments and cross-input aggregation require careful consensus design.
- Batch verification can reduce computation, not automatically bytes. Signatures are already close to high-entropy representations, so generic lossless compression cannot be assumed effective.
- Research native aggregation only with a sound construction. A PQ proof of valid component signatures must bind all committed keys, policy and transaction; proof verification introduces a shared soundness assumption, setup/availability considerations, prover time, proof size, DoS and consensus costs. Do not assume a small proof exists or count classical SNARK security as PQ. An ordinary Schnorr aggregate cannot represent independent PQ security.
- If each family uses a threshold protocol producing exactly the same standard signature, increasing participant count or threshold need not change on-chain size. It does increase off-chain coordination and sometimes signing cost. The existing project does not yet implement full PQ threshold backends.

## Targets and benchmarks

Research targets only: 1–3 KB two-family credentials, 2–5 KB three-family credentials as intermediate milestones, and explore compact complete credentials including keys and metadata for 3,000 simplified transactions per 4M WU block (see [scaling model](../post-quantum-scaling/README.md)). In that framing, the exact payload ceiling is 779 B with zero block reserve or 778 B with the later 4,000 WU reserve; 750 B is an illustrative lower target. Sub-1-KB multi-family aggregation is an open objective, not a proven achievable result. Compare size, exact serialization, key generation, signing, verification, invalid-input performance, memory, CPU/accelerator availability, MPC rounds/bytes and security assumptions. No new cryptographic code or benchmark is claimed in this revision.

## Cost interpretation — 2026-12-08 review

Replacing one 64 B Schnorr signature with one 3,309 B ML-DSA-65 signature gives a **3,245 B net signature increase**, not 3,309 B of extra data. The new signature is 51.703125 times the reference size; this is neither a whole-transaction ratio nor a CPU-time, electricity or hardware-cost multiplier. It also does not establish equal security properties for the compared profiles. Public keys, commitments, framing, input count, sighash flags and any retained classical signature must be counted separately; the table's CAH2 payloads already include their stated keys/header. Distinguish bytes transmitted once, retained archival copies and independent validation work.

The same chosen algorithm produces the same raw signature size in a bank's transaction-signing application. Differences in authentication, per-payment signing policy, trusted key registration, replication and public verification belong in a system-level comparison. Hardware progress may absorb some resource growth but does not prove unchanged node costs, and fixed-volume demand must fit the adopted block-weight rules. See the [cost and trust analysis](../post-quantum-costs-and-trust/README.md). This review changes interpretation and links, not the CAH2 registry, implementations or historical benchmark results.

References: [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final), [NIST PQC standardization status](https://csrc.nist.gov/pqc-standardization), [Falcon specification and implementation](https://falcon-sign.info/), [NIST round-3 announcement](https://csrc.nist.gov/News/2026/nist-advances-9-candidates-to-the-3rd-round-of-pqc).
