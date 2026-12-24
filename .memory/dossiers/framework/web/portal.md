# framework/web/portal

## Invariants & contracts

### [docseed-2cfbb715] **Portal auto-starts WiFi scan on tab open:** `framework/web/portal/wifi.js` L550–561: The `tab-changed` event listener calls `startScan()` whenever the WiFi tab becomes active. If the portal is open with the WiFi tab selected, scans run automatically.
`invariant · kind: semantic · anchors: framework/web/portal/wifi.js · source_doc: docs/measurements/phase2/BLE-0x3e-debug-2026-10-13.md · evidence: doc:docs/measurements/phase2/BLE-0x3e-debug-2026-10-13.md`

### [docseed-3672354f] Updated `framework/web/portal/credits.js` (`#378`): removed `JsonStreamingParser`, added `espressif/button` (`Apache-2.0`) and `joltwallet/littlefs` (`BSD-3-Clause`), and updated `PsychicHttp` license `LGPL-2.1` → `MIT`.
`invariant · kind: semantic · anchors: framework/web/portal/credits.js · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-70f07896] `hoeken/PsychicHttp`: `^3.1.2` → resolved **`3.1.2`** (`MIT` in `framework/web/portal/credits.js`)
`invariant · kind: semantic · anchors: framework/web/portal/credits.js · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

## Decisions

### [dec-01M639DS24ZFPGNNX6NCM7C65Z] Portal defaults unconditionally to hardcoded tab-wifi instead of app tab when WiFi is configured (STA mode), which triggers unnecessary WiFi scans on load. Filed upstream issue #314 on matthewmcneill/esp32-app-foundation to support intelligent tab defaulting and hash navigation.
`decision · kind: episodic · anchors: framework/web/portal/app.js, web/echenon-dashboard.js`
