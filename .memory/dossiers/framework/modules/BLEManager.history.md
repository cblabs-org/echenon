# framework/modules/BLEManager (History)

## Invariants & contracts

### [docseed-4f93bd42] `advertiseInConfiguring` is exposed in JSON config (`applyConfig` at [`BLEManager.cpp:1272`](../framework/modules/BLEManager/BLEManager.cpp#L1272) and `serializeConfig` at [`BLEManager.cpp:1333`](../framework/modules/BLEManager/BLEManager.cpp#L1333)), with no dedicated C++ setter on `BLEManager`.
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-779eb660] [`framework/modules/BLEManager/BLEManager.cpp:868-886`](../framework/modules/BLEManager/BLEManager.cpp#L868-L886): Lazy policy initialization and config sync (`setFastSchedule`, `setSlowRetryMs`, `policy.start(nowMs)`) require `_state == State::Active && getEffectiveAppState() == AppState::Running`.
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp:868-886, framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-79204bd2] [`framework/modules/BLEManager/BLEManager.cpp:395-400`](../framework/modules/BLEManager/BLEManager.cpp#L395-L400):
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp:395-400, framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-7ee98e7f] [`framework/modules/BLEManager/BLEManager.hpp:114`](../framework/modules/BLEManager/BLEManager.hpp#L114):
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.hpp:114, framework/modules/BLEManager/BLEManager.hpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-a251c001] [`framework/modules/BLEManager/BLEManager.cpp:759-765`](../framework/modules/BLEManager/BLEManager.cpp#L759-L765):
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp:759-765, framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-c9fa0580] [`framework/modules/BLEManager/BLEManager.cpp:888-918`](../framework/modules/BLEManager/BLEManager.cpp#L888-L918):
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp:888-918, framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-ca331b48] [`framework/modules/BLEManager/BLEManager.cpp:853-864`](../framework/modules/BLEManager/BLEManager.cpp#L853-L864): During `Idle -> Starting`, reconnect policies for stored `IBLEClientProvider` devices are started **only** if `getEffectiveAppState() == AppState::Running`.
`invariant · kind: semantic · anchors: framework/modules/BLEManager/BLEManager.cpp:853-864, framework/modules/BLEManager/BLEManager.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`
