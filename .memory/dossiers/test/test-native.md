# test/test-native

## Procedures / Recipes

### [docseed-8c7eb8ee] **Native Unit Tests (`🟡 MECHANICAL`):** **`289 / 289 PASSED`** (`23` `test_*.cpp` files under `test/test_native/`, `pio test -e native --verbose`, with `test_build_src = yes`). `PR-28` (`WO-28.2`, `4a378611`) added **`+8` new tests** in `test/test_native/test_v102_alignment.cpp` covering runtime `getTickName()` for `BikeSensorModule`, `FTMSServer`, `SessionManager`, and `HRSynthetic`, the `H...
`recipe · kind: procedural · anchors: test/test_native, test/test_native/test_v102_alignment.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-e02f0102] **Native Verification Floor (`pio test -e native --verbose`):** `280 / 280` passing (including `test/test_native/test_release_readiness.cpp` `+4` tests for `PreconditionRole::Operational` vs `Both`/`Startup` and header/branding contracts).
`recipe · kind: procedural · anchors: test/test_native/test_release_readiness.cpp · source_doc: docs/measurements/phase3/evidence/pr24-v1-release-readiness.md · evidence: doc:docs/measurements/phase3/evidence/pr24-v1-release-readiness.md`
