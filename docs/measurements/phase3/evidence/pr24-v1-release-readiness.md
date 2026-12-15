# PR-24 `v1.0.0` Release Readiness & Hardware E2E Verification Report (`ex3-waveshare-nano`)

- **Date:** `2026-12-15`
- **Work Order:** `WO-24.3` (`PR-24` — `v1.0.0` Release Readiness & Framework `v1.0.1-beta.11` Integration)
- **Device Under Test:** Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, 16 MB Flash, 8 MB OPI PSRAM, dual 6 MiB OTA slots `app0`/`app1`, headless installed bike unit)
- **Framework Submodule Pin:** `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`), closing `#344`, `#238`, `#345`, `#346`, and `#353`
- **Firmware Tags Tested:** `0.3.0-beta.4` (`app1`, `v1.0.1-beta.10`) → `0.3.0-beta.5` (`app0`, `v1.0.1-beta.11`, `WO-24.5` `186455eb`, `firmware.bin` `1,919,424 B`, SHA-256 `081fa6a8b2208ae70660ed59aeaa57b9ed4402f9af9efe581f709aed6644d38c`)
- **Network Interface:** `<REDACTED_SSID>` Wi-Fi STA (`<REDACTED_IP>`, `<REDACTED_MAC>`), mDNS `http://echenon.local`
- **Verification Methodology:** Because the `ex3-waveshare-nano` unit is installed on the bike (no UART serial stream attached), hardware verification ran end-to-end via Wi-Fi HTTP/REST/WebSocket/MCP endpoints, signed Push-OTA (`BootMode::OtaMaintenance`), Chromium visual inspection, macOS `bleak` BLE scanner/GATT client (`BleakClient`), and UniFi AP client isolation.
- **Native Verification Floor (`pio test -e native --verbose`):** `280 / 280` passing (including `test/test_native/test_release_readiness.cpp` `+4` tests for `PreconditionRole::Operational` vs `Both`/`Startup` and header/branding contracts).

---

## 1. Executive Summary & Sign-Off Matrix

All five `cblabs-org/esp32-app-foundation@v1.0.1-beta.11` upstream fixes (`#353`, `#346`, `#344`, `#345`, `#238`) and portal/`/ride` branding updates **PASSED** end-to-end on the installed `ex3-waveshare-nano` unit running `0.3.0-beta.5` (`app0`).

| Area / Issue | Verification Scope | Key Observed Result | Verdict |
| :--- | :--- | :--- | :---: |
| **Native Regression Floor** | `pio test -e native --verbose` | `280 / 280` passing (`+4` in `test_release_readiness.cpp`) | PASS |
| **3-Target Build & Memory** | `WO-24.1` → `WO-24.2` → `WO-24.5` (`-nano`, `-diag`, `-rig`) | `WO-24.2` deduplication saved `19,668 B` Flash; `WO-24.5` `CONFIG_LWIP_MAX_SOCKETS 16` across all 3 targets | PASS |
| **Signed Push-OTA** | `BootMode::OtaMaintenance` (`0.3.0-beta.4` `app1` → `0.3.0-beta.5` `app0`) | `prepareUpload` `HTTP 202` (`dram=168,951 B`), RSA-2048 signed upload `HTTP 200` in `27.98 s`, `app0` active (`uptime=29 s`, BLE `Active`) | PASS |
| **`#353` Socket Hardening & LRU** | `5 HTTP + 1 WS` (`6/6`) steady & sequential burst (`verify_353_lru.py`) | All `5` keep-alive + `3` burst REST requests `HTTP 200` (`0.102–0.174 s`); `/ws/echenon/live` survived eviction (`touchClientsLru()`) | PASS |
| **`#346` Portal & `/ride` Branding** | `GET /api/app`, `7` gzip assets, Chromium visual check (`0.3.0-beta.4`) | Concept A icon on `/` (light/dark) & `/ride` `<header>`, `Content-Encoding: gzip`, deterministic `ETag`, `0` `404`s | PASS |
| **`#344` OTA Check Stack Safety** | `POST /api/ota/check` + MCP `ota_check_now` (`readOnly` toggle/restore) | Both `HTTP 200` (`isError: false`, `version: "0.3.0-beta.5"`), monotonic `uptime` (`162 s → 167 s`), zero panic, `readOnly: true` restored | PASS |
| **`#345` Offline-Capable BLE** | Runtime router outage (`233.9 s`) + cold offline boot via UniFi AP block | `15/15` (`t=7.1–233.9 s`) & `3/3` (`t=7.1–51.8 s`) `bleak` scans + `BleakClient` GATT (`0x1826`/`0x180D`, `2AD2`, `2A37`, `2ACC`) active offline; clean STA recovery | PASS |
| **`#238` Health, DRAM & Telemetry** | `/api/system`, `/api/ble/status`, `/api/echenon/events`, MCP `system_info` | Steady DRAM `70,491–73,887 B` (`> 40 KB`), `heap_min_free` `39,828–40,828 B`, NTP `SYNCED`, `0` WDT/panics/dropped BLE events | PASS |

---

## 2. 3-Target ESP32-S3 Clean Build & Memory Progression (`WO-24.1` → `WO-24.2` → `WO-24.5`)

Clean PlatformIO builds across all three ESP32-S3 targets (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) tracked RAM, Flash, and symbol counts across the PR-24 integration steps:

| Stage | Commit / Pin | `ex3-waveshare-nano` RAM / Flash / Symbols | `-diag` RAM / Flash | `-rig` RAM / Flash | Key Verification Notes |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Baseline (`WO-23.7`)** | `fb548c85` (`v1.0.1-beta.9`) | `67,248 B` / `1,908,519 B` / `13,689` | — | — | Pre-PR-24 baseline |
| **`WO-24.1`** | `3cf2631485` (`v1.0.1-beta.10`) | `67,328 B` (`+80 B`) / `1,936,323 B` (`+27,804 B`) / `13,737` (`+48`) | `67,632 B` / `1,952,195 B` | `67,416 B` / `1,940,555 B` | Pre-dedup (`#344`, `#345`, `#346`, `#238`) |
| **`WO-24.2`** | `8a8dbca6` | `67,328 B` (`0 B`) / `1,916,655 B` (`-19,668 B`) / `13,721` (`-16`) | `67,632 B` / `1,933,779 B` | `67,404 B` / `1,919,883 B` | Portal icon deduplication; ELF `.o` verified |
| **`WO-24.5`** | `186455eb` (`v1.0.1-beta.11` `d003d8d814`) | `67,704 B` (`+376 B`) / `1,919,027 B` (`+2,372 B`) / `13,729` (`+8`) | `68,000 B` / `1,936,039 B` | `67,784 B` / `1,924,559 B` | `#353` socket hardening; `CONFIG_LWIP_MAX_SOCKETS 16` |

- **ELF `.o` Symbol Verification (`WO-24.2` via `xtensa-esp32s3-elf-nm`):** Confirmed `WebServer.cpp.o` owns `favicon_svg_gz`, `favicon_ico_gz`, `icon_192_png_gz`, `icon_512_png_gz`, and `WebServerManager::resolveBrandIcon`, while `SessionOverlay.cpp.o` retains only `manifest_json_gz`.
- **`WO-24.5` Build Artifact & `sdkconfig.h` Check:** `ex3-waveshare-nano` `firmware.bin` size is `1,919,424 B` (SHA-256 `081fa6a8b2208ae70660ed59aeaa57b9ed4402f9af9efe581f709aed6644d38c`). All three generated `sdkconfig.h` files (`ex3-waveshare-nano`, `-diag`, `-rig`) confirmed `#define CONFIG_LWIP_MAX_SOCKETS 16`.

---

## 3. Signed Push-OTA Deployments (`BootMode::OtaMaintenance`)

### 3.1 Transition 1: `0.3.0-beta.3` (`app0`) → `0.3.0-beta.4` (`app1`) on `v1.0.1-beta.10`

- Initial Push-OTA transition onto `app1` (`v1.0.1-beta.10`) exposed an upstream HTTP socket deadlock (`4/4` sockets held open permanently when `lru_purge_enable = false`).
- Filed upstream as [`cblabs-org/esp32-app-foundation#353`](https://github.com/cblabs-org/esp32-app-foundation/issues/353) and resolved in `v1.0.1-beta.11`.
- Visual Chromium verification on `0.3.0-beta.4` confirmed the Concept A Telemetry Dial icon rendered cleanly beside `"Echenon"` on `/` (both dark and light themes, zero console or network `404`s, `<head>` linking `/favicon.ico`, `/favicon.svg`, `/icon-192.png`) and inside `/ride` `<header>`.

### 3.2 Transition 2: `0.3.0-beta.4` (`app1`) → `0.3.0-beta.5` (`app0`) on `v1.0.1-beta.11` (`WO-24.5`)

1. **Pre-OTA Baseline (`0.3.0-beta.4`, `app1`):**
   - `uptime`: `15533 s`
   - `heap_free`: `74267 B` (`dram_free_bytes`: `72903 B`, `heap_min_free`: `39900 B`)
   - `psram_free`: `8248536 B`
2. **Enter `BootMode::OtaMaintenance`:**
   - `POST /api/ota {"action":"prepareUpload"}` → `HTTP 202`.
   - Status confirmed `otaMaintenanceMode: true`, `otaBootIntent: "upload"`, `dram_free_bytes: 168951 B`, `dram_max_alloc_bytes: 94208 B`, `uploadWindowRemainingSec: 99`.
3. **Signed Upload (`RSA-2048` + `.bin`):**
   - `POST /api/ota/upload` (`1,919,424 B` `.bin` + `256 B` RSA-2048 `.sig`) → `HTTP 200 OK` in `27.98 s`:
     ```json
     {"status":"ok","msg":"Firmware verified and flashed — rebooting"}
     ```
4. **Post-Reboot Verification (`0.3.0-beta.5`, `app0`, `uptime=29 s`):**
   - `build_serial`: `"Dec 15 2026 23:16:59"`
   - `otaMaintenanceMode`: `false`
   - `heap_free`: `73,887 B`, `heap_min_free`: `40,828 B`, `heap_max_alloc`: `31,744 B`, `psram_free`: `8,248,616 B`
   - BLE: `state: "Active"`, `isAdvertising: true`, `hasFault: false`, `droppedEvents: 0`, `hr_client`: `Fast`

---

## 4. `#353` Socket Hardening & LRU Eviction (`0.3.0-beta.5`)

### 4.1 Boundary Behavior Observations

- An un-primed raw WebSocket client completed `HTTP 101` but timed out receiving frames until sending an initial `"ping"` frame (matching `web/ride.js:25`).
- Opening `6` concurrent HTTP keep-alive sockets in `< 0.6 s` against the `6`-socket cap (`BOARD_HTTP_MAX_OPEN_SOCKETS 6`: `6 HTTP + 1 WS = 7` inside the `1000 ms` `touchClientsLru()` cooldown) evicted the WS socket while still serving all HTTP requests cleanly (`0.10 s`, no deadlock).

### 4.2 Realistic `6/6` Steady & Burst Test (`verify_353_lru.py`)

1. Connected WebSocket client to `/ws/echenon/live` (`HTTP 101`, sent `"ping"`, received `5` frames in `2.43 s`).
2. Opened `5` concurrent HTTP/1.1 keep-alive connections (`5 HTTP + 1 WS = 6/6`, all `200 OK`).
3. Held all `5` keep-alive connections open for `2.06 s` while receiving `5` WS push frames (`LiveFeed::touchClientsLru()` refreshed WS LRU recency).
4. Fired `3` sequential burst requests while holding all `5` keep-alive connections open:

| Endpoint | HTTP Status | Latency | Payload Size |
| :--- | :---: | :---: | :---: |
| `GET /api/system` | `200 OK` | `0.174 s` | `678 B` |
| `GET /api/app` | `200 OK` | `0.102 s` | `164 B` |
| `GET /api/ble/status` | `200 OK` | `0.102 s` | `1032 B` |

5. **Post-Burst WS Survival:** `/ws/echenon/live` survived LRU eviction with `3` additional frames received in `1.13 s` post-burst. **PASS**.

---

## 5. `#346` Portal & `/ride` Branding (`0.3.0-beta.5` + Chromium Check)

- **`GET /api/app` (`0.3.0-beta.5`):**
  ```json
  {"name":"Echenon","version":"0.3.0-beta.5","brand_icon":"/favicon.svg","favicon_svg":"/favicon.svg","favicon_ico":"/favicon.ico","apple_touch_icon":"/icon-192.png"}
  ```
  *(No `manifest` key present.)*
- **Sequential `GET` Asset Verification (all `200 OK`, `Content-Encoding: gzip`, `Cache-Control: no-cache`, zero `404`s):**

| Path | `Content-Type` | Gzipped Size | `ETag` | Notes |
| :--- | :--- | :---: | :--- | :--- |
| `/` | `text/html` | `3433 B` | `"d69-8630fd3c"` | Concept A portal icon in `.top-bar` (`<head>` links `/favicon.ico`, `/favicon.svg`, `/icon-192.png`) |
| `/favicon.svg` | `image/svg+xml` | `301 B` | `"12d-0ebe8ca0"` | Auto-served from `WebServer.cpp.o` |
| `/favicon.ico` | `image/x-icon` | `2115 B` | `"843-a2dd0b4c"` | Auto-served from `WebServer.cpp.o` |
| `/icon-192.png` | `image/png` | `6335 B` | `"18bf-4dd6d8bf"` | Auto-served from `WebServer.cpp.o` |
| `/icon-512.png` | `image/png` | `9228 B` | `"240c-9118b55c"` | Auto-served from `WebServer.cpp.o` |
| `/manifest.json` | `application/manifest+json` | `192 B` | `"c0-01064316"` | Retained in `SessionOverlay.cpp.o` for `/ride` |
| `/ride` | `text/html` | `2842 B` | `"b1a-2beb7bb6"` | Contains `<div class="brand"><img src="/favicon.svg" alt="" width="24" height="24" aria-hidden="true"><h1>Echenon</h1></div>` |

- **Chromium Visual Check (`0.3.0-beta.4`):** Confirmed Concept A Telemetry Dial icon beside `"Echenon"` on `/` (dark & light themes, zero console/network `404`s) and `/ride` `<header>`.

---

## 6. `#344` OTA Check Stack Safety (`0.3.0-beta.5`)

1. **Pre-Check Baseline:** `uptime=162 s`, `heap_free=73,283 B`, `heap_min_free=39,828 B`.
2. **REST OTA Check (`POST /api/ota/check`):** `HTTP 200`:
   ```json
   {"status":"ok","update_available":false,"version":"0.3.0-beta.5","channel":"beta","security_version":0,"size":0}
   ```
3. **HTTP MCP `ota_check_now` (`16 KB` `ota_worker` offload):**
   - Temporarily toggled `POST /api/mcp/config {"readOnly":false}`.
   - Invoked `POST /api/mcp` `ota_check_now` → `HTTP 200`, `"isError":false`, `latest_version: "0.3.0-beta.5"`.
   - Immediately restored `POST /api/mcp/config {"readOnly":true}` and verified `GET /api/mcp/config` → `{"enabled":true,"readOnly":true,"hostname":"echenon"}`.
4. **Post-Check Telemetry:** `uptime=167 s` (`+5 s` monotonic, zero panic/reboot), `heap_free=73,287 B`, `heap_min_free=39,828 B`. **PASS**.

---

## 7. `#345` Offline-Capable BLE (`PreconditionRole::Operational`) on `0.3.0-beta.5`

Both offline scenarios were executed without modifying or erasing NVS Wi-Fi credentials by temporarily blocking `<REDACTED_MAC>` on the UniFi AP and verifying BLE advertisements + active GATT characteristics via macOS `bleak`.

### 7.1 Scenario 1 — Runtime Router Outage (`233.9 s`, past `~200 s` `WIFI_STATION` suppression)

1. **Pre-Outage State:** `uptime=395 s`, `heap_free=73,287 B`, `ble.state="Active"`, `hasFault=false`, `droppedEvents=0`.
2. **AP Isolation:** Blocked `<REDACTED_MAC>` on UniFi AP; `ping` confirmed `100.0%` packet loss (`0/3`).
3. **Periodic BLE Scan + Wi-Fi Ping (`23:28:26Z`–`23:32:20Z`):** `15 / 15` periodic `bleak` scans (`t=7.1 s` to `233.9 s`, RSSI `-49` to `-81 dBm`) detected `"Echenon"` (`<REDACTED_BLE_MAC>`) advertising **FTMS (`0x1826`)** + **HR (`0x180D`)** while `ping` failed `15 / 15` checks (`wifi_replies=0`).
4. **Active GATT Verification (`BleakClient`):** Connected and read/verified characteristics at both `t=67.3 s` and `t=212.6 s` (past `~200 s` `WIFI_STATION` suppression):
   - `connected=True`
   - `FTMS (0x1826)=True`, `HR (0x180D)=True`
   - `2AD2=True` (Indoor Bike Data)
   - `2A37=True` (Heart Rate Measurement)
   - `2ACC=8244000000000000` (FTMS Feature read)
5. **AP Recovery:** Unblocked on UniFi (`blocked_clients: []`); recovered cleanly with `uptime=739 s` (`+344 s` monotonic, zero reboot), `heap_free=70,491 B`, `heap_min_free=39,828 B`, `ap_mode=false`, `ble.state="Active"`, `isAdvertising=true`, `hasFault=false`, `droppedEvents=0`. **PASS**.

### 7.2 Scenario 2 — Cold Offline Boot Without Wi-Fi STA

1. **Reboot Into AP Isolation:** Triggered `POST /api/system/restart` (`HTTP 200`, `{"status":"restarting"}`) and immediately blocked `<REDACTED_MAC>` on UniFi AP; after `8 s`, `ping` confirmed `100.0%` packet loss (`0/3`).
2. **Offline Boot BLE Advertising:** `3 / 3` `bleak` scans (`t=7.1 s`, `22.2 s`, `51.8 s`, RSSI `-60` to `-64 dBm`, `wifi_replies=0`) confirmed `"Echenon"` (`<REDACTED_BLE_MAC>`) entered `AppState::Running` immediately offline and advertised **FTMS (`0x1826`)** + **HR (`0x180D`)**.
3. **Active Offline GATT Verification (`t=22.2 s`):** `BleakClient` confirmed `connected=True`, `FTMS (0x1826)=True`, `HR (0x180D)=True`, `2AD2=True`, `2A37=True`, `2ACC=8244000000000000`.
4. **Post-Unblock STA & Portal Recovery (`blocked_clients: []`):**
   - `uptime=118 s` (`< 180 s`, confirming cold offline boot)
   - `firmware_version="0.3.0-beta.5"`, `ota_running_partition="app0"`
   - `heap_free=73,443 B`, `heap_min_free=40,384 B`, `psram_free=8,248,616 B`
   - `ble.state="Active"`, `isAdvertising=true`, `hasFault=false`, `droppedEvents=0`
   - `/api/echenon/events`: `[BOOT, RUNAWAY_ALERT]` (`0` faults / WDT)
   - `/api/mcp/config`: `{"enabled":true,"readOnly":true,"hostname":"echenon"}` **PASS**.

---

## 8. `#238` Health, DRAM Budget & Telemetry (`0.3.0-beta.5`)

- **DRAM & PSRAM Headroom:** Steady internal DRAM remained between `70,491 B` and `73,887 B` across all tests (well above the `> 40 KB` steady minimum target); minimum `heap_min_free` remained `39,828–40,828 B`; PSRAM free remained `~8,248 KB` (`8,248,616 B` post-boot/recovery); chip temperature ranged `38.8–41.8 °C`.
- **Link-Loss, Time & Fault Telemetry:** MCP `system_info` confirmed NTP `SYNCED`, `time_timezone: "Europe/London"`, `0` WDT resets / panics, and `0` dropped BLE events across Push-OTA, socket burst tests, and both offline-BLE tests.
- **Audit Endpoint Note:** `MCP get_audit_log` returned `Unknown tool: get_audit_log` because `WITH_AUDIT` is disabled on production Echenon builds; `/api/echenon/events` confirmed zero fault events.

---

## 9. Final Verdict

- **Device Post-Test State:** `ex3-waveshare-nano` running `0.3.0-beta.5` on `app0` (`BootMode::Normal`), `otaMaintenanceMode: false`, `MCP readOnly: true`, `BLE Active` + advertising (`0x1826`, `0x180D`).
- **Overall Result:** **PASS** — All `WO-24.3` hardware checks and `v1.0.1-beta.11` fixes (`#353`, `#346`, `#344`, `#345`, `#238`) verified on `ex3-waveshare-nano`.
