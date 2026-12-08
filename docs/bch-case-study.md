# Bitcoin Cash: a case study in cryptographic agility

**CipherAgora · v0.14 · Independent case study**

[English](bch-case-study.md) · [简体中文](bch-case-study.zh-CN.md) · [繁體中文](bch-case-study.zh-TW.md) · [Main proposal](../README.md)

## 1. Evidence and maturity (December 8, 2026)

| Mechanism | Observed or proposed capability | Maturity |
|---|---|---|
| Existing BCH signature validation | ECDSA and Schnorr on secp256k1 | Existing mainnet rules; one mathematical family |
| SPHINCS+ P2SH32 vault | On December 4, mainnet_pat reported creating and spending a 1,243-byte contract under existing script rules. This is a reported contract size, not the signature size or total transaction size. [2] | Developer-reported mainnet experiment, not native PQ activation |
| Script-level hybrid variants | On December 5–6, bitcoincashautist posted Schnorr + SPHINCS+ variants and mainnet transaction links; the thread describes continuing contract and key-derivation work. [2] | Experimental script designs; no independent audit established here |
| CHIP-2026-06 | Consensus-defined signature dispatch, standalone and hybrid signatures, P2PKH reuse. [1] | Draft with a linked prototype branch; native mainnet activation is not established by these sources |
| CHIP-2026-12 | Advance commitments and a challenge-based recovery path for older funds. [3] | Draft; proposed future consensus rules |

This update rechecks the primary developer discussions. We have not independently replayed the linked transactions, audited the verifier implementations, pinned a complete current specification, or established production wallet coverage. Earlier secondary transaction-size and fee reports are not used as verified benchmarks. No confirmed activation date or production readiness is asserted. Reported script-level mainnet experiments do not demonstrate activation of the separate native-dispatch or recovery proposals. Experimental contracts are not custody recommendations.

## 2. Generic signature dispatch and address interoperability

CHIP-2026-06 prioritizes an extensible verification interface over a permanent selection of a PQ algorithm. The first byte of an encoded public key identifies a consensus-approved scheme. A node dispatches deterministically to the relevant verifier. The draft considers secp256k1, hash-based SLH-DSA (SPHINCS+ lineage) and lattice-based Falcon/FN-DSA; it favors initially evaluating SPHINCS+ and hybrid authorization. Compound authorization requires both component signatures to verify. Ordinary P2PKH output syntax and the HASH160 commitment can be reused. [1]

Our interpretation: common address syntax does not mean the same address for different keys, or automatic old-wallet compatibility. A new algorithm's identifier, exact parameters, canonical encoding, transaction binding, verification resource limits and activation must be consensus-defined. The shared commitment and digest functions remain common dependencies. A 160-bit address commitment merits its own post-quantum security assessment. Native dispatch is not unrestricted runtime installation of new cryptographic code. Family names such as SPHINCS+ or Falcon do not by themselves establish conformance to an exact standardized parameter set or encoding.

## 3. Prepare migration before a crisis

CHIP-2026-12 proposes authenticated, on-chain precommitments, recorded before a compromise and later evaluated through a challenge mechanism favoring older valid commitments. Its registry-based design is intended to support migration after future PQ failures as well as a possible quantum break. [3]

Our interpretation: a previously recorded, authenticated destination or recovery commitment can reduce the risk of a post-compromise race. The recovery mechanism still requires adopted consensus rules, sound binding to the original ownership and destination, resistance to replay, front-running, denial of service and reorgs, and an adequate challenge window. Neither old age alone nor a market signal proves ownership. Assets without suitable commitments are not automatically recoverable; the design must distinguish retention, authorized migration, temporary restrictions and optional retirement.

## 4. Lessons for cryptographic decentralization

- **Nodes:** one common validity system, deterministic selection of all approved verifiers.
- **Users:** choose active signature policies, including independently reviewed hybrid policies; no mandatory replacement of a still-valid algorithm.
- **Market:** enable open testing, independent review and cross-chain learning; fees, usage and popularity inform research but do not prove security.
- **Protocol:** separate the admission of new schemes, wallet interoperability, existing-asset migration and optional retirement. Prepare usable alternatives before crises.

A script-level verifier and a native registry are complementary, not interchangeable. Extensible VM-based verification offers another architectural path. Resource pricing, denial-of-service limits, canonical encoding, shared assumptions, safe key handling, signer and wallet support, and reproducible cross-client tests determine whether practical choice exists. Hybrid AND requires every leg to be available; OR can inherit the weakest authorization path.

These BCH proposals concern signatures and migration, not multi-algorithm proof of work. They do not establish that any one currency must succeed or that ECC is already broken. They are independent research precedents, not endorsements of this project or claims of priority.

## 5. Bitcoin-specific research questions

For Bitcoin, study a consensus-activated verifier registry or versioned witness/script extension, with compatibility and historical-validation tests. BCH's P2SH32 execution environment, resource limits, P2PKH behavior and hard-fork policy are not Bitcoin's. The BCH script cannot simply be copied to BTC. Assess Bitcoin's witness and script limits, activation semantics, signature-cache domain separation, PSBT and descriptors, and ownership-preserving migration of already funded outputs. Retain the separate multi-PoW research track. No Bitcoin implementation or deployment follows from this precedent.

## Sources

1. [CHIP-2026-06: Post-Quantum and Hybrid Signatures — developer discussion](https://bitcoincashresearch.org/t/chip-2026-06-post-quantum-and-hybrid-signatures/1864), with links to the [draft repository](https://gitlab.com/mainnet-pat/chip-2026-06-generic-sigs) and [BCHN prototype branch](https://gitlab.com/mainnet-pat/bitcoin-cash-node/-/tree/generic_sig).
2. [December 4–6, 2026: developer reports of SPHINCS+ and hybrid script-level mainnet experiments](https://bitcoincashresearch.org/t/postquantum-vault-based-on-sphincs-possible-right-now/2735).
3. [CHIP-2026-12: Quantum-Resistant Bitcoin Cash — developer discussion](https://bitcoincashresearch.org/t/chip-2026-12-quantum-resistant-bitcoin-cash-a-challenge-based-transition-protocol/2732), with the linked [draft repository](https://gitlab.com/0353F40E/pqcm).
