---
schema_version: 1
wo_id: WO-24.4
pr_id: PR-24
title: Documentation Sync & v1.0.0 Release Readiness Audit
complexity: standard
depends_on:
- WO-24.3
status: COMPLETED
allowed_files:
- SPEC.md
- README.md
- CONTRIBUTING.md
- CHANGELOG.md
- docs/upstream-ble-without-wifi-assessment.md
- docs/beta-build-guide.md
- docs/hardware_specification.md
- docs/implementation-strategy.md
- docs/release-audit-v1.0.0.md
forbidden_files:
- framework/**
- src/**
- web/**
- test/**
- platformio.ini
- CMakeLists.txt
- .gitignore
- hardware/**
- include/**
- tools/**
- docs/measurements/**
- docs/assets/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 04d70691d4aa740323e64477f146cc327dd83945832d75e2cd94782d2f194cb6
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_e19426c3f37c
  commit_sha: 8c1264a9e270a36796d29f0b9c37a02716ec2038
  files_modified:
  - CHANGELOG.md
  - CONTRIBUTING.md
  - README.md
  - SPEC.md
  - docs/beta-build-guide.md
  - docs/hardware_specification.md
  - docs/implementation-strategy.md
  - docs/release-audit-v1.0.0.md
  - docs/upstream-ble-without-wifi-assessment.md
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:00.428 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-24.4 — Documentation Sync & `v1.0.0` Release Readiness Audit

## 1. Role & Objective

Synchronize Echenon's project documentation (`docs/upstream-ble-without-wifi-assessment.md`, `SPEC.md`, `README.md`, `CONTRIBUTING.md`, `CHANGELOG.md`, and builder/reference docs) with `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.11` (`d003d8d814`), offline-capable BLE (`PreconditionRole::Operational`, `#345`), silent link-loss watchdog (`#238`), fixed `ota_check_now` (`#344`), auto-served portal icons & `/ride` header icon (`#346`, Echenon `#2`), HTTP/HTTPS LRU purge & socket budgets (`#353`), and `WO-24.3` hardware verification evidence. Execute the 10-dimension Consumer Compliance & Release Audit protocol (`.agents/skills/framework-expert/guides/release-audit.md` + `scripts/release-audit-checks.sh`) and record `docs/release-audit-v1.0.0.md` ready for the owner's `v1.0.0` release tag decision.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `SPEC.md`, `README.md`, `CONTRIBUTING.md`, `CHANGELOG.md`, `docs/upstream-ble-without-wifi-assessment.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`, create/update `docs/release-audit-v1.0.0.md`, and update Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-24.4`).
2. **Evidence Grounding:** Cite only measured RAM/flash/symbol deltas, native test counts, and hardware measurements directly recorded in `WO-24.1`, `WO-24.2`, and `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`.
3. **No `v1.0.0` Release Cut:** Record `PR-24` entries under `## [Unreleased]` in `CHANGELOG.md` — do NOT add a released `## [1.0.0]` heading or create/push a `v1.0.0` git tag (owner-gated per `.agents/rules/03-versioning.md` and `PR-24` Non-Goals).
4. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-24.4`.

**Forbidden:** Do NOT edit `framework/**`, `src/**`, `web/**`, `test/**`, `platformio.ini`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `tools/**`, `docs/measurements/**`, or `docs/assets/**`.

## 3. Line-Item Instructions

- [ ] **Update `docs/upstream-ble-without-wifi-assessment.md`:**
  - Update the top status banner to mark `#345` **RESOLVED** in `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.11` (`d003d8d814`) via `app.setWifiPreconditionRole(PreconditionRole::Operational)` + `BLEManager` `_wifiCoexInhibit` + `#238` silent link-loss watchdog, while keeping historical `v1.0.0-beta.2` analysis intact as context.
- [ ] **Sync `SPEC.md`:**
  - Update `§1.3`, `§3.5`, `§8.5`, `§12.2` (plus `sdkconfig.defaults` `CONFIG_LWIP_MAX_SOCKETS=16` & `board.h` `BOARD_HTTP_MAX_OPEN_SOCKETS=6`/`BOARD_HTTPS_MAX_OPEN_SOCKETS=4`), `§15.10`, `§15.11`, and Appendix J references from `PR #343` (`fb548c85` / `v1.0.1-beta.9`) to **`v1.0.1-beta.11` (`d003d8d814`)**.
  - Document `app.setWifiPreconditionRole(PreconditionRole::Operational)` in `§3.5` and update `§8.5` Phase-aware behaviour (offline `AppState::Running` entry, non-regression on router outages, `_wifiCoexInhibit` radio coexistence, and `#238` `esp_ping` silent link-loss watchdog).
  - Update `§11.1` and `§11.3` to document the Concept A header icon in `web/ride.html` + main portal `.top-bar`, `WebServerManager` auto-served icon routes (`/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`) + `/api/app` discovery (`#346`), HTTP/HTTPS `lru_purge_enable` + `touchClientLru()` on `/ws/echenon/live` (`#353`), and `SessionOverlay` retaining `/ride`, `/ride.js`, and `/manifest.json` (zero duplicate PROGMEM arrays).
  - Remove the resolved `#344` HTTP MCP `ota_check_now` stack-depth entry from `§8.5` / `§15.11` Known Limitations, add a `§15.10` verification row/note for `PR-24` (`#345` offline BLE, `#346` branding, `#344`, `#238`, `#353` socket hardening), and cite `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`.
- [ ] **Sync `README.md`, `CONTRIBUTING.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`, and `CHANGELOG.md`:**
  - Update framework submodule pin notes to `v1.0.1-beta.11` (`d003d8d814`), note offline-capable BLE without WiFi STA, note main-portal + `/ride` Concept A branding, note `#353` HTTP/HTTPS socket hardening, and remove stale `#344` / `fb548c85` / `v1.0.1-beta.9` caveats where applicable.
  - Update `CONTRIBUTING.md` to replace stale `v0.3.0-beta.1` and disabled `WITH_OTA` references for `v1.0.0`.
  - Add `PR-24` deliverables under `## [Unreleased]` in `CHANGELOG.md` (framework `v1.0.1-beta.11` bump closing `#344`, `#238`, `#345`, `#346`, `#353`; `PreconditionRole::Operational` offline BLE; `/ride` header icon + auto-served icon deduplication; `CONFIG_LWIP_MAX_SOCKETS=16`, PSRAM socket budgets & `LiveFeed` `touchClientLru()`; native regression tests; `WO-24.3` hardware verification + `v1.0.0` release audit) ready for owner `v1.0.0` release cut.
- [ ] **Execute 10-Dimension Release Audit & Author `docs/release-audit-v1.0.0.md`:**
  - Run `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` and perform the 10-dimension Consumer Compliance & Release Audit per `.agents/skills/framework-expert/guides/release-audit.md` (with `🟡 MECHANICAL`, `🟠 TRACED`, `🟢 MEASURED`, and `🔴 JUDGED` tags). Note that the script excludes `esp32-app-foundation/` rather than `framework/`, so explicitly filter/attribute any `framework/` submodule hits separately from Echenon `src/`/`web/`/`test/` hits (matching `docs/release-audit-v0.3.0-beta.1.md` §3 D1).
  - Author `docs/release-audit-v1.0.0.md` following the structure of `docs/release-audit-v0.3.0-beta.1.md`, reflecting `WITH_OTA` enabled, `v1.0.1-beta.11` (`d003d8d814`), `WO-24.1`–`WO-24.5` measured results, and readiness for owner `v1.0.0` stable tag approval.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`pa wo verify WO-24.4`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-24.4`) once all docs are synced, `release-audit-checks.sh` & `docs/release-audit-v1.0.0.md` are complete, and `pio test -e native --verbose` passes.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
