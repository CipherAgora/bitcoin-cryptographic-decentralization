# Heterogeneous Authorization, Stable Keys & Bitcoin Compatibility

[English](CUSTODY_AND_COMPATIBILITY.md) · [简体中文](CUSTODY_AND_COMPATIBILITY.zh-CN.md) · [繁體中文](CUSTODY_AND_COMPATIBILITY.zh-TW.md)

**Language scope:** English is the complete authoritative edition. The Chinese companions are condensed reading guides; consult this edition for the full technical detail, security conditions and test limitations.

**v0.7 research clarification.** CAH2 remains an unactivated research format. This revision changes neither that format nor the signing code, and introduces no BIP or consensus activation. Preserve user choice; routine refresh and rotation are optional, not mandatory in the proposed custody policy.

## 1. Distinguish three architectures

| Architecture | Off-chain design | On-chain enforcement |
| --- | --- | --- |
| Conventional threshold MPC | One signature family, secret shares across participants | One standard signature |
| Heterogeneous multisignature | A uses Schnorr, B ML-DSA, C SLH-DSA, independent complete keys | Each required signature verified |
| Heterogeneous multi-family MPC | Each family has its own threshold group; groups may use different parties or thresholds | All mandatory standard family signatures verified |

Assigning a different algorithm to each participant is a heterogeneous multisignature, not automatically a cryptographic threshold protocol. Do not add incompatible private shares or treat distinct signatures as interchangeable scalars. Use an all-of policy where desired; loss of a mandatory group blocks spending. Shared participants/devices can correlate failures.

For compatibility with today's Bitcoin, independent PQ signatures may be used for off-chain approval before a standard Bitcoin Schnorr/ECDSA threshold signature is produced. This adds custody protection, but not on-chain PQ resistance: an attacker able to forge the sole chain-verified signature could bypass the off-chain checks. Changing the MPC protocol, signing sessions, participant distribution or refresh procedure needs no chain change if the standard public key, signature, sighash and script behavior remain valid. Changing the complete key requires a valid spend to a new output for existing UTXOs.

Native CAH2 all-of verification of ML-DSA/SLH-DSA is not implemented in present Bitcoin. A suitable new witness version or carefully designed soft-fork rule could enforce it. BIP-342 reserves unknown public-key types and upgrade paths, but they do not currently validate a new algorithm; nonempty signatures for unknown key types can succeed under current rules. Never fund an unactivated output believing PQ checks already apply. Existing script techniques can express certain hash-based constructions, but that is distinct from native CAH2, and script limits, costs, malleability and alternative spend paths must be analyzed. For Taproot designs, an ECC key-path bypass remains a PQ vulnerability unless the activated design removes or otherwise addresses that path; simply assuming a hidden/unknown internal secret is not sufficient against an adversary solving discrete logs. No off-chain-only cryptographic wrapper can change consensus's accepted forgery condition.

## 2. Stable key mode: security without frequent refresh

Secure protocols can support repeated signing with stable private keys and shares. A fixed lifetime count does not make signing unsafe or safe. Static shares can accumulate across time: a mobile attacker obtaining a threshold number of still-valid shares over years may recover/control a key even without simultaneous compromise. An attacker exploiting a protocol, RNG, side channel or implementation can bypass a simple share-count model. Distinct algorithms help contain one family's compromise only while a remaining mandatory family, the verifier, authorization and shared dependencies remain secure.

Default research policy: independent long-lived family keys; individually secure, single-use secret nonce/session material as required by the algorithm; independent transaction authorization; optional risk-triggered share refresh or complete-key migration. Periodic security review and tests, not forced routine key changes. No absolute guarantee for static custody.

| Control | Operational requirement |
| --- | --- |
| Distributed key generation | Reviewed protocol, avoid full key appearing on one device; no assumption DKG exists for every candidate |
| Nonces and preprocessing | Algorithm-specific safe generation; no reuse where forbidden; durable atomic use/burn, crash and rollback handling; no deterministic single-signer nonce transplanted to multiparty signing |
| Isolation | Independent roots, RNGs, devices, operators and backups where feasible; no unconditional common approval oracle |
| Side channels and proofs | Reviewed constant-time/fault-resistant libraries, proof/share checks, authenticated transcripts, fail closed |
| Threshold and availability | Consider 2-of-3, 3-of-5, 4-of-7, 5-of-9 only with reviewed threat model; greater threshold costs coordination and recovery |
| Monitoring | Rate-limit anomalous requests, investigate abort patterns, inspect software/firmware, test backup/recovery; not a cryptographic proof |
| Refresh / rotation | Optional after risk review or suspected exposure; use audited proactive protocol and original valid authorization |

Increasing threshold changes the count of independent shares needed by a basic static compromise model and unavailable shares tolerated (respectively 2/1, 3/2, 4/3, 5/4), not a guarantee against arbitrary cryptanalysis or correlated compromise. If each family still produces one standard signature, the chain size stays the same.

## 3. Risk of refresh and key rotation

Share refresh preserves the underlying key and group public key, so does not require a transfer if policy unchanged. Refresh adds attack surface: malicious contributions, before/after leakage correlations, synchronization failures, stale backups, unsafe erasure, loss of quorum and RNG faults. Elementary local Shamir refresh is not automatically a secure proactive protocol. Use verified refresh epoch transitions and independently reviewed corruption assumptions. No universal safe interval.

Complete-key rotation changes the public key and generally needs on-chain migration; it adds entropy generation, backup, reorg, transaction/destination and fee risks. An old unspent output remains exposed until moved. Keep optional migration capability. Confirm new key recovery and output policy, preserve the old policy until migration is safely finalized, and never silently reduce required algorithms. If a full key is known compromised, merely refreshing shares does not restore secrecy. Consider emergency migration while remaining required families can prevent unauthorized spending. Fresh change keys are optional and require recovery design. No blanket forced algorithm retirement is implied; separately proposed consensus retirement needs independent debate.

## 4. Ordinary signer nonce safety

The ordinary multi-family signer is not immune: repeated effective ECDSA or Schnorr nonce on different messages under one key can expose it; biased or partially leaked secrets can also be dangerous. BIP-340 standard synthetic nonces bind private key, public key, message and auxiliary randomness; repeated auxiliary randomness is not the same as repeated effective nonce. Fresh auxiliary randomness remains preferred, and secure key generation is indispensable. RFC 6979 deterministic ECDSA, EdDSA deterministic nonce derivation, and FIPS 204/205 deterministic or hedged variants must be used according to their own specifications. ML-DSA's secret sampling/masks have different leakage conditions; SLH-DSA does not have the same algebraic nonce-reuse recovery equation. Both still need side-channel/fault protections. Do not share key/nonce secrets across algorithms or assume an application-level hash fixes unsafe implementation.

FROST requires its own protocol-specific fresh nonce generation and use rules; never transplant BIP-340 single-signer deterministic nonce derivation into threshold signing. Review the existing ordinary C++ Schnorr demo's directly random scalar nonce and plan a BIP-340-standard hedged implementation or audited library, with standard vectors, forced constant auxiliary input, entropy failure and fault tests. Do not claim this code change was made here.

See [previous local tests and limitations](LONG_TERM_KEY_SECURITY_VALIDATION.md), [full leakage research](LONG_TERM_KEY_SECURITY.md), [compact signatures](../multi-algorithm-signatures/COMPACT_SIGNATURES.md), [scaling](../post-quantum-scaling/README.md). Full distributed proactive and PQ threshold implementations, hardware anti-rollback, ordinary nonce-hardening code and chain integration remain open.

References: [BIP-340](https://bips.dev/340/), [BIP-341](https://bips.dev/341/), [BIP-342](https://bips.dev/342/), [RFC 9591 FROST](https://www.rfc-editor.org/rfc/rfc9591.html), [RFC 6979](https://www.rfc-editor.org/rfc/rfc6979.html), [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final).
