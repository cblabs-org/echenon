---
schema_version: 1
charter:
  pr_id: PR-27
  programme_id: prog-default
  slug: pr-27-coding-discipline-and-reaudit
  title: Coding Discipline Sweep, House Style & v1.0.0 Release Re-Audit
  branch: feat/pr-27-coding-discipline-and-reaudit
  base_branch: feat/pr-26-module-restructure
  depends_on:
  - PR-26
  allowed_modules:
  - lib/
  - src/
  - test/test_native/
  - tools/
  - docs/
  - SPEC.md
  - README.md
  - CHANGELOG.md
  required_skills:
  - framework-expert
  - framework-portal-design
  - pio-antigravity
  verification_floor:
  - pio test -e native --verbose
  charter_locked: true
  charter_hash: 0d666fa610c54755579fb99171e98578d225bcc14e1e30474e9f8ff719e600f5
status: GRADUATED
approved_at: '2026-12-20T14:39:37.159836Z'
github_pr: 10
work_orders:
- id: WO-27.1
  slug: wo1-remove-std-function
  title: Replace all 11 stored std::function members with C function pointers + void*
    ctx and apply PR-26 minor cleanups
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: f0cc40c150627955b27cfab3ae8548311ec32b40
- id: WO-27.2
  slug: wo2-remove-arduino-string-and-hygiene
  title: Eliminate all Arduino String usages, route facade includes via AppFoundation.h,
    fix bare new, and remove containsKey
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 2d8c92902db935d8dd14e025ca2b33b157789028
- id: WO-27.3
  slug: wo3-house-style-batch-a
  title: House style, TAG, Exported headers, Doxygen @brief, and constants sweep —
    Batch A (lib/, Ble/, Sensors/, Telemetry/, main)
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 4641a46f262785527a775ae1d2e750854aa53361
- id: WO-27.4
  slug: wo4-house-style-batch-b
  title: House style, TAG, Exported headers, Doxygen @brief, and constants sweep —
    Batch B (Calibration/, Diagnostics/, Session/, Upload/)
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 22142c3f65f3ea3c1d2f11af1845853b22da41da
- id: WO-27.5
  slug: wo5-release-reaudit-and-docs
  title: Run 10-dimension release audit and update release-audit-v1.0.0.md, SPEC.md,
    README.md, and CHANGELOG.md
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: 80d7826d3326743b5b39fd85769aa325c98120a0
- id: WO-27.6
  slug: wo6-fix-diag-two-pi
  title: Rename TWO_PI constant in src/Ble/HRSynthetic.cpp to avoid Arduino.h macro
    collision on -diag build
  complexity: mechanical
  status: COMPLETED
  attempts: 1
  commit_sha: 466f8ccead6489c18ac8a950685d1e3ce5bd359f
- id: WO-27.7
  slug: wo7-hw-soak-and-audit-closeout
  title: Record v0.3.0-beta.6 bench Nano 60s soak evidence and close Audit Round 1
    docs notes
  complexity: standard
  status: COMPLETED
  attempts: 1
  commit_sha: e56addf41de8cad56932fd99c2618e9a1d784686
---

# PR-27 — Coding Discipline Sweep, House Style & v1.0.0 Release Re-Audit

## 1. PR Charter: Scope, Goals, & Non-Goals

### 1.1 Goal & Context

Complete the remaining `framework-expert` coding-discipline (D2/D3) and house-style (D1) remediation across the reorganized `lib/` and `src/` architecture from `PR-26`, perform hardware validation on `ex3-waveshare-nano` per Rule 03 (`Tag -> Build -> Flash`), and update `docs/release-audit-v1.0.0.md` and release docs with an honest, verified 10-dimension audit report covering `.hpp` files and `framework/` exclusion.

### 1.2 Core Scope & Deliverables

1. **Eliminate stored `std::function` members (GRAVE-05, D2):**
   - Replace all 11 stored `std::function` class members (`IntervalsIcuUploader`, `SessionManager`, `StravaUploader`, `UploadQueue`, `WahooUploader`) with C function pointers plus `void* ctx` (matching the existing zero-heap OTA hook pattern in `src/main.cpp`).

2. **Eliminate Arduino `String` usage (D2):**
   - Replace all 32 Arduino `String` usages across `src/` and `lib/` (`CalibrationRig`, `DiagnosticsRoutes`, `LiveFeed`/portal handlers, `SessionRoutes`/`UploadRoutes`, `SignalLogger`, etc.) with `std::string` (cold paths) or fixed `char[]` + `snprintf` (hot paths).

3. **Framework facade & include hygiene (D2/D3):**
   - Route framework interface and type includes through `AppFoundation.h` wherever exposed by the facade; keep direct internal module includes strictly minimal and justified (e.g., `BLEManager`, `EncoderModule`, `OTAUpdateManager`, `MCPServer`, `TimeManager`, `KeyManager` where not in `AppFoundation.h`).
   - Fix bare `new` in `tools/ble-test/control-peripheral/src/main.cpp:107` to use `new (std::nothrow)`.

4. **House Style & Documentation Sweep (D1):**
   - Standardize `TAG` declarations to `static constexpr const char* TAG = "<ClassName>";` across all files (fixing `EchenonModule`/`BikeSensorModule`, `HRMClient`, `HRMRepeater`, `SignalLogger`).
   - Add canonical `Exported Functions/Classes` lists (grouped by interface for interface-implementing classes) to every authored `lib/` and `src/` file header block.
   - Add Doxygen `@brief` comments to all public/protected methods across all authored `.hpp` headers.

5. **Hardware Validation & 10-Dimension Release Re-Audit (`interactive`):**
   - Run `pio test -e native --verbose` and clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`) via `pio-antigravity` MCP (`pio_size_report` included).
   - Tag dev build per `.agents/rules/03-versioning.md` (`Tag -> Build -> Flash`), flash to `ex3-waveshare-nano`, and verify boot, `/api/system` version, mDNS (`echenon.local`), portal routes (including `/intervals_settings.js`, `/wahoo_settings.js`, `/ride`), WebSocket `/ws/echenon/live`, BLE (`0x1826`/`0x180D`), `CONFIG_ESP_WIFI_11KV_SUPPORT`, DRAM headroom (`heap_min_free`), and OTA check.
   - Re-run `framework-expert` 10-dimension audit (noting any upstream `release-audit-checks.sh` `framework/` vs `esp32-app-foundation/` exclusion defect) and update `docs/release-audit-v1.0.0.md`, `SPEC.md`, `README.md`, and `CHANGELOG.md` (`## [Unreleased]`).

### 1.3 Non-Goals

- Do **NOT** cut the `v1.0.0` stable tag or run `deploy_release.py` (owner-gated per `.agents/rules/03-versioning.md`).
- Do **NOT** modify `framework/**` (file upstream issues separately for `release-audit-checks.sh` blind spots).
- Do **NOT** change hardware pin mappings or partition tables.

## 2. Architectural Requirements, Cross-PR Interfaces, & Required Skills/Tools

### 2.1 Architectural Invariants

- Zero stored `std::function` members in authored `lib/` or `src/` headers.
- Zero Arduino `String` usages in authored `lib/` or `src/`.
- Zero bare `new` without `std::nothrow` in `src/`, `lib/`, or `tools/`.
- Every authored `.hpp`/`.cpp` under `lib/` and `src/` carries SPDX Apache-2.0 header, `Module:`, `Description:`, and `Exported Functions/Classes` list; all public/protected methods carry Doxygen `@brief`.
- Every `TAG` is `static constexpr const char*` matching its class name.
- Runtime DRAM/heap metrics remain within `PR-24` bounds (`heap_min_free >= 15 KB` floor, target `~40 KB`, steady DRAM `> 40 KB`).

### 2.2 Cross-PR Contract

- Stacks on `feat/pr-26-module-restructure` (`PR-26`).
- Final PR in the v1.0.0 audit remediation stack (`PR-25` -> `PR-26` -> `PR-27`) preparing the repository for owner-approved `v1.0.0` tagging.

### 2.3 Required Skills & Tooling

- `framework-expert` — Release Audit Protocol (10 dimensions), house style, GRAVE-05, coding discipline.
- `framework-portal-design` — D6 verification on live portal.
- `pio-antigravity` — mandatory Rule 04 MCP tooling (`pio_test`, `pio_build`, `pio_size_report`, `pio_flash`, `pio_serial_monitor`).
- Verification floor: `pio test -e native --verbose` + clean 3-env ESP32-S3 builds + hardware validation report + updated `docs/release-audit-v1.0.0.md`.

## 3. Implementation Plan & Work Order Breakdown

### Execution Waves & Dependency DAG

- **Wave 1:** `WO-27.1` (`standard`) — Convert all 11 stored `std::function` class members (`IntervalsIcuUploader`, `StravaUploader`, `WahooUploader`, `UploadQueue`, `SessionManager`) to C function pointers + `void* ctx` and fold in PR-26 Round 1 minor notes 2 & 4 (`IntervalsIcuUploader.cpp:330` cast guard, `RidePersistence.cpp:20` `__has_include` cleanup, `UploadTransport.hpp:25` doc phrasing).
- **Wave 2:** `WO-27.2` (`standard`, depends on `WO-27.1`) — Eliminate all 32 Arduino `String` usages across `src/`, replace deprecated ArduinoJson v7 `containsKey` (`UploadRoutes.cpp:673,781`), fix bare `new` (`tools/ble-test/control-peripheral/src/main.cpp:107`), and route framework interface includes through `AppFoundation.h`.
- **Wave 3 (disjoint parallel pair):**
  - `WO-27.3` (`mechanical`, depends on `WO-27.2`) — House Style, `static constexpr const char* TAG`, interface-grouped `Exported` headers, Doxygen `/** @brief ... */`, and constant comments for **Batch A** (36 files: `lib/`, `src/Ble/`, `src/Sensors/`, `src/Telemetry/`, `src/main.cpp`).
  - `WO-27.4` (`mechanical`, depends on `WO-27.2`) — Same sweep for **Batch B** (36 files: `src/Calibration/`, `src/Diagnostics/`, `src/Session/`, `src/Upload/`).
- **PA Build & Hardware Gate (between Wave 3 and Wave 4):**
  - Clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `-diag`, `-rig`) + `pio_size_report` via `pio-antigravity_pio` MCP.
  - Rule 03 hardware verification on attached `ex3-waveshare-nano` (`/dev/cu.usbmodem1101`, `Espressif USB JTAG_serial debug unit`, `80:65:99:A0:DA:70`): `v0.3.0-beta.5 -> v0.3.0-beta.6` (open beta series, `--channel beta --tag --push`) → rebuild → flash → boot/portal/WS/BLE/DRAM/OTA checks.
- **Wave 4:** `WO-27.5` (`standard`, depends on `WO-27.3`, `WO-27.4`) — Run fresh 10-dimension `framework-expert` release audit (disclosing upstream `release-audit-checks.sh` `framework/` exclusion defect and documented exemptions) and update `docs/release-audit-v1.0.0.md`, `SPEC.md`, `README.md`, and `CHANGELOG.md` (`## [Unreleased]`).
- **Wave 5:** `WO-27.7` (`standard`, depends on `WO-27.5`) — Record `v0.3.0-beta.6` bench Waveshare ESP32-S3-Nano (`80:65:99:A1:8E:90`) flash + 60 s stability soak evidence (`docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`), update `docs/release-audit-v1.0.0.md`, and close Audit Round 1 `NON-BLOCKING-1` & `NON-BLOCKING-2` (`SPEC.md` `EchenonModule` refs).

### Key Pre-Flight Findings

- **Baseline `lib/` + `src/` file count:** `72` C++ files (`19` in `lib/`, `53` in `src/`). All `72` already have SPDX headers; all `72` are missing `Exported` header blocks.
- **Baseline `std::function`:** `11` stored class members across 5 headers + `2` transient stack-scoped parameter aliases in `lib/RideExport/TCXGenerator.hpp:24,31` (explicitly kept untouched per Charter scope and disclosed in the audit report).
- **Baseline Arduino `String`:** `32` code hits across `CalibrationModule.cpp`, `CalibrationRig.hpp/.cpp`, `DiagnosticsRoutes.cpp`, `SignalLogger.cpp`, `LiveFeed.cpp`, `UploadRoutes.cpp`, and `SessionRoutes.cpp`.
- **Baseline bare `new`:** `1` hit in `tools/ble-test/control-peripheral/src/main.cpp:107`.
- **Hardware & Versioning:** `Espressif USB JTAG_serial debug unit` (`80:65:99:A0:DA:70`) detected on `/dev/cu.usbmodem1101`. `next_version.py --current` reports `v0.3.0-beta.5` -> `v0.3.0-beta.6` (open beta series; autonomous `--channel beta --tag --push` allowed per Rule 03).
- **Standing User Approval:** Granted explicitly for `PR-27` autonomous execution (do NOT cut `v1.0.0`, do NOT pass `--new-series`, do NOT run `deploy_release.py`).

## 4. Outcome & Session Log

<!-- pa:graduation-summary start -->
### Graduation Summary (`PR-27` / `pr-27-coding-discipline-and-reaudit` — `GRADUATED`)

- **Completed Date:** 2026-12-20
- **Graduation Mode:** `external`
- **Latest Audit:** Round 2 — `APPROVED` (`5c23856454c0`)

| WO-ID | Status | Attempts | Commit SHA |
|---|---|---|---|
| WO-27.1 | COMPLETED | 1 | `f0cc40c15062` |
| WO-27.2 | COMPLETED | 1 | `2d8c92902db9` |
| WO-27.3 | COMPLETED | 1 | `4641a46f2627` |
| WO-27.4 | COMPLETED | 1 | `22142c3f65f3` |
| WO-27.5 | COMPLETED | 1 | `80d7826d3326` |
| WO-27.6 | COMPLETED | 1 | `466f8ccead64` |
| WO-27.7 | COMPLETED | 1 | `e56addf41de8` |
<!-- pa:graduation-summary end -->
