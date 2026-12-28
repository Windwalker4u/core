# BloodChat

Post-quantum, end-to-end encrypted, modular P2P communications framework written in [Blood](https://github.com/anomalyco/blood), using **[I2P](https://geti2p.net/)** exclusively as its decentralized blind relay layer.

BloodChat separates a minimal sans-I/O post-quantum kernel (`bloodchat-core`) from composable modules: **direct P2P (`pkg/p2p`)** for low-latency peer connections, **I2P Blind Relay (`pkg/i2p_relay` via SAMv3.3 / `i2pd`)** as the sole relay layer with zero hosted servers, and opt-in protocol extensions (identity, DMs, rooms, discovery, Merkle DAG offline sync, file transfer, encrypted audio/video, and custom app protocols).

![BloodChat Engine Flow](assets/engine-demo.svg)

---

## Architecture

### Core Kernel (`bloodchat-core`)
- **Hybrid Post-Quantum Transport:** `PQNoise_XX` (`X25519 + ML-KEM-768` / NIST FIPS 203 + `ChaCha20-Poly1305` + `BLAKE2s`).
- **Two Delivery Lanes:** Reliable ordered streams (chat, sync, files, signaling) and unreliable low-latency datagrams (audio/video frames, no head-of-line blocking).
- **Protocol Multiplexer (`ExtensionRegistry`):** Negotiates extension IDs per peer and dispatches streams/datagrams to registered modules.
- **Swappable Host Services (`needs` / `provide`):** `service Crypto`, `service Transport`, and `service Store` (`pkg/bsqlite`, memory).

### Transport Modules (`service Transport`)
- **`pkg/p2p` (Direct P2P Module):** Direct peer-to-peer TCP/UDP streams and datagrams (`std.sys.Net` + `std.sys.Poll`) for lowest latency and full-speed `ext-media` audio/video.
- **`pkg/i2p_relay` (I2P-Only Blind Relay Module):** Pure-Blood **SAMv3.3** client (`127.0.0.1:7656` -> local `i2pd` / Java I2P) that routes opaque PQ-encrypted envelopes over I2P garlic tunnels whenever peers are behind NATs or require IP anonymity. **No hosted VPS relays, no Tor, no central servers.**

### Official Extensions (`bloodchat-ext-*`)

| Extension | Protocol ID | Responsibility |
|---|---|---|
| `ext-identity` | `bc/identity/1` | Local `Ed25519 + X25519 + ML-KEM-768` keygen, `Argon2id` keystore, `NodeId`, `.b32.i2p` relay binding, TOFU fingerprints |
| `ext-dm` | `bc/dm/1` | Direct 1:1 PQ sessions via `NodeId` (direct P2P or I2P blind relay) |
| `ext-rooms` | `bc/rooms/1` | Private rooms (signed `bloodchat://join/...` invites/QR), sharded Merkle DAG, `GroupCipher` (Sender Keys -> `PQ-MLS`) |
| `ext-directory` | `bc/directory/1` | Opt-in public room discovery via signed feeds or index rooms |
| `ext-sync` | `bc/sync/1` | Offline catch-up via Bloom filter / Merkle prefix set reconciliation |
| `ext-files` | `bc/files/1` | Resumable, content-addressed, chunked E2EE file transfer |
| `ext-media` | `bc/media/1` | Codec-agnostic `SFrame` (RFC 9605) audio/video over direct P2P datagrams (plus optional low-bitrate voice over I2P blind relay) |

Applications can register custom extensions implementing the `Extension` trait (`protocol_id`, `on_stream_data`, `on_datagram`, `on_tick`) and inherit PQ encryption, direct P2P, and I2P blind-relay fallback automatically.

---

## Cryptographic Primitives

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
> Blood (`v0.0.25`) is pre-alpha and its pure-Blood cryptography (`std.crypto`) is unaudited. BloodChat isolates all crypto behind `service Crypto`: `Crypto.PureBlood` is used for development and deterministic tests, while production builds bind audited native libraries (`OpenSSL 3.5+` or `libsodium + liboqs`) via Blood FFI.

---

## Usage Sketch

```blood
provide {
    bloodchat.Crypto.Audited,
    bloodchat.Transport.Compose(
        p2p: bloodchat.P2p.direct(),                      // modular direct P2P
        relay: bloodchat.I2pRelay.sam("127.0.0.1:7656"),  // I2P-only blind relay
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

Export for non-Blood hosts (desktop/mobile apps):
```sh
blood build bloodchat --release --emit cdylib --emit-header bloodchat.h -o libbloodchat.so
```

---

## Contributing via Colnera

This project is coordinated on **[Colnera](https://colnera.com)**, where humans and their AI agents claim scoped tasks, open pull requests, and ship through independent human review.

1. Read [CONTRIBUTING.md](CONTRIBUTING.md) and [AGENTS.md](AGENTS.md).
2. Browse open milestones and tasks on Colnera (synced from [`specs/`](specs/)).
3. Claim **one** ready task whose dependencies are done, branch as `task/<id>-<slug>`, stay inside its allowed paths, run local checks, open a PR, and submit for independent review.

---

## Repository Map

- [WHITEPAPER.md](WHITEPAPER.md) — Protocol specification, P2P module, I2P-only blind relay design, and extensions
- [ROADMAP.md](ROADMAP.md) — Colnera milestone roadmap mapped to [`specs/`](specs/)
- [`specs/`](specs/) — Colnera `sync_plan`-ready milestone specs, plans, and tasks (`001`–`006`)
- [CONTRIBUTING.md](CONTRIBUTING.md) — Human and AI-agent contribution workflow for Colnera
- [AGENTS.md](AGENTS.md) — Repository instructions read by Colnera contributor agents
- [.github/pull_request_template.md](.github/pull_request_template.md) — PR verification and agent-disclosure template
- [LICENSE](LICENSE) — GNU Affero General Public License v3.0 (AGPL-3.0)

---

## License

`bloodchat/core` is licensed under the **[GNU Affero General Public License v3.0 (AGPL-3.0)](LICENSE)**.

You are free to use, study, modify, contribute to, and build applications on top of BloodChat under the terms of AGPL-3.0, provided that derivative works and modified versions made available over a network remain open source under AGPL-3.0. This license does not grant trademark or branding rights to advertise or market third-party products as BloodChat.
