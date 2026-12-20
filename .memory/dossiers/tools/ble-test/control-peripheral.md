# tools/ble-test/control-peripheral

## Invariants & contracts

### [docseed-657519bb] `release-audit-checks.sh` flags `missing_file_header` on the 20 unit test files in `test/test_native/*.cpp` and 1 standalone BLE peripheral test sketch in `tools/ble-test/control-peripheral/src/main.cpp`. All 63 production/diagnostic/rig firmware files in `src/` pass 100%.
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp, src · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-69566598] **`tick_heap_allocation` (`ADVISORY`, `🟡 MECHANICAL` + `🟠 TRACED`):** `60` total files (`42` in `framework/`, `17` in `lib/`/`src/`, `1` in `tools/ble-test/control-peripheral/src/main.cpp`) reflecting cold-path `std::string`/`std::vector`/REST/setup helpers rather than `tick()` hot paths.
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp, lib, src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-f8e7f25e] **Bare `new` & `containsKey` (`🟡 MECHANICAL`):** `0` bare `new` without `std::nothrow` in `lib/`, `src/`, or `tools/` (`tools/ble-test/control-peripheral/src/main.cpp` fixed in `WO-27.2`; disclosed as NOT built by the 3 main ESP32-S3 envs). `0` deprecated ArduinoJson v7 `containsKey` hits.
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp, lib, src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-fbcca55e] **Unbuilt Tool Disclosure:** [`tools/ble-test/control-peripheral`](../tools/ble-test/control-peripheral/src/main.cpp) is NOT built by the 3 main ESP32-S3 envs; its `new (std::nothrow)` fix (`WO-27.2`) is statically inspected only.
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral, tools/ble-test/control-peripheral/src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
