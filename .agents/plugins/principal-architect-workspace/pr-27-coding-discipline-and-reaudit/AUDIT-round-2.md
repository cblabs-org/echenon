---
schema_version: 1
pr_id: PR-27
github_pr: 10
audit_round: 2
head_sha: 5c23856454c02fdbff5f9795deb60c8b35bc9044
auditor_harness: antigravity
verdict: APPROVED
findings:
- id: NON-BLOCKING-1
  axis: scope_hygiene
  file_path: .memory/dossiers/root.md
  line_range: L124-L126
  summary: Four repo-memory dossier files are dirty or untracked in the working tree
    after staging commit `5c23856` (`M .memory/dossiers/root.md`, `M .memory/dossiers/src/Sensors.md`,
    `?? .memory/dossiers/framework.md`, `?? .memory/dossiers/src/Sensors.history.md`,
    timestamped `15:37`). They reflect the new `WO-27.7` docs entries (`esp_app_desc_t.version`
    gotcha and `BikeSensorModule.cpp:240` line fix) and are not part of commit `5c23856`.
  remediation: Commit or revert the auto-synced `.memory/dossiers/` changes prior
    to merge so the working tree is clean.
- id: NON-BLOCKING-2
  axis: spec_alignment
  file_path: docs/release-audit-v1.0.0.md
  line_range: L9
  summary: The `Evaluated Firmware Tree` metadata parenthetical notes that `WO-27.5`
    adds docs-only commits atop `80d7826`, without also mentioning `WO-27.7` (the
    rest of the document accurately cites `v0.3.0-beta.6` at `70fd884` as identical
    C++ code to `80d7826`).
  remediation: Update the `L9` parenthetical to mention `WO-27.5` and `WO-27.7` in
    a future docs touch-up.
- id: NON-BLOCKING-3
  axis: invariants
  file_path: src/Ble/FTMSServer.hpp
  line_range: L55
  summary: 'Carried over from Audit Round 1 (`release-audit-checks.sh` D1 leftovers,
    already disclosed in `docs/release-audit-v1.0.0.md`): `FTMS_STUB_CONTROL_POINT`
    at `src/Ble/FTMSServer.hpp:55` lacks an inline comment, and `src/Diagnostics/DiagnosticsRoutes.hpp:128-L131`
    places `@brief` above `#ifndef UNIT_TEST`, tripping the script''s `awk` heuristic.'
  remediation: Add an inline comment to `FTMS_STUB_CONTROL_POINT` and optionally move
    the `@brief` inside `#ifndef UNIT_TEST` in a future cleanup.
- id: NON-BLOCKING-4
  axis: invariants
  file_path: src/Sensors/BikeSensorModule.cpp
  line_range: L240
  summary: 'Carried over from Audit Round 1 (`PR-26` `NON-BLOCKING-3`): in the `#else`
    (`!WITH_SESSION`) branch of `BikeSensorModule::tick()`, `_liveFeed->tick(...)`
    passes literal `false` for `calibrated` instead of `posDone`. Production builds
    define `WITH_SESSION`, so there is no production impact.'
  remediation: Consider passing `posDone` in the `!WITH_SESSION` branch in a follow-up
    behavioral PR if calibration status should be surfaced when sessions are compiled
    out.
---

<!-- pa:audit pr_id=PR-27 round=2 head_sha=5c23856454c02fdbff5f9795deb60c8b35bc9044 verdict=APPROVED blocking=0 major=0 minor=4 -->

**Audit Verdict:** APPROVED (0 blocking, 0 major, 4 non-blocking)

# Cold-Firewall Audit — PR-27 `pr-27-coding-discipline-and-reaudit` — Round 2

**Branch:** `feat/pr-27-coding-discipline-and-reaudit` → `feat/pr-26-module-restructure` (`01dec46`)
**Prior Audit:** Round 1 (`74a8ef5`) — `APPROVED` (`0` blocking, `0` major, `4` non-blocking)
**Current HEAD:** `5c23856454c02fdbff5f9795deb60c8b35bc9044`
**GitHub PR:** `#10` (`https://github.com/cblabs-org/echenon/pull/10`)
**Tag Verified:** `v0.3.0-beta.6` → `70fd8847c475d556275b46c1d7acbfce564ebcfa` (`.pio/ota_project_ver.cmake` confirms `set(PROJECT_VER "0.3.0-beta.6")`)
**Native Test Suite (re-run independently):** `281 / 281` passed across `33` test suites (`pio test -e native --verbose`, `0.645 s`)
**ESP32-S3 Build Artifacts Verified on Disk:**
- `ex3-waveshare-nano`: `firmware.bin` **`1,935,152 B`** (`Dec 20 15:26`)
- `ex3-waveshare-nano-diag`: `firmware.bin` **`1,950,176 B`** (`Dec 20 15:11`)
- `ex3-waveshare-nano-rig`: `firmware.bin` **`1,942,640 B`** (`Dec 20 15:07`)



## Verdict: APPROVED

Independent verification of the Round 2 delta (`git diff 74a8ef5...HEAD`), the tag-to-HEAD delta (`git diff 70fd884...HEAD`), and cumulative `PR-27` integrity (`git diff 01dec46...HEAD`) confirms `WO-27.7` is strictly docs-only atop tagged `v0.3.0-beta.6` (`70fd884`), honestly separates bench Nano soak evidence from the bike-installed unit and discloses the incremental `esp_app_desc_t.version` caveat, cleanly resolves Round 1 `NON-BLOCKING-1` and `NON-BLOCKING-2`, preserves all code invariants (`281/281` native tests passing), and introduces zero blocking or major findings.

*Release-gate reminder:* Approving `PR-27` approves the code/docs branch merge; cutting the owner-gated `v1.0.0` stable tag / `deploy_release.py` still requires (1) a **clean build** (`pio_clean` + `pio_build`) so Gate 3 `esp_app_desc_t.version` matches the release tag, and (2) owner deployment + LAN/mDNS/OTA verification on the bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, `192.168.20.186`, currently on `0.3.0-beta.5`).



## Round 2 Delta Verification Matrix

| Check | Result | Evidence |
|-------|--------|----------|
| `WO-27.7` strictly docs-only vs `v0.3.0-beta.6` (`70fd884`) | PASS | `git diff 70fd884...HEAD -- src/ lib/ test/ tools/ platformio.ini framework/ hardware/ web/ include/` is empty (`0` bytes). Only `5` files changed since `70fd884`: `PROJECT.md`, `wo7-hw-soak-and-audit-closeout/WORKORDER.md`, `SPEC.md`, `docs/measurements/phase3/evidence/pr27-hw-soak-v0.3.0-beta.6.md`, and `docs/release-audit-v1.0.0.md`. |
| Bench vs bike-installed Nano honesty | PASS | Both `pr27-hw-soak-v0.3.0-beta.6.md` (`L10-L13`, `L76-L78`) and `docs/release-audit-v1.0.0.md` (`L8`, `L17`, `L41`, `L44`, `L102-L104`, `L139-L142`, `L171-L174`) clearly distinguish the bench Nano (`80:65:99:A1:8E:90`, Setup AP offline mode, 60 s soak) from the bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, LAN `192.168.20.186`, still on `0.3.0-beta.5`). |
| Incremental `esp_app_desc_t.version` caveat honesty | PASS | Explicitly disclosed in `pr27-hw-soak-v0.3.0-beta.6.md` (`L65-L69`, `L77`) and `docs/release-audit-v1.0.0.md` (`L16-L18`, `L41`, `L141`, `L169`, `L173`), noting `pio_clean` + `pio_build` is required before signed `v1.0.0` OTA cuts. |
| Round 1 `NON-BLOCKING-1` resolved | PASS | `docs/release-audit-v1.0.0.md:58` (and §4 row `L156`) clarifies `139 + 92 = 231` manual regex hits vs `222` script hits; `L68` (and §5 `L175`) updated to `src/Sensors/BikeSensorModule.cpp:240` (verified line `240` is `false);`). `git grep 'BikeSensorModule.cpp:239' -- docs/release-audit-v1.0.0.md` returns `0` hits. |
| Round 1 `NON-BLOCKING-2` resolved | PASS | `git grep -n 'EchenonModule' -- SPEC.md` returns `0` matches. Spot-checked updated symbols (`SessionManager::shouldDeferOta`, `CalibrationModule::syncPhysicsCalibration`, `calibrationModule.setConfigManager`/`setAuthManager`, `diagnosticsModule.updateEpoch`, `BikeSensorModule::begin`, `HAS_RESISTANCE_POT`) against `src/` and `hardware/`. Only historical mention remains in `docs/release-audit-v1.0.0.md:127` ("decomposed `EchenonModule` into..."). |
| Soak evidence arithmetic | PASS | `10,604 / 12,288 = 86.3%` free HWM; `46,740 B` `dram_min` is `3.1×` `15 KB` floor (`3.04×` vs `15,360 B`); `free_heap` flat at `8,329,571 B` and `dram` flat at `79,387 B` across `30 s` and `60 s` samples. |
| Cumulative D2 invariants & tests | PASS | Re-verified `0` stored `std::function` members (`2` documented transient aliases in `lib/RideExport/TCXGenerator.hpp:39,46`), `0` Arduino `String` code hits, `0` bare `new`, `0` `containsKey`, and `281/281` native tests passing (`0.645 s`). |
| Cumulative scope & stray artifacts | PASS | `git diff --name-only 01dec46...HEAD` is 100% within `charter.allowed_modules` (+ PR-27 PA workspace dir and `.memory/` dossiers); zero `.bin/.elf/.sig/.log/.tmp/.bak/.pem/.key/.DS_Store` artifacts committed. Note working-tree dirty `.memory/dossiers/` files (`NON-BLOCKING-1`). |



## Five-Axis Scorecard

| Axis | Status | Notes |
|------|--------|-------|
| `spec_alignment` | PASS | Round 1 `NON-BLOCKING-1` and `NON-BLOCKING-2` cleanly resolved; bench vs bike-installed scope and `esp_app_desc_t.version` caveat honestly disclosed across both docs (`NON-BLOCKING-2` minor `L9` parenthetical omission). |
| `invariants` | PASS | Firmware tree is bit-for-bit identical to tagged `v0.3.0-beta.6` (`70fd884`); D2 zero-`std::function`/zero-`String`/zero-bare-`new`/zero-`containsKey` invariants re-verified (`NON-BLOCKING-3`, `NON-BLOCKING-4` carried over). |
| `edge_cases` | PASS | `WO-27.7` is docs-only; incremental `esp_app_desc_t.version` gotcha and offline Setup AP vs LAN STA boundary are surfaced clearly before `v1.0.0` release cutting. |
| `test_quality` | PASS | `281/281` native tests pass across `33` suites (`0.645 s`); all 3 `firmware.bin` artifacts verified on disk; `.pio/ota_project_ver.cmake` matches `0.3.0-beta.6`. |
| `scope_hygiene` | PASS | Zero files outside `charter.allowed_modules` (+ PA workspace / `.memory/`); zero stray artifacts in git (`NON-BLOCKING-1`: 4 post-staging dirty/untracked `.memory/dossiers/` files in working tree). |
