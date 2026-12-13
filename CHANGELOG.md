# Changelog

All notable changes to the **Echenon** firmware and hardware documentation will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- **Production Signed OTA, Dedicated OTA Maintenance Boot & Track 3 E2E Verification (`PR-23`, closes remaining `WITH_OTA` half of `PR-04a`):**
  - **Enabled `WITH_OTA` & Gate 3 Version Propagation (`WO-23.1`):** Enabled `-D WITH_OTA` and `OTAUpdateManager` in `platformio.ini` (with `-DSECURITY_VERSION=1` and dual `6 MiB` OTA slots in `hardware/ex3-waveshare-nano/partitions.csv`), added `.pio/ota_project_ver.cmake` include before `project.cmake` in root `CMakeLists.txt` for Gate 3 `esp_app_desc_t.version` validation, and added `release/` to `.gitignore`.
  - **PSRAM TLS/lwIP Offload (`#321`, `WO-23.1`):** Enabled `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` in `hardware/ex3-waveshare-nano/sdkconfig.defaults` while keeping NimBLE (`CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y`) and flash-writing / OTA task stacks in internal DRAM for SPI XIP-cache safety.
  - **Dedicated RSA-2048 Signing Pipeline (`WO-23.1`):** Generated Echenon's AES-256-encrypted RSA-2048 signing keypair (`private_key.pem` gitignored at project root, `0600`; null-terminated `.rodata` `public_key_pem` committed in `include/publicKey.hpp`) and wired single-repo `FrameworkConfig` hosting (`https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json` with strict `esp_crt_bundle` TLS, release notes `https://github.com/cblabs-org/echenon/releases/tag/{version}`).
  - **Active-Ride Deferral (`#226`), Pre-Reboot Hook & Maintenance-Boot Guard (`WO-23.2`, `WO-23.7`):** Wired `OTAUpdateManager` in `src/main.cpp` with `setDefaultAutoCheck(true)` (daily `03:00`), `setDefaultCheckOnBoot(false)`, zero-heap GRAVE-05 `isRideActiveForOta` (`EchenonModule::shouldDeferOta` — defers during `ACTIVE`/`PAUSED` sessions, positive finite cadence including the 5 s auto-start delay, or pending `UploadQueue` transfers), zero-heap `preRebootForOta` (flushes active `RideStore` checkpoint and `Serial`), and `!app.isOtaMaintenanceBoot()` consumer init guarding for **Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, `#341`/`#340`)**.
  - **Flash-Resident MCP Tool Schemas (`#320`, `WO-23.2`):** Migrated all 5 parameterized MCP tools in `src/echenon/EchenonModule.cpp` (`echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`, `echenon_rig_command`) from heap `JsonDocument` schemas to static flash-resident `constexpr char[]` literals (`echenon::mcp_schemas::k*SchemaJson`).
  - **Native Unit Tests (`WO-23.2`):** Added `test/test_native/test_ota_deferral_and_mcp.cpp` covering active-ride deferral logic (session states, cadence edge values/non-finite handling, pending uploads) and flash-resident MCP schema registration (`276/276` native tests passing).
  - **Track 3 On-Device E2E Verification (`WO-23.3`):** Verified full Dedicated OTA Maintenance Boot Track 3 E2E on `ex3-waveshare-nano` (`v0.3.0-dev.60` / `v0.3.0-dev.61`, evidence in [`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`](docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md)): Normal-boot `HTTP 409` (`ota_boot_required`) gate, `prepareUpload` / `UploadWindow` (`+93,344 B` / `+91.2 KiB` free DRAM `76,783 → 170,127 B`, `2.97x` max block `31,744 → 94,208 B`, `bleInUse() == false`), `400` missing-sig / `403` bad-sig / 120 s timeout `OtaBootResult` auto-recovery, valid signed push-OTA (`app0 → app1`), verified rollback (`403` → `200` `ROLLBACK` → `app0`), live HTTPS pull-OTA (`163,519 B` steady / `126,352 B` min DRAM during TLS stream, `9,728 B` `ota_worker` stack HWM free, `409` concurrency guard, Gate 3 + SHA-256 + RSA-2048 PASS), active-ride deferral veto (`ACTIVE`/`PAUSED` → `409 ota_deferred`), and dual-partition 5-minute coexistence soaks (`app0`: `300.58 s`, `600` WS frames, `0` faults; `app1`: `300.37 s`, `599` WS frames, `0 B` DRAM drift, `0` faults). Filed non-blocking upstream issue [`cblabs-org/esp32-app-foundation#344`](https://github.com/cblabs-org/esp32-app-foundation/issues/344) for HTTP MCP `ota_check_now` `httpd` stack depth (Echenon defaults to MCP `readOnly: true`).
- **Concept A Branding, PWA Icons & Device Asset Routes (`PR-22`, closes [#2](https://github.com/cblabs-org/echenon/issues/2)):**
  - Added brand-neutral Concept A ("Telemetry Dial") icons: `web/favicon.svg`, `web/favicon.ico` (`32×32`), full-bleed `web/icon-192.png` and `web/icon-512.png`, and [`docs/assets/echenon-icon-512.png`](docs/assets/echenon-icon-512.png).
  - Wired `#if __has_include(...)`-guarded stateless `serveGzipAsset()` routes in `SessionOverlay::registerRoutes()` for `/favicon.svg`, `/favicon.ico`, `/icon-192.png`, and `/icon-512.png`.
  - Updated `web/manifest.json` (`192x192` and `512x512`, `"purpose": "any maskable"`), `web/ride.html` `<head>` icon links (`/favicon.svg`, `/favicon.ico`, `/icon-192.png`), and the `web/upload_settings.js` Strava BYOA setup guide with a direct `/icon-512.png` (`download="echenon-icon-512.png"`) download link.
- **D1 Apache-2.0 SPDX License Headers:** Added canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` headers across all 20 unit test suites in `test/test_native/*.cpp` and `tools/ble-test/control-peripheral/src/main.cpp`.
- **Upstream BLE-Without-WiFi Assessment:** Authored [`docs/upstream-ble-without-wifi-assessment.md`](docs/upstream-ble-without-wifi-assessment.md) documenting the source-verified `AppState::Running` gate in `cblabs-org/esp32-app-foundation` (`v1.0.0-beta.2` / `02d0b2de`) and preparing a ready-to-file upstream issue draft.
- **Hardware & Installed-Board Verification Evidence (`PR-22` / `PR-04a` non-OTA):** Authored [`docs/measurements/phase3/evidence/pr22-polish-verification.md`](docs/measurements/phase3/evidence/pr22-polish-verification.md) (`v0.3.0-beta.2` serial boot, live `200 OK` gzipped icon/PWA asset routes, `WO-22.5` target sizes, `271/271` native tests) and [`docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md`](docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md) closing the non-OTA half of `PR-04a` on the installed `ex3-waveshare-nano` board.

### Changed
- **Multi-Sink `/ride` UI Copy & Documentation Sync:** Aligned `web/ride.html` and `web/ride.js` end-ride modal and discard prompts from Strava-specific wording to `"connected apps"`, and updated [`SPEC.md`](SPEC.md) (§10.4, §11.1, §11.3) and [`README.md`](README.md) with the new asset routes, Strava BYOA icon download pointer, and PWA install details.
- **Framework Submodule Upgrade (`PR-23`):** Bumped the `framework` (`cblabs-org/esp32-app-foundation`) submodule to merged **PR #343** (`fb548c85`, tree-identical to `v1.0.1-beta.9`, resolving `#103`, `#104`, `#226`, `#227`, `#230`, `#320`, `#321`, `#336`, `#337`, `#339`, `#340`, `#341`, and `AuditModule::auditSync()` UAF; unified Dedicated OTA Maintenance Boot `BootMode::OtaMaintenance` replacing runtime BLE teardown).
- **Framework & Toolchain Alignment (`PR-22`):** Bumped the `framework` (`cblabs-org/esp32-app-foundation`) submodule to `v1.0.0-beta.4` (`cc05a422`) and updated `platformio.ini` to `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`).

### Planned (Post-Beta / v2 Roadmap)
- v2 Active Intercept (MITM) Board (`DR-2`): closed-loop H-bridge resistance motor control, FTMS Control Point (`0x2AD9`) ERG/SIM target support, portal-native HR-zone auto-resistance, and console-off standalone mode (`UC6`).

---

## [0.3.0-beta.1] - 2026-11-14

### Added — First Public Beta (`v1` Passive Tap Board on Echelon EX-3)
- **Hardware & Builder Documentation (`ex3-waveshare-nano`):**
  - Frozen v1 Passive Tap Board pin map (`hardware/ex3-waveshare-nano/board.h`) for the **Waveshare ESP32-S3-Nano** (`ESP32-S3R8`, 16 MB Flash / 8 MB OPI PSRAM) on the **Echelon EX-3**.
  - Standalone DIY beta construction, pre-power multimeter verification, USB-C flashing, and commissioning guide in [`docs/beta-build-guide.md`](docs/beta-build-guide.md), specifying the mandatory **`SW0` mechanical `VIN` / `USB-C` power interlock** (`+9 V VIN` OR `USB-C`, never both).
- **Sensor Acquisition & Safety Monitoring:**
  - `CadenceSensor`: Interrupt-driven crank reed-switch acquisition (`GPIO 5`) with ESP32-S3 hardware IO-MUX glitch filtering, `250 ms` minimum period (240 RPM ceiling), `50 ms` continuous-HIGH open-release hysteresis, and wraparound-safe `3 s` zero-RPM timeout.
  - `ResistanceSensor`: Continuous ADC1 DMA sampling (`GPIO 1` wiper + monitor taps) with 20 Hz floating-point EMA filtering (`getFilteredWiperFloat()`) and canonical internal resistance mapping (`0–254`, `255 = UNCALIBRATED`).
  - `EncoderModule`: Hardware `PCNT` quadrature decoding of the handlebar resistance knob (`GPIO 8, 9`).
  - `RunawayDetector`: Out-of-range potentiometer travel detector (`< 151` or `> 1353` ADC counts for `> 10 s`) publishing alerts to the portal and `DiagnosticsModule`.
- **Physics Power Engine & Per-Bike Calibration:**
  - `PowerEngine`: First-principles 4-parameter electromechanical model (`Physics P3r`: eccentric cam kinematics, exponential air-gap magnetic flux, Kloss eddy-current inductive rollover, and Coulomb drivetrain friction; $R^2 = 0.9995$, $\text{RMSE} = 3.77\text{ W}$), Peloton (`0–100`) braking-curve equivalence, and flat-road virtual speed derivation.
  - `CalibrationWizard`: Multi-point passive resistance calibration with Ordinary Least Squares (OLS) linear endpoint fitting (`fitLinearEndpoints`) persisted via `ConfigManager`.
  - `RecalibrationUI`: Live rider reference-point capture (`5 s` averaging window, up to 100 points) fitting both the global eddy-current gain (`a_scale`) and the $32 \times 31$ lookup matrix, plus custom CSV power-table upload (`/api/echenon/power-table/upload`).
- **BLE FTMS (`0x1826`) & Heart Rate Relay (`0x180D`):**
  - `FTMSServer`: Read-only Bluetooth SIG Fitness Machine Service (`0x1826`) broadcasting Indoor Bike Data (`0x2AD2`) at 2 Hz (power with configurable 0–10 s EMA smoothing, cadence, resistance level `1–32`, virtual speed, and heart rate) to up to 3 simultaneous BLE Central clients (Zwift, MyWhoosh, TrainerRoad, Xert EBC, Wahoo SYSTM, Garmin).
  - `HRMClient` & `HRMRepeater`: BLE Central connection to any `0x180D` heart-rate strap/armband (including single-connection optical sensors like the Echelon Beat `HW901`) with automatic `15 s` slow-phase reconnect and transparent `0x180D` peripheral re-broadcast to the Echelon tablet app.
- **Session Recording, `.tcx.gz` Export & Multi-Sink Cloud Upload:**
  - `SessionManager` & `RideStore`: Hands-free auto-start/stop session state machine buffering 1 Hz anti-aliased `RideRecord` samples in PSRAM with 30 s `/ride_active.bin` crash-recovery checkpoints on LittleFS.
  - `TCXGenerator`: Streaming 1 Hz Garmin TCX XML + gzip compressor (`uzlib`/`miniz`) writing `<ns3:Watts>` and `<ns3:Speed>` trackpoint extensions without DOM heap spikes.
  - `UploadQueue`: Sequential background `IDataSource` upload pipeline with `BLEManager::ScanInhibit` radio coexistence and per-sink auto-sync toggles (`auto_sync_strava`, `auto_sync_intervals`, `auto_sync_wahoo`).
  - Cloud uploaders: `StravaUploader` (BYOA OAuth 2.0 with token rotation and `Redactor` secret registration), `IntervalsIcuUploader` (REST API key), and `WahooUploader` (BYOA OAuth 2.0).
- **Web Cockpit (`/ride`), Portal & Diagnostics:**
  - `SessionOverlay` & `/ride`: Standalone mobile/tablet split-screen PWA ride cockpit with 2 Hz WebSocket push (`/ws/echenon/live`), rolling 5-minute power chart, HR zone indicator, and session lifecycle REST routes (`/api/session/*`, `/api/upload/*`).
  - `DiagnosticsModule`, `RidePersistence` & `DiagnosticsRoutes`: PSRAM ring-buffer operational event log (`/api/echenon/events`) and optional LittleFS `.ride.gz` binary ride storage (`/api/echenon/runs`, streamed CSV export, oldest-first cap eviction).
  - Portal UI compliance (`web/`): Accessible WCAG AA contrast, semantic design tokens (`var(--token, #fallback)`), and Stored Rides management pill.
- **Portal Security & Model Context Protocol (`IMCPContributor`):**
  - `AuthManager::checkPortalAuth()` enforced across all `/api/echenon/*`, `/api/session/*`, `/api/upload/*`, `/api/strava/*`, `/api/intervals/*`, and `/api/wahoo/*` endpoints (`WO-09.1`).
  - `EchenonModule::registerMCPTools()` registers JSON-RPC MCP tools at `POST /api/mcp`: `echenon_get_telemetry`, `echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, and `echenon_set_ftms_smoothing`.
  - `CalibrationRig` (`-DWITH_CALIBRATION_RIG`) migrated from legacy HTTP routes to `IMCPContributor` tools (`echenon_rig_status` and `echenon_rig_command`).

### Notes & Beta Constraints (`v0.3.0-beta.1`)
- **`WITH_OTA` Disabled for Beta Safety:** Wireless OTA updates are intentionally disabled in `v0.3.0-beta.1` (`platformio.ini`). All firmware and LittleFS updates during the beta period must be performed over **USB-C** with the mechanical `SW0` switch isolating bike `+9 V VIN`.
- **Passive Read-Only Scope:** `v0.3.0-beta.1` supports the v1 Passive Tap Board on the **Echelon EX-3** (`HAS_MOTOR_CONTROL = 0`). Resistance is adjusted manually via the bike's handlebar knob.
