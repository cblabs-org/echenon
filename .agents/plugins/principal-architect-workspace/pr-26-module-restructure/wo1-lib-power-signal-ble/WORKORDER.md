---
schema_version: 1
wo_id: WO-26.1
pr_id: PR-26
title: Extract pure libraries PowerModel, SignalMath, and BleCodecs into lib/
complexity: standard
depends_on: []
status: PENDING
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
completion: null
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

_Pending execution._
