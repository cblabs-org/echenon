---
schema_version: 1
wo_id: WO-24.1
pr_id: PR-24
title: Framework Submodule Bump to v1.0.1-beta.10 (3cf2631485) & Offline-Capable BLE
  Role
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- framework
- src/main.cpp
- platformio.ini
forbidden_files:
- CMakeLists.txt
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
spec_hash: 59292e270a80eb3619e487adfedb265108afc10af39cd79e6f3ae2c527b3ab8a
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_1b32a1254da1
  commit_sha: 3e83b2f612814b9eeb8b4587d2157c95c4c3331f
  files_modified:
  - framework
  - platformio.ini
  - src/main.cpp
  verification_summary: 'pio test -e native --verbose: ================ 276 test cases:
    276 succeeded in 00:00:00.455 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-24.1 — Framework Submodule Bump to v1.0.1-beta.10 (`3cf2631485`) & Offline-Capable BLE Role

## 1. Role & Objective

Bump the `framework` git submodule from `fb548c85bf1216b704ffb2902eeeed2fba98236a` (PR #343) to exact upstream tag **`v1.0.1-beta.10`** (`3cf263148583e92f298a115735a077e404115b55`), which delivers upstream fixes for `#344` (`ota_check_now` offloaded to `16 KB` `ota_worker`), `#238` (`esp_ping` silent link-loss watchdog + `esp_netif` desync check), `#345` (`Application::setWifiPreconditionRole(PreconditionRole)` + `BLEManager` `_wifiCoexInhibit`), and `#346` (portal branding icon slot, `<head>` links, and auto-served consumer icon routes). Wire `app.setWifiPreconditionRole(PreconditionRole::Operational);` in `src/main.cpp` before `app.begin(config)` while preserving `!app.isOtaMaintenanceBoot()`, `slowRetryMs = 15000`, and GRAVE-05 OTA hooks. Align `platformio.ini` include paths (`-I include`) with `framework/template-app/platformio.ini` if required for `#346` `portal_assets/` resolution without altering toolchain pins or `WITH_OTA`, and verify native unit tests plus clean builds across all 3 ESP32-S3 targets via `pio-antigravity` MCP.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `framework` (submodule gitlink bump), `src/main.cpp`, `platformio.ini` (only `-I include` alignment if needed — NEVER change toolchain version `55.03.313`, `WITH_OTA`, or `SECURITY_VERSION`), and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-24.1`).
2. **Submodule Checkout Command (Rule R4):** Run `git -C framework fetch --tags origin main && git -C framework checkout 3cf263148583e92f298a115735a077e404115b55`. NEVER run `git checkout` on the superproject or `cd framework && git checkout`. Do NOT modify any files inside `framework/`.
3. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`) — NEVER raw `pio run` or `esptool` CLI commands. NEVER flash hardware or upload filesystem in this Work Order.
4. **Size Report Order & `expectedElfSha256`:** Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf`, and pass `expectedElfSha256` to `pio_size_report` on `ex3-waveshare-nano` **before** building `-diag` and `-rig` (prevents `[ANALYSIS_ELF_MISMATCH]`).
5. **GRAVE-05 Compliance & Maintenance Boot Safety:** Preserve zero-heap static free functions `isRideActiveForOta` and `preRebootForOta`, preserve `!app.isOtaMaintenanceBoot()` consumer init guarding, and preserve `slowRetryMs = 15000` in `src/main.cpp`.
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-24.1`.

**Forbidden:** Do NOT edit `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `src/echenon/**`, `test/**`, `docs/**`, `web/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule to `v1.0.1-beta.10` (`3cf263148583e92f298a115735a077e404115b55`):**
  - Run `git -C framework fetch --tags origin main && git -C framework checkout 3cf263148583e92f298a115735a077e404115b55`.
  - Confirm `git -C framework rev-parse HEAD` equals `3cf263148583e92f298a115735a077e404115b55`, `git -C framework describe --tags --exact-match` equals `v1.0.1-beta.10`, and `git -C framework status --short` is completely clean.
  - Inspect `framework/modules/Application/Application.hpp`, `framework/modules/WifiManager/WifiPreconditionContributor.hpp`, `framework/modules/WebServer/WebServer.cpp`, `framework/scripts/portalBuilder.py`, and `framework/template-app/platformio.ini` to confirm exact consumer contracts.
- [ ] **Enable offline-capable BLE in `src/main.cpp`:**
  - Call `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` (right beside `app.disableDefaultAppTab();` prior to `FrameworkConfig config;` / `app.begin(config)`).
  - Verify `PreconditionRole` is cleanly in scope via `#include "AppFoundation.h"`.
  - Preserve `!app.isOtaMaintenanceBoot()` consumer initialization guarding, `bleCfg["slowRetryMs"] = 15000`, `otaManager.setDefaultAutoCheck(true)` / `setDefaultCheckOnBoot(false)`, and GRAVE-05 `isRideActiveForOta` / `preRebootForOta` hooks.
- [ ] **Verify `platformio.ini` include paths for `#346`:**
  - Compare `platformio.ini` against `framework/template-app/platformio.ini` and `framework/scripts/portalBuilder.py` (`AppendUnique(CPPPATH=...)`).
  - Only if needed for `WebServer.cpp` `#if __has_include("portal_assets/...")` resolution or native/static tooling parity, add `-I include` to `[env:echenon_base]`. Do **NOT** add `-I include` before `-I framework/test/stubs/platform` in `[env:native]` (omit `-I include` from `[env:native]` or place it strictly after `-I framework/test/stubs/platform`, since `portalBuilder.py` does not run in `[env:native]` and `framework/test/stubs/platform/portal_assets/` provides native stubs).
  - Do **NOT** modify toolchain pins (`55.03.313`), `-D WITH_OTA`, `-DSECURITY_VERSION=1`, or `lib_deps`.
- [ ] **Run native unit tests:**
  - Run `pio_test` (`native`, verbose) and confirm all existing tests (`>= 276` test cases) pass with zero regressions.
- [ ] **Clean build all 3 ESP32-S3 targets via `pio-antigravity` MCP & record baseline sizes:**
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`.
  - Compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf` and run `pio_size_report` on `ex3-waveshare-nano` with `expectedElfSha256`, recording RAM bytes, Flash bytes, symbol count, and delta vs `PR-23` `WO-23.7` (`67,248 B` RAM, `1,908,519 B` flash, `13,689` symbols).
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano-diag` and `ex3-waveshare-nano-rig`, confirming all 3 targets compile cleanly.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and call `pa_wo_verify` (or `pa wo verify WO-24.1`), including the RAM/flash/symbol delta table in the final message.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-24.1`) once the submodule bump, `src/main.cpp` change, `pio_test` (`native`), and all 3 ESP32-S3 `pio_build` + `pio_size_report` checks pass.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
