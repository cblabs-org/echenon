# docs (History)

## Invariants & contracts

### [docseed-1c2127a7] [`SPEC.md`](../SPEC.md), [`README.md`](../README.md), [`CONTRIBUTING.md`](../CONTRIBUTING.md), [`CHANGELOG.md`](../CHANGELOG.md) (`## [Unreleased]` — no `## [1.0.0]` release header cut prematurely), [`docs/upstream-ble-without-wifi-assessment.md`](upstream-ble-without-wifi-assessment.md) (`#345` marked **RESOLVED**), [`docs/beta-build-guide.md`](beta-build-guide.md), [`docs/hardware_specifica...
`invariant · kind: semantic · anchors: SPEC.md, README.md, CONTRIBUTING.md, CHANGELOG.md, docs/upstream-ble-without-wifi-assessment.md, docs/beta-build-guide.md · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-1d9ac9df] **5.2** Publish the GitHub Pre-Release for tag `v0.3.0-beta.1` using the [`CHANGELOG.md`](../CHANGELOG.md) `v0.3.0-beta.1` notes, attaching the pre-built `ex3-waveshare-nano` firmware binary (`firmware.bin`), `partitions.bin`, `bootloader.bin`, and pointing builders to [`docs/beta-build-guide.md`](beta-build-guide.md).
`invariant · kind: semantic · anchors: CHANGELOG.md, docs/beta-build-guide.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-1e97833c] Standalone v1 Passive Tap Board beta builder guide (`v0.3.0-beta.1`): [`docs/beta-build-guide.md`](docs/beta-build-guide.md)
`invariant · kind: semantic · anchors: docs/beta-build-guide.md · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-244563ea] **3.1** Review the Principal Architect Step 6A Cold-Firewall Audit report and this release audit (`docs/release-audit-v0.3.0-beta.1.md`).
`invariant · kind: semantic · anchors: docs/release-audit-v0.3.0-beta.1.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-62da0984] OTA is manual-only until framework issue #226 lands (§8.5). For **`v0.3.0-beta.1`**, `WITH_OTA` is intentionally omitted/disabled in `platformio.ini` while framework OTA undergoes stabilisation; beta firmware updates are performed over **USB-C** with the mechanical `SW0` `VIN`/`USB-C` interlock set to USB ([`docs/beta-build-guide.md`](docs/beta-build-guide.md)).
`invariant · kind: semantic · anchors: platformio.ini, docs/beta-build-guide.md · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-640a6948] **Installed Hardware:** Soldered v1 Passive Tap Board (`ex3-waveshare-nano`, Waveshare ESP32-S3-Nano) per DR-1 / [`docs/hardware_specification.md`](../../hardware_specification.md#L604-L736) and [`docs/beta-build-guide.md`](../../beta-build-guide.md)
`invariant · kind: semantic · anchors: docs/hardware_specification.md, docs/beta-build-guide.md · source_doc: docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md · evidence: doc:docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md`

### [docseed-6845bc7a] **Evidence:** [`docs/release-audit-v0.3.0-beta.1.md`](../../release-audit-v0.3.0-beta.1.md#L17) & [`C08-20261024-ftms-verification.md`](../C08-20261024-ftms-verification.md#L20-L22).
`invariant · kind: semantic · anchors: docs/release-audit-v0.3.0-beta.1.md · source_doc: docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md · evidence: doc:docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md`

### [docseed-8e42800f] [`docs/beta-build-guide.md`](beta-build-guide.md) — Standalone v1 Passive Tap Board builder guide with BOM (`C1 ×5` 100 nF ceramic decoupling errata synchronized with [`docs/hardware_specification.md`](hardware_specification.md)), netlist, stripboard assembly, and `SW0` (`VIN`) safety interlock instructions (`29,695 B`).
`invariant · kind: semantic · anchors: docs/beta-build-guide.md, docs/hardware_specification.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-b2888efc] Development rationale: [`docs/implementation-strategy.md`](docs/implementation-strategy.md)
`invariant · kind: semantic · anchors: docs/implementation-strategy.md · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-e3c9185d] [`docs/encoder-resistance-analysis.md`](encoder-resistance-analysis.md) — signal quality, calibration, cam model
`invariant · kind: semantic · anchors: docs/encoder-resistance-analysis.md · source_doc: docs/mitm-encoder-design-notes.md · evidence: doc:docs/mitm-encoder-design-notes.md`
