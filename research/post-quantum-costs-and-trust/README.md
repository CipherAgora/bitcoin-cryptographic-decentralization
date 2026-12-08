# Post-Quantum Costs and Trust: Banking, Bitcoin, Lightning and Independent Nodes

[English](README.md) · [简体中文](README.zh-CN.md) · [繁體中文](README.zh-TW.md) · [Research index](../README.md)

**Author:** CipherAgora  
**Date:** 2026-12-08  
**Status:** Independent research synthesis. English is authoritative; the Chinese editions follow the same sections. This is an analysis of architectures and explicit scenarios, not a deployed Bitcoin upgrade, a bank implementation audit, or a hardware benchmark.

> Bitcoin should outlive any individual cryptographic algorithm.

## 1. Findings and scope

This study consolidates a discussion of banking authentication, post-quantum transport, Bitcoin signatures, Lightning, node incentives, hardware costs and monetary continuity. It corrects preliminary estimates rather than treating every conversational statement as established evidence.

The principal findings are:

1. With the same signature scheme, parameter set and number of signatures, a bank and a Bitcoin transaction incur the same raw signature bytes. A bank does not receive a smaller ML-DSA signature simply because it is centralized.
2. Transport protection, login authentication and authorization of a particular payment are separate operations. A TLS handshake cannot be compared directly with a publicly verifiable transaction signature as if they provided the same service.
3. Banks can use several authorization architectures. If a bank signs every payment, TLS connection reuse does not eliminate those signatures. If it uses shared-secret or server-managed approval instead, the trust model differs.
4. Bitcoin's distinctive constraints are public validation, bounded block capacity, propagation, ownership continuity and independent operation. Lightning localizes much payment processing but still needs secure channel state and on-chain exit.
5. Larger signatures do not imply proportionally slower verification or proportionally higher hardware cost. Neither a universal 1.5-times node-cost estimate nor a claim of unchanged future cost is established here.
6. Security is necessary. Safe migration, coordinated rule adoption and affordable independent verification are also required to preserve Bitcoin's monetary principles. Higher operating cost does not mechanically increase BTC's value.

**Evidence labels used below:** *standard fact* means a cited protocol or algorithm property; *scenario* means chosen numerical assumptions; *research judgment* means an inference or design objective. Counts, prices and performance measurements require a dated dataset or reproducible benchmark. None is invented here.

## 2. Compare equivalent operations and trust models

| Operation | Bank app and bank infrastructure | Self-custodial Bitcoin system |
|---|---|---|
| Query a balance | Read an authenticated account service | Read a local node or wallet service; no on-chain payment is required |
| Protect a connection | TLS or another authenticated secure channel | Wallet-service transport and peer transport are separate from transaction validity |
| Establish account/device access | Password, OTP, passkey, device key, session or a combination | Wallet unlock protects local keys; the chain does not use a bank-style login session |
| Authorize a payment | Bank checks authorization and updates its ledger | A spend satisfies the previous output's consensus-defined conditions |
| Verify the result | Bank and relevant payment institutions | Each validating node checks the applicable consensus rules |
| Keep evidence | Transaction records, authorization evidence, logs, reconciliation and replicas | Block data, chain state and indexes; archival retention is optional for a validating node |

There is no universal bank-record size. A bank may retain more business, fraud and audit information per payment than a Bitcoin transaction contains. Conversely, a public ledger can cause the same authorization data to be received and checked by many independent operators. Equal user and payment counts alone do not make the services equivalent: include transaction structure, retention, replication, availability, finality, identity duties and the trust placed in intermediaries. [1–4]

A Bitcoin transaction is not necessarily one payment or one signature. It can spend multiple inputs and batch many outputs; coinbase transactions have a different authorization structure. A wallet balance query should never be counted as a chain transaction. [3]

## 3. How a bank authenticates and authorizes a transfer

### 3.1 Three separate security layers

**Transport:** establish an authenticated encrypted channel, verify the server identity and protect records against interception or modification. **Login/device access:** validate credentials and session state. **Transaction authorization:** confirm approval of the specific operation and execute exactly that approved operation. Successful login alone does not establish approval of every subsequent payment. [1–2]

A defensible transfer flow binds the source account and authority, recipient, amount, currency, unique transaction/challenge identifier, expiry and relevant context. The server verifies the selected signature, MAC or one-time approval; checks freshness and replay state; enforces account permissions and business controls; and atomically executes or rejects the operation. Serialization must be unambiguous. A changed recipient or amount must invalidate or restart the approval. An unkeyed hash alone does not authenticate a transaction: an attacker able to replace both data and hash can recompute it. [2]

TLS protects between its endpoints. It cannot correct malicious changes made before encryption on a compromised phone, or after decryption inside a compromised backend. Gateway termination, internal services, trusted confirmation, endpoint security and stored records need their own controls. A valid device signature proves use of the signing capability; it does not, by itself, prove that an uncompromised human saw and approved the intended screen. [1–2,5]

### 3.2 What is stored, and how many bytes?

The following are **raw components or explicitly chosen examples**, not total database-row or network-message sizes. Indexes, identifiers, timestamps, encryption envelopes, replication, logs and retention add overhead.

| Mechanism | Phone/authenticator | Bank side | Per-use material and size boundary |
|---|---|---|---|
| Password or payment PIN | User input; persistent saving is not inherent | Salted password-verification record and parameters | Example: a 16 B salt plus 32 B hash is 48 B of raw components, not a universal bank format |
| SMS OTP | Received short-lived code | Challenge association, expiry, attempt limits, used state and protected validation material | A six-digit code is six ASCII bytes when so encoded; the complete delivery, authorization and audit record is larger |
| TOTP/HOTP | Shared secret | Corresponding protected shared secret and replay/counter state | An illustrative HMAC-SHA-1 seed is 20 B; six/eight displayed digits are not a digital signature |
| Session token | Access/refresh credential in protected storage where appropriate | Session or token-validation state, revocation and account context | An opaque 32 B random token is one design example; actual tokens may be much larger |
| P-256 passkey/device signature | Private credential, often under authenticator controls | Registered public key, credential ID and policy/metadata | Raw private scalar 32 B; SEC1 public point 33 B compressed or 65 B uncompressed; ECDSA is 64 B as fixed-width `(r,s)` or variable-length DER, commonly 70–72 B |
| Hypothetical ML-DSA-65 device signature | 4,032 B expanded secret key, or a 32 B generation seed where the implementation permits regeneration | 1,952 B raw public key plus credential metadata | 3,309 B per signature, excluding signed context and packaging |

Password hashing working memory is not per-user disk storage. Short OTPs need online rate limiting and secure enrollment; their small size is not evidence of equivalent phishing resistance or publicly verifiable authorization. TOTP is based on a shared secret, not a public/private key pair. [6–8]

WebAuthn registration supplies the relying party with a credential public key. Authentication normally returns a credential identifier, `authenticatorData`, `clientDataJSON`, a signature and possibly a user handle; it need not resend that public key. The fixed authenticator-data portion is 37 B before extensions. Its signed message includes authenticator data and a hash of client data. COSE key encoding and credential metadata make a real record larger than the raw elliptic-curve point. A login assertion is not automatically a signature over transfer details; that binding must be designed and verified by the application. [5]

Phones may store device keys, session credentials or shared secrets, not necessarily the account password. Biometric approval commonly gates local credential use. Device-bound and synchronized passkeys have different custody properties. Hardware-backed support must be checked against the algorithm, API, OS and device. Current Apple CryptoKit documentation includes post-quantum Secure Enclave interfaces, so the earlier blanket claim that Secure Enclave only supports P-256 is not a reliable current statement; it also does not follow that every existing phone supports every PQ interface. [9–10]

## 4. Post-quantum TLS is not a substitute for a Bitcoin signature

TLS is a protocol, not one encryption algorithm. Its key establishment, peer authentication and record protection have separate security requirements. ML-KEM establishes a shared secret; an AEAD such as AES-GCM protects subsequent records; handshake signatures authenticate peers where that authentication mode is used. Upgrading a KEM does not automatically upgrade a certificate chain or application credential. Hybrid key agreement can protect recorded traffic against future decryption while traditional certificate authentication can remain vulnerable to future active impersonation. [1,11–12]

For X25519MLKEM768, the key-share payload accounting is:

| Payload | Bytes |
|---|---:|
| Client: ML-KEM-768 encapsulation key plus X25519 share | 1,184 + 32 = 1,216 |
| Server: ML-KEM-768 ciphertext plus X25519 share | 1,088 + 32 = 1,120 |
| Combined key-share payload | 2,336 |
| Increase over two 32 B X25519 shares alone | 2,272 |

These are not full handshake sizes: certificates, signatures, framing, other messages and retransmissions remain. The RFCs checked for this dated note are TLS 1.3 RFC 9846 and hybrid key agreement RFC 10024. Their existence does not establish that a particular bank has deployed them. [1,12]

With `H` applicable handshakes and `Q` requests, this partial incremental payload averages `2,272 × H / Q` bytes per request. One thousand requests on one connection would average 2.272 B; one request per connection would not. A bank's entire annual transaction volume cannot be assigned to one shared connection. Session resumption and key-update policies need explicit treatment.

AES-GCM's usual 16 B tag is per protected record, not the full security cost of one bank transfer and not a public signature. Records and application transactions do not map one-to-one. An independent transaction signature remains a separate cost. A MAC cannot simply replace Bitcoin authorization: a verifier given the shared secret can also generate authenticators. A KEM or encrypted P2P connection does not provide the public, non-forgeable spending proof required by the relevant output policy. Bitcoin's BIP324 peer encryption also does not make the eventual ledger private. [1,4,11,13]

## 5. Signature sizes, public keys and exposure

### 5.1 Raw size comparison

| Scheme | Public key | Expanded private key | Signature |
|---|---:|---:|---:|
| BIP340 Schnorr/secp256k1 | 32 B | 32 B scalar | 64 B |
| ML-DSA-44 | 1,312 B | 2,560 B | 2,420 B |
| ML-DSA-65 | 1,952 B | 4,032 B | 3,309 B |
| ML-DSA-87 | 2,592 B | 4,896 B | 4,627 B |
| SLH-DSA-SHA2-128s / SHAKE-128s | 32 B | 64 B | 7,856 B |

These are algorithm encodings, not transaction sizes or a comparison of identical classical/quantum security levels. A Bitcoin signature may include an additional sighash selector. A 32 B ML-DSA generation seed is not the expanded private key or complete secure-storage object. Standard SLH-DSA signatures are larger than the ML-DSA examples here; their rationale includes diversity of security assumptions, not a presumption of smaller signatures. [14–16]

Replacing one 64 B signature with one ML-DSA-65 signature produces a **3,245 B increase**, with a signature-size ratio of **51.703125**. It does not imply that transaction size, verification time, device price or energy increase by that ratio. Public keys, script data, framing, input count and authorization policy must also be counted. A hypothetical spend revealing one ML-DSA-65 public key and signature carries **5,261 B** for those two objects alone. A bank may look up a previously registered public key; a blockchain must make the necessary verification data available under its chosen design. [14–15]

### 5.2 When Bitcoin public keys become public

| Output type | At output creation | When spent |
|---|---|---|
| P2PK | Full public key | Signature supplied |
| P2PKH | Public-key hash | Public key and signature supplied |
| P2WPKH | 20 B public-key hash | Public key and signature supplied in witness |
| P2TR | 32 B output public key | Key-path signature or script-path evidence, depending on the spend |

For a public-key-hash spend, a node checks both that the revealed key hashes to the committed value and that authorization is valid. Exposure starts when a spending transaction is disclosed or broadcast, not only after confirmation. Once recorded on-chain it remains publicly available in history. Address/key reuse can expose other outputs under the same key. Not every `bc1q` address is P2WPKH; that prefix also covers P2WSH. Hiding a key behind a hash does not make the complete spending protocol post-quantum secure. [3–4,17]

### 5.3 Bank public keys and signatures

A signature generally does not serialize its public key, and a bank can use a registered credential ID to retrieve it. That is a bandwidth optimization, not an assumption that the key is secret. Public-key schemes are intended to withstand an adversary who knows the public key.

There is a particularly important qualification for **ECDSA**: given a signature and the known message/digest, one can recover a small set of candidate public keys using SEC1 section 4.1.6. This is not recovery of the private key and is not a classical break. It does mean that withholding a separate public-key field does not reliably conceal an ECDSA public key from someone who obtains a signed transcript. Do not generalize this recovery property to every signature scheme. [18]

Encrypted bank channels and restricted databases can reduce passive collection, but database leaks, disclosed transcripts or other exposure still matter. Signatures are not ciphertext to be “decrypted.” Normal disclosure should not reveal the private key; nonce failures or implementation flaws can, and sufficiently capable future cryptanalysis is a separate threat. Non-public storage cannot substitute for suitable PQ authentication. [14,18]

## 6. A fair cost model for banks and Bitcoin

Separate **one-time migration work**, **endpoint operations**, **per-copy storage**, **system-wide replication**, **verification**, **transport** and **user fees**. A large bank's certificate, HSM, device, legacy-system and audit migration can be expensive; this note does not establish a smaller total institutional project budget than Bitcoin's.

Let `N` be transactions; `q_b` and `q_c` the mean signatures per bank/chain transaction; `S` signature bytes; `R` retained bank copies; `A` archival chain copies; and `V_b`, `V_c` effective verification multiplicity per signature. A deliberately limited model is:

```text
Bank retained signature bytes     = N × q_b × S × R
Chain archival signature bytes   = N × q_c × S × A
Bank signature verification work = N × q_b × V_b × time_per_verification
Chain signature verification work= N × q_c × V_c × time_per_verification
```

These formulas exclude non-signature records, indexes, compression, archives with different retention, cached verification results, reorgs, protocol redundancy and business checks. A bank backup need not independently re-verify every signature; a validating node need not redo a cached verification every time it sees the same transaction. Initial-sync optimization and configuration also matter. Do not assume one universal bank verification or identify all reachable nodes with permanent archival copies.

For one billion transactions with exactly one ML-DSA-65 signature each, **both systems produce 3.309 TB of raw signatures per complete copy**, or **3.245 TB more than the illustrative 64 B baseline**. A bank requiring no per-transfer public-key signature has a different authorization design, not a magically compressed equivalent signature.

Bitcoin may face a stronger public replication and block-space constraint. This does not establish that its total business-record storage exceeds the entire banking sector's, that every wallet sends to every node directly, or that each user's fee reimburses all nodes. User fees reflect service pricing or block-space demand, not a direct sum of every operator's hardware bill. [2–4,19]

## 7. Recomputed annual scenario and the capacity constraint

### 7.1 Gross bytes versus additional bytes

**Scenario only:** `N = 153,700,000` transactions, one signature each, `A = 22,400` complete retained copies. These are inherited discussion inputs, **not a newly verified annual transaction statistic or node census**. The period is labeled one year only to express the assumed load.

| Quantity | One complete copy |
|---|---:|
| 64 B baseline signatures | 9.8368 GB |
| 3,309 B ML-DSA-65 signatures | 508.5933 GB |
| Net increase after replacing baseline signatures | **498.7565 GB** |

| Replicated quantity at assumed A = 22,400 | Decimal TB | Decimal PB |
|---|---:|---:|
| PQ signatures in all assumed copies | 11,392.48992 | 11.39248992 |
| Net signature increase in all assumed copies | 11,172.14560 | 11.17214560 |

This is aggregate arithmetic, not a machine's disk requirement or observed network cost. `1 PB = 1,000 TB`; **11.39 PB = 11,390 TB ≈ 10,359.14 TiB**. PB and PiB must not be mixed. Public keys and other data would add to this signature-only model.

### 7.2 Fixed volume is incompatible with an unchanged weight budget

BIP141 defines `weight = 3 × base_bytes + total_bytes`, with a 4,000,000 WU block limit. Therefore full serialized block bytes are below 4,000,000 per block, and witness discounts do not remove actual bytes. At the target ten-minute cadence over 365 days:

```text
expected target-cadence blocks = 144 × 365 = 52,560
loose annual raw-block envelope = 4,000,000 × 52,560 = 210.24 GB
signature-only ceiling per block = floor(4,000,000 / 3,309) = 1,208
signature-only ceiling at that cadence = 63,492,480 signatures/year
```

The last two lines hypothetically charge these signatures at one WU per byte and ignore **all other data**, so real capacity would be lower. Existing script rules do not gain ML-DSA support by replacing bytes. This annual envelope is not an absolute calendar-year limit: actual block counts vary. It excludes database overhead, undo data, mempool traffic, duplicate relay, stale blocks and re-downloads. [4]

Consequently, **508.5933 GB of signatures alone cannot fit into the assumed 210.24 GB raw-block envelope**. The fixed-volume example is a counterfactual capacity-demand model, not a forecast compatible with an unchanged 4 MWU rule and target block cadence. A model must specify lower throughput, another encoding/authorization approach, layering, or an adopted capacity change. Cheaper disks do not automatically change consensus limits.

Reproduce the arithmetic with [cost_model.py](cost_model.py); [scenario.json](scenario.json) records its default scenario. It performs no cryptography and measures no CPU, storage price or node runtime.

## 8. Lightning localizes work without eliminating it

Lightning is a payment-channel network built on Bitcoin. Its protocol does not require one global central operator. A self-custodial channel and a custodial Lightning account have different trust properties; using an LSP does not by itself prove that funds are custodial. Routing or liquidity can concentrate even when the protocol permits independent operators. Alternative routes require usable channels and liquidity, not merely additional node names. [20–21]

Payments update the channels on the selected route, rather than requiring every unrelated Bitcoin node to process every payment. Commitment updates can batch changes, and HTLC-related signatures complicate a one-payment/one-signature model. Participants retain channel state, revocation-related material and recovery data; they need not each retain all global payments. Funding, cooperative settlement, unilateral closes and dispute handling still depend on chain capacity. [20–21]

PQ migration therefore covers channel authorization, key derivation, revocation design, transport and enforceable exit. Larger local messages may be easier to absorb than globally replicated witnesses, but liquidity, monitoring, route availability and simultaneous exits remain constraints. Simply changing the base-chain signature does not automatically make existing channels PQ-safe. This is an engineering inference from the protocol dependencies, not a completed Lightning upgrade. [20–21]

## 9. Nodes, mining, income and meaningful decentralization

| Role | Function | Direct protocol compensation |
|---|---|---|
| Non-mining full validator | Applies consensus rules and maintains its accepted chain state | No automatic reward for validation |
| Pruned full validator | Validates while discarding eligible old block files | No automatic reward for pruning or validation |
| Archival full validator | Validates and retains historical block data | No automatic archive reward; separate services may earn income |
| Pool/template operator or solo mining infrastructure | Validates, builds candidate blocks and organizes work | Mining economics and pool arrangements |
| ASIC/hash-rate contributor | Performs assigned proof-of-work search | Pool payouts or successful solo block rewards |
| Lightning routing service | Forwards conditional payments with liquidity | May charge routing fees; profitability is not guaranteed |

Mining and validation can coexist in one organization, but one ASIC is not one independent full node. A pool participant need not construct its own block template. A non-mining validator is more than a backup: it checks authorization, unspent inputs, double-spend rules, amounts, scripts, proof of work, block limits and permitted coin creation. It protects the operator and applications using that node from accepting invalid data. [3,19,22]

This is **not one-node-one-vote**. A single node does not veto the whole network, force miners to include a transaction or prevent every valid-chain reorganization. Running thousands of unused instances does not multiply economic influence by the same factor. Conversely, an independently used personal or merchant node can have practical value without a block reward. Continuous availability improves relay service; a user can instead synchronize before relying on a periodically operated node. Lightning monitoring has additional requirements. [19–22]

Public endpoint crawls, independent operators, economic users, archival copies, template producers and mining-pool labels are different quantities. NAT, outbound-only operation, Tor, changing addresses and multiple nodes per operator prevent simple conversion. A hosting ASN identifies infrastructure, not necessarily ownership. This study therefore withdraws the prior precise “effective node” estimates, institutional ownership claims and pool-count-as-node-count claims. It does not assert that personal nodes have become negligible. A proper census needs a dated method and explicit limits. [23]

Pruning reduces long-term raw-block retention, not the validation responsibility or all synchronization traffic. Chain-state growth, indexes and operating requirements still exist. Statements that every implementation always rechecks every historical signature need qualification because synchronization optimizations such as `assumevalid` affect the path taken; operators can choose stronger historical rechecking settings. [22,24]

## 10. Hardware, execution time and long-run affordability

No defensible universal post-quantum node-cost multiplier follows from the signature table. Define the algorithm and policy, deployment fraction, transaction structure, throughput, block rules, historical-sync method, retention, redundancy, target hardware and service requirements first. Benchmark signing and verification separately, and distinguish a local cryptographic operation from TLS network latency and chain confirmation time.

The earlier conversational **1.5-times hardware estimate, precise dollar budgets and general 7% verification increase are not validated findings**. Even the earlier pruned-node midpoint division was about 1.30, not 1.50; that arithmetic does not make the underlying budgets reliable. This publication does not use them as forecasts.

A useful total-cost decomposition is:

```text
annual node cost = hardware amortization + storage expansion/replacement
                 + electricity + incremental connectivity + operations
electricity/year = average watts / 1,000 × 8,760 × price_per_kWh
resource cost over time = required resource quantity × unit resource price
```

**Scenario, not a quote:** a 20 W average load at USD 0.15/kWh costs USD 26.28/year in electricity. A hypothetical 0.4987565 TB storage increment at an assumed USD 50/TB corresponds to USD 24.94 of raw capacity, before whole-drive purchases, redundancy, indexes, wear and other costs. The latter uses the counterfactual fixed-volume scenario in section 7 and is not a forecast under unchanged block limits.

Ignoring short-term AI-related price pressure does not specify the long-run rates. Better hardware, software and connectivity may offset increased demand, especially for pruned personal validators, but demand, bandwidth availability, propagation latency, energy, device replacement and operational labor need separate treatment. If one resource doubles while its unit price halves, its cost is unchanged; that conditional arithmetic is not evidence that all relevant resources will follow those trajectories.

The sensible research objective is affordable independent verification on representative hardware. Mining revenue does not directly fund every personal node. Existing SHA-256d ASIC performance is not a measure of ML-DSA verification performance; a signature upgrade does not inherently require changing proof of work. [19]

## 11. Security, monetary philosophy and economic value

The project's normative position is that people should retain a viable decentralized monetary option. That conviction does not establish future demand, successful engineering or a price floor. Post-quantum work aims to preserve legitimate asset control and public verification; larger signatures and higher fees are costs of a design, not sources of value by themselves.

Successful migration could reduce perceived security risk and support confidence. Failed migration, disputed ownership, costly use or reduced independent participation could undermine it. Neither effect can be converted into an unconditional price forecast without additional assumptions. The repository's [dated market scenario](../cryptographic-crisis-forecast/README.md) is a subjective archive, not evidence that security upgrades guarantee appreciation.

Changing a signature scheme does not inherently require changing the issuance schedule. Nevertheless, new safe outputs do not automatically protect old UTXOs. If both an owner and an attacker can use the same compromised key, the old signature alone does not distinguish them. Recovery needs an independently justified knowledge asymmetry or prior commitment and adopted rules; no universal recovery is assumed. Restrictions or freezing can affect legitimate holders even if coins are not reassigned. Dormancy does not prove a key is lost. [3,25]

An algorithm standard, a Bitcoin verifier, consensus activation, wallet deployment, asset migration and preserved confidence are distinct milestones. BIP360 and BIP361 remain proposals in the sources checked here; numbering is not activation. The project retains optional retirement rather than making a particular deadline or freeze automatic. [25–26]

**Security is necessary; ownership continuity, coordinated consensus and usable independent validation are implementation conditions.** If these conditions hold, Bitcoin can evolve its cryptography while preserving monetary principles. Calling every other issue already solved would assume the very outcome that migration research must establish.

## 12. Implications for cryptographic diversity research

Separate transport, device/login credentials, asset authorization and proof of work. They need not use one algorithm. ML-KEM can improve transport but cannot be dropped in as a spending signature. User choice operates among consensus-approved policies; it does not permit a wallet to activate a new verifier unilaterally.

A properly bound AND policy can retain forgery resistance while at least one required independent component remains secure, subject to composition assumptions. An OR policy with a broken alternative may remain spendable through that weak branch. MPC custody can protect key handling, but MPC that ultimately emits a vulnerable ECC signature does not remove the public-key cryptanalytic threat. More algorithms also add complexity, bandwidth and upgrade obligations. These distinctions align with the repository's [signature](../multi-algorithm-signatures/README.md), [MPC](../multi-algorithm-mpc/README.md) and [agility](../../docs/agility.md) research; they are not new proofs of those proposals.

Evaluate candidate deployments with reproducible sizes and encodings; verification limits and worst cases; independent low-resource validation; block propagation and synchronization; secure wallet recovery; old-output migration and L2 exit; and owner-preserving consensus adoption. Keep research assumptions visible, including any alternative capacity rules.

## 13. Corrections to preliminary discussion

| Preliminary claim | Publication treatment |
|---|---|
| Banks only pay for TLS handshakes | Corrected: login, device authorization, per-transfer evidence, records and replicas are distinct costs |
| Every bank transfer requires a PQ signature | Not assumed; architecture varies, and different schemes have different trust guarantees |
| A TLS tag costs 16 B per bank transfer | Corrected: record-level tag, not complete transaction protection or audit evidence |
| A signature omitting a public key keeps that key hidden | Corrected for ECDSA candidate public-key recovery; not private-key recovery |
| All BTC public keys are initially public | Corrected by output type, reuse and disclosure timing |
| Every `bc1q` address is P2WPKH | Corrected: P2WSH also uses that prefix |
| PQ signatures add about 509 GB/year in the example | Corrected: 508.5933 GB gross; 498.7565 GB net, under explicit hypothetical volume |
| The example is feasible without changing block capacity | Corrected: its signature-only demand already exceeds the target-cadence 4 MWU envelope |
| 11.39 PB is about 11,663 TiB | Corrected: 11,390 TB or approximately 10,359.14 TiB |
| Reachable-node count measures independent archival/mining nodes | Withdrawn; the quantities cannot be equated |
| A non-mining node is only a backup, or each node has a network veto | Corrected: independent validation without automatic global voting power |
| Hardware costs rise predictably 1.5 times or remain unchanged long term | Withdrawn as a forecast; requirements and representative measurements are missing |
| SLH-DSA is a smaller default alternative to ML-DSA | Corrected: standard parameters here have larger signatures; diversity is a separate benefit |
| All existing Secure Enclave APIs are P-256-only | Updated: current CryptoKit has PQ interfaces; availability must be checked per deployment |
| Fixing the signature algorithm automatically settles every other issue | Corrected: migration, common rules, capacity and continued participation also require work |

## 14. Primary references and reproducibility

References were checked for this synthesis on 2026-12-08. Algorithm tables describe raw encodings. Living specifications and vendor documentation may change; no production deployment is inferred from an API or standard alone.

1. IETF, [RFC 9846: TLS 1.3](https://www.rfc-editor.org/rfc/rfc9846.html), especially authentication and record protection.
2. OWASP, [Transaction Authorization Cheat Sheet](https://cheatsheetseries.owasp.org/cheatsheets/Transaction_Authorization_Cheat_Sheet.html).
3. Bitcoin Developer Guide, [Transactions](https://developer.bitcoin.org/devguide/transactions.html) and [Block chain](https://developer.bitcoin.org/devguide/block_chain.html).
4. [BIP141: Segregated Witness](https://github.com/bitcoin/bips/blob/master/bip-0141.mediawiki).
5. W3C, [WebAuthn Level 3](https://www.w3.org/TR/webauthn-3/), credential registration, authenticator data and assertion verification.
6. OWASP, [Password Storage Cheat Sheet](https://cheatsheetseries.owasp.org/cheatsheets/Password_Storage_Cheat_Sheet.html).
7. IETF, [RFC 4226: HOTP](https://www.rfc-editor.org/rfc/rfc4226.html) and [RFC 6238: TOTP](https://www.rfc-editor.org/rfc/rfc6238.html).
8. NIST, [SP 800-63B-4: Authentication and Authenticator Management](https://pages.nist.gov/800-63-4/sp800-63b.html).
9. Apple, [SecureEnclave in CryptoKit](https://developer.apple.com/documentation/cryptokit/secureenclave) and [Quantum-secure workflows](https://developer.apple.com/documentation/cryptokit/enhancing-your-app-s-privacy-and-security-with-quantum-secure-workflows).
10. Android, [Keystore system](https://developer.android.com/privacy-and-security/keystore).
11. NIST, [FIPS 203: ML-KEM](https://csrc.nist.gov/pubs/fips/203/final), parameter sizes in Table 3.
12. IETF, [RFC 10024: PQ/T hybrid key agreement for TLS 1.3](https://www.rfc-editor.org/rfc/rfc10024.html).
13. [BIP324: Version 2 P2P encrypted transport](https://github.com/bitcoin/bips/blob/master/bip-0324.mediawiki).
14. [BIP340: Schnorr signatures for secp256k1](https://github.com/bitcoin/bips/blob/master/bip-0340.mediawiki).
15. NIST, [FIPS 204: ML-DSA](https://csrc.nist.gov/pubs/fips/204/final), parameter sizes in Table 2.
16. NIST, [FIPS 205: SLH-DSA](https://csrc.nist.gov/pubs/fips/205/final).
17. [BIP341: Taproot](https://github.com/bitcoin/bips/blob/master/bip-0341.mediawiki).
18. SEC, [Standards for Efficient Cryptography 1 (SEC 1), Version 2.0](https://www.secg.org/sec1-v2.pdf), section 4.1.6, public-key recovery.
19. Bitcoin Developer Guide, [Mining](https://developer.bitcoin.org/devguide/mining.html).
20. Lightning, [BOLT 2: Peer protocol for channel management](https://github.com/lightning/bolts/blob/master/02-peer-protocol.md).
21. Lightning, [BOLT 3: Bitcoin transaction and script formats](https://github.com/lightning/bolts/blob/master/03-transactions.md).
22. Bitcoin Core, [0.11.0 release notes: block file pruning](https://bitcoincore.org/en/releases/0.11.0/#block-file-pruning), cited for the mechanism, not old release-specific restrictions or current hardware sizing.
23. [Bitnodes crawler source](https://github.com/ayeowch/bitnodes), methodology rather than a current count.
24. Bitcoin Core, [0.14.0 release notes: assumed-valid blocks](https://bitcoincore.org/en/releases/0.14.0/#assumed-valid-blocks), historical introduction of the optimization, not a current benchmark.
25. [BIP361: post-quantum migration and legacy signature sunset](https://github.com/bitcoin/bips/blob/master/bip-0361.mediawiki), draft proposal; not this project's adopted policy.
26. [BIP360: Pay-to-Merkle-Root](https://github.com/bitcoin/bips/blob/master/bip-0360.mediawiki), draft proposal; not a complete PQ signature deployment.

**Reproduction:** run `python3 research/post-quantum-costs-and-trust/cost_model.py` from the repository root. A recorded default output is [scenario.json](scenario.json). Validation of that arithmetic and document consistency is separate from cryptographic benchmarks, bank audits and a Bitcoin consensus implementation.
