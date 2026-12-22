# docs/measurements/phase3/evidence (History)

## Invariants & contracts

### [docseed-0acce697] Verify signed wireless OTA (pull + portal upload via `BootMode::OtaMaintenance`) and rollback (`PR-23` Track 3 E2E, [`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)) before permanently sealing the housing
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · source_doc: docs/hardware_specification.md · evidence: doc:docs/hardware_specification.md`

### [docseed-0ed4c8a8] Report: [`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`](pr23-ota-e2e-verification.md)
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

### [docseed-13501a2c] **Redacted Serial Log:** [`pr23-ota-e2e-serial.log`](pr23-ota-e2e-serial.log)
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr23-ota-e2e-serial.log · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

### [docseed-1e1bbe00] **Committed Phase 3 Baseline (`v0.3.0-dev.45`, [`docs/measurements/phase3/evidence/pr21-wahoo-verification.md`](measurements/phase3/evidence/pr21-wahoo-verification.md#L79-L83)):**
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr21-wahoo-verification.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-59d62884] **Measured `Normal` vs `OtaMaintenance` DRAM headroom** (`ex3-waveshare-nano`, [`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`](docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md)): `UploadWindow` gains **`+93,344 B` (`+91.2 KiB`)** steady free internal DRAM (`76,783 B → 170,127 B`) and **`2.97x`** largest contiguous block (`31,744 B → 94,208 B`); during live H...
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-b06cd1bb] [`docs/measurements/phase3/evidence/pr21-wahoo-verification.md`](measurements/phase3/evidence/pr21-wahoo-verification.md) (`v0.3.0-dev.45`) — Triple-sink (`Strava`, `Intervals.icu`, `Wahoo Cloud`) registration, OAuth2 128-bit state nonce generation, gzipped portal asset serving (`ETag` + `Content-Encoding: gzip`), and runtime memory stability (`dram_free = 102,895 B`, `dram_min = 60,844 B`, `...
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr21-wahoo-verification.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-be34ad53] Redacted Serial Log: [`docs/measurements/phase3/evidence/pr23-ota-e2e-serial.log`](pr23-ota-e2e-serial.log)
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr23-ota-e2e-serial.log · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

### [docseed-f0fbc2d4] [`docs/measurements/phase3/evidence/pr19-hardware-verification.md`](measurements/phase3/evidence/pr19-hardware-verification.md) (`v0.3.0-dev.44`) — Dual-sink (`StravaUploader` + `IntervalsIcuUploader`) pipeline, LittleFS `/littlefs` (2.75 MB) & `/config` (1.0 MB) mounts, `KeyManager` + `DeviceCrypto` keystore, and BLE HR/FTMS coexistence verified.
`invariant · kind: semantic · anchors: docs/measurements/phase3/evidence/pr19-hardware-verification.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`
