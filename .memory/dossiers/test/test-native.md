# test/test-native

## Ruled out, failure signatures and gotchas

### [docseed-7ab63266] Executed via PlatformIO MCP `run_tests` (`pio test -e native --verbose`, `v0.3.0-dev.51` / `WO-09.14`): **271 test cases, 271 passed, 0 failed, 0 errored, 0 skipped** (**`0.677 s`**) across 20 test suites in `test/test_native/` (adding `BurstCsvFormatHeaderAbove32BitTimestamp` in [`test/test_native/test_signal_logger.cpp`](../test/test_native/test_signal_logger.cpp) and `ApplyConfigPreservesAth...
`failure-signature · kind: procedural · anchors: test/test_native, test/test_native/test_signal_logger.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

## Procedures / Recipes

### [docseed-e02f0102] **Native Verification Floor (`pio test -e native --verbose`):** `280 / 280` passing (including `test/test_native/test_release_readiness.cpp` `+4` tests for `PreconditionRole::Operational` vs `Both`/`Startup` and header/branding contracts).
`recipe · kind: procedural · anchors: test/test_native/test_release_readiness.cpp · source_doc: docs/measurements/phase3/evidence/pr24-v1-release-readiness.md · evidence: doc:docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`
