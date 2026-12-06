# C++17 lifecycle and monetary accounting experiment (v0.11)

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

The standalone C++17 lifecycle model uses only the standard library; the optional address experiment uses OpenSSL libcrypto. It illustrates cryptographic decentralization: independent signature and mining namespaces, multiple active schemes, repeated admission and retirement, and explicit authorization and supply accounting. It is **not** a Bitcoin Core patch, cryptographic implementation, testnet node, or deployable consensus module. No real signature is checked and no actual mining is performed.

## Build and run

From the repository root with a C++17 compiler, CMake 3.16 or newer and OpenSSL development headers (single-configuration build, e.g. Unix Makefiles):

```sh
cmake -S research/cpp -B build/lifecycle -DCMAKE_BUILD_TYPE=Release
cmake --build build/lifecycle
ctest --test-dir build/lifecycle --output-on-failure
./build/lifecycle/lifecycle --test
./build/lifecycle/lifecycle
```

Alternative without CMake (GCC or Clang):

```sh
c++ -std=c++17 -Wall -Wextra -Wpedantic research/cpp/lifecycle.cpp -o lifecycle
./lifecycle --test
./lifecycle
```

On multi-configuration generators, select Release with `cmake --build build/lifecycle --config Release` and `ctest --test-dir build/lifecycle -C Release`; the executable may be in a configuration-specific subdirectory.

## Files and experimental behavior

**Optional retirement.** The existing demo's A-to-B/C retirement is one deliberately restricted scenario, not a prescribed protocol lifecycle. The existing C++ `Algorithm` constructor also supports an absent retirement boundary (the default `std::nullopt`); A can remain active alongside later B/C without an expiry. Compare both branches in future interoperability research. No executable source or tests changed in v0.11; no new test run is claimed.

- [lifecycle.hpp](lifecycle.hpp): immutable, height-indexed algorithm schedules, separate namespaces, threshold policies, original-policy migration checks, output classification, bounded integer-satoshi accounting, and height-based subsidy arithmetic.
- [lifecycle.cpp](lifecycle.cpp): deterministic demo and nine test groups, including invalid input and bounded arithmetic checks.
- [CMakeLists.txt](CMakeLists.txt): executable and CTest registration.

Expected demo (hypothetical values, not actual block heights or network balances):

```text
Height 0 signatures: A | PoW IDs: A
Height 10 signatures: A B | PoW IDs: A B
Height 20 signatures: A B C | PoW IDs: A B C
Height 30 signatures: B C | PoW IDs: B C
Height 29: eligible=1000 BTC, restricted=0 BTC, permanently locked=0 BTC
Height 30: eligible=800 BTC, restricted=0 BTC, permanently locked=200 BTC
Conditional stock contraction: 20% (hypothetical, not a price prediction).
144 vs 72 accepted blocks: 450 vs 225 BTC issuance.
```

The model assumes pre-adopted fixed schedules and distinct toy outputs. An ID in the verified list represents a **hypothetical successful signature verification**, not cryptographic proof; never accept such a list as authorization for real funds. PoW ID eligibility is not a hash-target check. Only the toy policy determines whether an output is eligible, restricted or permanently locked. No actual UTXO set, fees, recovery mechanism, transactions, chainwork, difficulty adjustment, fork choice, activation signaling or reorganization simulation is present. Historical queries are not historical block validation. A PoW retirement by itself does not lock existing BTC, and accepted block counts are inputs, not a forecast. No subsidy or ownership change is proposed.

The C++ model uses bounded signed 64-bit amounts and heights, rejects aggregate amounts beyond MAX_MONEY and guards shifts and height overflow.

## Validation and Bitcoin Core integration research

Locally compiled with GCC in Release mode; all nine test groups passed (one CTest target). Rebuilt with warnings treated as errors and UndefinedBehaviorSanitizer; the same nine test groups passed. These results cover only this standalone model, not Bitcoin Core or production security.

See the [engineering study](../../docs/engineering.md) for the pinned Bitcoin Core v30.0 source map and future integration gates. Before integration, specify actual signature encoding and verification, a consensus deployment mechanism and migration rules; for PoW separately specify proof commitment, difficulty, cumulative work and chain selection. Implement and independently review Bitcoin Core unit and functional tests on isolated regtest networks. Do not insert the toy ID checks into the real validation path.

## Address experiment (v0.9)

[address.cpp](address.cpp) implements a fixed demo address format with HRP `bcdemo`, a toy format tag, Bech32m checksum, canonical padding and SHA-256 of a domain-separated length-delimited scheme/key fixture. This is not a real Bitcoin address encoder or verifier. A/B/C are opaque identifiers and key bytes are not actual public keys. The decoder accepts only the demo's lowercase fixed format. The lifecycle schedule gates address creation and separately checks supplied policy eligibility; an old address string remains syntactically valid after retirement.

```sh
./build/lifecycle/address_demo
./build/lifecycle/address_demo --test
```

The demo has six test groups (checksum and SHA-256 reference vectors, common format/different policies, activation/retirement, malformed encoding, key/scheme binding). All six passed alongside the nine lifecycle groups in local GCC 14.2.0 Release and warnings-as-errors/UBSan builds with OpenSSL 3.5.7. CTest has two targets. For lifecycle-only use, configure `cmake -S research/cpp -B build/lifecycle-only -DBUILD_ADDRESS_DEMO=OFF`; that configuration also passed locally. The address target links OpenSSL::Crypto, and does not introduce any additional scripting-language source.

**Never send funds to demo strings.** See [address architecture](../../docs/address-architecture.md) for design assumptions and remaining research.

## Algorithm-choice research (v0.11)

See [freedom of algorithm choice and rapid interoperability](../../docs/algorithm-choice.md). The current demo uses abstract active scheme identifiers and a common non-Bitcoin address format. The previous lifecycle and address test results are retained; this documentation release does not modify code or claim new test runs. Real wallet and miner interoperability, cryptographic verification and deployment remain research goals.
