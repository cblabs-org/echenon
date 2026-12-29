# v1 Passive Tap — Carvera Air CNC Board r2 (`76 × 68 mm`)

**100% single-sided bottom-copper (`B.Cu`)** through-hole KiCad 10 layout for the **Makera Carvera Air**, laid out around the purchased bench-finish parts (Mouser order `41468570`). Zero copper via rivets, zero double-sided board flips, and zero parts soldered beneath the Nano module.

> [!NOTE]
> **Build Status (`r2` — In Active Fabrication / Bench Testing):** Implements the identical DR-1 circuit as the ride-proven hand-wired prototype, currently undergoing Carvera Air milling and physical fit/bench testing. Review the previews and test the calibration coupon below before committing a full board.

> [!TIP]
> **Mill the calibration coupon first:** [`calibration-test/`](calibration-test/README.md) (`34 × 23 mm`) verifies V-bit isolation depth and `T2 = 1.00 mm` unplated fits for the XHB (`HC-XHB-3A`) pins, `0.64 mm` square posts, and `1N5819` leads before you commit a full board.

| Finished `B.Cu` | Finished Top | Populated Board 2 |
|---|---|---|
| <img src="photos/17_board2_finished_bottom.jpg" alt="Finished Board 2 bottom copper side" width="260" /> | <img src="photos/18_board2_finished_top.jpg" alt="Finished Board 2 top component side" width="260" /> | <img src="photos/19_board2_populated_soldered.jpg" alt="Populated Board 2 before seating U1" width="260" /> |
| <sub><em>2-pass Stage 5 + Stage 6 drilling</em></sub> | <sub><em>White UV paste silkscreen</em></sub> | <sub><em>Prototype `J3`/`J4` shown prior to `HC-XHB-3A` swap</em></sub> |

- **Circuit, pin map, schematics & pre-power multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Console jumper cables (shared by all v1 builds):** [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Bill of Materials:** [BOM.md](BOM.md)
- **Supplier notes & stock on hand:** [../../SOURCING.md](../../SOURCING.md)
- **Files:**
  - KiCad 10 Project: [`kicad/`](kicad/)
  - Ready-to-mill Gerbers & Drills ZIP: [`fab/echenon_v1_passive_tap_gerbers.zip`](fab/echenon_v1_passive_tap_gerbers.zip)
  - **Step-by-step Carvera Air Production Runbook:** [`RUNBOOK.md`](RUNBOOK.md)
  - **6 Staged Carvera Air `.nc` Files (`cam/`):**
    - [`cam/1_v1_TOP_dowels.nc`](cam/1_v1_TOP_dowels.nc) — `2 mm` alignment dowel pins (`T1`)
    - [`cam/2_v1_BOT_copper.nc`](cam/2_v1_BOT_copper.nc) — Clipper2 `1 mm` clearing (`T3`) + `0.2 mm 30°` V-bit isolation (`T2`), `Z-0.09 mm` (0 crossings verified)
    - [`cam/3a_v1_TOP_silk_paste.nc`](cam/3a_v1_TOP_silk_paste.nc) — Top laser silkscreen, white UV paste (`2.5% @ 80 mm/min × 3`, ~44 min)
    - [`cam/3b_v1_TOP_silk_etch.nc`](cam/3b_v1_TOP_silk_etch.nc) — Top laser silkscreen, direct green-mask micro-blister (`3.5% @ 100 mm/min × 1`, no paste, ~12 min)
    - [`cam/4a_v1_BOT_silk_paste.nc`](cam/4a_v1_BOT_silk_paste.nc) — Mirrored bottom laser silkscreen, white UV paste (`2.5% @ 80 mm/min × 3`, ~2.8 min)
    - [`cam/4b_v1_BOT_silk_etch.nc`](cam/4b_v1_BOT_silk_etch.nc) — Mirrored bottom laser silkscreen, direct green-mask micro-blister (`3.5% @ 100 mm/min × 1`, no paste, ~0.8 min)
    - [`cam/5_v1_BOT_mask.nc`](cam/5_v1_BOT_mask.nc) — UV solder-mask pad clearing (`T5`, re-runnable independently)
    - [`cam/6_v1_BOT_cut.nc`](cam/6_v1_BOT_cut.nc) — `0.9 mm` PCB drill (`T4`, 34 peck-drills to `Z-2.20 mm`) + `1 mm` corn bit (`T3`, 58 drills, M2.5 mounting holes & tabbed outline to `Z-2.00 mm`)
  - Makera Studio / CAM Projects: [`cam/echenon_v1_passive.mks`](cam/echenon_v1_passive.mks) *(legacy `.mkc` kept for archive)*
  - Printable Schematic PDF: [`previews/echenon_v1_passive_tap.pdf`](previews/echenon_v1_passive_tap.pdf)
  - Printable PCB Layout PDF: [`previews/echenon_v1_passive_tap_pcb.pdf`](previews/echenon_v1_passive_tap_pcb.pdf)
  - Mirrored `B.Cu` Sanity-Check SVG: [`previews/echenon_v1_passive_tap_bottom_copper.svg`](previews/echenon_v1_passive_tap_bottom_copper.svg)
  - Top View SVG: [`previews/echenon_v1_passive_tap_top_view.svg`](previews/echenon_v1_passive_tap_top_view.svg)
  - Bench & Calibration Photos (19-photo archive): [`photos/README.md`](photos/README.md)

---

## 1. Carvera Air CNC Design Rules

- **Copper Layer:** `B.Cu` only (no `F.Cu` tracks, no vias).
- **Minimum Track Width:** `0.50 mm` signals (`0.60–0.90 mm` for motor sense pass-throughs, `GND`, and `+9 V`).
- **Minimum Copper Clearance:** `0.45 mm` everywhere (sized for `0.2 mm 30°` V-bits with 2–3 isolation passes).
- **Standardized Tooling (Only 2 Drill Sizes):**
  - `T1 = 0.90 mm`: Axial resistors (`RS1–RS8`, `R1a/b`, `R2a/b`) and ceramic capacitors (`C1_1–C1_5`).
  - `T2 = 1.00 mm`: Samtec `SSW-115-01-F-S` Nano socket tails (`J5` / `U1`), Molex SL `171971-0009` (`J1/J2`) and XHB `HCTL HC-XHB-3A` (`J3/J4`, LCSC `C3011963`) header pins, `SW0` jumper header, and the `1N5819` diode (`D1`, DO-41 leads up to `0.86 mm`). The `0.64 mm` square posts (`0.905 mm` diagonal) are a snug fit in an unplated `1.00 mm` hole — prove it on [`calibration-test/`](calibration-test/README.md) first.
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

## 3. Carvera Air Production Runbook

Follow the complete shop-floor checklist in **[`RUNBOOK.md`](RUNBOOK.md)** — it covers stock setup, tool slot assignments (`T1`–`T5`, unique per physical bit and different from the calibration coupon!), Auto-Leveling `OFF`/`ON` rules per stage, off-machine green UV mask application, all 6 staged `.nc` files in [`cam/`](cam/), and troubleshooting.

To verify mirrored bottom-layer orientation visually before cutting, compare against:
- Coupon: [`calibration-test/previews/carvera_calibration_coupon_bottom_copper.svg`](calibration-test/previews/carvera_calibration_coupon_bottom_copper.svg)
- v1 r2 Board: [`previews/echenon_v1_passive_tap_bottom_copper.svg`](previews/echenon_v1_passive_tap_bottom_copper.svg) (**`SW0` on the RIGHT**, **`J1/J2` 9-pin bank on the TOP-LEFT**, **`J3/J4` 3-pin bank on the TOP-RIGHT**, and `ECHENON v1 r2 B.Cu` text readable left-to-right).

*(If ever re-exporting from scratch in Makera Studio, mirror all `B.Cu` / `B.Mask` / `Edge.Cuts` / `PTH.drl` layers horizontally across the stock centerline together before generating toolpaths.)*

---

## 4. Soldering & Pre-Power Verification

1. Visually inspect all isolation moats under bright light/magnifier and scrub lightly with Scotch-Brite/IPA to remove any copper burrs.
2. Solder lowest parts first: `RS1–RS8`, `R1a/b` & `R2a/b` (all flat at `10.16 mm`), `C1_1–C1_5`, `D1`, then `SW0` header, `J5` (`U1`) socket strips, and `J1–J4` shrouded headers.
3. With **`U1` still unseated**, run the full multimeter continuity, resistor/divider, and live `+9 V` checks in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated).
4. Proceed to [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md) to seat `U1`, flash firmware, calibrate, and commission on the EX-3.

---

## 5. Regenerating

```bash
# 1. Regenerate KiCad projects, Gerbers, drills & previews
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only coupon,carvera

# 2. Regenerate & geometrically verify all 6 Carvera Air .nc files (zero Makera Studio)
#    (requires tools/makera-pcb submodule with runtime deps installed once via `npm ci --omit=dev`)
node hardware/ex3-waveshare-nano/pcb/generate_carvera_cam.mjs --board v1-passive-tap
node hardware/ex3-waveshare-nano/pcb/generate_carvera_cam.mjs --board calibration-test
```

Board registration offsets, tool slots (`T1`–`T5`), depths, feeds, and verification thresholds live in [`../carvera_boards.json`](../carvera_boards.json). Pass `--out-dir <path>` for a dry run or `--verify-only` to audit existing `.nc` files.
