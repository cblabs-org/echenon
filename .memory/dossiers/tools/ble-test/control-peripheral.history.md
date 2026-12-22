# tools/ble-test/control-peripheral (History)

## Invariants & contracts

### [docseed-657519bb] `release-audit-checks.sh` flags `missing_file_header` on the 20 unit test files in `test/test_native/*.cpp` and 1 standalone BLE peripheral test sketch in `tools/ble-test/control-peripheral/src/main.cpp`. All 63 production/diagnostic/rig firmware files in `src/` pass 100%.
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp, src · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-9a770de4] **`nothrow` & `tick()` Heap Audit (`🟡 MECHANICAL` + `🟠 TRACED`):** `missing_nothrow` (`1` hit) is solely in the non-production bench test sketch [`tools/ble-test/control-peripheral/src/main.cpp:107`](../tools/ble-test/control-peripheral/src/main.cpp#L107) (`0` hits in `src/`). The `tick_heap_allocation` `ADVISORY` (`14` `src/` files + `1` `tools/` file + `43` `framework/` files) flags non...
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp:107, src, tools/ble-test/control-peripheral/src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
