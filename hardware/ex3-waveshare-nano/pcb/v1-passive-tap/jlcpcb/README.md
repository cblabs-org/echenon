# v1 Passive Tap — JLCPCB 2-Layer SMD PCBA (`70 × 50 mm`)

2-layer FR-4 (`1.6 mm`, `F.Cu` + solid thermal-relieved `B.Cu` `GND` plane) **Hybrid SMD Carrier** implementing the identical DR-1 frozen v1 circuit. JLCPCB factory-populates all **18 SMD passives + Schottky diode** using **100% \$0-setup JLCPCB Basic Parts**, leaving only the through-hole headers/sockets (`J1–J4`, `SW0`, `U1` socket) for quick bench soldering.

> [!IMPORTANT]
> **Layout Status (r1 — pending Molex SL + JST XA update):** This PCB is still at the original `70 × 50 mm` pigtail-pad layout. Updating it to the purchased Molex SL `171971-0009` and JST XA `B03B-XASK-1(LF)(SN)` shrouded header footprints (and compacting the outline if desired) is queued behind validating the [Carvera r2 prototype](../carvera/README.md).

- **Circuit, pin map, schematics & pre-power multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Console jumper cables (shared by all v1 builds):** [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds)
- **Bill of Materials (18 SMD Basic parts + bench-finish parts):** [BOM.md](BOM.md)
- **Supplier notes & stock on hand:** [../../SOURCING.md](../../SOURCING.md)
- **Files:**
  - KiCad 10 Project: [`kicad/`](kicad/)
  - JLCPCB Gerber ZIP: [`fab/echenon_v1_passive_tap_jlcpcb_gerbers.zip`](fab/echenon_v1_passive_tap_jlcpcb_gerbers.zip)
  - JLCPCB BOM CSV: [`fab/echenon_v1_passive_tap_jlcpcb_bom.csv`](fab/echenon_v1_passive_tap_jlcpcb_bom.csv)
  - JLCPCB CPL (Pick-and-Place) CSV: [`fab/echenon_v1_passive_tap_jlcpcb_cpl.csv`](fab/echenon_v1_passive_tap_jlcpcb_cpl.csv)
  - 3D Top / Bottom Renders: [`previews/echenon_v1_passive_tap_jlcpcb_3d_top.png`](previews/echenon_v1_passive_tap_jlcpcb_3d_top.png) · [`previews/echenon_v1_passive_tap_jlcpcb_3d_bottom.png`](previews/echenon_v1_passive_tap_jlcpcb_3d_bottom.png)
  - Printable Schematic & PCB PDFs: [`previews/echenon_v1_passive_tap_jlcpcb.pdf`](previews/echenon_v1_passive_tap_jlcpcb.pdf) · [`previews/echenon_v1_passive_tap_jlcpcb_pcb.pdf`](previews/echenon_v1_passive_tap_jlcpcb_pcb.pdf)

---

## Board Features

- **2-Layer Signal Integrity:** Top-side (`F.Cu`) `0805`/`SMA` SMD placement over an unbroken thermal-relieved `B.Cu` `GND` plane with dedicated ground vias beside every `100 nF` RC filter capacitor (`C1_1–C1_5`) and `÷4` divider leg (`R1b`, `R2b`).
- **Optical & Mechanical Features:** 3 asymmetric `1.0 mm` optical fiducials (`FID1–FID3`, `>= 5 mm` from edges), 4 corner `M2.5` (`2.70 mm` NPTH) mounting holes (`MH1–MH4`), and (in r1) 3 `2.20 mm` NPTH zip-tie strain-relief holes (`SR1–SR3`). All 18 SMD components sit well inside JLCPCB's `5 mm` conveyor rail margin.

---

## JLCPCB Ordering Steps

1. Go to [jlcpcb.com](https://jlcpcb.com) → **Order Now** → upload [`fab/echenon_v1_passive_tap_jlcpcb_gerbers.zip`](fab/echenon_v1_passive_tap_jlcpcb_gerbers.zip).
2. Keep standard 2-layer defaults (`FR-4`, `2 Layers`, `1.6 mm` thickness, `1 oz` copper, `HASL (with lead)` or `LeadFree HASL` / `ENIG`, `5 pcs`).
3. Scroll down and toggle **PCB Assembly** → **ON**:
   - **PCBA Type:** `Economic`
   - **Assembly Side:** `Top Side`
   - **PCBA Qty:** `2` (or `5` to populate the entire batch)
4. Click **Next**, then upload:
   - **BOM File:** [`fab/echenon_v1_passive_tap_jlcpcb_bom.csv`](fab/echenon_v1_passive_tap_jlcpcb_bom.csv)
   - **CPL File:** [`fab/echenon_v1_passive_tap_jlcpcb_cpl.csv`](fab/echenon_v1_passive_tap_jlcpcb_cpl.csv)
5. **DFM / Polarity Sanity Check (10 seconds):** On JLCPCB's 2D/3D component placement preview, confirm that **`D1` (`SS14`)** has its cathode band facing **LEFT** over the **`K`** silkscreen bar (matching [`previews/echenon_v1_passive_tap_jlcpcb_3d_top.png`](previews/echenon_v1_passive_tap_jlcpcb_3d_top.png)). If a reel change ever flips `D1`, click `D1` in the preview and rotate `180°`.
6. **Bench Finish Upon Arrival (~5 minutes):** Solder the `2×15` `2.54 mm` female socket strips (`U1`), the `2-pin` `SW0` jumper header, and `J1–J4` headers/pigtails (see [BOM.md](BOM.md)). Run the unseated-`U1` checks in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated), then proceed to [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md).

---

## Regenerating

```bash
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only jlcpcb
```
