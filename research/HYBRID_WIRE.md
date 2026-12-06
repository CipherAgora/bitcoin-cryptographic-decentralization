# CAH1: shared hybrid authorization research wire profile (v0.4)

[English](HYBRID_WIRE.md) · [简体中文](HYBRID_WIRE.zh-CN.md) · [繁體中文](HYBRID_WIRE.zh-TW.md)

**Language policy:** English is the authoritative edition. The Chinese editions are companion translations; exact technical identifiers and original test output are preserved.

**Research-only format; not a BIP, consensus witness program, security proof or production wallet.** Independent signatures and threshold-generated signatures must have the same on-chain authorization semantics. No MPC flag is committed: custody topology is not a cryptographic algorithm, and public verification cannot prove how a key was controlled.

## Compact canonical format

All bytes are literal; all framing integers below are unsigned big-endian. Fixed policy P:

| Field | Bytes |
| --- | ---: |
| Magic/version ASCII CAH1 | 4 |
| Mode: 0 parallel, 1 cascade | 1 |
| Profile: 0 ML-DSA-65 + SLH-SHA2-128f; 1 ML-DSA-65 + SLH-SHA2-128s | 1 |
| BIP-340 x-only public key | 32 |
| ML-DSA-65 raw public key | 1952 |
| SLH-DSA raw public key | 32 |

Policy length = 2,022 bytes. C = SHA-256(P), independently obtained from the spent output in a future Bitcoin integration. Local OpenSSL interfaces use exact DER SPKI encoding; the wire uses raw keys and reconstructs the algorithm-specific OID and exact parameter-free DER prefix. The demo registry accepts precisely these two profiles, not arbitrary algorithm IDs; future consensus-approved profiles need new assigned identifiers and review. No dynamic algorithm substitution or optional component is allowed.

Witness W = P || Schnorr64 || ML-DSA3309 || SLH-DSA17088 (profile 0) or SLH-DSA7856 (profile 1). Exactly 22,483 or 13,251 bytes respectively; no trailing fields, duplicate slots or variable-length interpretation. A verifier rejects wrong version/profile/mode, wrong exact size, unknown algorithms, wrong key encoding or commitment, and any invalid required signature. Read untrusted inputs with explicit bounds (1 MiB demo transaction context; 22,483 witness bytes), preflight lengths before expensive verification. The actual UTXO policy commitment is external, never derived from the spender's witness and accepted as authority.

## Fixed-size transcript

E(fields) = concatenate [u32be(length(field)) || field] for each field. M is the independently constructed transaction authorization context; the demo uses synthetic bytes only. The real Bitcoin context must bind network, prevouts, amounts, scripts, input index, destinations, version, sequence and locktime without signing the witness itself.

D0 = SHA-512(E("CAH1/context", P, M)).
For slot i=0,1,2, Mi = E("CAH1/component", one-byte i, Di) (91 bytes).
For parallel, Di = D0 throughout. For cascade, D(i+1) = SHA-512(E("CAH1/step", Di, one-byte i, Si)). Do not execute the unused last step.
Sign Mi with the required family: BIP-340 uses the existing tagged SHA-256 "BTC-hybrid-demo/BIP340" over Mi; ML-DSA and SLH-DSA use their pure standard signing API over Mi. This is application-level transcript hashing, NOT the standardized HashML-DSA/HashSLH-DSA prehash API. Every algorithm signs once per authorization.

The fixed-length transcript avoids copying or passing an ever-growing message to later signers; it does not compress signature bytes. SHA-512 becomes an explicit shared binding assumption; SHA-256 remains a shared policy-commitment dependency and BIP-340 uses its own hashing. Do not sum security bits or claim the profile inherits all component categories; assess quantum collision/second-preimage threat models and key generation, policy commitment, implementation, shared dependencies and downgrade paths independently. Changing any committed policy requires valid migration, not silent replacement. Parallel is the simple baseline. Cascade binds earlier signature bytes; it is not proven stronger for fresh-context authorization.

## Known-answer vector (structural only)

Mode=1, profile=1, x-only generator key, 1952 zero bytes and 32 zero bytes for dummy PQ keys; M=ASCII wire-kat. Dummy keys/signatures are for serialization/hash checks, not valid cryptographic authorization.

- P length 2022; commitment: 53e5745c68f8ba32434b102fc1efd2f2c54b7af318039b2a8e22ba74271c6feb
- D0: ae786159c9a69693dd4f6a349a66876bc50e7d2244d9861afabbb041451eb3fc00731e3a69e4f981732f423eb26310e4d17b18afafafc2e430d644884521a826
- M0 length 91.
- D1 with S0=64 zero bytes: 19a5588dae15bb03bf843b1364bcb04afebe231a11b9cd0e83ea381b4c372e7afcedf16ee1bfac02d0054a89fde00caa4f8690a41707a118bbb8eec34c8b710d
- Profile 1 W length 13251.

Independent local Python/OpenSSL 3.5.5 checks confirmed these digest values and generated real ML-DSA-65/SLH-DSA-128f/128s signatures of 3309/17088/7856 bytes, verified under their real DER keys. This is a focused primitive/format check, not execution of the four revised repository demos. A separately reconstructed Python/C++ harness also generated and cross-verified 12 real CAH1 fixtures (six per language, both SLH variants and ordinary parallel/cascade/partial-threshold parallel). Both implementations verified all three threshold signer pairs and rejected one signer. Cross-language verifiers rejected truncated/extra witness bytes, mode/header mutation, changed context and incorrect commitment. See [local independent validation record](CAH1_VALIDATION.md). Each repository demo embeds the vector and a public fixture export/import interface.

## Bitcoin costs (illustrative, not deployed)

| Profile | Signatures | Policy opening | Full CAH1 bytes | Approximate witness-only vbytes if 1 weight unit/byte |
| --- | ---: | ---: | ---: | ---: |
| Fast | 20461 | 2022 | 22483 | 5621 |
| Small | 11229 | 2022 | 13251 | 3313 |

Full-format bytes fall by about 41.1% using the small profile; both hash signatures are category 1 parameter sets with different performance tradeoffs, not identical operational security margins. Signature bytes fall by 45.1%. These counts omit actual Bitcoin transaction, witness framing, script/commitment overhead, other inputs and consensus cost. At 10 sat/vB the witness-only illustration is about 56,210 vs 33,130 sat, not an actual fee quote. A native witness format requires consensus activation, deterministic resource accounting, invalid-input cost bounds, and treatment of the existing 520-byte stack element limit; do not use unknown-key/OP_SUCCESS or weaker key-path bypasses. Evaluate repeated pubkey openings, UTXO policy commitments, realistic block throughput and mempool CPU/memory DoS before activation. Do not reduce required algorithms merely to save bytes. Compact cross-family proof aggregation remains open and adds its own soundness assumptions.

## Interoperability test plan

From the research directory run sh test_hybrid_wire.sh (Python 3.9+, C++17, OpenSSL 3.5+ including headers and PQ providers). It builds both C++ demos, generates public fixtures from both Python and C++ implementations (including partial-threshold Schnorr), and asks both language verifiers to accept every valid fixture and reject a changed context, wrong commitment and malformed witness. No keys exported. MPC/ordinary verifier share CAH1 semantics; cascade and parallel policy commitments differ. The script is provided for reproduction; complete repository execution is not asserted here.

## MPC-specific optimization

Cache public verification shares and interpolation weights for fixed 2-of-3 signer subsets at setup; no secret-key reconstruction, no reused signing nonce or pre-signed transaction. Recompute per-session nonce commitments, binding factors, aggregate challenge, partial checks and final signature. In a distributed protocol public shares must be independently authenticated (VSS/DKG); fixed-subset weights are public. Parallel family sessions reduce dependency latency; do not conflate same-process timing with WAN MPC. Real implementations require authenticated independently approved transaction/session binding, malicious security, persistent one-use nonce state, abort/rollback handling, refresh, backup, transport and separately reviewed PQ threshold backends. Offline preprocessing must be measured together with memory, traffic, expiry and anti-reuse; it is not free. SLH-DSA standard threshold backend and integrated ML-DSA threshold backend remain unimplemented. An ordinary BIP-340 signature alone is not a PQ hybrid witness.
