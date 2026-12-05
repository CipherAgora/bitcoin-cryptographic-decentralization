# Changelog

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
