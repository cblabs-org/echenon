# framework/modules/Application (History)

## Invariants & contracts

### [docseed-53459e04] [`framework/modules/Application/Application.cpp:347-356`](../framework/modules/Application/Application.cpp#L347-L356) & [`413-419`](../framework/modules/Application/Application.cpp#L413-L419): `Application` enters `AppState::Running` at boot or from `Configuring` **only** when `_preconditionEngine.allStartupMet()` returns `true` (meaning every `Startup` and `Both` precondition has `dampedStatus...
`invariant · kind: semantic · anchors: framework/modules/Application/Application.cpp:347-356, framework/modules/Application/Application.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`

### [docseed-6641ed41] [`framework/modules/Application/Application.cpp:471-477`](../framework/modules/Application/Application.cpp#L471-L477): During `Application::tick()`, whenever any `PreconditionRole::Startup` or `PreconditionRole::Both` precondition becomes `state.suppressed == true`, `Application` regresses from `Running` back to `Configuring`:
`invariant · kind: semantic · anchors: framework/modules/Application/Application.cpp:471-477, framework/modules/Application/Application.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`
