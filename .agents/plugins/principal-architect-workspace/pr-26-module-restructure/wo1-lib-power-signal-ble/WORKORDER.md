---
schema_version: 1
wo_id: WO-26.1
pr_id: PR-26
title: Extract pure libraries PowerModel, SignalMath, and BleCodecs into lib/
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- lib/PowerModel/**
- lib/SignalMath/**
- lib/BleCodecs/**
- platformio.ini
- src/main.cpp
- src/echenon/**
- test/test_native/**
forbidden_files:
- src/idf_component.yml
- framework/**
- hardware/**
- web/**
- tools/**
- docs/**
- CMakeLists.txt
- lib/RideExport/**
- lib/UploadCore/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 9dc512bd42c61e7ede7a49c36406a15199d0a37a711a801db622415fe7b1d905
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_887c8ec82097
  commit_sha: 20797836b4d83840b7043187f38454f9d97679a1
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
  - lib/SignalMath/RunawayDetector.cpp
  - lib/SignalMath/RunawayDetector.hpp
  - lib/SignalMath/SignalLogic.hpp
  - platformio.ini
  - src/echenon/CalibrationRig.cpp
  - src/echenon/CalibrationWizard.h
  - src/echenon/EchenonModule.h
  - src/echenon/FTMSData.h
  - src/echenon/FTMSServer.cpp
  - src/echenon/FTMSServer.h
  - src/echenon/HREncoding.h
  - src/echenon/HREvents.h
  - src/echenon/HRMClient.h
  - src/echenon/HRMRepeater.cpp
  - src/echenon/HRMRepeater.h
  - src/echenon/HRParsing.h
  - src/echenon/HRSynthetic.h
  - src/echenon/LevelMapping.cpp
  - src/echenon/LevelMapping.h
  - src/echenon/PowerEngine.cpp
  - src/echenon/PowerEngine.h
  - src/echenon/PowerTable.h
  - src/echenon/PowerTableDefault.h
  - src/echenon/RecalibrationUI.cpp
  - src/echenon/RecalibrationUI.h
  - src/echenon/ResistanceSensor.cpp
  - src/echenon/RideStore.h
  - src/echenon/RunawayDetector.cpp
  - src/echenon/RunawayDetector.h
  - src/echenon/SessionManager.cpp
  - src/echenon/SignalLogger.h
  - src/echenon/SignalLogic.h
  - src/echenon/TCXGenerator.h
  - test/test_native/test_cadence_sensor.cpp
  - test/test_native/test_ftms_server.cpp
  - test/test_native/test_hr_encoding.cpp
  - test/test_native/test_hr_parsing.cpp
  - test/test_native/test_level_mapping.cpp
  - test/test_native/test_power_engine.cpp
  - test/test_native/test_recalibration.cpp
  - test/test_native/test_runaway_detector.cpp
  - test/test_native/test_session_manager.cpp
  - test/test_native/test_signal_logger.cpp
  - test/test_native/test_signal_logic.cpp
  - test/test_native/test_tcx_generator.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:01.351 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.1 — Extract pure libraries PowerModel, SignalMath, and BleCodecs into lib/

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.1` for `PR-26` (Filesystem Reorganization, Pure Libraries & God-Module Decomposition).

Move the first three pure, host-testable domain libraries (13 files total) out of `src/echenon/` into `lib/` with `.hpp` headers, unify `LevelMapping` into `namespace echenon::LevelMapping`, wire `-I lib` and local `lib_deps` in `platformio.ini`, update all `#include` directives in `src/` and `test/test_native/`, and remove unity-build `#include "*.cpp"` hacks for `PowerEngine.cpp`, `LevelMapping.cpp`, and `RunawayDetector.cpp` from native tests.

**Every test in `env:native` must compile, link, and pass (`>= 280` passing) at the end of this Work Order.**

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `lib/PowerModel/**`, `lib/SignalMath/**`, `lib/BleCodecs/**`, `platformio.ini`, `src/main.cpp`, `src/echenon/**`, `test/test_native/**`.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `CMakeLists.txt`, `lib/RideExport/**`, `lib/UploadCore/**`.
- **Non-goals:** Do NOT alter physics formulas, algorithms, power tables, BLE packet formats, `std::function` usage, Arduino `String` usage, or Doxygen comments. Do NOT add `framework/modules` or `framework/lib` to `[env:native]` `lib_extra_dirs`.
- **Pure library invariant:** None of the 13 files in `lib/PowerModel/`, `lib/SignalMath/`, or `lib/BleCodecs/` may include ESP-IDF, Arduino hardware, or PsychicHttp headers.
- **No forwarding shims:** Delete the original 13 files under `src/echenon/` using `git mv` (updating `.h` -> `.hpp` cleanly).
- **Preserve SPDX headers:** Update only the `Module:` path line in each moved file's header comment.

## 3. Line-Item Instructions

1. **Move 13 files into `lib/` (renaming `.h` -> `.hpp`):**
   - `lib/PowerModel/`:
     - `src/echenon/PowerEngine.h` -> `lib/PowerModel/PowerEngine.hpp`
     - `src/echenon/PowerEngine.cpp` -> `lib/PowerModel/PowerEngine.cpp`
     - `src/echenon/PowerTable.h` -> `lib/PowerModel/PowerTable.hpp`
     - `src/echenon/PowerTableDefault.h` -> `lib/PowerModel/PowerTableDefault.hpp`
     - `src/echenon/LevelMapping.h` -> `lib/PowerModel/LevelMapping.hpp`
     - `src/echenon/LevelMapping.cpp` -> `lib/PowerModel/LevelMapping.cpp`
   - `lib/SignalMath/`:
     - `src/echenon/SignalLogic.h` -> `lib/SignalMath/SignalLogic.hpp`
     - `src/echenon/RunawayDetector.h` -> `lib/SignalMath/RunawayDetector.hpp`
     - `src/echenon/RunawayDetector.cpp` -> `lib/SignalMath/RunawayDetector.cpp`
   - `lib/BleCodecs/`:
     - `src/echenon/FTMSData.h` -> `lib/BleCodecs/FTMSData.hpp`
     - `src/echenon/HRParsing.h` -> `lib/BleCodecs/HRParsing.hpp`
     - `src/echenon/HREncoding.h` -> `lib/BleCodecs/HREncoding.hpp`
     - `src/echenon/HREvents.h` -> `lib/BleCodecs/HREvents.hpp`

2. **Unify `LevelMapping` namespace:**
   - In `lib/PowerModel/LevelMapping.hpp` and `lib/PowerModel/LevelMapping.cpp`, place `namespace LevelMapping { ... }` directly inside `namespace echenon { namespace LevelMapping { ... } }` and remove the old top-level `namespace LevelMapping` and alias `namespace echenon { namespace LevelMapping = ::LevelMapping; }`.
   - Ensure callers using `using namespace echenon; LevelMapping::...` or `echenon::LevelMapping::...` compile cleanly. Update any caller outside `namespace echenon` that lacks `using namespace echenon;` to qualify `echenon::LevelMapping::...`.

3. **Update intra-library `#include` paths:**
   - `PowerEngine.hpp`: `"PowerModel/PowerTable.hpp"`
   - `PowerEngine.cpp`: `"PowerModel/PowerEngine.hpp"`, `"PowerModel/PowerTableDefault.hpp"`
   - `PowerTableDefault.hpp`: `"PowerModel/PowerTable.hpp"`
   - `LevelMapping.cpp`: `"PowerModel/LevelMapping.hpp"`, `"PowerModel/PowerEngine.hpp"`
   - `RunawayDetector.cpp`: `"SignalMath/RunawayDetector.hpp"`
   - `HRParsing.hpp`: `"BleCodecs/HREvents.hpp"`

4. **Update `platformio.ini`:**
   - Add `-I lib` to `[env:echenon_base] build_flags` AND `[env:native] build_flags`.
   - Add local library names to `lib_deps` in BOTH `[env:echenon_base]` and `[env:native]`:
     - `PowerModel`
     - `SignalMath`
     - `BleCodecs`
   - Do NOT remove `lib_ldf_mode = chain` from `[env:native]` and do NOT alter `SDKCONFIG_DEFAULTS`, `-D WITH_OTA`, or `framework/` paths.
   - Only add minimal `library.json` files inside `lib/PowerModel/`, `lib/SignalMath/`, `lib/BleCodecs/` if PlatformIO LDF skips a `.cpp` file or treats a bare `lib_deps` name as a registry lookup instead of the local `lib/<Name>` folder.

5. **Update `#include` paths across remaining `src/echenon/` and `src/main.cpp`:**
   - Replace every `"echenon/<MovedHeader>.h"` with `"<LibName>/<MovedHeader>.hpp"` (`PowerModel/`, `SignalMath/`, `BleCodecs/`).
   - Confirm `src/echenon/` no longer contains any of the 13 moved files.

6. **Update `test/test_native/` and remove unity-build `.cpp` hacks for moved libs:**
   - Replace every `"echenon/<MovedHeader>.h"` in `test/test_native/*.cpp` with `"<LibName>/<MovedHeader>.hpp"`.
   - **Remove** `#include "echenon/LevelMapping.cpp"` from `test/test_native/test_level_mapping.cpp`.
   - **Remove** `#include "echenon/PowerEngine.cpp"` from `test/test_native/test_power_engine.cpp`.
   - **Remove** `#include "echenon/RunawayDetector.cpp"` from `test/test_native/test_runaway_detector.cpp`.
   - Update `test/test_native/test_level_mapping.cpp:13` from `using namespace LevelMapping;` to `using namespace echenon::LevelMapping;`, and update `echenon::LevelMapping::` qualification in `test_cadence_sensor.cpp`, `test_ftms_server.cpp`, `test_recalibration.cpp`, `test_session_manager.cpp`, and `test_level_mapping.cpp` only where required to compile cleanly.

7. **Check for stale references:**
   - Confirm `git grep -n 'echenon/\(PowerEngine\|PowerTable\|PowerTableDefault\|LevelMapping\|SignalLogic\|RunawayDetector\|FTMSData\|HRParsing\|HREncoding\|HREvents\)' src/ test/ lib/` returns empty.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Confirm `git status` shows only files within `allowed_files` and zero edits to `src/idf_component.yml`, `framework/`, `hardware/`, or `web/`.
3. Record cryptographic receipt via `pa wo verify WO-26.1` (or `pa_wo_verify` if MCP is available) and complete Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md`.
4. Commit changes on the Work Order branch with trailer noting `WO-26.1`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Branch:** `pr-26-module-restructure/wo1-lib-power-signal-ble`
- **Receipt ID:** `rcpt_887c8ec82097`
- **Verification:** `pio test -e native --verbose` -> **PASSED (281/281 tests from 32 test suites in 1.351s, 0 failures, 0 errors)**
- **Library compilation:** Zero `library.json` files needed. PlatformIO LDF discovered and compiled `PowerModel/PowerEngine.cpp`, `PowerModel/LevelMapping.cpp`, and `SignalMath/RunawayDetector.cpp` directly (verified `.pio/build/native/lib542/PowerModel/{PowerEngine,LevelMapping}.o` and `.pio/build/native/lib90d/SignalMath/RunawayDetector.o`).
- **Purity & stale-ref checks:** Zero ESP-IDF, Arduino hardware, or PsychicHttp headers in `lib/`. Zero stale `echenon/(PowerEngine|PowerTable|PowerTableDefault|LevelMapping|SignalLogic|RunawayDetector|FTMSData|HRParsing|HREncoding|HREvents)` references across `src/`, `test/`, `lib/`.
- **Qualification note:** `src/echenon/EchenonModule.h` lines 158 and 165 (outside `namespace echenon`) required explicit `echenon::LevelMapping::` qualification; `test/test_native/test_level_mapping.cpp:13` updated to `using namespace echenon::LevelMapping;`.
- **Tooling note:** `pa wo verify WO-26.1` ran verification, stamped `rcpt_887c8ec82097`, and updated `WORKORDER.md` and `PROJECT.md` frontmatter, then exited 1 at `git add` because of pre-staged `git mv` rename source path `src/echenon/FTMSData.h`. All moved files, edits, `WORKORDER.md`, and `pa`-updated `PROJECT.md` were committed explicitly on the WO branch (note frontmatter `commit_sha` holds pre-commit HEAD `20797836b4d83840b7043187f38454f9d97679a1` from `pa wo verify`).
