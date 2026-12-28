# Plan · 006 Production Hardening: Audited PQ FFI, C-ABI + `i2pd`, Leak Audit & PQ-MLS

1. Implement `Crypto.Audited` FFI layer over OpenSSL 3.5+ and run the full test suite against both `PureBlood` and `Audited` layers.
2. Build `pkg/ffi` (`@export` C ABI) and verify from C and Rust host harnesses connected to `i2pd`.
3. Add automated clearnet-leak & SAMv3 fuzzing CI gates.
4. Implement `GroupCipher` v0.2 (`PQ-MLS` RFC 9420 TreeKEM) and benchmark 500-member simulated I2P room key rotation.
