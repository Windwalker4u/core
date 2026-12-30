# Tasks · 002 Hybrid PQNoise_XX, Streams, Datagrams & Direct `pkg/p2p` Module

## T004 · Implement versioned stream & datagram wire codecs
- **Builds on:** `T001`
- **Allowed paths:** `pkg/wire/**`
- **Done when:** Stream and 64-bit-nonce datagram encoders/decoders reject malformed/oversized frames cleanly, pass `std.Tape` fuzz tests with zero panics, and pass `@budget(max_heap_allocs: 0)` parse tests.

## T023 · Implement ML-KEM-768 and the handshake key operations in `Crypto.PureBlood`
- **Builds on:** `T002`
- **Allowed paths:** `pkg/crypto/**`
- **Done when:**
  - `mlkem768_keygen`, `mlkem768_encap` and `mlkem768_decap` replace the `Unavailable` stubs and pass the official NIST ACVP ML-KEM-768 vectors for key generation, encapsulation and decapsulation, including implicit rejection of modified ciphertexts.
  - Public keys that fail the FIPS 203 modulus check and secret keys that fail its length or hash check return `InvalidKey`.
  - The SHA-3 and SHAKE functions ML-KEM needs pass NIST vectors.
  - `service Crypto` derives X25519 and Ed25519 public keys from a `SecretKey`, checked against RFC 7748 and RFC 8032.
  - `service Crypto` offers HKDF-BLAKE2s with two and three 32-byte outputs, and accepts one or more `SecretKey` values as input key material without exposing their bytes outside `pkg/crypto`.
  - Code that handles secrets has no secret-dependent branches, table indexes or divisions, and seeds, intermediate secrets and shared keys are wiped after use.
  - `std.Tape` tests cover round trips, altered ciphertexts and arbitrary public keys with zero panics.

## T005 · Implement sans-I/O Hybrid `PQNoise_XX` state machine
- **Builds on:** `T002`, `T004`, `T023`
- **Allowed paths:** `pkg/core/pqnoise*`
- **Done when:** Passes official Noise_XX and FIPS 203 ML-KEM-768 test vectors, verifies `(node_id || handshake_hash)` identity binding, hides static keys on wire, and derives separate Tx/Rx AEAD keys.

## T006 · Implement `ExtensionRegistry` stream/datagram multiplexer
- **Builds on:** `T003`, `T005`
- **Allowed paths:** `pkg/core/mux*`, `pkg/core/registry*`
- **Done when:** Two in-memory peers negotiate multiple extension IDs and route concurrent streams and unreliable datagrams to the matching `Extension` handlers.

## T007 · Implement modular `pkg/p2p` direct transport (`linear struct PeerConn`)
- **Needs:** `T006`
- **Allowed paths:** `pkg/p2p/**`
- **Done when:** `pkg/p2p` wraps non-blocking TCP + UDP sockets in `linear struct PeerConn` over `std.sys.Net` + `std.sys.Poll`, enforces explicit `close()`, and passes a 2-node direct PQ stream + datagram test.
