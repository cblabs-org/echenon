---
schema_version: 1
wo_id: WO-27.3
pr_id: PR-27
title: House style, TAG, Exported headers, Doxygen @brief, and constants sweep — Batch
  A (lib/, Ble/, Sensors/, Telemetry/, main)
complexity: mechanical
depends_on:
- WO-27.2
status: COMPLETED
allowed_files:
- lib/BleCodecs/FTMSData.hpp
- lib/BleCodecs/HREncoding.hpp
- lib/BleCodecs/HREvents.hpp
- lib/BleCodecs/HRParsing.hpp
- lib/PowerModel/LevelMapping.cpp
- lib/PowerModel/LevelMapping.hpp
- lib/PowerModel/PowerEngine.cpp
- lib/PowerModel/PowerEngine.hpp
- lib/PowerModel/PowerTable.hpp
- lib/PowerModel/PowerTableDefault.hpp
- lib/RideExport/RideStore.cpp
- lib/RideExport/RideStore.hpp
- lib/RideExport/TCXGenerator.cpp
- lib/RideExport/TCXGenerator.hpp
- lib/SignalMath/RunawayDetector.cpp
- lib/SignalMath/RunawayDetector.hpp
- lib/SignalMath/SignalLogic.hpp
- lib/UploadCore/IUploader.hpp
- lib/UploadCore/UploadTransport.hpp
- src/Ble/FTMSServer.cpp
- src/Ble/FTMSServer.hpp
- src/Ble/HRMClient.cpp
- src/Ble/HRMClient.hpp
- src/Ble/HRMRepeater.cpp
- src/Ble/HRMRepeater.hpp
- src/Ble/HRSynthetic.cpp
- src/Ble/HRSynthetic.hpp
- src/Sensors/BikeSensorModule.cpp
- src/Sensors/BikeSensorModule.hpp
- src/Sensors/CadenceSensor.cpp
- src/Sensors/CadenceSensor.hpp
- src/Sensors/ResistanceSensor.cpp
- src/Sensors/ResistanceSensor.hpp
- src/Telemetry/LiveFeed.cpp
- src/Telemetry/LiveFeed.hpp
- src/main.cpp
forbidden_files:
- framework/
- hardware/
- web/
- src/idf_component.yml
- platformio.ini
- CMakeLists.txt
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 9e56f6fe840a2d8dceb65ca29e5f3c94964bd77b4808c54adf6248565fe97945
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_1596252aee9e
  commit_sha: 4641a46f262785527a775ae1d2e750854aa53361
  files_modified:
  - lib/BleCodecs/FTMSData.hpp
  - lib/BleCodecs/HREncoding.hpp
  - lib/BleCodecs/HREvents.hpp
  - lib/BleCodecs/HRParsing.hpp
  - lib/PowerModel/LevelMapping.cpp
  - lib/PowerModel/LevelMapping.hpp
  - lib/PowerModel/PowerEngine.cpp
  - lib/PowerModel/PowerEngine.hpp
  - lib/PowerModel/PowerTable.hpp
  - lib/PowerModel/PowerTableDefault.hpp
  - lib/RideExport/RideStore.cpp
  - lib/RideExport/RideStore.hpp
  - lib/RideExport/TCXGenerator.cpp
  - lib/RideExport/TCXGenerator.hpp
  - lib/SignalMath/RunawayDetector.cpp
  - lib/SignalMath/RunawayDetector.hpp
  - lib/SignalMath/SignalLogic.hpp
  - lib/UploadCore/IUploader.hpp
  - lib/UploadCore/UploadTransport.hpp
  - src/Ble/FTMSServer.cpp
  - src/Ble/FTMSServer.hpp
  - src/Ble/HRMClient.cpp
  - src/Ble/HRMClient.hpp
  - src/Ble/HRMRepeater.cpp
  - src/Ble/HRMRepeater.hpp
  - src/Ble/HRSynthetic.cpp
  - src/Ble/HRSynthetic.hpp
  - src/Sensors/BikeSensorModule.cpp
  - src/Sensors/BikeSensorModule.hpp
  - src/Sensors/CadenceSensor.cpp
  - src/Sensors/CadenceSensor.hpp
  - src/Sensors/ResistanceSensor.cpp
  - src/Sensors/ResistanceSensor.hpp
  - src/Telemetry/LiveFeed.cpp
  - src/Telemetry/LiveFeed.hpp
  - src/main.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.588 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.3 — House style, TAG, Exported headers, Doxygen @brief, and constants sweep — Batch A (lib/, Ble/, Sensors/, Telemetry/, main)

## 1. Role & Objective

Apply the `framework-expert` House Style Guide (`.agents/skills/framework-expert/coding-patterns/style-guide.md`) across all **36 files in Batch A** (`lib/`, `src/Ble/`, `src/Sensors/`, `src/Telemetry/`, `src/main.cpp`):
1. Standardize every `TAG` declaration to `static constexpr const char* TAG = "<ClassName>";`.
2. Add canonical `Exported Functions/Classes:` (or `Exported Classes:` / `Exported Functions:`) header blocks — **interface-grouped** for classes implementing framework interfaces (`ITickable`, `IWebContributor`, `IBLEServiceProvider`, `IBLEClientProvider`, etc.) — to every file header block in `allowed_files`.
3. Add Doxygen `@brief` comments to all public/protected methods missing them across every `.hpp` header in `allowed_files` (especially `lib/RideExport/RideStore.hpp`, `lib/UploadCore/IUploader.hpp`, `lib/UploadCore/UploadTransport.hpp`, and spot-checking all others). Note: `release-audit-checks.sh` looks for `/** ... */` Doxygen blocks immediately above declarations (`///` single-line comments may trigger false positives in `missing_doxygen`, so prefer `/** @brief ... */`!).
4. Add inline comments to undocumented constants (`src/Ble/HRMClient.hpp` `kRingSize` and any other bare `constexpr` constants in Batch A).

## 2. Strict Boundary Box & Constraints

- **ONLY modify files in `allowed_files`.**
- **ZERO behavioral, logic, signature, or identifier renames!** Comments and `static constexpr const char* TAG` qualifiers ONLY (do NOT rename member variables, methods, constants, or structs — renaming `kRingSize` or struct fields would break callers!).
- Keep SPDX Apache-2.0, `Module:`, and `Description:` lines intact in every file header.
- Do NOT touch Batch B files (`src/Calibration/`, `src/Diagnostics/`, `src/Session/`, `src/Upload/`).
- Do NOT run `pio run` or `git checkout`/`push`/`branch`.

## 3. Line-Item Instructions

1. **Standardize `TAG` declarations** (and update their `ESP_LOG*` call sites if identifier changes):
   - `lib/RideExport/RideStore.cpp`: `constexpr const char* TAG = "RideStore";` -> `static constexpr const char* TAG = "RideStore";` (check anonymous namespace — `static` inside anonymous namespace is harmless and matches grep rule cleanly; or place at file scope as `static constexpr const char* TAG = "RideStore";` to match house style unambiguously).
   - `src/Ble/FTMSServer.cpp`: `constexpr const char* FTMS_TAG = "FTMSServer";` -> `static constexpr const char* TAG = "FTMSServer";` (and update any `ESP_LOG*(FTMS_TAG, ...)` to `ESP_LOG*(TAG, ...)`).
   - `src/Ble/HRMRepeater.cpp`: `static const char* TAG = "HRMRepeater";` -> `static constexpr const char* TAG = "HRMRepeater";`.
   - `src/Ble/HRMClient.cpp`: `static const char* TAG = "HRMClient";` -> `static constexpr const char* TAG = "HRMClient";`.
   - `src/Sensors/BikeSensorModule.cpp`: `static const char* TAG = "BikeSensorModule";` -> `static constexpr const char* TAG = "BikeSensorModule";`.
   - (Check all other Batch A `.cpp` files for any `TAG` declarations too!)

2. **Add `Exported Functions/Classes:` (or `Exported Classes:`) header lists to ALL 36 files**:
   - Follow `.agents/skills/framework-expert/coding-patterns/style-guide.md` §3:
     - Flat list for pure data/utility headers and non-interface classes.
     - **Interface-grouped** list for interface-implementing classes (`FTMSServer`, `HRMClient`, `HRMRepeater`, `HRSynthetic`, `BikeSensorModule`, `LiveFeed`): Lifecycle / Own Public API first, then one heading per implemented interface (`ITickable`, `IWebContributor`, `IBLEServiceProvider`, `IBLEClientProvider`), blank comment line between groups, one line per method.
   - For `.cpp` files: summarize the class/functions implemented (matching the `.hpp` API accurately — no phantom APIs!).
   - For `src/main.cpp`: list `setup()`, `loop()`, and key module wiring / OTA hook functions.

3. **Doxygen `/** @brief ... */` sweep on all Batch A `.hpp` files**:
   - Ensure every `public:` and `protected:` method declaration (including constructors/destructors and pure virtual methods) has a `/** @brief ... */` comment (convert `///` to `/** @brief ... */` on files flagged by `missing_doxygen`: `RideStore.hpp`, `IUploader.hpp`, `UploadTransport.hpp`, and check all other Batch A `.hpp` files).

4. **Inline comments on undocumented constants**:
   - `src/Ble/HRMClient.hpp:88`: add trailing comment to `static constexpr size_t kRingSize = 4;`.
   - Check all other `static constexpr` / `constexpr` declarations in Batch A headers.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` — verify ALL tests pass.
2. Stamp cryptographic receipt with `~/.local/bin/pa wo verify WO-27.3`.
3. Complete `## Completion Report` with exact post-verify `git log -1 --oneline` commit SHA, files updated (`36`), `TAG` fixes, header blocks added (`36`), Doxygen blocks added/converted, and native test count.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Files updated:** 36 / 36 Batch A `allowed_files` (exact match, zero stray edits).
- **Zero behavioral / logic / signature / identifier renames:** Preserved `FTMSServer.hpp:16` (`interfaces/ITickable.hpp`) and `FTMSServer.cpp:37` (`extern uint32_t millis();`) untouched as documented `WO-27.2` exceptions.
- **TAG declarations standardized (5 files):**
  - `lib/RideExport/RideStore.cpp`: `constexpr const char* TAG` -> `static constexpr const char* TAG = "RideStore";`
  - `src/Ble/FTMSServer.cpp`: `constexpr const char* FTMS_TAG` -> `static constexpr const char* TAG = "FTMSServer";` + updated all 8 `ESP_LOG*(FTMS_TAG, ...)` call sites to `TAG`
  - `src/Ble/HRMRepeater.cpp`: `static const char* TAG` -> `static constexpr const char* TAG = "HRMRepeater";`
  - `src/Ble/HRMClient.cpp`: `static const char* TAG` -> `static constexpr const char* TAG = "HRMClient";`
  - `src/Sensors/BikeSensorModule.cpp`: `static const char* TAG` -> `static constexpr const char* TAG = "BikeSensorModule";`
- **Canonical `Exported Functions/Classes:` / `Exported Classes:` headers added:** 36 / 36 files (interface-grouped for `FTMSServer`, `HRMClient`, `HRMRepeater`, `HRSynthetic`, `BikeSensorModule`, `LiveFeed`, `InMemoryRideFileSystem`, and `InMemorySecretStore`).
- **Doxygen `/** @brief ... */` sweep:** Added/converted 331 `/** ... */` Doxygen blocks (replacing 355 `///` doc lines, including `RideStore.hpp`, `IUploader.hpp`, `UploadTransport.hpp`, and all other Batch A `.hpp` headers). Zero undocumented public/protected methods remain.
- **Inline constant comments added:** Added trailing comments on `src/Ble/HRMClient.hpp` (`kRingSize`) plus bare `constexpr` constants across `FTMSData.hpp`, `HREvents.hpp`, `LevelMapping.hpp`, `PowerEngine.hpp`, `TCXGenerator.hpp`, `TCXGenerator.cpp` (`HASH_SIZE`), `SignalLogic.hpp`, `HRSynthetic.cpp`, `LiveFeed.cpp`, and `src/main.cpp`.
- **Verification:** `pio test -e native --verbose` -> `281 test cases: 281 succeeded in 00:00:02.746` (33 test suites, PASSED).
