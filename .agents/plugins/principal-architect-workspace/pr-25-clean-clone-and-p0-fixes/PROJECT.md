---
schema_version: 1
charter:
  pr_id: PR-25
  programme_id: prog-default
  slug: pr-25-clean-clone-and-p0-fixes
  title: Clean-Clone Portal Assets, mDNS Deduplication & Config Shadowing Fixes
  branch: feat/pr-25-clean-clone-and-p0-fixes
  base_branch: main
  depends_on: []
  allowed_modules:
  - src/echenon/SessionOverlay.cpp
  - src/echenon/EchenonModule.cpp
  - src/echenon/LiveFeed.h
  - src/echenon/StravaUploader.cpp
  - src/echenon/WahooUploader.cpp
  - src/idf_component.yml
  - platformio.ini
  - sdkconfig.defaults
  - web/
  - test/test_native/
  required_skills:
  - framework-expert
  - framework-portal-design
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: 020a12bea3d19cfdc73846daf3366954019d4af76a4695fc800c744a39161119
status: GRADUATED
approved_at: '2026-12-20T09:37:38.678090Z'
github_pr: 8
work_orders:
- id: WO-25.1
  slug: wo1-portal-assets-and-tokens
  title: Clean-Clone Portal Asset Includes, Orphan Removal & D6 CSS Token Hygiene
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: f61eea9c420c4aa867db7c018d6dec9ed528b685
- id: WO-25.2
  slug: wo2-mdns-sdkconfig-livefeed
  title: mDNS Deduplication, sdkconfig.defaults Unshadowing & LiveFeed Force-Include
    Removal
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 67a1838c979c26dfd8c89c9707e8eeea2344b7ac
- id: WO-25.3
  slug: wo3-regression-tests-and-build-verify
  title: Regression Tests, Stale Artifact Cleanup & Clean 3-Env ESP32-S3 Build Verification
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 7ebf3be8b140b6a8df39e2c111adaf1ac58c3dc3
- id: WO-25.4
  slug: wo4-pin-esp-dl-clean-clone
  title: Pin espressif/esp-dl <3.3.17 via src/idf_component.yml for Clean-Clone Builds
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 7b4f0ba186486d8435bbc4e393ff072907d8cfac
- id: WO-25.5
  slug: wo5-tighten-esp-dl-pin
  title: Tighten espressif/esp-dl pin to <3.3.16 in src/idf_component.yml
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 21cb007c779c54c1f41a3d3ff84aa27709eeb1b8
---

# PR-25 — Clean-Clone Portal Assets, mDNS Deduplication & Config Shadowing Fixes

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Context

Remediate the blocking and P0 defects uncovered during the 2026-12-19 `framework-expert` consumer compliance re-audit of Echenon (following `PR-24` at `main` `716d43e`), ensuring clean-clone builds serve all portal assets without local untracked shims, eliminating the duplicate mDNS responder, removing root `sdkconfig.defaults` shadowing of `framework/sdkconfig.defaults`, and removing the global `-include src/echenon/LiveFeed.h` force-include hack.

### 1.2 Core Scope & Deliverables

1. **Clean-clone portal assets & D6 token hygiene (`src/echenon/SessionOverlay.cpp`, `web/`):**
   - Replace `__has_include("include/portal_assets/echenon_session_js.h")`, `echenon_upload_js.h`, `intervals_settings_js.h`, and `wahoo_settings_js.h` fallbacks in `src/echenon/SessionOverlay.cpp` (`L35-L56`, `L1513-L1522`, `L1588-L1606`) with unconditional includes of the `portalBuilder.py`-generated `.hpp` headers (`session_js.hpp`, `upload_settings_js.hpp`, `intervals_settings_js.hpp`, `wahoo_settings_js.hpp`) and unconditional `/intervals_settings.js` & `/wahoo_settings.js` route registrations.
   - Delete orphaned `web/diagnostics-events.html` (built into `include/portal_assets/diagnostics-events_html.hpp` but referenced nowhere in `src/` or `web/`).
   - Harmonize mismatched `var()` fallback hex values in `web/*.js` against `framework/web/portal/app.css` (`--border: #dee2e6`, `--success: #2e7d32`, `--warning: #f9a825`, `--text: #212529`, `--error: #c62828`, `--primary: #2196F3`, `--bg: #ffffff`) and align invented/undefined tokens (`--danger`, `--danger-bg`, `--bg-input`, `--danger-light`, `--indigo`, `--purple`, `--text-on-warning`, etc.) with framework-defined tokens or explicit documented fallbacks.
   - Verification must delete stale untracked `include/portal_assets/*.h` shims locally and confirm clean 3-env builds succeed from regenerated `.hpp` assets only.

2. **Eliminate duplicate mDNS responder (`src/echenon/EchenonModule.cpp`):**
   - Remove the `MDNS.begin("echenon")` / `MDNS.addService("http", "tcp", 80)` block and `#include <ESPmDNS.h>` from `src/echenon/EchenonModule.cpp` (`L12`, `L264-L272`), delegating mDNS exclusively to `framework/modules/WifiManager` (which already initializes mDNS with the configured hostname; `src/main.cpp:137` sets `setDefaultHostname("echenon")`).

3. **Eliminate `sdkconfig.defaults` shadowing (`platformio.ini`, `sdkconfig.defaults`):**
   - Update `platformio.ini:58` `SDKCONFIG_DEFAULTS` to `"framework/sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults"`.
   - Delete the redundant shadowed root `sdkconfig.defaults` (restoring upstream `CONFIG_ESP_WIFI_11KV_SUPPORT=y` mesh-roaming fix `#192` and preserving `CONFIG_LWIP_MAX_SOCKETS=16` from `framework/sdkconfig.defaults`).

4. **Remove global `-include src/echenon/LiveFeed.h` hack (`platformio.ini`, `src/echenon/LiveFeed.h`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`):**
   - Rename `static constexpr const char* HEX` to `HEX_DIGITS` in `src/echenon/StravaUploader.cpp:389` and `src/echenon/WahooUploader.cpp:401` (and update references on `L398-399` and `L410-411`).
   - Remove the `#include <Print.h>` / `#ifdef HEX` / `#undef HEX` workaround from `src/echenon/LiveFeed.h:10-15`.
   - Remove `build_src_flags = -include src/echenon/LiveFeed.h` from `platformio.ini:23-24`.

5. **Regression tests & 3-target ESP32-S3 build verification (`test/test_native/`):**
   - Add native regression checks where appropriate in `test/test_native/` (without relying on gitignored `include/portal_assets/`).
   - Verify `pio test -e native --verbose` passes (`>= 280` tests).
   - Verify clean builds via `pio-antigravity` MCP (`pio_clean` + `pio_build`) for `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig` after removing any local `include/portal_assets/*.h` shims.
   - Verify generated `.pio/build/ex3-waveshare-nano/config/sdkconfig.h` defines both `CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `CONFIG_LWIP_MAX_SOCKETS 16`.

6. **Pin `espressif/esp-dl <3.3.17` for clean-clone ESP-IDF builds (`src/idf_component.yml`):**
   - `framework-arduinoespressif32` pulls `espressif/esp-sr: ^2.4.5` (`2.5.5`), whose `CMakeLists.txt:62-63` unconditionally includes `espressif__esp-dl/cmake/compile_register.cmake`. Newly published `espressif/esp-dl 3.3.17` removed that file, breaking clean-clone CMake configure even when `espressif__esp-sr` is listed in `EXCLUDE_COMPONENTS`.
   - Add `src/idf_component.yml` pinning `espressif/esp-dl` to `">=3.3.12,<3.3.17"` for `target in [esp32s3, esp32p4]` so clean-clone IDF Component Manager resolution stays green.

### 1.3 Non-Goals

- Do **NOT** move files out of `src/echenon/` or create `lib/` packages (deferred to `PR-26`).
- Do **NOT** rename `.h` headers to `.hpp` (deferred to `PR-26`).
- Do **NOT** decompose `EchenonModule` or `SessionOverlay` (deferred to `PR-26`).
- Do **NOT** replace stored `std::function` members, eliminate Arduino `String`, rewrite `AppFoundation.h` includes, or add Doxygen/export headers (deferred to `PR-27`).
- Do **NOT** modify `framework/**` or `hardware/**`.
- Do **NOT** flash hardware or bump release tags in `PR-25` (hardware validation occurs in `PR-27`).

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

### 2.1 Architectural Invariants

- **Single source of truth for portal assets:** Every `include/portal_assets/*.hpp` header is generated solely by `framework/scripts/portalBuilder.py` from `web/`. Zero `.h` compatibility shims may be included from `src/`.
- **Single owner for mDNS:** `framework/modules/WifiManager` is the sole owner of `MDNS.begin()` and `_http._tcp` service advertisement.
- **Single source of truth for base `sdkconfig.defaults`:** `framework/sdkconfig.defaults` is chained directly via `SDKCONFIG_DEFAULTS`; no root copy may shadow upstream settings. Note: `framework/scripts/sync_sdkconfig.py` watches each file listed in `SDKCONFIG_DEFAULTS` (using `os.path.join(project_dir, f.strip())`), and deleting any stale `sdkconfig.<env>` ensures clean regeneration.
- **Clean compilation flags:** No application header may be injected globally via `build_src_flags = -include ...`.
- **D6 Portal Design System:** All `var(--token, #fallback)` references in `web/*.js` match `framework/web/portal/app.css` canonical values, with `0` bare `#hex` colors in `web/*.js`.

### 2.2 Cross-PR Contract

- Downstream `PR-26` (`feat/pr-26-module-restructure`) stacks directly on `feat/pr-25-clean-clone-and-p0-fixes` and assumes:
  - `SessionOverlay.cpp` includes only generated `*.hpp` portal assets.
  - `EchenonModule.cpp` contains no `MDNS` calls or `<ESPmDNS.h>`.
  - Root `sdkconfig.defaults` is deleted and `platformio.ini` chains `framework/sdkconfig.defaults`.
  - `build_src_flags = -include src/echenon/LiveFeed.h` and `#undef HEX` are removed.

### 2.3 Required Skills & Tooling

- `framework-expert` — release audit compliance, `sdkconfig` layering, `WifiManager` mDNS ownership.
- `framework-portal-design` — canonical CSS custom properties and fallback hex values matching `framework/web/portal/app.css`.
- `pio-antigravity` — mandatory Rule 04 MCP tooling (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`); never invoke raw `pio run` or `esptool` CLI commands.
- Verification floor: `pio test -e native --verbose` (`>= 280` tests passing) plus clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) and `sdkconfig.h` assertion.

## 3. Implementation Plan & Work Order Breakdown

### Execution Waves & Single-Writer `allowed_files` Matrix

| Wave | WO-ID | Slug | Complexity | Depends On | Allowed Files | Verification Command |
|---|---|---|---|---|---|---|
| **Wave 1** *(parallel)* | `WO-25.1` | `wo1-portal-assets-and-tokens` | `standard` (`Model: "flash"`) | `[]` | `src/echenon/SessionOverlay.cpp`, `web/` | `pio test -e native --verbose` |
| **Wave 1** *(parallel)* | `WO-25.2` | `wo2-mdns-sdkconfig-livefeed` | `standard` (`Model: "flash"`) | `[]` | `src/echenon/EchenonModule.cpp`, `src/echenon/LiveFeed.h`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`, `platformio.ini`, `sdkconfig.defaults` | `pio test -e native --verbose` |
| **Wave 2** *(sequential)* | `WO-25.3` | `wo3-regression-tests-and-build-verify` | `standard` (`Model: "flash"`) | `["WO-25.1", "WO-25.2"]` | `test/test_native/` *(+ gitignored local cleanup: `include/portal_assets/*.h`, `diagnostics-events_html.hpp`, `sdkconfig.ex3-waveshare-nano*`)* | `pio test -e native --verbose` |
| **Wave 3** *(sequential)* | `WO-25.4` | `wo4-pin-esp-dl-clean-clone` | `standard` (`Model: "flash"`) | `["WO-25.3"]` | `src/idf_component.yml` | `pio test -e native --verbose` |
| **Wave 4** *(sequential)* | `WO-25.5` | `wo5-tighten-esp-dl-pin` | `mechanical` (`Model: "flash_lite"`) | `["WO-25.4"]` | `src/idf_component.yml` | `pio test -e native --verbose` |

All Wave 1 Work Orders have strictly disjoint `allowed_files`, and Wave 2 depends on both Wave 1 Work Orders to run end-to-end regression tests and clean 3-env ESP32-S3 builds once all source/config changes land. Every `allowed_files` path falls strictly inside `charter.allowed_modules`.

### WO-25.1 — Clean-Clone Portal Asset Includes, Orphan Removal & D6 CSS Token Hygiene
- **Slug:** `wo1-portal-assets-and-tokens`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `[]`
- **Allowed Files:** `src/echenon/SessionOverlay.cpp`, `web/`
- **Required Skills:** `framework-expert`, `framework-portal-design`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Replace `__has_include` `.h` shim fallbacks in `src/echenon/SessionOverlay.cpp` (`L35-L56`, `L1513-L1522`, `L1588-L1606`) with unconditional `.hpp` includes (`session_js.hpp`, `upload_settings_js.hpp`, `intervals_settings_js.hpp`, `wahoo_settings_js.hpp`) and unconditional `/intervals_settings.js` & `/wahoo_settings.js` routes; delete orphaned `web/diagnostics-events.html`; harmonize mismatched `var()` fallbacks and undefined tokens across `web/*.js` against `framework/web/portal/app.css` (`--border: #dee2e6`, `--text: #212529`, `--primary-alpha: rgba(33, 150, 243, 0.1)`, `--bg: #ffffff`, `--white: #ffffff`, `color-mix()` for `--danger-bg`/`--success-bg`/`--danger-light`); keep documented dark-on-amber / semantic badge extensions (`--text-on-warning`, `--indigo`, `--purple`); align standalone dark-mode `/ride` token names (`--danger` → `--error`, `--text-inverse` → `--white`) across `web/ride.html` + `web/ride.js` while preserving high-contrast dark foreground tints.

### WO-25.2 — mDNS Deduplication, `sdkconfig.defaults` Unshadowing & `LiveFeed` Force-Include Removal
- **Slug:** `wo2-mdns-sdkconfig-livefeed`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `[]`
- **Allowed Files:** `src/echenon/EchenonModule.cpp`, `src/echenon/LiveFeed.h`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`, `platformio.ini`, `sdkconfig.defaults`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Remove `#include <WiFi.h>` (`L11`), `#include <ESPmDNS.h>` (`L12`), and duplicate `MDNS.begin("echenon")` / `MDNS.addService(...)` block (`L264-L272`) from `src/echenon/EchenonModule.cpp`; rename `HEX` → `HEX_DIGITS` in `src/echenon/StravaUploader.cpp` (`L389`, `L398-399`) and `src/echenon/WahooUploader.cpp` (`L401`, `L410-411`); remove `#include <Print.h>` / `#undef HEX` from `src/echenon/LiveFeed.h` (`L10-L15`); remove `build_src_flags = -include src/echenon/LiveFeed.h` (`L23-L24`) from `platformio.ini`; chain `framework/sdkconfig.defaults` in `SDKCONFIG_DEFAULTS` (`L58`); delete shadowed root `sdkconfig.defaults` (restoring upstream `CONFIG_ESP_WIFI_11KV_SUPPORT=y` and preserving `CONFIG_LWIP_MAX_SOCKETS=16`).

### WO-25.3 — Regression Tests, Stale Artifact Cleanup & Clean 3-Env ESP32-S3 Build Verification
- **Slug:** `wo3-regression-tests-and-build-verify`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `["WO-25.1", "WO-25.2"]`
- **Allowed Files:** `test/test_native/`
- **Required Skills:** `framework-expert`, `framework-portal-design`, `pio-antigravity`

### WO-25.4 — Pin `espressif/esp-dl <3.3.17` via `src/idf_component.yml` for Clean-Clone Builds
- **Slug:** `wo4-pin-esp-dl-clean-clone`
- **Complexity:** `standard` (`Model: "flash"`)
- **Depends On:** `["WO-25.3"]`
- **Allowed Files:** `src/idf_component.yml`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Create `src/idf_component.yml` constraining `espressif/esp-dl` to `">=3.3.12,<3.3.17"` for `target in [esp32s3, esp32p4]` so clean-clone ESP-IDF Component Manager resolution does not pull `3.3.17` (which removed `cmake/compile_register.cmake`, breaking `espressif/esp-sr 2.5.5`).

### WO-25.5 — Tighten `espressif/esp-dl` Pin to `<3.3.16` in `src/idf_component.yml`
- **Slug:** `wo5-tighten-esp-dl-pin`
- **Complexity:** `mechanical` (`Model: "flash_lite"`)
- **Depends On:** `["WO-25.4"]`
- **Allowed Files:** `src/idf_component.yml`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Update `src/idf_component.yml` from `">=3.3.12,<3.3.17"` to `">=3.3.12,<3.3.16"` (and update the comment to note `3.3.16+` removed `cmake/compile_register.cmake`).
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Add clean-clone-safe `PR-25` invariant regression checks in `test/test_native/test_release_readiness.cpp` (without touching gitignored `include/portal_assets/` or `.pio/`); remove stale local gitignored `include/portal_assets/*.h`, `include/portal_assets/diagnostics-events_html.hpp`, and `sdkconfig.ex3-waveshare-nano*` (required because `framework/sdkconfig.defaults` mtime is older than pre-existing generated `sdkconfig.ex3-waveshare-nano*`, so `sync_sdkconfig.py` would skip regeneration); run `pio_test` (`native`, verbose, `>= 280` passing), clean 3-env ESP32-S3 builds (`pio_clean` + `pio_build` via `pio-antigravity` MCP for `ex3-waveshare-nano`, `-diag`, `-rig`), `pio_size_report` on `ex3-waveshare-nano` before building `-diag`/`-rig`, verify all 3 `sdkconfig.h` files define `CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `CONFIG_LWIP_MAX_SOCKETS 16`, verify `include/portal_assets/` contains only regenerated `.hpp` headers, and verify `SessionOverlay.cpp.o` / `EchenonModule.cpp.o` symbols.

## 4. Outcome & Session Log

<!-- pa:graduation-summary start -->
### Graduation Summary (`PR-25` / `pr-25-clean-clone-and-p0-fixes` — `GRADUATED`)

- **Completed Date:** 2026-12-20
- **Graduation Mode:** `external`
- **Latest Audit:** Round 1 — `APPROVED` (`1dd5f69b6b24`)

| WO-ID | Status | Attempts | Commit SHA |
|---|---|---|---|
| WO-25.1 | COMPLETED | 1 | `f61eea9c420c` |
| WO-25.2 | COMPLETED | 1 | `67a1838c979c` |
| WO-25.3 | COMPLETED | 1 | `7ebf3be8b140` |
| WO-25.4 | COMPLETED | 1 | `7b4f0ba18648` |
| WO-25.5 | COMPLETED | 1 | `21cb007c779c` |
<!-- pa:graduation-summary end -->
