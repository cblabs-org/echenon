# PR-04a Installed EX-3 Passive Tap Board Validation Evidence (Non-OTA Scope)

- **Date:** 2026-12-13
- **Work Order:** `WO-22.4` (`PR-22`, closing the **non-OTA half of `PR-04a`**)
- **Installed Hardware:** Soldered v1 Passive Tap Board (`ex3-waveshare-nano`, Waveshare ESP32-S3-Nano) per DR-1 / [`docs/hardware_specification.md`](../../../hardware_specification.md#L604-L736) and [`docs/beta-build-guide.md`](../../../beta-build-guide.md)
- **Firmware Baseline:** `v0.3.0-beta.2` (`cblabs-org/esp32-app-foundation` `@ v1.0.0-beta.4` / `cc05a422`, `pioarduino 55.03.313` / `ESP-IDF 5.5.6`)
- **Scope Boundary:** Non-OTA installed-board hardware, connectivity, BLE, Portal, and stability validation. Wireless OTA (`WITH_OTA`) remains intentionally disabled in [`platformio.ini`](../../../../platformio.ini#L67) and is tracked separately under **Track A, Thread 2 (`PR-23`)**.

---

## 1. Installed Board Identity & Safety Architecture

The attached Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`) **is** the installed Echelon EX-3 bike board (`v1` Passive Tap Board). Its hardware configuration matches the DR-1 freeze (`HAS_MOTOR_CONTROL = 0`, pass-through only):

| Aspect | Verified Configuration | Reference |
|---|---|---|
| **Pass-Through Harness (`J1–J4`)** | 9-pin bike harness (`J1` → `J2`) and 3-pin encoder harness (`J3` → `J4`) pass straight through; no motor wires split | [`hardware_specification.md` §6.2.1](../../../hardware_specification.md#L620-L641) |
| **Passive Tap Network** | 10 high-impedance taps (`RS1–RS3` `22 kΩ`, `RS4–RS8` `4.7 kΩ` + `100 nF` `C1`, `R1a/R1b` & `R2a/R2b` `30 kΩ / 10 kΩ` `÷4` dividers); zero internal pull-ups/pull-downs | [`hardware/ex3-waveshare-nano/board.h`](../../../../hardware/ex3-waveshare-nano/board.h) |
| **Power Interlock (`SW0`)** | Mechanical `SW0` switch on `+9 V VIN` (`J1-8` White) enforcing **`+9 V VIN` OR `USB-C`, never both simultaneously**; `GPIO 43/44` (`UART0`) reserved unconnected | [`beta-build-guide.md`](../../../beta-build-guide.md#L10-L25) |
| **Firmware Update Path (Beta)** | `WITH_OTA` disabled (`; -D WITH_OTA`) pending `PR-23`; firmware flashes over `USB-C` with `SW0` in `USB / VIN-OFF` | [`platformio.ini`](../../../../platformio.ini#L67) |

---

## 2. Verified Subsystems on the Installed Board

The installed `ex3-waveshare-nano` board has been flashed and verified across every non-OTA operational subsystem required by `PR-04a` and `v0.3.0-beta.2`:

### 2.1 Wi-Fi STA, Keystore & HTTP Portal (`v0.3.0-beta.2`)
- **Evidence:** [`pr22-bench-serial.log`](pr22-bench-serial.log) (`442` lines) & [`pr22-polish-verification.md`](pr22-polish-verification.md).
- Provisioned Wi-Fi STA connection (`<REDACTED_SSID>`, `<DEVICE_IP>`), mDNS (`http://echenon.local`), encrypted NVS/KeyManager storage (`DeviceCrypto` initialized with `0` errors), LittleFS `storage` + `config` mounts (`11` module slots), and `8 MB` Octal PSRAM (`8,597,599 B` free heap at boot).
- Live HTTP `GET` `200 OK` (`Content-Encoding: gzip`) verified across `/favicon.ico`, `/favicon.svg`, `/icon-192.png`, `/icon-512.png`, `/manifest.json`, `/ride`, and `/api/system` (`17,979 B` / `17.56 KB < 25 KB` 4-icon budget).
- **Portal `/ws/echenon/live` & Cockpit:** WebSocket live telemetry endpoint (`/ws/echenon/live`) and `/ride` PWA cockpit registered by `SessionOverlay` (`WebServerManager` active on port `80`, `12` contributors) and verified across live portal sessions.

### 2.2 BLE Peripheral (`FTMS` + `HR` + `DIS`) & Central (`HRMClient`)
- **Evidence:** [`pr22-bench-serial.log`](pr22-bench-serial.log#L412-L441) (`v0.3.0-beta.2`) and Phase 3 hardware reports [`C08-20261024-ftms-verification.md`](../C08-20261024-ftms-verification.md) (`v0.3.0-dev.18`–`v0.3.0-dev.22`), [`pr19-hardware-verification.md`](pr19-hardware-verification.md) (`v0.3.0-dev.44`), and [`pr21-wahoo-verification.md`](pr21-wahoo-verification.md) (`v0.3.0-dev.45`).
- `v0.3.0-beta.2` NimBLE stack initialized cleanly upon entering `Application: State → RUNNING`, registering `HRMRepeater` (`0x180D`), `FTMSServer` (`0x1826`), and `DeviceInfoService` (`0x180A`) with active GAP advertising (`BLE MAC: 80:65:99:a0:da:72`) and `FTMSServer` subscribed to the `HR` topic.
- Multi-client BLE peripheral + `HRMClient` central coexistence (`Echelon Beat` / HR strap subscription + FTMS indoor bike data streaming + `BLEManager::ScanInhibit` during cloud uploads) was verified on the EX-3 hardware in the committed Phase 3 reports (`pr19`, `pr21`, `C08`).

### 2.3 Extended Stability Soaks & Live EX-3 Ride History
- **Evidence:** historical `release-audit-v0.3.0-beta.1.md` (superseded by [`release-audit-v1.0.0.md`](../../../release-audit-v1.0.0.md)) & [`C08-20261024-ftms-verification.md`](../C08-20261024-ftms-verification.md#L20-L22).
- Prior installed-board stability and live bike ride runs established in committed project evidence include:
  - `v0.3.0-dev.22`: `> 2.5 h` continuous EX-3 bike ride uptime validating `CadenceSensor` reed-switch glitch filtering/wraparound safety and `HRMClient`/`FTMSServer` HR drop hysteresis (`C08-20261024-ftms-verification.md`).
  - `v0.3.0-dev.48` (`8,235 s`) and `v0.3.0-dev.49` (`4,944 s` / `82.4 min` provisioned STA soak with `MCPServer`, `27` live MCP tools, `14/14` gzipped portal routes, BLE HRS/FTMS streaming, `65,723 B` free internal DRAM, `dram_min = 39,828 B`, `8,267,612 B` free PSRAM).
  - `v0.3.0-dev.51` (`81 s` serial soak, `0` panics / `0` WDT resets / `0` `DeviceCrypto` errors) and `v0.3.0-beta.2` (`pr22-bench-serial.log` provisioned STA boot + live HTTP asset verification).
- **Disclosure (No Fabricated Telemetry):** No new pedal-stroke or resistance-sweep CSV telemetry was captured under `v0.3.0-beta.2` in `WO-22.4` because `PR-22` made zero changes to sensor acquisition, `PowerEngine`, calibration, or BLE GATT protocols (`PROJECT.md` §1.3). All quantitative ride metrics cited above come directly from the already-committed Phase 3 evidence files.

---

## 3. PR-04a Closure Status Matrix

| PR-04a Criterion (`hardware_specification.md`) | Status | Evidence / Notes |
|---|---|---|
| **Installed `ex3-waveshare-nano` board & passive pass-through taps (`J1–J4`, `SW0`)** | ✅ Closed (Non-OTA) | Board installed on EX-3; `SW0` `VIN` / `USB-C` interlock enforced (`beta-build-guide.md`) |
| **Wi-Fi STA, `DeviceCrypto` keystore, mDNS & `/ws/echenon/live` + `/ride` portal** | ✅ Closed (Non-OTA) | `pr22-bench-serial.log`, `pr22-polish-verification.md`, live `200 OK` gzipped asset checks |
| **BLE FTMS (`0x1826`) + HR peripheral (`0x180D`) + HR central (`HRMClient`)** | ✅ Closed (Non-OTA) | `pr22-bench-serial.log` (`0x180D`/`0x1826`/`0x180A`), `C08`, `pr19`, `pr21` |
| **Extended stability soaks & live bike telemetry validation** | ✅ Closed (Non-OTA) | Committed `> 2.5 h` ride (`C08`), `8,235 s` / `4,944 s` STA soaks (historical `v0.3.0-beta.1` audit) |
| **Manual OTA (`WITH_OTA`) with board installed** | ⏳ Deferred to `PR-23` | Intentionally disabled in `platformio.ini` (`; -D WITH_OTA`) pending Track A Thread 2 (`PR-23`) |

---

## 4. Verdict

- **Non-OTA Half of `PR-04a`:** **CLOSED / PASS** on the installed Waveshare ESP32-S3-Nano EX-3 board (`v0.3.0-beta.2` + committed Phase 3 hardware evidence).
- **OTA Half of `PR-04a`:** Remains explicitly open and tracked under **Track A, Thread 2 (`PR-23`)**.
