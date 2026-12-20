# src (History)

## Invariants & contracts

### [docseed-0829af06] Because `release-audit-checks.sh` excludes `esp32-app-foundation/` rather than Echenon's submodule directory `framework/`, its `missing_doxygen` (`34` hits), `undocumented_constants` (`4` hits), and `member_naming` (`130` hits) findings reside **100% inside `framework/`** (`0` hits in Echenon `src/`).
`invariant · kind: semantic · anchors: src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-1c6b1f49] [`src/main.cpp:232`](../src/main.cpp#L232) calls `app.setWifiPreconditionRole(PreconditionRole::Operational);` before `app.begin(config)` (`#345`), and [`src/main.cpp:143`](../src/main.cpp#L143) wires `echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager());` (`#353`).
`invariant · kind: semantic · anchors: src/main.cpp:232, src/main.cpp:143, src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-550f1b96] `facade_completeness: PASS (0 hits)` (`#include "AppFoundation.h"` in `src/main.cpp` and `src/echenon/EchenonModule.h`).
`invariant · kind: semantic · anchors: src/main.cpp, src/echenon/EchenonModule.h · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-a2779d10] Post-`app.begin(config)` consumer initialization remains guarded by `if (!app.isOtaMaintenanceBoot())` ([`src/main.cpp:270`](../src/main.cpp#L270)) so `BootMode::OtaMaintenance` releases BT controller memory cleanly.
`invariant · kind: semantic · anchors: src/main.cpp:270, src/main.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-dbf42511] **Authored `src/` File Headers (`🟡 MECHANICAL`):** All `63` C++ source and header files under `src/` carry the canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header (`find src -type f \( -name "*.cpp" -o -name "*.h" -o -name "*.hpp" \) | wc -l` = `63`; `grep -rnL "SPDX-License-Identifier: Apache-2.0" src/` returns only `src/CMakeLists.txt`).
`invariant · kind: semantic · anchors: src/CMakeLists.txt, src · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

## Ruled out, failure signatures and gotchas

### [docseed-e36aa69b] Echenon wires `BLEManager` in [`src/main.cpp:218-227`](../src/main.cpp#L218-L227) with `FTMSServer`, `HRMRepeater`, and `HRMClient`, without enabling `advertiseInConfiguring`. Even if Echenon enabled `advertiseInConfiguring` via config JSON, `HRMClient` (BLE HR strap discovery and reconnect) would still be blocked in `Configuring`, and a sustained WiFi outage during a ride would still regress `...
`gotcha · kind: semantic · anchors: src/main.cpp:218-227, src/main.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`
