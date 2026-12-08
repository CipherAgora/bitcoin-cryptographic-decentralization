# Bitcoin Must Evolve: Capacity for the AI and Post-Quantum Era

[English](CAPACITY_EVOLUTION.md) · [简体中文](CAPACITY_EVOLUTION.zh-CN.md) · [繁體中文](CAPACITY_EVOLUTION.zh-TW.md)

**Research position v0.8 — 2026-12-06. English authoritative. Independent proposal for discussion, not a BIP, activated rule, measured network capacity or investment forecast.**

**Review — 2026-12-08:** historical scenario outputs are preserved. The [cost and trust analysis](../post-quantum-costs-and-trust/README.md) separates resource demand, protocol capacity, node affordability and economic incentives; no new hardware or cryptographic benchmark is claimed here.

> Bitcoin should outlive any cryptographic algorithm and any generation of computing hardware. Capacity must evolve with the capabilities of its users, not remain permanently anchored to the hardware of its birth.

## 1. The case for continued expansion

We advocate continued, meaningful on-chain expansion, not a permanent freeze at 4 million weight units (MWU). The inability to adapt is a strategic survival risk. In an era of rapidly improving AI, processors, storage and connectivity, refusal even to investigate capacity increases can constrain independent settlement, make safer signatures expensive and impede emergency migration. This is a thesis about resilience, not a proof that Bitcoin will die without a particular block size.

The original system was released in 2009; the historical 1 MB rule was introduced in 2010 and SegWit subsequently adopted the 4 MWU metric. We are not claiming the current limit existed unchanged in 2008. The 2008 whitepaper (section 7) discussed disk-space reclamation and projected growth of hardware resources using then-current RAM as a reference. Its 4.2 MB/year calculation was for block headers only, not full transaction storage. In November 2008, Nakamoto discussed future bandwidth improvements and specialized nodes. On October 4, 2010, Nakamoto explicitly discussed phasing in a larger block limit at a predetermined height. These historical records establish that expansion was contemplated; they do not settle the optimal modern limit or confer authority over consensus.

The project's philosophy is Hayek-inspired: preserve voluntary user choice, decentralized knowledge, competition among independent implementations and freedom to adopt reviewed algorithms. A capacity constraint is an engineering and coordination decision, not a monetary invariant. Expanding capacity need not increase the 21-million issuance limit or alter the existing reward schedule. Avoid both indefinite stagnation and an indiscriminate data-center-only blockchain.

## 2. Evidence of changing infrastructure

| Dimension | Historical reference | Modern reference |
|---|---|---|
| Consumer CPU | June 2009 13-inch MacBook Pro, 2.26 GHz dual-core Core 2 Duo | October 2024 Mac mini M4, 10-core CPU |
| RAM | 2 GB on that 2009 model | 16 GB base M4 Mac mini |
| Storage | 160 GB 5400 rpm HDD on that model | 2023 Samsung 990 PRO 4 TB NVMe; advertised up to 7450 MB/s sequential read, 6900 MB/s write |
| Mining | Original CPU-based PoW model | 2024 Antminer S21 XP, typical 270 TH/s, 3645 W, 13.5 J/TH |
| Network | Earlier consumer broadband environment | OECD gigabit-capable subscriptions 4% (2020) to 24% (2025), reported October 13, 2026 |
| AI compute | Not an original Bitcoin design resource | Stanford AI Index 2025 reports ML hardware FP16 performance growing ~43% annually, and a >280-fold decline in cost of a selected GPT-3.5-level inference benchmark between Nov 2022 and Oct 2024 |

These are dated illustrative product and market observations, not globally representative averages or directly comparable benchmarks. The 4 TB example is a separate storage product, not included in the Mac mini's base price. The two computers are different product categories. Storage capacity in the selected examples differs 25-fold and RAM 8-fold; this does not establish a 25x safe block limit. Manufacturer peak I/O is not real UTXO database performance. AI FLOPS, SHA-256 hashes per second, exact integer PQ verification, RAM/IOPS, and network bandwidth are different resources. AI progress is evidence of a changing engineering environment, not evidence of a break in a specific cryptosystem or a conversion factor for TPS.

The access gap still matters. ITU Facts and Figures 2026 estimates 6.3 billion Internet users, 76% of humanity, with about 2 billion offline and large income-group gaps. OECD gigabit subscription data does not establish symmetric gigabit upload for every user. Use low-cost hardware and realistic low-bandwidth peers as explicit evaluation targets. Never base globally enforceable capacity on the fastest mining farm or AI cluster.

Long-run improvements may offset some additional PQ work, even when short-run AI demand for hardware is excluded. They do not establish an unchanged future node budget or a fixed cost multiplier. Price per GB, random I/O, signature verification, upload capacity, electricity and maintenance can move differently, while historical retention and workload can grow. Measure these separately for archival nodes, pruned nodes and mining gateways. Non-mining full nodes have no automatic block-reward income; affordability cannot be inferred from mining revenue. Capacity expansion is therefore a testable proposal, not a consequence that follows automatically from newer hardware.

## 3. Why PQ migration makes capacity a security question

Under the previous CAH2 research model, a complete small three-family witness occupies 13,254 bytes, plus transaction framing and non-witness data. A simplified one-input/two-output transaction weighs 13,808 WU, versus 616 WU for the one-input Schnorr reference with its already-committed public key. The ratio is about 22.4; a large change in authorization footprint is not a reason to weaken the user-selected mandatory families.

If capacity is fixed while users adopt heavier authorization, transaction slots fall. Consequences can include congestion, expensive independent settlement, greater dependence on custodians, limited access to channels or other layer exits, and difficulty moving funds during a cryptographic transition. A legacy input funding a new PQ output initially uses the legacy authorization, so initial migration need not have the same weight as a future PQ spend. Evaluate both migration transactions and steady-state PQ spending, with realistic UTXO counts, batching, output creation, fees, and demand. The 21-million supply, network verification, fee market, and the exact safety of legacy outputs are distinct questions. More capacity can increase total fee-paying volume but may lower per-byte prices; miner security-budget effects are empirical and not guaranteed.

Layer 2, batching, compact signatures, and native layer-1 expansion are complementary. L2 requires settlement, channel opening/closing or emergency exits; it cannot by itself prove that the base layer always has sufficient capacity during a correlated migration. Smaller PQ algorithms may reduce required expansion. Do not make urgent migration dependent on an as-yet-uninvented compression technique.

## 4. Expanded scenario model (historical v0.8 run)

MWU = million weight units. Use the prior BIP-141 reference model: legacy 616 WU, three-family small 13,808 WU, dual-PQ 13,711 WU. Reserve 4,000 WU per block for illustrative overhead; this is a modeling choice, not the measured or required coinbase cost. Fraction p denotes the share of transactions (not bytes, inputs, adoption among wallets or observed traffic) using the heavier three-family profile. To count N transactions, round p*N up to an integer; all remaining transactions have the simplified legacy weight. Count is the largest integer satisfying the weight budget. Dual PQ column assumes all use the dual-PQ profile. No sigop or PQ work budget, variable scripts, multiple inputs, data availability, fee competition or network policy is modeled.

| MWU | 10% PQ | 50% PQ | 100% PQ | 100% dual PQ | Target-cadence TB/year envelope | Raw transfer at 10 / 100 / 1000 Mbps (s) |
|---:|---:|---:|---:|---:|---:|---:|
|4|2060|554|289|291|0.210|3.200 / 0.320 / 0.032|
|8|4130|1108|579|583|0.420|6.400 / 0.640 / 0.064|
|16|8260|2217|1158|1166|0.841|12.800 / 1.280 / 0.128|
|24|12399|3326|1737|1750|1.261|19.200 / 1.920 / 0.192|
|32|16530|4436|2317|2333|1.682|25.600 / 2.560 / 0.256|
|40|20662|5544|2896|2917|2.102|32.000 / 3.200 / 0.320|
|48|24800|6654|3475|3500|2.523|38.400 / 3.840 / 0.384|
|64|33068|8872|4634|4667|3.364|51.200 / 5.120 / 0.512|
|80|41331|11092|5793|5834|4.205|64.000 / 6.400 / 0.640|
|128|66140|17746|9269|9335|6.728|102.400 / 10.240 / 1.024|

The 3000-transaction planning target with 100% three-family usage requires 41,428,000 WU including this reserve (10.357x 4 MWU). A 48 MWU scenario yields 3475, or 5.79 TPS at target cadence. At fixed weight, replacing all these credentials with hypothetical 779-byte-or-smaller credentials would be another way to approach the prior target; the new reserve reduces the exact ceiling to 778 bytes (floor((4,000,000-4,000)/3,000)-554). No such full multi-family compression is established.

The storage column is a loose raw-data envelope for exactly 52,560 blocks (the 365-day target-cadence model), in decimal TB: serialized block bytes cannot exceed weight in WU. It is not a hard calendar-year upper bound because actual block counts fluctuate. At fixed block count, base-data weighting and incomplete utilization reduce attainable bytes. Relay duplication, stale blocks, chainstate, database indexes/undo data, write amplification and backups are outside the column. Pruned nodes need not retain all historical blocks, but pruning does not by itself remove historical download/validation and chainstate work; diverse archival providers remain necessary. A separate N × signature-size annual demand model must also satisfy this capacity constraint or explicitly assume changed rules, encoding, workload or block count.

The raw link column is ideal one-hop transmission of a block as large in bytes as the WU limit; actual block sizes may be smaller. It excludes RTT, multi-hop relay, congestion, protocol overhead and parallelism. At 48 MWU it is 38.4 seconds at 10 Mbps, 3.84 at 100 Mbps, and 0.384 at 1 Gbps. BIP-152 compact relay can avoid resending transactions peers already possess, but low overlap or missing data requires recovery. Pre-relayed transaction data still consumes bandwidth. Use both upload and download tests.

At assumed global Poisson block arrival with 600-second mean, P(at least one other block in delay d) = 1 - exp(-d/600). For d=2,5,10,30 seconds it is 0.333%, 0.830%, 1.653%, 4.877%. This is an illustrative competing-block opportunity, not an observed stale rate or a formula for a miner's loss. Actual stale risk depends on hashpower distribution, propagation topology and behavior. In a separate CPU model, 3000 transactions at assumed 0.5/2/5 ms aggregate CPU service per transaction, four workers and 75% efficiency imply 0.5/2/5 seconds of signature-related work. Those input timings are hypothetical, not measured CAH2 or hardware benchmark numbers; chainstate, dependencies and validation overhead are excluded. Amdahl's law means a faster crypto kernel cannot eliminate serial I/O or relay bottlenecks.

Historical v0.8 record: python3 expansion_scenarios.py (stdlib only, Python 3) passed 13 arithmetic assertions; recorded source SHA-256: f9f688a4227cf66f1f3aa9aec0e1937b6eaf0562e495675483429fc7f7e081d6. This 2026-12-08 documentation review does not claim to reproduce that run. Neither the historical record nor this review measures a physical miner, a network with real peers, or actual Bitcoin/PQ consensus execution.

## 5. Proposed expansion path

We favor actively progressing beyond 4 MWU, with experimental stages chosen to match the measured demand and real hardware capacity rather than treating 4 MWU as sacred.

| Research stage | Weight | Purpose |
|---|---:|---|
| Baseline | 4 MWU | Reference software, PQ resource budgets, legacy/PQ profiling |
| First expansion | 8 MWU | 10% PQ scenario exceeds 3000 tx; demonstrate low-end node viability |
| Intermediate | 16–24 MWU | 50% PQ reaches 3326 tx at 24 MWU |
| Further expansion | 32–48 MWU | 100% PQ reaches 3475 at 48 MWU; 40 MWU remains below 3000 |
| Long-term stress envelope | 64–128 MWU | Explore additional demand, compact credentials, validation hardware and storage/relay redesign; not activation sizes |

These stages are advocacy plus an explicit experiment sequence, not a claim that any stage has already passed the decentralization tests. Smaller increments or a larger step may be justified by evidence. No annual automatic doubling, mandatory date, hashpower vote alone, or algorithm forcing. Review every stage, publish reproducible results, and proceed through broad voluntary consensus. Do not silently revert after activation: changing accepted consensus validity again needs coordination. A direct increase above the existing BIP-141 maximum normally requires a coordinated hard fork because old nodes reject those blocks; adding a new restrictive witness validation rule can have a suitable soft-fork path. Different architectures such as new segregated commitments would need their own security/data-availability proof and compatibility analysis.

## 6. Objective gate before activation

- Test inexpensive independent full nodes, not just data centers. Suggested test profiles: 4-core/8 GB RAM/SSD/10 Mbps upload; modern 8-core/16 GB/NVMe/100 Mbps; mining gateway with optional accelerators. These are research fixtures, not mandated purchases or proven minimums. Also test metered links, outages and low mempool overlap.
- Benchmark worst-case valid and invalid signatures and transactions, per-family work, RAM, UTXO growth, initial sync, reorgs, compact-block miss/recovery, p50/p95/p99 validation and propagation, CPU/energy, archival retention and total cost of operation. Define deterministic consensus resource budgets for each family and aggregate work, including number of inputs, memory and parser limits; never use wall-clock time or a GPU result as a consensus rule.
- For illustration target p95 validation below 5 s and p95 end-to-end relay below 10 s on defined test populations, and p99 below 30 s; these are tentative test goals, not measured values or universal safety thresholds. Measure competing block and centralization impacts, report full tails and geographic differences, and set acceptable criteria by community review.
- Optimize reference software, storage and protocols first, and optional hardware as a parallel path. Ensure independent full validation on ordinary CPUs, diverse archival providers, resilient peer connections and no required manufacturer, AI API, pool, proof server or accelerator.
- Publish negative/adversarial tests and parameter review. Support a halt to further experimental stages if resource, security, adoption or access constraints fail. No authority may declare validity based on a proprietary model or hardware score.

## 7. Engineering roadmap

See [seven mining and validation hardware designs](MINER_ARCHITECTURES.md) for retrofit gateways, home nodes, FPGA and GPU coprocessors, ASIC tiles, rack-scale architecture and optional multi-PoW research. Scale security and capacity together. The proposed architecture should be able to continually reevaluate algorithms and resource limits as technology improves, rather than treating any particular historical number as the final design.

## Sources

1. [Nakamoto, 2008 whitepaper, section 7](https://nakamotoinstitute.org/library/bitcoin/); [November 2008 mailing list response](https://satoshi.nakamotoinstitute.org/emails/cryptography/2/); [October 4, 2010 staged limit discussion](https://satoshi.nakamotoinstitute.org/posts/bitcointalk/485/).
2. [Apple, June 8, 2009 MacBook Pro](https://www.apple.com/newsroom/2009/06/08Apple-Updates-MacBook-Pro-Family-with-New-Models-Innovative-Built-in-Battery-for-Up-to-40-Percent-Longer-Battery-Life/); [Apple, October 29, 2024 Mac mini](https://www.apple.com/newsroom/2024/10/apples-new-mac-mini-is-more-mighty-more-mini-and-built-for-apple-intelligence/).
3. [Samsung, September 6, 2023 4 TB 990 PRO](https://news.samsung.com/us/samsung-adds-4tb-capacity-to-990-pro-series/); [Bitmain S21 XP specifications, July 2024](https://support.bitmain.com/hc/en-us/articles/35383015643673-S21-XP-Specifications).
4. [OECD broadband statistics, October 13, 2026](https://www.oecd.org/en/data/insights/statistical-releases/2026/10/high-capacity-broadband-networks-gain-ground-across-oecd-as-ai-cloud-computing-and-connected-devices-drive-demand.html); [ITU Facts and Figures 2026](https://www.itu.int/en/ITU-D/Statistics/Pages/facts/default.aspx).
5. [Stanford HAI AI Index 2025, research and development](https://hai.stanford.edu/ai-index/2025-ai-index-report/research-and-development); [2026 AI Index overview](https://hai.stanford.edu/ai-index/2026-ai-index-report).
6. [BIP-141 weight](https://bips.dev/141/); [BIP-152 compact relay](https://bips.dev/152/); [Croman et al., On Scaling Decentralized Blockchains, 2016 research archive](https://cdecker.github.io/btcresearch/2016/croman2016scaling.html). Historical scalability research identifies multiple bottlenecks, and its old network measurements should not be transplanted as today's limits.
