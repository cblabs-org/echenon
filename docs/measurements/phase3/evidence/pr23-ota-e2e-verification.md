# PR-23 Track 3 On-Device OTA E2E Verification Report (`BootMode::OtaMaintenance`)

- **Date:** 2026-12-13
- **Work Order:** `WO-23.3` (`PR-23` — Production OTA, BLE Coexistence & Track 3 E2E Verification)
- **Device Under Test:** Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, 16 MB Flash, 8 MB OPI PSRAM, dual 6 MiB OTA slots `app0` @ `0x10000` / `app1` @ `0x610000`, `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, headless — no LVGL/display)
- **Framework Submodule Pin:** `cblabs-org/esp32-app-foundation` **PR #343** (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`, Dedicated OTA Maintenance Boot `BootMode::OtaMaintenance`)
- **Firmware Tags Tested:**
  - **Version A (`app0`):** `v0.3.0-dev.60` (`0.3.0-dev.60`, ELF SHA256 `05e164351...`, RAM `67,248 B`, Flash `1,908,519 B`)
  - **Version B (`app1`):** `v0.3.0-dev.61` (`0.3.0-dev.61`, ELF SHA256 `78d887d8f...`, `1,908,928 B` signed binary, SHA-256 `df34edd8b39d8432d757de371ed579f828ecf19a110a47644345e75ed9dce15a`, GitHub Release [`v0.3.0-dev.61`](https://github.com/cblabs-org/echenon/releases/tag/v0.3.0-dev.61), `main` manifest commit `0263f9de4d03`)
- **Network Interface:** `<REDACTED_SSID>` Wi-Fi STA (`<REDACTED_IP>`), mDNS `http://echenon.local`
- **Redacted Serial Log:** [`pr23-ota-e2e-serial.log`](pr23-ota-e2e-serial.log)
- **Verification Floor:** `pio test -e native --verbose` (`276 / 276` passing)

---

## 1. Executive Summary & Sign-Off Matrix

All Track 3 on-device Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`) verification phases, active-ride deferral checks (`#226`), and dual-partition 5-minute full-workload coexistence soaks (`app0` and `app1`) **PASSED** on `ex3-waveshare-nano` running `framework` PR #343 (`fb548c85`).

One upstream framework issue was surfaced during Phase 6 MCP spot-checks: calling the mutating MCP tool `ota_check_now` over HTTP (`POST /api/mcp`) overflows the default `8,192 B` `httpd` task stack during synchronous `mbedtls_ssl_handshake`. Filed upstream as [`cblabs-org/esp32-app-foundation#344`](https://github.com/cblabs-org/esp32-app-foundation/issues/344) (not a release blocker for Echenon because Echenon ships with MCP `readOnly: true` by default and `POST /api/ota/check` executes cleanly).

| Phase / Test | Partition Transition | Key Invariants Verified | Result |
| :--- | :--- | :--- | :---: |
| **Phase 0 — Baseline** | `app0` (`dev.60`) | Normal-boot `markAppValid()` blessing, 12-slot `ConfigManifest` `Active → Golden`, `checkOnBoot=false`, BLE `Active` + `/ws/echenon/live` 2 Hz frames | ✅ PASS |
| **Test 1A — Normal-Boot Gate** | `app0` (`dev.60`) | Direct `POST /api/ota/upload` in `BootMode::Normal` rejected with `HTTP 409` (`code: "ota_boot_required"`); `Update.begin()` never called | ✅ PASS |
| **Test 1B — `UploadWindow` & Negative Cases** | `app0` (`dev.60`) | `prepareUpload` → `HTTP 202` → `BootMode::OtaMaintenance` (`+93,344 B` DRAM, `2.97x` max block, BLE disabled); missing `.sig` (`HTTP 400`) & corrupted `bad.sig` (`HTTP 403`) both fail closed, persist `OtaBootResult`, and auto-recover to Normal + BLE `Active` | ✅ PASS |
| **Test 1C — Valid Signed Push-OTA** | `app0` → `app1` (`dev.60` → `dev.61`) | `HTTP 200`, RSA-2048 PASSED, 12-slot `ConfigManifest` preserved, `app1` boots and blesses only in `BootMode::Normal`, BLE `Active` + `/ws/echenon/live` recovered | ✅ PASS |
| **Test 2 — Verified Rollback** | `app1` → `app0` (`dev.61` → `dev.60`) | Missing / `"yes"` confirm rejected (`HTTP 403`); `confirm: "ROLLBACK"` → `HTTP 200`, `preRebootForOta` executed, reverts to `app0` with BLE/Wi-Fi/12 config slots intact | ✅ PASS |
| **Test 5A — `app0` 5-Min Soak** | `app0` (`dev.60`) | `300.58 s`, `600` WS frames (`0` disconnects), `0` reboots/WDT/BLE faults, DRAM steady (`77,579 B → 77,543 B`, heartbeat `-4 B`), PSRAM `0 B` leak | ✅ PASS |
| **Test 3A/3B — Live HTTPS Pull-OTA** | `app0` → `app1` (`dev.60` → `dev.61`) | CDN `x-cache: MISS`; non-flashing `POST /api/ota/check` (`HTTP 200`); `install` → `HTTP 202` → `BootMode::OtaMaintenance` (`dram=163,519 B`, `dram_min=126,352 B` during live TLS); concurrent `install` rejected (`HTTP 409`); Gate 3 + SHA-256 + RSA-2048 PASSED; `app1` blessed in Normal boot | ✅ PASS |
| **Test 3C — `UploadWindow` 120 s Timeout** | `app1` (`dev.61`) | Idle countdown `115 s → 0 s` (`dram=172,579 B`, `dram_min=137,172 B`), `OtaBootResult` (`outcome=3`), auto-reboots to Normal with `lastError`, BLE `Active` + `/ws/echenon/live` | ✅ PASS |
| **Test 4A — Active-Ride Deferral (`#226`)** | `app1` (`dev.61`) | Live session `ACTIVE` & `PAUSED` veto `prepareUpload` (`HTTP 409`, `code: "ota_deferred"`); manual `POST /api/ota/check` bypasses deferral (`HTTP 200`); 276 native unit tests cover cadence & upload queue | ✅ PASS |
| **Test 4B / Phase 6 — Policy & MCP** | `app1` (`dev.61`) | Invalid channel `"nightly"` → `HTTP 400`; `updatesEnabled=false` aborts pipeline cleanly (restored `true`); `ota_get_status` & 5 flash-resident `echenon_*` MCP schemas (`#320`) verified; HTTP MCP `ota_check_now` filed upstream as `#344` | ⚠️ PASS w/ upstream `#344` |
| **Test 5B — `app1` 5-Min Soak** | `app1` (`dev.61`) | `300.37 s`, `599` WS frames (`0` disconnects), `0` reboots/WDT/BLE faults, DRAM steady (`77,503 B → 77,503 B`, heartbeat `0 B` delta), PSRAM `0 B` leak | ✅ PASS |

---

## 2. Upstream Evolution Note (Why PR #343 Replaced Runtime BLE Teardown)

Prior Track 3 iterations during `PR-23` surfaced three upstream defects in `cblabs-org/esp32-app-foundation` that drove the final Dedicated OTA Maintenance Boot architecture:

1. **`919eb4ce` (`WO-23.1` / `WO-23.2`):** Exposed `#336` (manual push-OTA stall-guard `millis()` underflow) and `#337` (pull-OTA 5 s TWDT panic). Resolved in `v1.0.1-beta.6` (`0cc9108e`, `WO-23.5`).
2. **`v1.0.1-beta.6` (`0cc9108e`):** Exposed `#340` (`BLEOtaMode::FullTeardown` force-deleted `_workerTask` during active `hr_client` `NimBLEClient::connect()`, deadlocking `NimBLEDevice::deinit(true)`). Addressed in pre-merge `v1.0.1-beta.7` (`d795a9aa`, PR #342, `WO-23.6`).
3. **`v1.0.1-beta.7` (`d795a9aa`):** Verified `#340` central cancel (5 ms), then exposed a `BLEStack::deinit()` `s_serverCallbacks` use-after-free during runtime teardown. Upstream replaced runtime BLE teardown (`BLEOtaMode::Pause`/`FullTeardown`) with unified **Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, PR #343 `fb548c85`, `#341`/`#340`)**, landed in `WO-23.7` and verified end-to-end below.

---

## 3. `BootMode::Normal` vs `BootMode::OtaMaintenance` Memory Comparison (`#341`)

Dedicated OTA Maintenance Boot releases BT controller ROM/BSS pre-`setup()` (`bleInUse() == false`) and skips `BLEManager`, `DataManager`, `MCPServer`, `EncoderModule`, and all consumer modules (`!app.isOtaMaintenanceBoot()`), leaving a virgin, unfragmented internal DRAM heap for TLS and flash writes:

| Metric | `BootMode::Normal` (Steady, BLE Active) | `BootMode::OtaMaintenance` (`UploadWindow` Idle) | `BootMode::OtaMaintenance` (`PullUpdate` Live TLS Stream) | Delta (`UploadWindow` vs `Normal`) |
| :--- | :---: | :---: | :---: | :---: |
| **Boot Heap Report (`dram_free`, pre-Wi-Fi/BLE)** | `202,103 B` (`197.4 KiB`) | `235,583 B` (`230.1 KiB`) | `235,603 B` (`230.1 KiB`) | **`+33,480 B` (`+32.7 KiB`)** |
| **Boot Heap Report (`dram_max_block`, pre-Wi-Fi/BLE)** | `118,784 B` (`116.0 KiB`) | `147,456 B` (`144.0 KiB`) | `147,456 B` (`144.0 KiB`) | **`+28,672 B` (`+28.0 KiB`)** |
| **Steady `dram_free_bytes` (`/api/ota status`)** | `76,783 B` (`75.0 KiB`) | `170,127 B` (`166.1 KiB`) | `161,823–167,715 B` (heartbeat `163,519 B`) | **`+93,344 B` (`+91.2 KiB`)** |
| **Steady `dram_max_alloc_bytes` (`/api/ota status`)** | `31,744 B` (`31.0 KiB`) | `94,208 B` (`92.0 KiB`) | `86,016 B` (`84.0 KiB`) | **`+62,464 B` (`2.97x`)** |
| **Minimum `heap_min_free` / `dram_min`** | `45,132 B` (`44.1 KiB`) | `137,712 B` (`134.5 KiB`) | **`126,352 B` (`123.4 KiB`)** | **`+92,580 B` (`+90.4 KiB`)** |
| **PSRAM Free (`psram_free`)** | `8,249,016 B` | `8,367,276 B` | `~8,320 KB` (`free_heap=8,483,283 B`) | **`+118,260 B` (`+115.5 KiB`)** |
| **`ota_worker` Stack HWM (of `16,384 B`)** | — | — | **`9,728 B` free** | `6,656 B` peak used |
| **BLE Subsystem** | `Active` + Advertising | `Disabled` (`GET /api/ble/status` → `404`) | `Disabled` (`bleInUse() == false`) | Zero NimBLE tasks |

> During live GitHub HTTPS TLS streaming + flash writes (`Test 3B`), minimum internal DRAM never dipped below **`126,352 B` (`123.4 KiB`)** — more than **3x** the `~40 KB` minimum previously observed under `BLEOtaMode::Pause` on `v1.0.1-beta.6`.

---

## 4. Detailed Phase Transcripts & Evidence

### 4.1 Phase 0 — Baseline Capture (`app0`, `0.3.0-dev.60`)

- **Serial Boot:** Loaded `0.3.0-dev.60` from `app0` (`0x10000`), blessed via `OTAUpdateManager: Marking firmware as valid (blessing app)` + `ConfigManifest: Snapshot: Active → Golden for 12 slot(s)`, `Auto-check: boot trigger skipped (checkOnBoot=false)`, `BLEManager: BLE stack active and ready.`
- **`GET /api/system`:**
  ```json
  {"firmware_version":"0.3.0-dev.60","ota_running_partition":"app0","heap_free":78191,"heap_max_alloc":31744,"heap_min_free":45132,"psram_free":8249016}
  ```
- **`POST /api/ota {"action":"status"}`:**
  ```json
  {"state":"idle","version":"0.3.0-dev.60","channel":"dev","boardId":"ex3-waveshare-nano","autoCheck":true,"checkOnBoot":false,"updatesEnabled":true,"checkHour":3,"dram_free_bytes":76783,"dram_max_alloc_bytes":31744,"ota_stack_bytes":16384,"progress":0,"update_available":false,"otaMaintenanceMode":false,"otaBootIntent":"none","uploadWindowRemainingSec":0}
  ```
- **`GET /api/ble/status`:** `state: "Active"`, `isAdvertising: true`, `hasFault: false`, `droppedEvents: 0`, 1 central connected, `hr_client` active reconnect loop (`Fast`, `suspended: false`).
- **`/ws/echenon/live`:** `HTTP/1.1 101 Switching Protocols`, 5 live 2 Hz frames captured (`~500 ms` interval, `ses: "IDLE"`).
- **Phase 0 Rollback Guard Note:** Skipped intentionally in Phase 0 because `app1` held a prior non-empty firmware image from pre-PR-343 testing.

### 4.2 Test 1 — Manual Signed Push-OTA via Dedicated OTA Maintenance Boot (`app0` → `app1`)

1. **Test 1A — Normal-Boot Upload Gate (`HTTP 409`):**
   - `POST /api/ota/upload` with signed `firmware-ex3-waveshare-nano.bin` + `.sig` while in `BootMode::Normal`:
     ```http
     HTTP/1.1 409 Conflict
     {"status":"error","code":"ota_boot_required","msg":"Call POST /api/ota {\"action\":\"prepareUpload\"} first"}
     ```
   - Serial: `W (205599) OTAUpdateManager: Upload rejected: POST /api/ota/upload requires OTA maintenance boot` (`Update.begin()` never called; `app0` untouched).
2. **Test 1B Part 1 — `prepareUpload` → `UploadWindow` & Missing Signature (`HTTP 400`) + `OtaBootResult` Recovery:**
   - `POST /api/ota {"action":"prepareUpload"}` → `HTTP/1.1 202 Accepted` `{"status":"rebooting_for_upload","timeoutSec":120}`.
   - Maintenance boot active on poll 3 (`otaMaintenanceMode: true`, `otaBootIntent: "upload"`, `uploadWindowRemainingSec: 114`, `dram_free_bytes: 170127`, `dram_max_alloc_bytes: 94208`, `GET /api/ble/status` → `HTTP 404`, `markAppValid()` skipped).
   - `POST /api/ota/upload` without `.sig`:
     ```http
     HTTP/1.1 400 Bad Request
     {"status":"error","msg":"Signature file required — upload both .bin and .sig"}
     ```
   - Serial: `E (37881) OTAUpdateManager: Upload: SECURITY ABORT — no signature provided` → `E (38086) OTAUpdateManager: OTA Maintenance Boot failing back to Normal (outcome=1, code=400): Signature file required`.
   - Post-recovery (`BootMode::Normal` on `app0` `0.3.0-dev.60`): `E (2153) OTAUpdateManager: Recovered OTA maintenance boot failure (outcome=1, code=400): Signature file required`; `GET /api/ota` shows `"lastError":"Signature file required"`; `POST /api/ota status` shows `"state":"error"`; BLE recovered (`state: "Active"`, `isAdvertising: true`, `hasFault: false`).
3. **Test 1B Part 2 — Corrupted Signature (`bad.sig`, 256 zero bytes, `HTTP 403`) + `OtaBootResult` Recovery:**
   - Re-entered `UploadWindow` via `prepareUpload` (`HTTP 202`), uploaded `firmware-ex3-waveshare-nano.bin` + `bad.sig`:
     ```http
     HTTP/1.1 403 Forbidden
     {"status":"error","msg":"Signature verification failed — firmware rejected"}
     ```
   - Serial: `E (29816) OTAUpdateManager: Upload: RSA-2048 verification FAILED — firmware rejected` → `E (30020) OTAUpdateManager: OTA Maintenance Boot failing back to Normal (outcome=1, code=403): Signature verification failed`.
   - Recovered cleanly to `BootMode::Normal` on `app0` (`0.3.0-dev.60`), `state: "error"`, `lastError: "Signature verification failed"`, BLE `Active` + advertising (`hasFault: false`).
4. **Test 1C — Valid Signed Upload (`app0` `0.3.0-dev.60` → `app1` `0.3.0-dev.61`):**
   - Re-entered `UploadWindow` via `prepareUpload` (`HTTP 202`), uploaded `firmware-ex3-waveshare-nano.bin` (`1,908,928 B`) + `.sig` (`256 B`):
     ```http
     HTTP/1.1 200 OK
     {"status":"ok","msg":"Firmware verified and flashed — rebooting"}
     ```
   - Serial: `Upload: RSA-2048 verification PASSED ✓` → `ConfigManifest: Snapshot: Active → Previous for 12 slot(s)` → `Loaded app from partition at offset 0x610000` (`App version: 0.3.0-dev.61`) → `Marking firmware as valid (blessing app)` + `Active → Golden for 12 slot(s)` strictly in `BootMode::Normal`.
   - Post-boot verification: `ota_running_partition: "app1"`, `firmware_version: "0.3.0-dev.61"`, `heap_free: 78143`, `psram_free: 8248880`, BLE `Active` (`hasFault: false`), `/ws/echenon/live` 3 live 2 Hz frames captured.

### 4.3 Test 2 — Verified Rollback (`app1` `0.3.0-dev.61` → `app0` `0.3.0-dev.60`)

- `POST /api/ota {"action":"rollback"}` → `HTTP/1.1 403 Forbidden` (`"Missing or invalid confirmation token"`).
- `POST /api/ota {"action":"rollback","confirm":"yes"}` → `HTTP/1.1 403 Forbidden` (remained on `app1` `0.3.0-dev.61`).
- `POST /api/ota {"action":"rollback","confirm":"ROLLBACK"}` → `HTTP/1.1 200 OK` `{"status":"ok"}`.
- Serial confirmed `OTAUpdateManager: Executing pre-reboot hook before rollback restart` → `Echenon: preRebootForOta: flushing active state before restart` → booted `app0` (`0x10000`, `0.3.0-dev.60`), `Active → Golden for 12 slot(s)`, BLE `Active` + advertising (`hasFault: false`, `droppedEvents: 0`).

### 4.4 Test 3 — Two-Step Live HTTPS Pull-OTA (`app0` → `app1`) + Concurrency `409` + 120 s `UploadWindow` Timeout Recovery

1. **CDN Manifest Confirmation:**
   - `GET https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json` returned `x-cache: MISS`, `cache-control: max-age=300`, `channels.dev.version: "v0.3.0-dev.61"`, `securityVersion: 1`, `board: "ex3-waveshare-nano"`, `size: 1908928`.
2. **Test 3A — Step 1: Non-Flashing Check (`BootMode::Normal`):**
   - `POST /api/ota/check` → `HTTP/1.1 200 OK`:
     ```json
     {"status":"ok","update_available":true,"version":"0.3.0-dev.60","available_version":"v0.3.0-dev.61","channel":"dev","security_version":1,"size":1908928,"release_notes_url":"https://github.com/cblabs-org/echenon/releases/tag/v0.3.0-dev.61"}
     ```
   - `POST /api/ota {"action":"status"}` remained `state: "idle"`, `otaMaintenanceMode: false`; device remained on `app0` (`0.3.0-dev.60`) without rebooting or touching flash.
3. **Test 3B — Step 2: Live HTTPS Install via `BootMode::OtaMaintenance` + Concurrency Guard (`HTTP 409`):**
   - `POST /api/ota {"action":"install"}` → `HTTP/1.1 202 Accepted` `{"status":"rebooting_for_ota"}`.
   - Entered `BootMode::OtaMaintenance` (`intent=pull`, `bleInUse() == false`, consumer modules skipped, `markAppValid()` skipped).
   - Mid-download poll observed `state: "downloading"`, `otaMaintenanceMode: true`, `otaBootIntent: "pull"`, `dram_free_bytes: 161,823–167,715 B`, `dram_max_alloc_bytes: 86,016 B`.
   - Concurrent `POST /api/ota {"action":"install"}` fired during active download returned:
     ```http
     HTTP/1.1 409 Conflict
     {"status":"error","msg":"OTA update already in progress"}
     ```
     while the primary download continued uninterrupted.
   - Serial verification sequence:
     - `OTADownloadEngine: Signature fetched successfully (256 bytes)`
     - `OTADownloadEngine: Partition space OK: 6291456 free, 1908928 needed`
     - `OTADownloadEngine: Binary version validated: '0.3.0-dev.61' matches expected` (Gate 3)
     - `Application: ♥ uptime=30s free_heap=8483283B dram=163519B dram_min=126352B`
     - `OTADownloadEngine: Download complete — 1908928 bytes written to flash`
     - `OTADownloadEngine: SHA-256 checksum verification PASSED`
     - `OTADownloadEngine: Cryptographic signature verification PASSED`
     - `Echenon: preRebootForOta: flushing active state before restart`
     - `OTAUpdateManager: OTA task stack high-water mark: 9728 bytes free`
   - Post-reboot (`BootMode::Normal` on `app1` `0.3.0-dev.61`): blessed via `markAppValid()`, `heap_free: 78243`, `psram_free: 8249020`, BLE `Active` (`hasFault: false`), `/ws/echenon/live` 3 live 2 Hz frames.
4. **Test 3C — `UploadWindow` 120 s Idle Timeout `OtaBootResult` Recovery (on `app1` `0.3.0-dev.61`):**
   - `POST /api/ota {"action":"prepareUpload"}` → `HTTP 202`, `otaMaintenanceMode: true`, `dram_free_bytes: 170,203 B`, `dram_max_alloc_bytes: 94,208 B`.
   - Polled every 15 s without uploading: `uploadWindowRemainingSec` ticked `115 → 99 → 84 → 69 → 54 → 39 → 24 → 9 → 0` (serial heartbeats steady at `dram=172,579 B`, `dram_min=137,172 B`).
   - At `121,260 ms`: `E (121260) OTAUpdateManager: OTA Maintenance Boot failing back to Normal (outcome=3, code=0): OTA upload window expired without upload`.
   - Auto-rebooted into `BootMode::Normal` on `app1` (`0.3.0-dev.61`), consumed `OtaBootResult` (`lastError: "OTA upload window expired without upload"`, `state: "error"`), and recovered BLE `Active` + `/ws/echenon/live` (3 live 2 Hz frames).

### 4.5 Test 4 — Active-Ride Deferral Veto (`#226`) & Phase 6 Policy / MCP Observability

1. **On-Device Active-Ride Deferral Veto (`isRideActiveForOta`):**
   - `POST /api/session/start` → `HTTP 200` `{"ok":true,"state":"ACTIVE","session_id":2}`.
   - `POST /api/ota {"action":"prepareUpload"}` while `ACTIVE`:
     ```http
     HTTP/1.1 409 Conflict
     {"status":"error","code":"ota_deferred","msg":"Device busy — OTA upload deferred"}
     ```
   - `POST /api/session/pause` → `HTTP 200` `{"ok":true,"state":"PAUSED","session_id":2}`.
   - `POST /api/ota {"action":"prepareUpload"}` while `PAUSED` → `HTTP/1.1 409 Conflict` (`code: "ota_deferred"`).
   - Manual `POST /api/ota/check` while `PAUSED` → `HTTP/1.1 200 OK` (`update_available: false`, `version: "0.3.0-dev.61"`), `POST /api/ota status` cleanly `state: "idle"` / `lastError: null` (proves manual check bypasses deferral and leaves zero error state).
   - `POST /api/session/discard` → `HTTP 200` `{"ok":true,"session_id":2,"state":"IDLE"}`.
   - Cadence `> 0.0f` RPM (including non-finite `NaN`/`±Inf` rejection) and `uploadQueue.getPendingCount() > 0` are additionally proven by `test/test_native/test_ota_deferral_and_mcp.cpp` (`276 / 276` native tests).
2. **Phase 6 Policy & Observability Spot-Checks:**
   - **Channel Allowlist (`5A`):** `POST /api/ota {"action":"setChannel","channel":"nightly"}` → `HTTP/1.1 400 Bad Request` `{"status":"error","msg":"Invalid channel"}`.
   - **`updatesEnabled=false` Guard:** `setUpdatesEnabled: false` → `install` aborted immediately in worker (`W (44931) OTAUpdateManager: Firmware updates are disabled in config`, `last_error: "Firmware updates disabled"`). Restored `updatesEnabled: true` immediately afterward and verified.
   - **Audit Trail (`GET /api/system/audit`):** Returned `HTTP 404` (`{"error":"Not found"}`) as expected because `WITH_AUDIT` is not enabled in Echenon's `platformio.ini`.
   - **MCP Tools (`#320`):**
     - `ota_get_status` (read-only) returned structured JSON (`isError: false`).
     - `tools/list` confirmed all 5 flash-resident parameterized `echenon_*` schemas (`echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`, plus `echenon_get_telemetry`) and all 3 `ota_*` tools registered cleanly.
   - **Upstream Finding — [`cblabs-org/esp32-app-foundation#344`](https://github.com/cblabs-org/esp32-app-foundation/issues/344):**
     - Temporarily toggling MCP `readOnly: false` and invoking `ota_check_now` via HTTP `POST /api/mcp` triggered `Guru Meditation Error: Core 1 panic'ed (LoadProhibited), EXCVADDR: 0x00000065` (restored `readOnly: true` immediately after reboot).
     - Decoded backtrace against `.pio/build/ex3-waveshare-nano/firmware.elf` (ELF SHA256 `78d887d8f`):
       `httpd_thread` (`0x3fcdc0b0`) → PsychicHttp middleware (`~1,792 B`) → `MCPServer::registerRoutes` / `processRequest` / `_handleToolsCall` (`~624 B`) → `OTAUpdateManager::registerMCPTools` `ota_check_now` (`OTAUpdateManager.cpp:2997`) → `checkForUpdate()` → `fetchAndVerifyManifest_()` (`~1,072 B`) → `downloadRawFile_()` (`~560 B`) → `HTTPClient::GET()` → `mbedtls_ssl_handshake()` → `mbedtls_x509_crt_verify_restartable()` → `esp_mpi_exp_mod()` → `esp_log()` → `LogPipeline::formatSanitizeEmit()` → `_fputs_r()` (`0x3fcda360`).
     - Root cause: `checkForUpdate()` runs full HTTPS TLS synchronously on the `8,192 B` `httpd` task instead of offloading to the persistent `16,384 B` `ota_worker` task; the extra `~1 KB` of MCP dispatch frames pushes stack usage past `8,192 B`. Tracked upstream in `#344`; Echenon keeps `httpd` stack at `8,192 B` and ships with MCP `readOnly: true` by default.

---

## 5. Dual-Partition 5-Minute Full-Workload Coexistence Soaks (`Test 5A` & `Test 5B`)

Both partitions were soaked for 300 s under full Echenon production workload: Wi-Fi STA + NimBLE FTMS/HR peripheral (1 active central subscribed to 2 Hz FTMS notifications) + `hr_client` central reconnect loop + continuous `/ws/echenon/live` 2 Hz WebSocket telemetry + 30 s `/api/system` & `/api/ble/status` REST polls + `OTAUpdateManager` active.

### 5.1 Summary Comparison

| Metric | Test 5A — `app0` (`0.3.0-dev.60`) | Test 5B — `app1` (`0.3.0-dev.61`) | Verdict |
| :--- | :---: | :---: | :---: |
| **Soak Duration** | `300.58 s` (uptime `31 s → 331 s`) | `300.37 s` (uptime `93 s → 393 s`) | ✅ PASS |
| **Reboots / Panics / TWDT Resets** | `0` | `0` | ✅ PASS |
| **`/ws/echenon/live` Frames / Disconnects / JSON Errors** | `600` / `0` / `0` | `599` / `0` / `0` | ✅ PASS |
| **Internal DRAM (`heap_free`, `t=30 s → t=300 s`)** | `77,579 B → 77,543 B` (`-36 B`) | `77,503 B → 77,503 B` (`0 B`) | ✅ PASS |
| **Serial Heartbeat DRAM (`t_first → t_last`)** | `78,383 B → 78,379 B` (`-4 B`) | `78,171 B → 78,171 B` (`0 B`) | ✅ PASS |
| **Internal DRAM Largest Block (`heap_max_alloc`)** | `31,744 B` (constant) | `31,744 B` (constant) | ✅ PASS |
| **Internal DRAM Min Free (`heap_min_free`)** | `42,508 B` (constant from `t=30 s`) | `41,568 B` (constant across entire soak) | ✅ PASS |
| **PSRAM Free (`t=30 s → t=300 s`)** | `8,248,596 B → 8,248,612 B` (`+16 B`) | `8,248,612 B → 8,248,632 B` (`+20 B`) | ✅ PASS |
| **BLE State / Advertising / Faults / Dropped Events** | `Active` / `true` / `false` / `0` | `Active` / `true` / `false` / `0` | ✅ PASS |

### 5.2 Test 5A (`app0` `0.3.0-dev.60`) 30-Second Telemetry Samples

| Elapsed (s) | Uptime (s) | `heap_free` (B) | `heap_max_alloc` (B) | `heap_min_free` (B) | `psram_free` (B) | BLE State / Faults | WS Frames / Disc |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 0.0 | 31 | 77,915 | 31,744 | 43,216 | 8,246,820 | Active / 0 | 1 / 0 |
| 30.0 | 61 | 77,579 | 31,744 | 42,508 | 8,248,596 | Active / 0 | 61 / 0 |
| 60.0 | 91 | 77,579 | 31,744 | 42,508 | 8,248,596 | Active / 0 | 120 / 0 |
| 90.0 | 121 | 77,579 | 31,744 | 42,508 | 8,248,596 | Active / 0 | 180 / 0 |
| 120.0 | 151 | 77,579 | 31,744 | 42,508 | 8,248,604 | Active / 0 | 240 / 0 |
| 150.0 | 181 | 77,579 | 31,744 | 42,508 | 8,248,616 | Active / 0 | 300 / 0 |
| 180.0 | 211 | 77,579 | 31,744 | 42,508 | 8,248,624 | Active / 0 | 360 / 0 |
| 210.0 | 241 | 77,579 | 31,744 | 42,508 | 8,248,624 | Active / 0 | 420 / 0 |
| 240.0 | 271 | 77,575 | 31,744 | 42,508 | 8,248,612 | Active / 0 | 479 / 0 |
| 270.0 | 301 | 77,543 | 31,744 | 42,508 | 8,248,612 | Active / 0 | 539 / 0 |
| 300.0 | 331 | 77,543 | 31,744 | 42,508 | 8,248,612 | Active / 0 | 599 / 0 |

### 5.3 Test 5B (`app1` `0.3.0-dev.61`) 30-Second Telemetry Samples

| Elapsed (s) | Uptime (s) | `heap_free` (B) | `heap_max_alloc` (B) | `heap_min_free` (B) | `psram_free` (B) | BLE State / Faults | WS Frames / Disc |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 0.0 | 93 | 77,843 | 31,744 | 41,568 | 8,246,808 | Active / 0 | 1 / 0 |
| 30.0 | 123 | 77,503 | 31,744 | 41,568 | 8,248,612 | Active / 0 | 61 / 0 |
| 60.0 | 153 | 77,375 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 120 / 0 |
| 90.0 | 183 | 77,487 | 31,744 | 41,568 | 8,248,620 | Active / 0 | 180 / 0 |
| 120.0 | 213 | 77,487 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 240 / 0 |
| 150.0 | 243 | 77,503 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 299 / 0 |
| 180.0 | 273 | 77,487 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 359 / 0 |
| 210.0 | 303 | 77,503 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 419 / 0 |
| 240.0 | 333 | 77,503 | 31,744 | 41,568 | 8,246,944 | Active / 0 | 479 / 0 |
| 270.0 | 363 | 77,503 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 539 / 0 |
| 300.0 | 393 | 77,503 | 31,744 | 41,568 | 8,248,632 | Active / 0 | 598 / 0 |

---

## 6. Final Verdict

- **Device Post-Test State:** Running `0.3.0-dev.61` on `app1` (`BootMode::Normal`), `updatesEnabled: true`, `autoCheck: true`, `checkOnBoot: false`, `MCP readOnly: true`, `BLE Active` + advertising.
- **Evidence Files:**
  - Report: [`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`](pr23-ota-e2e-verification.md)
  - Redacted Serial Log: [`docs/measurements/phase3/evidence/pr23-ota-e2e-serial.log`](pr23-ota-e2e-serial.log)
- **Result:** **PASS** — `WO-23.3` Dedicated OTA Maintenance Boot Track 3 E2E verification complete (upstream [`esp32-app-foundation#344`](https://github.com/cblabs-org/esp32-app-foundation/issues/344) logged for HTTP MCP `ota_check_now` `httpd` stack depth).
