#!/usr/bin/env python3
"""Generate a configurable Carvera Air laser power/speed test grid (.nc + .svg).

Designed for dialing in white UV silkscreen curing over cured green solder mask
on the Carvera Air 5W 450 nm diode laser (Makera @MKR v1.0.0 G-code format).

Examples:
    # Default 3.0-5.0% (0.5% steps) x 40-100 mm/min (10 mm/min steps) at (0, 0)
    python3 generate_silk_grid.py

    # Check if a finer 0.25% x 5 mm/min grid fits in a 55 x 60 mm free patch at (85, 15)
    python3 generate_silk_grid.py --p-step 0.25 --f-step 5 \\
        --x0 85 --y0 15 --max-width 55 --max-height 60 --dry-run

    # Generate a compact 0.5% x 15 mm/min grid placed at Anchor-1 (90, 12)
    python3 generate_silk_grid.py --f-step 15 --x0 90 --y0 12 \\
        --max-width 50 --max-height 45
"""

from __future__ import annotations

import argparse
import math
import pathlib
import sys
from decimal import Decimal
from typing import Dict, List, Sequence, Tuple

Point = Tuple[float, float]
Polyline = List[Point]

SCRIPT_DIR = pathlib.Path(__file__).resolve().parent
DEFAULT_OUT = SCRIPT_DIR / "cam" / "silk_test_grid.nc"
DEFAULT_SVG = SCRIPT_DIR / "previews" / "silk_test_grid.svg"

# Clean single-stroke vector font (normalized cell: X in [0, 1], Y in [0, 1], Y up).
FONT: Dict[str, List[Polyline]] = {
    "0": [[(0.15, 0.0), (0.85, 0.0), (0.95, 0.15), (0.95, 0.85), (0.85, 1.0), (0.15, 1.0), (0.05, 0.85), (0.05, 0.15), (0.15, 0.0)], [(0.15, 0.15), (0.85, 0.85)]],
    "1": [[(0.25, 0.8), (0.55, 1.0), (0.55, 0.0)], [(0.2, 0.0), (0.9, 0.0)]],
    "2": [[(0.05, 0.8), (0.2, 1.0), (0.8, 1.0), (0.95, 0.8), (0.95, 0.6), (0.05, 0.0), (0.95, 0.0)]],
    "3": [[(0.05, 0.85), (0.2, 1.0), (0.8, 1.0), (0.95, 0.82), (0.95, 0.62), (0.75, 0.5), (0.35, 0.5)], [(0.75, 0.5), (0.95, 0.38), (0.95, 0.18), (0.8, 0.0), (0.2, 0.0), (0.05, 0.15)]],
    "4": [[(0.75, 0.0), (0.75, 1.0), (0.05, 0.32), (0.95, 0.32)]],
    "5": [[(0.9, 1.0), (0.1, 1.0), (0.1, 0.55), (0.75, 0.55), (0.95, 0.4), (0.95, 0.18), (0.78, 0.0), (0.2, 0.0), (0.05, 0.15)]],
    "6": [[(0.85, 0.9), (0.7, 1.0), (0.25, 1.0), (0.05, 0.78), (0.05, 0.18), (0.2, 0.0), (0.8, 0.0), (0.95, 0.18), (0.95, 0.42), (0.78, 0.56), (0.2, 0.56), (0.05, 0.42)]],
    "7": [[(0.05, 1.0), (0.95, 1.0), (0.3, 0.0)]],
    "8": [[(0.2, 0.5), (0.05, 0.65), (0.05, 0.85), (0.2, 1.0), (0.8, 1.0), (0.95, 0.85), (0.95, 0.65), (0.8, 0.5), (0.2, 0.5), (0.05, 0.35), (0.05, 0.15), (0.2, 0.0), (0.8, 0.0), (0.95, 0.15), (0.95, 0.35), (0.8, 0.5)]],
    "9": [[(0.15, 0.1), (0.3, 0.0), (0.75, 0.0), (0.95, 0.22), (0.95, 0.82), (0.8, 1.0), (0.2, 1.0), (0.05, 0.82), (0.05, 0.58), (0.22, 0.44), (0.8, 0.44), (0.95, 0.58)]],
    ".": [[(0.45, 0.0), (0.55, 0.0), (0.55, 0.1), (0.45, 0.1), (0.45, 0.0)]],
    "%": [[(0.1, 0.0), (0.9, 1.0)], [(0.1, 0.9), (0.25, 1.0), (0.35, 0.9), (0.25, 0.78), (0.1, 0.9)], [(0.65, 0.12), (0.78, 0.22), (0.9, 0.12), (0.78, 0.0), (0.65, 0.12)]],
    "/": [[(0.15, 0.0), (0.85, 1.0)]],
    "-": [[(0.15, 0.5), (0.85, 0.5)]],
    " ": [],
    "A": [[(0.05, 0.0), (0.5, 1.0), (0.95, 0.0)], [(0.23, 0.36), (0.77, 0.36)]],
    "B": [[(0.1, 0.0), (0.1, 1.0), (0.75, 1.0), (0.92, 0.85), (0.92, 0.65), (0.75, 0.52), (0.1, 0.52)], [(0.75, 0.52), (0.95, 0.38), (0.95, 0.15), (0.78, 0.0), (0.1, 0.0)]],
    "C": [[(0.95, 0.82), (0.78, 1.0), (0.22, 1.0), (0.05, 0.82), (0.05, 0.18), (0.22, 0.0), (0.78, 0.0), (0.95, 0.18)]],
    "D": [[(0.1, 0.0), (0.1, 1.0), (0.68, 1.0), (0.95, 0.78), (0.95, 0.22), (0.68, 0.0), (0.1, 0.0)]],
    "E": [[(0.9, 1.0), (0.1, 1.0), (0.1, 0.0), (0.9, 0.0)], [(0.1, 0.5), (0.72, 0.5)]],
    "F": [[(0.9, 1.0), (0.1, 1.0), (0.1, 0.0)], [(0.1, 0.52), (0.72, 0.52)]],
    "G": [[(0.95, 0.82), (0.78, 1.0), (0.22, 1.0), (0.05, 0.82), (0.05, 0.18), (0.22, 0.0), (0.82, 0.0), (0.95, 0.15), (0.95, 0.45), (0.55, 0.45)]],
    "H": [[(0.1, 0.0), (0.1, 1.0)], [(0.9, 0.0), (0.9, 1.0)], [(0.1, 0.5), (0.9, 0.5)]],
    "I": [[(0.25, 1.0), (0.75, 1.0)], [(0.5, 1.0), (0.5, 0.0)], [(0.25, 0.0), (0.75, 0.0)]],
    "J": [[(0.8, 1.0), (0.8, 0.2), (0.62, 0.0), (0.25, 0.0), (0.08, 0.2)]],
    "K": [[(0.1, 0.0), (0.1, 1.0)], [(0.92, 1.0), (0.1, 0.46)], [(0.35, 0.62), (0.95, 0.0)]],
    "L": [[(0.1, 1.0), (0.1, 0.0), (0.9, 0.0)]],
    "M": [[(0.05, 0.0), (0.05, 1.0), (0.5, 0.38), (0.95, 1.0), (0.95, 0.0)]],
    "N": [[(0.1, 0.0), (0.1, 1.0), (0.9, 0.0), (0.9, 1.0)]],
    "O": [[(0.22, 0.0), (0.78, 0.0), (0.95, 0.2), (0.95, 0.8), (0.78, 1.0), (0.22, 1.0), (0.05, 0.8), (0.05, 0.2), (0.22, 0.0)]],
    "P": [[(0.1, 0.0), (0.1, 1.0), (0.78, 1.0), (0.95, 0.85), (0.95, 0.62), (0.78, 0.48), (0.1, 0.48)]],
    "Q": [[(0.22, 0.0), (0.78, 0.0), (0.95, 0.2), (0.95, 0.8), (0.78, 1.0), (0.22, 1.0), (0.05, 0.8), (0.05, 0.2), (0.22, 0.0)], [(0.58, 0.3), (0.95, 0.0)]],
    "R": [[(0.1, 0.0), (0.1, 1.0), (0.75, 1.0), (0.92, 0.84), (0.92, 0.64), (0.75, 0.5), (0.1, 0.5)], [(0.52, 0.5), (0.95, 0.0)]],
    "S": [[(0.9, 0.85), (0.75, 1.0), (0.22, 1.0), (0.05, 0.82), (0.05, 0.65), (0.22, 0.52), (0.78, 0.48), (0.95, 0.35), (0.95, 0.16), (0.78, 0.0), (0.22, 0.0), (0.05, 0.15)]],
    "T": [[(0.05, 1.0), (0.95, 1.0)], [(0.5, 1.0), (0.5, 0.0)]],
    "U": [[(0.1, 1.0), (0.1, 0.2), (0.28, 0.0), (0.72, 0.0), (0.9, 0.2), (0.9, 1.0)]],
    "V": [[(0.05, 1.0), (0.5, 0.0), (0.95, 1.0)]],
    "W": [[(0.05, 1.0), (0.25, 0.0), (0.5, 0.6), (0.75, 0.0), (0.95, 1.0)]],
    "X": [[(0.05, 1.0), (0.95, 0.0)], [(0.05, 0.0), (0.95, 1.0)]],
    "Y": [[(0.05, 1.0), (0.5, 0.48), (0.95, 1.0)], [(0.5, 0.48), (0.5, 0.0)]],
    "Z": [[(0.05, 1.0), (0.95, 1.0), (0.05, 0.0), (0.95, 0.0)]],
}

# Narrow glyphs look much cleaner with reduced advance width.
GLYPH_WIDTH = {".": 0.28, "I": 0.55, "/": 0.65, "1": 0.62}


def decimal_range(start: float, stop: float, step: float, name: str) -> List[float]:
    if step <= 0:
        raise ValueError(f"{name} step must be > 0 (got {step})")
    if stop < start:
        raise ValueError(f"{name} max ({stop}) must be >= min ({start})")
    d_start = Decimal(str(start))
    d_stop = Decimal(str(stop))
    d_step = Decimal(str(step))
    eps = Decimal("1e-9")
    vals: List[float] = []
    cur = d_start
    while cur <= d_stop + eps:
        vals.append(float(cur))
        cur += d_step
    return vals


def parse_rows_spec(spec: str) -> List[Tuple[float, int]]:
    """Parse comma-separated '<speed>x<passes>' entries (e.g. '40x1,80x2,80x3')."""
    rows: List[Tuple[float, int]] = []
    for raw in spec.split(","):
        item = raw.strip().lower()
        if not item:
            continue
        if "x" not in item:
            raise ValueError(f"Invalid --rows-spec entry {raw!r}; expected '<speed>x<passes>' (e.g. '80x2')")
        spd_s, pass_s = item.split("x", 1)
        spd = float(spd_s)
        passes = int(pass_s)
        if spd <= 0 or passes < 1:
            raise ValueError(f"Invalid --rows-spec entry {raw!r}; speed must be > 0 and passes >= 1")
        rows.append((spd, passes))
    if not rows:
        raise ValueError("--rows-spec must contain at least one '<speed>x<passes>' entry")
    return rows


def fmt_num(val: float) -> str:
    """Compact decimal representation without trailing zeros."""
    s = f"{val:.4f}".rstrip("0").rstrip(".")
    return "0" if s == "-0" else s


def fmt_power_s(pct: float) -> str:
    """Format laser power percentage (0..100) as Carvera S parameter (0..1)."""
    s = f"{pct / 100.0:.5f}".rstrip("0").rstrip(".")
    return s if s else "0"


def text_width(text: str, height: float, aspect: float = 0.68, spacing: float = 0.24) -> float:
    if not text:
        return 0.0
    total = 0.0
    for idx, ch in enumerate(text.upper()):
        w = GLYPH_WIDTH.get(ch, 1.0) * height * aspect
        total += w
        if idx < len(text) - 1:
            total += height * spacing
    return total


def render_text(
    text: str,
    x: float,
    y: float,
    height: float,
    align: str = "left",
    aspect: float = 0.68,
    spacing: float = 0.24,
) -> List[Polyline]:
    """Render single-stroke text with baseline at y."""
    w_total = text_width(text, height, aspect, spacing)
    if align == "center":
        cx = x - w_total / 2.0
    elif align == "right":
        cx = x - w_total
    else:
        cx = x
    strokes: List[Polyline] = []
    for idx, ch in enumerate(text.upper()):
        gw = GLYPH_WIDTH.get(ch, 1.0)
        glyph = FONT.get(ch)
        if glyph is None:
            raise ValueError(f"Unsupported character in label: {ch!r}")
        for poly in glyph:
            strokes.append([(cx + px * height * aspect * gw, y + py * height) for px, py in poly])
        cx += gw * height * aspect
        if idx < len(text) - 1:
            cx += height * spacing
    return strokes


def rect_polyline(cx: float, cy: float, w: float, h: float) -> Polyline:
    hw, hh = w / 2.0, h / 2.0
    return [
        (cx - hw, cy - hh),
        (cx + hw, cy - hh),
        (cx + hw, cy + hh),
        (cx - hw, cy + hh),
        (cx - hw, cy - hh),
    ]


def polyline_length(poly: Polyline) -> float:
    return sum(math.hypot(x2 - x1, y2 - y1) for (x1, y1), (x2, y2) in zip(poly, poly[1:]))


def compute_layout(
    powers: Sequence[float],
    speeds: Sequence[float],
    x0: float,
    y0: float,
    cell_pitch: float,
    cell_text: str,
    swap_axes: bool = False,
    rows_spec: Sequence[Tuple[float, int]] | None = None,
) -> dict:
    """Compute exact grid geometry and bounding box starting at (x0, y0)."""
    box_w = min(4.0, cell_pitch * 0.68)
    box_h = min(3.8, cell_pitch * 0.64)
    cell_text_h = min(1.2, box_h * 0.42)
    label_h = min(1.8, cell_pitch * 0.34)
    gap = max(1.2, cell_pitch * 0.25)

    if rows_spec is not None:
        col_vals = list(powers)
        row_items: List[Tuple[float, int]] = list(rows_spec)
        col_labels = [fmt_num(v) for v in col_vals]
        row_labels = [f"{fmt_num(spd)}X{passes}" for spd, passes in row_items]
        corner_label = "F/%"
        use_swap = False
    elif swap_axes:
        col_vals = list(speeds)
        row_items = [(p, 1) for p in powers]
        col_labels = [fmt_num(v) for v in col_vals]
        row_labels = [fmt_num(p) for p in powers]
        corner_label = "%/F"
        use_swap = True
    else:
        col_vals = list(powers)
        row_items = [(s, 1) for s in speeds]
        col_labels = [fmt_num(v) for v in col_vals]
        row_labels = [fmt_num(s) for s in speeds]
        corner_label = "F/%"
        use_swap = False

    left_w = max([text_width(s, label_h) for s in row_labels] + [text_width(corner_label, label_h)])
    left_gutter = left_w + gap
    top_header = label_h + gap

    # Half-height of the outer bottom row box + bottom edge align cleanly with y0.
    grid_w = len(col_vals) * cell_pitch
    grid_h = len(row_items) * cell_pitch

    # Center of cell (col=0, row=0) relative to (x0, y0)
    # Keep bottom row box cleanly above y0 and rightmost column box cleanly within total_w.
    total_w = left_gutter + grid_w - (cell_pitch - box_w)
    total_h = grid_h - (cell_pitch - box_h) + top_header

    first_col_cx = x0 + left_gutter + box_w / 2.0
    first_row_cy = y0 + box_h / 2.0

    ops: List[dict] = []

    # 1. Persistent axis labels (printed at guaranteed-to-stick label_power / label_speed).
    header_y = first_row_cy + (len(row_items) - 1) * cell_pitch + box_h / 2.0 + gap
    label_strokes: List[Polyline] = []
    label_strokes.extend(render_text(corner_label, x0 + left_w, header_y, label_h, align="right"))
    for c, lbl in enumerate(col_labels):
        cx = first_col_cx + c * cell_pitch
        label_strokes.extend(render_text(lbl, cx, header_y, label_h, align="center"))
    for r, lbl in enumerate(row_labels):
        cy = first_row_cy + r * cell_pitch
        label_strokes.extend(render_text(lbl, x0 + left_w, cy - label_h / 2.0, label_h, align="right"))

    ops.append({"kind": "labels", "strokes": label_strokes})

    # 2. Test cells: row-by-row serpentine so rapid moves stay tiny.
    cells: List[dict] = []
    for r, (rval, passes) in enumerate(row_items):
        col_indices = list(range(len(col_vals))) if r % 2 == 0 else list(reversed(range(len(col_vals))))
        for c in col_indices:
            cval = col_vals[c]
            pwr, spd = (rval, cval) if use_swap else (cval, rval)
            cx = first_col_cx + c * cell_pitch
            cy = first_row_cy + r * cell_pitch
            strokes: List[Polyline] = [rect_polyline(cx, cy, box_w, box_h)]
            if cell_text:
                strokes.extend(render_text(cell_text, cx, cy - cell_text_h / 2.0, cell_text_h, align="center"))
            cells.append({"row": r, "col": c, "cx": cx, "cy": cy, "power": pwr, "speed": spd, "passes": passes, "strokes": strokes})

    # Compute true geometric bounds across every emitted vertex.
    all_pts = [pt for op in ops for poly in op["strokes"] for pt in poly]
    all_pts.extend(pt for cell in cells for poly in cell["strokes"] for pt in poly)
    min_x = min(p[0] for p in all_pts)
    max_x = max(p[0] for p in all_pts)
    min_y = min(p[1] for p in all_pts)
    max_y = max(p[1] for p in all_pts)

    return {
        "ops": ops,
        "cells": cells,
        "n_cols": len(col_vals),
        "n_rows": len(row_items),
        "swap_axes": use_swap,
        "has_multipass": any(c["passes"] > 1 for c in cells),
        "box_w": box_w,
        "box_h": box_h,
        "label_h": label_h,
        "cell_text_h": cell_text_h,
        "header_y": header_y,
        "left_w": left_w,
        "min_x": min_x,
        "max_x": max_x,
        "min_y": min_y,
        "max_y": max_y,
        "width": max_x - min_x,
        "height": max_y - min_y,
        "est_total_w": total_w,
        "est_total_h": total_h,
    }


def estimate_seconds(layout: dict, label_speed: float, rapid_mm_per_min: float = 2000.0) -> float:
    total_sec = 0.0
    cur: Point = (0.0, 0.0)
    for op in layout["ops"]:
        for poly in op["strokes"]:
            total_sec += math.hypot(poly[0][0] - cur[0], poly[0][1] - cur[1]) / (rapid_mm_per_min / 60.0)
            total_sec += polyline_length(poly) / (label_speed / 60.0)
            cur = poly[-1]
    for cell in layout["cells"]:
        spd = cell["speed"]
        for _ in range(cell["passes"]):
            for poly in cell["strokes"]:
                total_sec += math.hypot(poly[0][0] - cur[0], poly[0][1] - cur[1]) / (rapid_mm_per_min / 60.0)
                total_sec += polyline_length(poly) / (spd / 60.0)
                cur = poly[-1]
    return total_sec


def emit_gcode(
    layout: dict,
    stock_w: float,
    stock_h: float,
    stock_z: float,
    label_power: float,
    label_speed: float,
    est_sec: float,
    origin_type: str = "topFrontLeft",
) -> str:
    """Emit Carvera Air @MKR v1.0.0 laser G-code matching Makera Studio output."""
    ox = -stock_w / 2.0 if origin_type == "topFrontLeft" else stock_w / 2.0
    oz = stock_z / 2.0 if origin_type == "topFrontLeft" else -stock_z / 2.0
    oid = 0 if origin_type == "topFrontLeft" else 5

    lines = [
        ";@MKR|BEGIN",
        ";@MKR|SCHEMA|v=1.0.0",
        ";@MKR|MACHINE|id=CA1|name=Carvera Air",
        f";@MKR|MATERIAL|id=1511001150100002|name3={fmt_num(stock_z)}mm Blank PCB Boards - Single Sided / {fmt_num(stock_h)}mm * {fmt_num(stock_w)}mm|name1=PCB|name2=PCB|uuid1=019bfadc-e599-776d-b16b-b8b7e5a7b4ad",
        f";@MKR|STOCK|id=cuboid|length={fmt_num(stock_w)}|width={fmt_num(stock_h)}|height={fmt_num(stock_z)}|diameter=1",
        f";@MKR|ORIGIN|id={oid}|type_name={origin_type}|x={fmt_num(ox)}|y={fmt_num(-stock_h / 2.0)}|z={fmt_num(oz)}",
        ";@MKR|CAM|id=generate_silk_grid|name=generate_silk_grid|v=1.0.0",
        ";@MKR|UNIT|value=mm",
        ";@MKR|MAXFEEDRATE|value=3000",
        f";@MKR|TIME|seconds={est_sec:.1f}",
        ";@MKR|TOOLPATH|number=1|tool_number=0|name=Silkscreen_Test_Grid",
        ";@MKR|END",
        "",
        "G90 G21",
        ";@MKR|TOOLPATH_START|toolpath_number=1",
        "M321",
        "G0 Z0",
        "M3",
    ]

    def write_strokes(strokes: Sequence[Polyline], power_pct: float, speed: float, comment: str) -> None:
        s_str = fmt_power_s(power_pct)
        f_str = fmt_num(speed)
        lines.append(f"; {comment}")
        for poly in strokes:
            if len(poly) < 2:
                continue
            x0, y0 = poly[0]
            lines.append(f"G0 X{x0:.3f} Y{y0:.3f}")
            x1, y1 = poly[1]
            lines.append(f"G1 X{x1:.3f} Y{y1:.3f} S{s_str} F{f_str}")
            for px, py in poly[2:]:
                lines.append(f"G1 X{px:.3f} Y{py:.3f}")
            lines.append("G1 S0")

    for op in layout["ops"]:
        write_strokes(
            op["strokes"],
            label_power,
            label_speed,
            f"Axis labels: {fmt_num(label_power)}% (S{fmt_power_s(label_power)}) @ F{fmt_num(label_speed)} mm/min",
        )

    for cell in layout["cells"]:
        for pass_idx in range(cell["passes"]):
            suffix = f" [pass {pass_idx + 1}/{cell['passes']}]" if cell["passes"] > 1 else ""
            write_strokes(
                cell["strokes"],
                cell["power"],
                cell["speed"],
                f"Cell r{cell['row']} c{cell['col']}: {fmt_num(cell['power'])}% (S{fmt_power_s(cell['power'])}) @ F{fmt_num(cell['speed'])} mm/min{suffix}",
            )

    lines.extend(["M05", "M322", "M05", "G28", "M02"])
    return "\n".join(lines) + "\n"


def emit_svg(
    layout: dict,
    x0: float,
    y0: float,
    max_width: float | None,
    max_height: float | None,
    powers: Sequence[float],
    speeds: Sequence[float],
    label_power: float,
    label_speed: float,
    est_sec: float,
) -> str:
    """Emit a visual SVG preview (Y-up mapped to screen Y-down)."""
    pad = 4.0
    box_max_x = max(layout["max_x"], x0 + max_width if max_width is not None else layout["max_x"])
    box_max_y = max(layout["max_y"], y0 + max_height if max_height is not None else layout["max_y"])
    min_x = min(layout["min_x"], x0) - pad
    min_y = min(layout["min_y"], y0) - pad - 5.0
    max_x = box_max_x + pad
    max_y = box_max_y + pad + 4.0

    vb_w = max_x - min_x
    vb_h = max_y - min_y
    scale = 10.0  # px per mm

    def sy(y: float) -> float:
        return max_y - y

    def sx(x: float) -> float:
        return x - min_x

    doses = [c["power"] * c["passes"] / c["speed"] for c in layout["cells"]]
    d_min, d_max = min(doses), max(doses)

    def dose_color(dose: float) -> str:
        t = 0.5 if d_max == d_min else (dose - d_min) / (d_max - d_min)
        # Cool white -> warm amber for higher thermal dose
        r = 255
        g = int(255 - 85 * t)
        b = int(255 - 195 * t)
        return f"rgb({r},{g},{b})"

    parts = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{vb_w * scale:.0f}" height="{vb_h * scale:.0f}" viewBox="0 0 {vb_w:.3f} {vb_h:.3f}">',
        '<rect x="0" y="0" width="100%" height="100%" fill="#163c28"/>',
    ]

    if max_width is not None and max_height is not None:
        parts.append(
            f'<rect x="{sx(x0):.3f}" y="{sy(y0 + max_height):.3f}" width="{max_width:.3f}" height="{max_height:.3f}" '
            'fill="none" stroke="#4ade80" stroke-width="0.2" stroke-dasharray="1.0,0.6"/>'
        )

    parts.append(
        f'<rect x="{sx(layout["min_x"]):.3f}" y="{sy(layout["max_y"]):.3f}" '
        f'width="{layout["width"]:.3f}" height="{layout["height"]:.3f}" '
        'fill="none" stroke="#93c5fd" stroke-width="0.12" stroke-dasharray="0.6,0.4"/>'
    )

    def poly_path(poly: Polyline) -> str:
        return " ".join(f"{'M' if i == 0 else 'L'}{sx(px):.3f},{sy(py):.3f}" for i, (px, py) in enumerate(poly))

    # Axis labels
    for op in layout["ops"]:
        d = " ".join(poly_path(poly) for poly in op["strokes"])
        parts.append(f'<path d="{d}" fill="none" stroke="#fde047" stroke-width="0.16" stroke-linecap="round" stroke-linejoin="round"/>')

    # Cells
    for cell in layout["cells"]:
        dose = cell["power"] * cell["passes"] / cell["speed"]
        col = dose_color(dose)
        d = " ".join(poly_path(poly) for poly in cell["strokes"])
        pass_tag = f" x{cell['passes']}" if cell["passes"] > 1 else ""
        parts.append(
            f'<g><title>{fmt_num(cell["power"])}% (S{fmt_power_s(cell["power"])}) @ {fmt_num(cell["speed"])} mm/min{pass_tag} | dose={dose:.4f}</title>'
            f'<path d="{d}" fill="none" stroke="{col}" stroke-width="0.16" stroke-linecap="round" stroke-linejoin="round"/></g>'
        )

    title = (
        f'Silk grid {layout["n_cols"]}x{layout["n_rows"]} '
        f'({"F on X, % on Y" if layout["swap_axes"] else "% on X, F on Y"}) | '
        f'X[{layout["min_x"]:.1f}..{layout["max_x"]:.1f}] Y[{layout["min_y"]:.1f}..{layout["max_y"]:.1f}] '
        f'({layout["width"]:.1f}x{layout["height"]:.1f} mm) | '
        f'Labels {fmt_num(label_power)}%@{fmt_num(label_speed)} | ~{est_sec / 60.0:.1f} min'
    )
    parts.append(f'<text x="{sx(min_x + 1.5):.3f}" y="{sy(min_y + 2.0):.3f}" fill="#e2e8f0" font-family="monospace" font-size="1.45">{title}</text>')
    parts.append("</svg>\n")
    return "\n".join(parts)


def main(argv: Sequence[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description="Generate Carvera Air laser silkscreen power/speed test grid.")
    parser.add_argument("--p-min", type=float, default=3.0, help="Minimum laser power %% (default: 3.0)")
    parser.add_argument("--p-max", type=float, default=5.0, help="Maximum laser power %% (default: 5.0)")
    parser.add_argument("--p-step", type=float, default=0.5, help="Laser power step %% (default: 0.5)")
    parser.add_argument("--f-min", type=float, default=40.0, help="Minimum feed speed mm/min (default: 40)")
    parser.add_argument("--f-max", type=float, default=100.0, help="Maximum feed speed mm/min (default: 100)")
    parser.add_argument("--f-step", type=float, default=10.0, help="Feed speed step mm/min (default: 10)")
    parser.add_argument("--x0", type=float, default=0.0, help="Grid front-left X origin in mm (default: 0.0)")
    parser.add_argument("--y0", type=float, default=0.0, help="Grid front-left Y origin in mm (default: 0.0)")
    parser.add_argument("--max-width", type=float, default=None, help="Available free-space width in mm (fit check)")
    parser.add_argument("--max-height", type=float, default=None, help="Available free-space height in mm (fit check)")
    parser.add_argument("--stock-w", type=float, default=150.0, help="PCB stock width X in mm (default: 150)")
    parser.add_argument("--stock-h", type=float, default=100.0, help="PCB stock height Y in mm (default: 100)")
    parser.add_argument("--stock-z", type=float, default=1.5, help="PCB stock thickness Z in mm (default: 1.5)")
    parser.add_argument("--allow-outside-stock", action="store_true", help="Skip 150x100 stock bounds check")
    parser.add_argument("--cell-pitch", type=float, default=6.0, help="Center-to-center cell pitch in mm (default: 6.0)")
    parser.add_argument("--cell-text", type=str, default="R1", help="Short label drawn inside each cell (default: R1)")
    parser.add_argument("--label-power", type=float, default=4.5, help="Axis label laser power %% (default: 4.5)")
    parser.add_argument("--label-speed", type=float, default=45.0, help="Axis label feed speed mm/min (default: 45)")
    parser.add_argument("--origin-type", choices=("topFrontLeft", "bottomFrontLeft"), default="topFrontLeft")
    parser.add_argument("--swap-axes", action="store_true", help="Landscape mode: speeds on X columns, powers on Y rows")
    parser.add_argument(
        "--rows-spec",
        type=str,
        default=None,
        help="Explicit multi-pass rows as comma-separated '<speed>x<passes>' (e.g. '40x1,80x1,80x2,80x3,80x4'); overrides --f-min/--f-max/--f-step",
    )
    parser.add_argument("--out", type=pathlib.Path, default=DEFAULT_OUT, help=f"Output .nc path (default: {DEFAULT_OUT.name})")
    parser.add_argument("--svg", type=pathlib.Path, default=DEFAULT_SVG, help=f"Output .svg preview path (default: {DEFAULT_SVG.name})")
    parser.add_argument("--dry-run", action="store_true", help="Validate dimensions and print summary without writing files")
    args = parser.parse_args(argv)

    if args.cell_pitch < 2.5:
        print(f"ERROR: --cell-pitch {args.cell_pitch} mm is too small (min 2.5 mm).", file=sys.stderr)
        return 2

    powers = decimal_range(args.p_min, args.p_max, args.p_step, "power")
    if args.rows_spec is not None:
        if args.swap_axes:
            print("ERROR: --rows-spec cannot be combined with --swap-axes.", file=sys.stderr)
            return 2
        rows_spec = parse_rows_spec(args.rows_spec)
        speeds = [spd for spd, _ in rows_spec]
        layout = compute_layout(powers, speeds, args.x0, args.y0, args.cell_pitch, args.cell_text, rows_spec=rows_spec)
        axes_desc = "power on X, speed x passes on Y"
        rows_desc = ", ".join(f"{fmt_num(s)}x{p}" for s, p in rows_spec)
    else:
        rows_spec = None
        speeds = decimal_range(args.f_min, args.f_max, args.f_step, "speed")
        layout = compute_layout(powers, speeds, args.x0, args.y0, args.cell_pitch, args.cell_text, swap_axes=args.swap_axes)
        axes_desc = "speed on X, power on Y" if args.swap_axes else "power on X, speed on Y"
        rows_desc = f"{', '.join(fmt_num(f) for f in speeds)} mm/min  (step {fmt_num(args.f_step)} mm/min)"
    est_sec = estimate_seconds(layout, args.label_speed)

    print(f"Grid:      {layout['n_cols']} cols x {layout['n_rows']} rows = {len(layout['cells'])} cells ({axes_desc})")
    print(f"Power (%): {', '.join(fmt_num(p) for p in powers)}  (step {fmt_num(args.p_step)}%)")
    print(f"Rows:      {rows_desc}")
    print(f"Labels:    {fmt_num(args.label_power)}% (S{fmt_power_s(args.label_power)}) @ F{fmt_num(args.label_speed)} mm/min")
    print(f"Cell:      pitch={fmt_num(args.cell_pitch)} mm, box={layout['box_w']:.2f}x{layout['box_h']:.2f} mm, text={args.cell_text!r} ({layout['cell_text_h']:.2f} mm)")
    print(f"BBox:      X[{layout['min_x']:.2f}..{layout['max_x']:.2f}] Y[{layout['min_y']:.2f}..{layout['max_y']:.2f}] -> {layout['width']:.2f} x {layout['height']:.2f} mm")
    print(f"Est time:  {est_sec:.0f} s (~{est_sec / 60.0:.1f} min)")

    errors: List[str] = []
    if args.max_width is not None and layout["width"] > args.max_width:
        hint = "Try increasing --f-step or reducing --cell-pitch." if args.swap_axes else "Try increasing --p-step, --swap-axes, or reducing --cell-pitch."
        errors.append(
            f"Width {layout['width']:.2f} mm exceeds --max-width {args.max_width:.2f} mm "
            f"(over by {layout['width'] - args.max_width:.2f} mm). {hint}"
        )
    if args.max_height is not None and layout["height"] > args.max_height:
        hint = "Try increasing --p-step or reducing --cell-pitch." if args.swap_axes else "Try increasing --f-step, --swap-axes, or reducing --cell-pitch."
        errors.append(
            f"Height {layout['height']:.2f} mm exceeds --max-height {args.max_height:.2f} mm "
            f"(over by {layout['height'] - args.max_height:.2f} mm). {hint}"
        )
    if not args.allow_outside_stock:
        if layout["min_x"] < 0 or layout["max_x"] > args.stock_w:
            errors.append(
                f"X range [{layout['min_x']:.2f}..{layout['max_x']:.2f}] exceeds stock width [0..{args.stock_w:.2f}] mm."
            )
        if layout["min_y"] < 0 or layout["max_y"] > args.stock_h:
            errors.append(
                f"Y range [{layout['min_y']:.2f}..{layout['max_y']:.2f}] exceeds stock height [0..{args.stock_h:.2f}] mm."
            )

    if errors:
        print("FIT CHECK: FAIL", file=sys.stderr)
        for e in errors:
            print(f"  - {e}", file=sys.stderr)
        return 1

    if args.max_width is not None or args.max_height is not None:
        mw = f"{args.max_width:.2f}" if args.max_width is not None else "-"
        mh = f"{args.max_height:.2f}" if args.max_height is not None else "-"
        print(f"FIT CHECK: PASS (within {mw} x {mh} mm target box)")
    else:
        print("FIT CHECK: PASS (within stock bounds)")

    if args.dry_run:
        print("Dry run: no files written.")
        return 0

    gcode = emit_gcode(
        layout=layout,
        stock_w=args.stock_w,
        stock_h=args.stock_h,
        stock_z=args.stock_z,
        label_power=args.label_power,
        label_speed=args.label_speed,
        est_sec=est_sec,
        origin_type=args.origin_type,
    )
    svg = emit_svg(
        layout=layout,
        x0=args.x0,
        y0=args.y0,
        max_width=args.max_width,
        max_height=args.max_height,
        powers=powers,
        speeds=speeds,
        label_power=args.label_power,
        label_speed=args.label_speed,
        est_sec=est_sec,
    )

    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_text(gcode, encoding="utf-8")
    args.svg.parent.mkdir(parents=True, exist_ok=True)
    args.svg.write_text(svg, encoding="utf-8")

    print(f"Wrote NC:  {args.out} ({len(gcode.splitlines())} lines, {len(args.out.name)} chars)")
    print(f"Wrote SVG: {args.svg}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
