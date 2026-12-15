---
schema_version: 1
charter:
  pr_id: PR-24
  programme_id: prog-default
  slug: pr-24-v1-release-readiness
  title: v1.0.0 Release Readiness & Framework v1.0.1-beta.10 Integration
  branch: feat/pr-24-v1-release-readiness
  base_branch: main
  depends_on: []
  allowed_modules:
  - framework
  - src/main.cpp
  - src/echenon/SessionOverlay.cpp
  - web/
  - test/test_native/
  - docs/
  - SPEC.md
  - README.md
  - CHANGELOG.md
  - platformio.ini
  required_skills:
  - framework-expert
  - framework-portal-design
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: de44e0c5ba8a5c3aab25b0058e0a2bf42198f87d5f4608145f0569494204df63
status: PLANNED
approved_at: null
github_pr: null
work_orders: []
---

# PR-24 — v1.0.0 Release Readiness & Framework v1.0.1-beta.10 Integration

> **Programme:** Echenon Firmware (`v1.0.0` release readiness)
> **Target Base:** `main` (`8652016`)
> **Branch:** `feat/pr-24-v1-release-readiness`
> **Related Issues:** [cblabs-org/echenon#5](https://github.com/cblabs-org/echenon/issues/5) (`v1.0.0` tracker), [cblabs-org/echenon#2](https://github.com/cblabs-org/echenon/issues/2) (branding); upstream `cblabs-org/esp32-app-foundation` `#344` (PR #347), `#238` & `#345` (PR #348), `#346` (PR #349)

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Context

Integrate [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) **`@ v1.0.1-beta.10` (`3cf2631485`)**, which closes all four Echenon `v1.0.0` upstream `P1-blocker` issues (`#344` / PR #347, `#238` & `#345` / PR #348, `#346` / PR #349), complete main-portal + `/ride` brand icon integration (unblocking closure of `cblabs-org/echenon#2` and `#5`), verify all four fixes end-to-end on `ex3-waveshare-nano`, and finalize `v1.0.0` release documentation.

### 1.2 Core Scope & Deliverables

1. **Framework Submodule Bump (`framework` → `v1.0.1-beta.10` / `3cf2631485`):**
   - Update the `framework` submodule from untagged `fb548c85` to exact tag **`v1.0.1-beta.10` (`3cf2631485`)**. Note that `.agents/skills/framework-expert` and `.agents/skills/framework-portal-design` symlink into `framework/.agents/skills/` and update automatically.
   - Verify clean compilation across `native` and all 3 ESP32-S3 targets (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`).

2. **Enable Offline-Capable BLE in `src/main.cpp` (adopts upstream `#345`):**
   - Call `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` so `Application` enters `AppState::Running` immediately offline (`TimePreconditionContributor` and `UploadQueue` are already `PreconditionRole::Operational`), enabling FTMS (`0x1826`) and HR strap relay (`0x180D`) at boot without WiFi STA and across router outages while preserving Setup AP, STA retries, portal, OTA, NTP, and cloud uploads whenever WiFi is connected.
   - Preserve `!app.isOtaMaintenanceBoot()` consumer initialization gating and `slowRetryMs = 15000` BLE configuration.

3. **Adopt Upstream Auto-Served Icons & Add `/ride` Header Brand Icon (adopts `#346`, closes Echenon `#2`):**
   - Remove the 4 manual `#if __has_include(...)` includes and `serveGzipAsset(...)` routes for `/favicon.svg`, `/favicon.ico`, `/icon-192.png`, and `/icon-512.png` from `src/echenon/SessionOverlay.cpp` now that `WebServerManager` auto-serves them (retain `/manifest.json` dedicated to `/ride`).
   - Update `web/ride.html` `<header>` (`L51`) to display the Concept A Telemetry Dial icon (`<img src="/favicon.svg" alt="" width="24" height="24">` cleanly aligned beside `<h1>Echenon</h1>`) so both the main portal `.top-bar` (via `#346`) and `/ride` show matching branding.
   - Confirm `GET /api/app` advertises the Concept A icon via `web/favicon.svg` fallback with zero `404`s and zero duplicate SVG in `PROGMEM`.

4. **Hardware Verification (`interactive` — Rule 03 `Tag → Build → Flash` & Rule 04 `pio-antigravity` MCP):**
   - Run `pio test -e native --verbose` (`276/276+` passing) and 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`) via `pio-antigravity` MCP (`pio_build`, `pio_size_report`).
   - Tag next dev version per `.agents/rules/03-versioning.md`, rebuild, flash via USB-C (`SW0` OFF), and verify on `ex3-waveshare-nano`:
     - **Portal & `/ride` Branding (`#346`):** Main portal (`http://echenon.local/`) displays Telemetry Dial icon beside `"Echenon"` in both light and dark themes, `/api/app` reports brand icon metadata, `/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png` return `200 OK` (`Content-Encoding: gzip`, zero `404`s), and `/ride` displays matching header icon with `/manifest.json` intact.
     - **Offline BLE (`#345`):** Offline boot (no WiFi STA / simulated outage) enters `AppState::Running`, advertises FTMS (`0x1826`) & HR (`0x180D`), and runs `HRMClient` reconnect without WiFi STA.
     - **OTA Check Stack Safety (`#344`):** `POST /api/ota/check` and MCP `ota_check_now` (briefly toggling `readOnly: false` then restoring `true`) execute on `16 KB` `ota_worker` with `HTTP 200` and zero stack overflow.
     - **Silent Link-Loss Watchdog (`#238`):** Clean `esp_ping` gateway watchdog operation in serial logs with zero impact on `10 ms` tick budget and healthy DRAM headroom (`> 40 KB` steady).
   - Commit hardware verification report to `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`.

5. **Documentation & `v1.0.0` Release Readiness Sync:**
   - Update `docs/upstream-ble-without-wifi-assessment.md` status banner to mark `#345` resolved in `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.10` (`3cf2631485`).
   - Sync `SPEC.md` (document framework auto-served icon routes and `PreconditionRole::Operational` WiFi role), `README.md`, and `CHANGELOG.md` (add `PR-24` changes under `## [Unreleased]` ready for owner `v1.0.0` release cut).

### 1.3 Non-Goals

- Do **NOT** cut or push the `v1.0.0` release tag or run `deploy_release.py` (strictly owner-gated per `.agents/rules/03-versioning.md`).
- Do **NOT** modify `framework/` source files directly (submodule pin bump only) or `hardware/` files.
- Do **NOT** disable `WITH_OTA` or change `platformio.ini` toolchain pins unless required by `v1.0.1-beta.10`.

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

1. **GRAVE-05 Compliance:** Zero heap `std::function` allocations in `src/`.
2. **D6 Portal Design Tokens:** Zero bare `#hex` colors in `web/*.js`; `web/ride.html` keeps `:root` tokens and clean dark/light readability.
3. **DRAM & Tick Budget:** Steady free internal DRAM `> 40 KB` (`> 65 KB` nominal with PSRAM offload), `0` WDT resets, `< 10 ms` loop tick.
4. **Dedicated `/ride` PWA Manifest:** Preserve `web/manifest.json` dedicated to `/ride` (do not create `web/manifest.webmanifest` unless intended for the main configuration portal).
5. **Governance & Tooling:**
   - Follow `.agents/rules/03-versioning.md` (`Tag -> Build -> Flash`) before any hardware upload.
   - Follow `.agents/rules/04-mcp-tooling.md` (use `pio-antigravity` MCP tools `pio_build`, `pio_test`, `pio_flash`, `pio_size_report` instead of raw `pio` CLI commands).
   - Required skills for workers where applicable: `framework-expert`, `framework-portal-design`, `pio-antigravity`.

## 3. Implementation Plan & Work Order Breakdown

## 4. Outcome & Session Log
