# 002 · Hybrid PQNoise_XX, Streams, Datagrams & Extension Multiplexer

## Goal
Implement the sans-I/O `bloodchat-core` protocol: versioned stream/datagram framing, Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768`) bound to `.b32.i2p` destinations, and the `ExtensionRegistry` protocol multiplexer.

## Requirements
- Versioned wire header (`u16` suite ID + frame length, 65,535-byte ceiling) with zero-allocation hot-path parsing.
- Unreliable datagram framing with explicit 64-bit sequence nonces for out-of-order / lossy I2P datagrams.
- Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768 + ChaCha20-Poly1305 + BLAKE2s`) signing `(node_id || i2p_b32 || handshake_hash)` to prevent MITM across I2P.
- `ExtensionRegistry` negotiating extension `protocol_id`s per peer and dispatching streams/datagrams.
