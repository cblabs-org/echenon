---
schema_version: 1
wo_id: WO-28.6
pr_id: PR-28
title: Bump framework to v1.1.0-beta.1 (ca8852ca), verify clean 3-env builds, and
  sync docs + CHANGELOG
complexity: standard
depends_on:
- WO-28.5
status: COMPLETED
allowed_files:
- framework
- platformio.ini
- docs/
- CHANGELOG.md
forbidden_files:
- src/
- lib/
- test/
- hardware/
- web/
- tools/
- README.md
- CONTRIBUTING.md
- SPEC.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 6b84f812894484d14bd314020cccd59c684f83613ae06e6a371aea0274ba118b
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_1dbe3f23e612
  commit_sha: 28f35bf80b84b24057e5dfd5f9179457f74a8cff
  files_modified:
  - CHANGELOG.md
  - docs/beta-build-guide.md
  - docs/release-audit-v1.0.0.md
  - framework
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:00.662 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.6 — Bump `framework` to `v1.1.0-beta.1` (`ca8852ca`), Verify Clean 3-Env Builds & Sync Docs

## 1. Role & Objective

Advance the `framework` git submodule from untagged `4513fcc640f0007a7a6c27b2b50b678cf4d82af0` (`v1.0.2-dev.3-1-g4513fcc6`) to official tagged `main` release **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`), pulling in PR `#381` / `#380` (`DataManager` Wi-Fi readiness gate) and PR `#382` (`U8G2GLDisplay` cutover), confirm zero `U8G2GLDisplay`/`U8g2` pull-in across clean 3-env ESP32-S3 builds (`pio-antigravity` MCP), and sync `docs/release-audit-v1.0.0.md`, `docs/beta-build-guide.md`, and `CHANGELOG.md` (`## [Unreleased]` only — no `v1.0.0` header).

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `framework` (submodule gitlink pointer only — zero edits inside `framework/`), `platformio.ini` (add `lib_ignore = U8G2GLDisplay, LVGLDisplay` **only** if LDF touches them), `docs/` (`docs/release-audit-v1.0.0.md`, `docs/beta-build-guide.md`), `CHANGELOG.md`, and Part II of this `WORKORDER.md` via `pa wo verify WO-28.6`.
- **NO `v1.0.0` release header:** Keep all `CHANGELOG.md` updates strictly under `## [Unreleased]`.
- **No tags, no flashing, no edits to `src/`, `lib/`, `test/`, `CONTRIBUTING.md`, or `SPEC.md`.**
- **Zero fabricated measurements:** Record exact RAM/Flash/`firmware.bin` metrics and deltas vs `WO-28.3` supplied by the PA's `pio-antigravity` MCP clean 3-env builds.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule:**
  1. Run `git -C framework fetch --tags origin`.
  2. Verify tag `v1.1.0-beta.1` points to `ca8852cab51b789ef9576ec0fa5f1b1e50489b63` and check out `ca8852cab51b789ef9576ec0fa5f1b1e50489b63` (confirm `git -C framework status --short` is clean).
  3. Summarize `git -C framework log --oneline 4513fcc6..ca8852cab51b789ef9576ec0fa5f1b1e50489b63` (`#380`, `#381`, `#382`) and confirm exact `#380` `DataManager` log strings.
- [ ] **Native tests & clean 3-env ESP32-S3 builds (`pio-antigravity` MCP):**
  1. Confirm `pio test -e native --verbose` passes (`>= 289` tests).
  2. PA runs `pio_clean` + `pio_build` (`background: true`) on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig`, confirming zero `U8G2GLDisplay`/`U8g2` pull-in.
  3. Only if LDF touches `U8G2GLDisplay` or `LVGLDisplay`, add `lib_ignore = U8G2GLDisplay, LVGLDisplay` to `platformio.ini` and rebuild.
- [ ] **Sync docs & `CHANGELOG.md`:**
  1. Update `docs/release-audit-v1.0.0.md` from `4513fcc6` / `v1.0.2-beta.1` target to `v1.1.0-beta.1` (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`), recording PR `#380`/`#381`/`#382`, exact 3-env RAM/Flash/`firmware.bin` metrics + deltas vs `WO-28.3`, and keeping `WO-28.4` clearly marked `PENDING` (including the `#380` `DataManager` boot-log check).
  2. Update `docs/beta-build-guide.md` (`L133` area) from `4513fcc6` / `v1.0.2-beta.1` target to `v1.1.0-beta.1` (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`).
  3. Update `CHANGELOG.md` strictly under `## [Unreleased]` (no `## [1.0.0]` heading!) to reflect `v1.1.0-beta.1` (`ca8852cab5`), `#380`/`#381` `DataManager` Wi-Fi readiness gate, `#382` `U8G2GLDisplay` cutover (zero headless impact), and `WO-28.4` pending.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` / `~/.local/bin/pa wo verify --path /Users/mcneillm/Documents/Projects/Echenon WO-28.6`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
