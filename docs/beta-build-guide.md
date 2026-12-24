# Echenon v1 Beta Hardware Build & Commissioning Guide (`ex3-waveshare-nano`)

**Commissioning hub for building, verifying, flashing, calibrating, and updating the Echenon v1 "Passive" Tap Board on the Echelon EX-3.**

All v1 circuit details, schematics, pin maps, BOMs, and board fabrication packages live under [`hardware/ex3-waveshare-nano/pcb/v1-passive-tap/`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/README.md). *For deep-dive circuit history, oscilloscope captures, and future v2 design notes, see [`hardware_specification.md`](hardware_specification.md) and [`ex3_specification.md`](ex3_specification.md). For authoritative firmware pin definitions, see [`../hardware/ex3-waveshare-nano/board.h`](../hardware/ex3-waveshare-nano/board.h).*

---

> [!IMPORTANT]
> ### 🛠️ Joining the v1 Beta Builder Programme
>
> We're looking for early **Echelon EX-3** owners to build, install, and ride-test the **v1 Passive Tap Board** (`ex3-waveshare-nano`).
>
> **Who should join the beta:**
> - You own an **Echelon EX-3** (`ECHEX-3` / `S1001O-A03` console PCB) and want open Bluetooth FTMS telemetry, physics-calibrated power, single-strap heart-rate relay, and automatic cloud ride uploads while continuing to use the stock console and Echelon app.
> - You're comfortable ordering or fabricating a small carrier board (via **JLCPCB 2-layer SMD PCBA**, **Carvera Air CNC**, or hand-wired **breadboard/stripboard**), crimping the inline console connectors, verifying continuity and voltages with a multimeter, and flashing an ESP32-S3 over USB-C using PlatformIO.
> - You're willing to share structured ride feedback, calibration curves, and diagnostic logs via [GitHub Issues](../CONTRIBUTING.md).

> [!CAUTION]
> ### ⚡ CRITICAL POWER INTERLOCK (`SW0`): `+9 V VIN` OR `USB-C` — NEVER BOTH SIMULTANEOUSLY
>
> The Echenon v1 Passive Tap Board powers the **Waveshare ESP32-S3-Nano** (`U1`) directly from the bike's `+9 V DC` supply line (`J1` Pin 8, White) via the board's onboard **MP2322 `VIN` (6–21 V)** switching regulator. **No external buck converter is used in v1.**
>
> Install `SW0` (a mechanical SPDT switch or a `2.54 mm` 2-pin jumper header with pull-handle shunt) in series with the `+9 V` `VIN` feed and follow this checklist so that **bike `+9 V VIN` and computer `USB-C` are NEVER connected at the same time**:
>
> #### Bench / USB-C Flashing Checklist (`VIN` OFF → `USB-C` ON)
> 1. **STOP** and verify the bike's 9 V wall adapter is unplugged **or** flip/remove `SW0` to the **USB / `VIN-OFF`** position (disconnecting `J1-8` `+9 V` from `U1 VIN`).
> 2. Verify with a multimeter that `U1 VIN` is isolated from `J1-8`.
> 3. **Only now** plug the USB-C cable from your computer into the Waveshare ESP32-S3-Nano.
>
> #### Bike Riding / Normal Operation Checklist (`USB-C` OFF → `VIN` ON)
> 1. **Unplug the USB-C cable completely** from the Waveshare ESP32-S3-Nano (`U1`).
> 2. Verify no USB cable is attached to `U1`.
> 3. Flip/fit `SW0` to the **BIKE / `VIN-ON`** position (connecting `J1-8` `+9 V` to `U1 VIN`) and plug in the bike's 9 V power adapter.

---

## 1. Choose & Build Your v1 Hardware

Pick whichever fabrication method matches your setup — all three build the exact same **DR-1 frozen v1 passive tap circuit**:

| Build Option | Guide & Fabrication Files | Per-Board BOM | Status |
|---|---|---|---|
| **Breadboard / Stripboard** | [`pcb/v1-passive-tap/breadboard-stripboard/`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/breadboard-stripboard/README.md) | [BOM](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/breadboard-stripboard/BOM.md) | **Ride-proven** (`70 × 50 mm` hand-wired prototype installed and ride-tested on the EX-3) |
| **Carvera Air CNC (`B.Cu`)** | [`pcb/v1-passive-tap/carvera/`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/carvera/README.md) *(mill [`calibration-test/`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/carvera/calibration-test/README.md) first)* | [BOM](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/carvera/BOM.md) | **In fabrication / bench testing** (`r2`, `76 × 68 mm`, Molex SL + JST XA shrouded headers) |
| **JLCPCB 2-Layer SMD PCBA** | [`pcb/v1-passive-tap/jlcpcb/`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/jlcpcb/README.md) | [BOM](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/jlcpcb/BOM.md) | **KiCad design — not yet ordered or physically tested** (`r2`, `60 × 48 mm`, 18 Basic SMDs + Molex SL & JST XA footprints; ERC/DRC clean) |

**Shared v1 hardware docs:**
- **Canonical Circuit Design, Pin Map, Schematics & Known v1 Limitations:** [`pcb/v1-passive-tap/CIRCUIT_DESIGN.md`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/CIRCUIT_DESIGN.md) (includes teardown connector photos, complete `J1–J4` wire-colour tables, Mermaid & ASCII schematics, and printable KiCad PDF links)
- **Console Jumper Cable Set (9-pin Molex SL + 3-pin JST XA):** [`pcb/v1-passive-tap/README.md §3`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Supplier Notes, Alternates & Stock On Hand:** [`pcb/SOURCING.md`](../hardware/ex3-waveshare-nano/pcb/SOURCING.md)

---

## 2. Pre-Power Gate (CRITICAL — Perform With `U1` Unseated!)

> [!WARNING]
> **Do NOT insert the Waveshare ESP32-S3-Nano (`U1`) into socket `J5` and do NOT connect the board to the bike until every check passes.** A misplaced `+9 V` wire on a `3.3 V` GPIO pin will permanently destroy the ESP32-S3 SoC.

Complete all four steps in **[`pcb/v1-passive-tap/CIRCUIT_DESIGN.md §4`](../hardware/ex3-waveshare-nano/pcb/v1-passive-tap/CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated)** before proceeding below:
1. Visual inspection (no bridges/whiskers, `C1` caps on ESP32 GPIO side, `D1` cathode toward `VIN`, reserved pins unconnected)
2. Unpowered continuity & isolation checks (`J1↔J2`, `J3↔J4`, adjacent pins, `VIN`/`3V3` to `GND`, `SW0` open/closed)
3. Tap resistor & divider DMM resistance table (`40 kΩ` / `30 kΩ` / `10 kΩ`, `22 kΩ`, `4.7 kΩ`, `100 nF`)
4. Live bike voltage check with `U1` still unseated (`0.00 V` on `VIN` with `SW0` open; `+8.5–9.5 V` closed; every GPIO `0.0–3.3 V`)

---

## 3. Initial USB-C Flash, WiFi Onboarding, Calibration & Wireless OTA

> [!TIP]
> **Initial Flash vs Routine Wireless OTA (`WITH_OTA` Enabled):** All web portal and `/ride` PWA assets are compiled directly into the firmware binary (PROGMEM) — no separate LittleFS (`uploadfs`) upload is needed; LittleFS auto-formats on first boot for ride storage and checkpoints. Use **USB-C with `SW0` in `USB / VIN-OFF`** for the initial flash and bench recovery. Once installed in the console housing, routine firmware updates run wirelessly over **signed HTTPS Pull-OTA** or **Dedicated OTA Maintenance Boot portal upload** (`http://echenon.local` → **System** tab) — no need to reopen the console or unplug bike power.

### 3.1 Flash Firmware Over USB-C

1. **Confirm `SW0` is in the `USB / VIN-OFF` position** (or the board is completely unplugged from the bike harness).
2. Seat the **Waveshare ESP32-S3-Nano (`U1`)** into the `J5` female headers, carefully matching the USB-C end and silkscreen labels (`VIN`, `GND`, `A0`–`A3`, `D2`–`D7`).
3. Connect `U1` to your computer via a data-capable USB-C cable.
4. Flash using **either** a prebuilt factory binary (fastest — no PlatformIO needed) **or** by building from source:
   - **Option A — Prebuilt Factory Binary (Browser WebSerial or `esptool`):**
     Download `firmware-ex3-waveshare-nano.factory.bin` (which bundles the ESP32-S3 bootloader, custom 16 MB dual-OTA partition table, `otadata`, and application firmware) from [GitHub Releases](https://github.com/cblabs-org/echenon/releases). *(Note: the smaller `firmware-ex3-waveshare-nano.bin` release asset is the app-only OTA image for boards already running Echenon's partition table — brand-new boards require `.factory.bin` flashed at offset `0x0`.)*
     - **In your browser (Chrome or Edge, no CLI install):** Open [Espressif ESPTool-JS](https://espressif.github.io/esptool-js/) (or [Adafruit WebSerial ESPTool](https://adafruit.github.io/Adafruit_WebSerial_ESPTool/)), click **Connect**, select your ESP32-S3 USB port, set **Flash Address** to `0x0`, choose `firmware-ex3-waveshare-nano.factory.bin`, and click **Program**.
     - **Or via `esptool` CLI:**
       ```bash
       esptool --chip esp32s3 --port <SERIAL_PORT> --baud 460800 write_flash -z 0x0 firmware-ex3-waveshare-nano.factory.bin
       ```
   - **Option B — Build & Flash from Source (PlatformIO):**
     From the repository root (cloned with `--recurse-submodules`), build and upload for the `ex3-waveshare-nano` target:
     ```bash
     pio run -e ex3-waveshare-nano -t upload
     ```
   - *(Optional)* If the board does not enter bootloader mode automatically on first flash, hold the onboard **`B` (BOOT / GPIO 0)** button while tapping **`R` (RST)**, release `B`, run the flash, and press `R` once complete.

### 3.2 Captive Portal WiFi Onboarding & Portal Authentication

1. On first boot (with no saved WiFi credentials), Echenon starts a WPA2/open provisioning access point named **`Echenon`** (or `Echenon-XXXX`).
2. Connect your phone, tablet, or laptop to the **`Echenon`** WiFi network and open **`http://192.168.4.1`** in your browser (or follow the captive portal prompt).
3. Select your 2.4 GHz home WiFi network, enter the passphrase, and save.
4. Once connected to your LAN, the device is reachable via mDNS at **`http://echenon.local`** (or its DHCP IP address).
5. Open **`http://echenon.local`** and configure your portal administrator password when prompted (`AuthManager` protects all configuration, calibration, and ride management endpoints).

### 3.3 First Bike Power-Up & Live Signal Verification

1. **Unplug the USB-C cable completely from `U1`.**
2. Connect `J1 ↔ J2` and `J3 ↔ J4` inline inside the EX-3 console housing.
3. Flip/fit `SW0` to **BIKE / `VIN-ON`** and plug in the bike's 9 V wall adapter.
4. Open **`http://echenon.local`** and check the live telemetry against expected bench readings ([`hardware_specification.md` §5.8](hardware_specification.md#58-test-points)):
   - **Cadence (`GPIO 5`):** Reads `0 RPM` at rest (`~3.3 V` idle); spinning the pedals produces clean RPM readings (`~0.17 V` on reed switch closure).
   - **Resistance Knob & Wiper (`GPIO 1, 8, 9`):** Turning the red handlebar knob causes the stock console to drive the motor (`GPIO 6 / 7` show brief `~0.73–0.74 V` divided pulses during drive) and the potentiometer wiper (`GPIO 1`) moves smoothly between **Level 1 (`~130 mV` / ~159 ADC counts)** and **Level 32 (`~1070 mV` / ~1321 ADC counts)**.
   - **Monitor Taps:** `GPIO 2` (`Yellow`) reads `~0 V`, `GPIO 3` (`Green`) reads `~1.66–1.67 V`, `GPIO 4` (`Grey`) reads `~0 V`, and `GPIO 10` (`Orange` encoder VCC) reads a steady `~3.3 V`.

| Inline Bike Installation (Powered via `+9 V`) | Live `/ride` Cockpit & Portal Dashboard |
|---|---|
| <img src="assets/stripboard-installed-live.jpg" alt="Hand-wired Echenon v1 stripboard prototype plugged inline live into the EX-3 console with glowing ESP32-S3 LEDs" width="320" /> | <img src="assets/ride-and-portal-split.png" alt="Echenon dark-mode /ride PWA cockpit alongside the web portal dashboard" width="460" /> |

### 3.4 Running the 4-Point Calibration Wizard

Because every EX-3 actuator cam and potentiometer exhibits slight mechanical offset tolerances, run the built-in **Calibration Wizard** before your first training ride:

1. Navigate to **`http://echenon.local`** and open the **Echenon / Calibration** tab.
2. Start the **Calibration Wizard**:
   - Turn the resistance knob all the way down to **minimum stop (Level 1)** until the console beeps/stops driving, then click **Record Level 1**.
   - Advance to the prompted intermediate checkpoints (e.g., **Level 10**, **Level 20**) and **maximum stop (Level 32)**, waiting for the motor to settle at each point before clicking **Record**.
3. Click **Save Calibration**. Your calibration curve is persisted to NVS/LittleFS (`ConfigManager`) and immediately applied to `PowerEngine` for both the `/ride` dashboard and **BLE FTMS (`0x1826`)** broadcasts (Zwift, TrainerRoad, Xert EBC, Wahoo SYSTM).

<p align="center">
  <img src="assets/portal-calibration.png" alt="Echenon web portal System Level Mapping calibration wizard showing all 32 resistance levels calibrated" width="380" />
  <br />
  <sub><em>The <strong>System → Level Mapping</strong> tab after calibrating all 32 EX-3 resistance levels.</em></sub>
</p>

### 3.5 Wireless OTA Updates & Maintainer Signing Workflow

Echenon enables production signed OTA (`WITH_OTA`, `SECURITY_VERSION=1`, `CONFIG_BOOTLOADER_APP_ROLLBACK_ENABLE=y`) and offline-capable BLE (`PreconditionRole::Operational` — FTMS & HR relay operate even without WiFi STA) on `cblabs-org/esp32-app-foundation` **`4513fcc640f0007a7a6c27b2b50b678cf4d82af0`** (`v1.0.2-dev.3-1-g4513fcc6`, target commit for **`v1.0.2-beta.1`**, not yet tagged on `origin`):

- **Signed HTTPS Pull-OTA:** By default, Echenon checks `https://raw.githubusercontent.com/cblabs-org/echenon/main/manifest.json` daily at `03:00` (`autoCheck = true`, `checkOnBoot = false`), deferring automatically if a ride session is `ACTIVE`/`PAUSED`, cadence is `> 0 RPM`, or cloud uploads are pending (`#226`). You can also trigger an on-demand check and install from **`http://echenon.local` → System**.
- **Manual Portal Upload (Dedicated OTA Maintenance Boot & `.sig`-First Contract):** Direct `POST /api/ota/upload` while in `BootMode::Normal` is rejected pre-body with **`HTTP 409`** (`ota_boot_required`, `NormalBootUploadRejectHandler`). To flash a locally signed build over Wi-Fi, click **Upload Firmware** on the **System** tab (`POST /api/ota {"action":"prepareUpload"}`). Echenon reboots into `BootMode::OtaMaintenance` (BLE disabled, `+93 KB` internal DRAM headroom, `120 s` upload window) and accepts multipart uploads to `POST /api/ota/upload` **`.sig`-first**: when scripting with `curl`, pass the 256-byte RSA-2048 `.sig` part **before** the `.bin` part (`-F "signature=@firmware-ex3-waveshare-nano.sig" -F "firmware=@firmware-ex3-waveshare-nano.bin"`). `OTAUpdateManager::handleSignedUpload` matches parts by filename extension (`.sig` / `.bin`) and validates signature presence/length (`256` bytes) plus image magic byte (`0xE9`) before `Update.begin()` — sending `.bin` first, omitting `.sig`, wrong signature length, or bad magic returns **`HTTP 400`**; invalid signatures fail closed (**`HTTP 403`**) and auto-return to normal operation. Newly flashed images are blessed (`markAppValid()`) strictly on a healthy `BootMode::Normal` boot and can be reverted via predecessor-verified rollback (`"ota_rollback"` NVS metadata storing SHA-256, `project_name`, and `SECURITY_VERSION`, validated with `esp_image_verify`, triggered with `confirm: "ROLLBACK"`).
- **USB-C Recovery:** Keep `SW0` and the USB-C port accessible if you ever need to erase flash or recover a board on the bench — always set `SW0` to **USB / `VIN-OFF`** before attaching USB-C.
- **Maintainer RSA-2048 Signing (`deploy_release.py`):** Clean-build the tagged firmware (`pio run -e ex3-waveshare-nano -t clean && pio run -e ex3-waveshare-nano`), clear stale assets in `./release/`, and publish signed artifacts with `framework/scripts/deploy_release.py --local --private-key private_key.pem --boards ex3-waveshare-nano --repo cblabs-org/echenon` (matching public key in `include/publicKey.hpp`). Pass `--passphrase-env <VAR>` for non-interactive key-manager signing, or omit it for an interactive OpenSSL prompt. After pushing `manifest.json` to `main`, allow up to `300 s` for `raw.githubusercontent.com` Fastly CDN propagation before triggering an OTA check. Track 3 end-to-end OTA evidence is recorded in [`measurements/phase3/evidence/pr23-ota-e2e-verification.md`](measurements/phase3/evidence/pr23-ota-e2e-verification.md).
