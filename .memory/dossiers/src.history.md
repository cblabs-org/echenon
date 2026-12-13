# src (History)

## Ruled out, failure signatures and gotchas

### [docseed-e36aa69b] Echenon wires `BLEManager` in [`src/main.cpp:218-227`](../src/main.cpp#L218-L227) with `FTMSServer`, `HRMRepeater`, and `HRMClient`, without enabling `advertiseInConfiguring`. Even if Echenon enabled `advertiseInConfiguring` via config JSON, `HRMClient` (BLE HR strap discovery and reconnect) would still be blocked in `Configuring`, and a sustained WiFi outage during a ride would still regress `...
`gotcha · kind: semantic · anchors: src/main.cpp:218-227, src/main.cpp · source_doc: docs/upstream-ble-without-wifi-assessment.md · evidence: doc:docs/upstream-ble-without-wifi-assessment.md`
