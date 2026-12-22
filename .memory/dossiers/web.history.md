# web (History)

## Invariants & contracts

### [docseed-0d3c1819] [`web/intervals_settings.js:17-18,220-234`](../web/intervals_settings.js#L17-L239) adds defensive dual tab ID support (`tab-intervals-icu` / `tab-intervals.icu`) aligned in `WO-09.12` with upstream `cblabs-org/esp32-app-foundation` `v1.0.0-beta.2` (`#329`) non-alphanumeric tab slugification.
`invariant · kind: semantic · anchors: web/intervals_settings.js · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-17bfa6c0] PWA manifest (`/manifest.json`, `display: standalone`, dark theme `#121212`) with Concept A ("Telemetry Dial") icons (`192x192` `/icon-192.png` and `512x512` `/icon-512.png`, `purpose: "any maskable"`) and `<head>` icon links in `web/ride.html` (`/favicon.svg`, `/favicon.ico` `sizes="any"`, `/icon-192.png` `apple-touch-icon`)
`invariant · kind: semantic · anchors: web/ride.html · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-2266cbf9] The rider creates a Strava API application and sets its **Authorization Callback Domain** to the host the browser uses to reach Echenon: `echenon.local`, or the device's IP address where mDNS does not resolve. Strava rejects a redirect whose host does not match this domain. When Strava prompts to upload a square app icon, the **Apps → Strava** Setup Guide (`web/upload_settings.js`) links dire...
`invariant · kind: semantic · anchors: web/upload_settings.js · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-2d3e570f] Every color reference in `web/calibration-wizard.js`, `web/diagnostics.js`, `web/echenon-dashboard.js`, `web/intervals_settings.js`, `web/recalibration.js`, `web/ride.js`, `web/session.js`, `web/stored_rides.js`, `web/upload_settings.js`, and `web/wahoo_settings.js` uses `var(--token, #fallback)`.
`invariant · kind: semantic · anchors: web/calibration-wizard.js, web/diagnostics.js, web/echenon-dashboard.js, web/intervals_settings.js, web/recalibration.js, web/ride.js, web/session.js, web/stored_rides.js, web/upload_settings.js, web/wahoo_settings.js · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-625f3968] Portal scripts use `window.apiFetch` for authenticated API requests, including `POST /api/echenon/calibration/reset` in [`web/calibration-wizard.js`](../web/calibration-wizard.js).
`invariant · kind: semantic · anchors: web/calibration-wizard.js · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-720cdb8e] The only non-`var(--...)` hex strings in `web/` are the `:root` CSS custom property declarations and `<meta name="theme-color">` in standalone full-screen [`web/ride.html:1-2`](../web/ride.html#L1-L2) and PWA [`web/manifest.json:1`](../web/manifest.json#L1).
`invariant · kind: semantic · anchors: web/ride.html:1-2, web/manifest.json:1, web, web/ride.html, web/manifest.json · source_doc: docs/release-audit-v0.3.0-beta.1.md · evidence: doc:docs/release-audit-v0.3.0-beta.1.md`

### [docseed-b081572b] `grep -rn -E "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms `0` bare `#hex` colors across all `web/*.js` files (`release-audit-checks.sh` `hardcoded_hex_color` flags `var(--token, #fallback)` strings in `9` `web/*.js` files and upstream `9` `framework/` files; literal hex exists only in `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg`).
`invariant · kind: semantic · anchors: web/ride.html, web/manifest.json, web/favicon.svg · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
