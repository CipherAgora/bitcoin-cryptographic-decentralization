# Single-Pass Cascaded Hybrid Signatures — Public Verification and Security Analysis

[English](SECURITY_ANALYSIS.md) · [简体中文](SECURITY_ANALYSIS.zh-CN.md) · [繁體中文](SECURITY_ANALYSIS.zh-TW.md) · [Architecture v0.2](README.md) · [Feasibility](FEASIBILITY.md) · [C++ and MPC benchmarks](CPP_MPC_BENCHMARKS.md)

**Date:** 2026-12-06 · English authoritative edition  
**Status:** Independent research note and conditional security argument; not a formal consensus specification, audited construction, security proof for the published implementation, or activated Bitcoin upgrade.

> The objective is not to make breaking any one algorithm harder. It is to make breaking one algorithm insufficient to authorize spending.

## 1. Is the proposed cyclic signing mechanism feasible?

Yes, if "cyclic signing" means a finite, ordered traversal of distinct signature algorithms, with each algorithm producing exactly one final component signature for a successful input authorization. The precise name used here is **single-pass cascaded (nested) hybrid signatures**. It is not repeated encryption, ring signatures, or a literal circular dependency.

Example: A = BIP-340 Schnorr; B = ML-DSA; C = SLH-DSA. Each uses a separately generated key pair and a distinct mathematical family. A policy may instead select only post-quantum families or different independently reviewed algorithms. ECDSA and Schnorr on secp256k1 are not independent mathematical families. A → B → C is sufficient; requiring A to sign the final C signature while C depends on A would introduce a circular dependency not solved by this construction.

The output commits to one ordered authorization policy, containing the policy version, network/application domain, algorithm identifiers and parameter sets, public keys or binding key commitments, and the requirement to verify every component. There is no weaker alternative spending path. Bitcoin transactions require public authorization, not confidentiality of the signatures. Encrypting signatures such that nodes cannot inspect or verify them does not provide this public verification property without an additional proof system.

## 2. Public signing and verification protocol

Let P be the canonical policy and U the policy commitment taken from the spent output, not an untrusted value supplied by the spender. Let M be the canonical transaction authorization context, derived independently from the transaction and the required prevouts. For this security argument, M binds all economically relevant input/output fields (full-transaction authorization), input index, relevant amounts and scripts, and network/domain. Other sighash modes would need separate analysis. M excludes the signatures under construction to avoid circular dependencies.

The following is abstract notation, not a Bitcoin wire format. Encode is injective for the accepted structured values, with explicit lengths and types.

    T0 = Encode("BTC-hybrid/v1", "cascade", P, M)
    mA = Encode("component", 0, A, T0)
    sA = SignA(skA, mA)
    T1 = Encode(T0, A, pkA, sA)
    mB = Encode("component", 1, B, T1)
    sB = SignB(skB, mB)
    T2 = Encode(T1, B, pkB, sB)
    mC = Encode("component", 2, C, T2)
    sC = SignC(skC, mC)
    W  = Encode(P, sA, sB, sC)

A BIP-340 backend can use a separately domain-tagged digest of mA; other backends use their precisely specified message/context or prehash interface. Any digest compression introduces explicit collision/second-preimage assumptions. The actual encoding and signature-hash construction must be specified and reviewed before activation.

Public verification, with no private keys:

    reject unless P opens the expected output commitment U
    reject unless P and W are canonical, bounded, and fully consumed
    reject unless the exact committed algorithm IDs, parameters,
        key encodings, order and component count are present
    T = Encode("BTC-hybrid/v1", "cascade", P, M)
    for i in 0..2:
        (alg, pk) = P.component[i]
        sig = W.signature[i]
        m = Encode("component", i, alg, T)
        reject unless Verify(alg, pk, m, sig)
        T = Encode(T, alg, pk, sig)
    accept

Every node derives M and U from the actual spend and reconstructs the same transcript. All required signatures are verified, not just the final one. The ordered policy, transaction and public keys are bound; the spender cannot replace the policy with a weaker one. A conforming verifier rejects unsupported algorithms, missing or extra signatures, duplicate slots, incorrect ordering, invalid public keys, ambiguous encodings and excess resource use.

## 3. What is stronger than a single algorithm?

The primary target is existential unforgeability for a **new unauthorized transaction context**, rather than an assertion that every byte of an existing valid witness is immutable.

Under the following assumptions:

1. At least one mandatory component is unforgeable against the relevant adversary (classical or quantum) and its necessary secret material remains protected, even given the adversary's view of the other keys and transcripts.
2. The verifier enforces the complete all-of policy and its commitment cannot be changed or opened to an alternative policy.
3. The transaction-to-message binding, domain separation and canonical encoding are sound. Any message prehash used is sufficiently collision/second-preimage resistant.
4. The secure signer only authorizes approved complete contexts; any exposed component signing interface is properly restricted. No independently accessible signing service can be tricked into authorizing the new context. Implementation, randomness and side-channel assumptions also hold.

An informal reduction: fix a surviving component j. For a fresh unauthorized context M*, every accepted hybrid witness must contain a valid signature under the committed public key for j. The signed message at j binds M*, the whole policy and (in a cascade) the preceding transcript. Under the binding assumptions it cannot equal a previously authorized component message for a different context. A successful adversary therefore either forges component j, obtains its unauthorized signature, breaks the binding or bypasses verification. In a standard chosen-message reduction one can generate the other keys, simulate the authorized complete signing queries with j's signing oracle, and extract j's signature from a fresh-context hybrid forgery. This is a proof sketch in a restricted model, not a full theorem for arbitrary malicious component implementations, adaptive corruptions, unrestricted component-signing oracles, quantum superposition queries or Bitcoin consensus.

| Failure model | Single Schnorr policy | Cascaded all-of | Parallel all-of |
| --- | --- | --- | --- |
| Curve signatures forgeable; both PQ components secure | Authorization fails | Surviving PQ protection | Surviving PQ protection |
| ML-DSA forgeable; other components secure for this adversary | Schnorr still required | Surviving protection | Surviving protection |
| A and B forgeable; C secure | Authorization fails | C still required | C still required |
| All mandatory components forgeable | Authorization fails | Authorization fails | Authorization fails |
| Common policy binding or verifier compromised | May fail | May fail | May fail |

This is robustness to component failure, not an additive security-bit claim. Three 128-bit security estimates do not imply 384-bit security. A quantum-capable adversary may already defeat Schnorr; an intact component must be secure against that adversary, not just against classical attacks. Shared hashes, a compromised root seed, common software/hardware or a vulnerable coordinator can correlate failures. More cryptographic code, key backups and mandatory signatures may increase attack surface, costs and unavailability. Loss of any mandatory key without a valid precommitted recovery path can prevent spending.

## 4. Does nesting add security beyond parallel all-of?

A properly bound parallel combiner signs a common context and policy with each component, with distinct domain labels and slot identifiers, and requires all signatures. It has the same central fresh-context unforgeability goal. Nesting is not automatically stronger.

| Property | Cascade A → B → C | Parallel A AND B AND C |
| --- | --- | --- |
| Each component signs once | Yes | Yes |
| Complete policy binding | Required | Required |
| Resilience to a failed family | Conditional | Conditional |
| Later signatures bind exact earlier signature bytes | Yes | Not by default |
| Signing latency | Dependent stages, roughly sum | Can run concurrently, roughly maximum + overhead |
| Component signature bytes | Sum | Sum |
| Strong unforgeability or non-separability | Must analyze | Must analyze |

Nesting explicitly binds the ordered signature transcript: changing sA invalidates the existing sB and sC, and changing sB invalidates the existing sC, absent a binding break. The attacker could still recompute affected downstream signatures if their keys or algorithms are compromised. An altered sC does not change the upstream messages. If the outermost component is forgeable, a different valid sC on the same transcript may be created. Thus the cascade does not automatically ensure strong unforgeability (SUF-CMA), which additionally prohibits new valid signatures on previously signed messages. A secure inner component may protect the new transaction context while the complete witness remains malleable.

Nesting also does not automatically provide strong non-separability: an inner signature may be valid under its own primitive for the domain-separated component message. Preventing its reuse as a standalone or differently composed authorization requires application and policy labels, dedicated keys, and strict verifier rules. RFC 9955 explicitly treats these as distinct design properties. The spend must not be accepted by a weaker legacy verifier or policy.

For Bitcoin, same-context witness mutation need not redirect funds if the signed context binds all outputs; nevertheless it may affect witness identifiers, relay, fee handling and protocols that depend on witness identity. Under SegWit, witness bytes affect wtxid rather than txid. A prospective output design must explicitly examine these properties, not equate SUF-CMA with transaction authorization.

RFC 10073 is relevant supporting evidence: its specifically defined two-component ML-DSA composites can retain EUF-CMA under surviving-component and collision-resistance assumptions. It is an X.509 Proposed Standard, not a standard for this Bitcoin cascade, Schnorr/ML-DSA/SLH-DSA or its wire format. Its own stronger unforgeability analysis includes important limitations, including lack of SUF-CMA security against quantum adversaries for its specified combinations. RFC 9794 supplies terminology; RFC 9955 is Informational, not a universal security proof.

## 5. Bitcoin integration and MPC

BIP-342 provides upgrade mechanisms for new validation rules; BIP-360 is a draft script-only output approach. Neither alone introduces the three algorithms or this verifier. A future consensus design must fix policy commitment security, output and witness encodings, strict algorithm registry and activation, resource accounting and signature-hash rules. Large PQ components require attention to stack/element limits and block weight. Unknown upgrade hooks are not safe activated verification. An ordinary Taproot elliptic-curve-only key path must not bypass the hybrid policy. UTXOs must be migrated under valid authorization, not modified in place.

MPC is an orthogonal improvement to custody and key control. A secure threshold protocol may generate each required component signature without reconstructing the full key during signing. The public verifier still needs evidence for all required mathematical families; an ordinary Schnorr-only output does not become quantum-resistant simply because Schnorr is threshold-signed. A joint MPC mode can use parallel messages or a cascade. No compact cross-family primitive or complete distributed three-family MPC has been demonstrated here.

## 6. Evidence and research priorities

Existing [Python prototype](examples/bitcoin_hybrid_signature_demo.py) and [C++ prototype](examples/bitcoin_hybrid_signature_demo.cpp) show real off-chain signatures and functional negative tests on synthetic contexts. The previous C++ benchmark for the fast three-component cascade was 18.935 ms signing, 2.154 ms verification (11-run medians, specified environment); the signature-only total was 20,461 bytes. Refer to the [benchmark report](CPP_MPC_BENCHMARKS.md) for conditions. This is not new testing in this note, nor full node verification or a security proof.

Research next:

1. Formally define the authorization context, combiner game, authorized signing interface and compromise model; prove fresh-context unforgeability or identify counterexamples.
2. Compare the same algorithms/parameters and keys under cascade and domain-separated parallel all-of using equivalent conditions. Use distinct dedicated keys in production profiles; do not share keys across incompatible domains.
3. Test policy stripping, algorithm substitution, replay across inputs/chains/policies, transcript splicing, malformed lengths/keys, outer-signature malleability, corrupted signer and parser disagreement, and alternative path bypass. Use test-only simulated component failures to verify policy semantics; do not claim these simulate real cryptanalytic costs.
4. Specify recovery and migration without silent downgrade; benchmark resource limits, witness size and realistic validation under adversarial load; independently review before proposing deployment.

**Conclusion:** one pass of independently keyed signatures is publicly verifiable in principle, and a correctly enforced hybrid can survive a mathematical failure that defeats a single-family policy. The evidence supports cryptographic diversity, not an unconditional superiority of nesting over parallel signing. Preserve both as research alternatives and use the simpler all-of parallel design as the reference baseline unless the extra transcript binding demonstrates a concrete benefit.

## References

- [RFC 9794 — Terminology for Post-Quantum Traditional Hybrid Schemes](https://www.rfc-editor.org/rfc/rfc9794.html), hybrid signature terminology.
- [RFC 9955 — Hybrid Signature Spectrums (July 2026, Informational)](https://www.rfc-editor.org/rfc/rfc9955.html), security goals, non-separability and simultaneous verification.
- [RFC 10073 — Composite ML-DSA for X.509 (November 2026, Proposed Standard)](https://www.rfc-editor.org/rfc/rfc10073.html), especially §§ 9.2–9.4.
- [BIP-340 — Schnorr signatures](https://bips.dev/340/), [BIP-341 — Taproot](https://bips.dev/341/), [BIP-342 — Tapscript](https://bips.dev/342/), [BIP-141 — SegWit](https://bips.dev/141/).
- [BIP-360 — Pay-to-Merkle-Root (draft)](https://bips.dev/360/).
- [FIPS 204 — ML-DSA](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 — SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final).
