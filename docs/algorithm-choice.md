# Freedom of Algorithm Choice, Market Competition and Rapid Interoperability

**CipherAgora · v0.12 · Independent research sketch, not a BIP**

[English](algorithm-choice.md) · [简体中文](algorithm-choice.zh-CN.md) · [繁體中文](algorithm-choice.zh-TW.md) · [Main proposal](../README.md)

## 1. A decentralized currency cannot permanently depend on one algorithm

The project's philosophical premise is that decentralized money should outlive any particular cryptographic construction. A network may be decentralized in its nodes and issuance yet retain a common mathematical failure point. Post-quantum security is a reason to begin, not the final destination. Study distinct signature, proof-of-work and commitment dependencies; diversity is meaningful only when common failure modes, resource limits and security margins are independently evaluated.

## 2. Free choice within one interoperable consensus

**Core Principles**

- **Nodes:** Support all activated cryptographic algorithms and independently validate transactions and blocks under common consensus rules.
- **Users:** Freely choose or combine signature algorithms; miners freely choose mining algorithms.
- **Market:** Discover more secure and efficient cryptographic mechanisms through open competition.
- **Protocol:** Enable long-term coexistence, continuous introduction, rapid interoperability, on-demand replacement, and optional retirement.

**One Bitcoin network. One shared ledger. Multiple cryptographic algorithms. No irreplaceable algorithm dependency.**

These are research objectives. Choice is among independently reviewed, consensus-approved active mechanisms; new activation, restrictions and retirement require adopted rules. User and miner preferences do not override consensus validity. Rapid switching requires prepared alternatives and, for existing outputs, legitimate authorization. Retirement is optional.

| Participant | Freedom and responsibilities |
|---|---|
| Users | Choose or compose reviewed, active signature policies; understand costs and security assumptions; authorize their own migration. |
| Wallets and service providers | Compete on usability, transparent fees, implementation quality and cross-format compatibility; honor explicit policy choice, reject unsupported features and never silently downgrade. |
| Miners | Choose among active PoW mechanisms within common work rules; compete on efficiency while accounting for hardware concentration, lane security and network liveness. |
| Researchers and developers | Openly propose, challenge, benchmark and independently verify new algorithms and implementations. |
| Validating nodes | Enforce the same adopted validity rules, including all allowed algorithms; no private verifier or market oracle can override consensus. |

A competitive market for security mechanisms protects one currency, not separate algorithm-specific currencies. User migration, audits, security challenges, verification costs and miner capital allocation are informative signals. They do not prove security or authorize confiscation, unilateral rule changes or automatic forks. Markets facilitate discovery; mathematics provides verification; decentralized consensus determines adoption.

## 3. Prepare compatibility before a crisis

Keep multiple reviewed and actually active alternatives where safe. Investigate a common versioned authorization envelope and Bitcoin address convention, with distinct committed policies; common wallet interfaces, descriptors, signing requests, PSBT extensions, canonical transaction binding and capability checks; independently implemented verifiers and deterministic activation/retirement rules. Large post-quantum keys and signatures still require resource budgets. A format change by itself cannot activate a verifier or guarantee compatibility with old nodes, wallets or hardware.

For new outputs, choosing a different active policy should not require a new consensus change. For already funded outputs, switching requires an authorized spend into a new policy or an explicitly adopted recovery path. Precommitted alternatives may help, but an OR policy can inherit its weakest path and an AND policy can lose availability when one required mechanism fails. Do not assume every compromised output is recoverable. PoW lane changes require compatible mining equipment and secure difficulty, chainwork, header and fork-choice rules; alternate capacity is not assured. No software-only or instantaneous switch is guaranteed.

## 4. Illustrative readiness drill

**Retirement is a choice, not a requirement.** The exercise branches after the introduction of alternatives. Participants can choose B or C while A remains valid; A may remain active for the long term. The optional restrictive branch requires separate evidence and adopted consensus rules. A crisis does not automatically trigger retirement, and a safe outcome need not include any retirement. Evaluate risks of retaining a weak mechanism as well as restricting it.

A, B and C are abstract identifiers, not selected cryptographic algorithms or dates. Each signature and mining track is assessed independently.

| Stage | Available options | Required demonstration |
|---|---|---|
| Prepare | A, B and C already active under reviewed rules | Independent implementation, common wallet/node interfaces, migration rehearsals and viable PoW capacity |
| Detect weakness in A | B and C remain available | Publish verifiable evidence and warnings; allow explicit choice of unaffected active alternatives without weakening old authorizations |
| Transition | B and C used by migrating participants | Verify original authorization, recipient policy, resource and compatibility checks; assess economic and liveness risks separately for PoW |
| Continue A (optional no-retirement branch) | A, B and C remain available under unchanged rules | Voluntary migration and competition continue; assess ongoing security, resource costs and concentration |
| Restrict/retire A (optional, if justified and adopted) | B and C remain valid under the new rules | Deterministic activation, historical replay and reorg tests, no arbitrary seizure or silent fallback |
| Introduce D later | A (if retained), B, C and D if approved | Repeat admission and compatibility review without mandatory dependence on A |

This is an acceptance exercise, not a guarantee of a safe response time. Evaluate elapsed migration time, block/fee capacity, wallet and hardware coverage, unsupported-feature handling, residual security and recovery. If safety gates fail, reassess the transition. No market-triggered deactivation or mandatory timeline is proposed.

## 5. Research status

The [C++ lifecycle model](../research/cpp/lifecycle.hpp) and [address demo](../research/cpp/address.cpp) illustrate active scheme selection, migration eligibility and common encoding using hypothetical identifiers. Their existing tests are not real cryptographic verification, full wallet interoperability, mining or Bitcoin Core integration. This release adds requirements, not new executable behavior. Real multi-algorithm signature and mining implementations, protocol specification, and isolated-network interoperability drills remain open research. Preserve legitimate ownership, independent validation and the existing height-based issuance schedule. See [cryptographic agility](agility.md), [address architecture](address-architecture.md), and [engineering](engineering.md).

**Free choice. Open competition. Rapid compatibility. Continuous evolution. Bitcoin should endure.**
