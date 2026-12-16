---
schema_version: 1
wo_id: WO-24.3
pr_id: PR-24
title: 'Hardware Verification (ex3-waveshare-nano): Branding, Offline BLE, OTA Check
  & Link-Loss'
complexity: interactive
depends_on:
- WO-24.5
status: COMPLETED
allowed_files:
- docs/measurements/phase3/evidence/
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
- SPEC.md
- README.md
- CONTRIBUTING.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
- key-manager
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 701a40d5694e3f00af642c8d460ba4c57d38dde30e4e0452d34fc70a7f75a03f
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_7302e2ce5884
  commit_sha: 37209a72733592bfe8d8a22519d43c1be87987fe
  files_modified:
  - docs/measurements/phase3/evidence/pr24-v1-release-readiness.md
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:00.447 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-24.3 — Hardware Verification (`ex3-waveshare-nano`): Branding, Offline BLE, OTA Check & Link-Loss

## 1. Role & Objective

Verify all five `v1.0.1-beta.11` upstream fixes and portal/ride branding end-to-end on the installed **`ex3-waveshare-nano`** board via Manual Signed Push-OTA (`v0.3.0-beta.5` via `BootMode::OtaMaintenance`): `#353` HTTP/HTTPS `lru_purge_enable` + safe socket budgets + `touchClientLru()`, `#346` portal + `/ride` branding & `/api/app` metadata, `#345` offline-capable BLE without WiFi STA & across router outage, `#344` `POST /api/ota/check` + HTTP MCP `ota_check_now` on `16 KB` `ota_worker`, and `#238` `esp_ping` silent link-loss watchdog + DRAM/tick budget. Commit the measured hardware evidence to `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only create/modify evidence files under `docs/measurements/phase3/evidence/` and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-24.3`). If hardware testing exposes a source or portal bug, escalate to PA (`status: ESCALATED_TO_PA`) rather than editing outside `allowed_files`.
2. **Installed-Board OTA Deployment:** The board is installed on the bike (`http://192.168.20.186`) running `0.3.0-beta.4`. Deploy via **Manual Signed Push-OTA (`BootMode::OtaMaintenance`)** signed locally with `private_key.pem` via `key-manager` (`echenon-ota-signing-passphrase` -> `OTA_SIGN_PASS`). Never fabricate unmeasured logs or telemetry.
3. **Rule 03 Versioning Policy (`.agents/rules/03-versioning.md`):**
   - Tag **`v0.3.0-beta.5`** in the open `0.3.0` beta series via `python3 framework/scripts/next_version.py --fetch --channel beta --tag --push` (approved by user; no `--new-series` needed).
   - **NEVER** create a `v1.0.0` stable tag or run `deploy_release.py` (strictly owner-gated per `PR-24` Non-Goals).
   - Always follow `Tag -> pio_clean -> pio_build -> Sign -> Push-OTA`.
4. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_test`) — NEVER raw `pio` or `esptool` CLI commands.
5. **Security & Config Hygiene:** Always restore MCP `readOnly: true` immediately after testing `ota_check_now`, preserve WiFi credentials (test `#345` offline BLE via temporary router/UniFi block rather than erasing board NVS), redact personal SSIDs/passwords/tokens/BSSIDs from committed logs, and clean up `tmp/` before `pa_wo_verify`.
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-24.3`.

**Forbidden:** Do NOT edit `framework/**`, `src/**`, `web/**`, `test/**`, `platformio.ini`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `tools/**`, `SPEC.md`, `README.md`, `CONTRIBUTING.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Tag `v0.3.0-beta.5`, Clean Build, Sign & Push-OTA (`BootMode::OtaMaintenance`):**
  - Run `python3 framework/scripts/next_version.py --fetch --channel beta --tag --push` (`v0.3.0-beta.5`).
  - Run `pio_clean` + `pio_build` + `pio_size_report` on `ex3-waveshare-nano` via `pio-antigravity` MCP.
  - Stage `firmware.bin` to host scratch and sign locally with `private_key.pem` via `key-manager` (`echenon-ota-signing-passphrase` -> `OTA_SIGN_PASS`).
  - Trigger `POST /api/ota {"action":"prepareUpload"}` (`HTTP 202`), wait for `otaMaintenanceMode: true`, upload `.sig` + `.bin` to `POST /api/ota/upload` (`HTTP 200`), and verify post-reboot `GET /api/system` reports `firmware_version == "0.3.0-beta.5"`, `ota_running_partition == "app0"`, and `GET /api/ble/status` reports `state: "Active"`, `isAdvertising: true`, `hasFault: false`.
- [ ] **Verify Socket Hardening & LRU Eviction (`#353`):**
  - Hold 4+ idle HTTP/1.1 keep-alive connections open (plus active `/ride` WebSocket if applicable) and confirm a 5th+ HTTP client succeeds (`HTTP 200`, zero timeout / `FIN_WAIT_2` deadlock) while `touchClientLru()` keeps `/ws/echenon/live` active.
- [ ] **Verify Portal & `/ride` Branding (`#346`, closes Echenon `#2`):**
  - Inspect `framework/modules/WebServer/WebServer.cpp` for `/api/app` JSON keys and verify `GET /api/app` returns expected Concept A metadata (`brand_icon: "/favicon.svg"`, `favicon_svg`, `favicon_ico`, `apple_touch_icon`, no `manifest`).
  - Verify `GET /favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`, `/manifest.json`, and `/ride` return `HTTP 200 OK` with `Content-Encoding: gzip`, deterministic `ETag`, `0` `404`s, and `<img src="/favicon.svg"` in `/ride`. Verify visually in browser if reachable.
- [ ] **Verify Offline-Capable BLE (`#345`):**
  - Exercise **both** offline scenarios safely without erasing WiFi credentials (using temporary router/UniFi block with user coordination):
    1. **Simulated runtime router/AP outage:** block board WiFi client on router while running, confirm BLE FTMS (`0x1826`) & HR (`0x180D`) stay active past `~200 s` `WIFI_STATION` suppression without regressing out of `AppState::Running`.
    2. **Cold offline boot without WiFi STA:** power-cycle/reboot board while blocked on router, confirm `Application` enters `AppState::Running` immediately offline and advertises FTMS (`0x1826`) & HR (`0x180D`), then unblock on router and confirm full STA + portal recovery.
- [ ] **Verify OTA Check Stack Safety (`#344`):**
  - Verify `POST /api/ota/check` executes cleanly on `16 KB` `ota_worker` (`HTTP 200`).
  - Briefly set `POST /api/mcp/config` `{"readOnly":false}`, invoke MCP `ota_check_now` over `POST /api/mcp`, confirm `HTTP 200` / clean JSON-RPC result with continuous monotonic `uptime`, and immediately restore `readOnly: true` (`GET /api/mcp/config` -> `"readOnly":true`).
- [ ] **Verify Silent Link-Loss Watchdog (`#238`) & Health Telemetry (WiFi-Only Endpoints):**
  - On the installed bike (no UART serial stream available), verify steady/min DRAM (`> 40 KB` steady free DRAM + `heap_min_free`), monotonic `uptime`, `0` WDT resets/panics, `0` BLE faults, and gateway ICMP / link-loss behavior via `/api/system`, `/api/ota {"action":"status"}`, `/api/ble/status`, `/api/echenon/events`, and MCP `system_info` + `get_audit_log`.
- [ ] **Commit Evidence & Verify Receipt:**
  - Author `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md` with exact timestamps, firmware version, `/api/app`, HTTP asset table, Push-OTA transcript, offline BLE results, `ota_check_now` MCP transcript, `#238` DRAM/uptime/ICMP telemetry, and build size table.
  - Clean up `tmp/`, leave `WORKORDER.md` unmodified, and run `pa_wo_verify` (`pa wo verify WO-24.3`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-24.3`) once all hardware checks pass and evidence is authored under `docs/measurements/phase3/evidence/`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
