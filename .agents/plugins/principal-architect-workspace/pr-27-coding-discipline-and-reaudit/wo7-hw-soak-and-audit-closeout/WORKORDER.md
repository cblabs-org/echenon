---
schema_version: 1
wo_id: WO-27.7
pr_id: PR-27
title: Record v0.3.0-beta.6 bench Nano 60s soak evidence and close Audit Round 1 docs
  notes
complexity: standard
depends_on:
- WO-27.5
status: COMPLETED
allowed_files:
- docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md
- docs/release-audit-v1.0.0.md
- SPEC.md
forbidden_files:
- lib/**
- src/**
- test/**
- tools/**
- web/**
- hardware/**
- framework/**
- platformio.ini
- CMakeLists.txt
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: a5e1d88f890214789086b26ea3e868609ed5c4f14867351bc992398f136e2a8d
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_87af992bce37
  commit_sha: e56addf41de8cad56932fd99c2618e9a1d784686
  files_modified:
  - SPEC.md
  - docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md
  - docs/release-audit-v1.0.0.md
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.849 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.7 — Record `v0.3.0-beta.6` Bench Nano 60 s Soak Evidence & Close Audit Round 1 Docs Notes

## 1. Role & Objective

Record the live `v0.3.0-beta.6` bench Waveshare ESP32-S3-Nano (`/dev/cu.usbmodem1101`, USB serial `80:65:99:A1:8E:90`, BLE MAC `80:65:99:A1:8E:92`) full firmware + LittleFS flash and 60-second stability soak evidence in `docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`, update `docs/release-audit-v1.0.0.md` to reflect the verified `v0.3.0-beta.6` bench evidence (while keeping the bike-installed `3C:0F:02:DE:72:24` OTA/LAN soak honestly noted as separate), and resolve Audit Round 1 `NON-BLOCKING-1` and `NON-BLOCKING-2` (`docs/release-audit-v1.0.0.md:58,68` and stale `EchenonModule` references in `SPEC.md`).

**Docs-only invariant:** Zero edits to `lib/`, `src/`, `test/`, `tools/`, `web/`, `hardware/`, `framework/`, `platformio.ini`, or `CMakeLists.txt` — the firmware remains bit-for-bit identical to tagged `v0.3.0-beta.6` (`70fd884`).

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** `docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`, `docs/release-audit-v1.0.0.md`, `SPEC.md`, and Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-27.7`.
2. **Honesty Rule:** Clearly distinguish the **bench test Nano (`80:65:99:A1:8E:90`, Setup AP offline mode, 60 s soak)** from the **bike-installed Nano (`3C:0F:02:DE:72:24`, LAN `192.168.20.186`, still running `0.3.0-beta.5` until owner runs OTA or USB flash)**. Also explicitly note that the incremental `pio_build` updated `Application` banner to `v0.3.0-beta.6` (`[inject_version] Detected git tag: v0.3.0-beta.6`) while `esp_app_desc_t.version` stayed `0.3.0-beta.5` (a clean build is required before cutting signed OTA binaries so Gate 3 `esp_app_desc_t.version` matches the tag!).
3. **Leave `WORKORDER.md` unmodified** before running `~/.local/bin/pa wo verify WO-27.7`.

## 3. Line-Item Instructions

- [ ] **Create `docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`** containing these exact verified measurements:
  - **Tag & Commit:** `v0.3.0-beta.6` (`70fd884`, identical C++ code to `80d7826`).
  - **Build:** `ex3-waveshare-nano` (`RAM: 67,924 B`, `Flash: 1,934,755 B`, `build-2026-12-20T15-24-27-987Z-00df96fd.log`, `[inject_version] Detected git tag: v0.3.0-beta.6`).
  - **Device:** Bench Waveshare ESP32-S3-Nano at `/dev/cu.usbmodem1101` (`VID:PID 303A:1001`, USB serial `80:65:99:A1:8E:90`, BLE MAC `80:65:99:A1:8E:92`, SoftAP MAC `80:65:99:A1:8E:91`, Winbond flash, 8 MB AP Octal PSRAM @ 80 MHz, chip rev `v0.2`).
  - **Flash:**
    - Firmware upload (`upload-2026-12-20T15-26-32-464Z-74e68284.log`, 25 s, boot capture `ee8fbd4f-a31e-4f26-b678-6e5ef19dd1be.log`): succeeded; `OTAUpdateManager` blessed app (`Security version updated: 0 -> 1`, `Active -> Golden` snapshot for 12 slots).
    - LittleFS upload (`upload-2026-12-20T15-27-29-531Z-190ef190.log`, 39 s, soak session `7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`): succeeded; `LittleFS (storage)` and `LittleFS (config)` mounted cleanly; `ConfigManifest` initialized 12 slots cleanly.
  - **Boot Verification:**
    - `Application: ESP32 App Foundation v0.3.0-beta.6 — Echenon — booting`
    - `ConfigManager: beginAll() — loading config for 12 module(s)` (`echenon`, `mcp`, `ble`, `echenon_strava`, `echenon_intervals`, `echenon_wahoo`, `echenon_session`, `echenon_upload`, `time`, `ota`, `wifi`, `auth`)
    - `PreconditionRole::Operational` entered `State → RUNNING` offline with zero WiFi credentials (`#345` confirmed!)
    - `Application: Heap report — free: 8587503 B  min-free: 8546604 B  dram_free: 201595 B  dram_max_block: 118784 B  psram_free: 8385928 B`
    - `CalibrationModule: Registered MCP tools: echenon_get_telemetry, echenon_calibration, echenon_recalibration, echenon_upload_power_table, echenon_set_ftms_smoothing` (`MCPServer: MCP Server started with 30 tools (8 built-in)`)
    - `BLEManager` active: `HRMRepeater` (`0x180D`), `FTMSServer` (`0x1826`), `DeviceInfoService` (`0x180A`), advertising (`adv_itvl_min=80 adv_itvl_max=80`, 50 ms)
    - `WifiManager`: `No credentials found. Falling back to AP mode.` → Setup AP `'echenon'` online at `192.168.4.1`; `WebServerManager: HTTP server started on port 80` (`http=6, https=0, lwip=16`, 15 contributors)
    - `OTAUpdateManager: Creating OTA worker task (stack=16384 B, free DRAM=184831 B)`
  - **60-Second Stability Soak Telemetry (`7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`):**
    - `I (30842) Application: ♥ uptime=30s  free_heap=8329571B  dram=79387B  dram_min=47048B`
    - `I (60843) Application: ♥ uptime=60s  free_heap=8329571B  dram=79387B  dram_min=46740B`
    - `I (61754) DataManager: Worker stack high water mark: 10604 B free (of 12288)` (`86.3%` free)
    - **0** crashes, **0** Guru Meditation panics, **0** WDT resets, **0** BLE queue drops, **0** heap drift between 30 s and 60 s (`free_heap` flat at `8,329,571 B`, `dram` flat at `79,387 B`, `dram_min` `46,740 B` = `3.1×` the `15 KB` floor).
  - **Incremental Build Gotcha Observed (Honest Note):** `app_init: App version: 0.3.0-beta.5` remained in `esp_app_desc_t.version` because `pio_build` ran incrementally without recompiling `esp_app_desc.c` after `.pio/ota_project_ver.cmake` changed from `0.3.0-beta.5` → `0.3.0-beta.6` (`Application` banner correctly showed `v0.3.0-beta.6`). Run a **clean** build (`pio_clean` + `pio_build`) before cutting signed OTA binaries for `v1.0.0` so Gate 3 `esp_app_desc_t.version` matches the release tag.
  - **Scope Distinction:** LAN HTTP/mDNS/OTA soak on the bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, `192.168.20.186`) remains separate (owner deploys `v1.0.0` / signed OTA when ready).
- [ ] **Update `docs/release-audit-v1.0.0.md`:**
  - Update Metadata table (`Target Release Tag`, `WITH_OTA Status`, `🟢 MEASURED Hardware Status`, `Overall Audit Verdict`) and **D4** & **D10** matrix rows to reference [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md) — marking **D4** `PASS` (`🟢 MEASURED`, `dram_min=46,740 B`, flat `free_heap=8,329,571 B` across 60 s soak) and **D10** `PASS` *(bench `v0.3.0-beta.6` verified; bike-installed `3C:0F:02:DE:72:24` OTA upgrade + clean-build `esp_app_desc_t.version` check noted for owner `v1.0.0` release gate)*.
  - Update overall verdict to **`PASS` (Bench `v0.3.0-beta.6` verified; clean rebuild required before owner-gated `v1.0.0` signed OTA cut)**.
  - Fix Audit Round 1 `NON-BLOCKING-1`: clarify `member_naming` manual regex count (`139 + 92 = 231` vs `222` script hits) on `L58`, and change `BikeSensorModule.cpp:239` → `BikeSensorModule.cpp:240` on `L68`.
- [ ] **Update `SPEC.md` (`NON-BLOCKING-2`):**
  - Update the stale `EchenonModule` references in `SPEC.md` Coupling Rules table (`L446, L449`), `L465`, §3.5 snippet (`L487, L502, L511`), and check other occurrences (`L691, L1397, L1517, L1533, L1577, L2131, L3047`) cleanly to match the `PR-26` layout (`BikeSensorModule`, `CalibrationModule`, `SessionManager::shouldDeferOta()`, `LiveFeed`).
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-27.7` (expects `281/281` native tests passing).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
