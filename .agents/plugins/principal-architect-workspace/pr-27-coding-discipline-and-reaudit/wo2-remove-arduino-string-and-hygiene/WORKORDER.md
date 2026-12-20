---
schema_version: 1
wo_id: WO-27.2
pr_id: PR-27
title: Eliminate all Arduino String usages, route facade includes via AppFoundation.h,
  fix bare new, and remove containsKey
complexity: standard
depends_on:
- WO-27.1
status: COMPLETED
allowed_files:
- src/Calibration/CalibrationModule.hpp
- src/Calibration/CalibrationModule.cpp
- src/Diagnostics/CalibrationRig.hpp
- src/Diagnostics/CalibrationRig.cpp
- src/Diagnostics/DiagnosticsRoutes.cpp
- src/Diagnostics/SignalLogger.cpp
- src/Telemetry/LiveFeed.hpp
- src/Telemetry/LiveFeed.cpp
- src/Upload/UploadRoutes.hpp
- src/Upload/UploadRoutes.cpp
- src/Session/SessionRoutes.hpp
- src/Session/SessionRoutes.cpp
- src/Ble/FTMSServer.hpp
- src/Ble/HRMClient.hpp
- src/Ble/HRSynthetic.hpp
- src/Sensors/BikeSensorModule.hpp
- src/Session/SessionManager.hpp
- src/Upload/IntervalsIcuUploader.hpp
- src/Upload/StravaUploader.hpp
- src/Upload/WahooUploader.hpp
- src/Upload/UploadQueue.hpp
- tools/ble-test/control-peripheral/src/main.cpp
forbidden_files:
- framework/
- hardware/
- web/
- src/idf_component.yml
- platformio.ini
- CMakeLists.txt
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: f501a18cdd1628798933d366deaf8345e70885f50498dea790cb91ff38754caa
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_bb0491b220eb
  commit_sha: 2d8c92902db935d8dd14e025ca2b33b157789028
  files_modified:
  - src/Ble/HRMClient.hpp
  - src/Ble/HRSynthetic.hpp
  - src/Calibration/CalibrationModule.cpp
  - src/Calibration/CalibrationModule.hpp
  - src/Diagnostics/CalibrationRig.cpp
  - src/Diagnostics/CalibrationRig.hpp
  - src/Diagnostics/DiagnosticsRoutes.cpp
  - src/Diagnostics/SignalLogger.cpp
  - src/Sensors/BikeSensorModule.hpp
  - src/Session/SessionManager.hpp
  - src/Session/SessionRoutes.cpp
  - src/Session/SessionRoutes.hpp
  - src/Telemetry/LiveFeed.cpp
  - src/Telemetry/LiveFeed.hpp
  - src/Upload/IntervalsIcuUploader.hpp
  - src/Upload/StravaUploader.hpp
  - src/Upload/UploadQueue.hpp
  - src/Upload/UploadRoutes.cpp
  - src/Upload/UploadRoutes.hpp
  - src/Upload/WahooUploader.hpp
  - tools/ble-test/control-peripheral/src/main.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.695 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.2 — Eliminate all Arduino String usages, route facade includes via AppFoundation.h, fix bare new, and remove containsKey

## 1. Role & Objective

1. Eliminate all **32 Arduino `String` usages** across authored `lib/` and `src/` files, replacing them with `std::string` on cold paths (HTTP/MCP/REST handlers, diagnostics, CLI commands) or fixed `char[]` + `snprintf` on hot/bounded paths.
2. Replace deprecated ArduinoJson v7 `errDoc.containsKey("error")` in `src/Upload/UploadRoutes.cpp:673,781` with `errDoc["error"].is<const char*>()` (PR-26 Round 1 Audit minor note 1).
3. Fix bare `new` in `tools/ble-test/control-peripheral/src/main.cpp:107` to `new (std::nothrow) ControlServerCallbacks()` with `#include <new>` and nullptr guard.
4. Route framework interface/type includes (`interfaces/ITickable.hpp`, `interfaces/IConfigurable.hpp`, `interfaces/IWebContributor.hpp`, `interfaces/ITabRegistry.hpp`, `interfaces/IMCPContributor.hpp`, `interfaces/IDataSource.hpp`, `interfaces/IPreconditionContributor.hpp`, `interfaces/IPreconditionRegistry.hpp`) through `#include "AppFoundation.h"` wherever exposed by the facade and compatible with `env:native`. Keep non-facade module includes (`BLEManager`, `EncoderModule`, `OTAUpdateManager`, `MCPServer`, `TimeManager`, `KeyManager`, `EventBus`, `AuthManager`, `ConfigManager`, `WebServer`, `Redactor`, `serveGzipAsset`, `FrameworkSecureClient`) untouched.

## 2. Strict Boundary Box & Constraints

- **ONLY modify files in `allowed_files`.**
- **Preserve all external API contracts** (check `CalibrationRig` callers in `CalibrationModule.cpp` and `src/main.cpp` — verify `src/main.cpp` does not break!).
- Note for ESP32-only `#ifdef` blocks (e.g. `WITH_CALIBRATION_RIG`, `PsychicHttp` lambdas, `MCPToolRegistry`): double-check every line carefully for syntax, includes (`<string>`, `<cstdio>`, `<cstring>`, `<new>`), and `const char*` conversions because `env:native` does not compile `#ifdef ESP_PLATFORM` / `#ifdef WITH_CALIBRATION_RIG` branches! (The Tier 2 PA will compile all 3 ESP32-S3 envs right after WO-27.3/27.4.)
- Note: `PsychicRequest::uri()`, `PsychicRequest::host()`, and `PsychicWebParameter::value()` return temporary Arduino `String` objects from the third-party `PsychicHttp` library — do NOT declare any local `String` variable, and **NEVER** bind `const char*` directly to `.c_str()` of a temporary (dangling pointer UB)! Always copy into `std::string` (e.g. `std::string hostStr = request->host().c_str();`, `std::string uri = request->uri().c_str();`) or a fixed `char buf[N]`.
- Note: `env:native` does NOT compile `#ifdef ESP_PLATFORM`, `#ifdef WITH_CALIBRATION_RIG`, `PsychicHttp` lambdas, or `tools/ble-test/control-peripheral/src/main.cpp`. Double-check every edited line and header include manually; the Tier 2 PA will compile all 3 ESP32-S3 envs (`ex3-waveshare-nano`, `-diag`, `-rig`) right after Wave 3.
- Do NOT run `pio run` or `git checkout`/`push`/`branch`.

## 3. Line-Item Instructions

1. **`src/Calibration/CalibrationModule.cpp`** (12 `String` code lines/tokens):
   - Replace all 9 `String out;` (ArduinoJson `serializeJson(doc, out)` -> `std::string out;` — ArduinoJson v7 supports `std::string` directly!) and adjust `out.c_str()` / `out` usages.
   - Replace `String statusLine = self->_calibrationRig->handleStatus();` (2 hits at lines ~801, 830) and `String cmd = String(params["command"] | "");` (line ~821) with `std::string`.
   - **Critical `#ifdef WITH_CALIBRATION_RIG` compile fixes:** lines ~802, 822, 823, 831 call Arduino `String`-only methods `.trim()` and `.isEmpty()`! Replace `.isEmpty()` with `.empty()` and add a small file-local `trimAscii(std::string&)` helper (using `std::isspace(static_cast<unsigned char>(c))`) instead of `.trim()`.

2. **`src/Diagnostics/CalibrationRig.hpp` & `.cpp`** (11 `String` hits across 31 total code lines / 32 token hits):
   - Change `String handleStatus();` -> `std::string handleStatus();` (uses `char buf[...]; snprintf(...); return std::string(buf);`).
   - Change `void handleCommand(const String& cmd);` -> `void handleCommand(const std::string& cmd);`.
   - **Critical `#ifdef WITH_CALIBRATION_RIG` compile fixes in `CalibrationRig.cpp`:**
     - Line ~175: `Serial.println(status);` -> `Serial.println(status.c_str());` (`Print::println` has NO `std::string` overload!).
     - Lines ~138-246: replace Arduino `String`-only methods (`trim`, `isEmpty`, `startsWith`, `indexOf`, `substring`, `toInt`, `equalsIgnoreCase`) with clean standard C++ helpers (`<string>`, `<cstring>`, `<cctype>`, `<cstdlib>`, `<cstdio>`): `strcasecmp`/`tolower` compare, `std::string::rfind(prefix, 0) == 0`, `find`, `substr`, `std::atoi`/`std::strtol`, and `empty()`.
     - Lines ~281-286 (`_serialBuffer`): switch `_serialBuffer` to fixed `char _serialBuffer[128]{};` + `size_t _serialBufLen = 0;` (zero heap allocation in `tick()`!), updating reset (`_serialBufLen = 0; _serialBuffer[0] = '\0';`), append (bounds-checked with null termination), and call to `handleCommand(std::string(_serialBuffer, _serialBufLen))`.
   - Replace `#include <Arduino.h>` in `CalibrationRig.hpp` with `#include <string>` (keep `<Arduino.h>` in `.cpp` for `millis()`/`Serial`/`pinMode`).

3. **`src/Diagnostics/DiagnosticsRoutes.cpp`** (2 `String` hits at ~288, 378):
   - Replace `String uri = request->uri();` with `std::string uri = request->uri().c_str();` (or `const auto&`? No, safe copy into `std::string` to avoid dangling pointer to temporary!).

4. **`src/Diagnostics/SignalLogger.cpp`** (1 `String` hit at ~378):
   - Replace `String res;` with `std::string res;` (ArduinoJson v7 serializes directly to `std::string`).

5. **`src/Telemetry/LiveFeed.cpp`** (1 `String` hit at ~198):
   - Replace `String res;` with `std::string res;`.

6. **`src/Upload/UploadRoutes.cpp`** (2 `String` hits at ~654, 762 + 2 `containsKey` hits at ~673, 781):
   - Replace `String host = request->host(); std::string hostStr = host.length() > 0 ? host.c_str() : "echenon.local";` with `std::string hostStr = request->host().c_str(); if (hostStr.empty()) hostStr = "echenon.local";` (both lines 654 and 762).
   - Replace `errDoc.containsKey("error")` at lines 673 and 781 with `errDoc["error"].is<const char*>()`.

7. **`src/Session/SessionRoutes.cpp`** (2 `String` hits at ~701, 705):
   - Replace `String fmtVal = request->getParam("format")->value();` and `String gzVal = request->getParam("gz")->value();` with `std::string` copies via `.c_str()`.

8. **`tools/ble-test/control-peripheral/src/main.cpp:107`**:
   - Add `#include <new>`.
   - Replace `s_server->setCallbacks(new ControlServerCallbacks());` with:
     ```cpp
     auto* callbacks = new (std::nothrow) ControlServerCallbacks();
     if (callbacks) {
         s_server->setCallbacks(callbacks);
     } else {
         ESP_LOGE(TAG, "Failed to allocate ControlServerCallbacks");
     }
     ```

9. **Framework Facade Include Hygiene**:
   - In the authored `.hpp` headers (`FTMSServer.hpp`, `HRMClient.hpp`, `HRSynthetic.hpp`, `BikeSensorModule.hpp`, `CalibrationModule.hpp`, `LiveFeed.hpp`, `SessionManager.hpp`, `SessionRoutes.hpp`, `IntervalsIcuUploader.hpp`, `StravaUploader.hpp`, `WahooUploader.hpp`, `UploadQueue.hpp`, `UploadRoutes.hpp`) **and** the 4 `.cpp` files that directly include `interfaces/ITabRegistry.hpp` (`src/Calibration/CalibrationModule.cpp:15`, `src/Telemetry/LiveFeed.cpp:9`, `src/Upload/UploadRoutes.cpp:9`, `src/Session/SessionRoutes.cpp:9`):
     - Replace direct `#include "interfaces/..."` lines with `#include "AppFoundation.h"`.
     - **Important `ESP_PLATFORM` warning:** `framework/include/AppFoundation.h:81-84` pulls `Application.hpp` and `TimeManager.hpp` (plus `<Arduino.h>`, `<time.h>`, and full framework headers) ONLY when `ESP_PLATFORM` is defined — `env:native` skips those lines! Keep an eye out for macro collisions (e.g. `min`/`max`) or circular includes; the Tier 2 PA will verify all 3 ESP32-S3 envs immediately after Wave 3.
     - Note: if any header fails on `env:native`, keep that specific minimal include and document the exact compiler error in the Completion Report.
     - Keep non-facade includes (`BLEManager`, `EventBus`, `KeyManager`, `Redactor`, `src/Upload/EspUploaderHttpClient.cpp:16` `types/FrameworkSecureClient.hpp`, etc.) untouched.

10. **Sanity greps**:
    - `grep -rnE '\bString\b' lib/ src/ --include='*.hpp' --include='*.h' --include='*.cpp' --include='*.c' | grep -vE '^\S+:\s*//'` -> **0 code usages**.
    - `grep -rnE '\bnew\s+[A-Za-z_]' lib/ src/ tools/ --include='*.hpp' --include='*.h' --include='*.cpp' --include='*.c' | grep -v 'nothrow' | grep -vE ':\s*(//|///|\*)'` -> **0 hits**.
    - `grep -rn 'containsKey' src/ lib/` -> **0 hits**.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` — verify ALL tests pass.
2. Stamp cryptographic receipt with `~/.local/bin/pa wo verify WO-27.2`.
3. Complete `## Completion Report` with exact post-verify `git log -1 --oneline` commit SHA, exact counts of removed `String` usages, `AppFoundation.h` conversions (and any exception if hit), `containsKey` fixes, bare `new` fix, and native test results.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** COMPLETED (verification receipt and final commit SHA stamped by `pa wo verify WO-27.2`).
- **Arduino `String` removed:** **31 code lines / 32 `String` token occurrences** eliminated across 8 files (0 remaining):
  - `src/Calibration/CalibrationModule.cpp`: 12 lines / 13 tokens (`9x String out;`, `2x String statusLine`, `1x String cmd = String(...)`) + file-local `trimAscii(std::string&)` and `.empty()` fixes inside `#ifdef WITH_CALIBRATION_RIG`.
  - `src/Diagnostics/CalibrationRig.hpp`: 3 lines (`handleStatus()`, `handleCommand(const std::string&)`, fixed `char _serialBuffer[128]{}` + `size_t _serialBufLen = 0`), replaced `#include <Arduino.h>` with `#include <string>`.
  - `src/Diagnostics/CalibrationRig.cpp`: 8 lines (`handleStatus`, `handleCommand`, `line`, `status`, `rest`, `afterDir`, `delayStr`), `Serial.println(status.c_str())`, bounds-checked fixed `_serialBuffer` append/reset, portable `trimAscii`/`startsWith`/`equalsIgnoreCase`/`parseInt` helpers, and `#ifndef UNIT_TEST` guard on `<Arduino.h>`.
  - `src/Diagnostics/DiagnosticsRoutes.cpp`: 2 lines (`std::string uri = request->uri().c_str();` — safe copy, no dangling temp pointer).
  - `src/Diagnostics/SignalLogger.cpp`: 1 line (`std::string res;`).
  - `src/Telemetry/LiveFeed.cpp`: 1 line (`std::string res;`).
  - `src/Upload/UploadRoutes.cpp`: 2 lines (`std::string hostStr = request->host().c_str();` with empty fallback to `"echenon.local"`).
  - `src/Session/SessionRoutes.cpp`: 2 lines (`std::string fmtVal`/`gzVal` copies via `.c_str()`).
- **ArduinoJson `containsKey` fixed:** **2** (`src/Upload/UploadRoutes.cpp:673,781` -> `errDoc["error"].is<const char*>()`).
- **Bare `new` fixed:** **1** (`tools/ble-test/control-peripheral/src/main.cpp:107` -> `new (std::nothrow) ControlServerCallbacks()` with `#include <new>` and nullptr guard + `ESP_LOGE`).
- **`AppFoundation.h` facade include conversions:** **16 files / 22 `#include "interfaces/..."` lines** converted (12 `.hpp` headers + 4 `.cpp` files: `CalibrationModule.cpp`, `LiveFeed.cpp`, `UploadRoutes.cpp`, `SessionRoutes.cpp`).
  - **Exception (1 file / 1 include line):** `src/Ble/FTMSServer.hpp:16` keeps `#include "interfaces/ITickable.hpp"` because `AppFoundation.h` transitively includes `interfaces/IDataSource.hpp` -> `types/FetchContext.hpp` -> `<Arduino.h>` (`framework/test/stubs/platform/Arduino.h:133: inline unsigned long millis()`), causing:
    `src/Ble/FTMSServer.cpp:37:17: error: functions that differ only in their return type cannot be overloaded (extern uint32_t millis();)`.
    `src/Ble/FTMSServer.cpp` is outside `allowed_files` for WO-27.2.
- **Sanity greps:**
  - `String` in `lib/ src/`: **0 hits**
  - Bare `new` in `lib/ src/ tools/`: **0 hits**
  - `containsKey` in `src/ lib/`: **0 hits**
  - Direct `#include "interfaces/` in `src/ lib/`: **1 hit** (`src/Ble/FTMSServer.hpp:16`, documented exception above)
  - Dangling `const char* = ...->(uri|host|value)().c_str()`: **0 hits**
  - Leftover Arduino `String` methods in touched files: **0 hits**
- **Verification:**
  - `c++ -std=c++17 -Wall -Wextra -fsyntax-only -DWITH_CALIBRATION_RIG -DUNIT_TEST -Isrc -Ilib -Iframework/include src/Diagnostics/CalibrationRig.cpp`: PASSED (`CalibrationRig syntax OK`).
  - `pio test -e native --verbose`: **281/281 tests PASSED** across 33 test suites (1.638s).
  - ESP32 `pio run` not run (deferred to Tier 2 PA post-Wave 3 per WO instructions).
