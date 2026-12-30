# Tasks · 002 Hybrid PQNoise_XX, Streams, Datagrams & Direct `pkg/p2p` Module

## [x] T004 · Implement versioned stream & datagram wire codecs
- **Builds on:** `T001`
- **Allowed paths:** `pkg/wire/**`
- **Done when:** Stream and 64-bit-nonce datagram encoders/decoders reject malformed/oversized frames cleanly, pass `std.Tape` fuzz tests with zero panics, and pass `@budget(max_heap_allocs: 0)` parse tests.

## T005 · Implement sans-I/O Hybrid `PQNoise_XX` state machine
- **Builds on:** `T002`, `T004`
- **Allowed paths:** `pkg/core/pqnoise*`, `pkg/core/package.blood`, `pkg/crypto/**`, `specs/002-pqnoise-transport/**`, `WHITEPAPER.md`
- **Done when:** Passes official Noise_XX and FIPS 203 ML-KEM-768 test vectors, verifies `(node_id || i2p_b32 || handshake_hash)` identity binding, hides static keys on wire, and derives separate Tx/Rx AEAD keys.

## T006 · Implement `ExtensionRegistry` stream/datagram multiplexer
- **Builds on:** `T003`, `T005`
- **Allowed paths:** `pkg/core/mux*`, `pkg/core/registry*`
- **Done when:** Two in-memory peers negotiate multiple extension IDs and route concurrent streams and unreliable datagrams to the matching `Extension` handlers.

## T007 · Implement modular `pkg/p2p` direct transport (`linear struct PeerConn`)
- **Needs:** `T006`
- **Allowed paths:** `pkg/p2p/**`
- **Done when:** `pkg/p2p` wraps non-blocking TCP + UDP sockets in `linear struct PeerConn` over `std.sys.Net` + `std.sys.Poll`, enforces explicit `close()`, and passes a 2-node direct PQ stream + datagram test.
