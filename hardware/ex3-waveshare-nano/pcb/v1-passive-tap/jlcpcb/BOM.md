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
> The r2 (`60 × 48 mm`) JLCPCB PCB uses the exact footprints and PTH drills for all purchased Mouser order `41468570` through-hole parts: `1.09 mm` Molex SL (`J1/J2`), `0.95 mm` at exact `2.50 mm` pitch for JST XA (`J3/J4`), and `1.05 mm` for Samtec `SSW-115-01-F-S` (`U1`) and Harwin `M20-9990246` (`SW0`). Everything drops straight in with zero modifications.

| Designator | Part | Manufacturer / MPN | Mouser No. | Qty |
|---|---|---|---|---|
| `J1`, `J2` | 9-pin Molex SL header (`2.54 mm`, vertical, tin) | Molex `171971-0009` | `538-171971-0009` | 2 |
| `J3`, `J4` | 3-pin JST XA header (**`2.50 mm`**, no boss) | JST `B03B-XASK-1(LF)(SN)` | `306-B03BXASK1LFSNP` | 2 |
| `U1` socket (`J5`) | `1×15` female socket strip (`2.54 mm`, `8.5 mm` tall) | Samtec `SSW-115-01-F-S` | `200-SSW11501FS` | 2 |
| `SW0` (header) | `1×2` vertical pin header (`2.54 mm`, tin) | Harwin `M20-9990246` | `855-M20-9990246` | 1 |
| `SW0` (shunt) | Red `2.54 mm` jumper shunt with handle | Harwin `M7567-05` | `855-M7567-05` | 1 |
| `U1` | Waveshare ESP32-S3-Nano | *(own stock)* | — | 1 |

### Mouser Quick-Order Block (Bench-Finish Parts for 1 Board)

Paste into Mouser **Order Tools → Copy & Paste** (`Mouser No.|Qty`). Add jumper parts from [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds) and `U1` separately.

```text
538-171971-0009|2
306-B03BXASK1LFSNP|2
200-SSW11501FS|2
855-M20-9990246|1
855-M7567-05|1
```
