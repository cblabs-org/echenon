# tools/ble-test/control-peripheral (History)

## Invariants & contracts

### [docseed-9a770de4] **`nothrow` & `tick()` Heap Audit (`🟡 MECHANICAL` + `🟠 TRACED`):** `missing_nothrow` (`1` hit) is solely in the non-production bench test sketch [`tools/ble-test/control-peripheral/src/main.cpp:107`](../tools/ble-test/control-peripheral/src/main.cpp#L107) (`0` hits in `src/`). The `tick_heap_allocation` `ADVISORY` (`14` `src/` files + `1` `tools/` file + `43` `framework/` files) flags non...
`invariant · kind: semantic · anchors: tools/ble-test/control-peripheral/src/main.cpp:107, src, tools/ble-test/control-peripheral/src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
