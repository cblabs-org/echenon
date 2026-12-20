---
schema_version: 1
wo_id: WO-26.3
pr_id: PR-26
title: Organize src/Ble/ and src/Diagnostics/, unify namespaces, drop dead DiagnosticsModule::tick(),
  and remove Rob<>
complexity: standard
depends_on:
- WO-26.2
status: COMPLETED
allowed_files:
- src/Ble/**
- src/Diagnostics/**
- src/echenon/EchenonModule.h
- src/echenon/EchenonModule.cpp
- src/echenon/FTMSServer.h
- src/echenon/FTMSServer.cpp
- src/echenon/HRMClient.h
- src/echenon/HRMClient.cpp
- src/echenon/HRMRepeater.h
- src/echenon/HRMRepeater.cpp
- src/echenon/HRSynthetic.h
- src/echenon/HRSynthetic.cpp
- src/echenon/DiagnosticsModule.h
- src/echenon/DiagnosticsModule.cpp
- src/echenon/DiagnosticsRoutes.h
- src/echenon/DiagnosticsRoutes.cpp
- src/echenon/SignalLogger.h
- src/echenon/SignalLogger.cpp
- src/echenon/CalibrationRig.h
- src/echenon/CalibrationRig.cpp
- src/echenon/QuadratureGenerator.h
- src/echenon/QuadratureGenerator.cpp
- test/test_native/test_diagnostics_module.cpp
- test/test_native/test_diagnostics_routes.cpp
- test/test_native/test_ftms_server.cpp
- test/test_native/test_quadrature_generator.cpp
- test/test_native/test_signal_logger.cpp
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
spec_hash: 1f8a9a467cfb2c2c29b6771bc7ad48fb26a120d4c31ca1df6929a6025485ab9a
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_d759967e8c56
  commit_sha: 042d9f04b2ab18f7ffde35eef672d8de5236d65e
  files_modified:
  - src/Ble/FTMSServer.cpp
  - src/Ble/FTMSServer.hpp
  - src/Ble/HRMClient.cpp
  - src/Ble/HRMClient.hpp
  - src/Ble/HRMRepeater.cpp
  - src/Ble/HRMRepeater.hpp
  - src/Ble/HRSynthetic.cpp
  - src/Ble/HRSynthetic.hpp
  - src/Diagnostics/CalibrationRig.cpp
  - src/Diagnostics/CalibrationRig.hpp
  - src/Diagnostics/DiagnosticsModule.cpp
  - src/Diagnostics/DiagnosticsModule.hpp
  - src/Diagnostics/DiagnosticsRoutes.cpp
  - src/Diagnostics/DiagnosticsRoutes.hpp
  - src/Diagnostics/QuadratureGenerator.cpp
  - src/Diagnostics/QuadratureGenerator.hpp
  - src/Diagnostics/SignalLogger.cpp
  - src/Diagnostics/SignalLogger.hpp
  - src/echenon/CalibrationRig.cpp
  - src/echenon/CalibrationRig.h
  - src/echenon/DiagnosticsModule.cpp
  - src/echenon/DiagnosticsModule.h
  - src/echenon/DiagnosticsRoutes.cpp
  - src/echenon/DiagnosticsRoutes.h
  - src/echenon/EchenonModule.cpp
  - src/echenon/EchenonModule.h
  - src/echenon/FTMSServer.cpp
  - src/echenon/FTMSServer.h
  - src/echenon/HRMClient.cpp
  - src/echenon/HRMClient.h
  - src/echenon/HRMRepeater.cpp
  - src/echenon/HRMRepeater.h
  - src/echenon/HRSynthetic.cpp
  - src/echenon/HRSynthetic.h
  - src/echenon/QuadratureGenerator.cpp
  - src/echenon/QuadratureGenerator.h
  - src/echenon/SignalLogger.cpp
  - src/echenon/SignalLogger.h
  - test/test_native/test_diagnostics_module.cpp
  - test/test_native/test_diagnostics_routes.cpp
  - test/test_native/test_ftms_server.cpp
  - test/test_native/test_quadrature_generator.cpp
  - test/test_native/test_signal_logger.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.647 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.3 — Organize src/Ble/ and src/Diagnostics/, unify namespaces, drop dead DiagnosticsModule::tick(), and remove Rob<>

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.3` for `PR-26`.

Move all BLE domain files to `src/Ble/` and all Diagnostics/Rig domain files to `src/Diagnostics/` with `.hpp` headers. Unify `HRMClient`, `HRMRepeater`, and `SignalLogger` into `namespace echenon`. Drop the unused `ITickable` inheritance and dead no-op `tick()` from `DiagnosticsModule`. Replace the `Rob<>` member-pointer thief in `EchenonModule.cpp` with clean `const` read-only accessors on `echenon::SignalLogger` (removing the `friend struct SignalLogger_*` declarations).

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `src/Ble/**`, `src/Diagnostics/**`, the listed files in `src/echenon/`, and the 5 listed test files in `test/test_native/`.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`.
- **Non-goals:** Do NOT touch `SessionOverlay`, `main.cpp`, `Sensors`, `Calibration`, or `Upload` files yet. Do NOT remove `#include "Diagnostics/DiagnosticsModule.cpp"` etc. from tests yet (`WO-26.6` enables `test_build_src = yes` and removes all `src/` unity-build includes cleanly). Do NOT change BLE UUIDs, REST paths, or JSON schemas.
- **No `Rob<>` invariant:** After this WO, `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'` must return empty.

## 3. Line-Item Instructions

1. **Move BLE domain files to `src/Ble/` (8 files, `.h` -> `.hpp`):**
   - `FTMSServer.h/.cpp` -> `src/Ble/FTMSServer.hpp/.cpp`
   - `HRMClient.h/.cpp` -> `src/Ble/HRMClient.hpp/.cpp`
   - `HRMRepeater.h/.cpp` -> `src/Ble/HRMRepeater.hpp/.cpp`
   - `HRSynthetic.h/.cpp` -> `src/Ble/HRSynthetic.hpp/.cpp`
   - Update all internal `#include` paths to `"Ble/..."`, `"BleCodecs/..."`, etc.
   - Wrap `HRMClient` and `HRMRepeater` declarations and implementations in `namespace echenon { ... }` (update `EchenonModule.h` member types to `echenon::HRMRepeater` and `echenon::HRMClient`).
   - **ESP32-only forward-declaration trap (invisible on `env:native`!):** Keep global framework/NimBLE forward declarations **outside** `namespace echenon { ... }`:
     - `src/Ble/HRMClient.hpp`: `class EventBus; class NimBLEClient;` (`L19-L20`)
     - `src/Ble/HRMRepeater.hpp`: `class EventBus; class NimBLECharacteristic;` (`L16-L17`)

2. **Move Diagnostics domain files to `src/Diagnostics/` (10 files, `.h` -> `.hpp`):**
   - `DiagnosticsModule.h/.cpp` -> `src/Diagnostics/DiagnosticsModule.hpp/.cpp`
   - `DiagnosticsRoutes.h/.cpp` -> `src/Diagnostics/DiagnosticsRoutes.hpp/.cpp`
   - `SignalLogger.h/.cpp` -> `src/Diagnostics/SignalLogger.hpp/.cpp`
   - `CalibrationRig.h/.cpp` -> `src/Diagnostics/CalibrationRig.hpp/.cpp`
   - `QuadratureGenerator.h/.cpp` -> `src/Diagnostics/QuadratureGenerator.hpp/.cpp`
   - Update all internal `#include` paths to `"Diagnostics/..."`, `"PowerModel/..."`, `"SignalMath/..."`, `"RideExport/..."`.

3. **Fix dead `DiagnosticsModule::tick()`:**
   - Remove `#include "interfaces/ITickable.hpp"` and `: public ITickable` from `src/Diagnostics/DiagnosticsModule.hpp`.
   - Remove `void tick(uint32_t currentMillis) override;` declaration and its no-op definition in `src/Diagnostics/DiagnosticsModule.cpp`.
   - Remove unused `#include "interfaces/ITickable.hpp"` from `test/test_native/test_diagnostics_module.cpp` and `test/test_native/test_diagnostics_routes.cpp`.

4. **Unify `SignalLogger` into `namespace echenon` & remove `Rob<>`:**
   - Wrap `SignalLogger` declaration (`src/Diagnostics/SignalLogger.hpp`) and implementation (`src/Diagnostics/SignalLogger.cpp`) inside `namespace echenon { ... }`. **ESP32-only traps (invisible on `env:native` because `SignalLogger.cpp:8` is `#ifdef WITH_SIGNAL_LOGGER`!):**
     - Keep `class PsychicHttpServer; class EventBus; class AuthManager;` forward declarations (`L26-L28`) **outside** `namespace echenon { ... }`.
     - Update the unqualified `#include "SignalLogger.h"` at `SignalLogger.cpp:10` to `#include "Diagnostics/SignalLogger.hpp"`.
     - Verify `s_instance` (`L27`), `s_on_pool_ovf` (`L52`), and `onEncoderRotateCallback` (`L61`) `SignalLogger*` types/casts resolve cleanly inside/with `namespace echenon`.
   - Remove the 5 `friend struct SignalLogger_*` declarations from `SignalLogger.hpp`.
   - Add `const` read-only getters on `echenon::SignalLogger`:
     - `static constexpr size_t rideLogCapacity() { return kRideLogMaxRows; }`
     - `const DecimationRow* getRideLogBuffer() const { return _rideLogBuffer; }`
     - `size_t getRideLogCount() const { return _rideLogCount; }`
     - `size_t getRideLogHead() const { return _rideLogHead; }`
     - `const DecimationRow& getCurrentRow() const { return _currentRow; }`
     - `size_t getEventLogCount() const { return _eventLogCount; }`
   - In `src/echenon/EchenonModule.cpp`:
     - **Delete** the entire `Rob<>` template struct and `SignalLogger_*` friend-injection block (`L26-L62`).
     - Update the `/api/echenon/live` `#ifdef WITH_SIGNAL_LOGGER` block to use `_signalLogger.getRideLogBuffer()`, `getRideLogCount()`, `getRideLogHead()`, `getEventLogCount()`, `getCurrentRow()`, and `echenon::SignalLogger::rideLogCapacity()`.
   - In `src/echenon/EchenonModule.h`: update member type to `echenon::SignalLogger _signalLogger;`.

5. **Update `src/echenon/EchenonModule.h/.cpp` and the 5 test files:**
   - Update all moved `#include` paths in `EchenonModule.h/.cpp` to `"Ble/..."` and `"Diagnostics/..."`.
   - Update `#include` paths in `test_diagnostics_module.cpp`, `test_diagnostics_routes.cpp`, `test_ftms_server.cpp`, `test_quadrature_generator.cpp`, `test_signal_logger.cpp` (keep their `.cpp` unity-includes pointed at the new `"Diagnostics/..."` / `"Ble/..."` paths temporarily until `WO-26.6` removes all `src/` `.cpp` includes cleanly).
   - Update SPDX `Module:` comment lines in moved files.

6. **Verify invariants:**
   - `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'` returns empty.
   - `git grep -n 'echenon/\(FTMSServer\|HRMClient\|HRMRepeater\|HRSynthetic\|DiagnosticsModule\|DiagnosticsRoutes\|SignalLogger\|CalibrationRig\|QuadratureGenerator\)' src/ test/ lib/` returns empty.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Confirm `git status` touches only `allowed_files`.
3. Record receipt via `pa wo verify WO-26.3` and complete Part II of this `WORKORDER.md`.
4. Commit changes on the Work Order branch.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Implementation Commit SHA:** `6fc8cd40680dee6eb3abbbf8c2a765ddd578c743`
- **Receipt ID:** `rcpt_d759967e8c56`
- **Verified Tree Hash:** `d759967e8c56c558b9482c125a8b48b7f270175aaa396776092ad698062774a6`
- **Native Verification:** `pio test -e native --verbose` — **281 passed, 0 failed, 0 errors** (32 test suites)

### Summary of Changes
1. Moved 8 BLE files from `src/echenon/` to `src/Ble/` with `.hpp` headers using plain `mv` (`FTMSServer`, `HRMClient`, `HRMRepeater`, `HRSynthetic`), updated `#include` paths and SPDX `Module:` headers.
2. Wrapped `HRMClient` and `HRMRepeater` declarations and implementations in `namespace echenon` while keeping global forward declarations (`EventBus`, `NimBLEClient`, `NimBLECharacteristic`) outside `namespace echenon`. Qualified `HRMRepeater::encode0x2A37` wrappers with `::echenon::encode0x2A37` and updated `EchenonModule.h` return/member types to `echenon::HRMRepeater` / `echenon::HRMClient`.
3. Moved 10 Diagnostics files from `src/echenon/` to `src/Diagnostics/` with `.hpp` headers using plain `mv` (`DiagnosticsModule`, `DiagnosticsRoutes`, `SignalLogger`, `CalibrationRig`, `QuadratureGenerator`), updated `#include` paths and SPDX `Module:` headers.
4. Dropped dead `ITickable` inheritance, `#include "interfaces/ITickable.hpp"`, and no-op `tick()` from `DiagnosticsModule.hpp/.cpp`, and removed unused `ITickable.hpp` includes from `test_diagnostics_module.cpp` and `test_diagnostics_routes.cpp`.
5. Wrapped `SignalLogger` declaration and implementation in `namespace echenon` while keeping global forward declarations (`PsychicHttpServer`, `EventBus`, `AuthManager`) outside `namespace echenon`, changed `#include "SignalLogger.h"` to `#include "Diagnostics/SignalLogger.hpp"`, ensured `s_instance`, `s_on_pool_ovf`, and `onEncoderRotateCallback` resolve `SignalLogger*` inside `namespace echenon`, removed the 5 `friend struct SignalLogger_*` declarations, and added the 6 `const`/`constexpr` read-only accessors.
6. Deleted the `Rob<>` template and `SignalLogger_*` friend-injection block from `src/echenon/EchenonModule.cpp`, migrated `/api/echenon/live` to the read-only accessors and `echenon::SignalLogger::rideLogCapacity()`, and updated `EchenonModule.h` member type to `echenon::SignalLogger`.
7. Updated `#include` paths in the 5 listed native test files (`test_diagnostics_module.cpp`, `test_diagnostics_routes.cpp`, `test_ftms_server.cpp`, `test_quadrature_generator.cpp`, `test_signal_logger.cpp`).

### Invariant Checks
- `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'`: empty (0 matches)
- `git grep -n 'echenon/\(FTMSServer\|HRMClient\|HRMRepeater\|HRSynthetic\|DiagnosticsModule\|DiagnosticsRoutes\|SignalLogger\|CalibrationRig\|QuadratureGenerator\)' src/ test/ lib/`: empty (0 matches)
- `git grep -n '"SignalLogger\.h"' src/ test/ lib/`: empty (0 matches)
- `git ls-files | sort -f | uniq -di | wc -l`: `0`
- Forbidden paths untouched (`src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`).
