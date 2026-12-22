# Release Audit Report — Echenon `v1.0.0` Release Readiness

## 1. Release Metadata & Candidate Summary

| Field | Value |
|---|---|
| **Application** | Echenon (`cblabs-org/echenon`) |
| **Target Release Tag** | `v1.0.0` *(Owner-gated per [`.agents/rules/03-versioning.md`](../.agents/rules/03-versioning.md); latest bench hardware-verified pre-release tag: `v0.3.0-beta.6` at `70fd884`, identical C++ code to `80d7826`; bike-installed board `3C:0F:02:DE:72:24` remains on `0.3.0-beta.5` until owner OTA/USB flash)* |
| **Evaluated Firmware Tree** | `PR-25` (`20009ed`) → `PR-26` (`01dec46`) → `PR-27` firmware commit **`80d7826`** (`WO-27.1` `2d8c929` → `WO-27.2` `4641a46` → `WO-27.3` `22142c3` → `WO-27.4` `d41fa04` → `WO-27.6` `80d7826`) *(note: `WO-27.5` adds docs-only commits atop `80d7826` per Rule 03)* |
| **Framework Submodule** | [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) `@ v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`, **Public**: `isPrivate: false`; closes `#344`, `#238`, `#345`, `#346`, `#353`) |
| **Platform Toolchain** | `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`, `espressif/esp-dl >=3.3.12,<3.3.16` pinned in [`src/idf_component.yml`](../src/idf_component.yml)) |
| **Date** | `2026-12-20` |
| **Audit Mode** | Consumer Application Compliance & Stable Release Quality Gate (`v1.0.0` Re-Audit post-`PR-25` / `PR-26` / `PR-27`) |
| **Target Hardware** | v1 Passive Tap Board / Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, `um_nanos3`, ESP32-S3R8 — 16 MB Flash, 8 MB Octal PSRAM) |
| **Build Environments** | `ex3-waveshare-nano` (production), `ex3-waveshare-nano-diag` (signal logger + synthetic HR), `ex3-waveshare-nano-rig` (calibration rig), `native` (host unit test suite). *Note: [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT compiled by the 3 main ESP32-S3 envs.* |
| **`WITH_OTA` Status** | **Enabled (`-D WITH_OTA`, `-DSECURITY_VERSION=1`, `BootMode::OtaMaintenance`)** — End-to-end signed OTA verified on `0.3.0-beta.5` in `PR-23` Track 3 ([`pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)) and `WO-24.3` ([`pr24-v1-release-readiness.md`](measurements/phase3/evidence/pr24-v1-release-readiness.md)). On bench `v0.3.0-beta.6` (`70fd884`), `OTAUpdateManager` blessed the app (`Security version updated: 0 -> 1`, `Active -> Golden` snapshot for 12 slots, worker stack `16,384 B`, [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)); **clean rebuild required before cutting signed `v1.0.0` OTA binaries** so `esp_app_desc_t.version` matches the tag. |
| **🟢 MEASURED Hardware Status (Bench `v0.3.0-beta.6` verified; bike board on `0.3.0-beta.5`)** | **Bench test Nano (`80:65:99:A1:8E:90`, `/dev/cu.usbmodem1101`, `v0.3.0-beta.6` / `70fd884`, Setup AP offline mode, 60 s soak — [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)):** Full firmware + LittleFS flash passed, `PreconditionRole::Operational` entered `State → RUNNING` offline (`#345`), BLE `0x180D`/`0x1826`/`0x180A` active, 30 MCP tools registered (5 Echenon), Setup AP `'echenon'` at `192.168.4.1:80`. At `30 s` and `60 s`: `free_heap` flat at `8,329,571 B`, `dram` flat at `79,387 B`, `dram_min: 46,740 B` (`3.1×` the `15 KB` floor), `DataManager` HWM `10,604 / 12,288 B` (`86.3%` free), `0` crashes/panics/WDT resets/BLE queue drops. *Incremental build note:* `esp_app_desc_t.version` remained `0.3.0-beta.5` while `Application` banner printed `v0.3.0-beta.6`; run `pio_clean` + `pio_build` before signed OTA cuts. **Bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, LAN `<device-lan-ip>`, read-only `0.3.0-beta.5` baseline, uptime `401,919 s` / 4.65 days):** `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`, `wifi_rssi: -49 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`. HTTP `200` on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, `/upload_settings.js`. `dns-sd -t 2 -G v4 echenon.local` returned no response (expected on `0.3.0-beta.5` pre-`PR-25`). Remains on `0.3.0-beta.5` until owner runs OTA or USB flash; `deploy_release.py` is owner-gated per Rule 03. |
| **Overall Audit Verdict** | **`PASS` (Bench `v0.3.0-beta.6` verified; clean rebuild required before owner-gated `v1.0.0` signed OTA cut)** |

> [!WARNING]
> **Upstream `release-audit-checks.sh` Exclusion Defect (Line 21):**
> [`.agents/skills/framework-expert/scripts/release-audit-checks.sh`](../.agents/skills/framework-expert/scripts/release-audit-checks.sh#L21) checks `$ROOT_DIR/esp32-app-foundation/.git` rather than Echenon's submodule path `$ROOT_DIR/framework/.git`. As a result, its raw JSON counts include upstream `framework/` hits unless manually separated. Every count below separates `framework/` from authored Echenon code (`lib/`, `src/`, `tools/`, `web/`).

---

## 2. 10-Dimension Release Audit Matrix (`PR-25 -> PR-26 -> PR-27`, `80d7826`)

Every dimension from the [ESP32 App Foundation Release Audit Protocol](../.agents/skills/framework-expert/guides/release-audit.md) was re-evaluated against commit `80d7826` (`framework @ v1.0.1-beta.11` `d003d8d814`):

| Dim | Dimension Name | Status | Evidence Quality | Primary Evidence & Verification Basis |
|---|---|---|---|---|
| **D1** | **Documentation & House Style** | **PASS** *(minor exemptions)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | All `72` authored C++ files (`19` in `lib/`, `53` in `src/`) carry Apache-2.0 SPDX headers **and** `Exported` blocks (`missing_file_header: PASS`, `tag_mismatch: PASS`). `12/12` `TAG` declarations are `static constexpr const char*` matching their class names. `missing_doxygen`: `34` `framework/` + `1` heuristic false positive (`src/Diagnostics/DiagnosticsRoutes.hpp:130`, `@brief` sits above `#ifndef UNIT_TEST`); `undocumented_constants`: `4` `framework/` + `1` (`src/Ble/FTMSServer.hpp:55` `#define FTMS_STUB_CONTROL_POINT 0`); `directory_file_mismatch`: `5` expected multi-header pure domain libraries under `lib/`; `member_naming`: `222` script hits (`framework/` + POD DTO struct `snake_case` fields vs `_camelCase` class members). |
| **D2** | **Coding Discipline & Encapsulation** | **PASS** *(documented exemptions)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, `law_of_demeter`: **all `PASS (0 hits)`**! **`0` stored `std::function` members** in `lib/`/`src/` (`WO-27.1`; `2` transient stack-scoped param aliases in `lib/RideExport/TCXGenerator.hpp:39,46` + `1` in `framework/`); **`0` Arduino `String` usages** in `lib/`/`src/` (`WO-27.2`); **`0` bare `new`** in `lib/`/`src/`/`tools/` (`tools/ble-test/control-peripheral/src/main.cpp` fixed, disclosed unbuilt by 3 main envs); **`0` `containsKey`** hits; `extern_global_state`: `1` guarded native test stub (`src/Ble/FTMSServer.cpp:52`, `#ifdef UNIT_TEST extern uint32_t millis();`). |
| **D3** | **Framework Best Practices** | **PASS** *(1 facade note)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | `facade_completeness: PASS (0 hits)` (`#include "AppFoundation.h"` in [`src/main.cpp`](../src/main.cpp) and domain headers; documented `WO-27.2` exception: `src/Ble/FTMSServer.hpp:43` includes `interfaces/ITickable.hpp` to avoid `AppFoundation.h` -> `Arduino.h` native stub clash). `app.setWifiPreconditionRole(PreconditionRole::Operational)` and `liveFeed.setWebServerManager(&app.getWebServerManager())` wired before `app.begin(config)`; `!app.isOtaMaintenanceBoot()` consumer guard intact. `eventbus_thread_safety` (`ADVISORY`, `16` hits): **100% inside `framework/` (`0` hits in `lib/`/`src/`)**. |
| **D4** | **DRAM & Memory Budget** | **PASS** | 🟡 `MECHANICAL` + 🟢 `MEASURED` | Clean 3-env ESP32-S3 builds at `80d7826` (`xtensa-esp32s3-elf-size -A`, as `pio_size_report` returned `[ANALYSIS_ELF_MISMATCH]`): `ex3-waveshare-nano` static RAM **`67,924 B` (`20.73%` of `327,680 B`)**, `-diag` `68,196 B` (`20.81%`), `-rig` `68,124 B` (`20.79%`). Largest `.dram0` symbol: `OTAUpdateManager::fetchAndVerifyManifest_::manifestBuf` **`4,096 B` (`1.25%` < `10%`)**. Bench `v0.3.0-beta.6` 60 s soak ([`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)): flat `free_heap=8,329,571 B`, `dram=79,387 B`, **`dram_min=46,740 B`** (`3.1×` `15 KB` floor), `DataManager` HWM `10,604 / 12,288 B` (`86.3%` free). Bike-installed `0.3.0-beta.5` baseline (`4.65 d` uptime): `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`. |
| **D5** | **Security** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`. `24` `AuthManager::checkPortalAuth()` call sites across `src/` REST routes (`SessionRoutes`, `UploadRoutes`, `DiagnosticsRoutes`, `CalibrationModule`); `0` `/api/echenon/rig/` HTTP routes; RSA-2048 (`include/publicKey.hpp`) + SHA-256 + `SECURITY_VERSION=1` + Gate 3 `esp_app_desc_t.version` OTA verification intact. |
| **D6** | **Web Portal & Design System** | **PASS** *(token fallback note)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` *(baseline)* | `missing_aria_role: PASS (0 hits)`. `0` bare `#hex` colors in `web/*.js` (all `9` `web/*.js` hits reported by `release-audit-checks.sh` are `var(--token, #hex)` fallbacks; intentional literal hex only in standalone `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg`). Read-only `0.3.0-beta.5` HTTP `200` on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, `/upload_settings.js`. |
| **D7** | **Build Integrity & Test Coverage** | **PASS** *(note unbuilt tool)* | 🟡 `MECHANICAL` | **`281 / 281`** native unit tests pass across `33` test suites (`22` `test_*.cpp` files, `pio test -e native --verbose`, `test_build_src = yes`). Clean 3-env ESP32-S3 builds at `80d7826` (`ex3-waveshare-nano` `firmware.bin` `1,935,152 B`; `-diag` `1,950,176 B` after `WO-27.6` fixed `TWO_PI` -> `TWO_PI_F`; `-rig` `1,942,640 B`). Clean-clone `espressif/esp-dl >=3.3.12,<3.3.16` pinned in [`src/idf_component.yml`](../src/idf_component.yml). *Disclosed:* `tools/ble-test/control-peripheral` is outside the 3 main ESP32-S3 envs. |
| **D8** | **Parallel Mechanism Detection** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `stale_lib_deps: PASS (0 hits)`; `duplicate_driver_registration` (`ADVISORY`, `3` expected per-peripheral registrations). `PR-25` removed duplicate mDNS init (`WO-25.2`) and orphaned portal assets (`WO-25.1`); `PR-26` extracted `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/` and deduplicated uploader HTTP/secret adapters (`EspUploaderHttpClient`, `KeyManagerSecretStore`). Reuses `framework/` `EncoderModule`, `BLEManager`, `PreconditionEngine`, `TimeManager`, `DataManager`, `MCPServer`, `OTAUpdateManager`, and `WebServerManager`. |
| **D9** | **Config Shadowing** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `config_overrides_enumeration` (`ADVISORY`, `11` intentional overrides). Verified across all 3 generated `sdkconfig.ex3-waveshare-nano*` files: `CONFIG_SPIRAM=y`, `CONFIG_ESP_WIFI_11KV_SUPPORT=y`, `CONFIG_LWIP_MAX_SOCKETS=16`, and `CONFIG_MDNS_*` enabled. `PR-25` (`WO-25.2`) removed root `sdkconfig.defaults` shadowing and `-include src/echenon/LiveFeed.h` force-include from `platformio.ini`. |
| **D10** | **Breaking Change & Migration** | **PASS** *(bench `beta.6` verified; bike OTA owner-gated)* | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🟢 `MEASURED` | Partition table ([`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv)) unchanged (`app0`/`app1` `6 MB` each); `0.3.0-beta.4 -> 0.3.0-beta.5` signed Push-OTA verified in `WO-24.3`. Bench `v0.3.0-beta.6` (`70fd884`) flash + LittleFS + 12-slot `ConfigManifest` + `OTAUpdateManager` bless (`Security version updated: 0 -> 1`) + 60 s soak verified in [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md). Bike-installed `3C:0F:02:DE:72:24` OTA upgrade + clean-build `esp_app_desc_t.version` check noted for owner `v1.0.0` release gate. |

> [!NOTE]
> **Evidence Grading Disclosure:** No dimension is graded solely from `🔴 JUDGED` evidence. Static compliance, native tests (`281/281`), and 3-env ESP32-S3 builds (`80d7826`) are `🟡 MECHANICAL` / `🟠 TRACED`. Runtime telemetry is `🟢 MEASURED` on both the **bench `v0.3.0-beta.6` Nano** (`80:65:99:A1:8E:90`, Setup AP offline mode, 60 s soak — [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)) and the **bike-installed `0.3.0-beta.5` baseline** (`3C:0F:02:DE:72:24`, `<device-lan-ip>`, uptime `401,919 s`); LAN HTTP/mDNS/OTA validation on the bike-installed board remains separate for the owner `v1.0.0` release gate.

---

## 3. Detailed Per-Dimension Findings & Analysis

### Dimension 1 — Documentation & House Style (`PASS`, minor exemptions)

- **Authored File Count, SPDX & `Exported` Headers (`🟡 MECHANICAL`):** All `72` authored C++ files (`19` under `lib/`, `53` under `src/`) carry both `SPDX-License-Identifier: Apache-2.0` and `Exported` header blocks (`0` missing across both greps).
- **`TAG` Standardization (`🟡 MECHANICAL`):** All `12` `TAG` definitions (`RideStore`, `BikeSensorModule`, `HRMRepeater`, `FTMSServer`, `HRMClient`, `CalibrationModule`, `SignalLogger`, `StravaUploader`, `WahooUploader`, `IntervalsIcuUploader`, `SessionManager`, `RidePersistence`) use `static constexpr const char* TAG = "<ClassName>";`; `tag_mismatch: PASS (0 hits)`.
- **Script Findings Separated by Scope (`🟡 MECHANICAL` + `🟠 TRACED`):**
  - `missing_doxygen` (`35` hits): `34` in `framework/` + `1` false positive in [`src/Diagnostics/DiagnosticsRoutes.hpp:130`](../src/Diagnostics/DiagnosticsRoutes.hpp#L128-L131) (`/** @brief ... */` sits directly above `#ifndef UNIT_TEST`, tripping the script's `awk` heuristic).
  - `undocumented_constants` (`5` hits): `4` in `framework/` + `1` in [`src/Ble/FTMSServer.hpp:55`](../src/Ble/FTMSServer.hpp#L55) (`#define FTMS_STUB_CONTROL_POINT 0`, pre-processor guard default).
  - `directory_file_mismatch` (`5` hits): `lib/BleCodecs/`, `lib/PowerModel/`, `lib/RideExport/`, `lib/SignalMath/`, `lib/UploadCore/` — expected exemption for multi-header pure domain libraries introduced in `PR-26`.
  - `member_naming` (`222` script hits): manual regex audit totals `139 + 92 = 231` raw pattern hits (`139` across `40` `framework/` headers + `92` across `14` Echenon `.hpp` files; the manual regex is slightly broader than the script's `222` hits). Echenon hits are POD DTO / wire structs such as `FTMSData`, `HREvents`, `HRParsing`, `PowerTable`, `RideStore`, `SignalLogic`, `UploadTransport`, and config/DTO structs in `RecalibrationUI`, `DiagnosticsModule`, `RidePersistence`, `SessionManager`, `SessionRoutes`, `UploadQueue`, `UploadRoutes` using spec/wire `snake_case`, while class private members use `_camelCase`.

### Dimension 2 — Coding Discipline & Encapsulation (`PASS`, documented exemptions)

- **Zero-Hit Hard Gates (`🟡 MECHANICAL`):** `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, and `law_of_demeter` all report **`PASS (0 hits)`**.
- **`std::function` (`GRAVE-05`, `🟡 MECHANICAL` + `🟠 TRACED`):** `WO-27.1` eliminated all `11` stored `std::function` class members across `IntervalsIcuUploader`, `StravaUploader`, `WahooUploader`, `UploadQueue`, and `SessionManager` (replaced with C function pointers + `void* ctx`). Remaining `3` script hits: `1` in `framework/modules/DataManager/DataManager.hpp:333` and `2` transient stack-scoped parameter aliases in [`lib/RideExport/TCXGenerator.hpp:39,46`](../lib/RideExport/TCXGenerator.hpp#L39-L46) (`WriteChunkFn`, `DeadlineCheckFn`, annotated `// GRAVE-05:`). **`0` stored `std::function` members in `lib/` or `src/`.**
- **Arduino `String` Elimination (`🟡 MECHANICAL`):** `WO-27.2` replaced all `32` Arduino `String` usages across `src/` with `std::string` (cold paths) or fixed `char[]` + `snprintf` (hot paths). Targeted grep returns **`0` hits** in `lib/` and `src/`.
- **Bare `new` & `containsKey` (`🟡 MECHANICAL`):** `0` bare `new` without `std::nothrow` in `lib/`, `src/`, or `tools/` (`tools/ble-test/control-peripheral/src/main.cpp` fixed in `WO-27.2`; disclosed as NOT built by the 3 main ESP32-S3 envs). `0` deprecated ArduinoJson v7 `containsKey` hits.
- **Guarded `extern` (`🟡 MECHANICAL` + `🟠 TRACED`):** `extern_global_state` flags `1` hit at [`src/Ble/FTMSServer.cpp:52`](../src/Ble/FTMSServer.cpp#L47-L54) (`extern uint32_t millis();`), strictly guarded under `#else` / `#ifdef UNIT_TEST` for native host tests.
- **`tick_heap_allocation` (`ADVISORY`, `🟡 MECHANICAL` + `🟠 TRACED`):** `60` total files (`42` in `framework/`, `17` in `lib/`/`src/`, `1` in `tools/ble-test/control-peripheral/src/main.cpp`) reflecting cold-path `std::string`/`std::vector`/REST/setup helpers rather than `tick()` hot paths.
- **Pre-existing Behavioral Follow-Up (`🟠 TRACED`, carried over from `PR-26`):** [`src/Sensors/BikeSensorModule.cpp:240`](../src/Sensors/BikeSensorModule.cpp#L216-L241) passes literal `false` for `calibrated` (`posDone`) in the `#else` (`!WITH_SESSION`) branch when calling `_liveFeed->tick(...)`. Non-blocking for production builds (where `WITH_SESSION` is defined), tracked as a minor follow-up.

### Dimension 3 — Framework Best Practices (`PASS`, 1 facade note)

- **Facade Hygiene (`🟡 MECHANICAL` + `🟠 TRACED`):** `facade_completeness: PASS (0 hits)`. `WO-27.2` routed framework interface includes through `#include "AppFoundation.h"`. Documented exception: [`src/Ble/FTMSServer.hpp:43`](../src/Ble/FTMSServer.hpp#L43) includes `interfaces/ITickable.hpp` directly (paired with the `#ifdef UNIT_TEST` `millis()` stub at `FTMSServer.cpp:52`) to avoid pulling `Arduino.h` via `AppFoundation.h` into native unit tests.
- **Lifecycle & Maintenance Boot (`🟠 TRACED`):** `app.setWifiPreconditionRole(PreconditionRole::Operational)` and `liveFeed.setWebServerManager(&app.getWebServerManager())` remain wired prior to `app.begin(config)`; consumer post-begin initialization stays guarded by `if (!app.isOtaMaintenanceBoot())`.
- **EventBus Thread Safety (`ADVISORY`, `🟡 MECHANICAL`):** All `16` `eventbus_thread_safety` hits are inside `framework/` (**`0` hits in `lib/` or `src/`**).

### Dimension 4 — DRAM & Memory Budget (`PASS`)

- **Clean 3-Env ESP32-S3 Builds at `80d7826` (`🟡 MECHANICAL`):** `pio_clean` + `pio_build` via `pio-antigravity_pio` MCP (`pio_size_report` returned `[ANALYSIS_ELF_MISMATCH]`, so sections and symbols were measured directly via `xtensa-esp32s3-elf-size -A` and `xtensa-esp32s3-elf-nm`):

| Environment | Static RAM (`327,680 B` max) | `.dram0.data` | `.dram0.bss` | `.iram0.text` | `.flash.text` | `.flash.rodata` | Flash Reported | `firmware.bin` |
|---|---:|---:|---:|---:|---:|---:|---:|---:|
| `ex3-waveshare-nano` | **`67,924 B`** (`20.73%`) | `20,460 B` | `47,464 B` | `118,115 B` | `1,363,500 B` | `431,652 B` | **`1,934,755 B`** | **`1,935,152 B`** |
| `ex3-waveshare-nano-diag` | **`68,196 B`** (`20.81%`) | — | — | — | — | — | **`1,949,779 B`** | **`1,950,176 B`** |
| `ex3-waveshare-nano-rig` | **`68,124 B`** (`20.79%`) | — | — | — | — | — | **`1,942,243 B`** | **`1,942,640 B`** |

- **Top `.dram0` Symbols (`ex3-waveshare-nano`, `xtensa-esp32s3-elf-nm`, `🟡 MECHANICAL`):**

| Rank | Symbol Name | Size (Bytes) | % of `327,680 B` DRAM | Threshold (`< 10%`) |
|---|---|---:|---:|:---:|
| 1 | `OTAUpdateManager::fetchAndVerifyManifest_::manifestBuf` | `4,096 B` | `1.25%` | PASS |
| 2 | `g_cnxMgr` | `4,040 B` | `1.23%` | PASS |
| 3 | `app` | `3,604 B` | `1.10%` | PASS |
| 4 | `Redactor::instance()::_instance` | `3,172 B` | `0.97%` | PASS |
| 5 | `port_IntStack` | `3,072 B` | `0.94%` | PASS |
| 6 | `bikeSensorModule` | `2,144 B` | `0.65%` | PASS |
| 7 | `otaManager` | `1,728 B` | `0.53%` | PASS |

- **Bench `v0.3.0-beta.6` 60 s Soak Telemetry (`80:65:99:A1:8E:90`, Setup AP offline mode, `🟢 MEASURED`):**
  - Full report: [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md) (`7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`).
  - Post-boot heap: `free: 8,587,503 B`, `min-free: 8,546,604 B`, `dram_free: 201,595 B`, `dram_max_block: 118,784 B`, `psram_free: 8,385,928 B`.
  - `30 s` / `60 s` steady soak: `free_heap` flat at `8,329,571 B`, `dram` flat at `79,387 B`, `dram_min: 47,048 B` (`30 s`) → **`46,740 B` (`60 s`, `3.1×` the `15 KB` floor)**, `DataManager` worker stack HWM `10,604 / 12,288 B` (`86.3%` free), `0` crashes/panics/WDT resets/BLE queue drops.
- **Bike-Installed Live Baseline Telemetry (`0.3.0-beta.5` pre-`PR-25`/`PR-26`/`PR-27`, `3C:0F:02:DE:72:24`, `<device-lan-ip>`, `🟢 MEASURED`):**
  - `app0`, uptime `401,919 s` (4.65 days): `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`, `wifi_rssi: -49 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`.
  - Delta note vs `WO-24.5` (`186455eb`): `ex3-waveshare-nano` static RAM increased `+220 B` (`67,704 -> 67,924 B`) and `firmware.bin` increased `+15,728 B` (`1,919,424 -> 1,935,152 B`). Bike-installed `heap_min_free` under LAN STA + active rides will be confirmed after the owner deploys `v1.0.0` / signed OTA.

### Dimension 5 — Security (`PASS`)

- `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`.
- `24` `AuthManager::checkPortalAuth()` call sites guard REST routes in `src/`. `0` `/api/echenon/rig/` HTTP routes. RSA-2048 (`include/publicKey.hpp`) + SHA-256 + `SECURITY_VERSION=1` + Gate 3 `esp_app_desc_t.version` OTA verification remain active.

### Dimension 6 — Web Portal & Design System (`PASS`, token fallback note)

- `missing_aria_role: PASS (0 hits)`.
- `grep -rnE "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms **`0` bare `#hex` colors** in `web/*.js`; literal hex exists only in standalone `web/ride.html` (`:root`/`<meta>`), `web/manifest.json`, and `web/favicon.svg`. All `9` `web/*.js` files flagged by `release-audit-checks.sh` (`hardcoded_hex_color: 244` total including `9` `framework/` files) use `var(--token, #hex)` fallbacks.
- Read-only `0.3.0-beta.5` HTTP `200` verified on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, and `/upload_settings.js`.

### Dimension 7 — Build Integrity & Test Coverage (`PASS`, unbuilt bench tool noted)

- **Native Unit Tests (`🟡 MECHANICAL`):** **`281 / 281 PASSED`** across `33` test suites (`22` `test_*.cpp` files under `test/test_native/`, `pio test -e native --verbose`, with `test_build_src = yes` enabled in `PR-26` `WO-26.6`).
- **Clean-Clone Build Pin (`PR-25`, `WO-25.4`/`WO-25.5`):** [`src/idf_component.yml`](../src/idf_component.yml) pins `espressif/esp-dl: ">=3.3.12,<3.3.16"` for `esp32s3`/`esp32p4` to prevent clean-clone IDF Component Manager breakage.
- **3-Env Build Macro Collision Fixed (`WO-27.6`):** Renamed `TWO_PI` -> `TWO_PI_F` in `src/Ble/HRSynthetic.cpp` (`80d7826`) so `ex3-waveshare-nano-diag` builds cleanly alongside Arduino `Arduino.h`.
- **Unbuilt Tool Disclosure:** [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT built by the 3 main ESP32-S3 envs; its `new (std::nothrow)` fix (`WO-27.2`) is statically inspected only.

### Dimension 8 — Parallel Mechanism Detection (`PASS`)

- `stale_lib_deps: PASS (0 hits)`; `duplicate_driver_registration` (`ADVISORY`, `3` expected per-peripheral registrations).
- `PR-25` deduplicated mDNS initialization (`WO-25.2`) and removed orphaned portal assets (`WO-25.1`). `PR-26` extracted pure host-testable domain libraries into `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/`, split `SessionOverlay` into `src/Session/SessionRoutes.{hpp,cpp}` and `src/Upload/UploadRoutes.{hpp,cpp}`, decomposed `EchenonModule` into `src/Sensors/BikeSensorModule.{hpp,cpp}` and `src/Calibration/CalibrationModule.{hpp,cpp}`, and deduplicated uploader HTTP/secret plumbing into `EspUploaderHttpClient` and `KeyManagerSecretStore`.

### Dimension 9 — Config Shadowing (`PASS`)

- `config_overrides_enumeration` (`ADVISORY`, `11` intentional overrides).
- `PR-25` (`WO-25.2`) removed root `sdkconfig.defaults` shadowing and removed the `-include src/echenon/LiveFeed.h` force-include from [`platformio.ini`](../platformio.ini).
- All 3 generated `sdkconfig.ex3-waveshare-nano*` files confirm `CONFIG_SPIRAM=y`, `CONFIG_ESP_WIFI_11KV_SUPPORT=y`, `CONFIG_LWIP_MAX_SOCKETS=16`, and `CONFIG_MDNS_*` enabled.

### Dimension 10 — Breaking Change & Migration (`PASS`, bench verified; bike OTA owner-gated)

- [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) unchanged (`app0`/`app1` `6 MB` each).
- Prior `0.3.0-beta.4 -> 0.3.0-beta.5` signed Push-OTA upgrade boot verified on hardware (`WO-24.3`).
- **Bench `v0.3.0-beta.6` verified (`70fd884`, `🟢 MEASURED`):** Full firmware + LittleFS upload succeeded on bench Nano (`80:65:99:A1:8E:90`); `OTAUpdateManager` blessed the app (`Security version updated: 0 -> 1`, `Active -> Golden` snapshot for 12 slots); `ConfigManifest` initialized 12 slots cleanly; 60 s soak passed with zero faults ([`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)).
- **Owner-gated `v1.0.0` release items:**
  1. **Clean build before signed OTA cut:** Incremental `pio_build` on `v0.3.0-beta.6` left `esp_app_desc_t.version` at `0.3.0-beta.5` (while `Application` banner printed `v0.3.0-beta.6`). Run `pio_clean` + `pio_build` before cutting signed `v1.0.0` OTA binaries so Gate 3 `esp_app_desc_t.version` matches the tag.
  2. **Bike-installed board upgrade:** Bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, LAN `<device-lan-ip>`) remains on `0.3.0-beta.5` until the owner runs signed OTA or USB flash; LAN HTTP, `echenon.local` mDNS (`PR-25`), portal routes, `/ws/echenon/live`, and live OTA check on that unit remain separate from the bench Setup AP soak.

---

## 4. `release-audit-checks.sh` Execution Summary (`80d7826`)

Command: `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` (`25` total checks: `18` `PASS`, `7` `FAIL` / `ADVISORY` buckets; line 21 checks `esp32-app-foundation/.git` instead of `framework/.git`, so hits are separated manually):

| Check | Script Status | Hits | Attribution (`framework/` vs Echenon) | Audit Disposition |
|---|---|---:|---|---|
| `missing_file_header`, `tag_mismatch`, `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, `law_of_demeter`, `facade_completeness`, `committed_secrets`, `set_insecure_usage`, `key_manager_bypass`, `missing_aria_role`, `stale_lib_deps` | `PASS` | `0` | Clean across both `framework/` and Echenon | **PASS** |
| `missing_doxygen` | `FAIL` | `35` | `34` `framework/` + `1` false positive in `src/Diagnostics/DiagnosticsRoutes.hpp:130` (`@brief` precedes `#ifndef UNIT_TEST`) | Non-blocking (upstream + script heuristic) |
| `undocumented_constants` | `FAIL` | `5` | `4` `framework/` + `1` `src/Ble/FTMSServer.hpp:55` (`#define FTMS_STUB_CONTROL_POINT 0`) | Minor exemption |
| `directory_file_mismatch` | `FAIL` | `5` | `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/` | Expected multi-header pure domain libraries |
| `member_naming` | `FAIL` | `222` | Manual regex audit: `139 + 92 = 231` (`139` `framework/` + `92` across `14` `lib/`/`src/` `.hpp` files, POD DTO / wire structs) | Expected POD DTO `snake_case`; class privates use `_camelCase` |
| `extern_global_state` | `FAIL` | `1` | `src/Ble/FTMSServer.cpp:52` (`#ifdef UNIT_TEST extern uint32_t millis();`) | Intentional native test stub |
| `std_function_member` | `FAIL` | `3` | `1` `framework/modules/DataManager/DataManager.hpp:333` + `2` transient aliases in `lib/RideExport/TCXGenerator.hpp:39,46` | **`0` stored `std::function` members in `lib/`/`src/`** |
| `hardcoded_hex_color` | `FAIL` | `244` | `9` `framework/` files + `9` `web/*.js` files (`var(--token, #hex)` fallbacks) | `0` bare `#hex` in `web/*.js` |
| `tick_heap_allocation` | `ADVISORY` | `60` | `42` `framework/` + `17` `lib/`/`src/` + `1` `tools/` | Cold-path helpers (`0` defects identified) |
| `eventbus_thread_safety` | `ADVISORY` | `16` | **100% `framework/`** (`0` hits in `lib/`/`src/`) | Non-blocking (upstream submodule) |
| `duplicate_driver_registration` | `ADVISORY` | `3` | Expected per-peripheral registrations | Reviewed & cleared |
| `config_overrides_enumeration` | `ADVISORY` | `11` | Intentional board/app overrides | Reviewed & cleared |

---

## 5. Verdict & Remaining Gate Before `v1.0.0` Tag

**Verdict: `PASS` (Bench `v0.3.0-beta.6` verified; clean rebuild required before owner-gated `v1.0.0` signed OTA cut).**

- **Ready:** `PR-25 -> PR-26 -> PR-27` code tree (`80d7826` / tagged `v0.3.0-beta.6` at `70fd884`), `281/281` native tests (`33` suites, `test_build_src = yes`), clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`), static DRAM budget (`20.73%`), bench Nano (`80:65:99:A1:8E:90`) firmware + LittleFS flash and 60 s Setup AP soak (`dram_min=46,740 B`, flat `free_heap=8,329,571 B`, `0` faults — [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)), `0` stored `std::function` members, `0` Arduino `String`, `0` bare `new`, `0` `containsKey`, `72/72` SPDX + `Exported` headers, `12/12` `TAG` standardization, and clean `sdkconfig` verification.
- **Owner-gated steps for `v1.0.0` tag / `deploy_release.py`:**
  1. Run a **clean build** (`pio_clean` + `pio_build`) before cutting signed `v1.0.0` OTA binaries so Gate 3 `esp_app_desc_t.version` matches the release tag (the incremental `v0.3.0-beta.6` bench build left `esp_app_desc_t.version` at `0.3.0-beta.5`).
  2. Deploy signed OTA or USB flash onto the bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, LAN `<device-lan-ip>`, currently on `0.3.0-beta.5`) and verify LAN HTTP, `echenon.local` mDNS, portal routes, `/ws/echenon/live`, BLE (`0x1826`/`0x180D`), `heap_min_free`, and OTA check in STA mode.
  3. Non-blocking backlog: `src/Sensors/BikeSensorModule.cpp:240` `!WITH_SESSION` literal `false`, `src/Ble/FTMSServer.hpp:55` inline comment, and upstream `framework/` `release-audit-checks.sh` line 21 (`framework/.git`).
