# Tasks · 006 Production Hardening: Audited PQ FFI, C-ABI + `i2pd`, Leak Audit & PQ-MLS

## T019 · Implement `Crypto.Audited` FFI layer (OpenSSL 3.5+)
- **Builds on:** `T002`, `T005`
- **Allowed paths:** `pkg/crypto/audited*`, `pkg/crypto/package.blood`
- **Done when:** All `service Crypto` tests and `PQNoise_XX` / `SFrame` vectors pass identically under `Crypto.Audited` and `Crypto.PureBlood`.

## T020 · Ship C-ABI library (`bloodchat.h`) & C/Rust + `i2pd` host harnesses
- **Builds on:** `T012`, `T017`
- **Allowed paths:** `pkg/ffi/**`, `examples/c-host/**`
- **Done when:** `blood build --release --emit cdylib --emit-header bloodchat.h` builds cleanly and passes multi-threaded C and Rust host tests against `i2pd` with trap isolation.

## T021 · Automated clearnet-leak & SAMv3 security audit suite
- **Builds on:** `T008`, `T010`, `T012`
- **Allowed paths:** `pkg/i2p_relay/*_tests.blood`, `pkg/core/leak_tests.blood`
- **Done when:** Strict network-isolation test proves zero calls to `std.sys.Dns` and zero non-loopback sockets across full onboarding, DM, room, file, and voice flows when running in `I2pRelayOnly` mode.

## T022 · Implement `GroupCipher` v0.2: PQ-MLS (RFC 9420 TreeKEM)
- **Builds on:** `T012`, `T019`
- **Allowed paths:** `pkg/ext_rooms/mls*`
- **Done when:** Passes RFC 9420 TreeKEM test vectors with hybrid `X25519 + ML-KEM-768` and demonstrates $O(\log N)$ key rotation on a 500-member simulated I2P room.
