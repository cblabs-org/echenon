---
schema_version: 1
charter:
  pr_id: PR-23
  programme_id: prog-default
  slug: pr-23-production-ota
  title: Production OTA, BLE Coexistence & Track 3 E2E Verification
  branch: feat/pr-23-production-ota
  base_branch: main
  depends_on:
  - PR-22
  allowed_modules:
  - framework
  - CMakeLists.txt
  - platformio.ini
  - .gitignore
  - hardware/ex3-waveshare-nano/sdkconfig.defaults
  - include/publicKey.hpp
  - src/main.cpp
  - src/echenon/EchenonModule.cpp
  - src/echenon/EchenonModule.h
  - test/test_native/
  - docs/
  - SPEC.md
  - README.md
  - CHANGELOG.md
  required_skills:
  - framework-expert
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: f432c46c57660a84594944c4c8e54ee42cdfe1f6574b5ea3c733b42825d29570
status: GRADUATED
approved_at: '2026-12-06T21:50:35.467782Z'
github_pr: 4
work_orders:
- id: WO-23.1
  slug: wo1-framework-build-keys
  title: Framework Bump, Build/SDKConfig Hardening & RSA-2048 Key Generation
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 40e2cd51e47c8671fa0573bc9acdce5f898d1785
- id: WO-23.2
  slug: wo2-ota-wiring-mcp-schemas
  title: OTA Application Wiring, Active-Ride Deferral, BLE Coexistence & Flash-Resident
    MCP Schemas
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: a85b02ea1797252420d33d628377d45bc76620c9
- id: WO-23.5
  slug: wo5-framework-beta6-bump
  title: Framework Submodule Bump to v1.0.1-beta.6 (0cc9108e) & Build Verification
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: e9231cc016f4153452c5770ca90027d9384dd13a
- id: WO-23.3
  slug: wo3-track3-ota-e2e-verification
  title: Track 3 On-Device E2E Verification (ex3-waveshare-nano) & Coexistence Benchmark
  complexity: interactive
  status: COMPLETED
  attempts: 1
  commit_sha: af56292c6eb1fcf5a3f0cf32c80e99ff7c380c3a
- id: WO-23.4
  slug: wo4-doc-sync
  title: Documentation Sync (SPEC.md, README.md, CHANGELOG.md, docs/)
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: f173494dc75c8d4655390fec20dedecf52e44cf4
---

# PR-23 — Production OTA, BLE Coexistence & Track 3 E2E Verification

> **Programme:** Echenon Firmware (`Track A, Thread 2` — Production OTA & `v1.0.0` readiness)
> **Target Base:** `feat/pr-22-v1-polish` (`9a332a0`, stacked on `PR-22` to inherit `WO-22.5`'s `pioarduino 55.03.313` toolchain bump)
> **Branch:** `feat/pr-23-production-ota`
> **Upstream Reference:** `cblabs-org/esp32-app-foundation` PR #335 (`919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`, closing `#103`, `#104`, `#226`, `#227`, `#230`, `#320`, `#321`) + PR #338 (**`v1.0.1-beta.6`** = `0cc9108e1a425bf1faa0d4c5dc275a594df59523` on `main`, closing Echenon-found `#336`, `#337`, plus `#339` and the `AuditModule::auditSync()` semaphore use-after-free) + PR #342 (**`v1.0.1-beta.7`** = `d795a9aa5ea17d139f22451fae187f139cd53b11` on branch `fix/ble-ota-teardown-340`, resolving `#340`: worker-owned BLE `FullTeardown`, bounded central connect timeout, and `NimBLEClient` deletion before `deinit`) + **PR #343** (`fb548c85bf1216b704ffb2902eeeed2fba98236a` on `main`, tree-identical to `v1.0.1-beta.9`, resolving `#341` & `#340`: unified Dedicated OTA Maintenance Boot `BootMode::OtaMaintenance` replacing runtime `BLEOtaMode::Pause`/`FullTeardown`)
> **Charter Amendment (2026-12-07):** Framework pin moved from `919eb4ce` to `v1.0.1-beta.6` (`0cc9108e`) after Track 3 on `919eb4ce` hit `#336` (manual push-OTA stall-guard `millis()` underflow) and `#337` (pull-OTA 5 s TWDT panic). All WO-23.3 evidence captured on `919eb4ce` firmware (`v0.3.0-dev.52`/`dev.53`) is void; Track 3 restarts from Phase 0 on `v1.0.1-beta.6`.
> **Charter Amendment (2026-12-13):** Framework pin moved from `v1.0.1-beta.6` (`0cc9108e`) to `v1.0.1-beta.7` (`d795a9aa`) after `WO-23.3` on `beta.6` hit `#340` during `BLEOtaMode::FullTeardown`. Note: PR #342 is currently open upstream (pre-merge verification tag); once merged to upstream `main`, re-pin to the merged `main` commit/tag if needed before `v1.0.0` stable.
> **Charter Amendment (2026-12-13, PR #343):** Framework pin moved from pre-merge `v1.0.1-beta.7` (`d795a9aa`, PR #342) to merged `origin/main` commit `fb548c85bf1216b704ffb2902eeeed2fba98236a` (PR #343, tree-identical to `v1.0.1-beta.9`) after `v1.0.1-beta.7` exposed a `BLEStack::deinit()` `s_serverCallbacks` UAF during runtime teardown and upstream replaced runtime BLE teardown (`BLEOtaMode::Pause`/`FullTeardown`) with unified Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, `#341`/`#340`). `WO-23.7` bumps `framework` and adapts `src/main.cpp` (removing `bleManager.setOtaMode(...)` and guarding consumer post-`app.begin()` init with `!app.isOtaMaintenanceBoot()`); `WO-23.3` executes PR #343's Maintenance-Boot Track 3 E2E with fresh `v0.3.0-dev.60+` tags.
> **Closes:** Remaining `WITH_OTA` half of `PR-04a`

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Background

Port Echenon (`ex3-waveshare-nano`) to `cblabs-org/esp32-app-foundation` `main` commit **`fb548c85bf1216b704ffb2902eeeed2fba98236a`** (merged PR #343, tree-identical to `v1.0.1-beta.9`, superseding `v1.0.1-beta.7` / `d795a9aa`), enable production signed HTTPS Pull-OTA (`WITH_OTA`), adopt Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, `#341`/`#340`) alongside active-ride deferral (`#226`, `#320`, `#321`), configure Echenon's dedicated RSA-2048 signing pipeline, and execute **Track 3** on-device E2E verification on `ex3-waveshare-nano` including 5-minute stability soaks on both `app0` and `app1`.

### 1.2 Core Scope & Deliverables

1. **Framework Upgrade & Developer Doc Review:**
   - Bump the `framework` git submodule from `v1.0.0-beta.4` (`cc05a422`) to `fb548c85bf1216b704ffb2902eeeed2fba98236a` (PR #343 on `origin/main`, tree-identical to `v1.0.1-beta.9`). (`WO-23.1`, `WO-23.5`, and `WO-23.6` landed interim pins `919eb4ce`, `v1.0.1-beta.6`/`0cc9108e`, and `v1.0.1-beta.7`/`d795a9aa`; a follow-up Work Order (`WO-23.7`) must move `framework` to `fb548c85` and adapt `src/main.cpp` before `WO-23.3` runs.)
   - PR #343 removes runtime `BLEOtaMode` / `bleManager.setOtaMode(...)` and replaces it with `BootMode::OtaMaintenance` (`Application::isOtaMaintenanceBoot()` / `IOtaMaintenanceModule`); remove the `bleManager.setOtaMode(...)` call and guard consumer post-`app.begin()` init with `!app.isOtaMaintenanceBoot()` in `src/main.cpp`, then re-verify native tests and all 3 ESP32-S3 builds.
   - Review updated framework references before editing: `framework/docs/developer/adr/adr-ota-maintenance-boot.md`, `framework/docs/developer/ota-update-system.md`, `framework/docs/developer/ota-e2e-test-plan.md` (**Track 3**), `framework/docs/developer/security.md`, and `framework/docs/developer/performance-guide.md`.

2. **Gate 3 `PROJECT_VER` Propagation (`CMakeLists.txt`):**
   - Include `.pio/ota_project_ver.cmake` immediately **before** `include($ENV{IDF_PATH}/tools/cmake/project.cmake)` in root `CMakeLists.txt` so `framework/scripts/inject_version.py` propagates `BUILD_VERSION` into `esp_app_desc_t.version`:
     ```cmake
     if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake")
         include("${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake")
     endif()
     include($ENV{IDF_PATH}/tools/cmake/project.cmake)
     ```

3. **`sdkconfig.defaults` — Rollback, PSRAM TLS/lwIP Offload (`#321`) & PR-29 mbedTLS:**
   - Add `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` to `hardware/ex3-waveshare-nano/sdkconfig.defaults`.
   - Preserve existing `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, PR-29 mbedTLS (`CONFIG_MBEDTLS_DYNAMIC_BUFFER=y`, `CONFIG_MBEDTLS_SSL_KEEP_PEER_CERTIFICATE=n`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE=y`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEFAULT_CMN=y` — **never** `DEFAULT_NONE=y`, `CONFIG_MBEDTLS_SSL_ALPN=y`, `CONFIG_MBEDTLS_SSL_RENEGOTIATION=n`, `CONFIG_MBEDTLS_CLIENT_SSL_SESSION_TICKETS=n`, `CONFIG_MBEDTLS_SERVER_SSL_SESSION_TICKETS=n`), and `CONFIG_ESP_TASK_WDT_PANIC=y` in root `sdkconfig.defaults`.
   - Preserve `CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y` (`framework/hardware/_common/sdkconfig.ble.defaults`) and keep flash-writing / OTA task stacks in internal DRAM for SPI XIP-cache safety.

4. **`platformio.ini` Invariants:**
   - Enable `-D WITH_OTA` and add `OTAUpdateManager` to `lib_deps` in `[env:ex3-waveshare-nano]` (inherited by `-diag` and `-rig` unless overridden; verify all 3 ESP32-S3 envs build cleanly).
   - Keep `-DBOARD_ID=\"ex3-waveshare-nano\"` (exact match to PlatformIO env name, 18 chars <= `OTAManifest::kMaxBoardIdLen - 1 = 23`), `-DSECURITY_VERSION=1`, and dual `6 MiB` OTA slots in `hardware/ex3-waveshare-nano/partitions.csv`.
   - Enforce clean rebuilds (`pio_clean` via `pio-antigravity` MCP) between version tags so `esp_app_desc_t.version` stays strictly in sync with `BUILD_VERSION`.

5. **Dedicated RSA-2048 Signing Keys & Single-Repo Release Hosting:**
   - Generate Echenon's dedicated AES-256-encrypted RSA-2048 keypair (`private_key.pem` at Echenon root, `chmod 600`, gitignored via `*.pem`; `include/publicKey.hpp` committed as null-terminated `const` `.rodata` array).
   - **Submodule Path Pitfall:** Do **NOT** execute `framework/scripts/generate_keys.sh` directly inside `framework/` — it computes `PROJECT_ROOT="${SCRIPT_DIR}/.."` and would write `private_key.pem` and `include/publicKey.hpp` inside the `framework/` submodule. Invoke OpenSSL/Python targeting Echenon's root so `framework/` stays completely clean.
   - Store the private key passphrase in `key-manager` under `echenon-ota-signing-passphrase` (`env_var: OTA_SIGN_PASS`) for non-interactive `framework/scripts/deploy_release.py --passphrase-env OTA_SIGN_PASS` signing during Track 3 E2E (owner explicitly authorized this over `03-versioning.md`'s legacy interactive-hang restriction).
   - Add `release/` to `.gitignore`; always clear stale `*.bin` / `*.sig` / `*.sha256` from `./release/` before every `--local` deploy (`create_release()` globs all assets in `./release/`).
   - Single-repo `FrameworkConfig` hosting on `cblabs-org/echenon` `main`:
     - `otaPublicKey`: null-terminated `const` `.rodata` PEM from `include/publicKey.hpp`
     - `otaManifestUrl = "https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json"` (strict `OTA_CA_BUNDLE` -> `esp_crt_bundle` TLS validation, no `setInsecure()` fallback)
     - `otaReleaseNotesUrl = "https://github.com/cblabs-org/echenon/releases/tag/{version}"`
     - `otaToken = nullptr`
   - **Pre-Merge Track 3 Single-Repo Workflow:** Because `otaManifestUrl` points to `main` while development occurs on `feat/pr-23-production-ota`, run `deploy_release.py` during Track 3 with a clean `main` git worktree (`--releases-dir tmp/releases-main --repo cblabs-org/echenon`) so `manifest.json` + `manifest.json.sig` publish to `main` without polluting `feat/pr-23-production-ota`. After pushing, wait for `raw.githubusercontent.com` Fastly CDN `x-cache: MISS` (300 s TTL) before triggering `/api/ota/check` (do not curl `manifest.json` right before pushing).

6. **Application C++ Wiring (`src/main.cpp` & `EchenonModule`):**
   - Declare `static OTAUpdateManager otaManager;` at file scope under `#ifdef WITH_OTA`; call `app.registerModule(&otaManager)` before `app.begin(config)`; call `otaManager.begin(app)` and `otaManager.markAppValid()` post-init.
   - Configure production defaults: `otaManager.setDefaultAutoCheck(true)` and `otaManager.setDefaultCheckOnBoot(false)` (daily `03:00` unattended check gated by active-ride veto; no unexpected boot-time flash on Wi-Fi connect).
   - Wire active-ride safety veto (`#226`): `otaManager.setDeferralCheck(isRideActiveForOta, nullptr)` (zero-heap static free function, GRAVE-05 compliant) returning `true` (defer) whenever:
     - `sessionManager.getState()` is `SessionState::ACTIVE` or `SessionState::PAUSED`, **or**
     - `echenonModule.getCadenceRPM() > 0.0f` (catches pedaling during the 5 s auto-start delay or with auto-start disabled), **or**
     - `uploadQueue` has an active upload in flight.
   - Wire `otaManager.setPreRebootHook(preRebootForOta, nullptr)` to flush diagnostics/state cleanly before reboot.
   - Remove removed `BLEOtaMode` / `bleManager.setOtaMode(...)` wiring (replaced by PR #343's Dedicated OTA Maintenance Boot `bleInUse() == false`), and guard Echenon's consumer post-`app.begin(config)` initialization (`diagnostics`, `bleCfg`/`hrmClient`/`hrmRepeater`/`ftmsServer`, and `#ifdef WITH_SESSION` `rideStore`/`ridePersistence`/`sessionManager`/uploaders/`uploadQueue`/EventBus subscriptions) with `if (!app.isOtaMaintenanceBoot())` while keeping `timeManager.begin()`, `mcpServer.begin(...)`, `bleManager.begin(app)`, and `otaManager.begin(app)`/`setDeferralCheck`/`setPreRebootHook`/`markAppValid()` outside the guard.
   - Migrate all 5 parameterized MCP tools in `src/echenon/EchenonModule.cpp` (`echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`, `echenon_rig_command`) from heap `JsonDocument` schemas to static flash-resident `constexpr char[]` JSON Schema literals (`#320`).
   - Add native unit tests in `test/test_native/` covering active-ride deferral veto logic and MCP schema registration.

7. **Track 3 On-Device E2E Verification (`ex3-waveshare-nano`) & Doc Sync:**
   - **Headless Target Note:** Per `hardware/ex3-waveshare-nano/board.h:57-58`, Echenon is headless (no LVGL/display). Track 3 runs against Echenon's full production workload (Wi-Fi + BLE FTMS/HR peripheral+central + Portal WebSocket `/ws/echenon/live` + Session/Uploaders + `OTAUpdateManager`).
   - Execute Track 3 of `framework/docs/developer/ota-e2e-test-plan.md` and commit captured evidence under `docs/measurements/phase3/evidence/`:
     1. Manual signed push-OTA via Dedicated OTA Maintenance Boot (`BootMode::Normal` `HTTP 409` `ota_boot_required` gate -> `POST /api/ota {"action":"prepareUpload"}` -> `UploadWindow` with `400` missing sig + `OtaBootResult` return to Normal -> `403` bad sig + `OtaBootResult` return to Normal -> `200` valid signed upload -> boots `app1` and blesses only in `BootMode::Normal`).
     2. Verified rollback (`403` wrong token -> `200` `ROLLBACK` -> cleanly reverts to `app0`).
     3. Two-step live HTTPS pull-OTA (`POST /api/ota/check` non-flashing -> `POST /api/ota {"action":"install"}` -> `HTTP 202` reboot into `BootMode::OtaMaintenance` with `bleInUse() == false`), measuring the `Normal` vs `OtaMaintenance` internal DRAM delta (+~70 KB) and verifying `OtaBootResult` failure/timeout recovery back to `BootMode::Normal` with BLE (`Active` + advertising) and `/ws/echenon/live` recovered post-reboot.
     4. Active-ride deferral veto verification (simulate active ride/cadence and confirm `setDeferralCheck` defers unattended auto-OTA cleanly).
     5. 5-minute post-OTA stability soaks on both `app0` and `app1` (zero reboots/TWDT resets, zero BLE/WS faults, steady heap/PSRAM).
   - Sync `SPEC.md` (§8.5 OTA architecture/deferral), `README.md` (OTA & release workflow), `CHANGELOG.md`, and `docs/`.

### 1.3 Non-Goals

- No edits inside `framework/` source code (submodule bump only; keep `framework/` clean).
- No changes to sensor acquisition, calibration tables, power physics, or BLE GATT protocols.
- No addition of LVGL/display modules (`WITH_DISPLAY_U8G2` / `WITH_DISPLAY_LVGL` / `WITH_BUTTONS` remain excluded per `board.h:57-58`).

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

1. **Governance & Tooling:**
   - Follow `.agents/rules/03-versioning.md` (Tag -> Clean Build -> Flash) before every hardware upload; only use `dev` tags (`v0.X.Y-dev.N`) autonomously unless user explicitly approves `beta`/`stable` tags.
   - Use `key-manager` (`echenon-ota-signing-passphrase` -> `OTA_SIGN_PASS`) with `--passphrase-env OTA_SIGN_PASS` for Track 3 `deploy_release.py` runs as authorized by the owner.
   - Follow `.agents/rules/04-mcp-tooling.md`: use `pio-antigravity` MCP tools (`pio_test`, `pio_build`, `pio_clean`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`) rather than raw `pio` or `esptool` CLI commands.
2. **GRAVE-05 Compliance:** `isRideActiveForOta` and `preRebootForOta` hooks must be stateless/zero-heap free functions; no `std::function` heap allocations in hot paths or OTA callbacks.
3. **Submodule & Clean-Build Discipline:** Keep `framework/` free of untracked key/header artifacts; always run `pio_clean` before building a newly tagged version so `esp_app_desc_t.version` matches `BUILD_VERSION`.
4. **Required Skills:** `framework-expert`, `pio-antigravity` (assigned per Work Order by Tier 2 PA).

## 3. Implementation Plan & Work Order Breakdown

### WO-23.1 — Framework Bump, Build/SDKConfig Hardening & RSA-2048 Key Generation
- **Slug:** `wo1-framework-build-keys`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `framework`, `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/ex3-waveshare-nano/sdkconfig.defaults`, `include/publicKey.hpp`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Bump `framework` submodule to `919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`, add Gate 3 `.pio/ota_project_ver.cmake` include to `CMakeLists.txt`, add PSRAM lwIP/mbedTLS offload flags to `hardware/ex3-waveshare-nano/sdkconfig.defaults`, enable `-D WITH_OTA` and `OTAUpdateManager` in `platformio.ini`, add `release/` to `.gitignore`, generate Echenon's AES-256 RSA-2048 keypair (`private_key.pem` gitignored + `include/publicKey.hpp` committed) via `key-manager` (`echenon-ota-signing-passphrase`), and verify clean `pio_build` across all 3 ESP32-S3 targets.

### WO-23.2 — OTA Application Wiring, Active-Ride Deferral, BLE Coexistence & Flash-Resident MCP Schemas
- **Slug:** `wo2-ota-wiring-mcp-schemas`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `src/main.cpp`, `src/echenon/EchenonModule.h`, `src/echenon/EchenonModule.cpp`, `test/test_native/`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Wire `OTAUpdateManager`, `FrameworkConfig` (`otaPublicKey`, single-repo `otaManifestUrl`, `otaReleaseNotesUrl`), `setDefaultAutoCheck(true)` / `setDefaultCheckOnBoot(false)`, zero-heap `isRideActiveForOta` & `preRebootForOta`, and `bleManager.setOtaMode(BLEOtaMode::Pause)` in `src/main.cpp`; migrate all 5 parameterized MCP tools in `EchenonModule.cpp` to flash-resident `constexpr char[]` schemas (`#320`); add native unit tests in `test/test_native/test_ota_deferral_and_mcp.cpp`; verify `pio_test` (`native`) and clean `pio_build` across all 3 ESP32-S3 targets.

### WO-23.5 — Framework Submodule Bump to `v1.0.1-beta.6` (`0cc9108e`) & Build Verification
- **Slug:** `wo5-framework-beta6-bump`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `framework`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Runs before `WO-23.3`. Bump the `framework` git submodule from `919eb4ce` to `v1.0.1-beta.6` (`0cc9108e1a425bf1faa0d4c5dc275a594df59523`, fixing `#336`, `#337`, `#339`, and `AuditModule::auditSync()` UAF), verify `pio test -e native --verbose`, clean-build all 3 ESP32-S3 targets via `pio-antigravity` MCP, and record RAM/flash/symbol deltas vs `WO-23.2` (`66,984 B` RAM, `1,904,919 B` flash, `13,684` symbols).

### WO-23.6 — Framework Submodule Bump to `v1.0.1-beta.7` (`d795a9aa`) & Build Verification
- **Slug:** `wo6-framework-beta7-bump`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `framework`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Runs before `WO-23.3` resumes. Bump the `framework` git submodule from `v1.0.1-beta.6` (`0cc9108e`) to `v1.0.1-beta.7` (`d795a9aa5ea17d139f22451fae187f139cd53b11`, upstream PR #342 fixing `#340` worker-owned `BLEOtaMode::FullTeardown`, bounded central connect timeout, and `NimBLEClient` deletion before `deinit`), verify `pio test -e native --verbose`, clean-build all 3 ESP32-S3 targets via `pio-antigravity` MCP, and record RAM/flash/symbol deltas vs `WO-23.5` (`67,112 B` RAM, `1,904,083 B` flash, `13,684` symbols).

### WO-23.7 — Framework Submodule Bump to PR #343 (`fb548c85`) & Dedicated OTA Maintenance Boot Adaptation
- **Slug:** `wo7-framework-pr343-ota-maintenance-boot`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `framework`, `src/main.cpp`
- **Required Skills:** `framework-expert`, `pio-antigravity`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Runs before `WO-23.3`. Bump `framework` submodule from `v1.0.1-beta.7` (`d795a9aa`) to merged PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`, resolving `#341` & `#340`), remove deleted `bleManager.setOtaMode(BLEOtaMode::Pause);` from `src/main.cpp`, guard consumer post-`app.begin(config)` initialization (`diagnostics`, `bleCfg`/`hrmClient`/`hrmRepeater`/`ftmsServer`, `#ifdef WITH_SESSION` block) with `if (!app.isOtaMaintenanceBoot())`, verify `pio test -e native --verbose`, clean-build all 3 ESP32-S3 targets via `pio-antigravity` MCP, and record RAM/flash/symbol deltas vs `WO-23.6` (`67,128 B` RAM, `1,906,499 B` flash, `13,692` symbols).

### WO-23.3 — Track 3 On-Device E2E Verification (`ex3-waveshare-nano`) — Dedicated OTA Maintenance Boot
- **Slug:** `wo3-track3-ota-e2e-verification`
- **Complexity:** `interactive` (`Model: "inherit"`)
- **Allowed Files:** `src/main.cpp`, `docs/measurements/phase3/evidence/`
- **Required Skills:** `framework-expert`, `pio-antigravity`, `key-manager`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Execute PR #343 Track 3 of `framework/docs/developer/ota-e2e-test-plan.md` on `fb548c85` (`BootMode::OtaMaintenance`) firmware using fresh `v0.3.0-dev.60+` tags (`tmp/track3-pr343/`): Normal-boot `HTTP 409` `ota_boot_required` gate -> `prepareUpload` -> `UploadWindow` (`400` missing sig + `OtaBootResult` return to Normal -> `403` bad sig + `OtaBootResult` return to Normal -> `200` valid signed upload -> boots `app1`, blesses only in `BootMode::Normal`), verified rollback (`403` -> `200` `ROLLBACK` -> `app0`), two-step live HTTPS pull-OTA (`POST /api/ota/check` -> `POST /api/ota {"action":"install"}` `HTTP 202` -> `BootMode::OtaMaintenance` with `bleInUse() == false`), `Normal` vs `OtaMaintenance` DRAM delta (+~70 KB), `OtaBootResult` failure/timeout recovery back to Normal with BLE `Active` + `/ws/echenon/live`, active-ride deferral veto check (`#226`), dual-partition 5-min stability soaks on `app0` and `app1`, and commit evidence under `docs/measurements/phase3/evidence/`.

### WO-23.4 — Documentation Sync (`SPEC.md`, `README.md`, `CHANGELOG.md`, `docs/`)
- **Slug:** `wo4-doc-sync`
- **Complexity:** `standard` (`Model: "flash"`)
- **Allowed Files:** `SPEC.md`, `README.md`, `CHANGELOG.md`, `docs/`
- **Required Skills:** `framework-expert`
- **Verification Command:** `pio test -e native --verbose`
- **Scope:** Sync `SPEC.md` (§3.5, §8.5, §12/§15), `README.md`, `docs/beta-build-guide.md`, and `CHANGELOG.md` (`## [Unreleased]`) with `framework` PR #343 (`fb548c85`, tree-identical to `v1.0.1-beta.9`), enabled `WITH_OTA`, Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, `#341`/`#340`), active-ride deferral (`#226`), release workflow, Track 3 E2E evidence (`WO-23.3` on `fb548c85`), and `PR-04a` closure.

## 4. Outcome & Session Log

- **2026-12-06:** User approved 4-Work-Order decomposition (`WO-23.1`–`WO-23.4`) and unlocked dedicated `echenon-ota-signing-passphrase` (`OTA_SIGN_PASS`) in `key-manager`; Tier 2 PA authored Part II and `wo1`–`wo4` specs.
- **2026-12-06 (`WO-23.1`):** Completed (`40e2cd51`, `rcpt_7817fc493304`, `271/271` native tests). Bumped `framework` to `919eb4ce`, wired Gate 3 `.pio/ota_project_ver.cmake` in `CMakeLists.txt`, enabled PSRAM lwIP/mbedTLS offload (`#321`) in `hardware/ex3-waveshare-nano/sdkconfig.defaults`, enabled `-D WITH_OTA` + `OTAUpdateManager` in `platformio.ini`, added `release/` to `.gitignore`, generated dedicated RSA-2048 keys (`private_key.pem` `0600` gitignored; `include/publicKey.hpp` committed), and clean-built all 3 ESP32-S3 targets (`ex3-waveshare-nano`: `60,368 B` RAM, `1,839,723 B` flash).
- **2026-12-06 (`WO-23.2`):** Completed (`a85b02ea`, `rcpt_07be1798212e`, `276/276` native tests). Wired `OTAUpdateManager`, single-repo `FrameworkConfig`, `setDefaultAutoCheck(true)`/`setDefaultCheckOnBoot(false)`, zero-heap `isRideActiveForOta` (`#226`) & `preRebootForOta`, and pre-config `BLEOtaMode::Pause` (`#230`) in `src/main.cpp`; migrated 5 parameterized MCP tools in `EchenonModule.cpp` to flash-resident `constexpr char[]` schemas (`#320`); added `test/test_native/test_ota_deferral_and_mcp.cpp`; clean-built all 3 ESP32-S3 targets (`ex3-waveshare-nano`: `66,984 B` RAM, `1,904,919 B` flash, `13,684` symbols). Pausing before `WO-23.3` (`interactive`) for user hardware touch-in.
- **2026-12-10 (`WO-23.5` added):** Chief Architect amended and locked `PR-23` Charter (`9089d48`) moving target framework pin from `919eb4ce` to `v1.0.1-beta.6` (`0cc9108e`, fixing `#336`, `#337`, `#339`, and `AuditModule::auditSync()` UAF) and voiding prior `919eb4ce` (`v0.3.0-dev.52`/`dev.53`) Track 3 evidence. Added `WO-23.5` (`wo5-framework-beta6-bump`, `complexity: standard`) before `WO-23.3` and updated `WO-23.3`/`WO-23.4` specs accordingly.
- **2026-12-10 (`WO-23.5`):** Completed (`e9231cc0`, `rcpt_9447ada24fca`, `276/276` native tests). Bumped `framework` submodule to `v1.0.1-beta.6` (`0cc9108e1a425bf1faa0d4c5dc275a594df59523`, 5 upstream commits, zero consumer API breaks) and clean-built all 3 ESP32-S3 targets via `pio-antigravity` MCP: `ex3-waveshare-nano` `67,112 B` RAM (`+128 B` vs `WO-23.2`), `1,904,083 B` flash (`-836 B` vs `WO-23.2`), `13,684` symbols (`0` delta); `-diag` `67,416 B` RAM / `1,922,323 B` flash; `-rig` `67,200 B` RAM / `1,910,779 B` flash.
- **2026-12-10 (`WO-23.3` on `beta.6` → `#340`):** Tests 1 (push-OTA `400`/`403`/`200`), 2 (rollback `403`/`200`), 3A (`BLEOtaMode::Pause` live HTTPS pull-OTA `dev.54 -> dev.55`, `71,131 B` steady / `40,380 B` min DRAM), and 5A (`app1` 5-min soak, `0 B` leak, `598` WS frames) passed on `v1.0.1-beta.6`, before Phase 4C (`BLEOtaMode::FullTeardown`) exposed upstream `#340` (`performOtaFullTeardown_()` forced `vTaskDelete(_workerTask)` during active `hr_client` `NimBLEClient::connect()`, deadlocking `NimBLEDevice::deinit(true)` while holding `_stateMutex`).
- **2026-12-13 (`WO-23.6` added):** Chief Architect amended and locked `PR-23` Charter (`a2bfeb2`, `charter_hash: f93e96d7...`) moving target framework pin to `v1.0.1-beta.7` (`d795a9aa`, upstream PR #342 fixing `#340`). Added `WO-23.6` (`wo6-framework-beta7-bump`, `complexity: standard`) before `WO-23.3` and aligned `WO-23.3`/`WO-23.4` specs for `v1.0.1-beta.7` + fresh `v0.3.0-dev.57+` tags.
- **2026-12-13 (`WO-23.6`):** Completed (`75cb0684`, `rcpt_16638d551cda`, `276/276` native tests). Bumped `framework` submodule to `v1.0.1-beta.7` (`d795a9aa5ea17d139f22451fae187f139cd53b11`, upstream PR #342 fixing `#340` worker-owned `BLEOtaMode::FullTeardown`, zero consumer API breaks) and clean-built all 3 ESP32-S3 targets via `pio-antigravity` MCP: `ex3-waveshare-nano` `67,128 B` RAM (`+16 B` vs `WO-23.5`), `1,906,499 B` flash (`+2,416 B`), `13,692` symbols (`+8`); `-diag` `67,424 B` RAM / `1,923,459 B` flash; `-rig` `67,208 B` RAM / `1,911,931 B` flash.
- **2026-12-13 (`WO-23.3` on `beta.7` → `BLEStack::deinit()` UAF → PR #343):** Tests 1, 2, 3A (`Pause`), and 5A (`app1` 5-min soak) passed and `#340` central cancel was verified (5 ms), before Phase 4C exposed a `BLEStack::deinit()` `s_serverCallbacks` UAF during runtime teardown. Upstream replaced runtime BLE teardown with unified Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`, PR #343, `fb548c85`).
- **2026-12-13 (`WO-23.7` added):** Chief Architect amended and locked `PR-23` Charter (`122f4a3`, `charter_hash: 05d163d6...`) pinning `framework` to merged PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`). Added `WO-23.7` (`wo7-framework-pr343-ota-maintenance-boot`, `complexity: standard`) before `WO-23.3` and aligned `WO-23.3`/`WO-23.4` specs for Dedicated OTA Maintenance Boot + fresh `v0.3.0-dev.60+` tags.
- **2026-12-13 (`WO-23.7`):** Completed (`9768df81`, `rcpt_dc90237d8e54`, `276/276` native tests). Bumped `framework` submodule to merged PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, Dedicated OTA Maintenance Boot `#341`/`#340`), removed `bleManager.setOtaMode(BLEOtaMode::Pause);` from `src/main.cpp`, wrapped consumer post-`app.begin(config)` initialization (`diagnostics`, BLE `slowRetryMs`/clients/repeaters/`ftmsServer`, `#ifdef WITH_SESSION`) in `if (!app.isOtaMaintenanceBoot())`, and clean-built all 3 ESP32-S3 targets via `pio-antigravity` MCP: `ex3-waveshare-nano` `67,248 B` RAM (`+120 B` vs `WO-23.6`), `1,908,519 B` flash (`+2,020 B`), `13,689` symbols (`-3`); `-diag` `67,552 B` RAM / `1,925,647 B` flash; `-rig` `67,336 B` RAM / `1,914,023 B` flash. Reset `pr-23-production-ota/wo3-track3-ota-e2e-verification` onto new tip.
- **2026-12-13 (`WO-23.3`):** Completed (`22d01958`, `rcpt_33046223e9c2`, `276/276` native tests). Full PR #343 Dedicated OTA Maintenance Boot Track 3 E2E passed on `ex3-waveshare-nano` (`v0.3.0-dev.60` / `v0.3.0-dev.61`): Normal `409 ota_boot_required` gate, `prepareUpload`/`UploadWindow` `+93,344 B` (`+91.2 KiB`) free DRAM (`76,783 -> 170,127 B`, max block `2.97x` `31,744 -> 94,208 B`), `400`/`403` + `OtaBootResult` auto-return to Normal, `200` push-OTA -> `app1`, `403`/`200` `ROLLBACK` -> `app0`, live HTTPS pull-OTA `202` -> `BootMode::OtaMaintenance` (`163,519 B` steady / `126,352 B` min DRAM, `9,728 B` stack HWM free, `409` concurrency guard, Gate 3 + SHA-256 + RSA-2048 PASS), 120 s `UploadWindow` timeout `OtaBootResult` recovery, active-ride deferral (`ACTIVE`/`PAUSED` -> `409 ota_deferred`), and dual-partition 5-min stability soaks (`app0`: `300.58 s`, `600` WS frames, `0` faults; `app1`: `300.37 s`, `599` WS frames, `0 B` DRAM drift, `0` faults). Filed upstream `cblabs-org/esp32-app-foundation#344` for Phase 6 HTTP MCP `ota_check_now` 8 KB `httpd` stack overflow (non-blocking; Echenon defaults to `MCP readOnly: true`). Committed evidence at `docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` and `pr23-ota-e2e-serial.log`.
- **2026-12-13 (`WO-23.4`):** Completed (`416bbcc4`, `rcpt_cb7897315022`, `276/276` native tests). Synced `SPEC.md` (§1.3, §1.5, §3.4/§3.5, §4.6, §8.5, §12.2, §15.6/§15.10/§15.11, Appendix J Journey 7), `README.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, `docs/implementation-strategy.md`, and `CHANGELOG.md` (`## [Unreleased]`) with PR #343 (`fb548c85` / `v1.0.1-beta.9`) Dedicated OTA Maintenance Boot, `WITH_OTA`, active-ride deferral (`#226`), Track 3 E2E metrics, upstream `#344`, and `PR-04a` closure. Dispatching Step 6A Cold-Firewall Audit (`pa-auditor`).

<!-- pa:graduation-summary start -->
### Graduation Summary (`PR-23` / `pr-23-production-ota` — `GRADUATED`)

- **Completed Date:** 2026-12-06
- **Graduation Mode:** `external`
- **Latest Audit:** Round 2 — `APPROVED` (`4d112eb46a60`)

| WO-ID | Status | Attempts | Commit SHA |
|---|---|---|---|
| WO-23.1 | COMPLETED | 1 | `40e2cd51e47c` |
| WO-23.2 | COMPLETED | 1 | `a85b02ea1797` |
| WO-23.5 | COMPLETED | 1 | `e9231cc016f4` |
| WO-23.3 | COMPLETED | 1 | `af56292c6eb1` |
| WO-23.4 | COMPLETED | 1 | `f173494dc75c` |
<!-- pa:graduation-summary end -->
