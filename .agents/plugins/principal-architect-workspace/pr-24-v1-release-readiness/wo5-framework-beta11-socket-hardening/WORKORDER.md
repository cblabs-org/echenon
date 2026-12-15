---
schema_version: 1
wo_id: WO-24.5
pr_id: PR-24
title: 'Framework Submodule Bump to v1.0.1-beta.11 (d003d8d814) & #353 Socket Hardening'
complexity: standard
depends_on:
- WO-24.2
status: COMPLETED
allowed_files:
- framework
- sdkconfig.defaults
- hardware/ex3-waveshare-nano/board.h
- src/echenon/LiveFeed.h
- src/echenon/LiveFeed.cpp
- src/main.cpp
forbidden_files:
- src/echenon/SessionOverlay.cpp
- web/**
- docs/**
- SPEC.md
- README.md
- CONTRIBUTING.md
- CHANGELOG.md
- platformio.ini
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: ca6889893a6674dd9a577c89c5373fe648b0efa34686050dc6e8db5d5cc55c7c
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_4044472456ba
  commit_sha: f1b19e55302ee73d63626d12daa1ab2344375f0e
  files_modified:
  - framework
  - hardware/ex3-waveshare-nano/board.h
  - sdkconfig.defaults
  - src/echenon/LiveFeed.cpp
  - src/echenon/LiveFeed.h
  - src/main.cpp
  verification_summary: 'pio test -e native --verbose: ================ 280 test cases:
    280 succeeded in 00:00:01.674 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-24.5 — Framework Submodule Bump to `v1.0.1-beta.11` (`d003d8d814`) & `#353` Socket Hardening

## 1. Role & Objective

Integrate upstream [`cblabs-org/esp32-app-foundation`](https://github.com/cblabs-org/esp32-app-foundation) **`@ v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`)**, which resolves upstream blocker [`#353`](https://github.com/cblabs-org/esp32-app-foundation/issues/353) (HTTP/HTTPS `lru_purge_enable`, TCP keep-alive reclamation, safe socket budgets, and `WebServerManager::touchClientLru()`), and adopt all three consumer hardening measures in Echenon:
1. Raise `CONFIG_LWIP_MAX_SOCKETS=16` in `sdkconfig.defaults`.
2. Add PSRAM-backed `BOARD_HTTP_MAX_OPEN_SOCKETS 6` and `BOARD_HTTPS_MAX_OPEN_SOCKETS 4` in `hardware/ex3-waveshare-nano/board.h`.
3. Refresh `WebServerManager::touchClientLru()` periodically (`>= 1000 ms`) from `src/echenon/LiveFeed.{h,cpp}` wired via `src/main.cpp` so active `/ws/echenon/live` server-push clients are protected from LRU eviction.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only update the `framework` gitlink (`d003d8d8141f308613a0b4baa3e59bb199997413`), `sdkconfig.defaults`, `hardware/ex3-waveshare-nano/board.h`, `src/echenon/LiveFeed.h`, `src/echenon/LiveFeed.cpp`, `src/main.cpp`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `~/.local/bin/pa wo verify WO-24.5`).
2. **GRAVE-05 Compliance:** Zero heap `std::function` allocations or dynamic allocations in `LiveFeed` LRU-touch paths.
3. **Preserve Existing Guards & Pins:** Do NOT alter any pin definitions or `HAS_*` flags in `hardware/ex3-waveshare-nano/board.h`, and preserve `!app.isOtaMaintenanceBoot()`, `app.setWifiPreconditionRole(PreconditionRole::Operational);`, and `slowRetryMs = 15000` in `src/main.cpp`.
4. **Tooling Rules:** Subagent must NOT call `pio-antigravity_pio` MCP tools (not enabled in subagents) or run raw `pio` CLI outside `~/.local/bin/pa wo verify WO-24.5`. Tier-2 PA runs `pio_clean`, `pio_build` (all 3 ESP32-S3 targets), and `pio_size_report` via `pio-antigravity_pio` MCP after merge.
5. **`pa_wo_verify` Hygiene:** Leave this `WORKORDER.md` unmodified before calling `~/.local/bin/pa wo verify WO-24.5`.

**Forbidden:** Do NOT edit `framework/**` contents, `src/echenon/SessionOverlay.cpp`, `web/**`, `docs/**`, `SPEC.md`, `README.md`, `CONTRIBUTING.md`, `CHANGELOG.md`, or `platformio.ini`.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule to exact tag `v1.0.1-beta.11` (`d003d8d8141f308613a0b4baa3e59bb199997413`):**
  - Fetch tags in `framework/` (`git -C framework fetch origin --tags`) and checkout exact tag `v1.0.1-beta.11` (`git -C framework checkout d003d8d8141f308613a0b4baa3e59bb199997413`).
  - Confirm `git -C framework rev-parse HEAD` equals `d003d8d8141f308613a0b4baa3e59bb199997413`.
- [ ] **Raise `CONFIG_LWIP_MAX_SOCKETS=16` in `sdkconfig.defaults`:**
  - Right after `CONFIG_LWIP_TCP_RECVMBOX_SIZE=12`, add:
    ```ini
    # Socket pool sizing (#353): dual-server TLS + HTTP + esp_ping + outbound headroom.
    CONFIG_LWIP_MAX_SOCKETS=16
    ```
- [ ] **Set PSRAM-backed socket budgets in `hardware/ex3-waveshare-nano/board.h`:**
  - Without altering any pin constants or `HAS_*` flags, add `#ifndef`-guarded socket budget macros matching `framework/hardware/esp32s3nano/board.h`:
    ```cpp
    // ── WebServer socket budgets (8 MiB PSRAM + LWIP/mbedTLS PSRAM offload, #353) ──
    #ifndef BOARD_HTTP_MAX_OPEN_SOCKETS
    #define BOARD_HTTP_MAX_OPEN_SOCKETS 6        // browser keep-alives (2-3) + active WS + MCP/CLI headroom
    #endif

    #ifndef BOARD_HTTPS_MAX_OPEN_SOCKETS
    #define BOARD_HTTPS_MAX_OPEN_SOCKETS 4       // concurrent TLS sockets (mbedTLS dynamic buffers in PSRAM)
    #endif
    ```
- [ ] **Protect `/ws/echenon/live` server-push clients via `touchClientLru()` in `src/echenon/LiveFeed.{h,cpp}` & `src/main.cpp`:**
  - In `src/echenon/LiveFeed.h` (inside `#ifndef UNIT_TEST`):
    - Forward-declare `class WebServerManager;`
    - Add public method `void setWebServerManager(WebServerManager* webServer);`
    - Add private helper `void touchClientsLru(uint32_t currentMillis);` and private fields `WebServerManager* _webServer = nullptr;` and `uint32_t _lastLruTouchMs = 0;`
  - In `src/echenon/LiveFeed.cpp` (inside `#ifndef UNIT_TEST`):
    - `#include "WebServer.hpp"`
    - Implement `LiveFeed::setWebServerManager(WebServerManager* webServer)` setting `_webServer = webServer;`.
    - Implement `LiveFeed::touchClientsLru(uint32_t currentMillis)`: guard `_webServer == nullptr || _handler == nullptr`; rate-limit to `>= 1000 ms` (`if (_lastLruTouchMs != 0 && (currentMillis - _lastLruTouchMs) < 1000) return; _lastLruTouchMs = currentMillis;`); iterate `for (PsychicClient* client : _handler->getClientList()) { if (client != nullptr) { _webServer->touchClientLru(client->socket()); } }` (zero heap allocations).
    - Call `touchClientsLru(currentMillis);` immediately after `_handler->sendAll(buf);` in all three broadcast `LiveFeed::tick(...)` overloads (the 11-arg, 14-arg, and 24-arg implementations).
  - In `src/main.cpp`:
    - Right after `echenonModule.setEventBus(&app.getEventBus());`, wire:
      `echenonModule.liveFeed().setWebServerManager(&app.getWebServerManager());`
- [ ] **Verify & Stamp Receipt:**
  - Leave this `WORKORDER.md` unmodified and run `~/.local/bin/pa wo verify WO-24.5` (executes `pio test -e native --verbose`).

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `~/.local/bin/pa wo verify WO-24.5` once all edits are in place and native tests pass cleanly (`280/280`).
- Tier-2 PA will subsequently run `pio_clean`, `pio_test` (`native`), `pio_build` on all 3 ESP32-S3 targets, `sdkconfig.h` `CONFIG_LWIP_MAX_SOCKETS == 16` check, and `pio_size_report` via `pio-antigravity_pio` MCP.

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
