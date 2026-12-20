---
schema_version: 1
wo_id: WO-26.6
pr_id: PR-26
title: Enable test_build_src in env:native, remove all remaining Echenon .cpp unity-build
  includes, and audit PR-26 invariants
complexity: standard
depends_on:
- WO-26.5
status: COMPLETED
allowed_files:
- platformio.ini
- src/Sensors/**
- src/Calibration/**
- src/Telemetry/**
- src/Session/**
- src/Upload/**
- src/Ble/**
- src/Diagnostics/**
- test/test_native/**
forbidden_files:
- src/idf_component.yml
- framework/**
- hardware/**
- web/**
- tools/**
- docs/**
- CMakeLists.txt
- src/main.cpp
- lib/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 84bd89de70ceb88616f5f647aae6546cc230385b5b5d5bd24cb4f6b27a2d1201
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_6fa2923a95e2
  commit_sha: f119a013317c51dfdc77b2fbc33733482b606d60
  files_modified:
  - platformio.ini
  - src/Calibration/CalibrationModule.hpp
  - src/Telemetry/LiveFeed.hpp
  - src/Upload/UploadRoutes.hpp
  - test/test_native/test_cadence_sensor.cpp
  - test/test_native/test_diagnostics_module.cpp
  - test/test_native/test_diagnostics_routes.cpp
  - test/test_native/test_ftms_server.cpp
  - test/test_native/test_quadrature_generator.cpp
  - test/test_native/test_recalibration.cpp
  - test/test_native/test_ride_persistence.cpp
  - test/test_native/test_session_manager.cpp
  - test/test_native/test_strava_uploader.cpp
  - test/test_native/test_upload_queue.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.584 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.6 — Enable test_build_src in env:native, remove all remaining Echenon .cpp unity-build includes, and audit PR-26 invariants

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.6` for `PR-26`.

Eliminate ALL remaining Echenon unity-build `#include "*.cpp"` hacks in `test/test_native/` by enabling `test_build_src = yes` with `build_src_filter = +<*> -<main.cpp>` in `platformio.ini` `[env:native]`. Audit every `PR-26` structural invariant (`Rob<>`, lazy `static bool` in `tick()`, `.h` authored headers, stale `src/echenon/` references, case-collision check) so the branch is ready for the PA's clean 3-env ESP32-S3 builds, ELF size reports, and Cold-Firewall audit.

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `platformio.ini`, `src/<Domain>/**` (only minimal `#ifndef UNIT_TEST` guards if a domain `.cpp` fails native compilation), and `test/test_native/**`.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `CMakeLists.txt`, `src/main.cpp`, `lib/**`.
- **Framework `.cpp` includes exception:** Do **NOT** remove these 4 `framework/` `.cpp` includes in `test/test_native/` (and do NOT add `framework/modules` or `framework/lib` to `[env:native]` `lib_extra_dirs`):
  - `test/test_native/test_ftms_server.cpp`: `#include "modules/EventBus/EventBus.cpp"`
  - `test/test_native/test_ota_deferral_and_mcp.cpp`: `#include "modules/MCPServer/MCPToolRegistry.cpp"`
  - `test/test_native/test_release_readiness.cpp`: `#include "modules/PreconditionEngine/PreconditionEngine.cpp"`
  - `test/test_native/test_strava_uploader.cpp`: `#include "lib/Redactor/Redactor.cpp"`
- **Non-goals:** Do NOT refactor logic, `std::function`, Arduino `String`, or Doxygen comments (`PR-27`). Do NOT change test assertions or reduce test count below `280`.

## 3. Line-Item Instructions

1. **Enable `test_build_src` in `platformio.ini` `[env:native]`:**
   - Add:
     ```ini
     test_build_src = yes
     build_src_filter =
         +<*>
         -<main.cpp>
     ```
   - Verify `[env:native]` keeps `lib_ldf_mode = chain` and does NOT include `framework/modules` in `lib_extra_dirs`.

2. **Remove ALL remaining Echenon `#include "*.cpp"` hacks from `test/test_native/*.cpp`:**
   - `test_cadence_sensor.cpp`: remove `CadenceSensor.cpp`, `ResistanceSensor.cpp`.
   - `test_diagnostics_module.cpp`: remove `DiagnosticsModule.cpp`.
   - `test_diagnostics_routes.cpp`: remove `DiagnosticsRoutes.cpp`.
   - `test_ftms_server.cpp`: remove `FTMSServer.cpp` (keep `modules/EventBus/EventBus.cpp`).
   - `test_quadrature_generator.cpp`: remove `QuadratureGenerator.cpp`.
   - `test_recalibration.cpp`: remove `CalibrationWizard.cpp`, `RecalibrationUI.cpp`.
   - `test_ride_persistence.cpp`: remove `RidePersistence.cpp`.
   - `test_session_manager.cpp`: remove `SessionManager.cpp`, `SessionRoutes.cpp`, `UploadRoutes.cpp`, `LiveFeed.cpp`, `IntervalsIcuUploader.cpp`, `WahooUploader.cpp` (and any `// NOTE: ... unity-included` stale comments across `test_diagnostics_routes.cpp`, `test_intervals_uploader.cpp`, `test_wahoo_uploader.cpp`).
   - `test_strava_uploader.cpp`: remove `StravaUploader.cpp` (keep `lib/Redactor/Redactor.cpp`).
   - `test_upload_queue.cpp`: remove `UploadQueue.cpp`.
   - Fix any missing `#ifndef UNIT_TEST` include guards inside `src/<Domain>/*.cpp` if `test_build_src` surfaces an ESP32-only header on host.

3. **Run full `PR-26` structural invariant checks and record output in Completion Report:**
   - `pio test -e native --verbose` (`>= 280` passed, `0` failed, `0` errors).
   - `git ls-files | sort -f | uniq -di | wc -l` == `0` (macOS case-collision check).
   - `find src lib -type f -name '*.h'` == empty (all authored headers are `.hpp`).
   - `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'` == empty.
   - `git grep -n "src/echenon" -- ':!docs/' ':!.agents/' ':!framework/' ':!AGENTS.md' ':!GEMINI.md' ':!.memory/'` == empty (confirm `test_release_readiness.cpp` only forbids `-include src/echenon/LiveFeed.h` as a negative regression string if desired).
   - `git grep -n '\.cpp"' src/ test/test_native/` returns ONLY the 4 `framework/` `.cpp` includes (plus any `readTextFile(root / "src/...")` test assertions in `test_release_readiness.cpp`).
   - `git grep -n "static bool s_" src/` == empty.
   - `git grep -n "StravaUploader" src/Upload/IntervalsIcuUploader.* src/Upload/WahooUploader.*` == empty.
   - Confirm `src/idf_component.yml` is intact and unmodified relative to `PR-25` HEAD (`20009ed`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Include the invariant check outputs in `## Completion Report`.
3. Note that clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) and `pio_size_report` ELF sanity checks will be executed by the Tier 2 Principal Architect via `pio-antigravity_pio` MCP immediately after `WO-26.6`.
4. Record receipt via `pa wo verify WO-26.6` and complete Part II of this `WORKORDER.md`.
5. Commit changes on the Work Order branch.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
