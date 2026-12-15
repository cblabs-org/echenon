---
schema_version: 1
wo_id: WO-24.3
pr_id: PR-24
title: 'Hardware Verification (ex3-waveshare-nano): Branding, Offline BLE, OTA Check
  & Link-Loss'
complexity: interactive
depends_on:
- WO-24.2
status: PENDING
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
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: ffdc4f2de4158f753aad806aabad53f895dac3fe6234cad69fed734fd1d9b681
completion: null
---

# WO-24.3 — Hardware Verification (`ex3-waveshare-nano`): Branding, Offline BLE, OTA Check & Link-Loss

## 1. Role & Objective

Verify all four `v1.0.1-beta.10` upstream fixes and portal/ride branding end-to-end on **`ex3-waveshare-nano`** (`#346` portal + `/ride` branding & `/api/app` metadata, `#345` offline-capable BLE without WiFi STA & across router outage, `#344` `POST /api/ota/check` + HTTP MCP `ota_check_now` on `16 KB` `ota_worker`, and `#238` `esp_ping` silent link-loss watchdog + DRAM/tick budget), and commit the measured hardware evidence to `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md` (plus redacted serial log if captured).

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only create/modify evidence files under `docs/measurements/phase3/evidence/` and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa_wo_verify` / `pa wo verify WO-24.3`). If hardware testing exposes a source or portal bug, escalate to PA (`status: ESCALATED_TO_PA`) rather than editing outside `allowed_files`.
2. **Hardware Power Interlock (`SW0`):** Confirm `SW0` (`VIN`) is **OFF** while USB-C is connected, and unplug USB-C before switching `SW0` to **BIKE / VIN-ON**. Never fabricate unmeasured logs or telemetry.
3. **Rule 03 Versioning Policy (`.agents/rules/03-versioning.md`):**
   - Run `python3 framework/scripts/next_version.py --fetch --channel dev`.
   - Because `v0.3.0-beta.3` exists on `origin`, `next_version.py` will suggest opening `v0.3.1-dev.1` (`--new-series`). **STOP and ask the user** to approve opening the `v0.3.1-dev.*` series before passing `--new-series --tag --push` (unless already explicitly approved in chat).
   - **NEVER** create a `v1.0.0` stable tag or run `deploy_release.py` (strictly owner-gated per `PR-24` Non-Goals).
   - Always follow `Tag -> pio_clean -> pio_build -> pio_flash`.
4. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_devices`, `pio_clean`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`, `pio_test`) — NEVER raw `pio` or `esptool` CLI commands. Compute `expectedElfSha256` and call `pio_size_report` on `ex3-waveshare-nano` before `-diag` / `-rig`.
5. **Security & Config Hygiene:** Always restore MCP `readOnly: true` immediately after testing `ota_check_now`, restore any temporary WiFi/AP test state, redact personal SSIDs/passwords/tokens/BSSIDs from committed logs, and clean up `tmp/` before `pa_wo_verify`.
6. **`pa_wo_verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa_wo_verify` / `pa wo verify WO-24.3`.

**Forbidden:** Do NOT edit `framework/**`, `src/**`, `web/**`, `test/**`, `platformio.ini`, `CMakeLists.txt`, `.gitignore`, `hardware/**`, `include/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Pre-Flash Tag, Build & Flash (`Tag -> Clean Build -> Flash`):**
  - Run `python3 framework/scripts/next_version.py --fetch --channel dev`; obtain explicit user approval before running `--new-series --tag --push` if opening `v0.3.1-dev.1`.
  - Run `pio_clean` + `pio_build` on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig`, recording `pio_size_report` (`expectedElfSha256`) for `ex3-waveshare-nano`.
  - Verify `SW0` is OFF, verify attached port via `pio_devices`, flash `ex3-waveshare-nano` via `pio_flash`, start continuous serial monitoring via `pio_serial_monitor`, and confirm `GET /api/system` reports the new `firmware_version`.
- [ ] **Verify Portal & `/ride` Branding (`#346`, closes Echenon `#2`):**
  - Inspect `framework/modules/WebServer/WebServer.cpp` (landed in `WO-24.1`) for the exact `/api/app` JSON field contract, then verify `GET /api/app` returns the expected Concept A icon metadata (`brand_icon: "/favicon.svg"`, favicon/touch fields, no `manifest`).
  - Verify `GET /favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`, and `/manifest.json` all return `HTTP 200 OK` with `Content-Encoding: gzip`, deterministic `ETag`, and `0` `404`s.
  - Verify the main portal (`http://echenon.local/` or device IP) renders the Telemetry Dial icon beside `"Echenon"` in both light and dark themes, and `/ride` renders `<img src="/favicon.svg">` cleanly aligned beside `<h1>Echenon</h1>` with `/manifest.json` intact.
- [ ] **Verify Offline-Capable BLE (`#345`):**
  - Exercise **both** offline scenarios required by `PROJECT.md` §1.2:
    1. **Cold offline boot without WiFi STA** (SoftAP / unconfigured or unreachable SSID): confirm `Application` enters `AppState::Running` immediately (`PreconditionRole::Operational`), advertises FTMS (`0x1826`) & HR (`0x180D`), and drives `HRMClient` reconnect while `_wifiCoexInhibit` protects active STA connection/scan attempts.
    2. **Simulated runtime router/AP outage:** drop STA while running and verify `Application` stays in `AppState::Running` across `WiFi Station` suppression with FTMS/HR peripheral + central uninterrupted, then restore STA and confirm clean recovery.
  - Restore normal STA connectivity after test and confirm full recovery.
- [ ] **Verify OTA Check Stack Safety (`#344`):**
  - Verify `POST /api/ota/check` executes cleanly on `16 KB` `ota_worker` (`HTTP 200`).
  - Briefly set MCP `readOnly: false`, invoke MCP `ota_check_now` over `POST /api/mcp`, confirm clean JSON-RPC result (`isError: false`, zero stack overflow/LoadProhibited), and immediately restore MCP `readOnly: true` (verify persisted `readOnly: true`).
- [ ] **Verify Silent Link-Loss Watchdog (`#238`) & Health Telemetry:**
  - Inspect serial logs for clean `esp_ping` gateway watchdog operation (and/or link-loss detection/recovery if exercised), confirm zero impact on `10 ms` loop tick budget, `0` WDT resets/panics, and healthy internal DRAM (`> 40 KB` steady free DRAM + `dram_min` logged).
- [ ] **Commit Evidence & Verify Receipt:**
  - Author `docs/measurements/phase3/evidence/pr24-v1-release-readiness.md` (and redacted `pr24-v1-serial.log` if applicable) with exact timestamps, firmware version, `/api/app`, HTTP asset table, offline BLE transcript, `ota_check_now` MCP transcript, `#238` ping/DRAM telemetry, and build size table.
  - Clean up `tmp/`, leave `WORKORDER.md` unmodified, and run `pa_wo_verify` (`pa wo verify WO-24.3`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa_wo_verify` (`pa wo verify WO-24.3`) once all hardware checks pass and evidence is authored under `docs/measurements/phase3/evidence/`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
