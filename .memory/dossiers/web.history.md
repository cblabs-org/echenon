# web (History)

## Invariants & contracts

### [docseed-17bfa6c0] PWA manifest (`/manifest.json`, `display: standalone`, dark theme `#121212`) with Concept A ("Telemetry Dial") icons (`192x192` `/icon-192.png` and `512x512` `/icon-512.png`, `purpose: "any maskable"`) and `<head>` icon links in `web/ride.html` (`/favicon.svg`, `/favicon.ico` `sizes="any"`, `/icon-192.png` `apple-touch-icon`)
`invariant · kind: semantic · anchors: web/ride.html · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-2266cbf9] The rider creates a Strava API application and sets its **Authorization Callback Domain** to the host the browser uses to reach Echenon: `echenon.local`, or the device's IP address where mDNS does not resolve. Strava rejects a redirect whose host does not match this domain. When Strava prompts to upload a square app icon, the **Apps → Strava** Setup Guide (`web/upload_settings.js`) links dire...
`invariant · kind: semantic · anchors: web/upload_settings.js · source_doc: SPEC.md · evidence: doc:SPEC.md`

### [docseed-b081572b] `grep -rn -E "#[0-9a-fA-F]{3,8}" web/ | grep -v "var(--"` confirms `0` bare `#hex` colors across all `web/*.js` files (`release-audit-checks.sh` `hardcoded_hex_color` flags `var(--token, #fallback)` strings in `9` `web/*.js` files and upstream `9` `framework/` files; literal hex exists only in `web/ride.html` `:root`/`<meta>`, `web/manifest.json`, and `web/favicon.svg`).
`invariant · kind: semantic · anchors: web/ride.html, web/manifest.json, web/favicon.svg · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
