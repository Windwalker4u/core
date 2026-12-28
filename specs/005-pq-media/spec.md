# 005 · `ext-media`: Post-Quantum E2EE Audio & Video (`SFrame` + I2P Datagrams / Opt-In LAN)

## Goal
Deliver codec-agnostic, post-quantum encrypted audio and video using RFC 9605 `SFrame`: push-to-talk and low-bitrate voice over I2P `STYLE=DATAGRAM`, plus an explicit opt-in `Transport.DirectLan` profile for `<100 ms` HD video.

## Requirements
- RFC 9605 `SFrame` frame-level E2EE keyed from the room's PQ `GroupCipher`.
- `ext-media` (`bc/media/1`): media packetizer, adaptive jitter buffer (tuned for I2P 300–1000 ms latency vs. LAN), reliable call-control stream, and unreliable encrypted datagram lane (`SAMv3 STYLE=DATAGRAM` / `RAW`).
- Reference audio pipeline adapter using Blood's zero-allocation `pkg/audio` (Silero-compatible VAD `LiveVadEndpoint`, resampling, PCM ring buffer) + Opus codec hook.
- Explicit opt-in `Transport.DirectLan` adapter for local/direct HD video (never enabled silently in I2P mode).
