---
schema_version: 1
wo_id: WO-27.6
pr_id: PR-27
title: Rename TWO_PI constant in src/Ble/HRSynthetic.cpp to avoid Arduino.h macro
  collision on -diag build
complexity: mechanical
depends_on:
- WO-27.3
status: COMPLETED
allowed_files:
- src/Ble/HRSynthetic.cpp
forbidden_files:
- framework/
- hardware/
- web/
- lib/
- platformio.ini
- CMakeLists.txt
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 4ef570ee7731dee352dbd714b96e972149dc6a9eeddb4d816015788d3288df59
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_c05f6c07e99f
  commit_sha: 466f8ccead6489c18ac8a950685d1e3ce5bd359f
  files_modified:
  - src/Ble/HRSynthetic.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.810 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.6 — Rename TWO_PI constant in src/Ble/HRSynthetic.cpp to avoid Arduino.h macro collision on -diag build

## 1. Role & Objective

Fix the `ex3-waveshare-nano-diag` compile error surfaced by the post-Wave-3 3-env ESP32-S3 build:
`src/Ble/HRSynthetic.cpp:35` declares `constexpr float TWO_PI = 6.28318530718f;`, which collides with Arduino's `#define TWO_PI 6.283185307179586476925286766559` (now pulled in transitively via `AppFoundation.h` -> `IConfigurable.hpp` -> `ArduinoJson.h` -> `Arduino.h`).

## 2. Strict Boundary Box & Constraints

- **ONLY modify `src/Ble/HRSynthetic.cpp`.**
- Rename local constant `TWO_PI` -> `TWO_PI_F` on lines 35 and 37 ONLY.
- Do NOT run `pio run` (Tier 2 PA will rebuild `ex3-waveshare-nano-diag`).

## 3. Line-Item Instructions

1. Edit `src/Ble/HRSynthetic.cpp:35`:
   ```cpp
   constexpr float TWO_PI_F = 6.28318530718f;  // 2 * pi radians per full cycle
   ```
2. Edit `src/Ble/HRSynthetic.cpp:37`:
   ```cpp
   float bpmVal = 90.0f + 30.0f * std::sin(TWO_PI_F * phase);
   ```

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` — verify ALL tests pass.
2. Stamp cryptographic receipt via `~/.local/bin/pa wo verify WO-27.6`.
3. Write concise `## Completion Report` before running `pa wo verify WO-27.6` and report back the actual post-verify commit SHA.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Files modified:** `src/Ble/HRSynthetic.cpp` (lines 35 and 37 only: renamed `TWO_PI` -> `TWO_PI_F` to avoid Arduino.h macro collision on `ex3-waveshare-nano-diag`).
- **Verification:** `pio test -e native --verbose` — PASSED (`281` tests from `33` test suites, `281` succeeded in `1.06s`).
- **Notes:** No `pio run` executed per WO instructions (Tier 2 PA will rebuild `ex3-waveshare-nano-diag`). Receipt and commit SHA recorded by `pa wo verify WO-27.6`.
