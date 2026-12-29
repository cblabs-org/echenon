---
schema_version: 1
wo_id: WO-28.5
pr_id: PR-28
title: Remove hardcoded framework version pin and native test counts from CONTRIBUTING.md
complexity: mechanical
depends_on:
- WO-28.3
status: COMPLETED
allowed_files:
- CONTRIBUTING.md
forbidden_files:
- framework
- platformio.ini
- src/
- lib/
- test/
- hardware/
- web/
- tools/
- docs/
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 3f247b815cce15e294a4d26912100395e9f98f25c77eb74a595ca31567f24a6c
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_db71ead467e6
  commit_sha: e86601b690069d386afbabefd4834ed7343aa262
  files_modified:
  - CONTRIBUTING.md
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:00.638 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.5 — Remove Hardcoded Framework Version Pin & Test Counts from `CONTRIBUTING.md`

## 1. Role & Objective

Remove the unnecessary hardcoded framework version pin (`line 42`) and stale native test counts (`lines 53, 93`) from `CONTRIBUTING.md` so the `framework/` git submodule and `pio test -e native --verbose` remain the single sources of truth.

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `CONTRIBUTING.md` and Part II of this `WORKORDER.md` via `pa_wo_verify` / `~/.local/bin/pa wo verify WO-28.5`.
- **No tags, no flashing, no edits to any other file.**

## 3. Line-Item Instructions

- [ ] **Edit `CONTRIBUTING.md` line 42:** remove ` (pinned to \`v1.0.1-beta.11\` / \`d003d8d814\`)` so it reads:
  ```markdown
  Echenon depends on the public [ESP32 App Foundation](https://github.com/cblabs-org/esp32-app-foundation) submodule under `framework/`. Clone with submodules enabled:
  ```
- [ ] **Edit `CONTRIBUTING.md` line 53:** remove `, \`281\` tests` so it reads:
  ```markdown
  | **Host Native Unit Tests** | `pio test -e native --verbose` | Runs the GoogleTest suite (`test/test_native/`) on your host machine without hardware |
  ```
- [ ] **Edit `CONTRIBUTING.md` line 93:** remove ` (281 tests)` so it reads:
  ```text
  │   └── test_native/                 Host-side GoogleTest unit test suites
  ```
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`path: "/Users/mcneillm/Documents/Projects/Echenon"`, `wo_id: "WO-28.5"`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
