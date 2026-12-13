# PR-22 v1 Polish, Branding Assets & Toolchain Alignment Verification Report

- **Date:** 2026-12-13
- **Work Order:** `WO-22.4` (`wo4-hw-verification-and-ride-evidence`)
- **Device Under Test:** Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, installed EX-3 bike board)
- **Firmware Version:** `v0.3.0-beta.2` (`ESP-IDF 5.5.6.261115`, `Arduino 3.3.13`, `cblabs-org/esp32-app-foundation` `@ v1.0.0-beta.4` / `cc05a422`)
- **Network Interface:** `<REDACTED_SSID>` Wi-Fi (`<DEVICE_IP>`), mDNS: `http://echenon.local`
- **BLE MAC:** `80:65:99:a0:da:72`
- **Verification Floor:** `pio test -e native --verbose` (`271 / 271` test cases passing)

---

## 1. Build & Footprint Verification (`WO-22.5` + `WO-22.1`)

All three ESP32-S3 targets were aligned to `cblabs-org/esp32-app-foundation` `v1.0.0-beta.4` (`cc05a422`) and `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`) in `WO-22.5` (commit `d0cb89cd`, receipt `rcpt_3cf7e25b5c34`) and compiled cleanly:

| Environment / Check | Measured | Budget / Target | Result |
|---|---|---|---|
| **`ex3-waveshare-nano` Static RAM** | `59,776 B` (`18.2%`) | `327,680 B` | ✅ PASS |
| **`ex3-waveshare-nano` Flash** | `1,835,363 B` (`29.2%`) | `6,291,456 B` | ✅ PASS |
| **`ex3-waveshare-nano-diag` Build** | Clean compile & link (`-DWITH_SIGNAL_LOGGER -DWITH_HR_SYNTHETIC`) | Clean build | ✅ PASS |
| **`ex3-waveshare-nano-rig` Build** | Clean compile & link (`-DWITH_CALIBRATION_RIG`) | Clean build | ✅ PASS |
| **4-Icon Gzipped Asset Delta** | `17,979 B` (`17.56 KB`, `PROGMEM` only) | `< 25 KB` flash, `0 B` internal DRAM | ✅ PASS |
| **Native Unit & Integration Suite** | `271 / 271` test cases (`pio test -e native --verbose`) | `0` failures | ✅ PASS |

---

## 2. Stage 1 Serial Boot & Provisioning Analysis (`v0.3.0-beta.2`)

Captured serial output is preserved in [`docs/measurements/phase3/evidence/pr22-bench-serial.log`](pr22-bench-serial.log) (`442` lines):

1. **First-Boot SoftAP Captive Portal & Credential Provisioning (lines `1–167`):**
   - Booted without saved Wi-Fi credentials into SoftAP captive portal mode (`WifiManager: Access Point 'echenon' is online. IP: 192.168.4.1`, `WebServerManager: HTTP server started on port 80`, `EchenonModule: mDNS responder started: http://echenon.local`).
   - Client associated on SoftAP (`192.168.4.2`) and submitted `<REDACTED_SSID>` credentials; `KeyManager` encrypted and stored `wifi_password`, and `ConfigManager` persisted `/config/mod/wifi.json`.
   - During `WifiManager: Deferred restart scheduled` teardown (`httpd_sock_err: error in send : 113`), line `167` recorded a `Core 0 panic'ed (InstrFetchProhibited)` that reset the chip (`rst:0xc (RTC_SW_CPU_RST)`) into the provisioned STA boot.
2. **Provisioned STA Boot & Service Readiness (lines `186–442`):**
   - **Bootloader & Flash:** `ESP-IDF 5.5.6.261115`, chip rev `v0.2`, `16 MB` DIO flash, `8 MB` Octal PSRAM at `80 MHz` (`SPI SRAM memory test OK`, `Adding pool of 8192K of PSRAM memory to heap allocator`).
   - **Firmware Banner & Heap:** `Application: ESP32 App Foundation v0.3.0-beta.2 — Echenon — booting`; `Firmware self-test PASSED`; initial heap report `free: 8597599 B`, `min-free: 8557040 B`.
   - **Filesystems & Keystore:** LittleFS `storage` (`2.75 MB`) and `config` (`1.0 MB`) mounted cleanly; `KeyManager: Initialized with DeviceCrypto reference.` (`0` `DeviceCrypto` errors, `wifi_password` retrieved cleanly); `ConfigManager: beginAll()` loaded `11` module slots (`echenon`, `mcp`, `ble`, `echenon_strava`, `echenon_intervals`, `echenon_wahoo`, `echenon_session`, `echenon_upload`, `time`, `wifi`, `auth`); `RidePersistence: Scanned 0 persisted rides (0 bytes total)`.
   - **Network & MCP Services:** Wi-Fi STA connected to `<REDACTED_SSID>` (IP `<DEVICE_IP>`, `gw: <REDACTED_GW>`); mDNS active (`http://echenon.local`); `WebServerManager: HTTP server started on port 80` (`12` web contributors); `MCPServer started with 27 tools (8 built-in)`, including `5` Echenon tools (`echenon_get_telemetry`, `echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`).
   - **Application State & NimBLE Stack:** `Application: State → RUNNING`; `BLEStack: Initializing NimBLE stack as 'Echenon'...` (`BLE MAC: 80:65:99:a0:da:72`); `HRMRepeater` (`0x180D`), `FTMSServer` (`0x1826`), and `DeviceInfoService` (`0x180A`) registered and advertising (`disc_mode=2`, `BLEManager: BLE stack active and ready.`).
   - **Fault Check (Provisioned Boot, lines `186–442`):** `0` panics, `0` WDT resets, and `0` `DeviceCrypto` errors.

---

## 3. Live HTTP `GET` Gzipped Asset & System Verification

Verified live against the attached `ex3-waveshare-nano` board over Wi-Fi STA (`http://<DEVICE_IP>`):

| Route | HTTP Status | `Content-Encoding` | `Content-Type` | Gzipped Size | `ETag` | Result |
|---|---|---|---|---|---|---|
| `GET /favicon.ico` | `200 OK` | `gzip` | `image/x-icon` | `2,115 B` | `"843-a2dd0b4c"` | ✅ PASS |
| `GET /favicon.svg` | `200 OK` | `gzip` | `image/svg+xml` | `301 B` | `"12d-0ebe8ca0"` | ✅ PASS |
| `GET /icon-192.png` | `200 OK` | `gzip` | `image/png` | `6,335 B` | `"18bf-4dd6d8bf"` | ✅ PASS |
| `GET /icon-512.png` | `200 OK` | `gzip` | `image/png` | `9,228 B` | `"240c-9118b55c"` | ✅ PASS |
| `GET /manifest.json` | `200 OK` | `gzip` | `application/manifest+json` | `192 B` | `"c0-01064316"` | ✅ PASS |
| `GET /ride` | `200 OK` | `gzip` | `text/html` | `2,777 B` | `"ad9-815772d2"` | ✅ PASS |
| `GET /api/system` | `200 OK` | — | `application/json` | — | — | ✅ PASS |

- **Total 4-icon gzipped payload (`/favicon.ico` + `/favicon.svg` + `/icon-192.png` + `/icon-512.png`):** `2,115 + 301 + 6,335 + 9,228 = 17,979 B` (`17.56 KB < 25 KB` budget).

---

## 4. Verification Verdict

- **Native Test Floor:** `271 / 271` passing (`pio test -e native --verbose`).
- **ESP32-S3 Targets:** `ex3-waveshare-nano` (`59,776 B` RAM, `1,835,363 B` flash), `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig` built cleanly on `v1.0.0-beta.4` / `pioarduino 55.03.313`.
- **Hardware & Live Portal Assets:** Provisioned STA boot (`v0.3.0-beta.2`), NimBLE (`0x180D`, `0x1826`, `0x180A`), and all `6` gzipped branding/PWA routes + `/api/system` verified `200 OK` on the attached bike board.
- **Evidence Files:**
  - Serial log: [`docs/measurements/phase3/evidence/pr22-bench-serial.log`](pr22-bench-serial.log)
  - Installed-board closure report: [`docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md`](pr04a-installed-ride-validation.md)
- **Result:** **PASS**
