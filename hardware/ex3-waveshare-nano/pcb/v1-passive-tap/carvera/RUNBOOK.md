# Echenon v1 Passive Tap — Carvera Air Production Runbook (`r2`, `76 × 68 mm`)

Shop-floor checklist for fabricating the **single-sided `B.Cu` Echenon v1 Passive Tap PCB** (`r2`) on a **Makera Carvera Air** using the 6 pre-audited, staged G-code files in [`cam/`](cam/).

- **Circuit, pin map & multimeter checks:** [../CIRCUIT_DESIGN.md](../CIRCUIT_DESIGN.md)
- **Bill of Materials:** [BOM.md](BOM.md)
- **Design overview & previews:** [README.md](README.md)
- **Mirrored `B.Cu` sanity-check SVG:** [`previews/echenon_v1_passive_tap_bottom_copper.svg`](previews/echenon_v1_passive_tap_bottom_copper.svg)
- **Top View SVG (silkscreen reference):** [`previews/echenon_v1_passive_tap_top_view.svg`](previews/echenon_v1_passive_tap_top_view.svg)
- **Build & calibration photo archive:** [`photos/README.md`](photos/README.md)

---

## 1. Safety Gear, Stock & Consumables

- [ ] **Blank:** `150 × 100 × 1.5 mm` single-sided copper-clad FR4 PCB (flat, clean, unwarped).
- [ ] **Alignment Pins:** 2 × `2.0 mm` dowel pins (matching Stage 1).
- [ ] **Sacrificial Wasteboard:** Flat MDF spoilboard seated flush against **Anchor 1** (lower-left L-bracket).
- [ ] **Holding:** Flat double-sided tape (full underside coverage) + low-profile top clamps positioned clear of the PCB work area (`X ∈ [8, 84]`, `Y ∈ [16, 84]` top; `X ∈ [65.5, 142.5]`, `Y ∈ [15.5, 84.5]` bottom).
- [ ] **Coatings & Cleanup:** Green UV solder mask, clear cellophane sheet + small roller, `365 nm` UV curing lamp, white UV laser silkscreen paste, spreader/squeegee, isopropyl alcohol (IPA), lint-free wipes, Scotch-Brite pad.
- [ ] **Safety:**
  - **Laser safety goggles** for the 5 W `450 nm` laser module (Stages 3 & 4).
  - **N95/P100 dust mask** when opening the lid after FR4 milling (Stages 2, 5, 6). Keep the enclosure closed with vacuum extraction running. **Never use compressed air** on FR4 dust — wipe with a damp towel or IPA.

---

## 2. Tooling & Collet Slot Table

> [!WARNING]
> **Main-board tool numbers differ from the calibration coupon.** Always follow the `T#` slot numbers below — the Carvera Air will prompt for these exact numbers during `M6` tool changes.

| Tool # | Bit | Stages Used | Key Depth / Settings |
|---|---|---|---|
| `T0` | Wired Z-probe | Auto-Z / Auto-Leveling | Run before each stage |
| `T1` | `3.175 × 2.0 × 12 mm` Drill | Stage 1 (dowel pins) | `Z-8.0 mm`, `10,000 RPM`, `F200` |
| `T2` | `3.175 × 0.2 mm × 30°` Engraving V-bit | Stage 2 (isolation) | `Z-0.09 mm`, `12,000 RPM`, `F120–300` (3 passes, Clipper2) |
| `T3` | `3.175 × 1.0 × 7 mm` Corn Bit | Stage 2 (clearing) & Stage 6 (58 drills, 4 × M2.5 mounting holes, outline) | `Z-0.09 mm` (copper) / `Z-2.00 mm` (cut, `F200–300`) |
| `T4` | `3.175 × 0.9 mm` PCB Drill Bit | Stage 6 (34 × `0.90 mm` axial holes) | `Z-2.20 mm` (5 pecks, clears drill point + dual mask), `12,000 RPM`, `F120` |
| `T5` | `3.175 mm` Spring-Loaded Solder Mask Removal (`0.3 mm` tip) | Stage 5 (mask clearing) | `Z-0.20 mm` (spring preload), `6,000 RPM`, `F200–400` |
| Laser | 5 W `450 nm` Diode Laser Module | Stages `3a`/`4a` (white paste) **or** `3b`/`4b` (direct green-mask etch) | `3a`/`4a`: `2.5%`, `F80`, **3 passes** · `3b`/`4b`: `3.5%`, `F100`, **1 pass** (no paste) |

---

## 3. Stage Overview

| Stage | File (`cam/`) | Side Facing UP | Auto-Leveling | Tools | Z Depth | Est. Time* |
|---|---|---|---|---|---|---|
| **1** | [`1_v1_TOP_dowels.nc`](cam/1_v1_TOP_dowels.nc) | **Copper DOWN** (top/FR4 up) | **OFF** (Auto-Z only!) | `T1` 2 mm drill | `-8.0 mm` | ~0.6 min |
| **2** | [`2_v1_BOT_copper.nc`](cam/2_v1_BOT_copper.nc) | **Copper UP** (flip L↔R) | **ON** (`7 × 7`) | `T3` 1 mm → `T2` 0.2 mm V-bit | `-0.09 mm` | ~40 min |
| *Off-Machine* | *UV Green Mask* | *Both sides* | — | Roller + cellophane + UV lamp | — | *~15–20 min* |
| **3a** | [`3a_v1_TOP_silk_paste.nc`](cam/3a_v1_TOP_silk_paste.nc) | **Top / Component UP** | **ON** (`5 × 5`) | 5 W Laser (white paste) | `Z0` focus | **~44 min** |
| **3b** | [`3b_v1_TOP_silk_etch.nc`](cam/3b_v1_TOP_silk_etch.nc) | **Top / Component UP** | **ON** (`5 × 5`) | 5 W Laser (green-mask blister) | `Z0` focus | **~12 min** |
| **4a** | [`4a_v1_BOT_silk_paste.nc`](cam/4a_v1_BOT_silk_paste.nc) | **Copper UP** (flip L↔R) | **ON** (`5 × 5`) | 5 W Laser (white paste) | `Z0` focus | ~2.8 min |
| **4b** | [`4b_v1_BOT_silk_etch.nc`](cam/4b_v1_BOT_silk_etch.nc) | **Copper UP** (flip L↔R) | **ON** (`5 × 5`) | 5 W Laser (green-mask blister) | `Z0` focus | ~0.8 min |
| **5** | [`5_v1_BOT_mask.nc`](cam/5_v1_BOT_mask.nc) | **Copper UP** | **ON** (`5 × 5`) | `T5` mask removal | `-0.20 mm` | ~13 min |
| **6** | [`6_v1_BOT_cut.nc`](cam/6_v1_BOT_cut.nc) | **Copper UP** | **ON** (`5 × 5`) | `T4` 0.9 mm drill → `T3` 1.0 mm corn | `T4 -2.20 / T3 -2.00 mm` | ~17 min |

*\*Estimated times reflect full G0/G1 path-length estimates from the `@MKR|TIME` headers (actual wall-clock time varies slightly with acceleration overhead and tool-change pauses).*

---

## 4. Step-by-Step Production Checklist

### Stage 1 — Alignment Dowel Holes (`1_v1_TOP_dowels.nc`)
1. [ ] Seat the MDF wasteboard and place the blank **COPPER-SIDE DOWN** flush into **Anchor 1** (lower-left corner). Tape down flat + clamp top edge.
2. [ ] Home machine (`$H`) and set work origin at Anchor 1.
3. [ ] Load [`1_v1_TOP_dowels.nc`](cam/1_v1_TOP_dowels.nc).
4. [ ] **CRITICAL — In Config & Run, TURN OFF Auto-Leveling.** Both holes lie at `Y = 5.0 mm` (`B = 0`), so enabling the grid probe triggers `ERROR: Probe Size cannot be 0`. Run **Auto-Z Probe only** with `T0`.
5. [ ] Insert **`T1` (2 mm drill)** when prompted. Cuts `(5, 5)` and `(145, 5)` to `Z-8.0 mm` (~26 s).
6. [ ] Press two `2.0 mm` dowel pins snugly into the wasteboard holes. Verify the blank lifts off and drops cleanly back onto the pins.

### Stage 2 — Bottom Copper Clearing & Isolation (`2_v1_BOT_copper.nc`)
> *Generated directly from Gerbers via [`generate_carvera_cam.mjs`](../../generate_carvera_cam.mjs) + Clipper2 (`clearing.margin = 0.05 mm`). Zero Makera Studio dependency, 0 copper crossings (`T3` min distance `1.17 mm`, `T2` min distance `0.12 mm`).*

1. [ ] Flip the blank **left-to-right** onto the two dowel pins so the **COPPER side faces UP**. Back the entire underside with **full-sheet thin double-sided tape** to eliminate center FR4 bow between edge clamps (keep top clamps clear of `X ∈ [66, 142]`, `Y ∈ [16, 84]`).
2. [ ] Load [`2_v1_BOT_copper.nc`](cam/2_v1_BOT_copper.nc).
3. [ ] Run **Scan Margin + Auto-Z Probe + Auto-Leveling (`7 × 7`)** with `T0`.
4. [ ] Insert **`T3` (1.0 mm corn bit)** when prompted for background copper clearing (`Z-0.09 mm`, `F400` XY / `F200` plunge).
5. [ ] Insert **`T2` (30° × 0.2 mm V-bit)** when prompted for fine trace isolation (`Z-0.09 mm`, 3 passes, `0.248 mm` effective groove width, `F300` XY / `F120` plunge).
6. [ ] Vacuum dust (lid closed, wait for settle), inspect isolation moats under bright light, and lightly deburr with Scotch-Brite + IPA. Check continuity across adjacent nets with a multimeter before masking!

| After `T3` (`1.0 mm` corn) clearing | After `T2` (`30° × 0.2 mm` V-bit) isolation |
|---|---|
| <img src="photos/14_board2_stage2_clipper2_t3_clearing.jpg" alt="Board 2 after T3 1mm corn clearing at Z-0.09mm" width="360" /> | <img src="photos/15_board2_stage2_clipper2_t2_isolation.jpg" alt="Board 2 after T2 30-degree V-bit isolation at Z-0.09mm" width="360" /> |
| <sub><em>Clean uniform clearing with full underside tape &amp; `7 × 7` leveling; zero trace slices.</em></sub> | <sub><em>Crisp isolated traces &amp; pads; thin margin slivers are harmless under UV mask.</em></sub> |

### Off-Machine — Dual-Side Green UV Solder Mask
1. [ ] Clean both sides thoroughly with IPA and let dry completely.
2. [ ] Apply a small bead of **green UV solder mask** onto the **TOP (component)** side, lay **clear cellophane** flat over it, and roll into a thin, even film (no air bubbles or thick ridges).
3. [ ] Cure under the `365 nm` UV lamp until rock hard, then peel off the cellophane.
4. [ ] Repeat on the **BOTTOM (copper)** side. Do **not** leave wet or tacky mask anywhere — it will smear during lasering.

### Stage 3 — Top Silkscreen (Choose `3a` **or** `3b`)
> *Generated directly from updated `F_Silkscreen.gto` (includes upward-latch `J1`/`J2` Molex SL outlines, single-centerline strokes, `0` unblanked rapids).*

1. [ ] **Put on laser safety goggles.** Keep the enclosure closed with active fume extraction running (laser-ablating cured epoxy resin releases hazardous fumes).
2. [ ] Mount the board **TOP / COMPONENT side UP** onto the dowel pins (unmirrored — `J1`/`J2` and `J3`/`J4` near the upper edge, Nano outline near bottom-left).
3. [ ] Because the board was unmounted for masking, run a **fresh Auto-Z Probe + `5 × 5` Auto-Leveling** with `T0`.
4. [ ] **Choose ONE mode:**
   - **Option A — White UV Paste ([`3a_v1_TOP_silk_paste.nc`](cam/3a_v1_TOP_silk_paste.nc), ~44 min):** Spread a thin, even coat of white UV silkscreen paste (`X ∈ [11, 78]`, `Y ∈ [20, 84]`), run at `S0.025 F80 × 3`, gently wipe uncured paste with IPA, and **post-cure for 1–2 min under the `365 nm` UV lamp** so the silkscreen hardens fully before touching double-sided tape when flipped face-down.
   - **Option B — Direct Green-Mask Micro-Blister ([`3b_v1_TOP_silk_etch.nc`](cam/3b_v1_TOP_silk_etch.nc), ~12 min):** **No white paste, no IPA wipe.** Run directly on the clean, cured green UV mask at `S0.035 F100 × 1` to lightly frost/micro-blister pale-white text without charring or exposing copper. *(Baseline tuned from [`photos/07_silk_grid_v2_bare_green_mask_ref.jpg`](photos/07_silk_grid_v2_bare_green_mask_ref.jpg) — always test on scrap green mask if you change resin brand.)*
5. [ ] Inspect labels (`J1`–`J4`, `SW0`, `RS1`–`RS8`, `D1`, pin-1 markings).

| Option A — White UV Paste (`3a`/`4a`) | Option B — Direct Green-Mask Etch (`3b`/`4b`) |
|---|---|
| <img src="photos/08_silk_grid_v3_multipass.jpg" alt="Silkscreen test matrix v3 showing 2.5 percent at F80 x 3 passes" width="360" /> | <img src="photos/07_silk_grid_v2_bare_green_mask_ref.jpg" alt="Bare green UV solder mask laser etch reference grid" width="360" /> |
| <sub><em>`2.5% @ F80 × 3 passes` gives crisp white without charring (`1–2` passes flake, `3.0–3.5%` scorch).</em></sub> | <sub><em>No paste or IPA wipe — `3.5% @ F100 × 1` lightly frosts pale text directly in cured mask.</em></sub> |

### Stage 4 — Bottom Silkscreen (Choose `4a` **or** `4b`)
1. [ ] Flip the board **left-to-right** onto the dowel pins so the **BOTTOM / COPPER side faces UP**.
2. [ ] Run a **fresh Auto-Z Probe + `5 × 5` Auto-Leveling** with `T0`.
3. [ ] **Choose ONE mode:**
   - **Option A — White UV Paste ([`4a_v1_BOT_silk_paste.nc`](cam/4a_v1_BOT_silk_paste.nc), ~2.8 min):** Spread a thin coat of white UV paste over the mirrored bottom text region (`X ∈ [99, 127]`, `Y ∈ [35, 37]`), run at `S0.025 F80 × 3`, wipe residual paste cleanly with IPA, and **post-cure for 1–2 min under the `365 nm` UV lamp** before Stage 5/6 handling.
   - **Option B — Direct Green-Mask Micro-Blister ([`4b_v1_BOT_silk_etch.nc`](cam/4b_v1_BOT_silk_etch.nc), ~0.8 min):** **No white paste, no IPA wipe.** Run directly on the clean, cured green UV mask at `S0.035 F100 × 1` with fume extraction running.
4. [ ] Confirm bottom text reads left-to-right.

### Stage 5 — Solder Mask Pad Clearing (`5_v1_BOT_mask.nc`)
> *Generated directly from `B_Mask.gbs` via [`generate_carvera_cam.mjs`](../../generate_carvera_cam.mjs) (concentric inward sweeps covering all 92 pad openings, zero cuts outside mask). Split into its own file so you can inspect and re-run cleanly before drilling.*

1. [ ] Leave the board **BOTTOM / COPPER side UP** on the dowel pins.
2. [ ] Load [`5_v1_BOT_mask.nc`](cam/5_v1_BOT_mask.nc).
3. [ ] Run a **fresh Auto-Z Probe + `5 × 5` Auto-Leveling** with `T0` (mask film slightly changes Z0!).
4. [ ] When prompted, insert **`T5` (`3.175 mm` spring-loaded solder mask removal bit, `0.3 mm` tip)** and run (~13 min at `6,000 RPM`, `Z-0.20 mm` — the `0.20 mm` depth intentionally compresses the spring so the tip scrapes cured green mask cleanly without gouging copper).
5. [ ] Clean with IPA and inspect every pad under magnification. All pads should show bright exposed copper; if any green/frosted film remains on thicker spots, **re-run Stage 5 once at the exact same `Z-0.20 mm`** (verified shop sweet spot — do **not** push Z deeper across already-exposed copper pads).

<p align="center">
  <img src="photos/16_board2_stage5_mask_pass1_partial.jpg" alt="Board 2 after pass 1 of Stage 5 mask removal showing frosted Nano pads" width="380" />
  <br />
  <sub><em>After pass 1 at `Z-0.20 mm`: ~15 frosted/light-green Nano pads indicate a second pass at the same `Z-0.20 mm` is needed (do not increase Z depth).</em></sub>
</p>

### Stage 6 — Drilling, Mounting Holes & Outline (`6_v1_BOT_cut.nc`)
> *Generated directly from `PTH.drl` and `Edge_Cuts.gm1` via [`generate_carvera_cam.mjs`](../../generate_carvera_cam.mjs) (Clipper2 `generateOutline` with zero tabs on inner cutouts and 4 tabs on the outer profile).*
1. [ ] Keep the board **BOTTOM / COPPER side UP** on the dowel pins. Confirm clamps are completely clear of `X ∈ [65.5, 142.5]`, `Y ∈ [15.5, 84.5]`.
2. [ ] Load [`6_v1_BOT_cut.nc`](cam/6_v1_BOT_cut.nc).
3. [ ] Auto-leveling can be skipped if untouched since Stage 5 (or re-run `5 × 5` if you moved/re-clamped the board).
4. [ ] Follow `M6` prompts (depths sized for dual-side UV mask stack-up ~`1.7 mm` total):
   - **`T4` (`0.9 mm` PCB drill bit):** Straight peck-drills the 34 × `0.90 mm` axial resistor/cap holes (`Z-2.20 mm`, `F120` plunge, 5 pecks `[-0.45, -0.90, -1.35, -1.80, -2.20]`, zero side-load — extra depth clears the conical twist-drill point cleanly through dual-masked `1.5 mm` FR4).
   - **`T3` (`1.0 mm` corn bit):** Peck-drills 58 × `1.00 mm` socket/header/diode holes, mills the 4 × M2.5 corner mounting holes, and cuts the outer board profile with 4 holding tabs at `Z-0.80 mm` (`Z-2.00 mm`, max stepdown `0.27 mm`, `F200` plunge / `F300` XY).
5. [ ] Wait for dust extraction to clear before opening the lid (wear N95/P100 mask).

---

## 5. De-tabbing, Inspection & Handoff

1. [ ] Cut the holding tabs cleanly with flush cutters or a fine razor saw and dress the edges lightly with a sanding block (outdoors or over a damp paper towel).
2. [ ] Clean thoroughly with IPA.
3. [ ] Test-fit one `XHB` (`HCTL HC-XHB-3A`) header, `Molex SL` header, `Samtec` Nano socket, and `1N5819` diode before soldering.
4. [ ] Solder low-profile parts first (`RS1–RS8`, `R1a/b`, `R2a/b` flat at `10.16 mm` pitch → `C1_1–C1_5` → `D1` matching cathode band to square pad → `SW0` → `J5`/`U1` sockets → `J1–J4` shrouded headers).
5. [ ] **Before seating `U1`**, complete every multimeter check in [../CIRCUIT_DESIGN.md §4](../CIRCUIT_DESIGN.md#4-pre-power-sanity-checks-critical--perform-with-u1-unseated).
6. [ ] Proceed to [docs/beta-build-guide.md](../../../../../docs/beta-build-guide.md) to seat the Nano, flash firmware, calibrate, and commission on the EX-3.

| Finished Bottom (`B.Cu`) | Finished Top (Component Side) |
|---|---|
| <img src="photos/17_board2_finished_bottom.jpg" alt="Finished Board 2 bottom copper side with exposed pads and crisp silkscreen" width="360" /> | <img src="photos/18_board2_finished_top.jpg" alt="Finished Board 2 top component side with white UV paste silkscreen" width="360" /> |
| <sub><em>Clean exposed copper pads after 2-pass Stage 5 &amp; centered Stage 6 drilling.</em></sub> | <sub><em>Full component legends (`J1–J4`, `SW0`, `RS1–RS8`, `R1a/b`, `R2a/b`, `U1`).</em></sub> |

<p align="center">
  <img src="photos/19_board2_populated_soldered.jpg" alt="Populated and soldered Board 2 prior to seating U1" width="380" />
  <br />
  <sub><em>Populated Board 2 before seating `U1` (note: prototype shown with early JST XA headers on `J3`/`J4`; production builds use drop-in HCTL `HC-XHB-3A`).</em></sub>
</p>

---

## 6. Troubleshooting

| Symptom | Cause | Fix |
|---|---|---|
| `ERROR: Probe Size cannot be 0` on Stage 1 | Auto-Leveling left ON for collinear dowel holes (`Y = 5`) | Disable Auto-Leveling in Config & Run; use Auto-Z Probe only. |
| `Soft Endstop X was exceeded` | Manual relative jog near machine home corner (`X = -1`) | Unlock (`$X`), re-home (`$H`), then start from Anchor 1. |
| White silkscreen wipes off with IPA | Paste too thick or board slightly out of focus | Use a thinner squeegee coat, re-level `5 × 5`, and verify `2.5% @ 80 mm/min × 3`. |
| Charred brown outline inside white text | Laser power too high or too slow | Do **not** exceed `S0.025` / `F80` on cured green mask. |
| Thin green / frosted film left on pads after Stage 5 | Uneven UV mask thickness | Re-run [`5_v1_BOT_mask.nc`](cam/5_v1_BOT_mask.nc) **a second time at the same `Z-0.20 mm`** before Stage 6 — do **not** push Z deeper across already-exposed copper pads. |
| Tool breaks on Stage 6 `T4` drilling | Wrong tool loaded in slot `T4` (e.g., `0.6 mm` corn bit instead of drill) | Double-check `T4 = 0.9 mm` PCB drill bit, `T3 = 1.0 mm` corn bit (different from coupon!). |
| `0.6 mm` corn bit snaps in FR4 | Makera Studio's default `0.6 mm` corn preset uses the same aggressive `F500` XY / `F300` plunge / `0.3 mm` stepdown as `1.0 mm` | Do **not** use Makera Studio's default `0.6 mm` corn bit preset. Stage 6 now uses a `0.9 mm` PCB twist drill (`T4`) with pure vertical peck-drilling (`F120`). |

| Shallow `T4` Twist Drill (`Z-1.70 mm`) | Makera Studio `v0.1.4.0` `T3` Trace-Slice Bug |
|---|---|
| <img src="photos/12_trial1_stage6_drilled_top_z170_dimples.jpg" alt="Trial 1 top face showing tented FR4 dimples at Z-1.70mm and clean 4-tab outline" width="360" /> | <img src="photos/09_trial1_stage2_studio_t3_bug.jpg" alt="Trial 1 Stage 2 showing unlifted G1 return chords slicing copper traces" width="360" /> |
| <sub><em>Tented FR4 dimples from conical drill tip (fixed by `Z-2.20 mm`); also shows clean 4-tab outline.</em></sub> | <sub><em>Unlifted `G1` return chords (`MakeraCAM#112`) — avoided by generating `.nc` files via `generate_carvera_cam.mjs`.</em></sub> |
