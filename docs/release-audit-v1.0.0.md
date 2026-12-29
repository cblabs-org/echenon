# Release Audit Report — Echenon `v1.0.0` Release Readiness

## 1. Release Metadata & Candidate Summary

| Field | Value |
|---|---|
| **Application** | Echenon (`cblabs-org/echenon`) |
| **Target Release Tag** | Pre-stable beta series — published signed pre-release **`v0.3.0-beta.7`** (tag `5bca7d1`, firmware tree identical to `b8a1e77`, `manifest.json` + `.sig` on `origin/main` at `a6b7dc0`; **`PR-28` hardware verification PASS with owner Option 2 waivers** — do **NOT** cut `v1.0.0` stable); pre-`PR-28` bench baseline: `v0.3.0-beta.6` (`70fd884`); bike board upgraded overnight from `0.3.0-beta.6` (`app1`) → **`0.3.0-beta.7` (`app0`)** |
| **Evaluated Firmware Tree** | **`PR-28`** (`WO-28.1` `363a874f` → `WO-28.2` `4a378611` → `WO-28.3` `83088ac` → `WO-28.5` `08ef6dc` → `WO-28.6` `9d8a575` → `WO-28.7` `b8a1e77` → **`v0.3.0-beta.7` `5bca7d1`**), atop `PR-25` (`20009ed`) → `PR-26` (`01dec46`) → `PR-27` (`80d7826`) |
| **Framework Submodule** | [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) official tag **`v1.1.0-beta.1`** (**`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`**; **Public**: `isPrivate: false`; supersedes interim untagged `4513fcc6` from `WO-28.1`; pulls in `#355`–`#360`, `#362`, `#363`, `#370`, `#378`, `#379`, plus PR **`#381`/`#380`** `DataManager` Wi-Fi readiness gate and PR **`#382`** `U8G2GLDisplay` cutover atop `v1.0.1-beta.11`) |
| **Platform Toolchain & Resolved Deps** | `pioarduino/platform-espressif32` `55.03.313` (`ESP-IDF 5.5.6`, `Arduino 3.3.13`); `hoeken/PsychicHttp` `^3.1.2` → **`3.1.2`** (`MIT` in `framework/web/portal/credits.js`, updated from `LGPL-2.1`); `h2zero/esp-nimble-cpp` `^2.6.0` → **`2.6.0`**; `joltwallet/littlefs` `^1.23.4` → **`1.23.4`** (added in [`src/idf_component.yml`](../src/idf_component.yml), `BSD-3-Clause` in `credits.js`); `espressif/esp-dl` preserved `>=3.3.12,<3.3.16` → **`3.3.15`** alongside `espressif/esp-sr: 2.6.1`; dead `-DCONFIG_ASYNC_TCP_RUNNING_CORE=1` and `-DCONFIG_ASYNC_TCP_STACK_SIZE=4096` removed from [`platformio.ini`](../platformio.ini); `u8g2gl` (`MIT`, runtime `0.29.8`) added to upstream `framework/THIRD-PARTY-NOTICES.md` (`#382`) — **zero** display symbols linked in headless Echenon |
| **Date** | `2026-12-29` |
| **Audit Mode** | `PR-28` Hardware Verification & Evidence Closeout (`WO-28.4` on **`v0.3.0-beta.7`**, `framework @ v1.1.0-beta.1` / `ca8852ca`, atop `PR-25`–`PR-27` 10-dimension audit baseline at `80d7826`) |
| **Target Hardware** | v1 Passive Tap Board / Waveshare ESP32-S3-Nano (`ex3-waveshare-nano`, `um_nanos3`, ESP32-S3R8 — 16 MB Flash, 8 MB Octal PSRAM) |
| **Build Environments** | `ex3-waveshare-nano` (production), `ex3-waveshare-nano-diag` (signal logger + synthetic HR), `ex3-waveshare-nano-rig` (calibration rig), `native` (host unit test suite). *Note: [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT compiled by the 3 main ESP32-S3 envs.* |
| **`WITH_OTA` Status** | **Enabled (`-D WITH_OTA`, `-DSECURITY_VERSION=1`, `BootMode::OtaMaintenance`)** — `PR-28` pulls in pre-body Normal-boot `HTTP 409` (`NormalBootUploadRejectHandler` + `SHUT_WR`), `.sig`-first 256-byte enforcement before `Update.begin()` (`#370`), `0xE9` magic check, sector-0 abort scrub, and predecessor-verified rollback (`"ota_rollback"` NVS SHA-256/`project_name`/`SECURITY_VERSION`, `esp_image_verify`, `confirm: "ROLLBACK"`, `#355`–`#360`). **`PR-28` `v0.3.0-beta.7` live OTA verification (`WO-28.4` — [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)):** overnight unattended `03:00` signed HTTPS pull-OTA succeeded (`0.3.0-beta.6` `app1` → **`0.3.0-beta.7` `app0`**, `7.75 h+` uptime) and Normal-boot pre-body `HTTP 409 Conflict` (`ota_boot_required`, zero reboot) verified on `192.168.20.186`; intrusive `BootMode::OtaMaintenance` push-OTA (`.bin`-first `400`, manual `.sig`-first `200`) and `ROLLBACK` (`200`/`409`) tests waived by owner Option 2 (`🟠 TRACED` in `framework @ v1.1.0-beta.1`). *Pre-`PR-28` historical evidence:* `PR-23` Track 3 ([`pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md)), `WO-24.3` ([`pr24-v1-release-readiness.md`](measurements/phase3/evidence/pr24-v1-release-readiness.md)), and bench `v0.3.0-beta.6` bless ([`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)). |
| **Hardware Status (`PR-28` `v0.3.0-beta.7` vs Pre-`PR-28` Baselines)** | **✅ `PR-28` hardware verification: `PASS (bench v0.3.0-beta.7 soak + bike overnight pull-OTA / LAN / BLE / PsychicHttp 3.1.2 / 409 gate verified; intrusive push-OTA/rollback waived by owner Option 2)`** — see [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md). (1) *Bench Nano (`80:65:99:A1:8E:90`, `/dev/cu.usbmodem101`, `v0.3.0-beta.7`, Setup AP `'echenon'` offline, `64b7bc0c`):* `app_init: App version: 0.3.0-beta.7`, `#380` pause log `Network unavailable — pausing background fetches`, `#358` `core_id=0, task_priority=2`, `#362` `Module [WifiManager] tick budget exceeded: 43 ms` *(upstream `BLEManager` `Module [3]` note)*, BLE `0x180D`/`0x1826`/`0x180A`, 60 s soak flat `free_heap=8,329,079 B`, `dram=78,895 B`, `dram_min=46,556 B` (`3.1×` floor), `DataManager` HWM `10,700 / 12,288 B` (`87.1%` free), `0` faults. (2) *Bike-installed board (`3C:0F:02:DE:72:24`, `192.168.20.186`, `cb-iot`, `2026-12-29`):* overnight unattended `03:00` pull-OTA `0.3.0-beta.6` (`app1`, `706,250 s`) → **`0.3.0-beta.7` (`app0`, `7.75 h+`, `uptime: 27,894 → 28,673 s`)**; `heap_free: 71,907 → 71,791 B`, `heap_min_free: 39,828 B` (`2.66×` floor), `psram_free: 8,248,656 → 8,248,108 B`, `wifi_rssi: -54 dBm`, `chip_temp: 39.8 °C`; BLE `Active`, `handle: 1` (`48.75 ms`), `0` faults/drops; `9/9` `HTTP 200` (updated `/credits.js`), `/ws/echenon/live` survived `5x`/`6x` concurrent `/api/system`; pre-body `HTTP 409` (`ota_boot_required`, zero reboot). *Note:* `dns-sd -t 2 -G v4 echenon.local` returned no reply (cross-VLAN / `cb-iot` subnet isolation). |
| **Overall Audit Verdict** | **`PASS (bench v0.3.0-beta.7 soak + bike overnight pull-OTA / LAN / BLE / PsychicHttp 3.1.2 / 409 gate verified; intrusive push-OTA/rollback waived by owner Option 2)`** *(pre-`v1.0.0` clean rebuild reminder retained; upstream `BLEManager` `getTickName()` note recorded)* |

> [!WARNING]
> **Upstream `release-audit-checks.sh` Exclusion Defect (Line 21):**
> [`.agents/skills/framework-expert/scripts/release-audit-checks.sh`](../.agents/skills/framework-expert/scripts/release-audit-checks.sh#L21) checks `$ROOT_DIR/esp32-app-foundation/.git` rather than Echenon's submodule path `$ROOT_DIR/framework/.git`. As a result, its raw JSON counts include upstream `framework/` hits unless manually separated. Every count below separates `framework/` from authored Echenon code (`lib/`, `src/`, `tools/`, `web/`).

---

## 2. 10-Dimension Release Audit Matrix (`PR-28` Pre-Hardware Sync atop `PR-25`–`PR-27`)

Every dimension from the [ESP32 App Foundation Release Audit Protocol](../.agents/skills/framework-expert/guides/release-audit.md) reflects the `PR-28` pre-hardware baseline (`WO-28.1` `363a874f` → `WO-28.2` `4a378611` → `WO-28.6` `framework @ ca8852ca` / **`v1.1.0-beta.1`**), atop the full `release-audit-checks.sh` run recorded at pre-`PR-28` `80d7826`:

| Dim | Dimension Name | Status | Evidence Quality | Primary Evidence & Verification Basis |
|---|---|---|---|---|
| **D1** | **Documentation & House Style** | **PASS** *(minor exemptions)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | `PR-27` (`80d7826`) baseline: all `72` authored C++ files carry Apache-2.0 SPDX headers **and** `Exported` blocks; `12/12` `TAG` definitions standardized (`missing_file_header: PASS`, `tag_mismatch: PASS`). `PR-28` (`WO-28.2`) added documented `getTickName()` overrides across all 5 tickables. Minor baseline exemptions (`missing_doxygen` `34` `framework/` + `1` heuristic FP at `DiagnosticsRoutes.hpp:130`, `undocumented_constants` `FTMS_STUB_CONTROL_POINT`, `5` `lib/` multi-header dirs, POD DTO `snake_case`) unchanged. |
| **D2** | **Coding Discipline & Encapsulation** | **PASS** *(documented exemptions)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | Pre-`PR-28` (`80d7826`) mechanical gates: `stored_application_ptr`, `application_hpp_in_header`, `sibling_module_import`, `public_member_variables`, `missing_nothrow`, `law_of_demeter`: **all `PASS (0 hits)`**! **`0` stored `std::function` members**, **`0` Arduino `String`**, **`0` bare `new`**, **`0` `containsKey`**; `extern_global_state`: `1` guarded native test stub (`src/Ble/FTMSServer.cpp:52`). |
| **D3** | **Framework Best Practices** | **PASS** *(1 facade note)* | 🟡 `MECHANICAL` + 🟠 `TRACED` | `facade_completeness: PASS (0 hits)` at `80d7826` (`FTMSServer.hpp:43` `ITickable.hpp` native exception). `PR-28` adds `ITickable::getTickName()` (`#362`) across `BikeSensorModule`, `FTMSServer`, `HRMClient`, `HRSynthetic`, `SessionManager`, header-only fail-closed `SemVer.hpp` (`#379`, exported via `AppFoundation.h`), CPU-0 `httpd` (`#358`), precondition log deduplication (`#363`), **`DataManager` Wi-Fi readiness gate (`#381`/`#380`)** preventing pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloops/offline fetch churn, and **`U8G2GLDisplay` cutover (`#382`, zero headless impact)**. `eventbus_thread_safety` (`ADVISORY`, `16` hits at `80d7826`): **100% inside `framework/`**. |
| **D4** | **DRAM & Memory Budget** | **PASS** *(`WO-28.4` HW verified)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` | Clean 3-env ESP32-S3 builds (`WO-28.6`, `framework @ v1.1.0-beta.1` / `ca8852ca`): `ex3-waveshare-nano` static RAM **`67,956 B`** (`20.74%`), `-diag` **`68,252 B`** (`20.83%`), `-rig` **`68,156 B`** (`20.80%`); largest `.dram0` symbol `manifestBuf` `4,096 B` (`1.25%` < `10%`), `app` `3,636 B` (`1.11%`). **`v0.3.0-beta.7` `🟢 MEASURED` (`WO-28.4`, [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)):** bench 60 s soak flat `free_heap=8,329,079 B`, `dram=78,895 B`, `dram_min=46,556 B` (`3.1×` floor), `DataManager` HWM `10,700 / 12,288 B` (`87.1%` free); bike `7.75 h+` LAN soak `heap_free: 71,907 → 71,791 B`, `heap_min_free: 39,828 B` (`2.66×` floor), `heap_max_alloc: 31,744 B`, `psram_free: 8,248,656 → 8,248,108 / 8,388,608 B`, flat across `5x`/`6x` HTTP bursts & `409` check. |
| **D5** | **Security** | **PASS** *(pre-body `409` & pull-OTA verified; push/rollback waived Option 2)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` + 🟠 `TRACED` | Pre-`PR-28` gates: `committed_secrets`, `set_insecure_usage`, `key_manager_bypass` **all `PASS (0 hits)`**; `24` `AuthManager::checkPortalAuth()` call sites; `0` `/api/echenon/rig/` HTTP routes. On **`v0.3.0-beta.7`** (`WO-28.4`): live Normal-boot pre-body `HTTP 409 Conflict` (`ota_boot_required`, zero reboot) and unattended signed HTTPS pull-OTA (`app1 → app0`) verified; intrusive `OtaMaintenance` push-OTA (`.bin`-first `400`, manual `.sig`-first `200`) and `ROLLBACK` (`200`/`409`) waived by owner Option 2 (`🟠 TRACED` in `framework @ v1.1.0-beta.1`). |
| **D6** | **Web Portal & Design System** | **PASS** *(live `v0.3.0-beta.7` verified)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` | `missing_aria_role: PASS (0 hits)` and `0` bare `#hex` in `web/*.js` at `80d7826`. On bike **`v0.3.0-beta.7`** (`192.168.20.186`, `WO-28.4`): `HTTP 200` on all 9 routes (`/`, `/ride`, `/credits.js`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/session.js`, `/upload_settings.js`); `/api/app` reports `Echenon` `0.3.0-beta.7`; live `/credits.js` confirmed `espressif/button` (`Apache-2.0`), `joltwallet/littlefs` (`BSD-3-Clause`), `PsychicHttp` (`MIT`), zero `JsonStreamingParser`; `/ws/echenon/live` (`101`) stayed connected across `5x`/`6x` concurrent `/api/system`. |
| **D7** | **Build Integrity & Test Coverage** | **PASS** *(`v0.3.0-beta.7` clean build & publish verified)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` | **`289 / 289`** native unit tests pass (`34` suites, incl. `+8` in `test_v102_alignment.cpp`). Clean `v0.3.0-beta.7` (`5bca7d1`, `framework @ v1.1.0-beta.1` / `ca8852ca`) build: `RAM: 67,956 B` (`20.7%`), `Flash: 1,943,915 B` (`30.9%`, `134.62 s`), `firmware-ex3-waveshare-nano.bin` **`1,944,320 B`** (`.sig` `256 B`, SHA-256 `f295bfca20549951026468a9826e95780bcee716bb3620a655ddf346d394550e`), `esp_app_desc_t.version: '0.3.0-beta.7'`. Clean 3-env `WO-28.6` ELFs: **zero** `U8G2`/`U8G2GL`/`LVGL` symbols linked. Resolved deps: `PsychicHttp 3.1.2`, `esp-nimble-cpp 2.6.0`, `joltwallet/littlefs 1.23.4`, `espressif/esp-dl 3.3.15`, `espressif/esp-sr 2.6.1`. *Disclosed:* `tools/ble-test/control-peripheral` is outside the 3 main ESP32-S3 envs; `BLEManager` in `framework/` does not yet override `getTickName()`. |
| **D8** | **Parallel Mechanism Detection** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `stale_lib_deps: PASS (0 hits)` at `80d7826`; `PR-25` deduplicated mDNS & orphaned assets; `PR-26` extracted `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/` and uploader adapters; `PR-28` replaces bit-packed `lib/SemVer/` with header-only `include/types/SemVer.hpp` (`#379`) and unified `framework/scripts/semver_tags.py`, and upstream `#382` replaces `modules/U8G2Display/` with `modules/U8G2GLDisplay/` (unused in headless Echenon). |
| **D9** | **Config Shadowing** | **PASS** | 🟡 `MECHANICAL` + 🟠 `TRACED` | `config_overrides_enumeration` (`ADVISORY`, `11` intentional overrides at `80d7826`); root `sdkconfig.defaults` shadowing and `-include src/echenon/LiveFeed.h` removed in `PR-25`. `PR-28` (`WO-28.1`) removed dead legacy `-DCONFIG_ASYNC_TCP_RUNNING_CORE=1` and `-DCONFIG_ASYNC_TCP_STACK_SIZE=4096` flags from [`platformio.ini`](../platformio.ini). |
| **D10** | **Breaking Change & Migration** | **PASS** *(with owner Option 2 waivers)* | 🟡 `MECHANICAL` + 🟢 `MEASURED` + 🟠 `TRACED` | Partition table ([`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv)) unchanged (`app0`/`app1` `6 MB` each). **`PR-28` `v0.3.0-beta.7` (`WO-28.4`, [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)):** overnight unattended `03:00` signed HTTPS pull-OTA upgraded bike board `0.3.0-beta.6` (`app1`) → **`0.3.0-beta.7` (`app0`, `7.75 h+`)**; bench Nano (`80:65:99:A1:8E:90`) passed 60 s soak, `#358` CPU-0 `httpd`, `#362` named `WifiManager` warning, `#380` pause log (`Network unavailable — pausing background fetches`); bike verified `BLE 2.6.0`, `PsychicHttp 3.1.2` (`9/9` routes, `5x`/`6x` bursts + `/ws/echenon/live`), and pre-body `HTTP 409`. *Owner Option 2 waivers:* intrusive `OtaMaintenance` push-OTA/rollback tests waived (`🟠 TRACED`); `#380` resume log not directly serial-captured (`🟠 TRACED`); `dns-sd echenon.local` blocked by `cb-iot` subnet isolation. |

> [!NOTE]
> **Evidence Grading Disclosure:** Static compliance (`80d7826` baseline), **`289/289`** native tests (`34` suites), and clean 3-env ESP32-S3 builds (`WO-28.6` / `v0.3.0-beta.7`, `framework @ v1.1.0-beta.1` / `ca8852ca`) are `🟡 MECHANICAL` / `🟠 TRACED`. **`PR-28` `v0.3.0-beta.7` runtime telemetry** is `🟢 MEASURED` from the **bench Nano** (`80:65:99:A1:8E:90`, `/dev/cu.usbmodem101`, Setup AP offline mode, 60 s soak, `64b7bc0c`) and the **bike-installed board** (`3C:0F:02:DE:72:24`, `192.168.20.186`, `cb-iot`, overnight pull-OTA `app1 → app0`, `7.75 h+` — [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)). Intrusive `BootMode::OtaMaintenance` push-OTA/rollback tests and `#380` resume serial log capture were waived/not captured under owner **Option 2** (`🟠 TRACED`).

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

### Dimension 4 — DRAM & Memory Budget (`PASS`, `WO-28.4` HW verified)

- **Clean 3-Env ESP32-S3 Builds at `PR-28` `WO-28.6` (`framework @ v1.1.0-beta.1` / `ca8852cab51b789ef9576ec0fa5f1b1e50489b63`, `🟡 MECHANICAL`):** `pio_clean` + `pio_build` via `pio-antigravity` MCP (`ex3-waveshare-nano` `171.89 s`, `-diag` `144.54 s`, `-rig` `135.75 s`; all `SUCCESS`). **Zero** `U8G2`/`U8G2GL`/`LVGL` symbols linked across all 3 ELFs (`nm -C` empty; `lib_ignore` not needed):

| Environment | Static RAM (`327,680 B` max) | `.dram0.data` | `.dram0.bss` | `.iram0.text` | `.flash.text` | `.flash.rodata` | Flash Reported | `firmware.bin` | Delta vs `WO-28.3` (`4513fcc6`) |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---|
| `ex3-waveshare-nano` | **`67,956 B`** (`20.74%`) | `20,460 B` | `47,496 B` | `118,115 B` | `1,369,760 B` | `434,548 B` | **`1,943,911 B`** (`30.9%`) | **`1,944,320 B`** | `+0 B` RAM / `-772 B` flash / `-768 B` `firmware.bin` |
| `ex3-waveshare-nano-diag` | **`68,252 B`** (`20.83%`) | `20,524 B` | `47,728 B` | `118,443 B` | `1,384,348 B` | `438,012 B` | **`1,962,355 B`** (`31.2%`) | **`1,962,752 B`** | `+0 B` RAM / `+1,880 B` flash / `+1,872 B` `firmware.bin` |
| `ex3-waveshare-nano-rig` | **`68,156 B`** (`20.80%`) | `20,460 B` | `47,696 B` | `118,115 B` | `1,376,088 B` | `435,652 B` | **`1,951,343 B`** (`31.0%`) | **`1,951,744 B`** | `+0 B` RAM / `+608 B` flash / `+608 B` `firmware.bin` |

*Historical `WO-28.3` (`4513fcc6`) baseline for reference:* `ex3-waveshare-nano` RAM `67,956 B` / Flash `1,944,683 B` / `firmware.bin` `1,945,088 B`; `-diag` RAM `68,252 B` / Flash `1,960,475 B` / `firmware.bin` `1,960,880 B`; `-rig` RAM `68,156 B` / Flash `1,950,735 B` / `firmware.bin` `1,951,136 B`.

- **Top `.dram0` Symbols (`ex3-waveshare-nano`, `PR-28` `WO-28.6`, `framework @ v1.1.0-beta.1`, `🟡 MECHANICAL`):**

| Rank | Symbol Name | Size (Bytes) | % of `327,680 B` DRAM | Threshold (`< 10%`) |
|---|---|---:|---:|:---:|
| 1 | `OTAUpdateManager::fetchAndVerifyManifest_(OTAManifest&, char const**)::manifestBuf` | `4,096 B` | `1.25%` | PASS |
| 2 | `g_cnxMgr` | `4,040 B` | `1.23%` | PASS |
| 3 | `app` | `3,636 B` | `1.11%` | PASS |
| 4 | `port_IntStack` | `3,072 B` | `0.94%` | PASS |
| 5 | `bikeSensorModule` | `2,144 B` | `0.65%` | PASS |
| 6 | `otaManager` | `1,732 B` | `0.53%` | PASS |
| 7 | `packet$5` | `1,460 B` | `0.45%` | PASS |
| 8 | `s_wifi_nvs` | `1,356 B` | `0.41%` | PASS |

*(`app` increased **`+4 B`** from `3,632 B` in `WO-28.3` to `3,636 B` in `WO-28.6`.)*

- **Pre-`PR-28` Bench `v0.3.0-beta.6` 60 s Soak Telemetry (`PR-27` `70fd884`, `80:65:99:A1:8E:90`, Setup AP offline mode, `🟢 MEASURED`):**
  - Full report: [`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md) (`7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`).
  - Post-boot heap: `free: 8,587,503 B`, `min-free: 8,546,604 B`, `dram_free: 201,595 B`, `dram_max_block: 118,784 B`, `psram_free: 8,385,928 B`.
  - `30 s` / `60 s` steady soak: `free_heap` flat at `8,329,571 B`, `dram` flat at `79,387 B`, `dram_min: 47,048 B` (`30 s`) → **`46,740 B` (`60 s`, `3.1×` the `15 KB` floor)**, `DataManager` worker stack HWM `10,604 / 12,288 B` (`86.3%` free), `0` crashes/panics/WDT resets/BLE queue drops.
- **Pre-`PR-28` Bike-Installed Live Baseline Telemetry (`0.3.0-beta.5`, `3C:0F:02:DE:72:24`, `<device-lan-ip>`, `🟢 MEASURED`):**
  - `app0`, uptime `401,919 s` (4.65 days): `heap_free: 68,455 B`, `heap_min_free: 23,952 B`, `psram_free: 8,248,492 B`, `wifi_rssi: -49 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`.
  - On-device runtime DRAM/stack telemetry on **`PR-28` `v0.3.0-beta.7`** (`WO-28.4`, [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md), `🟢 MEASURED`):
    - **Bench Nano (`80:65:99:A1:8E:90`, Setup AP offline, 60 s soak, `64b7bc0c`):** `30 s` `free_heap=8,329,079 B`, `dram=78,895 B`, `dram_min=46,848 B`; `60 s` `free_heap=8,329,079 B`, `dram=78,895 B`, `dram_min=46,556 B` (`3.1×` `15 KB` floor); `DataManager` HWM `10,700 / 12,288 B` (`87.1%` free); `0` faults.
    - **Bike-installed board (`3C:0F:02:DE:72:24`, `192.168.20.186`, `cb-iot`, `7.75 h+` post-OTA):** `heap_free: 71,907 → 71,791 B`, `heap_min_free: 39,828 B` (`2.66×` `15 KB` floor), `heap_max_alloc: 31,744 B`, `psram_free: 8,248,656 → 8,248,108 / 8,388,608 B`, `wifi_rssi: -54 dBm`, `chip_temp: 39.8 °C`, `storage_used: 69,632 / 2,883,584 B`.

### Dimension 5 — Security (`PASS`)

- `committed_secrets: PASS (0 hits)`, `set_insecure_usage: PASS (0 hits)`, `key_manager_bypass: PASS (0 hits)`.
- `24` `AuthManager::checkPortalAuth()` call sites guard REST routes in `src/`. `0` `/api/echenon/rig/` HTTP routes. RSA-2048 (`include/publicKey.hpp`) + SHA-256 + `SECURITY_VERSION=1` + Gate 3 `esp_app_desc_t.version` OTA verification remain active.

### Dimension 6 — Web Portal & Design System (`PASS`, token fallback note)

- `missing_aria_role: PASS (0 hits)`.
- `grep -rnE "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms **`0` bare `#hex` colors** in `web/*.js`; literal hex exists only in standalone `web/ride.html` (`:root`/`<meta>`), `web/manifest.json`, and `web/favicon.svg`. All `9` `web/*.js` files flagged by `release-audit-checks.sh` (`hardcoded_hex_color: 244` total including `9` `framework/` files) use `var(--token, #hex)` fallbacks.
- Read-only `0.3.0-beta.5` HTTP `200` verified on `/`, `/api/system`, `/api/app`, `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`, `/session.js`, and `/upload_settings.js`.

### Dimension 7 — Build Integrity & Test Coverage (`PASS`, unbuilt bench tool noted)

- **Native Unit Tests (`🟡 MECHANICAL`):** **`289 / 289 PASSED`** (`34` test suites, `2.478 s`, `pio_test` via `pio-antigravity` MCP; `23` `test_*.cpp` files under `test/test_native/`, `test_build_src = yes`). `PR-28` (`WO-28.2`, `4a378611`) added **`+8` new tests** in `test/test_native/test_v102_alignment.cpp` covering runtime `getTickName()` for `BikeSensorModule`, `FTMSServer`, `SessionManager`, and `HRSynthetic`, the `HRMClient` header contract check, and `AppFoundation.h` `SemVer.hpp` (`currentFirmwareVersion()`, `parseVersionTag()`, `formatVersion()`).
- **Upstream `v1.1.0-beta.1` Integration (`WO-28.6`, `ca8852cab51b789ef9576ec0fa5f1b1e50489b63`):**
  - **PR `#381` / `#380` (`DataManager` Wi-Fi readiness gate, `0e3923ea` / `66b18b63`):** `Application::begin()` Step 12 calls `_dataManager.setNetworkReady(false)` when `wifiEnabled` is true (before `_dataManager.begin()`), gating `drainJobs()` and `executeLoop()` until `WifiEvents::WIFI_CONNECTED` and re-gating on `WIFI_DISCONNECTED` (protecting `UploadQueue` from pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloops and offline fetch churn). Exact `DataManager` log strings (`TAG = "DataManager"`): `"Network unavailable — pausing background fetches"` and `"Network ready — resuming background fetches"`.
  - **PR `#382` (`U8G2GLDisplay` cutover, `ca8852ca`):** Removes `modules/U8G2Display/` and adds `modules/U8G2GLDisplay/` (plus `u8g2gl` MIT row in `framework/THIRD-PARTY-NOTICES.md`). **Zero impact on headless Echenon:** `nm -C` confirms **zero** `U8G2`/`U8G2GL`/`LVGL` symbols linked across all 3 ELFs and zero `U8G2GLDisplay`/`U8g2` references in build logs; `lib_ignore` is not required in `platformio.ini`.
- **Resolved Dependencies & Clean-Clone Build Pin (`PR-25`, `PR-28` `WO-28.1`):**
  - `hoeken/PsychicHttp`: `^3.1.2` → resolved **`3.1.2`** (`MIT` in `framework/web/portal/credits.js`)
  - `h2zero/esp-nimble-cpp`: `^2.6.0` → resolved **`2.6.0`**
  - `joltwallet/littlefs`: `^1.23.4` → resolved **`1.23.4`** (added in [`src/idf_component.yml`](../src/idf_component.yml), `BSD-3-Clause` in `credits.js`)
  - `espressif/esp-dl`: preserved `>=3.3.12,<3.3.16` → resolved **`3.3.15`** (alongside `espressif/esp-sr: 2.6.1`)
- **3-Env Build Macro Collision Fixed (`WO-27.6`):** Renamed `TWO_PI` -> `TWO_PI_F` in `src/Ble/HRSynthetic.cpp` (`80d7826`) so `ex3-waveshare-nano-diag` builds cleanly alongside Arduino `Arduino.h`.
- **Unbuilt Tool Disclosure:** [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT built by the 3 main ESP32-S3 envs; its `new (std::nothrow)` fix (`WO-27.2`) is statically inspected only.

### Dimension 8 — Parallel Mechanism Detection (`PASS`)

- `stale_lib_deps: PASS (0 hits)`; `duplicate_driver_registration` (`ADVISORY`, `3` expected per-peripheral registrations).
- `PR-25` deduplicated mDNS initialization (`WO-25.2`) and removed orphaned portal assets (`WO-25.1`). `PR-26` extracted pure host-testable domain libraries into `lib/{BleCodecs,PowerModel,RideExport,SignalMath,UploadCore}/`, split `SessionOverlay` into `src/Session/SessionRoutes.{hpp,cpp}` and `src/Upload/UploadRoutes.{hpp,cpp}`, decomposed `EchenonModule` into `src/Sensors/BikeSensorModule.{hpp,cpp}` and `src/Calibration/CalibrationModule.{hpp,cpp}`, and deduplicated uploader HTTP/secret plumbing into `EspUploaderHttpClient` and `KeyManagerSecretStore`.

### Dimension 9 — Config Shadowing (`PASS`)

- `config_overrides_enumeration` (`ADVISORY`, `11` intentional overrides).
- `PR-25` (`WO-25.2`) removed root `sdkconfig.defaults` shadowing and removed the `-include src/echenon/LiveFeed.h` force-include from [`platformio.ini`](../platformio.ini).
- All 3 generated `sdkconfig.ex3-waveshare-nano*` files confirm `CONFIG_SPIRAM=y`, `CONFIG_ESP_WIFI_11KV_SUPPORT=y`, `CONFIG_LWIP_MAX_SOCKETS=16`, and `CONFIG_MDNS_*` enabled.

### Dimension 10 — Breaking Change & Migration (`PASS` — `WO-28.4` verified with Option 2 waivers)

- [`hardware/ex3-waveshare-nano/partitions.csv`](../hardware/ex3-waveshare-nano/partitions.csv) unchanged (`app0`/`app1` `6 MB` each).
- **`PR-28` `v0.3.0-beta.7` on-device verification (`PASS`, `WO-28.4`, [`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)):**
  1. Published signed pre-release **`v0.3.0-beta.7`** (`5bca7d1`, `manifest.json` + `.sig` at `origin/main` `a6b7dc0`, clean build `esp_app_desc_t.version: '0.3.0-beta.7'`, `RAM: 67,956 B` / `20.7%`, `Flash: 1,943,915 B` / `30.9%`, `134.62 s`).
  2. Verified **bench Nano** (`80:65:99:A1:8E:90`, Setup AP offline, `64b7bc0c`): `#380` pause log (`Network unavailable — pausing background fetches`), `#358` CPU-0 `httpd` (`core_id=0, task_priority=2`), `#362` `Module [WifiManager] tick budget exceeded: 43 ms` *(upstream `BLEManager` `Module [3]` note)*, `esp-nimble-cpp 2.6.0` BLE (`0x180D`/`0x1826`/`0x180A`), offline `#345` `State -> RUNNING`, and 60 s soak (`free_heap=8,329,079 B`, `dram=78,895 B`, `dram_min=46,556 B`, `DataManager` HWM `10,700 / 12,288 B`, `0` faults).
  3. Verified **bike-installed board** (`3C:0F:02:DE:72:24`, `192.168.20.186`, `cb-iot`, `2026-12-29`): unattended `03:00` signed HTTPS pull-OTA `0.3.0-beta.6` (`app1`, `706,250 s`) → **`0.3.0-beta.7` (`app0`, `7.75 h+`)**; `BLE 2.6.0` (`Active`, `handle: 1`, `48.75 ms`, `0` faults/drops); `PsychicHttp 3.1.2` (`9/9` `HTTP 200`, updated `/credits.js`, `/ws/echenon/live` survived `5x`/`6x` bursts); and Normal-boot pre-body `HTTP 409` (`ota_boot_required`, zero reboot).
  4. **Owner Option 2 waivers (`🟠 TRACED`):** intrusive `BootMode::OtaMaintenance` push-OTA (`.bin`-first `400`, manual `.sig`-first `200`) and `ROLLBACK` (`200`/`409`) tests waived to keep the live bike board reboot-free; `#380` resume log not directly serial-captured (bench Nano kept off-LAN to avoid `echenon.local` collision).
- **Pre-`PR-28` historical baselines (retained verbatim):**
  - Prior `0.3.0-beta.4 -> 0.3.0-beta.5` signed Push-OTA upgrade boot verified on hardware (`WO-24.3`).
  - Pre-`PR-28` bench `v0.3.0-beta.6` (`70fd884`) flash + 60 s soak ([`pr27-hw-soak-v0.3.0-beta.6.md`](measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md)).

---

## 4. `release-audit-checks.sh` Execution Summary (Pre-`PR-28` Baseline `80d7826`)

*Note: Not re-run in `WO-28.3`; recorded verbatim from the pre-`PR-28` `PR-27` audit at `80d7826`.* Command: `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` (`25` total checks: `18` `PASS`, `7` `FAIL` / `ADVISORY` buckets; line 21 checks `esp32-app-foundation/.git` instead of `framework/.git`, so hits are separated manually):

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

## 5. Verdict & Remaining Notes (`WO-28.4` Closed under Option 2)

**Verdict: `PASS (bench v0.3.0-beta.7 soak + bike overnight pull-OTA / LAN / BLE / PsychicHttp 3.1.2 / 409 gate verified; intrusive push-OTA/rollback waived by owner Option 2)`.**

- **Verified (`PR-28` / `v0.3.0-beta.7`):** `PR-28` tree (`WO-28.1` `363a874f` → `WO-28.2` `4a378611` → `WO-28.3` `83088ac` → `WO-28.5` `08ef6dc` → `WO-28.6` `9d8a575` → `WO-28.7` `b8a1e77` → **`v0.3.0-beta.7` `5bca7d1`**), `framework` pinned to **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`), resolved dependencies (`PsychicHttp 3.1.2`, `esp-nimble-cpp 2.6.0`, `joltwallet/littlefs 1.23.4`, `espressif/esp-dl 3.3.15`, `espressif/esp-sr 2.6.1`), **`289/289`** native tests (`34` suites), clean `v0.3.0-beta.7` build (`RAM: 67,956 B` / `20.7%`, `Flash: 1,943,915 B` / `30.9%`, `134.62 s`, `esp_app_desc_t.version: '0.3.0-beta.7'`, `firmware-ex3-waveshare-nano.bin` `1,944,320 B`, zero `U8G2`/`U8G2GL`/`LVGL` symbols linked), published signed pre-release (`manifest.json` + `.sig` at `origin/main` `a6b7dc0`), and full `WO-28.4` bench + bike evidence ([`pr28-v102-hardening-verification.md`](measurements/phase3/evidence/pr28-v102-hardening-verification.md)).
- **Explicit Waivers & Reminders:**
  1. **Owner Option 2 Waivers (`2026-12-29`, `🟠 TRACED`):** intrusive `BootMode::OtaMaintenance` push-OTA checks (`.bin`-first `400`, manual `.sig`-first `200`) and `ROLLBACK` (`200`/`409`) tests waived to keep the live bike board reboot-free; `#380` `"Network ready — resuming background fetches"` not directly serial-captured because the bench Nano stayed off-LAN to avoid `echenon.local` collision (pause log captured live on bench; bike ran `7.75 h+` on LAN with zero `LWIP_ASSERT` faults).
  2. **Clean Rebuild Reminder:** Continue running a **clean build** (`pio_clean` + `pio_build`) before cutting any future signed OTA or stable `v1.0.0` binaries so Gate 3 `esp_app_desc_t.version` always matches the release tag.
  3. **Cross-VLAN mDNS Note:** `dns-sd -t 2 -G v4 echenon.local` returned no reply from this Mac due to `cb-iot` subnet isolation on `192.168.20.186`.
  4. **Upstream Follow-Up & Non-Blocking Backlog:** upstream `framework/` `BLEManager` (`Module [3]`) does not yet override `ITickable::getTickName()` (`W (2072) Application: Module [3] (0x3fca9590) tick budget exceeded: 110 ms`); `src/Sensors/BikeSensorModule.cpp:240` `!WITH_SESSION` literal `false`; `src/Ble/FTMSServer.hpp:55` inline comment; and upstream `release-audit-checks.sh` line 21 (`framework/.git`).
