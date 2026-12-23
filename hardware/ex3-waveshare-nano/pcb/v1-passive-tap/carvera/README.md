# v1 Passive Tap — Carvera Air CNC Board r2 (`76 × 68 mm`)

**100% single-sided bottom-copper (`B.Cu`)** through-hole KiCad 10 layout for the **Makera Carvera Air**, laid out around the purchased bench-finish parts (Mouser order `41468570`). Zero copper via rivets, zero double-sided board flips, and zero parts soldered beneath the Nano module.

> [!NOTE]
> **Build Status (`r2` — In Active Fabrication / Bench Testing):** Implements the identical DR-1 circuit as the ride-proven hand-wired prototype, currently undergoing Carvera Air milling and physical fit/bench testing. Review the previews and test the calibration coupon below before committing a full board.

> [!TIP]
> **Mill the calibration coupon first:** [`calibration-test/`](calibration-test/README.md) (`34 × 23 mm`) verifies V-bit isolation depth and `T2 = 1.00 mm` unplated fits for the JST XA pins, `0.64 mm` square posts, and `1N5819` leads before you commit a full board.

- **Circuit, pin map, schematics & pre-power multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Console jumper cables (shared by all v1 builds):** [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Bill of Materials:** [BOM.md](BOM.md)
- **Supplier notes & stock on hand:** [../../SOURCING.md](../../SOURCING.md)
- **Files:**
  - KiCad 10 Project: [`kicad/`](kicad/)
  - Ready-to-mill Gerbers & Drills ZIP: [`fab/echenon_v1_passive_tap_gerbers.zip`](fab/echenon_v1_passive_tap_gerbers.zip)
  - Makera CAM Project: [`cam/echenon_v1_passive.mkc`](cam/echenon_v1_passive.mkc) *(⚠️ **old r1 `70 × 50 mm` layout** — re-create from the r2 Gerbers in `fab/` before milling; `cam/` is never wiped by `generate_pcbs.py`)*
  - Printable Schematic PDF: [`previews/echenon_v1_passive_tap.pdf`](previews/echenon_v1_passive_tap.pdf)
  - Printable PCB Layout PDF: [`previews/echenon_v1_passive_tap_pcb.pdf`](previews/echenon_v1_passive_tap_pcb.pdf)
  - Mirrored `B.Cu` Sanity-Check SVG: [`previews/echenon_v1_passive_tap_bottom_copper.svg`](previews/echenon_v1_passive_tap_bottom_copper.svg)
  - Top View SVG: [`previews/echenon_v1_passive_tap_top_view.svg`](previews/echenon_v1_passive_tap_top_view.svg)

---

## 1. Carvera Air CNC Design Rules

- **Copper Layer:** `B.Cu` only (no `F.Cu` tracks, no vias).
- **Minimum Track Width:** `0.50 mm` signals (`0.60–0.90 mm` for motor sense pass-throughs, `GND`, and `+9 V`).
- **Minimum Copper Clearance:** `0.45 mm` everywhere (sized for `0.2 mm 30°` V-bits with 2–3 isolation passes).
- **Standardized Tooling (Only 2 Drill Sizes):**
  - `T1 = 0.90 mm`: Axial resistors (`RS1–RS8`, `R1a/b`, `R2a/b`) and ceramic capacitors (`C1_1–C1_5`).
  - `T2 = 1.00 mm`: Samtec `SSW-115-01-F-S` Nano socket tails (`J5` / `U1`), Molex SL `171971-0009` (`J1/J2`) and JST XA `B03B-XASK-1` (`J3/J4`) header pins, `SW0` jumper header, and the `1N5819` diode (`D1`, DO-41 leads up to `0.86 mm`). The `0.64 mm` square posts (`0.905 mm` diagonal) are a snug fit in an unplated `1.00 mm` hole — prove it on [`calibration-test/`](calibration-test/README.md) first.
  - `0.80 mm` corn endmill (`Edge.Cuts`): Board perimeter and corner `M2.5` mounting holes (`2.70 mm` dia) — milled automatically on the contour pass with zero extra drill bits.

---

## 2. r2 Placement & Assembly Notes

- **Connector rows `11 mm` apart:** Console row on top (`J4`, `J2`), bike row below (`J3`, `J1`), leaving a `~4.2–4.4 mm` gap between shrouds for thumb access to the latches. Pass-through traces stay straight on `B.Cu`. Pads are elongated (`1.75 × 3.0 mm`) across the row to resist pad lift when unplugging from an unplated board.
- **Pin 1 markings:** Square pad + small circle mark pin 1 on every header. Plugs are keyed and only mate one way — before milling, verify with the real bike harnesses that harness wire 1 lands on header pin 1.
- **Nano keep-out:** Nothing is soldered under the Nano module (`45 × 17.8 mm` outline on silkscreen). `C1_2`, `C1_1`, and `D1` sit in a column just past the Nano's far end.
- **`SW0` `VIN` jumper (left of USB-C end):** Fit the red handled shunt for bike `+9 V`; **remove it before plugging USB-C** (silkscreen warning under the Nano). It is a procedural interlock, not a physical blocker — the USB-C port sits `~12–14 mm` above the board, higher than the shunt.
- **All 12 axial resistors mount flat at `10.16 mm` spacing** (`RS1–RS8`, `R1a/b`, `R2a/b`) — sized for Yageo `MFR-25` 1/4 W bodies (`6.3 ± 0.5 mm`) with clean lead bends.
- **`D1` (`1N5819` Schottky diode):** Bridges vertically over the bottom `A0–A3` tracks (`Pad 1` square cathode toward `U1 VIN`, `Pad 2` round anode toward `SW0`). Match the silver/white cathode band to the square pad!
- **Reserved pins left unconnected:** `U1` `D8` (`GPIO 17`), `D1/TX1` (`GPIO 43`), `D0/RX0` (`GPIO 44`).
- **Off-board schematic blocks:** [`previews/echenon_v1_passive_tap.pdf`](previews/echenon_v1_passive_tap.pdf) uses KiCad 10 IEC symbols plus dashed off-board EX-3 bike and console reference blocks (`M1`, `RV1`, `SW_CAD1`, `PS1`, `ENC1`, `CON1`) excluded from PCB/BOM.

---

## 3. Makera CAM & Carvera Air Production Runbook

### Step 1: Stock Setup
1. Secure a clean **single-sided copper-clad blank (`100 × 150 mm`)** **copper-side UP** onto your Carvera Air wasteboard/sub-spoiler using flat double-sided tape across the full underside (essential so the board does not vibrate or lift during V-bit isolation).
2. Register the lower-left corner against the L-bracket origin.
3. Put **bit collars** on your 4 tools (matching your Makera PCB Fabrication Pack):
   - **Isolation:** `1/8"` `0.2 mm 30°` V-bit (or `0.1 mm 60°` V-bit)
   - **Drill 1:** `0.90 mm` PCB drill bit
   - **Drill 2:** `1.00 mm` PCB drill bit
   - **Contour / Cutout:** `0.80 mm` corn endmill

### Step 2: Import & Mirror in Makera CAM (CRITICAL FOR SINGLE-SIDED `B.Cu`)
1. Open **Makera CAM** → create a **3-Axis Project**.
2. Click **Import PCB** and select the unzipped Gerbers + `.drl` files from `fab/` (or `calibration-test/fab/`): `*-bottom_layer.gbl`, `*-B_Mask.gbs`, `*-Edge_Cuts.gm1`, `*-PTH.drl`.
3. **CRITICAL — Mirror Together Before Generating Toolpaths:**
   - Standard KiCad `B.Cu` Gerbers and `.drl` files are exported in **top-down X-ray coordinates**, whereas your single-sided copper blank sits **copper-side UP** on the Carvera bed.
   - Select **all imported PCB layers together** (`B.Cu`, `B.Mask`, `Edge.Cuts`, `PTH.drl`) → **Adjust Object → Mirror (Horizontal / across Y-axis around Stock Center)**.
   - **Visual Sanity Check (Do Not Skip!):** Compare Makera CAM against the mirrored preview SVG:
     - Coupon: [`calibration-test/previews/carvera_calibration_coupon_bottom_copper.svg`](calibration-test/previews/carvera_calibration_coupon_bottom_copper.svg)
     - v1 r2 Board: [`previews/echenon_v1_passive_tap_bottom_copper.svg`](previews/echenon_v1_passive_tap_bottom_copper.svg) (**`SW0` on the RIGHT**, **`J1/J2` 9-pin bank on the TOP-LEFT**, **`J3/J4` 3-pin bank on the TOP-RIGHT**, and `ECHENON v1 r2 B.Cu` text readable left-to-right).

### Step 3: Toolpaths & Milling Parameters
1. **Isolation Routing (`*-bottom_layer.gbl`):**
   - Bit: `0.2 mm 30°` V-bit (`12,000–13,000 RPM`, feed `150–250 mm/min`, plunge `60 mm/min`).
   - Cut depth: `-0.08 mm` to `-0.10 mm` (`1 oz` copper is `0.035 mm` thick).
   - Isolation passes: **2–3 passes** (`~0.25–0.35 mm` total moat width; `0.45 mm` minimum DRC clearance gives plenty of margin).
2. **Drilling (`*-PTH.drl`):**
   - `T1 = 0.90 mm` (`10,000 RPM`, plunge `120–150 mm/min`, depth `-1.85 mm` for `1.5 mm` FR-4/FR-1 blank).
   - `T2 = 1.00 mm` (same speed/feed/depth).
3. **Contour & Mounting Holes (`*-Edge_Cuts.gm1`):**
   - Bit: `0.80 mm` corn endmill (`10,000–12,000 RPM`, `2–3` step-downs to `-1.85 mm` depth, feed `150–200 mm/min`).
   - Add **4 small holding tabs** (`1.5 mm` wide × `0.6 mm` high) on the outer board rectangle (not inside the mounting-hole circles).

### Step 4: Carvera Controller Execution & Safety
1. Enable **Auto-Leveling (`G32` wireless Z-probe mesh)** across the PCB bounding box (e.g. `5 × 4` or `7 × 5` grid points) before cutting traces.
2. Follow **Carvera Controller** prompts during **`M6` Quick Tool Changes** (each bit swap automatically runs the tool-length offset setter).
3. **Dust Safety (especially for FR-4 blanks):** Keep the Carvera Air enclosure closed and run vacuum extraction throughout the cut. Wear an N95/P100 mask when opening the lid, **never** use compressed air, and wipe clean with a damp paper towel or IPA wipe.
4. *(Optional)* **UV Solder Mask (final bike board only):** Skip UV mask on your first test board for easy probing. For the final bike-installed board, roll a thin coat of UV solder mask onto the copper side, cure under a `365 nm` lamp, and run Makera CAM's pad-clearing pass from `*-B_Mask.gbs`.

---

## 4. Soldering & Pre-Power Verification

1. Visually inspect all isolation moats under bright light/magnifier and scrub lightly with Scotch-Brite/IPA to remove any copper burrs.
2. Solder lowest parts first: `RS1–RS8`, `R1a/b` & `R2a/b` (all flat at `10.16 mm`), `C1_1–C1_5`, `D1`, then `SW0` header, `J5` (`U1`) socket strips, and `J1–J4` shrouded headers.
3. With **`U1` still unseated**, run the full multimeter continuity, resistor/divider, and live `+9 V` checks in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated).
4. Proceed to [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md) to seat `U1`, flash firmware, calibrate, and commission on the EX-3.

---

## 5. Regenerating

```bash
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only coupon,carvera
```
