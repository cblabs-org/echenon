---
schema_version: 1
pr_id: PR-27
github_pr: 10
audit_round: 1
head_sha: 74a8ef5c4bb7d3ec67b67589469a4101f60226ea
auditor_harness: antigravity
verdict: APPROVED
findings:
- id: NON-BLOCKING-1
  axis: spec_alignment
  file_path: docs/release-audit-v1.0.0.md
  line_range: L58, L68
  summary: 'Two minor citation discrepancies in the release audit report: (a) line
    58 states `member_naming` (`222` script hits) was "separated via regex audit into
    `139` hits across `40` `framework/` headers and `92` raw pattern hits across `14`
    Echenon `.hpp` files" (`139 + 92 = 231 != 222`, without explicitly stating that
    the manual regex audit counts differ from the script''s exact filtering/dedup),
    and (b) line 68 cites `src/Sensors/BikeSensorModule.cpp:239` for the `!WITH_SESSION`
    literal `false` passed for `calibrated`, which is actually on line `240` (line
    `239` is `liveBleConn,`).'
  remediation: Clarify the regex-count difference on line 58 and update line 68 to
    `BikeSensorModule.cpp:240` in a future docs touch-up.
- id: NON-BLOCKING-2
  axis: spec_alignment
  file_path: SPEC.md
  line_range: L446-L449, L502-L533
  summary: While `SPEC.md` §3.4 updated the module decomposition table for the `PR-26`
    layout (`BikeSensorModule`, `CalibrationModule`), the Coupling Rules table (`L446,
    L449`) and the §3.5 illustrative `src/main.cpp` snippet (`L502, L529-L533`) still
    refer to the pre-`PR-26` `EchenonModule` name.
  remediation: Update the remaining `EchenonModule` references in `SPEC.md` §3.4/§3.5
    to `BikeSensorModule` / `CalibrationModule` in a follow-up docs PR.
- id: NON-BLOCKING-3
  axis: invariants
  file_path: src/Ble/FTMSServer.hpp
  line_range: L55
  summary: 'Minor `release-audit-checks.sh` D1 leftovers (already disclosed in `docs/release-audit-v1.0.0.md`):
    `src/Ble/FTMSServer.hpp:55` (`#define FTMS_STUB_CONTROL_POINT 0`) lacks an inline
    comment (`undocumented_constants`), and `src/Diagnostics/DiagnosticsRoutes.hpp:128-L131`
    places `/** @brief ... */` above `#ifndef UNIT_TEST`, tripping the script''s `awk`
    `missing_doxygen` heuristic.'
  remediation: Add an inline comment to `FTMS_STUB_CONTROL_POINT` and optionally move
    the `@brief` inside `#ifndef UNIT_TEST` in a future cleanup.
- id: NON-BLOCKING-4
  axis: invariants
  file_path: src/Sensors/BikeSensorModule.cpp
  line_range: L240
  summary: 'Carried-over pre-existing behavior from `PR-26` (`NON-BLOCKING-3`): in
    the `#else` (`!WITH_SESSION`) branch of `BikeSensorModule::tick()`, `_liveFeed->tick(...)`
    passes literal `false` for `calibrated` instead of `posDone`. Production builds
    define `WITH_SESSION`, so there is no production impact.'
  remediation: Consider passing `posDone` in the `!WITH_SESSION` branch in a follow-up
    behavioral PR if calibration status should be surfaced when sessions are compiled
    out.
---

<!-- pa:audit pr_id=PR-27 round=1 head_sha=74a8ef5c4bb7d3ec67b67589469a4101f60226ea verdict=APPROVED blocking=0 major=0 minor=4 -->

**Audit Verdict:** APPROVED (0 blocking, 0 major, 4 non-blocking)

# Cold-Firewall Audit — PR-27 `pr-27-coding-discipline-and-reaudit` — Round 1

**Branch:** `feat/pr-27-coding-discipline-and-reaudit` → `feat/pr-26-module-restructure` (`01dec46`)
**HEAD:** `74a8ef5c4bb7d3ec67b67589469a4101f60226ea`
**GitHub PR:** `#10` (`https://github.com/cblabs-org/echenon/pull/10`)
**Native Test Suite (re-run independently):** `281 / 281` passed across `33` test suites (`pio test -e native --verbose`, `0.888 s`)
**ESP32-S3 Build Artifacts Verified on Disk (matching `docs/release-audit-v1.0.0.md` byte-for-byte):**
- `ex3-waveshare-nano`: `firmware.bin` **`1,935,152 B`**
- `ex3-waveshare-nano-diag`: `firmware.bin` **`1,950,176 B`** (post-`WO-27.6` `TWO_PI` → `TWO_PI_F` fix)
- `ex3-waveshare-nano-rig`: `firmware.bin` **`1,942,640 B`**
**Release Audit Script (re-run independently):** `bash .agents/skills/framework-expert/scripts/release-audit-checks.sh .` → `25` checks (`18` `PASS`, `7` `FAIL`/`ADVISORY` buckets matching `docs/release-audit-v1.0.0.md` §4 verbatim).
**Hardware Validation Status:** `v0.3.0-beta.6` (`80d7826`) is **NOT** tagged or flashed onto `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`); `git tag --sort=-creatordate` confirms latest tag is `v0.3.0-beta.5`. This pause is honestly disclosed across `docs/release-audit-v1.0.0.md`, `README.md`, and `CHANGELOG.md` (`CONDITIONAL PASS`, D10 `CONDITIONAL`, no fabricated hardware evidence).


## Verdict: APPROVED

Independent inspection of the cumulative diff (`feat/pr-26-module-restructure...HEAD`), automated invariant checks, native unit test execution, `release-audit-checks.sh` re-execution, `sdkconfig` flags, and `.pio/build/*/firmware.bin` sizes confirms PR-27 fulfills every locked Charter Part I code invariant, house-style requirement, and honest release-audit disclosure with **zero blocking** and **zero major** findings.

*Release-gate reminder:* Approving `PR-27` approves the code/docs branch merge; cutting the owner-gated `v1.0.0` stable tag / `deploy_release.py` remains gated by `docs/release-audit-v1.0.0.md` (`CONDITIONAL PASS` — awaiting `v0.3.0-beta.6` on-device flash/soak on `ex3-waveshare-nano` `3C:0F:02:DE:72:24` or explicit owner waiver).


## Verified Contract & Invariant Matrix

| Check | Result | Evidence |
|-------|--------|----------|
| Stored `std::function` elimination (`WO-27.1`) | PASS | `git grep -n 'std::function' -- lib/ src/ tools/` returns only the `2` documented transient stack-scoped aliases in `lib/RideExport/TCXGenerator.hpp:39,46` (`WriteChunkFn`, `DeadlineCheckFn`); all `11` stored class members converted to C function pointers + `void* ctx` across `IntervalsIcuUploader`, `StravaUploader`, `WahooUploader`, `UploadQueue`, `SessionManager`; `IntervalsIcuUploader.cpp:333` down-cast guard added; `UploadTransport.hpp:25` doc generalized; `RidePersistence.cpp:18` `__has_include` removed. |
| Arduino `String` elimination (`WO-27.2`) | PASS | `git grep -nw 'String' -- lib/ src/` returns `0` code hits (only 2 comments in `DiagnosticsRoutes.{hpp,cpp}`); cold paths use `std::string`, `CalibrationRig::_serialBuffer` uses fixed `char[128]` with safe `_serialBufLen < sizeof(_serialBuffer) - 1` bounds check. |
| Bare `new` & `containsKey` elimination (`WO-27.2`) | PASS | `git grep -nw 'new' -- lib/ src/ tools/` confirms zero bare `new` (`tools/ble-test/control-peripheral/src/main.cpp:108` uses `new (std::nothrow)` with null check; `TCXGenerator.cpp` uses placement `new(mem)` or `new(std::nothrow)`). `git grep -n 'containsKey' -- lib/ src/` returns `0` hits (`UploadRoutes.cpp` uses `.is<const char*>()`). |
| `AppFoundation.h` facade hygiene (`WO-27.2`) | PASS | `facade_completeness: PASS (0 hits)`. Only documented exception is `src/Ble/FTMSServer.hpp:43` (`#include "interfaces/ITickable.hpp"` for native test compatibility). |
| `TAG` standardization (`WO-27.3`, `WO-27.4`) | PASS | `12/12` `TAG` declarations across `lib/` and `src/` are `static constexpr const char* TAG = "<ClassName>";`; `tag_mismatch: PASS (0 hits)`. |
| SPDX, `Module:`, `Description:`, `Exported` headers (`WO-27.3`, `WO-27.4`) | PASS | `72/72` authored `.hpp`/`.cpp` files under `lib/` (`19`) and `src/` (`53`) carry all 4 header elements (`0` missing). |
| Doxygen `@brief` coverage (`WO-27.3`, `WO-27.4`) | PASS | Only `lib/PowerModel/PowerTableDefault.hpp` (auto-generated `constexpr` data table with zero functions/methods) has `0` `@brief` tags; `DiagnosticsRoutes.hpp:130` is a false positive above `#ifndef UNIT_TEST` (`NON-BLOCKING-3`). |
| `-diag` `TWO_PI` macro collision (`WO-27.6`) | PASS | `src/Ble/HRSynthetic.cpp:35,37` renamed `TWO_PI` → `TWO_PI_F`; `.pio/build/ex3-waveshare-nano-diag/firmware.bin` verified (`1,950,176 B`). |
| D6 bare `#hex` colors | PASS | `0` bare `#hex` colors in `web/*.js`; literal hex appears only in standalone `web/ride.html`, `web/manifest.json`, and `web/favicon.svg`. |
| Auth & Security (D5) | PASS | `24` `checkPortalAuth` call sites across `src/` (`CalibrationModule:12`, `DiagnosticsRoutes:4`, `SignalLogger:5`, `SessionRoutes:1`, `LiveFeed:1`, `UploadRoutes:1`); `committed_secrets`, `set_insecure_usage`, `key_manager_bypass` all `PASS (0 hits)`. |
| `sdkconfig` verification (D9) | PASS | All 3 generated `sdkconfig.ex3-waveshare-nano*` files confirm `CONFIG_SPIRAM=y`, `CONFIG_ESP_WIFI_11KV_SUPPORT=y`, `CONFIG_LWIP_MAX_SOCKETS=16`, and `CONFIG_MDNS_*` enabled. |
| Native tests & `WO-27.1` spy tests | PASS | `281/281` tests passed across `33` suites (`0.888 s`); `test_strava_uploader.cpp`, `test_wahoo_uploader.cpp`, `test_intervals_uploader.cpp`, and `test_upload_queue.cpp` exercise real stateless `+[]` callback + `void* ctx` spies with no weakened assertions. |
| Scope & Non-Goals | PASS | Zero files modified outside `charter.allowed_modules` (plus PR-27 PA workspace dir); `framework/`, `hardware/`, and `platformio.ini` completely untouched; zero stray `.bin/.elf/.sig/.log/.tmp/.bak/.DS_Store/.pem/.key` artifacts in diff; `git status --porcelain` clean. |
| Hardware disclosure honesty | PASS | `v0.3.0-beta.6` explicitly disclosed as NOT tagged/flashed across `docs/release-audit-v1.0.0.md`, `README.md`, and `CHANGELOG.md`; no fabricated telemetry; `0.3.0-beta.5` baseline clearly labeled as baseline. |


## Five-Axis Scorecard

| Axis | Status | Notes |
|------|--------|-------|
| `spec_alignment` | PASS | All PR-27 Charter deliverables and honest `CONDITIONAL PASS` disclosure satisfied (`NON-BLOCKING-1` minor citation discrepancies in `docs/release-audit-v1.0.0.md`; `NON-BLOCKING-2` stale `EchenonModule` refs in `SPEC.md` §3.4/§3.5). |
| `invariants` | PASS | Zero stored `std::function`, zero Arduino `String`, zero bare `new`, zero `containsKey`, `72/72` headers, `12/12` `TAG`, `AuthManager`, `sdkconfig`, and D6 invariants all pass (`NON-BLOCKING-3`, `NON-BLOCKING-4`). |
| `edge_cases` | PASS | `IntervalsIcuUploader.cpp:333` downcast guard, `CalibrationRig::_serialBuffer` bounds/null-termination, `UploadQueue` `fn ? ctx : nullptr` clearing on null callback, `UploadRoutes` `.is<const char*>()` type check, and `HRSynthetic` `TWO_PI_F` fix verified. |
| `test_quality` | PASS | `281/281` native tests pass across `33` suites (`0.888 s`); callback spies migrated cleanly to `void* ctx` without vacuous assertions; 3-env `firmware.bin` artifacts verified on disk. |
| `scope_hygiene` | PASS | 100% within `charter.allowed_modules`; `framework/`, `hardware/`, and `platformio.ini` untouched; clean git tree; zero stray artifacts. |
