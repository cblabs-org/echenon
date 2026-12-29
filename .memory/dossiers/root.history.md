# root (History)

## Invariants & contracts

### [docseed-00fe5b3e] [`sdkconfig.defaults`](../sdkconfig.defaults) sets `CONFIG_LWIP_MAX_SOCKETS=16` (`#353`), verified present as `#define CONFIG_LWIP_MAX_SOCKETS 16` in all 3 generated `.pio/build/*/config/sdkconfig.h` files.
`invariant · kind: semantic · anchors: sdkconfig.defaults · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-1ca7a892] OTA (`WITH_OTA`) is enabled in `platformio.ini` (closing the remaining `WITH_OTA` half of `PR-04a` via `PR-23`, updated to `cblabs-org/esp32-app-foundation` **`4513fcc640f0007a7a6c27b2b50b678cf4d82af0`** / `v1.0.2-dev.3-1-g4513fcc6`, target commit for **`v1.0.2-beta.1`**, in `PR-28`). Production firmware ships with daily `03:00` signed HTTPS Pull-OTA (`autoCheck = true`, `checkOnBoot = false`)...
`invariant · kind: semantic · anchors: platformio.ini · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-1dea07ff] Inspected via `xtensa-esp32s3-elf-size -A` and `xtensa-esp32s3-elf-objdump -t` on `.pio/build/ex3-waveshare-nano/firmware.elf` (`v0.3.0-dev.51`): the largest `.dram0` symbol is `g_cnxMgr` at `3,880 B` (`1.18%` of 320 KB internal DRAM), well below the 10% (`~32.7 KB`) advisory threshold; `mcpServer` (`_ZL9mcpServer`) occupies `104 B` in `.dram0.data`.
`invariant · kind: semantic · anchors: .pio/build/ex3-waveshare-nano/firmware.elf · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-32d0ebce] `platformio.ini` chains `SDKCONFIG_DEFAULTS="sdkconfig.defaults;framework/hardware/_common/sdkconfig.ble.defaults;hardware/ex3-waveshare-nano/sdkconfig.defaults"`.
`invariant · kind: semantic · anchors: platformio.ini · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-35b55d87] OTA (`WITH_OTA`) is enabled in `platformio.ini` (closing the remaining `WITH_OTA` half of `PR-04a` via `PR-23`) on `cblabs-org/esp32-app-foundation` **PR #343** (`fb548c85`, tree-identical to `v1.0.1-beta.9`). Production firmware ships with daily `03:00` signed HTTPS Pull-OTA (`autoCheck = true`, `checkOnBoot = false`) gated by the zero-heap active-ride deferral veto (`#226`), Dedicated OTA Mai...
`invariant · kind: semantic · anchors: platformio.ini · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-46e81ac4] [`sdkconfig.defaults:245-254`](../sdkconfig.defaults#L245-L254) and [`CMakeLists.txt:3-49`](../CMakeLists.txt#L3-L49) incorporate `WO-09.12` alignment with `cblabs-org/esp32-app-foundation#320`:
`invariant · kind: semantic · anchors: sdkconfig.defaults:245-254, CMakeLists.txt:3-49, sdkconfig.defaults, CMakeLists.txt · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-4e28160b] OTA (`WITH_OTA`) is enabled in `platformio.ini` (closing the remaining `WITH_OTA` half of `PR-04a` via `PR-23`, updated to `cblabs-org/esp32-app-foundation` **`v1.0.1-beta.11`** `d003d8d814` in `PR-24`). Production firmware ships with daily `03:00` signed HTTPS Pull-OTA (`autoCheck = true`, `checkOnBoot = false`) gated by the zero-heap active-ride deferral veto (`#226`), Dedicated OTA Maintenan...
`invariant · kind: semantic · anchors: platformio.ini · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-5c1d6641] **Power:** VIN **or** USB, never both (below). **Manual OTA** for routine updates (§8.5, PR-04a; for **`v0.3.0-beta.1`**, `WITH_OTA` is intentionally disabled in `platformio.ini` and beta updates are performed over **USB-C** with the mechanical `SW0` `VIN`/`USB-C` interlock set to USB). UART0 pads left free.
`invariant · kind: semantic · anchors: platformio.ini · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-5e56c62a] Decoded backtrace against `.pio/build/ex3-waveshare-nano/firmware.elf` (ELF SHA256 `78d887d8f`): `httpd_thread` (`0x3fcdc0b0`) → PsychicHttp middleware (`~1,792 B`) → `MCPServer::registerRoutes` / `processRequest` / `_handleToolsCall` (`~624 B`) → `OTAUpdateManager::registerMCPTools` `ota_check_now` (`OTAUpdateManager.cpp:2997`) → `checkForUpdate()` → `fetchAndVerifyManifest_()` (`~1,...
`invariant · kind: semantic · anchors: .pio/build/ex3-waveshare-nano/firmware.elf · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

### [docseed-8090e6fc] [`platformio.ini`](../platformio.ini) pins `pioarduino/platform-espressif32` `55.03.313`, adds `-I include` (`#346`), `-include src/echenon/LiveFeed.h`, and `-D WITH_OTA`.
`invariant · kind: semantic · anchors: platformio.ini · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-8aeb9ad5] [`CHANGELOG.md`](../CHANGELOG.md) — `v0.3.0-beta.1` release notes and milestone history (`6,416 B`).
`invariant · kind: semantic · anchors: CHANGELOG.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-9663e0b8] **Scope Boundary:** Non-OTA installed-board hardware, connectivity, BLE, Portal, and stability validation. Wireless OTA (`WITH_OTA`) remains intentionally disabled in [`platformio.ini`](../../../platformio.ini#L67) and is tracked separately under **Track A, Thread 2 (`PR-23`)**.
`invariant · kind: semantic · anchors: platformio.ini · source_doc: docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md · evidence: doc:docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md`

### [docseed-ae914bbb] [`SPEC.md`](../SPEC.md) & [`AGENTS.md`](../AGENTS.md) — Synced in `WO-09.12` (`5383b781087e` + `178027cc8a7d3bbd2ff09af1fe5510814f1edb58`, receipt `rcpt_d73d60391631`) to `cblabs-org/esp32-app-foundation` (`v1.0.0-beta.2`, `02d0b2de`, `isPrivate: false`) and `.agents/skills/framework-portal-design`.
`invariant · kind: semantic · anchors: SPEC.md, AGENTS.md, .agents/skills/framework-portal-design · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-b7d6eba6] [`LICENSE`](../LICENSE) — Apache-2.0 license text (`12,554 B`).
`invariant · kind: semantic · anchors: LICENSE · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-e0585866] Verify unauthenticated `curl -i "http://192.168.1.100/api/session/download?id=<id>&format=tcx"` returns `HTTP/1.1 401 Unauthorized`.
`contract · kind: semantic · anchors: SPEC.md · source_doc: docs/measurements/phase4/C09-20261026-session-strava-verification.md · evidence: doc:docs/measurements/phase4/C09-20261026-session-strava-verification.md`

### [docseed-edd60365] Per `PROJECT.md` owner design decision and [`SPEC.md`](../SPEC.md), `WITH_OTA` is disabled for the v1 Beta release (`v0.3.0-beta.1`). Beta builders flash updates over USB-C with `SW0` (`VIN`) switched OFF. Consequently, the OTA upgrade boot-log capture check is waived for `v0.3.0-beta.1` and deferred to the post-beta OTA enablement milestone (tracking upstream `cblabs-org/esp32-app-foundation#2...
`invariant · kind: semantic · anchors: SPEC.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-fa409e1c] **SDK config chain.** The project-root `sdkconfig.defaults` holds the project-level defaults. The framework's `sync_sdkconfig.py` pre-script keeps it in step with the framework root file, as it does for the template app. The framework BLE defaults follow, and the target's own `sdkconfig.defaults` comes last, so the target's octal-PSRAM, 16 MB flash, USB-console and NimBLE slot settings win.
`invariant · kind: semantic · anchors: sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`

## Ruled out, failure signatures and gotchas

### [docseed-3e673b0a] **Audit Trail (`GET /api/system/audit`):** Returned `HTTP 404` (`{"error":"Not found"}`) as expected because `WITH_AUDIT` is not enabled in Echenon's `platformio.ini`.
`failure-signature · kind: procedural · anchors: platformio.ini · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

### [docseed-cc7ab5d2] **SDK config chain & Gate 3 `PROJECT_VER`.** The project-root `sdkconfig.defaults` holds the project-level defaults (including `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, PR-29 mbedTLS tuning with `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEFAULT_CMN=y`, and `CONFIG_ESP_TASK_WDT_PANIC=y`). The framework's `sync_sdkconfig.py` pre-script keeps it in step with the framework root file, as it does for the t...
`failure-signature · kind: procedural · anchors: sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-73ba7612] **`esp_app_desc_t.version` Stale on Incremental Build:** Boot logs showed `app_init: App version: 0.3.0-beta.5` in `esp_app_desc_t.version` because `pio_build` ran incrementally without recompiling `esp_app_desc.c` after `.pio/ota_project_ver.cmake` changed from `0.3.0-beta.5` → `0.3.0-beta.6`, even though the `Application` banner correctly printed `v0.3.0-beta.6` (`[inject_version] Detected...
`gotcha · kind: semantic · anchors: .pio/ota_project_ver.cmake · source_doc: docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md · evidence: doc:docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`

## Procedures / Recipes

### [docseed-1914be52] **Build wiring.** The PlatformIO env passes `-DBOARD_HEADER=\"hardware/ex3-waveshare-nano/board.h\"`, the target's partition table and the target's `sdkconfig.defaults` (§12.2).
`recipe · kind: procedural · anchors: sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-338b3630] [`CONTRIBUTING.md`](../CONTRIBUTING.md) — Developer setup, `cblabs-org/esp32-app-foundation` submodule instructions, native test floor, and PR workflow (`6,856 B`).
`recipe · kind: procedural · anchors: CONTRIBUTING.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-f0f2f65f] [`README.md`](../README.md) — Beta tester recruitment guide, hardware overview, v1 stock runaway limitation disclosure, mechanical `VIN`/`USB-C` power switch procedure, and public `cblabs-org/esp32-app-foundation` (`v1.0.0-beta.2`) submodule clone instructions (`14,130 B`).
`recipe · kind: procedural · anchors: README.md · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`
