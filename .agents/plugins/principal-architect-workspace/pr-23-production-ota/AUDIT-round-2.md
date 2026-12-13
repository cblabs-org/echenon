---
schema_version: 1
pr_id: PR-23
github_pr: 4
audit_round: 2
head_sha: 4d112eb46a60fb7a247ece7014ae7a0c8ddc1e47
auditor_harness: antigravity
verdict: APPROVED
findings: []
---

<!-- pa:audit pr_id=PR-23 round=2 head_sha=4d112eb46a60fb7a247ece7014ae7a0c8ddc1e47 verdict=APPROVED blocking=0 major=0 minor=0 -->

**Audit Verdict:** APPROVED (0 blocking, 0 non-blocking)

# Cold-Firewall Audit Report: PR-23 Round 2 (Post-Rebase onto `main`)


## Executive Summary
Cold-firewall Round 2 audit of rebased `PR-23` (`feat/pr-23-production-ota`, GitHub PR #4, `HEAD` `4d112eb46a60fb7a247ece7014ae7a0c8ddc1e47`) against `main` (`fdfd4ec2303b4c335ee3d54fed22f129c8ba7df7`, post-`PR-22` graduation), the retargeted locked Part I `PR Charter` (`base_branch: main`, `charter_hash: f432c46c57660a84594944c4c8e54ee42cdfe1f6574b5ea3c733b42825d29570`), and `SPEC.md`.

All five normative audit axes pass with zero blocking or non-blocking findings. The rebase onto `main` cleanly preserved all `PR-22` changes (including `CHANGELOG.md` entries under `## [Unreleased]` for both `PR-22` and `PR-23` and the `pioarduino 55.03.313` toolchain), kept the `framework` submodule pinned cleanly to merged upstream PR #343 (`fb548c85bf1216b704ffb2902eeeed2fba98236a`, tree-identical to `v1.0.1-beta.9`), upheld all GRAVE-05, security, DRAM, and SPI XIP-cache invariants, passed all `276 / 276` native unit tests, and retained complete redacted Track 3 on-device E2E evidence.

---


## 1. Specification Alignment (`spec_alignment`) — PASS
- **Post-Rebase Charter & `CHANGELOG.md` Integrity:**
  - `PROJECT.md` Part I Charter is locked (`charter_locked: true`, `base_branch: main`, `github_pr: 4`, `status: STAGED_FOR_AUDIT`) with exact cryptographic match between stored and computed `charter_hash` (`f432c46c57660a84594944c4c8e54ee42cdfe1f6574b5ea3c733b42825d29570`).
  - `CHANGELOG.md` under `## [Unreleased]` cleanly preserves both `PR-23` and `PR-22` entries under `### Added` and `### Changed` with zero dropped bullets or rebase artifacts, and removes only the now-completed `WITH_OTA` Planned item while preserving the v2 MITM roadmap.
- **Framework Submodule Pin (`framework`):** Pinned to `fb548c85bf1216b704ffb2902eeeed2fba98236a` (upstream PR #343, Dedicated OTA Maintenance Boot `BootMode::OtaMaintenance`); `git -C framework status --porcelain` is clean.
- **Gate 3 `PROJECT_VER` Propagation (`CMakeLists.txt:33-36`):** Conditionally includes `${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake` immediately before `include($ENV{IDF_PATH}/tools/cmake/project.cmake)`.
- **`sdkconfig.defaults` & PSRAM Offload (`hardware/ex3-waveshare-nano/sdkconfig.defaults:28-32`):** Adds `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y` while preserving `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, PR-29 mbedTLS (`CONFIG_MBEDTLS_DYNAMIC_BUFFER=y`, `CONFIG_MBEDTLS_SSL_KEEP_PEER_CERTIFICATE=n`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE=y`, `CONFIG_MBEDTLS_CERTIFICATE_BUNDLE_DEFAULT_CMN=y`, no `DEFAULT_NONE=y`, `CONFIG_MBEDTLS_SSL_ALPN=y`, `CONFIG_MBEDTLS_SSL_RENEGOTIATION=n`, session tickets disabled), `CONFIG_ESP_TASK_WDT_PANIC=y`, and `CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y`.
- **`platformio.ini` Invariants:** Enables `-D WITH_OTA` and `OTAUpdateManager` in `[env:ex3-waveshare-nano]` (inherited by `-diag` and `-rig`), keeping `pioarduino 55.03.313`, `-DBOARD_ID=\"ex3-waveshare-nano\"` (18 chars <= 23), `-DSECURITY_VERSION=1`, and dual 6 MiB OTA slots (`app0`/`app1` in `hardware/ex3-waveshare-nano/partitions.csv`).
- **Dedicated RSA-2048 Signing & Single-Repo Hosting (`include/publicKey.hpp`, `.gitignore`, `src/main.cpp:238-245`):**
  - `include/publicKey.hpp` independently verified via OpenSSL as a valid 2048-bit RSA public key (`const unsigned char public_key_pem[]`, 452 bytes including NUL terminator in `.rodata`).
  - `private_key.pem` at project root has `0600` permissions and is gitignored (`*.pem`); `release/` is gitignored; zero `.pem` or `release/` files are tracked.
  - `FrameworkConfig` sets `otaPublicKey`, `otaManifestUrl = "https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json"`, `otaReleaseNotesUrl = "https://github.com/cblabs-org/echenon/releases/tag/{version}"`, and `otaToken = nullptr` with strict `esp_crt_bundle` TLS (zero `OTA_ALLOW_UNSIGNED` / `setInsecure()`).
- **Application C++ Wiring (`src/main.cpp`, `src/echenon/EchenonModule.h`, `src/echenon/EchenonModule.cpp`):**
  - File-scope `static OTAUpdateManager otaManager;` under `#ifdef WITH_OTA`; `setDefaultAutoCheck(true)` and `setDefaultCheckOnBoot(false)` applied before `app.registerModule(&otaManager)` and `app.begin(config)`.
  - Zero `BLEOtaMode` / `bleManager.setOtaMode(...)` remnants; consumer post-`app.begin(config)` initialization (`diagnostics`, BLE `slowRetryMs`/clients/repeaters/`ftmsServer`, `#ifdef WITH_SESSION` storage/uploaders/EventBus) guarded by `if (!app.isOtaMaintenanceBoot())` while `timeManager.begin()`, `mcpServer.begin(...)`, `bleManager.begin(app)`, and `otaManager.begin(app)` / `setDeferralCheck` / `setPreRebootHook` / `markAppValid()` stay outside the guard.
  - All 5 parameterized MCP tools migrated to static flash-resident `inline constexpr char[]` JSON Schema literals (`echenon::mcp_schemas::k*SchemaJson`).
- **Documentation Sync:** `SPEC.md` (§1.3, §1.5, §3.4/§3.5, §4.6, §8.5, §12.2, §15.6/§15.10/§15.11, Appendix J Journey 7), `README.md`, `CHANGELOG.md`, `docs/beta-build-guide.md`, `docs/hardware_specification.md`, and `docs/implementation-strategy.md` are synced cleanly with PR #343 (`fb548c85` / `v1.0.1-beta.9`), `BootMode::OtaMaintenance`, active-ride deferral, Track 3 evidence, upstream `#344`, and `PR-04a` closure.

---


## 2. Architectural Invariants (`invariants`) — PASS
- **GRAVE-05 Zero-Heap Compliance:** `isRideActiveForOta(void*)`, `preRebootForOta(void*)`, and `EchenonModule::shouldDeferOta(...)` are stateless free/static functions with zero heap or `std::function` allocations.
- **Flash-Resident MCP Schemas (`#320`):** All 5 parameterized tools register `constexpr char[]` pointers directly with `MCPToolRegistry::addTool(..., const char*, ...)`, keeping `legacySchemaJson` empty.
- **SPI XIP-Cache & DRAM Headroom:** `CONFIG_BT_NIMBLE_MEM_ALLOC_MODE_INTERNAL=y` preserved; `ota_worker` (`16,384 B`) stack allocated in internal DRAM; `BootMode::OtaMaintenance` releases BT controller ROM/BSS pre-`setup()` (`+93,344 B` steady DRAM `76,783 -> 170,127 B`, `126,352 B` min DRAM during live HTTPS TLS pull-OTA, `9,728 B` `ota_worker` stack HWM free).
- **Maintenance-Boot Safety of `loop()` & Hooks:** `loop()` only propagates scalar `_currentEpoch`; `preRebootForOta` checks `rideStore.isSessionActive()` (default `false` when `rideStore.begin()` is skipped); `isRideActiveForOta` reads safely initialized defaults (`IDLE`, `0.0f` RPM, `0` pending jobs).

---


## 3. Edge Cases & Boundary Conditions (`edge_cases`) — PASS
- **Cadence & Deferral Edge Handling:** `EchenonModule::shouldDeferOta()` checks `std::isfinite(cadenceRpm) && cadenceRpm > 0.0f`, safely rejecting `NaN`, `+Inf`, `-Inf`, `0.0f`, `-0.0f`, and negative values while deferring on any finite positive cadence (covering the 5 s auto-start delay), `ACTIVE`/`PAUSED` session, or pending `UploadQueue` job. `#ifndef WITH_SESSION` cleanly defaults `sessionBusy = false` and `pendingUploads = 0`.
- **Negative & Recovery Paths Verified on Hardware (`WO-23.3`):** Normal-boot `POST /api/ota/upload` (`HTTP 409 ota_boot_required`), missing `.sig` (`HTTP 400`), corrupted `bad.sig` (`HTTP 403`), invalid rollback confirm (`HTTP 403`), concurrent `install` (`HTTP 409`), 120 s `UploadWindow` idle timeout `OtaBootResult` recovery to Normal + BLE `Active`, `ACTIVE`/`PAUSED` deferral (`HTTP 409 ota_deferred`), invalid channel `"nightly"` (`HTTP 400`), and `updatesEnabled=false` abort.
- **Upstream `#344` Disclosure:** HTTP MCP `ota_check_now` 8 KB `httpd` stack overflow is filed upstream (`cblabs-org/esp32-app-foundation#344`) and documented accurately as non-blocking (Echenon ships with MCP `readOnly: true` by default; `POST /api/ota/check` executes cleanly).

---


## 4. Test Quality & Verification Floor (`test_quality`) — PASS
- **Verification Floor Independently Verified on Rebased `HEAD` `4d112eb`:** `pio test -e native --verbose` passed **276 / 276** tests across 31 test suites in `0.341 s`.
- **Unit Tests (`test/test_native/test_ota_deferral_and_mcp.cpp`):** Exercises real `EchenonModule::shouldDeferOta()` across all `SessionState` variants, finite/non-finite cadence boundaries, and pending uploads, plus real `MCPToolRegistry` registration verifying pointer identity (`rawSchemaJson == literal`), zero heap copy (`legacySchemaJson.empty()`), `mutatesState == true`, and exact JSON Schema fields for all 5 tools.
- **Track 3 On-Device E2E Evidence (`docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md` & `pr23-ota-e2e-serial.log`):** Complete Phase 0–6 verification transcripts and dual-partition 5-minute coexistence soaks (`app0`: `300.58 s`, `600` WS frames, `0` faults; `app1`: `300.37 s`, `599` WS frames, `0 B` DRAM drift, `0` faults).

---


## 5. Scope & Repository Hygiene (`scope_hygiene`) — PASS
- **Allowed Modules Compliance:** Every modified product, config, test, and documentation file in `git diff --name-only main..4d112eb46a60fb7a247ece7014ae7a0c8ddc1e47` (18 non-`.agents/` files) falls strictly within `charter.allowed_modules` (0 out-of-scope files).
- **Clean Worktree & Submodule:** `git status --porcelain` is clean; `framework/` submodule has zero untracked or modified files; zero `.pem` or `release/` files are tracked in git.
- **Redaction Hygiene:** Automated scan of `pr23-ota-e2e-verification.md`, `pr23-ota-e2e-serial.log`, and modified source/config files confirmed zero leaked private IPv4 addresses, MAC addresses, SSIDs (`<REDACTED_SSID>`), local usernames/paths, tokens, or secrets.

---


## Verdict
**APPROVED** — Post-rebase `PR-23` (`4d112eb46a60fb7a247ece7014ae7a0c8ddc1e47` against `main` `fdfd4ec`) fulfills the locked Part I `PR Charter` and `SPEC.md`, preserves `PR-22` and `PR-23` `CHANGELOG.md` entries cleanly, upholds all GRAVE-05, security, and DRAM/XIP-cache invariants, passes all `276 / 276` native unit tests and full Track 3 hardware E2E verification, and is ready for graduation.
