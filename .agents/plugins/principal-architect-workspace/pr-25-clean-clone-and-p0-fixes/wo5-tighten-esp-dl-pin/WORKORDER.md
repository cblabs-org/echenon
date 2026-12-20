---
schema_version: 1
wo_id: WO-25.5
pr_id: PR-25
title: Tighten espressif/esp-dl pin to <3.3.16 in src/idf_component.yml
complexity: mechanical
depends_on:
- WO-25.4
status: COMPLETED
allowed_files:
- src/idf_component.yml
forbidden_files:
- framework/**
- CMakeLists.txt
- platformio.ini
- hardware/**
- include/**
- web/**
- test/**
- docs/**
- src/main.cpp
- src/echenon/**
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: ac29bc8f5494f255fd70594e790047b8bc17a0b86e38d40a66927b9c8952b9b5
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_48d5a05b8523
  commit_sha: 21cb007c779c54c1f41a3d3ff84aa27709eeb1b8
  files_modified:
  - src/idf_component.yml
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.800 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-25.5 — Tighten `espressif/esp-dl` Pin to `<3.3.16` in `src/idf_component.yml`

## 1. Role & Objective

`WO-25.4` confirmed `src/idf_component.yml` works in PlatformIO hybrid mode (it constrained `espressif/esp-dl` from `3.3.17` to `3.3.16`), and revealed that `espressif/esp-dl 3.3.16` **also** removed `cmake/compile_register.cmake`. Versions `3.3.13`, `3.3.14`, and `3.3.15` contain `cmake/compile_register.cmake`. Tighten the constraint in `src/idf_component.yml` to `">=3.3.12,<3.3.16"` and update the comment to reference `3.3.16+`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `src/idf_component.yml` and Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-25.5`.
2. **Leave `WORKORDER.md` unmodified** before running `~/.local/bin/pa wo verify WO-25.5`.

## 3. Line-Item Instructions

- [ ] **Update `src/idf_component.yml` to exact contents:**
  ```yaml
  dependencies:
    idf: ">=5.1"
    # Pin esp-dl <3.3.16: espressif/esp-dl 3.3.16+ removed cmake/compile_register.cmake,
    # breaking espressif/esp-sr 2.5.x/2.6.x (pulled transitively by framework-arduinoespressif32)
    # during clean-clone IDF Component Manager resolution.
    espressif/esp-dl:
      version: ">=3.3.12,<3.3.16"
      rules:
        - if: "target in [esp32s3, esp32p4]"
  ```
- [ ] **Validate YAML syntax:** `python3 -c 'import yaml; print(yaml.safe_load(open("src/idf_component.yml")))'`.
- [ ] **Verify & Stamp Receipt:** Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-25.5` (expects `281/281` native tests passing).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
