---
schema_version: 1
wo_id: WO-23.3
pr_id: PR-23
title: Track 3 On-Device E2E Verification (ex3-waveshare-nano) & Coexistence Benchmark
complexity: interactive
status: PENDING
allowed_files:
- src/main.cpp
- docs/measurements/phase3/evidence/
forbidden_files:
- framework/**
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/**
- include/**
- src/echenon/**
- test/**
- web/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
- key-manager
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 330c7cc8e4765ac685f88478322d429cd0a86c8ce06f39be40674ed800637e0c
completion: null
---

# WO-23.3 — Track 3 On-Device E2E Verification (`ex3-waveshare-nano`) & Coexistence Benchmark

## 1. Role & Objective

Execute **Track 3** of `framework/docs/developer/ota-e2e-test-plan.md` from **Phase 0** on `ex3-waveshare-nano` running `framework` **`v1.0.1-beta.7`** (`d795a9aa5ea17d139f22451fae187f139cd53b11`, upstream PR #342 fixing `#340`, landed by `WO-23.6`) under Echenon's full production workload (Wi-Fi + BLE FTMS/HR peripheral+central + Portal WebSocket `/ws/echenon/live` + Session/Uploaders + `OTAUpdateManager`), benchmark `BLEOtaMode::Pause` vs `BLEOtaMode::FullTeardown` (`#230` & `#340`) to lock the data-backed default in `src/main.cpp` if needed, run 5-minute stability soaks on both `app0` and `app1`, and commit captured evidence under `docs/measurements/phase3/evidence/`.

> **Charter Amendment Notices:**
> - **2026-12-07:** Prior Track 3 evidence captured on `919eb4ce` (`v0.3.0-dev.52`/`v0.3.0-dev.53`, `#336`/`#337`) is **void**.
> - **2026-12-13:** Framework bumped to **`v1.0.1-beta.7`** (`d795a9aa`) after `v1.0.1-beta.6` (`v0.3.0-dev.54`–`dev.56`) passed Tests 1, 2, 3A (`Pause`), and 5A (`app1` soak) but hit upstream `#340` (`BLEOtaMode::FullTeardown` deadlock during active `hr_client` central reconnect). Execute clean Track 3 verification on `v1.0.1-beta.7` using fresh tags starting at **`v0.3.0-dev.57+`** (verifying `#340` `FullTeardown` + abort-recovery reboot alongside full Track 3 E2E).

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify/create files under `docs/measurements/phase3/evidence/`, optionally update `bleManager.setOtaMode(...)` / `setOtaTeardownThresholdBytes(...)` in `src/main.cpp` if the benchmark dictates changing the default from `Pause`, and update Part II of this `WORKORDER.md` via `pa wo verify WO-23.3`.
2. **Hardware Power Interlock (`SW0`):** Confirm with the user that `SW0` (`VIN`) is **OFF** before connecting USB-C, and confirm USB-C is unplugged before switching `SW0` to **BIKE / VIN-ON**. Never fabricate unmeasured telemetry or logs.
3. **Rule 03 Versioning Policy (`.agents/rules/03-versioning.md`):** Always follow `Tag (v0.X.Y-dev.N) -> pio_clean -> pio_build -> pio_flash` before every hardware upload; NEVER create `beta` or `stable` tags without explicit user approval.
4. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`, `pio_test`) — NEVER raw `pio` or `esptool` CLI commands. NEVER call `deploy_release.py --build` (build with `pio_clean` + `pio_build` via MCP first, then invoke `deploy_release.py --local` without `--build`).
5. **Single-Repo `main` Manifest Workflow & Release Staging Hygiene:**
   - Clear stale `*.bin`, `*.sig`, and `*.sha256` from `./release/` before every `--local` deploy (`create_release()` globs all assets in `./release/`).
   - Use a clean `main` git worktree (`tmp/releases-main`) via `--releases-dir tmp/releases-main --repo cblabs-org/echenon` and `key-manager:run_with_credential` (`echenon-ota-signing-passphrase` -> `OTA_SIGN_PASS`) with `--passphrase-env OTA_SIGN_PASS` so `manifest.json` + `manifest.json.sig` publish to `main` without polluting `feat/pr-23-production-ota`.
   - Do NOT curl `manifest.json` right before pushing; after pushing, wait for `raw.githubusercontent.com` Fastly CDN `x-cache: MISS` (300 s TTL) before triggering `/api/ota/check`.
6. **`pa wo verify` Hygiene:** Clean up `tmp/releases-main` and temporary files, and leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.3`.

**Forbidden:** Do NOT edit `framework/**`, `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `src/echenon/**`, `test/**`, `web/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Phase 0 — Baseline Flash (`app0`, Version A on `v1.0.1-beta.7`):**
  - Tag fresh `v0.3.0-dev.57` (or next sequential `v0.3.0-dev.N` >= `57`) on `HEAD` (post-`WO-23.6` `v1.0.1-beta.7` `d795a9aa`), push tag, run `pio_clean` + `pio_build` (`ex3-waveshare-nano`), flash via `pio_flash`, and capture continuous serial via `pio_serial_monitor`.
  - Confirm `/api/system` (`firmware_version` == tag, `ota_running_partition == "app0"`, `heap_free`, `dram_max_alloc`, `psram_free`), `/api/ble/status == Active`, and `POST /api/ota {"action":"rollback","confirm":"ROLLBACK"}` -> `HTTP 409` (skip triggering rollback if `app1` holds a prior non-empty image from earlier test runs and document clearly).
- [ ] **Test 1 — Manual Signed Push-OTA (`app0` -> `app1`, Phase 1):**
  - Build & sign Version B (`release/firmware-ex3-waveshare-nano.bin` + `.sig`).
  - Missing sig -> `HTTP 400` (`"Signature file required"`), BLE returns to `Active`.
  - Corrupted 256-byte zero sig -> `HTTP 403`, stays on `app0` (Version A), BLE resumes `Active`.
  - Immediate valid retry **without reboot** -> `HTTP 200`, RSA-2048 verified, boots `app1` (Version B), `markAppValid()` succeeds, BLE & `/ws/echenon/live` recover cleanly.
- [ ] **Test 2 — Verified Rollback (`app1` -> `app0`, Phase 2):**
  - Missing/wrong confirm (`"yes"`) -> `HTTP 403`.
  - Valid `{"action":"rollback","confirm":"ROLLBACK"}` -> `HTTP 200`, `preRebootForOta` runs, reverts to `app0` (Version A), BLE/Wi-Fi/config intact.
- [ ] **Test 3 — Two-Step Live HTTPS Pull-OTA (`Pause` vs `FullTeardown`, Phases 3 & 4):**
  - Publish Version B via clean `main` worktree `tmp/releases-main` + `deploy_release.py --local` (`--passphrase-env OTA_SIGN_PASS`), wait for CDN `x-cache: MISS`.
  - **`BLEOtaMode::Pause` (`app0` -> `app1`):** `POST /api/ota/check` (non-flashing) -> `POST /api/ota {"action":"install"}`, capture internal DRAM (`free` / `max_alloc`) & PSRAM telemetry, verify Gate 3, SHA-256, RSA-2048, boot into `app1`, and BLE `Active` + `/ws/echenon/live` recovery.
  - **`BLEOtaMode::FullTeardown` (`app1` -> `app0`):** switch `ble.otaMode = "full_teardown"` & `otaTeardownThresholdBytes = 0` via `/api/config/backup` + `/api/config/restore`, publish Version C, install, verify `performOtaFullTeardown_()` DRAM reclaim (~45–50 KB) and post-reboot BLE `Active` recovery.
  - **Phase 4C Abort-After-Teardown Recovery Reboot:** force post-`OTA_PREPARING` abort under `FullTeardown` and confirm clean recovery reboot with BLE `Active`.
  - Compare `Pause` vs `FullTeardown` telemetry; if `FullTeardown` is required or superior, update `bleManager.setOtaMode(...)` / `setOtaTeardownThresholdBytes(...)` in `src/main.cpp`, tag, rebuild, and flash.
- [ ] **Test 4 — Active-Ride Deferral Veto Verification (`#226`):**
  - Confirm `isRideActiveForOta` defers unattended auto-OTA cleanly (`OTAState::Idle`, zero error state) when session is `ACTIVE`/`PAUSED`, cadence `> 0` RPM, or `uploadQueue` has an active upload in flight — while manual check/install bypasses deferral.
- [ ] **Test 5 — Dual-Partition 5-Minute Stability Soaks (`app0` & `app1`):**
  - Run 5-minute full-workload coexistence soaks (Wi-Fi + BLE FTMS/HR peripheral+central + `/ws/echenon/live` + `SessionManager`/uploaders + `OTAUpdateManager`) on **both `app0` and `app1`** (zero reboots/TWDT resets, zero BLE/WS faults, steady internal DRAM & PSRAM).
- [ ] **Commit Evidence:**
  - Author `docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` (and redacted serial logs) containing the `Pause` vs `FullTeardown` benchmark table, curl transcripts, deferral verification, and dual-partition 5-minute soak telemetry.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.3` once all Track 3 phases and soaks are complete (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.3: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
