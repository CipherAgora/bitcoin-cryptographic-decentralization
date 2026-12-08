# Engineering study: Bitcoin Core and cryptographic pluralism

[English](engineering.md) · [简体中文](engineering.zh-CN.md) · [繁體中文](engineering.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are section-aligned reading guides; consult this English source for exact detail.

**CipherAgora · v0.11 · Research, not a consensus specification**  
[Main proposal](../README.md) · [简体中文](../README.zh-CN.md) · [繁體中文](../README.zh-TW.md)

## 1. Evidence, scope and baseline

The [Manifesto for Decentralized Money](manifesto.md) defines the project's normative mission. Engineering success means preserving the voluntary option of decentralized money, legitimate ownership, independent validation, network continuity and monetary integrity across successive cryptographic changes. The mission is not evidence of a practical attack, a guarantee of safety, or justification for lowering security review standards.

For a crisis-readiness program, maintain a public evidence and dependency record; assess separate signature and PoW alternatives before activation; rehearse migration and conditional retirement in isolated networks; evaluate wallet accessibility, resource costs, economic security, reorgs, and recovery; and require independent review of each deployment. Failure to demonstrate a safe transition is a reason to revise it, not to grant emergency discretion. The current C++ model covers only simplified lifecycle and accounting behavior.

Source inspection is pinned to the Bitcoin Core `v30.0` release tag, rather than an unpinned latest branch. Selected files were read through GitHub's repository file API; the blob identifiers below make the observations reproducible. The validation and PoW files were also read at the tagged public raw URLs. This is static source inspection, not a completed Core patch, compiled testnet node, cryptographic audit or full security proof. Proposed file changes, tests and new policy formats are research directions. No witness version, opcode, algorithm suite or activation height is assigned here.

| Observed code at v30.0 | Relevance |
|---|---|
| [`src/script/interpreter.cpp:346–383`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L346-L383), blob `07fda48c493f8973e67513aeb09af16df8f25ba7` | `EvalChecksigTapscript` handles 32-byte Schnorr keys and treats other non-empty key types as upgradeable. Policy can discourage unknown types. This is a soft-fork hook, not deployed new signature support. |
| [`src/script/interpreter.cpp:1843–1865`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1843-L1865) and [`src/script/script.h:28`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/script.h#L28), blob `b556aae6060d61065638b22c7c9d403667e78f61` | `ExecuteWitnessScript` enforces 520-byte stack-item limits for ordinary executed witness scripts. |
| [`src/script/interpreter.cpp:1912–1997`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/interpreter.cpp#L1912-L1997) | `VerifyWitnessProgram` dispatches v0, v1 Taproot, pay-to-anchor and other version/size combinations. Existing Taproot has an EC key path. Reserved combinations can be accepted under old consensus even when discouraged by relay policy. |
| [`src/script/sigcache.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/script/sigcache.cpp), blob `77ffbabdf09246e451c71d13736abe2e58e98e03` | Separate ECDSA/Schnorr cache entry computations and verification paths. A new family needs domain-separated caching, or no cache until correct. |
| [`src/policy/policy.h:48–56`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/policy/policy.h#L48-L56), blob `23993dd705e5fd637ead7d1a9330bd8383d326fd` | Additional standardness constraints, including 80-byte standard Tapscript stack items; changing only relay policy cannot change consensus. |
| [`src/validation.cpp`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/validation.cpp) (`MemPoolAccept::ConsensusScriptChecks`, `CheckInputScripts`, `ConnectBlock`, `CheckBlockHeader`, `ContextualCheckBlockHeader`) | Mempool and block validation must agree under the appropriate activation flags; header PoW and contextual difficulty are separate checks. |
| [`src/primitives/block.cpp:11–14`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/primitives/block.cpp#L11-L14), blob `27da161e1e5a134c49a5ecf9d1d25433d47b42a0`; [`src/hash.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/hash.h), blob `34486af64a1da0e4ee20714db0a92f4f310d5841` | `CBlockHeader::GetHash` hashes the serialized header through `HashWriter::GetHash`, which performs double SHA-256. Block identity and work hash are coupled. |
| [`src/pow.cpp:12–77`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/pow.cpp#L12-L77) and [`src/consensus/params.h`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/consensus/params.h), blob `6344349b8661ee2c1a55cf4491b8736879c7dcaf` | `GetNextWorkRequired` and `CalculateNextWorkRequired` use the prior chain's target, configured interval and timespan. One global difficulty model. |
| [`src/chain.cpp:126–140`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/chain.cpp#L126-L140), blob `4e2d1bf0ac86b1ddf3045ae2df2851963a5ed29e` | `GetBlockProof` derives integer work from the target: floor(2^256 / (T+1)), for valid nonzero target T. That is expected uniform 256-bit hash trials, not dollars, joules or cross-algorithm security. |
| [`src/node/blockstorage.cpp:230`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/blockstorage.cpp#L230), blob `3c01ff2e8d62c9439b4586a88299dba384dbe47c`; [`src/headerssync.cpp:209`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/headerssync.cpp#L209), blob `ae7187f48b211b106c07329a43bf448d1a7af28d` | Block indexing, best-header tracking, reload, and header pre-sync/redownload rely on cumulative work; a new work model must address all of them. |
| [`src/node/miner.cpp:166–178`](https://github.com/bitcoin/bitcoin/blob/v30.0/src/node/miner.cpp#L166-L178), blob `e75bc3a603b56cd2cbe6a61a151c5ec95c9950b8` | Block construction obtains target and one subsidy plus fees. Changes must preserve one issuance schedule, not multiply subsidy by algorithm count. |

Related deployed specifications: [BIP-141](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki), [BIP-340](https://github.com/bitcoin/bips/blob/master/bip-0340.mediawiki), [BIP-341](https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki), [BIP-342](https://github.com/bitcoin/bips/blob/master/bip-0342.mediawiki). Existing research proposals: [BIP-360](https://github.com/bitcoin/bips/blob/master/bip-0360.mediawiki), [BIP-361](https://github.com/bitcoin/bips/blob/master/bip-0361.mediawiki); both were listed as drafts when consulted. Coordinate with their authors and other PQ work, rather than claiming a new, competing BIP number.

## 2. Track S: signature diversity, feasible first step

**Engineering target: signature coexistence and on-demand replaceability.** Prototype support for concurrent independently reviewed signature families, user selection among active formats, and an explicit migration path. The test plan must demonstrate successive additions rather than a single permanent successor; changes to active committed output semantics must not permit unauthorized spending. Replacing protection for existing coins requires a valid spend into a new output or an explicitly authorized recovery path. An approved, active scheme can be chosen now under its rules; an unknown or unactivated scheme cannot.

### S1. New policy format rather than a global cryptographic switch

Proposed research candidate: a fresh, consensus-assigned native witness program whose commitment represents a versioned authorization policy. It does not expose a spendable elliptic-curve output key. The program is not assigned a version in this draft: unused versions and sizes must be checked against other proposals and deployments. A P2MR-style script-only commitment is an alternative to a dedicated structured-policy format; compare both with upstream work. A new rule that rejects some spends old nodes accept can be introduced by soft fork if *all* other requirements (serialization, weight, witness, validity) are compatible. Unactivated versions are not secure addresses under existing consensus. Do not fund them on any network with real assets.

Illustrative policy commitment (not a wire format):

```text
policy = (format_version, threshold, [(scheme_id, parameter_id, key_commitment), ...])
program = H_tagged("BCD/policy/v1", canonical_encode(policy))
witness = (policy, selected_key_material, selected_signatures)
```

`H_tagged` is a placeholder for a reviewed domain-separated commitment with a specified hash and length. Any chosen common hash is a common dependency; plan versioned migration and model its collision and preimage risks separately. Use a fixed maximum number of entries, canonical encodings, bounded lengths before allocation, strictly ordered unique identifiers, and explicit policy limits. If the design counts independent families, count families rather than distinct keys or parameter IDs within a single family. Unknown identifiers inside this proposed activated policy envelope fail deterministically; upgradeability belongs to a separately defined consensus format, not a permissive fallback. Do not insert an unguarded recovery branch or a legacy EC key path.

A signature binds a fixed, reviewed transaction digest and context to the policy commitment and scheme/parameter identifiers. Specify the input outpoint, amount, output script, transaction version, sequences, locktime and all outputs (initial prototype: no partial-sighash options), plus an unambiguous network/domain policy and signature version. Exact serialization and interaction with existing signature-hash semantics need a formal specification; this document does not define the bytes or consensus rules. The verifier must not depend on clocks, locale, floating point, external services or network requests. Key material is independently generated or derived with reviewed scheme-separated derivation; separate devices and entropy sources may improve independence. No claim of perfect independence is possible.

Example verification sequence:

```text
if not consensus_rule_active: apply pre-existing rules
else:
    decode the bounded witness canonically or reject
    match the committed policy or reject
    reject unknown algorithms, duplicate families and disallowed parameters
    compute reviewed, domain-separated transaction digest(s)
    validate distinct authorized key commitments and signatures
    enforce deterministic, bounded verification cost
    accept only if the declared threshold is met
```

Choose one PQ family for an initial regtest experiment; then add a second *mathematically distinct* family. In a true 2-of-2 composition, a forger needs to defeat both under the stated security assumptions, but losing either signing key can prevent authorized spending. In a 2-of-3 composition, loss of one key can be tolerated, but compromise of two families can allow forgery. These are idealized availability/security statements, not cryptographic proofs. Wallet UI must explain all alternate paths. Existing Schnorr and ECDSA share secp256k1; they do not count as independent mathematical families.

### S2. Practical constraints: why an extra CHECKSIG is insufficient

The ordinary Tapscript stack item maximum is 520 bytes. ML-DSA-44 has a 1,312-byte public key and a 2,420-byte signature (FIPS 204, Table 2; see also [RFC 9964](https://www.rfc-editor.org/rfc/rfc9964.html)). A 32-byte key commitment fits, but the opening key and signature do not fit as single ordinary stack elements. A new public key type alone is not enough for this encoding. New bounded witness handling or a separately specified chunked/committed proof format is needed; do not globally raise script limits. SLH-DSA (FIPS 205) offers a different assumption family but generally larger signatures. Candidate selection needs independent cryptanalysis, parameter review, constant-time signing, reproducible vectors and a cross-platform verifier. [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final) and [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final) are reference standards, not automatically Bitcoin-suitable implementations.

With ordinary witness weighting (one weight unit per witness byte), the two ML-DSA-44 fields alone contribute 3,732 WU, before their length prefixes, policy, other witness data, transaction base bytes and rounding. Adding CompactSize prefixes and an item-count prefix yields 3,739 WU for a standalone two-item vector. This is an illustrative serialization bound, not a proposed final transaction or block capacity. The [illustrative research calculations](../research/README.md#illustrative-research-calculations) document this arithmetic. Measure verification throughput on low-end nodes, maximum adversarial block verification time, memory, block propagation, disk growth, transaction fees and migration congestion. Standardness and DoS budgeting may need stricter limits than valid witness sizes; count algorithm-specific worst-case verification work rather than just signature number. Do not adjust consensus from mutable benchmark results or remote APIs.

### S2a. Cost accounting and service boundaries

A cost comparison must match the security service. TLS key establishment and record protection are distinct from an application signature authorizing a transfer. Using the same ML-DSA-44 parameter set produces the same 2,420-byte raw signature in a bank or a proposed Bitcoin format. Reusing a connection can amortize its handshake; it does not remove any separately required transaction signature. See [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [TLS 1.3](https://www.rfc-editor.org/rfc/rfc9846.html), and the [transaction-authorization guidance](https://cheatsheetseries.owasp.org/cheatsheets/Transaction_Authorization_Cheat_Sheet.html).

For Bitcoin, fix the workload, input and signature counts, encoding, retention and block-weight rules before estimating growth. Report added bytes separately from total bytes, and per-node storage separately from replicated network totals. The signature-size ratio is not the total-node-cost ratio. If the [block-weight limit](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki) remains fixed and binds, higher transaction weights reduce the number that can fit; constant transaction throughput and unconstrained chain-size growth cannot both be assumed. Verification, bandwidth, storage, wallet integration and migration need separate measurements.

Long-run hardware improvements may offset some costs, but do not establish a fixed dollar budget, multiplication factor or unchanged access to independent validation. Assess them as scenarios, including constrained devices and network links. The [banking/Bitcoin post-quantum cost study](../research/post-quantum-costs-and-trust/README.md) develops these accounting boundaries and distinguishes cryptographic security from ownership, decentralization and monetary value.

### S3. Candidate change map

| Proposed area | Intended change (not implemented) |
|---|---|
| `src/script/interpreter.cpp`, `.h`; new reviewed verifier module | Explicit activation-gated dispatch and deterministic parser; separate signing context; avoid legacy bypass. |
| `src/script/sigcache.cpp`, `.h` | Audit keys for scheme/parameter/format/digest separation; test cache hits and misses across activations and invalid inputs. |
| `src/consensus/params.h`, deployment configuration, `src/validation.cpp` | Define activation and rule flags on the candidate chain; block/mempool and reorg consistency. |
| `src/policy/policy.cpp`, `.h`, output classification and address encoding | Standard relay policy only after correct deployment; per-format weight/verification policy. |
| Wallet, descriptor, PSBT and signing interfaces | Canonical descriptors that commit threshold and families; new key/seed backup and restore formats, signer interop, fee estimation and explicit hardware capability detection. Do not reuse old private keys by default. |
| Unit, functional and fuzz tests | Add standard vectors, invalid witness boundaries, malformed serialization, signature context, activation and reorg, resource budgets, wallet round-trip. |

The listed exact source hooks were inspected in the pinned code; wallet and testing modules are integration targets, not audited implementations. A new consensus verifier and witness format require public review, reproducible builds and compatibility testing across versions and architectures before any mainnet proposal.

### S4. Common address format and independent authorization policies

See the [address architecture study](address-architecture.md). Prefer investigating the existing `bc1` network convention and BIP 173/350 checksums with a consensus-defined versioned output commitment. Separate visible network/format markers from internal scheme identity and policy. Compare the wallet-facing consequences of a common policy envelope with independent output versions. Investigate `src/key_io.cpp`, `src/bech32.cpp`, `src/script/solver.cpp`, descriptors and wallet/PSBT integration as candidate locations (not changes made by this release). Encoding changes alone do not establish consensus validity. Unknown schemes in the proposed activated policy envelope must fail closed, and a hidden commitment does not tell the sender whether a policy is active; research authenticated metadata and compatibility before any deployment.

The standalone [C++17 address experiment](../research/cpp/address.cpp) uses a non-Bitcoin `bcdemo` HRP, Bech32m arithmetic and SHA-256 via OpenSSL libcrypto. It creates different commitments for different scheme/key fixtures within one format. Six address test groups and nine existing lifecycle groups passed local Release and UBSan builds. This is not a Core patch, actual address generation for Bitcoin, or real signature validation. No assigned witness version or mainnet prefix is proposed.

## 3. Track M: migration, sunset and recovery

**Optional retirement and no-sunset baseline.** The ability to retire a mechanism is a research requirement; actually retiring any mechanism is not. New algorithms may be introduced without imposing expiry, migration deadlines or any restriction on existing valid outputs or work. Compare indefinite coexistence, voluntary deprecation under unchanged validity rules, and separately adopted restrictions, temporary disablement or permanent retirement. Model the consequences of both keeping a weak algorithm and restricting it, including ownership, liveness and common-mode failures. No mandatory deflation or migration is proposed. The illustrative H_no_new_legacy and H_sunset phases below apply only if explicitly included in an adopted restrictive transition.

Do not make signature deployment contingent on changing mining. First publish a secure destination format, activate it through a reviewed rule, and give wallet developers, exchanges, custodians, self-custody users and dormant holders a viable path. Estimate the UTXO migration backlog by output type and size, not by balance alone. Block space is scarce; worst-case migration demand competes with ordinary payments, and a rush could increase fees and leave small outputs uneconomic to move.

A research state machine can define `H_enable`, `H_no_new_legacy` and `H_sunset` in a specific activated upgrade (no concrete heights proposed). Each phase has separate semantics:

- Before `H_enable`, do not use new formats for value. After it, verify new formats and keep old spending rules initially.
- Restricting creation of precisely specified legacy output forms requires explicit consensus wording, avoiding accidental bans on data/commitments or grandfathered transactions. Wallet deprecation and relay policy alone do not invalidate a block.
- Later, restrict insecure legacy spend paths prospectively without altering historical transactions. Check all relevant authorization paths, not just P2PKH addresses; analyze public-key exposure, Taproot key paths, multisig, scripts with alternative branches and BIP-361's separate recovery ideas.
- Any recovery claim must be objectively verified and preserve the old owner's authority rather than the mere ability to forge an old signature after compromise. A pre-compromise commitment may support some owners; it cannot recover all outputs automatically. For legacy UTXOs, enabling spends rejected by old rules is generally a hard-fork change; a recovery path compatible with old validity still needs a rigorous design. No discretionary transfers, ownership registry, or oracle declaring lost coins.

Test the height boundaries, reorgs across each boundary, mempool revalidation, old-node compatibility, unchanged historical replay, and recovery failure cases. No fixed deadline until the safe migration route, evidence, fees, accessibility and community acceptance have been assessed. Effective supply contraction can follow permanent unspendability; temporarily restricted coins are not lost, and already lost coins must not be double-counted. Total issued supply and the subsidy schedule remain distinct from spendable supply. Price is not a consensus target.

## 4. Track W: multi-algorithm proof-of-work

**Engineering target: mining coexistence and on-demand replaceability.** Research concurrent approved work mechanisms securing one ledger, with miner choice bounded by deterministic scoring and production rules and a repeatable deployment path for new and retired algorithms. Full replaceability includes the ability to remove mandatory SHA-256d work for future blocks if security and liveness are demonstrated and a compatible network transition is adopted; an additive proof is not a substitute for that goal. Historical block identification and validity must remain interpretable. No lane may be treated as a safe automatic fallback solely because it is available.

### W1. Why a one-line hash switch cannot work

Bitcoin's existing header hash also identifies a block. A new PoW function should not accidentally alter historical block IDs, prevhash links, Merkle commitments or transaction IDs. A new proof commitment may be necessary while preserving the old identity function where secure; if the identity hash itself becomes unsafe, that is a separate migration problem. Source inspection shows difficulty, block validity, accumulated work, miner construction, index loading and P2P header synchronization share the current work assumptions. Consensus must define exact proof data and binding to the block template/parent, canonical encodings, new header or commitment semantics, target and retarget rules, chain scoring, and pre-/post-activation boundaries. Proof and commitment construction must not contain a circular hash dependency.

For a uniformly distributed 256-bit hash and target T, expected trials are 2^256/(T+1). Bitcoin stores integer work from this expression. A unit of SHA-256d trials is not a unit of memory-hard evaluations, electricity, rentable hardware cost, or economic security. Adding these counts, even with static normalized coefficients, does not prove equivalent resistance to attack. Consensus must not take dynamic USD prices, hardware quotes, or forecasts from an external oracle. Any conversion must be exact, deterministic, specified and evaluated under wide changes in relative costs.

### W2. Compare three architecture candidates, not just one

| Candidate | Rule | Main question | Compatibility |
|---|---|---|---|
| W0: baseline | Existing SHA-256d | Reference security, costs and concentration | No change |
| W1: additive proof | Require existing valid SHA-256d header **and** a separately bound additional proof, potentially carried in an old-valid block commitment | Does the extra independent work materially help security without imposing unacceptable liveness and resource costs? | A restrictive soft fork may be possible if the entire block remains valid to old nodes; SHA-256d is still required. |
| W2: independent lanes | Permit a block satisfying one of multiple approved work rules; per-lane difficulty and deterministic chain selection | Can the system resist compromise of one lane, rental and difficulty shocks while remaining live? | Genuine alternatives accepted without valid old SHA-256d work are generally a hard fork. |
| W3: mixed confirmation | Constrain contributions across work families or require a mix of work over windows | Can constraints prevent the cheapest lane from dominating without halting when a lane disappears? | Depends on exact old validity; replacing old work generally hard forks. |

W1 is an experimental bridge, not a mechanism to retire SHA-256d. Research proof ordering and a non-circular template commitment before coding; a coinbase commitment does not automatically make an auxiliary proof safe or available to headers-only clients. W2/W3 are not recommended mainnet changes at present. Fixed per-family quotas may become liveness bottlenecks; fallback can reintroduce the weakened path. A rule giving all valid work equal block share does not establish equal security. No automatic switch to the currently most profitable algorithm.

### W3. Economic model and validation plan

For each candidate lane, model honest and adversarial resource supply, hardware ownership and rental, energy and capital costs, latency, switching friction, reward allocation, and how changed difficulty responds over time. Define a common block interval target (aggregate, not one issuance schedule per lane). Enforce one reward per valid block, the existing subsidy schedule by height, and fees under one ledger. Calculate distribution of confirmation times, reorganization resistance, attack cost, safety/liveness under failed algorithms and infrastructure concentration. Model expected profitability independently of protocol validity. Require comparisons with W0 and attacks across correlated algorithms and hardware. A toy script is provided to show the difference between raw trial counts and economic costs; it is not a mining simulator or a secure chain-selection rule.

Candidate integration targets: `src/primitives/block.*`, `src/pow.*`, `src/consensus/params.h`, `src/chain.*`, `src/node/blockstorage.cpp`, `src/headerssync.cpp`, `src/validation.cpp`, `src/node/miner.cpp`, network serialization, block-template interfaces and mining protocols. Specify database upgrades/reindex, header pre-sync anti-DoS, verification cost, orphan handling, chain-selection tie breaks and historic chain-work boundary. Do not change `GetBlockSubsidy` or introduce independent reward streams merely because there are more algorithms.

## 4A. Track A: extensibility across consensus deployments

The [C++ lifecycle experiment](../research/cpp/lifecycle.hpp) and [tests](../research/cpp/lifecycle.cpp) illustrate separate signature and PoW namespaces, height-indexed activation/retirement, abstract threshold eligibility, old-policy-authorized migration, permanent versus temporary restriction, and unchanged height-based subsidies. The model assumes a fixed pre-adopted schedule, successful signature checks represented as IDs, distinct hypothetical outputs and known keys, no fees, no recovery outside its policy, and hypothetical accepted block counts. It does not implement a real signature, proof verification, chain selection, dynamic difficulty, transaction serialization, full UTXO state, activation signaling, or Bitcoin Core integration. Historical-context checks are not a full reorganization simulation.

Measure the retirement effects independently: signature-side stock contraction from new permanent locks, and PoW-side change in issuance flow per wall-time window from changed accepted block count. No automatic reduction in existing BTC due to retiring a PoW lane. A permanent subsidy cut by height or retrospective restriction based on mining provenance would alter monetary or ownership rules; neither is proposed. Test recoverability, double counting of lost coins, candidate-chain boundary semantics and failures of remaining active mechanisms before any deployment. A price increase is not guaranteed.

**Repeated replaceability is a first-class acceptance requirement for both tracks, not a mandate to retire.** Independently exercise A, then A+B, then A+B+C, then compare continued A+B+C with B/C after a hypothetical reviewed retirement of A, as described in the [replacement drills](agility.md#replacement-and-coexistence-drills-illustrative-research-requirements). Each transition must specify old/new validity sets, activation context, rollback/reorg behavior, migration prerequisites, resource constraints and independent security evidence. Evaluate compromised-key or failed-lane cases before deployment, including whether the remaining active mechanisms can actually preserve safety and liveness. If requirements are not met, do not activate or retire. On-demand readiness is not a unilateral change or an automatically triggered emergency fork. Actual Bitcoin Core prototypes and security evaluations remain open work.

See [Cryptographic Agility and Extensible Consensus Architecture](agility.md) ([简体中文](agility.zh-CN.md) · [繁體中文](agility.zh-TW.md)). This track governs the repeatability of S, M and W. Separate consensus deployment state from algorithm dispatch; the active algorithm table is derived from adopted rules and candidate-chain context, never a mutable external registry or plugin. Namespace immutable scheme/parameter/format identifiers and keep historical semantics. In the proposed active policy envelope, unknown scheme identifiers fail closed; this is distinct from Bitcoin's pre-existing reserved upgrade hooks. Accepting a previously rejected identifier relaxes those old rules; design separate reserved witness/leaf/version upgrade points rather than assuming every new algorithm is a soft fork. Do not fund unactivated reserved forms. BIP 9 version bits are an example of deployment signaling, not authorization by miners alone.

The next specification must define canonical encodings, bounded verifier interfaces, commitment dependencies and historical/activation validity matrices. Compare old/new-node acceptance, reorg state, cache isolation, unknown-ID rejection, policy substitution, wallet migration and PoW proof binding. For PoW, separate proof from block identity and scoring; an extension admitting blocks invalid under current SHA-256d consensus normally requires a hard fork. The architecture retains one issuance schedule and does not select IDs, activation heights, recovery mechanisms or final work weights. The new document includes illustrative pseudocode only; no Bitcoin Core patch or executable agility implementation is delivered here.

### Track A0. Standalone C++17 implementation and future Core integration

The [C++ model and build instructions](../research/cpp/README.md) provide the repository's reproducible lifecycle experiment. The experiment uses immutable schedules, separate signature/PoW identifiers, abstract threshold authorization, checked integer-satoshi arithmetic, and height-based subsidies. It was compiled locally and passed nine test groups both in Release and with undefined-behavior checks enabled. These tests establish only the documented toy behavior. Historical queries are not chain reorganization tests; PoW ID acceptance is not proof verification.

For the pinned v30.0 baseline, the following are *candidate integration research locations*, not files modified by this release:

| Research responsibility | Bitcoin Core location | Required work before integration |
|---|---|---|
| Signature policy and verifier dispatch | `src/script/interpreter.cpp`, `src/script/sigcache.cpp` | Specify consensus encoding, transaction/policy binding, verifier implementation, cache domains, resource limits and invalid-input vectors. Never substitute a caller-supplied ID for a real verified signature. |
| Consensus activation and retirement | `src/consensus/params.h`, `src/versionbits.cpp`, `src/validation.cpp` | Specify deployment rules in candidate-chain context, old/new validity sets and reorg behavior. Use deterministic consensus parameters rather than runtime mutation. |
| Multiple PoW mechanisms | `src/pow.cpp`, `src/primitives/block.h`, `src/chain.cpp`, `src/validation.cpp` | Specify actual header/proof commitments, per-lane targets, economic security, difficulty, cumulative work and fork choice; evaluate compatibility and hard-fork requirements. No proof security is implied by this model. |
| Monetary accounting and migration | `src/validation.cpp`, wallet and functional-test paths | Preserve height-based subsidy and legitimate authorization, specify UTXO migration and all recovery paths, reject duplicate spends, and distinguish permanent lock from temporary restriction. |

Do not modify Core's real validation behavior until a concrete protocol specification, reproducible vectors, isolated regtest experiments, resource analysis and independent review are available. Signature and PoW tracks remain separate. The C++17 choice keeps the experiment portable and does not assert that the pinned Bitcoin Core build itself uses C++17. No patch against Bitcoin Core has been produced.

### Track A1. User choice, market discovery and interoperability readiness

See [algorithm choice and rapid interoperability](algorithm-choice.md). The following are proposed acceptance gates, not completed tests:

| Gate | Required demonstration |
|---|---|
| Choice | A user creates outputs under two or more already active independent policies; a validating node accepts all consensus-valid policies, regardless of local preference. A new verifier is not admitted by wallet configuration. |
| Compatibility | Independent wallets, watch-only wallets, hardware signers and services round-trip versioned descriptors, commitments and signing data; unsupported versions and metadata fail closed, without silent downgrade. |
| Signature transition | Simulate a weakness in one of several active schemes. New destinations use unaffected choices, existing outputs migrate only under valid old authorization or an adopted recovery path. Measure time, fee/weight budget, key exposure, coverage and remaining locked assets. |
| Mining transition | Simulate retirement of an active work mechanism separately. Validate remaining lane capacity, hardware compatibility, difficulty, cumulative work, historical context, reorgs and economic security. A market price or raw hashrate is not a consensus oracle. |
| Repeatability | Introduce a further scheme through reviewed deployment, both with existing mechanisms retained and after a separately justified optional retirement. Independent validation and height-based monetary rules remain intact. No compulsory retirement. |

The C++ demo sources are unchanged in v0.11. Prior lifecycle and address tests illustrate toy policy eligibility and encoding, not actual interoperability or rapid recovery. This release claims no new test execution, consensus patch or deployment.

## 5. Research acceptance matrix

| Gate | Required evidence before advancement |
|---|---|
| S0: specification | Canonical format and digest, precise semantics, threat model, shared assumptions, independent review; no unallocated network identifiers used for real value. |
| S1: single-family prototype | Regtest-only patched Core; positive/negative known-answer vectors; same result across architectures; malformed witness and resource limit fuzzing; compare block/mempool rules. |
| S2: composite prototype | Cross-family threshold correctness, missing and duplicate signatures, mismatched keys, wrong transaction context, unknown IDs, key compromise and recovery tests, no weak alternative path. |
| M0: migration | Measured UTXO mix, block-weight and fee scenarios, signing/backup interop, accessible migration tools, activation/reorg tests, recovery proof security. |
| W0: research comparison | Baseline model validated against existing rules; dynamic simulation with multiple hash/resource types; evaluate reorg and liveness under lane loss, cost shocks, concentration and timestamp/difficulty manipulation. |
| W1: implementation feasibility | Independent experimental network; historical replay, header sync, reindex, network partition, chain-selection tests and mining compatibility; no claim of activation readiness. |
| All tracks: public review | Disclose assumptions and negative results; adversarial independent review; precise activation process; no supply changes, unilateral activation or price triggers. |

Do not confuse a successful unit test with cryptographic security, a successful regtest block with mainnet deployment, or a prediction-market price with consensus legitimacy. The first publishable engineering milestone is a documented, reviewable signature-format experiment; multi-PoW remains independent longer-horizon research. Implementation, formal proofs, benchmarking, UTXO data collection and full simulations remain open work.
