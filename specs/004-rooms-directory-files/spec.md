# 004 · `ext-rooms`, `ext-directory`, Offline Reconciliation & `ext-files`

## Goal
Deliver scalable multi-user rooms over I2P with private invites, sharded Merkle DAG sync, group E2EE, opt-in `.i2p` discovery, resumable file transfer, and I2P-aware deterministic simulation.

## Requirements
- `ext-rooms` (`bc/rooms/1`): private rooms via signed invite URIs/QR (`bloodchat://join/<room_id>?peer=<b32>&token=...`), sharded Merkle DAG, `GroupCipher` v0.1 (ratcheted Sender Keys with immediate epoch rotation on revocation), typed payloads (`chat/text`, `chat/reaction`, `app/*`).
- Compact set reconciliation (Bloom filter / Merkle prefix sync) in `ext-sync` for offline catch-up and optional always-on headless I2P sync peers.
- `ext-directory` (`bc/directory/1`): opt-in signed `.i2p` public room directory feeds / index rooms.
- `ext-files` (`bc/files/1`): resumable, content-addressed (`BLAKE2b-256`) chunked E2EE file transfer tuned for I2P stream windowing.
- I2P-aware `SimNet` (300–1000 ms latency, tunnel rebuild drops, offline peers) + `pkg/verify` model-checking proofs.
