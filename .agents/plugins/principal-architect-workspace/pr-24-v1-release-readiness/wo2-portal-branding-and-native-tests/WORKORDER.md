---
schema_version: 1
wo_id: WO-24.2
pr_id: PR-24
title: Adopt Auto-Served Portal Icons, /ride Header Branding & Native Regression Tests
complexity: standard
depends_on:
- WO-24.1
status: COMPLETED
allowed_files:
- src/echenon/SessionOverlay.cpp
- web/ride.html
- test/test_native/
forbidden_files:
- framework/**
- src/main.cpp
- platformio.ini
- CMakeLists.txt
- .gitignore
- hardware/**
- include/**
- docs/**
- tools/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- framework-portal-design
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 403bf5ae6971b5e099e262d61c566ee452643ed6f01ab7ff2795b1de49a72c36
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_d53067a1193a
  commit_sha: 56c3c5a7bd1c9d998167478ce6aa6ad5f965460c
  files_modified:
  - src/echenon/SessionOverlay.cpp
  - test/test_native/test_release_readiness.cpp
  - web/ride.html
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:01.039 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-24.2 — Adopt Auto-Served Portal Icons, `/ride` Header Branding & Native Regression Tests

## 1. Role & Objective

Adopt upstream `cblabs-org/esp32-app-foundation#346` (`v1.0.1-beta.10`, landed in `WO-24.1`) by removing the 4 redundant manual icon `#include`s and `serveGzipAsset(...)` routes (`/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`) from `src/echenon/SessionOverlay.cpp` while keeping `/manifest.json` dedicated to `/ride`. Add the Concept A ("Telemetry Dial") brand icon (`<img src="/favicon.svg" alt="" width="24" height="24">`) beside `<h1>Echenon</h1>` in `web/ride.html` `<header>` so both the main configuration portal `.top-bar` and `/ride` display matching branding. Add native unit tests in `test/test_native/` covering offline-capable `PreconditionRole::Operational` lifecycle semantics (`#345`), `#346` portal brand icon fallback behavior (`WebServerManager::resolveBrandIcon` / `/api/app` metadata contract), and `SessionOverlay` `/manifest.json` isolation, then verify `pio test -e native --verbose` and clean 3-env ESP32-S3 builds + ELF duplicate-elimination checks via `pio-antigravity` MCP.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `src/echenon/SessionOverlay.cpp`, `web/ride.html`, files under `test/test_native/`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-24.2`).
2. **Preserve `/manifest.json` for `/ride`:** Retain `include/portal_assets/manifest_json.hpp` and the `/manifest.json` route in `src/echenon/SessionOverlay.cpp`; do NOT create `web/manifest.webmanifest` (auto-injection of `manifest.webmanifest` is intentionally skipped so `/manifest.json` stays dedicated to `/ride`).
3. **D6 Portal Design System & Header Layout:** Keep `:root` CSS tokens in `web/ride.html`, ensure zero bare `#hex` colors in `web/*.js`, and keep `<header>` (`justify-content:space-between` across title/brand, status indicator, and settings link) cleanly aligned so the `24x24` `/favicon.svg` sits beside `<h1>Echenon</h1>` without distorting status-badge spacing.
4. **D1 SPDX License Headers:** Any new `.cpp` test file created under `test/test_native/` MUST begin with the canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` / `Module:` / `Description:` header block.
5. **Rule 04 MCP Tooling Priority & Size Report Order:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`) — NEVER raw `pio run` or `esptool` CLI commands. Compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf` and run `pio_size_report` on `ex3-waveshare-nano` **before** building `-diag` and `-rig`. Never flash hardware.
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-24.2`.

**Forbidden:** Do NOT edit `framework/**`, `src/main.cpp`, `platformio.ini`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `docs/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Inspect updated `#346` branding docs & `WebServer.cpp` auto-serving:**
  - Read `.agents/skills/framework-portal-design/SKILL.md` and `framework/docs/developer/custom-branding.md` (updated by `WO-24.1`) to confirm exact `#346` auto-served asset and `<header>` contracts.
- [ ] **Remove redundant manual icon routes from `src/echenon/SessionOverlay.cpp`:**
  - Remove the 4 `#if __has_include("include/portal_assets/...")` `#include` blocks (`favicon_svg.hpp`, `favicon_ico.hpp`, `icon-192_png.hpp`, `icon-512_png.hpp`) near lines `48–59`.
  - Remove the 4 `#if __has_include(...)` guarded `server.on("/favicon.svg" | "/favicon.ico" | "/icon-192.png" | "/icon-512.png", ...)` blocks near lines `1271–1290`.
  - Retain `#include "include/portal_assets/manifest_json.hpp"` and `server.on("/manifest.json", ...)` intact for `/ride`.
- [ ] **Add Concept A header brand icon to `web/ride.html`:**
  - Update `<header>` (`L51`) and `<style>` (`L5-7`) so `<img src="/favicon.svg" alt="" width="24" height="24">` renders cleanly aligned beside `<h1>Echenon</h1>` inside a grouped brand element (preserving `justify-content:space-between` across brand group, WS/session status div, and settings gear link), with clean dark-mode readability and valid HTML.
  - Run a read-only check confirming `0` bare `#hex` colors across `web/*.js` and valid JSON on `web/manifest.json`.
- [ ] **Add native regression tests in `test/test_native/` (e.g., `test_release_readiness.cpp`):**
  - Include canonical Apache-2.0 SPDX header (`Module: test/test_native/test_release_readiness.cpp`, `Description: ...`).
  - **ODR & Native Dependency Safety:** Do **NOT** `#include "echenon/SessionOverlay.cpp"` in `test_release_readiness.cpp` (`test/test_native/test_session_manager.cpp:23` already unity-includes it into the shared `[env:native]` binary, and `SessionOverlay::registerRoutes()` is compiled out under `#ifdef UNIT_TEST`). Similarly, do **NOT** instantiate `WifiPreconditionContributor` (whose `WifiManager` `.cpp` is not built in Echenon's `[env:native]`).
  - Test `#345` offline-capable `PreconditionRole::Operational` lifecycle contract using `PreconditionEngine` (`"modules/PreconditionEngine/PreconditionEngine.hpp"` + `.cpp`, cleanly self-contained in `[env:native]`): register `PreconditionNames::WIFI_STATION` with `PreconditionRole::Operational` vs `PreconditionRole::Both`/`Startup`, proving `allStartupMet()` returns `true` when WiFi is disconnected offline and remains `true` after sustained `suppressed == true`, whereas `Both` blocks startup and regresses on suppression.
  - Also verify `SessionOverlay` retains its `/ride` / `/manifest.json` tab/JSON behavior inside existing `test_session_manager.cpp` (if adding any `SessionOverlay` test) or keep `test_release_readiness.cpp` focused on `PreconditionEngine` + any header-only `#346` contract check that compiles without `WebServer.cpp`/`WifiManager.cpp` linkage, relying on the ESP32-S3 ELF `.o` symbol check below for route & `PROGMEM` deduplication.
  - Ensure zero tests depend on gitignored `include/portal_assets/` files.
- [ ] **Run native tests and clean 3-env ESP32-S3 builds + ELF verification:**
  - Run `pio_test` (`native`, verbose) and confirm all tests pass (`> 276` test cases).
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, verify via `pio_size_report` (`expectedElfSha256`) that flash drops vs `WO-24.1` (zero duplicate icon arrays in `PROGMEM`) and verify with `nm` / `arm` / `xtensa-esp32s3-elf-nm` (or `.pio/build/ex3-waveshare-nano/` object inspection) that `favicon_svg_gz` / `resolveBrandIcon` reside in `WebServer.cpp.o` and NOT in `SessionOverlay.cpp.o`.
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano-diag` and `ex3-waveshare-nano-rig`.
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`pa wo verify WO-24.2`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-24.2`) once `SessionOverlay.cpp`, `web/ride.html`, `test/test_native/`, `pio_test`, and all 3 ESP32-S3 `pio_build` + `pio_size_report` checks pass.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
