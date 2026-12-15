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
  - CONTRIBUTING.md
  - CHANGELOG.md
  - platformio.ini
  required_skills:
  - framework-expert
  - framework-portal-design
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: 6b302f3055cfd0119fb85d1a06b5de77a7ea7c455e2aa7c20644bf93beb0148c
status: APPROVED
approved_at: '2026-12-15T10:48:34.656592Z'
github_pr: null
work_orders:
- id: WO-24.1
  slug: wo1-framework-beta10-offline-ble
  title: Framework Submodule Bump to v1.0.1-beta.10 (3cf2631485) & Offline-Capable
    BLE Role
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 333eeecaeeb936694455038788fd426a21d0e2fe
- id: WO-24.2
  slug: wo2-portal-branding-and-native-tests
  title: Adopt Auto-Served Portal Icons, /ride Header Branding & Native Regression
    Tests
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 8a8dbca6649559d3ec00ae9f699b48be96368f89
- id: WO-24.3
  slug: wo3-hw-verification-and-e2e-evidence
  title: 'Hardware Verification (ex3-waveshare-nano): Branding, Offline BLE, OTA Check
    & Link-Loss'
  complexity: interactive
  status: PENDING
  attempts: 0
  commit_sha: null
- id: WO-24.4
  slug: wo4-docs-and-release-audit
  title: Documentation Sync & v1.0.0 Release Readiness Audit
  complexity: standard
  status: PENDING
  attempts: 0
  commit_sha: null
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
   - Sync `SPEC.md` (document framework auto-served icon routes and `PreconditionRole::Operational` WiFi role), `README.md`, `CONTRIBUTING.md` (update stale `v0.3.0-beta.1` / disabled `WITH_OTA` references for `v1.0.0`), and `CHANGELOG.md` (add `PR-24` changes under `## [Unreleased]` ready for owner `v1.0.0` release cut).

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

### WO-24.1 — Framework Submodule Bump to `v1.0.1-beta.10` (`3cf2631485`) & Offline-Capable BLE Role
- **Slug:** `wo1-framework-beta10-offline-ble`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `[]`
- **Allowed Files:** `framework`, `src/main.cpp`, `platformio.ini`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Bump `framework` submodule from `fb548c85` to exact tag `v1.0.1-beta.10` (`3cf263148583e92f298a115735a077e404115b55`), wire `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` in `src/main.cpp` (preserving `!app.isOtaMaintenanceBoot()` and `slowRetryMs = 15000`), align `-I include` in `platformio.ini` if needed for `#346` without changing toolchain pins or `WITH_OTA`, and verify `pio test -e native --verbose` + clean 3-target ESP32-S3 builds (`pio_build`, `pio_size_report`).

### WO-24.2 — Adopt Auto-Served Portal Icons, `/ride` Header Branding & Native Regression Tests
- **Slug:** `wo2-portal-branding-and-native-tests`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `["WO-24.1"]`
- **Allowed Files:** `src/echenon/SessionOverlay.cpp`, `web/ride.html`, `test/test_native/`
- **Required Skills:** `framework-expert`, `framework-portal-design`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Remove the 4 manual `#if __has_include(...)` icon includes and `serveGzipAsset(...)` routes (`/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`) from `src/echenon/SessionOverlay.cpp` while retaining `/manifest.json` for `/ride`; add Concept A `<img src="/favicon.svg" alt="" width="24" height="24">` beside `<h1>Echenon</h1>` in `web/ride.html` `<header>`; add native regression tests in `test/test_native/` for `#345` `PreconditionRole::Operational` via `PreconditionEngine` (without ODR-colliding `SessionOverlay.cpp` or unlinkable `WifiManager.cpp` includes); verify `pio_test` (`native`), clean 3-env ESP32-S3 builds, and zero duplicate PROGMEM icon assets via ELF `.o` symbol checks.

### WO-24.3 — Hardware Verification (`ex3-waveshare-nano`): Branding, Offline BLE, OTA Check & Link-Loss
- **Slug:** `wo3-hw-verification-and-e2e-evidence`
- **Complexity:** `interactive` (`Model: "inherit"`)
- **Depends On:** `["WO-24.2"]`
- **Allowed Files:** `docs/measurements/phase3/evidence/`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Follow `.agents/rules/03-versioning.md` (`Tag -> Clean Build -> Flash` with user approval for opening `v0.3.1-dev.1` via `--new-series` since `v0.3.0-beta.3` closes `0.3.0`), flash `ex3-waveshare-nano` over USB-C (`SW0` OFF), and verify all four `v1.0.1-beta.10` fixes + branding end-to-end (`#346` main portal + `/ride` icons & `/api/app`, `#345` both cold offline boot without WiFi STA and simulated router outage, `#344` `POST /api/ota/check` + HTTP MCP `ota_check_now` with `readOnly` restored to `true`, `#238` `esp_ping` gateway watchdog & DRAM/tick budget). Commit measured evidence to `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`.

### WO-24.4 — Documentation Sync & `v1.0.0` Release Readiness Audit
- **Slug:** `wo4-docs-and-release-audit`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `["WO-24.3"]`
- **Allowed Files:** `SPEC.md`, `README.md`, `CONTRIBUTING.md`, `CHANGELOG.md`, `docs/upstream-ble-without-wifi-assessment.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`, `docs/release-audit-v1.0.0.md`
- **Required Skills:** `framework-expert`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Mark `#345` resolved in `docs/upstream-ble-without-wifi-assessment.md`; sync `SPEC.md`, `README.md`, `CONTRIBUTING.md` (replace stale `v0.3.0-beta.1` / disabled `WITH_OTA` references), `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`, and `CHANGELOG.md` (`## [Unreleased]`) with `v1.0.1-beta.10` (`3cf2631485`), `PreconditionRole::Operational`, auto-served portal icons + `/ride` branding, `#344` resolution, and `WO-24.3` evidence; run `release-audit-checks.sh` and author the 10-dimension `docs/release-audit-v1.0.0.md` audit report ready for owner `v1.0.0` tag approval.

## 4. Outcome & Session Log

- **2026-12-15:** Tier 2 PA drafted 4-Work-Order decomposition (`WO-24.1`–`WO-24.4`) with disjoint single-writer scopes and ordered dependencies; running adversarial `pa-critic` review and presenting plan for human approval before locking `spec_hash` or dispatching workers.
- **2026-12-15:** User approved `PR-24` plan (`dfbbd69`) and Chief Architect amended Charter (`118e7e5`) to include `CONTRIBUTING.md`; updated `WO-24.4`, re-locked spec hashes, and proceeding with `WO-24.1` and `WO-24.2`.
- **2026-12-15 (`WO-24.1`):** Completed (`333eeeca`, `rcpt_1b32a1254da1`, `276/276` native tests). Bumped `framework` to `v1.0.1-beta.10` (`3cf2631485`), wired `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` in `src/main.cpp`, added `-I include` in `platformio.ini` `[env:echenon_base]`, and clean-built all 3 ESP32-S3 targets via `pio-antigravity` MCP (`ex3-waveshare-nano`: `67,328 B` RAM / `+80 B`, `1,936,323 B` flash / `+27,804 B`, `13,737` symbols / `+48` vs `WO-23.7` — temporary icon duplication resolved in `WO-24.2`; `-diag`: `67,632 B` RAM / `1,952,195 B` flash; `-rig`: `67,416 B` RAM / `1,940,555 B` flash).
- **2026-12-15 (`WO-24.2`):** Completed (`8a8dbca6`, `rcpt_d53067a1193a`, `280/280` native tests). Removed the 4 redundant manual icon includes/routes from `src/echenon/SessionOverlay.cpp` while retaining `/manifest.json`, added `<img src="/favicon.svg">` beside `<h1>Echenon</h1>` in `web/ride.html` `<header>`, added `test/test_native/test_release_readiness.cpp` (+4 `PreconditionRole::Operational` / header contract tests), clean-built all 3 ESP32-S3 targets via `pio-antigravity` MCP (`ex3-waveshare-nano`: `67,328 B` RAM / `0 B` delta, `1,916,655 B` flash / `-19,668 B` vs `WO-24.1`, `13,721` symbols / `-16`; `-diag`: `67,632 B` RAM / `1,933,779 B` flash; `-rig`: `67,404 B` RAM / `1,919,883 B` flash), and confirmed `WebServer.cpp.o` compiles `favicon_svg_gz`/`favicon_ico_gz`/`icon_192_png_gz`/`icon_512_png_gz` + `WebServerManager::resolveBrandIcon` while `SessionOverlay.cpp.o` retains only `manifest_json_gz`. Pausing before `WO-24.3` (`interactive`) for hardware touch-in and `v0.3.1-dev.1` tag approval.
