# Plan · 002 Hybrid PQNoise_XX, Streams, Datagrams & Multiplexer

1. Implement `pkg/wire` stream and datagram codecs with `@budget(max_heap_allocs: 0)` and `std.Tape` fuzz tests.
2. Implement ML-KEM-768 in `pkg/crypto` for `Crypto.PureBlood`, and add the public-key derivation and multi-output HKDF operations the handshake needs (`T023`).
3. Implement `pkg/core/pqnoise.blood` sans-I/O handshake + split cipher state (`X25519 + ML-KEM-768`).
4. Implement `pkg/core/mux.blood` (`ExtensionRegistry`, stream IDs, datagram dispatch).
5. Implement `pkg/core/net_adapter.blood` (`linear struct PeerConn` over `std.sys.Net` + `std.sys.Poll`) and a 2-peer loopback integration test.
