---
schema_version: 1
wo_id: WO-28.4
pr_id: PR-28
title: Run on-device ex3-waveshare-nano hardening verification and commit PR-28 evidence
  (INTERACTIVE STOP GATE)
complexity: interactive
depends_on:
- WO-28.3
- WO-28.6
status: COMPLETED
allowed_files:
- docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md
- docs/release-audit-v1.0.0.md
- CHANGELOG.md
forbidden_files:
- framework
- platformio.ini
- src/
- lib/
- test/
- hardware/
- web/
- tools/
required_skills:
- framework-expert
- pio-antigravity
- key-manager
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 2e0e9d8f3c4b41d27d45c79fa0683d425e2a22634135ad7cde595ef8596b50b9
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_0c16ae1950d5
  commit_sha: 5bca7d16972ef61e113e0176c0564a1244af7410
  files_modified:
  - CHANGELOG.md
  - docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md
  - docs/release-audit-v1.0.0.md
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:01.037 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.4 — On-Device `ex3-waveshare-nano` Hardening Verification & Evidence (`INTERACTIVE` — STOP GATE)

> [!IMPORTANT]
> **Owner Pause Gate (`2026-12-24`):** Do **NOT** execute this Work Order autonomously while the owner is away from hardware. Resume only when `ex3-waveshare-nano` hardware is connected and the owner requests hardware verification. Stay on Echenon's open beta series (`v0.3.0-beta.7+`); **do NOT cut `v1.0.0` stable**.

## 1. Role & Objective

Execute focused on-device hardening verification on real `ex3-waveshare-nano` hardware against the `PR-28` firmware tree (`framework` `v1.1.0-beta.1` / `ca8852cab5`, `PsychicHttp@^3.1.2`, `esp-nimble-cpp@^2.6.0`, `joltwallet/littlefs@^1.23.4`, named `ITickable::getTickName()`, `DataManager` Wi-Fi readiness gate `#380`), commit measured evidence to `docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md`, and update `docs/release-audit-v1.0.0.md` and `CHANGELOG.md` (`## [Unreleased]` only).

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md`, `docs/release-audit-v1.0.0.md`, `CHANGELOG.md`, and Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-28.4`.
- **Versioning rule (`.agents/rules/03-versioning.md`):** Follow `Tag -> Clean Build -> Flash` on the open beta series (`python3 framework/scripts/next_version.py --fetch --channel beta` → `--channel beta --tag --push`). **Do NOT pass `--new-series` or cut `v1.0.0`.**
- **MCP tooling rule (`.agents/rules/04-mcp-tooling.md`):** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`) — never raw `pio` or `esptool`.
- **Key management:** Use `key-manager` (`echenon-ota-signing-passphrase` → `OTA_SIGN_PASS`) with `framework/scripts/deploy_release.py --passphrase-env OTA_SIGN_PASS` (or `--sign-only`) for signed push-OTA test artifacts.

## 3. Line-Item Instructions

- [ ] **Tag & clean-build on open beta series:**
  - Verify `python3 framework/scripts/next_version.py --fetch --channel beta` suggests `v0.3.0-beta.7` (or next open beta), tag & push per Rule 03, run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, confirm `esp_app_desc_t.version` matches the tag, and flash via `pio_flash`.
- [ ] **Check 1 — `esp-nimble-cpp 2.6.0` BLE Smoke Check:**
  - Confirm FTMS `0x1826` + HRM `0x180D` advertising, `GET /api/ble/status`, and central scan/connect stability.
- [ ] **Check 2 — `PsychicHttp 3.1.2` + CPU-0 `httpd` (`#358`) Check:**
  - Verify `/ride`, portal assets (including updated `credits.js`), `/ws/echenon/live`, concurrent `/api/system` requests, zero TWDT/`IDLE0` faults, and named `ITickable::getTickName()` tick-budget logs (`#362`) if any overrun fires (plus precondition log dedup `#363`).
- [ ] **Check 3 — Hardened OTA Check (`#355`–`#360`):**
  - Normal-boot pre-body `HTTP 409` (`ota_boot_required`).
  - In `BootMode::OtaMaintenance`: `HTTP 400` on `.bin`-first or missing `.sig`, `HTTP 200` on valid `.sig`-first 256-byte push-OTA upload.
  - Predecessor-verified rollback: `HTTP 200` `ROLLBACK` back to prior slot, and `HTTP 409` on invalid/unverified rollback.
- [ ] **Check 4 — `DataManager` Wi-Fi Readiness Gate (`#380`) Boot-Log Check:**
  - Confirm serial boot log emits `DataManager: Network unavailable — pausing background fetches` before Wi-Fi associates, then `Network ready — resuming background fetches` upon Wi-Fi connect (no pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloop or offline fetch churn).
- [ ] **Commit measured evidence & refresh audit/changelog:**
  - Write `docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md` with exact serial captures, HTTP responses, heap/DRAM headroom, and pass/fail table.
  - Update `docs/release-audit-v1.0.0.md` and `CHANGELOG.md` (`## [Unreleased]` only — **no `v1.0.0` header**).
- [ ] **Verify & Stamp Receipt:**
  - Run `~/.local/bin/pa wo verify WO-28.4`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution (STOP gate — awaiting owner return to hardware)._
