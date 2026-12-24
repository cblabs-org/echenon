---
schema_version: 1
wo_id: WO-28.3
pr_id: PR-28
title: Sync push-OTA .sig-first docs, dependency upgrades, CHANGELOG [Unreleased],
  and pre-hardware release audit baseline
complexity: standard
depends_on:
- WO-28.2
status: COMPLETED
allowed_files:
- SPEC.md
- README.md
- CHANGELOG.md
- docs/beta-build-guide.md
- docs/release-audit-v1.0.0.md
forbidden_files:
- framework
- platformio.ini
- src/
- lib/
- test/
- hardware/
- web/
- tools/
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 0701d8679fbd77fb1ec9e69fe27f27438cab2517d91f0dfe91c982e9197cc739
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_b962aa2d794c
  commit_sha: 790d9597ffd5cb24636b1526fd6cf7d321f0bbfa
  files_modified:
  - CHANGELOG.md
  - SPEC.md
  - docs/beta-build-guide.md
  - docs/release-audit-v1.0.0.md
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:00.639 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.3 — Sync Push-OTA `.sig`-First Docs, Dependencies, `CHANGELOG.md` & Pre-Hardware Audit Baseline

## 1. Role & Objective

Update Echenon's technical documentation and release audit baseline to reflect the `PR-28` alignment with `cblabs-org/esp32-app-foundation` `v1.0.2-beta.1` (`4513fcc640f0007a7a6c27b2b50b678cf4d82af0` / exact pinned SHA from `WO-28.1`), upgraded dependencies (`PsychicHttp@^3.1.2`, `esp-nimble-cpp@^2.6.0`, `joltwallet/littlefs@^1.23.4`, removed legacy `ASYNC_TCP` flags), `.sig`-first multipart push-OTA field order (`#370`), PA-measured clean 3-env ESP32-S3 build/ELF metrics, and the new native test count — while honestly marking `PR-28` on-device hardware verification as **`PENDING (WO-28.4 — paused awaiting owner return to hardware)`**.

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `SPEC.md`, `README.md`, `CHANGELOG.md`, `docs/beta-build-guide.md`, `docs/release-audit-v1.0.0.md`, and Part II of this `WORKORDER.md` via `~/.local/bin/pa wo verify WO-28.3`.
- **NO `v1.0.0` release header:** Keep all new `CHANGELOG.md` entries strictly under `## [Unreleased]`.
- **Zero fabricated measurements:** Copy exact build/size/test figures strictly from the PA dispatch prompt or direct mechanical command output in this session. Mark `PR-28` hardware verification clearly as pending `WO-28.4`.
- **Preserve historical log accuracy:** Do not rewrite historical `PR-24` / `PR-23` / `WO-27.7` measured records (e.g., `SPEC.md` §7.10 row `7.10` or historical `CHANGELOG.md` `PR-24` bullets); only update living/current specs, snippets, and the new `PR-28` entries.
- **Note out-of-scope file:** `CONTRIBUTING.md:42` still cites `v1.0.1-beta.11` (`d003d8d814`) and is outside `PR-28` `allowed_modules` — do **NOT** edit it; record it in `out_of_scope_findings` in the Completion Report.

## 3. Line-Item Instructions

- [ ] **Check exact upstream `.sig`-first push-OTA contract:**
  - Confirm exact multipart field names and ordering from `framework/` (`signature` first, `firmware` second, 256-byte `.sig` required before `Update.begin()`).
- [ ] **Update `docs/beta-build-guide.md`:**
  - Update the current framework pin reference on line 133 from `v1.0.1-beta.11` (`d003d8d814`) to `v1.0.2-beta.1` target (`<exact pinned SHA from WO-28.1>`).
  - Update manual push-OTA guidance (line 136) to specify:
    - Normal-boot pre-body `HTTP 409` (`ota_boot_required`) gate,
    - **`.sig`-first** 256-byte multipart upload order when scripting `curl` against `POST /api/ota/upload` (`-F "signature=@firmware-ex3-waveshare-nano.sig" -F "firmware=@firmware-ex3-waveshare-nano.bin"`), noting `.bin`-first or missing `.sig` returns `HTTP 400`,
    - Predecessor-verified rollback (`"ota_rollback"` NVS SHA-256/`project_name`/`SECURITY_VERSION`, `esp_image_verify`, `confirm: "ROLLBACK"`).
- [ ] **Update `SPEC.md`:**
  - Update living framework pin & dependency references (`v1.0.1-beta.11` → `v1.0.2-beta.1` target `<SHA>`, `h2zero/esp-nimble-cpp@^2.1.0` → `^2.6.0`, `hoeken/PsychicHttp@^3.0.0` → `^3.1.2`, add `joltwallet/littlefs@^1.23.4` preserving `espressif/esp-dl >=3.3.12,<3.3.16`, remove `-DCONFIG_ASYNC_TCP_RUNNING_CORE=1` and `-DCONFIG_ASYNC_TCP_STACK_SIZE=4096` from the `platformio.ini` snippet).
  - Update Journey 7 (`SPEC.md` ~line 4036/4051) and OTA architecture section (~line 2125/2145-2163) for `.sig`-first multipart order (`#370`), pre-body `409` (`NormalBootUploadRejectHandler`), predecessor-verified rollback (`#355`–`#357`), CPU-0 `httpd` (`#358`), named `ITickable::getTickName()` (`#362`), precondition log deduplication (`#363`), and header-only `SemVer.hpp` (`#379`).
  - Leave historical `PR-24` / `PR-23` table entries (e.g. row `7.10`) accurate as historical facts.
- [ ] **Update `README.md`:**
  - Only make minimal, accurate edits if `README.md` references OTA upload order, framework pin, or dependency versions (check first; if already purely high-level and linking to `docs/beta-build-guide.md`, leave wording clean or add a concise note only where accurate).
- [ ] **Update `docs/release-audit-v1.0.0.md`:**
  - Update Release Metadata (`Evaluated Firmware Tree`, `Framework Submodule`, `WITH_OTA Status`, `Hardware Status`, `Overall Audit Verdict`) with `PR-28` (`WO-28.1` + `WO-28.2`), the exact pinned `framework` SHA (`v1.0.2-beta.1` target), upgraded deps (`PsychicHttp@^3.1.2`, `esp-nimble-cpp@^2.6.0`, `joltwallet/littlefs@^1.23.4` + preserved `espressif/esp-dl`), PA-supplied clean 3-env ESP32-S3 build/RAM/Flash metrics, and new native test count.
  - Explicitly mark `PR-28` on-device hardware verification as **`PENDING (WO-28.4 — paused awaiting owner return to hardware)`** while preserving the historical `PR-27` `v0.3.0-beta.6` bench soak and `0.3.0-beta.5` bike-installed baseline rows clearly labeled as pre-`PR-28`.
- [ ] **Update `CHANGELOG.md`:**
  - Add a concise `PR-28` bullet group strictly under `## [Unreleased]` covering the `framework` pin, dependency upgrades, dead `ASYNC_TCP` flag removal, `src/idf_component.yml` `joltwallet/littlefs`, `getTickName()` overrides + native tests, `.sig`-first push-OTA doc sync, and noting `WO-28.4` hardware verification pending. Do **NOT** add a `## [1.0.0]` heading!
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-28.3`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
