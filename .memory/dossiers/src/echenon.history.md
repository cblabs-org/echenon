# src/echenon (History)

## Invariants & contracts

### [docseed-d7ef19cf] **Guarded `extern` (`🟡 MECHANICAL` + `🟠 TRACED`):** `extern_global_state` flags `1` hit at [`src/echenon/FTMSServer.cpp:37`](../src/echenon/FTMSServer.cpp#L35-L38) (`extern uint32_t millis();`), strictly guarded by `#if !defined(ESP_PLATFORM)` / `#ifdef UNIT_TEST` for native builds.
`invariant · kind: semantic · anchors: src/echenon/FTMSServer.cpp:37, src/echenon/FTMSServer.cpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
