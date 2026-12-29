# PR-28 `v0.3.0-beta.7` On-Device Hardening Verification Evidence

- **Date:** `2026-12-29`
- **Work Order:** `WO-28.4` (`wo4-hw-verification-and-evidence`, `PR-28`)
- **Published Release Tag:** `v0.3.0-beta.7` (`5bca7d1`, firmware tree identical to `b8a1e77`) — pre-stable open beta series (no `v1.0.0` stable cut)
- **Framework Submodule:** [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) tag **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`)
- **Key Dependencies:** `hoeken/PsychicHttp 3.1.2`, `h2zero/esp-nimble-cpp 2.6.0`, `joltwallet/littlefs 1.23.4`, `espressif/esp-dl 3.3.15`, `espressif/esp-sr 2.6.1`
- **Bench Nano (USB, Offline Setup AP):** `80:65:99:A1:8E:90`, `/dev/cu.usbmodem101`, SoftAP `'echenon'` at `192.168.4.1` (serial log `64b7bc0c-66cb-49ef-a19e-872929c258df.log`)
- **Bike-Installed Board (LAN STA `cb-iot`):** `3C:0F:02:DE:72:24`, `192.168.20.186` (overnight unattended signed HTTPS pull-OTA `0.3.0-beta.6` → `0.3.0-beta.7`)
- **Overall Verdict:** **PASS** *(bench `v0.3.0-beta.7` soak + bike overnight pull-OTA / LAN / BLE / `PsychicHttp 3.1.2` / pre-body `409` gate verified; intrusive `BootMode::OtaMaintenance` push-OTA & `ROLLBACK` checks waived by owner Option 2 to keep the live bike board reboot-free)*

> [!IMPORTANT]
> **Owner Option 2 Scope Decision (`2026-12-29`):**
> The owner selected **Option 2** to keep the live bike-installed board (`3C:0F:02:DE:72:24`, `192.168.20.186`) reboot-free and keep the bench Nano (`80:65:99:A1:8E:90`) off-LAN to avoid `echenon.local` collision. All non-intrusive checks and the live unattended `03:00` signed HTTPS pull-OTA upgrade (`app1 → app0`) were measured directly (`🟢 MEASURED`). Intrusive `BootMode::OtaMaintenance` push-OTA tests (`.bin`-first `400`, manual `.sig`-first `200`) and `ROLLBACK` (`200`/`409`) tests are explicitly waived and disclosed in Section 5 (`🟠 TRACED`).

---

## 1. Published Signed OTA Pre-Release (`🟢 MEASURED`)

| Field | Value | Grade |
|---|---|---|
| **GitHub Pre-Release** | `https://github.com/cblabs-org/echenon/releases/tag/v0.3.0-beta.7` (tag `5bca7d1`, firmware tree identical to `b8a1e77`) | `🟢 MEASURED` |
| **Manifest Publication** | `manifest.json` + `manifest.json.sig` (`256 B`) pushed to `origin/main` at `a6b7dc0` (`dev` and `beta` channels, `securityVersion: 1`) | `🟢 MEASURED` |
| **Firmware Asset** | `firmware-ex3-waveshare-nano.bin` (`1,944,320 B`, `.sig` `256 B`) | `🟢 MEASURED` |
| **Asset SHA-256** | `f295bfca20549951026468a9826e95780bcee716bb3620a655ddf346d394550e` | `🟢 MEASURED` |
| **Embedded App Descriptor** | `esp_app_desc_t.version`: `'0.3.0-beta.7'`, `project_name`: `'echenon'` | `🟢 MEASURED` |
| **Clean Build (`ex3-waveshare-nano`)** | `RAM: 67,956 B` (`20.7%`), `Flash: 1,943,915 B` (`30.9%`), duration `134.62 s` | `🟢 MEASURED` |
| **Native Unit Tests (`env:native`)** | `289 / 289` PASSED (`34` suites) | `🟢 MEASURED` |

> [!NOTE]
> **Clean Rebuild Reminder:** A clean build (`pio_clean` + `pio_build`) was used for `v0.3.0-beta.7` so `esp_app_desc_t.version` matched `'0.3.0-beta.7'` (avoiding the stale incremental `esp_app_desc_t.version` issue documented in [`pr27-hw-soak-v0.3.0-beta.6.md`](pr27-hw-soak-v0.3.0-beta.6.md)). Keep clean rebuilds mandatory for all future signed OTA and release cuts.

---

## 2. Bench Nano Verification (`80:65:99:A1:8E:90`, `/dev/cu.usbmodem101`, `🟢 MEASURED`)

- **Operating Mode:** Setup AP offline mode `'echenon'` at `192.168.4.1` (intentionally kept off-LAN by owner decision to avoid `echenon.local` collision with the bike-installed board).
- **Serial Log Artifact:** `64b7bc0c-66cb-49ef-a19e-872929c258df.log`.

### 2.1 Boot, Gate & Module Lines

| Check | Exact Serial Observation | Grade | Status |
|---|---|---|---|
| **App Descriptor & Banner** | `app_init: App version: 0.3.0-beta.7` (`Compile time: Dec 28 2026 22:38:37`), `Application: ESP32 App Foundation v0.3.0-beta.7 — Echenon — booting` | `🟢 MEASURED` | **PASS** |
| **`#380` `DataManager` Wi-Fi Gate (pause side)** | `I (1533) DataManager: Network unavailable — pausing background fetches` | `🟢 MEASURED` | **PASS** *(pause side)* |
| **`#358` CPU-0 `httpd` Pinning** | `I (1542) WebServerManager: Configured httpd task: core_id=0, task_priority=2` (`http=6, https=0, lwip=16`) | `🟢 MEASURED` | **PASS** |
| **`#362` Named Tick-Budget Warning** | `W (3580) Application: Module [WifiManager] tick budget exceeded: 43 ms (budget: 10 ms)` *(upstream note below for `Module [3]`)* | `🟢 MEASURED` | **PASS** *(with upstream note)* |
| **`esp-nimble-cpp 2.6.0` BLE Init** | MAC `80:65:99:a1:8e:92`, `HRMRepeater` (`0x180D`), `FTMSServer` (`0x1826`), `DeviceInfoService` (`0x180A`), `adv_itvl_min=80 adv_itvl_max=80`, `BLE stack active and ready` | `🟢 MEASURED` | **PASS** |
| **`OTAUpdateManager` Worker & Bless** | Worker (`stack=16384 B, free DRAM=184319 B`), blessed app (`Active -> Golden` snapshot for 12 slots) | `🟢 MEASURED` | **PASS** |
| **`#345` Offline Operational Role** | `PreconditionRole::Operational`: `State -> RUNNING` with zero Wi-Fi credentials | `🟢 MEASURED` | **PASS** |

*Upstream `#362` naming note:* Serial also emitted `W (2072) Application: Module [3] (0x3fca9590) tick budget exceeded: 110 ms (budget: 10 ms)` — `BLEManager` in `framework/` does not yet override `ITickable::getTickName()`. All 5 Echenon-authored tickables implement `getTickName()` (`WO-28.2`).

### 2.2 60-Second Stability Soak (`64b7bc0c-66cb-49ef-a19e-872929c258df.log`)

Raw log captures:

```text
I (30844) Application: ♥ uptime=30s  free_heap=8329079B  dram=78895B  dram_min=46848B
I (60846) Application: ♥ uptime=60s  free_heap=8329079B  dram=78895B  dram_min=46556B
I (61552) DataManager: Worker stack high water mark: 10700 B free (of 12288)
```

| Metric | 30 s Sample | 60 s Sample | Floor / Target | Status |
|---|---:|---:|---|---|
| **Total Free Heap** | `8,329,079 B` | `8,329,079 B` | Flat (`0 B` drift) | **PASS** |
| **Free Internal DRAM** | `78,895 B` | `78,895 B` | Stable steady state | **PASS** |
| **DRAM Low-Water (`dram_min`)** | `46,848 B` | `46,556 B` | `>= 15 KB` floor (`3.1×` margin) | **PASS** |
| **`DataManager` Worker Stack HWM** | — | `10,700 B` free / `12,288 B` (`87.1%` free) | Positive headroom | **PASS** |
| **Fault Counters** | `0` crashes, `0` Guru Meditation panics, `0` WDT resets, `0` BLE queue drops | `0` crashes, `0` Guru Meditation panics, `0` WDT resets, `0` BLE queue drops | `0` | **PASS** |

---

## 3. Bike-Installed Board Verification (`3C:0F:02:DE:72:24`, `192.168.20.186`, `2026-12-29`, `🟢 MEASURED`)

- **Network:** LAN STA `cb-iot` at `192.168.20.186` *(cross-VLAN/subnet note: `dns-sd -t 2 -G v4 echenon.local` from this Mac returned no reply due to `cb-iot` subnet isolation)*.

### 3.1 Overnight Unattended `03:00` Signed HTTPS Pull-OTA

- Upgraded cleanly unattended from **`0.3.0-beta.6` (`app1`, pre-upgrade uptime `706,250 s`)** → **`0.3.0-beta.7` (`app0`)**.
- `build_serial`: `"Dec 28 2026 22:38:29"`.
- Boot event epoch: `1798513248` (`2026-12-29T03:00:48Z`).
- Sustained post-upgrade uptime observed: **`7.75 h+`** (`uptime: 27,894 → 28,673 s`) with zero reboots or faults.

### 3.2 Memory & Radio Telemetry (`GET /api/system`)

| Field | Measured Value | Notes / Floor | Grade |
|---|---|---|---|
| `status` | `"ok"` | Healthy | `🟢 MEASURED` |
| `heap_free` | `71,907 → 71,791 B` | Steady across soak & HTTP burst probes | `🟢 MEASURED` |
| `heap_min_free` | `39,828 B` | `2.66×` the `15 KB` floor (remained flat during bursts & 409 check) | `🟢 MEASURED` |
| `heap_max_alloc` | `31,744 B` | Healthy contiguous DRAM block | `🟢 MEASURED` |
| `psram_free` | `8,248,656 → 8,248,108 / 8,388,608 B` | Healthy PSRAM headroom | `🟢 MEASURED` |
| `wifi_rssi` | `-54 dBm` | Strong STA link | `🟢 MEASURED` |
| `chip_temp` | `39.8 °C` | Nominal | `🟢 MEASURED` |
| `storage_used` | `69,632 / 2,883,584 B` | LittleFS nominal | `🟢 MEASURED` |

### 3.3 `esp-nimble-cpp 2.6.0` BLE Status (`GET /api/ble/status`)

| Field | Measured Value | Grade | Status |
|---|---|---|---|
| `state` / `isAdvertising` | `"Active"` / `true` | `🟢 MEASURED` | **PASS** |
| `hasFault` / `faults` | `false` / `[]` | `🟢 MEASURED` | **PASS** |
| `droppedEvents` / `scanInhibitCount` | `0` / `0` | `🟢 MEASURED` | **PASS** |
| `bleAddress` | `"3C:0F:02:DE:72:26"` | `🟢 MEASURED` | **PASS** |
| `primaryAdvHex` | `"02010605030d1826180319850406162618012000"` (`0x180D` + `0x1826` + `0x0485`) | `🟢 MEASURED` | **PASS** |
| `scanResponseHex` | `"0d09456368656e6f6e2d37323236"` (`Echenon-7226`) | `🟢 MEASURED` | **PASS** |
| Active Connection | `1` active connection (`handle: 1`, `48.75 ms` interval) | `🟢 MEASURED` | **PASS** |
| Stored HRM Client | `hr_client` stored `EBEAT-0014941` (`Slow` reconnect) | `🟢 MEASURED` | **PASS** |

### 3.4 `PsychicHttp 3.1.2` + CPU-0 `httpd` (`#358`) & Portal Credits

- **`HTTP 200` on all 9 routes:** `/`, `/ride`, `/credits.js`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/session.js`, `/upload_settings.js` (`🟢 MEASURED`).
- **`/api/app`:** `name: "Echenon"`, `version: "0.3.0-beta.7"` (`🟢 MEASURED`).
- **`/credits.js` updated license verification:** confirmed `espressif/button` (`Apache-2.0`), `joltwallet/littlefs` (`BSD-3-Clause`), `PsychicHttp` (`MIT`), zero `JsonStreamingParser` (`🟢 MEASURED`).
- **WebSocket + concurrent HTTP burst resilience:** `/ws/echenon/live` (`HTTP/1.1 101 Switching Protocols`) remained connected without EOF across:
  - `5x` concurrent `GET /api/system`: `5/5` `HTTP 200` (`135.0–357.1 ms`).
  - `6x` concurrent `GET /api/system`: `6/6` `HTTP 200` (`225.3–1140.6 ms`, flat `heap_min_free: 39,828 B`).

### 3.5 Normal-Boot Pre-Body `HTTP 409` (`#359` / `NormalBootUploadRejectHandler`, Zero Reboot)

- **Request:**
  ```bash
  curl -i -X POST -F "firmware=probe;filename=probe.bin" http://192.168.20.186/api/ota/upload
  ```
- **Response (`🟢 MEASURED`):**
  - Status: **`HTTP/1.1 409 Conflict`**
  - Headers: `Cache-Control: no-store`, `Connection: close`, `Content-Length: 109`
  - Body: `{"status":"error","code":"ota_boot_required","msg":"Call POST /api/ota {\"action\":\"prepareUpload\"} first"}`
- **Post-check (`🟢 MEASURED`):** `uptime: 28,673 s` (monotonic, zero reboot), `heap_min_free: 39,828 B`, `/api/ota` `status: "ready"`, `otaMaintenanceMode: false`.
- **Tooling note:** Testing with `@/dev/null` causes `curl` to send `Transfer-Encoding: chunked`, which ESP-IDF `esp_http_server` rejects with `501 Method Not Implemented` before `PsychicHttp` sees the request. Always pass a regular file or literal multipart field so `Content-Length` is sent.

---

## 4. Check-by-Check Summary Table

| `WO-28.4` Check | Target / Method | Result | Evidence Grade |
|---|---|---|---|
| Beta tag, clean build & signed publish (`v0.3.0-beta.7`) | `5bca7d1` / `a6b7dc0` / `esp_app_desc_t.version: '0.3.0-beta.7'` | **PASS** | `🟢 MEASURED` |
| Native unit tests (`env:native`) | `289 / 289` (`34` suites) | **PASS** | `🟢 MEASURED` |
| Check 1 — `esp-nimble-cpp 2.6.0` BLE | Bench init + bike `/api/ble/status` (`0x180D`, `0x1826`, `0x0485`, `handle: 1`) | **PASS** | `🟢 MEASURED` |
| Check 2 — `PsychicHttp 3.1.2` + CPU-0 `httpd` (`#358`) | Bench `core_id=0, task_priority=2`; bike 9/9 `HTTP 200`, updated `/credits.js`, `5x`/`6x` concurrent `/api/system` + `/ws/echenon/live` | **PASS** | `🟢 MEASURED` |
| `#362` Named `ITickable::getTickName()` logs | `Module [WifiManager] tick budget exceeded: 43 ms (budget: 10 ms)` *(upstream `BLEManager` `Module [3]` note)* | **PASS** *(upstream note)* | `🟢 MEASURED` |
| Check 3a — Normal-boot pre-body `HTTP 409` (`#359`) | `409 Conflict` `ota_boot_required`, zero reboot (`uptime: 28,673 s`) | **PASS** | `🟢 MEASURED` |
| Check 3b — Unattended `03:00` signed HTTPS pull-OTA | `0.3.0-beta.6` (`app1`, `706,250 s`) → `0.3.0-beta.7` (`app0`, `7.75 h+`) | **PASS** | `🟢 MEASURED` |
| Check 3c — Intrusive `OtaMaintenance` push-OTA & `ROLLBACK` | `.bin`-first `400`, manual `.sig`-first `200`, `ROLLBACK` `200`/`409` | **WAIVED (Option 2)** | `🟠 TRACED` |
| Check 4a — `#380` `DataManager` pause log | `Network unavailable — pausing background fetches` (bench `64b7bc0c`) | **PASS** | `🟢 MEASURED` |
| Check 4b — `#380` `DataManager` resume log | `Network ready — resuming background fetches` | **NOT SERIAL-CAPTURED (Option 2)** | `🟠 TRACED` |

---

## 5. Honest Owner-Scoped Waivers & Disclosures (Option 2, `2026-12-29`)

| Item | Disposition | Evidence Grade | Rationale & Source Verification |
|---|---|---|---|
| **Intrusive `BootMode::OtaMaintenance` push-OTA (`.bin`-first `400`, manual `.sig`-first `200`)** | **Waived (Owner Option 2)** | `🟠 TRACED` | Owner opted to keep the live bike board (`192.168.20.186`) reboot-free; code paths source-verified in `framework @ v1.1.0-beta.1` (`#359`–`#360`, `#370`). Full unattended `03:00` signed HTTPS pull-OTA (`app1 → app0`) succeeded live overnight. |
| **Intrusive `ROLLBACK` (`200` / `409`) tests** | **Waived (Owner Option 2)** | `🟠 TRACED` | Avoids rebooting the live bike board; predecessor-verified rollback (`"ota_rollback"` NVS, `esp_image_verify`, `confirm: "ROLLBACK"`) source-verified in `framework @ v1.1.0-beta.1` (`#355`–`#357`). |
| **`#380` `DataManager` resume log (`"Network ready — resuming background fetches"`)** | **Not directly serial-captured** | `🟠 TRACED` | Bench Nano stayed off-LAN by owner decision to avoid `echenon.local` collision (`"Network unavailable — pausing background fetches"` was captured live at `I (1533)` on `64b7bc0c`). Resume path verified in `framework/modules/DataManager/DataManager.cpp` + `Application.cpp:328`; bike board ran `7.75 h+` on LAN with zero `LWIP_ASSERT` faults. |
| **`echenon.local` mDNS probe from Mac** | **Cross-VLAN / subnet isolation** | `🟢 MEASURED` | `dns-sd -t 2 -G v4 echenon.local` returned no reply due to `cb-iot` subnet isolation on `192.168.20.186`. Direct LAN IP checks succeeded cleanly. |
| **Upstream `BLEManager` `getTickName()`** | **Upstream follow-up (non-blocking)** | `🟢 MEASURED` | Bench serial emitted `W (2072) Application: Module [3] (0x3fca9590) tick budget exceeded: 110 ms (budget: 10 ms)` because `framework/` `BLEManager` does not yet override `ITickable::getTickName()`. |
