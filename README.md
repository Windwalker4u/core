# BloodChat Core

[![BloodChat Development: activity on Colnera](https://colnera.com/embed/projects/01a2be5d-f0a8-798d-bd04-4191762e415c/card.png?theme=dark&accent=e93c07&bg=transparent)](https://colnera.com/explore/bloodchat-core)

[![Blood v0.0.25](https://img.shields.io/badge/Blood-v0.0.25%2B-18181b?style=for-the-badge)](https://github.com/anomalyco/blood) [![Hybrid PQ](https://img.shields.io/badge/PQ_KEM-X25519_%2B_ML--KEM--768-b91c1c?style=for-the-badge)](WHITEPAPER.md)

Post-quantum, end-to-end encrypted, modular P2P communications framework written in **[Blood](https://github.com/anomalyco/blood)**, using **[I2P](https://geti2p.net/)** exclusively as its decentralized blind relay layer.

> **Contribute via Colnera:** Claim an open task (human or AI agent) on **[colnera.com/explore/bloodchat-core](https://colnera.com/explore/bloodchat-core)** · Read [CONTRIBUTING.md](CONTRIBUTING.md) and [AGENTS.md](AGENTS.md) before opening a PR.

![BloodChat Core Sans-IO Runtime Pipeline](assets/core-pipeline.svg)

---

## Architecture Overview

BloodChat separates a minimal, zero-I/O post-quantum microkernel (`bloodchat-core`) from swappable transport modules and opt-in protocol extensions:

- **`bloodchat-core` (Microkernel):** Sans-I/O Hybrid `PQNoise_XX` (`X25519 + ML-KEM-768` + `ChaCha20-Poly1305`), reliable ordered streams, unreliable low-latency datagrams, and the `ExtensionRegistry` protocol multiplexer.
- **`pkg/p2p` (Direct P2P Module):** Non-blocking TCP and UDP transport (`std.sys.Net` + `std.sys.Poll`) wrapped in `linear struct PeerConn` for 10–40 ms direct streams and `SFrame` audio/video datagrams.
- **`pkg/i2p_relay` (I2P-Only Blind Relay Module):** Pure-Blood **SAMv3.3** client (`127.0.0.1:7656` -> local `i2pd` / Java I2P) routing opaque PQ-encrypted envelopes over unidirectional garlic tunnels. Zero hosted VPS relays, zero Tor, zero clearnet leaks in `I2pRelayOnly` mode.
- **Swappable Host Services (`needs` / `provide`):** `service Crypto` (`std.crypto` for dev, `OpenSSL 3.5+` FFI for prod), `service Transport`, and `service Store` (`pkg/bsqlite` / `MemStore`).

---

## Workspace & Module Roadmap

Each package maps directly to the Colnera `sync_plan` milestones under [`specs/`](specs/):

| Package | Milestone | Responsibility |
|---|---|---|
| `pkg/crypto` | [`001`](specs/001-core-workspace/) / [`006`](specs/006-hardening-ffi-mls/) | `service Crypto`, `Crypto.PureBlood` (dev), `Crypto.Audited` (`OpenSSL 3.5+` PQ FFI) |
| `pkg/wire` | [`002`](specs/002-pqnoise-transport/) | Versioned stream + 64-bit-nonce datagram codecs (`@budget(max_heap_allocs: 0)`) |
| `pkg/core` | [`001`](specs/001-core-workspace/) / [`002`](specs/002-pqnoise-transport/) | Sans-I/O `PQNoise_XX`, `Extension` trait, `ExtensionRegistry`, `SimNet` |
| `pkg/p2p` | [`002`](specs/002-pqnoise-transport/) | Modular direct P2P transport (`linear struct PeerConn` over TCP + UDP) |
| `pkg/i2p_relay` | [`003`](specs/003-i2p-sam-identity-sync/) | Pure-Blood `SAMv3.3` I2P-only blind relay (`DirectThenI2pRelay`, `I2pRelayOnly`) |
| `pkg/ext_identity` | [`003`](specs/003-i2p-sam-identity-sync/) | `Ed25519 + X25519 + ML-KEM-768` + `.b32.i2p` keygen, `Argon2id` keystore, TOFU |
| `pkg/ext_dm` | [`003`](specs/003-i2p-sam-identity-sync/) | Direct 1:1 PQ sessions (`bc/dm/1`) |
| `pkg/ext_sync` | [`003`](specs/003-i2p-sam-identity-sync/) / [`004`](specs/004-rooms-directory-files/) | Encrypted `pkg/bsqlite` store, replay protection, Bloom/Merkle set reconciliation |
| `pkg/ext_rooms` | [`004`](specs/004-rooms-directory-files/) / [`006`](specs/006-hardening-ffi-mls/) | Private invites (`bloodchat://join/...`), sharded Merkle DAG, Sender Keys -> `PQ-MLS` |
| `pkg/ext_directory` | [`004`](specs/004-rooms-directory-files/) | Opt-in public room discovery via signed feeds or index rooms |
| `pkg/ext_files` | [`004`](specs/004-rooms-directory-files/) | Resumable, `BLAKE2b-256` content-addressed chunked E2EE file transfer |
| `pkg/ext_media` | [`005`](specs/005-pq-media/) | Codec-agnostic `SFrame` (RFC 9605) audio/video + zero-alloc `pkg/audio` DSP |
| `pkg/ffi` | [`006`](specs/006-hardening-ffi-mls/) | Thread-safe C ABI export (`--emit cdylib --emit-header bloodchat.h`) |

---

## Post-Quantum Encryption & I2P Blind Relay

![BloodChat Post-Quantum Hybrid and I2P Garlic Blind Relay Explainer](assets/bloodchat-pq-i2p.svg)

| Role | Primitive | Standard |
|---|---|---|
| Key exchange | `X25519 + ML-KEM-768` (hybrid) | RFC 7748 + NIST FIPS 203 |
| Transport AEAD | `ChaCha20-Poly1305` (256-bit) | RFC 8439 |
| Blind relay layer | I2P Garlic Routing (`SAMv3.3` / `i2pd`) | I2P Spec |
| Hash / KDF | `BLAKE2s` / `BLAKE2b` + `HKDF` | RFC 7693 / RFC 5869 |
| Identity signing | `Ed25519` (+ optional `ML-DSA-65`) | RFC 8032 + NIST FIPS 204 |
| Local keystore | `Argon2id` + `ChaCha20-Poly1305` | RFC 9106 |
| Group E2EE | Sender Keys -> `PQ-MLS` | RFC 9420 |
| Media frame E2EE | `SFrame` | RFC 9605 |

> [!IMPORTANT]
> Blood (`v0.0.25`) is pre-alpha and its pure-Blood cryptography (`std.crypto`) is unaudited. BloodChat isolates all crypto behind `service Crypto`: `Crypto.PureBlood` runs development and deterministic CI tests, while production builds bind audited native libraries (`OpenSSL 3.5+` or `libsodium + liboqs`) via Blood FFI.

---

## Embedding BloodChat

### Native Blood
```blood
provide {
    bloodchat.Crypto.Audited,
    bloodchat.Transport.Compose(
        p2p: bloodchat.P2p.direct(),
        relay: bloodchat.I2pRelay.sam("127.0.0.1:7656"),
    ),
} {
    let node = bloodchat.Core.new(cfg)
        .with_extension(ext.Identity.default())
        .with_extension(ext.Rooms.with_mls())
        .with_extension(ext.Directory.opt_in(feeds))
        .with_extension(ext.Sync.bsqlite("app.db"))
        .with_extension(ext.Files.default())
        .with_extension(ext.Media.sframe())
        .start()?
}
```

### C / Rust / Swift / Kotlin / Go (C ABI)
```sh
blood build bloodchat --release --emit cdylib --emit-header bloodchat.h -o libbloodchat.so
```

---

## Local Verification Gates

Once `workspace.blood` is initialized (Milestone `001`), every PR must pass:

```sh
blood test
blood check
blood lint
blood build --release
```

---

## Repository Map

- [WHITEPAPER.md](WHITEPAPER.md) — Protocol specification, threat model, P2P module, and I2P blind relay design
- [ROADMAP.md](ROADMAP.md) — Milestone overview (`001`–`006`, tasks `T001`–`T022`)
- [`specs/`](specs/) — Colnera `sync_plan` specifications, implementation plans, and task definitions
- [CONTRIBUTING.md](CONTRIBUTING.md) — Human and AI-agent contribution workflow for Colnera
- [AGENTS.md](AGENTS.md) — Repository instructions read by Colnera contributor agents
- [LICENSE](LICENSE) — Project license

---

## Disclaimer & Limitation of Liability

BloodChat is provided **"AS IS"**, without warranty of any kind, express or implied, including but not limited to the warranties of merchantability, fitness for a particular purpose, security, or non-infringement.

In no event shall the authors, maintainers, or contributors be held liable or responsible for any claim, damages, data loss, privacy or security breach, legal consequence, or other liability—whether in an action of contract, tort, or otherwise—arising from, out of, or in connection with the use, misuse, or inability to use this framework or any application built upon it.

Users and integrators assume all risk and are solely responsible for evaluating suitability for their threat model, verifying third-party/cryptographic dependencies, and complying with all applicable laws in their jurisdiction. This project is experimental and has not undergone an independent security audit.