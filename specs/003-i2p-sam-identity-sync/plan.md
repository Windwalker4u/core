# Plan · 003 Pure-Blood I2P SAMv3.3 Transport, `ext-identity`, `ext-dm` & `ext-sync`

1. Implement sans-I/O SAMv3.3 line protocol parser/encoder with `std.Tape` fuzzing in `pkg/i2p_sam`.
2. Implement `linear struct SamSession` over `std.sys.Net` + `std.sys.Poll` (loopback-only enforcement) supporting SAMv3.3 `PRIMARY` + `STREAM` + `DATAGRAM` subsessions.
3. Implement `pkg/ext_identity` (encrypted keystore + persistent `.b32.i2p` identity + warmup state machine).
4. Implement `pkg/ext_dm` and `pkg/ext_sync` (`pkg/bsqlite` encrypted persistence + replay protection).
