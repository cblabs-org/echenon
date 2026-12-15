# include

## Invariants & contracts

### [docseed-c2e4a6f1] **Authentication & Secret Protection (`🟡 MECHANICAL` + `🟠 TRACED`):** `23` `AuthManager::checkPortalAuth()` call sites guard `/api/echenon/*`, `/api/session/*`, `/api/upload/*`, `/api/strava/*`, `/api/intervals/*`, and `/api/wahoo/*`; `0` `/api/echenon/rig/` routes remain; `SECURITY_VERSION=1`, RSA-2048 signature verification (`include/publicKey.hpp`), SHA-256 digest verification, and Gat...
`invariant · kind: semantic · anchors: include/publicKey.hpp · source_doc: docs/release-audit-v1.0.0.md · evidence: doc:docs/release-audit-v1.0.0.md`
