---
schema_version: 1
wo_id: WO-25.2
pr_id: PR-25
title: mDNS Deduplication, sdkconfig.defaults Unshadowing & LiveFeed Force-Include
  Removal
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- src/echenon/EchenonModule.cpp
- src/echenon/LiveFeed.h
- src/echenon/StravaUploader.cpp
- src/echenon/WahooUploader.cpp
- platformio.ini
- sdkconfig.defaults
forbidden_files:
- framework/**
- src/echenon/SessionOverlay.cpp
- src/echenon/LiveFeed.cpp
- src/main.cpp
- CMakeLists.txt
- .gitignore
- hardware/**
- include/**
- web/**
- test/**
- docs/**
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
spec_hash: 15fc6cb650501a2f3e6c672a456b3cc9d52947ec6db68a516bfa534cca84ffcb
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_30b28b606d9b
  commit_sha: 67a1838c979c26dfd8c89c9707e8eeea2344b7ac
  files_modified:
  - platformio.ini
  - sdkconfig.defaults
  - src/echenon/EchenonModule.cpp
  - src/echenon/LiveFeed.h
  - src/echenon/StravaUploader.cpp
  - src/echenon/WahooUploader.cpp
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:04.901 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-25.2 — mDNS Deduplication, `sdkconfig.defaults` Unshadowing & `LiveFeed` Force-Include Removal

## 1. Role & Objective

Eliminate three P0 compliance defects in parallel with `WO-25.1`:
1. Remove the duplicate mDNS responder (`<ESPmDNS.h>` and `MDNS.begin("echenon")`) from `src/echenon/EchenonModule.cpp` so `framework/modules/WifiManager` is the sole mDNS owner.
2. Chain `framework/sdkconfig.defaults` directly in `platformio.ini` and delete the redundant shadowed root `sdkconfig.defaults` (restoring upstream `CONFIG_ESP_WIFI_11KV_SUPPORT=y` mesh-roaming fix `#192` while preserving `CONFIG_LWIP_MAX_SOCKETS=16`).
3. Remove the global `build_src_flags = -include src/echenon/LiveFeed.h` hack and `#undef HEX` workaround by renaming `HEX` → `HEX_DIGITS` in `StravaUploader.cpp` and `WahooUploader.cpp`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `src/echenon/EchenonModule.cpp`, `src/echenon/LiveFeed.h`, `src/echenon/StravaUploader.cpp`, `src/echenon/WahooUploader.cpp`, `platformio.ini`, `sdkconfig.defaults` (deletion), and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-25.2`).
2. **Wave 1 Parallel Isolation:** Do **NOT** touch `src/echenon/SessionOverlay.cpp`, `web/`, or `test/test_native/` (owned by `WO-25.1` / `WO-25.3`).
3. **Preserve `platformio.ini` Pins & Flags:** Do NOT alter `platform =`, `build_flags`, `build_unflags`, `lib_deps`, `extra_scripts`, `WITH_*` defines, `board_upload.*`, or `[env:native]` settings. Only remove `build_src_flags = -include src/echenon/LiveFeed.h` (`L23-L24`) and update `SDKCONFIG_DEFAULTS` (`L58`).
4. **No `sdkconfig.ex3-waveshare-nano*` Deletion Here:** Leave local generated `sdkconfig.ex3-waveshare-nano*` and full 3-env ESP32-S3 rebuild verification to `WO-25.3` (after `WO-25.1` and `WO-25.2` both complete).
5. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_test`) — NEVER invoke raw `pio run` or `esptool` CLI commands directly. Never flash hardware.
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-25.2`.

**Forbidden:** Do NOT edit `framework/**`, `src/echenon/SessionOverlay.cpp`, `src/echenon/LiveFeed.cpp`, `src/main.cpp`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `web/**`, `test/**`, `docs/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Remove duplicate mDNS responder from `src/echenon/EchenonModule.cpp`:**
  - Confirm read-only that `src/main.cpp:137` already calls `app.getWifiManager().setDefaultHostname("echenon");`.
  - Remove `#include <WiFi.h>` (`L11`) and `#include <ESPmDNS.h>` (`L12`). (`WiFi` is only referenced on `L266` inside the deleted `s_mdnsStarted` block; verify with `grep -n 'WiFi' src/echenon/EchenonModule.cpp` returning zero hits after removal.)
  - Remove the `// Initialize mDNS responder so echenon.local resolves` `static bool s_mdnsStarted` block (`L264-L272`, including `MDNS.begin("echenon")`, `MDNS.addService("http", "tcp", 80)`, and its `ESP_LOGI`).
- [ ] **Rename `HEX` → `HEX_DIGITS` in uploader URL encoders:**
  - `src/echenon/StravaUploader.cpp`:
    - `L389`: `static constexpr const char* HEX = "0123456789ABCDEF";` → `static constexpr const char* HEX_DIGITS = "0123456789ABCDEF";`
    - `L398-L399`: update `HEX[...]` → `HEX_DIGITS[...]`.
  - `src/echenon/WahooUploader.cpp`:
    - `L401`: `static constexpr const char* HEX = "0123456789ABCDEF";` → `static constexpr const char* HEX_DIGITS = "0123456789ABCDEF";`
    - `L410-L411`: update `HEX[...]` → `HEX_DIGITS[...]`.
- [ ] **Remove `#undef HEX` workaround from `src/echenon/LiveFeed.h`:**
  - Delete lines `10–15`:
    ```cpp
    #if defined(ESP_PLATFORM) && !defined(UNIT_TEST)
    #include <Print.h>
    #ifdef HEX
    #undef HEX
    #endif
    #endif
    ```
  - Verify `grep -rn '\bHEX\b' src/` returns zero hits.
- [ ] **Update `platformio.ini`:**
  - Delete lines `23–24`:
    ```ini
    build_src_flags =
        -include src/echenon/LiveFeed.h
    ```
  - Update line `58`:
    - From: `-DSDKCONFIG_DEFAULTS="sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults"`
    - To:   `-DSDKCONFIG_DEFAULTS="framework/sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults"`
- [ ] **Delete shadowed root `sdkconfig.defaults`:**
  - Verify via `diff -u sdkconfig.defaults framework/sdkconfig.defaults` that the only functional difference is upstream `CONFIG_ESP_WIFI_11KV_SUPPORT=y` present in `framework/sdkconfig.defaults` (aside from an expanded comment on `CONFIG_LWIP_MAX_SOCKETS=16` and a trailing blank line; `CONFIG_LWIP_MAX_SOCKETS=16` is identical in both).
  - Delete root `sdkconfig.defaults`.
- [ ] **Check `src/echenon/` header dependencies (read-only sanity):**
  - Confirm `grep -rn 'LiveFeed' src/echenon/` shows no TU relied on the force-include without including `echenon/LiveFeed.h` explicitly.
- [ ] **Run native tests & stamp receipt:**
  - Run `pio_test` (`native`, verbose) via `pio-antigravity` MCP and confirm `>= 280` test cases pass (including `test_strava_uploader.cpp` and `test_wahoo_uploader.cpp`).
  - Leave `WORKORDER.md` unmodified and run `pa_wo_verify` (`pa wo verify WO-25.2`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-25.2`) once all edits, grep checks, and `pio_test` (`native`) pass.
- Note: Full clean 3-env ESP32-S3 builds (verifying zero `Print.h` `HEX` macro collisions on Xtensa, clean `sdkconfig.h` regeneration containing `CONFIG_ESP_WIFI_11KV_SUPPORT 1` and `CONFIG_LWIP_MAX_SOCKETS 16`, and zero `ESPmDNS` references) are executed in `WO-25.3` after deleting stale `sdkconfig.ex3-waveshare-nano*` files.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
