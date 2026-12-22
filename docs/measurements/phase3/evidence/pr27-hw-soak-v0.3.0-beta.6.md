# PR-27 `v0.3.0-beta.6` Bench Nano Flash & 60 s Stability Soak Evidence

- **Date:** 2026-12-20
- **Work Order:** `WO-27.7` (`wo7-hw-soak-and-audit-closeout`)
- **Tag & Commit:** `v0.3.0-beta.6` (`70fd884`, identical C++ code to `80d7826`)
- **Build Environment:** `ex3-waveshare-nano` (`RAM: 67,924 B`, `Flash: 1,934,755 B`, `build-2026-12-20T15-24-27-987Z-00df96fd.log`, `[inject_version] Detected git tag: v0.3.0-beta.6`)
- **Device Under Test (Bench Unit):** Waveshare ESP32-S3-Nano at `/dev/cu.usbmodem1101` (`VID:PID 303A:1001`, USB serial `80:65:99:A1:8E:90`, BLE MAC `80:65:99:A1:8E:92`, SoftAP MAC `80:65:99:A1:8E:91`, Winbond flash, 8 MB AP Octal PSRAM @ 80 MHz, chip rev `v0.2`)
- **Operating Mode:** Setup AP offline mode (zero Wi-Fi credentials; SoftAP `'echenon'` at `192.168.4.1`)

> [!IMPORTANT]
> **Scope Distinction — Bench Nano vs. Bike-Installed Board:**
> This report covers the **bench test Nano (`80:65:99:A1:8E:90`, Setup AP offline mode, 60 s soak)** only.
> The **bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, LAN `<device-lan-ip>`)** remains on `0.3.0-beta.5` until the owner performs a signed OTA or USB flash. LAN HTTP/mDNS/OTA soak on the bike-installed board remains separate.

---

## 1. Flash & Filesystem Deployment

| Step | Log / Capture Artifact | Duration | Result |
|---|---|---:|---|
| **Build (`ex3-waveshare-nano`)** | `build-2026-12-20T15-24-27-987Z-00df96fd.log` | — | **PASS** (`RAM: 67,924 B`, `Flash: 1,934,755 B`, `[inject_version] Detected git tag: v0.3.0-beta.6`) |
| **Firmware Upload** | `upload-2026-12-20T15-26-32-464Z-74e68284.log` (boot capture `ee8fbd4f-a31e-4f26-b678-6e5ef19dd1be.log`) | `25 s` | **PASS** — `OTAUpdateManager` blessed app (`Security version updated: 0 -> 1`, `Active -> Golden` snapshot for 12 slots) |
| **LittleFS Upload** | `upload-2026-12-20T15-27-29-531Z-190ef190.log` (soak session `7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`) | `39 s` | **PASS** — `LittleFS (storage)` and `LittleFS (config)` mounted cleanly; `ConfigManifest` initialized 12 slots cleanly |

---

## 2. Boot Verification (`🟢 MEASURED`)

Verified from serial captures `ee8fbd4f-a31e-4f26-b678-6e5ef19dd1be.log` and `7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`:

- **Banner:** `Application: ESP32 App Foundation v0.3.0-beta.6 — Echenon — booting`
- **Config Slots (12):** `ConfigManager: beginAll() — loading config for 12 module(s)` (`echenon`, `mcp`, `ble`, `echenon_strava`, `echenon_intervals`, `echenon_wahoo`, `echenon_session`, `echenon_upload`, `time`, `ota`, `wifi`, `auth`)
- **Offline Operational Role (`#345` confirmed):** `PreconditionRole::Operational` entered `State → RUNNING` offline with zero Wi-Fi credentials.
- **Post-Boot Heap Report:**
  `Application: Heap report — free: 8587503 B  min-free: 8546604 B  dram_free: 201595 B  dram_max_block: 118784 B  psram_free: 8385928 B`
- **MCP Server:** `CalibrationModule: Registered MCP tools: echenon_get_telemetry, echenon_calibration, echenon_recalibration, echenon_upload_power_table, echenon_set_ftms_smoothing` (`MCPServer: MCP Server started with 30 tools (8 built-in)`)
- **BLE Stack (`BLEManager`):** Active with `HRMRepeater` (`0x180D`), `FTMSServer` (`0x1826`), and `DeviceInfoService` (`0x180A`), advertising (`adv_itvl_min=80 adv_itvl_max=80`, 50 ms)
- **Wi-Fi SoftAP & HTTP Server:** `WifiManager`: `No credentials found. Falling back to AP mode.` → Setup AP `'echenon'` online at `192.168.4.1`; `WebServerManager: HTTP server started on port 80` (`http=6, https=0, lwip=16`, 15 contributors)
- **OTA Worker:** `OTAUpdateManager: Creating OTA worker task (stack=16384 B, free DRAM=184831 B)`

---

## 3. 60-Second Stability Soak Telemetry (`7fa4a8f0-ce64-4f3c-af5b-a389ec404a46.log`)

Raw log lines:

```text
I (30842) Application: ♥ uptime=30s  free_heap=8329571B  dram=79387B  dram_min=47048B
I (60843) Application: ♥ uptime=60s  free_heap=8329571B  dram=79387B  dram_min=46740B
I (61754) DataManager: Worker stack high water mark: 10604 B free (of 12288)
```

| Metric | 30 s Sample | 60 s Sample | Floor / Target | Status |
|---|---:|---:|---|---|
| **Total Free Heap** | `8,329,571 B` | `8,329,571 B` | Stable (`0 B` drift) | **PASS** |
| **Free Internal DRAM** | `79,387 B` | `79,387 B` | `> 40 KB` steady | **PASS** |
| **DRAM Low-Water (`dram_min`)** | `47,048 B` | `46,740 B` | `>= 15 KB` floor (`3.1×` margin) | **PASS** |
| **DataManager Worker Stack HWM** | — | `10,604 B` free / `12,288 B` (`86.3%`) | Positive headroom | **PASS** |
| **Faults** | `0` crashes, `0` Guru Meditation panics, `0` WDT resets, `0` BLE queue drops | `0` crashes, `0` Guru Meditation panics, `0` WDT resets, `0` BLE queue drops | `0` | **PASS** |

---

## 4. Incremental Build Gotcha Observed (Honest Note)

> [!WARNING]
> **`esp_app_desc_t.version` Stale on Incremental Build:**
> Boot logs showed `app_init: App version: 0.3.0-beta.5` in `esp_app_desc_t.version` because `pio_build` ran incrementally without recompiling `esp_app_desc.c` after `.pio/ota_project_ver.cmake` changed from `0.3.0-beta.5` → `0.3.0-beta.6`, even though the `Application` banner correctly printed `v0.3.0-beta.6` (`[inject_version] Detected git tag: v0.3.0-beta.6`).
>
> **Required before `v1.0.0` release cut:** Run a **clean** build (`pio_clean` + `pio_build`) before cutting signed OTA binaries so Gate 3 `esp_app_desc_t.version` matches the release tag.

---

## 5. Summary & Remaining Owner-Gated Items

- **Bench Verification Verdict:** **PASS** — `v0.3.0-beta.6` (`70fd884`, identical C++ code to `80d7826`) flashed cleanly with LittleFS, blessed via `OTAUpdateManager` (`Security version updated: 0 -> 1`), entered `State → RUNNING` offline (`#345`), advertised BLE `0x180D`/`0x1826`/`0x180A`, served Setup AP HTTP on `192.168.4.1:80`, registered 30 MCP tools (5 Echenon), and completed a 60 s soak with zero faults and flat heap (`8,329,571 B`, `dram=79,387 B`, `dram_min=46,740 B`).
- **Separate Owner-Gated Release Steps:**
  1. Perform a clean build (`pio_clean` + `pio_build`) before cutting signed `v1.0.0` OTA binaries so `esp_app_desc_t.version` matches the release tag.
  2. Validate LAN HTTP, `echenon.local` mDNS, and signed OTA upgrade on the bike-installed `ex3-waveshare-nano` (`3C:0F:02:DE:72:24`, `<device-lan-ip>`, currently running `0.3.0-beta.5`).
