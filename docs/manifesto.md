# Manifesto for Decentralized Money

**CipherAgora · v0.13 · Author's philosophical statement and research mission**

[English](manifesto.md) · [简体中文](manifesto.zh-CN.md) · [繁體中文](manifesto.zh-TW.md) · [Main proposal](../README.md)

> The battle to defend decentralized cryptography must be won.
>
> Modern human civilization must have decentralized money.

## 1. Why preserve decentralized money?

We believe that a pluralistic civilization should preserve a viable monetary option whose ownership and rules do not depend on a single discretionary authority. People should be free to choose such money, hold it in self-custody, transfer it under publicly verifiable rules, and independently audit its issuance. This is a moral and institutional aspiration, not an assertion that one currency fits every person or must displace all others.

Bitcoin is the focus of this research because its decentralized validation, public ledger and monetary commitments offer a foundation for investigating this aspiration. The objective is not to guarantee its market price or to claim that Bitcoin is already immune to every kind of concentration or failure.

Our commitment to decentralized money extends beyond any single currency. Read [Beyond Bitcoin: Cryptography Must Also Be Decentralized](beyond-bitcoin.md).

## 2. Decentralize mathematical trust

Distributing nodes does not by itself distribute the mathematical assumptions on which those nodes rely. Hayek's arguments about dispersed knowledge and competition as a discovery procedure inspire our approach: nobody can know the future of cryptanalysis. We must make room for alternatives, independent verification, and continual improvement rather than place permanent trust in one algorithm.

- **Signatures:** study multiple independent cryptographic families, including post-quantum candidates, coexisting under one consensus; users choose approved policies and can migrate securely. New algorithms can be proposed whenever necessary; activation, deactivation and retirement require adopted rules.
- **Mining:** study several independent proof-of-work mechanisms securing the same ledger; miners choose among approved mechanisms within the rules. Research a repeatable path to introduce or disable algorithms, including replacing mandatory SHA-256d for future blocks if justified by evidence and consensus.
- **Agility:** prepare alternatives before a crisis; distinguish temporary restrictions from irreversible retirement, preserve historical validation, and measure common dependencies rather than merely count algorithm names.

**Freedom to choose protection.** Decentralization must extend beyond the ledger to the mechanisms that secure it. Users should be able to choose active, independently reviewed authorization policies; miners should be able to choose approved proof mechanisms; open markets and research can compete to discover more robust alternatives. Maintain interoperable alternatives before crises so no individual algorithm becomes an irreplaceable dependency. Free choice is bounded by independently verified common rules and the rights of other owners, not by a central vendor or market majority.

**The freedom to retain an algorithm matters as much as the freedom to replace it.** Decentralization calls for coexistence and optional change, not compulsory obsolescence. Safe, approved signature and mining mechanisms may continue indefinitely. New alternatives should expand choice; no mandatory sunset, forced migration or deflation follows from their addition. Any restrictive consensus change needs independent evidence, legitimate ownership safeguards and adoption.

**Core Principles**

- **Nodes:** Support all activated cryptographic algorithms and independently validate transactions and blocks under common consensus rules.
- **Users:** Freely choose or combine signature algorithms; miners freely choose mining algorithms.
- **Market:** Discover more secure and efficient cryptographic mechanisms through open competition.
- **Protocol:** Enable long-term coexistence, continuous introduction, rapid interoperability, on-demand replacement, and optional retirement.

**One Bitcoin network. One shared ledger. Multiple cryptographic algorithms. No irreplaceable algorithm dependency.**

These are research objectives. Choice is among independently reviewed, consensus-approved active mechanisms; new activation, restrictions and retirement require adopted rules. User and miner preferences do not override consensus validity. Rapid switching requires prepared alternatives and, for existing outputs, legitimate authorization. Retirement is optional.

## 3. The means must preserve the ends

The word battle denotes peaceful technical defense. It is not an invitation to violence, harassment, sabotage or attacks on people or systems. Research should be open to criticism and responsible disclosure. No authority, research group, miner or AI system should gain a unilateral power to modify consensus or decide ownership.

Respect legitimate asset ownership, voluntary participation, independent verification, censorship resistance, the ledger's continuity, and the existing subsidy schedule and approximately 21 million BTC supply limit. Investigate safe migration and objective recovery before restrictions. Permanent lock of unmigrated outputs may contract effective spendable supply only under explicit assumptions; proof-of-work retirement alone does not destroy issued BTC. Neither confiscation nor price appreciation is a measure of victory.

## 4. What success would mean

| Commitment | Evidence required |
|---|---|
| Cryptographic diversity | Independently reviewed assumptions, implementations, resource limits and common-failure analysis |
| Repeatable agility | Demonstrated successive additions, coexistence and conditional retirement on both signature and PoW tracks |
| Ownership continuity | Authorized migration, recovery analysis, and accounting for temporary versus permanent restrictions |
| Network continuity | Deterministic validation across activation boundaries, reorg tests, and defensible economic security and liveness |
| Monetary integrity | No unauthorized issuance or redistribution; unchanged height-based subsidy rules |
| Open participation | Public specifications, reproducible tests, independent review, and voluntary consensus adoption |

These are research acceptance objectives, not completed achievements. Maintain a threat-evidence record, develop isolated prototypes, rehearse upgrades and migration, and seek critical review before any network deployment. If a security or ownership requirement cannot be met, revise the proposal rather than claim victory. The [C++17 model](../research/cpp/README.md) is only a standalone lifecycle experiment; real cryptographic verification, mining and Bitcoin Core integration remain open research.

## 5. For future generations

The goal is not to defend today's algorithm forever. It is to defend the possibility of decentralized money as mathematics, computation and society change. Quantum computing and AI-assisted cryptanalysis motivate preparation, not unsupported assertions that existing cryptography is broken.

**Algorithms may change. Decentralized monetary freedom should endure.**

— CipherAgora
