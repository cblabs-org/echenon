# Release Audit Report — Echenon `v1.0.0` Release Readiness

## 1. Release Metadata & Candidate Summary

| Field | Value |
|---|---|
| **Application** | Echenon (`cblabs-org/echenon`) |
| **Target Release Tag** | `v1.0.0` *(Owner-gated per [`.agents/rules/03-versioning.md`](../.agents/rules/03-versioning.md); latest hardware-verified pre-release tag: `0.3.0-beta.5` at `WO-24.5` commit `186455eb`)* |
| **Evaluated Tree** | `PR-24` (`WO-24.1` `333eeeca` → `WO-24.2` `8a8dbca6` → `WO-24.5` `186455eb` → `WO-24.3` `203a7e10` → `WO-24.4`) |
| **Framework Submodule** | [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) `@ v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`, **Public**: `isPrivate: false`; closes `#344`, `#238`, `#345`, `#346`, `#353`) |
| **Platform Toolchain** | `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`) |
| **Date** | `2026-12-15` |
| **Audit Mode** | Consumer Application Compliance & Stable Release Quality Gate (`v1.0.0`) |
| **Target Hardware** | v1 Passive Tap Board / Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, `um_nanos3`, ESP32-S3R8 — 16 MB Flash, 8 MB Octal PSRAM) |
| **Build Environments** | `ex3-waveshare-nano` (production), `ex3-waveshare-nano-diag` (signal logger + synthetic HR), `ex3-waveshare-nano-rig` (calibration rig), `native` (host unit test suite) |
| **`WITH_OTA` Status** | **Enabled (`-D WITH_OTA`, `-DSECURITY_VERSION=1`, `BootMode::OtaMaintenance`)** — Verified end-to-end across both `PR-23` Track 3 ([`pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)) and `WO-24.3` signed Push-OTA (`0.3.0-beta.4` `app1` → `0.3.0-beta.5` `app0`) + `#344` `POST /api/ota/check` / MCP `ota_check_now` ([`pr24-v1-release-readiness.md`](measurements/phase3/evidence/pr24-v1-release-readiness.md)) |
| **🟢 MEASURED Evidence** | **On-device `WO-24.3` E2E verification (`0.3.0-beta.5`, `app0`, `ex3-waveshare-nano`):** signed Push-OTA (`27.98 s`, `dram=168,951 B` in `UploadWindow`), `#353` `6/6` socket burst + `/ws/echenon/live` survival (`verify_353_lru.py`), `#346` `/api/app` + `7` gzipped assets (`0` `404`s, Chromium visual check), `#344` `POST /api/ota/check` + MCP `ota_check_now` (`HTTP 200`, zero panic), `#345` offline BLE (`0x1826`/`0x180D` + GATT `2AD2`/`2A37`/`2ACC`) across `233.9 s` router outage (`15/15` scans) & cold offline boot (`uptime=118 s`, `3/3` scans), and `#238` steady DRAM `70,491–73,887 B` (`heap_min_free` `39,828–40,828 B`, NTP `SYNCED`, `0` WDT/panics/dropped BLE events) |
| **Overall Audit Verdict** | **PASS (`v1.0.0` Stable Release Candidate Ready — All 10 Dimensions PASS, `WITH_OTA` Enabled & Verified, `280/280` Native Tests, 3-Target ESP32-S3 Builds Clean, `WO-24.3` Hardware Verified; Ready for Owner `v1.0.0` Tag Approval per `.agents/rules/03-versioning.md`)** |

---

## 2. 10-Dimension Release Audit Matrix (`v1.0.0` Candidate)

Every dimension from the [ESP32 App Foundation Release Audit Protocol](../.agents/skills/framework-expert/guides/release-audit.md) has been evaluated against the integrated `PR-24` tree (`framework @ v1.0.1-beta.11` `d003d8d8141f308613a0b4baa3e59bb199997413`):

| Dim | Dimension Name | Status | Evidence Quality | Primary Evidence & Verification Basis |
|---|---|---|---|---|
| **D1** | **Documentation & House Style** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🔴 `JUDGED` | All `63` C++ files in `src/` carry Apache-2.0 SPDX headers (`0` missing); `release-audit-checks.sh` `missing_file_header: PASS (0 hits)`, `tag_mismatch: PASS (0 hits)`, `directory_file_mismatch: PASS (0 hits)`; `missing_doxygen` (`34`), `undocumented_constants` (`4`), and `member_naming` (`130`) hits reside 100% inside the upstream `framework/` submodule (`0` in `src/`); all repository docs (`SPEC.md`, `README.md`, `CONTRIBUTING.md`, `CHANGELOG.md`, `docs/upstream-ble-without-wifi-assessment.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`) synced to `v1.0.1-beta.11` (`d003d8d814`). |
| **D2** | **Coding Discipline & Encapsulation** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🔴 `JUDGED` | `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `law_of_demeter` all `PASS (0 hits)`; `extern_global_state`: `1` hit (`src/echenon/FTMSServer.cpp:37`, guarded `#ifdef UNIT_TEST`); `std_function_member`: `13` Echenon header hits (all annotated `// GRAVE-05:` cold-path/stack-scoped) + `1` `framework/` hit; `missing_nothrow`: `1` hit in non-production `tools/ble-test/control-peripheral/src/main.cpp:107` (`0` in `src/`); `tick_heap_allocation` `ADVISORY` (`0` heap allocations in `tick()` hot paths). |
| **D3** | **Framework Best Practices** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🟢 `MEASURED` | Single `#include "AppFoundation.h"` facade (`facade_completeness: PASS (0 hits)`); `app.setWifiPreconditionRole(PreconditionRole::Operational)` ([`src/main.cpp:232`](../src/main.cpp#L232)) and `echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager())` ([`src/main.cpp:143`](../src/main.cpp#L143)) wired prior to `app.begin(config)`; `!app.isOtaMaintenanceBoot()` consumer guard intact; `eventbus_thread_safety` `ADVISORY` (`1` `src/` hit at `EchenonModule.cpp:266` is in `tick()` on the main task, not an EventBus callback); offline BLE (`#345`) + `ota_check_now` (`#344`) verified on hardware. |
| **D4** | **DRAM & Memory Budget** | **PASS** | 🟡 `MECHANICAL` + 🟢 `MEASURED` | Static internal DRAM (`WO-24.5` `186455eb`, `xtensa-esp32s3-elf-size -A`): `ex3-waveshare-nano` `67,704 B` (`20.66%` of `327,680 B`, `259,976 B` headroom; `-diag` `68,000 B`; `-rig` `67,784 B`); largest `.dram0` symbol is `OTAUpdateManager::fetchAndVerifyManifest_::manifestBuf` (`4,096 B`, `1.25%` of DRAM, well below `10%` ceiling); `CONFIG_SPIRAM=y` (`8 MB` Octal PSRAM); `WO-24.3` steady runtime DRAM `70,491–73,887 B` (`> 40 KB`), `heap_min_free` `39,828–40,828 B` (`2.65×` the `15 KB` floor), `psram_free` `8,248,616 B`. |
| **D5** | **Security** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`; `23` `AuthManager::checkPortalAuth()` guards across sensitive REST routes; `0` `/api/echenon/rig/` HTTP routes; RSA-2048 (`include/publicKey.hpp`) + SHA-256 + `SECURITY_VERSION=1` + Gate 3 `esp_app_desc_t.version` OTA verification; repository privacy grep confirms zero real SSIDs/MACs/URLs (only `<REDACTED_*>` placeholders). |
| **D6** | **Web Portal & Design System** | **PASS** | 🟡 `MECHANICAL` + 🔴 `JUDGED` + 🟢 `MEASURED` | `0` bare `#hex` colors in `web/*.js` (all `hardcoded_hex_color` script hits in `web/*.js` are `var(--token, #fallback)` design tokens; only `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg` hold literal hex); `missing_aria_role: PASS (0 hits)`; Concept A icons deduplicated (`WebServer.cpp.o` owns the 4 icon assets, `SessionOverlay.cpp.o` retains only `manifest_json_gz`, saving `19,668 B` flash); Chromium + `GET /api/app` + `7` gzipped assets `200 OK` (`0` `404`s). |
| **D7** | **Build Integrity & Test Coverage** | **PASS** | 🟡 `MECHANICAL` | **`280 / 280`** native unit tests pass across all **`22`** non-dormant test suites in `test/test_native/` (adding `+4` tests in `test_release_readiness.cpp` in `WO-24.2`); all 3 ESP32-S3 targets (`ex3-waveshare-nano`, `-diag`, `-rig`) compile & link cleanly (`WO-24.5` `186455eb`, `firmware.bin` `1,919,424 B`). |
| **D8** | **Parallel Mechanism Detection** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `stale_lib_deps: PASS (0 hits)`; reuses `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.11` (`d003d8d814`) `EncoderModule`, `BLEManager` (`_wifiCoexInhibit` + `ScanInhibit`), `PreconditionEngine` (`PreconditionRole::Operational`), `TimeManager`, `DataManager`, `MCPServer`, `OTAUpdateManager`, and `WebServerManager` (auto-served portal icons + `touchClientLru()`). |
| **D9** | **Config Shadowing** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `platformio.ini` pins `pioarduino/platform-espressif32` `55.03.313` (`-I include`, `-include src/echenon/LiveFeed.h`, `-D WITH_OTA`); `sdkconfig.defaults` sets `CONFIG_LWIP_MAX_SOCKETS=16` (`#353`, verified `#define CONFIG_LWIP_MAX_SOCKETS 16` across all 3 generated `sdkconfig.h` headers); `hardware/ex3-waveshare-nano/board.h` sets `BOARD_HTTP_MAX_OPEN_SOCKETS 6` & `BOARD_HTTPS_MAX_OPEN_SOCKETS 4` (`#353`); `hardware/ex3-waveshare-nano/sdkconfig.defaults` PSRAM/NimBLE overrides verified intentional. |
| **D10** | **Breaking Change & Migration** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` + 🟢 `MEASURED` | Partition table ([`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv)) unchanged (`app0`/`app1` `6 MB` each); zero breaking public API removals; signed Push-OTA upgrade boot (`0.3.0-beta.4` `app1` → `0.3.0-beta.5` `app0`, `BootMode::OtaMaintenance` → `BootMode::Normal`) captured and verified on `ex3-waveshare-nano` in `WO-24.3` ([`pr24-v1-release-readiness.md`](measurements/phase3/evidence/pr24-v1-release-readiness.md)), complementing `PR-23` Track 3 rollback & Pull-OTA evidence. |

> [!NOTE]
> **Evidence Grading Disclosure:** Zero dimensions are graded solely from `🔴 JUDGED` evidence. Every dimension is backed by `🟡 MECHANICAL` automated checks/builds and/or `🟠 TRACED` code-path inspection, with `🟢 MEASURED` hardware telemetry from `WO-24.3` (`0.3.0-beta.5` on installed `ex3-waveshare-nano`) and `PR-23` (`0.3.0-dev.60`/`61` Track 3 E2E OTA).

---

## 3. Detailed Per-Dimension Findings & Analysis

### Dimension 1 — Documentation & House Style (`PASS`)

- **Authored `src/` File Headers (`🟡 MECHANICAL`):** All `63` C++ source and header files under `src/` carry the canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header (`find src -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) | wc -l` = `63`; `grep -rnL "SPDX-License-Identifier: Apache-2.0" src/` returns only `src/CMakeLists.txt`).
- **Mechanical Checks & Submodule Attribution (`🟡 MECHANICAL`):**
  - `release-audit-checks.sh` reports `missing_file_header: PASS (0 hits)`, `tag_mismatch: PASS (0 hits)`, and `directory_file_mismatch: PASS (0 hits)`.
  - Because `release-audit-checks.sh` excludes `esp32-app-foundation/` rather than Echenon's submodule directory `framework/`, its `missing_doxygen` (`34` hits), `undocumented_constants` (`4` hits), and `member_naming` (`130` hits) findings reside **100% inside `framework/`** (`0` hits in Echenon `src/`).
- **Documentation Sync (`PR-24` / `WO-24.4`, `🟠 TRACED`):**
  - [`SPEC.md`](../SPEC.md), [`README.md`](../README.md), [`CONTRIBUTING.md`](../CONTRIBUTING.md), [`CHANGELOG.md`](../CHANGELOG.md) (`## [Unreleased]` — no `## [1.0.0]` release header cut prematurely), [`docs/upstream-ble-without-wifi-assessment.md`](upstream-ble-without-wifi-assessment.md) (`#345` marked **RESOLVED**), [`docs/beta-build-guide.md`](beta-build-guide.md), [`docs/hardware_specification.md`](hardware_specification.md), and [`docs/implementation-strategy.md`](implementation-strategy.md) are synchronized with `cblabs-org/esp32-app-foundation` `@ v1.0.1-beta.11` (`d003d8d814`) and `WO-24.3` hardware measurements.

### Dimension 2 — Coding Discipline & Encapsulation (`PASS`)

- **Zero Global `Application` Coupling (`🟡 MECHANICAL`):** `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, and `law_of_demeter` all return `PASS (0 hits)`.
- **Guarded `extern` (`🟡 MECHANICAL` + `🟠 TRACED`):** `extern_global_state` flags `1` hit at [`src/echenon/FTMSServer.cpp:37`](../src/echenon/FTMSServer.cpp#L35-L38) (`extern uint32_t millis();`), strictly guarded by `#if !defined(ESP_PLATFORM)` / `#ifdef UNIT_TEST` for native builds.
- **`std::function` (`GRAVE-05`) Audit (`🟡 MECHANICAL` + `🟠 TRACED`):** Of `14` hits reported by `release-audit-checks.sh`, `1` is in `framework/modules/DataManager/DataManager.hpp:333` and `13` are in Echenon headers (`UploadQueue.h`, `StravaUploader.h`, `IntervalsIcuUploader.h`, `WahooUploader.h`, `TCXGenerator.h`, `SessionManager.h`). Every Echenon alias carries a `// GRAVE-05:` comment verifying boot-bound cold-path or stack-scoped usage (zero `tick()` allocations).
- **`nothrow` & `tick()` Heap Audit (`🟡 MECHANICAL` + `🟠 TRACED`):** `missing_nothrow` (`1` hit) is solely in the non-production bench test sketch [`tools/ble-test/control-peripheral/src/main.cpp:107`](../tools/ble-test/control-peripheral/src/main.cpp#L107) (`0` hits in `src/`). The `tick_heap_allocation` `ADVISORY` (`14` `src/` files + `1` `tools/` file + `43` `framework/` files) flags non-`tick()` cold-path `String`/`std::vector` usage in `setup()`, REST handlers, and `DataManager` background paths; `LiveFeed::touchClientsLru()` (`WO-24.5`) formats/pushes without heap allocations.

### Dimension 3 — Framework Best Practices (`PASS`)

- **Facade & Lifecycle Ordering (`🟡 MECHANICAL` + `🟠 TRACED` + `🟢 MEASURED`):**
  - `facade_completeness: PASS (0 hits)` (`#include "AppFoundation.h"` in `src/main.cpp` and `src/echenon/EchenonModule.h`).
  - [`src/main.cpp:232`](../src/main.cpp#L232) calls `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` (`#345`), and [`src/main.cpp:143`](../src/main.cpp#L143) wires `echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager());` (`#353`).
  - Post-`app.begin(config)` consumer initialization remains guarded by `if (!app.isOtaMaintenanceBoot())` ([`src/main.cpp:270`](../src/main.cpp#L270)) so `BootMode::OtaMaintenance` releases BT controller memory cleanly.
- **EventBus Thread Safety (`🟡 MECHANICAL` + `🟠 TRACED`):** `release-audit-checks.sh` `eventbus_thread_safety` (`ADVISORY`) flags `1` `src/` file (`src/echenon/EchenonModule.cpp:266`), which calls `WiFi.status()` inside `EchenonModule::tick()` on the main Arduino loop task rather than inside an EventBus subscriber callback.

### Dimension 4 — DRAM & Memory Budget (`PASS`)

- **3-Target Build & Memory Progression (`🟡 MECHANICAL`):**
  - Clean `WO-24.5` (`186455eb`, `v1.0.1-beta.11` `d003d8d814`) PlatformIO builds and `xtensa-esp32s3-elf-size -A` ELF inspection across all 3 ESP32-S3 targets:

| Environment | Static RAM (`327,680 B` max) | `.dram0.data` | `.dram0.bss` | `.iram0.text` | `.flash.text` | `.flash.rodata` | Flash Used (`app0`) |
|---|---|---|---|---|---|---|---|
| `ex3-waveshare-nano` | **`67,704 B`** (`20.66%`) | `20,328 B` | `47,376 B` | `118,115 B` | `1,348,620 B` | `430,936 B` | **`1,919,027 B`** (`firmware.bin` `1,919,424 B`) |
| `ex3-waveshare-nano-diag` | **`68,000 B`** (`20.75%`) | `20,328 B` | `47,672 B` | `118,443 B` | `1,361,880 B` | `434,360 B` | **`1,936,039 B`** |
| `ex3-waveshare-nano-rig` | **`67,784 B`** (`20.69%`) | `20,328 B` | `47,456 B` | `118,115 B` | `1,353,096 B` | `431,992 B` | **`1,924,559 B`** |

- **Top 5 `.dram0` Symbols (`ex3-waveshare-nano`, `xtensa-esp32s3-elf-nm`, `🟡 MECHANICAL`):**

| Rank | Symbol Name | Size (Bytes) | % of `327,680 B` DRAM | Threshold (`< 10%`) |
|---|---|---:|---:|:---:|
| 1 | `OTAUpdateManager::fetchAndVerifyManifest_::manifestBuf` | `4,096 B` | `1.25%` | PASS |
| 2 | `g_cnxMgr` | `4,040 B` | `1.23%` | PASS |
| 3 | `app` (`Application`) | `3,604 B` | `1.10%` | PASS |
| 4 | `Redactor::_instance` | `3,172 B` | `0.97%` | PASS |
| 5 | `port_IntStack` | `3,072 B` | `0.94%` | PASS |

- **PSRAM & Runtime Hardware Telemetry (`🟢 MEASURED`, `WO-24.3` `0.3.0-beta.5`):**
  - Steady internal DRAM: `70,491–73,887 B` (well above the `> 40 KB` SPEC target); `heap_min_free`: `39,828–40,828 B` (`2.65×` the `15 KB` framework guidance floor); PSRAM free: `8,248,616 B` (`~8,248 KB`); `BootMode::OtaMaintenance` `UploadWindow` `dram_free_bytes`: `168,951 B` (`dram_max_alloc_bytes`: `94,208 B`); chip temperature `38.8–41.8 °C`; `0` WDT resets / panics.

### Dimension 5 — Security (`PASS`)

- **Static Security Checks (`🟡 MECHANICAL` + `🟠 TRACED`):** `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`.
- **Authentication & Secret Protection (`🟡 MECHANICAL` + `🟠 TRACED`):** `23` `AuthManager::checkPortalAuth()` call sites guard `/api/echenon/*`, `/api/session/*`, `/api/upload/*`, `/api/strava/*`, `/api/intervals/*`, and `/api/wahoo/*`; `0` `/api/echenon/rig/` routes remain; `SECURITY_VERSION=1`, RSA-2048 signature verification (`include/publicKey.hpp`), SHA-256 digest verification, and Gate 3 `esp_app_desc_t.version` checks are active (`#344` MCP `ota_check_now` verified on `0.3.0-beta.5` with `MCP readOnly: true` immediately restored).
- **Repository Privacy (`🟡 MECHANICAL`):** `git grep -n -E "<REDACTED_SSID>|<REDACTED_OUI>|<REDACTED_SESSION_URL>|<REDACTED_" -- ":!.agents"` confirms only literal `<REDACTED_*>` placeholders exist in committed logs/reports.

### Dimension 6 — Web Portal & Design System (`PASS`)

- **Design Tokens & Accessibility (`🟡 MECHANICAL`):**
  - `grep -rn -E "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms `0` bare `#hex` colors across all `web/*.js` files (`release-audit-checks.sh` `hardcoded_hex_color` flags `var(--token, #fallback)` strings in `9` `web/*.js` files and upstream `9` `framework/` files; literal hex exists only in `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg`).
  - `missing_aria_role: PASS (0 hits)`.
- **Icon Asset Deduplication (`🟡 MECHANICAL` + `🟢 MEASURED`):**
  - `xtensa-esp32s3-elf-nm` on `WebServer.cpp.o` and `SessionOverlay.cpp.o` confirms `WebServer.cpp.o` owns `favicon_svg_gz`, `favicon_ico_gz`, `icon_192_png_gz`, `icon_512_png_gz`, and `WebServerManager::resolveBrandIcon`, while `SessionOverlay.cpp.o` retains only `manifest_json_gz` (`19,668 B` flash saved in `WO-24.2`).
  - `WO-24.3` verified `GET /api/app` (`brand_icon: "/favicon.svg"`) and all `7` gzipped routes (`/`, `/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`, `/manifest.json`, `/ride`) returning `200 OK` (`Content-Encoding: gzip`, deterministic `ETag`, `0` `404`s), plus Chromium visual inspection on `/` (light & dark themes) and `/ride` `<header>`.

### Dimension 7 — Build Integrity & Test Coverage (`PASS`)

- **Native Unit Test Suite (`🟡 MECHANICAL`):** `pio test -e native --verbose` executes **`280 / 280`** tests across all **`22`** non-dormant suites in `test/test_native/` (adding `+4` tests in `test/test_native/test_release_readiness.cpp` covering `PreconditionRole::Operational` vs `Both`/`Startup` and `SessionOverlay` defaults).
- **Multi-Target Firmware Builds (`🟡 MECHANICAL`):** All 3 hardware environments (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) build and link cleanly at `WO-24.5` (`186455eb`, `v1.0.1-beta.11` `d003d8d814`).

### Dimension 8 — Parallel Mechanism Detection (`PASS`)

- **Framework Reuse (`🟡 MECHANICAL` + `🟠 TRACED`):** `stale_lib_deps: PASS (0 hits)`; `duplicate_driver_registration` (`ADVISORY`, `3` expected per-peripheral framework registrations). Echenon reuses `EncoderModule` (`PCNT`), `BLEManager` (`_wifiCoexInhibit` + `ScanInhibit`), `PreconditionEngine` (`PreconditionRole::Operational`), `TimeManager`, `DataManager`, `MCPServer`, `OTAUpdateManager`, and `WebServerManager` (auto-served portal icons + `touchClientLru()`).

### Dimension 9 — Config Shadowing (`PASS`)

- **Build & SDKCONFIG Audit (`🟡 MECHANICAL` + `🟠 TRACED`):** `config_overrides_enumeration` (`ADVISORY`, `11` intentional board/app overrides).
  - [`platformio.ini`](../platformio.ini) pins `pioarduino/platform-espressif32` `55.03.313`, adds `-I include` (`#346`), `-include src/echenon/LiveFeed.h`, and `-D WITH_OTA`.
  - [`sdkconfig.defaults`](../sdkconfig.defaults) sets `CONFIG_LWIP_MAX_SOCKETS=16` (`#353`), verified present as `#define CONFIG_LWIP_MAX_SOCKETS 16` in all 3 generated `.pio/build/*/config/sdkconfig.h` files.
  - [`hardware/ex3-waveshare-nano/board.h`](../hardware/ex3-waveshare-nano/board.h) sets `BOARD_HTTP_MAX_OPEN_SOCKETS 6` and `BOARD_HTTPS_MAX_OPEN_SOCKETS 4` (`#353`).
  - [`hardware/ex3-waveshare-nano/sdkconfig.defaults`](../hardware/ex3-waveshare-nano/sdkconfig.defaults) configures `16 MB` Flash, `8 MB` Octal PSRAM (`CONFIG_SPIRAM=y`, `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y`, `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y`), `CONFIG_BT_NIMBLE_MAX_CONNECTIONS=4`, and `CONFIG_BT_CTRL_BLE_MAX_ACT=6`.

### Dimension 10 — Breaking Change & Migration (`PASS`)

- **Partition Stability & Upgrade Verification (`🟡 MECHANICAL` + `🟢 MEASURED`):**
  - [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) is unchanged (`app0`/`app1` `6 MB` each, `config` `1 MB`, `storage` `2.75 MB`, `coredump` `64 KB`).
  - Signed Push-OTA upgrade boot verified on `ex3-waveshare-nano` in `WO-24.3`: `0.3.0-beta.4` (`app1`) → `BootMode::OtaMaintenance` → RSA-2048 signed upload (`1,919,424 B` `.bin` + `256 B` `.sig`, `27.98 s`) → `0.3.0-beta.5` (`app0`, `uptime=29 s`, `BootMode::Normal`, `BLE Active`), complementing `PR-23` Track 3 rollback & Pull-OTA verification ([`pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)).

---

## 4. `release-audit-checks.sh` Execution Summary

Command: `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` (`25` total checks: `18` `PASS`, `7` `FAIL` / `ADVISORY` buckets — attributable as follows):

| Check | Script Status | Hits | Attribution (`framework/` vs Echenon) | Audit Disposition |
|---|---|---:|---|---|
| `missing_doxygen`, `undocumented_constants`, `member_naming` | `FAIL` | `34` / `4` / `130` | **100% `framework/` submodule** (`0` hits in Echenon `src/`) | Non-blocking (upstream submodule) |
| `extern_global_state` | `FAIL` | `1` | `src/echenon/FTMSServer.cpp:37` (`#ifdef UNIT_TEST` guard) | Intentional native test stub |
| `std_function_member` | `FAIL` | `14` | `1` `framework/` + `13` `src/echenon/*.h` (all `// GRAVE-05:` cold-path/stack-scoped) | Compliant (`0` in `tick()`) |
| `missing_nothrow` | `FAIL` | `1` | `tools/ble-test/control-peripheral/src/main.cpp:107` (`0` in `src/`) | Non-production bench tool |
| `hardcoded_hex_color` | `FAIL` | `243` | `9` `framework/` files + `9` `web/*.js` files (`var(--token, #fallback)`) | `0` bare `#hex` in `web/*.js` |
| `tick_heap_allocation`, `eventbus_thread_safety`, `duplicate_driver_registration`, `config_overrides_enumeration` | `ADVISORY` | `58` / `17` / `3` / `11` | `framework/` + non-`tick()` cold paths / `EchenonModule.cpp:266` / intentional board config | Reviewed & cleared (`0` defects) |

---

## 5. Readiness for Owner `v1.0.0` Stable Release Gate

All `PR-24` deliverables (`WO-24.1`–`WO-24.5`), native regression tests (`280/280`), 3-target ESP32-S3 builds (`CONFIG_LWIP_MAX_SOCKETS=16`), on-device `ex3-waveshare-nano` verification (`#353`, `#346`, `#344`, `#345`, `#238`, signed Push-OTA), and 10-dimension compliance checks have **PASSED**. Per [`.agents/rules/03-versioning.md`](../.agents/rules/03-versioning.md), cutting the annotated `v1.0.0` stable tag, running `deploy_release.py`, and publishing the GitHub Release remain owner-executed steps after `PR-24` merges to `main`.
