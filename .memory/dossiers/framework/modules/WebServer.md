# framework/modules/WebServer

## Invariants & contracts

### [docseed-6f054423] **SDK config chain, `#353` socket budgets, `-I include`, & Gate 3 `PROJECT_VER`.** `[env:echenon_base]` passes `-I include` so `framework/modules/WebServer/WebServer.cpp` resolves `#if __has_include("portal_assets/...")` against Echenon's `portalBuilder.py` outputs (`#346`). The project-root `sdkconfig.defaults` holds project-level defaults including `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, P...
`invariant · kind: semantic · anchors: framework/modules/WebServer/WebServer.cpp, sdkconfig.defaults · source_doc: SPEC.md · evidence: doc:SPEC.md`
