---
schema_version: 1
wo_id: WO-26.5
pr_id: PR-26
title: Decompose EchenonModule into Sensors/Calibration, move lazy inits to begin(),
  and wire main.cpp
complexity: architect
depends_on:
- WO-26.4
status: COMPLETED
allowed_files:
- src/Sensors/**
- src/Calibration/**
- src/Session/SessionManager.hpp
- src/Telemetry/LiveFeed.hpp
- src/Telemetry/LiveFeed.cpp
- src/Diagnostics/DiagnosticsModule.hpp
- src/Diagnostics/DiagnosticsModule.cpp
- src/main.cpp
- src/CMakeLists.txt
- src/echenon/**
- test/test_native/test_cadence_sensor.cpp
- test/test_native/test_recalibration.cpp
- test/test_native/test_ota_deferral_and_mcp.cpp
- test/test_native/test_release_readiness.cpp
forbidden_files:
- src/idf_component.yml
- framework/**
- hardware/**
- web/**
- tools/**
- docs/**
- platformio.ini
- CMakeLists.txt
- lib/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: deacd661a637b6c001a4b151438bd1ba6e37459efa8c0d76c8928e150298981f
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_48d55141a7d0
  commit_sha: e026cb86162818f851f01746b2f0ea9c9c105b69
  files_modified:
  - src/CMakeLists.txt
  - src/Calibration/CalibrationModule.cpp
  - src/Calibration/CalibrationModule.hpp
  - src/Calibration/CalibrationWizard.cpp
  - src/Calibration/CalibrationWizard.hpp
  - src/Calibration/RecalibrationUI.cpp
  - src/Calibration/RecalibrationUI.hpp
  - src/Diagnostics/DiagnosticsModule.hpp
  - src/Sensors/BikeSensorModule.cpp
  - src/Sensors/BikeSensorModule.hpp
  - src/Sensors/CadenceSensor.cpp
  - src/Sensors/CadenceSensor.hpp
  - src/Sensors/ResistanceSensor.cpp
  - src/Sensors/ResistanceSensor.hpp
  - src/Session/SessionManager.hpp
  - src/Telemetry/LiveFeed.cpp
  - src/Telemetry/LiveFeed.hpp
  - src/echenon/CadenceSensor.cpp
  - src/echenon/CadenceSensor.h
  - src/echenon/CalibrationWizard.cpp
  - src/echenon/CalibrationWizard.h
  - src/echenon/EchenonModule.cpp
  - src/echenon/EchenonModule.h
  - src/echenon/RecalibrationUI.cpp
  - src/echenon/RecalibrationUI.h
  - src/echenon/ResistanceSensor.cpp
  - src/echenon/ResistanceSensor.h
  - src/main.cpp
  - test/test_native/test_cadence_sensor.cpp
  - test/test_native/test_ota_deferral_and_mcp.cpp
  - test/test_native/test_recalibration.cpp
  - test/test_native/test_release_readiness.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.541 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.5 — Decompose EchenonModule into Sensors/Calibration/Telemetry, move all 6 lazy inits to begin(), wire peer modules symmetrically in main.cpp, and remove src/echenon/

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.5` for `PR-26`.

Complete the decomposition of `EchenonModule` into cohesive peer modules (`src/Sensors/BikeSensorModule`, `src/Calibration/CalibrationModule`, `src/Telemetry/LiveFeed`, `src/Diagnostics/DiagnosticsModule`), move all 6 lazy initializations out of `tick()` into `begin()` calls executed from `src/main.cpp` `setup()`, move `shouldDeferOta()` to `echenon::SessionManager`, take symmetric file-scope ownership of `StravaUploader`, `IntervalsIcuUploader`, and `WahooUploader` in `src/main.cpp`, delete `src/echenon/EchenonModule.h/.cpp` and the empty `src/echenon/` directory, update `src/CMakeLists.txt` to glob `*.cpp`, and update `test_ota_deferral_and_mcp.cpp` and `test_release_readiness.cpp`.

**Every test in `env:native` must compile, link, and pass (`>= 280` passing) at the end of this Work Order.**

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `src/Sensors/**`, `src/Calibration/**`, `src/Session/SessionManager.hpp`, `src/Telemetry/LiveFeed.hpp`, `src/Telemetry/LiveFeed.cpp`, `src/Diagnostics/DiagnosticsModule.hpp`, `src/Diagnostics/DiagnosticsModule.cpp`, `src/main.cpp`, `src/CMakeLists.txt`, `src/echenon/**`, and the 4 listed test files.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`.
- **Non-goals:** Do NOT enable `test_build_src` in `platformio.ini` yet (that is `WO-26.6`). Do NOT change REST API paths, WebSocket JSON schemas, NVS config namespace `"echenon"` or any key name/schema version, MCP tool names/schemas, BLE UUIDs, or OTA deferral logic.
- **Zero `static bool` lazy init in `tick()`:** Every hardware or module `begin()` runs strictly in `begin()` / `setup()`, never gated by a function-local `static bool` inside `tick()`.
- **Keep `src/idf_component.yml` untouched** inside `src/`.

## 3. Line-Item Instructions

1. **Move Sensors files and create `BikeSensorModule` in `src/Sensors/`:**
   - `src/echenon/CadenceSensor.h/.cpp` -> `src/Sensors/CadenceSensor.hpp/.cpp`
   - `src/echenon/ResistanceSensor.h/.cpp` -> `src/Sensors/ResistanceSensor.hpp/.cpp`
   - Create `src/Sensors/BikeSensorModule.hpp/.cpp` (`namespace echenon`, `: public ITickable`):
     - Owns `CadenceSensor`, `ResistanceSensor`, `PowerEngine`, `RunawayDetector`.
     - DI setters for optional non-owning pointers: `setCalibrationWizard(CalibrationWizard*)`, `setDiagnosticsModule(DiagnosticsModule*)`, `setFTMSServer(FTMSServer*)` (`WITH_FTMS`), `setSessionManager(SessionManager*)` (`WITH_SESSION`), `setLiveFeed(LiveFeed*)`, `setHRMClient(HRMClient*)` (`WITH_BLE`), `setCalibrationRig(CalibrationRig*)` (`WITH_CALIBRATION_RIG`).
     - `begin()` (called from `src/main.cpp` `setup()`): calls `_cadenceSensor.begin()`, `_resistanceSensor.begin()`, `_powerEngine.loadDefault()`.
     - `tick(uint32_t currentMillis)`: ticks sensors, computes normalized position/power/virtual speed/peloton resistance, runs `_runawayDetector.tick(...)` (recording runaway alerts via `_diagnostics->recordRunawayAlert(_diagnostics->getCurrentEpoch(), ...)` — no duplicate `_currentEpoch` field!), pushes telemetry to `_ftmsServer`, `_sessionManager`, and `_liveFeed`, and ticks `_calibrationRig` (when `WITH_CALIBRATION_RIG`). **NO `static bool` lazy inits and NO `begin()` calls inside `tick()`!**
     - Exposes `const` / mutable accessors: `cadenceSensor()`, `resistanceSensor()`, `powerEngine()`, `runawayDetector()`, `getCadenceRPM()`, `getPowerWatts()`, `getFilteredWiper()`, `getEchelonLevel()`, `getInternalLevel()`, `getNormalizedPosition()`, `getContinuousLevel()`.
     - Guard ESP32/Arduino hardware reads (`BOARD_HEADER`, `digitalRead`, `analogRead`, `esp_log.h`) with `#if !defined(UNIT_TEST)` so `BikeSensorModule.cpp` compiles cleanly on `env:native` in `WO-26.6`.

2. **Move Calibration files and create `CalibrationModule` in `src/Calibration/`:**
   - `src/echenon/CalibrationWizard.h/.cpp` -> `src/Calibration/CalibrationWizard.hpp/.cpp`
   - `src/echenon/RecalibrationUI.h/.cpp` -> `src/Calibration/RecalibrationUI.hpp/.cpp`
   - Create `src/Calibration/CalibrationModule.hpp/.cpp` (`namespace echenon`, `: public IConfigurable, public IWebContributor, public IMCPContributor`):
     - Owns `CalibrationWizard`, `RecalibrationUI`, `_saveRidesToFlash`, `_diagRideCapKb`, and `_ftmsPowerSmoothS` (`WITH_FTMS`).
     - DI setters: `setConfigManager`, `setAuthManager`, `setBikeSensorModule`, `setRidePersistence`, `setDiagnosticsModule`, `setFTMSServer` (`WITH_FTMS`), `setSignalLogger` (`WITH_SIGNAL_LOGGER`), `setCalibrationRig` (`WITH_CALIBRATION_RIG`), `setSessionManager` (`WITH_SESSION`), `setHRMClient` (`WITH_BLE`).
     - `begin()` (called from `src/main.cpp` `setup()`): wires `_calibrationWizard.setResistanceSensor(...)`, `_recalibrationUI.setSensors(...)`, and calls `syncPhysicsCalibration()`.
     - **`IConfigurable` (exact NVS preservation):** `getConfigNamespace()` returns `"echenon"`, `getSchemaVersion()` returns `1`. Preserves ALL existing keys: `runaway_timeout_s` (delegated to `_bikeSensors->runawayDetector()`), `cal_level_table`, `cal_recal_points`, `save_rides_to_flash`, `diag_ride_cap_kb`, `ftms_power_smooth_s` (`WITH_FTMS`), and `_signalLogger.applyConfig/serializeConfig/resetConfig` (`WITH_SIGNAL_LOGGER`).
     - **`IWebContributor`:** `getApiPrefix()` returns `"/api/echenon"`, `getMaxPostBody()` returns `8192`. Registers `/calibration-wizard.js`, `/recalibration.js`, `/diagnostics.js`, `DiagnosticsRoutes` (when `_ridePersistence && _authManager`), `SignalLogger` routes (`WITH_SIGNAL_LOGGER`), `/api/echenon/calibration/*`, `/api/echenon/recalibration/*`, `/api/echenon/power-table/*`, `/api/echenon/ftms-smoothing` (`WITH_FTMS`). Preserves exact `registerTabs()` labels, parents, orders, Feather SVG icons, and script URLs.
     - **`IMCPContributor`:** Registers exact 5 core tools (`echenon_get_telemetry`, `echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`) + 2 `WITH_CALIBRATION_RIG` tools (`echenon_rig_status`, `echenon_rig_command`). Moves `namespace echenon::mcp_schemas` literals into `src/Calibration/CalibrationModule.hpp`.
     - Guard ESP32/PsychicHttp/portal asset includes in **both** `CalibrationModule.hpp` (for `test_ota_deferral_and_mcp.cpp` on `env:native`!) and `CalibrationModule.cpp` with `#ifndef UNIT_TEST` so both compile cleanly on `env:native`. Keep `echenon::mcp_schemas::*` literals unconditional in `CalibrationModule.hpp`.

3. **Finish `LiveFeed` (`src/Telemetry/LiveFeed.hpp/.cpp`) & `DiagnosticsModule` (`src/Diagnostics/DiagnosticsModule.hpp/.cpp`):**
   - Move `GET /api/echenon/live` route registration into `LiveFeed::registerRoutes(PsychicHttpServer&)` (with DI setters for `AuthManager*`, `BikeSensorModule*`, `SessionManager*`, `HRMClient*`, `SignalLogger*`, and `DiagnosticsModule*` — using `SignalLogger`'s `const` getters, zero `Rob<>`!). Include `"Diagnostics/SignalLogger.hpp"` under `#ifdef WITH_SIGNAL_LOGGER` in `LiveFeed.hpp`/`.cpp` (for `DecimationRow`).
   - Keep `LiveFeed::getApiPrefix() == nullptr` so it does not collide with `CalibrationModule`'s `"/api/echenon"` prefix.
   - Remove the temporary `_liveFeed.registerRoutes(server)` call from `CalibrationModule` (replaced by `app.registerModule(&liveFeed)` in `src/main.cpp`).
   - Add `updateEpoch(uint32_t epoch_s)` / `getCurrentEpoch() const` on `DiagnosticsModule` so `src/main.cpp` `loop()` propagates SNTP epoch directly to `diagnosticsModule` and `BikeSensorModule` reads `_diagnostics->getCurrentEpoch()`.

4. **Move `shouldDeferOta()` to `src/Session/SessionManager.hpp`:**
   - Add `static bool shouldDeferOta(bool sessionActiveOrPaused, float cadenceRpm, size_t pendingUploads)` inside `class SessionManager` (preserving the exact `std::isfinite(cadenceRpm) && cadenceRpm > 0.0f` check). Include `<cmath>` and `<cstddef>`.

5. **Update `src/main.cpp` as symmetric composition root:**
   - Instantiate at file scope:
     - `echenon::BikeSensorModule bikeSensorModule;`
     - `echenon::CalibrationModule calibrationModule;`
     - `echenon::LiveFeed liveFeed;`
     - `echenon::DiagnosticsModule diagnosticsModule;`
     - `echenon::SignalLogger signalLogger;` (under `#ifdef WITH_SIGNAL_LOGGER`)
     - `echenon::CalibrationRig calibrationRig;` (under `#ifdef WITH_CALIBRATION_RIG`)
     - `echenon::HRMRepeater hrmRepeater;`, `echenon::HRMClient hrmClient;` (under `#ifdef WITH_BLE`)
     - `echenon::HRSynthetic hrSynthetic;` (under `#ifdef WITH_HR_SYNTHETIC`)
     - `echenon::IntervalsIcuUploader intervalsUploader;`, `echenon::WahooUploader wahooUploader;` (under `#ifdef WITH_SESSION`, symmetrically alongside `stravaUploader` under `#ifdef WITH_STRAVA`!)
   - Wire dependencies cleanly (including `calibrationModule.setCalibrationRig(&calibrationRig)` for MCP rig tools AND `bikeSensorModule.setCalibrationRig(&calibrationRig)` for `tick()`; wire `stravaUploader`, `intervalsUploader`, and `wahooUploader` symmetrically to `uploadRoutes`, `uploadQueue`, `app.registerModule(...)`, and `.begin()`!) and register peer modules directly via `app.registerModule(...)` (including `app.registerModule(&liveFeed)`!).
   - Update `src/main.cpp:308,310` session event callback from `echenonModule.diagnostics().recordSessionStart/End(...)` to `diagnosticsModule.recordSessionStart/End(...)`.
   - Call ALL 6 former lazy initializations explicitly in `setup()` (inside `if (!app.isOtaMaintenanceBoot())`):
     1. `diagnosticsModule.begin();`
     2. `bikeSensorModule.begin();`
     3. `calibrationModule.begin();`
     4. `liveFeed.seedBroadcastTime(250);` (under `#ifdef WITH_FTMS`)
     5. `signalLogger.setEventBus(&app.getEventBus()); signalLogger.begin();` (under `#ifdef WITH_SIGNAL_LOGGER`)
     6. `calibrationRig.begin(PIN_RIG_ENC_A, PIN_RIG_ENC_B, PIN_RIG_CADENCE);` (fallback `17, 18, 11`, under `#ifdef WITH_CALIBRATION_RIG`)
   - Update `isRideActiveForOta()` to call `echenon::SessionManager::shouldDeferOta(sessionBusy, bikeSensorModule.getCadenceRPM(), pendingUploads)`.
   - Update `loop()` to call `diagnosticsModule.updateEpoch(getValidEpoch())`.

6. **Delete `src/echenon/EchenonModule.h`, `src/echenon/EchenonModule.cpp`, and empty `src/echenon/`:**
   - Confirm `ls src/echenon` fails / directory no longer exists.
   - Update `src/CMakeLists.txt` line 1 to `FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.cpp)` (leaving `idf_component_register` and `src/idf_component.yml` intact!).

7. **Update the 4 native test files:**
   - `test_cadence_sensor.cpp`: update `CadenceSensor` / `ResistanceSensor` includes to `"Sensors/..."` (keep `.cpp` includes temporarily until `WO-26.6`).
   - `test_recalibration.cpp`: update `CalibrationWizard` / `RecalibrationUI` / `ResistanceSensor` / `CadenceSensor` includes to `"Calibration/..."` and `"Sensors/..."` (keep `.cpp` includes temporarily until `WO-26.6`).
   - `test_ota_deferral_and_mcp.cpp`: replace `#include "echenon/EchenonModule.h"` with `"Calibration/CalibrationModule.hpp"`, and call `echenon::SessionManager::shouldDeferOta(...)`.
   - `test_release_readiness.cpp`: update item 2 (`EchenonModule.cpp` mDNS check) to scan `src/Calibration/CalibrationModule.cpp`, `src/Sensors/BikeSensorModule.cpp`, `src/Telemetry/LiveFeed.cpp`, and `src/main.cpp` for zero `<ESPmDNS.h>` and zero `MDNS.begin(`.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Confirm `test ! -d src/echenon` and `test -f src/idf_component.yml`.
3. Confirm `git grep -n "EchenonModule" src/ test/` returns empty.
4. Confirm `git grep -n "static bool s_" src/` returns empty.
5. Confirm `git status` touches only `allowed_files`.
6. Record receipt via `pa wo verify WO-26.5` and complete Part II of this `WORKORDER.md`.
7. Commit changes on the Work Order branch.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Verify Commit SHA:** `686f6524ed5cbbfef5472a29b2a644a17de5b0c9`
- **Receipt ID:** `rcpt_48d55141a7d0`
- **Tree Hash:** `48d55141a7d0fc1085589e20d0a4a28be1e6d02704b15d48c9fae2255936716f`
- **Verification Command:** `pio test -e native --verbose` -> `281 / 281` tests passed (`33` suites, `0` failures, `3.847 s`).
- **Syntax Sanity Check:** `g++ -std=c++17 -fsyntax-only -DUNIT_TEST -DWITH_FTMS -DWITH_SESSION -DWITH_BLE -DWITH_SIGNAL_LOGGER ... src/Sensors/BikeSensorModule.cpp src/Calibration/CalibrationModule.cpp` exited `0` with zero warnings/errors.

### Summary of Changes
1. **Sensors (`src/Sensors/`):**
   - Moved `CadenceSensor.h/.cpp` -> `CadenceSensor.hpp/.cpp` and `ResistanceSensor.h/.cpp` -> `ResistanceSensor.hpp/.cpp` via plain `mv`.
   - Added `BikeSensorModule.hpp/.cpp` (`namespace echenon`, `: public ITickable`) owning `CadenceSensor`, `ResistanceSensor`, `PowerEngine`, `RunawayDetector`; `begin()` runs sensor/power initialization; `tick()` contains zero `static bool s_` lazy inits and zero `begin()` calls; uses `_diagnostics->getCurrentEpoch()` for runaway alerts; guards ESP32/Arduino hardware reads and `esp_log.h` with `#ifndef UNIT_TEST`.
2. **Calibration (`src/Calibration/`):**
   - Moved `CalibrationWizard.h/.cpp` -> `CalibrationWizard.hpp/.cpp` and `RecalibrationUI.h/.cpp` -> `RecalibrationUI.hpp/.cpp` via plain `mv`.
   - Added `CalibrationModule.hpp/.cpp` (`namespace echenon`, `: public IConfigurable, public IWebContributor, public IMCPContributor`) preserving NVS namespace `"echenon"`, schema version `1`, all config keys (`runaway_timeout_s`, `cal_level_table`, `cal_recal_points`, `save_rides_to_flash`, `diag_ride_cap_kb`, `ftms_power_smooth_s`, and `_signalLogger` delegation), REST routes, portal tabs, 5 core + 2 `WITH_CALIBRATION_RIG` MCP tools, and unconditional `echenon::mcp_schemas::*` literals; ESP32/PsychicHttp/portal asset includes guarded with `#ifndef UNIT_TEST` in both `.hpp` and `.cpp`.
3. **Telemetry & Diagnostics:**
   - Moved `GET /api/echenon/live` into `LiveFeed::registerRoutes(PsychicHttpServer&)` using `SignalLogger`'s `const` getters (zero `Rob<>`), kept `LiveFeed::getApiPrefix() == nullptr`, and removed the temporary `_liveFeed.registerRoutes()` call from `CalibrationModule`.
   - Added `updateEpoch(uint32_t)` / `getCurrentEpoch() const` to `DiagnosticsModule`.
4. **OTA Deferral (`src/Session/SessionManager.hpp`):**
   - Added `static bool shouldDeferOta(bool sessionActiveOrPaused, float cadenceRpm, size_t pendingUploads)` preserving `std::isfinite(cadenceRpm) && cadenceRpm > 0.0f`.
5. **Composition Root (`src/main.cpp`):**
   - Instantiated and registered peer modules (`bikeSensorModule`, `calibrationModule`, `liveFeed`, `diagnosticsModule`, `signalLogger`, `calibrationRig`, `hrmRepeater`, `hrmClient`, `hrSynthetic`, `stravaUploader`, `intervalsUploader`, `wahooUploader`) symmetrically at file scope.
   - Wired `calibrationModule.setCalibrationRig(&calibrationRig)` and `bikeSensorModule.setCalibrationRig(&calibrationRig)`.
   - Moved all 6 former lazy initializations explicitly into `setup()` inside `if (!app.isOtaMaintenanceBoot())`.
   - Propagated `diagnosticsModule.updateEpoch(getValidEpoch())` and ticked `signalLogger.tick(millis())` (under `#ifdef WITH_SIGNAL_LOGGER`, when not OTA maintenance boot) in `loop()`.
   - Updated session event callbacks to `diagnosticsModule.recordSessionStart/End(...)` and `isRideActiveForOta()` to `echenon::SessionManager::shouldDeferOta(...)`.
6. **Cleanup & Build (`src/CMakeLists.txt`):**
   - Deleted `src/echenon/EchenonModule.h/.cpp` and empty `src/echenon/` (`test ! -d src/echenon` passed).
   - Preserved `src/idf_component.yml` untouched.
   - Updated `src/CMakeLists.txt` line 1 to `FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.cpp)`.
7. **Tests:**
   - Updated `test_cadence_sensor.cpp`, `test_recalibration.cpp`, `test_ota_deferral_and_mcp.cpp`, and `test_release_readiness.cpp` (item 2 mDNS scan across `CalibrationModule.cpp`, `BikeSensorModule.cpp`, `LiveFeed.cpp`, and `main.cpp`).

### Invariant Checks
- `test ! -d src/echenon` — OK
- `test -f src/idf_component.yml` — OK
- `git grep -n "EchenonModule" src/ test/` — empty
- `git grep -n "static bool s_" src/` — empty
- `git grep -n "Rob<" src/ test/` — empty
- `git grep -n '#include "echenon/' src/ test/` — empty
- Forbidden paths untouched (`src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`).
