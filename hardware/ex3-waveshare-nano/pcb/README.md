# Echenon PCB & Hardware Designs (`ex3-waveshare-nano`)

KiCad 10 PCB projects, CNC fabrication bundles, JLCPCB SMD PCBA packages, and hand-wired build docs for the Echenon hardware on the **Waveshare ESP32-S3-Nano** ([`board.h`](../board.h)).

Designs are organized along **two axes**:

```text
<system-version>/<board-design>/
```

- **System version** (`v1-passive-tap/`, future `v2-active-mitm/`) holds the shared circuit design, pin map, schematics, and console jumper cable BOM.
- **Board design** (`breadboard-stripboard/`, `carvera/`, `jlcpcb/`) is self-contained with its own `README.md`, `BOM.md`, `kicad/`, `fab/`, and `previews/` (plus `cam/` and `calibration-test/` under `carvera/`).

---

## Top-Level Files

| Path | Purpose |
|---|---|
| [SOURCING.md](SOURCING.md) | Supplier notes, drop-in alternates, and stock/build-capacity tracking (Mouser UK order `41468570`) |
| [generate_pcbs.py](generate_pcbs.py) | Deterministic KiCad 10 generator + `kicad-cli` ERC/DRC, Gerber, BOM/CPL, SVG, PDF & 3D PNG runner |
| [v1-passive-tap/](v1-passive-tap/README.md) | **System v1 — Passive Tap** (DR-1 frozen, read-only inline harness) |

*(Local Mouser spreadsheets and order receipts live in gitignored `components/` and are not committed.)*

---

## System v1 — Passive Tap Build Matrix

See [v1-passive-tap/README.md](v1-passive-tap/README.md) for the chooser and shared console jumper cable BOM, [v1-passive-tap/CIRCUIT_DESIGN.md](v1-passive-tap/CIRCUIT_DESIGN.md) for the canonical schematic, pin map, and multimeter checks, and [beta-build-guide.md](../../../docs/beta-build-guide.md) for flashing and commissioning.

| Board Build | Method | Size | Current Status | Files |
|---|---|---|---|---|
| [v1-passive-tap/breadboard-stripboard/](v1-passive-tap/breadboard-stripboard/README.md) | Hand-wired perfboard / stripboard prototype | `70 × 50 mm` | **Ride-proven** — installed & ride-tested on EX-3 | [BOM](v1-passive-tap/breadboard-stripboard/BOM.md) · [Layout PNG](v1-passive-tap/breadboard-stripboard/v1-passive-tap-layout.png) · [Board Photo](../../../docs/assets/stripboard-pigtails.jpg) · [Live on Bike](../../../docs/assets/stripboard-installed-live.jpg) |
| [v1-passive-tap/carvera/](v1-passive-tap/carvera/README.md) | Makera Carvera Air single-sided `B.Cu` CNC | `76 × 68 mm` | **In fabrication / bench testing** — `r2` Molex SL + JST XA layout (all resistors flat `10.16 mm`) | [BOM](v1-passive-tap/carvera/BOM.md) · [Gerbers ZIP](v1-passive-tap/carvera/fab/echenon_v1_passive_tap_gerbers.zip) · [Schematic PDF](v1-passive-tap/carvera/previews/echenon_v1_passive_tap.pdf) · [PCB PDF](v1-passive-tap/carvera/previews/echenon_v1_passive_tap_pcb.pdf) |
| [v1-passive-tap/carvera/calibration-test/](v1-passive-tap/carvera/calibration-test/README.md) | Carvera Air calibration & fit-test coupon v2 | `34 × 23 mm` | **In testing** (`v2` — adds `XA` / `SQ` / `DO41` fit-test sites) | [BOM](v1-passive-tap/carvera/calibration-test/BOM.md) · [Gerbers ZIP](v1-passive-tap/carvera/calibration-test/fab/carvera_calibration_coupon_gerbers.zip) · [PCB PDF](v1-passive-tap/carvera/calibration-test/previews/carvera_calibration_coupon_pcb.pdf) |
| [v1-passive-tap/jlcpcb/](v1-passive-tap/jlcpcb/README.md) | JLCPCB 2-layer FR-4 + Economic SMD PCBA (18 Basic parts) | `60 × 48 mm` | **KiCad design — not yet ordered or physically tested** (`r2`, ERC/DRC clean) | [BOM](v1-passive-tap/jlcpcb/BOM.md) · [Gerbers ZIP](v1-passive-tap/jlcpcb/fab/echenon_v1_passive_tap_jlcpcb_gerbers.zip) · [Schematic PDF](v1-passive-tap/jlcpcb/previews/echenon_v1_passive_tap_jlcpcb.pdf) · [3D Top](v1-passive-tap/jlcpcb/previews/echenon_v1_passive_tap_jlcpcb_3d_top.png) |

---

## Regenerating PCB Packages

```bash
# Regenerate all targets
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py

# Regenerate only specific target(s) without churning the others
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only coupon,carvera
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only jlcpcb

# Re-run ERC/DRC and export fab/ + previews/ from existing kicad/ files (without overwriting KiCad edits)
python3 hardware/ex3-waveshare-nano/pcb/generate_pcbs.py --only carvera --export-only
```

Valid `--only` target names: `coupon`, `carvera`, `jlcpcb`.

Each run writes KiCad 10 project files to `<target>/kicad/` (unless `--export-only` is passed), fabrication exports to `<target>/fab/`, and PDFs/SVGs/3D PNGs to `<target>/previews/`. It cleans **only** `fab/` and `previews/` — `cam/`, `README.md`, `BOM.md`, and sibling folders are never touched.
