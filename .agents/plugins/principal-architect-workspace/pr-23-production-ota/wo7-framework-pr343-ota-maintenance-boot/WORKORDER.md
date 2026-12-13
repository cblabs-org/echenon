---
schema_version: 1
wo_id: WO-23.7
pr_id: PR-23
title: Framework Submodule Bump to PR
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- framework
- src/main.cpp
forbidden_files:
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/**
- include/**
- src/echenon/**
- test/**
- docs/**
- web/**
- tools/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: e1e4b7ff16b1968137c262256038b4eff639b7023bba65b31137cc5f5038aab3
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_dc90237d8e54
  commit_sha: d0613952d7d941acb96d6007ce6d6d3839905d43
  files_modified:
  - framework
  - src/main.cpp
  verification_summary: 'pio test -e native --verbose: ================ 276 test cases:
    276 succeeded in 00:00:00.434 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-23.7 — Framework Submodule Bump to PR #343 (`fb548c85`) & Dedicated OTA Maintenance Boot Adaptation

## 1. Role & Objective

Bump the `framework` git submodule from pre-merge `v1.0.1-beta.7` (`d795a9aa5ea17d139f22451fae187f139cd53b11`) to merged `cblabs-org/esp32-app-foundation` `origin/main` commit **`fb548c85bf1216b704ffb2902eeeed2fba98236a`** (PR #343, tree-identical to `v1.0.1-beta.9`, resolving `#341` & `#340`: unified Dedicated OTA Maintenance Boot `BootMode::OtaMaintenance` replacing runtime `BLEOtaMode::Pause`/`FullTeardown`). Adapt `src/main.cpp` by removing the deleted `bleManager.setOtaMode(BLEOtaMode::Pause);` call and guarding Echenon's consumer post-`app.begin(config)` initialization with `if (!app.isOtaMaintenanceBoot())`. Re-verify native unit tests (`pio test -e native --verbose`) and clean ESP32-S3 builds across all 3 targets via `pio-antigravity` MCP, recording RAM/flash/symbol deltas against the `WO-23.6` (`v1.0.1-beta.7`) baseline (`67,128 B` RAM, `1,906,499 B` flash, `13,692` symbols on `ex3-waveshare-nano`).

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `framework` (submodule gitlink bump), `src/main.cpp`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-23.7`).
2. **Submodule Checkout Command (Rule R4):** Always use `git -C framework fetch --tags origin main && git -C framework checkout fb548c85bf1216b704ffb2902eeeed2fba98236a`. NEVER run `git checkout` on the superproject or `cd framework && git checkout`. Do NOT modify any files inside `framework/`.
3. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`) — NEVER raw `pio run` or `esptool` CLI commands. NEVER flash hardware or upload filesystem in this Work Order.
4. **Size Report Order & `expectedElfSha256`:** Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf`, and pass `expectedElfSha256` to `pio_size_report` on `ex3-waveshare-nano` **before** building `-diag` and `-rig` (avoids `[ANALYSIS_ELF_MISMATCH]`).
5. **GRAVE-05 Compliance:** Preserve zero-heap static free functions `isRideActiveForOta` and `preRebootForOta` in `src/main.cpp`.
6. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.7`.

**Forbidden:** Do NOT edit `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `src/echenon/**`, `test/**`, `docs/**`, `web/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule to PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`):**
  - Run `git -C framework fetch --tags origin main && git -C framework checkout fb548c85bf1216b704ffb2902eeeed2fba98236a`.
  - Confirm `git -C framework rev-parse HEAD` equals `fb548c85bf1216b704ffb2902eeeed2fba98236a` and `git -C framework status --short` is completely clean.
  - Inspect `framework/docs/developer/adr/adr-ota-maintenance-boot.md` and `framework/modules/Application/Application.hpp` (`isOtaMaintenanceBoot()`) + `BLEManager::begin(app)` to confirm exact maintenance-boot consumer contract.
- [ ] **Adapt `src/main.cpp` for Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`):**
  - Delete `bleManager.setOtaMode(BLEOtaMode::Pause);` (line 165 — `BLEOtaMode` and `setOtaMode()` were removed in PR #343).
  - Wrap Echenon's consumer post-`app.begin(config)` initialization in `if (!app.isOtaMaintenanceBoot()) { ... }`:
    - `echenonModule.diagnostics().begin()` and `echenonModule.diagnostics().recordBoot(...)`
    - Inside `#ifdef WITH_BLE`: `bleCfg["slowRetryMs"] = 15000; bleManager.applyConfig(...)`, `echenonModule.hrmClient().setEventBus(&app.getEventBus())`, `echenonModule.hrmRepeater().subscribe(app.getEventBus())`, and `#ifdef WITH_FTMS` `ftmsServer.begin()`
    - Entire `#ifdef WITH_SESSION` block (`rideStore.begin()`, `recoverInterruptedSession()`, `ridePersistence.begin()`, `sessionManager.begin()`, uploaders `.begin()`, `uploadQueue.begin()`, and EventBus `EVENT_SESSION_TOPIC` subscriptions)
  - Keep `timeManager.begin()`, `mcpServer.begin(...)`, `bleManager.begin(app)` (which self-guards in Maintenance Boot), and `#ifdef WITH_OTA` (`otaManager.begin(app)`, `setDeferralCheck(isRideActiveForOta, nullptr)`, `setPreRebootHook(preRebootForOta, nullptr)`, `markAppValid()` — suppressed internally in Maintenance Boot) **outside** the `!app.isOtaMaintenanceBoot()` guard.
- [ ] **Run native unit tests:**
  - Verify `pio_test` (`native`, verbose) / `pio test -e native --verbose` passes (`>= 276` test cases).
- [ ] **Clean build all 3 ESP32-S3 targets via `pio-antigravity` MCP & record RAM/flash/symbol delta:**
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`.
  - Compute ELF & BIN SHA-256 and run `pio_size_report` (`ex3-waveshare-nano`, with `expectedElfSha256`) recording exact RAM bytes, Flash bytes, symbol count, and delta vs `WO-23.6` (`v1.0.1-beta.7`) baseline (`67,128 B` RAM, `1,906,499 B` flash, `13,692` symbols).
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano-diag` and `ex3-waveshare-nano-rig`, confirming zero build errors/regressions.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa wo verify WO-23.7`. Include the RAM/flash/symbol delta table in the final report.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.7` once the submodule bump, `src/main.cpp` adaptation, native unit tests (`pio test -e native --verbose`), and all 3 ESP32-S3 MCP builds (`ex3-waveshare-nano`, `-diag`, `-rig`) + `pio_size_report` succeed (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.7: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
