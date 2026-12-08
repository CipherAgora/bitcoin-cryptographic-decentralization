# Next-Generation Mining & Post-Quantum Scaling

**v0.8 — [Capacity must evolve](CAPACITY_EVOLUTION.md):** advocates continued, evidence-led on-chain expansion for the AI/PQ era; [seven mining and validation designs](MINER_ARCHITECTURES.md), [executed expansion scenarios](EXPANSION_VALIDATION.md). No activation or hardware benchmark.

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**Review — 2026-12-08:** the models below remain hypothetical capacity calculations. See the [cost and trust analysis](../post-quantum-costs-and-trust/README.md) for signature totals versus net increases, node roles, and limits on hardware-cost forecasts.

**Research v0.7 — 2026-12-06. Exploration, not a BIP, a deployed upgrade, a hardware specification, or a throughput forecast.** The objective is to preserve independent verification and user choice while addressing larger multi-family signatures. No consensus rule or CAH2 encoding is changed by this document.

## 1. Separate authorization, mining and validation

Bitcoin SHA-256d proof-of-work miners search block-header hashes. The full node/pool controller validates transactions and constructs templates; peers independently verify blocks, maintain UTXOs and relay data. A faster mining ASIC does not directly increase transaction validation capacity or the consensus weight limit. Existing SHA-256d ASICs can continue working with updated templates if proof-of-work rules remain unchanged. New validation accelerators may be separate optional coprocessors or integrated into mining gateways; no forced replacement of all miners, no required new mining algorithm. See the project's distinct mining-algorithm research for PoW agility.

Non-mining full nodes also enforce consensus; they are not merely backups. Archival and pruned operation describe retention, not whether a node mines. Ordinary validation earns no protocol reward, whereas mining rewards and fees support the successful block producer and its pool participants. A mining operation's revenue therefore cannot be used as the affordability budget for an unrelated home node. Publicly reachable endpoints, independent operators, archival replicas, pools and ASICs are different populations; this model estimates none of their actual counts. See the [Bitcoin mining guide](https://developer.bitcoin.org/devguide/mining.html).

## 2. Reproducible capacity model

BIP-141 defines block weight as 3 × stripped size + total serialized size, equivalently 4 × stripped bytes + witness-only bytes. Maximum block weight is 4,000,000 WU. Ten minutes is the target mean block interval, not a fixed duration. Observed transactions per block vary by input/output count, scripts, fee demand and block utilization; 3,000 is an illustrative planning target, not a claimed current measurement.

Assume a transaction with one empty-scriptSig input, two 34-byte output scripts, 137 stripped bytes, SegWit marker/flag (2 B), one witness item (count 1 B), CompactSize prefix (3 B for 253–65535 bytes), and one complete hypothetical CAH2-style payload of L bytes. For these payloads W = 554 + L WU; for the 64-byte Schnorr key-path reference W = 616 WU. vbytes = ceil(W/4). Count = floor((block weight limit − reserved weight)/W). Reserve is zero for the table, so results are optimistic upper bounds under this specific model. A real block must include header, transaction count and coinbase; real transactions may include extra witness items, scripts, multiple inputs, different output sizes, and signature-hash flags. Existing Bitcoin stack-item limits, script rules and resource budgets do not permit direct interpretation of these blobs as a native valid hybrid spend. The model assumes a future activated encoding with the current witness discount, not a broadcastable transaction.

| Authorization payload | Status | Bytes incl. keys/header where applicable | WU/tx | 4M WU tx/block | 40M WU tx/block |
| --- | --- | ---: | ---: | ---: | ---: |
| Schnorr key path (existing reference) | existing | 64 | 616 | 6493 | 64935 |
| Schnorr + Falcon-512 padded | hypothetical | 1667 | 2221 | 1800 | 18009 |
| Schnorr + ML-DSA-44 | hypothetical | 3836 | 4390 | 911 | 9111 |
| Schnorr + ML-DSA-65 | CAH2 | 5365 | 5919 | 675 | 6757 |
| Schnorr + SLH-DSA-128s | CAH2 | 7992 | 8546 | 468 | 4680 |
| Schnorr + Falcon + SLH-DSA-128s | hypothetical | 9556 | 10110 | 395 | 3956 |
| ML-DSA-65 + SLH-DSA-128s | CAH2 | 13157 | 13711 | 291 | 2917 |
| Schnorr + ML-DSA-65 + SLH-DSA-128s | CAH2 | 13254 | 13808 | 289 | 2896 |
| Schnorr + ML-DSA-65 + SLH-DSA-128f | CAH2 | 22486 | 23040 | 173 | 1736 |

CAH2 values are from the existing codec; hypothetical Falcon rows assume a 666-byte padded signature and 897-byte key, not a new registry entry or deployed standard. ML-DSA-44 likewise is not in the CAH2 registry. The existing Schnorr key-path reference benefits from the public key already being committed in the spent output. For a common component signature format, ordinary signatures and threshold-generated signatures have equal on-chain footprint regardless of the number of off-chain participants.

For 3,000 homogeneous small three-family transactions: 41,424,000 WU (~10.356× today's limit) before block overhead. At 4M WU, the optimistic payload budget for 3,000 transactions in this model is 779 bytes. A 750-byte payload permits 3,067 transactions, 1,000 bytes permits 2,574. These are research targets, not achieved compact signatures. Capacity depends on the mix of inputs and activated rules; do not assume all users migrate to the same policy.

A witness-dominated 40M WU block has at most about 40 MB of serialized block data. Assuming 52,560 blocks in 365 days at the target cadence, the loose raw-data envelope is 2.1024 TB (decimal), versus 0.21024 TB (210.24 GB) at 4M WU. This is not a hard calendar-year cap: actual block counts fluctuate, and base-data weight reduces attainable serialized bytes for a fixed block count. It excludes relay duplicates, stale blocks, database indexes, undo files and backups. A fixed-volume calculation N × signature bytes is a capacity-demand scenario; if it exceeds the envelope, unchanged throughput and an unchanged weight limit cannot both be assumed. Pruning reduces retained history, but does not by itself eliminate historical download/validation or chainstate costs. See [Bitcoin Core's pruning description](https://bitcoincore.org/en/releases/0.11.0/#block-file-pruning).

Larger signature bytes do not imply the same multiplier for verification time, electricity, equipment prices or transaction fees. Faster and cheaper hardware may offset some resource growth, but neither unchanged future costs nor a 1.5× node-cost multiplier is established here. Specify the protocol, workload, retention period, local bandwidth/electricity prices and measured implementation before estimating total cost. The 64-byte reference is a signature-only baseline, not the authorization footprint of every current Bitcoin transaction.

Historical v0.7 verification record: `python3 capacity.py` passed 9 framing/capacity assertions locally; recorded calculator SHA-256: `7848e4777384246cc8c08ed4db6042116beb0fdf24c8401f466502c779854683`. The 2026-12-08 documentation review does not claim to reproduce that run. Only arithmetic was tested in that record; no real Bitcoin block, PQ consensus validation, network or hardware benchmark was performed.

## 3. Optional modular acceleration architecture

| Module | Role | Design constraint |
| --- | --- | --- |
| Existing SHA-256d ASIC | PoW | Retain compatibility unless PoW separately changes |
| CPU / SIMD | Reference full-node execution, scheduling and verification | All rules independently executable on commodity hardware |
| Optional FPGA / ASIC PQ verifier | ML-DSA NTT/polynomial operations; SLH-DSA SHA-2/SHAKE hashing | Exact consensus-equivalent result and bounded memory; no proprietary validity oracle |
| FPGA or programmable coprocessor | New activated families and algorithms | Versioned firmware, test vectors and reference fallback |
| Networking | Relay, prefetch and compact block reconstruction | Test poor mempool overlap, missing data and low-bandwidth peers |
| NVMe / memory | UTXO lookup and block database | Measure I/O, memory pressure, initial sync and pruning |

Specialized hardware feasibility is supported by the NIST CAVP listing for ITRI's SLH-DSA FPGA implementation (A7363, first validated September 8, 2025). The SLotH 2024 NIST conference presentation reports substantial acceleration on specific microcontroller workloads (up to 300× for certain SHAKE cases). These are algorithm implementation results, not Bitcoin full-node throughput, production mining hardware performance, or security certification of a new node.

An accelerator must not be a trusted source of validity: maintain deterministic reference software, equivalence tests, failure isolation, secure firmware updates and fallback, fault detection, validation of invalid signatures, and reproducible independent implementations. Never skip consensus checks to maximize hash rate. No required vendor or device. Commodity nodes must be able to validate without the accelerator.

## 4. Four complementary scaling paths

1. Compact signatures: research smaller reviewed parameter sets, independent families, safe aggregation and authenticated public-key commitments. Never silently remove a required family. See [compact signature research](../multi-algorithm-signatures/COMPACT_SIGNATURES.md).
2. Hardware: accelerate signature verification and transaction scheduling, measure worst-case invalid inputs, energy per validated transaction, throughput and total resource consumption, not merely hashes/s.
3. Protocol: introduce native PQ verification, deterministic per-family and aggregate validation budgets, and only consider staged weight-limit increases after broad independent-node review. Increasing the existing consensus weight limit is a loosening of rules, normally requiring hard-fork coordination if old nodes would reject the larger blocks; a native new witness rule may be introduced through a suitable soft fork. Neither mining hardware nor a node setting can override the existing limit.
4. Network and usage: BIP-152 compact block relay reuses already-known transactions; it does not eliminate validation, mempool traffic, missing transaction recovery or historical bandwidth. Study parallel validation, cache safety, propagation under low overlap, transaction batching and higher-layer settlement. Do not confuse signature batch verification with size compression.

Suggested experimental stages (not activation dates or recommended consensus limits): 4M baseline; 8M, 16M and 40M simulation stress points only. Evaluate adversarial blocks, p50/p95/p99 validation/relay, stale-block risk, initial sync, UTXO memory, storage, energy, and low-end CPU nodes under realistic network conditions. Require deterministic safe fallback and public reproducibility before discussing deployment. No exact expansion size, new PoW, mining replacement or forced migration is proposed.

## References

- [BIP-141: Segregated Witness](https://bips.dev/141/)
- [BIP-152: Compact Block Relay](https://bips.dev/152/)
- [BIP-341: Taproot](https://bips.dev/341/), [BIP-342: Tapscript](https://bips.dev/342/)
- [NIST CAVP A7363: ITRI SLH-DSA FPGA implementation](https://csrc.nist.gov/projects/cryptographic-algorithm-validation-program/details?validation=39973)
- [NIST 2024 conference: Accelerating SLH-DSA](https://csrc.nist.gov/presentations/2024/accelerating-slh-dsa)
