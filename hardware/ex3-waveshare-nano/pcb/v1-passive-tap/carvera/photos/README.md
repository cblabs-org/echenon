# Carvera Air Build & Calibration Photos

Chronological archive of bench photos from calibrating and fabricating the **Echenon v1 Passive Tap r2** PCB on the **Makera Carvera Air**, kept for inclusion in the Carvera build guide.

| # | File | Stage / Experiment | Key Build-Guide Takeaway |
|---|---|---|---|
| 01 | [`01_coupon_silk_3pct_f100_undercured.jpg`](01_coupon_silk_3pct_f100_undercured.jpg) | Coupon — laser silkscreen (`3%`, `F100`, 1 pass) | No charring, but under-cured — much of the white paste wiped off with IPA. |
| 02 | [`02_coupon_silk_5pct_f40_before_wipe.jpg`](02_coupon_silk_5pct_f40_before_wipe.jpg) | Coupon — laser silkscreen (`5%`, `F40`, before IPA) | Wet white paste still on board; visible brown charred strokes. |
| 03 | [`03_coupon_silk_5pct_f40_after_wipe.jpg`](03_coupon_silk_5pct_f40_after_wipe.jpg) | Coupon — laser silkscreen (`5%`, `F40`, after IPA) | Too hot/slow — charred center lines with a faint white halo. |
| 04 | [`04_silk_grid_v1_clamped.jpg`](04_silk_grid_v1_clamped.jpg) | Silkscreen test matrix v1 (clamped) | `3–5% × F40–F100` sweep on a thick/uneven green mask; everything above `3%` charred. |
| 05 | [`05_silk_grid_v1_closeup.jpg`](05_silk_grid_v1_closeup.jpg) | Silkscreen test matrix v1 (close-up) | Shows `3%` faint and `3.5–5%` over-burned at `F40–F100`. |
| 06 | [`06_silk_grid_v2_power_speed.jpg`](06_silk_grid_v2_power_speed.jpg) | Silkscreen test matrix v2 (`2.5–3.5% × F20–F100`) | Pure single-pass power × speed sweep after IPA rinse. |
| 07 | [`07_silk_grid_v2_bare_green_mask_ref.jpg`](07_silk_grid_v2_bare_green_mask_ref.jpg) | Silkscreen test matrix v2 (bare green mask ref) | Reference shot showing laser marks on cured green mask *without* white paste. |
| 08 | [`08_silk_grid_v3_multipass.jpg`](08_silk_grid_v3_multipass.jpg) | Silkscreen test matrix v3 (`2.5–3.5% × 1–4 passes @ F80`) | **`2.5% @ F80 × 3 passes`** chosen as crispest white with minimal charring. |
| 09 | [`09_trial1_stage2_studio_t3_bug.jpg`](09_trial1_stage2_studio_t3_bug.jpg) | Trial 1 — Stage 2 (`T3`, Makera Studio `0.1.4.0`) | Unlifted `G1` return chords at `Z-0.05 mm` sliced across copper traces (`MakeraCAM#112`). |
| 10 | [`10_trial1_stage2_vbit_z005_shallow.jpg`](10_trial1_stage2_vbit_z005_shallow.jpg) | Trial 1 — Stage 2 (`T2` V-bit @ `Z-0.05 mm`) | Shallow cut left uncut copper burrs/bridges along Nano pins and upper-right pads. |
| 11 | [`11_trial1_stage6_drilled_bottom.jpg`](11_trial1_stage6_drilled_bottom.jpg) | Trial 1 — Stage 6 bottom (copper side) | Every hole dead-center on its pad; clean outline and 4 holding tabs after switching `T4` to `0.9 mm` drill. |
| 12 | [`12_trial1_stage6_drilled_top_z170_dimples.jpg`](12_trial1_stage6_drilled_top_z170_dimples.jpg) | Trial 1 — Stage 6 top (`T4` @ `Z-1.70 mm`) | ~12 center `0.9 mm` twist-drill holes left tented FR4 dimples due to the conical point; fixed by bumping `T4` to `Z-2.10 mm`. |
| 13 | [`13_trial1_dry_fit_components.jpg`](13_trial1_dry_fit_components.jpg) | Trial 1 — dry fit (top face) | `J1–J4`, Samtec Nano sockets, and `SW0` jumper all seat cleanly and square. |
| 14 | [`14_board2_stage2_clipper2_t3_clearing.jpg`](14_board2_stage2_clipper2_t3_clearing.jpg) | Board 2 — Stage 2 (`T3`, Clipper2 @ `Z-0.09 mm`) | Uniform corner-to-corner clearing with full underside tape and `7 × 7` leveling; zero trace slices. |
| 15 | [`15_board2_stage2_clipper2_t2_isolation.jpg`](15_board2_stage2_clipper2_t2_isolation.jpg) | Board 2 — Stage 2 (`T2`, Clipper2 @ `Z-0.09 mm`) | Crisp, fully isolated traces and pads; thin dead-copper ribbons in margin are harmless under UV mask. |
| 16 | [`16_board2_stage5_mask_pass1_partial.jpg`](16_board2_stage5_mask_pass1_partial.jpg) | Board 2 — Stage 5 mask removal (after pass 1 @ `Z-0.20 mm`) | Crisp `ECHENON v1 r2 B.Cu` silkscreen, ~15 frosted pads cleared by running a **2nd light pass at the same `Z-0.20 mm`**. |
| 17 | [`17_board2_finished_bottom.jpg`](17_board2_finished_bottom.jpg) | Board 2 — finished bottom (`B.Cu`) | Clean bare copper pads on all 92 holes after 2-pass `Z-0.20 mm` Stage 5, centered drilling, crisp bottom silkscreen, and clean edges. |
| 18 | [`18_board2_finished_top.jpg`](18_board2_finished_top.jpg) | Board 2 — finished top (component side) | Full component outlines and labels intact (`J1–J4`, `SW0`, `RS1–RS8`, `R1a/b`, `R2a/b`, `U1`); a few thin strokes rubbed off — post-cure under `365 nm` UV for 1–2 min after IPA wipe to harden before flipping onto tape. |
| 19 | [`19_board2_populated_soldered.jpg`](19_board2_populated_soldered.jpg) | Board 2 — populated & soldered (top) | All passives, `D1`, `SW0`, Samtec Nano sockets, and upward-latch Molex SL headers soldered cleanly. *Note: `J3`/`J4` show early JST XA prototype headers prior to swapping to drop-in HCTL `HC-XHB-3A`.* |
