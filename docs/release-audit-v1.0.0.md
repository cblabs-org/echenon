# Release Audit Report — Echenon `v1.0.0` Release Readiness

## 1. Release Metadata & Candidate Summary

| Field | Value |
|---|---|
| **Application** | Echenon (`cblabs-org/echenon`) |
| **Target Release Tag** | `v1.0.0` *(Owner-gated per [`.agents/rules/03-versioning.md`](../.agents/rules/03-versioning.md); latest hardware-verified pre-release tag: `0.3.0-beta.5` at `WO-24.5` commit `186455eb`; open beta series `v0.3.0-beta.5 -> v0.3.0-beta.6` **not yet tagged or flashed**)* |
| **Evaluated Firmware Tree** | `PR-25` (`20009ed`) → `PR-26` (`01dec46`) → `PR-27` firmware commit **`80d7826`** (`WO-27.1` `2d8c929` → `WO-27.2` `4641a46` → `WO-27.3` `22142c3` → `WO-27.4` `d41fa04` → `WO-27.6` `80d7826`) *(note: `WO-27.5` adds docs-only commits atop `80d7826` per Rule 03)* |
| **Framework Submodule** | [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) `@ v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`, **Public**: `isPrivate: false`; closes `#344`, `#238`, `#345`, `#346`, `#353`) |
| **Platform Toolchain** | `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`, `espressif/esp-dl >=3.3.12,<3.3.16` pinned in [`src/idf_component.yml`](../src/idf_component.yml)) |
| **Date** | `2026-12-20` |
| **Audit Mode** | Consumer Application Compliance & Stable Release Quality Gate (`v1.0.0` Re-Audit post-`PR-25` / `PR-26` / `PR-27`) |
| **Target Hardware** | v1 Passive Tap Board / Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, `um_nanos3`, ESP32-S3R8 — 16 MB Flash, 8 MB Octal PSRAM) |
| **Build Environments** | `ex3-waveshare-nano` (production), `ex3-waveshare-nano-diag` (signal logger + synthetic HR), `ex3-waveshare-nano-rig` (calibration rig), `native` (host unit test suite). *Note: [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT compiled by the 3 main ESP32-S3 envs.* |
| **`WITH_OTA` Status** | **Enabled (`-D WITH_OTA`, `-DSECURITY_VERSION=1`, `BootMode::OtaMaintenance`)** — Verified end-to-end on `0.3.0-beta.5` in `PR-23` Track 3 ([`pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)) and `WO-24.3` ([`pr24-v1-release-readiness.md`](measurements/phase3/evidence/pr24-v1-release-readiness.md)); **not yet re-flashed for `v0.3.0-beta.6` (`80d7826`)** |
| **🟢 MEASURED Hardware Status (`v0.3.0-beta.6` NOT flashed)** | **Read-only live baseline from installed `ex3-waveshare-nano` (`192.168.20.186`, `0.3.0-beta.5`, `app0`, uptime `401,919 s` / 4.65 days):** `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`, `wifi_rssi: -49 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`. HTTP `200` on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, `/upload_settings.js`. `dns-sd -t 2 -G v4 echenon.local` returned no response (expected on `0.3.0-beta.5` pre-`PR-25`). **Pause reason:** `ex3-waveshare-nano` (`wifi_mac: 3C:0F:02:DE:72:24`) is NOT attached via USB on this host (attached USB JTAG/serial ESP32-S3 `80:65:99:A0:DA:70` on `/dev/cu.usbmodem1101` is a different board actively leased by another `pio-antigravity` process, `PID 83624`, since `2026-12-20T14:51:36Z`; `/dev/cu.usbserial-5AA70033491` returned `0` bytes). `deploy_release.py` is owner-gated per Rule 03. |
| **Overall Audit Verdict** | **`CONDITIONAL PASS` (awaiting `v0.3.0-beta.6` on-device flash/soak or owner waiver before `v1.0.0` tag)** |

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
| **D4** | **DRAM & Memory Budget** | **PASS** *(static; `beta.6` runtime pending)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` *(baseline)* | Clean 3-env ESP32-S3 builds at `80d7826` (`xtensa-esp32s3-elf-size -A`, as `pio_size_report` returned `[ANALYSIS_ELF_MISMATCH]`): `ex3-waveshare-nano` static RAM **`67,924 B` (`20.73%` of `327,680 B`)**, `-diag` `68,196 B` (`20.81%`), `-rig` `68,124 B` (`20.79%`). Largest `.dram0` symbol: `OTAUpdateManager::fetchAndVerifyManifest_::manifestBuf` **`4,096 B` (`1.25%` < `10%`)**. Read-only `0.3.0-beta.5` baseline (`4.65 d` uptime): `heap_free: 68,455 B`, `heap_min_free: 23,952 B` (`> 15 KB` floor), `psram_free: 8,248,492 B`. |
| **D5** | **Security** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`. `24` `AuthManager::checkPortalAuth()` call sites across `src/` REST routes (`SessionRoutes`, `UploadRoutes`, `DiagnosticsRoutes`, `CalibrationModule`); `0` `/api/echenon/rig/` HTTP routes; RSA-2048 (`include/publicKey.hpp`) + SHA-256 + `SECURITY_VERSION=1` + Gate 3 `esp_app_desc_t.version` OTA verification intact. |
| **D6** | **Web Portal & Design System** | **PASS** *(token fallback note)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` *(baseline)* | `missing_aria_role: PASS (0 hits)`. `0` bare `#hex` colors in `web/*.js` (all `9` `web/*.js` hits reported by `release-audit-checks.sh` are `var(--token, #hex)` fallbacks; intentional literal hex only in standalone `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg`). Read-only `0.3.0-beta.5` HTTP `200` on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, `/upload_settings.js`. |
| **D7** | **Build Integrity & Test Coverage** | **PASS** *(note unbuilt tool)* | 🟡 `MECHANICAL` | **`281 / 281`** native unit tests pass across `33` test suites (`22` `test_*.cpp` files, `pio test -e native --verbose`, `test_build_src = yes`). Clean 3-env ESP32-S3 builds at `80d7826` (`ex3-waveshare-nano` `firmware.bin` `1,935,152 B`; `-diag` `1,950,176 B` after `WO-27.6` fixed `TWO_PI` -> `TWO_PI_F`; `-rig` `1,942,640 B`). Clean-clone `espressif/esp-dl >=3.3.12,<3.3.16` pinned in [`src/idf_component.yml`](../src/idf_component.yml). *Disclosed:* `tools/ble-test/control-peripheral` is outside the 3 main ESP32-S3 envs. |
| **D8** | **Parallel Mechanism Detection** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `stale_lib_deps: PASS (0 hits)`; `duplicate_driver_registration` (`ADVISORY`, `3` expected per-peripheral registrations). `PR-25` removed duplicate mDNS init (`WO-25.2`) and orphaned portal assets (`WO-25.1`); `PR-26` extracted `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/` and deduplicated uploader HTTP/secret adapters (`EspUploaderHttpClient`, `KeyManagerSecretStore`). Reuses `framework/` `EncoderModule`, `BLEManager`, `PreconditionEngine`, `TimeManager`, `DataManager`, `MCPServer`, `OTAUpdateManager`, and `WebServerManager`. |
| **D9** | **Config Shadowing** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `config_overrides_enumeration` (`ADVISORY`, `11` intentional overrides). Verified across all 3 generated `sdkconfig.ex3-waveshare-nano*` files: `CONFIG_SPIRAM=y`, `CONFIG_ESP_WIFI_11KV_SUPPORT=y`, `CONFIG_LWIP_MAX_SOCKETS=16`, and `CONFIG_MDNS_*` enabled. `PR-25` (`WO-25.2`) removed root `sdkconfig.defaults` shadowing and `-include src/echenon/LiveFeed.h` force-include from `platformio.ini`. |
| **D10** | **Breaking Change & Migration** | **CONDITIONAL** *(awaiting `beta.6` flash)* | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🟢 `MEASURED` *(baseline)* | Partition table ([`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv)) unchanged (`app0`/`app1` `6 MB` each); `0.3.0-beta.4 -> 0.3.0-beta.5` signed Push-OTA verified in `WO-24.3`. However, **`v0.3.0-beta.6` (`80d7826`) has NOT yet been tagged or flashed onto `ex3-waveshare-nano`** (`3C:0F:02:DE:72:24` not USB-attached; `dns-sd` mDNS fix from `PR-25` unverified on hardware). |

> [!NOTE]
> **Evidence Grading Disclosure:** No dimension is graded solely from `🔴 JUDGED` evidence. Static compliance, native tests (`281/281`), and 3-env ESP32-S3 builds (`80d7826`) are `🟡 MECHANICAL` / `🟠 TRACED`. Hardware telemetry is `🟢 MEASURED` **only** for the live `0.3.0-beta.5` baseline (`192.168.20.186`, uptime `401,919 s`); `v0.3.0-beta.6` (`80d7826`) on-device flash/soak validation remains pending.

---

## 3. Detailed Per-Dimension Findings & Analysis

### Dimension 1 — Documentation & House Style (`PASS`, minor exemptions)

- **Authored File Count, SPDX & `Exported` Headers (`🟡 MECHANICAL`):** All `72` authored C++ files (`19` under `lib/`, `53` under `src/`) carry both `SPDX-License-Identifier: Apache-2.0` and `Exported` header blocks (`0` missing across both greps).
- **`TAG` Standardization (`🟡 MECHANICAL`):** All `12` `TAG` definitions (`RideStore`, `BikeSensorModule`, `HRMRepeater`, `FTMSServer`, `HRMClient`, `CalibrationModule`, `SignalLogger`, `StravaUploader`, `WahooUploader`, `IntervalsIcuUploader`, `SessionManager`, `RidePersistence`) use `static constexpr const char* TAG = "<ClassName>";`; `tag_mismatch: PASS (0 hits)`.
- **Script Findings Separated by Scope (`🟡 MECHANICAL` + `🟠 TRACED`):**
  - `missing_doxygen` (`35` hits): `34` in `framework/` + `1` false positive in [`src/Diagnostics/DiagnosticsRoutes.hpp:130`](../src/Diagnostics/DiagnosticsRoutes.hpp#L128-L131) (`/** @brief ... */` sits directly above `#ifndef UNIT_TEST`, tripping the script's `awk` heuristic).
  - `undocumented_constants` (`5` hits): `4` in `framework/` + `1` in [`src/Ble/FTMSServer.hpp:55`](../src/Ble/FTMSServer.hpp#L55) (`#define FTMS_STUB_CONTROL_POINT 0`, pre-processor guard default).
  - `directory_file_mismatch` (`5` hits): `lib/BleCodecs/`, `lib/PowerModel/`, `lib/RideExport/`, `lib/SignalMath/`, `lib/UploadCore/` — expected exemption for multi-header pure domain libraries introduced in `PR-26`.
  - `member_naming` (`222` script hits): separated via regex audit into `139` hits across `40` `framework/` headers and `92` raw pattern hits across `14` Echenon `.hpp` files (POD DTO / wire structs such as `FTMSData`, `HREvents`, `HRParsing`, `PowerTable`, `RideStore`, `SignalLogic`, `UploadTransport`, and config/DTO structs in `RecalibrationUI`, `DiagnosticsModule`, `RidePersistence`, `SessionManager`, `SessionRoutes`, `UploadQueue`, `UploadRoutes` using spec/wire `snake_case`, while class private members use `_camelCase`).

### Dimension 2 — Coding Discipline & Encapsulation (`PASS`, documented exemptions)

- **Zero-Hit Hard Gates (`🟡 MECHANICAL`):** `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, and `law_of_demeter` all report **`PASS (0 hits)`**.
- **`std::function` (`GRAVE-05`, `🟡 MECHANICAL` + `🟠 TRACED`):** `WO-27.1` eliminated all `11` stored `std::function` class members across `IntervalsIcuUploader`, `StravaUploader`, `WahooUploader`, `UploadQueue`, and `SessionManager` (replaced with C function pointers + `void* ctx`). Remaining `3` script hits: `1` in `framework/modules/DataManager/DataManager.hpp:333` and `2` transient stack-scoped parameter aliases in [`lib/RideExport/TCXGenerator.hpp:39,46`](../lib/RideExport/TCXGenerator.hpp#L39-L46) (`WriteChunkFn`, `DeadlineCheckFn`, annotated `// GRAVE-05:`). **`0` stored `std::function` members in `lib/` or `src/`.**
- **Arduino `String` Elimination (`🟡 MECHANICAL`):** `WO-27.2` replaced all `32` Arduino `String` usages across `src/` with `std::string` (cold paths) or fixed `char[]` + `snprintf` (hot paths). Targeted grep returns **`0` hits** in `lib/` and `src/`.
- **Bare `new` & `containsKey` (`🟡 MECHANICAL`):** `0` bare `new` without `std::nothrow` in `lib/`, `src/`, or `tools/` (`tools/ble-test/control-peripheral/src/main.cpp` fixed in `WO-27.2`; disclosed as NOT built by the 3 main ESP32-S3 envs). `0` deprecated ArduinoJson v7 `containsKey` hits.
- **Guarded `extern` (`🟡 MECHANICAL` + `🟠 TRACED`):** `extern_global_state` flags `1` hit at [`src/Ble/FTMSServer.cpp:52`](../src/Ble/FTMSServer.cpp#L47-L54) (`extern uint32_t millis();`), strictly guarded under `#else` / `#ifdef UNIT_TEST` for native host tests.
- **`tick_heap_allocation` (`ADVISORY`, `🟡 MECHANICAL` + `🟠 TRACED`):** `60` total files (`42` in `framework/`, `17` in `lib/`/`src/`, `1` in `tools/ble-test/control-peripheral/src/main.cpp`) reflecting cold-path `std::string`/`std::vector`/REST/setup helpers rather than `tick()` hot paths.
- **Pre-existing Behavioral Follow-Up (`🟠 TRACED`, carried over from `PR-26`):** [`src/Sensors/BikeSensorModule.cpp:239`](../src/Sensors/BikeSensorModule.cpp#L216-L240) passes literal `false` for `calibrated` (`posDone`) in the `#else` (`!WITH_SESSION`) branch when calling `_liveFeed->tick(...)`. Non-blocking for production builds (where `WITH_SESSION` is defined), tracked as a minor follow-up.

### Dimension 3 — Framework Best Practices (`PASS`, 1 facade note)

- **Facade Hygiene (`🟡 MECHANICAL` + `🟠 TRACED`):** `facade_completeness: PASS (0 hits)`. `WO-27.2` routed framework interface includes through `#include "AppFoundation.h"`. Documented exception: [`src/Ble/FTMSServer.hpp:43`](../src/Ble/FTMSServer.hpp#L43) includes `interfaces/ITickable.hpp` directly (paired with the `#ifdef UNIT_TEST` `millis()` stub at `FTMSServer.cpp:52`) to avoid pulling `Arduino.h` via `AppFoundation.h` into native unit tests.
- **Lifecycle & Maintenance Boot (`🟠 TRACED`):** `app.setWifiPreconditionRole(PreconditionRole::Operational)` and `liveFeed.setWebServerManager(&app.getWebServerManager())` remain wired prior to `app.begin(config)`; consumer post-begin initialization stays guarded by `if (!app.isOtaMaintenanceBoot())`.
- **EventBus Thread Safety (`ADVISORY`, `🟡 MECHANICAL`):** All `16` `eventbus_thread_safety` hits are inside `framework/` (**`0` hits in `lib/` or `src/`**).

### Dimension 4 — DRAM & Memory Budget (`PASS`, static; `beta.6` runtime pending)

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

- **Live Baseline Telemetry (`0.3.0-beta.5` pre-`PR-25`/`PR-26`/`PR-27`, `192.168.20.186`, `🟢 MEASURED`):**
  - `app0`, uptime `401,919 s` (4.65 days): `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`, `wifi_rssi: -49 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`.
  - Delta note vs `WO-24.5` (`186455eb`): `ex3-waveshare-nano` static RAM increased `+220 B` (`67,704 -> 67,924 B`) and `firmware.bin` increased `+15,728 B` (`1,919,424 -> 1,935,152 B`). On-device `heap_min_free` for `80d7826` (`v0.3.0-beta.6`) remains unmeasured pending USB access.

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

### Dimension 10 — Breaking Change & Migration (`CONDITIONAL`)

- [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) unchanged (`app0`/`app1` `6 MB` each).
- Prior `0.3.0-beta.4 -> 0.3.0-beta.5` signed Push-OTA upgrade boot verified on hardware (`WO-24.3`).
- **Pending gate:** `v0.3.0-beta.6` (`80d7826`) has **NOT** been tagged or flashed onto `ex3-waveshare-nano` (`wifi_mac: 3C:0F:02:DE:72:24`) because the board is not USB-attached on this host (attached `/dev/cu.usbmodem1101` `80:65:99:A0:DA:70` is a different ESP32-S3 leased by another `pio-antigravity` process, `PID 83624`, since `2026-12-20T14:51:36Z`; `/dev/cu.usbserial-5AA70033491` returned `0` bytes). `dns-sd -t 2 -G v4 echenon.local` did not respond on `0.3.0-beta.5` (expected pre-`PR-25`); confirming mDNS, portal routes, WebSocket `/ws/echenon/live`, BLE (`0x1826`/`0x180D`), `heap_min_free`, and OTA check on `v0.3.0-beta.6` remains required before `v1.0.0` tagging (unless explicitly waived by the owner).

---

## 4. `release-audit-checks.sh` Execution Summary (`80d7826`)

Command: `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` (`25` total checks: `18` `PASS`, `7` `FAIL` / `ADVISORY` buckets; line 21 checks `esp32-app-foundation/.git` instead of `framework/.git`, so hits are separated manually):

| Check | Script Status | Hits | Attribution (`framework/` vs Echenon) | Audit Disposition |
|---|---|---:|---|---|
| `missing_file_header`, `tag_mismatch`, `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, `law_of_demeter`, `facade_completeness`, `committed_secrets`, `set_insecure_usage`, `key_manager_bypass`, `missing_aria_role`, `stale_lib_deps` | `PASS` | `0` | Clean across both `framework/` and Echenon | **PASS** |
| `missing_doxygen` | `FAIL` | `35` | `34` `framework/` + `1` false positive in `src/Diagnostics/DiagnosticsRoutes.hpp:130` (`@brief` precedes `#ifndef UNIT_TEST`) | Non-blocking (upstream + script heuristic) |
| `undocumented_constants` | `FAIL` | `5` | `4` `framework/` + `1` `src/Ble/FTMSServer.hpp:55` (`#define FTMS_STUB_CONTROL_POINT 0`) | Minor exemption |
| `directory_file_mismatch` | `FAIL` | `5` | `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/` | Expected multi-header pure domain libraries |
| `member_naming` | `FAIL` | `222` | `139` `framework/` + `92` raw regex matches across `14` `lib/`/`src/` `.hpp` files (POD DTO / wire structs) | Expected POD DTO `snake_case`; class privates use `_camelCase` |
| `extern_global_state` | `FAIL` | `1` | `src/Ble/FTMSServer.cpp:52` (`#ifdef UNIT_TEST extern uint32_t millis();`) | Intentional native test stub |
| `std_function_member` | `FAIL` | `3` | `1` `framework/modules/DataManager/DataManager.hpp:333` + `2` transient aliases in `lib/RideExport/TCXGenerator.hpp:39,46` | **`0` stored `std::function` members in `lib/`/`src/`** |
| `hardcoded_hex_color` | `FAIL` | `244` | `9` `framework/` files + `9` `web/*.js` files (`var(--token, #hex)` fallbacks) | `0` bare `#hex` in `web/*.js` |
| `tick_heap_allocation` | `ADVISORY` | `60` | `42` `framework/` + `17` `lib/`/`src/` + `1` `tools/` | Cold-path helpers (`0` defects identified) |
| `eventbus_thread_safety` | `ADVISORY` | `16` | **100% `framework/`** (`0` hits in `lib/`/`src/`) | Non-blocking (upstream submodule) |
| `duplicate_driver_registration` | `ADVISORY` | `3` | Expected per-peripheral registrations | Reviewed & cleared |
| `config_overrides_enumeration` | `ADVISORY` | `11` | Intentional board/app overrides | Reviewed & cleared |

---

## 5. Verdict & Remaining Gate Before `v1.0.0` Tag

**Verdict: `CONDITIONAL PASS` — awaiting `v0.3.0-beta.6` on-device flash/soak or explicit owner waiver before cutting the `v1.0.0` stable tag.**

- **Ready:** `PR-25 -> PR-26 -> PR-27` code tree (`80d7826`), `281/281` native tests (`33` suites, `test_build_src = yes`), clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`), static DRAM budget (`20.73%`), `0` stored `std::function` members, `0` Arduino `String`, `0` bare `new`, `0` `containsKey`, `72/72` SPDX + `Exported` headers, `12/12` `TAG` standardization, and clean `sdkconfig` verification.
- **Pending before owner-gated `v1.0.0` tag / `deploy_release.py`:** Attach `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`) or grant explicit owner waiver, tag/build/flash `v0.3.0-beta.6` (`80d7826`), and verify live boot, `echenon.local` mDNS, portal routes, `/ws/echenon/live`, BLE (`0x1826`/`0x180D`), `heap_min_free`, and OTA check on hardware. Follow-up backlog (non-blocking): `src/Sensors/BikeSensorModule.cpp:239` `!WITH_SESSION` literal `false`, `src/Ble/FTMSServer.hpp:55` inline comment, and upstream `framework/` `release-audit-checks.sh` line 21 (`framework/.git`).
