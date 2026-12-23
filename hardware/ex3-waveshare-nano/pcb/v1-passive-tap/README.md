# Echenon v1 — Passive Tap Hardware (`ex3-waveshare-nano`)

Non-destructive, inline pass-through tap board for the **Echelon EX-3** (`ECHEX-3` / `S1001O-A03` console PCB), built around the **Waveshare ESP32-S3-Nano** (`DR-1` frozen circuit; authoritative pin map in [`board.h`](../../board.h)).

> [!CAUTION]
> **Power Interlock (`SW0`): `+9 V VIN` OR `USB-C` — NEVER BOTH SIMULTANEOUSLY.**
> Always follow the flashing and operation checklist in [CIRCUIT_DESIGN.md](CIRCUIT_DESIGN.md) and [beta-build-guide.md](../../../../docs/beta-build-guide.md) before connecting USB-C or bike power.

---

## 1. Choose Your Build

All three builds implement the **exact same v1 electrical circuit** ([CIRCUIT_DESIGN.md](CIRCUIT_DESIGN.md)):

| Option | Folder | Best For | Current Status |
|---|---|---|---|
| **Breadboard / Stripboard** | [breadboard-stripboard/](breadboard-stripboard/README.md) | Proven hand-wired build without a CNC mill or factory PCB order | **Ride-proven** (`70 × 50 mm`) — currently installed & ride-tested on the EX-3 |
| **Carvera Air CNC (`B.Cu`)** | [carvera/](carvera/README.md) | Home-milled single-sided board using Molex SL + JST XA shrouded headers | **In fabrication / bench testing** (`r2`, `76 × 68 mm` — run [calibration-test/](carvera/calibration-test/README.md) first) |
| **JLCPCB 2-Layer SMD PCBA** | [jlcpcb/](jlcpcb/README.md) | Compact factory-populated SMD carrier (18 Basic SMDs; hand-solder headers only) | **KiCad design — not yet ordered or physically tested** (`r2`, `60 × 48 mm`, ERC/DRC clean) |

## 2. Shared v1 Documentation

- **[CIRCUIT_DESIGN.md](CIRCUIT_DESIGN.md)** — Canonical v1 architecture, teardown connector photos, complete `J1–J4` pin-map & wire-colour tables, Mermaid & ASCII schematics, **pre-power multimeter & live voltage checklist (`U1` unseated)**, and known v1 limitations.
- **[`docs/beta-build-guide.md`](../../../../docs/beta-build-guide.md)** — End-to-end flashing, captive-portal WiFi onboarding, first bike power-up, 4-point Calibration Wizard, and wireless OTA workflow.
- **[`../SOURCING.md`](../SOURCING.md)** — Supplier notes, drop-in alternates, and stock/build-capacity tracking (Mouser UK order `41468570`).

---

## 3. Console Jumper Cable Set (Shared by All v1 Builds)

You need **one jumper set per bike install**. The bike-frame 9-pin harness and resistance-knob 3-pin harness plug straight into `J1` and `J3`. These two female-to-female jumpers link **`J2` → Stock Console (9-pin)** and **`J4` → Stock Console (3-pin)**.

> [!IMPORTANT]
> Wire both jumpers **straight through, Pin 1 → Pin 1** (do not mirror). Both the stock console PCB header and your tap board's `J2`/`J4` headers are shrouded male headers.

| Cable | Manufacturer / MPN | Mouser No. | Qty per Set | Notes |
|---|---|---|---|---|
| **9-pin Molex SL jumper** | Molex `50-57-9409` (plug housing) | `538-50-57-9409` | 2 | Version G positive-latch housing |
| *(Option A — Zero Crimp)* | Molex `219680-1122` (150 mm F-F lead) | `538-219680-1122` | 9 | All black wire — insert one pin at a time (`1→1` .. `9→9`) |
| *(Option B — DIY Crimp)* | Molex `16-02-0102` (female crimp pin) | `538-16-02-0102` | 18 | Pair with `22–24 AWG` stranded wire (colour-coded recommended) |
| **3-pin JST XA jumper** | JST `XAP-03V-1` (plug housing) | `306-XAP-03V-1LPP` | 2 | Locking XA plug housing (not JST-XH) |
| | JST `SXA-001T-P0.6L` (female crimp pin) | `306-SXA-001T-P0.6L` | 6 | `22–28 AWG`; pair with `22–24 AWG` stranded wire |
| Hookup wire *(Option B & 3-pin)* | `22–24 AWG` stranded wire | *(own stock)* | ~1.5 m total | Recommended for colour-matching the stock harness |
