---
schema_version: 1
pr_id: PR-23
github_pr: null
audit_round: 1
head_sha: 9ccf07712ff0246f3d98598576a2e80982168350
auditor_harness: antigravity
verdict: APPROVED
findings: []
---

<!-- pa:audit pr_id=PR-23 round=1 head_sha=9ccf07712ff0246f3d98598576a2e80982168350 verdict=APPROVED blocking=0 major=0 minor=0 -->

**Audit Verdict:** APPROVED (0 blocking, 0 non-blocking)

# Cold-Firewall Audit Report: PR-23 Round 1


## Executive Summary
Cold-firewall audit of `PR-23` (`feat/pr-23-production-ota` at `9ccf07712ff0246f3d98598576a2e80982168350`) against base `feat/pr-22-v1-polish` (`47797360`), the locked Part I `PR Charter` (`charter_hash: 05d163d698ce4378aa8b0b2f812026653c0fb983a2036c4934eaf3cc37f8a4da`), and `SPEC.md`.

All five audit axes pass with zero blocking or non-blocking findings. `PR-23` pins `framework` cleanly to `cblabs-org/esp32-app-foundation` PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`), enables production signed HTTPS Pull-OTA (`WITH_OTA`) and Dedicated OTA Maintenance Boot (`BootMode::OtaMaintenance`), wires zero-heap active-ride deferral (`#226`) and pre-reboot checkpoint flushing, migrates all 5 parameterized MCP tool schemas to flash-resident `constexpr char[]` literals (`#320`), passes all `276 / 276` native unit tests, and provides comprehensive redacted Track 3 on-device E2E evidence including dual-partition 5-minute coexistence soaks.

---


## 1. Specification Alignment (`spec_alignment`) — PASS
- **Framework Submodule Pin (`framework`):** Pinned to `fb548c85bf1216b704ffb2902eeeed2fba98236a` (PR #343, `BootMode::OtaMaintenance`); `git -C framework status --porcelain` is completely clean.
- **Gate 3 `PROJECT_VER` Propagation (`CMakeLists.txt:33-35`):** Conditionally includes `${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake` immediately before `include($ENV{IDF_PATH}/tools/cmake/project.cmake)`.
- **`sdkconfig.defaults` & PSRAM Offload (`hardware/ex3-waveshare-nano/sdkconfig.defaults:46-50`):** Adds `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` while preserving `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, PR-29 mbedTLS (`CONFIG_MBEDTLS_DYNAMIC_BUFFER=y`, `CONFIG_MBEDTLS_SSL_KEEP_PEER_CERTIFICATE=n`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE=y`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEFAULT_CMN=y`, `CONFIG_MBEDTLS_SSL_ALPN=y`, `CONFIG_MBEDTLS_SSL_RENEGOTIATION=n`, session tickets disabled, no `DEFAULT_NONE=y`), `CONFIG_ESP_TASK_WDT_PANIC=y`, and `CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y`.
- **`platformio.ini` Invariants:** Enables `-D WITH_OTA` and `OTAUpdateManager` in `[env:ex3-waveshare-nano]` (inherited by `-diag` and `-rig`), keeping `-DBOARD_ID=\"ex3-waveshare-nano\"` (18 chars <= 23), `-DSECURITY_VERSION=1`, and dual 6 MiB OTA slots (`app0`/`app1` in `hardware/ex3-waveshare-nano/partitions.csv`).
- **Dedicated RSA-2048 Signing & Single-Repo Hosting (`include/publicKey.hpp`, `.gitignore`, `src/main.cpp:238-245`):**
  - `include/publicKey.hpp` verified via OpenSSL as a valid 2048-bit RSA public key (`const unsigned char public_key_pem[]`, 452 bytes, null-terminated in `.rodata`).
  - `private_key.pem` at project root has `0600` permissions and is gitignored (`*.pem`); `release/` is gitignored.
  - `FrameworkConfig` sets `otaPublicKey`, `otaManifestUrl = "https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json"`, `otaReleaseNotesUrl = "https://github.com/cblabs-org/echenon/releases/tag/{version}"`, and `otaToken = nullptr` with strict `esp_crt_bundle` TLS (zero `OTA_ALLOW_UNSIGNED` / `setInsecure`).
- **Application C++ Wiring (`src/main.cpp`, `src/echenon/EchenonModule.h`, `src/echenon/EchenonModule.cpp`):**
  - File-scope `static OTAUpdateManager otaManager;` under `#ifdef WITH_OTA`; `setDefaultAutoCheck(true)` and `setDefaultCheckOnBoot(false)` configured before `app.registerModule(&otaManager)` and `app.begin(config)`.
  - Removed deprecated `BLEOtaMode` / `bleManager.setOtaMode(...)`; wrapped consumer post-`app.begin(config)` initialization (`diagnostics`, BLE `slowRetryMs`/clients/repeaters/`ftmsServer`, `#ifdef WITH_SESSION` storage/uploaders/EventBus) in `if (!app.isOtaMaintenanceBoot())` while keeping `timeManager.begin()`, `mcpServer.begin(...)`, `bleManager.begin(app)`, and `otaManager.begin(app)` / `setDeferralCheck` / `setPreRebootHook` / `markAppValid()` outside the guard.
  - Migrated all 5 parameterized MCP tools (`echenon_calibration`, `echenon_recalibration`, `echenon_upload_power_table`, `echenon_set_ftms_smoothing`, `echenon_rig_command`) to flash-resident `inline constexpr char[]` literals (`echenon::mcp_schemas::k*SchemaJson`) with exact contract parity.
- **Documentation Sync:** `SPEC.md` (§1.3, §1.5, §3.4/§3.5, §4.6, §8.5, §12.2, §15.6/§15.10/§15.11, Appendix J Journey 7), `README.md`, `CHANGELOG.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, and `docs/implementation-strategy.md` are cleanly synced with zero stale pre-PR-23 OTA deferral/disabled claims.

---


## 2. Architectural Invariants (`invariants`) — PASS
- **GRAVE-05 Zero-Heap Compliance:** `isRideActiveForOta(void*)`, `preRebootForOta(void*)`, and `EchenonModule::shouldDeferOta(...)` are stateless free/static functions with zero heap or `std::function` allocations.
- **Flash-Resident MCP Schemas (`#320`):** All 5 parameterized tools pass `constexpr char[]` pointers directly to `MCPToolRegistry::addTool(..., const char*, ...)`, leaving `legacySchemaJson` empty.
- **SPI XIP-Cache & DRAM Headroom:** `CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y` preserved; `ota_worker` task stack (`16,384 B`) allocated in internal DRAM (`MALLOC_CAP_INTERNAL`); Dedicated OTA Maintenance Boot releases BT controller ROM/BSS pre-`setup()` (`+93,344 B` steady DRAM, `126,352 B` min DRAM during live HTTPS TLS stream, `9,728 B` `ota_worker` stack HWM free).
- **Maintenance-Boot Safety of `loop()` and Hooks:** `echenonModule.updateEpoch(getValidEpoch())` updates only scalar `_currentEpoch`; `preRebootForOta` checks `rideStore.isSessionActive()` (default `false` when `rideStore.begin()` is skipped); `isRideActiveForOta` reads safely initialized defaults (`IDLE`, `0.0f` RPM, empty `_jobs`).

---


## 3. Edge Cases & Boundary Conditions (`edge_cases`) — PASS
- **Cadence & Deferral Edge Handling:** `EchenonModule::shouldDeferOta()` checks `std::isfinite(cadenceRpm) && cadenceRpm > 0.0f`, safely rejecting `NaN`, `+Inf`, `-Inf`, `0.0f`, `-0.0f`, and negative values while deferring on any finite positive cadence (including the 5 s auto-start delay), `ACTIVE`/`PAUSED` session, or pending `UploadQueue` job. `#ifndef WITH_SESSION` compiles cleanly with `sessionBusy = false` and `pendingUploads = 0`.
- **Negative & Recovery Paths Verified on Hardware (`WO-23.3`):** Normal-boot `POST /api/ota/upload` rejected (`HTTP 409 ota_boot_required`), missing `.sig` (`HTTP 400`), corrupted `bad.sig` (`HTTP 403`), invalid rollback confirm (`HTTP 403`), concurrent `install` (`HTTP 409`), 120 s `UploadWindow` idle timeout `OtaBootResult` recovery to Normal + BLE `Active`, `ACTIVE`/`PAUSED` deferral (`HTTP 409 ota_deferred`), invalid channel `"nightly"` (`HTTP 400`), and `updatesEnabled=false` abort.
- **Upstream `#344` Disclosure:** HTTP MCP `ota_check_now` 8 KB `httpd` stack overflow is filed upstream (`cblabs-org/esp32-app-foundation#344`) and accurately documented as non-blocking (Echenon ships with MCP `readOnly: true` by default; `POST /api/ota/check` executes cleanly).

---


## 4. Test Quality & Verification Floor (`test_quality`) — PASS
- **Verification Floor Independently Verified:** `pio test -e native --verbose` passed **276 / 276** tests across 31 test suites in `0.411 s`.
- **New Unit Tests (`test/test_native/test_ota_deferral_and_mcp.cpp`):** Exercises real `EchenonModule::shouldDeferOta()` across all `SessionState` variants, finite/non-finite cadence boundaries, and pending uploads, plus real `MCPToolRegistry` registration verifying pointer identity (`rawSchemaJson == literal`), zero heap copy (`legacySchemaJson.empty()`), `mutatesState == true`, and complete JSON Schema contract validation for all 5 tools.
- **Track 3 On-Device E2E Evidence (`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` & `pr23-ota-e2e-serial.log`):** Complete transcripts for Phase 0 through Phase 6 and dual-partition 5-minute coexistence soaks (`app0`: `300.58 s`, `600` WS frames, `0` faults; `app1`: `300.37 s`, `599` WS frames, `0 B` DRAM drift, `0` faults).

---


## 5. Scope & Repository Hygiene (`scope_hygiene`) — PASS
- **Allowed Modules Compliance:** Every modified product, config, test, and documentation file falls strictly within `charter.allowed_modules`.
- **Clean Worktree & Submodule:** `git status --porcelain` is clean; `framework/` submodule has zero untracked or modified files; zero `.pem` or `release/` files are tracked in git.
- **Redaction Hygiene:** Automated scan of `pr23-ota-e2e-serial.log` (661 lines) and `pr23-ota-e2e-verification.md` confirmed zero leaked private IPs, MAC addresses, SSIDs (`<REDACTED_SSID>`), tokens, passwords, or local usernames.

---


## Verdict
**APPROVED** — `PR-23` fulfills the locked Part I `PR Charter` and `SPEC.md`, upholds all GRAVE-05, security, and DRAM/XIP-cache invariants, passes all `276 / 276` native unit tests and full Track 3 hardware E2E verification, and is ready for graduation.
