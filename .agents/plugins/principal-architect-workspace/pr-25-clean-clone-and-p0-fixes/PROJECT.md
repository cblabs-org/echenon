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
  charter_hash: 6c5c447fca582e4add0a243561e77de3ff796d9fe033fc2c8b43206cad383645
status: PLANNED
approved_at: null
github_pr: null
work_orders: []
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

## 4. Outcome & Session Log
