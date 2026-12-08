# Changelog

[English](CHANGELOG.md) · [简体中文](CHANGELOG.zh-CN.md) · [繁體中文](CHANGELOG.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are section-aligned reading guides; consult this English source for exact detail.

## 2026-12-08 — Post-quantum costs, banking and independent validation

- Added a full English research synthesis with full Simplified and Traditional Chinese companions under `research/post-quantum-costs-and-trust/`. Covers bank login/transaction authorization/storage, TLS/KEM/AEAD/signature distinctions, public-key exposure, Lightning, node and miner roles, hardware affordability, migration and monetary principles.
- Recomputed the explicit 153,700,000-transaction scenario: 508.5933 GB of ML-DSA-65 signatures per copy, 498.7565 GB net over 64-byte signatures. These are scenario inputs, not a verified annual count. At target cadence the unchanged 4 MWU rule gives a loose 210.24 GB/year serialized-block envelope, so the fixed-volume demand is not an unchanged-capacity forecast. Corrected decimal PB versus binary TiB.
- Withdrew unsupported 1.5-times hardware, general 7% verification, precise effective-node/ownership and per-transfer TLS-tag claims as evidence. Added ECDSA candidate public-key recovery and current hardware-API qualifications. Same-scheme bank transaction signatures retain the same raw byte cost.
- Reviewed all 96 pre-existing Markdown files across 32 trilingual groups for the discussion's technical claims, language alignment, evidence labels and navigation. Updated relevant older engineering/address/agility, scaling, compact-signature, MPC/nonce and historical benchmark documentation. Existing Chinese condensed guides are now explicitly labeled where needed; they are not advertised as full translations. Unchanged historical tests were not rerun.
- Preserved the dated subjective market forecast, adding a review notice rather than changing its probabilities or prices. Clarified that a legacy-spending freeze may impair legitimate holders even without reassigning coins; optional retirement remains optional.
- Added a standard-library arithmetic model and default JSON output. Eleven arithmetic/input/reproduction checks passed locally. These checks are not cryptographic benchmarks, production bank audits, a full implementation security audit or a Bitcoin consensus deployment. Existing implementation files and raw historical benchmark logs were preserved.

## Documentation synchronization — English-first language coverage

- Audited all 32 Markdown topic groups on the previous main tree; 9 lacked both Chinese companions. Added 18 Simplified/Traditional editions and reciprocal navigation for those 9 groups. Engineering and historical changelog companions are explicitly labeled section-aligned guides, not line-by-line translations. Code, original test records, hashes and existing research claims are not changed or newly validated. Established the English-first policy in all root READMEs. File-pair coverage is not a proof of translation accuracy.

## Research v0.8 — capacity evolution for the AI and post-quantum era

- Added English/Simplified/Traditional evidence-based advocacy for ongoing meaningful base-layer expansion, historical Nakamoto sources, dated modern hardware and network comparisons, PQ settlement and migration risks, decentralization safeguards and staged consensus research (4–128 MWU simulations; no activation).
- Added locally executed exact-integer mixed-adoption capacity, annual byte ceiling, ideal link, competing-block probability and assumed CPU sensitivity models. All 13 deterministic assertions passed; tested source SHA-256 matched before publication. 48 MWU yields 3475 modeled all-three-family transactions; 41.428 MWU needed for 3000 with illustrative overhead. No real block propagation or hardware results.
- Added seven modular miner/validator concepts: retrofit, home/community, FPGA, CPU/GPU, verification ASIC/chiplet, distributed gateway and separate multi-PoW lab. Optional AI assistance only, open reference validation, Stratum V2 where supported, legacy hardware reuse; no new firmware, silicon or PoW consensus implementation.

## Research v0.7 — compact signatures, stable keys and PQ scaling

- Added English/Simplified/Traditional research on distinct participant algorithms vs per-family MPC; standard chain-compatible threshold signing vs native PQ enforcement; optional risk-triggered share refresh and key rotation, static-share cumulative compromise, higher thresholds and ordinary signer nonce safety. No mandatory refresh or silent policy downgrade.
- Added compact-signature roadmap, explicitly separating candidate profiles and parameter trade-offs, proof soundness dependencies and research targets from implemented CAH2. No registry change or new cryptographic code.
- Added separate post-quantum-scaling directory: modular optional FPGA/ASIC validation acceleration, ordinary full-node independence, BIP-141/BIP-152 limits, network/storage considerations, soft-fork verification vs consensus weight increase distinction, staged simulations. Capacity model locally executed: 9 assertions passed; 289 small-profile tx at 4M WU, 41.424M WU for 3000 modeled tx, 779 B payload budget. No real Bitcoin block/hardware benchmark.

## MPC security research v0.6 — long-term leakage resilience

- Executed additional Python/C++ post-refresh BIP-340 tests: 30 real signatures and 30 altered-message rejections, Python 60 nonce records and 8-way duplicate reservation/consumption races, two real old/new three-family CAH2 witnesses with both cross-policy substitutions rejected. Fixed worker-local SQLite connection. Verified seven local source hashes against staged/uploaded content; upstream ML-DSA DNS blocker, no full PQ MPC or real chain migration.

- Added English/Simplified/Traditional research on independent families, repeated-signing failure containment, durable nonce state, proactive refresh limits, PQ threshold feasibility and authorized key rotation. No CAH2 wire change.
- Added and locally ran standalone Python/C++ 2-of-3 refresh arithmetic models (each: 15 public key checks, 15 mixed-epoch rejects, 5 tamper rejects) and Python crash-persistent public commitment journal model. Demonstrated local persistence rollback limitation; simple share refresh is not a proactive security proof.
- Documented staged integration, adversarial testing and external research, without claiming new distributed or PQ threshold signing, distributed post-refresh security, full checkout tests or a new performance benchmark.

## Signature research v0.5 — CAH2 agile registry and session discipline

- Added version-separated CAH2 shared Python/C++ core with ordered two/three-family choices, all-PQ ordinary policies, strict bounds, early commitment rejection and explicit algorithm IDs. CAH1 preserved.
- Added real ML-DSA/SLH-DSA dual-language fixture test and separate ordinary/MPC adapters. Local exact shared-source hashes checked: 8 valid fixtures, 64 dual-verifier mutation cases, 16 early rejections, 16 simulated one-family failures. Full repository adapter run remains unverified.
- Added local MPC one-use approval/session gates, optional session ID in Schnorr nonce binding, and explicit security/operational limitations. Full PQ threshold, real distributed sessions, consensus activation and performance remain research tasks. English/Simplified/Traditional specification and documentation synchronized.

## Signature research v0.4 — shared compact witness and bounded verification

- Unified ordinary and MPC Python/C++ demo policy/transaction/transcript/witness encoding (CAH1), with compact fixed raw-key slots, SHA-512 transcript digest, exact size checks and external policy commitment. Same parallel verifier irrespective of custody; cascade remains distinct.
- Added structural/hash KAT, public fixture import/export, cross-language verification script, adversarial length/mode/context/commitment checks, and witness-byte/fee model. Local OpenSSL primitive/DER lengths and digest vector checked; independently reconstructed Python/C++ harness cross-verified 12 valid fixtures and rejected mutations. Exact revised repository demos and performance not rerun in this update.
- Cached public Schnorr verification shares and fixed-subset interpolation weights in local MPC demos. Fresh nonce handling retained; no full PQ threshold MPC, compact cross-family primitive or production claims.

## Signature research v0.3 — split and validation hardening

- Separate ordinary parallel/cascaded signatures and MPC-assisted authorization into English/Simplified/Traditional Chinese folders, with independent Python and C++ demos.
- Harden new and legacy verifiers: strict PQ DER OID/key length, exact parameter allowlist, signature lengths and negative tests. Add local Python 2-of-3 Schnorr arithmetic.
- Preserve historical links and benchmark provenance; no new end-to-end test run, full PQ MPC, compact aggregation or production claims.

## v0.15 — Progressive Hourglass dual-rate gradient

- Added English-authoritative, Simplified Chinese and Traditional Chinese research under `research/progressive-hourglass/` with threat-triggered block-height activation, fixed per-original-address entry rates and independent residual-pool freezing rates, and an optional final freeze height.
- Checked the integer-satoshi illustrative table for conservation. The global cap applies only to throttled outflow, not free funds. No penalty freeze, confiscation, mandatory sunset, consensus implementation or security proof.
- Linked all root READMEs; preserved the separate cyclic hybrid signature research and all other existing files.

## v0.14 — Bitcoin Cash cryptographic agility case study

- Added synchronized English, Simplified Chinese and Traditional Chinese case studies of BCH's reported SPHINCS+ mainnet script experiment, CHIP-2026-06 generic signature registry and CHIP-2026-12 commitment-based migration draft, with dated source links and evidence limitations.
- Distinguished script-level experiments, native consensus activation, hybrid testnet reporting, wallet/audit readiness and conditional migration. Preserved optional retirement and separated signature and mining research.
- Added Bitcoin-specific applicability and compatibility questions and linked the case study in each main README. Documentation only; no new implementation, audit, transaction replay or deployment.

## v0.13 — Beyond Bitcoin: cryptography must also be decentralized

- Added the author's philosophical reflection in English, Simplified Chinese and Traditional Chinese: Bitcoin may evolve or be surpassed, while decentralized money and freedom of choice remain the enduring principles.
- Extended cryptographic decentralization beyond any particular currency: independent cryptographic families, open competition, continuous evolution, rapid interoperability and optional retirement within adopted consensus rules.
- Linked the new reflection from all three main proposals and manifestos. Preserved prior research and executable sources; no new tests, implementation or deployment claimed.

## v0.12 — Four core principles of cryptographic decentralization

- Elevated the four concise principles (nodes, users and miners, market, protocol) near the top of the English, Simplified Chinese and Traditional Chinese main proposals.
- Synchronized the same principles and shared-ledger mission in all three algorithm-choice studies and manifestos.
- Clarified independent validation of all activated mechanisms, freedom of choice within consensus, open competition as discovery, and continuous introduction, rapid interoperability, on-demand replacement, coexistence and optional retirement.
- Documentation-only update; no change to source code, prior experimental results or deployment status.

## v0.11 — Optional algorithm retirement and enduring coexistence

- Clarified throughout all three language editions that replaceability is essential but actual retirement is optional. Adding a new signature or mining mechanism does not automatically disable a previously approved one.
- Explicitly allow indefinite coexistence where security and adopted consensus rules permit, voluntary migration without sunset, and separate optional restrictions or retirement where justified.
- Split the lifecycle and readiness drills into retention and conditional retirement branches; no mandatory expiration, migration, permanent asset lock or deflation.
- Updated main proposals, manifestos, algorithm-choice, address, agility, engineering and research documentation. Retained the existing C++ sources, build and prior results unchanged; no new test execution or deployment.

## v0.10 — Freedom of algorithm choice, market competition and rapid interoperability

- Verified the v0.9 main branch and four C++/build source fingerprints before this update.
- Elevated user and miner choice, open market discovery and the principle that decentralized money must not permanently depend on one algorithm in all three main proposals and manifestos.
- Added three synchronized algorithm-choice research documents with participant roles, compatibility requirements, crisis switching exercises and separate signature/PoW acceptance objectives.
- Distinguished rapid selection of already active alternatives from new consensus activation, authorized UTXO migration, hardware constraints and safe retirement. Market signals do not override validation; no instantaneous recovery, automatic fork or silent downgrade is assumed.
- Updated agility, address architecture, engineering and research documentation. Preserved prior C++ source and build files unchanged; no new execution or Bitcoin Core integration claimed.

## v0.9 — Unified and extensible Bitcoin address architecture

- Added three synchronized research documents describing different addresses sharing a common network prefix and versioned encoding, with distinct committed authorization policies; no assigned mainnet witness version or new mainnet prefix.
- Grounded the design in BIP 141, BIP 173 and BIP 350; distinguished format validity, hidden-policy eligibility, actual signature validation and consensus deployment. Address and mining mechanisms remain separate.
- Added a C++17 non-Bitcoin address demo using Bech32m checksum arithmetic, SHA-256 via OpenSSL libcrypto and the existing lifecycle model. Demo HRP is bcdemo; the fixture addresses are not real Bitcoin destinations.
- Six new address test groups and the nine existing lifecycle groups passed GCC Release and warnings-as-errors/UBSan builds; lifecycle-only configuration also passed. Added optional CMake target and documented the dependency.
- Updated main proposal, agility, engineering and research documentation, retained prior philosophy and unchanged lifecycle source. No Python files, actual cryptographic signature verifier, Core patch or deployment.

## v0.8 — Manifesto for decentralized money and long-term defense

- Added three synchronized manifesto editions stating the author's conviction that decentralized cryptography must be defended and modern civilization should preserve a decentralized monetary option.
- Elevated the peaceful research mission, monetary freedom, pluralism of mathematical assumptions, and intergenerational responsibility in all three main proposals.
- Connected the mission to concrete acceptance objectives: signature and mining diversity, repeatable admission and deactivation, legitimate ownership, independently verifiable consensus, economic security, network liveness, and unchanged issuance rules.
- Clarified that successful defense is not measured by confiscation or price appreciation; retained the conditional stock-contraction and issuance-flow distinction.
- Updated the agility and engineering studies with the crisis-readiness mission and safeguards. Retained all existing C++ sources, tests and build configuration unchanged; no new Bitcoin Core implementation or deployment is claimed.

## v0.7 — C++-only research implementation

- Removed the four legacy Python source and test files from the current branch.
- Retained the existing C++17 model, test/demo program, CMake configuration, and prior research conclusions. No C++ source changes in this release.
- Updated current research documents to use C++ build instructions and links; retained earlier arithmetic examples as explanatory text.
- Preserved historical changelog entries and commit history. The research remains standalone and is not Bitcoin Core consensus code.

## v0.6 — Standalone C++ lifecycle experiment

- Added a standard-library C++17 counterpart to the Python lifecycle model, with independent signature and PoW schedules, threshold-policy accounting, authorized migration and conditional supply contraction.
- Added checked integer-satoshi arithmetic, height overflow protection, halving-epoch issuance calculation, a deterministic demo, nine test groups and CMake/CTest build instructions.
- Locally compiled and ran the Release build and all nine test groups; also passed the nine groups with compiler warnings treated as errors and UndefinedBehaviorSanitizer enabled.
- Linked the C++ experiment in the three main proposal and agility editions and the engineering study. Added candidate Bitcoin Core integration locations and explicit prerequisites; preserved the existing Python code and philosophical/economic research.
- Standalone research only: no actual signature or PoW verification, Core patch, deployment, security proof or change to monetary rules.

## v0.5 — Philosophical decentralization, algorithm deactivation and supply research

- Elevated decentralization of mathematical trust and non-dependence on any single cryptographic assumption in the three main proposal editions.
- Explicitly addressed continuous addition, coexistence, deactivation and retirement of both signature and mining algorithms, including migration, active alternatives and consensus boundaries.
- Expanded the deflation hypothesis: conditional spendable-stock contraction after permanent signature-path retirement, versus conditional reduction in new issuance flow following PoW retirement. No guaranteed deflation or price appreciation; no automatic destruction of mined BTC or change to height-based issuance.
- Added a Python lifecycle and monetary accounting experiment and eight unit tests, with matching documentation. Tested locally before submission; no actual signature verification, mining, chain selection, or Bitcoin Core patch.
- Updated all three agility editions, the engineering study and research README. Retained the existing arithmetic model and prior research.

## v0.4 — Coexistence and replaceability of signatures and mining

- Elevated two coequal objectives in all three main proposal editions: concurrent signature algorithms with on-demand replaceability, and concurrent mining algorithms with on-demand replaceability.
- Clarified user/miner choice among active alternatives, repeatable introduction and retirement, existing-output authorization, and the distinction between additive work and truly replacing SHA-256d.
- Added matching three-language lifecycle drills for two successive introductions followed by conditional retirement on each track; strengthened engineering acceptance criteria, historical validity, migration and failure handling.
- Kept market discovery separate from consensus, the existing issuance schedule unchanged, and soft-fork/hard-fork compatibility explicit. On-demand replaceability describes architectural readiness, not instantaneous or unauthorized activation.
- Documentation and engineering research only; no implemented consensus patch, selected algorithm IDs, deployment dates, PoW weights, or completed security tests.

## v0.3 — Cryptographic agility research

- Added a dedicated three-language research specification sketch for cryptographic agility and extensible consensus architecture; English remains the primary edition.
- Added a layered model and versioned consensus-defined algorithm manifests with separate namespaces, immutable identities, explicit resource limits and deployment/retirement rules.
- Clarified reserved upgrade hooks, fail-closed active formats, downgrade protection, historical replay, UTXO migration and candidate-chain activation/reorganization boundaries.
- Distinguished repeatable signature upgrades from multi-PoW proof, scoring and compatibility research; true alternative PoW generally requires a hard fork.
- Linked the new research from the three main READMEs and the engineering study; preserved prior chapters and research arithmetic.
- No official BIP, executable agility implementation, consensus activation, fixed parameters or license is selected.

## v0.2 — Public-review draft

- English is the primary edition; complete simplified and traditional Chinese proposal editions remain available.
- Expanded philosophy and economics: dispersed knowledge, discovery through competition, monetary competition, costly signals, pari-mutuel horse-racing analogy, prediction-market evidence and biases, Polymarket and the distinction between beliefs and values.
- Added explicit separation between market information and consensus validity, negative externalities, and monetary and ownership constraints.
- Added a pinned Bitcoin Core v30.0 source map, signature-format and migration paths, multi-PoW alternatives, and research acceptance gates.
- Added runnable illustrative arithmetic and tests. This is not Bitcoin consensus code, a benchmark of cryptographic performance or a chain security proof.
- No official BIP number, mainnet deployment, deadline, mining algorithm weights, or license has been selected. No publication on GitHub is implied by this package.
