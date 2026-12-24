<div align="center">

<img src="docs/assets/echenon-icon-512.png" alt="Echenon" width="88" />

# Echenon

**Unlock your Echelon EX-3 — open Bluetooth power, cadence, heart-rate relay, and automatic cloud sync without cutting a single wire.**

[![Release](https://img.shields.io/badge/version-v1%20release%20candidate-blue.svg)](CHANGELOG.md)
[![License](https://img.shields.io/badge/license-Apache%202.0-blue.svg)](LICENSE)
[![Target](https://img.shields.io/badge/hardware-Waveshare%20ESP32--S3--Nano-teal.svg)](docs/beta-build-guide.md)
[![Bike](https://img.shields.io/badge/bike-Echelon%20EX--3-success.svg)](docs/ex3_specification.md)

[Why Echenon](#why-echenon) · [Features](#what-you-get) · [Become a Beta Builder](#become-a-v1-beta-builder) · [Roadmap](#v1-scope--v2-roadmap) · [Documentation](#documentation)

<br />

<img src="docs/assets/hero-xert-echelon-split.png" alt="Xert EBC and Echelon Fit running side by side during a live ride with matching watts and heart rate" width="100%" />

<sub><em>Real ride, side by side: <strong>Xert EBC</strong> reading <strong>132 W</strong> and <strong>131 BPM</strong> over standard Bluetooth FTMS while the official <strong>Echelon app</strong> runs simultaneously beside it at <strong>133 W</strong> and <strong>131 BPM</strong>.</em></sub>

</div>

---

## Why Echenon?

The Echelon EX-3 is great hardware trapped behind a closed Bluetooth protocol. Connecting it to Zwift, TrainerRoad, MyWhoosh, Xert, or a Garmin head unit usually means babysitting a separate phone bridge app — and fighting over the bike's single Bluetooth connection and heart-rate strap.

**Echenon takes a different approach.** It is a small, open-source board that plugs inline inside your EX-3 console, turns on automatically with the bike, and opens up real-time power, cadence, heart rate, and cloud ride uploads over industry-standard Bluetooth **FTMS**.

| What Makes It Different | Why It Matters |
|---|---|
| **Works *with* your Echelon app** | In v1, the stock console and Echelon app keep interpreting the red resistance knob and running your classes normally, while Echenon silently reads the internal sensors and broadcasts open Bluetooth FTMS alongside them — zero Bluetooth conflicts. |
| **Lives inside the bike** | Runs on a compact ESP32-S3 powered directly by the bike. No phone or laptop bridge app to launch, keep awake, or reconnect before every ride. |
| **Zero cut wires, 100% reversible** | Plugs inline between factory connectors. Unplug the harness and your EX-3 is back to 100% stock. |
| **Offline-ready, cloud-synced** | Bluetooth telemetry, heart-rate relay, and ride recording start immediately at boot even without Wi-Fi, then sync automatically once you're back online. |

---

## What You Get

### Open Bluetooth Power & Cadence (FTMS)
Broadcasts standard Bluetooth **Indoor Bike Data (`FTMS 0x1826`)** — watts (with configurable smoothing), cadence, resistance level (1–32), virtual speed, and heart rate — to **Zwift, MyWhoosh, TrainerRoad, Xert EBC, Wahoo SYSTM, and Garmin head units**. Up to three apps or devices can listen simultaneously.

### Single-Strap Heart Rate Relay
Many optical armbands (including the Echelon Beat) only allow one Bluetooth connection at a time. Echenon pairs directly to your heart-rate strap and **re-broadcasts it everywhere at once** — into the official Echelon app, into your FTMS training apps, and into every recorded ride.

<p align="center">
  <img src="docs/assets/hr-relay-echelon-modal.png" alt="Echenon Bluetooth tab alongside the Echelon Heart Rate Monitors dialog showing Echenon-7226 connected" width="96%" />
  <br />
  <sub><em>Echenon's Bluetooth tab (left) relaying your heart-rate strap so <strong>Echenon-7226</strong> appears as a connected heart-rate monitor right inside the official Echelon app (right).</em></sub>
</p>

### Physics-Calibrated Power
Instead of rough lookup guesses, Echenon computes watts from first principles using the EX-3's magnetic eddy-current brake physics (**R² = 0.9995** across a 320-point empirical sweep), plus Peloton (`0–100`) braking-curve equivalence and virtual road speed. A built-in **4-point Calibration Wizard** accounts for your bike's individual potentiometer tolerances, and power tuning lets you fit reference readings or upload a custom CSV power table.

### Built-In Ride Cockpit (`/ride`) & Web Portal
Open `http://echenon.local/ride` on a phone or tablet for a clean, dark-mode **installable PWA** designed for split-screen riding — showing live **RPM, Watts, km/h, BPM, Resistance Level, and elapsed time**, with auto-start, pause/resume/stop controls, and recent ride history. Visit `http://echenon.local` for the password-protected **web portal** covering calibration, Bluetooth pairing, connected apps, ride history, diagnostics, and firmware updates.

<p align="center">
  <img src="docs/assets/ride-and-portal-split.png" alt="Echenon dark-mode /ride PWA cockpit alongside the web portal dashboard" width="96%" />
  <br />
  <sub><em>The dark-mode <code>/ride</code> PWA cockpit (left) and Echenon web portal dashboard (right) showing live telemetry, session controls, and Strava / Intervals.icu sync links.</em></sub>
</p>

### Automatic Ride Recording & Cloud Sync
Just start pedalling. Echenon starts recording automatically, saves periodic crash-recovery checkpoints in case the bike is unplugged mid-session, and pushes completed `.tcx.gz` activities automatically to **Strava**, **Intervals.icu**, and **Wahoo Cloud**. Optional on-device ride storage lets you keep a local archive with CSV and TCX downloads.

### Signed Wireless Updates & Automation
Once installed inside the console, routine firmware updates run right from your browser over Wi-Fi — with cryptographic signature verification, automatic rollback protection, and active-ride deferral so an update never interrupts a workout. For power users and home automation, Echenon also exposes a structured **MCP (`/api/mcp`)** JSON-RPC interface.

---

## Become a v1 Beta Builder

We're inviting early **Echelon EX-3** owners to build, install, and ride-test the **v1 Passive Tap Board** (`~USD $25–$35` in parts, including the Waveshare ESP32-S3-Nano and inline connectors).

| Ride-Proven Board & Pigtails | Plugged Inline Live on EX-3 | Compact JLCPCB SMD Design (WIP) |
|---|---|---|
| <img src="docs/assets/stripboard-pigtails.jpg" alt="Hand-wired Echenon v1 stripboard prototype with full inline 9-pin and 3-pin console pigtails" width="320" /> | <img src="docs/assets/stripboard-installed-live.jpg" alt="Hand-wired Echenon v1 stripboard prototype plugged inline live into the Echelon EX-3 with glowing ESP32-S3 LEDs" width="320" /> | <img src="hardware/ex3-waveshare-nano/pcb/v1-passive-tap/jlcpcb/previews/echenon_v1_passive_tap_jlcpcb_3d_top.png" alt="3D render of the Echenon v1 Passive Tap PCB" width="340" /> |
| <sub><em>Hand-wired prototype with complete inline console pigtails ([close-up](docs/assets/stripboard-closeup.jpg)).</em></sub> | <sub><em>Running live inline on the EX-3 (zero cut factory wires).</em></sub> | <sub><em>60 × 48 mm JLCPCB 2-layer SMD design (ERC/DRC-clean, awaiting first test order).</em></sub> |

### Three Ways to Build It

All three options implement the exact same **DR-1 frozen v1 passive tap circuit**:

| Option | Size | Current Status | Best For | Guide |
|---|---|---|---|---|
| **Breadboard / Stripboard** | `70 × 50 mm` | **Ride-proven** *(installed & tested on EX-3)* | Proven hand-wired build you can test today | [`pcb/v1-passive-tap/breadboard-stripboard/`](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/breadboard-stripboard/README.md) |
| **Carvera Air CNC** | `76 × 68 mm` | **In fabrication / bench testing** | Milling your own single-sided board at home | [`pcb/v1-passive-tap/carvera/`](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/carvera/README.md) |
| **JLCPCB 2-Layer SMD PCBA** | `60 × 48 mm` | **KiCad design — not yet ordered or physically tested** | Compact factory-populated SMD carrier *(review/test fab welcome)* | [`pcb/v1-passive-tap/jlcpcb/`](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/jlcpcb/README.md) |

### From Box to First Ride in 4 Steps

1. **Order or build your v1 Passive Tap board** and complete the pre-power checks.
2. **Flash the firmware** (the web portal & `/ride` PWA are built directly into the firmware binary) to the Waveshare ESP32-S3-Nano over USB-C.
3. **Plug inline inside the EX-3 console housing** — zero cut factory wires.
4. **Join your Wi-Fi, run the 4-point Calibration Wizard**, pair your heart-rate strap and apps, and ride!

👉 **Start here:** Read the [**v1 Beta Builder Guide (`docs/beta-build-guide.md`)**](docs/beta-build-guide.md) for beta expectations, the mandatory power-safety interlock checklist, full BOM, schematics, flashing instructions, calibration, and wireless OTA.

💬 **Join the beta & share feedback:**
- **DIY builders & PCB/KiCad reviewers:** Check in, share calibration curves, or review the `r2` layouts in [**Discussion #11**](https://github.com/cblabs-org/echenon/discussions/11) (or file bug reports via [**`CONTRIBUTING.md`**](CONTRIBUTING.md)).
- **Interested in a small prebuilt board batch?** Register non-binding interest before the first JLCPCB test order in [**Discussion #12**](https://github.com/cblabs-org/echenon/discussions/12).

---

## v1 Scope & v2 Roadmap

- **v1 Passive Tap *(Available Now)*:** Read-only inline sensor tap. Because the stock EX-3 console and Echelon app still interpret the red handlebar knob and drive the resistance motor in v1, keep using the Echelon app during rides while Echenon broadcasts open FTMS telemetry, relays heart rate, and syncs rides. *(Best practice: return the knob to **Level 1** before unplugging power, as stock EX-3 consoles can misindex if powered off at high resistance.)*
- **v2 Active Intercept *(Planned)*:** Adds direct motor control for true **ERG mode** (FTMS Control Point), heart-rate-zone auto-resistance, and standalone riding without the stock console or Echelon app.
- **Bike Compatibility:** Verified on the **Echelon EX-3** (`ECHEX-3` / `S1001O-A03` console PCB). Other Echelon Connect models (`EX-1`, `EX-4s`, `EX-5`, `Sport`) may share similar harness pinouts but are currently untested — hardware reports and pull requests are welcome!

---

## Documentation

### For Beta Builders & Riders

| Document | Description |
|---|---|
| [**`docs/beta-build-guide.md`**](docs/beta-build-guide.md) | **Start Here:** Beta programme overview, power-safety checklist, build selector, flashing, calibration & OTA guide |
| [**`hardware/ex3-waveshare-nano/pcb/`**](hardware/ex3-waveshare-nano/pcb/README.md) | PCB fabrication files, BOMs, connector cables & circuit design ([v1 Circuit Design](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/CIRCUIT_DESIGN.md) · [JLCPCB SMD](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/jlcpcb/README.md) · [Carvera CNC](hardware/ex3-waveshare-nano/pcb/v1-passive-tap/carvera/README.md)) |
| [**`docs/data-sinks.md`**](docs/data-sinks.md) | Cloud sync setup guide for Strava, Intervals.icu, and Wahoo Cloud |
| [**`docs/run-data-persistence.md`**](docs/run-data-persistence.md) | Optional on-device ride storage and CSV/TCX export |
| [**`docs/use_case_analysis.md`**](docs/use_case_analysis.md) | Supported riding scenarios across Echelon classes, FTMS training apps, and future v2 modes |
| [**`CONTRIBUTING.md`**](CONTRIBUTING.md) | Reporting issues, privacy/secret-scrubbing checklist, build environments & developer workflow |
| [**`CHANGELOG.md`**](CHANGELOG.md) | Release history and capability summary |
| [**`LICENSE`**](LICENSE) | Apache License 2.0 and third-party MIT attribution notices |

### Engineering & Reference

| Document | Description |
|---|---|
| [**`SPEC.md`**](SPEC.md) | Canonical Echenon system & firmware specification (v1 Passive & provisional v2 Active architecture) |
| [**`docs/hardware_specification.md`**](docs/hardware_specification.md) | Detailed circuit engineering reference, oscilloscope evidence, impedance analysis & v2 design notes |
| [**`docs/ex3_specification.md`**](docs/ex3_specification.md) | Echelon EX-3 stock hardware teardown, connector pinouts, actuator cam & sensor profiles |
| [**`docs/power-physics-model.md`**](docs/power-physics-model.md) | First-principles derivation & 320-point empirical verification of the eddy-current power model |
| [**`docs/diagnostics.md`**](docs/diagnostics.md) | On-device diagnostic event log and REST API reference |
| [**`docs/measurements/README.md`**](docs/measurements/README.md) | Empirical test provenance across Phases 0–4 & 7, including power sweep datasets and hardware soak reports |
