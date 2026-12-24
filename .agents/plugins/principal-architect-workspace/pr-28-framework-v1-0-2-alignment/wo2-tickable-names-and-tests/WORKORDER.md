---
schema_version: 1
wo_id: WO-28.2
pr_id: PR-28
title: Add ITickable::getTickName() overrides to all 5 Echenon tickables and native
  v1.0.2 alignment tests
complexity: standard
depends_on:
- WO-28.1
status: COMPLETED
allowed_files:
- src/Sensors/BikeSensorModule.hpp
- src/Ble/FTMSServer.hpp
- src/Ble/HRMClient.hpp
- src/Ble/HRSynthetic.hpp
- src/Session/SessionManager.hpp
- test/test_native/test_v102_alignment.cpp
forbidden_files:
- framework
- platformio.ini
- src/idf_component.yml
- docs/
- SPEC.md
- README.md
- CHANGELOG.md
- hardware/
- web/
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 69b7f51b476b866f331af8aed4814f833c47bc65582d7ea9e4f642d4097b439f
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_5fd9e0c49ce1
  commit_sha: 363a874f2d7cf88e5ff611c0f315ffd549b9879d
  files_modified:
  - src/Ble/FTMSServer.hpp
  - src/Ble/HRMClient.hpp
  - src/Ble/HRSynthetic.hpp
  - src/Sensors/BikeSensorModule.hpp
  - src/Session/SessionManager.hpp
  - test/test_native/test_v102_alignment.cpp
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:01.743 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.2 — Named `ITickable::getTickName()` Overrides & Native `v1.0.2` Alignment Tests

## 1. Role & Objective

Implement `const char* getTickName() const override` (returning a static null-terminated string literal) on all 5 Echenon `ITickable` classes per upstream PR `#362`, keeping D1 `Exported Classes` / Doxygen house style intact, and add dedicated native unit tests in `test/test_native/test_v102_alignment.cpp` covering both `getTickName()` across all 5 implementations and the header-only fail-closed `SemVer` API exposed by `AppFoundation.h` (`#379`).

## 2. Strict Boundary Box & Constraints

- **Allowed files only:**
  - `src/Sensors/BikeSensorModule.hpp`
  - `src/Ble/FTMSServer.hpp`
  - `src/Ble/HRMClient.hpp`
  - `src/Ble/HRSynthetic.hpp`
  - `src/Session/SessionManager.hpp`
  - `test/test_native/test_v102_alignment.cpp`
  - Plus Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-28.2`.
- **No behavioral changes:** Do not change `tick()` timing, GATT layouts, sensor math, or `FTMSServer.hpp`'s documented `interfaces/ITickable.hpp` include exception (`WO-27.2`).
- **D1 house style:** Give every added `getTickName()` method a `/** @brief ... */` comment and list `getTickName()` under the `ITickable:` section of each file's `Exported Classes` header comment block. Give `test/test_native/test_v102_alignment.cpp` the canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header.
- **No tags or flashing.**

## 3. Line-Item Instructions

- [ ] **Check exact upstream signatures:**
  - Read `framework/include/interfaces/ITickable.hpp`, `framework/include/types/SemVer.hpp`, and `framework/include/AppFoundation.h` to verify exact signatures and return types.
- [ ] **Add `getTickName()` overrides to all 5 `ITickable` headers:**
  - `src/Sensors/BikeSensorModule.hpp`: `const char* getTickName() const override { return "BikeSensorModule"; }`
  - `src/Ble/FTMSServer.hpp`: `const char* getTickName() const override { return "FTMSServer"; }`
  - `src/Ble/HRMClient.hpp`: `const char* getTickName() const override { return "HRMClient"; }` (inside existing `#ifdef WITH_BLE` block)
  - `src/Ble/HRSynthetic.hpp`: `const char* getTickName() const override { return "HRSynthetic"; }` (inside existing `#ifdef WITH_HR_SYNTHETIC` block)
  - `src/Session/SessionManager.hpp`: `const char* getTickName() const override { return "SessionManager"; }`
  - Update the `ITickable:` subsection of each file's `Exported Classes` header block to mention `getTickName()`.
- [ ] **Add `test/test_native/test_v102_alignment.cpp`:**
  1. Test `getTickName()` through `const ITickable&` for:
     - `BikeSensorModule` → `"BikeSensorModule"`
     - `FTMSServer` → `"FTMSServer"`
     - `SessionManager` → `"SessionManager"`
     - `HRMClient` → `"HRMClient"` (guard/compile cleanly with native stubs — if `HRMClient.hpp` requires `WITH_BLE` + BLE stub headers not present in `env:native`, test via a clearly documented approach: either compile with local `#define WITH_BLE` if stubs allow, or verify cleanly without breaking `test_build_src = yes` and explain the exact stub reason in the test comment and Completion Report!).
     - `HRSynthetic` → `"HRSynthetic"` (similarly test directly if `#define WITH_HR_SYNTHETIC` compiles cleanly in `test_v102_alignment.cpp` without polluting `src/Ble/HRSynthetic.cpp`!).
  2. Test `AppFoundation.h` exposing the header-only fail-closed `SemVer` API (`currentFirmwareVersion()` and `parseVersionTag()` — use exact names/types verified from `framework/include/types/SemVer.hpp`):
     - Valid stable and prerelease tags (`dev < beta < rc < stable` precedence if exposed).
     - Fail-closed rejection of empty, malformed, missing-prefix/invalid-channel, or overflowed version tags.
     - Verify `currentFirmwareVersion()` returns a valid parsed result matching `platformio.ini` `env:native` defines (`0.0.0-native` or whatever `VERSION_*` flags define).
  3. Test `test_v102_alignment.cpp` doesn't introduce any duplicate symbols with `test_build_src = yes`.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-28.2`.
  - Confirm `pio test -e native --verbose` passes with **> 281** tests!

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
