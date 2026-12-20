# test/test-native (History)

## Invariants & contracts

### [docseed-5969417a] Cadence `> 0.0f` RPM (including non-finite `NaN`/`±Inf` rejection) and `uploadQueue.getPendingCount() > 0` are additionally proven by `test/test_native/test_ota_deferral_and_mcp.cpp` (`276 / 276` native tests).
`invariant · kind: semantic · anchors: test/test_native/test_ota_deferral_and_mcp.cpp · source_doc: docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md · evidence: doc:docs/measurements/phase3/evidence/pr23-ota-e2e-verification.md`

## Procedures / Recipes

### [docseed-9a12dd44] **Native Unit Test Suite (`🟡 MECHANICAL`):** `pio test -e native --verbose` executes **`280 / 280`** tests across all **`22`** non-dormant suites in `test/test_native/` (adding `+4` tests in `test/test_native/test_release_readiness.cpp` covering `PreconditionRole::Operational` vs `Both`/`Startup` and `SessionOverlay` defaults).
`recipe · kind: procedural · anchors: test/test_native, test/test_native/test_release_readiness.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
