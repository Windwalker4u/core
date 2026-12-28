# Plan · 002 Hybrid PQNoise_XX, Streams, Datagrams & Multiplexer

1. Implement `pkg/wire` stream and datagram codecs with `@budget(max_heap_allocs: 0)` and `std.Tape` fuzz tests.
2. Implement `pkg/core/pqnoise.blood` sans-I/O handshake + split cipher state (`X25519 + ML-KEM-768`).
3. Implement `pkg/core/mux.blood` (`ExtensionRegistry`, stream IDs, datagram dispatch).
4. Implement `pkg/core/net_adapter.blood` (`linear struct PeerConn` over `std.sys.Net` + `std.sys.Poll`) and a 2-peer loopback integration test.
