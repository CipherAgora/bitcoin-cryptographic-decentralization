# Bitcoin Multi-Algorithm Signature Architecture

> **v0.3 split:** [Ordinary multi-algorithm signatures](../multi-algorithm-signatures/README.md) and [multi-algorithm MPC](../multi-algorithm-mpc/README.md) now have separate research folders. This page is historical; legacy examples were hardened and old benchmark hashes/timings describe pre-fix code. Revised code has not been end-to-end rerun.

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [Project overview](../../README.md)

> **Security analysis (2026-12-06):** [Public verification and conditional security of single-pass cascaded signatures](SECURITY_ANALYSIS.md) — fresh-context unforgeability, comparison with parallel all-of, and limitations.

> **Research update (2026-12-06):** [Feasibility, benchmarks and working prototype](FEASIBILITY.md) — measured local signatures, MPC research, and why PQSB signing can take seconds.

**Version:** v0.2 — Independent research draft  
**Status:** Concept for public review; not an official BIP, deployed consensus rule, formal security proof or production implementation. English is the authoritative edition.  
**Revision:** Replaces the repeated-cycle construction in v0.1 with two distinct architectures. The historical directory path is retained for existing links.

> One Bitcoin address. Multiple independent cryptographic families. Each component algorithm signs only once per authorization.

Bitcoin should outlive any individual cryptographic algorithm. Rather than replace secp256k1 with another mandatory mathematical foundation, Bitcoin should explore spending policies in which independently reviewed signature families coexist and can jointly protect the same assets. This proposal separates two complementary approaches: sequential nested signatures and MPC-assisted joint authorization.

## 1. Common design objectives

- One Bitcoin output/address commits to one complete authorization policy, not separate addresses for each algorithm.
- Users choose among consensus-approved algorithms. A policy includes distinct algorithm identifiers, parameters, keys, verification rules and resource limits.
- Each selected signature algorithm produces one component signature per successful input authorization. No algorithm is repeated in a chain. Internal hashing, MPC communication rounds, retries or separate transaction inputs are not additional signature layers.
- Every required family must verify (all-of, not any-of). A threshold within one family does not remove the requirement for other families.
- The intended protection survives a failure of one family while another required component remains secure, subject to the security of the combiner, commitments, key management and implementation.
- No weaker alternative path may silently bypass the promised policy.

Illustrative families: A = BIP-340 Schnorr (elliptic curves/secp256k1); B = ML-DSA (module lattices, FIPS 204); C = SLH-DSA (hash-based signatures, FIPS 205). These are examples, not a mandatory set or an assertion that their dependencies are completely independent. All-post-quantum combinations should also be possible. Bitcoin authorizes transactions with signatures; it does not encrypt coins. The first approach is the signature analogue of layered encryption, not literal repeated encryption.

## 2. Architecture A — Single-pass cascaded hybrid signatures

A sequence of distinct algorithms is committed before funding. Each signs once, with the next algorithm authenticating the transaction and all earlier signatures.

    Transaction signing context M
             |
             v
    A: Schnorr(M, policy)        -> σA
             |
             v
    B: ML-DSA(M, policy, σA)    -> σB
             |
             v
    C: SLH-DSA(M, policy, σA, σB) -> σC
             |
             v
    Composite witness: (σA, σB, σC)

No A → B → C → A cycle is required. A single traversal is the design target. The ordered chain binds stages together, rather than merely producing independent signatures on the same context.

Illustrative construction: let P be the committed canonical policy, and M the domain-separated transaction signing context. M binds the network, policy, input index, required prevouts and amounts, destinations and other fields under the proposed signature-hash rules; it excludes the signatures under construction. Let T₀ = CanonicalEncode(M, P).

    for each distinct algorithm aᵢ in the committed sequence:
        mᵢ = CanonicalEncode(domain, version, i, aᵢ, Tᵢ₋₁)
        σᵢ = Sign(aᵢ, skᵢ, mᵢ)
        Tᵢ = CanonicalEncode(Tᵢ₋₁, aᵢ, pkᵢ, σᵢ)

The witness includes the policy opening, public keys as necessary and ordered component signatures. The verifier checks the policy commitment, reconstructs the transcript and verifies every component. Missing, duplicated, substituted, invalid or reordered components fail. Verifying only the outermost signature is insufficient. An efficient, binding transcript hash may replace repeated encoding, but its security assumptions must be counted. This pseudocode is not a wire specification.

RFC 9794 describes nested, composite and parallel hybrid signature constructions as terminology; it does not prove this Bitcoin proposal secure. An all-of parallel hybrid is a simpler comparison baseline. The extra value of explicit nesting, including resistance to particular substitution or transcript attacks, must be demonstrated rather than presumed.

## 3. Architecture B — MPC-assisted multi-algorithm joint signatures

### 3.1 Feasible approach: threshold signing within each family

Multi-party computation (MPC) distributes control of secrets across participants. Traditional threshold signing generally produces a signature under one algorithm. A multi-family policy can instead use a separate threshold key for each family and coordinate the protocols under a shared transaction context.

Example with three independent participants and a 2-of-3 threshold in each family:

    Participant 1    Participant 2    Participant 3
      A1 B1 C1          A2 B2 C2          A3 B3 C3
            |                  |                  |
            +------------------+------------------+
                               |
                      Authorized session M, P
                               |
              +----------------+----------------+
              |                |                |
          MPC for A        MPC for B        MPC for C
              |                |                |
             σA               σB               σC
              +----------------+----------------+
                               |
                   Composite witness (σA, σB, σC)
                               |
                  Verify A AND Verify B AND Verify C

Here A1, A2 and A3 are shares of the A-family key; B and C use distinct key material and their own valid share representations. Shares are not interchangeable or added across different mathematical groups. Each family produces exactly one final component signature. The parties may interact over multiple protocol rounds without reconstructing any complete private key, assuming the protocol's security model holds.

A canonical session binds the exact transaction and committed policy, participants, key identifiers and session context. Every participant must independently approve the transaction, not simply trust the coordinator. An implementation requires secure distributed key generation (or explicitly trusted setup), authenticated communication, malicious-participant security, nonce/randomness controls, safe aborts, and reviewed share refresh and recovery rules. Distinct devices or administrative domains can reduce correlated compromise. A 2-of-3 threshold is an example for research, not a fixed requirement or a claim that all candidate protocols support it under the same assumptions.

This architecture is feasible in principle without inventing a cross-family algebra. A reviewed general-purpose MPC can evaluate the component signing functions jointly on secret-shared inputs; practical designs can instead use separate specialized threshold protocols. The Bitcoin node verifies the resulting composite witness, not the secret off-chain MPC transcript. A conventional threshold signature alone cannot provide security against mathematical failure of its underlying signature family.

### 3.2 Research evidence and limits

- Schnorr: RFC 9591 specifies FROST threshold signing. Bitcoin requires a BIP-340-compatible adaptation; RFC 9591's generic secp256k1 suite is not itself BIP-340 wire-compatible.
- ML-DSA: Quorus, presented at the 2026 NIST multi-party threshold workshop and USENIX Security 2026, demonstrates MPC-based threshold ML-DSA with standard FIPS 204 verification compatibility, under specified security and deployment assumptions. It is research evidence, not Bitcoin consensus support or universal production readiness.
- SLH-DSA: evaluating its signing function using suitable generic MPC is possible in principle, with potentially substantial costs. An efficient, independently reviewed threshold construction for the chosen parameters is a research task, not assumed available.

### 3.3 More ambitious research: one unified cryptographic signature

A single composite interface, public-key structure and serialized witness are feasible; they may still contain several component signatures. A compact proof or genuinely new cross-family signature primitive that verifies all families as one cryptographic object is a separate research target, not a solved problem.

Simply adding shares or merging Schnorr, ML-DSA and SLH-DSA into a normal 64-byte Schnorr signature cannot preserve independent on-chain post-quantum authorization: a verifier accepting only ordinary Schnorr remains vulnerable if secp256k1 becomes forgeable. A proof-based construction would add its own soundness assumptions and verification costs; those must not reintroduce a single vulnerable dependency. No compactness, proof of security or native Bitcoin compatibility is claimed here.

## 4. Comparison and combined approach

| Property | A: Cascaded hybrid | B: MPC-assisted joint hybrid |
| --- | --- | --- |
| Address/output policy | Single | Single |
| Final signature per selected algorithm | One | One |
| Component messages | Ordered transcript | Shared transaction/policy context |
| Key control | Single-party or threshold | Distributed threshold per family |
| All required families verified | Yes | Yes |
| Native Bitcoin support for proposed hybrid | Requires consensus changes | Requires consensus changes |
| Principal cost | Sequential signing, witness size | Coordination, threshold protocols, witness size |

These approaches are complementary, not mutually exclusive. The optional combined architecture uses MPC within each required family of Architecture A: a group produces σA once; another threshold protocol produces σB once over the preceding transcript; and so on. This distributes both mathematical trust and secret-key control without repeating algorithms. It adds sequential MPC dependencies and requires independent evaluation.

## 5. Security and operational trade-offs

The research goal is transaction-authorization unforgeability whenever at least one mandatory family retains the required security and its relevant signing secrets or sufficient shares remain uncompromised, provided the overall construction is sound. This is a conditional target, not a formal proof.

If A fails, B and C must still authorize. If A and B fail, C must still authorize. If all required families fail, the diversity of signatures no longer protects the funds. Shared commitment hashes, randomness, libraries, software, hardware and correlated mathematical assumptions may cause common failures. MPC introduces additional communication, corruption, abort and availability risks. An adversary who compromises a sufficient threshold in all still-secure mandatory families can defeat the intended protection. A participant's approval is not evidence of mathematical security.

All-of verification improves resistance to component failure but may reduce availability. Each family needs sufficient live shares or its required private key. Recovery and migration mechanisms must be precommitted, reviewed and consistent with the promised security. Never convert an all-of policy to an any-of policy without valid authorization. Do not treat adding algorithms or MPC participants as automatically increasing security strength.

## 6. Bitcoin consensus, migration and roadmap

Existing Bitcoin ECDSA and Schnorr share secp256k1; they do not provide distinct mathematical families. MPC that produces an ordinary BIP-340 signature can already operate off-chain with existing Bitcoin verification, but it does not provide multi-family cryptographic resilience. Neither proposed multi-family architecture is natively deployed by the current Bitcoin consensus rules.

BIP-342 exposes soft-fork upgrade hooks, but unknown-key behavior is not secure verification before activation, and the current stack-element limit is an obstacle for large post-quantum signatures. BIP-360 (draft P2MR) removes Taproot's key-path bypass but does not itself activate these algorithms. A new witness format or activated script extension must specify algorithm identifiers, canonical encodings, signature-hash context, policy commitment and witness rules, stack limits, deterministic resource accounting and failure behavior. The deployment path needs independent review.

Users may voluntarily choose among active policies. Existing UTXOs cannot simply replace the policy committed by their output: legitimate authorization into a new output or a precommitted valid migration mechanism is necessary. New algorithms should not automatically retire old ones.

Research sequence:

1. Formally specify threat models (including AI-assisted classical cryptanalysis and quantum attacks), combiner security, compromise assumptions and downgrade resistance.
2. Compare parallel all-of and single-pass cascaded signing; benchmark MPC variants, with identical component parameters and explicit thresholds.
3. Measure key and witness sizes, fees, node verification time, memory, worst-case invalid-input costs, MPC preprocessing, communication, latency and availability.
4. Specify policy and session binding, key isolation, canonical encoding and bounded validation; create adversarial vectors and cross-implementation tests.
5. Prototype in controlled environments; examine descriptors, PSBT, hardware wallets, distributed backups, privacy, fee replacement and legitimate migration.
6. Publish results for independent cryptographic and Bitcoin consensus review before any activation proposal. Do not rely on the unreviewed scheme to secure real funds.

## 7. Design principle

**One use per algorithm; many independent security assumptions; optionally distributed key control.** Cryptographic decentralization concerns the mathematical foundations of authorization, while MPC concerns control of signing secrets. Both can strengthen a properly designed Bitcoin policy, but neither replaces independent verification, consensus, sound engineering or continuous cryptographic evolution.

## References

- [BIP-340 — Schnorr signatures](https://bips.dev/340/)
- [BIP-341 — Taproot](https://bips.dev/341/)
- [BIP-342 — Tapscript](https://bips.dev/342/)
- [BIP-360 — Pay-to-Merkle-Root (draft)](https://bips.dev/360/)
- [FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final)
- [FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final)
- [RFC 9794 — Hybrid cryptography terminology](https://www.rfc-editor.org/rfc/rfc9794.html)
- [RFC 9591 — FROST](https://www.rfc-editor.org/rfc/rfc9591.html)
- [NIST MPTS 2026 — Quorus](https://csrc.nist.gov/Presentations/2026/mpts2026-3b6)
- [USENIX Security 2026 — Quorus: Efficient, Scalable Threshold ML-DSA Signatures from MPC](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
