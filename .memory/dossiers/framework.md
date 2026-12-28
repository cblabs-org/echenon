# framework

## Invariants & contracts

### [docseed-4822e541] Non-blocking backlog: `SPEC.md` interim `4513fcc6` / `v1.0.2-beta.1` references (outside `WO-28.6` `allowed_files`), `src/Sensors/BikeSensorModule.cpp:240` `!WITH_SESSION` literal `false`, `src/Ble/FTMSServer.hpp:55` inline comment, and upstream `framework/` `release-audit-checks.sh` line 21 (`framework/.git`).
`invariant · kind: semantic · anchors: SPEC.md, src/Sensors/BikeSensorModule.cpp:240, src/Ble/FTMSServer.hpp:55, framework/.git · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-e5b44e08] **PR `#382` (`U8G2GLDisplay` cutover, `ca8852ca`):** Removes `modules/U8G2Display/` and adds `modules/U8G2GLDisplay/` (plus `u8g2gl` MIT row in `framework/THIRD-PARTY-NOTICES.md`). **Zero impact on headless Echenon:** `nm -C` confirms **zero** `U8G2`/`U8G2GL`/`LVGL` symbols linked across all 3 ELFs and zero `U8G2GLDisplay`/`U8g2` references in build logs; `lib_ignore` is not required in `platfo...
`invariant · kind: semantic · anchors: framework/THIRD-PARTY-NOTICES.md · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
