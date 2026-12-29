# Carvera Air Calibration Coupon v2 (`34 × 23 mm`)

Mill this tiny swatch in the corner of a **single-sided copper-clad blank (`100 × 150 mm`)** *before* milling the full [`v1-passive-tap` r2 board](../README.md) to dial in V-bit cut depth, isolation channels, and unplated drill fits for the purchased parts.

- **Gerbers & Drills ZIP:** [`fab/carvera_calibration_coupon_gerbers.zip`](fab/carvera_calibration_coupon_gerbers.zip)
- **Mirrored Bottom-Copper Preview (for Makera CAM sanity check):** [`previews/carvera_calibration_coupon_bottom_copper.svg`](previews/carvera_calibration_coupon_bottom_copper.svg)
- **Top View / PDFs:** [`previews/carvera_calibration_coupon_top_view.svg`](previews/carvera_calibration_coupon_top_view.svg) · [`previews/carvera_calibration_coupon_pcb.pdf`](previews/carvera_calibration_coupon_pcb.pdf) · [`previews/carvera_calibration_coupon.pdf`](previews/carvera_calibration_coupon.pdf)
- **KiCad 10 Project:** [`kicad/`](kicad/)
- **BOM:** [BOM.md](BOM.md)

---

## What It Tests

- **Circuit cell:** one `÷4` motor-sense divider (`R_DIV1` `30 kΩ`, `R_DIV2` `10 kΩ`) + `C_FILT1` `100 nF` cap + `J_LOOM1` (`1×2` pads) + `J_TEST1` (`1×3` Nano socket strip) + one `2.2 mm` hole.
- **v2 fit-test sites** (board-only, no nets, all unplated `T2 = 1.00 mm`):
  - **`XHB`:** `1×3` at **`2.50 mm` pitch** for HCTL `HC-XHB-3A` (`XHB` locking header, LCSC `C3011963`; identical `2.50 mm` footprint).
  - **`SQ`:** `1×3` at `2.54 mm` for the `0.64 mm` square posts (`0.905 mm` diagonal) on Molex SL `171971-0009`, Samtec `SSW-115-01-F-S`, and Harwin `M20-9990246`.
  - **`DO41`:** `2` holes at `7.62 mm` for Taiwan Semi `1N5819 A0G` DO-41 leads.

## Milling & Post-Mill Checks

Follow the Makera CAM / Carvera Air setup in [../README.md §3](../README.md#3-makera-cam--carvera-air-production-runbook) (import from `fab/` and **mirror all layers together** — compare against [`previews/carvera_calibration_coupon_bottom_copper.svg`](previews/carvera_calibration_coupon_bottom_copper.svg)).

1. Confirm `0.50 mm` and `1.00 mm` copper traces are crisp with clean isolation moats and no copper whiskers.
2. Test-fit `1/4 W` axial resistor leads into `R_DIV1` / `R_DIV2` (`T1 = 0.90 mm`).
3. Test-fit (do **not** solder) an XHB (`HCTL HC-XHB-3A`) header into `XHB`, a Molex SL / Samtec / Harwin pin row into `SQ`, a socket strip into `J_TEST1`, and a `1N5819` into `DO41` (`T2 = 1.00 mm`). Pins should insert by hand without forcing — if the square posts bind, bump `T2` before milling the main board.
