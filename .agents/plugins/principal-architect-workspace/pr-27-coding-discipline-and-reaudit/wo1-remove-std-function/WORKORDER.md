---
schema_version: 1
wo_id: WO-27.1
pr_id: PR-27
title: Replace all 11 stored std::function members with C function pointers + void*
  ctx and apply PR-26 minor cleanups
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- src/Upload/IntervalsIcuUploader.hpp
- src/Upload/IntervalsIcuUploader.cpp
- src/Upload/WahooUploader.hpp
- src/Upload/WahooUploader.cpp
- src/Upload/StravaUploader.hpp
- src/Upload/StravaUploader.cpp
- src/Upload/UploadQueue.hpp
- src/Upload/UploadQueue.cpp
- src/Session/SessionManager.hpp
- src/Session/SessionManager.cpp
- src/Session/RidePersistence.cpp
- lib/UploadCore/UploadTransport.hpp
- src/main.cpp
- test/test_native/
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
spec_hash: e32dde66ef05f10df8681a4e1e779d0f327ad548f766e97025f1df2ab0c19df7
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_d6b7202b778a
  commit_sha: f0cc40c150627955b27cfab3ae8548311ec32b40
  files_modified:
  - lib/UploadCore/UploadTransport.hpp
  - src/Session/RidePersistence.cpp
  - src/Session/SessionManager.cpp
  - src/Session/SessionManager.hpp
  - src/Upload/IntervalsIcuUploader.cpp
  - src/Upload/IntervalsIcuUploader.hpp
  - src/Upload/StravaUploader.cpp
  - src/Upload/StravaUploader.hpp
  - src/Upload/UploadQueue.cpp
  - src/Upload/UploadQueue.hpp
  - src/Upload/WahooUploader.cpp
  - src/Upload/WahooUploader.hpp
  - src/main.cpp
  - test/test_native/test_intervals_uploader.cpp
  - test/test_native/test_strava_uploader.cpp
  - test/test_native/test_upload_queue.cpp
  - test/test_native/test_wahoo_uploader.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:00.633 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-27.1 — Replace all 11 stored std::function members with C function pointers + void* ctx and apply PR-26 minor cleanups

## 1. Role & Objective

Eliminate all **11 stored `std::function` class members** (GRAVE-05, D2) across the 5 Echenon classes listed in the PR-27 Charter, replacing each with a C function pointer plus `void* ctx` context parameter (matching the zero-heap OTA hook pattern in `src/main.cpp`). Update all callers in `src/main.cpp` and `test/test_native/` (using static/file-local trampoline functions or stateless lambdas decaying to function pointers + `void* ctx`).

Also fold in PR-26 Round 1 Cold-Firewall Audit minor notes 2 & 4:
- `src/Upload/IntervalsIcuUploader.cpp:330-332`: guard `static_cast<EspUploaderHttpClient*>(_httpClient)` with `_httpClient == &_espHttpClient` under `#if defined(ESP_PLATFORM)` (fall back cleanly or log error if a non-default client is injected on ESP32).
- `src/Session/RidePersistence.cpp:20`: simplify `#if __has_include(<esp_log.h>)` inside `#else` (`!defined(ESP_PLATFORM)`) to cleanly avoid fragile `__has_include` if not needed (check `test/stubs` compatibility — keep native builds green!).
- `lib/UploadCore/UploadTransport.hpp:25`: remove stale `StravaUploader`-specific wording from the `ISecretStore` doc comment so the shared `lib/UploadCore` abstraction stays uploader-agnostic.

## 2. Strict Boundary Box & Constraints

- **ONLY modify files in `allowed_files`.**
- **Do NOT touch `lib/RideExport/TCXGenerator.hpp` / `.cpp`** — its two `WriteChunkFn` / `DeadlineCheckFn` aliases are transient stack-scoped parameter types (never stored as class members) and stay untouched to keep scope tight. Note: `UploadQueue::TcxGenerateFn` *is* a stored member, so convert `UploadQueue::_tcxGeneratorFn` to a C function pointer + `void* ctx` (it may still accept `const DeadlineCheckFn& check_deadline` as a parameter type from `TCXGenerator.hpp`).
- **Preserve all existing behavior and public semantics** — zero behavioral regressions!
- **Remove `#include <functional>`** from any header/cpp in `allowed_files` that no longer references `std::function`.
- **Remove stale `// GRAVE-05 deviation:` comments** on the converted callbacks.
- Remember: `pa-engineer` must NOT run `git checkout`, `git push`, `git branch`, etc. (Rule R4).

## 3. Line-Item Instructions

1. **`src/Upload/IntervalsIcuUploader.hpp` & `.cpp`** (1 member: `_secretRegistrar`):
   - Replace `using SecretRegistrarFn = std::function<bool(const std::string& secret)>;` with `using SecretRegistrarFn = bool(*)(const std::string& secret, void* ctx);` (or keep default registrar signature compatible via a thin static trampoline).
   - Store `SecretRegistrarFn _secretRegistrar = nullptr;` and `void* _secretRegistrarCtx = nullptr;`.
   - Update constructor signature: `explicit IntervalsIcuUploader(ISecretStore* secretStore, IHttpClient* httpClient = nullptr, SecretRegistrarFn secretRegistrar = nullptr, void* secretRegistrarCtx = nullptr);`
   - Update `setSecretRegistrar(SecretRegistrarFn fn, void* ctx = nullptr);` and update `defaultRegisterSecret(const std::string& secret, void* ctx = nullptr)` so both `IntervalsIcuUploader::defaultRegisterSecret` function-pointer assignment (incl. `src/main.cpp:287`) and internal 1-arg calls (`IntervalsIcuUploader.cpp:164`) stay valid.
   - Update call site `IntervalsIcuUploader.cpp:163` to pass `_secretRegistrarCtx`.
   - In `IntervalsIcuUploader.cpp:330-332`: keep `_httpClient == &_espHttpClient` guard strictly inside `#if defined(ESP_PLATFORM)` (matching `_espHttpClient`'s `#if defined(ESP_PLATFORM)` declaration in `IntervalsIcuUploader.hpp:185-188`); else return `UploadStageResult::PERMANENT_ERROR` with descriptive `err_msg`.

2. **`src/Upload/StravaUploader.hpp` & `.cpp`** (3 members: `_secretRegistrar`, `_metadataSaveFn`, `_randomU32Fn`):
   - `using SecretRegistrarFn = bool(*)(const std::string& secret, void* ctx);`
   - `using MetadataSaveFn = bool(*)(uint32_t expires_at, const std::string& athlete_name, void* ctx);`
   - `using RandomU32Fn = uint32_t(*)(void* ctx);`
   - Store paired `void*` context members: `_secretRegistrarCtx`, `_metadataSaveCtx`, `_randomU32Ctx` (all initialized to `nullptr`).
   - Update constructor and setters (`setSecretRegistrar(fn, ctx = nullptr)`, `setMetadataSaveCallback(fn, ctx = nullptr)`, `setRandomGenerator(fn, ctx = nullptr)`).
   - Update `defaultRegisterSecret(const std::string& secret, void* ctx = nullptr)` (keeping internal 1-arg calls valid and passing `_...Ctx` at `StravaUploader.cpp:138,178,422`).
   - Remove `#include <functional>` if unused.

3. **`src/Upload/WahooUploader.hpp` & `.cpp`** (3 members: `_secretRegistrar`, `_metadataSaveFn`, `_randomU32Fn`):
   - Same exact pattern as `StravaUploader`.
   - Update `defaultRegisterSecret(const std::string& secret, void* ctx = nullptr)` and pass paired `_...Ctx` at `WahooUploader.cpp:150,190,503`.
   - Store paired `void*` context members initialized to `nullptr`.
   - Remove `#include <functional>` if unused.

4. **`src/Upload/UploadQueue.hpp` & `.cpp`** (3 members: `_nowEpochFn`, `_ntpSyncedFn`, `_tcxGeneratorFn`):
   - `using NowEpochFn = uint32_t(*)(void* ctx);`
   - `using NtpSyncedFn = bool(*)(void* ctx);`
   - `using TcxGenerateFn = bool(*)(uint32_t session_id, const std::string& out_path, const DeadlineCheckFn& check_deadline, void* ctx);`
   - Store paired `void*` context members: `_nowEpochCtx`, `_ntpSyncedCtx`, `_tcxGeneratorCtx` (all `nullptr`).
   - Update setters: `setNowEpochCallback(fn, ctx = nullptr)`, `setNtpSyncedCallback(fn, ctx = nullptr)`, `setTcxGeneratorCallback(fn, ctx = nullptr)`.
   - Pass paired `_...Ctx` at `UploadQueue.cpp:579,1077,1085,1088`.
   - Remove `#include <functional>` if unused.

5. **`src/Session/SessionManager.hpp` & `.cpp`** (1 member: `_onSessionCompleted`):
   - `using SessionCompletedCallback = void(*)(const RideSummary&, void* ctx);`
   - Store `SessionCompletedCallback _onSessionCompleted = nullptr;` and `void* _onSessionCompletedCtx = nullptr;`.
   - Update `setSessionCompletedCallback(SessionCompletedCallback cb, void* ctx = nullptr)`.
   - Update call site in `SessionManager.cpp` to check `if (_onSessionCompleted) _onSessionCompleted(_lastSummary, _onSessionCompletedCtx);`.
   - Remove `#include <functional>` if unused.

6. **`src/main.cpp`**:
   - Update `stravaUploader.setMetadataSaveCallback`, `intervalsUploader.setSecretRegistrar`, `wahooUploader.setSecretRegistrar`, `wahooUploader.setMetadataSaveCallback` to match the new C function pointer + `void* ctx` signatures (e.g. stateless callback or passing `&app` / `nullptr` as ctx — zero heap!).

7. **`test/test_native/`**:
   - Update all capturing-lambda callback call sites in `test_wahoo_uploader.cpp`, `test_strava_uploader.cpp`, `test_upload_queue.cpp`, and any other test files calling these setters (`grep` first!) to pass a function pointer + `void* ctx` (e.g. `&state` cast back inside a non-capturing lambda `+[](..., void* ctx)`).

8. **PR-26 minor notes 4**:
   - `lib/UploadCore/UploadTransport.hpp:25`: replace `Keys used by StravaUploader:` with uploader-agnostic phrasing (e.g. `Example keys (namespaced per uploader in KeyManager):`).
   - `src/Session/RidePersistence.cpp:20`: simplify the `#else` (`!defined(ESP_PLATFORM)`) logging guard cleanly (verify `pio test -e native --verbose` passes; do NOT break native `esp_log.h` stub resolution — note that `framework/test/stubs/platform` is included on native).

9. **Sanity grep**:
   - Confirm `grep -rn "std::function" src/ lib/` returns **ONLY** the 2 documented transient aliases in `lib/RideExport/TCXGenerator.hpp:24,31` (and **0 hits** in `src/`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` — verify ALL tests pass (`>= 280` tests, 0 failures).
2. Verify `grep -rn "std::function" src/` returns 0 hits.
3. Stamp cryptographic receipt with `~/.local/bin/pa wo verify WO-27.1` (use plain `mv`/`rm` if ever moving files, never `git mv`).
4. Complete `## Completion Report` below with:
   - Exact post-verify `git log -1 --oneline` commit SHA (remember `pa wo verify` records pre-commit parent SHA in `completion.commit_sha`).
   - Exact count of converted `std::function` members (`11`) and remaining `std::function` hits in `lib/` & `src/` (`2` transient aliases in `lib/RideExport/TCXGenerator.hpp`).
   - Exact native test count and pass status.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
