# v0.8 expansion scenario validation

[English](EXPANSION_VALIDATION.md) · [简体中文](EXPANSION_VALIDATION.zh-CN.md) · [繁體中文](EXPANSION_VALIDATION.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

Local deterministic run: Python 3, standard library. Command: python3 expansion_scenarios.py. Exact source SHA-256: f9f688a4227cf66f1f3aa9aec0e1937b6eaf0562e495675483429fc7f7e081d6.

| MWU | 10% PQ | 50% PQ | 100% PQ | 100% dual PQ | Max TB/year | Raw transfer at 10 / 100 / 1000 Mbps (s) |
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

```text
3000 tx, assumed 0.5/2/5 ms CPU per tx, 4 workers at 75% efficiency (s): 0.5 2.0 5.0
Probability of another block in 2/5/10/30 s (%): 0.333 0.83 1.653 4.877
13 deterministic scenario assertions passed
```

The test validates capacity arithmetic, integer transaction-mix boundaries, annual byte ceiling, ideal link model and assumed parallel service costs. It does not measure actual propagation, stale blocks, hardware, UTXO performance, consensus compatibility, fees or independent node affordability. No new signature code, PoW algorithm, firmware, silicon or network upgrade was implemented. See [assumptions and proposed tests](CAPACITY_EVOLUTION.md).
