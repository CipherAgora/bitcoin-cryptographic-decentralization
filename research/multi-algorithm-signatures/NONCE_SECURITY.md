# Ordinary Signatures: Nonce Safety & Key Lifecycle

[English](NONCE_SECURITY.md) · [简体中文](NONCE_SECURITY.zh-CN.md) · [繁體中文](NONCE_SECURITY.zh-TW.md)

**Language scope:** English is the complete authoritative edition. The Chinese companions are condensed reading guides; consult this edition for the full technical detail, security conditions and test limitations.

Research v0.7. See [custody compatibility section 4](../multi-algorithm-mpc/CUSTODY_AND_COMPATIBILITY.md#4-ordinary-signer-nonce-safety) for algorithm-specific distinctions. Ordinary signing and MPC share the principle of independent keys and secure ephemeral secrets but do not share interchangeable nonce-generation algorithms.

- Use audited BIP-340 synthetic nonce generation, RFC 6979 ECDSA where applicable, and standardized deterministic/hedged PQ modes; follow each implementation's specification. Key-generation entropy remains essential. Fresh auxiliary randomness helps resist side-channel/fault attacks; constant auxiliary input in BIP-340 is not equivalent to nonce reuse across distinct messages.
- Maintain independent family keys, entropy sources and signing boundaries. Do not reuse raw key material between signing schemes or copy a single-signer deterministic nonce into a multiparty protocol.
- Test standard vectors, repeated auxiliary inputs on distinct messages, RNG errors, fault detection, incorrect signatures, and safe abort handling, using only disposable test keys. For production, use vetted constant-time libraries and independent review; Python educational arithmetic is not production-safe.
- Keys can remain stable if the threat model is satisfied; preserve optional risk-triggered migration. Changing a key does not automatically protect already funded outputs.
- Audit and harden existing ordinary C++ Schnorr nonce generation before deployment. This revision documents the work; no implementation or test of the nonce change was performed.

References: [BIP-340](https://bips.dev/340/), [RFC 6979](https://www.rfc-editor.org/rfc/rfc6979.html), [RFC 9591](https://www.rfc-editor.org/rfc/rfc9591.html), [FIPS 204](https://csrc.nist.gov/pubs/fips/204/final), [FIPS 205](https://csrc.nist.gov/pubs/fips/205/final).
