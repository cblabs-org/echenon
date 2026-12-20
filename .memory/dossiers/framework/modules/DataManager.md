# framework/modules/DataManager

## Invariants & contracts

### [docseed-bc81052f] **`std::function` (`GRAVE-05`, `🟡 MECHANICAL` + `🟠 TRACED`):** `WO-27.1` eliminated all `11` stored `std::function` class members across `IntervalsIcuUploader`, `StravaUploader`, `WahooUploader`, `UploadQueue`, and `SessionManager` (replaced with C function pointers + `void* ctx`). Remaining `3` script hits: `1` in `framework/modules/DataManager/DataManager.hpp:333` and `2` transient stac...
`invariant · kind: semantic · anchors: framework/modules/DataManager/DataManager.hpp:333 · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
