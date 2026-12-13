---
schema_version: 1
wo_id: WO-22.6
pr_id: PR-22
title: Sync Versioning Policy Rule & Flash-Tag-Gate Hook with Framework
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- .agents/rules/03-versioning.md
- .agents/scripts/flash-tag-gate.py
forbidden_files:
- src/**
- web/**
- docs/**
- test/**
- tools/**
- framework/**
- platformio.ini
- hardware/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 0145fd4a6367ff123472751f0a437b4c819dc8091fe8acff17d197f9c3da3438
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_16a6dc1cca36
  commit_sha: ac6e82031f57738bf93ee71b87e8c9260b577cdb
  files_modified:
  - .agents/rules/03-versioning.md
  - .agents/scripts/flash-tag-gate.py
  verification_summary: 'pio test -e native --verbose: ================ 271 test cases:
    271 succeeded in 00:00:04.473 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-22.6 — Sync Versioning Policy Rule & Flash-Tag-Gate Hook with Framework

## 1. Role & Objective

Align Echenon's `.agents/rules/03-versioning.md` and `.agents/scripts/flash-tag-gate.py` with the `framework` (`v1.0.0-beta.4` / `cc05a422`) `next_version.py` SemVer governance and `pio_flash` MCP tool enforcement, using Echenon's `framework/scripts/*` and `framework/docs/developer/versioning-policy.md` submodule paths.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `.agents/rules/03-versioning.md`, `.agents/scripts/flash-tag-gate.py`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-22.6`).
2. **Do Not Modify `framework/`:** Read `framework/.agents/rules/03-versioning.md`, `framework/.agents/scripts/flash-tag-gate.py`, `framework/scripts/next_version.py`, `framework/scripts/semver_tags.py`, and `framework/docs/developer/versioning-policy.md` as reference only — never edit anything under `framework/`.
3. **Rule 04 MCP Tooling Priority:** Do NOT run raw `pio test` CLI directly if `pio_test` is available (note `pa wo verify WO-22.6` executes `verification_command` internally; you may also run `pio_test` via MCP if enabled, plus `python3 -m py_compile .agents/scripts/flash-tag-gate.py`).
4. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-22.6`, and ensure no untracked or `.memory/dossiers/*` churn remains in the working tree before running `pa wo verify WO-22.6`.

**Forbidden:** Do NOT edit `src/**`, `web/**`, `docs/**`, `test/**`, `tools/**`, `framework/**`, `platformio.ini`, `hardware/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

1. **Update `.agents/rules/03-versioning.md`:**
   - Align with `framework/.agents/rules/03-versioning.md` and `framework/docs/developer/versioning-policy.md`, rewriting script/doc paths to Echenon's submodule paths (`framework/scripts/next_version.py`, `framework/scripts/inject_version.py`, `../../framework/docs/developer/versioning-policy.md`).
   - Require obtaining the next tag from `python3 framework/scripts/next_version.py --fetch --channel dev` (never hand-compute or use `git tag --sort=-version:refname`).
   - Document channel precedence (`dev < beta < rc < stable`) and that once a PATCH reaches `beta`, `rc`, or `stable`, all `dev` tags for that PATCH are superseded so new `dev` tags open the next PATCH (`--new-series`, requiring user approval).
   - Update Quick Reference & autonomy table:
     - Agents may autonomously increment `dev` within the same PATCH (`python3 framework/scripts/next_version.py --channel dev --tag --push`) AND autonomously increment within an open `beta` series (`python3 framework/scripts/next_version.py --channel beta --tag --push`).
     - Promoting `dev -> beta` (`--new-series`), opening a new PATCH (`--new-series`), `rc`, `stable`, `MINOR`, and `MAJOR` require user approval.
     - Note that non-interactive `dev`/`beta` `deploy_release.py` is permitted via `key-manager` (`--passphrase-env`) after explicit user setup, whereas `rc`/`stable` deploys remain user-run CLI.
   - Update Mechanical Enforcement & pre-flash checklist to reference `pio_flash`, `upload_firmware`, and `agent_flash_monitor_verify`.

2. **Update `.agents/scripts/flash-tag-gate.py`:**
   - Add `"pio_flash"` to `_FLASH_TOOLS` alongside `"upload_firmware"` and `"agent_flash_monitor_verify"` (and update module docstring matrix).
   - Add `_next_dev_tag(project_dir)` delegating to `next_version.py` + `semver_tags.py`, checking `os.path.join(project_dir, "framework", "scripts")` first in `candidates` (followed by `os.path.join(os.path.dirname(os.path.realpath(__file__)), "..", "..", "scripts")` and `os.path.join(project_dir, "scripts")`).
   - Emit remediation instructions in `_deny(...)` pointing to `python3 framework/scripts/next_version.py --channel dev --tag --push` (and when `new_series` is true, showing both `python3 framework/scripts/next_version.py --channel beta --tag --push` for continuing an open beta series and `python3 framework/scripts/next_version.py --channel dev --tag --push --new-series` after user approval; fallback `python3 framework/scripts/next_version.py --channel dev`).
   - Verify syntax and basic hook execution via `python3 -m py_compile .agents/scripts/flash-tag-gate.py` (and optionally a read-only stdin test of `flash-tag-gate.py` on `pio_flash` / non-flash tools).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `python3 -m py_compile .agents/scripts/flash-tag-gate.py`.
- Confirm `git status --short` shows only `.agents/rules/03-versioning.md` and `.agents/scripts/flash-tag-gate.py` modified (if `repo-memory` dirties `.memory/dossiers/`, stage & commit `.memory/dossiers/` first or restore unrelated `.memory/` churn before `pa wo verify`).
- Leave `WORKORDER.md` untouched before calling `pa wo verify WO-22.6` (or `pa_wo_verify` MCP tool).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
