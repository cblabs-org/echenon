---
schema_version: 1
pr_id: PR-26
github_pr: 9
audit_round: 1
head_sha: 269e665b19567ff879dc2e1947eaa0f66ffec721
auditor_harness: antigravity
verdict: APPROVED
findings:
- id: NON-BLOCKING-1
  axis: invariants
  file_path: src/Upload/UploadRoutes.cpp
  line_range: L673, L781
  summary: Pre-existing ArduinoJson v7 deprecation warnings (`errDoc.containsKey("error")`)
    carried verbatim from `src/echenon/SessionOverlay.cpp` emit compiler warnings
    on all 3 ESP32-S3 targets (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`).
  remediation: Replace `errDoc.containsKey("error")` with `errDoc["error"].is<const
    char*>()` during PR-27 coding-discipline cleanup.
- id: NON-BLOCKING-2
  axis: edge_cases
  file_path: src/Upload/IntervalsIcuUploader.cpp
  line_range: L330-L332
  summary: Under `#if defined(ESP_PLATFORM)`, `postUpload()` retains the pre-existing
    unchecked `static_cast<EspUploaderHttpClient*>(_httpClient)` (previously `EspIntervalsHttpClient*`).
    Safe in production because `_httpClient` defaults to the per-instance `&_espHttpClient`,
    but would be undefined behavior if a caller on ESP32 injected an alternate `IHttpClient*`
    via `setHttpClient()`.
  remediation: In PR-27 or a future cleanup, verify `_httpClient == &_espHttpClient`
    before downcasting or move `postBinaryWithBasicAuth()` to a transport capability
    interface.
- id: NON-BLOCKING-3
  axis: invariants
  file_path: src/Sensors/BikeSensorModule.cpp
  line_range: L205-L228
  summary: In the `#else` (`!WITH_SESSION`) branch of `BikeSensorModule::tick()`,
    `liveFeed->tick(...)` passes literal `false` for `calibrated` instead of `posDone`.
    This matches the pre-existing `src/echenon/EchenonModule.cpp` behavior verbatim
    (zero regression).
  remediation: Consider passing `posDone` in the `!WITH_SESSION` branch in a follow-up
    behavioral PR if calibration status should be surfaced when sessions are compiled
    out.
- id: NON-BLOCKING-4
  axis: scope_hygiene
  file_path: src/Session/RidePersistence.cpp
  line_range: L20
  summary: 'Minor carried-over hygiene notes: `src/Session/RidePersistence.cpp:20`
    retains `#if __has_include(<esp_log.h>)` (not a portal asset include), and `lib/UploadCore/UploadTransport.hpp:25`
    retains a doc-comment mentioning `StravaUploader` (zero `#include` dependency
    on any concrete uploader).'
  remediation: Optional cleanup in PR-27 (`#if defined(ESP_PLATFORM)` in `RidePersistence.cpp`
    and generic phrasing in `UploadTransport.hpp`).
---

<!-- pa:audit pr_id=PR-26 round=1 head_sha=269e665b19567ff879dc2e1947eaa0f66ffec721 verdict=APPROVED blocking=0 major=0 minor=4 -->

**Audit Verdict:** APPROVED (0 blocking, 4 non-blocking)

# Cold-Firewall Audit — PR-26 `pr-26-module-restructure` — Round 1

**Branch:** `feat/pr-26-module-restructure` → `feat/pr-25-clean-clone-and-p0-fixes` (`20009ed`)
**HEAD:** `269e665b19567ff879dc2e1947eaa0f66ffec721`
**GitHub PR:** `#9` (`https://github.com/cblabs-org/echenon/pull/9`)
**Native Test Suite:** `281 / 281` passed across 33 suites (`WO-26.7` receipt `rcpt_268556533e78`, `test_build_src = yes`)
**ESP32-S3 Builds (logs verified on disk):**
- `ex3-waveshare-nano`: `SUCCESS` (RAM `68,012 B` / `20.8%`, Flash `1,936,923 B` / `30.8%`) — `build-2026-12-20T14-12-13-201Z-38ae2423.log`
- `ex3-waveshare-nano-diag`: `SUCCESS` (RAM `68,300 B` / `20.8%`, Flash `1,952,555 B` / `31.0%`) — `build-2026-12-20T14-16-26-937Z-9c508c95.log`
- `ex3-waveshare-nano-rig`: `SUCCESS` (RAM `68,068 B` / `20.8%`, Flash `1,938,863 B` / `30.8%`) — `build-2026-12-20T14-19-56-792Z-5a8e265d.log`


## Verdict: APPROVED

Independent diff, contract, and invariant verification confirms PR-26 achieves the complete filesystem reorganization, pure `lib/` extraction, god-module decomposition (`EchenonModule` and `SessionOverlay`), `Rob<>` removal, lazy-init elimination, uploader adapter deduplication, `namespace echenon` unification, `.hpp` header migration, and native `test_build_src = yes` unity-build elimination with **zero behavioral regressions** and **zero blocking findings**.


## Verified Contract & Invariant Matrix

| Check | Result | Evidence |
|-------|--------|----------|
| Pure `lib/` dependencies (`PowerModel`, `SignalMath`, `BleCodecs`, `RideExport`, `UploadCore`) | PASS | Zero ESP-IDF/Arduino/PsychicHttp on host; `RideStore.cpp` and `TCXGenerator.cpp` guard `<esp_heap_caps.h>`, `<LittleFS.h>`, `<esp_log.h>` under `#if defined(ESP_PLATFORM)` with `std::malloc`/`std::free` fallback |
| `Rob<>` removal & `SignalLogger` encapsulation | PASS | `git grep -n "Rob<" -- ':!docs/' ':!.agents/' ':!framework/'` empty; `friend struct SignalLogger_*` removed; 6 `const`/`constexpr` getters added; `SignalLogger` in `namespace echenon` |
| 6 lazy `tick()` inits moved to `begin()`/`setup()` | PASS | `git grep -n "static bool s_" src/` empty; all 6 (`diagnosticsModule.begin()`, `bikeSensorModule.begin()`, `calibrationModule.begin()`, `liveFeed.seedBroadcastTime(250)`, `signalLogger.setEventBus` + `begin()`, `calibrationRig.begin(...)`) run in `setup()` under `if (!app.isOtaMaintenanceBoot())`; `CalibrationModule::begin()` calls `syncPhysicsCalibration()` immediately after `BikeSensorModule::begin()`'s `_powerEngine.loadDefault()` |
| Dead `DiagnosticsModule::tick()` removed | PASS | `ITickable` inheritance and no-op `tick()` dropped; `updateEpoch()` / `getCurrentEpoch()` wired cleanly in `main.cpp` and `BikeSensorModule` |
| REST API paths, HTTP status codes & JSON strings | PASS | 53/53 `server.on(...)` routes preserved verbatim across `SessionRoutes`, `UploadRoutes`, `LiveFeed`, and `CalibrationModule`; 0 duplicate routes; 54/54 HTTP status assignments match (`200`:1, `400`:14, `403`:2, `404`:5, `409`:7, `500`:21, `502`:2, `503`:2); 0 missing string literals from old `SessionOverlay.cpp` |
| Portal assets & PR-25 invariants | PASS | Identical portal asset `.hpp` includes (zero `__has_include("include/portal_assets/` and zero `.h` shims); single `/intervals_settings.js` & `/wahoo_settings.js`; zero `<ESPmDNS.h>` / `MDNS.begin(`; zero `#undef HEX`; `HEX_DIGITS` preserved in `StravaUploader.cpp` and `WahooUploader.cpp`; `src/idf_component.yml` untouched vs `20009ed` |
| Auth guards & OAuth CSRF | PASS | Every API route in `SessionRoutes` and `UploadRoutes` enforces `checkAuth` (52 call sites + 2 lambda defs = 54 occurrences vs 52 + 1 = 53 previously) except `/api/strava/callback` and `/api/wahoo/callback` (CSRF state validated inside handlers); `/api/echenon/live` and all 12 `CalibrationModule` API routes retain `checkPortalAuth` |
| Uploader ownership, TLS & decoupling | PASS | `stravaUploader`, `intervalsUploader`, and `wahooUploader` owned symmetrically at file scope in `src/main.cpp`; each owns its own `KeyManagerSecretStore("<prefix>.")` and per-instance `EspUploaderHttpClient` (non-static `_sharedClient`); `FrameworkSecureClient::useDefaultCertBundle()` used everywhere, zero `setInsecure()` calls; zero sibling concrete uploader includes; `WO-26.7` cleanly replaced `class WiFiClient;` forward declaration with `#if defined(ESP_PLATFORM) #include <WiFiClient.h> #endif` |
| NVS namespaces, `LiveFeed` prefix & MCP tools | PASS | `CalibrationModule` returns `"echenon"` / schema `1`, preserves all keys (`runaway_timeout_s`, `cal_level_table`, `cal_recal_points`, `save_rides_to_flash`, `diag_ride_cap_kb`, `ftms_power_smooth_s`, `_signalLogger` delegation), `getApiPrefix() == "/api/echenon"`, `getMaxPostBody() == 8192`; `LiveFeed` inherits default `getApiPrefix() == nullptr` (no collision); all 7 MCP tools preserved; upload/session NVS namespaces unchanged (`echenon_strava`, `echenon_intervals`, `echenon_wahoo`, `echenon_upload`, `echenon_session`, all v1) |
| BLE UUIDs & `namespace echenon` | PASS | Zero BLE UUID diffs across `FTMSServer`, `HRMClient`, `HRMRepeater`, `HRSynthetic`; `HRMClient`/`HRMRepeater` wrapped cleanly in `namespace echenon` with global forward declarations kept outside; `LiveFeed` & `SignalLogger` unified into `namespace echenon`; 0 `.h` files under `src/` or `lib/` |
| OTA deferral safety | PASS | `SessionManager::shouldDeferOta(bool, float, size_t)` preserves exact `std::isfinite(cadenceRpm) && cadenceRpm > 0.0f` guard; `isRideActiveForOta()` delegates cleanly in `src/main.cpp` |
| `src/CMakeLists.txt` & `src/echenon/` cleanup | PASS | `FILE(GLOB_RECURSE app_sources ${CMAKE_SOURCE_DIR}/src/*.cpp)`; `src/echenon/` deleted; 0 stale `SessionOverlay`/`EchenonModule` refs in `src/`, `lib/`, `test/`; only negative regression string remains for `src/echenon/LiveFeed.h` in `test_release_readiness.cpp:317` |
| Native unity-build removal & `test_release_readiness.cpp` | PASS | `platformio.ini` `[env:native]` sets `test_build_src = yes` and `build_src_filter = +<*> -<main.cpp>`; 0 Echenon `.cpp` includes remain in `test/test_native/`; only the 4 allowed `framework/` `.cpp` includes retained; zero weakened assertions |
| Case-collision & `allowed_modules` / Non-Goals | PASS | `git ls-files | sort -f | uniq -di | wc -l` == `0`; zero files touched outside `lib/`, `src/`, `test/test_native/`, `platformio.ini`, `.agents/`; `framework/**` and `hardware/**` untouched |


## Five-Axis Scorecard

| Axis | Status | Notes |
|------|--------|-------|
| `spec_alignment` | PASS | Every deliverable in locked Charter Part I and `WO-26.1`–`WO-26.7` is implemented verbatim with REST/WS/NVS/MCP/BLE/OTA contracts preserved |
| `invariants` | PASS | Pure `lib/`, zero `Rob<>`, zero lazy `static bool s_` in `src/`, `.hpp` headers, `namespace echenon`, symmetric uploader ownership with `useDefaultCertBundle()`, `LiveFeed` `getApiPrefix() == nullptr`, `src/idf_component.yml` intact (`NON-BLOCKING-1`, `NON-BLOCKING-3` noted for PR-27) |
| `edge_cases` | PASS | `SignalLogger` null/count guards in `LiveFeed`, `EspUploaderHttpClient` `WiFiClient` Arduino-ESP32 3.x typedef fix (`WO-26.7`), `RideStore` host `malloc`/`free` fallback, `std::isfinite` OTA deferral check (`NON-BLOCKING-2` noted) |
| `test_quality` | PASS | `281/281` native tests pass with `test_build_src = yes`; all 16 remaining Echenon `.cpp` unity-build hacks removed; `test_release_readiness.cpp` updated cleanly with no weakened assertions; all 3 ESP32-S3 targets build cleanly |
| `scope_hygiene` | PASS | All modified files within `charter.allowed_modules`; `framework/**`, `hardware/**`, `tools/`, `docs/` untouched; case-collision count `0`; zero stale `src/echenon/` files (`NON-BLOCKING-4` minor carried-over items noted) |
