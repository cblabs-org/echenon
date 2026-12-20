# src/Ble

## Invariants & contracts

### [docseed-4faa7704] `undocumented_constants` (`5` hits): `4` in `framework/` + `1` in [`src/Ble/FTMSServer.hpp:55`](../src/Ble/FTMSServer.hpp#L55) (`#define FTMS_STUB_CONTROL_POINT 0`, pre-processor guard default).
`invariant · kind: semantic · anchors: src/Ble/FTMSServer.hpp:55, src/Ble/FTMSServer.hpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-94b8b8c4] **3-Env Build Macro Collision Fixed (`WO-27.6`):** Renamed `TWO_PI` -> `TWO_PI_F` in `src/Ble/HRSynthetic.cpp` (`80d7826`) so `ex3-waveshare-nano-diag` builds cleanly alongside Arduino `Arduino.h`.
`invariant · kind: semantic · anchors: src/Ble/HRSynthetic.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-9da76d61] **Facade Hygiene (`🟡 MECHANICAL` + `🟠 TRACED`):** `facade_completeness: PASS (0 hits)`. `WO-27.2` routed framework interface includes through `#include "AppFoundation.h"`. Documented exception: [`src/Ble/FTMSServer.hpp:43`](../src/Ble/FTMSServer.hpp#L43) includes `interfaces/ITickable.hpp` directly (paired with the `#ifdef UNIT_TEST` `millis()` stub at `FTMSServer.cpp:52`) to avoid pullin...
`contract · kind: semantic · anchors: src/Ble/FTMSServer.hpp:43, src/Ble/FTMSServer.hpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-e1208b32] **Guarded `extern` (`🟡 MECHANICAL` + `🟠 TRACED`):** `extern_global_state` flags `1` hit at [`src/Ble/FTMSServer.cpp:52`](../src/Ble/FTMSServer.cpp#L47-L54) (`extern uint32_t millis();`), strictly guarded under `#else` / `#ifdef UNIT_TEST` for native host tests.
`invariant · kind: semantic · anchors: src/Ble/FTMSServer.cpp:52, src/Ble/FTMSServer.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
