---
schema_version: 1
wo_id: WO-23.2
pr_id: PR-23
title: OTA Application Wiring, Active-Ride Deferral, BLE Coexistence & Flash-Resident
  MCP Schemas
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- src/main.cpp
- src/echenon/EchenonModule.h
- src/echenon/EchenonModule.cpp
- test/test_native/
forbidden_files:
- framework/**
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/**
- include/**
- web/**
- docs/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 71727fda383a9d10354ec3ce87f18f853bca6d9aa181359fb005838804128cff
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_07be1798212e
  commit_sha: 40e2cd51e47c8671fa0573bc9acdce5f898d1785
  files_modified:
  - src/echenon/EchenonModule.cpp
  - src/echenon/EchenonModule.h
  - src/main.cpp
  - test/test_native/test_ota_deferral_and_mcp.cpp
  verification_summary: 'pio test -e native --verbose: ================ 276 test cases:
    276 succeeded in 00:00:00.431 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-23.2 — OTA Application Wiring, Active-Ride Deferral, BLE Coexistence & Flash-Resident MCP Schemas

## 1. Role & Objective

Wire production signed HTTPS Pull-OTA (`OTAUpdateManager`), single-repo `FrameworkConfig`, active-ride deferral (`isRideActiveForOta`), `preRebootForOta`, and initial `BLEOtaMode::Pause` coexistence in `src/main.cpp`; migrate all 5 parameterized MCP tools in `src/echenon/EchenonModule.cpp` from heap `JsonDocument` schemas to static flash-resident `constexpr char[]` JSON Schema literals (`#320`); add native unit tests in `test/test_native/`; and verify native tests + clean ESP32-S3 builds across all 3 environments.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `src/main.cpp`, `src/echenon/EchenonModule.h`, `src/echenon/EchenonModule.cpp`, files under `test/test_native/`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-23.2`).
2. **GRAVE-05 Compliance:** `isRideActiveForOta` and `preRebootForOta` MUST be stateless, zero-heap static free functions (`bool (*)(void*)` and `void (*)(void*)`); no `std::function` heap allocations in hot paths or OTA callbacks.
3. **Boot-Default & Config Precedence Ordering:**
   - Call `otaManager.setDefaultAutoCheck(true)` and `otaManager.setDefaultCheckOnBoot(false)` **before** `app.begin(config)` so `ConfigManager::beginAll()` / `applyDefaults()` honors consumer defaults when keys are absent while persisted `/mod/ota.json` values win.
   - Call `bleManager.setOtaMode(BLEOtaMode::Pause)` **before** `app.begin(config)` so persisted `/mod/ble.json` overrides (including `/api/config/restore` during Track 3 Phase 4) are not overwritten on reboot.
4. **Header Path Convention:** `platformio.ini` passes `-I .` (not `-I include`), so include the public key as `#include "include/publicKey.hpp"`.
5. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`) — NEVER raw `pio run` or `pio test` CLI commands. NEVER flash hardware or upload filesystem in this Work Order.
6. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.2`.

**Forbidden:** Do NOT edit `framework/**`, `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `web/**`, `docs/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Add static OTA deferral helper & flash-resident MCP schema literals to `src/echenon/EchenonModule.h`:**
  - Include `<cmath>`.
  - Add pure static GRAVE-05 helper on `EchenonModule`:
    ```cpp
    /// Return true when automatic OTA checks/installs must defer for rider safety (#226).
    static bool shouldDeferOta(bool sessionActiveOrPaused, float cadenceRpm, size_t pendingUploads) {
        return sessionActiveOrPaused
            || (std::isfinite(cadenceRpm) && cadenceRpm > 0.0f)
            || (pendingUploads > 0u);
    }
    ```
  - Add `namespace echenon::mcp_schemas` containing 5 `inline constexpr char` JSON Schema literals matching the existing `EchenonModule.cpp` schemas byte-for-byte semantically:
    - `kCalibrationSchemaJson`: `R"({"type":"object","properties":{"action":{"type":"string","enum":["start","stop","record","reset"]},"level":{"type":"integer","minimum":1,"maximum":32}},"required":["action"]})"`
    - `kRecalibrationSchemaJson`: `R"({"type":"object","properties":{"action":{"type":"string","enum":["add_point","reset"]},"level":{"type":"integer","minimum":1,"maximum":32},"power":{"type":"number","minimum":0}},"required":["action"]})"`
    - `kUploadPowerTableSchemaJson`: `R"({"type":"object","properties":{"csv":{"type":"string"}},"required":["csv"]})"`
    - `kSetFtmsSmoothingSchemaJson`: `R"({"type":"object","properties":{"seconds":{"type":"number","minimum":0,"maximum":10}},"required":["seconds"]})"`
    - `kRigCommandSchemaJson`: `R"({"type":"object","properties":{"command":{"type":"string"}},"required":["command"]})"`
- [ ] **Migrate all 5 parameterized MCP tools in `src/echenon/EchenonModule.cpp` (`#320`):**
  - Replace the stack `JsonDocument` schemas (`calSchema`, `recalSchema`, `ptSchema`, `ftmsSchema`, `rigCmdSchema`) in `EchenonModule::registerMCPTools()` with `echenon::mcp_schemas::kCalibrationSchemaJson`, `kRecalibrationSchemaJson`, `kUploadPowerTableSchemaJson`, `kSetFtmsSmoothingSchemaJson`, and `kRigCommandSchemaJson` via the `const char*` `registry.addTool(...)` overload.
- [ ] **Wire `OTAUpdateManager`, `FrameworkConfig`, `BLEOtaMode`, deferral & pre-reboot hook in `src/main.cpp`:**
  - Under `#ifdef WITH_OTA`:
    - `#include "OTAUpdateManager.hpp"`
    - `#include "include/publicKey.hpp"`
    - Declare `static OTAUpdateManager otaManager;` at file scope.
    - Define zero-heap static free functions:
      - `static bool isRideActiveForOta(void*)`: checks `sessionManager.getState() == echenon::SessionState::ACTIVE || sessionManager.getState() == echenon::SessionState::PAUSED` and `uploadQueue.getPendingCount()` under `#ifdef WITH_SESSION` (else `false` / `0`), delegating to `EchenonModule::shouldDeferOta(sessionBusy, echenonModule.getCadenceRPM(), pendingUploads)`.
      - `static void preRebootForOta(void*)`: logs via `ESP_LOGI("Echenon", "preRebootForOta: flushing active state before restart")`, flushes any active checkpoint (`if (rideStore.isSessionActive()) { rideStore.flushCheckpoint(); }` under `#ifdef WITH_SESSION`), and calls `Serial.flush()`.
  - **Before `app.begin(config)`:**
    - Under `#ifdef WITH_OTA`: call `otaManager.setDefaultAutoCheck(true);`, `otaManager.setDefaultCheckOnBoot(false);`, and `app.registerModule(&otaManager);`.
    - Under `#ifdef WITH_BLE`: call `bleManager.setOtaMode(BLEOtaMode::Pause);` (pre-config default prior to Track 3 benchmark).
    - On `FrameworkConfig config;` under `#ifdef WITH_OTA`:
      ```cpp
      config.otaPublicKey       = reinterpret_cast<const char*>(public_key_pem);
      config.otaManifestUrl     = "https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json";
      config.otaReleaseNotesUrl = "https://github.com/cblabs-org/echenon/releases/tag/{version}";
      config.otaToken           = nullptr;
      ```
  - **After `app.begin(config)` (after `bleManager.begin(app)` and `rideStore`/`sessionManager`/`uploadQueue` setup):**
    - Under `#ifdef WITH_OTA`: call `otaManager.begin(app);`, `otaManager.setDeferralCheck(isRideActiveForOta, nullptr);`, `otaManager.setPreRebootHook(preRebootForOta, nullptr);`, and `otaManager.markAppValid();`.
- [ ] **Add native unit tests in `test/test_native/test_ota_deferral_and_mcp.cpp`:**
  - Include canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header.
  - Include `"echenon/EchenonModule.h"`, `"echenon/SessionManager.h"`, `"modules/MCPServer/MCPToolRegistry.hpp"`, and `"modules/MCPServer/MCPToolRegistry.cpp"`.
  - Test `EchenonModule::shouldDeferOta(...)` across `IDLE`, `ACTIVE`, `PAUSED`, `ENDED` session states, positive cadence (`> 0.0f` during 5 s auto-start delay), zero/negative/NaN cadence, and `pendingUploads > 0`.
  - Test registering all 5 `echenon::mcp_schemas::k*` literals into `MCPToolRegistry`: verify `rawSchemaJson == literal`, `legacySchemaJson.empty()`, `getSchemaJson() == literal`, valid JSON via `ArduinoJson::deserializeJson`, `type == "object"`, and expected `properties`, `enum`, `minimum`/`maximum`, and `required` fields.
- [ ] **Verify native tests and ESP32-S3 builds (`pio-antigravity` MCP):**
  - Run `pio_test` (`native`, `--verbose`) and confirm all tests pass (`> 271`).
  - Run `pio_clean` and `pio_build` on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig`, and `pio_size_report` on `ex3-waveshare-nano` — confirm all 3 build cleanly and record RAM/flash totals.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.2` (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.2: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
