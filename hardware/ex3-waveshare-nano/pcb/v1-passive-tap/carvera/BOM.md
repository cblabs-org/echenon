# BOM — v1 Passive Tap (Carvera Air r2, `76 × 63 mm`)

Self-contained per-board parts list for one Carvera Air r2 PCB. For console jumper cables, see [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds). For supplier alternates and stock on hand, see [../../SOURCING.md](../../SOURCING.md).

| Designator | Part | Manufacturer / MPN | Mouser No. | Qty | Drill / Notes |
|---|---|---|---|---|---|
| `J1` (bike), `J2` (console) | 9-pin Molex SL header (`2.54 mm`, vertical, tin) | Molex `171971-0009` | `538-171971-0009` | 2 | `T2 = 1.00 mm` unplated, elongated pads |
| `J3` (knob), `J4` (console) | 3-pin JST XA header (**`2.50 mm`**, no boss) | JST `B03B-XASK-1(LF)(SN)` | `306-B03BXASK1LFSNP` | 2 | `T2 = 1.00 mm` unplated |
| `U1` socket (`J5`) | `1×15` female socket strip (`2.54 mm`, `8.5 mm` tall) | Samtec `SSW-115-01-F-S` | `200-SSW11501FS` | 2 | `T2 = 1.00 mm` unplated |
| `SW0` (header) | `1×2` vertical pin header (`2.54 mm`, tin) | Harwin `M20-9990246` | `855-M20-9990246` | 1 | `T2 = 1.00 mm` unplated |
| `SW0` (shunt) | Red `2.54 mm` jumper shunt with handle | Harwin `M7567-05` | `855-M7567-05` | 1 | Remove before plugging USB-C |
| `RS1–RS3` | `22 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FBF52-22K` | `603-MFR-25FBF52-22K` | 3 | `T1 = 0.90 mm` |
| `RS4–RS8` | `4.7 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FRF52-4K7` | `603-MFR-25FRF52-4K7` | 5 | `T1 = 0.90 mm` |
| `R1a`, `R2a` | `30 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FTF52-30K` | `603-MFR-25FTF52-30K` | 2 | `T1 = 0.90 mm` |
| `R1b`, `R2b` | `10 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FTF52-10K` | `603-MFR-25FTF52-10K` | 2 | `T1 = 0.90 mm`; **mounted upright** (`5.08 mm` spacing) |
| `D1` | `1N5819` 40 V 1 A Schottky (DO-41 axial) | Taiwan Semi `1N5819 A0G` *(alt: Vishay `1N5819-E3/54`)* | `821-1N5819A0G` | 1 | `T2 = 1.00 mm`; band = square pad (cathode to `VIN`) |
| `C1_1–C1_5` | `100 nF` X7R ceramic cap, radial | *(own stock)* | — | 5 | `T1 = 0.90 mm` |
| `U1` | Waveshare ESP32-S3-Nano | *(own stock)* | — | 1 | Seat only after pre-power checks |
| Stock | Single-sided copper-clad blank (`100 × 150 mm`) | *(own stock)* | — | 1 | |

### Mouser Quick-Order Block (1 Carvera r2 Board)

Paste into Mouser **Order Tools → Copy & Paste** (`Mouser No.|Qty`). Add jumper parts from [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds), plus `100 nF` caps, `U1`, and copper blank separately.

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
```
