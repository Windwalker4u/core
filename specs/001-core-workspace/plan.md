# Plan · 001 Core Workspace & Service Boundaries

1. Create `workspace.blood` and skeleton `package.blood` manifests for core and extension packages.
2. Define `pkg/crypto` service traits and `Crypto.PureBlood` dev adapter backed by `std.crypto` (with a stubbed/testable `ML-KEM-768` interface ready for Phase 1 vectors).
3. Define `pkg/core` sans-I/O `Transport`, `Store`, and `Extension` interfaces plus `MemStore`.
4. Add smoke tests verifying `blood test`, `blood check`, and `blood lint` pass across the workspace.
