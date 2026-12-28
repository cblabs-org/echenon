---
schema_version: 1
wo_id: WO-28.7
pr_id: PR-28
title: 'Update SPEC.md references from 4513fcc6/v1.0.2-beta.1 to v1.1.0-beta.1 (ca8852cab5),
  #380 DataManager gate, and WITH_DISPLAY_U8G2GL'
complexity: mechanical
depends_on:
- WO-28.6
status: COMPLETED
allowed_files:
- SPEC.md
forbidden_files:
- framework
- platformio.ini
- src/
- lib/
- test/
- hardware/
- web/
- tools/
- docs/
- README.md
- CHANGELOG.md
- CONTRIBUTING.md
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 00e1ccfe890f239968a8db9e8d9576010a8b9b0db2c689d913fca1fd57ce37fa
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_8232ce4394c1
  commit_sha: 913497de881337b9915b5bbdfc471e601780e678
  files_modified:
  - SPEC.md
  verification_summary: 'pio test -e native --verbose: ================ 289 test cases:
    289 succeeded in 00:00:00.740 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-28.7 — Sweep `SPEC.md` to `v1.1.0-beta.1` (`ca8852cab5`), `#380` `DataManager` Gate & `WITH_DISPLAY_U8G2GL`

## 1. Role & Objective

Update all remaining stale `4513fcc6` / `v1.0.2-beta.1` framework pin references in `SPEC.md` to official tagged release **`v1.1.0-beta.1`** (`ca8852cab51b789ef9576ec0fa5f1b1e50489b63`), note the `#381` / `#380` `DataManager` Wi-Fi readiness gate in `§3.5` and the `UploadQueue` / `DataManager` execution model section, and update living `WITH_DISPLAY_U8G2` / `U8G2Display` references to `WITH_DISPLAY_U8G2GL` / `U8G2GLDisplay` (`#382`).

## 2. Strict Boundary Box & Constraints

- **Allowed files only:** `SPEC.md` and Part II of this `WORKORDER.md` via `pa wo verify WO-28.7`.
- **Keep historical rows honest:** Leave historical Phase 0 row `L3705` (`v0.0.12-dev.82`, `WITH_DISPLAY_U8G2`) and historical `PR-23`/`PR-24`/`PR-27` rows verbatim.
- **Zero fabricated measurements:** Use the exact `WO-28.6` `v1.1.0-beta.1` clean 3-env build metrics (`ex3-waveshare-nano`: `1,944,320 B` / RAM `67,956 B` / `20.74%`; `-diag`: `1,962,752 B` / `68,252 B`; `-rig`: `1,951,744 B` / `68,156 B`; `289/289` native tests).
- **No tags, no flashing, no edits to any file other than `SPEC.md`.**

## 3. Line-Item Instructions

- [ ] **Update living framework pin references (`4513fcc6` / `v1.0.2-beta.1` → `v1.1.0-beta.1` / `ca8852cab51b789ef9576ec0fa5f1b1e50489b63`):**
  - `L135-136`
  - `L225`
  - `L468-469`
  - `L595` (also add concise bullets for `#381`/`#380` `DataManager` Wi-Fi readiness gate and `#382` `U8G2GLDisplay` cutover — zero headless impact, zero display symbols linked in all 3 Echenon ELFs)
  - `L2157-2158`
  - `L3858` (row `7.12`: update pin to `v1.1.0-beta.1` / `ca8852cab5`, mention `#381`/`#380` + `#382`, update 3-env `firmware.bin` / RAM numbers to `WO-28.6` measurements, note `#380` boot-log check inside `WO-28.4`, keep `PENDING`)
  - `L4087` (Journey 7)
- [ ] **Note `#380` `DataManager` Wi-Fi readiness gate (`PR #381`) in `UploadQueue` / `DataManager` section (`L2393` area):**
  - Brief note explaining `Application::begin()` arms `_dataManager.setNetworkReady(false)` when Wi-Fi is enabled; `DataManager` pauses `IDataSource` background fetches on boot / `WIFI_DISCONNECTED` (`"Network unavailable — pausing background fetches"`) and resumes on `WIFI_CONNECTED` (`"Network ready — resuming background fetches"`), preventing pre-Wi-Fi `LWIP_ASSERT("Invalid mbox")` bootloops and offline fetch churn (priority requests stay latched).
- [ ] **Update living `WITH_DISPLAY_U8G2` / `U8G2Display` references (`#382`) — leave historical `L3705` untouched:**
  - `L3210`, `L3319` (`U8G2Display` → `U8G2GLDisplay`), `L3362`, `L3365`, `L3413` (`WITH_DISPLAY_U8G2` → `WITH_DISPLAY_U8G2GL`).
- [ ] **Confirm zero remaining living `4513fcc6` / `v1.0.2-beta.1` references in `SPEC.md`** (aside from explicit note that `WO-28.1` landed interim `4513fcc6` before `WO-28.6` bumped to `v1.1.0-beta.1`, if mentioned).
- [ ] **Verify & Stamp Receipt:**
  - Leave `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify --path /Users/mcneillm/Documents/Projects/Echenon WO-28.7`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
