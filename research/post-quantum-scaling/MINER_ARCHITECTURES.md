# Seven Architectures for Next-Generation Bitcoin Mining and Validation

[English](MINER_ARCHITECTURES.md) · [简体中文](MINER_ARCHITECTURES.zh-CN.md) · [繁體中文](MINER_ARCHITECTURES.zh-TW.md)

**v0.8 research designs, not manufactured devices or measured performance.** Build a family of open, optional products that allow mining, validation and cryptographic evolution to progress independently. An ASIC performing PoW need not verify every transaction itself; a full node must enforce all rules. Keep the existing SHA-256d engine compatible when PoW is unchanged.

**2026-12-08 cost and role clarification:** a non-mining full node validates the chain for its operator and the applications using it; it is not merely an archival backup. Archival/pruned retention and mining/non-mining activity are separate dimensions. Ordinary validation has no automatic protocol reward. A pool can supply work to many ASIC operators who do not each run an independent full node, and one operator can run several nodes. Reachable endpoints, independent validators, pool brands, template producers and ASIC devices therefore cannot be counted interchangeably. The [Bitcoin mining guide](https://developer.bitcoin.org/devguide/mining.html) describes the pool/node/ASIC division; the [cost and trust analysis](../post-quantum-costs-and-trust/README.md) explains the comparison boundaries.

Report hardware acquisition, amortization, storage growth/retention, synchronization, bandwidth, electricity and maintenance separately for a home node and a mining gateway. Mining income is not available to every node. Cheaper future hardware may offset some extra demand, but neither a 1.5× budget nor unchanged long-run cost follows from these conceptual designs. Signature bytes, signature verification time and SHA-256d hashes per second are different quantities. These designs do not estimate present node ownership or prove that institutions dominate validation.

## 1. Modular common architecture

```mermaid
flowchart TD
    P[P2P peers / mempool] --> N[Independent full node: parsing, UTXO, consensus]
    N --> C[Bounded deterministic crypto scheduler]
    C --> R[Reference CPU / SIMD verifier]
    C --> F[Optional FPGA / GPU / verification ASIC]
    F --> C
    R --> C
    C --> N
    N --> T[Validated block template]
    T --> J[Job distribution / optional Stratum V2 declaration]
    J --> H[Existing or new SHA-256d hashboards]
    H --> B[Found block]
    B --> N
    N --> P
```

This is a conceptual flow, not a substitute for validating full transactions. Validate header/PoW, serialization, UTXOs, signatures, all policy branches and monetary rules. Crypto result cache binds exact message, key, signature, algorithm/parameters, flags and applicable ruleset; invalidate unsafe state across upgrades and chain changes. Never allow early header-only relay, speculative validation or job precomputation to imply that an invalid block may be extended as valid.

## 2. Design A — Retrofit mining gateway (priority)

Reuse current hashboards and power infrastructure when the PoW/header format remains compatible; update gateway/controller software as required by activated rules and interfaces. Add a standard CPU server or small appliance hosting a full node, memory/SSD, high-speed peer relay and optional verification cards. Use authenticated job interfaces, including Stratum V2 Job Declaration with supporting pools where feasible, to distribute validated templates to existing devices. Avoid replacing expensive SHA-256 ASICs solely because signature algorithms change. Test gateway failure, network isolation, unsupported pools, verified-template fallback, reorgs, queue bounds and stale work.

## 3. Design B — Home/community miner-node

Small x86/ARM board, 8–16 GB RAM example, separate SSD and optional low-power SHA-256 board, independently selectable pool or local template. Use pruned full validation with diverse archival peers; do not confuse pruned operation with trusting a third-party validator. Target low noise, energy use, transparent firmware and affordable independent verification. A node can run without mining; a miner can disconnect the hashboard without disabling its node. Actual BOM, thermal and performance budgets require measurement.

## 4. Design C — Reconfigurable FPGA validation card

PCIe/SoC card with programmable NTT, modular arithmetic, SHA-2/SHAKE engines, descriptor queues and bounded DMA. Accelerate ML-DSA polynomial/NTT operations and SLH-DSA hash chains, retain CPU fallback for every algorithm. Versioned bitstreams, signed and independently auditable updates, differential vectors, invalid input/fault testing. Reconfiguration should never activate an algorithm absent from consensus. The NIST CAVP A7363 listing of SLH-DSA on FPGA is concrete feasibility evidence, not certification of this proposed card.

## 5. Design D — Commodity GPU/SIMD validation station

Use widely available CPUs and optional GPUs for parallel independent signature tasks, integer modular operations and hashes. A deterministic CPU implementation remains authoritative reference. Separate transfer/launch overhead, small batches, invalid-signature workloads, cache misses and memory cost from peak throughput. Fall back when a GPU is unavailable or provides inconsistent results. Tensor FLOPS are not the metric for exact arithmetic. No dependence on CUDA-only hardware or an AI service; support open CPU baseline and multiple backends. Benchmark GPU vs CPU end-to-end before adopting.

## 6. Design E — Multi-family verification ASIC / chiplet

A dedicated validation SoC or chiplet system with ECC integer units for legacy verification, lattice NTT/modular arithmetic tiles, parallel SHA-2/SHAKE tiles and programmable microcode interface. Scale cores independently of the SHA-256d hashboards, and expose an open, versioned verification API. Cryptographic agility is limited by physical data paths: future unrelated algorithms may require a new card or reference software. Verify exact outputs against independent implementations, isolate faults, use bounded buffers and IOMMU, measure joules per verified transaction and silicon area. Do not claim an ASIC alone guarantees security; algorithm validation, firmware integrity and consensus integration are separate.

## 7. Design F — Rack-scale distributed mining and validation gateway

Multiple redundant full nodes, high-speed internal links, parallel CPU/accelerator workers, SSD chainstate and archival tiers, and a separated job-distribution plane. Each independently responsible full node enforces consensus; distributing primitive tasks inside a node does not replace full verification with trusting a remote oracle. Test failover, Byzantine/inconsistent workers, reorg cancellation, backlog, missing compact-block transactions, cross-region relay and pool switching. Stratum V2 can enable miner-proposed templates where supported; it does not authorize larger blocks or prove validation itself. Prefer multiple independent operators and vendors rather than one global gateway.

## 8. Design G — Multi-algorithm PoW research platform

Separate, optional lab platform for the project's long-term mining-algorithm agility: replaceable hash/compute boards, configurable algorithm IDs and difficulty-control experiments, with a separate independent validator. The existing network still accepts only the activated proof-of-work rules; arbitrary alternate hash outputs cannot secure Bitcoin today. Changing PoW requires a distinct consensus proposal, economic/incentive analysis, review of hashpower security, hardware access and transition, and can require incompatible rule changes. PQ signature validation does not require changing PoW. Do not tie emergency PQ migration or ordinary capacity increases to a speculative multi-PoW rollout.

## 9. AI-assisted operations, never AI consensus

Use AI as an optional offline engineering assistant for differential test generation, code review, scheduling suggestions, performance telemetry, hardware fault/anomaly detection and capacity planning. AI outputs are advisory; deterministic independently reproducible software verifies all rules, and bounded schedulers and explicit operator policies control resources. No AI-decided validity, fork choice, difficulty, algorithm activation, fee coercion or autonomous firmware deployment. Attackers may manipulate data fed into AI; isolate access, verify suggestions, preserve human review and conventional monitoring.

## 10. Comparison and development order

| Design | Existing hashboard reuse | Future algorithm flexibility | Primary research objective |
|---|---|---|---|
| A Retrofit | Yes | High (replaceable gateway) | Fast path, preserve installed capital |
| B Home/community | Optional separate board | CPU-first | Independent accessible validation |
| C FPGA card | Yes | High within reconfigurable resources | Exact PQ acceleration |
| D CPU/GPU | Yes | High software flexibility | Portable performance comparison |
| E Verification ASIC | Yes, separate | Limited to supported datapaths | Throughput and energy efficiency |
| F Rack gateway | Yes | Modular | Redundancy, block-template sovereignty |
| G Multi-PoW lab | Only unchanged algorithms | Experimental | Distinct long-term consensus research |

Priority: A/B/D for baseline independent software and retrofits; C and E for measured crypto acceleration; F for large-scale/network tests; G as independent non-blocking research. Prototype dimensions and prices are intentionally unspecified until performance and supply-chain testing. Multiple designs coexist rather than forcing every user to adopt one miner.

Required experiment matrix: CPU-only vs optional accelerator, standard known-answer and malformed vectors, worst-case valid/invalid transactions, mixed signature families, cold/warm caches, DMA bounds, firmware upgrade/fallback, bit flips, timeouts, unavailable accelerators, real CPU/energy/latency metrics, full block validation and independent reference agreement. Measure p50/p95/p99, throughput, energy per validation, bandwidth, storage, UTXO IOPS, cost, and performance on inexpensive full nodes. For all architectures, no consensus rule may depend on timing, AI confidence or a proprietary attestation of validity. See [expansion scenarios](CAPACITY_EVOLUTION.md).

## Technical references

- [NIST CAVP A7363: SLH-DSA FPGA](https://csrc.nist.gov/projects/cryptographic-algorithm-validation-program/details?validation=39973).
- [FIPS 204 ML-DSA](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final).
- [Stratum V2 protocol overview](https://stratumprotocol.org/specification/03-protocol-overview/) and [Job Declaration](https://stratumprotocol.org/specification/06-job-declaration-protocol/).
- [BIP-152 compact relay](https://bips.dev/152/), [BIP-141](https://bips.dev/141/).
