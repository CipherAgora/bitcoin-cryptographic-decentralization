# Cryptographic Agility and Extensible Consensus Architecture

**CipherAgora · v0.11 · Independent research specification sketch (non-normative)**

[English](agility.md) · [简体中文](agility.zh-CN.md) · [繁體中文](agility.zh-TW.md) · [Main proposal](../README.md) · [Engineering study](engineering.md)

## 1. The enduring design goal

The [Manifesto for Decentralized Money](manifesto.md) sets out the project's normative purpose: preserve the voluntary option of decentralized money across generations. Agility is a means, not an end. A retirement or activation that undermines ownership, independent verification, network liveness or monetary integrity is not a successful defense. Preparedness must be built and tested before a crisis; evidence and adopted consensus rules remain mandatory.

**Decentralization of mathematical trust is the philosophical aim.** Neither the signature layer nor the PoW layer should depend permanently on one mathematical assumption. Open proposal and competition are permissionless; adoption remains independently verified consensus. Repeated introduction, coexistence, deactivation and retirement are coequal design requirements, not just a one-time PQ migration.

**The two independent, coequal objectives are multi-algorithm signatures with on-demand replaceability, and multi-algorithm mining with on-demand replaceability.** Neither a fixed signature family nor a fixed mining algorithm should be an irreplaceable protocol dependency. Keep alternative approved mechanisms active before a crisis where doing so is demonstrably safe. A choice among active mechanisms follows existing rules; introducing a new mechanism or retiring an existing one requires the applicable consensus deployment. "On demand" denotes preparedness and the ability to initiate a transition whenever evidence warrants it, not an instantaneous or unilateral change to rules, a guaranteed recovery, or a mandatory emergency deadline.

Bitcoin should be able to introduce new signature and proof-of-work (PoW) algorithms throughout its lifetime, allow reviewed alternatives to coexist and compete, and retire unsafe mechanisms without changing its monetary constitution. The goal is not a one-time transition to a post-quantum algorithm. It is the institutional and technical ability to repeat safe transitions as knowledge changes.

Hayek's dispersed-knowledge and discovery-through-competition arguments motivate open research and the freedom to propose alternatives; economically accountable signals (audits, reproducible challenges, adoption and mining investment) can inform that process. They do not establish cryptographic security or enact consensus. As [RFC 7696](https://www.rfc-editor.org/rfc/rfc7696.html) (2015) explains for Internet protocols, algorithm identifiers and modular implementations help transitions. Bitcoin differs: every validating node must independently apply the same historical consensus rules; there is no bilateral negotiation of block validity and no central registry operator.

Agility means *permissionless proposal, reviewable implementation and consensus-defined activation*, not permissionless execution of new consensus code. This is a research agenda, not a claim that existing Bitcoin supports arbitrary runtime algorithms.

## 2. Separation of concerns

| Layer | Responsibility | Invariants |
|---|---|---|
| Monetary constitution | Ledger, UTXOs, issuance schedule | Preserve historical block validity, one ledger, one subsidy schedule and existing issuance ceiling |
| Consensus deployment | Deterministic rule epochs, activation and retirement | No authority, miner vote, market price, mutable external registry or oracle overrides validity |
| Signature policy | Algorithm-specific verifiers and explicit cross-family composition | Committed policy, fixed parameters, no silent downgrade, bounded deterministic execution |
| PoW policy | Proof verification, target, retarget, chain selection and liveness | One canonical history; no arbitrary addition of incomparable work or extra subsidy |
| Wallet/mining applications | Choice among active mechanisms, migration and readiness | Never fund unactivated outputs or mine under unsupported rules |

Implementation modules may be replaceable at build time; the consensus meaning of an already deployed identifier must not be silently changed. A compiler plugin, shared library, remote configuration, or runtime download cannot introduce a new mainnet consensus rule. A full node must enforce all active rules relevant to blocks it validates, not just its wallet's preferred algorithm.

## 3. A versioned, consensus-defined algorithm manifest

Use separate namespaces for signature schemes, PoW proofs, and hash/commitment primitives. An entry is a reviewed specification, not arbitrary executable data. This conceptual schema is not a wire encoding:

- `kind, scheme_id, parameter_set, format_version`: immutable identity within its namespace; no reuse for incompatible algorithms.
- `security_family, dependencies`: explicit common assumptions, hashes, entropy and implementation dependencies. Family membership is a reviewed property, not a user-declared label.
- `canonical_encoding, verifier_spec, test_vectors`: exact byte-level behavior, malformed-input rejection, deterministic implementations.
- `resource_limits`: maximum input/proof sizes, verification work and memory bounds; signature and PoW costs need different models.
- `activation_rule, creation_rule, spend_rule, retirement_rule`: specified in adopted deployments; PoW instead needs production/validation and chain-scoring rules. No unreviewed automatic dates.
- `migration_spec, compatibility, recovery_rules`: old-node behavior, historical replay, wallet/miner migration, and legitimate recovery where possible.

A manifest may be documented in a repository, but the effective rule table must follow consensus software/specifications and the candidate chain's activation state. Nodes do not fetch it from GitHub, accept a miner-published identifier, or vote on validity. Version and namespace are committed wherever necessary to prevent substitution and replay. Historical entries remain interpretable after retirement.

## 4. The extensibility trap: how new algorithms actually become valid

In this study's proposed policy envelope, an activated verifier must reject unknown scheme identifiers and malformed proofs. This is a design requirement for that envelope, not a claim that every existing Bitcoin format rejects every unknown type. Changing such an existing rejection to acceptance is a relaxation relative to nodes enforcing that format; an algorithm ID alone does **not** make it a soft fork.

Bitcoin's existing upgrade hooks are relevant: [BIP 141](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki) provides witness versions; [BIP 342](https://github.com/bitcoin/bips/blob/master/bip-0342.mediawiki) includes upgradeable key/leaf/opcode mechanisms (see also BIP 341). Older nodes may treat reserved forms as valid without enforcing the future conditions. New nodes can introduce restrictive rules for a correctly reserved form by soft fork, if the complete change preserves old validity. Reserved forms are not safe authorization before activation; wallet and relay policy must prevent accidental funding. Unknown scheme IDs inside the proposed activated policy envelope remain fail-closed. Reserve future upgrade space at the *outer* format level rather than weakening active validation. Exact version assignments, resource limits and activation proposals require separate review, including interactions with BIP 360 and other proposals.

Two approaches should be compared: (A) independent consensus-defined witness versions or reserved leaf/opcode upgrades for new schemes; (B) a carefully specified extensible envelope with separate future-version slots, activated only by a restrictive deployment. Neither lets a sender install an arbitrary verifier. Version capacity, costs, fallback risks and compatibility must be evaluated before selecting a design.

## 5. Signature track: add, coexist, compose, retire

The desired result is not merely support for one new post-quantum scheme: it is concurrent support for several independent signature families and a repeatable means to replace any family. A wallet can select an active algorithm when creating a new output; replacement for existing funds requires valid authorization and migration (or a committed recovery path) before compromise where possible. An old output's spending policy must never acquire arbitrary new authorization automatically. Keep cryptographic identity immutable and preserve historical verification.

1. Propose a new scheme with fixed parameters, canonical encoding, reviewed verification and reproducible positive/negative vectors.
2. Select an unused, safe upgrade route; specify the full sighash, policy commitment, resource bounds and old-node validity. No elliptic-curve bypass for a policy intended to resist curve compromise.
3. Implement and test in isolated regtest; activate through an independently reviewed consensus change before wallets expose the output type.
4. Users choose among active policies or explicitly commit an AND / k-of-n cross-family policy. Signatures bind to the transaction intent, input and committed policy/algorithm identities; no trying alternative algorithms after verification failure. Count genuinely distinct families rather than multiple parameters of the same family.
5. Migrate by spending under the original valid policy into a new output. Existing UTXOs do not automatically gain new authorization methods; an alternative path is usable only if the original commitment and the active rules allow it. An output that needs a compromised key for migration may be unsafe to move; study pre-compromise commitments and objective recovery separately.
6. Distinguish deprecation (wallet defaults, education, relay policy) from consensus restrictions on new outputs or spends. Retirement preserves the original rules for validating history. No silent substitution of a retired signature with a weaker one.

The first practical prototype should target a dedicated new output/leaf format with a bounded verifier and a single PQ scheme; then add an independently reviewed second family and a combined authorization experiment. The existing 520-byte stack-item bound, witness weight and resource budget are engineering constraints; see [engineering.md](engineering.md). A format or activation is not selected here.

### Common address encoding, independent authorization

The [address architecture study](address-architecture.md) separates the network prefix and format version from scheme identifiers and the committed authorization policy. Multiple active schemes may share a visible address format while different policies have distinct commitments. No parser change alone authorizes a new scheme. The proposed activated policy envelope must fail closed on unknown scheme identifiers; use separately reviewed deployment mechanisms for extensions. A syntactically valid commitment is not a proof that its hidden policy is active or safe. Wallets need a supported descriptor or authenticated policy information before making such assertions.

## 6. PoW track: extensibility requires a new security model

The desired result is a reusable framework with multiple approved PoW algorithms coexisting on one ledger, bounded miner choice among active mechanisms, and a path to introduce, replace and retire any mining algorithm as necessary. A successful additive SHA-256d-plus-proof experiment would not establish SHA-256d replaceability. Full replacement requires a safe design that can validate new blocks without the retired proof while preserving economic security, deterministic chain selection, liveness, historical validity and issuance. Do not infer that a surviving active lane can secure the entire network merely because its proof is valid.

A new PoW algorithm requires more than a hash function and an identifier. Its proof must be canonically encoded, bound to the block template and parent without circular dependencies, verified with fixed bounds, and connected to a deterministic chain-selection rule. Define independent or coupled target adjustment, aggregate block interval, work scoring, reorganization behavior, header sync and liveness under a lane outage. Hash counts, joules and dollar costs are not interchangeable consensus units. Evaluate attack costs, rental capacity, ASIC concentration, switching incentives and relative-cost shocks off chain; consensus scoring cannot depend on live prices.

- Bridge candidate: require existing valid SHA-256d plus an additional independent proof bound to the same block. A restrictive soft fork may be possible if old nodes still accept every new-valid block. This does not remove SHA-256d.
- Alternative-lane candidate: allow blocks without valid legacy SHA-256d work under a new approved proof rule. This generally requires a hard fork. An eventual multi-PoW framework would still need an explicitly adopted rule for adding/removing lanes and scoring them; initial activation does not grant unlimited future authority.
- Mixed-work candidate: require a reviewed combination or distribution of work over a window. Assess failed-lane liveness, cheap-lane domination and downgrade/fallback; do not assume equal block share implies equal security.

Separate block identity, Merkle/transaction commitments and PoW verification. Changing SHA-256d as a mining proof is not automatically a migration of every other hash dependency. Keep old IDs and historical interpretation where secure; a compromised commitment hash requires independent analysis. One accepted block earns the existing height-based subsidy and fees; new algorithms must not create additional issuance streams.

### Rapid switching and interoperability requirements

The [algorithm-choice study](algorithm-choice.md) treats freedom among active algorithms as an explicit design objective, separate from changing consensus. Use common interfaces and canonical, versioned, domain-separated encodings; provide capability discovery, explicit user selection, and migration checks in wallets. Alternative verifiers must already be active and independently reviewed for rapid use; never negotiate away a required signature or silently fall back to a weaker scheme. New algorithms must follow reviewed deployment rules; unknown scheme IDs in the proposed active policy envelope remain invalid. For mining, require independently validated work rules, compatible equipment, a viable remaining security budget, and deterministic cumulative work. One node must verify all consensus-valid mechanisms, not reject valid transactions or blocks merely because its operator prefers another active algorithm.

## 7. Deterministic lifecycle and activation boundaries

**Optional retirement, not a mandatory lifecycle.** The lifecycle is a set of capabilities, not a prescribed sequence. Continuing A alongside B/C/D is valid while adopted rules and security permit; adding B does not start a countdown to disable A. Voluntary deprecation does not change consensus validity. Only independently reviewed and adopted restrictions can change eligibility. Evaluate a no-retirement branch alongside conditional restriction/retirement, for both signatures and PoW. Never infer mandatory migration, stock contraction or subsidy reduction from algorithm diversity.

Explicitly separate policy deprecation, temporary restriction and permanent retirement. A new algorithm may be proposed at any time; disablement must follow a specified adopted deployment, not an arbitrary runtime flag. Test old and new validation at each boundary. Preserve migration and historical verification.

| Phase | Meaning |
|---|---|
| Proposed / Reviewed | Off-chain work and reproducible evidence; no authority to produce or spend under a new rule |
| Scheduled / Activated | A particular consensus deployment specifies when rules apply; activation is computed from the candidate chain |
| Coexisting | Active alternatives coexist; wallet/miner choice does not change node validity |
| Deprecated | Policy-level migration incentives and warnings; any consensus creation restriction requires an adopted rule |
| Retired | Explicitly adopted restriction at a deterministic boundary; historical verification remains available |
| Recovery / Locked | Objective authorized recovery only where supported; unresolved outputs may remain locked, never reassigned by discretion |

Activation may use a reviewed height or deployment state (e.g., version-bits mechanisms such as [BIP 9](https://github.com/bitcoin/bips/blob/master/bip-0009.mediawiki)); miner signals are readiness information, not unilateral authority. Define activation relative to the chain being validated, not local wall time or an observer's preferred tip. Reorganizations across activation boundaries must recompute the applicable state and revalidate mempool/wallet/miner views. A retirement rule may separately restrict creation, spending or PoW production; do not apply future rules to old blocks or retroactively destroy the ledger.

Illustrative decision flow (pseudocode only):

```text
rules = consensus_rules_for(candidate_parent, candidate_height)
verify_block_using(rules, block)
for each spent output:
    resolve its committed policy and applicable rules
    reject unknown IDs in the proposed active policy envelope, bad encodings and disallowed paths
    verify all explicitly required signatures under bounded verifiers
apply the existing subsidy schedule
```

Unactivated reserved forms follow existing consensus semantics, not the above proposed-envelope rejection rule; they must not be used for real funds. The pseudocode omits full historical validation, UTXO handling, activation algorithms, cache, PoW and chain selection. It is not consensus code.

### Replacement and coexistence drills (illustrative research requirements)

Run independent, repeatable transitions for both signature and PoW tracks; A, B and C are placeholders, not selected algorithms or proposed deployment dates.

| Epoch | Signature exercise | Mining exercise |
|---|---|---|
| E0 | Establish a baseline active family A and valid historical outputs | Establish a baseline proof A and historical block validation |
| E1 | Introduce B by an adopted upgrade; A and B coexist; test user choice and hybrid policies | Introduce B under a specified consensus architecture; A and B coexist; test aggregate timing, scoring and miner choice |
| E2 | Introduce C through another reviewed upgrade; migrate eligible A outputs to active B/C policies | Introduce C through another reviewed upgrade; test miner transition, relative-cost shocks and failure of each lane |
| E3a (retain A) | A, B and C remain valid; users may voluntarily migrate without forced sunset | A, B and C remain active if the common security and liveness rules permit; miners may choose other lanes |
| E3b (optional restriction/retirement) | Restrict/retire A only if justified, after validated migration and an adopted rule; preserve historical verification | Retire A for new blocks only if justified by independent security and liveness evidence and an adopted rule; preserve historical validation and issuance |

Show exact old/new-node validity and fork compatibility at each boundary; test reorgs in both directions, mixed-version nodes and wallets, failed activation, malformed or unknown IDs, compromised keys, unavailable signing families, failed or economically weak mining lanes, and the absence of an unauthorized fallback. Evaluate urgent transitions separately, including attack evidence, readiness of alternatives, time to migrate, and chain-split risk. If required evidence is missing, the transition is not approved; the drills are not an automatic emergency switch. Demonstrating two additions and one retirement per track is a research milestone, not proof of indefinite future extensibility.

### Monetary effects of retirement

Signature retirement may contract effective spendable stock when an otherwise eligible output permanently loses all valid authorized paths; migration or a sufficient active hybrid path preserves eligibility. PoW retirement alone never removes already-issued coins. With unchanged subsidy by height, fewer accepted blocks in a fixed time window reduce the flow of issuance in that window, not the existing stock; difficulty adjustment may restore normal pace. Do not target a chain halt. Study net eligible stock and new issuance separately; do not treat price appreciation as a guaranteed effect. A separate monetary-rule change would be required to permanently reduce issuance by height. See the [toy model](../research/cpp/lifecycle.hpp) and [tests](../research/cpp/lifecycle.cpp); no actual signatures, PoW, or consensus are implemented.

The [standalone C++17 model](../research/cpp/README.md) implements the lifecycle experiment and includes bounded integer arithmetic tests. It exercises only the pre-adopted schedule and abstract policy accounting; actual cryptographic verifiers, work validation, activation, chain selection and recovery remain research gates.

## 8. Research deliverables and acceptance gates

| Milestone | Evidence required before advancing |
|---|---|
| A0 — Specification | Versioned namespaces and canonical encodings, historical and future-version validity matrix, explicit dependencies and threat model |
| A1 — Signature prototype | Regtest-only patch; independent vectors; wrong-policy, unknown-ID, downgrade, malformed and resource-exhaustion tests; deterministic verification on multiple architectures |
| A2 — Lifecycle | Pre-/post-activation, activation reorgs, mempool revalidation, old-output and recovery cases; wallet backup/restore and migration fee/capacity tests |
| A3 — Multi-PoW | Separate model comparing SHA-256d baseline, additional proof and alternative lanes; independent difficulty/chain score, proof binding, headers, reorg, outage and rental-hash simulations |
| A4 — Review | Published reproducible results, external audit, compatibility and economic review; independent community discussion before any deployment proposal |

A generic Bitcoin-wide extensible consensus protocol is not yet specified or implemented. In particular, no numeric IDs, block heights, activation threshold, recovery mechanism, mining weights, final wire format, or security proofs are selected here. Existing arithmetic scripts are illustrative, not an agility implementation. This is a proposal for incremental, reviewable research, not a claim of safe mainnet activation.

**Open competition in discovering cryptography; independent consensus in adopting it. Algorithms can evolve. The monetary principles should endure.**
