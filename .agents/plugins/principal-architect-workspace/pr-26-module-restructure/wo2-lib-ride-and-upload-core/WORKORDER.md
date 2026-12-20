---
schema_version: 1
wo_id: WO-26.2
pr_id: PR-26
title: Extract pure libraries RideExport and UploadCore into lib/
complexity: standard
depends_on:
- WO-26.1
status: COMPLETED
allowed_files:
- lib/RideExport/**
- lib/UploadCore/**
- platformio.ini
- src/main.cpp
- src/echenon/**
- test/test_native/**
forbidden_files:
- src/idf_component.yml
- framework/**
- hardware/**
- web/**
- tools/**
- docs/**
- CMakeLists.txt
required_skills:
- framework-expert
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: dfad3cb776ccd4a3b739a5e8876074ebd9d683c14b35e149bda5fbe381348f46
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_dbf32a761780
  commit_sha: a8e68dd593740d6e239344c2dec7100c97e1613d
  files_modified:
  - lib/RideExport/RideStore.cpp
  - lib/RideExport/RideStore.hpp
  - lib/RideExport/TCXGenerator.cpp
  - lib/RideExport/TCXGenerator.hpp
  - lib/UploadCore/IUploader.hpp
  - lib/UploadCore/UploadTransport.hpp
  - platformio.ini
  - src/echenon/DiagnosticsRoutes.cpp
  - src/echenon/IUploader.h
  - src/echenon/IntervalsIcuUploader.cpp
  - src/echenon/IntervalsIcuUploader.h
  - src/echenon/RidePersistence.cpp
  - src/echenon/RidePersistence.h
  - src/echenon/RideStore.cpp
  - src/echenon/RideStore.h
  - src/echenon/SessionManager.h
  - src/echenon/SessionOverlay.h
  - src/echenon/StravaUploader.cpp
  - src/echenon/StravaUploader.h
  - src/echenon/TCXGenerator.cpp
  - src/echenon/TCXGenerator.h
  - src/echenon/UploadQueue.h
  - src/echenon/WahooUploader.cpp
  - src/echenon/WahooUploader.h
  - src/main.cpp
  - test/test_native/test_diagnostics_routes.cpp
  - test/test_native/test_intervals_uploader.cpp
  - test/test_native/test_ride_persistence.cpp
  - test/test_native/test_session_manager.cpp
  - test/test_native/test_strava_uploader.cpp
  - test/test_native/test_tcx_generator.cpp
  - test/test_native/test_upload_queue.cpp
  - test/test_native/test_wahoo_uploader.cpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:07.342 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.2 — Extract pure libraries RideExport and UploadCore into lib/

## 1. Role & Objective

You are a Tier 3 Execution Worker (`pa-engineer`) executing `WO-26.2` for `PR-26`.

Move `RideStore` and `TCXGenerator` into `lib/RideExport/` (making `RideStore.cpp` cleanly ESP-independent on host builds) and extract `IUploader.hpp` + new `UploadTransport.hpp` into `lib/UploadCore/`. Decouple `IntervalsIcuUploader.h` and `WahooUploader.h` from concrete sibling `StravaUploader.h`. Remove unity-build `#include` hacks for `RideStore.cpp` and `TCXGenerator.cpp` from `test/test_native/`.

**Every test in `env:native` must compile, link, and pass (`>= 280` passing) at the end of this Work Order.**

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `lib/RideExport/**`, `lib/UploadCore/**`, `platformio.ini`, `src/main.cpp`, `src/echenon/**`, `test/test_native/**`.
- **Forbidden files:** `src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `CMakeLists.txt`.
- **Non-goals:** Do NOT move `StravaUploader`, `IntervalsIcuUploader`, `WahooUploader`, or `UploadQueue` yet (that is `WO-26.4`). Do NOT remove `KeyManagerSecretStore` / `Esp*HttpClient` yet (that is `WO-26.4`). Do NOT change TCX XML format, gzip behavior, binary `RideRecord` layout, or upload protocols.
- **Concrete sibling include invariant:** After this WO, `IntervalsIcuUploader.h` and `WahooUploader.h` MUST include only `UploadCore/IUploader.hpp` and `UploadCore/UploadTransport.hpp` (plus `RideExport/RideStore.hpp`, framework headers) — NEVER `StravaUploader.h`.
- **Pure library invariant:** `lib/RideExport/` and `lib/UploadCore/` must compile cleanly on `env:native` with zero ESP-IDF/Arduino/PsychicHttp runtime dependencies. Guard `<esp_heap_caps.h>` in `lib/RideExport/RideStore.cpp` with `#ifdef ESP_PLATFORM` and use standard `malloc`/`calloc`/`free` on host builds (matching `TCXGenerator.cpp`).

## 3. Line-Item Instructions

1. **Move `RideExport` files (4 files, `.h` -> `.hpp`):**
   - `src/echenon/RideStore.h` -> `lib/RideExport/RideStore.hpp`
   - `src/echenon/RideStore.cpp` -> `lib/RideExport/RideStore.cpp`
   - `src/echenon/TCXGenerator.h` -> `lib/RideExport/TCXGenerator.hpp`
   - `src/echenon/TCXGenerator.cpp` -> `lib/RideExport/TCXGenerator.cpp`
   - Update intra-library includes:
     - `RideStore.hpp`: `"PowerModel/LevelMapping.hpp"`
     - `RideStore.cpp`: `"RideExport/RideStore.hpp"`
     - `TCXGenerator.hpp`: `"PowerModel/PowerEngine.hpp"`, `"RideExport/RideStore.hpp"`
     - `TCXGenerator.cpp`: `"RideExport/TCXGenerator.hpp"`
   - In `lib/RideExport/RideStore.cpp`, wrap `#include <esp_heap_caps.h>` (`L10`) inside `#if defined(ESP_PLATFORM)` and replace `heap_caps_malloc` / `heap_caps_free` (`L216`, `L239`) with standard `std::malloc` / `std::free` when `!defined(ESP_PLATFORM)` (matching `TCXGenerator.cpp`).

2. **Create `lib/UploadCore/` (1 moved + 1 new):**
   - `src/echenon/IUploader.h` -> `lib/UploadCore/IUploader.hpp`
   - Create `lib/UploadCore/UploadTransport.hpp` (with SPDX header, `#pragma once`, `namespace echenon`) by moving verbatim from `src/echenon/StravaUploader.h`:
     - `ISecretStore`
     - `InMemorySecretStore`
     - `HttpResponse`
     - `MultipartUploadRequest`
     - `IHttpClient`
   - Ensure `UploadTransport.hpp` includes only `<cstddef>`, `<cstdint>`, `<map>`, `<string>`, `<vector>`.
   - Also define `inline std::string assembleMultipartBody(const MultipartUploadRequest& req)` in `lib/UploadCore/UploadTransport.hpp` (copied verbatim from `StravaUploader.cpp:673`) so `StravaUploader`, `WahooUploader`, and `WO-26.4`'s shared `EspUploaderHttpClient` can all reuse it without coupling `EspUploaderHttpClient` to concrete uploader headers. Have `StravaUploader::assembleMultipartBody` and `WahooUploader::assembleMultipartBody` delegate to `echenon::assembleMultipartBody(req)` (preserving `test_strava_uploader.cpp:473` and `test_wahoo_uploader.cpp:589`).

3. **Decouple uploaders from `StravaUploader.h`:**
   - `src/echenon/StravaUploader.h`: remove the moved `ISecretStore`, `InMemorySecretStore`, `HttpResponse`, `MultipartUploadRequest`, `IHttpClient` definitions and include `"UploadCore/IUploader.hpp"` and `"UploadCore/UploadTransport.hpp"` + `"RideExport/RideStore.hpp"`.
   - `src/echenon/IntervalsIcuUploader.h`: replace `#include "echenon/StravaUploader.h"` with `#include "UploadCore/UploadTransport.hpp"`, and update `IUploader.h` / `RideStore.h` includes to `UploadCore/IUploader.hpp` and `RideExport/RideStore.hpp`.
   - `src/echenon/WahooUploader.h`: replace `#include "echenon/StravaUploader.h"` with `#include "UploadCore/UploadTransport.hpp"`, and update `IUploader.h` / `RideStore.h` includes to `UploadCore/IUploader.hpp` and `RideExport/RideStore.hpp`.

4. **Update `platformio.ini`:**
   - Add `RideExport` and `UploadCore` to `lib_deps` in BOTH `[env:echenon_base]` and `[env:native]`.
   - Add minimal `library.json` inside `lib/RideExport/` (declaring `"dependencies": [{"name": "PowerModel"}]`) and `lib/UploadCore/` only if PlatformIO LDF skips a `.cpp` file or treats a bare `lib_deps` name as a registry lookup.

5. **Update all remaining `#include` paths in `src/echenon/` and `src/main.cpp`:**
   - Replace `"echenon/RideStore.h"` -> `"RideExport/RideStore.hpp"`
   - Replace `"echenon/TCXGenerator.h"` -> `"RideExport/TCXGenerator.hpp"`
   - Replace `"echenon/IUploader.h"` -> `"UploadCore/IUploader.hpp"`

6. **Update `test/test_native/` and remove unity-build `.cpp` hacks for `RideStore` & `TCXGenerator`:**
   - Update headers to `"RideExport/RideStore.hpp"`, `"RideExport/TCXGenerator.hpp"`, `"UploadCore/IUploader.hpp"`, `"UploadCore/UploadTransport.hpp"`.
   - In `test_intervals_uploader.cpp`, replace `#include "echenon/StravaUploader.h"` with `#include "UploadCore/UploadTransport.hpp"`.
   - In `test_wahoo_uploader.cpp:26`, replace `#include "echenon/StravaUploader.h"` with `#include "UploadCore/UploadTransport.hpp"` (verified `test_wahoo_uploader.cpp` does not instantiate `StravaUploader`, only `MockProgressionSink stravaSink`).
   - **Remove** `#include "echenon/RideStore.cpp"` from `test/test_native/test_session_manager.cpp`.
   - **Remove** `#include "echenon/TCXGenerator.cpp"` from `test/test_native/test_tcx_generator.cpp`.

7. **Check stale references:**
   - `git grep -n 'echenon/\(RideStore\|TCXGenerator\|IUploader\)' src/ test/ lib/` returns empty.
   - `git grep -n 'StravaUploader' src/echenon/IntervalsIcuUploader.* src/echenon/WahooUploader.*` returns empty.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `pio test -e native --verbose` and confirm `>= 280` tests pass with `0` failures and `0` errors.
2. Confirm `git status` touches only `allowed_files` and leaves `src/idf_component.yml`, `framework/`, `hardware/`, and `web/` untouched.
3. Record receipt via `pa wo verify WO-26.2` and complete Part II of this `WORKORDER.md`.
4. Commit changes on the Work Order branch.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Branch:** `pr-26-module-restructure/wo2-lib-ride-and-upload-core`
- **Verified Commit SHA:** `c0ad85714e28759278e3be0f55cf4132b91f232d` (receipt-verified commit; frontmatter `commit_sha` holds pre-commit HEAD `a8e68dd593740d6e239344c2dec7100c97e1613d` recorded by `pa wo verify`)
- **Receipt ID:** `rcpt_dbf32a761780`
- **Tree Hash:** `dbf32a761780a18898bbb01ac6d5ddbc437748e85972bb3ed6bedf3e0992341c`
- **Verification:** `pio test -e native --verbose` -> **PASSED (281 test cases: 281 succeeded in 00:00:07.342, 0 failures, 0 errors)**
- **Library compilation:** Zero `library.json` files needed. PlatformIO LDF discovered and compiled `RideExport/RideStore.cpp` and `RideExport/TCXGenerator.cpp` directly (verified `RideStore.o` and `TCXGenerator.o` under `.pio/build/native/lib*/RideExport/`).
- **Changes summary:**
  - Moved `RideStore.{h->hpp,cpp}` and `TCXGenerator.{h->hpp,cpp}` into `lib/RideExport/`, guarded `<esp_heap_caps.h>` and `heap_caps_malloc`/`heap_caps_free` in `lib/RideExport/RideStore.cpp` with `#if defined(ESP_PLATFORM)` (using `std::malloc`/`std::free` on host).
  - Moved `IUploader.h` -> `lib/UploadCore/IUploader.hpp` and created `lib/UploadCore/UploadTransport.hpp` with `ISecretStore`, `InMemorySecretStore`, `HttpResponse`, `MultipartUploadRequest`, `IHttpClient`, and `inline std::string assembleMultipartBody(...)` (standard C++ headers only: `<cstddef>`, `<cstdint>`, `<map>`, `<string>`, `<vector>`).
  - Removed moved transport definitions (and unused `<map>`) from `src/echenon/StravaUploader.h`; delegated `StravaUploader::assembleMultipartBody` and `WahooUploader::assembleMultipartBody` to `echenon::assembleMultipartBody(req)`.
  - Decoupled `src/echenon/IntervalsIcuUploader.h` and `src/echenon/WahooUploader.h` from `StravaUploader.h`, and cleared the stale `StravaUploader` comment in `src/echenon/IntervalsIcuUploader.cpp:362`.
  - Added `RideExport` and `UploadCore` to `lib_deps` in both `[env:echenon_base]` and `[env:native]` in `platformio.ini`.
  - Updated all `#include` paths in `src/` and `test/test_native/`, and removed `#include "echenon/RideStore.cpp"` from `test_session_manager.cpp` and `#include "echenon/TCXGenerator.cpp"` from `test_tcx_generator.cpp`.
- **Purity & stale-ref checks:**
  - `git grep -n 'echenon/\(RideStore\|TCXGenerator\|IUploader\)' src/ test/ lib/` -> empty.
  - `git grep -n 'StravaUploader' src/echenon/IntervalsIcuUploader.* src/echenon/WahooUploader.*` -> empty.
  - Zero forbidden files modified (`src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `CMakeLists.txt`).
- **Tooling note:** Plain `mv` (no pre-staged `git mv` renames) allowed `~/.local/bin/pa wo verify WO-26.2` to succeed cleanly with exit code 0, stamping `rcpt_dbf32a761780` and committing `c0ad85714e28759278e3be0f55cf4132b91f232d` directly.
