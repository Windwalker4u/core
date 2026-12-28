# Tasks · 005 `ext-media`: Post-Quantum E2EE Audio & Video

## T016 · Implement RFC 9605 `SFrame` frame-level E2EE
- **Builds on:** `T002`, `T012`
- **Allowed paths:** `pkg/ext_media/sframe*`
- **Done when:** Passes RFC 9605 test vectors, derives media keys from PQ `GroupCipher`, and rejects frames encrypted under revoked epochs.

## T017 · Implement `ext-media` datagram transport & adaptive jitter buffer
- **Needs:** `T016`
- **Builds on:** `T006`, `T007`, `T008`
- **Allowed paths:** `pkg/ext_media/**`
- **Done when:** Runs `<100 ms` HD audio/video over `pkg/p2p` UDP datagrams and low-bitrate voice fallback over `pkg/i2p_relay` datagrams without head-of-line blocking; control stream handles mute, codec negotiation, and mid-call key rotation.

## T018 · Integrate `pkg/audio` DSP adapter
- **Needs:** `T017`
- **Allowed paths:** `pkg/ext_media/audio*`
- **Done when:** `pkg/audio` VAD (`LiveVadEndpoint`), resampler, and PCM ring buffer run with zero warm heap allocations and cleanly feed `SFrame` audio packets.
