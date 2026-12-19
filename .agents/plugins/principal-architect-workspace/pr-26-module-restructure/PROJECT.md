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
status: PLANNED
approved_at: null
github_pr: null
work_orders: []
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

## 4. Outcome & Session Log
