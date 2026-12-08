# Unified and Extensible Bitcoin Address Architecture

**CipherAgora · v0.11 · Independent research sketch, not a BIP**

[English](address-architecture.md) · [简体中文](address-architecture.zh-CN.md) · [繁體中文](address-architecture.zh-TW.md) · [Main proposal](../README.md)

## 1. Different addresses, one common format

The aim is not identical addresses or changing the algorithm of an existing output without authorization. The aim is for independently selected signature families to produce different Bitcoin destinations using a common network prefix and encoding format. Users should not need a different visible prefix for every algorithm. This is an application of cryptographic decentralization to the wallet interface.

The existing native SegWit convention already uses the mainnet human-readable part `bc`, followed by `1`. Under BIP 173 and BIP 350, witness v0 uses Bech32, and v1 through v16 use Bech32m. The first data symbol encodes the witness version: `bc1q...` denotes v0, `bc1p...` denotes v1. These are version markers, not general signature-algorithm identifiers. BIP 141 recognizes a witness program of 2–40 bytes, with additional version-specific restrictions. Generic Bech32 strings have a 90-character maximum. Prefer studying the existing convention instead of inventing a new mainnet prefix. No witness version, opcode, HRP change or real address is assigned here.

## 2. Proposed separation of layers

| Layer | Role |
|---|---|
| Network / HRP | Distinguish networks |
| Format or witness version | Select the decoding and consensus output rules |
| Commitment | Bind a canonical authorization policy to the destination |
| Policy | Specify scheme IDs, parameter sets, key encoding and authorization conditions |
| Witness / verifier | Reveal the required policy and satisfy real signature checks under active consensus rules |

A candidate output type could use a 32-byte domain-separated commitment to a canonical, length-delimited policy. Different keys or scheme IDs normally produce different commitments under the hash's security assumptions. Use stable scheme identities, immutable parameter identifiers, explicit domain separation, and resource bounds. A short commitment avoids embedding kilobyte-sized post-quantum public keys directly in an address; the witness and validation costs still need engineering. Evaluate collision/preimage security, quantum margins and commitment-hash agility independently of signature and mining agility. SHA-256 in the toy experiment is not a permanent architectural requirement.

A common encoding can cover ECDSA, Schnorr, ML-DSA, SLH-DSA and future schemes only if the selected output type and verifiers are actually deployed. Those names are candidate families, not assigned slots. Compare a new witness-version policy envelope and script-only commitment approaches, including P2MR research. A reserved format is not secure before activation. In this study's proposed active policy envelope, unknown scheme IDs are rejected. This design requirement does not describe every existing Bitcoin upgrade hook: [BIP 342](https://github.com/bitcoin/bips/blob/master/bip-0342.mediawiki) reserves some unknown key types for future restrictions. Do not relax the proposed envelope's rejection merely to add a new scheme; determine the complete soft-fork/hard-fork compatibility of each extension.

## 3. Lifecycle and wallet safety

An additional scheme does not invalidate existing address formats or policies. Retaining an old scheme under the existing rules is a valid design choice; voluntary migration may proceed without consensus retirement. Warnings, wallet preferences, and consensus invalidity are distinct. A retired scheme affects policy eligibility only under an explicitly adopted rule, not the address prefix or checksum.

At address creation, wallets should select a supported and active scheme or policy, enforce canonical serialization and resource limits, and generate the correct network/version/checksum. At spending, nodes must verify the committed policy preimage and real signatures, bind transaction and policy context, and apply deterministic candidate-chain rules. Separate restrictions on creation, spending and permanent retirement. Existing commitments do not change when the scheme schedule changes. Migration requires a valid existing authorization or an explicitly adopted recovery path.

A checksum detects many accidental encoding errors; it does not authenticate a recipient or validate a hidden spending policy. An address containing only a commitment does not reveal its scheme. A sender cannot infer that a committed algorithm is active from the string alone. For capability or retirement checks, investigate descriptors, authenticated policy metadata, or an explicitly designed consensus-visible type distinction. Reject unsupported output types in wallets; do not silently substitute algorithms. Define relay, funding, receiving, watch-only, PSBT, hardware-wallet and old-node behavior, including reorgs and activation boundaries. A shared prefix must not conceal material safety warnings. Prefixes, policy commitments and mining algorithms are separate layers.

### Choice without fragmented wallet interfaces

The [algorithm-choice study](algorithm-choice.md) proposes a common user-facing address convention, with independent scheme selection and policy commitment underneath. Wallets can expose supported active choices, generate a new destination under the selected policy, and assist authorized migration. Merchants, exchanges, watch-only wallets and hardware signers should interoperate across approved output types through documented capabilities, descriptors and transaction formats. Do not infer hidden-policy eligibility from an address checksum. Uniform presentation does not imply address equality, unchanged addresses after migration, automatic activation, or compatibility with legacy wallets. Never silently downgrade a user's policy.

## 4. C++17 codec experiment

[Source](../research/cpp/address.cpp) · [Build and test](../research/cpp/README.md)

The standalone experiment uses a deliberately different HRP, `bcdemo`, one toy format tag, Bech32m checksum arithmetic, and a SHA-256 commitment to a domain-separated length-delimited single-scheme fixture (scheme ID and opaque key bytes). It uses the existing height-indexed lifecycle model to refuse creation for unknown, unactivated or retired scheme IDs. At a later height, old strings remain syntactically decodable; checking a supplied policy against the active schedule is a separate operation.

All three examples have the same prefix and 66-character length, but different values:

```text
A: bcdemo1phfzszrtn53qm9qp59dxfwrljmz2nngerawltr5klj7zzunjnmh9stsa9fj
B: bcdemo1pn7gjt449gzpunh62rkrq3st0rfanuu2tvgaq68f6p34n4q0j6n2q0353k4
C: bcdemo1pesxj0cdjfgpw00ujehanjuzht75nj6lzvrpue6w037cjn4aftkcq9ve6mv
```

**Never send funds to these strings.** They are not Bitcoin mainnet, testnet or regtest addresses. A/B/C are placeholders, the toy format tag is not an assigned witness version, key bytes are not verified public keys, and the code implements neither signatures nor transaction/script/UTXO validation. It does not implement a full generic Bech32 decoder (the demo accepts a fixed length, lowercase form and one HRP). It uses OpenSSL libcrypto for SHA-256; the original lifecycle target remains dependency-free.

Six new test groups cover a BIP 350 checksum vector, a SHA-256 vector, uniform format and distinct policy commitments, lifecycle boundaries, invalid encodings and key/scheme binding. GCC Release, warning-as-error plus UBSan, and the lifecycle-only build were tested locally. The original nine lifecycle test groups also pass. These results do not establish Bitcoin compatibility or cryptographic security.

## 5. Research acceptance gates

- Define canonical policy serialization, commitment security, witness limits and full transaction binding; independently audit real verifiers and test vectors.
- Compare activation models and old/new validity sets; review reserved slots, unknown-ID handling, downgrade resistance and historical validation.
- Specify how wallets verify active capabilities where the address hides the policy; test wrong-network, unsupported-format and malicious metadata cases.
- Demonstrate multiple schemes using one encoding and repeatable addition/retirement on isolated regtest networks, preserving ownership and issuance rules. No deployment or assigned version is proposed.

References: [BIP 141](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki), [BIP 173](https://github.com/bitcoin/bips/blob/master/bip-0173.mediawiki), [BIP 350](https://github.com/bitcoin/bips/blob/master/bip-0350.mediawiki), [cryptographic agility study](agility.md), [engineering study](engineering.md).
