# Tasks · 001 Core Workspace & Service Boundaries

## [x] T001 · Initialize `workspace.blood` and package skeletons
- **Allowed paths:** `workspace.blood`, `pkg/*/package.blood`
- **Done when:** `blood check` succeeds across all declared packages with zero warnings.

## [x] T002 · Define `service Crypto` and `Crypto.PureBlood` dev layer
- **Needs:** `T001`
- **Allowed paths:** `pkg/crypto/**`
- **Done when:** `service Crypto` compiles with all required classical + PQ KEM signatures, `Crypto.PureBlood` passes unit tests for X25519, Ed25519, ChaCha20-Poly1305, BLAKE2s/b, HKDF, and Argon2id, and secret types wipe on drop.

## [x] T003 · Define `service Transport`, `service Store`, `MemStore`, and `Extension` trait
- **Needs:** `T001`
- **Allowed paths:** `pkg/core/**`
- **Done when:** Sans-I/O traits compile with zero `std.sys.Net` or `std.sys.Fs` dependencies, `PeerAddr` validates `.b32.i2p` destinations, and `MemStore` passes round-trip CRUD tests.
