# include/portal-assets

## Invariants & contracts

### [docseed-a6fb77b1] `WebServerManager` auto-served icons & `/api/app` (`#346`) and socket hardening (`#353`): auto-serves `/favicon.svg`, `/favicon.ico`, `/icon-192.png`, and `/icon-512.png` from `include/portal_assets/` (resolved via `-I include`), exposes `brand_icon`, `favicon_svg`, `favicon_ico`, and `apple_touch_icon` at `GET /api/app`, enables `lru_purge_enable = true` on HTTP/HTTPS servers with `resolveSock...
`invariant · kind: semantic · anchors: include/portal_assets · source_doc: SPEC.md · evidence: doc:SPEC.md`
