---
schema_version: 1
wo_id: WO-23.4
pr_id: PR-23
title: Documentation Sync (SPEC.md, README.md, CHANGELOG.md, docs/)
complexity: standard
status: PENDING
allowed_files:
- SPEC.md
- README.md
- CHANGELOG.md
- docs/
forbidden_files:
- framework/**
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/**
- include/**
- src/**
- test/**
- web/**
- tools/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: c337d006c38f3044a5d9494ae052dfebf0819a8d01777c18e798a3027d0a85a8
completion: null
---

# WO-23.4 — Documentation Sync (`SPEC.md`, `README.md`, `CHANGELOG.md`, `docs/`)

## 1. Role & Objective

Update `SPEC.md`, `README.md`, `CHANGELOG.md`, and `docs/` (including `docs/beta-build-guide.md`) to reflect the `framework` bump to **`v1.0.1-beta.7`** (`d795a9aa`, closing `#336`/`#337`/`#339`/`#340` and `AuditModule::auditSync()` UAF), enabled production signed HTTPS Pull-OTA (`WITH_OTA`), active-ride deferral (`#226`), the data-backed `BLEOtaMode` coexistence policy (`#230`), PSRAM lwIP/mbedTLS offload (`#321`), static flash-resident MCP schemas (`#320`), the RSA-2048 release workflow, Track 3 E2E evidence on `v1.0.1-beta.7` (`WO-23.3`; prior `919eb4ce` `v0.3.0-dev.52`/`dev.53` runs void), and closure of the remaining `WITH_OTA` half of `PR-04a`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `SPEC.md`, `README.md`, `CHANGELOG.md`, files under `docs/`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-23.4`).
2. **Evidence Grounding:** Only cite measured RAM/flash/soak figures and `BLEOtaMode` benchmark outcomes actually recorded in `WO-23.1`–`WO-23.6` and `docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` (captured on `v1.0.1-beta.7` `d795a9aa`; prior `919eb4ce` / `v0.3.0-dev.52`–`dev.53` evidence is void).
3. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.4`.

**Forbidden:** Do NOT edit `framework/**`, `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `src/**`, `test/**`, `web/**`, or `tools/**`.

## 3. Line-Item Instructions

- [ ] **Sync `SPEC.md`:**
  - Update §3.5 (`src/main.cpp` OTA wiring: `FrameworkConfig` `otaPublicKey`/`otaManifestUrl`/`otaReleaseNotesUrl`, `setDefaultAutoCheck(true)`, `setDefaultCheckOnBoot(false)`, `setDeferralCheck`, `setPreRebootHook`, `BLEOtaMode`).
  - Update §8.5 (replace legacy "`OTA is manual-only` / `autoCheck = false` until `#226`" prose with the shipped `#226` / `#230` / `#321` architecture: daily `03:00` auto-check with `checkOnBoot=false`, `isRideActiveForOta` veto, `BLEOtaMode` coexistence & measured DRAM headroom, PSRAM TLS/lwIP offload, Gate 1–3 verification, and Track 3 soak metrics).
  - Update §12 / §15 (`WITH_OTA` enabled in `platformio.ini`, `SECURITY_VERSION=1`, Track 3 E2E verification, and `PR-04a` completion).
- [ ] **Sync `README.md` and `docs/`:**
  - Remove `"WITH_OTA Disabled in v0.3.0-beta.1"` restriction in `README.md` and `docs/beta-build-guide.md`; document wireless signed HTTPS Pull-OTA + manual portal upload alongside `SW0` USB-C flashing, update the `framework` submodule version note, and document the RSA-2048 `deploy_release.py` workflow.
  - Grep `docs/` for any remaining stale `WITH_OTA` disabled / `autoCheck = false` references and update consistently.
- [ ] **Sync `CHANGELOG.md` (`## [Unreleased]`):**
  - Record all `PR-23` deliverables (`framework` bump to `v1.0.1-beta.7` / `d795a9aa`, Gate 3 `CMakeLists.txt`, `WITH_OTA` enabled, PSRAM TLS/lwIP offload, RSA-2048 keys, active-ride deferral + pre-reboot hook, data-backed `BLEOtaMode`, flash-resident MCP schemas `#320`, native unit tests, and Track 3 E2E verification on `v1.0.1-beta.7` closing `PR-04a`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.4` (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.4: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
