# BOM — v1 Passive Tap (JLCPCB 2-Layer SMD PCBA)

Self-contained parts list for one JLCPCB PCBA board. For console jumper cables, see [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds). For supplier alternates and stock on hand, see [../../SOURCING.md](../../SOURCING.md).

## Part 1 — Factory-Assembled SMDs (JLCPCB Economic PCBA, All Basic Parts)

\$0 feeder setup fees. Must match [`fab/echenon_v1_passive_tap_jlcpcb_bom.csv`](fab/echenon_v1_passive_tap_jlcpcb_bom.csv) (18 parts total).

| Designators | Value / Spec | Package | MPN | JLCPCB / LCSC # | Tier | Qty |
|---|---|---|---|---|---|---|
| `RS4–RS8` | `4.7 kΩ` ±1% 1/8 W | `0805` | `0805W8F4701T5E` | **`C17673`** | Basic | 5 |
| `R1b, R2b` | `10 kΩ` ±1% 1/8 W | `0805` | `0805W8F1002T5E` | **`C17414`** | Basic | 2 |
| `RS1–RS3` | `22 kΩ` ±1% 1/8 W | `0805` | `0805W8F2202T5E` | **`C17560`** | Basic | 3 |
| `R1a, R2a` | `30 kΩ` ±1% 1/8 W | `0805` | `0805W8F3002T5E` | **`C17621`** | Basic | 2 |
| `C1_1–C1_5` | `100 nF` 50 V X7R | `0805` | `CL21B104KBCNNNC` | **`C49678`** | Basic | 5 |
| `D1` | `SS14` 40 V 1 A Schottky | `SMA (DO-214AC)` | `SS14` | **`C2480`** | Basic | 1 |

## Part 2 — Bench-Finish Through-Hole Parts (Hand-Soldered on Arrival)

> [!NOTE]
> The r2 (`60 × 48 mm`) JLCPCB PCB uses the exact footprints and PTH drills for the bench-finish through-hole parts: `1.09 mm` Molex SL (`J1/J2`), `0.95 mm` at exact `2.50 mm` pitch for **XHB (`J3/J4`, HCTL `HC-XHB-3A`, LCSC `C3011963`)**, and `1.05 mm` for Samtec `SSW-115-01-F-S` (`U1`) and Harwin `M20-9990246` (`SW0`). `HC-XHB-3A` (`0.64 mm` square pins, `10.0 × 5.8 mm` body) drops straight into the existing `2.50 mm` footprint with zero modifications (**NOT** JST XA or unlatched JST-XH).

| Designator | Part | Manufacturer / MPN | Supplier / Part No. | Qty |
|---|---|---|---|---|
| `J1`, `J2` | 9-pin Molex SL header (`2.54 mm`, vertical, tin) | Molex `171971-0009` | Mouser `538-171971-0009` | 2 |
| `J3`, `J4` | 3-pin XHB locking header (**`2.50 mm`**) | HCTL `HC-XHB-3A` | LCSC [`C3011963`](https://www.lcsc.com/product-detail/C3011963.html) *(also on JLCPCB/LCSC; not on Mouser)* | 2 |
| `U1` socket (`J5`) | `1×15` female socket strip (`2.54 mm`, `8.5 mm` tall) | Samtec `SSW-115-01-F-S` | Mouser `200-SSW11501FS` | 2 |
| `SW0` (header) | `1×2` vertical pin header (`2.54 mm`, tin) | Harwin `M20-9990246` | Mouser `855-M20-9990246` | 1 |
| `SW0` (shunt) | Red `2.54 mm` jumper shunt with handle | Harwin `M7567-05` | Mouser `855-M7567-05` | 1 |
| `U1` | Waveshare ESP32-S3-Nano | *(own stock)* | — | 1 |

### Mouser Quick-Order Block (Bench-Finish Parts for 1 Board)

Paste into Mouser **Order Tools → Copy & Paste** (`Mouser No.|Qty`). Order `J3`/`J4` (`HC-XHB-3A`) from LCSC below, and add jumper parts from [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds) and `U1` separately.

```text
538-171971-0009|2
200-SSW11501FS|2
855-M20-9990246|1
855-M7567-05|1
```

### LCSC / XHB Order Note (3-Pin Encoder Connector)

Mouser, RS, and Farnell do **not** stock latched `XHB`. Order exact **`2.50 mm`** parts from LCSC (avoid `BOOMELE XHB-3A` `C68817`, `2.54 mm` pitch):

```text
C3011963|2   # HCTL HC-XHB-3A — 3-pin vertical locking header (J3, J4 on PCB)
C5124196|2   # HCTL HC-XHB-3Y — 3-pin plug housing (console jumper; white: C20417832)
C20417845|6  # HCTL HC-XHB-T-05 — 22-28 AWG crimp contacts (or 22-30 AWG: C5124210)
```

*(See [../../SOURCING.md](../../SOURCING.md) for eBay UK / AliExpress 3P straight `XHB` kit alternates.)*
