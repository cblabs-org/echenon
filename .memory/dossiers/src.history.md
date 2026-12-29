# src (History)

## Invariants & contracts

### [docseed-0829af06] Because `release-audit-checks.sh` excludes `esp32-app-foundation/` rather than Echenon's submodule directory `framework/`, its `missing_doxygen` (`34` hits), `undocumented_constants` (`4` hits), and `member_naming` (`130` hits) findings reside **100% inside `framework/`** (`0` hits in Echenon `src/`).
`invariant · kind: semantic · anchors: src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-1c6b1f49] [`src/main.cpp:232`](../src/main.cpp#L232) calls `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` (`#345`), and [`src/main.cpp:143`](../src/main.cpp#L143) wires `echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager());` (`#353`).
`invariant · kind: semantic · anchors: src/main.cpp:232, src/main.cpp:143, src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-4831212e] `member_naming` hits reported by the script (`115` hits) reside entirely inside the upstream `framework/` submodule (`0` hits in `src/`).
`invariant · kind: semantic · anchors: src · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-48e504e6] `Application` now defaults `PreconditionNames::WIFI_STATION` to `PreconditionRole::Both` (preserving backward-compatible blocking startup and outage regression for WiFi-required apps), while local-first consumers call `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` (`src/main.cpp`).
`invariant · kind: semantic · anchors: src/main.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-4f3e333e] **Uploader Initialization Ordering (`src/main.cpp` & `IntervalsIcuUploader.cpp`):** [`src/main.cpp:238-242`](../src/main.cpp#L238-L242) defers `echenonModule.intervalsUploader().begin()` and `echenonModule.wahooUploader().begin()` until after `app.begin(config)` right alongside `stravaUploader.begin()` (initializing credentials after `DeviceCrypto` / `KeyManager` are ready, eliminating boot-tim...
`invariant · kind: semantic · anchors: src/main.cpp, src/main.cpp:238-242 · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-550f1b96] `facade_completeness: PASS (0 hits)` (`#include "AppFoundation.h"` in `src/main.cpp` and `src/echenon/EchenonModule.h`).
`invariant · kind: semantic · anchors: src/main.cpp, src/echenon/EchenonModule.h · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-6efa0d84] Ring-2 `mcpServer.begin(...)` is invoked after `timeManager.begin()` ([`src/main.cpp:202-216`](../src/main.cpp#L202-L216)).
`invariant · kind: semantic · anchors: src/main.cpp:202-216, src/main.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-82f7f02e] **Clean-Clone Build Pin (`PR-25`, `WO-25.4`/`WO-25.5`):** [`src/idf_component.yml`](../src/idf_component.yml) pins `espressif/esp-dl: ">=3.3.12,<3.3.16"` for `esp32s3`/`esp32p4` to prevent clean-clone IDF Component Manager breakage.
`invariant · kind: semantic · anchors: src/idf_component.yml · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-8dadf460] Application code includes `"AppFoundation.h"` ([`src/main.cpp:8`](../src/main.cpp#L8), [`src/echenon/EchenonModule.h:10`](../src/echenon/EchenonModule.h#L10)).
`invariant · kind: semantic · anchors: src/main.cpp:8, src/echenon/EchenonModule.h:10, src/main.cpp, src/echenon/EchenonModule.h · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-a2779d10] Post-`app.begin(config)` consumer initialization remains guarded by `if (!app.isOtaMaintenanceBoot())` ([`src/main.cpp:270`](../src/main.cpp#L270)) so `BootMode::OtaMaintenance` releases BT controller memory cleanly.
`invariant · kind: semantic · anchors: src/main.cpp:270, src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-b719e62c] Every `app.registerModule(...)` and `bleManager.registerServiceProvider(...)` / `registerClientProvider(...)` call in [`src/main.cpp:107-190`](../src/main.cpp#L107-L190) — including `mcpServer.setAppName("Echenon"); app.registerModule(&mcpServer);` ([`src/main.cpp:108-109`](../src/main.cpp#L108-L109)) and `timeManager.setEventBus(&app.getEventBus());` ([`src/main.cpp:187`](../src/main.cpp#L18...
`invariant · kind: semantic · anchors: src/main.cpp:107-190, src/main.cpp:108-109, src/main.cpp:187, src/main.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-dbf42511] **Authored `src/` File Headers (`🟡 MECHANICAL`):** All `63` C++ source and header files under `src/` carry the canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header (`find src -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) | wc -l` = `63`; `grep -rnL "SPDX-License-Identifier: Apache-2.0" src/` returns only `src/CMakeLists.txt`).
`invariant · kind: semantic · anchors: src/CMakeLists.txt, src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-fad9516f] All top-level module instances in [`src/main.cpp:15-58`](../src/main.cpp#L15-L58) (`bleManager`, `encoderModule`, `timeManager`, `timePrecondition`, `app`, `echenonModule`, `mcpServer` at [`src/main.cpp:46`](../src/main.cpp#L46), `rideStore`, `sessionManager`, `uploadQueue`, `sessionOverlay`, `ridePersistence`, `stravaUploader`) are declared `static` at file scope.
`invariant · kind: semantic · anchors: src/main.cpp:15-58, src/main.cpp:46, src/main.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

## Ruled out, failure signatures and gotchas

### [docseed-13d2b9cc] Per `WO-09.14`, `echenonModule.intervalsUploader().begin()` and `echenonModule.wahooUploader().begin()` execute post-`app.begin(config)` alongside `stravaUploader.begin()` ([`src/main.cpp:238-242`](../src/main.cpp#L238-L242)), guaranteeing `DeviceCrypto` / `KeyManager` initialization before secret reads (`0` `KeyManager: DeviceCrypto not initialized.` errors observed in `v0.3.0-dev.51` live boo...
`failure-signature · kind: procedural · anchors: src/main.cpp:238-242, src/main.cpp · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-e36aa69b] Echenon wires `BLEManager` in [`src/main.cpp:218-227`](../src/main.cpp#L218-L227) with `FTMSServer`, `HRMRepeater`, and `HRMClient`, without enabling `advertiseInConfiguring`. Even if Echenon enabled `advertiseInConfiguring` via config JSON, `HRMClient` (BLE HR strap discovery and reconnect) would still be blocked in `Configuring`, and a sustained WiFi outage during a ride would still regress `...
`gotcha · kind: semantic · anchors: src/main.cpp:218-227, src/main.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`
