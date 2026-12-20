---
schema_version: 1
wo_id: WO-26.7
pr_id: PR-26
title: Fix WiFiClient typedef forward-declaration in EspUploaderHttpClient.hpp for
  ESP32-S3
complexity: mechanical
depends_on:
- WO-26.6
status: COMPLETED
allowed_files:
- src/Upload/EspUploaderHttpClient.hpp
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
spec_hash: 08382cfcb4c458670b0e55a0ee09a4cf08fe733f8b37b1ae1890484d434f69d8
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_268556533e78
  commit_sha: 151fd2095b72ec1f60ebb76c13368be2954e8af1
  files_modified:
  - src/Upload/EspUploaderHttpClient.hpp
  verification_summary: 'pio test -e native --verbose: ================ 281 test cases:
    281 succeeded in 00:00:02.142 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-26.7 — Fix WiFiClient typedef forward-declaration in EspUploaderHttpClient.hpp for ESP32-S3

## 1. Role & Objective

On Arduino-ESP32 3.x (`pioarduino/platform-espressif32` `55.03.313`), `WiFiClient` is a typedef (`typedef NetworkClient WiFiClient;`), not a class. Forward-declaring `class WiFiClient;` in `src/Upload/EspUploaderHttpClient.hpp:16` caused `ex3-waveshare-nano` to fail with `conflicting declaration 'typedef class NetworkClient WiFiClient'` and `using typedef-name 'WiFiClient' after 'class'`.

Replace the invalid forward declaration with a guarded `#include <WiFiClient.h>` under `#if defined(ESP_PLATFORM)` (and keep `_sharedClient` guarded cleanly for host builds).

## 2. Strict Boundary Box & Constraints

- **Allowed files:** `src/Upload/EspUploaderHttpClient.hpp` only.
- **Forbidden files:** Everything else (`src/idf_component.yml`, `framework/**`, `hardware/**`, `web/**`, `tools/**`, `docs/**`, `platformio.ini`, `CMakeLists.txt`, `lib/**`).

## 3. Line-Item Instructions

1. In `src/Upload/EspUploaderHttpClient.hpp`:
   - Remove `class WiFiClient;` at line 16.
   - Add:
     ```cpp
     #if defined(ESP_PLATFORM)
     #include <WiFiClient.h>
     #endif
     ```
   - Update the private member `_sharedClient` to:
     ```cpp
     #if defined(ESP_PLATFORM)
         WiFiClient* _sharedClient = nullptr;
     #else
         void* _sharedClient = nullptr;
     #endif
     ```
2. Verify `pio test -e native --verbose` passes (`>= 281` tests, `0` failures).
3. Run `~/.local/bin/pa wo verify WO-26.7` and fill `## Completion Report`.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

1. Run `~/.local/bin/pa wo verify WO-26.7` (`281/281` native tests).
2. Fill `## Completion Report` with the actual commit SHA (`git log -1`) and receipt ID.
3. PA will run clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) and `pio_size_report` via `pio-antigravity_pio` MCP immediately after `WO-26.7`.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

- **Status:** `COMPLETED`
- **Verify Commit:** `d0c9a2a95e6b9f17f17ba6f05225c95827510db2`
- **Receipt ID:** `rcpt_268556533e78`
- **Tree Hash:** `268556533e782567baab7fde92088443235e699bef0494a822b9bf3862016cfb`
- **Base Commit (`WO-26.6`):** `151fd2095b72ec1f60ebb76c13368be2954e8af1`
- **Verification Floor:** `pio test -e native --verbose` -> `281 test cases: 281 succeeded in 00:00:02.142` (0 failed, 0 errors).

### Summary of Changes

1. **`src/Upload/EspUploaderHttpClient.hpp`:**
   - Removed the invalid `class WiFiClient;` forward declaration (`WiFiClient` is `typedef NetworkClient WiFiClient;` on Arduino-ESP32 3.x).
   - Added `#if defined(ESP_PLATFORM)` / `#include <WiFiClient.h>` / `#endif`.
   - Guarded `_sharedClient` as `WiFiClient* _sharedClient = nullptr;` under `#if defined(ESP_PLATFORM)` and `void* _sharedClient = nullptr;` on host builds.

### Handoff Note

All forbidden files were left untouched; only `src/Upload/EspUploaderHttpClient.hpp` was modified. Ready for PA's clean 3-env ESP32-S3 builds (`ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, `ex3-waveshare-nano-rig`) and `pio_size_report` via `pio-antigravity_pio` MCP.
