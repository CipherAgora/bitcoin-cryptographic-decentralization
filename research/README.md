# Reproducible research arithmetic

Run from the repository root using Python 3.10 or newer (standard library only):

```sh
python3 research/model.py
python3 -m unittest discover -s research -p 'test_*.py'
```

The model illustrates witness serialization overhead using standardized ML-DSA-44 key/signature sizes, the distinction between expected trials and hypothetical cost, and an optimistic migration capacity calculation. No actual Bitcoin UTXO counts, market prices or hardware data are assumed. It does not generate transactions, validate signatures, model reorganizations, or implement mining. Future work must measure real workloads and independently review consensus changes.

## Lifecycle and monetary accounting experiment (v0.5)

```sh
python3 research/lifecycle.py
python3 -m unittest discover -s research -p 'test_*.py' -v
```

[lifecycle.py](lifecycle.py) exercises separate signature and PoW schedules A -> A+B -> A+B+C -> B+C, abstract authorization and value-preserving migration, temporary restriction versus conditional permanent lock, and issuance by block height. [test_lifecycle.py](test_lifecycle.py) contains eight new unit tests. All amounts and activation heights are hypothetical. In the example, 1,000 BTC of eligible outputs become 800 BTC eligible and 200 BTC permanently locked under the fixed assumed rules; 700 BTC migrated and 100 BTC retained an active alternative. An independent issuance example compares 144 and 72 accepted blocks at 3.125 BTC per block (450 and 225 BTC). Block counts are scenario inputs, not a mining-rate prediction. PoW retirement alone does not lock existing BTC.

The model has no real cryptographic verification, mining, chain selection, recovery protocol or consensus implementation. It does not infer market prices or actual lost BTC. Run only as a research exercise; do not use to protect real funds or activate consensus. The existing arithmetic scripts remain unchanged.

## Standalone C++ counterpart (v0.6)

See [C++17 build and test instructions](cpp/README.md), [model](cpp/lifecycle.hpp), and [test/demo program](cpp/lifecycle.cpp). The standalone model preserves the same illustrative lifecycle and monetary scenarios, adds bounds checks for amounts and heights, and passed nine test groups locally. It has no real cryptography or mining and is not Bitcoin Core integration. The Python experiments remain unchanged.
