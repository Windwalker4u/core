# 002 · Hybrid PQNoise_XX, Streams, Datagrams & Extension Multiplexer

## Goal
Implement the sans-I/O `bloodchat-core` protocol: versioned stream/datagram framing, Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768`) bound to `.b32.i2p` destinations, and the `ExtensionRegistry` protocol multiplexer.

## Requirements
- Versioned wire header (`u16` suite ID + frame length, 65,535-byte ceiling) with zero-allocation hot-path parsing.
- Unreliable datagram framing with explicit 64-bit sequence nonces for out-of-order / lossy I2P datagrams.
- Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768 + ChaCha20-Poly1305 + BLAKE2s`) signing `(node_id || i2p_b32 || handshake_hash)` to prevent MITM across I2P.
- Development ML-KEM-768 (FIPS 203) in `Crypto.PureBlood`, written in Blood because the Blood `v0.0.28` standard library and packages have none. It is unaudited and for development and tests only; production builds use `Crypto.Audited` (`T019`).
- `service Crypto` operations the handshake needs: X25519 and Ed25519 public-key derivation, and HKDF-BLAKE2s with two or three outputs that takes `SecretKey` inputs without exposing their bytes.
- `ExtensionRegistry` negotiating extension `protocol_id`s per peer and dispatching streams/datagrams.
