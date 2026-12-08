# Block-Based Progressive Hourglass: A Dual-Rate Gradient Model (BPHS)

**CipherAgora · v0.15 · Independent research draft; English authoritative**

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [Main proposal](../../README.md)

## 1. Principle

Before activation, all eligible funds retain existing spending rights. Only credible evidence of an approaching AI-assisted classical cryptanalytic or quantum threat, independent review, available alternative authorization and decentralized consensus adoption justify enabling this optional configuration. The adopted activation height H starts the countdown; no calendar clock, prediction, market price or central oracle determines validity. This is preventive migration research, not evidence that cryptography has already been broken.

Unlike the Hourglass V2 proposal for P2PK or a fixed-batch sunset, BPHS gradually increases the restricted pool and separately freezes only a fraction of its unspent balance. It is not a gradual unlocking schedule. Algorithm retirement remains optional.

## 2. Per-original-address baseline and configuration

Snapshot objectively scoped unspent value at H−1. B is the fixed original eligible balance in integer satoshis; initially F=B and A=Z=M=0. F denotes freely migratable funds, A Hourglass-limited funds, Z funds frozen against the threatened authorization route, and M cumulative exited value including attributable fees. F+A+Z+M=B. Bitcoin is a UTXO system: the initial P2PK model uses exact original locking-script identity, not inferred owners or wallet clusters. No Satoshi-specific treatment. Other exposed-key and multisignature policies require separately defined vulnerability criteria.

| Parameter | Illustrative configuration |
|---|---|
| H | Consensus-adopted activation height |
| L | 144 blocks per update |
| alpha | 0.05% of fixed original B enters A per update |
| beta | 0.05% of residual A freezes per update |
| C | 1 BTC per block, global cap on A outflow only |
| Final freeze height | Optional; none by default |

Rates are independent and may differ, be much smaller or follow adopted height-dependent curves. Updates can occur every block with appropriately rescaled rates. These values illustrate a gradient, not mandatory deployment parameters.

## 3. Deterministic transition

At H, 100% remains unrestricted by BPHS. At H+kL (k≥1), freeze a fraction of pre-update A first, then admit new value from F. New entrants do not freeze in the same update. Apply before transaction validation at that height. This order and initial boundary are illustrative design choices. For fixed rational alpha=p/q and beta=u/v in [0,1], positive denominators, and integer carry c initially zero:

```text
entry  = min(F, floor(k*alpha*B) - floor((k-1)*alpha*B))
t      = u*A + c
freeze = floor(t/v)
c_next = t mod v
F_next = F - entry
A_next = A + entry - freeze
Z_next = Z + freeze
```

Entry is based on original B; freeze is based only on unspent pre-update A. Carry handles fractional-satoshi rounding without creating assets or spending credit. Preserve carry with the original identity and roll it back on reorganization. Varying rates need precise accrual and denominator rules. Check arithmetic, nonnegative pools and conservation F+A+Z+M=B. Actual exits debit their source pools and increment M. Never freeze already migrated value retroactively.

## 4. Illustrative gradient with no spending

100 BTC baseline, L=144, alpha=beta=0.0005. The first update moves only 0.05 BTC into A; the second freezes only 0.000025 BTC. The table is calculated using integer satoshis and rounding carry, with displayed percentages independently rounded.

| Update k | Blocks after H | Free F | Throttled A | Frozen Z |
|---:|---:|---:|---:|---:|
| 0 | 0 | 100.00000% | 0.00000% | 0.00000% |
| 1 | 144 | 99.95000% | 0.05000% | 0.00000% |
| 2 | 288 | 99.90000% | 0.09997% | 0.00003% |
| 10 | 1440 | 99.50000% | 0.49888% | 0.00112% |
| 30 | 4320 | 98.50000% | 1.48918% | 0.01082% |
| 100 | 14400 | 95.00000% | 4.87825% | 0.12175% |
| 365 | 52560 | 81.75000% | 16.68534% | 1.56466% |
| 730 | 105120 | 63.50000% | 30.58667% | 5.91333% |
| 1095 | 157680 | 45.25000% | 42.16852% | 12.58148% |
| 1460 | 210240 | 27.00000% | 51.81790% | 21.18210% |
| 1825 | 262800 | 8.75000% | 59.85724% | 31.39276% |
| 2000 | 288000 | 0.00000% | 63.22125% | 36.77875% |
| 2737 | 394128 | 0.00000% | 43.73061% | 56.26939% |
| 3650 | 525600 | 0.00000% | 27.70005% | 72.29995% |

At 262,800 blocks (roughly five target-rate years), substantial value is still in A. A positive fixed beta with carry can eventually exhaust residual A in the no-spend example, without imposing a sudden fixed-height freeze. A terminal height, if wanted, needs separate justification and adoption. These are hypothetical balances, not vulnerable-supply estimates.

## 5. Hourglass and migration

For a valid single-origin exit, debit f≤F and x≤min(A,C−G), where G is prior counted throttled outflow in the candidate block. Total debit=f+x; G increases only by x. Fees sourced from A count toward C; fees from F debit F. Z cannot fund an exit or fees through the threatened route. C resets each block. Ordinary authorization and validity remain necessary. Compare an aggregate cap with a strict one-throttled-transaction-per-block variant.

Oversized transactions are invalid in full, not partially executed. Excess stays in its existing pool; it is not frozen as punishment. Only scheduled beta updates move A to Z. A signature-bound allocation or a deterministic debit order must distinguish the source pools; selection is unresolved. Preserve original identity and residual restrictions through change, splits, merges and legacy-to-legacy transfers. No new deposit may reset the baseline. Study a single-origin restricted-change model before multi-origin attribution. Safe migration requires an activated independent authorization policy, not another vulnerable address.

## 6. Ownership and open research

Frozen means unavailable through the threatened legacy authorization path; this proposal does not reassign the coins or award them to miners. A restriction can nevertheless prevent a legitimate holder from spending and can become effectively permanent if no safe recovery path exists. It therefore has a substantive ownership impact; describing it as a freeze does not settle the legal, ethical or consensus question. See [the migration and cost analysis](../post-quantum-costs-and-trust/README.md). Possession of a compromised key is not proof of rightful ownership. No bounty for stealing funds; recovery is not guaranteed. Independently authenticated pre-compromise recovery commitments are a separate research option.

An early practical break can still expose free funds to theft. The cap may cause fee competition and congestion: C=1 BTC/block allows at most 144 BTC of throttled outflow per 144 blocks network-wide. Assess migration capacity, fairness, dormant holders and less restrictive alternatives. Any pause, change of rates or final freeze must be consensus-adopted, not discretionary.

Open tasks: exact risk scope, snapshot/UTXO attribution, fee accounting, transaction binding, block ordering, reorg undo/replay, state size, pruning and wallet compatibility. Test conservation, tiny balances, cap only on A, no reset, no fee bypass, no clawback, boundaries and liveness. A pure restriction may be soft-fork-compatible; new recovery authorization needs separate analysis. The illustrative table was checked for conservation only. No consensus implementation, official BIP, security proof or deployment is claimed.

## Related proposals

[Hourglass V2 discussion](https://delvingbitcoin.org/t/hourglass-v2-update/2246) · [BIP-361 draft](https://github.com/bitcoin/bips/blob/master/bip-0361.mediawiki)

— CipherAgora
