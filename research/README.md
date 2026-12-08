# Reproducible research experiments (v0.11)

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

## Post-quantum costs and trust — 2026-12-08

[Banking, Bitcoin, Lightning and independent nodes](post-quantum-costs-and-trust/README.md) ([简体中文](post-quantum-costs-and-trust/README.zh-CN.md), [繁體中文](post-quantum-costs-and-trust/README.zh-TW.md)); [arithmetic model](post-quantum-costs-and-trust/cost_model.py) and [explicit scenario output](post-quantum-costs-and-trust/scenario.json). Distinguishes gross from net signature bytes, fixed-volume demand from block capacity, and hardware assumptions from benchmarks. Includes corrections to preliminary discussion; no node-cost multiplier or mainnet deployment is claimed.

## Capacity evolution and hardware research v0.8

- [Bitcoin must evolve: AI/PQ capacity thesis](post-quantum-scaling/CAPACITY_EVOLUTION.md) ([简体中文](post-quantum-scaling/CAPACITY_EVOLUTION.zh-CN.md), [繁體中文](post-quantum-scaling/CAPACITY_EVOLUTION.zh-TW.md)).
- [Seven miner and validator architectures](post-quantum-scaling/MINER_ARCHITECTURES.md), [executed model and validation](post-quantum-scaling/EXPANSION_VALIDATION.md). 13 local scenario assertions passed; no hardware or consensus benchmark.

## Signature, custody and scaling research v0.7

- [Next-generation mining and PQ scaling](post-quantum-scaling/README.md) ([简体中文](post-quantum-scaling/README.zh-CN.md), [繁體中文](post-quantum-scaling/README.zh-TW.md)); [locally tested capacity model](post-quantum-scaling/capacity.py).
- [Compact signatures](multi-algorithm-signatures/COMPACT_SIGNATURES.md) and [ordinary nonce security](multi-algorithm-signatures/NONCE_SECURITY.md).
- [Heterogeneous custody, stable keys and compatibility](multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.md). Optional risk-triggered refresh and rotation; no new signature implementation or consensus change.

## MPC security research v0.6

- [Long-term leakage resilience](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.md) ([简体中文](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.zh-CN.md), [繁體中文](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY.zh-TW.md))
- [Local refresh and durable journal validation](multi-algorithm-mpc/LONG_TERM_KEY_SECURITY_VALIDATION.md). Includes 30 successful real local post-refresh BIP-340 signatures, durable journal races and real three-family policy isolation tests (PQ full keys). Not full proactive or PQ MPC.

## Signature research v0.5

- [CAH2 agile algorithm registry and bounded verifier](CAH2_SPEC.md) ([简体中文](CAH2_SPEC.zh-CN.md), [繁體中文](CAH2_SPEC.zh-TW.md))
- [CAH2 local real-PQ validation](CAH2_VALIDATION.md) and [reproduction script](test_cah2.sh)
- Shared tested [Python](shared/cah2.py) / [C++](shared/cah2.hpp) core. CAH1 remains a separate historical profile.

## Signature research v0.4

Shared [CAH1 wire profile](HYBRID_WIRE.md) and [cross-language interoperability test](test_hybrid_wire.sh). Both signing architectures retain all-of verification; MPC topology does not change the on-chain format.

- [Ordinary multi-algorithm signatures](multi-algorithm-signatures/README.md)
- [Multi-algorithm MPC](multi-algorithm-mpc/README.md)
- [Historical combined study](cyclic-hybrid-signatures/README.md)

The repository's executable research implementation is C++17, with a standard-library-only lifecycle target and an optional address target using OpenSSL libcrypto. See the [C++ build and test instructions](cpp/README.md), [lifecycle model](cpp/lifecycle.hpp), and [test/demo program](cpp/lifecycle.cpp).

From the repository root (CMake 3.16+, a C++17 compiler and OpenSSL development headers for the default address target):

```sh
cmake -S research/cpp -B build/lifecycle -DCMAKE_BUILD_TYPE=Release
cmake --build build/lifecycle
ctest --test-dir build/lifecycle --output-on-failure
./build/lifecycle/lifecycle
```

The model illustrates independently scheduled signature and proof-of-work algorithms, threshold-policy eligibility, authorized migration, conditional permanent locks, and height-based monetary accounting. Nine test groups cover lifecycle transitions and bounded integer arithmetic. A/B/C are hypothetical algorithm identifiers; no actual signatures, mining, fork choice or Bitcoin Core consensus are implemented.

## Unified address format experiment

**Optional retirement.** The existing demo's A-to-B/C retirement is one deliberately restricted scenario, not a prescribed protocol lifecycle. The existing C++ `Algorithm` constructor also supports an absent retirement boundary (the default `std::nullopt`); A can remain active alongside later B/C without an expiry. Compare both branches in future interoperability research. No executable source or tests changed in v0.11; no new test run is claimed.

The [algorithm-choice research](../docs/algorithm-choice.md) defines future interoperability and rapid-switching acceptance exercises. The current C++ implementation is unchanged in v0.11; actual wallet interoperability, cryptographic verification and mining transitions are not implemented.

See [address.cpp](cpp/address.cpp), [build instructions](cpp/README.md) and the [address architecture study](../docs/address-architecture.md). Run `./build/lifecycle/address_demo` for three distinct example strings sharing the `bcdemo1p` prefix. Never fund these strings; they are not Bitcoin addresses. Run `./build/lifecycle/address_demo --test` for the six address test groups. CTest runs both the original lifecycle and new address targets. Configure with `-DBUILD_ADDRESS_DEMO=OFF` to build only the standard-library lifecycle target without OpenSSL.

## Illustrative research calculations

The earlier analytical examples remain as documentation, not executable tests in the current implementation:

- ML-DSA-44 public key and signature sizes: 1,312 and 2,420 bytes. Their sum is 3,732 bytes; a two-item witness vector adds one byte for the item count and two three-byte CompactSize length prefixes, for 3,739 bytes. This excludes transaction overhead and other witness data.
- Under the independent uniform 256-bit hash assumption, an inclusive target T implies an expected 2^256 / (T + 1) trials. At T = 2^246 - 1, the expectation is 1,024 trials. Different hypothetical per-trial costs of 0.001 and 0.1 units imply expected marginal costs of 1.024 and 102.4 units, not comparable network attack costs.
- In a simplified migration example, allocating 2,000,000 weight units per block with 1,000 weight units per output allows at most 2,000 such outputs per block. Migrating 1,000,000 outputs requires at least 500 blocks under these assumptions. This is an optimistic bound, not a measured network capacity.

These figures are illustrative, not a security proof, actual UTXO count, hardware benchmark, price prediction or final consensus specification. See the [engineering study](../docs/engineering.md).
