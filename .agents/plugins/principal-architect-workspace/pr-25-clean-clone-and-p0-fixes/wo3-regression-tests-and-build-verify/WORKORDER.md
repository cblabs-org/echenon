---
schema_version: 1
wo_id: WO-25.3
pr_id: PR-25
title: Regression Tests, Stale Artifact Cleanup & Clean 3-Env ESP32-S3 Build Verification
complexity: standard
depends_on:
- WO-25.1
- WO-25.2
status: COMPLETED
allowed_files:
- test/test_native/
forbidden_files:
- framework/**
- src/**
- web/**
- platformio.ini
- sdkconfig.defaults
- CMakeLists.txt
- .gitignore
- hardware/**
- include/publicKey.hpp
- sdkconfig.adc-spike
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
spec_hash: 4db51f9dedde9bb5e3b3a25243eb3bb5524ed6587ab2bd85aa5f2f79c97e3de9
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_49c0c51e9c6d
  commit_sha: 7ebf3be8b140b6a8df39e2c111adaf1ac58c3dc3
  files_modified:
  - test/test_native/test_release_readiness.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:03.309 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-25.3 — Regression Tests, Stale Artifact Cleanup & Clean 3-Env ESP32-S3 Build Verification

## 1. Role & Objective

Add clean-clone-safe native regression checks in `test/test_native/` locking in every `PR-25` invariant (without reading gitignored `include/portal_assets/`), delete local stale untracked/gitignored build artifacts (`include/portal_assets/*.h`, `include/portal_assets/diagnostics-events_html.hpp`, and `sdkconfig.ex3-waveshare-nano*`), and verify `pio_test` (`native`, verbose) plus clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) via `pio-antigravity` MCP — proving `sdkconfig.h` defines both `CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `CONFIG_LWIP_MAX_SOCKETS 16` and `include/portal_assets/` contains only regenerated `.hpp` headers.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify files under `test/test_native/` (e.g., `test/test_native/test_release_readiness.cpp`) and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-25.3`).
2. **Gitignored Local Artifact Cleanup (Permitted Read/Regen Step):** `include/portal_assets/*.h`, `include/portal_assets/diagnostics-events_html.hpp`, and `sdkconfig.ex3-waveshare-nano*` are gitignored local build outputs (`.gitignore:16,26`), NOT tracked source files. Remove them during clean build verification so `portalBuilder.py` and `sync_sdkconfig.py`/CMake regenerate purely from `web/` and `framework/sdkconfig.defaults`.
   - **Why `sdkconfig.ex3-waveshare-nano*` deletion is mandatory:** `framework/sdkconfig.defaults` mtime (`2026-12-15 23:00:14`) is **older** than the pre-existing generated `sdkconfig.ex3-waveshare-nano*` files (`23:03–23:07`). `framework/scripts/sync_sdkconfig.py` compares mtimes and will **skip** regeneration unless those stale files are deleted first!
   - Do **NOT** delete `sdkconfig.adc-spike` (unrelated historical file).
3. **Clean-Clone Native Test Safety:** Zero tests in `test/test_native/` may read, include, or depend on gitignored `include/portal_assets/` or `.pio/` outputs.
4. **D1 SPDX License Header:** Preserve the canonical Apache-2.0 header block in `test/test_native/test_release_readiness.cpp` (or add it to any new `.cpp` test file).
5. **Rule 04 MCP Tooling Priority & Size Report Order:** Use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`) — NEVER invoke raw `pio run` or `esptool` CLI commands directly. Compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf` and run `pio_size_report` on `ex3-waveshare-nano` **before** building `-diag` and `-rig`. Never flash hardware.
6. **If a Build Fails on Source Issues:** Do **NOT** edit `src/`, `web/`, `platformio.ini`, or `sdkconfig.defaults` inside `WO-25.3`. Stop and escalate back to PA (`status: ESCALATED_TO_PA`) with the exact compiler/linker diagnostic.
7. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-25.3`.

**Forbidden:** Do NOT edit `framework/**`, `src/**`, `web/**`, `platformio.ini`, `sdkconfig.defaults`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `docs/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Add `PR-25` clean-clone regression checks to `test/test_native/test_release_readiness.cpp`:**
  - Append a focused `TEST(ReleaseReadinessTest, Pr25CleanCloneAndP0InvariantsHold)` test (using `<fstream>`, `<filesystem>`, `<sstream>`, `<string>`, resolving repo root via `std::filesystem::absolute(std::filesystem::path(__FILE__)).parent_path().parent_path().parent_path()` with fallback to `"."` if `platformio.ini` is absent — avoiding empty-path traps when `__FILE__` is relative):
    1. `src/echenon/SessionOverlay.cpp` contains NO `__has_include("include/portal_assets/` and NO `include/portal_assets/.*\.h"` references, unconditionally includes `session_js.hpp`, `upload_settings_js.hpp`, `intervals_settings_js.hpp`, and `wahoo_settings_js.hpp`, and registers `server.on("/intervals_settings.js"` and `server.on("/wahoo_settings.js"` **exactly once** each.
    2. `src/echenon/EchenonModule.cpp` contains NO `<ESPmDNS.h>` and NO `MDNS.begin(`.
    3. `src/echenon/LiveFeed.h` contains NO `#undef HEX`.
    4. `platformio.ini` contains NO `-include src/echenon/LiveFeed.h` and DOES contain `framework/sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults`.
    5. Root `sdkconfig.defaults` and `web/diagnostics-events.html` do NOT exist.
    6. Scan all `web/*.js` files (checking `ride.js` separately from main-portal JS): strip `var([^)]*)` before checking for `#[0-9a-fA-F]{3,8}\b` (avoiding false positives on `color-mix()` nested `var()` hex fallbacks and `#id` selectors) to confirm `0` bare `#hex` colors; confirm main-portal `web/*.js` files contain NO `--border, #e0e0e0`, `--text, #212121`, `--bg, #fafafa`, `--primary-alpha, rgba(33, 150, 243, 0.08)`, `--text-inverse`, `--bg-input`, `--danger-bg`, `--danger-light`, `--success-bg`, or `--danger`; and confirm `web/ride.html` contains NO `--danger:`, `var(--danger)`, or `--text-inverse` (`--danger-bg` remains allowed).
  - Also verify `StravaUploader::urlEncode` and `WahooUploader::urlEncode` (renamed `HEX` → `HEX_DIGITS` in `WO-25.2`) continue to pass percent-encoding checks in `test_strava_uploader.cpp` and `test_wahoo_uploader.cpp` (add minimal coverage only if missing).
  - Do **NOT** read or assert on `include/portal_assets/` or `.pio/` inside unit tests.
- [ ] **Remove stale local untracked/gitignored build artifacts:**
  - Run:
    ```bash
    rm -f include/portal_assets/*.h include/portal_assets/diagnostics-events_html.hpp
    rm -f sdkconfig.ex3-waveshare-nano sdkconfig.ex3-waveshare-nano-diag sdkconfig.ex3-waveshare-nano-rig
    ```
  - Verify `ls include/portal_assets/` shows zero `.h` files and zero `diagnostics-events_html.hpp`.
- [ ] **Run native unit tests via `pio-antigravity` MCP:**
  - Run `pio_test` (`native`, verbose) and confirm `>= 280` test cases pass (`0` failures, `0` errors).
- [ ] **Run clean 3-env ESP32-S3 builds & immediate per-env verification via `pio-antigravity` MCP:**
  - *Important:* Inspect each env's `sdkconfig.h` and `.o` symbols **immediately after its own `pio_build`** (before running `pio_clean` for the next env, in case `pio_clean` wipes `.pio/build/` globally).
  - **`ex3-waveshare-nano`:**
    - `pio_clean` + `pio_build` for `ex3-waveshare-nano`.
    - Compute `shasum -a 256 .pio/build/ex3-waveshare-nano/firmware.elf` and run `pio_size_report` (`expectedElfSha256`) on `ex3-waveshare-nano`. Record RAM/Flash totals in Completion Report.
    - Confirm `.pio/build/ex3-waveshare-nano/config/sdkconfig.h` defines **both** `#define CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `#define CONFIG_LWIP_MAX_SOCKETS 16`.
    - Confirm `.pio/build/ex3-waveshare-nano/src/echenon/SessionOverlay.cpp.o` (substring match via `nm`, since namespace-scope `const` arrays have internal linkage / mangled `_ZL...` names) contains `intervals_settings_js_gz` and `wahoo_settings_js_gz`, and `.pio/build/ex3-waveshare-nano/src/echenon/EchenonModule.cpp.o` has zero `MDNS` / `ESPmDNS` symbols.
  - **`ex3-waveshare-nano-diag`:**
    - `pio_clean` + `pio_build` for `ex3-waveshare-nano-diag`.
    - Confirm `.pio/build/ex3-waveshare-nano-diag/config/sdkconfig.h` defines **both** `#define CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `#define CONFIG_LWIP_MAX_SOCKETS 16`.
  - **`ex3-waveshare-nano-rig`:**
    - `pio_clean` + `pio_build` for `ex3-waveshare-nano-rig`.
    - Confirm `.pio/build/ex3-waveshare-nano-rig/config/sdkconfig.h` defines **both** `#define CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `#define CONFIG_LWIP_MAX_SOCKETS 16`.
  - **Regenerated portal assets check:**
    - Confirm `ls include/portal_assets/` contains **only** `.hpp` files (zero `.h` shims, zero `diagnostics-events_html.hpp`), including `session_js.hpp`, `upload_settings_js.hpp`, `intervals_settings_js.hpp`, and `wahoo_settings_js.hpp`.
- [ ] **Verify & stamp receipt:**
  - Confirm `git status --short` shows only `test/test_native/` changes (and no accidental untracked files).
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`pa wo verify WO-25.3`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-25.3`) once native tests (`>= 280`), all 3 clean ESP32-S3 builds, `pio_size_report`, `sdkconfig.h` assertions, and `include/portal_assets/` `.hpp`-only checks pass.
- Record measured RAM/Flash sizes and symbol/config verification outputs in `## Completion Report`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
