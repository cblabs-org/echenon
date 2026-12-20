---
schema_version: 1
charter:
  pr_id: PR-26
  programme_id: prog-default
  slug: pr-26-module-restructure
  title: Filesystem Reorganization, Pure Libraries & God-Module Decomposition
  branch: feat/pr-26-module-restructure
  base_branch: feat/pr-25-clean-clone-and-p0-fixes
  depends_on:
  - PR-25
  allowed_modules:
  - lib/
  - src/
  - test/test_native/
  - platformio.ini
  - CMakeLists.txt
  required_skills:
  - framework-expert
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: ff583fa84b3891e2b2039fb7fdf808275ebb4b7f3f962ea634454f5dadbf77f8
status: GRADUATED
approved_at: '2026-12-20T10:23:51.991395Z'
github_pr: 9
work_orders:
- id: WO-26.1
  slug: wo1-lib-power-signal-ble
  title: Extract pure libraries PowerModel, SignalMath, and BleCodecs into lib/
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 20797836b4d83840b7043187f38454f9d97679a1
- id: WO-26.2
  slug: wo2-lib-ride-and-upload-core
  title: Extract pure libraries RideExport and UploadCore into lib/
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: a8e68dd593740d6e239344c2dec7100c97e1613d
- id: WO-26.3
  slug: wo3-src-ble-and-diagnostics
  title: Organize src/Ble/ and src/Diagnostics/, unify namespaces, drop dead DiagnosticsModule::tick(),
    and remove Rob<>
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 042d9f04b2ab18f7ffde35eef672d8de5236d65e
- id: WO-26.4
  slug: wo4-src-upload-and-session-split
  title: Split SessionOverlay, deduplicate uploader adapters, and organize Session/Upload/Telemetry
  complexity: architect
  status: COMPLETED
  attempts: 1
  commit_sha: 62b29cc2788d3d815c6e1c666b5b4dfdc3b28d2a
- id: WO-26.5
  slug: wo5-sensors-calibration-and-main
  title: Decompose EchenonModule into Sensors/Calibration, move lazy inits to begin(),
    and wire main.cpp
  complexity: architect
  status: COMPLETED
  attempts: 1
  commit_sha: e026cb86162818f851f01746b2f0ea9c9c105b69
- id: WO-26.6
  slug: wo6-native-build-src-and-verify
  title: Enable test_build_src in env:native, remove all remaining Echenon .cpp unity-build
    includes, and audit PR-26 invariants
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: f119a013317c51dfdc77b2fbc33733482b606d60
- id: WO-26.7
  slug: wo7-fix-esp-wificlient-include
  title: Fix WiFiClient typedef forward-declaration in EspUploaderHttpClient.hpp for
    ESP32-S3
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 151fd2095b72ec1f60ebb76c13368be2954e8af1
---

# PR-26 — Filesystem Reorganization, Pure Libraries & God-Module Decomposition

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Context

Replace the flat 62-file (`18,526` LOC) `src/echenon/` layout with an idiomatic ESP32 App Foundation directory architecture separating pure, host-testable libraries (`lib/`) from cohesive domain modules (`src/`), migrating all authored headers from `.h` to `.hpp`, unifying `namespace echenon`, decomposing the `EchenonModule` and `SessionOverlay` god-modules into SRP modules registered directly in `src/main.cpp`, moving lazy hardware `begin()` calls out of `tick()`, removing the `Rob<>` encapsulation bypass, fixing dead `DiagnosticsModule::tick()` wiring, deduplicating uploader adapters, and eliminating unity-build `#include "*.cpp"` hacks.

### 1.2 Core Scope & Deliverables

1. **Pure portable domain libraries (`lib/` — zero ESP-IDF / PsychicHttp dependencies):**
   - `lib/PowerModel/` — `PowerEngine.hpp/.cpp`, `PowerTable.hpp`, `PowerTableDefault.hpp`, `LevelMapping.hpp/.cpp`
   - `lib/SignalMath/` — `SignalLogic.hpp`, `RunawayDetector.hpp/.cpp`
   - `lib/BleCodecs/` — `FTMSData.hpp`, `HRParsing.hpp`, `HREncoding.hpp`, `HREvents.hpp`
   - `lib/RideExport/` — `RideStore.hpp/.cpp`, `TCXGenerator.hpp/.cpp`
   - `lib/UploadCore/` — `IUploader.hpp`, `UploadTransport.hpp` (`ISecretStore`, `IHttpClient`, `HttpResponse`, `MultipartUploadRequest`, `InMemorySecretStore` extracted out of `StravaUploader`)

2. **Cohesive domain modules (`src/` — PascalCase directories, `.hpp` headers, `namespace echenon`):**
   - `src/Sensors/` — `BikeSensorModule.hpp/.cpp` (`ITickable`, owns `CadenceSensor`, `ResistanceSensor`, `PowerEngine`, `RunawayDetector`; hardware `begin()` in `begin()`, not `tick()`), `CadenceSensor.hpp/.cpp`, `ResistanceSensor.hpp/.cpp`
   - `src/Calibration/` — `CalibrationModule.hpp/.cpp` (`IConfigurable`, `IWebContributor`, `IMCPContributor`), `CalibrationWizard.hpp/.cpp`, `RecalibrationUI.hpp/.cpp`
   - `src/Telemetry/` — `LiveFeed.hpp/.cpp` (`IWebContributor` for `/ws/echenon/live` & dashboard; owns `formatLiveFeedJson()`)
   - `src/Ble/` — `FTMSServer.hpp/.cpp`, `HRMClient.hpp/.cpp`, `HRMRepeater.hpp/.cpp`, `HRSynthetic.hpp/.cpp` (unified into `namespace echenon`, registered directly in `src/main.cpp`)
   - `src/Session/` — `SessionManager.hpp/.cpp`, `RidePersistence.hpp/.cpp`, `SessionRoutes.hpp/.cpp` (split from `SessionOverlay`)
   - `src/Upload/` — `UploadQueue.hpp/.cpp`, `UploadRoutes.hpp/.cpp` (Strava/Intervals/Wahoo REST routes split from `SessionOverlay`), `KeyManagerSecretStore.hpp/.cpp` (single shared adapter replacing 3x copy-paste), `EspUploaderHttpClient.hpp/.cpp` (single shared `FrameworkSecureClient` wrapper), `StravaUploader.hpp/.cpp`, `IntervalsIcuUploader.hpp/.cpp`, `WahooUploader.hpp/.cpp` (all three owned symmetrically at `src/main.cpp`)
   - `src/Diagnostics/` — `DiagnosticsModule.hpp/.cpp` (wire or drop unused `ITickable`), `DiagnosticsRoutes.hpp/.cpp`, `SignalLogger.hpp/.cpp` (unified into `namespace echenon`, exposing const read-only getters so `Rob<>` is removed), `CalibrationRig.hpp/.cpp`, `QuadratureGenerator.hpp/.cpp`
   - `src/main.cpp` — composition root wiring and registering peer modules directly via `app.registerModule(...)`
   - `src/CMakeLists.txt` — updated if needed for the reorganized `src/` tree

3. **Eliminate structural anti-patterns & hacks:**
   - Remove the `Rob<>` template friend-injection thief from `EchenonModule` / diagnostics code; use const accessors on `SignalLogger`.
   - Move all 6 function-local `static bool` lazy initializations out of `tick()` into module `begin()` methods (including `_signalLogger.begin()` and `_calibrationRig.begin()`).
   - Remove `#include "echenon/IntervalsIcuUploader.cpp"` and `#include "echenon/WahooUploader.cpp"` unity-build hacks from `SessionOverlay` and eliminate `#include "*.cpp"` hacks in `test/test_native/` by leveraging PlatformIO `lib/` compilation (with `lib_extra_dirs` / `build_src_filter` as needed in `platformio.ini`).
   - Preserve exact REST API paths, WebSocket JSON schemas, NVS config namespaces (`"echenon"`, etc.), MCP tool names, BLE UUIDs, and OTA deferral safety behavior.
   - Use macOS index-safe renames if any path differs only in casing (verify `git ls-files | sort -f | uniq -di | wc -l` is `0`).

### 1.3 Non-Goals

- Do **NOT** change functional behavior, REST URLs, NVS schemas, or BLE GATT contracts.
- Do **NOT** convert `std::function` to function pointers, eliminate Arduino `String`, do the full Doxygen/export-header sweep, or edit `tools/`/`docs/` (deferred to `PR-27`).
- Do **NOT** modify `framework/**` or `hardware/**`.

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

### 2.1 Architectural Invariants

- Pure libraries under `lib/` MUST compile cleanly on `env:native` with zero ESP-IDF, Arduino hardware, or PsychicHttp dependencies.
- Zero sibling concrete uploader includes (`IntervalsIcuUploader.hpp` and `WahooUploader.hpp` include only `UploadCore/IUploader.hpp` and `UploadCore/UploadTransport.hpp`, never `StravaUploader.hpp`).
- Zero `Rob<>` member-pointer thieves anywhere in the repo.
- Zero hardware `begin()` calls gated by function-local `static bool` inside `tick()`.
- All authored headers use `.hpp` so `framework-expert`'s release audit script inspects them.
- Native test suite preserves `>= 280` passing tests and all 3 ESP32-S3 targets compile cleanly.

### 2.2 Cross-PR Contract

- Stacks on `feat/pr-25-clean-clone-and-p0-fixes` (`PR-25`).
- Downstream `PR-27` (`feat/pr-27-coding-discipline-and-reaudit`) stacks on `feat/pr-26-module-restructure` and expects the final `lib/` + `src/<Domain>/` `.hpp` layout so coding-discipline and house-style edits apply once in their permanent locations.

### 2.3 Required Skills & Tooling

- `framework-expert` — Service Module Pattern, Modules vs Libraries, encapsulation, `AppFoundation` lifecycle.
- `pio-antigravity` — mandatory Rule 04 MCP tooling (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`).
- Verification floor: `pio test -e native --verbose` (`>= 280` passing) + clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) + ELF sanity check.

## 3. Implementation Plan & Work Order Breakdown

### 3.1 Execution Strategy & Invariant Discipline

- **Strict sequential waves (6 Work Orders):** Because `test/test_native/` currently links all 22 test suites into a single GoogleTest executable with `#include "*.cpp"` unity-build dependencies, every Work Order executes sequentially (`Wave 1 -> Wave 6`) so **every intermediate commit compiles and passes `pio test -e native --verbose` (`>= 280` tests)**.
- **Zero shims, zero regressions:** Every moved file is updated atomically across all `src/` and `test/test_native/` `#include` sites inside the same Work Order — no temporary forwarding headers left behind.
- **Framework isolation preserved:** The 4 `framework/` `.cpp` includes inside `test/test_native/` (`modules/EventBus/EventBus.cpp`, `modules/MCPServer/MCPToolRegistry.cpp`, `modules/PreconditionEngine/PreconditionEngine.cpp`, `lib/Redactor/Redactor.cpp`) are intentionally retained because `framework/**` is outside `charter.allowed_modules` and adding `framework/modules` to `[env:native]` `lib_extra_dirs` pulls in ESP32 display/network headers.
- **Qualified `lib/` include convention:** Adding `-I lib` to `[env:echenon_base]` and `[env:native]` `build_flags` plus explicit local library names in `lib_deps` lets all code use canonical `#include "PowerModel/PowerEngine.hpp"` / `#include "UploadCore/IUploader.hpp"` paths under `lib_ldf_mode = chain` while preserving the flat Charter directory layout (`lib/<LibName>/<Header>.hpp`).
- **PR-25 invariant continuity:** `src/idf_component.yml` stays intact in `src/` (listed in `forbidden_files` for every WO); `HEX_DIGITS` stays intact in uploaders; portal asset `.hpp` includes stay unconditional without `__has_include` or `.h` shims; `test/test_native/test_release_readiness.cpp` path assertions are updated in the exact WOs that split `SessionOverlay`, move `LiveFeed`, and delete `EchenonModule`.
- **ESP32-S3 build verification note:** `pio-antigravity_pio` MCP tools are executed by the Tier 2 Principal Architect after `WO-26.6` completes (`pio_clean`, `pio_build` on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`, and `pio_size_report` ELF sanity check). Tier 3 `pa-engineer` Workers verify every WO via `pio test -e native --verbose` (hence `required_skills: [framework-expert]` on individual WOs, while PR Charter lists `[framework-expert, pio-antigravity]`).

### 3.2 Work Order Table

| Wave | WO-ID | Slug | Complexity | Depends On | Verification Command | Summary |
|------|-------|------|-----------|------------|----------------------|---------|
| 1 | `WO-26.1` | `wo1-lib-power-signal-ble` | `standard` | `[]` | `pio test -e native --verbose` | Extract `lib/PowerModel/`, `lib/SignalMath/`, `lib/BleCodecs/` (13 files, `.hpp`, `namespace echenon::LevelMapping`); wire `-I lib` & `lib_deps` in `platformio.ini`; update `#include`s & drop `PowerEngine.cpp`/`LevelMapping.cpp`/`RunawayDetector.cpp` test unity-includes. |
| 2 | `WO-26.2` | `wo2-lib-ride-and-upload-core` | `standard` | `["WO-26.1"]` | `pio test -e native --verbose` | Extract `lib/RideExport/` (`RideStore.hpp/.cpp` w/ `#ifdef ESP_PLATFORM` guard on `esp_heap_caps.h`, `TCXGenerator.hpp/.cpp`) and `lib/UploadCore/` (`IUploader.hpp`, new `UploadTransport.hpp`); decouple `IntervalsIcuUploader.h` & `WahooUploader.h` from `StravaUploader.h`; drop `RideStore.cpp`/`TCXGenerator.cpp` test unity-includes. |
| 3 | `WO-26.3` | `wo3-src-ble-and-diagnostics` | `standard` | `["WO-26.2"]` | `pio test -e native --verbose` | Move BLE (`FTMSServer`, `HRMClient`, `HRMRepeater`, `HRSynthetic`) to `src/Ble/` and Diagnostics (`DiagnosticsModule` dropping dead `ITickable::tick()`, `DiagnosticsRoutes`, `SignalLogger` w/ `namespace echenon` & `const` getters removing `friend struct`, `CalibrationRig`, `QuadratureGenerator`) to `src/Diagnostics/`; remove `Rob<>` from `EchenonModule.cpp`. |
| 4 | `WO-26.4` | `wo4-src-upload-and-session-split` | `architect` | `["WO-26.3"]` | `pio test -e native --verbose` | Move Session (`SessionManager`, `RidePersistence`, new `SessionRoutes`) to `src/Session/`, Upload (`UploadQueue`, `StravaUploader`, `IntervalsIcuUploader`, `WahooUploader`, new `UploadRoutes`, shared `KeyManagerSecretStore` + `EspUploaderHttpClient`) to `src/Upload/`, and `LiveFeed` (with `formatLiveFeedJson()` & `IWebContributor`) to `src/Telemetry/`; delete `SessionOverlay.h/.cpp` (and its unity-build `#include` hacks); wire in `src/main.cpp`; update `test_session_manager.cpp` & `test_release_readiness.cpp`. |
| 5 | `WO-26.5` | `wo5-sensors-calibration-and-main` | `architect` | `["WO-26.4"]` | `pio test -e native --verbose` | Move Sensors (`CadenceSensor`, `ResistanceSensor`, new `BikeSensorModule`) to `src/Sensors/` and Calibration (`CalibrationWizard`, `RecalibrationUI`, new `CalibrationModule` preserving NVS `"echenon"`, REST, MCP, tabs) to `src/Calibration/`; move all 6 lazy `tick()` initializations into `begin()` calls in `setup()`; move `shouldDeferOta()` to `SessionManager`; own all 3 uploaders symmetrically in `src/main.cpp`; delete `EchenonModule.h/.cpp` & empty `src/echenon/`; update `src/CMakeLists.txt` to glob `*.cpp`; update `test_ota_deferral_and_mcp.cpp` & `test_release_readiness.cpp`. |
| 6 | `WO-26.6` | `wo6-native-build-src-and-verify` | `standard` | `["WO-26.5"]` | `pio test -e native --verbose` | Enable `test_build_src = yes` + `build_src_filter = +<*> -<main.cpp>` in `platformio.ini` `[env:native]`; eliminate all remaining Echenon `#include "*.cpp"` hacks from `test/test_native/*.cpp` (retaining only the 4 `framework/` `.cpp` includes); audit invariants (`Rob<>`, lazy `static bool` in `tick()`, `.h` headers, stale `src/echenon/`, case-collision check `git ls-files | sort -f | uniq -di | wc -l == 0`). |

### 3.3 Single-Writer `allowed_files` Matrix

All Work Orders run sequentially in distinct waves (`Wave 1`–`Wave 6`), so **zero concurrent write overlaps exist**.

| WO-ID | Wave | Primary Owned Paths (`allowed_files`) | Key Protected Paths (`forbidden_files`) |
|-------|------|---------------------------------------|-----------------------------------------|
| `WO-26.1` | 1 | `lib/PowerModel/`, `lib/SignalMath/`, `lib/BleCodecs/`, `platformio.ini`, `src/main.cpp`, `src/echenon/` (include updates & moved sources deleted), `test/test_native/` (include updates) | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `CMakeLists.txt`, `lib/RideExport/`, `lib/UploadCore/` |
| `WO-26.2` | 2 | `lib/RideExport/`, `lib/UploadCore/`, `platformio.ini`, `src/main.cpp`, `src/echenon/` (include updates, `StravaUploader.h`/`IntervalsIcuUploader.h`/`WahooUploader.h` decoupling, moved sources deleted), `test/test_native/` (include updates) | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `CMakeLists.txt` |
| `WO-26.3` | 3 | `src/Ble/`, `src/Diagnostics/`, `src/echenon/` (`EchenonModule.h/.cpp` `Rob<>` removal & moved BLE/Diag sources deleted), `test/test_native/` (diagnostics/BLE tests) | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `platformio.ini`, `CMakeLists.txt`, `lib/` |
| `WO-26.4` | 4 | `src/Session/`, `src/Upload/`, `src/Telemetry/`, `src/main.cpp`, `src/echenon/` (`EchenonModule.h/.cpp` LiveFeed include & moved Session/Upload/LiveFeed/SessionOverlay sources deleted), `test/test_native/` (`test_session_manager.cpp`, `test_intervals_uploader.cpp`, `test_wahoo_uploader.cpp`, `test_strava_uploader.cpp`, `test_upload_queue.cpp`, `test_ride_persistence.cpp`, `test_diagnostics_routes.cpp`, `test_ota_deferral_and_mcp.cpp`, `test_release_readiness.cpp`) | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `platformio.ini`, `CMakeLists.txt`, `lib/` |
| `WO-26.5` | 5 | `src/Sensors/`, `src/Calibration/`, `src/Session/SessionManager.hpp`, `src/Telemetry/LiveFeed.hpp`, `src/Telemetry/LiveFeed.cpp`, `src/Diagnostics/DiagnosticsModule.hpp`, `src/Diagnostics/DiagnosticsModule.cpp`, `src/main.cpp`, `src/CMakeLists.txt`, `src/echenon/` (remaining files & dir deleted), `test/test_native/` (`test_cadence_sensor.cpp`, `test_recalibration.cpp`, `test_ota_deferral_and_mcp.cpp`, `test_release_readiness.cpp`) | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `platformio.ini`, `CMakeLists.txt`, `lib/` |
| `WO-26.6` | 6 | `platformio.ini`, `src/Sensors/`, `src/Calibration/`, `src/Telemetry/`, `src/Session/`, `src/Upload/`, `src/Ble/`, `src/Diagnostics/`, `test/test_native/` | `src/idf_component.yml`, `framework/`, `hardware/`, `web/`, `tools/`, `docs/`, `CMakeLists.txt`, `src/main.cpp`, `lib/` |

### 3.4 Complete File Migration Accounting (62 `src/echenon/` Files)

- **To `lib/` (18 moved + 1 new = 19 files):**
  - `lib/PowerModel/` (WO-26.1): `PowerEngine.hpp/.cpp`, `PowerTable.hpp`, `PowerTableDefault.hpp`, `LevelMapping.hpp/.cpp`
  - `lib/SignalMath/` (WO-26.1): `SignalLogic.hpp`, `RunawayDetector.hpp/.cpp`
  - `lib/BleCodecs/` (WO-26.1): `FTMSData.hpp`, `HRParsing.hpp`, `HREncoding.hpp`, `HREvents.hpp`
  - `lib/RideExport/` (WO-26.2): `RideStore.hpp/.cpp`, `TCXGenerator.hpp/.cpp`
  - `lib/UploadCore/` (WO-26.2): `IUploader.hpp`, **new** `UploadTransport.hpp`
- **To `src/<Domain>/` (40 moved + 12 new = 52 files):**
  - `src/Ble/` (WO-26.3): `FTMSServer.hpp/.cpp`, `HRMClient.hpp/.cpp`, `HRMRepeater.hpp/.cpp`, `HRSynthetic.hpp/.cpp`
  - `src/Diagnostics/` (WO-26.3): `DiagnosticsModule.hpp/.cpp`, `DiagnosticsRoutes.hpp/.cpp`, `SignalLogger.hpp/.cpp`, `CalibrationRig.hpp/.cpp`, `QuadratureGenerator.hpp/.cpp`
  - `src/Session/` (WO-26.4): `SessionManager.hpp/.cpp`, `RidePersistence.hpp/.cpp`, **new** `SessionRoutes.hpp/.cpp`
  - `src/Upload/` (WO-26.4): `UploadQueue.hpp/.cpp`, `StravaUploader.hpp/.cpp`, `IntervalsIcuUploader.hpp/.cpp`, `WahooUploader.hpp/.cpp`, **new** `UploadRoutes.hpp/.cpp`, **new** `KeyManagerSecretStore.hpp/.cpp`, **new** `EspUploaderHttpClient.hpp/.cpp`
  - `src/Telemetry/` (WO-26.4): `LiveFeed.hpp/.cpp`
  - `src/Sensors/` (WO-26.5): `CadenceSensor.hpp/.cpp`, `ResistanceSensor.hpp/.cpp`, **new** `BikeSensorModule.hpp/.cpp`
  - `src/Calibration/` (WO-26.5): `CalibrationWizard.hpp/.cpp`, `RecalibrationUI.hpp/.cpp`, **new** `CalibrationModule.hpp/.cpp`
- **Deleted god-modules (4 files):**
  - `src/echenon/SessionOverlay.h/.cpp` (WO-26.4 — replaced by `SessionRoutes`, `UploadRoutes`, `LiveFeed::formatLiveFeedJson()`)
  - `src/echenon/EchenonModule.h/.cpp` (WO-26.5 — replaced by `BikeSensorModule`, `CalibrationModule`, `LiveFeed`, `DiagnosticsModule`, `SessionManager::shouldDeferOta()`, and `src/main.cpp`)
- **Total accounted:** `18 + 40 + 4 = 62` files in `src/echenon/`. Zero orphaned files.

### 3.5 Lazy Initializations Removed from `tick()` (All 6 Accounted)

1. `s_sensorsStarted` (`EchenonModule.cpp:73`) -> `BikeSensorModule::begin()` & `CalibrationModule::begin()` called in `src/main.cpp` `setup()`.
2. `s_powerStarted` (`EchenonModule.cpp:84`) -> `BikeSensorModule::begin()` (`_powerEngine.loadDefault()`) & `CalibrationModule::begin()` (`syncPhysicsCalibration()`).
3. `s_ftmsPhaseSeeded` (`EchenonModule.cpp:115`) -> `liveFeed.seedBroadcastTime(250)` in `src/main.cpp` `setup()` under `#ifdef WITH_FTMS`.
4. `s_eventBusWired` (`EchenonModule.cpp:238`) -> `signalLogger.setEventBus(&app.getEventBus())` in `src/main.cpp` `setup()` under `#ifdef WITH_SIGNAL_LOGGER`.
5. `_signalLogger.begin()` (`EchenonModule.cpp:245`) -> `signalLogger.begin()` in `src/main.cpp` `setup()` under `#ifdef WITH_SIGNAL_LOGGER`.
6. `s_rigStarted` (`EchenonModule.cpp:250`) -> `calibrationRig.begin(...)` in `src/main.cpp` `setup()` under `#ifdef WITH_CALIBRATION_RIG`.

### 3.6 `test_release_readiness.cpp` Path & Assertion Updates

- `WO-26.4` updates:
  - `#include "echenon/SessionOverlay.h"` -> `#include "Session/SessionRoutes.hpp"` and `#include "Upload/UploadRoutes.hpp"`.
  - `HeaderContractsAndSessionOverlayDefaultsHold` -> checks `IWebContributor` defaults (`getApiPrefix() == nullptr`, `getMaxPostBody() == 4096u`, `getUploadPath() == nullptr`, `getMaxUploadSize() == 0u`) on both `echenon::SessionRoutes` and `echenon::UploadRoutes`.
  - Portal asset checks -> `src/Session/SessionRoutes.cpp` (`session_js.hpp`, no `__has_include` or `.h` shims) and `src/Upload/UploadRoutes.cpp` (`upload_settings_js.hpp`, `intervals_settings_js.hpp`, `wahoo_settings_js.hpp`, single `server.on("/intervals_settings.js"` and `server.on("/wahoo_settings.js"`, no `__has_include` or `.h` shims).
  - `LiveFeed` `#undef HEX` check -> `src/Telemetry/LiveFeed.hpp`.
- `WO-26.5` updates:
  - `EchenonModule.cpp` mDNS check -> checks `src/Calibration/CalibrationModule.cpp`, `src/Sensors/BikeSensorModule.cpp`, `src/Telemetry/LiveFeed.cpp`, and `src/main.cpp` (zero `<ESPmDNS.h>`, zero `MDNS.begin(`).

### 3.7 Verification Gates

- **Per-WO floor:** `pio test -e native --verbose` (`>= 280` passed, `0` failed).
- **Post-WO-26.6 PA gates (via `pio-antigravity_pio` MCP):**
  - `pio_clean` + `pio_build` on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`
  - `pio_size_report` ELF sanity check on all 3 targets
  - `git ls-files | sort -f | uniq -di | wc -l` == `0`
  - `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'` == empty
  - `find src lib -type f -name '*.h'` == empty

## 4. Outcome & Session Log

- **Status:** Graduated (`APPROVED` Round 1, 0 blocking / 4 non-blocking; GitHub PR #9 `https://github.com/cblabs-org/echenon/pull/9`).
- **Work Orders:** `WO-26.1` (`a8e68dd`, `rcpt_887c8ec82097`), `WO-26.2` (`c0ad857`/`042d9f0`, `rcpt_dbf32a761780`), `WO-26.3` (`6fc8cd4`/`13e8a8b`, `rcpt_d759967e8c56`), `WO-26.4` (`5bf023f`/`e026cb8`, `rcpt_88048399f8e3`, amended `62b29cc`), `WO-26.5` (`686f652`/`f119a01`, `rcpt_48d55141a7d0`), `WO-26.6` (`911b63d`/`7f81c45`, `rcpt_6fa2923a95e2`), `WO-26.7` (`d0c9a2a`/`31479ce`, `rcpt_268556533e78`).
- **Verification:** `281 / 281` native tests (`test_build_src = yes`, 33 suites); clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`: 68,012 B RAM / 1,936,923 B Flash, 13,819 ELF symbols; `ex3-waveshare-nano-diag`: 68,300 B / 1,952,555 B; `ex3-waveshare-nano-rig`: 68,068 B / 1,938,863 B).
- **Invariants:** `src/echenon/` removed, `0` `.h` headers in `src/` & `lib/`, `0` `Rob<>`, `0` `static bool s_`, `0` case collisions, `src/idf_component.yml` intact, `0` Echenon `.cpp` unity-includes in `test/test_native/`.
- **Non-blocking notes carried to `PR-27`:** `UploadRoutes.cpp:673,781` `containsKey` deprecation warnings; `IntervalsIcuUploader.cpp:330-332` unchecked downcast; `BikeSensorModule.cpp:205-228` `!WITH_SESSION` `calibrated=false`; `RidePersistence.cpp:20` `__has_include(<esp_log.h>)` and `UploadTransport.hpp:25` doc comment.

<!-- pa:graduation-summary start -->
### Graduation Summary (`PR-26` / `pr-26-module-restructure` — `GRADUATED`)

- **Completed Date:** 2026-12-20
- **Graduation Mode:** `external`
- **Latest Audit:** Round 1 — `APPROVED` (`269e665b1956`)

| WO-ID | Status | Attempts | Commit SHA |
|---|---|---|---|
| WO-26.1 | COMPLETED | 1 | `20797836b4d8` |
| WO-26.2 | COMPLETED | 1 | `a8e68dd59374` |
| WO-26.3 | COMPLETED | 1 | `042d9f04b2ab` |
| WO-26.4 | COMPLETED | 1 | `62b29cc2788d` |
| WO-26.5 | COMPLETED | 1 | `e026cb861628` |
| WO-26.6 | COMPLETED | 1 | `f119a013317c` |
| WO-26.7 | COMPLETED | 1 | `151fd2095b72` |
<!-- pa:graduation-summary end -->
