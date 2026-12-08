# Bitcoin Cryptographic Crisis — Survival and Market Outlook

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**Forecast date:** 2026-12-06  
**Status:** Archived AI-assisted scenario forecast, v1.0; English is the reference edition.  
**Scope:** Potential AI-assisted classical cryptanalysis, quantum threats, cryptographic migration, and conditional market recovery.

> **Review note, 2026-12-08:** The dated probabilities, dates and price scenarios below remain an uncalibrated historical forecast. This review does not renew them or establish a practical cryptographic break. For corrected protocol-cost accounting and the limits of security-to-value inferences, see [Post-quantum costs and trust](../post-quantum-costs-and-trust/README.md).

> Bitcoin should outlive any individual cryptographic algorithm.

This is a dated, subjective forecast for subsequent comparison, not an official Bitcoin roadmap, a verified attack disclosure, or investment advice. The probabilities are judgmental, not derived from a calibrated statistical model. They should change when independently reproducible evidence becomes available.

## 1. Headline forecast

| Metric | Forecast |
|---|---|
| Probability of surviving the crisis | **80%** |
| Probability of lasting impairment or failure | **20%** |
| Basic technical containment | **H2 2028** |
| Substantial market-confidence recovery | **2029** |
| Market capitalization after successful recovery | **USD 2–3 trillion** |
| Central market-cap estimate | **USD 2.5 trillion** |
| Implied BTC price at central estimate | **Approximately USD 122,000** |

Survival means continuity of the principal Bitcoin ledger and consensus, credible protection of legitimate ownership, decentralized verification, and a meaningful global store-of-value role. Mere continued block production is not sufficient. For retrospective assessment, use the end of 2030 as a provisional evaluation horizon; this is an editorial scoring convention, not a deadline for mandatory migration.

## 2. Outcome scenarios

| Outcome | Subjective probability | Description |
|---|---:|---|
| Orderly cryptographic transition | 50% | A viable migration activates without widespread theft or severe disruption. |
| Localized crisis followed by successful transition | 30% | Some losses or serious controversy occur, but a credible principal network and ownership regime endure. |
| Lasting impairment | 15% | Delayed upgrades, severe fragmentation or persistent loss of confidence substantially reduce Bitcoin's role. |
| Catastrophic failure | 5% | Attack capability advances faster than credible collective mitigation, undermining the core ownership and monetary proposition. |
| **Total** | **100%** | The first two outcomes form the 80% survival estimate. |

The four categories are intended to be mutually exclusive at the evaluation horizon, with borderline outcomes requiring judgment. This is not a claim of measured probabilities.

## 3. Why survival remains the base case

- Consensus upgrades can introduce new spending conditions and signature families; Bitcoin does not need to invent all post-quantum mathematics from scratch.
- Lattice-based and hash-based signatures offer candidate security assumptions distinct from elliptic-curve discrete logarithms. Independence must be assessed rather than presumed; implementations and hash primitives can still be shared.
- An attack on secp256k1 signatures does not by itself imply a practical break of SHA-256d proof of work.
- Wallets, exchanges, custodians, miners, node operators and holders have strong economic incentives to coordinate, although their interests do not guarantee timely consensus.
- Cryptographic agility, reviewed hybrid authorization and a carefully governed legacy transition could improve long-term resilience.

The central risk is **attack improvement outpacing protocol deployment and legitimate asset migration**. A practical classical or quantum attack on exposed public keys, especially one with reusable preprocessing and low marginal cost, would sharply narrow the available response window. Public-key exposure is not proof of theft or a presently practical attack. Hash-committed keys can also become exposed during spending, and previously disclosed or reused keys need separate consideration.

As of the forecast date, this document does not establish that secp256k1 has been practically broken. Reports of undisclosed AI advances, particular attack runtimes, alleged emergency announcements, and estimates of exposed BTC are not treated as verified premises here; they require independent source checks. The quantum threat and a potential AI-assisted classical breakthrough should be modeled separately.

## 4. Conditional timeline

| Period | Expected development |
|---|---|
| December 2026 | Heightened uncertainty and accelerated research. |
| Q1 2027 | Candidate post-quantum signature and migration designs become clearer. |
| Q2 2027 | Candidate selection, implementation, adversarial testing and review. |
| H2 2027 | Preliminary ecosystem coordination and a credible deployment path. |
| H1 2028 | Possible activation of a consensus-approved post-quantum spending mechanism. |
| H2 2028 | Substantial migration and basic technical containment, if readiness and attack lead time permit. |
| 2029 | Gradual recovery of market confidence, conditional on credible ownership protection. |
| 2030–2033 | Continuing work on legacy outputs, migration exceptions and possible retirement decisions. |

These dates are forecasts, not commitments by Bitcoin Core or any other developer group. BIP-360 and BIP-361 are proposals, not evidence of activated consensus rules. A script-only commitment or hidden public key is not itself a complete post-quantum signature mechanism. New output types may be introduced through a compatible soft fork, but restrictions, migration and recovery of existing UTXOs require carefully reviewed authorization and adopted consensus rules.

Basic containment does not imply all historical BTC have been migrated. Any emergency restrictions, graduated throttling or freeze of legacy funds are controversial research options, not automatic policy. Legitimate holders' rights, consensus integrity and the issuance schedule must be considered independently of price.

## 5. Market capitalization after recovery

Use 20.5 million issued BTC as an approximate 2029 valuation denominator for illustration. This is a rounded assumption, not an exact supply forecast or free-float estimate.

| Scenario | Market cap (USD trillion) | Implied BTC price (USD) |
|---|---:|---:|
| Return to assumed pre-crisis reference | 1.2 | 58,500 |
| Conservative recovery | 1.5 | 73,200 |
| Base recovery (lower bound) | 2.0 | 97,600 |
| **Central recovery estimate** | **2.5** | **122,000** |
| Base recovery (upper bound) | 3.0 | 146,300 |
| Optimistic recovery | 5.0 | 243,900 |
| Extreme bull scenario | 8.0 | 390,200 |

Formula: implied price = market capitalization / issued BTC. Market capitalization is not capital inflow, realizable liquidation value, or a prediction of available circulating liquidity. These recovery valuations are conditional on successful mitigation; they are not probability-weighted unconditional price targets. The original forecast used roughly USD 44,000 per BTC and USD 0.88 trillion as a contemporaneous illustrative baseline; those historical inputs were not independently verified for this publication and should not be treated as live quotes.

## 6. Illustrative base-case year-end path

| Year | BTC price (USD) | Approximate market cap (USD trillion) |
|---|---:|---:|
| 2026 | 40,000 | 0.8 |
| 2027 | 60,000 | 1.2 |
| 2028 | 90,000 | 1.8 |
| 2029 | 122,000 | 2.5 |
| 2030 | 180,000 | 3.7 |

The table preserves the original dated forecast; capitalization figures are rounded rather than exact supply-model outputs. No macroeconomic, liquidity, adoption or regulatory model was fitted. Actual prices may be far lower, including in a technically successful transition, or substantially higher.

## 7. Evidence that would warrant revising the forecast

| Evidence | Direction of revision |
|---|---|
| Independently reproduced practical secp256k1 attack with affordable time and cost | Lower survival estimate; shorten assumed safe migration window. |
| Credible reusable preprocessing with fast per-key attack cost | Material downside revision; revisit both exposed keys and spending-time exposure. |
| Public evidence that the suspected weakness is much narrower or infeasible | Higher survival estimate, potentially reduced urgency. |
| Reviewed post-quantum deployment, wallet support and measurable migration | Higher survival estimate and improved containment prospects. |
| Major theft, disputed ownership, failed activation or chain fragmentation | Lower survival and conditional valuation estimates. |
| Recovery without forced arbitrary confiscation and without weakening independent validation | Stronger long-term resilience case. |

Maintain this snapshot unchanged for future evaluation; place revisions in separately dated documents with the evidence and rationale. A probability estimate is not a fact, and price is not a security metric.

## 8. Research context and further reading

- [Project principles](../../README.md)
- [Cyclic/hybrid signature research](../cyclic-hybrid-signatures/README.md)
- [Progressive Hourglass contingency research](../progressive-hourglass/README.md)
- [BIP-340: Schnorr signatures](https://bips.dev/340/)
- [BIP-360 proposal](https://bips.dev/360/)
- [BIP-361 proposal](https://bips.dev/361/)
- [NIST Post-Quantum Cryptography project](https://csrc.nist.gov/projects/post-quantum-cryptography)

These references supply technical context, not empirical validation of the probabilities, dates or valuation scenarios.

**Conclusion:** The dated base case is 80% survival, basic containment in H2 2028, confidence recovery in 2029, and a conditional USD 2.5 trillion central valuation (approximately USD 122,000 per BTC). The largest uncertainty is the gap between attack feasibility and the speed of safe, legitimate consensus and asset migration.
