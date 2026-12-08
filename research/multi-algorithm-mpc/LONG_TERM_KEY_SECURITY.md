# Long-Term Leakage Resilience for Multi-Algorithm MPC

**v0.7 — [Stable-key custody and Bitcoin compatibility](CUSTODY_AND_COMPATIBILITY.md):** Distinguish heterogeneous multisignature from per-family MPC; optional risk-triggered refresh and rotation, off-chain compatibility boundary, ordinary nonce hardening and compact scaling. No forced routine refresh, no automatic downgrade.

[English](LONG_TERM_KEY_SECURITY.md) · [简体中文](LONG_TERM_KEY_SECURITY.zh-CN.md) · [繁體中文](LONG_TERM_KEY_SECURITY.zh-TW.md)

**Language scope:** English is the complete authoritative edition. The Chinese companions are condensed reading guides; consult this edition for the full technical detail, security conditions and test limitations.

**Security research extension v0.6 — 2026-12-06.** English is authoritative. Proposed custody controls and tested local arithmetic/state models, not a proved leakage-resilient threshold scheme, production wallet, BIP or deployed consensus. CAH1/CAH2 on-chain formats are unchanged.

> Decentralize mathematical assumptions and secret-key control; contain failure of an individual signing system.

## 1. Repeated signing and historical evidence

A sound threshold protocol under its stated security assumptions supports repeated chosen-message signing without inherently exposing the key. "One signature per algorithm" means one final component signature per authorization, not one signature per key lifetime. Internal MPC rounds, rejection sampling and aborts still matter. Long-lived keys accumulate implementation and operational exposure: nonce bias/reuse, malformed proofs, selective aborts, concurrency, side channels and progressive corruption of shareholders.

Fireblocks' BitForge disclosure (August 9, 2023) identified missing proof checks in GG18/GG20 and failure-handling deviations in some Lindell17 implementations. These are specific historical vulnerabilities, not a universal signature-count threshold or evidence against all MPC. RFC 9591 requires single-use FROST nonces, secure randomness and input validation; FROST is not post-quantum. The existing repository Schnorr code is educational FROST-inspired arithmetic, not an audited FROST implementation.

## 2. Independent families and threat model

For each consensus-activated family f, use an independently generated key, distinct entropy/nonce domain, reviewed family-specific threshold protocol and independently authenticated signing environment. CAH2 commits the full ordered policy before funding. Every mandatory family must authorize the same transaction context; no fallback accepting a subset. Prefer separate administrative domains, hardware, software and backup controls where practical. A shared mnemonic/master key, coordinator, identity provider, RNG or HSM fleet can cause correlated failure. Domain-separated derivation from one root is not equivalent to independent roots if that root is stolen.

| Failure | Conditional consequence |
| --- | --- |
| One required family's complete secret or algorithm fails | Remaining mandatory secure family can still block a fresh unauthorized spend |
| One participant is compromised | Below the applicable threshold, security depends on the protocol and corruption model |
| Attacker accumulates threshold shares across time | Proactive security may help only under a proved mobile-adversary model |
| All still-secure families' signing capabilities compromised | All-of protection fails |
| Shared transaction approval or policy verification compromised | Can bypass multiple layers at once |
| Required quorum unavailable | Funds cannot spend; availability must be engineered without weaker fallback |

Do not multiply compromise probabilities without evidence of independence; do not add security bits. Adversarial possession of a complete key cannot be reversed by refreshing shares of that same key.

## 3. One-time signing and crash persistence

Off-chain authorization binds policy commitment, canonical transaction, family and slot, key identifier, participant set, protocol version, epoch, fresh session ID and authenticated transcript. Every participant independently verifies the transaction and policy; the coordinator is not an approval oracle.

State design: NEW -> RESERVED -> CONSUMED or BURNED; ABORT is terminal. Reserve an exact canonical public nonce commitment identity in durable storage before publishing the commitment. Atomically consume it before secret-dependent signing or release of any response. Failures, uncertain writes, timeout, restart and rejected protocol messages burn affected state; never resurrect it. A new attempt needs independently approved context and fresh nonces. Scope identities to the stable logical family/key/participant, not a session or epoch that allows duplicate commitments to bypass checks. For protocols with multiple nonce commitments, enforce the required single-use rules for individual nonce material as well as the complete tuple. A unique session ID alone does not prevent RNG reuse. Do not store secret nonce material in logs. Logs, backups and diagnostic traces must not expose secret-dependent values.

The [Python SQLite journal model](examples/nonce_journal.py) demonstrates atomic reservation/consumption and burning outstanding reservations after restart, including abrupt subprocess exit. It models a public commitment identifier, not actual nonce generation or a signing backend. The model deliberately demonstrates that an older empty database state accepts an already used identifier. Local durable storage is NOT rollback-proof. Production needs a separately protected monotonic anchor (e.g. independently audited hardware counter or replicated anti-rollback state), authenticated reconciliation, exclusive startup recovery and a fail-closed process if the anchor is unavailable, inconsistent or stale. Storage hardware must honor durability guarantees; neither SQLite nor an HSM label alone proves security. Backups cannot reactivate spent precomputation. Design power-loss, concurrent-process, restored-image, device-cloning, journal-corruption and malicious-coordinator tests before integration.

## 4. Share refresh: feasible arithmetic, security not automatic

For a local Shamir 2-of-3 Schnorr example, a share is s_i = x + a*i mod q. Refresh via zero-constant polynomials whose sum changes the slope but not x. Public verification shares change; the aggregate public key stays unchanged, so this arithmetic does not require a new on-chain output. The [Python](examples/refresh_model.py) and [C++](examples/refresh_model.cpp) models verify contributions against elliptic-curve commitments and check all three two-party public-key interpolation combinations across five epochs. The complete key is initially generated by a trusted dealer; refresh arithmetic does not reconstruct it. These standalone refresh models are not networked and do not themselves produce post-refresh signatures; separate subsequent signing experiments are described in section 8. The models do not enforce constant-time processing or secure erasure, and keep all shares in one process.

**Critical distinction:** this elementary refresh is not a proof of proactive security. With a degree-one zero-constant mask, observing one party's before/after secret share across a refresh reveals information about the mask; a mobile adversary able to observe transitions may correlate different epochs. Rejecting mixed epoch labels in honest software does not prevent an attacker from performing algebra offline. Do not deploy this demonstration as proactive 2-of-3 MPC.

Use an independently reviewed proactive protocol with explicit corruption bounds including the refresh boundary, authenticated private channels and verifiable consistent commitments, complaint/exclusion rules, agreed epoch activation, atomic local state replacement, secure erasure, recovery and participant re-enrollment. Old and new epoch shares must not be combined by honest signing services. Suspend signing or use a formally specified safe transition; invalidate outstanding nonce/preprocessing state on refresh. Prevent backup rollback. Verify that retained honest secrecy and corruption assumptions match the real device topology. The Zcash Foundation FROST project documents refresh implementations; BIP-340 compatibility and the particular proactive security model still require evaluation. There is no universal safe refresh interval.

## 5. Post-quantum backend feasibility

| Family | Threshold signing evidence | Proactive refresh status in this project |
| --- | --- | --- |
| BIP-340/Schnorr | FROST-compatible ecosystem and separate BIP-340 adaptations; two-round protocols | Local refresh arithmetic tested; local post-refresh signing now tested separately; distributed proactive protocol not integrated |
| ML-DSA | Mithril and Quorus (NIST MPTS 2026 / USENIX research), FIPS 204-compatible signature verification | Plausible research direction; must prove refresh for the exact secret-share representation, shortness bounds, correlated randomness, rejection sampling and adversary model |
| SLH-DSA | Generic secure computation of FIPS 205 signing is possible in principle; secret hash evaluations are expensive | No integrated standard-compatible threshold/refresh implementation established here |

NIST MPTS reports Mithril supporting DKG and sharing an existing key, with reported signing under 20 ms locally and under one second on a global WAN for its evaluated settings. Quorus reports online communication as low as about 150 KB per party per rejection-sampling round in specified protocols. These are external research results, not measurements of our combined system or proof of proactive refresh.

For ML-DSA, do not reuse Schnorr scalar-polynomial refresh on lattice key material without a protocol proof: short shares, auxiliary state and secret-key consistency matter. For SLH-DSA, securely evaluate the signing algorithm on secret-shared seed material without reconstructing a complete secret or sending private hash inputs to an untrusted host. Generic MPC may refresh underlying shares if the specific composition supports it; efficiency and security remain open engineering questions. Project Eleven's 2026 SPHINCS-G benchmarks explore shifting costly secret hashing offline; that modified construction and its parameter/signature-budget assumptions are not identical to standard SLH-DSA. NIST's Haystack research concerns stateful hash signatures, not stateless SLH-DSA. Do not substitute them under the same algorithm ID. Stateful/preprocessed designs introduce strict anti-reuse, lifetime and storage obligations.

## 6. Key rotation versus share refresh

| Mechanism | Public key | Chain effect | Addresses complete key compromise? |
| --- | --- | --- | --- |
| Nonce/session rotation | Unchanged | None | No |
| Proactive share refresh | Unchanged | None if policy/key unchanged | No |
| Generate independent fresh keys and migrate | Changes | New policy commitment/output | Yes, for funds successfully moved before unauthorized spending, assuming new keys and authorization are secure |

One optional wallet policy is to generate independently backed-up fresh family keys for a new change output after a spend, verify the destination policy and recovery before signing, and migrate remaining UTXOs under the original valid all-of authorization when exposure or a policy trigger requires. This is a risk-dependent custody choice, not a requirement to rotate after every spend or evidence that correctly used stable keys are inherently unsafe. Do not claim an address can be changed in place or old UTXOs become protected merely by changing local keys. Retain old authorization until valid migration confirms with the chosen reorganization safety policy; maintain safe recovery for pending or replaced transactions. A compromised family may be removed only through valid original authorization or a previously agreed consensus mechanism, not an automatic downgrade. Rotation reduces long-lived key exposure but adds backup, fee, privacy, availability and synchronization costs. No arbitrary signature-count or calendar threshold is asserted as cryptographic safety.

## 7. Implementation and acceptance gates

Phase A (local models in this revision): independent key/nonce design, durable journal prototype and refresh arithmetic; maintain separate MPC and ordinary signature adapters, shared CAH2 verifier unchanged.

Phase B: integrate audited BIP-340 threshold signing with a reviewed proactive protocol, authenticated epoch transitions, independent approval and rollback-safe nonce storage; extend the passing local post-refresh signature tests to real isolated participants, recovery, crashes and malicious participants.

Phase C: evaluate Mithril/Quorus compatibility with the exact ML-DSA parameters and adversary model; measure DKG, online and offline computation, communication, memory, failure recovery, refresh and key rotation. Evaluate SLH-DSA separately; never claim a full-key stand-in is MPC.

Phase D: distributed isolated devices, independent security review, formal combiner and proactive security analysis, malicious coordinator and correlated-failure tests, then Bitcoin integration under activated consensus. Test full-key leakage containment by test-only backend substitution (not cryptanalysis); test common-root compromise, unavailable quorum, stale backups, rollover and reorg safety. Do not use any local model with funds.

## 8. Additional executed tests: signing after refresh and key rotation

The separate [Python](examples/test_refresh_signing.py) and [C++](examples/test_refresh_signing.cpp) tests each execute five refresh epochs and generate three real BIP-340 signatures per epoch from the updated 2-of-3 shares. They check the published BIP-340 vector 0 and reject changed messages. All 30 post-refresh signatures passed. This extends the earlier interpolation-only arithmetic models without establishing proactive security. The C++ signing test has no durable journal. Python integrates the SQLite journal, reserves the x-coordinate of each individual public nonce point (conservatively catching opposite-point reuse within the same key/party domain), and consumes all four records before partial signature computation. It uses a worker-local database connection for the parallel CAH2 signing path and burns only the session's outstanding records. Eight-way competing reservation and consumption each had exactly one winner; crash/restart and rollback-limit tests remain separate. This is a local test model, not distributed storage, reliable anti-rollback or a complete production nonce lifecycle. Secret nonces are fresh per call and are not logged.

A real three-family CAH2 policy-rotation test generates two independent sets of Schnorr, ML-DSA-65 and SLH-DSA-128s keys, refreshes each Schnorr key's shares, signs the same synthetic context under each full committed policy, and verifies both witnesses. The two cross-policy commitment substitutions fail. The PQ keys are complete local keys; this is not PQ MPC and is not an actual UTXO migration. No old-key revocation is implied. The exact tested sources were checked by SHA-256 before upload. Reproduce the complete local suite with `sh test_long_term_security.sh` from this directory. No upstream ML-DSA run: the clone prerequisite failed with DNS resolution for github.com; no result invented. Next priority is the separately reviewed Mithril/Quorus integration, then measured SLH-DSA secure computation.

The [local validation record](LONG_TERM_KEY_SECURITY_VALIDATION.md) documents exactly what ran. No new complete threshold backend, proactive security proof, distributed signing integration or benchmark is claimed.

## References (accessed 2026-12-06)

- [Fireblocks, BitForge, August 9, 2023](https://www.fireblocks.com/blog/bitforge-fireblocks-researchers-uncover-vulnerabilities-in-over-15-major-wallet-providers).
- [RFC 9591, FROST, especially sections 5 and 7](https://www.rfc-editor.org/rfc/rfc9591.html).
- [Herzberg et al., Proactive Secret Sharing, CRYPTO 1995](https://research.google/pubs/proactive-secret-sharing-or-how-to-cope-with-perpetual-leakage/).
- [Zcash Foundation FROST, refresh feature](https://github.com/ZcashFoundation/frost).
- [NIST MPTS 2026, Mithril and Quorus](https://csrc.nist.gov/Events/2026/mpts2026).
- [Quorus, USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock).
- [FIPS 204 ML-DSA](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final).
- [NIST Haystack threshold stateful hash signatures](https://csrc.nist.gov/presentations/2026/mpts2026-3a6).
- [Project Eleven, SPHINCS-G hardware and MPC research](https://research.projecteleven.com/articles/sphincs-g-benchmarks).
