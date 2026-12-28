# 006 · Production Hardening: Audited PQ FFI, C-ABI + `i2pd`, Leak Audit & PQ-MLS

## Goal
Prepare `libbloodchat` for production embedding across native Blood and desktop/mobile hosts with audited post-quantum cryptography, verified zero clearnet leaks, and scalable large-room encryption.

## Requirements
- `Crypto.Audited` layer via Blood FFI binding OpenSSL 3.5+ (native `X25519`, `ML-KEM-768`, `ML-DSA-65`, `ChaCha20-Poly1305`) or `libsodium` + `liboqs`.
- C-ABI shared/static library (`--emit cdylib --emit-header bloodchat.h`) with caller-owned buffers and per-thread `bloodchat_last_trap_code()` safety, verified from C and Rust host harnesses paired with `i2pd`.
- Automated clearnet-leak audit verifying zero external DNS or non-loopback sockets in I2P mode.
- `GroupCipher` v0.2: **PQ-MLS (RFC 9420 TreeKEM + `X25519MLKEM768`)** for $O(\log N)$ scaling to large rooms.
