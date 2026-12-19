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
status: PLANNED
approved_at: null
github_pr: null
work_orders: []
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

## 4. Outcome & Session Log
