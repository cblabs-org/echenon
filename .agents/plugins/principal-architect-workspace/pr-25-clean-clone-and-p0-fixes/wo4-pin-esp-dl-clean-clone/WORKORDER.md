---
schema_version: 1
wo_id: WO-25.4
pr_id: PR-25
title: Pin espressif/esp-dl <3.3.17 via src/idf_component.yml for Clean-Clone Builds
complexity: standard
depends_on:
- WO-25.3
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
spec_hash: cede18a0adbe46d827915837d15c45d4088612f85125d13bfd3e0d15335dc10a
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_e02fb1ab88ed
  commit_sha: 7b4f0ba186486d8435bbc4e393ff072907d8cfac
  files_modified:
  - src/idf_component.yml
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.956 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-25.4 — Pin `espressif/esp-dl <3.3.17` via `src/idf_component.yml` for Clean-Clone Builds

## 1. Role & Objective

Add `src/idf_component.yml` to pin `espressif/esp-dl` to `">=3.3.12,<3.3.17"` for `esp32s3` and `esp32p4` targets. On clean-clone IDF Component Manager resolution, `framework-arduinoespressif32` pulls `espressif/esp-sr: ^2.4.5` (`2.5.5`), whose `CMakeLists.txt:62-63` unconditionally includes `espressif__esp-dl/cmake/compile_register.cmake`. Newly published `espressif/esp-dl 3.3.17` removed that file, breaking CMake configure even when `espressif__esp-sr` is listed in `EXCLUDE_COMPONENTS`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only create `src/idf_component.yml` and update Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-25.4`.
2. **Do NOT edit** `CMakeLists.txt`, `framework/**`, `platformio.ini`, `src/main.cpp`, `src/echenon/**`, `web/**`, `test/**`, `hardware/**`, `include/**`, or `docs/**`.
3. **Leave `WORKORDER.md` unmodified** before running `~/.local/bin/pa wo verify WO-25.4`.

## 3. Line-Item Instructions

- [ ] **Create `src/idf_component.yml` with exact contents:**
  ```yaml
  dependencies:
    idf: ">=5.1"
    # Pin esp-dl <3.3.17: espressif/esp-dl 3.3.17 removed cmake/compile_register.cmake,
    # breaking espressif/esp-sr 2.5.5 (pulled transitively by framework-arduinoespressif32)
    # during clean-clone IDF Component Manager resolution.
    espressif/esp-dl:
      version: ">=3.3.12,<3.3.17"
      rules:
        - if: "target in [esp32s3, esp32p4]"
  ```
- [ ] **Validate YAML syntax** (e.g., `python3 -c 'import yaml; print(yaml.safe_load(open("src/idf_component.yml")))'`).
- [ ] **Verify & Stamp Receipt:** Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-25.4` (runs `pio test -e native --verbose`, expects `281/281` passing).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- The Tier 2 Principal Architect will delete gitignored `dependencies.lock` and `managed_components/espressif__esp-dl` and run clean 3-env ESP32-S3 builds via `pio-antigravity` MCP (`pio_clean` + `pio_build` + `pio_size_report`) immediately after `WO-25.4` completes.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
