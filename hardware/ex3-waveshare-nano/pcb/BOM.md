# Echenon PCB Bills of Materials (canonical)

This is the single source of truth for what each build needs and which exact part to buy. It covers the purchased bench-finish parts (Mouser UK order `41468570`, 17 Dec 2026), the parts JLCPCB assembles, and the items you supply yourself. Designators match [generate_pcbs.py](generate_pcbs.py) and the KiCad projects. Prices are ex-VAT as paid.

| BOM | Build | Section |
|---|---|---|
| A | Carvera calibration coupon v2 (`34 × 20 mm`) | [§1](#1-bom-a--carvera-calibration-coupon-v2) |
| B | Carvera `v1-passive-tap` r2 board (`76 × 63 mm`) | [§2](#2-bom-b--carvera-v1-passive-tap-r2-board) |
| C | JLCPCB `v1-passive-tap-jlcpcb` (SMD PCBA + bench finish) | [§3](#3-bom-c--jlcpcb-v1-passive-tap-jlcpcb) |
| D | Console jumper cable set (one per bike install) | [§4](#4-bom-d--console-jumper-cable-set) |
| — | Stock on hand and how many builds it covers | [§5](#5-stock-on-hand-and-build-capacity) |

---

## Master part list

| Key | Manufacturer / MPN | Mouser No. | Description | Used in |
|---|---|---|---|---|
| `SL-HDR` | Molex `171971-0009` | `538-171971-0009` | SL 9-pin vertical shrouded header, 2.54 mm, matte tin, LCP | B, C (`J1`, `J2`) |
| `SL-HSG` | Molex `50-57-9409` | `538-50-57-9409` | SL 9-pin crimp housing, Version G positive latch | D |
| `SL-LEAD` | Molex `219680-1122` | `538-219680-1122` | SL F-F pre-crimped lead, 150 mm, 24 AWG, tin | D (zero-crimp option) |
| `SL-CRIMP` | Molex `16-02-0102` | `538-16-02-0102` | SL female crimp terminal, 22–24 AWG, tin | D (crimp option) |
| `XA-HDR` | JST `B03B-XASK-1(LF)(SN)` | `306-B03BXASK1LFSNP` | XA 3-pin vertical header, **2.50 mm**, no boss | B, C (`J3`, `J4`) |
| `XA-HSG` | JST `XAP-03V-1` | `306-XAP-03V-1LPP` | XA 3-pin plug housing | D |
| `XA-CRIMP` | JST `SXA-001T-P0.6L` | `306-SXA-001T-P0.6L` | XA crimp contact, 22–28 AWG | D |
| `NANO-SKT` | Samtec `SSW-115-01-F-S` | `200-SSW11501FS` | 1×15 socket strip, 2.54 mm, 8.5 mm tall, 0.64 mm square tails | B, C (`U1` / `J5`) |
| `SW0-HDR` | Harwin `M20-9990246` | `855-M20-9990246` | 1×2 vertical pin header, 2.54 mm, tin | B, C (`SW0`) |
| `SW0-SHUNT` | Harwin `M7567-05` | `855-M7567-05` | Red 2.54 mm jumper shunt with handle | B, C (`SW0`) |
| `R-4K7` | Yageo `MFR-25FRF52-4K7` | `603-MFR-25FRF52-4K7` | 4.7 kΩ 1% 1/4 W axial metal film | B (`RS4–RS8`) |
| `R-10K` | Yageo `MFR-25FTF52-10K` | `603-MFR-25FTF52-10K` | 10 kΩ 1% 1/4 W axial metal film | A (`R_DIV2`), B (`R1b`, `R2b`) |
| `R-22K` | Yageo `MFR-25FBF52-22K` | `603-MFR-25FBF52-22K` | 22 kΩ 1% 1/4 W axial metal film | B (`RS1–RS3`) |
| `R-30K` | Yageo `MFR-25FTF52-30K` | `603-MFR-25FTF52-30K` | 30 kΩ 1% 1/4 W axial metal film | A (`R_DIV1`), B (`R1a`, `R2a`) |
| `D-1N5819` | Taiwan Semi `1N5819 A0G` | `821-1N5819A0G` | 40 V 1 A Schottky, DO-41 axial | B (`D1`) |
| `C-100N` | *(own stock)* | — | 100 nF ceramic, radial | A (`C_FILT1`), B (`C1_1–C1_5`) |
| `MCU` | Waveshare ESP32-S3-Nano | — | ESP32-S3R8, 16 MB flash / 8 MB PSRAM | B, C (`U1`) |
| `BLANK` | *(own stock)* | — | Single-sided copper-clad blank, 100 × 150 mm | A, B |
| `WIRE` | *(own stock)* | — | 22–24 AWG stranded hookup wire | D (crimp options) |

> [!NOTE]
> Mouser lists `1N5819 A0G` as "Verify Status with Factory / not recommended for new design". That's fine for prototypes. For future reorders, any `1N5819` DO-41 part (e.g. Vishay `1N5819-E3/54`, Mouser `78-1N5819-E3/54`) is a drop-in replacement; the board drills its leads at 1.00 mm.

---

## 1. BOM A — Carvera calibration coupon v2

| Designator | Key | Qty | Notes |
|---|---|---|---|
| `R_DIV1` | `R-30K` | 1 | 0.90 mm holes |
| `R_DIV2` | `R-10K` | 1 | 0.90 mm holes |
| `C_FILT1` | `C-100N` | 1 | |
| `J_LOOM1`, `J_TEST1` | — | — | Bare pads, nothing to solder |
| Fit-test `XA` | `XA-HDR` | (1) | Test fit only. Reusable, don't solder |
| Fit-test `SQ` | `SL-HDR` / `NANO-SKT` / `SW0-HDR` | (1 each) | Test fit only |
| Fit-test `DO41` | `D-1N5819` | (1) | Test fit only |
| — | `BLANK` | corner of 1 | |

## 2. BOM B — Carvera `v1-passive-tap` r2 board

Per board:

| Designator | Key | Qty | Notes |
|---|---|---|---|
| `J1` (bike), `J2` (console) | `SL-HDR` | 2 | T2 1.00 mm unplated, elongated pads |
| `J3` (knob), `J4` (console) | `XA-HDR` | 2 | 2.50 mm pitch |
| `U1` socket (`J5`) | `NANO-SKT` | 2 | |
| `SW0` | `SW0-HDR` + `SW0-SHUNT` | 1 + 1 | Remove the shunt before plugging USB-C |
| `RS1`, `RS2`, `RS3` | `R-22K` | 3 | |
| `RS4`–`RS8` | `R-4K7` | 5 | |
| `R1a`, `R2a` | `R-30K` | 2 | |
| `R1b`, `R2b` | `R-10K` | 2 | Mounted upright (5.08 mm spacing) |
| `C1_1`–`C1_5` | `C-100N` | 5 | |
| `D1` | `D-1N5819` | 1 | Band = square pad (cathode to `VIN`) |
| `U1` | `MCU` | 1 | |
| — | `BLANK` | 1 | |

## 3. BOM C — JLCPCB `v1-passive-tap-jlcpcb`

> [!IMPORTANT]
> The JLCPCB layout has **not yet been updated** to the purchased connector footprints; that's the next step after the Carvera prototype is proven. The part choices below stand, but the layout doesn't match them yet.

**C1 — assembled by JLCPCB (Economic PCBA, all Basic parts, per board).** This must match `gerbers/v1-passive-tap-jlcpcb/*_bom.csv` (18 parts).

| Designators | Value | Package | MPN | LCSC | Qty |
|---|---|---|---|---|---|
| `RS4–RS8` | 4.7 kΩ 1% | 0805 | `0805W8F4701T5E` | `C17673` | 5 |
| `R1b`, `R2b` | 10 kΩ 1% | 0805 | `0805W8F1002T5E` | `C17414` | 2 |
| `RS1–RS3` | 22 kΩ 1% | 0805 | `0805W8F2202T5E` | `C17560` | 3 |
| `R1a`, `R2a` | 30 kΩ 1% | 0805 | `0805W8F3002T5E` | `C17621` | 2 |
| `C1_1–C1_5` | 100 nF 50 V X7R | 0805 | `CL21B104KBCNNNC` | `C49678` | 5 |
| `D1` | SS14 40 V 1 A | SMA | `SS14` | `C2480` | 1 |

**C2 — soldered by hand when the boards arrive (per board):**

| Designator | Key | Qty |
|---|---|---|
| `J1`, `J2` | `SL-HDR` | 2 |
| `J3`, `J4` | `XA-HDR` | 2 |
| `U1` socket | `NANO-SKT` | 2 |
| `SW0` | `SW0-HDR` + `SW0-SHUNT` | 1 + 1 |
| `U1` | `MCU` | 1 |

## 4. BOM D — Console jumper cable set

You need one set per bike install. The bike-frame 9-pin harness and the knob 3-pin harness plug straight into `J1` and `J3`. The jumpers link `J2` and `J4` back to the stock console's headers. Both jumpers are wired **pin 1 → pin 1**.

| Cable | Part | Qty per cable |
|---|---|---|
| 9-pin console jumper | `SL-HSG` | 2 |
| | `SL-LEAD` (zero crimp), **or** `SL-CRIMP` + `WIRE` | 9 leads, **or** 18 crimps + 9 wires |
| 3-pin console jumper | `XA-HSG` | 2 |
| | `XA-CRIMP` + `WIRE` | 6 crimps + 3 wires |

---

## 5. Stock on hand and build capacity

Bought in order `41468570` (total £66.46 ex-VAT, free delivery). "Builds covered" assumes no spares are lost.

| Key | Ordered | Per board (B or C) | Boards covered | Line total |
|---|---|---|---|---|
| `SL-HDR` | 10 | 2 | **5** | £12.10 |
| `XA-HDR` | 10 | 2 | **5** | £1.30 |
| `NANO-SKT` | 12 | 2 | 6 | £16.32 |
| `SW0-HDR` | 10 | 1 | 10 | £0.60 |
| `SW0-SHUNT` | 10 | 1 | 10 | £2.77 |
| `R-22K` | 25 | 3 (B only) | 8 | £0.60 |
| `R-4K7` | 50 | 5 (B only) | 10 | £1.20 |
| `R-30K` | 25 | 2 + 1 per coupon | 8 boards + coupons | £0.60 |
| `R-10K` | 25 | 2 + 1 per coupon | 8 boards + coupons | £0.60 |
| `D-1N5819` | 10 | 1 (B only) | 10 | £2.00 |
| `C-100N` | own stock | 5 + 1 per coupon | count your drawer (~30 for 5 boards + coupons) | — |

| Key | Ordered | Per jumper set | Sets covered | Line total |
|---|---|---|---|---|
| `SL-HSG` | 10 | 2 | 5 | £4.87 |
| `SL-LEAD` | 20 | 9 | 2 zero-crimp 9-pin cables | £18.00 |
| `SL-CRIMP` | 50 | 18 | +2 crimped 9-pin cables | £3.85 |
| `XA-HSG` | 10 | 2 | 5 | £0.60 |
| `XA-CRIMP` | 50 | 6 | 8 | £1.05 |

**Overall limit: 5 boards** (Carvera and/or JLCPCB, any mix), set by `SL-HDR` and `XA-HDR`. You also have enough for **4 complete 9-pin jumpers** (2 zero-crimp + 2 crimped) and 5 3-pin jumpers.

### Mouser reorder block (one board + one jumper set)

Paste into Mouser **Order Tools → Copy & Paste** (`Mouser No.|Qty`). Add `C-100N`, `MCU` and the board separately.

```text
538-171971-0009|2
306-B03BXASK1LFSNP|2
200-SSW11501FS|2
855-M20-9990246|1
855-M7567-05|1
603-MFR-25FBF52-22K|3
603-MFR-25FRF52-4K7|5
603-MFR-25FTF52-30K|2
603-MFR-25FTF52-10K|2
821-1N5819A0G|1
538-50-57-9409|2
538-219680-1122|9
306-XAP-03V-1LPP|2
306-SXA-001T-P0.6L|6
```
