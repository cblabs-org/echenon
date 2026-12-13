---
schema_version: 1
wo_id: WO-23.5
pr_id: PR-23
title: Framework Submodule Bump to v1.0.1-beta.6 (0cc9108e) & Build Verification
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- framework
forbidden_files:
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/**
- include/**
- src/**
- test/**
- docs/**
- web/**
- tools/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: a1665e77d07038dcccf3517e82c354569ce70effe579a485db93d67065ddcb80
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_9447ada24fca
  commit_sha: 380557cbd12aa46ef66c8f03b188c2a44295d7ef
  files_modified:
  - framework
  verification_summary: 'pio test -e native --verbose: ================ 276 test cases:
    276 succeeded in 00:00:00.656 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-23.5 — Framework Submodule Bump to v1.0.1-beta.6 (`0cc9108e`) & Build Verification

## 1. Role & Objective

Bump the `framework` git submodule from `919eb4ceb758a5abc017d49f4ecc23aa2cee8d83` to `cblabs-org/esp32-app-foundation` tag **`v1.0.1-beta.6`** (`0cc9108e1a425bf1faa0d4c5dc275a594df59523`), which includes upstream fixes for `#336` (manual push-OTA `millis()` underflow + `.sig` state reset), `#337` (HTTPS pull-OTA `ota_worker` 5 s TWDT panic), `#339` (`/api/ble/status` `LoadProhibited`), and the `AuditModule::auditSync()` semaphore UAF. Re-verify native tests (`pio test -e native --verbose`) and clean ESP32-S3 builds across all 3 targets via `pio-antigravity` MCP, recording RAM/flash/symbol deltas against the `WO-23.2` baseline (`66,984 B` RAM, `1,904,919 B` flash, `13,684` symbols on `ex3-waveshare-nano`).

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `framework` (submodule gitlink bump) and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-23.5`).
2. **Submodule Checkout Command (Rule R4):** Always use `git -C framework fetch --tags origin && git -C framework checkout 0cc9108e1a425bf1faa0d4c5dc275a594df59523`. NEVER run `git checkout` on the superproject or `cd framework && git checkout`. Do NOT modify any files inside `framework/`.
3. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_test`) — NEVER raw `pio run` or `esptool` CLI commands. NEVER flash hardware or upload filesystem in this Work Order.
4. **Size Report Order:** Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, then run `pio_size_report` on `ex3-waveshare-nano` **before** building `-diag` and `-rig` (avoids `ANALYSIS_ELF_MISMATCH`).
5. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.5`.

**Forbidden:** Do NOT edit `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/**`, `include/**`, `src/**`, `test/**`, `docs/**`, `web/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule to `v1.0.1-beta.6` (`0cc9108e1a425bf1faa0d4c5dc275a594df59523`):**
  - Run `git -C framework fetch --tags origin && git -C framework checkout 0cc9108e1a425bf1faa0d4c5dc275a594df59523`.
  - Confirm `git -C framework rev-parse HEAD` equals `0cc9108e1a425bf1faa0d4c5dc275a594df59523`, `git -C framework describe --tags --exact-match` equals `v1.0.1-beta.6`, and `git -C framework status --short` is completely clean.
  - Inspect `git -C framework log --oneline 919eb4ce..0cc9108e` and verify no consumer API changes break Echenon wiring.
- [ ] **Run native unit tests:**
  - Verify `pio test -e native --verbose` passes (`>= 276` test cases).
- [ ] **Clean build all 3 ESP32-S3 targets via `pio-antigravity` MCP & record RAM/flash delta:**
  - Run `pio_clean` on `ex3-waveshare-nano` (or all 3 envs).
  - Run `pio_build` on `ex3-waveshare-nano`, then `pio_size_report` on `ex3-waveshare-nano` (recording exact RAM bytes, Flash bytes, symbol count, and delta vs `WO-23.2` baseline: `66,984 B` RAM / `1,904,919 B` Flash / `13,684` symbols).
  - Run `pio_build` on `ex3-waveshare-nano-diag` and `ex3-waveshare-nano-rig`, confirming zero build errors/regressions.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa wo verify WO-23.5`. Include the RAM/flash/symbol delta table in the final report.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.5` once the submodule bump, native unit tests (`pio test -e native --verbose`), and all 3 ESP32-S3 MCP builds (`ex3-waveshare-nano`, `-diag`, `-rig`) + `pio_size_report` succeed (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.5: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
