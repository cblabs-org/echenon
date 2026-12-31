# Echenon Hardware Sourcing & Stock On Hand

Supplier notes, verified alternates, and personal procurement inventory for the Echenon `ex3-waveshare-nano` builds. Per-build part lists live in each board's own `BOM.md` (and console jumper cables in [v1-passive-tap/README.md](v1-passive-tap/README.md)).

---

## 1. Supplier Notes & Drop-In Alternates

| Part | Selected MPN / Mouser No. | Note / Alternate |
|---|---|---|
| **Schottky Diode (`D1`, axial)** | Taiwan Semi `1N5819 A0G` (`821-1N5819A0G`) | Mouser's automated **Design Risk** column flags this specific ammo-pack SKU as *"Verify Status with Factory / not recommended for new design"* and `Pb Free: No` (EU RoHS Exemption 7(a) internal die solder). It is electrically fine and active for prototypes. For future reorders, any DO-41 `1N5819` (e.g. Vishay `1N5819-E3/54`, Mouser `78-1N5819-E3/54`) is a direct drop-in — the Carvera r2 board drills `D1` at `1.00 mm`. |
| **9-Pin Connector (`J1`, `J2`)** | Molex SL `171971-0009` (`538-171971-0009`) | Matte-tin LCP vertical shrouded header (`2.54 mm` pitch). Matches the tin-plated `50-57-9409` jumper contacts (`219680-1122` / `16-02-0102`) to avoid gold-to-tin fretting corrosion. Footprint-identical to gold `70543-0008`. |
| **3-Pin Connector (`J3`, `J4`)** | **XHB `2.50 mm` locking** — HCTL `HC-XHB-3A` (`LCSC` [`C3011963`](https://www.lcsc.com/product-detail/C3011963.html)) | **Exact `2.50 mm` pitch** vertical header with central locking buckle (`0.64 mm` square posts, `10.0 × 5.8 × 7.0 mm` body; cross-refs: Konnra `KR2502`/`YH2.5`, DLL `TJC3B`, `FG-XHB`, cross-mateable with Yeonho `SMW250`/`SMH250`). **Drop-in replacement** on existing Carvera (`1.00 mm`) & JLCPCB (`0.95 mm`) `J3`/`J4` footprints — no PCB re-mill needed. **Avoid `BOOMELE XHB-3A` (`C68817`)**, whose datasheet specifies `2.54 mm` pitch. **NOT `JST XA`** (extra outer corner rails/feet collide with the EX-3 socket/plug) and **NOT unlatched `JST XH`** (`B3B-XH-A` / `XHP-3`, friction-fit only). Jumper cable parts: housing **HCTL `HC-XHB-3Y`** ([`C5124196`](https://www.lcsc.com/product-detail/C5124196.html); white `HC-XHB-3Y-05` [`C20417832`](https://www.lcsc.com/product-detail/C20417832.html); alt `FG-XHB-3Y` `C54529763`), crimp pins **HCTL `HC-XHB-T-05`** ([`C20417845`](https://www.lcsc.com/product-detail/C20417845.html), `22–28 AWG`; or `HC-XHB-T17.5` [`C5124210`](https://www.lcsc.com/product-detail/C5124210.html), `22–30 AWG`; alt `FG-XHB-T` `C54529768`). **Zero-crimp jumper leads:** loose `150 mm` `22 AWG` all-black F–F pre-crimped tails ([AliExpress, 50 pcs](https://www.aliexpress.com/item/1005006302301585.html)), `165 mm` `22 AWG` colour-coded F–F pre-crimped leads + latched `XHB` housing kit (`TC-XHB-Single`, housings + leads only — no PCB headers, [Amazon UK](https://www.amazon.co.uk/dp/B0DBWGL9GG)), or pre-assembled 3P `XHB` double-ended **`Reverse`** cables (select `Reverse` for `1→1, 2→2, 3→3` straight-through: [`15 cm` `26 AWG` ribbon](https://www.aliexpress.com/item/1005013804841015.html) or [`10/20 cm` `24 AWG` Black/Yellow/Red](https://www.aliexpress.com/item/1005001317075834.html)). **UK sourcing:** Mouser, RS, and Farnell do **not** stock latched `XHB` housings/headers or `XHB`-matched leads *(Mouser stocks genuine unlatched `JST XH` `152.4 mm` leads `ASXHSXH22K152`, whose retention-barb tolerances are not guaranteed inside aftermarket `XHB` housings — verify click/tug if ever mixing)*. Order exact `2.50 mm` parts from **LCSC** (ships to UK ~4–7 days via courier), or 10-set 3P straight `XHB` kits (China dispatch to UK): [eBay UK](https://www.ebay.co.uk/itm/354357293562?var=623755806955), [AliExpress (listing 1)](https://www.aliexpress.com/item/1005009346117463.html), [AliExpress (listing 2)](https://www.aliexpress.com/item/1005010784659647.html) *(marketplace kits often label `XHB` colloquially as `"2.54mm"` — across 3 pins that is only `0.08 mm` total span difference)*. |
| **Nano Sockets (`U1` / `J5`)** | Samtec `SSW-115-01-F-S` (`200-SSW11501FS`) | Solid-body `1×15` vertical female socket strip (`8.5 mm` tall, `0.64 mm` square tails). Do **not** order Harwin `M20-7821546` (it is only 14 pins on a carrier comb). |
| **VIN Jumper (`SW0`)** | Harwin `M20-9990246` (`855-M20-9990246`) + `M7567-05` (`855-M7567-05`) | Plain `2.54 mm` 2-pin header + red handled shunt. Fits over `2.54 mm` pins only and does **not** physically block the raised USB-C port on the socketed Nano — follow the silkscreen warning and checklist in [CIRCUIT_DESIGN.md](v1-passive-tap/CIRCUIT_DESIGN.md). |
| **Local Receipts & Spreadsheets** | `components/` *(gitignored)* | Raw Mouser BOM export (`32 - MouserBom.xlsx`), sourcing notes PDF, and order receipt PDF stay locally on disk out of git. |

---

## 2. Stock On Hand — Mouser UK Order `41468570`

Placed **17 Dec 2026** — merchandise total **£66.46 ex-VAT** (**£0.00 FedEx shipping**, £79.75 inc-VAT). "Builds covered" assumes no spares are lost.

> [!WARNING]
> **Historical order correction (`J3`/`J4` & 3-pin jumper):** Bench fit-testing on Board 2 confirmed the EX-3 3-pin encoder connector is **XHB (`2.50 mm` pitch with central locking buckle)**, **not** `JST XA`. The three `JST XA` line items in Mouser order `41468570` (`B03B-XASK-1(LF)(SN)`, `XAP-03V-1`, `SXA-001T-P0.6L`) do **not** mate with the EX-3 console or encoder plug (extra outer corner feet collide) and are **superseded — do not use on EX-3 builds**. Replace with **HCTL `HC-XHB-3A` / `HC-XHB-3Y` / `HC-XHB-T-05`** (see §1).

### Board Components

| Part | Manufacturer / MPN | Mouser No. | Ordered | Per Board | Boards Covered | Line Total (ex-VAT) |
|---|---|---|---|---|---|---|
| `J1`/`J2` header | Molex `171971-0009` | `538-171971-0009` | 10 | 2 | **5** | £12.10 |
| `J3`/`J4` header | JST `B03B-XASK-1(LF)(SN)` | `306-B03BXASK1LFSNP` | 10 | 2 | **0 (superseded)** | £1.30 |
| `U1` socket strip | Samtec `SSW-115-01-F-S` | `200-SSW11501FS` | 12 | 2 | 6 | £16.32 |
| `SW0` header | Harwin `M20-9990246` | `855-M20-9990246` | 10 | 1 | 10 | £0.60 |
| `SW0` red shunt | Harwin `M7567-05` | `855-M7567-05` | 10 | 1 | 10 | £2.77 |
| `22 kΩ` 1% 1/4 W | Yageo `MFR-25FBF52-22K` | `603-MFR-25FBF52-22K` | 25 | 3 *(Carvera only)* | 8 | £0.60 |
| `4.7 kΩ` 1% 1/4 W | Yageo `MFR-25FRF52-4K7` | `603-MFR-25FRF52-4K7` | 50 | 5 *(Carvera only)* | 10 | £1.20 |
| `30 kΩ` 1% 1/4 W | Yageo `MFR-25FTF52-30K` | `603-MFR-25FTF52-30K` | 25 | 2 + 1/coupon | 8 boards + coupons | £0.60 |
| `10 kΩ` 1% 1/4 W | Yageo `MFR-25FTF52-10K` | `603-MFR-25FTF52-10K` | 25 | 2 + 1/coupon | 8 boards + coupons | £0.60 |
| `1N5819` Schottky | Taiwan Semi `1N5819 A0G` | `821-1N5819A0G` | 10 | 1 *(Carvera only)* | 10 | £2.00 |
| `100 nF` ceramic | *(own stock)* | — | check drawer | 5 + 1/coupon | ~30 needed for 5 boards + coupons | — |

### Console Jumper Cable Parts

| Part | Manufacturer / MPN | Mouser No. | Ordered | Per Set | Sets Covered | Line Total (ex-VAT) |
|---|---|---|---|---|---|---|
| 9-pin SL housing | Molex `50-57-9409` | `538-50-57-9409` | 10 | 2 | 5 | £4.87 |
| 9-pin pre-crimped lead (150 mm) | Molex `219680-1122` | `538-219680-1122` | 20 | 9 | 2 zero-crimp cables | £18.00 |
| 9-pin loose crimp pin | Molex `16-02-0102` | `538-16-02-0102` | 50 | 18 | +2 crimped cables | £3.85 |
| 3-pin XA housing *(superseded)* | JST `XAP-03V-1` | `306-XAP-03V-1LPP` | 10 | 2 | **0 (do not use)** | £0.60 |
| 3-pin loose crimp pin *(superseded)* | JST `SXA-001T-P0.6L` | `306-SXA-001T-P0.6L` | 50 | 6 | **0 (do not use)** | £1.05 |

### Additional Orders (On Order)

| Ordered | Supplier / Ref | Item | Contents | Price | Notes |
|---|---|---|---|---|---|
| **31 Dec 2026** | Amazon UK [`B0DBWGL9GG`](https://www.amazon.co.uk/dp/B0DBWGL9GG) | Tcenofoxy `TC-XHB-Single` | `100×` `165 mm` `22 AWG` colour-coded F–F pre-crimped leads + `73×` latched `XHB` housings (`2P–10P`, incl. `3P`) + tweezers | £23.22 inc-VAT (free UK delivery) | Zero-crimp 3-pin jumper cable housings & leads only — **`J3`/`J4` vertical PCB headers (`HC-XHB-3A`) still required separately** (est. 2–3 weeks delivery). |

### Summary Build Capacity

- **Max boards (9-pin & passives):** **5 boards** (any mix of Carvera r2 and JLCPCB), limited by `171971-0009` — **pending `J3`/`J4` `HC-XHB-3A` headers** (not included in Mouser order `41468570` or Amazon UK `TC-XHB-Single`).
- **Max jumper sets:** **4 complete 9-pin jumpers** (2 zero-crimp + 2 crimped); **3-pin zero-crimp `XHB` jumpers covered** once the Amazon UK `TC-XHB-Single` kit (`B0DBWGL9GG`) arrives.
- **Remaining parts needed:** **HCTL `HC-XHB-3A`** vertical PCB headers (`LCSC C3011963`, 2/board — or a 3P straight `XHB` kit including male PCB headers, see §1) to replace the superseded `JST XA` headers on `J3`/`J4`.
- **Supplied separately:** `100 nF` radial ceramic capacitors (for Carvera/coupon), Waveshare ESP32-S3-Nano modules (`U1`), single-sided `100 × 150 mm` copper blanks, and `22–24 AWG` stranded hookup wire (DIY crimp option only).
