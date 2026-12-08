# C++ and MPC — Implementation and Benchmark Extension

[English](CPP_MPC_BENCHMARKS.md) · [简体中文](CPP_MPC_BENCHMARKS.zh-CN.md) · [繁體中文](CPP_MPC_BENCHMARKS.zh-TW.md) · [Feasibility report](FEASIBILITY.md)

**2026-12-06 | Research-only | English authoritative.** This supplement preserves the two v0.2 architectures. Neither is deployed Bitcoin consensus. The C++ code is a demonstration, not a production wallet or a full distributed MPC system.

> **Historical measurement scope:** These results and recorded hashes describe the version tested on 2026-12-06. The [historical architecture page](README.md) records subsequent hardening of the linked examples; these timings have not been remeasured for those revisions. They are local cryptographic measurements, not measurements of a phone, a complete TLS connection, a Bitcoin node or network MPC, and do not establish a hardware-cost multiplier. The 2026-12-08 documentation review preserves the original records and adds no new benchmark results.

## 1. Native C++ measurements

Intel Xeon Platinum 8573C (5 visible CPUs), g++ 14.2.0, C++17 -O3, OpenSSL runtime 3.5.5. Eleven iterations per configuration; median wall-clock milliseconds, excluding ephemeral key generation. See [source](examples/bitcoin_hybrid_signature_demo.cpp) and [recorded output](benchmarks/2026-12-06-cpp-mpc.txt). This historical run superseded the earlier C++ discussion values for the version tested then; timing varies between runs.

| Component | Sign (ms) | Verify (ms) | Signature bytes |
| --- | ---: | ---: | ---: |
| Schnorr (local) | 0.391 | 0.793 | 64 |
| Schnorr (2-of-3 local session) | 5.235 | 0.760 | 64 |
| ML-DSA-65 (local) | 0.635 | 0.200 | 3,309 |
| SLH-DSA-SHA2-128f (local) | 17.626 | 1.079 | 17,088 |
| SLH-DSA-SHA2-128s (local) | 365.322 | 0.471 | 7,856 |

| Configuration | Sign (ms) | Verify (ms) | Sum of signature bytes |
| --- | ---: | ---: | ---: |
| Cascade / 128f | 18.935 | 2.154 | 20,461 |
| Cascade / 128s | 367.655 | 1.682 | 11,229 |
| Joint with threshold Schnorr / 128f | 22.743 | 2.198 | 20,461 |
| Joint with threshold Schnorr / 128s | 388.450 | 1.626 | 11,229 |

The cascade uses each algorithm once in order and verifies all three. The joint mode runs three local tasks concurrently; Schnorr alone uses 2-of-3 share arithmetic. The other two backends use complete local keys. Neither timing includes network MPC communications, distributed key generation, preprocessing, human approval, Bitcoin serialization, node consensus checks or confirmation. Byte totals are component signatures, not whole witness sizes or transaction vbytes. The illustrative ML-DSA-65 and SLH-DSA-128 parameters have different NIST categories; no final security parameter recommendation is made.

Compared with the previous Python cascade medians (90.86 ms / 32.95 ms for 128f; 443.70 ms / 29.82 ms for 128s), C++ here is approximately 4.80x / 15.30x faster for 128f signing/verification and 1.21x / 17.73x for 128s. The Python code already called native OpenSSL for the PQ operations. Native integration reduces subprocess/I/O and Python curve arithmetic overhead; the hash-signature work remains the bottleneck. The C++ Schnorr code uses OpenSSL EC primitives, not optimized libsecp256k1.

## 2. What the MPC-oriented test actually demonstrates

The 2-of-3 Schnorr experiment uses a trusted-dealer Shamir setup, two fresh nonce commitments per signer, message/participant/transcript binding, Lagrange weights, BIP-340 public-key and nonce parity handling, partial-signature checks and final BIP-340-compatible verification. During signing the code computes and adds partial signature scalars without reconstructing the aggregate private scalar. However, the dealer knows the original key at setup; every share and simulated party is held within one process, so the experiment does not enforce physical key isolation. This is educational FROST-inspired arithmetic, not the RFC 9591 wire protocol, an audited BIP-340 threshold library, a malicious-secure implementation or distributed key generation.

Tests passed: BIP-340 verification vector 0, all three pairs (1,2), (1,3), (2,3), rejection of a one-participant request and modified messages. For all four hybrid configurations, valid signatures verify; altered transaction, altered component, missing component, reordered components and wrong policy commitment are rejected. These checks are functional evidence only. The threshold signing median includes local partial checks and final self-verification; the ordinary signing median does not include that self-check.

A true three-family MPC test must replace the two complete PQ key backends with actual threshold signing protocols, isolate participants on separate systems, authenticate session messages, prevent nonce reuse and rollback, support safe abort and test adversarial participants. It must still require all three signature families at the consensus verifier. The 22.743/388.450 ms joint results are **not** full three-family MPC latency.

## 3. Independent post-quantum MPC measurements

| External research | Reported result | Scope |
| --- | --- | --- |
| Mithril threshold ML-DSA | Under 20 ms local; under 1 s global WAN | NIST workshop report, not this repository's own benchmark |
| Quorus threshold ML-DSA | Standard FIPS 204-compatible verification; about 150 KB per party per online rejection-sampling round in reported efficient protocol | Research evidence, not an integrated wallet |
| SPHINCS-like 2-of-3 MPC | 92.2 / 134.8 s | Project Eleven, two parameter settings |
| SPHINCS-G 2-of-3 MPC | 0.53 / 0.81 s | Specialized variant with 64 prepared slots and a bounded signing budget; not standard SLH-DSA |

For SPHINCS-G, Project Eleven reports 177.5 s for key generation, 36.5 / 74.3 s to prepare a slot, and 44.5 / 84.8 min for key generation plus 64 slots; per-party traffic for the latter is 305 / 620 GB. The three servers had approximately 1 ms inter-party latency. Fast online signing must not obscure large offline compute and bandwidth costs.

The upstream Mithril implementation is available with ML-DSA-44/65/87 local benchmarks. [Pinned reproduction script](examples/run_threshold_mldsa_upstream.sh) runs the upstream tests and 2-of-3 ML-DSA-65 benchmark in a temporary checkout. It was **not run here**: the environment could not resolve GitHub for the clone or obtain its dependencies. The pinned upstream CLI source was inspected to confirm the p=65 argument format. Review the upstream code and dependencies before running on an isolated internet-enabled research system. No upstream code is vendored; the script is not an integrated hybrid backend.

The earlier engineering estimates remain conditional: approximately 0.1–2 s for a two-family threshold system, 1–5 s as a research objective for a three-family system with an efficient reviewed hash-based variant, and potentially over a minute with costly conventional hash-based MPC. These are scenarios, not measured integrated latency or guarantees. Standard threshold SLH-DSA remains unbenchmarked locally.

## 4. Reproduce and extend

From this directory, with C++17 and OpenSSL 3.5+ development headers and a runtime supporting ML-DSA/SLH-DSA:

    g++ -std=c++17 -O3 -pthread examples/bitcoin_hybrid_signature_demo.cpp -o /tmp/hybrid-demo $(pkg-config --cflags --libs openssl)
    /tmp/hybrid-demo 11

Optional, separately, on an isolated internet-enabled machine with Go and make:

    sh examples/run_threshold_mldsa_upstream.sh

Next measure actual three-party sessions, key generation, online/offline bandwidth and latency, failure recovery, serialized witness bytes, and consensus verification. Evaluate separate threshold ML-DSA and hash-based backends before connecting them to the shared policy. No security or mainnet readiness claim follows from these tests.

## References

- [BIP-340](https://bips.dev/340/) and [RFC 9591 (FROST)](https://www.rfc-editor.org/rfc/rfc9591.html)
- [FIPS 204 (ML-DSA)](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205 (SLH-DSA)](https://csrc.nist.gov/pubs/fips/205/final)
- [Mithril — NIST MPTS 2026](https://csrc.nist.gov/Events/2026/mpts2026)
- [Threshold ML-DSA source, pinned upstream revision](https://github.com/Threshold-ML-DSA/Threshold-ML-DSA/tree/4b73be5fe54dd9e48f0339604e26cd9a60006523)
- [Quorus — USENIX Security 2026](https://www.usenix.org/conference/usenixsecurity26/presentation/bienstock)
- [Project Eleven — SPHINCS-like and SPHINCS-G benchmarks](https://research.projecteleven.com/articles/sphincs-g-benchmarks)
