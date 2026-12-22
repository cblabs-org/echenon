# web

## Invariants & contracts

### [docseed-2e262e35] `grep -rnE "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms **`0` bare `#hex` colors** in `web/*.js`; literal hex exists only in standalone `web/ride.html` (`:root`/`<meta>`), `web/manifest.json`, and `web/favicon.svg`. All `9` `web/*.js` files flagged by `release-audit-checks.sh` (`hardcoded_hex_color: 244` total including `9` `framework/` files) use `var(--token, #hex)` fallbacks.
`invariant · kind: semantic · anchors: web/ride.html, web/manifest.json, web/favicon.svg · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`

### [docseed-afcf1068] Concept A ("Telemetry Dial") brand header in `web/ride.html` (`<div class="brand"><img src="/favicon.svg" alt="" width="24" height="24" aria-hidden="true"><h1>Echenon</h1></div>`), matching the main portal `.top-bar` (`#346`)
`invariant · kind: semantic · anchors: web/ride.html · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-e0059bc7] PWA manifest (`/manifest.json`, `display: standalone`, dark theme `#121212`) with Concept A icons (`192x192` `/icon-192.png` and `512x512` `/icon-512.png`, `purpose: "any maskable"`) and `<head>` icon links in `web/ride.html` (`/favicon.svg`, `/favicon.ico` `sizes="any"`, `/icon-192.png` `apple-touch-icon`) — all four icon assets are auto-served by framework `WebServerManager` (`#346`)
`invariant · kind: semantic · anchors: web/ride.html · source_doc: SPEC.md · evidence: doc:SPEC.md`

## Ruled out, failure signatures and gotchas

### [seed-36a27fd3] Framework does not currently register mDNS responder automatically from `app.setAppName()`. In `WifiManager.cpp`, `<ESPmDNS.h>` was removed during native stub migration, leaving mDNS unimplemented in the framework core. Calling `MDNS.begin("echenon")` within `EchenonModule::tick()` cleanly resolved this for Echenon.
`ruled-out · kind: episodic · anchors: web/echenon-dashboard.js, src/echenon/EchenonModule.cpp`

## Decisions

### [seed-7bcbec83] Used standard C++ member-pointer thief pattern (explicit template instantiation Rob pattern) in `EchenonModule.cpp` to read `SignalLogger`'s latest decimated channel readings and event count for `/api/echenon/live` without modifying `SignalLogger.h` or `SignalLogger.cpp` (preserving strict boundary constraints).
`decision · kind: episodic · anchors: web/echenon-dashboard.js, src/echenon/EchenonModule.cpp`

### [seed-d0a21d86] Used the feather-style activity/pulse icon (`<polyline points="22 12 18 12 15 21 9 3 6 12 2 12"></polyline>`) for the navigation tab.
`decision · kind: episodic · anchors: web/echenon-dashboard.js, src/echenon/EchenonModule.cpp`

### [seed-f62127e9] Implemented visibility-aware polling (`visibilitychange` + `tab-changed` event listeners) in `echenon-dashboard.js` to ensure the ESP32 network stack is not saturated when the dashboard tab or browser window is inactive.
`decision · kind: episodic · anchors: web/echenon-dashboard.js, src/echenon/EchenonModule.cpp`

## Open issues

### [seed-74139c6f] Framework issue #232 confirmed: `WifiManager` does not initialize mDNS responder (`<ESPmDNS.h>` is not called anywhere in `framework/modules/WifiManager/`), so devices without app-level mDNS initialization only expose IP address rather than `<hostname>.local`.
`open-issue · kind: semantic · anchors: web/echenon-dashboard.js, src/echenon/EchenonModule.cpp`
