---
schema_version: 1
wo_id: WO-27.4
pr_id: PR-27
title: House style, TAG, Exported headers, Doxygen @brief, and constants sweep — Batch
  B (Calibration/, Diagnostics/, Session/, Upload/)
complexity: mechanical
depends_on:
- WO-27.2
status: COMPLETED
allowed_files:
- src/Calibration/CalibrationModule.cpp
- src/Calibration/CalibrationModule.hpp
- src/Calibration/CalibrationWizard.cpp
- src/Calibration/CalibrationWizard.hpp
- src/Calibration/RecalibrationUI.cpp
- src/Calibration/RecalibrationUI.hpp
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
- src/Session/RidePersistence.cpp
- src/Session/RidePersistence.hpp
- src/Session/SessionManager.cpp
- src/Session/SessionManager.hpp
- src/Session/SessionRoutes.cpp
- src/Session/SessionRoutes.hpp
- src/Upload/EspUploaderHttpClient.cpp
- src/Upload/EspUploaderHttpClient.hpp
- src/Upload/IntervalsIcuUploader.cpp
- src/Upload/IntervalsIcuUploader.hpp
- src/Upload/KeyManagerSecretStore.cpp
- src/Upload/KeyManagerSecretStore.hpp
- src/Upload/StravaUploader.cpp
- src/Upload/StravaUploader.hpp
- src/Upload/UploadQueue.cpp
- src/Upload/UploadQueue.hpp
- src/Upload/UploadRoutes.cpp
- src/Upload/UploadRoutes.hpp
- src/Upload/WahooUploader.cpp
- src/Upload/WahooUploader.hpp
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
spec_hash: 27103b9b4aba8437368525a182617577160a9a03e1ee55c61553f39b495b1c11
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_db67d05570b7
  commit_sha: 22142c3f65f3ea3c1d2f11af1845853b22da41da
  files_modified:
  - src/Calibration/CalibrationModule.cpp
  - src/Calibration/CalibrationModule.hpp
  - src/Calibration/CalibrationWizard.cpp
  - src/Calibration/CalibrationWizard.hpp
  - src/Calibration/RecalibrationUI.cpp
  - src/Calibration/RecalibrationUI.hpp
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
  - src/Session/RidePersistence.cpp
  - src/Session/RidePersistence.hpp
  - src/Session/SessionManager.cpp
  - src/Session/SessionManager.hpp
  - src/Session/SessionRoutes.cpp
  - src/Session/SessionRoutes.hpp
  - src/Upload/EspUploaderHttpClient.cpp
  - src/Upload/EspUploaderHttpClient.hpp
  - src/Upload/IntervalsIcuUploader.cpp
  - src/Upload/IntervalsIcuUploader.hpp
  - src/Upload/KeyManagerSecretStore.cpp
  - src/Upload/KeyManagerSecretStore.hpp
  - src/Upload/StravaUploader.cpp
  - src/Upload/StravaUploader.hpp
  - src/Upload/UploadQueue.cpp
  - src/Upload/UploadQueue.hpp
  - src/Upload/UploadRoutes.cpp
  - src/Upload/UploadRoutes.hpp
  - src/Upload/WahooUploader.cpp
  - src/Upload/WahooUploader.hpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.716 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.4 — House style, TAG, Exported headers, Doxygen @brief, and constants sweep — Batch B (Calibration/, Diagnostics/, Session/, Upload/)

## 1. Role & Objective

Apply the `framework-expert` House Style Guide (`.agents/skills/framework-expert/coding-patterns/style-guide.md`) across all **36 files in Batch B** (`src/Calibration/`, `src/Diagnostics/`, `src/Session/`, `src/Upload/`):
1. Standardize every `TAG` declaration to `static constexpr const char* TAG = "<ClassName>";`.
2. Add canonical `Exported Functions/Classes:` (or `Exported Classes:`) header blocks — **interface-grouped** for classes implementing framework interfaces (`IConfigurable`, `IWebContributor`, `IMCPContributor`, `ITickable`, `IDataSource`, `IPreconditionContributor`, `IUploader`, `ISecretStore`, `IHttpClient`, etc.) — to every file header block in `allowed_files`.
3. Add Doxygen `@brief` comments to all public/protected methods missing them across every `.hpp` header in `allowed_files` (especially `src/Diagnostics/DiagnosticsRoutes.hpp`, `src/Upload/EspUploaderHttpClient.hpp`, `src/Upload/KeyManagerSecretStore.hpp`, and spot-checking all others — prefer `/** @brief ... */` so `release-audit-checks.sh` recognizes them cleanly!).
4. Add inline comments to undocumented constants (`src/Upload/UploadQueue.hpp`: `EVENT_UPLOAD_TOPIC`, `EVENT_RING_SIZE`, and any other bare `constexpr` constants in Batch B).

## 2. Strict Boundary Box & Constraints

- **ONLY modify files in `allowed_files`.**
- **ZERO behavioral, logic, signature, or identifier renames!** Comments and `static constexpr const char* TAG` qualifiers ONLY (do NOT rename member variables, methods, constants, or structs!).
- Keep SPDX Apache-2.0, `Module:`, and `Description:` lines intact in every file header.
- Do NOT touch Batch A files (`lib/`, `src/Ble/`, `src/Sensors/`, `src/Telemetry/`, `src/main.cpp`).
- Do NOT run `pio run` or `git checkout`/`push`/`branch`.

## 3. Line-Item Instructions

1. **Standardize `TAG` declarations**:
   - `src/Calibration/CalibrationModule.cpp`: `static const char* TAG = "CalibrationModule";` -> `static constexpr const char* TAG = "CalibrationModule";`.
   - `src/Diagnostics/SignalLogger.cpp`: `static const char* TAG = "SignalLogger";` -> `static constexpr const char* TAG = "SignalLogger";`.
   - `src/Session/SessionManager.cpp`: `constexpr const char* TAG = "SessionManager";` -> `static constexpr const char* TAG = "SessionManager";` (file scope or inside anonymous namespace with `static`).
   - `src/Session/RidePersistence.cpp`: `constexpr const char* TAG = "RidePersistence";` -> `static constexpr const char* TAG = "RidePersistence";`.
   - Verify `StravaUploader.cpp`, `WahooUploader.cpp`, `IntervalsIcuUploader.cpp` already have `static constexpr const char* TAG = "<ClassName>";`.

2. **Add `Exported Functions/Classes:` (or `Exported Classes:`) header lists to ALL 36 files**:
   - Follow `.agents/skills/framework-expert/coding-patterns/style-guide.md` §3:
     - **Interface-grouped** for: `CalibrationModule`, `DiagnosticsModule`, `SessionManager`, `SessionRoutes`, `UploadQueue`, `UploadRoutes`, `StravaUploader`, `IntervalsIcuUploader`, `WahooUploader`, `EspUploaderHttpClient`, `KeyManagerSecretStore`.
     - Flat list for non-interface helper classes/files.
     - Match actual methods accurately (zero phantom APIs!).

3. **Doxygen `/** @brief ... */` sweep on all Batch B `.hpp` files**:
   - Ensure every `public:` and `protected:` method declaration has a `/** @brief ... */` comment (especially converting `///` or adding missing comments in `DiagnosticsRoutes.hpp`, `EspUploaderHttpClient.hpp`, `KeyManagerSecretStore.hpp`).

4. **Inline comments on undocumented constants**:
   - `src/Upload/UploadQueue.hpp`: add trailing inline comments to `EVENT_UPLOAD_TOPIC` and `EVENT_RING_SIZE`.
   - Check all other `static constexpr` / `constexpr` declarations in Batch B headers.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` — verify ALL tests pass.
2. Stamp cryptographic receipt with `~/.local/bin/pa wo verify WO-27.4`.
3. Complete `## Completion Report` with exact post-verify `git log -1 --oneline` commit SHA, files updated (`36`), `TAG` fixes, header blocks added (`36`), Doxygen blocks added/converted, and native test count.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

Applied the `framework-expert` House Style Guide across all **36** Batch B files (`src/Calibration/`, `src/Diagnostics/`, `src/Session/`, `src/Upload/`) with zero behavioral, logic, signature, or identifier changes:

- **Files modified:** 36 (all within `allowed_files`; no Batch A, `framework/`, `hardware/`, `web/`, `src/idf_component.yml`, `platformio.ini`, or `CMakeLists.txt` edits)
- **`TAG` standardization (4 fixed, 3 verified):**
  - Fixed to `static constexpr const char* TAG = "<ClassName>";`: `CalibrationModule.cpp`, `SignalLogger.cpp`, `SessionManager.cpp`, `RidePersistence.cpp`
  - Verified compliant: `StravaUploader.cpp`, `WahooUploader.cpp`, `IntervalsIcuUploader.cpp`
- **Canonical `Exported Functions/Classes:` headers:** Added to all **36** files (interface-grouped for interface-implementing classes: `CalibrationModule`, `SessionManager`, `SessionRoutes`, `UploadQueue`, `UploadRoutes`, `StravaUploader`, `IntervalsIcuUploader`, `WahooUploader`, `EspUploaderHttpClient`, `KeyManagerSecretStore`; section-grouped for `DiagnosticsModule`; flat lists for remaining helper pairs), preserving SPDX Apache-2.0, `Module:`, and `Description:` lines.
- **Doxygen `/** @brief ... */` sweep:** **519** `@brief` blocks added/converted (**512** `///` doc comments converted + **7+** previously undocumented methods annotated across `CalibrationModule.hpp`, `CalibrationWizard.hpp`, `RecalibrationUI.hpp`, `DiagnosticsModule.hpp`, `DiagnosticsRoutes.hpp`, `EspUploaderHttpClient.hpp`, `KeyManagerSecretStore.hpp`, `SessionRoutes.hpp`, `UploadQueue.hpp`, `UploadRoutes.hpp`, etc.). Zero leftover `///` doc lines in Batch B `.hpp` files.
- **Constants inline comments:** Added inline comments on `EVENT_UPLOAD_TOPIC` and `EVENT_RING_SIZE` (`src/Upload/UploadQueue.hpp`), `EVENT_SESSION_STATE` and `EVENT_SESSION_TOPIC` (`src/Session/SessionManager.hpp`), and the 5 `mcp_schemas::k*SchemaJson` constants (`src/Calibration/CalibrationModule.hpp`).
- **Verification:** `pio test -e native --verbose` — **281/281 tests PASSED** across 33 test suites (2.55s).
