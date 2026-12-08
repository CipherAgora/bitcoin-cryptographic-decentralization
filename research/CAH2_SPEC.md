# CAH2 — Algorithm agility and bounded all-of authorization (v0.5)

[English](CAH2_SPEC.md) · [简体中文](CAH2_SPEC.zh-CN.md) · [繁體中文](CAH2_SPEC.zh-TW.md)

**Language scope:** English is the complete authoritative specification. The Chinese editions are condensed reading guides; use this edition for exact encoding, security conditions and test limitations.

> v0.6 off-chain custody extension: [long-term key security](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.md). No CAH2 wire changes.

**Independent research format. Not Bitcoin consensus, a BIP, an audit or a production wallet.** CAH1 remains available and is not silently reinterpreted. CAH2 allows users to commit to two or three different signature families, including a policy with no elliptic-curve signature. This is an experimental closed registry, not a mechanism for activating unreviewed algorithms.

## 1. Policy and registry

| ID | Family | Algorithm | Raw public key | Signature |
| --- | --- | --- | ---: | ---: |
| 1 | Elliptic curve | BIP-340 Schnorr | 32 | 64 |
| 2 | Module lattice | ML-DSA-65 | 1952 | 3309 |
| 3 | Hash-based | SLH-DSA-SHA2-128s | 32 | 7856 |
| 4 | Hash-based | SLH-DSA-SHA2-128f | 32 | 17088 |

P = ASCII CAH2 || mode (one byte: 0 parallel, 1 cascade) || count (one byte, 2 or 3) || ordered algorithm IDs (one byte each) || raw public keys in that order. W = P || exact-length signatures in the same order. No additional fields, unknown IDs, duplicate families (including 3 + 4), truncated/trailing data or optional signatures. Choice of order is part of the commitment; no automatic reorder or substitution. Future IDs require a new reviewed registry and explicit consensus activation. The demo does not claim general-purpose algorithm plug-in consensus.

E(fields) = concatenate each field prefixed with its unsigned four-byte big-endian length. C = SHA-256(E("CAH2/policy", P)); trusted expected commitment comes from the spent output, not the witness itself. D0 = SHA-512(E("CAH2/context", P, M)); M is an independently derived transaction authorization context. Mi = E("CAH2/component", [slot i, algorithm ID], Di), 92 bytes. BIP-340 signs the existing application tagged SHA-256 "BTC-hybrid-demo/BIP340" of Mi; ML-DSA and SLH-DSA sign Mi through their pure API. In cascade only, D(i+1) = SHA-512(E("CAH2/step", Di, [slot i, algorithm ID], Si)); no last unused update, no literal circular dependency. Parallel uses D0 at every slot. Both require every committed signature. This format is incompatible with CAH1 and cannot authorize old outputs by itself.

## 2. Size and cost planning

| Ordered IDs (examples) | Family choices | P bytes | Signature bytes | W bytes | Witness-only vbytes (ceil W/4) |
| --- | --- | ---: | ---: | ---: | ---: |
| 1,2 | ECC + lattice | 1992 | 3373 | 5365 | 1342 |
| 1,3 | ECC + small hash | 72 | 7920 | 7992 | 1998 |
| 2,3 | lattice + small hash | 1992 | 11165 | 13157 | 3290 |
| 2,4 | lattice + fast hash | 1992 | 20397 | 22389 | 5598 |
| 1,2,3 | three families, small hash | 2025 | 11229 | 13254 | 3314 |
| 1,2,4 | three families, fast hash | 2025 | 20461 | 22486 | 5622 |

CAH2 adds three bytes to the CAH1 three-family policy, not a compression algorithm. Removing ECC from the small three-family profile saves only 97 bytes; ECC + lattice saves about 59.5% relative to the small three-family witness, but loses the independent hash-signature family and leaves only one PQ family if ECC fails. Do not present those as equivalent protection. Lattice + hash avoids dependence on ECC for authorization while retaining two PQ families. Neither category nor independence is guaranteed against unknown cryptanalysis. No profile is forced on existing users. Do not drop a mandatory component to save fees; migrate only through the existing valid policy.

The vbytes column assumes witness discount and excludes actual Bitcoin transaction serialization, script/program, CompactSize overhead, other inputs and consensus resource cost. The 1 MiB context and 22486-byte witness limits are research bounds, not proposed Bitcoin consensus limits. Preflight mode/count/IDs/exact length and trusted commitment before hashing the transaction or invoking expensive verification. plan() computes exact allocation sizes and a bounded number of component verifications; validation remains sequential and fail-closed. Wallet signing parallelism is bounded by the two or three slots. For real nodes define deterministic per-family verification work budgets and aggregate block limits, benchmark malformed inputs and memory, and do not use elapsed wall-clock time as consensus. No numeric verification weight proposed without measurements.

## 3. Key validation and security

The shared codec checks structure, not the mathematical validity of raw public keys. Backend implementations MUST check the committed algorithm ID, raw encoding, parameter lengths, curve point validity where applicable and exact signature verification. The adapters reconstruct canonical parameter-free DER SPKI prefixes for fixed PQ types and use existing strict verification. Do not feed an untrusted callback that reports success; callbacks are locally trusted verifier implementations selected by the activated registry. Domain separation and strict framing bind transaction, whole policy, algorithm ID, slot and order. The guarantee is conditional fresh-context unforgeability when at least one required family is secure against the relevant adversary, its secrets remain uncompromised, and commitment/context/backend assumptions hold. SHA-256 and SHA-512 remain shared assumptions (targeted second-preimage and chosen-policy collision threats differ); quantum resistance of the complete combiner must be reviewed, not inferred from digest size alone. Shared entropy/software/hardware and correlated cryptanalysis remain risks. No strong unforgeability or additive security-bit claim.

## 4. MPC local session discipline

Custody topology is not a consensus field. Parallel signing can use individual keys or threshold-generated standard signatures under the same policy. The local gate takes an already independently approved policy/context, creates a random 32-byte session ID, fixes every slot message, atomically consumes a slot before calling its backend, rejects mismatch/reuse and marks the session aborted. Schnorr's off-chain nonce-binding transcript incorporates the optional session ID. A failed session discards all collected signatures; an in-flight thread may finish after abort, but its result must not be used. A retry needs a new authorized session and fresh nonces. No reuse of precomputed secret nonces. The in-memory gate is a teaching model, not durable storage, independent participant approval, network authentication, rollback resistance, DKG or malicious security. Production requires per-party authorization, durable atomic nonce consumption before release, safe abort/retry, authenticated transcript agreement, verifiable shares and independently reviewed threshold backends. PQ backends in both demo languages still use complete local keys. All-PQ MPC is a research goal, not implemented. The ordinary demo supports all-PQ profiles; the MPC adapter requires ID 1 and parallel mode to avoid mislabeling full-key PQ signatures as threshold MPC.

## 5. Reproduction

From research/ run:

    python3 shared/test_cah2.py
    sh test_cah2.sh

Python 3.9+, OpenSSL 3.5+ (CLI and development headers with PQ), C++17, pkg-config. The first command tests the exact shared Python/C++ core against real ML-DSA/SLH-DSA signatures; the second also builds the two sets of repository adapters. See [local validation](CAH2_VALIDATION.md). The adapter integration and full script have not yet been run against an exact checkout in this environment; do not interpret the local codec test as a full MPC benchmark or audit.

## 6. Future work

Actual Bitcoin sighash, witness program, address/output commitments, activation, resource accounting, shared-primitive attack analysis, migration and no weaker alternative path. Consider a reviewed two-PQ-family native output and compare proof aggregation only if its soundness and bandwidth costs improve the full system without reintroducing one bypass. Existing 520-byte stack-item limit and Taproot key-path issue still apply. Preserve optional retirement and user choice among activated policies.
