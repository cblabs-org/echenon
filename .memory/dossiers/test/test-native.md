# test/test-native

## Invariants & contracts

### [docseed-afb1cdc8] **Native (`test/test_native/test_release_readiness.cpp`):** Regression tests confirm `PreconditionRole::Operational` keeps `allStartupMet() == true` offline and across `> 200 s` flap suppression while `Both`/`Startup` retain strict gating.
`invariant · kind: semantic · anchors: test/test_native/test_release_readiness.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

## Ruled out, failure signatures and gotchas

### [docseed-7ab63266] Executed via PlatformIO MCP `run_tests` (`pio test -e native --verbose`, `v0.3.0-dev.51` / `WO-09.14`): **271 test cases, 271 passed, 0 failed, 0 errored, 0 skipped** (**`0.677 s`**) across 20 test suites in `test/test_native/` (adding `BurstCsvFormatHeaderAbove32BitTimestamp` in [`test/test_native/test_signal_logger.cpp`](../test/test_native/test_signal_logger.cpp) and `ApplyConfigPreservesAth...
`failure-signature · kind: procedural · anchors: test/test_native, test/test_native/test_signal_logger.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

## Procedures / Recipes

### [docseed-3cc2ce08] **Native Unit Tests (`🟡 MECHANICAL`):** **`281 / 281 PASSED`** across `33` test suites (`22` `test_*.cpp` files under `test/test_native/`, `pio test -e native --verbose`, with `test_build_src = yes` enabled in `PR-26` `WO-26.6`).
`recipe · kind: procedural · anchors: test/test_native · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-e02f0102] **Native Verification Floor (`pio test -e native --verbose`):** `280 / 280` passing (including `test/test_native/test_release_readiness.cpp` `+4` tests for `PreconditionRole::Operational` vs `Both`/`Startup` and header/branding contracts).
`recipe · kind: procedural · anchors: test/test_native/test_release_readiness.cpp · source_doc: docs/measurements/phase3/evidence/pr24-v1-release-readiness.md · evidence: doc:docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`
