---
schema_version: 1
charter:
  pr_id: PR-28
  programme_id: prog-default
  slug: pr-28-framework-v1-0-2-alignment
  title: Framework v1.0.2-beta.1 Alignment, Dependency Upgrades & Hardening Verification
  branch: feat/pr-28-framework-v1.0.2-alignment
  base_branch: main
  depends_on: []
  allowed_modules:
  - framework
  - platformio.ini
  - src/idf_component.yml
  - src/Sensors/BikeSensorModule.hpp
  - src/Ble/
  - src/Session/SessionManager.hpp
  - test/test_native/
  - docs/
  - SPEC.md
  - README.md
  - CHANGELOG.md
  - CONTRIBUTING.md
  required_skills:
  - framework-expert
  - pio-antigravity
  - key-manager
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: 8e31499daa695bff398a1caee9ce452c5a806f1dcc85639f68c22ccfc17df0c9
status: GRADUATED
approved_at: '2026-12-24T12:16:17.336348Z'
github_pr: 13
work_orders:
- id: WO-28.1
  slug: wo1-framework-pin-and-deps
  title: Pin framework to v1.0.2-beta.1 target (4513fcc6) and upgrade platformio.ini
    + src/idf_component.yml
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 9179b10bcfeb4b6024d639cac61cc32375b68dbf
- id: WO-28.2
  slug: wo2-tickable-names-and-tests
  title: Add ITickable::getTickName() overrides to all 5 Echenon tickables and native
    v1.0.2 alignment tests
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 363a874f2d7cf88e5ff611c0f315ffd549b9879d
- id: WO-28.3
  slug: wo3-pre-hw-docs-and-audit-sync
  title: Sync push-OTA .sig-first docs, dependency upgrades, CHANGELOG [Unreleased],
    and pre-hardware release audit baseline
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 790d9597ffd5cb24636b1526fd6cf7d321f0bbfa
- id: WO-28.4
  slug: wo4-hw-verification-and-evidence
  title: Run on-device ex3-waveshare-nano hardening verification and commit PR-28
    evidence (INTERACTIVE STOP GATE)
  complexity: interactive
  status: COMPLETED
  attempts: 1
  commit_sha: 5bca7d16972ef61e113e0176c0564a1244af7410
- id: WO-28.5
  slug: wo5-contributing-evergreen
  title: Remove hardcoded framework version pin and native test counts from CONTRIBUTING.md
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: e86601b690069d386afbabefd4834ed7343aa262
- id: WO-28.6
  slug: wo6-framework-v1-1-0-beta1-bump
  title: Bump framework to v1.1.0-beta.1 (ca8852ca), verify clean 3-env builds, and
    sync docs + CHANGELOG
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 28f35bf80b84b24057e5dfd5f9179457f74a8cff
- id: WO-28.7
  slug: wo7-spec-v1-1-0-beta1-sweep
  title: 'Update SPEC.md references to v1.1.0-beta.1 (ca8852cab5), #380 DataManager
    gate, and WITH_DISPLAY_U8G2GL'
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 913497de881337b9915b5bbdfc471e601780e678
---

# PR-28 — Framework v1.0.2-beta.1 Alignment, Dependency Upgrades & Hardening Verification

> **Programme:** Echenon Firmware (pre-`v1.0.0` upstream hardening & dependency alignment)
> **Target Base:** `main` (`a3847ea`)
> **Branch:** `feat/pr-28-framework-v1.0.2-alignment`
> **Upstream Reference:** `cblabs-org/esp32-app-foundation` tag **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`, superseding untagged `4513fcc6`; PRs `#369`–`#379` plus PR `#381` / `#380` `DataManager` Wi-Fi readiness gate and PR `#382` `U8G2GLDisplay` cutover)
> **Owner Decision (2026-12-24):** Proceed immediately with implementation pinning `framework` to upstream `main` `4513fcc640f0007a7a6c27b2b50b678cf4d82af0` (target commit for `v1.0.2-beta.1`, not yet tagged upstream), execute all non-hardware Work Orders autonomously, and **STOP cleanly before the interactive hardware verification Work Order** (owner is away from hardware for a few days). Stay on Echenon's pre-stable beta series (`v0.3.0-beta.7+`); **do NOT cut Echenon `v1.0.0` stable**.
> **Charter Amendment (2026-12-28):** Target framework pin updated from untagged `4513fcc6` (`v1.0.2-beta.1` target) to official tagged `main` release **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`) before `WO-28.4` hardware verification. Add bounded `WO-28.6` to bump `framework` `4513fcc6 → ca8852ca`, verify clean 3-env ESP32-S3 builds (zero `U8G2GL`/`U8g2` pull-in), and sync `docs/` + `CHANGELOG.md`; keep `WO-28.4` paused at the hardware gate until the owner confirms hardware is ready.

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Background

Align Echenon (`ex3-waveshare-nano`) with `cblabs-org/esp32-app-foundation` **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`, superseding untagged `4513fcc6`), pulling in OTA rollback/upload hardening (`#355`–`#357`, `#359`–`#360`), CPU-0 `httpd` task pinning with cooperative yield (`#358`), precondition log deduplication (`#363`), named rate-limited tick budget warnings (`#362`), Wave 1+2a 3rd-party dependency upgrades (`#378`), header-only fail-closed `SemVer.hpp` + unified Python release/version tooling (`#379`), the `DataManager` Wi-Fi readiness gate (`#381` / `#380`, protecting `UploadQueue` against pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloops and offline fetch churn), and the `U8G2GLDisplay` cutover (`#382`, zero impact on headless Echenon). Follow up with focused on-device hardware verification on `ex3-waveshare-nano` and refresh the release audit and docs while keeping Echenon on pre-stable beta tags.

### 1.2 Core Scope & Deliverables

1. **Upstream Framework Pin (`v1.1.0-beta.1`):**
   - Bump the `framework` git submodule from `v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`) to official tagged `main` release **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`; `WO-28.1` landed interim `4513fcc6`, and `WO-28.6` advances `4513fcc6 → ca8852cab5`), covering PRs `#369`–`#382`:
     - Predecessor-verified rollback (`"ota_rollback"` NVS SHA-256/`project_name`/`SECURITY_VERSION`, `esp_image_verify`), synchronous `409`/`500`-before-`200`, sector-0 scrub on all upload and pull aborts, preserved `lastBootError` across `checkOnBoot` (`#355`–`#357`).
     - Pre-body Normal-boot `409` (`NormalBootUploadRejectHandler` + `SHUT_WR`), `.sig`-first 256-byte enforcement before `Update.begin()`, and duplicate snapshot removal (`#359`–`#360`).
     - `httpd` pinned to CPU 0 at priority 2 (`BOARD_HTTP_TASK_CORE=0`, `BOARD_HTTP_TASK_PRIORITY=2`) with `yieldAfterHttpResponse()` (`#358`).
     - Precondition log deduplication (`#363`), `ITickable::getTickName()`, and 10 s rate-limited named tick budget overrun logs (`#362`).
     - Wave 1+2a dependency upgrades & `web/portal/credits.js` license alignment (`#378`).
     - Header-only fail-closed `include/types/SemVer.hpp` exported via `AppFoundation.h`, removal of bit-packed `lib/SemVer/`, and unified `scripts/semver_tags.py` tooling (`#379`).
     - `DataManager` Wi-Fi readiness gate (`#381` / `#380`): pauses `IDataSource` background fetches (protecting `UploadQueue`) until `WIFI_CONNECTED` and pauses again on `WIFI_DISCONNECTED`, preventing pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloops and offline fetch churn.
     - `U8G2GLDisplay` cutover & legacy `U8G2Display` removal (`#382`): zero impact on headless Echenon (`board.h` never defines `WITH_DISPLAY_U8G2` or `WITH_DISPLAY_LVGL`). Confirm PlatformIO LDF does not pull `U8G2GLDisplay`/`U8g2` during clean 3-env builds (add `lib_ignore = U8G2GLDisplay, LVGLDisplay` in `platformio.ini` only if LDF touches them).)
   - **Tag Pinning Rule:** Pin to exact tag commit **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`).
   - **Execution Pause Gate:** Execute all non-hardware software, build, and native-test Work Orders autonomously now, and **STOP cleanly right before the interactive hardware verification Work Order** (leave the branch clean and ready for hardware testing when the owner returns home; do **NOT** attempt `pio_flash` or hardware tests, and do **NOT** cut `v1.0.0`).

2. **Dependency & Build Configuration Alignment (`platformio.ini`, `src/idf_component.yml`):**
   - In `platformio.ini`:
     - Upgrade `hoeken/PsychicHttp@^3.0.0` → `hoeken/PsychicHttp@^3.1.2`.
     - Upgrade `h2zero/esp-nimble-cpp@^2.1.0` → `h2zero/esp-nimble-cpp@^2.6.0`.
     - Remove dead legacy pre-PsychicHttp build flags `-DCONFIG_ASYNC_TCP_RUNNING_CORE=1` and `-DCONFIG_ASYNC_TCP_STACK_SIZE=4096`.
   - In `src/idf_component.yml`:
     - Add `joltwallet/littlefs: "^1.23.4"` matching upstream `src/idf_component.yml` / `template-app/src/idf_component.yml`.
     - **Explicitly preserve** Echenon's `espressif/esp-dl: ">=3.3.12,<3.3.16"` clean-clone pin (upstream `template-app` omits it).
   - Verify `framework/scripts/inject_version.py` and `framework/scripts/deploy_release.py --dry-run` run cleanly against the PR `#379` unified `semver_tags.py` module.

3. **Named `ITickable` Overrides (`#362`) & Native Regression Tests:**
   - Add `const char* getTickName() const override` (returning a static null-terminated string literal) to Echenon's 5 `ITickable` classes:
     - `BikeSensorModule` (`src/Sensors/BikeSensorModule.hpp`)
     - `FTMSServer` (`src/Ble/FTMSServer.hpp`)
     - `HRMClient` (`src/Ble/HRMClient.hpp`)
     - `HRSynthetic` (`src/Ble/HRSynthetic.hpp`)
     - `SessionManager` (`src/Session/SessionManager.hpp`)
   - Add native unit test coverage in `test/test_native/` verifying:
     - `getTickName()` returns non-null expected module names for all 5 `ITickable` implementations.
     - `AppFoundation.h` exposes the new header-only fail-closed `SemVer` API (`currentFirmwareVersion()` / `parseVersionTag()`).

4. **Focused On-Device Hardware Verification (`ex3-waveshare-nano`, `interactive`):**
   - Clean-build all 3 ESP32-S3 targets (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) via `pio-antigravity` MCP (`pio_clean`, `pio_build`, `pio_size_report`) and verify `281+` native tests pass.
   - Follow `.agents/rules/03-versioning.md` (`Tag -> Clean Build -> Flash`) on Echenon's **open beta series (`v0.3.0-beta.7+`)** — **do NOT cut Echenon `v1.0.0` stable**.
   - Execute focused hardware verification on real `ex3-waveshare-nano` hardware:
     1. **`esp-nimble-cpp 2.6.0` BLE smoke check:** FTMS `0x1826` + HRM `0x180D` advertising, `GET /api/ble/status`, central scan/connect stability.
     2. **`PsychicHttp 3.1.2` + CPU-0 `httpd` (`#358`) check:** `/ride`, portal assets (including updated `credits.js`), `/ws/echenon/live`, concurrent `/api/system` requests, zero TWDT/`IDLE0` faults, and named tick-budget log verification.
     3. **Hardened OTA check (`#355`–`#360`):** Normal-boot pre-body `HTTP 409` (`ota_boot_required`), `.sig`-first 256-byte push-OTA in `BootMode::OtaMaintenance` (`400` on `.bin`-first or missing `.sig`, `200` on `.sig`-first valid upload), and predecessor-verified rollback (`200` `ROLLBACK` back to prior slot, `409` on invalid/unverified rollback).
     4. **`DataManager` Wi-Fi readiness gate (`#380`) boot-log check:** Confirm `DataManager: Network unavailable — pausing background fetches` → `Network ready — resuming background fetches` on Wi-Fi connect.
   - Commit measured evidence under `docs/measurements/phase3/evidence/`.

5. **Documentation Sync & Audit Refresh:**
   - Update any Echenon manual push-OTA docs (`SPEC.md`, `README.md`, `docs/`) to specify `.sig`-first multipart field order (`-F "signature=@..." -F "firmware=@..."`) per PR `#370`.
   - Refresh `docs/release-audit-v1.0.0.md` and `CHANGELOG.md` (`## [Unreleased]` only — **no `v1.0.0` release header**) with the `v1.0.2-beta.1` pin, upgraded dependency versions, and `PR-28` hardware evidence.

### 1.3 Non-Goals

- **Do NOT cut Echenon `v1.0.0` stable** (owner decision: stay on pre-stable beta tags `v0.3.0-beta.7+`).
- No edits inside `framework/` source code (submodule bump only).
- No changes to sensor physics, calibration tables, or BLE GATT payload formats.
- No `v2` active-control features (`PR-92` / `DR-2` / `PR-07` remain separate).

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

1. **Governance & Tooling:**
   - Follow `.agents/rules/03-versioning.md` (`Tag -> Clean Build -> Flash`) before every hardware upload; stay on the open `v0.3.0-beta.N` beta series (do not pass `--new-series` or cut `v1.0.0`).
   - Follow `.agents/rules/04-mcp-tooling.md`: use `pio-antigravity` MCP tools (`pio_test`, `pio_clean`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`) rather than raw `pio` or `esptool` CLI commands.
   - Use `key-manager` (`echenon-ota-signing-passphrase` → `OTA_SIGN_PASS`) with `framework/scripts/deploy_release.py --passphrase-env OTA_SIGN_PASS` (or `--sign-only`) for signed push-OTA artifacts.
2. **Clean-Clone Compatibility Invariant:** Never drop `espressif/esp-dl: ">=3.3.12,<3.3.16"` from `src/idf_component.yml` when adding `joltwallet/littlefs: "^1.23.4"`.
3. **Tracked Upstream Note (Non-Blocking):** Upstream open issue `cblabs-org/esp32-app-foundation#368` (pre-existing S3 Nano BLE+WiFi ICMP loss investigation observed since `v1.0.1-beta.11`) is tracked upstream and does not block `PR-28`.
4. **Required Skills:** `framework-expert`, `pio-antigravity`, `key-manager`.
5. **Verification Floor:** `pio test -e native --verbose` (`>= 281` tests passing) + clean 3-env ESP32-S3 builds + `PR-28` hardware evidence under `docs/measurements/phase3/evidence/`.

## 3. Implementation Plan & Work Order Breakdown

### 3.1 Decomposition Strategy & Wave Schedule

Sequential single-writer DAG matching the owner pause gate (`2026-12-24`): execute Waves 1–3 autonomously (`WO-28.1` → `WO-28.2` → clean 3-env ESP32-S3 builds → `WO-28.3`), then **STOP cleanly before Wave 4 (`WO-28.4`, `complexity: interactive`)** awaiting owner return to `ex3-waveshare-nano` hardware. Stay on Echenon's pre-stable beta series (`v0.3.0-beta.7+`); **do NOT cut `v1.0.0` stable**.

| Wave | WO ID | Slug | Complexity | Depends On | Allowed Files | Purpose |
|---|---|---|---|---|---|---|
| **Wave 1** | `WO-28.1` | `wo1-framework-pin-and-deps` | `standard` | — | `framework`, `platformio.ini`, `src/idf_component.yml` | Pin `framework` to `4513fcc640f0007a7a6c27b2b50b678cf4d82af0` (or `v1.0.2-beta.1` if tagged), upgrade `PsychicHttp@^3.1.2` & `esp-nimble-cpp@^2.6.0`, remove dead `ASYNC_TCP` flags, add `joltwallet/littlefs@^1.23.4` preserving `espressif/esp-dl >=3.3.12,<3.3.16`, verify `semver_tags.py` tooling |
| **Wave 2** | `WO-28.2` | `wo2-tickable-names-and-tests` | `standard` | `WO-28.1` | `src/Sensors/BikeSensorModule.hpp`, `src/Ble/FTMSServer.hpp`, `src/Ble/HRMClient.hpp`, `src/Ble/HRSynthetic.hpp`, `src/Session/SessionManager.hpp`, `test/test_native/test_v102_alignment.cpp` | Add `ITickable::getTickName()` overrides (`#362`) to all 5 Echenon tickables with D1 docs + native tests covering `getTickName()` and `AppFoundation.h` `SemVer.hpp` (`#379`) |
| **Wave 3** | `WO-28.3` | `wo3-pre-hw-docs-and-audit-sync` | `standard` | `WO-28.2` | `SPEC.md`, `README.md`, `CHANGELOG.md`, `docs/beta-build-guide.md`, `docs/release-audit-v1.0.0.md` | Sync `.sig`-first push-OTA docs (`#370`), upgraded dependency refs, clean 3-env build/ELF metrics (PA-measured after `WO-28.2`), `CHANGELOG.md` (`## [Unreleased]` only), and pre-hardware audit baseline noting `WO-28.4` pending |
| **Wave 4 (STOP)** | `WO-28.4` | `wo4-hw-verification-and-evidence` | `interactive` | `WO-28.3`, `WO-28.6` | `docs/measurements/phase3/evidence/pr28-v102-hardening-verification.md`, `docs/release-audit-v1.0.0.md`, `CHANGELOG.md` | **PAUSED (Owner Gate):** Beta tag (`v0.3.0-beta.7+`) → clean build → flash → BLE 2.6.0, PsychicHttp 3.1.2 / CPU-0 `httpd` `#358`, hardened OTA `#355`–`#360`, `DataManager` Wi-Fi gate `#380` checks → evidence + final audit/changelog update |
| **Wave 4 (Doc)** | `WO-28.5` | `wo5-contributing-evergreen` | `mechanical` | `WO-28.3` | `CONTRIBUTING.md` | Remove hardcoded framework version pin (`L42`) and stale native test counts (`L53`, `L93`) after Tier 1 Charter amendment (`3bdd9cd`) |
| **Wave 5** | `WO-28.6` | `wo6-framework-v1-1-0-beta1-bump` | `standard` | `WO-28.5` | `framework`, `platformio.ini`, `docs/`, `CHANGELOG.md` | Bump `framework` `4513fcc6 → ca8852cab5` (`v1.1.0-beta.1`), confirm zero `U8G2GLDisplay`/`U8g2` pull-in on clean 3-env builds, sync `docs/release-audit-v1.0.0.md`, `docs/beta-build-guide.md`, and `CHANGELOG.md` |
| **Wave 6 (Doc)** | `WO-28.7` | `wo7-spec-v1-1-0-beta1-sweep` | `mechanical` | `WO-28.6` | `SPEC.md` | Sweep remaining `4513fcc6`/`v1.0.2-beta.1` refs in `SPEC.md` to `v1.1.0-beta.1` (`ca8852cab5`), note `#380` `DataManager` Wi-Fi gate, update living `WITH_DISPLAY_U8G2` refs to `WITH_DISPLAY_U8G2GL` |

### 3.2 Out-of-Scope Pre-Existing Notes

- None (`SPEC.md` swept by `WO-28.7`; `CONTRIBUTING.md` swept by `WO-28.5`).

## 4. Outcome & Session Log

<!-- pa:graduation-summary start -->
### Graduation Summary (`PR-28` / `pr-28-framework-v1-0-2-alignment` — `GRADUATED`)

- **Completed Date:** 2026-12-24
- **Graduation Mode:** `external`
- **Latest Audit:** Round 1 — `APPROVED` (`1ffadb6e7a7c`)

| WO-ID | Status | Attempts | Commit SHA |
|---|---|---|---|
| WO-28.1 | COMPLETED | 1 | `9179b10bcfeb` |
| WO-28.2 | COMPLETED | 1 | `363a874f2d7c` |
| WO-28.3 | COMPLETED | 1 | `790d9597ffd5` |
| WO-28.4 | COMPLETED | 1 | `5bca7d16972e` |
| WO-28.5 | COMPLETED | 1 | `e86601b69006` |
| WO-28.6 | COMPLETED | 1 | `28f35bf80b84` |
| WO-28.7 | COMPLETED | 1 | `913497de8813` |
<!-- pa:graduation-summary end -->
