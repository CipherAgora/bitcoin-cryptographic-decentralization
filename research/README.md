# Reproducible research arithmetic

Run from the repository root using Python 3.10 or newer (standard library only):

```sh
python3 research/model.py
python3 -m unittest discover -s research -p 'test_*.py'
```

The model illustrates witness serialization overhead using standardized ML-DSA-44 key/signature sizes, the distinction between expected trials and hypothetical cost, and an optimistic migration capacity calculation. No actual Bitcoin UTXO counts, market prices or hardware data are assumed. It does not generate transactions, validate signatures, model reorganizations, or implement mining. Future work must measure real workloads and independently review consensus changes.
