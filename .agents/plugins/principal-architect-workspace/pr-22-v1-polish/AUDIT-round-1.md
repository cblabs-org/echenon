---
schema_version: 1
pr_id: PR-22
github_pr: 3
audit_round: 1
head_sha: ce3d937fe1024e748e73f87cccbc0633dc8a7376
auditor_harness: antigravity
verdict: APPROVED
findings:
- id: NON-BLOCKING-1
  axis: edge_cases
  file_path: docs/measurements/phase3/evidence/pr22-bench-serial.log
  line_range: L164-L185
  summary: Upstream WifiManager SoftAP deferred-restart teardown logged a transient
    Core 0 panic (InstrFetchProhibited) during first-boot credential provisioning
    before resetting cleanly into the provisioned STA boot (0 panics thereafter).
  remediation: Track upstream in cblabs-org/esp32-app-foundation (no local framework/
    patches in PR-22).
---

<!-- pa:audit pr_id=PR-22 round=1 head_sha=ce3d937fe1024e748e73f87cccbc0633dc8a7376 verdict=APPROVED blocking=0 major=0 minor=1 -->

**Audit Verdict:** APPROVED (0 blocking, 1 non-blocking)

# Cold-Firewall Audit Report: PR-22 Round 1

**Verdict:** APPROVED (0 blocking findings, 1 non-blocking finding)  
**Evaluated Branch HEAD:** `ce3d937fe1024e748e73f87cccbc0633dc8a7376` (`feat/pr-22-v1-polish`)  
**Base Branch:** `main`  
**GitHub PR:** `#3`

---


## Executive Summary

Independent Step 6A Cold-Firewall Audit of `PR-22` (`v1 Polish, Branding & Stable-Release Fixes`) across all 6 work orders (`WO-22.1`–`WO-22.6`), the locked Part I PR Charter in `.agents/plugins/principal-architect-workspace/pr-22-v1-polish/PROJECT.md`, `SPEC.md`, `CHANGELOG.md`, and the cumulative `main..HEAD` diff.

All charter deliverables are implemented faithfully, all architectural invariants and hygiene rules are upheld, `pio test -e native --verbose` passes `271/271` test cases across `29` test suites, `web/manifest.json` and `.agents/scripts/flash-tag-gate.py` validate cleanly, and the `v0.3.0-beta.2` hardware verification baseline matches `HEAD` identically across `src/`, `web/`, `platformio.ini`, and `framework/`.

| Audit Axis | Status | Key Observations |
|---|---|---|
| `spec_alignment` | **PASS** | All Concept A branding/PWA assets, stateless `SessionOverlay` routes, multi-sink copy updates, D1 Apache-2.0 SPDX headers (21 files), upstream BLE-without-WiFi assessment, framework `v1.0.0-beta.4` / `55.03.313` bump, versioning/hook sync, and `PR-04a` non-OTA ride evidence match Charter & `SPEC.md`. |
| `invariants` | **PASS** | GRAVE-05 stateless `serveGzipAsset()` handlers, `#if __has_include(...)` guards, `portalBuilder.py` hyphen/underscore symbol mapping (`icon-192_png.hpp` / `icon_192_png_gz*`), D6 CSS tokens (`var(--primary, #2196F3)`), `17,979 B` (`17.56 KB < 25 KB`) PROGMEM delta, and unpatched `framework/` submodule (`cc05a422`, `v1.0.0-beta.4`). |
| `edge_cases` | **PASS** | Valid JSON manifest, `32x32` ICO + full-bleed `#121212` `192x192` / `512x512` PNGs, `flash-tag-gate.py` handles `projectDir`/`project_dir`, blocks untagged `pio_flash`, allows `pio_build`, and preserves `--new-series`/`--channel beta` guidance. 1 non-blocking upstream SoftAP teardown note. |
| `test_quality` | **PASS** | `pio test -e native --verbose`: `271/271` tests passing in `0.424s`; `python3 -m json.tool web/manifest.json` & `py_compile` pass; live `v0.3.0-beta.2` hardware checks verified on identical firmware/web/framework tree. |
| `scope_hygiene` | **PASS** | Clean working tree (`git status --short` empty); all modified deliverables within `charter.allowed_modules` (plus governance/memory artifacts); zero personal paths or unredacted credentials in PR-22 files. |

---


## 1. Specification Alignment (`spec_alignment`) — PASS

- **Concept A Branding, PWA Icons & Device Asset Routes (`WO-22.1`, Charter §1.2.1):**
  - `web/favicon.svg` matches the Concept A ("Telemetry Dial") SVG in Charter §1.2.1 (`rx="112"`, `#121212`, `#263238`, `#2196F3`, `#FFFFFF` waveform, `#4FC3F7` dot, zero `"E"` letterform).
  - `web/favicon.ico` (`32x32`, `2,092 B`), `web/icon-192.png` (`192x192`, `6,402 B`, top-left pixel `#121212`), `web/icon-512.png` (`512x512`, `9,722 B`, top-left pixel `#121212`), and `docs/assets/echenon-icon-512.png` (byte-identical to `web/icon-512.png`) are all present and valid.
  - `web/manifest.json` declares `192x192` and `512x512` PNG icons with `"purpose": "any maskable"`.
  - `web/ride.html` `<head>` links `/favicon.svg`, `/favicon.ico` (`sizes="any"`), and `/icon-192.png` (`apple-touch-icon`).
  - `web/upload_settings.js:30` links directly to `/icon-512.png` (`download="echenon-icon-512.png"`).
  - `src/echenon/SessionOverlay.cpp:48-59,1271-1290` wires `#if __has_include(...)` headers and 4 `serveGzipAsset(...)` routes (`/favicon.svg`, `/favicon.ico`, `/icon-192.png`, `/icon-512.png`) immediately after `/manifest.json`.
- **Multi-Sink Portal Copy & D1 SPDX Headers (`WO-22.1`, `WO-22.2`, Charter §1.2.2):**
  - `web/ride.html:70` updated to `"Save to device and sync to connected apps"`; `web/ride.js:63` updated to `"Discard this ride? It will not be recorded or synced to connected apps."`.
  - All 20 `test/test_native/*.cpp` files and `tools/ble-test/control-peripheral/src/main.cpp` carry canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` / `Module:` / `Description:` headers.
- **Upstream BLE-Without-WiFi Assessment & Doc Sync (`WO-22.3`, Charter §1.2.3):**
  - `docs/upstream-ble-without-wifi-assessment.md` documents the `AppState::Running` gate across `BLEManager.cpp` (`:395-400`, `:759-765`, `:853-918`), `Application.cpp` (`:471-477`), and `WifiPreconditionContributor.hpp` (`:48-59`) with a ready-to-file upstream issue draft and zero local `framework/` modifications.
  - `SPEC.md` (§10.4, §11.1, §11.3), `README.md`, and `CHANGELOG.md` (`## [Unreleased]`) accurately reflect the new asset routes, Strava icon download, and toolchain bump.
- **Toolchain Bump, Policy Sync & Hardware Verification (`WO-22.5`, `WO-22.6`, `WO-22.4`):**
  - `framework` bumped to `v1.0.0-beta.4` (`cc05a422b6dbc55d7cda964e2887efab1a0bb3b3`) and `platformio.ini` updated to `pioarduino/platform-espressif32` `55.03.313`.
  - `.agents/rules/03-versioning.md` and `.agents/scripts/flash-tag-gate.py` synced with `framework` `v1.0.0-beta.4` `next_version.py` SemVer governance, `pio_flash` gating, and `framework/scripts/*` paths.
  - `docs/measurements/phase3/evidence/pr22-polish-verification.md` and `docs/measurements/phase3/evidence/pr04a-installed-ride-validation.md` document Stage 1 `v0.3.0-beta.2` bench/installed-board verification and close the non-OTA half of `PR-04a` while transparently keeping `WITH_OTA` deferred to `PR-23`.

---


## 2. Architectural Invariants (`invariants`) — PASS

- **GRAVE-05 Compliance:** All four new HTTP route handlers in `src/echenon/SessionOverlay.cpp:1271-1290` use stateless lambdas calling `serveGzipAsset(...)` with zero heap `std::function` captures.
- **Asset Header Naming (`portalBuilder.py`):** Verified generated headers in `include/portal_assets/` (`favicon_svg.hpp`, `favicon_ico.hpp`, `icon-192_png.hpp`, `icon-512_png.hpp`) export `favicon_svg_gz*`, `favicon_ico_gz*`, `icon_192_png_gz*`, and `icon_512_png_gz*`, matching `SessionOverlay.cpp` exactly.
- **D6 Portal Design System:** `web/upload_settings.js:30` uses `var(--primary, #2196F3)`; zero bare `#hex` colors exist in `web/*.js`.
- **PROGMEM Budget & Submodule Integrity:** Gzipped 4-icon payload totals `17,979 B` (`17.56 KB < 25 KB` budget, `0 B` internal DRAM); `framework` submodule sits cleanly on upstream tag `v1.0.0-beta.4` (`cc05a422`).

---


## 3. Edge Cases & Boundary Conditions (`edge_cases`) — PASS

- **Flash-Tag Gate Hook (`.agents/scripts/flash-tag-gate.py`):** Dry-run verification confirmed `pio_build` returns `{"decision": "allow"}` and `pio_flash` on untagged `HEAD` returns `{"decision": "deny"}` with `next_version.py` remediation instructions; supports both `projectDir` and `project_dir`, prevents duplicate `sys.path` entries, and compiles cleanly via `py_compile`.
- **Manifest & Icon Assets:** `web/manifest.json` passes `python3 -m json.tool`; PNG icons are full-bleed `#121212` for safe `"any maskable"` cropping and ICO is a valid `32x32` image.
- **Non-Blocking Observation (`NON-BLOCKING-1`):** During first-boot SoftAP provisioning (`docs/measurements/phase3/evidence/pr22-bench-serial.log:164-185`), upstream `WifiManager` deferred-restart teardown logged a `Core 0 panic'ed (InstrFetchProhibited)` before resetting cleanly into the provisioned STA boot (`0` panics, `0` WDT resets, `0` `DeviceCrypto` errors across lines `186-442`). Because `framework/` is upstream-maintained and unpatched in `PR-22`, this is recorded as non-blocking.

---


## 4. Test Quality & Verification Floor (`test_quality`) — PASS

- **`pio test -e native --verbose`:** Executed against `HEAD` (`ce3d937`) — `271 / 271` test cases passed across `29` test suites in `0.424s` (`0` failures, `0` skipped).
- **Syntax & Schema Checks:** `python3 -m json.tool web/manifest.json` and `python3 -m py_compile .agents/scripts/flash-tag-gate.py` both exited `0`.
- **Hardware Evidence Equivalence:** `git diff --stat v0.3.0-beta.2..HEAD -- src/ web/ platformio.ini framework` is empty, confirming the firmware, web assets, PlatformIO config, and framework submodule verified on hardware in `v0.3.0-beta.2` (`pr22-bench-serial.log`, `pr22-polish-verification.md`) are identical to `HEAD`.

---


## 5. Scope & Repository Hygiene (`scope_hygiene`) — PASS

- **Charter Allowed Modules:** All PR-22 deliverables in `git diff --name-only main..HEAD` reside strictly inside `charter.allowed_modules` (`src/echenon/SessionOverlay.cpp`, `web/`, `docs/`, `test/test_native/`, `tools/ble-test/control-peripheral/src/`, `SPEC.md`, `README.md`, `CHANGELOG.md`, `platformio.ini`, `framework`, `.agents/rules/03-versioning.md`, `.agents/scripts/flash-tag-gate.py`), alongside expected governance/memory files (`.agents/plugins/principal-architect-workspace/pr-22-v1-polish/`, pre-existing `.agents/plugins/principal-architect-workspace/pr-23-production-ota/PROJECT.md`, and `.memory/dossiers/`).
- **Working Tree & Sanitization:** `git status --short` is completely clean; `pr22-bench-serial.log` redacts SSID, IP, gateway, and client MAC (`<REDACTED_SSID>`, `<REDACTED_IP>`, `<REDACTED_GW>`, `XX:XX:XX:XX:XX:XX` / `YY:YY:YY:YY:YY:YY`), and zero personal workspace paths appear in PR-22 deliverables.
