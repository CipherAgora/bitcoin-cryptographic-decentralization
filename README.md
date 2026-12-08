# Bitcoin Cryptographic Decentralization

**Documentation language policy — English first.** [English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md). `README.md` and unsuffixed Markdown documents are the authoritative English editions; `.zh-CN.md` and `.zh-TW.md` are companion editions. New research and substantive revisions must include all three languages in the same change. Keep protocol bytes, parameters, source identifiers, commands, hashes, citations and test status identical; raw code and logs remain shared. Label condensed reading guides explicitly, rather than presenting them as full translations. If wording differs, consult the English source and correct the companions. [Research index](research/README.md) · [Engineering study](docs/engineering.md) · [Changelog](CHANGELOG.md).

**2026-12-08 research update:** [Post-quantum costs and trust](research/post-quantum-costs-and-trust/README.md) compares banking authentication, TLS, Bitcoin, Lightning and independent nodes. It separates standardized protocol sizes from hypothetical costs, corrects preliminary storage/capacity estimates, and explains why safe migration and continued independent verification matter alongside algorithm security. Includes a reproducible arithmetic model and full Simplified/Traditional Chinese editions.

**Research v0.8 — Bitcoin must evolve:** [Capacity for the AI and post-quantum era](research/post-quantum-scaling/CAPACITY_EVOLUTION.md) argues for continued meaningful base-layer expansion with evidence-led stages and independent-node safeguards; [seven new mining/validation designs](research/post-quantum-scaling/MINER_ARCHITECTURES.md). Capacity arithmetic locally tested; designs are not activated or built.

**Research v0.7:** [Next-generation mining and post-quantum scaling](research/post-quantum-scaling/README.md), [compact signatures](research/multi-algorithm-signatures/COMPACT_SIGNATURES.md), [ordinary nonce security](research/multi-algorithm-signatures/NONCE_SECURITY.md) and [stable-key MPC custody / Bitcoin compatibility](research/multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.md). Tested capacity arithmetic only; candidate algorithms, optional hardware and consensus paths remain research.

**MPC security research v0.6:** [Long-term key security](research/multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.md) extends the MPC design with independent keys, durable one-use state, share-refresh feasibility and authorized rotation. Local models only; not a proactive or PQ MPC implementation.

**Signature research v0.5:** [CAH2](research/CAH2_SPEC.md) extends the separate ordinary-signature and MPC research with a bounded two/three-family registry, including an all-PQ ordinary profile, real cross-language PQ tests and local MPC session discipline. CAH1 is preserved; no automatic downgrade or deployed consensus claim.

**Signature research v0.4:** [Multi-algorithm signatures](research/multi-algorithm-signatures/README.md) and [multi-algorithm MPC](research/multi-algorithm-mpc/README.md), each with Python/C++ demos and validation fixes. Shared [CAH1 research wire profile](research/HYBRID_WIRE.md); full distributed PQ MPC is not implemented.

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**Author:** CipherAgora  
**Version:** v0.15 — Independent research draft  
**Status:** Independent concept proposal for public review; not an official BIP, implementation, or deployment plan. English is the authoritative edition; Chinese editions are maintained in parallel.

> Bitcoin should outlive any individual cryptographic algorithm.

> **The battle to defend decentralized cryptography must be won.**
> **Modern human civilization must have decentralized money.**

These are the author's guiding convictions, not claims of inevitable victory or a demand that everyone adopt Bitcoin. The defense is peaceful: open research, responsible disclosure, independent verification, engineering and voluntary consensus. Our purpose is to preserve a meaningful decentralized monetary option for present and future generations, not to coerce users or protect an asset price. See the [Manifesto for Decentralized Money](docs/manifesto.md) ([简体中文](docs/manifesto.zh-CN.md), [繁體中文](docs/manifesto.zh-TW.md)).

**Our broader purpose:** Bitcoin is the focus of this research, not the predetermined endpoint of decentralized money. The principles of cryptographic diversity, freedom of choice and continuous evolution extend beyond any individual currency. Read [Beyond Bitcoin: Cryptography Must Also Be Decentralized](docs/beyond-bitcoin.md).

**Cross-chain engineering evidence (December 2026).** Bitcoin Cash provides a useful independent example: an experimental SPHINCS+ script spend under existing rules, a proposed generic native signature registry, and a proposed commitment-based legacy migration mechanism. These are distinct stages, not evidence that BCH is already fully quantum-resistant. [BCH case study](docs/bch-case-study.md).

**Optional cryptographic-threat contingency.** A height-based gradient moves a small percentage of each original address's baseline into an Hourglass pool and freezes an independently configured percentage of its remaining throttled balance. Free funds remain unrestricted by the special cap; a terminal freeze is optional. [Progressive Hourglass research](research/progressive-hourglass/README.md).

**Core Principles**

- **Nodes:** Support all activated cryptographic algorithms and independently validate transactions and blocks under common consensus rules.
- **Users:** Freely choose or combine signature algorithms; miners freely choose mining algorithms.
- **Market:** Discover more secure and efficient cryptographic mechanisms through open competition.
- **Protocol:** Enable long-term coexistence, continuous introduction, rapid interoperability, on-demand replacement, and optional retirement.

**One Bitcoin network. One shared ledger. Multiple cryptographic algorithms. No irreplaceable algorithm dependency.**

These are research objectives. Choice is among independently reviewed, consensus-approved active mechanisms; new activation, restrictions and retirement require adopted rules. User and miner preferences do not override consensus validity. Rapid switching requires prepared alternatives and, for existing outputs, legitimate authorization. Retirement is optional.

**Decentralization is a philosophy, not merely a network topology.** A monetary system intended to outlive any single authority should also aspire to outlive any single cryptographic assumption. Cryptography serves Bitcoin; Bitcoin should not serve a fixed cryptographic algorithm. Neither signatures nor mining should have an irreplaceable mathematical foundation. This is a design aspiration, not a proof that all shared dependencies can be removed.

**Freedom of cryptographic choice, open market competition, and rapid interoperability are core principles. A decentralized cryptocurrency must not depend permanently on any single cryptographic algorithm.** Give users the freedom to select independently reviewed, consensus-approved signature policies; give miners meaningful choice among approved work mechanisms; allow developers, researchers and the market to discover better security trade-offs through open competition. Keep safe alternatives usable before a crisis so that participants can move promptly when a weakness emerges, rather than wait for a replacement to be invented. One Bitcoin, one interoperable ledger, a common address convention where feasible, multiple competing security mechanisms. See [Freedom of algorithm choice and rapid interoperability](docs/algorithm-choice.md).

**Algorithm retirement is optional, not mandatory.** The essential requirement is replaceability, not compulsory replacement. Adding a new signature or mining algorithm must not automatically retire an existing one. Previously approved algorithms may remain active and coexist indefinitely while the adopted rules and security evidence permit. Users and miners may voluntarily migrate to other active mechanisms without requiring a network-wide sunset. No algorithm expiration date, mandatory migration deadline, forced loss of assets or automatic deflation is a design goal. Restriction, temporary disablement or permanent retirement is a separate, conditional consensus decision when warranted; it is not an inevitable stage.

**Two coequal design goals:**

- **Signature algorithms: coexistence and replacement on demand.** Multiple independently reviewed signature families should be usable concurrently. Users should be able to choose or combine active algorithms, migrate to another active policy when needed, and repeatedly introduce and retire algorithms through consensus upgrades. No signature algorithm should be permanently mandatory.
- **Mining algorithms: coexistence and replacement on demand.** Multiple independently reviewed proof-of-work algorithms should be able to secure one Bitcoin ledger under a common consensus framework. Miners should be able to choose among active mechanisms within its rules, with a repeatable path to add, replace and retire algorithms, including SHA-256d itself if a secure alternative architecture is adopted.

"On demand" means permanent architectural readiness to evolve, including during a security crisis, not arbitrary or instantaneous changes to consensus. Choice among already active alternatives is different from activation of a new algorithm. Existing coins must follow their committed authorization and valid migration paths; changing the work rules requires a compatible deployment or a coordinated hard fork. No single cryptographic algorithm should be an irreplaceable foundation of Bitcoin.

## 1. Abstract

**Civilizational objective.** Protect the continued availability of money that people can hold, transfer and independently verify without depending on a single discretionary authority. Bitcoin's ledger and monetary principles should endure even as its cryptographic mechanisms evolve. Post-quantum resilience, independent signature families and independent mining mechanisms, with repeatable addition and deactivation through consensus, are engineering paths toward that objective. No security emergency justifies unchecked control, arbitrary asset seizure, or a promise of guaranteed safety.

Bitcoin is founded on cryptography, economics, and the human pursuit of decentralization. Its lasting value proposition should not be tied to the permanent security of any particular mathematical construction. This proposal explores an architecture in which multiple cryptographic families can coexist, compete, and be replaced through openly reviewed consensus changes. The goal is to reduce correlated failure in both asset authorization and proof of work while preserving Bitcoin's ledger continuity, decentralized validation, and existing issuance rules, including its approximately 21 million BTC supply limit.

The project treats post-quantum migration and the potential for AI-assisted classical cryptanalysis as motivations for long-term resilience. It does not claim that a practical attack on secp256k1 or SHA-256 has been demonstrated.

## 2. Philosophical and economic foundations

### 2.A Monetary freedom and intergenerational responsibility

Our normative premise is that a civilization with diverse institutions should retain a viable decentralized monetary alternative. This is a defense of choice, not a claim that Bitcoin must displace all other currencies. A single point of mathematical failure can undermine independent ownership and verification even in a distributed network. Cryptographic pluralism extends the principle of distributed trust to the mechanisms of authorization and security, while acknowledging shared dependencies and the costs of complexity.

The success criterion is continuity of legitimate ownership, independently verifiable consensus, voluntary participation and monetary integrity through multiple generations of cryptographic change. Emergency preparedness must be reconciled with these values; a network that survives by surrendering them has not achieved the project's purpose.

### 2.0 Decentralizing mathematical trust

Hayek's dispersed-knowledge principle applies to the discovery of cryptographic security: no privileged authority can know the future of mathematics, quantum computing, AI-assisted cryptanalysis or hardware. Open competition, independent verification, public security challenges and economically consequential choices can reveal information that opinions alone cannot. The objective is pluralism at both the authorization and proof-of-work layers, with repeatable admission and retirement of algorithms. All nodes must still validate the same consensus rules. Diversity is valuable only when independence, security and complexity costs are assessed; replacing one monopoly of assumptions with another is not the goal.

### 2.1 Decentralization is an epistemic principle, not only a network topology

Bitcoin's resilience depends on the ability of independent participants to verify the same rules without trusting a privileged authority. Yet a network of thousands of independent nodes can share a single mathematical failure mode. We distinguish decentralization of issuance, validation, cryptographic authorization, and proof-of-work. The last two are design objectives: they do not follow automatically from increasing the number of algorithms.

F. A. Hayek's *The Use of Knowledge in Society* (1945) explains why knowledge relevant to decisions is dispersed and why prices can communicate some of that knowledge [9]. *Competition as a Discovery Procedure* (1968) treats competition as a means of discovering facts we cannot know in advance [10]. *Denationalisation of Money* (1976) challenges monopoly in monetary provision [11]. Together they motivate a principle of institutional humility: no committee, developer, miner or cryptographer can guarantee in advance which mathematical assumption will survive indefinitely.

We extend this reasoning to the **market for security mechanisms within one monetary system**: competing, independently reviewed cryptographic families, implementations, and hardware may reveal better trade-offs over time. This is our analogy, not a claim that Hayek designed Bitcoin, endorsed fixed issuance, or prescribed this protocol. Bitcoin's supply schedule is not a competition among private currency issuers. Competition occurs over the means of protecting one shared ledger, not the power to change its monetary constitution.

### 2.2 The horse race: costly signals rather than cheap opinions

Consider a horse race. A spectator can express confidence at no cost; a participant who stakes money on an outcome has a reason to investigate the horse, jockey and conditions, and bears a loss if the judgment is wrong. In a pari-mutuel pool with total stake `S` and stake `s_i` on horse `i`, the pool share `s_i/S` is an observable signal of collective willingness to risk capital. The payout also depends on the pool and fees. The aim of a rational participant is not necessarily to choose the most popular horse: a less likely horse can offer positive expected value when its price is sufficiently low. Information, wealth, risk preferences, incentives and market rules matter.

Prediction markets formalize this information-aggregation idea. In a binary event contract paying one unit if an observable event occurs and zero otherwise, a participant who estimates probability `q` and buys at price `p` has expected gross profit `q-p`, before fees and other costs. Wolfers and Zitzewitz (2004, 2006) find that such markets often aggregate useful dispersed information, while prices need not be literal probabilities [12–13]. Horse-racing research documents favorite–longshot bias [14]. Real financial exposure is therefore a mechanism for eliciting information, **not proof that a majority, the wealthiest trader, or the market is right**.

Polymarket is a modern illustration: traders take positions in outcome contracts; resolution rules and an oracle determine payouts [15]. We borrow the principle of accountable forecasts, not its oracle, wagering mechanism or governance. Robin Hanson's futarchy separates preferences about objectives from predictions about consequences [16]. We adopt a narrower distinction: the protocol's values remain subject to decentralized consensus; market forecasts inform research but never automatically activate an algorithm.

### 2.3 An incentive-compatible discovery process for Bitcoin

| Signal | What it can reveal | What it cannot establish |
|---|---|---|
| Reproducible challenges and independently funded security audits | Concrete weaknesses, verification cost, implementation quality | A mathematical proof of indefinite security |
| Wallet adoption and migration, where users choose voluntarily | Usability and willingness to protect actual assets | A mandate to retire another holder's funds |
| Mining equipment investment, fees and production costs | Operational viability, exposed capital, concentration | Validity of a block rejected by consensus |
| Optional off-chain forecasts with predeclared, measurable outcomes | Beliefs about observable events such as benchmark or test milestones | Whether a cryptographic assumption is true, or whether a rule should activate |

Publish competing candidate specifications, benchmark suites, cryptanalytic bounties and reproducible adversarial results. Define measurable success criteria before comparing candidates; distinguish reports, adversarial demonstrations, independent reproduction and actual adoption. Never reward an oracle for declaring a security failure in consensus. Funding, forecast volume, hash rate and coin holdings are not votes that override validation. Miners may signal readiness; node operators and the wider ecosystem coordinate rule adoption by choosing software and what they accept economically. No on-chain prediction-market dependency, automatic market-triggered fork, or forced consensus by capital is proposed.

### 2.3.1 Freedom of algorithm choice as a discovery mechanism

User choice must be real, not merely a list of algorithms controlled by one mandatory primitive or privileged vendor. Wallets should offer supported, active policies with understandable security, fee and compatibility information; users can select or compose them. Independent implementations and migration services should compete on verifiable quality. Miners should be able to choose among independently secured active PoW mechanisms, subject to common chain-selection and security rules. Market adoption, costs, audits, and adversarial research can reveal strengths and weaknesses; market popularity cannot certify mathematical security. Consensus admission and retirement remain independent verification and adopted rule changes, never price-triggered or dictated by the largest holders or miners. Track common dependencies and concentration: many names are not many independent security assumptions.

### 2.4 Constitutional constraints and the costs of complexity

We prioritize monetary continuity (one UTXO ledger, unchanged subsidy and issuance limit), independently verifiable rules, voluntary choice where safe, and legitimate ownership. Security is a shared public good: an individual's cheap but fragile choice may create externalities through theft, loss of confidence or congestion; multi-PoW can concentrate attack capacity in the cheapest lane. Countervailing costs include verification burden, larger witnesses, higher fees, software complexity and reduced node accessibility. The contest is not about which algorithm receives the most votes, but which design survives open scrutiny **under these non-negotiable validation constraints**.

## 3. Historical precedents

- In the BitcoinTalk discussion *Dealing with SHA-256 Collisions* (14 June 2010), Satoshi Nakamoto discussed replacing SHA-256 if its security were lost, and a gradual migration activated at an agreed block height [1]. This establishes historical precedent for algorithm replacement, not endorsement of the architecture proposed here.
- In *Dying bitcoins* (21 June 2010), Satoshi discussed the economic effect of lost coins [2]. Involuntarily disabling spendable coins by consensus rule is not equivalent to losing a key.
- BIP-340 introduced Schnorr signatures over secp256k1; conventional Bitcoin ECDSA also uses that curve [3]. Different signature formats do not automatically provide independent mathematical security.
- BIP-360 (Pay-to-Merkle-Root) is a draft addressing long-exposure quantum risks through a script-only output construction; it is not by itself a full post-quantum signature upgrade [4]. BIP-361 is a separate draft exploring migration and legacy signature retirement [5]. Its published phases contemplate restricting legacy destinations and later tightening legacy signature validation. Neither draft is an adopted consensus change simply because it is numbered.
- IETF RFC 9794 provides terminology for traditional/post-quantum hybrid schemes [6]. Myriadcoin and DigiByte provide examples of multi-algorithm PoW [7–8]; their existence does not establish suitability for Bitcoin's economic scale or security model.

## 4. Asset authorization: multiple cryptographic families

**Continuous admission and deactivation.** Study a repeatable mechanism for adding and disabling signature families whenever evidence warrants a consensus transition. Separate creation restrictions, spending restrictions and permanent retirement. Users can switch active policies for new outputs and migrate existing assets only under valid authorization. A disabled sole authorization path may make unmigrated outputs unspendable; independently sufficient active paths or valid recovery may preserve access.

**Design target: multiple signature algorithms coexisting, with the ability to replace any one as needed.** The network should support a continually evolving set of consensus-approved signature mechanisms rather than a single fixed post-quantum successor. A user should be able to select a different active algorithm for a new output, or combine distinct families in a committed authorization policy. To change the protection of an existing output, spend it under its valid original policy into a new output, or use an explicitly authorized and activated recovery path. There is no automatic rewriting of UTXOs, no signature substitution after verification failure, and no guarantee of recovery after compromise. The protocol-level mechanism for adding new algorithms should be reusable across successive generations.

### 4.1 Algorithm choice at output creation

A future consensus-approved output type could identify one or more permitted signature schemes and their public-key commitments. Different users may select different families, subject to standardized consensus rules. Candidate research families include elliptic-curve signatures, lattice-based signatures (e.g. ML-DSA), and hash-based signatures (e.g. SLH-DSA). These are examples for evaluation, not selected parameters or a recommendation to replace Bitcoin's current rules immediately.

A wallet protected solely by a compromised scheme remains vulnerable. System-wide diversity is not the same as protection for each individual UTXO.

### 4.2 Cross-family hybrid authorization

An output could require valid signatures under more than one scheme, using independent keys and binding all signatures to the same transaction intent, output policy, algorithm identifiers, and domain. For an illustrative three-family policy:

| Policy | Authorization condition | Number of fully compromised families required for forgery* |
|---|---|---:|
| 1-of-3 | Any one signature | 1 |
| 2-of-3 | Any two signatures | 2 |
| 3-of-3 | All three signatures | 3 |

\* Simplified model, assuming independently secure implementations and keys, correct composition, and no alternative spending path. An AND policy increases resistance to forgery but reduces availability if a legitimate signing key becomes unavailable; threshold choices involve security and recovery trade-offs. Shared hash functions, seed derivation, entropy sources, libraries, devices, and implementations may create common failure modes. Diversity of labels is not proof of independent security.

### 4.3 Engineering requirements

Evaluate canonical encoding, algorithm and parameter identifiers, replay and downgrade protection, sighash commitments, deterministic validation, test vectors, denial-of-service limits, block weight and fee effects, hardware wallet support, and key recovery. Only consensus-approved algorithms may authorize spending; nodes cannot accept arbitrary user-supplied verification logic under an undefined policy.

### 4.4 Unified and extensible Bitcoin address architecture

**Different addresses, one shared format.** Multiple signature families should use a common network prefix and versioned address encoding where feasible, without requiring identical addresses or an algorithm-specific visible prefix. Prefer investigating reuse of Bitcoin's existing `bc1` mainnet convention (Bech32/Bech32m as appropriate) over creating a new prefix. A consensus-defined output type can commit to a canonical authorization policy containing scheme and parameter identifiers and public keys. Different policies ordinarily produce different commitments. Adding approved schemes need not require a new visible address format, but it still requires compatible consensus deployment; retiring a scheme does not change existing address strings or automatically prove that a payment is safe.

See the [address architecture study](docs/address-architecture.md) and [C++17 address codec experiment](research/cpp/address.cpp). The experiment uses non-Bitcoin `bcdemo1p` strings and abstract keys, not real payment addresses. No witness version is assigned.

## 5. Proof of work: multi-algorithm mining

**Continuous admission and deactivation.** Research the same evolutionary principle for mining: several approved PoW algorithms in one ledger, with independent lifecycle rules and the ability to deactivate an unsafe lane when a reviewed transition can preserve security and liveness. A PoW retirement affects future block production, not the authorization of previously mined coins. If fewer blocks are accepted per unit time, issuance may temporarily slow; after difficulty adjustment or replacement, issuance pace may recover. Retiring a mining algorithm cannot by itself permanently remove already-issued BTC.

**Design target: multiple mining algorithms coexisting, with the ability to replace any one as needed.** Research a common PoW framework that permits approved alternatives to participate concurrently in one chain, lets miners select supported work mechanisms within the adopted rules, and allows further algorithms to be introduced and vulnerable ones retired through successive reviewed deployments. The long-term target includes the ability to stop requiring SHA-256d for new blocks if an independently validated alternative preserves economic security and liveness. An additive proof that still requires SHA-256d is only a transitional candidate, not full replaceability. This is a research goal, not a finding that any multi-PoW design is already secure.

Investigate whether multiple approved PoW algorithms could secure the same ledger and issuance schedule. Possible research directions include independent difficulty adjustment, protocol-defined weighting, bounded influence of each algorithm, and requirements for work from multiple families across a confirmation window. Keep the present SHA-256d chain as the reference baseline; no replacement algorithms or weights are selected.

A hash rate measured for one algorithm is not directly comparable to another. Adding mining options can make an economically weak algorithm a route to reorganizing the chain, fragment the security budget, create rental-hash attacks or difficulty oscillation, and strand existing ASIC investment. Equal block shares do not imply equal security. A change that admits blocks rejected by current nodes generally requires a hard fork, with chain-split and coordination risks. A signature upgrade and a PoW upgrade should be assessed and deployed independently if justified.

Research must model attacker cost, rentable and specialized hardware, chain selection, cumulative work, cross-algorithm attack strategies, difficulty adjustment, liveness during loss of an algorithm, reorganization risk, miner incentives, fee and subsidy distribution, and migration of existing mining infrastructure. Retain the current subsidy schedule and total issuance rules; multiple algorithms must not create multiple independent subsidy streams.

## 6. Cryptographic lifecycle and migration

### Optional retirement and continued coexistence

Separate voluntary selection/migration from a consensus-level restriction. Consider continued unrestricted use, voluntary deprecation without changing validity, restrictions on new outputs or work mechanisms, temporary disablement, and permanent retirement as distinct alternatives. Evaluate concrete threat evidence, ownership, remaining security, economic externalities and liveness before choosing. A new scheme's introduction, age, declining popularity or reduced market share alone is not a retirement trigger. Leaving A active while B, C and later D are introduced is a valid outcome. This does not assert that keeping a demonstrably compromised scheme active is safe; evaluate the risks of both action and inaction. No forced sunset is presumed.

**Rapid switching through prior compatibility.** Maintain multiple independently reviewed alternatives in active use where safe, plus interoperable wallet descriptors, versioned key and transaction formats, migration tooling and tested deployment paths. A new output may select an already active alternative without another fork; an existing output may migrate only with valid authorization or a previously adopted recovery rule. For mining, switching to an already permitted lane requires compatible equipment/software and an economically secure multi-PoW consensus; the network cannot assume replacement hashrate appears instantly. If a compromised scheme has no safe authorization remaining, a rapid migration is not guaranteed. New verifier activation or retirement of an existing consensus mechanism still requires the appropriate consensus transition. Speed comes from preparation, not from bypassing validation.

New algorithms should be proposable at any time; activation and deactivation are deterministic, adopted consensus transitions, not local toggles. Keep independently verified alternatives and migration tools ready before a crisis. Temporary disablement, deprecation, and permanent retirement are distinct. Do not automatically reactivate a known-compromised mechanism or override a committed spending policy.

| Stage | Proposed principle |
|---|---|
| Research | Publish assumptions, parameters, security reviews, test vectors and trade-offs. |
| Introduction | Activate an explicitly specified new output or PoW mechanism through consensus. |
| Coexistence | Support new and old rules during a migration window; provide wallet and infrastructure support. |
| Deprecation | Consider limiting creation of vulnerable outputs or new use of weakened PoW rules. |
| Retirement | At a clearly specified consensus activation height, restrict unsafe spending or block production rules, subject to review and adoption. |
| Recovery or permanent lock | Where a secure, objective recovery proof exists, permit legitimate recovery; otherwise affected outputs may remain unspendable under the adopted rules. |

No central committee should be able to change consensus rules or declare algorithms retired unilaterally. An activation height must be defined by a specific, independently reviewed and adopted upgrade, not by a calendar announcement alone. Emergency scenarios require separate threat evidence and careful consideration of chain-split risks. A safe migration mechanism should be available well before restrictive changes activate; no universal deadline is proposed here.

## 7. Unmigrated BTC and effective supply contraction

**Conditional scenario only.** If no restrictive or retirement rule is adopted, adding algorithms or voluntarily migrating does not by itself permanently lock existing assets or reduce issuance. The contraction scenarios below apply only when their specific assumptions hold; deflation is neither a required milestone nor a reason to retire an otherwise safe algorithm.

A legacy-output retirement policy could cause coins that were not migrated in time and cannot be securely recovered to become permanently unspendable. This may produce substantial contraction in effective spendable supply (the proposed "hyper-deflation" scenario), without changing Bitcoin's issuance ceiling. It does not guarantee a price increase: reduced confidence and demand may outweigh scarcity.

Satoshi's observation about lost coins provides an economic analogy [2], not authority to confiscate coins. Holders may still control their original keys even if a protocol change disables their original spending path. Dormancy alone does not prove loss. No subjective claims process, discretionary allocation, redistribution, or forced transfer to another party is proposed. Research objective recovery proofs (e.g. commitments made before compromise) and distinguish temporary restriction from permanent lock. The safest recovery mechanism and eligibility rules remain open questions; if no robust proof is possible, any permanent lock would require explicit community acceptance of the trade-off. Supply contraction is a potential outcome to investigate explicitly, not a justification for arbitrary confiscation or a guaranteed price increase.

### 7.1 Two distinct monetary channels: stock contraction and issuance slowdown

The deflation hypothesis is a research question, not a guaranteed monetary outcome. Signature retirement can reduce the effective spendable stock if valid migration and every authorized recovery path are exhausted, and the restriction is permanent under the adopted rules. A temporary freeze is not a permanent loss; previously lost coins must not be counted twice. A successful migration changes the authorization, not the amount issued. If newly locked eligible stock exceeds new spendable issuance over the same interval (all other flows held constant), effective spendable supply contracts.

PoW retirement can affect the **flow** of new issuance, not automatically the existing **stock**. With unchanged subsidy-by-height, fewer accepted blocks in a fixed wall-time window mean less new issuance in that window; normal difficulty adjustment or replacement can restore the pace. If the chain halts, no new subsidies are issued, but the halt is a liveness failure, not a desirable monetary policy. No automatic stock contraction follows from disabling PoW; a policy permanently reducing subsidies or invalidating previously mined coins would be a separate monetary/ownership change, outside this proposal. No mining-provenance confiscation.

Under simplified conditions, eligible-stock change = new eligible issuance minus newly permanently locked eligible coins minus newly temporarily restricted coins plus newly eligible recoveries. Study each flow separately, including price and confidence effects; monetary deflation and price deflation are not synonymous.

See the [lifecycle and supply experiment](research/cpp/lifecycle.hpp) and [tests](research/cpp/lifecycle.cpp). These use hypothetical amounts and fixed, already-adopted schedules: 1,000 BTC initially eligible, 700 migrated, 100 still eligible through an alternative path, 200 permanently locked (20% conditional stock contraction). Separately, 144 vs 72 accepted blocks with 3.125 BTC subsidy gives 450 vs 225 BTC of new issuance in a hypothetical equal-length window; fewer blocks are an input, not a predicted consequence of retirement. No actual BTC balances or security proofs are claimed.

## 8. Engineering agenda: a realistic Bitcoin Core path

Source inspection is pinned to Bitcoin Core **v30.0**, not claimed to be the latest release. See the [engineering study](docs/engineering.md) for inspected source links and a concrete test plan. These are proposed designs, not merged Bitcoin changes.

**A. First priority — signature diversity.** `src/script/interpreter.cpp` already dispatches witness versions in `VerifyWitnessProgram`; `EvalChecksigTapscript` recognizes 32-byte Schnorr keys and reserves other key types. The existing Tapscript stack element limit of 520 bytes means merely adding ML-DSA/SLH-DSA verification to `OP_CHECKSIG` is insufficient for full-size signatures. Explore a dedicated, explicitly assigned new native witness version with bounded structured witnesses and script-only commitments, coordinated with BIP-360 and future PQ BIPs. Restrict rather than relax old validity rules; never use unactivated versions for funds. Prototype a deterministic verifier for one PQ family, then an independently reviewed second family and explicit AND/threshold authorization. Bind scheme identifiers, policy commitment, all relevant transaction data and signing context to a versioned digest; reject unknown identifiers within the active format. Remove or avoid any elliptic-curve key-path bypass. Assess verification budget, memory, wallet descriptors/PSBT, fees, standardness and test vectors. A soft fork is plausible if the final rule set only narrows old validity.

**B. Second priority — migration and retirement.** Separate activation of new secure outputs from limits on legacy outputs. Study BIP-361, objective recovery proofs established before compromise, and deterministic height-based rules with activation/reorg tests. Distinguish legacy creation, spending and existing UTXO treatment. No assumed universal recovery, no forced redistribution, no unilateral emergency declaration. A restriction can be soft-fork compatible; a new spend that violates old rules cannot be made valid by a soft fork alone.

**C. Independent, longer-term priority — multi-PoW.** `CBlockHeader::GetHash`, `CheckBlockHeader`, `GetNextWorkRequired`, `GetBlockProof`, block-index accumulation and header synchronization all assume a shared work model. Merely adding an algorithm ID and a second hash function is unsafe. Test additional independent proof requirements under the existing SHA-256d rule (potentially restrictive soft fork, not a replacement), separately from true alternative-work acceptance (generally a hard fork). Define proof commitments, per-algorithm target adjustment, chain-selection arithmetic, header sync, miner incentives, and liveness under a failed lane; no real-time exchange price or external oracle in consensus. Compare against SHA-256d-only security and no change. See the [illustrative calculations](research/README.md#illustrative-research-calculations); they are not a security proof or Bitcoin implementation.

**Acceptance gates:** reproducible vectors and cross-platform determinism; invalid encodings and downgrade attempts rejected; reorg/activation consistency; bounded CPU, memory, weight and propagation; wallet restoration and signing interoperability; economic simulations with rented hardware, concentration and outage; independent audits and documented trade-offs. Preserve historical validity and subsidy schedule. Do not propose mainnet activation or deadlines until the corresponding specifications, code, tests and reviews exist.

### 8.1 Cryptographic agility and extensible consensus architecture

The extensibility requirement applies independently and equally to signatures and proof of work. Research must demonstrate more than a one-time A-to-B transition: introduce B alongside A, subsequently introduce C, and retire A where the relevant migration, security and liveness conditions permit. The same framework should be reusable for later generations without changing the monetary constitution. This is an acceptance objective, not a promise of emergency activation at an arbitrary time.

The long-term objective is repeatable introduction, coexistence, migration and retirement of new signature and mining algorithms, not a one-off post-quantum replacement. See the dedicated [cryptographic agility research](docs/agility.md) ([简体中文](docs/agility.zh-CN.md), [繁體中文](docs/agility.zh-TW.md)) for the proposed layered architecture, versioned consensus-defined algorithm manifests, immutable scheme/parameter identities, deterministic deployment boundaries, downgrade prevention, historical replay and research acceptance gates.

Anyone may propose an algorithm; only a reviewed, adopted consensus change may activate one. Reject unknown IDs within active formats; preserve separately reserved upgrade paths for future algorithms. Turning a previously invalid ID into a valid one is not automatically a soft fork. Existing UTXOs must migrate under their authorized policies, and real alternative PoW generally requires a hard fork. Market discovery informs research, never validity. No runtime verifier download, central registry authority, automatic market-triggered fork, or change to issuance is proposed.

### 8.2 C++ research implementation

A standalone [C++17 lifecycle model](research/cpp/README.md) is the repository's research implementation. It illustrates independent signature and mining algorithm schedules, coexistence, deactivation, authorized migration, and integer-satoshi supply accounting. The [C++ header](research/cpp/lifecycle.hpp) contains the model, and the [test/demo program](research/cpp/lifecycle.cpp) has nine test groups. The Release build and undefined-behavior checks passed locally. This is not actual signature verification, PoW mining or a Bitcoin Core consensus patch; A/B/C are placeholders, and no fork is activated. See the [engineering study](docs/engineering.md) for integration prerequisites.

## 9. References

1. Satoshi Nakamoto, [Dealing with SHA-256 Collisions](https://satoshi.nakamotoinstitute.org/posts/bitcointalk/119/), 2010-06-14.
2. Satoshi Nakamoto, [Dying bitcoins](https://satoshi.nakamotoinstitute.org/posts/bitcointalk/131/), 2010-06-21.
3. [BIP-340: Schnorr Signatures for secp256k1](https://github.com/bitcoin/bips/blob/master/bip-0340.mediawiki).
4. [BIP-360: Pay-to-Merkle-Root (P2MR)](https://github.com/bitcoin/bips/blob/master/bip-0360.mediawiki) — draft.
5. [BIP-361: Post Quantum Migration and Legacy Signature Sunset](https://github.com/bitcoin/bips/blob/master/bip-0361.mediawiki) — draft.
6. IETF, [RFC 9794: Terminology for Post-Quantum Traditional Hybrid Schemes](https://www.rfc-editor.org/rfc/rfc9794.html), 2025.
7. [Myriadcoin — project history and multi-algorithm design](https://myriadcoin.org/about/).
8. [DigiByte — mining algorithms](https://digibyte.io/algos).
9. F. A. Hayek, [The Use of Knowledge in Society](https://www.econlib.org/library/Essays/hykKnw.html), American Economic Review 35(4), 519–530 (1945).
10. F. A. Hayek, [Competition as a Discovery Procedure](https://contemporarythinkers.org/friedrich-hayek/essay/competition-discovery-procedure/), 1968 lecture; in *New Studies* (1978).
11. F. A. Hayek, [Denationalisation of Money](https://iea.org.uk/publications/research/denationalisation-of-money-0/), Institute of Economic Affairs (1976).
12. Justin Wolfers and Eric Zitzewitz, [Prediction Markets](https://doi.org/10.1257/0895330041371321), Journal of Economic Perspectives 18(2), 107–126 (2004).
13. Justin Wolfers and Eric Zitzewitz, [Interpreting Prediction Market Prices as Probabilities](https://www.nber.org/papers/w12200), NBER Working Paper 12200 (2006).
14. Erik Snowberg and Justin Wolfers, [Explaining the Favorite-Longshot Bias: Is it Risk-Love or Misperceptions?](https://www.nber.org/papers/w15923), NBER Working Paper 15923 (2010).
15. Polymarket, [How Are Prediction Markets Resolved?](https://help.polymarket.com/en/articles/13364518-how-are-prediction-markets-resolved), official help documentation (2026).
16. Robin Hanson, [Shall We Vote on Values, But Bet on Beliefs?](https://doi.org/10.1111/jopp.12008), Journal of Political Philosophy 21(2), 151–178 (2013).
17. NIST, [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final) and [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final), post-quantum signature standards (2024).
18. [Bitcoin Core v30.0](https://github.com/bitcoin/bitcoin/tree/v30.0), pinned source baseline; see [engineering notes](docs/engineering.md).
19. [BIP-141](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki), [BIP-341](https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki), [BIP-342](https://github.com/bitcoin/bips/blob/master/bip-0342.mediawiki), deployed witness and Taproot/Tapscript specifications.

## 10. Closing principle

**Algorithms can evolve. The monetary principles should endure.** Bitcoin's long-term challenge is not to identify an algorithm that can never fail, but to develop a system capable of surviving the failure of an individual algorithm without surrendering decentralized consensus or the continuity of legitimate ownership.

**The battle to defend decentralized cryptography must be won — through knowledge, peaceful cooperation, reproducible evidence and engineering, not coercion.**

**Modern human civilization must preserve the option of decentralized money.**

Algorithms may change. Decentralized monetary freedom should endure.
