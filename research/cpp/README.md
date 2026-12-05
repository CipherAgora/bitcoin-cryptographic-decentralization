# C++17 lifecycle and monetary accounting experiment (v0.6)

This standalone, standard-library-only model is the C++ counterpart of [the Python experiment](../lifecycle.py). It illustrates cryptographic decentralization: independent signature and mining namespaces, multiple active schemes, repeated admission and retirement, and explicit authorization and supply accounting. It is **not** a Bitcoin Core patch, cryptographic implementation, testnet node, or deployable consensus module. No real signature is checked and no actual mining is performed.

## Build and run

From the repository root with a C++17 compiler and CMake 3.16 or newer (single-configuration build, e.g. Unix Makefiles):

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

- [lifecycle.hpp](lifecycle.hpp): immutable, height-indexed algorithm schedules, separate namespaces, threshold policies, original-policy migration checks, output classification, bounded integer-satoshi accounting, and height-based subsidy arithmetic.
- [lifecycle.cpp](lifecycle.cpp): deterministic demo and nine test groups (eight corresponding to the Python lifecycle tests, plus invalid input and bounded arithmetic checks).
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

The C++ model additionally uses bounded signed 64-bit amounts and heights, rejects aggregate amounts beyond MAX_MONEY and guards shifts and height overflow. The Python version uses arbitrary-precision integers; the examples agree, but edge-case domains intentionally differ. No shared cross-language test runner is implemented.

## Validation and Bitcoin Core integration research

Locally compiled with GCC in Release mode; all nine test groups passed (one CTest target). Rebuilt with warnings treated as errors and UndefinedBehaviorSanitizer; the same nine test groups passed. These results cover only this standalone model, not Bitcoin Core or production security.

See the [engineering study](../../docs/engineering.md) for the pinned Bitcoin Core v30.0 source map and future integration gates. Before integration, specify actual signature encoding and verification, a consensus deployment mechanism and migration rules; for PoW separately specify proof commitment, difficulty, cumulative work and chain selection. Implement and independently review Bitcoin Core unit and functional tests on isolated regtest networks. Do not insert the toy ID checks into the real validation path.
