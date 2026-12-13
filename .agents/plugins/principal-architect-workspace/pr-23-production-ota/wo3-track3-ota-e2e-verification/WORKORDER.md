---
schema_version: 1
wo_id: WO-23.3
pr_id: PR-23
title: Track 3 On-Device E2E Verification (ex3-waveshare-nano) — Dedicated OTA Maintenance
  Boot
complexity: interactive
depends_on: []
status: COMPLETED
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
spec_hash: e27fab9bdf45eed6460ed722edad8d1c839abebc23f3b3a95b41f6d6b268ae46
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_33046223e9c2
  commit_sha: af56292c6eb1fcf5a3f0cf32c80e99ff7c380c3a
  files_modified:
  - docs/measurements/phase3/evidence/pr23-ota-e2e-serial.log
  - docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md
  verification_summary: 'pio test -e native --verbose: ================ 276 test cases:
    276 succeeded in 00:00:00.450 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-23.3 — Track 3 On-Device E2E Verification (`ex3-waveshare-nano`) — Dedicated OTA Maintenance Boot

## 1. Role & Objective

Execute **Track 3** of `framework/docs/developer/ota-e2e-test-plan.md` from **Phase 0** on `ex3-waveshare-nano` running `framework` **PR #343** (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`, landed by `WO-23.7`) under Echenon's full production workload (Wi-Fi + BLE FTMS/HR peripheral+central + Portal WebSocket `/ws/echenon/live` + Session/Uploaders + `OTAUpdateManager`). Verify Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, `#341`/`#340`), `Normal` vs `OtaMaintenance` DRAM headroom delta (+~70 KB), `OtaBootResult` failure/timeout recovery back to `BootMode::Normal`, active-ride deferral (`#226`), and 5-minute stability soaks on both `app0` and `app1`, committing captured evidence under `docs/measurements/phase3/evidence/`.

> **Charter Amendment History:**
> - **2026-12-07 (`919eb4ce` -> `beta.6`):** Prior `v0.3.0-dev.52`/`dev.53` runs (`#336`/`#337`) voided.
> - **2026-12-13 (`beta.6` -> `beta.7` -> PR #343 `fb548c85`):** `beta.6` hit `#340` deadlock and `beta.7` exposed `BLEStack::deinit()` `s_serverCallbacks` UAF during runtime `FullTeardown`; upstream PR #343 replaced runtime BLE teardown (`BLEOtaMode::Pause`/`FullTeardown`) with unified Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`). Execute clean Track 3 verification on `fb548c85` using fresh tags starting at **`v0.3.0-dev.60+`** and staging directory `tmp/track3-pr343/`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify/create files under `docs/measurements/phase3/evidence/`, optionally adjust consumer maintenance-boot guarding in `src/main.cpp` if on-device verification surfaces an issue, and update Part II of this `WORKORDER.md` via `pa wo verify WO-23.3`.
2. **Hardware Power Interlock (`SW0`):** Confirm `SW0` (`VIN`) is **OFF** while USB-C is connected, and unplug USB-C before switching `SW0` to **BIKE / VIN-ON**. Never fabricate unmeasured telemetry or logs.
3. **Rule 03 Versioning Policy (`.agents/rules/03-versioning.md`):** Always follow `Tag (v0.X.Y-dev.N) -> pio_clean -> pio_build -> pio_flash` before every hardware upload; NEVER create `beta` or `stable` tags without explicit user approval.
4. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`, `pio_test`) — NEVER raw `pio` or `esptool` CLI commands. NEVER call `deploy_release.py --build` (build with `pio_clean` + `pio_build` via MCP first, then invoke `deploy_release.py --local` without `--build`).
5. **Single-Repo `main` Manifest Workflow & Release Staging Hygiene:**
   - Clear stale `*.bin`, `*.sig`, and `*.sha256` from `./release/` before every `--local` deploy (`create_release()` globs all assets in `./release/`).
   - Use a clean `main` git worktree/clone (`tmp/releases-main`) via `--releases-dir tmp/releases-main --repo cblabs-org/echenon` and `key-manager:run_with_credential` (`echenon-ota-signing-passphrase` -> `OTA_SIGN_PASS`) with `--passphrase-env OTA_SIGN_PASS` so `manifest.json` + `manifest.json.sig` publish to `main` without polluting `feat/pr-23-production-ota`.
   - Do NOT curl `manifest.json` right before pushing; after pushing, wait for `raw.githubusercontent.com` Fastly CDN `x-cache: MISS` (300 s TTL) or updated version before triggering `/api/ota/check`.
6. **`pa wo verify` Hygiene:** Clean up `tmp/releases-main`, `tmp/track3*`, and `./release/`, and leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.3`.

**Forbidden:** Do NOT edit `framework/**`, `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `src/echenon/**`, `test/**`, `web/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Phase 0 — Baseline Flash (`app0`, Version A `v0.3.0-dev.60` on PR #343 `fb548c85`):**
  - Tag fresh `v0.3.0-dev.60` on `HEAD` (post-`WO-23.7`), push tag, run `pio_clean` + `pio_build` (`ex3-waveshare-nano`), flash via `pio_flash`, and capture continuous serial via `pio_serial_monitor`.
  - Confirm `/api/system` (`firmware_version == "0.3.0-dev.60"`, `ota_running_partition == "app0"`, `heap_free`, `heap_max_alloc`, `psram_free`), `POST /api/ota {"action":"status"}` (normal boot mode, `bleInUse` / DRAM baseline), `/api/ble/status == Active`, and `/ws/echenon/live` live 2 Hz frames into `tmp/track3-pr343/`. (Skip triggering rollback in Phase 0 if `app1` holds a prior non-empty image and document cleanly.)
- [ ] **Test 1 — Manual Signed Push-OTA via Dedicated OTA Maintenance Boot (`app0` `dev.60` -> `app1` `dev.61`):**
  - Build & sign Version B (`v0.3.0-dev.61`, `release/firmware-ex3-waveshare-nano.bin` + `.sig`).
  - **Normal-Boot Gate:** Confirm manual push upload in `BootMode::Normal` is rejected with **`HTTP 409`** (`ota_boot_required`).
  - **Prepare Upload -> `UploadWindow`:** Call `POST /api/ota {"action":"prepareUpload"}` -> device reboots into `BootMode::OtaMaintenance` (`bleInUse() == false`, consumer modules skipped, `markAppValid()` suppressed). Measure internal DRAM headroom vs `BootMode::Normal` baseline (+~70 KB expected).
  - **Negative Cases + `OtaBootResult` Recovery:**
    - Missing sig -> `HTTP 400`, verify `OtaBootResult` return to `BootMode::Normal` with BLE `Active`.
    - Corrupted 256-byte zero sig -> `HTTP 403`, verify `OtaBootResult` return to `BootMode::Normal` on `app0` (`0.3.0-dev.60`) with BLE `Active`.
  - **Valid Signed Upload:** Re-enter `prepareUpload` -> upload valid `.bin` + `.sig` -> `HTTP 200`, RSA-2048 verified, reboots into `app1` (`0.3.0-dev.61`) in `BootMode::Normal`, `markAppValid()` blesses only in `BootMode::Normal`, BLE `Active` + `/ws/echenon/live` recover cleanly.
- [ ] **Test 2 — Verified Rollback (`app1` `dev.61` -> `app0` `dev.60`):**
  - Missing/wrong confirm (`"yes"`) -> `HTTP 403`.
  - Valid `{"action":"rollback","confirm":"ROLLBACK"}` -> `HTTP 200`, `preRebootForOta` runs, reverts to `app0` (`0.3.0-dev.60`), BLE/Wi-Fi/config intact.
- [ ] **Test 3 — Two-Step Live HTTPS Pull-OTA via Dedicated OTA Maintenance Boot (`app0` `dev.60` -> `app1` `dev.61`, plus Failure/Timeout Recovery):**
  - Publish Version B (`v0.3.0-dev.61`) via clean `main` worktree `tmp/releases-main` + `deploy_release.py --local` (`--passphrase-env OTA_SIGN_PASS`), wait for CDN `x-cache: MISS` / updated manifest.
  - **Step 1:** `POST /api/ota/check` (non-flashing, `update_available: true`).
  - **Step 2:** `POST /api/ota {"action":"install"}` -> returns **`HTTP 202`**, reboots into `BootMode::OtaMaintenance` (`bleInUse() == false`, +~70 KB DRAM headroom), downloads over live HTTPS (`esp_crt_bundle`), validates Gate 3 + SHA-256 + RSA-2048, boots into `app1` (`0.3.0-dev.61`) in `BootMode::Normal`, blesses via `markAppValid()`, and recovers BLE `Active` + `/ws/echenon/live`.
  - **Failure / Timeout `OtaBootResult` Recovery:** Verify maintenance-boot failure or `UploadWindow` timeout recovery (per `ota-e2e-test-plan.md`) cleanly records `OtaBootResult` and returns to `BootMode::Normal` with BLE `Active` + `/ws/echenon/live` intact.
- [ ] **Test 4 — Active-Ride Deferral Veto Verification (`#226`) & Phase 6 Observability Spot-Checks:**
  - Confirm `isRideActiveForOta` defers unattended auto-OTA cleanly (`OTAState::Idle`, zero error state) when session is `ACTIVE`/`PAUSED`, cadence `> 0` RPM, or `uploadQueue` has an active upload in flight — while manual check/install bypasses deferral.
  - Spot-check `GET /api/system/audit`, `updatesEnabled=false` guard (restore `true` afterward), and MCP `ota_check_now` / `ota_get_status`.
- [ ] **Test 5 — Dual-Partition 5-Minute Stability Soaks (`app0` & `app1`):**
  - Run 5-minute full-workload coexistence soaks (Wi-Fi + BLE FTMS/HR peripheral+central + `/ws/echenon/live` + `SessionManager`/uploaders + `OTAUpdateManager`) on **both `app0` and `app1`** (zero reboots/TWDT resets, zero BLE/WS faults, steady internal DRAM & PSRAM).
- [ ] **Commit Evidence:**
  - Author `docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` (and redacted serial logs) containing the `Normal` vs `OtaMaintenance` DRAM delta table, curl/WS transcripts, `OtaBootResult` recovery verification, deferral verification, Phase 6 spot-checks, and dual-partition 5-minute soak telemetry.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.3` once all Track 3 phases and soaks are complete (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.3: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
