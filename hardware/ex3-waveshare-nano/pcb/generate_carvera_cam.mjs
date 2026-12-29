#!/usr/bin/env node
// Deterministic 6-stage Makera Carvera Air CAM generator & geometric verifier.
// Reads KiCad Gerbers + Excellon drills directly via tools/makera-pcb (zero Makera Studio).
//
// Usage:
//   node hardware/ex3-waveshare-nano/pcb/generate_carvera_cam.mjs --board v1-passive-tap
//   node hardware/ex3-waveshare-nano/pcb/generate_carvera_cam.mjs --board all --out-dir tmp/carvera-cam-check
//   node hardware/ex3-waveshare-nano/pcb/generate_carvera_cam.mjs --board v1-passive-tap --stages 2,6 --verify-only

import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

import { parseGerber, toFilledPolygons } from '../../../tools/makera-pcb/src/gerber/parser.js';
import { parseExcellon } from '../../../tools/makera-pcb/src/excellon/parser.js';
import { boundingBox, union, offsetClosed, ringArea } from '../../../tools/makera-pcb/src/geometry/clipper.js';
import { generateIsolation } from '../../../tools/makera-pcb/src/cam/isolation.js';
import { generateClearing } from '../../../tools/makera-pcb/src/cam/clearing.js';
import { generateOutline } from '../../../tools/makera-pcb/src/cam/outline.js';
import { defaultConfig, mergeConfig, isolationToolWidth } from '../../../tools/makera-pcb/src/config.js';

const SCRIPT_DIR = path.dirname(fileURLToPath(import.meta.url));
const CONFIG_PATH = path.join(SCRIPT_DIR, 'carvera_boards.json');

const RAPID_RATE = 2500; // mm/min for @MKR|TIME estimation

function parseArgs(argv) {
  const opts = {
    board: 'v1-passive-tap',
    stages: [1, 2, 3, 4, 5, 6],
    outDir: null,
    verifyOnly: false,
  };
  for (let i = 0; i < argv.length; i++) {
    const a = argv[i];
    if (a === '--board' && argv[i + 1]) opts.board = argv[++i];
    else if (a === '--stages' && argv[i + 1]) {
      opts.stages = argv[++i]
        .split(',')
        .map((s) => Number(s.trim()))
        .filter((n) => Number.isInteger(n) && n >= 1 && n <= 6);
    } else if (a === '--out-dir' && argv[i + 1]) opts.outDir = argv[++i];
    else if (a === '--verify-only') opts.verifyOnly = true;
    else if (a === '--help' || a === '-h') {
      console.log('Usage: node generate_carvera_cam.mjs [--board <name|all>] [--stages 1,2,3,4,5,6] [--out-dir <path>] [--verify-only]');
      process.exit(0);
    } else {
      throw new Error(`Unknown argument: ${a}`);
    }
  }
  return opts;
}

function fmt(n) {
  const r = Math.round(n * 1000) / 1000;
  return Object.is(r, -0) ? '0' : String(r);
}

function orderNearestRings(rings, startPt = null) {
  if (rings.length <= 1) return rings.map((r) => r.slice());
  const remaining = rings.map((r) => r.slice());
  const out = [];
  let cur = startPt;
  if (!cur) {
    const first = remaining.shift();
    out.push(first);
    cur = first[0];
  }
  while (remaining.length) {
    let best = 0;
    let bestD = Infinity;
    for (let i = 0; i < remaining.length; i++) {
      const [rx, ry] = remaining[i][0];
      const d = (rx - cur[0]) ** 2 + (ry - cur[1]) ** 2;
      if (d < bestD) { bestD = d; best = i; }
    }
    const chosen = remaining.splice(best, 1)[0];
    out.push(chosen);
    cur = chosen[0];
  }
  return out;
}

function orderNearestPolylines(lines) {
  if (lines.length <= 1) return lines.map((l) => l.slice());
  const remaining = lines.map((l) => l.slice());
  const out = [remaining.shift()];
  while (remaining.length) {
    const prev = out[out.length - 1];
    const [lx, ly] = prev[prev.length - 1];
    let bestIdx = 0;
    let bestRev = false;
    let bestD = Infinity;
    for (let i = 0; i < remaining.length; i++) {
      const l = remaining[i];
      const dStart = (l[0][0] - lx) ** 2 + (l[0][1] - ly) ** 2;
      if (dStart < bestD) { bestD = dStart; bestIdx = i; bestRev = false; }
      const end = l[l.length - 1];
      const dEnd = (end[0] - lx) ** 2 + (end[1] - ly) ** 2;
      if (dEnd < bestD) { bestD = dEnd; bestIdx = i; bestRev = true; }
    }
    const chosen = remaining.splice(bestIdx, 1)[0];
    out.push(bestRev ? chosen.slice().reverse() : chosen);
  }
  return out;
}

function orderNearestPoints(pts, startPt = [0, 0]) {
  const rem = pts.slice();
  const out = [];
  let cur = startPt;
  while (rem.length) {
    let best = 0;
    let bestD = Infinity;
    for (let i = 0; i < rem.length; i++) {
      const d = (rem[i][0] - cur[0]) ** 2 + (rem[i][1] - cur[1]) ** 2;
      if (d < bestD) { bestD = d; best = i; }
    }
    const nxt = rem.splice(best, 1)[0];
    out.push(nxt);
    cur = nxt;
  }
  return out;
}

function makeMkrHeader({ stock, side, tools, toolpaths, seconds }) {
  const origin = side === 'top'
    ? `;@MKR|ORIGIN|id=0|type_name=topFrontLeft|x=${fmt(-stock.length / 2)}|y=${fmt(-stock.width / 2)}|z=${fmt(stock.height / 2)}`
    : `;@MKR|ORIGIN|id=5|type_name=bottomFrontLeft|x=${fmt(stock.length / 2)}|y=${fmt(-stock.width / 2)}|z=${fmt(-stock.height / 2)}`;
  const lines = [
    ';@MKR|BEGIN',
    ';@MKR|SCHEMA|v=1.0.0',
    ';@MKR|MACHINE|id=CA1|name=Carvera Air',
    `;@MKR|MATERIAL|id=${stock.materialId}|name3=${stock.materialName}|name1=PCB|name2=PCB`,
    `;@MKR|STOCK|id=cuboid|length=${fmt(stock.length)}|width=${fmt(stock.width)}|height=${fmt(stock.height)}|diameter=50`,
    origin,
    ';@MKR|CAM|id=makera-pcb|name=echenon-generate-carvera-cam|v=1.0.0',
    ';@MKR|UNIT|value=mm',
    ';@MKR|MAXFEEDRATE|value=3000',
  ];
  for (const t of tools) {
    lines.push(
      `;@MKR|TOOL|number=${t.number}|id=${t.id}|name=${t.name}|type=${t.type}|handlediameter=3.175|sticklength=0|shoulderlength=${t.fluteLength}|flutelength=${t.fluteLength}|diameter=${fmt(t.diameter)}|tipdiameter=${fmt(t.tipDiameter ?? t.diameter)}|cornerradius=0|angle=0|halfAngle=${t.halfAngle ?? 0}`,
    );
  }
  lines.push(`;@MKR|TIME|seconds=${seconds.toFixed(1)}`);
  for (const tp of toolpaths) {
    lines.push(`;@MKR|TOOLPATH|number=${tp.number}|tool_number=${tp.toolNumber}|name=${tp.name}`);
  }
  lines.push(';@MKR|END', '');
  return lines;
}

class MotionTracker {
  constructor(safeZ) {
    this.lines = ['G90 G21'];
    this.x = 0;
    this.y = 0;
    this.z = safeZ;
    this.feed = 300;
    this.sec = 0;
  }
  raw(s) {
    this.lines.push(s);
    const dwell = s.match(/^G4\s+P([0-9.]+)/);
    if (dwell) this.sec += parseFloat(dwell[1]);
    else if (/^T\d+\s+M6/.test(s)) this.sec += 15;
  }
  g0(x, y, z) {
    const nx = x ?? this.x, ny = y ?? this.y, nz = z ?? this.z;
    let s = 'G0';
    if (x != null) s += ` X${fmt(x)}`;
    if (y != null) s += ` Y${fmt(y)}`;
    if (z != null) s += ` Z${fmt(z)}`;
    this.lines.push(s);
    this.sec += (Math.hypot(nx - this.x, ny - this.y, nz - this.z) / RAPID_RATE) * 60;
    this.x = nx; this.y = ny; this.z = nz;
  }
  g1(x, y, z, f) {
    const nx = x ?? this.x, ny = y ?? this.y, nz = z ?? this.z;
    const nf = f ?? this.feed;
    let s = 'G1';
    if (x != null) s += ` X${fmt(x)}`;
    if (y != null) s += ` Y${fmt(y)}`;
    if (z != null) s += ` Z${fmt(z)}`;
    if (f != null) s += ` F${fmt(f)}`;
    this.lines.push(s);
    this.sec += (Math.hypot(nx - this.x, ny - this.y, nz - this.z) / nf) * 60;
    this.x = nx; this.y = ny; this.z = nz; this.feed = nf;
  }
  finish() {
    this.lines.push('M05', 'G28', 'M02', '');
    return this.lines;
  }
}

function readOptional(filePath) {
  return fs.existsSync(filePath) ? fs.readFileSync(filePath, 'utf8') : null;
}

function loadBoardData(spec, stock) {
  const fabDir = path.join(SCRIPT_DIR, spec.fabDir);
  const gp = (suffix) => path.join(fabDir, `${spec.gerberPrefix}-${suffix}`);
  const gblText = fs.readFileSync(gp('bottom_layer.gbl'), 'utf8');
  const gm1Text = fs.readFileSync(gp('Edge_Cuts.gm1'), 'utf8');
  const bMaskText = fs.readFileSync(gp('B_Mask.gbs'), 'utf8');
  const fSilkText = readOptional(gp('F_Silkscreen.gto'));
  const bSilkText = readOptional(gp('B_Silkscreen.gbo'));
  const pthText = fs.readFileSync(gp('PTH.drl'), 'utf8');
  const npthText = readOptional(gp('NPTH.drl'));

  const topTx = (x, y) => [x + spec.offsetX, y + spec.offsetY];
  const botTx = (x, y) => [stock.length - (x + spec.offsetX), y + spec.offsetY];

  const copperPolys = toFilledPolygons(parseGerber(gblText));
  const edgeParsed = parseGerber(gm1Text);
  const edgeBounds = boundingBox([edgeParsed.strokes.flatMap((s) => s.points)]);
  const bMaskPolys = union(toFilledPolygons(parseGerber(bMaskText)));

  const drills = [];
  for (const txt of [pthText, npthText]) {
    if (!txt || !txt.trim()) continue;
    const parsed = parseExcellon(txt);
    for (const d of parsed.drills) {
      for (const h of d.holes) {
        drills.push({ diameter: d.diameter, x: h.x, y: h.y });
      }
    }
  }

  return {
    fabDir,
    copperPolys,
    edgeParsed,
    edgeBounds,
    bMaskPolys,
    fSilkText,
    bSilkText,
    drills,
    topTx,
    botTx,
  };
}

// --- Stage builders --------------------------------------------------------

function buildStage1Dowels(cfg, spec) {
  const t1 = cfg.tools.T1;
  const m = new MotionTracker(cfg.safeZ);
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=1');
  m.raw(`; T1-${t1.name} (alignment dowel pins)`);
  m.raw(`T${t1.number} M6`);
  m.raw(`S${t1.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);

  const pecks = [];
  for (let z = t1.peck; z < t1.depth - 1e-6; z += t1.peck) pecks.push(-Number(z.toFixed(3)));
  pecks.push(-t1.depth);

  for (const [dx, dy] of cfg.dowels) {
    m.g0(null, null, cfg.travelZ);
    m.g0(dx, dy, null);
    let prevZ = null;
    for (const z of pecks) {
      if (prevZ != null) m.g1(null, null, prevZ + 0.5, t1.reentryFeed);
      m.g1(null, null, z, t1.plungeFeed);
      m.g0(null, null, 1);
      prevZ = z;
    }
    m.g0(null, null, cfg.travelZ);
  }
  m.g0(null, null, cfg.safeZ);
  const body = m.finish();
  const header = makeMkrHeader({
    stock: cfg.stock,
    side: 'top',
    tools: [t1],
    toolpaths: [{ number: 1, toolNumber: t1.number, name: `[T1] STEP1_Dowel Pins` }],
    seconds: m.sec,
  });
  return { filename: `1_${spec.prefix}_TOP_dowels.nc`, content: header.concat(body).join('\n'), meta: { seconds: m.sec } };
}

function buildStage2Copper(cfg, spec, data) {
  const t2 = cfg.tools.T2;
  const t3 = cfg.tools.T3;
  const mpCfg = mergeConfig(defaultConfig, {
    safeZ: cfg.safeZ,
    travelZ: cfg.travelZ,
    isolation: {
      tool: 'vbit',
      vbitAngleDeg: t2.vbitAngleDeg,
      tipWidth: t2.tipDiameter,
      cutDepth: t2.cutDepth,
      passes: t2.passes,
      overlap: t2.overlap,
      feedXY: t2.feedXY,
      plungeFeed: t2.plungeFeed,
      rpm: t2.rpm,
    },
    clearing: {
      enable: true,
      toolDiameter: t3.diameter,
      stepoverFrac: t3.clearing.stepoverFrac,
      cutDepth: t3.clearing.cutDepth,
      margin: t3.clearing.margin,
      gap: t3.clearing.gap,
      feedXY: t3.clearing.feedXY,
      plungeFeed: t3.clearing.plungeFeed,
      rpm: t3.rpm,
    },
  });

  const tw = isolationToolWidth(mpCfg.isolation);
  const iso = generateIsolation(data.copperPolys, mpCfg.isolation);
  const clearing = generateClearing(data.copperPolys, data.edgeBounds, mpCfg, tw);

  const clearRings = orderNearestRings(clearing.paths.filter((r) => r.length >= 3));
  const isoPasses = iso.passes.map((p) => ({
    index: p.index,
    offset: p.offset,
    rings: orderNearestRings(p.rings.filter((r) => r.length >= 2)),
  }));

  const m = new MotionTracker(cfg.safeZ);
  // TP1: T3 1.0mm clearing
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=1');
  m.raw(`; T3-${t3.name} (makera-pcb Clipper2 clearing, margin=${t3.clearing.margin}mm)`);
  m.raw(`T${t3.number} M6`);
  m.raw(`S${t3.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);
  for (const ring of clearRings) {
    const [sx, sy] = data.botTx(ring[0][0], ring[0][1]);
    m.g0(null, null, cfg.travelZ);
    m.g0(sx, sy, null);
    m.g1(null, null, -t3.clearing.cutDepth, t3.clearing.plungeFeed);
    for (let i = 1; i < ring.length; i++) {
      const [px, py] = data.botTx(ring[i][0], ring[i][1]);
      m.g1(px, py, null, i === 1 ? t3.clearing.feedXY : null);
    }
    m.g1(sx, sy, null, null);
    m.g0(null, null, cfg.travelZ);
  }
  m.g0(null, null, cfg.safeZ);

  // TP2: T2 V-bit isolation
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=2');
  m.raw('M05');
  m.raw(`; T2-${t2.name} (makera-pcb Clipper2 isolation, ${isoPasses.length} passes, eff=${tw.toFixed(3)}mm)`);
  m.raw(`T${t2.number} M6`);
  m.raw(`S${t2.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);
  for (const pass of isoPasses) {
    m.raw(`; isolation pass ${pass.index + 1} @ offset ${pass.offset.toFixed(3)} mm`);
    for (const ring of pass.rings) {
      const [sx, sy] = data.botTx(ring[0][0], ring[0][1]);
      m.g0(null, null, cfg.travelZ);
      m.g0(sx, sy, null);
      m.g1(null, null, -t2.cutDepth, t2.plungeFeed);
      for (let i = 1; i < ring.length; i++) {
        const [px, py] = data.botTx(ring[i][0], ring[i][1]);
        m.g1(px, py, null, i === 1 ? t2.feedXY : null);
      }
      m.g1(sx, sy, null, null);
      m.g0(null, null, cfg.travelZ);
    }
  }
  m.g0(null, null, cfg.safeZ);

  const body = m.finish();
  const header = makeMkrHeader({
    stock: cfg.stock,
    side: 'bottom',
    tools: [t2, t3],
    toolpaths: [
      { number: 1, toolNumber: t3.number, name: '[T3] STEP2_Copper_Clearing' },
      { number: 2, toolNumber: t2.number, name: '[T2] STEP2_Copper_Isolation' },
    ],
    seconds: m.sec,
  });
  return {
    filename: `2_${spec.prefix}_BOT_copper.nc`,
    content: header.concat(body).join('\n'),
    meta: { seconds: m.sec, clearRings: clearRings.length, isoRings: isoPasses.reduce((s, p) => s + p.rings.length, 0), effWidth: tw },
  };
}

function buildLaserStage(cfg, spec, { gerberText, transform, side, stageNum, filename, tpName, laserCfg }) {
  const { power, feed, passes } = laserCfg;
  const parsed = parseGerber(gerberText);
  const polylines = [];
  for (const s of parsed.strokes) {
    if (s.points.length >= 2) polylines.push(s.points.map(([x, y]) => transform(x, y)));
  }
  for (const r of parsed.regions) {
    if (r.ring.length >= 3) {
      const pts = r.ring.map(([x, y]) => transform(x, y));
      pts.push(pts[0]);
      polylines.push(pts);
    }
  }
  const ordered = orderNearestPolylines(polylines);

  let cutLen = 0;
  let rapidLen = 0;
  let prev = [0, 0];
  for (const line of ordered) {
    rapidLen += Math.hypot(line[0][0] - prev[0], line[0][1] - prev[1]);
    for (let i = 1; i < line.length; i++) {
      cutLen += Math.hypot(line[i][0] - line[i - 1][0], line[i][1] - line[i - 1][1]);
    }
    prev = line[line.length - 1];
  }
  const estSeconds = passes * ((cutLen / feed) * 60 + (rapidLen / 1000) * 60);

  const header = makeMkrHeader({
    stock: cfg.stock,
    side,
    tools: [],
    toolpaths: [{ number: 1, toolNumber: 0, name: tpName }],
    seconds: estSeconds,
  });
  const out = [
    'G90 G21',
    ';@MKR|TOOLPATH_START|toolpath_number=1',
    'M321',
    'G0 Z0',
    'M3',
  ];
  for (let p = 1; p <= passes; p++) {
    out.push(`; Pass ${p}/${passes}`);
    for (const line of ordered) {
      out.push(`G0 X${fmt(line[0][0])} Y${fmt(line[0][1])}`);
      out.push(`G1 X${fmt(line[1][0])} Y${fmt(line[1][1])} S${power} F${feed}`);
      for (let i = 2; i < line.length; i++) {
        out.push(`G1 X${fmt(line[i][0])} Y${fmt(line[i][1])}`);
      }
      out.push('G1 S0');
    }
  }
  out.push('M05', 'M322', 'M05', 'G28', 'M02', '');
  return {
    filename,
    content: header.concat(out).join('\n'),
    meta: { seconds: estSeconds, polylines: ordered.length, cutLen, stageNum },
  };
}

function ringCentroid(ring) {
  let sx = 0, sy = 0;
  for (const [x, y] of ring) { sx += x; sy += y; }
  return [sx / ring.length, sy / ring.length];
}

function buildStage5Mask(cfg, spec, data) {
  const t5 = cfg.tools.T5;
  const r = t5.tipDiameter / 2;
  const stepover = t5.stepover;

  // Compute outer pad openings from B_Mask.gbs
  const maskPolys = data.bMaskPolys.filter((ring) => Math.abs(ringArea(ring)) > 1e-4);
  const paths = [];
  const plunges = [];

  for (const pad of maskPolys) {
    const padRings = [];
    let delta = -r;
    for (let i = 0; i < 200; i++) {
      const rings = offsetClosed([pad], delta).filter((ring) => ring.length >= 3);
      if (!rings.length) break;
      for (const ring of rings) padRings.push(ring);
      delta -= stepover;
    }
    if (padRings.length) {
      paths.push(...padRings);
    } else {
      plunges.push(ringCentroid(pad));
    }
  }

  const orderedRings = orderNearestRings(paths);
  const orderedPlunges = orderNearestPoints(plunges);

  const m = new MotionTracker(cfg.safeZ);
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=1');
  m.raw(`; T5-${t5.name} (from B_Mask.gbs, ${maskPolys.length} pad openings)`);
  m.raw(`T${t5.number} M6`);
  m.raw(`S${t5.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);

  for (const ring of orderedRings) {
    const [sx, sy] = data.botTx(ring[0][0], ring[0][1]);
    m.g0(null, null, cfg.travelZ);
    m.g0(sx, sy, null);
    m.g1(null, null, -t5.cutDepth, t5.plungeFeed);
    for (let i = 1; i < ring.length; i++) {
      const [px, py] = data.botTx(ring[i][0], ring[i][1]);
      m.g1(px, py, null, i === 1 ? t5.feedXY : null);
    }
    m.g1(sx, sy, null, null);
    m.g0(null, null, cfg.travelZ);
  }
  for (const [cx, cy] of orderedPlunges) {
    const [px, py] = data.botTx(cx, cy);
    m.g0(null, null, cfg.travelZ);
    m.g0(px, py, null);
    m.g1(null, null, -t5.cutDepth, t5.plungeFeed);
    m.g0(null, null, cfg.travelZ);
  }
  m.g0(null, null, cfg.safeZ);

  const body = m.finish();
  const header = makeMkrHeader({
    stock: cfg.stock,
    side: 'bottom',
    tools: [t5],
    toolpaths: [{ number: 1, toolNumber: t5.number, name: '[T5] STEP5_Solder Mask' }],
    seconds: m.sec,
  });
  return {
    filename: `5_${spec.prefix}_BOT_mask.nc`,
    content: header.concat(body).join('\n'),
    meta: { seconds: m.sec, maskPads: maskPolys.length, rings: orderedRings.length, plunges: orderedPlunges.length },
  };
}

function buildStage6Cut(cfg, spec, data) {
  const t3 = cfg.tools.T3;
  const t4 = cfg.tools.T4;

  const t4DrillsRaw = [];
  const t3DrillsRaw = [];
  for (const h of data.drills) {
    if (h.diameter <= t4.maxDrillDiameter) t4DrillsRaw.push(data.botTx(h.x, h.y));
    else if (h.diameter <= t3.diameter + 0.05) t3DrillsRaw.push(data.botTx(h.x, h.y));
    else throw new Error(`Unsupported drill diameter ${h.diameter} mm (add a tool mapping in carvera_boards.json)`);
  }

  const startCorner = data.botTx(data.edgeBounds.maxX, data.edgeBounds.minY);
  const t4Holes = orderNearestPoints(t4DrillsRaw, startCorner);
  const t3Holes = orderNearestPoints(t3DrillsRaw, startCorner);

  // Compute outline in Gerber coords first so inner/outer offset directions stay exact
  const outlineCfg = mergeConfig(defaultConfig, {
    outline: {
      cutterDiameter: t3.diameter,
      offsetSide: 'outside',
      tabs: t3.cut.tabs,
      tabWidth: t3.cut.tabWidth,
    },
  });
  const outlineRes = generateOutline(data.edgeParsed.strokes, outlineCfg);
  const closedLoops = outlineRes.loops.filter((l) => l.closed && l.pts.length >= 3);
  if (!closedLoops.length) throw new Error('No closed Edge_Cuts loops found');
  const maxArea = Math.max(...closedLoops.map((l) => l.area));
  const innerLoops = closedLoops.filter((l) => l.area < maxArea * 0.999);
  const outerLoops = closedLoops.filter((l) => l.area >= maxArea * 0.999);

  const m = new MotionTracker(cfg.safeZ);

  // TP1: T4 0.9mm PCB twist drill (pure vertical peck-drilling)
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=1');
  m.raw(`; T4-${t4.name} (${t4Holes.length} peck-drilled holes, zero side-load)`);
  m.raw(`T${t4.number} M6`);
  m.raw(`S${t4.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);
  for (const [hx, hy] of t4Holes) {
    m.g0(null, null, cfg.travelZ);
    m.g0(hx, hy, null);
    let prevZ = null;
    for (const z of t4.pecks) {
      if (prevZ != null) m.g1(null, null, prevZ + 0.25, t4.reentryFeed);
      m.g1(null, null, z, t4.plungeFeed);
      m.g0(null, null, 1);
      prevZ = z;
    }
    m.g0(null, null, cfg.travelZ);
  }
  m.g0(null, null, cfg.safeZ);

  // TP2: T3 1.0mm corn bit peck drills
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=2');
  m.raw('M05');
  m.raw(`; T3-${t3.name} (${t3Holes.length} peck-drilled holes)`);
  m.raw(`T${t3.number} M6`);
  m.raw(`S${t3.rpm} M3`);
  m.raw('G4 P2');
  m.g0(null, null, cfg.safeZ);
  for (const [hx, hy] of t3Holes) {
    m.g0(null, null, cfg.travelZ);
    m.g0(hx, hy, null);
    let prevZ = null;
    for (const z of t3.cut.steps) {
      if (prevZ != null) m.g1(null, null, prevZ + 0.25, t3.cut.reentryFeed);
      m.g1(null, null, z, t3.cut.plungeFeed);
      m.g0(null, null, 1);
      prevZ = z;
    }
    m.g0(null, null, cfg.travelZ);
  }
  m.g0(null, null, cfg.safeZ);

  // Helper to emit a closed loop stepped down through t3.cut.steps
  const emitCutLoop = (loop, { useTabs }) => {
    const pts = loop.pts.map((p) => {
      const [bx, by] = data.botTx(p.x, p.y);
      return { x: bx, y: by, tab: useTabs ? !!p.tab : false };
    });
    // Start on a non-tab point if possible
    const startIdx = Math.max(0, pts.findIndex((p) => !p.tab));
    const rotated = pts.slice(startIdx).concat(pts.slice(0, startIdx));
    const p0 = rotated[0];
    m.g0(null, null, cfg.safeZ);
    m.g0(p0.x, p0.y, null);
    m.g0(null, null, cfg.travelZ);

    for (const zPass of t3.cut.steps) {
      const tabActive = useTabs && zPass < t3.cut.tabFloor - 1e-6;
      m.g1(null, null, zPass, t3.cut.plungeFeed);
      let curZ = zPass;
      for (let i = 1; i <= rotated.length; i++) {
        const pt = rotated[i % rotated.length];
        const targetZ = tabActive && pt.tab ? t3.cut.tabFloor : zPass;
        if (Math.abs(targetZ - curZ) > 1e-6) {
          m.g1(pt.x, pt.y, targetZ, t3.cut.plungeFeed);
          curZ = targetZ;
        } else {
          m.g1(pt.x, pt.y, null, i === 1 ? t3.cut.feedXY : null);
        }
      }
    }
    m.g0(null, null, cfg.safeZ);
  };

  // TP3: T3 inner Edge_Cuts cutouts (NO tabs)
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=3');
  m.raw(`; T3 inner cutouts (${innerLoops.length}, zero tabs)`);
  for (const loop of innerLoops) emitCutLoop(loop, { useTabs: false });

  // TP4: T3 outer Edge_Cuts profile (with 4 holding tabs at Z-0.8)
  m.raw(';@MKR|TOOLPATH_START|toolpath_number=4');
  m.raw(`; T3 outer profile (${outerLoops.length}, ${t3.cut.tabs} tabs at Z${fmt(t3.cut.tabFloor)})`);
  for (const loop of outerLoops) emitCutLoop(loop, { useTabs: true });

  const body = m.finish();
  const header = makeMkrHeader({
    stock: cfg.stock,
    side: 'bottom',
    tools: [t3, t4],
    toolpaths: [
      { number: 1, toolNumber: t4.number, name: '[T4] STEP6_Drill 0.9 mm' },
      { number: 2, toolNumber: t3.number, name: '[T3] STEP6_Drill 1 mm' },
      { number: 3, toolNumber: t3.number, name: '[T3] STEP6_Mounting Holes' },
      { number: 4, toolNumber: t3.number, name: '[T3] STEP6_Outline' },
    ],
    seconds: m.sec,
  });
  return {
    filename: `6_${spec.prefix}_BOT_cut.nc`,
    content: header.concat(body).join('\n'),
    meta: { seconds: m.sec, drillsT4: t4Holes.length, drillsT3: t3Holes.length, innerCutouts: innerLoops.length, outerTabs: t3.cut.tabs },
  };
}

// --- Geometric verifier ----------------------------------------------------

function ptInPoly(x, y, pts) {
  let inside = false;
  for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) {
    const [xi, yi] = pts[i], [xj, yj] = pts[j];
    const hit = ((yi > y) !== (yj > y)) && (x < ((xj - xi) * (y - yi)) / (yj - yi + 1e-30) + xi);
    if (hit) inside = !inside;
  }
  return inside;
}

function orient(ax, ay, bx, by, cx, cy) {
  return (bx - ax) * (cy - ay) - (by - ay) * (cx - ax);
}

function onSeg(ax, ay, bx, by, px, py) {
  return px >= Math.min(ax, bx) - 1e-9 && px <= Math.max(ax, bx) + 1e-9 &&
         py >= Math.min(ay, by) - 1e-9 && py <= Math.max(ay, by) + 1e-9;
}

function segsIntersect(ax, ay, bx, by, cx, cy, dx, dy) {
  const o1 = orient(ax, ay, bx, by, cx, cy);
  const o2 = orient(ax, ay, bx, by, dx, dy);
  const o3 = orient(cx, cy, dx, dy, ax, ay);
  const o4 = orient(cx, cy, dx, dy, bx, by);
  if (((o1 > 0 && o2 < 0) || (o1 < 0 && o2 > 0)) && ((o3 > 0 && o4 < 0) || (o3 < 0 && o4 > 0))) return true;
  if (Math.abs(o1) < 1e-9 && onSeg(ax, ay, bx, by, cx, cy)) return true;
  if (Math.abs(o2) < 1e-9 && onSeg(ax, ay, bx, by, dx, dy)) return true;
  if (Math.abs(o3) < 1e-9 && onSeg(cx, cy, dx, dy, ax, ay)) return true;
  if (Math.abs(o4) < 1e-9 && onSeg(cx, cy, dx, dy, bx, by)) return true;
  return false;
}

function ptToSegDistSq(px, py, ax, ay, bx, by) {
  const dx = bx - ax, dy = by - ay;
  const lenSq = dx * dx + dy * dy;
  if (lenSq === 0) return (px - ax) ** 2 + (py - ay) ** 2;
  let t = ((px - ax) * dx + (py - ay) * dy) / lenSq;
  if (t < 0) t = 0; else if (t > 1) t = 1;
  return (px - (ax + t * dx)) ** 2 + (py - (ay + t * dy)) ** 2;
}

function segToSegDistSq(ax, ay, bx, by, cx, cy, dx, dy) {
  if (segsIntersect(ax, ay, bx, by, cx, cy, dx, dy)) return 0;
  return Math.min(
    ptToSegDistSq(ax, ay, cx, cy, dx, dy),
    ptToSegDistSq(bx, by, cx, cy, dx, dy),
    ptToSegDistSq(cx, cy, ax, ay, bx, by),
    ptToSegDistSq(dx, dy, ax, ay, bx, by),
  );
}

function buildIndexedPolys(rawPolys, tx) {
  return rawPolys.map((ring) => {
    const pts = ring.map(([x, y]) => tx(x, y));
    let bx0 = Infinity, by0 = Infinity, bx1 = -Infinity, by1 = -Infinity;
    for (const [x, y] of pts) {
      if (x < bx0) bx0 = x; if (x > bx1) bx1 = x;
      if (y < by0) by0 = y; if (y > by1) by1 = y;
    }
    return { pts, bx0, by0, bx1, by1 };
  });
}

function checkCommon(name, text, errs) {
  const lines = text.split(/\r?\n/).filter((l) => l.length > 0);
  const bad = lines.filter((l) => /\b(NaN|Infinity|-Infinity|undefined)\b/.test(l)).length;
  if (bad > 0) errs.push(`${name}: found ${bad} NaN/Infinity/undefined tokens`);
  const tail = lines.slice(-3);
  if (!tail.includes('G28') || !tail.includes('M02')) {
    errs.push(`${name}: missing clean G28/M02 ending (got ${JSON.stringify(tail)})`);
  }
}

function verifyStage2(name, text, cfg, data, errs) {
  const polys = buildIndexedPolys(data.copperPolys, data.botTx);
  let curTool = null, cx = 0, cy = 0, cz = cfg.safeZ;
  const cutSegs = { T3: [], T2: [] };
  const negZs = new Set();
  for (const raw of text.split(/\r?\n/)) {
    const s = raw.trim();
    if (!s || s.startsWith(';')) continue;
    const mt = s.match(/^T(\d+)\s+M6/);
    if (mt) { curTool = `T${mt[1]}`; continue; }
    const m = s.match(/^(G0|G00|G1|G01)\b(.*)$/);
    if (!m) continue;
    const cmd = m[1], rest = m[2];
    const mx = rest.match(/X(-?[0-9.]+)/), my = rest.match(/Y(-?[0-9.]+)/), mz = rest.match(/Z(-?[0-9.]+)/);
    const nx = mx ? parseFloat(mx[1]) : cx;
    const ny = my ? parseFloat(my[1]) : cy;
    const nz = mz ? parseFloat(mz[1]) : cz;
    if (mz && nz < 0) negZs.add(nz);
    if ((cmd === 'G1' || cmd === 'G01') && nz < 0 && (nx !== cx || ny !== cy) && cutSegs[curTool]) {
      cutSegs[curTool].push([cx, cy, nx, ny]);
    }
    cx = nx; cy = ny; cz = nz;
  }
  const wantZ = -cfg.tools.T2.cutDepth;
  if (negZs.size !== 1 || Math.abs([...negZs][0] - wantZ) > 1e-4) {
    errs.push(`${name}: expected single negZ=${wantZ}, got ${JSON.stringify([...negZs])}`);
  }
  const metrics = {};
  for (const [tool, minReq, pad] of [['T3', 0.85, 2.0], ['T2', 0.12, 0.6]]) {
    let crossings = 0, minDistSq = Infinity;
    for (const [ax, ay, bx, by] of cutSegs[tool]) {
      const sx0 = Math.min(ax, bx), sy0 = Math.min(ay, by);
      const sx1 = Math.max(ax, bx), sy1 = Math.max(ay, by);
      const midX = (ax + bx) / 2, midY = (ay + by) / 2;
      for (const p of polys) {
        if (sx1 + pad < p.bx0 || sx0 - pad > p.bx1 || sy1 + pad < p.by0 || sy0 - pad > p.by1) continue;
        const rPad = Math.min(pad, Math.sqrt(minDistSq) + 1e-4);
        if (sx1 + rPad < p.bx0 || sx0 - rPad > p.bx1 || sy1 + rPad < p.by0 || sy0 - rPad > p.by1) {
          if (sx1 < p.bx0 || sx0 > p.bx1 || sy1 < p.by0 || sy0 > p.by1) continue;
        }
        const pts = p.pts;
        let hit = false;
        for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) {
          const dSq = segToSegDistSq(ax, ay, bx, by, pts[j][0], pts[j][1], pts[i][0], pts[i][1]);
          if (dSq === 0) { hit = true; minDistSq = 0; break; }
          if (dSq < minDistSq) minDistSq = dSq;
        }
        if (!hit && (ptInPoly(ax, ay, pts) || ptInPoly(bx, by, pts) || ptInPoly(midX, midY, pts))) {
          hit = true;
          minDistSq = 0;
        }
        if (hit) crossings++;
      }
    }
    const minDist = Math.sqrt(minDistSq);
    metrics[tool] = { segs: cutSegs[tool].length, crossings, minDist: Number(minDist.toFixed(4)) };
    if (crossings > 0) errs.push(`${name}: ${tool} has ${crossings} copper crossings`);
    if (minDist < minReq) errs.push(`${name}: ${tool} minDist=${minDist.toFixed(4)} < ${minReq} mm`);
  }
  return metrics;
}

function verifyLaser(name, text, errs) {
  let laserS = 0, badRapids = 0, g1Count = 0;
  for (const raw of text.split(/\r?\n/)) {
    const s = raw.trim();
    if (!s || s.startsWith(';')) continue;
    const ms = s.match(/\bS([0-9.]+)/);
    if (s.startsWith('G1')) {
      g1Count++;
      if (ms) laserS = parseFloat(ms[1]);
    } else if (s === 'M5' || s === 'M05') {
      laserS = 0;
    } else if (s.startsWith('G0') && /[XY]/.test(s) && laserS > 0) {
      badRapids++;
    }
  }
  if (badRapids > 0) errs.push(`${name}: ${badRapids} unblanked G0 rapids while laser S > 0`);
  return { g1Count, badRapids };
}

function verifyStage5(name, text, cfg, spec, data, errs) {
  const polys = buildIndexedPolys(data.bMaskPolys, data.botTx);
  const wantZ = -cfg.tools.T5.cutDepth;
  const negZs = new Set();
  let cx = 0, cy = 0, cz = cfg.safeZ, outsidePts = 0, cutPts = 0;
  const tol = 0.02;
  for (const raw of text.split(/\r?\n/)) {
    const s = raw.trim();
    if (!s || s.startsWith(';')) continue;
    const m = s.match(/^(G0|G00|G1|G01)\b(.*)$/);
    if (!m) continue;
    const cmd = m[1], rest = m[2];
    const mx = rest.match(/X(-?[0-9.]+)/), my = rest.match(/Y(-?[0-9.]+)/), mz = rest.match(/Z(-?[0-9.]+)/);
    const nx = mx ? parseFloat(mx[1]) : cx;
    const ny = my ? parseFloat(my[1]) : cy;
    const nz = mz ? parseFloat(mz[1]) : cz;
    if (mz && nz < 0) negZs.add(nz);
    if ((cmd === 'G1' || cmd === 'G01') && nz < 0) {
      cutPts++;
      let ok = false;
      for (const p of polys) {
        if (nx + tol < p.bx0 || nx - tol > p.bx1 || ny + tol < p.by0 || ny - tol > p.by1) continue;
        if (ptInPoly(nx, ny, p.pts)) { ok = true; break; }
        const pts = p.pts;
        for (let i = 0, j = pts.length - 1; i < pts.length; j = i++) {
          if (ptToSegDistSq(nx, ny, pts[j][0], pts[j][1], pts[i][0], pts[i][1]) <= tol * tol) { ok = true; break; }
        }
        if (ok) break;
      }
      if (!ok) outsidePts++;
    }
    cx = nx; cy = ny; cz = nz;
  }
  const padCount = data.bMaskPolys.filter((r) => Math.abs(ringArea(r)) > 1e-4).length;
  if (spec.expected?.maskPads != null && padCount !== spec.expected.maskPads) {
    errs.push(`${name}: expected ${spec.expected.maskPads} B_Mask pads, got ${padCount}`);
  }
  if (negZs.size !== 1 || Math.abs([...negZs][0] - wantZ) > 1e-4) {
    errs.push(`${name}: expected single negZ=${wantZ}, got ${JSON.stringify([...negZs])}`);
  }
  if (outsidePts > 0) errs.push(`${name}: ${outsidePts}/${cutPts} cut points fell outside B_Mask openings (+0.02mm tol)`);
  return { padCount, cutPts, outsidePts };
}

function verifyStage6(name, text, cfg, spec, data, errs) {
  const tp = {};
  let curTp = null;
  for (const raw of text.split(/\r?\n/)) {
    const s = raw.trim();
    const m = s.match(/^;@MKR\|TOOLPATH_START\|toolpath_number=(\d+)/);
    if (m) { curTp = Number(m[1]); tp[curTp] = []; }
    else if (curTp != null) tp[curTp].push(s);
  }

  const scanDrillTp = (lines, expectedHoles, wantMinZ) => {
    let cx = 0, cy = 0, cz = cfg.safeZ, xyBelow0 = 0, minZ = Infinity;
    const pts = [];
    for (const s of lines || []) {
      if (!s || s.startsWith(';')) continue;
      const m = s.match(/^(G0|G00|G1|G01)\b(.*)$/);
      if (!m) continue;
      const cmd = m[1], rest = m[2];
      const mx = rest.match(/X(-?[0-9.]+)/), my = rest.match(/Y(-?[0-9.]+)/), mz = rest.match(/Z(-?[0-9.]+)/);
      const nx = mx ? parseFloat(mx[1]) : cx;
      const ny = my ? parseFloat(my[1]) : cy;
      const nz = mz ? parseFloat(mz[1]) : cz;
      if (nz < minZ) minZ = nz;
      if ((cmd === 'G0' || cmd === 'G00') && (mx || my)) pts.push([nx, ny]);
      if ((mx || my) && (nx !== cx || ny !== cy) && (nz <= 0 || cz <= 0)) xyBelow0++;
      cx = nx; cy = ny; cz = nz;
    }
    const expPts = expectedHoles.map((h) => data.botTx(h.x, h.y));
    let maxErr = 0;
    for (const [ex, ey] of expPts) {
      let best = Infinity;
      for (const [px, py] of pts) {
        const d = Math.hypot(ex - px, ey - py);
        if (d < best) best = d;
      }
      if (best > maxErr) maxErr = best;
    }
    if (pts.length !== expPts.length) errs.push(`${name}: expected ${expPts.length} holes, got ${pts.length}`);
    if (xyBelow0 > 0) errs.push(`${name}: ${xyBelow0} XY moves below Z0 on drill toolpath`);
    if (Math.abs(minZ - wantMinZ) > 1e-4) errs.push(`${name}: drill minZ=${minZ}, expected ${wantMinZ}`);
    if (maxErr >= 0.002) errs.push(`${name}: drill max_err=${maxErr.toFixed(4)} >= 0.002 mm`);
    return { holes: pts.length, xyBelow0, minZ, maxErr: Number(maxErr.toFixed(4)) };
  };

  const t4Exp = data.drills.filter((d) => d.diameter <= cfg.tools.T4.maxDrillDiameter);
  const t3Exp = data.drills.filter((d) => d.diameter > cfg.tools.T4.maxDrillDiameter);
  const m1 = scanDrillTp(tp[1], t4Exp, -cfg.tools.T4.depth);
  const m2 = scanDrillTp(tp[2], t3Exp, -cfg.tools.T3.cut.depth);

  // TP3: inner cutouts (expect 0 tabs)
  let innerCount = 0, innerTabMoves = 0;
  for (const s of tp[3] || []) {
    if (/^G0\s+X/.test(s)) innerCount++;
    if (/^G1\s+.*X.*Z-0\.8\b/.test(s)) innerTabMoves++;
  }
  if (spec.expected?.innerCutouts != null && innerCount !== spec.expected.innerCutouts) {
    errs.push(`${name}: expected ${spec.expected.innerCutouts} inner cutouts, got ${innerCount}`);
  }
  if (innerTabMoves > 0) errs.push(`${name}: inner cutouts unexpectedly have ${innerTabMoves} tab climbs`);

  // TP4: outer profile (count distinct tab plateaus on final Z-2.0 pass)
  let finalTabs = 0, inFinal = false, inTab = false, minOuterZ = Infinity;
  const tabZ = cfg.tools.T3.cut.tabFloor;
  const finalZ = -cfg.tools.T3.cut.depth;
  for (const s of tp[4] || []) {
    if (!s || s.startsWith(';')) continue;
    const mz = s.match(/Z(-?[0-9.]+)/);
    if (s.startsWith('G1')) {
      if (mz) {
        const z = parseFloat(mz[1]);
        if (z < minOuterZ) minOuterZ = z;
        if (!/[XY]/.test(s) && Math.abs(z - finalZ) < 1e-4) inFinal = true;
        if (inFinal) {
          if (Math.abs(z - tabZ) < 1e-4 && !inTab) { finalTabs++; inTab = true; }
          else if (Math.abs(z - finalZ) < 1e-4 && inTab) { inTab = false; }
        }
      }
    }
  }
  if (Math.abs(minOuterZ - finalZ) > 1e-4) errs.push(`${name}: outer minZ=${minOuterZ}, expected ${finalZ}`);
  if (spec.expected?.outerTabs != null && finalTabs !== spec.expected.outerTabs) {
    errs.push(`${name}: expected ${spec.expected.outerTabs} outer tabs on Z${finalZ} pass, got ${finalTabs}`);
  }
  return { t4: m1, t3Drills: m2, innerCutouts: innerCount, innerTabMoves, outerMinZ: minOuterZ, finalTabs };
}

function main() {
  const opts = parseArgs(process.argv.slice(2));
  const cfg = JSON.parse(fs.readFileSync(CONFIG_PATH, 'utf8'));
  const boardNames = opts.board === 'all' ? Object.keys(cfg.boards) : [opts.board];

  let totalErrors = 0;
  for (const bname of boardNames) {
    const spec = cfg.boards[bname];
    if (!spec) throw new Error(`Unknown board "${bname}" (available: ${Object.keys(cfg.boards).join(', ')})`);
    const outDir = opts.outDir
      ? (boardNames.length > 1 ? path.resolve(opts.outDir, bname) : path.resolve(opts.outDir))
      : path.join(SCRIPT_DIR, spec.camDir);
    fs.mkdirSync(outDir, { recursive: true });

    console.log(`\n=== ${bname} -> ${outDir} ===`);
    const data = loadBoardData(spec, cfg.stock);
    const stageMap = {
      1: () => [buildStage1Dowels(cfg, spec)],
      2: () => [buildStage2Copper(cfg, spec, data)],
      3: () => data.fSilkText
        ? [
            buildLaserStage(cfg, spec, { gerberText: data.fSilkText, transform: data.topTx, side: 'top', stageNum: 3, filename: `3a_${spec.prefix}_TOP_silk_paste.nc`, tpName: 'STEP3A_TOP_Silk_Paste', laserCfg: cfg.laserPaste }),
            buildLaserStage(cfg, spec, { gerberText: data.fSilkText, transform: data.topTx, side: 'top', stageNum: 3, filename: `3b_${spec.prefix}_TOP_silk_etch.nc`, tpName: 'STEP3B_TOP_Silk_Etch', laserCfg: cfg.laserEtch }),
          ]
        : [],
      4: () => data.bSilkText
        ? [
            buildLaserStage(cfg, spec, { gerberText: data.bSilkText, transform: data.botTx, side: 'bottom', stageNum: 4, filename: `4a_${spec.prefix}_BOT_silk_paste.nc`, tpName: 'STEP4A_BOT_Silk_Paste', laserCfg: cfg.laserPaste }),
            buildLaserStage(cfg, spec, { gerberText: data.bSilkText, transform: data.botTx, side: 'bottom', stageNum: 4, filename: `4b_${spec.prefix}_BOT_silk_etch.nc`, tpName: 'STEP4B_BOT_Silk_Etch', laserCfg: cfg.laserEtch }),
          ]
        : [],
      5: () => [buildStage5Mask(cfg, spec, data)],
      6: () => [buildStage6Cut(cfg, spec, data)],
    };
    const defaultNames = {
      1: [`1_${spec.prefix}_TOP_dowels.nc`],
      2: [`2_${spec.prefix}_BOT_copper.nc`],
      3: [`3a_${spec.prefix}_TOP_silk_paste.nc`, `3b_${spec.prefix}_TOP_silk_etch.nc`],
      4: [`4a_${spec.prefix}_BOT_silk_paste.nc`, `4b_${spec.prefix}_BOT_silk_etch.nc`],
      5: [`5_${spec.prefix}_BOT_mask.nc`],
      6: [`6_${spec.prefix}_BOT_cut.nc`],
    };

    const errs = [];
    for (const s of opts.stages) {
      let entries = [];
      if (opts.verifyOnly) {
        for (const fn of defaultNames[s]) {
          const p = path.join(outDir, fn);
          if (!fs.existsSync(p)) { errs.push(`missing file ${p}`); continue; }
          entries.push({ filename: fn, content: fs.readFileSync(p, 'utf8'), estMin: null });
        }
      } else {
        const results = stageMap[s]();
        if (!results.length) { console.log(`  Stage ${s}: skipped (no source layer)`); continue; }
        for (const res of results) {
          fs.writeFileSync(path.join(outDir, res.filename), res.content, 'utf8');
          entries.push({ filename: res.filename, content: res.content, estMin: (res.meta.seconds / 60).toFixed(1) });
        }
      }
      for (const { filename, content, estMin } of entries) {
        checkCommon(filename, content, errs);
        const bytes = Buffer.byteLength(content, 'utf8');
        const lines = content.split(/\r?\n/).length;
        let detail = '';
        if (s === 2) detail = JSON.stringify(verifyStage2(filename, content, cfg, data, errs));
        else if (s === 3 || s === 4) detail = JSON.stringify(verifyLaser(filename, content, errs));
        else if (s === 5) detail = JSON.stringify(verifyStage5(filename, content, cfg, spec, data, errs));
        else if (s === 6) detail = JSON.stringify(verifyStage6(filename, content, cfg, spec, data, errs));
        console.log(`  Stage ${s} ${filename}: ${(bytes / 1024).toFixed(1)} KB, ${lines} lines${estMin ? `, est ${estMin} min` : ''}${detail ? ` | ${detail}` : ''}`);
      }
    }

    if (errs.length) {
      console.error(`  FAIL (${errs.length} error(s)):`);
      for (const e of errs) console.error(`    - ${e}`);
      totalErrors += errs.length;
    } else {
      console.log(`  PASS: all requested stages verified cleanly.`);
    }
  }

  if (totalErrors > 0) process.exit(1);
}

main();
