# Cyclic Hybrid Signatures for Bitcoin

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [Project overview](../../README.md)

**Version:** v0.1 — Independent research draft  
**Status:** Concept for public review; not an official BIP, deployed consensus rule, security proof or production implementation. English is the authoritative edition.

> One Bitcoin address. Multiple cryptographic families. Multiple sequential layers of authorization.

Bitcoin should outlive any individual cryptographic algorithm. Instead of replacing elliptic-curve signatures with a single post-quantum successor, we propose studying one spending policy secured by a finite, ordered and potentially repeated sequence of signature algorithms.

## 1. Core concept

Bitcoin uses digital signatures for authorization, not encryption of coins. The signing analogue of cyclic encryption is to sign the transaction, then have a different algorithm sign the transaction and preceding signature transcript, and repeat this process in a predetermined sequence.

    A = BIP-340 Schnorr (secp256k1; elliptic-curve discrete logarithms)
    B = ML-DSA (module-lattice assumptions)
    C = SLH-DSA (hash-based assumptions)

    Transaction → A₁ → B₁ → C₁ → A₂ → B₂ → C₂ → Composite witness

Each layer authenticates the transaction and all preceding layers. All prescribed signatures must be verified before spending is permitted. One address represents a commitment to the complete authorization policy, not three separate addresses. The two-round example is illustrative, not mandatory or proven optimal. The algorithm order and finite round count must be committed before funding, not chosen by the spender afterward.

## 2. Difference from ordinary multisignature

| Construction | Authorization |
| --- | --- |
| Traditional multisig | Multiple keys, often one signature family; a threshold such as 2-of-3 may suffice. |
| Parallel hybrid | Different algorithms independently sign a shared transaction context; an all-of policy requires each signature. |
| Cyclic nested hybrid | Different algorithms sign the transaction context and the preceding transcript in an ordered, potentially repeated sequence; every required layer must pass. |

Nested signatures explicitly link the stages. Parallel all-of signatures already offer a route to surviving the failure of one algorithm. Whether nesting or repetition adds meaningful security beyond that baseline remains a research question. RFC 9794 recognizes parallel, composite and nested hybrid signatures, but does not standardize this Bitcoin construction.

## 3. Illustrative construction

A prospective Bitcoin output commits to a canonical policy P containing its version, algorithm identifiers and parameters, ordered key slots, public keys or binding commitments, round count, verification rules and resource limits. Use independently generated keys or a reviewed domain-separated derivation; avoid cross-algorithm secret reuse.

Let M be a domain-separated transaction signing context binding the policy, network, relevant prevouts, input index, amounts, destinations and all other required transaction fields. It excludes the signatures being constructed to avoid circular dependencies.

    T₀ = CanonicalEncode(M, P)
    for each prescribed layer i:
        (aᵢ, pkᵢ) = P.layer[i]
        mᵢ = CanonicalEncode(domain, version, i, aᵢ, Tᵢ₋₁)
        σᵢ = Sign(aᵢ, skᵢ, mᵢ)
        Tᵢ = CanonicalEncode(Tᵢ₋₁, aᵢ, pkᵢ, σᵢ)

The composite witness provides the policy opening, necessary public keys and ordered signatures. It need not duplicate every accumulated transcript prefix. A reviewed transcript hash may improve efficiency, but introduces shared cryptographic assumptions. This is pseudocode, not a wire specification.

Nodes check the policy commitment and canonical encoding, reconstruct the transcript and verify every layer against its committed algorithm and key. Missing, invalid, extra or reordered layers fail. Unknown algorithms and unsupported parameters fail under this proposed active policy. Verifying only the outermost signature is insufficient. No weaker alternative spending path, including an elliptic-curve-only key path, may bypass the intended all-of protection.

## 4. Security objectives and limits

| Failure scenario | Intended result under a strict all-of policy |
| --- | --- |
| secp256k1 becomes forgeable | ML-DSA and SLH-DSA remain required. |
| ML-DSA becomes forgeable | Schnorr and SLH-DSA remain required. |
| Both secp256k1 and ML-DSA become forgeable | SLH-DSA remains required. |
| Every required signature family becomes forgeable | Signature diversity no longer protects authorization. |
| Shared commitments, wallet or verifier are compromised | The entire construction may fail despite secure components. |

The goal is transaction-authorization unforgeability while at least one mandatory component retains the required security and its key remains uncompromised, conditional on a sound combiner, binding commitments, secure encodings, correct verification and implementation. This is not a proven theorem for the construction above. Shared hashes, entropy, libraries, key-management systems, side channels, correlated mathematics and parser errors can introduce common failure modes.

Repeating A → B → C ten or a hundred times does not automatically multiply security strength or restore a broken mathematical assumption. Repeated use of the same keys needs security and nonce analysis; independent keys increase operational complexity. Additional layers may add cost and denial-of-service exposure without improving transaction unforgeability. A one-round parallel or nested all-of policy is the baseline to beat.

All-of authorization also reduces availability: losing any mandatory key may make funds unspendable. Any recovery path must be committed in advance, independently reviewed and consistent with the protection promised by the address.

## 5. Bitcoin consensus and migration

Current Bitcoin ECDSA and BIP-340 Schnorr signatures share secp256k1. Combining them does not diversify their underlying curve assumption. Bitcoin does not natively implement the cyclic ML-DSA/SLH-DSA verifier proposed here.

BIP-342 provides soft-fork upgrade hooks for new signature algorithms and opcodes. BIP-360 proposes a script-only output type without Taproot's key path; it remains a draft and does not itself activate post-quantum signatures. A prospective dedicated witness version or activated script extension must define exact encodings, algorithm IDs, signature-hash rules, witness/stack limits and deterministic verification costs. An unactivated upgrade hook is not a secure verifier. The deployment path and soft-fork compatibility require independent review.

Users may choose among consensus-approved algorithms, bounded round counts and supported sequences for new outputs. Existing UTXOs cannot change their committed spending policy in place; owners must spend under valid authorization into a new policy, or use a valid precommitted migration mechanism. Adding algorithms need not retire existing ones. Disabling a required algorithm without a valid migration path could strand funds.

## 6. Research roadmap

1. Define threat models for classical, quantum and AI-assisted cryptanalysis; seek independent security proofs or counterexamples for the combiner.
2. Compare parallel all-of, one-round nesting and two-round cyclic nesting using identical algorithm families and parameters.
3. Benchmark public-key and witness sizes, fees, signing and verification time, memory, worst-case invalid-input cost and full-node throughput. Bound rounds and verification resources.
4. Specify canonical serialization, transaction binding, domain separation, key isolation, algorithm registry and failure rules. Publish positive and adversarial test vectors, fuzz parsers and test cross-implementation agreement.
5. Prototype off-chain or in a controlled test environment. Study wallet descriptors, independent key backup, PSBT, hardware signing, fee replacement, privacy, recovery and migration.
6. Publish results for independent cryptographic and Bitcoin protocol review. Do not use an unreviewed construction to secure real funds.

## 7. Design principle

**Cryptographic diversity matters more than repetition.** Preserve cyclic, nested authorization as an independent research direction and test it against simpler alternatives. The objective is not to promise an unbreakable address, but to eliminate avoidable dependence on a single mathematical assumption while preserving decentralized verification, monetary integrity and legitimate ownership.

## References

- [BIP-340 — Schnorr signatures](https://bips.dev/340/)
- [BIP-341 — Taproot](https://bips.dev/341/)
- [BIP-342 — Validation of Taproot Scripts](https://bips.dev/342/)
- [BIP-360 — Pay-to-Merkle-Root (draft)](https://bips.dev/360/)
- [NIST FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final)
- [NIST FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final)
- [RFC 9794 — Terminology for Post-Quantum Traditional Hybrid Schemes](https://www.rfc-editor.org/rfc/rfc9794.html)
