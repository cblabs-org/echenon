# BOM — v1 Passive Tap (Breadboard / Stripboard Prototype)

Self-contained parts list for one hand-wired `70 × 50 mm` perfboard/stripboard build. For supplier alternates and stock on hand, see [../../SOURCING.md](../../SOURCING.md). For console jumper cables, see [../README.md §3](../README.md#3-console-jumper-cable-set-shared-by-all-v1-builds).

| Ref | Component | Qty | Specification / Verified MPN | Mouser No. | Circuit Role |
|---|---|---|---|---|---|
| `U1` | Waveshare ESP32-S3-Nano | 1 | `ESP32-S3R8`, 16 MB Flash / 8 MB OPI PSRAM, onboard MP2322 `VIN` (6–21 V) | *(own stock)* | Main MCU (powered via `VIN` or `USB-C`, no external buck) |
| `J5` | `1×15` Female Socket Strips | 2 | Samtec `SSW-115-01-F-S` (`2.54 mm` pitch, `8.5 mm` tall) | `200-SSW11501FS` | Socket carrier so `U1` can be unseated for testing |
| `SW0` | `VIN` / `USB-C` Interlock | 1 | SPDT slide/toggle switch (≥ 1 A @ 12 V DC), **or** Harwin `M20-9990246` + `M7567-05` jumper | `855-M20-9990246`, `855-M7567-05` | Series disconnect on `J1-8` (`+9 V`) to `U1 VIN` (`VIN` OR `USB-C`, never both) |
| `D1` | `1N5819` Schottky Diode | 1 | Taiwan Semi `1N5819 A0G` (40 V 1 A DO-41; alt: Vishay `1N5819-E3/54`) | `821-1N5819A0G` | Reverse-current protection (`SW0` → `U1 VIN`, band toward `VIN`) |
| `RS1–RS3` | `22 kΩ` Resistor | 3 | Yageo `MFR-25FBF52-22K`, 1% metal film, 1/4 W axial | `603-MFR-25FBF52-22K` | High-Z series taps for potentiometer (`GPIO 1, 2, 3`) |
| `RS4–RS8` | `4.7 kΩ` Resistor | 5 | Yageo `MFR-25FRF52-4K7`, 1% metal film, 1/4 W axial | `603-MFR-25FRF52-4K7` | Series protection & RC filter input (`GPIO 4, 5, 8, 9, 10`) |
| `R1a, R2a` | `30 kΩ` Resistor | 2 | Yageo `MFR-25FTF52-30K`, 1% metal film, 1/4 W axial | `603-MFR-25FTF52-30K` | Upper leg of ÷4 motor-sense dividers (`GPIO 6, 7`) |
| `R1b, R2b` | `10 kΩ` Resistor | 2 | Yageo `MFR-25FTF52-10K`, 1% metal film, 1/4 W axial | `603-MFR-25FTF52-10K` | Lower leg to `GND` of ÷4 motor-sense dividers (`GPIO 6, 7`) |
| `C1_1–C1_5` | `100 nF` Ceramic Cap | 5 | `100 nF` (`0.1 µF`), X7R, ≥ 16 V, `2.54 mm` radial | *(own stock)* | Low-pass filter (~338 Hz) on **ESP32 GPIO side** of `RS4–RS8` to `GND` |
| `J1`, `J2` | 9-Pin Main Connector | 2 | Molex SL `171971-0009` (`2.54 mm` shrouded header) — *confirmed match for stock EX-3 loom (early docs called this JST-SM)* | `538-171971-0009` | Inline pass-through: bike frame (`J1`) ↔ console (`J2`) |
| `J3`, `J4` | 3-Pin Encoder Connector | 2 | HCTL `HC-XHB-3A` (`2.50 mm` XHB locking header; **NOT** JST XA or unlatched JST-XH; avoid `2.54 mm` `C68817`) — *note: 2.50 mm pitch is slightly tighter than 2.54 mm perfboard; widen outer holes slightly or use flying leads* | LCSC [`C3011963`](https://www.lcsc.com/product-detail/C3011963.html) *(not on Mouser)* | Inline pass-through: knob (`J3`) ↔ console (`J4`) |
| — | Perfboard & Wire | 1 | `70 × 50 mm` double-sided PTH FR-4 perfboard + `22 AWG` hookup wire | *(own stock)* | Carrier board fitting inside EX-3 console shell |
