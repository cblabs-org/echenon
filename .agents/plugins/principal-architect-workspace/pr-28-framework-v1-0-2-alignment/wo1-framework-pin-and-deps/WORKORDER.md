---
schema_version: 1
wo_id: WO-28.1
pr_id: PR-28
title: Pin framework to v1.0.2-beta.1 target (4513fcc6) and upgrade platformio.ini
  + src/idf_component.yml
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- framework
- platformio.ini
- src/idf_component.yml
forbidden_files:
- src/Sensors/
- src/Ble/
- src/Session/
- test/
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
spec_hash: b2a4efc575eb62f422e8a8041196531a7db360dfe9d4ebc01fe81c66563a8428
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_218f3eead48a
  commit_sha: 9179b10bcfeb4b6024d639cac61cc32375b68dbf
  files_modified:
  - framework
  - platformio.ini
  - src/idf_component.yml
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:05.530 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.1 — Pin `framework` to `v1.0.2-beta.1` Target & Upgrade Dependencies

## 1. Role & Objective

Advance the `framework` git submodule from `v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`) to upstream `cblabs-org/esp32-app-foundation` commit `4513fcc640f0007a7a6c27b2b50b678cf4d82af0` (or tag `v1.0.2-beta.1` if tagged on `origin` when fetched), align `platformio.ini` and `src/idf_component.yml` with the Wave 1+2a dependency upgrades while preserving Echenon's `espressif/esp-dl` clean-clone pin, and verify the PR `#379` unified `semver_tags.py` tooling runs cleanly.

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `framework` (gitlink pointer only — zero edits to files inside `framework/`), `platformio.ini`, `src/idf_component.yml`, and Part II of this `WORKORDER.md` via `pa_wo_verify` / `~/.local/bin/pa wo verify WO-28.1`.
- **Clean-clone invariant:** Do **NOT** remove or loosen `espressif/esp-dl: ">=3.3.12,<3.3.16"` (or its `rules` block and explanatory comment) in `src/idf_component.yml`.
- **Version policy:** Do **NOT** create any git tags, do **NOT** flash hardware, and do **NOT** touch `src/`, `test/`, or `docs/`.
- **Tooling:** Use `pio-antigravity` MCP (`pio_test`) if verifying interactively; leave `WORKORDER.md` clean before running `~/.local/bin/pa wo verify WO-28.1`.

## 3. Line-Item Instructions

- [ ] **Fetch & pin `framework` submodule:**
  1. Run `git -C framework fetch --tags origin`.
  2. Check whether tag `v1.0.2-beta.1` exists on `origin` (`git -C framework tag -l v1.0.2-beta.1`).
     - If `v1.0.2-beta.1` exists, inspect `git -C framework rev-list -n 1 v1.0.2-beta.1` and check out `v1.0.2-beta.1` (note if its SHA differs from `4513fcc640f0007a7a6c27b2b50b678cf4d82af0` and stop/escalate if it's an unexpected branch).
     - If `v1.0.2-beta.1` is not yet tagged, check out `4513fcc640f0007a7a6c27b2b50b678cf4d82af0`.
  3. Record `git -C framework rev-parse HEAD` and `git -C framework describe --tags --always` in the Completion Report. Confirm `git -C framework status --short` is clean.
- [ ] **Update `platformio.ini`:**
  1. Upgrade `hoeken/PsychicHttp@^3.0.0` → `hoeken/PsychicHttp@^3.1.2`.
  2. Upgrade `h2zero/esp-nimble-cpp@^2.1.0` → `h2zero/esp-nimble-cpp@^2.6.0`.
  3. Remove dead legacy flags `-DCONFIG_ASYNC_TCP_RUNNING_CORE=1` and `-DCONFIG_ASYNC_TCP_STACK_SIZE=4096`.
  4. Verify no other unintended changes in `platformio.ini`.
- [ ] **Update `src/idf_component.yml`:**
  1. Inspect `framework/src/idf_component.yml` and `framework/template-app/src/idf_component.yml` to match exact formatting for `joltwallet/littlefs: "^1.23.4"`.
  2. Add `joltwallet/littlefs: "^1.23.4"` while **explicitly preserving** `espressif/esp-dl` (`">=3.3.12,<3.3.16"`, `rules: [if: "target in [esp32s3, esp32p4]"]`) and its comment.
- [ ] **Inspect upstream APIs for `WO-28.2` & verify PR `#379` script tooling:**
  1. Read `framework/include/interfaces/ITickable.hpp` (confirm exact `getTickName()` signature and default implementation — if pure virtual breaks `pio test -e native`, escalate cleanly to PA instead of editing `src/`!).
  2. Read `framework/include/types/SemVer.hpp` and check how `framework/include/AppFoundation.h` includes/exports it (record exact symbol names, signatures, and namespace in the Completion Report for `WO-28.2`).
  3. Read `framework/scripts/inject_version.py` and run `python3 framework/scripts/deploy_release.py --help` and a safe `--dry-run` check against `framework/scripts/semver_tags.py` (confirming clean import/execution with no unhandled errors and no stray untracked files left behind in the repo). Also verify `python3 framework/scripts/next_version.py --fetch --channel beta` works cleanly (read-only — do **NOT** pass `--tag` or `--push`!).
  4. Note any license/asset changes under `framework/web/portal/credits.js` (summary line for `WO-28.3`).
- [ ] **Verify & Stamp Receipt:**
  1. Confirm `git status --short` shows only `framework`, `platformio.ini`, and `src/idf_component.yml` modified (no untracked files).
  2. Run `~/.local/bin/pa wo verify WO-28.1` (runs `pio test -e native --verbose`, stamps receipt, commits `WO-28.1`). Note: if `pa wo verify` fails solely because `ITickable::getTickName()` is pure virtual or `framework` native stubs changed in a way requiring `src/` or `test/` edits, stop and escalate via `pa_escalate` with exact compiler output.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
