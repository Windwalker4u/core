# Plan · 005 `ext-media`: Post-Quantum E2EE Audio & Video

1. Implement RFC 9605 `SFrame` seal/open keyed from PQ `GroupCipher` in `pkg/ext_media`.
2. Implement call-control stream, packetizer, and adaptive jitter buffer over I2P `STYLE=DATAGRAM` subsessions.
3. Add `pkg/audio` VAD/resampler adapter and explicit opt-in `Transport.DirectLan` for local HD video.
4. Simulate I2P jitter, packet loss, and mid-call member revocation in `SimNet`.
