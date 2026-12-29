# BOM — v1 Passive Tap (Carvera Air r2, `76 × 68 mm`)

Self-contained per-board parts list for one Carvera Air r2 PCB. For console jumper cables, see [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds). For supplier alternates and stock on hand, see [../../SOURCING.md](../../SOURCING.md).

| Designator | Part | Manufacturer / MPN | Mouser No. | Qty | Drill / Notes |
|---|---|---|---|---|---|
| `J1` (bike), `J2` (console) | 9-pin Molex SL header (`2.54 mm`, vertical, tin) | Molex `171971-0009` | `538-171971-0009` | 2 | `T2 = 1.00 mm` unplated, elongated pads |
| `J3` (knob), `J4` (console) | 3-pin XHB locking header (`2.50 mm`) | HCTL `HC-XHB-3A` | LCSC [`C3011963`](https://www.lcsc.com/product-detail/C3011963.html) *(not on Mouser)* | 2 | `T2 = 1.00 mm` unplated; drop-in on `2.50 mm` footprint (**NOT** JST XA or unlatched JST-XH; avoid `2.54 mm` `C68817`) |
| `U1` socket (`J5`) | `1×15` female socket strip (`2.54 mm`, `8.5 mm` tall) | Samtec `SSW-115-01-F-S` | `200-SSW11501FS` | 2 | `T2 = 1.00 mm` unplated |
| `SW0` (header) | `1×2` vertical pin header (`2.54 mm`, tin) | Harwin `M20-9990246` | `855-M20-9990246` | 1 | `T2 = 1.00 mm` unplated |
| `SW0` (shunt) | Red `2.54 mm` jumper shunt with handle | Harwin `M7567-05` | `855-M7567-05` | 1 | Remove before plugging USB-C |
| `RS1–RS3` | `22 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FBF52-22K` | `603-MFR-25FBF52-22K` | 3 | `T1 = 0.90 mm` |
| `RS4–RS8` | `4.7 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FRF52-4K7` | `603-MFR-25FRF52-4K7` | 5 | `T1 = 0.90 mm` |
| `R1a`, `R2a` | `30 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FTF52-30K` | `603-MFR-25FTF52-30K` | 2 | `T1 = 0.90 mm` |
| `R1b`, `R2b` | `10 kΩ` 1% 1/4 W axial metal film | Yageo `MFR-25FTF52-10K` | `603-MFR-25FTF52-10K` | 2 | `T1 = 0.90 mm`; flat mount (`10.16 mm`) |
| `D1` | `1N5819` 40 V 1 A Schottky (DO-41 axial) | Taiwan Semi `1N5819 A0G` *(alt: Vishay `1N5819-E3/54`)* | `821-1N5819A0G` | 1 | `T2 = 1.00 mm`; band = square pad (cathode to `VIN`) |
| `C1_1–C1_5` | `100 nF` X7R ceramic cap, radial | *(own stock)* | — | 5 | `T1 = 0.90 mm` |
| `U1` | Waveshare ESP32-S3-Nano | *(own stock)* | — | 1 | Seat only after pre-power checks |
| Stock | Single-sided copper-clad blank (`100 × 150 mm`) | *(own stock)* | — | 1 | |

### Mouser Quick-Order Block (1 Carvera r2 Board)

Paste into Mouser **Order Tools → Copy & Paste** (`Mouser No.|Qty`). Add jumper parts from [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds), plus `100 nF` caps, `U1`, and copper blank separately.

```text
538-171971-0009|2
200-SSW11501FS|2
855-M20-9990246|1
855-M7567-05|1
603-MFR-25FBF52-22K|3
603-MFR-25FRF52-4K7|5
603-MFR-25FTF52-30K|2
603-MFR-25FTF52-10K|2
821-1N5819A0G|1
```

### LCSC / XHB Order Block (3-Pin Encoder Connector)

Mouser, RS, and Farnell do **not** stock latched `XHB`. Order exact **`2.50 mm`** parts from LCSC (ships to UK ~4–7 days) — avoid `BOOMELE XHB-3A` (`C68817`, `2.54 mm` pitch):

```text
C3011963|2   # HCTL HC-XHB-3A — 3-pin vertical locking header (J3, J4 on PCB)
C5124196|2   # HCTL HC-XHB-3Y — 3-pin plug housing (console jumper; white: C20417832)
C20417845|6  # HCTL HC-XHB-T-05 — 22-28 AWG crimp contacts (or 22-30 AWG: C5124210)
```

*(Alternate all-in-one 10-set 3P straight `XHB` kits, China dispatch to UK: [eBay UK](https://www.ebay.co.uk/itm/354357293562?var=623755806955) · [AliExpress 1](https://www.aliexpress.com/item/1005009346117463.html) · [AliExpress 2](https://www.aliexpress.com/item/1005010784659647.html) — see [../../SOURCING.md](../../SOURCING.md).)*
