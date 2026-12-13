---
schema_version: 1
wo_id: WO-23.1
pr_id: PR-23
title: Framework Bump, Build/SDKConfig Hardening & RSA-2048 Key Generation
complexity: standard
depends_on: []
status: COMPLETED
allowed_files:
- framework
- CMakeLists.txt
- platformio.ini
- .gitignore
- hardware/ex3-waveshare-nano/sdkconfig.defaults
- include/publicKey.hpp
forbidden_files:
- src/**
- test/**
- docs/**
- web/**
- tools/**
- SPEC.md
- README.md
- CHANGELOG.md
required_skills:
- framework-expert
- pio-antigravity
verification_command: pio test -e native --verbose
max_attempts: 5
max_structural_failures: 2
spec_hash: 5a9aef108c60423f5e75d0fe2ca323a6f7a5385fa33162cccfd9c602f94670a6
completion:
  status: COMPLETED
  attempt_num: 1
  receipt_id: rcpt_7817fc493304
  commit_sha: 12bf9b285fc2e0e58814fe0edfd61f036ed63876
  files_modified:
  - .gitignore
  - CMakeLists.txt
  - framework
  - hardware/ex3-waveshare-nano/sdkconfig.defaults
  - include/publicKey.hpp
  - platformio.ini
  verification_summary: 'pio test -e native --verbose: ================ 271 test cases:
    271 succeeded in 00:00:03.354 ================'
  out_of_scope_findings: []
  escalation_request: null
  decisions_made: []
  dead_ends: []
---

# WO-23.1 — Framework Bump, Build/SDKConfig Hardening & RSA-2048 Key Generation

## 1. Role & Objective

Bump the `framework` git submodule to `cblabs-org/esp32-app-foundation` `919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`, wire Gate 3 `PROJECT_VER` propagation in `CMakeLists.txt`, add PSRAM TLS/lwIP offload flags (`#321`) to `hardware/ex3-waveshare-nano/sdkconfig.defaults`, enable `-D WITH_OTA` and `OTAUpdateManager` in `platformio.ini`, add `release/` to `.gitignore`, generate Echenon's dedicated AES-256-encrypted RSA-2048 keypair (`private_key.pem` gitignored + `include/publicKey.hpp` committed), and verify clean compilation across all 3 ESP32-S3 targets via `pio-antigravity` MCP.

## 2. Strict Boundary Box & Constraints

1. **Allowed Files Only:** Only modify `framework` (submodule gitlink bump), `CMakeLists.txt`, `platformio.ini`, `.gitignore`, `hardware/ex3-waveshare-nano/sdkconfig.defaults`, `include/publicKey.hpp`, and Part II (`status`, `completion`, `## Completion Report`) of this `WORKORDER.md` (via `pa wo verify WO-23.1`).
2. **Submodule Checkout Command (Rule R4):** Always use `git -C framework fetch --tags origin && git -C framework checkout 919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`. NEVER run `git checkout` on the superproject or `cd framework && git checkout`. Do NOT modify any files inside `framework/`.
3. **Submodule Key-Gen Pitfall:** Do **NOT** execute `framework/scripts/generate_keys.sh` directly inside `framework/` (it computes `PROJECT_ROOT="${SCRIPT_DIR}/.."` and writes inside `framework/`). Invoke OpenSSL and Python targeting Echenon's repo root so `framework/` stays completely clean.
4. **Root `sdkconfig.defaults` Untouched:** Do NOT edit root `sdkconfig.defaults`; it already contains `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`, PR-29 mbedTLS (`DEFAULT_CMN=y`), and `CONFIG_ESP_TASK_WDT_PANIC=y`.
5. **Rule 04 MCP Tooling Priority:** Use `pio-antigravity` MCP tools (`pio_clean`, `pio_build`, `pio_size_report`, `pio_test`) — NEVER raw `pio run` or `pio test` CLI commands. NEVER flash hardware or upload filesystem in this Work Order.
6. **`pa wo verify` Hygiene:** Leave `WORKORDER.md` unmodified before calling `pa wo verify WO-23.1` (because `_parse_porcelain_paths` in `pa_cli.py` strips leading `.` on unstaged `.agents/...` paths).

**Forbidden:** Do NOT edit `src/**`, `test/**`, `docs/**`, `web/**`, `tools/**`, `SPEC.md`, `README.md`, or `CHANGELOG.md`.

## 3. Line-Item Instructions

- [ ] **Bump `framework` submodule to `919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`:**
  - Run `git -C framework fetch --tags origin && git -C framework checkout 919eb4ceb758a5abc017d49f4ecc23aa2cee8d83`.
  - Confirm `git -C framework rev-parse HEAD` equals `919eb4ceb758a5abc017d49f4ecc23aa2cee8d83` and `git -C framework status --short` is completely clean.
- [ ] **Review updated framework references:**
  - Read `framework/docs/developer/ota-update-system.md`, `framework/docs/developer/ota-e2e-test-plan.md`, `framework/docs/developer/security.md`, and `framework/docs/developer/performance-guide.md`.
- [ ] **Add Gate 3 `PROJECT_VER` include to root `CMakeLists.txt`:**
  - Immediately before `include($ENV{IDF_PATH}/tools/cmake/project.cmake)`, insert:
    ```cmake
    if(EXISTS "${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake")
        include("${CMAKE_CURRENT_LIST_DIR}/.pio/ota_project_ver.cmake")
    endif()
    ```
  - Preserve `EXCLUDE_COMPONENTS` and the PR-320 `lwip_dhcp_tz_hooks.h` injection block unchanged.
- [ ] **Add PSRAM TLS/lwIP offload flags (`#321`) to `hardware/ex3-waveshare-nano/sdkconfig.defaults`:**
  - Append:
    ```ini
    # Offload WiFi/lwIP buffers and mbedTLS dynamic allocations to PSRAM on ESP32-S3,
    # reclaiming internal DRAM while keeping NimBLE and flash-writing task stacks
    # strictly in internal DRAM for SPI XIP-cache safety (#321).
    CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y
    CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y
    ```
  - Preserve all existing PSRAM, 16 MB flash, USB-JTAG, and NimBLE settings (`CONFIG_BT_NIMBLE_MAX_CONNECTIONS=4`, `CONFIG_BT_CTRL_BLE_MAX_ACT=6`).
- [ ] **Enable `WITH_OTA` in `platformio.ini`:**
  - In `[env:ex3-waveshare-nano]`, replace `; -D WITH_OTA            ; from PR-04a` with `-D WITH_OTA` and add `OTAUpdateManager` to `lib_deps` (inherited by `ex3-waveshare-nano-diag` and `ex3-waveshare-nano-rig`).
  - Keep `-DBOARD_ID=\"ex3-waveshare-nano\"` and `-DSECURITY_VERSION=1`.
- [ ] **Update `.gitignore`:**
  - Add `release/` under `# ── Build output` so local `deploy_release.py` staging artifacts are never tracked.
- [ ] **Generate Echenon RSA-2048 keypair (`private_key.pem` + `include/publicKey.hpp`):**
  - Ensure `tmp/` exists at Echenon root (`.agents/rules/02-tmp_workspace.md`).
  - Use `key-manager:run_with_credential` (`service: "echenon-ota-signing-passphrase"`) to run:
    ```bash
    openssl genrsa -aes256 -passout env:OTA_SIGN_PASS -out /Users/mcneillm/Documents/Projects/Echenon/private_key.pem 2048 && chmod 600 /Users/mcneillm/Documents/Projects/Echenon/private_key.pem && openssl rsa -in /Users/mcneillm/Documents/Projects/Echenon/private_key.pem -passin env:OTA_SIGN_PASS -pubout -out /Users/mcneillm/Documents/Projects/Echenon/tmp/public_key.pem
    ```
  - Generate `include/publicKey.hpp` from `tmp/public_key.pem` using the exact null-terminated `const unsigned char public_key_pem[]` / `const unsigned int public_key_pem_len` `.rodata` format from `framework/scripts/generate_keys.sh` with canonical `Echenon (c) 2026 CB Labs` / `SPDX-License-Identifier: Apache-2.0` header.
  - Verify `private_key.pem` has `0600` permissions, `git status --short` does NOT list `private_key.pem` or `tmp/`, and `git -C framework status --short` is clean.
- [ ] **Clean build & footprint check across all 3 ESP32-S3 targets (`pio-antigravity` MCP):**
  - Remove stale `sdkconfig.ex3-waveshare-nano*` files if present so ESP-IDF regenerates from the updated `sdkconfig.defaults` chain.
  - Call `pio_clean` and `pio_build` on `ex3-waveshare-nano`, `ex3-waveshare-nano-diag`, and `ex3-waveshare-nano-rig` — confirm all 3 succeed (`success: true`), `.pio/ota_project_ver.cmake` exists, and generated `sdkconfig.ex3-waveshare-nano` contains `CONFIG_SPIRAM_TRY_ALLOCATE_WIFI_LWIP=y` and `CONFIG_MBEDTLS_EXTERNAL_MEM_ALLOC=y`.
  - Call `pio_size_report` on `ex3-waveshare-nano` and record RAM/flash totals.

## 4. Verification, Cryptographic Receipt & Issue Surfacing

- Run `pa wo verify WO-23.1` (executes `pio test -e native --verbose`, stamps receipt, updates `## Completion Report`, and commits `WO-23.1: ...`).

## Completion Report
<!-- Written by the Tier 3 Worker at task completion -->

_Pending execution._
