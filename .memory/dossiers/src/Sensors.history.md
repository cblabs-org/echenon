# src/Sensors (History)

## Invariants & contracts

### [docseed-07c2b387] **Pre-existing Behavioral Follow-Up (`🟠 TRACED`, carried over from `PR-26`):** [`src/Sensors/BikeSensorModule.cpp:240`](../src/Sensors/BikeSensorModule.cpp#L216-L241) passes literal `false` for `calibrated` (`posDone`) in the `#else` (`!WITH_SESSION`) branch when calling `_liveFeed->tick(...)`. Non-blocking for production builds (where `WITH_SESSION` is defined), tracked as a minor follow-up.
`invariant · kind: semantic · anchors: src/Sensors/BikeSensorModule.cpp:240, src/Sensors/BikeSensorModule.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-a4f454d8] **Pre-existing Behavioral Follow-Up (`🟠 TRACED`, carried over from `PR-26`):** [`src/Sensors/BikeSensorModule.cpp:239`](../src/Sensors/BikeSensorModule.cpp#L216-L240) passes literal `false` for `calibrated` (`posDone`) in the `#else` (`!WITH_SESSION`) branch when calling `_liveFeed->tick(...)`. Non-blocking for production builds (where `WITH_SESSION` is defined), tracked as a minor follow-up.
`invariant · kind: semantic · anchors: src/Sensors/BikeSensorModule.cpp:239, src/Sensors/BikeSensorModule.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
