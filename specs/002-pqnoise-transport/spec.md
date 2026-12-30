# 002 · Hybrid PQNoise_XX, Streams, Datagrams & Extension Multiplexer

## Goal
Implement the sans-I/O `bloodchat-core` protocol: versioned stream/datagram framing, Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768`) bound to `.b32.i2p` destinations, and the `ExtensionRegistry` protocol multiplexer.

## Requirements
- Versioned wire header (`u16` suite ID + frame length, 65,535-byte ceiling) with zero-allocation hot-path parsing.
- Unreliable datagram framing with explicit 64-bit sequence nonces for out-of-order / lossy I2P datagrams.
- Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768 + ChaCha20-Poly1305 + BLAKE2s`) signing `(node_id || i2p_b32 || handshake_hash)` to prevent MITM across I2P.
- `ExtensionRegistry` negotiating extension `protocol_id`s per peer and dispatching streams/datagrams.

## BloodChat v1 handshake

This experimental hybrid profile uses the [Noise XX](https://noiseprotocol.org/noise.html) token order. It has its own protocol name, `BloodChat_PQNoise_XX_25519+MLKEM768_ChaChaPoly_BLAKE2s_v1`, and an empty prologue. A classical XX vector tests the underlying operations separately. There is no classical fallback on the wire.

Each caller supplies a trusted record for the expected peer, including its Ed25519 verification key, 32-byte node ID and canonical 60-byte lowercase ASCII I2P destination. Both direct and relayed sessions require this record. The signature input is exactly 124 bytes, concatenated without separators. Use the current 32-byte transcript hash after mixing the corresponding static DH result and before encrypting or decrypting the signature. Never accept the shorter two-field form.

The responder must know which peer to expect before accepting the final message. It verifies against exactly one trusted identity. A mismatch consumes the pending handshake and ends the exchange. T007 must select the expected contact before acceptance on a listener shared by several contacts. The handshake does not discover the caller or try a list of identities.

| Flight | Bytes | Contents in order |
|---|---:|---|
| Initiator hello | 1216 | Ephemeral X25519 public key (32), ephemeral ML-KEM-768 public key (1184) |
| Responder reply | 1248 | Ephemeral X25519 public key (32), KEM ciphertext (1088), encrypted static X25519 public key (48), encrypted signature (80) |
| Initiator finish | 128 | Encrypted static X25519 public key (48), encrypted signature (80) |

1. Mix the two hello fields into the hash separately. Mix the first 1120 bytes of the reply into the hash as one field.
2. At the XX `ee` step, use `HKDF-BLAKE2s(ck, ee || kem_shared, "bloodchat-pq-v1")` as the 32-byte input to Noise MixKey. Here `ck` is the current chaining key. Encrypt and hash the responder static key, mix `es`, then encrypt and hash the responder signature.
3. Verify the responder before sending the finish. Encrypt and hash the initiator static key, mix `se`, then encrypt and hash the initiator signature. Verify it before the responder accepts.
4. Split with empty input. The first key carries initiator-to-responder traffic and the second carries the reverse direction. Both peers retain the final transcript hash.

Reject any other flight length. Abort on authentication, key agreement or entropy failure. Use a fresh exchange after failure. Production callers must supply live entropy and must not reuse ephemeral keys. This profile requires independent review before deployment.
