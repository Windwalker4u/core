# Tasks · 003 `pkg/i2p_relay`, `ext-identity`, `ext-dm` & `ext-sync`

## T008 · Implement `pkg/i2p_relay` (pure-Blood SAMv3.3 blind relay module)
- **Builds on:** `T003`, `T007`
- **Allowed paths:** `pkg/i2p_relay/**`
- **Done when:** SAMv3.3 codec passes `std.Tape` fuzzing; `I2pRelay` opens `PRIMARY` + `STREAM` + `DATAGRAM` subsessions against mock SAM and live `i2pd`, enforces loopback-only SAM sockets, and composes with `pkg/p2p` (`DirectThenI2pRelay` / `I2pRelayOnly`).

## T009 · Implement `ext-identity` (`bc/identity/1`) & encrypted keystore
- **Builds on:** `T002`, `T006`, `T008`
- **Allowed paths:** `pkg/ext_identity/**`
- **Done when:** Generates and persists `Ed25519 + X25519 + ML-KEM-768` and `.b32.i2p` relay keys encrypted with `Argon2id + ChaCha20-Poly1305`, surfaces I2P relay warmup state, and verifies TOFU fingerprints.

## T010 · Implement `ext-dm` (`bc/dm/1`) over P2P and I2P blind relay
- **Needs:** `T009`
- **Allowed paths:** `pkg/ext_dm/**`
- **Done when:** Two peers exchange PQ-encrypted 1:1 messages directly via `pkg/p2p` and seamlessly through `pkg/i2p_relay` when direct connections are blocked.

## T011 · Implement `ext-sync` (`bc/sync/1`) & encrypted `pkg/bsqlite` store
- **Builds on:** `T003`, `T009`
- **Allowed paths:** `pkg/ext_sync/**`
- **Done when:** Events persist encrypted in `pkg/bsqlite`, outbound messages queue during offline/warmup states, and replayed `(author, seq)` events are rejected.
