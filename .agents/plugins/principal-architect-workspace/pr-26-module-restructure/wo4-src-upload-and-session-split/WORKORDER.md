---
schema_version: 1
wo_id: WO-26.4
pr_id: PR-26
title: Split SessionOverlay, deduplicate uploader adapters, and organize Session/Upload/Telemetry
complexity: architect
depends_on:
- WO-26.3
status: COMPLETED
allowed_files:
- src/Session/**
- src/Upload/**
- src/Telemetry/**
- src/main.cpp
- src/echenon/EchenonModule.h
- src/echenon/EchenonModule.cpp
- src/echenon/SessionManager.h
- src/echenon/SessionManager.cpp
- src/echenon/RidePersistence.h
- src/echenon/RidePersistence.cpp
- src/echenon/SessionOverlay.h
- src/echenon/SessionOverlay.cpp
- src/echenon/UploadQueue.h
- src/echenon/UploadQueue.cpp
- src/echenon/StravaUploader.h
- src/echenon/StravaUploader.cpp
- src/echenon/IntervalsIcuUploader.h
- src/echenon/IntervalsIcuUploader.cpp
- src/echenon/WahooUploader.h
- src/echenon/WahooUploader.cpp
- src/echenon/LiveFeed.h
- src/echenon/LiveFeed.cpp
- src/Diagnostics/DiagnosticsRoutes.cpp
- test/test_native/test_session_manager.cpp
- test/test_native/test_intervals_uploader.cpp
- test/test_native/test_wahoo_uploader.cpp
- test/test_native/test_strava_uploader.cpp
- test/test_native/test_upload_queue.cpp
- test/test_native/test_ride_persistence.cpp
- test/test_native/test_diagnostics_routes.cpp
- test/test_native/test_ota_deferral_and_mcp.cpp
- test/test_native/test_release_readiness.cpp
- test/test_native/test_tcx_generator.cpp
forbidden_files:
- src/idf_component.yml
- framework/**
- hardware/**
- web/**
- tools/**
- docs/**
- platformio.ini
- CMakeLists.txt
- lib/**
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 72eb62e0d7e12840030e1bcb6adadd185e27d6b63f9b01e967e5d5ddbc1de324
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_88048399f8e3
  commit_sha: 62b29cc2788d3d815c6e1c666b5b4dfdc3b28d2a
  files_modified:
  - src/Diagnostics/DiagnosticsRoutes.cpp
  - src/Session/RidePersistence.cpp
  - src/Session/RidePersistence.hpp
  - src/Session/SessionManager.cpp
  - src/Session/SessionManager.hpp
  - src/Session/SessionRoutes.cpp
  - src/Session/SessionRoutes.hpp
  - src/Telemetry/LiveFeed.cpp
  - src/Telemetry/LiveFeed.hpp
  - src/Upload/EspUploaderHttpClient.cpp
  - src/Upload/EspUploaderHttpClient.hpp
  - src/Upload/IntervalsIcuUploader.cpp
  - src/Upload/IntervalsIcuUploader.hpp
  - src/Upload/KeyManagerSecretStore.cpp
  - src/Upload/KeyManagerSecretStore.hpp
  - src/Upload/StravaUploader.cpp
  - src/Upload/StravaUploader.hpp
  - src/Upload/UploadQueue.cpp
  - src/Upload/UploadQueue.hpp
  - src/Upload/UploadRoutes.cpp
  - src/Upload/UploadRoutes.hpp
  - src/Upload/WahooUploader.cpp
  - src/Upload/WahooUploader.hpp
  - src/echenon/EchenonModule.cpp
  - src/echenon/EchenonModule.h
  - src/echenon/IntervalsIcuUploader.cpp
  - src/echenon/IntervalsIcuUploader.h
  - src/echenon/LiveFeed.cpp
  - src/echenon/LiveFeed.h
  - src/echenon/RidePersistence.cpp
  - src/echenon/RidePersistence.h
  - src/echenon/SessionManager.cpp
  - src/echenon/SessionManager.h
  - src/echenon/SessionOverlay.cpp
  - src/echenon/SessionOverlay.h
  - src/echenon/StravaUploader.cpp
  - src/echenon/StravaUploader.h
  - src/echenon/UploadQueue.cpp
  - src/echenon/UploadQueue.h
  - src/echenon/WahooUploader.cpp
  - src/echenon/WahooUploader.h
  - src/main.cpp
  - test/test_native/test_diagnostics_routes.cpp
  - test/test_native/test_intervals_uploader.cpp
  - test/test_native/test_ota_deferral_and_mcp.cpp
  - test/test_native/test_release_readiness.cpp
  - test/test_native/test_ride_persistence.cpp
  - test/test_native/test_session_manager.cpp
  - test/test_native/test_strava_uploader.cpp
  - test/test_native/test_tcx_generator.cpp
  - test/test_native/test_upload_queue.cpp
  - test/test_native/test_wahoo_uploader.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.768 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.4 — Split SessionOverlay into SessionRoutes/UploadRoutes/LiveFeed, deduplicate uploader adapters, and organize src/Session, src/Upload, src/Telemetry

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.4` for `PR-26`.

Move Session, Upload, and Telemetry files into `src/Session/`, `src/Upload/`, and `src/Telemetry/` with `.hpp` headers; extract the shared `KeyManagerSecretStore` and `EspUploaderHttpClient` adapters (eliminating 3x duplication across Strava, Intervals.icu, and Wahoo); decompose `SessionOverlay` into `SessionRoutes` (`src/Session/`), `UploadRoutes` (`src/Upload/`), and `LiveFeed::formatLiveFeedJson()` (`src/Telemetry/`); delete `src/echenon/SessionOverlay.h/.cpp` (eliminating `#include "echenon/IntervalsIcuUploader.cpp"` and `WahooUploader.cpp` unity-build hacks!); wire `SessionRoutes` and `UploadRoutes` in `src/main.cpp`; and update `test_release_readiness.cpp` and affected native tests.

**Every test in `env:native` must compile, link, and pass (`>= 280` passing) at the end of this Work Order.**

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `src/Session/**`, `src/Upload/**`, `src/Telemetry/**`, `src/main.cpp`, the listed files in `src/echenon/` and `src/Diagnostics/DiagnosticsRoutes.cpp`, and the 9 listed test files in `test/test_native/`.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`.
- **Non-goals:** Do NOT decompose `EchenonModule` or move `Sensors/`/`Calibration/` yet (that is `WO-26.5`). Do NOT alter REST URL paths, HTTP status codes, JSON payload schemas, OAuth CSRF nonce logic, `HEX_DIGITS` (from `PR-25`), or Redactor registration behavior. Do NOT reintroduce `__has_include("include/portal_assets/...")` or legacy `.h` portal asset shims.
- **Keep TLS cert verification strict:** `EspUploaderHttpClient` MUST use `FrameworkSecureClient::useDefaultCertBundle()` — zero `setInsecure()`.
- **No sibling concrete uploader includes:** `IntervalsIcuUploader.hpp` and `WahooUploader.hpp` must never include `StravaUploader.hpp`.

## 3. Line-Item Instructions

1. **Create shared uploader adapters in `src/Upload/` (4 new files, `#if defined(ESP_PLATFORM)` guarded implementation):**
   - `src/Upload/KeyManagerSecretStore.hpp/.cpp`:
     - Inherits `echenon::ISecretStore` (`UploadCore/UploadTransport.hpp`).
     - Constructor accepts `const char* prefix` (e.g. `"strava."`, `"intervals."`, `"wahoo."`) and optional `KeyManager* keyManager = nullptr`.
     - Provides `setKeyManager(KeyManager*)`, `getKeyManager()`, `putSecret()`, `getSecret()`, `deleteSecret()` using `qualifyKey()` with `_prefix`.
   - `src/Upload/EspUploaderHttpClient.hpp/.cpp`:
     - Inherits `echenon::IHttpClient` (`UploadCore/UploadTransport.hpp`).
     - Wraps `FrameworkSecureClient` + `HTTPClient` in a single shared helper.
     - Implements `setTransportContext(void*)`, `postForm()`, `postMultipart()` (calling `echenon::assembleMultipartBody(req)` from `UploadCore/UploadTransport.hpp` — NEVER including concrete uploader headers!), `getJson()`, and `postBinaryWithBasicAuth(...)` (for Intervals.icu).
   - **Per-uploader instance ownership (no shared `_sharedClient` state!):** Each uploader (`StravaUploader`, `IntervalsIcuUploader`, `WahooUploader`) must own its **own** `KeyManagerSecretStore("<prefix>.")` and its **own** `EspUploaderHttpClient` instance (never one single global `EspUploaderHttpClient` shared across uploaders).
   - Ensure both `.cpp` files compile cleanly as empty translation units on `env:native` (`!defined(ESP_PLATFORM)`).

2. **Move Upload domain files to `src/Upload/` (8 files, `.h` -> `.hpp`):**
   - `UploadQueue.h/.cpp` -> `src/Upload/UploadQueue.hpp/.cpp`
   - `StravaUploader.h/.cpp` -> `src/Upload/StravaUploader.hpp/.cpp`
   - `IntervalsIcuUploader.h/.cpp` -> `src/Upload/IntervalsIcuUploader.hpp/.cpp`
   - `WahooUploader.h/.cpp` -> `src/Upload/WahooUploader.hpp/.cpp`
   - Replace the 3 duplicated anonymous-namespace `KeyManagerSecretStore` and `Esp*HttpClient` classes inside `StravaUploader.cpp`, `IntervalsIcuUploader.cpp`, and `WahooUploader.cpp` with per-uploader instances of `KeyManagerSecretStore("strava.")` / `("intervals.")` / `("wahoo.")` and `EspUploaderHttpClient`.
   - In `src/Upload/IntervalsIcuUploader.cpp` (under `#if defined(ESP_PLATFORM)`), `#include "Upload/EspUploaderHttpClient.hpp"` and replace `static_cast<EspIntervalsHttpClient*>(_httpClient)->postBinaryWithBasicAuth(...)` (`L457`) with `static_cast<EspUploaderHttpClient*>(_httpClient)->postBinaryWithBasicAuth(...)`.
   - Update all internal `#include` paths to `"Upload/..."`, `"UploadCore/..."`, `"RideExport/..."`.

3. **Move Session domain files to `src/Session/` (4 files, `.h` -> `.hpp`):**
   - `SessionManager.h/.cpp` -> `src/Session/SessionManager.hpp/.cpp`
   - `RidePersistence.h/.cpp` -> `src/Session/RidePersistence.hpp/.cpp`
   - Update all internal `#include` paths to `"Session/..."`, `"RideExport/..."`, `"PowerModel/..."`, `"BleCodecs/..."`.
   - Update `src/Diagnostics/DiagnosticsRoutes.cpp` `#include` from `"echenon/RidePersistence.h"` to `"Session/RidePersistence.hpp"`.

4. **Move `LiveFeed` to `src/Telemetry/LiveFeed.hpp/.cpp`:**
   - Move `src/echenon/LiveFeed.h/.cpp` -> `src/Telemetry/LiveFeed.hpp/.cpp` (keep `#undef HEX` absent!).
   - Move `formatLiveFeedJson(...)` verbatim from `SessionOverlay.cpp` into `echenon::LiveFeed::formatLiveFeedJson(...)`, declared and implemented **outside `#ifndef UNIT_TEST`** so native tests can call it directly.
   - Restructure `#ifndef UNIT_TEST` guards (previously wrapping the ENTIRE `LiveFeed.h`/`LiveFeed.cpp`!):
     - Include `"interfaces/IWebContributor.hpp"` and inherit `public IWebContributor` **outside** `#ifndef UNIT_TEST` (`getApiPrefix() = nullptr`).
     - Keep `PsychicWebSocketHandler*` / `WebServerManager*` members and `tick()` / `setHandler()` / `setWebServerManager()` / `seedBroadcastTime()` / `touchClientsLru()` guarded with `#ifndef UNIT_TEST` (or forward-declared).
     - Provide `#ifdef UNIT_TEST` no-op bodies for `registerRoutes(PsychicHttpServer&)` and `registerTabs(ITabRegistry&)` so `test_session_manager.cpp` compiles cleanly.
   - Move `static PsychicWebSocketHandler wsHandler;`, `_liveFeed.setHandler(&wsHandler);`, `/ws/echenon/live`, `/echenon-dashboard.js`, and `#include "include/portal_assets/echenon-dashboard_js.hpp"` (plus `<PsychicHttp.h>`, `<PsychicWebSocket.h>`, `"utils/serveGzipAsset.hpp"` under `#ifndef UNIT_TEST`) from `src/echenon/EchenonModule.cpp:17,397-413` into `src/Telemetry/LiveFeed.cpp`.
   - In `EchenonModule.cpp`, call `_liveFeed.registerRoutes(server)` instead of duplicating `/ws/echenon/live` and `/echenon-dashboard.js`. **Do NOT call `app.registerModule(&echenonModule.liveFeed())` in `WO-26.4`** (prevents double-registration before `WO-26.5` removes `EchenonModule`).

5. **Split `SessionOverlay` into `SessionRoutes` and `UploadRoutes` (4 new files):**
   - `src/Session/SessionRoutes.hpp/.cpp` (`public IWebContributor`, default `getApiPrefix() == nullptr`, `getMaxPostBody() == 4096u`, `getUploadPath() == nullptr`, `getMaxUploadSize() == 0u`):
     - Local `struct HttpResponse` (5 fields: `status_code`, `content_type`, `content_disposition`, `content_encoding`, `body`) — avoids colliding with `UploadCore`'s 3-field `echenon::HttpResponse`.
     - Provide default constructor plus convenience constructor `explicit SessionRoutes(SessionManager* sessionManager, RideStore* rideStore = nullptr, UploadQueue* uploadQueue = nullptr, AuthManager* authManager = nullptr, ConfigManager* configManager = nullptr);` (matching `test_session_manager.cpp:717,824`).
     - Owns DI setters: `setSessionManager`, `setRideStore`, `setUploadQueue`, `setAuthManager`, `setConfigManager`.
     - Owns handlers: `handleGetStatus`, `handleStart`, `handlePause`, `handleResume`, `handleEnd`, `handleDiscard`, `handleConfig`, `handleGetHistory`, `handleDownload`, `handleUpload` (both overloads).
     - Registers routes (`#ifndef UNIT_TEST`): unconditional `#include` of `utils/serveGzipAsset.hpp`, `include/portal_assets/session_js.hpp`, `include/portal_assets/ride_html.hpp`, `include/portal_assets/ride_js.hpp`, `include/portal_assets/manifest_json.hpp`, and `include/portal_assets/stored_rides_js.hpp`; serves `/session.js`, `/ride`, `/ride.js`, `/manifest.json`, `/stored_rides.js`, and all `/api/session/*` endpoints (`/status`, `/start`, `/pause`, `/resume`, `/end`, `/stop`, `/discard`, `/config`, `/history`, `/download`, `/upload`).
   - `src/Upload/UploadRoutes.hpp/.cpp` (`public IWebContributor`, default `getApiPrefix() == nullptr`, `getMaxPostBody() == 4096u`, `getUploadPath() == nullptr`, `getMaxUploadSize() == 0u`):
     - Local `struct HttpResponse` (same 5 fields).
     - Provide default constructor plus convenience constructor `explicit UploadRoutes(UploadQueue* uploadQueue = nullptr, StravaUploader* stravaUploader = nullptr, IntervalsIcuUploader* intervalsUploader = nullptr, WahooUploader* wahooUploader = nullptr, AuthManager* authManager = nullptr, ConfigManager* configManager = nullptr);`.
     - Owns DI setters: `setUploadQueue`, `setStravaUploader`, `setIntervalsUploader`, `setWahooUploader`, `setAuthManager`, `setConfigManager`.
     - Owns handlers: `handleGetStravaStatus`, `handleSaveStravaCredentials`, `handleGetStravaAuthUrl`, `handleStravaCallback`, `handleStravaDisconnect`, `handleGetUploadSinks`, `handleGetUploadStatus`, `handleGetIntervalsStatus`, `handleSaveIntervalsCredentials`, `handleTestIntervalsConnection`, `handleIntervalsDisconnect`, `handleGetWahooStatus`, `handleSaveWahooCredentials`, `handleGetWahooAuthUrl`, `handleWahooCallback`, `handleWahooDisconnect`.
     - Registers routes (`#ifndef UNIT_TEST`): unconditional `#include` of `upload_settings_js.hpp`, `intervals_settings_js.hpp`, `wahoo_settings_js.hpp` (NO `__has_include`, NO `.h` shims!), single `server.on("/upload_settings.js")`, single `server.on("/intervals_settings.js")`, single `server.on("/wahoo_settings.js")`, and all `/api/upload/*`, `/api/strava/*`, `/api/intervals/*`, `/api/wahoo/*` endpoints.
     - Preserve `checkAuth` enforcement on every route except `/api/strava/callback` and `/api/wahoo/callback` (which validate single-use CSRF state nonces).
   - **Delete** `src/echenon/SessionOverlay.h` and `src/echenon/SessionOverlay.cpp` (eliminating `#include "echenon/IntervalsIcuUploader.cpp"` and `#include "echenon/WahooUploader.cpp"`!).

6. **Update `src/main.cpp` and `src/echenon/EchenonModule.h/.cpp`:**
   - Replace `sessionOverlay` in `src/main.cpp` with `static echenon::SessionRoutes sessionRoutes;` and `static echenon::UploadRoutes uploadRoutes;`. Wire both and register both via `app.registerModule(...)`. (Keep `intervalsUploader` and `wahooUploader` on `echenonModule` for this WO; `WO-26.5` moves them to `src/main.cpp`.)
   - Update `#include` paths in `src/echenon/EchenonModule.h/.cpp` and `src/main.cpp`.

7. **Update native tests (preserving green `pio test -e native --verbose`):**
   - `test_session_manager.cpp`: update includes to `Session/SessionManager.hpp`, `Session/SessionRoutes.hpp`, `Upload/UploadRoutes.hpp`, `Telemetry/LiveFeed.hpp`, `Upload/StravaUploader.hpp`, `Upload/UploadQueue.hpp`; update `SessionOverlay` test calls to `SessionRoutes` / `UploadRoutes` / `LiveFeed::formatLiveFeedJson()`. For unity-includes until `WO-26.6`, replace `SessionOverlay.cpp` with `Session/SessionRoutes.cpp`, `Upload/UploadRoutes.cpp`, `Telemetry/LiveFeed.cpp`, `Upload/IntervalsIcuUploader.cpp`, `Upload/WahooUploader.cpp` (explicitly NOT inside production `.cpp` files!).
   - `test_release_readiness.cpp`:
     - Replace `#include "echenon/SessionOverlay.h"` with `"Session/SessionRoutes.hpp"` and `"Upload/UploadRoutes.hpp"`.
     - Update `HeaderContractsAndSessionOverlayDefaultsHold` to verify `IWebContributor` defaults on **both** `echenon::SessionRoutes` and `echenon::UploadRoutes`.
     - Update portal asset checks to assert `src/Session/SessionRoutes.cpp` (`session_js.hpp`, no `__has_include` or `.h` shims) and `src/Upload/UploadRoutes.cpp` (`upload_settings_js.hpp`, `intervals_settings_js.hpp`, `wahoo_settings_js.hpp`, single `/intervals_settings.js` and `/wahoo_settings.js` route registrations, no `__has_include` or `.h` shims).
     - Update `LiveFeed.h` `#undef HEX` assertion path to `src/Telemetry/LiveFeed.hpp`.
   - Update `#include` paths in `test_intervals_uploader.cpp`, `test_wahoo_uploader.cpp`, `test_strava_uploader.cpp`, `test_upload_queue.cpp`, `test_ride_persistence.cpp`, `test_diagnostics_routes.cpp`, `test_ota_deferral_and_mcp.cpp`, and `test_tcx_generator.cpp` (`L15`: `"echenon/SessionManager.h"` -> `"Session/SessionManager.hpp"`) (keeping `.cpp` includes temporarily until `WO-26.6`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Confirm `git grep -n "SessionOverlay" src/ test/` returns empty.
3. Confirm `git grep -n '\.cpp"' src/` returns empty.
4. Confirm `git grep -n "StravaUploader" src/Upload/IntervalsIcuUploader.* src/Upload/WahooUploader.*` returns empty.
5. Confirm `git status` touches only `allowed_files`.
6. Record receipt via `pa wo verify WO-26.4` and complete Part II of this `WORKORDER.md`.
7. Commit changes on the Work Order branch.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Commit SHA (verified code commit):** `5bf023f6fc0db0c9ea80f23bcde48302ea0be613`
- **Receipt ID:** `rcpt_88048399f8e3`
- **Tree Hash:** `88048399f8e378b739e28240a89623e65050fcbd6b75490dc02419a6bcd53fe8`
- **Verification:** `pio test -e native --verbose` — `281 test cases: 281 succeeded in 00:00:00.768` (0 failed, 0 errors; prior direct run `00:00:03.809`).
- **Scope / Escalation:** Resolved `esc_4da13b15f1fe` (`test/test_native/test_tcx_generator.cpp` added in `62b29cc2788d3d815c6e1c666b5b4dfdc3b28d2a`).
- **Summary:**
  - Added shared `#if defined(ESP_PLATFORM)` uploader adapters `src/Upload/KeyManagerSecretStore.hpp/.cpp` and `src/Upload/EspUploaderHttpClient.hpp/.cpp` (`echenon::assembleMultipartBody(req)`, `FrameworkSecureClient::useDefaultCertBundle()`, zero `setInsecure()`, `postBinaryWithBasicAuth(...)`).
  - Moved `UploadQueue`, `StravaUploader`, `IntervalsIcuUploader`, and `WahooUploader` to `src/Upload/*.hpp/.cpp`; replaced duplicated anonymous-namespace adapters and `s_esp*` globals with per-uploader `_keyManagerSecretStore("<prefix>.")` and `_espHttpClient` members; cast `IntervalsIcuUploader` to `EspUploaderHttpClient*`; preserved `HEX_DIGITS`.
  - Moved `SessionManager` and `RidePersistence` to `src/Session/*.hpp/.cpp`.
  - Moved `LiveFeed` to `src/Telemetry/LiveFeed.hpp/.cpp` inheriting `IWebContributor` with `formatLiveFeedJson()` outside `#ifndef UNIT_TEST`, `#ifdef UNIT_TEST` no-op `registerRoutes`/`registerTabs`, and moved `static PsychicWebSocketHandler wsHandler;`, `/ws/echenon/live`, `/echenon-dashboard.js`, and `echenon-dashboard_js.hpp` out of `EchenonModule.cpp` (without calling `app.registerModule(&echenonModule.liveFeed())`).
  - Split `SessionOverlay` into `src/Session/SessionRoutes.hpp/.cpp` and `src/Upload/UploadRoutes.hpp/.cpp` (local 5-field `HttpResponse`, unconditional portal asset `.hpp` includes, single `/intervals_settings.js` & `/wahoo_settings.js`, `checkAuth` preserved except CSRF-validated callbacks) and deleted `src/echenon/SessionOverlay.h/.cpp`.
  - Updated `src/Diagnostics/DiagnosticsRoutes.cpp`, `src/echenon/EchenonModule.h/.cpp`, `src/main.cpp`, and all 10 native test files (including `test_release_readiness.cpp` and `test_tcx_generator.cpp:15`).
- **Invariants:**
  - `git grep -n "SessionOverlay" src/ test/` -> empty
  - `git grep -n '\.cpp"' src/` -> empty
  - `git grep -n "StravaUploader" src/Upload/IntervalsIcuUploader.* src/Upload/WahooUploader.*` -> empty
  - `s_esp` globals / `setInsecure()` calls / `__has_include("include/portal_assets/` / legacy `.h"` portal shims / `#undef HEX` -> all empty
  - `git ls-files | sort -f | uniq -di | wc -l` -> `0`
