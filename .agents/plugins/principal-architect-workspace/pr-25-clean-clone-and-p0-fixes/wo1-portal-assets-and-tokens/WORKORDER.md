---
schema_version: 1
wo_id: WO-25.1
pr_id: PR-25
title: Clean-Clone Portal Asset Includes, Orphan Removal & D6 CSS Token Hygiene
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- src/echenon/SessionOverlay.cpp
- web/
forbidden_files:
- framework/**
- src/echenon/EchenonModule.cpp
- src/echenon/LiveFeed.h
- src/echenon/LiveFeed.cpp
- src/echenon/StravaUploader.cpp
- src/echenon/WahooUploader.cpp
- src/main.cpp
- platformio.ini
- sdkconfig.defaults
- CMakeLists.txt
- .gitignore
- hardware/**
- include/**
- test/**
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
spec_hash: dae1944fbfcf3f0bb4c2e2b5378736c23b69e9089ac3c307fb83f879967691f5
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_3911f236173c
  commit_sha: f61eea9c420c4aa867db7c018d6dec9ed528b685
  files_modified:
  - src/echenon/SessionOverlay.cpp
  - web/calibration-wizard.js
  - web/diagnostics-events.html
  - web/diagnostics.js
  - web/intervals_settings.js
  - web/recalibration.js
  - web/ride.html
  - web/ride.js
  - web/session.js
  - web/stored_rides.js
  - web/upload_settings.js
  - web/wahoo_settings.js
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:01.665 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-25.1 — Clean-Clone Portal Asset Includes, Orphan Removal & D6 CSS Token Hygiene

## 1. Role & Objective

Ensure clean-clone Echenon builds serve every portal asset directly from `framework/scripts/portalBuilder.py`-generated `.hpp` headers with zero reliance on local untracked `.h` compatibility shims, remove the orphaned `web/diagnostics-events.html` placeholder, and harmonize all `var(--token, #fallback)` references across `web/*.js` (plus standalone `web/ride.html` token alignment) against `framework/web/portal/app.css`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `src/echenon/SessionOverlay.cpp`, files under `web/`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-25.1`).
2. **Wave 1 Parallel Isolation:** Do **NOT** touch `src/echenon/EchenonModule.cpp`, `src/echenon/LiveFeed.h`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`, `platformio.ini`, `sdkconfig.defaults`, or `test/test_native/` (owned by `WO-25.2` / `WO-25.3`).
3. **Preserve Existing Contracts:**
   - Do **NOT** remove `#ifdef UNIT_TEST` guards in `src/echenon/SessionOverlay.cpp`.
   - Do **NOT** remove `/manifest.json` or any REST API endpoints, auth checks (`checkAuth`), or tab registrations.
   - Do **NOT** introduce any bare `#hex` colors in `web/*.js`.
   - Keep `web/ride.html` Concept A `<img src="/favicon.svg">` header branding intact.
4. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_build`) — NEVER invoke raw `pio run` or `esptool` CLI commands directly. Do **NOT** flash hardware or run `pio_clean` / full 3-env firmware builds here (full clean 3-env build verification happens in `WO-25.3` after `WO-25.1` and `WO-25.2` land together).
5. **No `include/portal_assets/` Edits:** Do NOT edit or delete files in `include/portal_assets/` inside this Work Order (local stale `.h` shim cleanup and regenerated `.hpp` verification happen in `WO-25.3`).
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-25.1`.

**Forbidden:** Do NOT edit `framework/**`, `src/echenon/EchenonModule.cpp`, `src/echenon/LiveFeed.h`, `src/echenon/LiveFeed.cpp`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`, `src/main.cpp`, `platformio.ini`, `sdkconfig.defaults`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `test/**`, `docs/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Inspect `framework/web/portal/app.css` canonical tokens (read-only):**
  - Confirm canonical light-theme tokens: `--primary: #2196F3`, `--primary-hover: #1976D2`, `--primary-alpha: rgba(33, 150, 243, 0.1)`, `--bg: #ffffff`, `--card-bg: #f8f9fa`, `--text: #212529`, `--text-muted: #6c757d`, `--border: #dee2e6`, `--nav-bg: #ffffff`, `--success: #2e7d32`, `--error: #c62828`, `--warning: #f9a825`, `--white: #ffffff`.
- [ ] **Replace conditional `.h` portal asset shims in `src/echenon/SessionOverlay.cpp`:**
  - Lines `35–56`: Replace the `__has_include` fallback blocks for `echenon_session_js.h`, `echenon_upload_js.h`, `intervals_settings_js.h`, and `wahoo_settings_js.h` with unconditional `.hpp` includes:
    ```cpp
    #include "include/portal_assets/session_js.hpp"
    #include "include/portal_assets/upload_settings_js.hpp"
    #include "include/portal_assets/ride_html.hpp"
    #include "include/portal_assets/ride_js.hpp"
    #include "include/portal_assets/manifest_json.hpp"
    #include "include/portal_assets/stored_rides_js.hpp"
    #include "include/portal_assets/intervals_settings_js.hpp"
    #include "include/portal_assets/wahoo_settings_js.hpp"
    ```
  - Lines `1513–1522`: Remove `#if __has_include("include/portal_assets/intervals_settings_js.h")` and `#endif` so `server.on("/intervals_settings.js", ...)` registers unconditionally.
  - Lines `1588–1606`: Remove `#if __has_include("include/portal_assets/wahoo_settings_js.hpp")` and the duplicate `#elif __has_include("include/portal_assets/wahoo_settings_js.h")` branch so `server.on("/wahoo_settings.js", ...)` registers unconditionally once.
  - Verify `grep -n 'portal_assets.*\.h"' src/echenon/SessionOverlay.cpp` and `grep -n '__has_include' src/echenon/SessionOverlay.cpp` both return zero hits.
- [ ] **Delete orphaned `web/diagnostics-events.html`:**
  - Confirm nothing in `src/`, `web/`, or `test/` references `diagnostics-events.html` and delete `web/diagnostics-events.html`. (`portalBuilder.py` automatically prunes `include/portal_assets/diagnostics-events_html.hpp` on next build.)
- [ ] **Harmonize D6 CSS `var()` fallbacks & undefined tokens in main-portal `web/*.js`:**
  - Files with updates (note `web/echenon-dashboard.js` currently has 0 mismatches): `web/calibration-wizard.js`, `web/diagnostics.js`, `web/intervals_settings.js`, `web/recalibration.js`, `web/session.js`, `web/stored_rides.js`, `web/upload_settings.js`, `web/wahoo_settings.js`.
  - Mismatched fallbacks → canonical `framework/web/portal/app.css` values:
    - `var(--border, #e0e0e0)` → `var(--border, #dee2e6)` (60 occurrences)
    - `var(--text, #212121)` → `var(--text, #212529)` (59 occurrences)
    - `var(--primary-alpha, rgba(33, 150, 243, 0.08))` → `var(--primary-alpha, rgba(33, 150, 243, 0.1))` (2 occurrences in `web/calibration-wizard.js`)
    - `var(--bg, #fafafa)` → `var(--bg, #ffffff)` (1 occurrence in `web/stored_rides.js:142`)
  - Undefined/invented tokens → framework-defined tokens or idiomatic `color-mix()` / documented extensions:
    - `var(--text-inverse, #ffffff)` → `var(--white, #ffffff)` (30 occurrences; `--white` is defined in `app.css:24`)
    - `var(--bg-input, var(--bg, #ffffff))` → `var(--bg, #ffffff)` (`web/session.js:41`)
    - `var(--danger-bg, rgba(198, 40, 40, 0.08))` → `color-mix(in srgb, var(--error, #c62828) 8%, transparent)` (`web/diagnostics.js:46`, matching `app.css:1103`)
    - `var(--success-bg, rgba(46, 125, 50, 0.06))` → `color-mix(in srgb, var(--success, #2e7d32) 6%, transparent)` (`web/calibration-wizard.js:261`, matching `app.css:1098`)
    - `var(--danger-light, #f87171)` → `color-mix(in srgb, var(--error, #c62828) 65%, var(--white, #ffffff))` (`web/diagnostics.js:63`, preserving dark-mode readability with framework tokens only)
    - `var(--text-on-warning, #111827)` (10 occurrences): retain explicit dark-on-amber fallback because `var(--text)` flips to `#e0e0e0` in dark mode (poor contrast on `--warning: #f9a825`); add a brief comment documenting this intentional contrast extension (use JS `//` comments outside quoted CSS string literals when inside string-array stylesheets, or valid CSS `/* ... */` inside).
    - `var(--indigo, #4338ca)` (`web/diagnostics.js:108`) and `var(--purple, #6d28d9)` (`web/diagnostics.js:111`): retain explicit documented event-badge category fallback tokens with a concise JS `//` comment outside the quoted string literal (NOT stray text inside CSS) noting they are intentional Echenon extensions beyond `app.css`'s 4 semantic colors.
- [ ] **Handle standalone `/ride` (`web/ride.html` + `web/ride.js`) safely:**
  - `/ride` is a standalone dark-mode page (`#121212` background) that does **NOT** load `framework/web/portal/app.css`.
  - Rename `--danger` → `--error` in **both** `web/ride.html` (`:root`, `.conn.off`) and `web/ride.js` (`L152`, `L210`, `L211`) so token naming aligns with `app.css`.
  - Rename `--text-inverse` → `--white` in `web/ride.html` (leave high-contrast dark-mode values `--success:#4CAF50`, `--warning:#FF9800`, `--error:#f44336`, `--danger-bg:#c62828`, `--text-on-warning:#000000` in `:root` with a brief HTML comment noting `/ride` is standalone dark-mode only and uses higher-contrast foreground tints than light-mode `app.css` defaults).
  - Verify `web/ride.js` references only tokens defined in `web/ride.html` `:root` (keeping matching fallbacks).
- [ ] **Read-only hygiene checks:**
  - Confirm `0` bare `#hex` colors across `web/*.js` (after stripping `var([^)]*)` and excluding CSS `#id` selectors).
  - Confirm `0` occurrences of `--border, #e0e0e0`, `--text, #212121`, `--bg, #fafafa`, `--primary-alpha, rgba(33, 150, 243, 0.08)`, `--text-inverse`, `--bg-input`, `--danger-bg`, `--danger-light`, `--success-bg`, or `--danger` in main-portal `web/*.js` (excluding `web/ride.js`).
  - Confirm `web/ride.html` contains no `--danger:`, `var(--danger)`, or `--text-inverse` (`--danger-bg` remains allowed per standalone dark-mode `/ride` `:root`).
  - Confirm `web/manifest.json` remains intact and valid JSON.
- [ ] **Run native tests & stamp receipt:**
  - Run `pio_test` (`native`, verbose) via `pio-antigravity` MCP and confirm `>= 280` test cases pass.
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`pa wo verify WO-25.1`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-25.1`) after `SessionOverlay.cpp`, `web/` edits, hygiene checks, and `pio_test` (`native`) pass.
- Note: Full clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`) after deleting stale local `include/portal_assets/*.h` shims are executed in `WO-25.3` once `WO-25.1` and `WO-25.2` are both complete.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
