# Tasks · 004 `ext-rooms`, `ext-directory`, Offline Reconciliation & `ext-files`

## T012 · Implement `ext-rooms` (`bc/rooms/1`): `.b32.i2p` invites, Merkle DAG & Sender Keys
- **Builds on:** `T009`, `T011`
- **Allowed paths:** `pkg/ext_rooms/**`
- **Done when:** Private rooms create/verify signed `bloodchat://join/...` invites referencing `.b32.i2p` peers, merge concurrent DAG branches deterministically, and rotate Sender Keys on revocation so excluded peers fail AEAD auth.

## T013 · Add Bloom / Merkle prefix set reconciliation to `ext-sync`
- **Needs:** `T012`
- **Allowed paths:** `pkg/ext_sync/**`
- **Done when:** Reconnecting I2P peers catch up on 1,000+ missed encrypted events in <= 2 round trips without re-sending already-stored events.

## T014 · Implement `ext-directory` (`bc/directory/1`) & `ext-files` (`bc/files/1`)
- **Builds on:** `T006`, `T012`
- **Allowed paths:** `pkg/ext_directory/**`, `pkg/ext_files/**`
- **Done when:** Signed `.i2p` public room directories parse/verify cleanly, and chunked E2EE file transfers resume cleanly after simulated I2P tunnel rebuilds and verify `BLAKE2b-256` root hashes.

## T015 · I2P-aware `SimNet` suite & `pkg/verify` model-checking proofs
- **Needs:** `T012`, `T013`
- **Allowed paths:** `pkg/core/sim*`, `pkg/ext_rooms/*_tests.blood`
- **Done when:** 25-peer simulated I2P latency/tunnel-drop/rejoin/revocation tests converge identically from fixed seeds, and `pkg/verify` passes membership & key-rotation invariants.
