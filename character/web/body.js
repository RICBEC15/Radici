// The player character in the browser: slider table, presets and the placeholder body.
//
// A hand-made JavaScript version of character/src (params.cpp, sdf.cpp, body.cpp, mesher.cpp), for
// the Immortal and for Saelith. C++ stays the reference for the body: check.mjs compares the two,
// so when the C++ body changes this file has to follow. The styles (hair types, outfits, hats and
// eyelashes) exist only here for now. No DOM: the page runs this in workers, the check in Node.
const RadiciBody = (() => {
  // The first seven surfaces are those of the C++ core (cloth is the underwear); the rest are styles.
  const SURFACES = ["skin", "lips", "hair", "cloth", "sclera", "iris", "pupil", "outfit", "trim", "shoe", "hat", "lash"];
  const [SKIN, LIPS, HAIR, CLOTH, SCLERA, IRIS, PUPIL, OUTFIT, TRIM, SHOE, HAT, LASH] = SURFACES.keys();
  const HEAD = 1, NECK = 2, CHEST = 3, BELLY = 4, PELVIS = 5, ARM = 6, HAND = 7, LEG = 8, FOOT = 9, GARMENT = 10;
  const bits = (...regions) => regions.reduce((m, r) => m | (1 << r), 0);

  // ---- styles. Each entry starts with its label. Hair: length and volume, which set the two hair
  // sliders. Outfits and hats: how the page shades them (3 cloth, 5 hide, 6 fur, 7 suit, 8 metal, 9 straw).
  const HAIRS = { none: ["No hair", 0, 0], shaved: ["Shaved", 0, 0], crop: ["Cropped", 0.15, 0], short: ["Short", 0.28, 0.3], bob: ["Bob", 0.5, 0.5],
    long: ["Long", 1, 0.2], tail: ["Ponytail", 0.22, 0], knot: ["Top knot", 0.2, 0], braid: ["Braid", 0.3, 0],
    braids: ["Two braids", 0.3, 0.1], curls: ["Curls", 0.55, 1], fade: ["Fade", 0, 0], quiff: ["Quiff", 0.05, 0],
    undercut: ["Undercut", 0, 0], hawk: ["Faux hawk", 0, 0], fringe: ["Bob with fringe", 0.5, 0.3], buns: ["Space buns", 0.2, 0] };
  const OUTFITS = { none: ["Underwear", 3, 3], hide: ["Hide wrap", 5, 6], fur: ["Fur tunic", 6, 5], linen: ["Linen tunic", 3, 3],
    robe: ["Long robe", 3, 3], modern: ["Shirt and trousers", 3, 3], star: ["Star suit", 7, 7] };
  const HATS = { none: ["None", 3], band: ["Headband", 3], circlet: ["Circlet", 8], cap: ["Fur cap", 6], hood: ["Hood", 3], straw: ["Straw hat", 9] };
  const LASHES = { none: ["None"], natural: ["Natural", 14, 0.38, 0.3, 0, 1], long: ["Long", 16, 0.62, 0.45, 6, 1],
    thick: ["Thick", 26, 0.5, 0.4, 9, 1.6], curled: ["Curled", 18, 0.55, 1, 0, 1], winged: ["Winged", 18, 0.45, 0.5, 0, 1.2] };
  const own = (map, id, other) => (typeof id === "string" && Object.hasOwn(map, id) ? id : other);
  const hex = (c, other) => (typeof c === "string" && /^#[0-9a-f]{6}$/i.test(c) ? c.toLowerCase() : other);
  // A style with nothing chosen is the plain C++ body: hair by the sliders, underwear, no hat, no lashes.
  function cleanStyle(s) {
    s = s && typeof s === "object" ? s : {};
    return { hair: own(HAIRS, s.hair, ""), outfit: own(OUTFITS, s.outfit, "none"), outfitColor: hex(s.outfitColor, "#8c6a4a"),
      hat: own(HATS, s.hat, "none"), hatColor: hex(s.hatColor, "#6e4b32"), lashes: own(LASHES, s.lashes, "none") };
  }
  const materials = (style) => { const s = cleanStyle(style); return [0, 1, 2, 3, 4, 4, 4, OUTFITS[s.outfit][1], OUTFITS[s.outfit][2], 5, HATS[s.hat][1], 10]; };
  const UNION = 0, SUBTRACT = 1, GROW = 2;
  const ELLIPSOID = 0, CONE = 1, BOX = 2;
  const DEG = Math.PI / 180;
  const { sqrt, abs, min, max, sin, cos, pow, ceil, floor } = Math;

  // ---- small helpers
  const add = (a, b) => [a[0] + b[0], a[1] + b[1], a[2] + b[2]];
  const sub = (a, b) => [a[0] - b[0], a[1] - b[1], a[2] - b[2]];
  const scale = (a, s) => [a[0] * s, a[1] * s, a[2] * s];
  const dot = (a, b) => a[0] * b[0] + a[1] * b[1] + a[2] * b[2];
  const cross = (a, b) => [a[1] * b[2] - a[2] * b[1], a[2] * b[0] - a[0] * b[2], a[0] * b[1] - a[1] * b[0]];
  const len = (a) => sqrt(dot(a, a));
  const norm = (a) => { const l = len(a); return l > 1e-12 ? scale(a, 1 / l) : [0, 0, 1]; };
  const lerp = (a, b, t) => a + (b - a) * t;
  const lerp3 = (a, b, t) => add(a, scale(sub(b, a), t));
  const clamp = (v, lo, hi) => (v < lo ? lo : v > hi ? hi : v);
  const smoothstep = (lo, hi, v) => { const t = clamp((v - lo) / (hi - lo), 0, 1); return t * t * (3 - 2 * t); };

  // ---- the slider table and presets (params.cpp)
  function loadTable(params, characterId = "immortal") {
    const who = params.characters.find((c) => c.id === characterId);
    const sliders = params.sliders.map((s) => {
      const [lo, hi] = who.ranges?.[s.id] ?? [s.min, s.max];
      return { ...s, min: lo, max: hi, default: clamp(who.defaults?.[s.id] ?? s.default, lo, hi), enabled: !(who.exclude ?? []).includes(s.id) };
    });
    const palette = (kind) => params.palettes[who.palettes[kind]];
    return { character: who.id, label: who.label, name: who.name ?? "", elf: !!who.elf, groups: params.groups, sliders, palettes: { skin: palette("skin"), eyes: palette("eyes"), hair: palette("hair") } };
  }
  const defaults = (table) => Object.fromEntries(table.sliders.map((s) => [s.id, s.default]));

  // Keeps every value inside its range: this is where the adult-only limits hold for any input.
  function clampValues(table, values) {
    const out = {};
    let moved = 0;
    for (const s of table.sliders) {
      const v = values[s.id];
      if (v === undefined) { out[s.id] = s.default; continue; }
      out[s.id] = Number.isFinite(v) ? clamp(v, s.min, s.max) : s.default;
      if (out[s.id] !== v) moved++;
    }
    return { values: out, moved };
  }
  // On 2026-12-26 the Immortal became a young man of 20: characters saved before that take the new starting
  // values wherever they still had the old ones, and keep everything their player had chosen.
  const BEFORE_20 = { body_fat: 0.3, muscle: 0.35, beard: 0.3 };
  const younger = (table, values) => (table.character !== "immortal" || !values ? values
    : { ...values, ...Object.fromEntries(table.sliders.filter((s) => values[s.id] === BEFORE_20[s.id]).map((s) => [s.id, s.default])) });
  // The preset file the Unreal editor reads and writes (architecture doc 12.4).
  // "style" is an extra the C++ reader skips for now.
  const writePreset = (table, { name, values, fromPhoto, style }) => JSON.stringify({
    kind: "radici.character", schema: 1, character: table.character, name, fromPhoto: !!fromPhoto,
    values: clampValues(table, values).values, style: cleanStyle(style),
  }, null, 2);
  function readPreset(table, text) {
    let root;
    try { root = JSON.parse(text); } catch { return { error: "This is not a character code. Copy the whole text and try again." }; }
    if (!root || root.kind !== "radici.character") return { error: "This is not a Radici character." };
    if (root.schema !== 1) return { error: "This character was made with a different version of the editor." };
    if (root.character !== table.character) return { error: "This code is for the other character.", other: true };
    const { values, moved } = clampValues(table, root.values && typeof root.values === "object" ? root.values : {});
    return { name: typeof root.name === "string" ? root.name.slice(0, 40) : "", values, moved, fromPhoto: root.fromPhoto === true, style: cleanStyle(root.style) };
  }

  const toLinear = (c) => (c <= 0.04045 ? c / 12.92 : pow((c + 0.055) / 1.055, 2.4));
  function paletteColor(stops, t) {
    const at = clamp(t, 0, 1) * (stops.length - 1);
    const lower = min(floor(at), stops.length - 2);
    return [0, 1, 2].map((c) => lerp(toLinear(stops[lower][c] / 255), toLinear(stops[lower + 1][c] / 255), at - lower));
  }
  // One linear color per surface, in the order of SURFACES.
  function colors(table, v, style) {
    const st = cleanStyle(style), fromHex = (h) => [1, 3, 5].map((i) => toLinear(parseInt(h.slice(i, i + 2), 16) / 255));
    const outfit = fromHex(st.outfitColor);
    const skin = paletteColor(table.palettes.skin, v.skin_tone);
    const warm = max(v.skin_undertone, 0), cool = max(-v.skin_undertone, 0);
    skin[0] *= 1 + 0.04 * warm + 0.06 * cool;
    skin[1] *= 1 + 0.02 * warm - 0.05 * cool;
    skin[2] *= 1 - 0.10 * warm + 0.04 * cool;
    const hair = paletteColor(table.palettes.hair, v.hair_color).map((c) => lerp(c, 0.42, clamp(v.hair_gray, 0, 1)));
    return [skin, [skin[0] * 0.92, skin[1] * 0.58, skin[2] * 0.60], hair, [0.105, 0.098, 0.092], [0.80, 0.77, 0.72],
      paletteColor(table.palettes.eyes, v.eye_color), [0.004, 0.004, 0.004],
      outfit, outfit.map((c) => c * 0.4 + 0.012), [0.05, 0.032, 0.022], fromHex(st.hatColor), hair.map((c) => c * 0.1)];
  }

  // ---- shapes (sdf.cpp)
  class Shapes {
    constructor() { this.prims = []; }
    push(kind, blend, region, surface) {
      const p = { kind, op: UNION, surface, region, blend, thickness: 0, c: [0, 0, 0], ax: [1, 0, 0], ay: [0, 1, 0], az: [0, 0, 1],
        r: [1, 1, 1], rounding: 0, a: [0, 0, 0], b: [0, 0, 0], ra: 1, rb: 1, clipped: false, n: [0, 0, 1], off: 0, cb: 0 };
      this.prims.push(p);
      return p;
    }
    ellipsoid(c, r, blend, region, surface = SKIN) { return Object.assign(this.push(ELLIPSOID, blend, region, surface), { c, r }); }
    cone(a, b, ra, rb, blend, region, surface = SKIN) { return Object.assign(this.push(CONE, blend, region, surface), { a, b, ra, rb }); }
    box(c, r, rounding, blend, region) { return Object.assign(this.push(BOX, blend, region, SKIN), { c, r, rounding }); }
  }
  function orient(p, along, hint) {
    const z = norm(along);
    let x = sub(hint, scale(z, dot(hint, z)));
    if (len(x) < 1e-4) x = cross(z, [0, 1, 0]);
    x = norm(x);
    p.az = z; p.ax = x; p.ay = cross(z, x);
    return p;
  }
  function clip(p, normal, through, rounding = 0) {
    p.clipped = true; p.n = norm(normal); p.off = dot(p.n, through); p.cb = rounding;
  }
  // Bounds and cached terms, flattened to plain numbers because distance() runs millions of times.
  function finalize(p) {
    let bound, radius, ba = [0, 0, 0], l2 = 0, rr = 0;
    if (p.kind === CONE) {
      ba = sub(p.b, p.a);
      let l = len(ba);
      if (l < 1e-3) { p.b = add(p.a, [0, 0, 1e-3]); ba = sub(p.b, p.a); l = 1e-3; }
      const most = l * 0.95;
      if (p.ra - p.rb > most) p.rb = p.ra - most;
      if (p.rb - p.ra > most) p.ra = p.rb - most;
      l2 = dot(ba, ba); rr = p.ra - p.rb;
      bound = scale(add(p.a, p.b), 0.5); radius = l * 0.5 + max(p.ra, p.rb);
    } else {
      bound = p.c; radius = p.kind === BOX ? len(p.r) : max(...p.r);
    }
    const o = p.kind === CONE ? p.a : p.c;
    // Half sizes of the box around the shape, along x, y and z.
    const [ex, ey, ez] = [0, 1, 2].map((i) => {
      const [x, y, z] = [p.ax[i] * p.r[0], p.ay[i] * p.r[1], p.az[i] * p.r[2]].map(abs);
      return p.kind === CONE ? max(abs(p.a[i] - bound[i]) + p.ra, abs(p.b[i] - bound[i]) + p.rb) : p.kind === BOX ? x + y + z : sqrt(x * x + y * y + z * z);
    });
    return { kind: p.kind, op: p.op, surface: p.surface, region: p.region, blend: p.blend, thickness: p.thickness, mask: p.mask | 0, flat: !!p.flat,
      ox: o[0], oy: o[1], oz: o[2], xx: p.ax[0], xy: p.ax[1], xz: p.ax[2], yx: p.ay[0], yy: p.ay[1], yz: p.ay[2],
      zx: p.az[0], zy: p.az[1], zz: p.az[2], rx: p.r[0], ry: p.r[1], rz: p.r[2], rounding: p.rounding,
      bax: ba[0], bay: ba[1], baz: ba[2], ra: p.ra, rb: p.rb, l2, rr, a2: l2 - rr * rr, il2: l2 ? 1 / l2 : 0,
      clipped: p.clipped, nx: p.n[0], ny: p.n[1], nz: p.n[2], off: p.off, cb: p.cb,
      bx: bound[0], by: bound[1], bz: bound[2], ex, ey, ez, radius, inv: p.kind === ELLIPSOID ? max(...p.r) / min(...p.r) : 1 };
  }
  function smin(a, b, k) {
    if (k <= 0) return a < b ? a : b;
    const diff = a > b ? a - b : b - a;
    const h = k - diff > 0 ? (k - diff) / k : 0;
    return (a < b ? a : b) - h * h * k * 0.25;
  }
  const smax = (a, b, k) => -smin(-a, -b, k);
  function distance(p, x, y, z) {
    const px = x - p.ox, py = y - p.oy, pz = z - p.oz;
    let d;
    if (p.kind === CONE) {
      const along = px * p.bax + py * p.bay + pz * p.baz;
      const rest = along - p.l2;
      const sx = px * p.l2 - p.bax * along, sy = py * p.l2 - p.bay * along, sz = pz * p.l2 - p.baz * along;
      const x2 = sx * sx + sy * sy + sz * sz, y2 = along * along * p.l2, z2 = rest * rest * p.l2;
      const k = (p.rr < 0 ? -1 : 1) * p.rr * p.rr * x2;
      if ((rest < 0 ? -1 : 1) * p.a2 * z2 > k) d = sqrt(x2 + z2) * p.il2 - p.rb;
      else if ((along < 0 ? -1 : 1) * p.a2 * y2 < k) d = sqrt(x2 + y2) * p.il2 - p.ra;
      else d = (sqrt(x2 * p.a2 * p.il2) + along * p.rr) * p.il2 - p.ra;
    } else {
      const qx = px * p.xx + py * p.xy + pz * p.xz, qy = px * p.yx + py * p.yy + pz * p.yz, qz = px * p.zx + py * p.zy + pz * p.zz;
      if (p.kind === ELLIPSOID) {
        const ax = qx / p.rx, ay = qy / p.ry, az = qz / p.rz;
        const bx = ax / p.rx, by = ay / p.ry, bz = az / p.rz;
        const k0 = sqrt(ax * ax + ay * ay + az * az), k1 = sqrt(bx * bx + by * by + bz * bz);
        d = k1 < 1e-9 ? -min(p.rx, p.ry, p.rz) : (k0 * (k0 - 1)) / k1;
      } else {
        const dx = abs(qx) - p.rx + p.rounding, dy = abs(qy) - p.ry + p.rounding, dz = abs(qz) - p.rz + p.rounding;
        const ex = max(dx, 0), ey = max(dy, 0), ez = max(dz, 0);
        d = sqrt(ex * ex + ey * ey + ez * ez) + min(max(dx, dy, dz), 0) - p.rounding;
      }
    }
    return p.clipped ? smax(d, x * p.nx + y * p.ny + z * p.nz - p.off, p.cb) : d;
  }
  let hitSurface = 0, hitRegion = 0; // what the last evaluate() found, besides the distance
  function evaluate(prims, x, y, z) {
    let d = 1e9;
    hitSurface = 0; hitRegion = 0;
    for (let i = 0; i < prims.length; i++) {
      const p = prims[i];
      // A shape too far away to matter is skipped without measuring it: its distance is at least (gap to its sphere) / inv.
      const reach = (p.op === UNION ? d + p.blend : p.op === SUBTRACT ? p.blend - d : d) * p.inv + p.radius;
      const cx = x - p.bx, cy = y - p.by, cz = z - p.bz;
      if (reach < 0 || cx * cx + cy * cy + cz * cz >= reach * reach) continue;
      const e = distance(p, x, y, z);
      if (p.op === UNION) {
        if (e < d) { hitSurface = p.surface; hitRegion = p.region; }
        d = smin(d, e, p.blend);
      } else if (p.op === SUBTRACT) {
        d = smax(d, -e, p.blend);
      } else if (!p.mask || (p.mask >> hitRegion) & 1) { // a grown layer may be limited to some body regions
        const grown = smax(d - p.thickness, e, p.blend);
        if (grown < d) { hitSurface = p.surface; d = grown; }
      }
    }
    return d;
  }

  // ---- the figure (body.cpp). Units are cm; X forward, Z up, feet on Z = 0.
  function makeFigure(v, elf = false) {
    const S = v.height, fem = clamp(v.body_base, 0, 1);
    const headH = S * 0.130 * (1 + 0.05 * v.head_size);
    const shoulderZ = S - headH - S * 0.045 * (1 + 0.25 * v.neck_length);
    const crotch = S * (0.470 + 0.015 * v.leg_length);
    const torso = shoulderZ - crotch;
    const hs = headH / 23, hw = 1 + 0.06 * v.head_width;
    const origin = [0.3, 0, S - headH * 0.5];
    const head = (x, y, z) => [origin[0] + x * hs, origin[1] + y * hs * hw, origin[2] + z * hs];
    const eyeY = 3.15 * (1 + 0.07 * v.eye_spacing);
    return { S, fem, headH, crotch, torso, hs, hw, origin, head, navelZ: crotch + 0.40 * torso, bustZ: crotch + 0.74 * torso,
      hipHalf: S * lerp(0.096, 0.104, fem), eyeR: (1.38 - 0.08 * fem) * hs * (1 + 0.08 * v.eye_size),
      eyes: [head(6.15, eyeY, 0.3), head(6.15, -eyeY, 0.3)], top: fem >= 0.5, brow: v.brow_thickness, elf };
  }

  function addTorso(g, f, v) {
    const { S, fem, crotch, torso, bustZ } = f, masc = 1 - fem;
    const mf = (m, w) => lerp(m, w, fem);
    const at = (t) => crotch + torso * t;
    const fat = v.body_fat, muscle = v.muscle, frame = 1 + 0.06 * v.frame;
    const fatG = 1 + 0.35 * (fat - 0.3), muscleG = 1 + 0.30 * (muscle - 0.35);
    const shoulder = f.shoulder = S * mf(0.1175, 0.110) * frame * (1 + 0.08 * v.shoulder_width);
    const chest = S * mf(0.088, 0.080) * frame * (1 + 0.08 * v.chest_width) * sqrt(fatG);
    const chestD = S * mf(0.064, 0.058) * (1 + 0.10 * v.chest_depth) * pow(fatG, 0.8);
    const waist = S * mf(0.080, 0.069) * (1 + 0.10 * v.waist_width) * pow(fatG, 1.3);
    const waistD = S * mf(0.056, 0.052) * pow(fatG, 1.5);
    const hip = f.hipHalf * frame * (1 + 0.08 * v.hip_width) * pow(fatG, 0.8);
    const hipD = S * mf(0.060, 0.066) * fatG;

    g.ellipsoid([-0.004 * S, 0, at(0.17)], [hipD, hip * 0.92, S * 0.072], 0, PELVIS);
    g.ellipsoid([0.004 * S, 0, at(0.42)], [waistD, waist, S * 0.085], S * 0.05, BELLY);
    g.ellipsoid([0, 0, at(0.68)], [chestD, chest, S * 0.112], S * 0.05, CHEST);
    g.ellipsoid([-chestD * 0.30, 0, at(0.74)], [chestD * 0.78, chest * (1.02 + 0.08 * muscle), S * 0.085], S * 0.04, CHEST);
    g.ellipsoid([-0.010 * S, 0, at(0.92)], [chestD * 0.70, shoulder * 0.90, S * 0.048], S * 0.04, CHEST);

    const neckR = S * mf(0.030, 0.029) * (1 + 0.12 * v.neck_thickness) * (1 + 0.15 * (muscle - 0.35)) * pow(fatG, 0.3);
    const neckBase = [-0.012 * S, 0, at(1.02)];
    for (const side of [1, -1]) {
      g.cone(neckBase, [-0.012 * S, side * (shoulder - 0.012 * S), at(0.965)], neckR * (0.85 + 0.15 * masc), S * 0.022, S * 0.03, CHEST);
    }
    const pec = clamp((masc * (0.45 + muscle) + fem * 0.25) * muscleG, 0.2, 1.6);
    for (const side of [1, -1]) {
      g.ellipsoid([chestD * 0.48, side * S * 0.043, bustZ + 0.012 * S], [S * 0.026 * pec, S * 0.050 * pec, S * 0.036 * pec], S * 0.03, CHEST);
    }
    const bust = v.bust * fem;
    if (bust > 0.02) {
      const r = S * (0.020 + 0.034 * bust) * pow(fatG, 0.6);
      for (const side of [1, -1]) {
        orient(g.ellipsoid([chestD * 0.62, side * chest * 0.46, bustZ], [r * 0.92, r, r * 0.95], S * 0.025, CHEST), [0, side * 0.25, 1], [1, 0, 0]);
      }
    }
    if (fat > 0.35) {
      const extra = (fat - 0.35) / 0.65;
      g.ellipsoid([waistD * (0.45 + 0.25 * extra), 0, f.navelZ - 0.012 * S], [waistD * (0.55 + 0.35 * extra), waist * 0.78, S * 0.07], S * 0.04, BELLY);
    }
    const glute = (1 + 0.15 * v.glutes) * pow(fatG, 0.7) * mf(1, 1.08);
    for (const side of [1, -1]) {
      g.ellipsoid([-hipD * 0.52, side * hip * 0.44, crotch + 0.058 * S], [S * 0.044 * glute, S * 0.048 * glute, S * 0.058 * glute], S * 0.03, PELVIS);
    }
    // The neck in two parts: the lower one grows out of the shoulders here; the upper one joins the head after the face
    // (addHead), with a tighter blend, so the jaw keeps its edge instead of melting into the neck.
    const neckFrom = add(neckBase, [0, 0, -0.01 * S]), neckTo = f.head(-2, 0, -7.2), neckMid = neckFrom.map((a, i) => lerp(a, neckTo[i], 0.4));
    g.cone(neckFrom, neckMid, neckR, neckR * 0.98, S * 0.02, NECK);
    f.neck = [neckMid, neckTo, neckR * 0.98, neckR * 0.95];

    // Arms in a relaxed A pose.
    const armScale = 1 + 0.04 * v.arm_length, upper = S * 0.186 * armScale, fore = S * 0.146 * armScale;
    const handScale = 1 + 0.06 * v.hand_size, handL = S * 0.108 * handScale;
    const armG = (1 + 0.10 * v.arm_girth) * pow(fatG, 0.9) * (1 + 0.25 * (muscle - 0.35) * (0.5 + masc));
    for (const side of [1, -1]) {
      const joint = [-0.010 * S, side * (shoulder - 0.02 * S), at(0.93)];
      const dirU = norm([0.06, side * sin(27 * DEG), -cos(27 * DEG)]), elbow = add(joint, scale(dirU, upper));
      const dirF = norm([0.16, side * sin(21 * DEG), -cos(21 * DEG)]), wrist = add(elbow, scale(dirF, fore));
      g.ellipsoid(add(joint, [0, side * 0.012 * S, -0.008 * S]), scale([S * 0.031, S * 0.029, S * 0.040], sqrt(armG)), S * 0.02, ARM);
      g.cone(joint, elbow, S * mf(0.0275, 0.0240) * armG, S * mf(0.0195, 0.0168) * armG, S * 0.015, ARM);
      orient(g.ellipsoid(add(lerp3(joint, elbow, 0.55), [0.010 * S, 0, 0]), scale([S * 0.017, S * 0.016, upper * 0.28], armG * (0.85 + 0.3 * muscle)), S * 0.012, ARM), dirU, [1, 0, 0]);
      g.cone(elbow, wrist, S * mf(0.0195, 0.0168) * armG, S * mf(0.0140, 0.0120) * sqrt(armG), S * 0.012, ARM);
      orient(g.ellipsoid(lerp3(elbow, wrist, 0.28), scale([S * 0.017, S * 0.019, fore * 0.30], armG), S * 0.012, ARM), dirF, [1, 0, 0]);

      const dirH = norm([0.10, side * sin(18 * DEG), -cos(18 * DEG)]);
      const palmN = norm(sub([0, -side, 0], scale(dirH, dot([0, -side, 0], dirH))));
      const handW = S * mf(0.0245, 0.0225) * handScale, handT = S * mf(0.0085, 0.0075) * handScale * sqrt(fatG);
      orient(g.box(add(wrist, scale(dirH, handL * 0.27)), [handT, handW, handL * 0.27], handT * 0.95, S * 0.008, HAND), dirH, palmN);
      orient(g.box(add(wrist, scale(dirH, handL * 0.74)), [handT * 0.75, handW * 0.92, handL * 0.23], handT * 0.72, S * 0.008, HAND), dirH, palmN);
      const forward = scale(norm(cross(palmN, dirH)), side);
      const off = (o, a, b, c) => add(add(add(o, scale(dirH, a)), scale(palmN, b)), scale(forward, c));
      const thumb = off(wrist, handL * 0.12, handT * 0.6, handW * 0.75);
      g.cone(thumb, off(thumb, handL * 0.38, handT * 0.9, handW * 0.25), handT * 0.95, handT * 0.62, S * 0.006, HAND);
    }

    // Legs.
    const legG = (1 + 0.10 * v.thigh_girth) * fatG * (1 + 0.15 * (muscle - 0.35));
    const calfG = (1 + 0.10 * v.calf_girth) * pow(fatG, 0.7) * (1 + 0.2 * (muscle - 0.35));
    const kneeZ = crotch * 0.605, ankleZ = S * 0.045;
    const footScale = 1 + 0.05 * v.foot_size, footL = S * 0.152 * footScale, footW = S * mf(0.0285, 0.026) * footScale;
    for (const side of [1, -1]) {
      const hipJ = [0, side * hip * 0.50, crotch + 0.045 * S], knee = [0.006 * S, side * hip * 0.42, kneeZ], ankle = [-0.004 * S, side * hip * 0.40, ankleZ];
      const rHip = S * mf(0.050, 0.054) * legG, rKnee = S * mf(0.0300, 0.0290) * sqrt(legG), rCalf = S * mf(0.031, 0.030) * calfG;
      g.cone(hipJ, knee, rHip, rKnee, S * 0.03, LEG);
      orient(g.ellipsoid(add(lerp3(hipJ, knee, 0.52), [rHip * 0.25, 0, 0]), scale([rHip * 0.72, rHip * 0.78, (hipJ[2] - knee[2]) * 0.36], 0.9 + 0.25 * muscle), S * 0.02, LEG), sub(hipJ, knee), [1, 0, 0]);
      g.ellipsoid(add(knee, [rKnee * 0.45, 0, 0.004 * S]), [rKnee * 0.45, rKnee * 0.6, rKnee * 0.6], S * 0.012, LEG);
      g.cone(knee, ankle, rKnee * 0.98, S * mf(0.0165, 0.0150), S * 0.015, LEG);
      orient(g.ellipsoid(add(lerp3(knee, ankle, 0.30), [-rCalf * 0.35, 0, 0]), [rCalf * 0.78, rCalf * 0.86, (knee[2] - ankle[2]) * 0.27], S * 0.015, LEG), sub(knee, ankle), [1, 0, 0]);
      clip(g.ellipsoid([ankle[0] + footL * 0.27, side * (hip * 0.40 + 0.004 * S), S * 0.006], [footL * 0.52, footW, S * 0.020], S * 0.012, FOOT), [0, 0, -1], [0, 0, 0]);
      clip(g.ellipsoid([ankle[0] - footL * 0.12, side * hip * 0.40, S * 0.024], [S * 0.026, footW * 0.82, S * 0.024], S * 0.012, FOOT), [0, 0, -1], [0, 0, 0]);
      g.ellipsoid([ankle[0] + 0.012 * S, side * hip * 0.40, ankleZ * 0.85], [S * 0.030, S * 0.020, S * 0.030], S * 0.014, FOOT);
    }
  }

  function addHead(g, f, v, st) {
    // Head-local units: a 23 cm head, x forward from the ear line, z up from mid-head.
    const { hs: s, fem } = f, masc = 1 - fem, H = f.head;
    const R = (x, y, z, k = 1) => [x * s * k, y * s * f.hw * k, z * s * k];
    const jaw = 1 + 0.10 * v.jaw_width - 0.04 * masc - 0.05 * fem, chinL = v.chin_length, chinP = v.chin_projection;
    g.ellipsoid(H(-1, 0, 2.3), R(9.6, 7.4, 9.2), 0, HEAD);
    g.ellipsoid(H(3.4, 0, -3.2), R(5.4, 4.9, 5.6), 2.4 * s, HEAD);
    // The jaw is an arch: from under each ear it runs forward before it turns in to the chin.
    const angle = [-1.4, (4.05 - 0.12 * fem) * jaw, -6.6, 1.35 + 0.05 * masc];
    const chinEnd = [6 - 0.3 * fem + 0.6 * chinP, (1.15 - 0.15 * fem) * jaw, -9.55 + 0.15 * fem - 0.8 * chinL, 1.2 - 0.15 * fem];
    const bend = [lerp(angle[0], chinEnd[0], 0.8), chinEnd[1] + 1.0, lerp(angle[2], chinEnd[2], 0.62), chinEnd[3] * 0.9];
    for (const side of [1, -1]) {
      g.cone(H(angle[0], side * angle[1], angle[2]), H(bend[0], side * bend[1], bend[2]), angle[3] * s, bend[3] * s, 2.2 * s, HEAD);
      g.cone(H(bend[0], side * bend[1], bend[2]), H(chinEnd[0], side * chinEnd[1], chinEnd[2]), bend[3] * s, chinEnd[3] * s, 2.2 * s, HEAD);
    }
    // A feminine chin is smaller and stays behind the lips; a pad keeps the fold under the lower lip shallow.
    g.ellipsoid(H(6.25 - 0.3 * fem + 0.8 * chinP, 0, -9.45 + 0.15 * fem - 0.8 * chinL), R(1.8 - 0.1 * fem, 1.8 * jaw - 0.2 * fem, 1.65 - 0.1 * fem), 1.6 * s, HEAD);
    g.ellipsoid(H(6.2 - 0.3 * fem, 0, -8.4), R(1.4, 1.9, 1.2), 1.6 * s, HEAD);
    const cheek = 1 + 0.30 * v.cheek_fullness + 0.08 * masc, bones = 1 + 0.40 * v.cheekbones;
    for (const side of [1, -1]) {
      g.ellipsoid(H(4, side * 3.5, -3.6), R(1.8, 1.7, 2.1, cheek), 2.4 * s, HEAD);
      g.ellipsoid(H(1.4, side * (4.2 - 0.8 * fem), -3.4), R(3.4, 2, 3.4, cheek), 2.4 * s, HEAD); // the side of the face, so it does not look hollow
      g.ellipsoid(H(4.1, side * 4.9, -1.4), R(1.3, 1.6, 1, bones), 2.2 * s, HEAD);
    }
    const ridge = 1 + 0.30 * v.brow_ridge;
    g.ellipsoid(H(8.6 - 2 * ridge, 0, 2.7), R(2 * ridge, 5, 1.25), 2.4 * s, HEAD);

    const nose = 1 + 0.15 * v.nose_size - 0.05 * masc, noseW = 1 + 0.15 * v.nose_width, proj = 0.6 * v.nose_projection, tip = 0.5 * v.nose_tip;
    g.cone(H(7.6, 0, 1), H(9.9 + proj, 0, -3.5 + tip), 0.6 * s * nose, 0.76 * s * nose, 0.9 * s, HEAD);
    g.ellipsoid(H(9.7 + proj, 0, -3.8 + tip), R(0.95, 1.1 * noseW, 0.9, nose), 0.6 * s, HEAD);
    for (const side of [1, -1]) g.ellipsoid(H(8.5, side * 1.2 * noseW * nose, -4.2), R(0.85, 0.62 * noseW, 0.58, nose), 0.6 * s, HEAD);

    g.cone(f.neck[0], f.neck[1], f.neck[2], f.neck[3], 0.9 * s, NECK);

    const lips = 1 + 0.25 * v.lip_fullness + 0.06 + 0.04 * fem, mouth = 1 + 0.12 * v.mouth_width;
    g.ellipsoid(H(7.65, 0, -6.2), R(0.5 * lips, 1.45 * mouth, 0.40 * lips), 0.8 * s, HEAD, LIPS);
    g.ellipsoid(H(7.55, 0, -7), R(0.56 * lips, 1.35 * mouth, 0.48 * lips), 0.8 * s, HEAD, LIPS);
    for (const side of [1, -1]) { // the sides turn back more than the face does, so the corners of the mouth sink into the cheeks
      const turn = [cos(38 * DEG), side * sin(38 * DEG), 0];
      orient(g.ellipsoid(H(7.15, side * 1.4 * mouth, -6.3), R(0.42 * lips, 1.4 * mouth, 0.30 * lips), 0.6 * s, HEAD, LIPS), [0, 0, 1], turn);
      orient(g.ellipsoid(H(7.05, side * 1.3 * mouth, -6.95), R(0.48 * lips, 1.3 * mouth, 0.34 * lips), 0.6 * s, HEAD, LIPS), [0, 0, 1], turn);
    }

    // Ears: human ears, or long elf ears made of three flat ellipsoids along the tip direction.
    // Short hair of a chosen type lies on the head up to a real hairline (at the temples, around the ears and at the
    // nape), and the ears come out through it. The plain body keeps the simpler cap of the C++ core.
    const hair = v.hair_length, vol = v.hair_volume, covered = ["cap", "hood", "straw"].includes(st.hat), tucked = st.hat === "hood", bald = st.hair === "none";
    const capT = min(0.12 + 0.9 * clamp(hair / 0.3, 0, 1) * (1 + 0.4 * vol), covered ? 0.4 : 9), fitted = !!st.hair && !bald && hair <= 0.35, sideT = min(capT, 0.5);
    if (fitted) {
      const zone = orient(g.ellipsoid(H(-3.4, 0, 4.2), R(11.6, 11, 8.6), 0.35 * s, HEAD, HAIR), [-0.26, 0, 1], [1, 0, 0]);
      zone.op = GROW; zone.thickness = sideT * s;
      clip(zone, [0.88, 0, -0.475], H(7.8, 0, 6), 0.4 * s);
    }
    const earSize = 1 + 0.10 * v.ear_size;
    for (const side of [1, -1]) {
      if (!f.elf) {
        const out = (10 + 12 * v.ear_protrusion) * DEG;
        orient(g.ellipsoid(H(-1.3, side * (7.1 + 0.5 * v.ear_protrusion + (fitted ? 0.7 * sideT : 0)), -1), R(1.7, 0.75, 3.1, earSize), 0.5 * s, HEAD),
          [-sin(15 * DEG), 0, cos(15 * DEG)], [cos(out), -side * sin(out), 0]);
        continue;
      }
      const theta = (42 - 24 * v.ear_tip_angle) * DEG, long = (7 + 8 * v.ear_length) * earSize;
      const base = H(-1.2, side * 7.2, -1.6), dir = norm([-sin(theta), side * (0.16 + 0.10 * v.ear_protrusion), cos(theta)]);
      for (const [along, thick, wide, deep] of [[0.16, 0.36, 0.70, 2.3], [0.50, 0.26, 0.55, 1.6], [0.82, 0.17, 0.40, 0.75]]) {
        orient(g.ellipsoid(add(base, scale(dir, along * long * s)), [deep * s, wide * s, thick * long * s], 0.8 * s, HEAD), dir, [cos(theta), 0, sin(theta)]);
      }
      g.ellipsoid(H(-1.2, side * 7.15, -3.9), R(0.9, 0.6, 1.1, earSize), 0.6 * s, HEAD);
    }

    // The eye opening: an almond cut through the skin in front of each eyeball.
    f.eyes.forEach((eye, i) => {
      const side = i ? -1 : 1, r = f.eyeR;
      const almond = g.ellipsoid(add(eye, [r * 0.95, 0, 0]), [r * 0.80, r * 1.22, r * (0.49 - 0.04 * fem + 0.09 * v.eye_opening)], 0.35 * s, HEAD);
      orient(almond, [0, -side * sin(7 * DEG), cos(7 * DEG)], [1, 0, 0]);
      almond.op = SUBTRACT;
    });

    // A hat that covers the crown flattens the hair under it; a hood hides all that hangs down.
    const framing = smoothstep(0.35, 0.65, hair);
    const hairline = fitted ? [0.88, 0, -0.475] : [lerp(0.64, 0.95, framing), 0, lerp(-0.77, -0.31, framing)];
    if (!bald && !fitted) clip(g.ellipsoid(H(-1, 0, 2.4), R(9.6 + capT, 7.4 + capT, 9.2 + capT), 0.3 * s, HEAD, HAIR), hairline, H(7.2, 0, 7.4), 0.5 * s);
    if (hair > 0.3 && !tucked && !bald) {
      const t = (hair - 0.3) / 0.7;
      g.ellipsoid(H(-6.9, 0, 1 - 13 * t), R(3.4 + 0.6 * vol, 6.6 * (1 + 0.12 * vol), 6 + 15 * t), 2 * s, HEAD, HAIR);
    }
    if (hair > 0.45 && !tucked && !bald) {
      const t = (hair - 0.45) / 0.55;
      for (const side of [1, -1]) {
        orient(g.ellipsoid(H(-3.4, side * (6.9 + 0.3 * vol), -1 - 7 * t), R(2.6, 1.1 + 0.3 * vol, 4.5 + 8 * t), 1.6 * s, HEAD, HAIR), [0.25, 0, 1], [1, 0, 0]);
      }
    }
    // Hair types add their own shapes to the cap above.
    const lock = (x, y, z, rx, ry, rz, blend = 0.5) => g.ellipsoid(H(x, y, z), R(rx, ry, rz), blend * s, HEAD, HAIR);
    const plait = (from, to) => { // a row of knots that overlap and get smaller
      for (let i = 0; i < 15; i++) {
        const t = i / 14, w = 1 - 0.4 * t;
        lock(lerp(from[0], to[0], t), lerp(from[1], to[1], t) + (i % 2 ? 0.35 : -0.35), lerp(from[2], to[2], t), from[3] * w, from[3] * w * 1.1, from[3] * w * 1.1, 0.5);
      }
    };
    if (!tucked) {
      // Hair that hangs loose frames the face: a lock in front of each ear covers the corner of the jaw.
      if (st.hair === "long" || st.hair === "bob") for (const side of [1, -1]) {
        const half = st.hair === "long" ? 5.9 : 5;
        orient(lock(1.7, side * 5.6, 0.6 - half, 2.5, 1, half, 0.9), [0.04, -side * 0.03, 1], [1, 0, 0]);
      }
      if (st.hair === "tail") {
        lock(-10, 0, 3.4, 1.7, 1.9, 1.7, 0.6);
        g.cone(H(-10.4, 0, 3), H(-12.6, 0, -4), 1.9 * s, 1.5 * s, 0.5 * s, HEAD, HAIR);
        g.cone(H(-12.6, 0, -4), H(-11.6, 0, -15), 1.5 * s, 0.7 * s, 0.5 * s, HEAD, HAIR);
      }
      if (st.hair === "knot") covered ? lock(-9.4, 0, -3, 2.6, 3, 2.6, 0.6) : lock(-2.5, 0, 12.6, 3.1, 3.1, 2.5, 0.9);
      // Braids hang clear of the back and of the chest, so they lie over the clothes instead of sinking into them.
      if (st.hair === "braid") plait([-10, 0, -1, 1.9], [-15, 0, -24]);
      if (st.hair === "braids") for (const side of [1, -1]) plait([-2, side * 7.6, -5, 1.6], [11.2, side * 6.5, -24]);
      if (st.hair === "curls" && !covered) clip(lock(-1.6, 0, 3.2, 11.4, 9.6, 10.6), hairline, H(7.6, 0, 7.6), 0.8 * s);
      // Modern cuts: the sides stay close to the skin and the top has the volume.
      const top = (p, rounding = 0.5) => clip(p, hairline, H(8.1, 0, 6.1), rounding * s);
      if (st.hair === "fade" && !covered) top(lock(-0.6, 0, 6.6, 8.7, 6.1, 6.6, 0.5));
      if (st.hair === "quiff" && !covered) { // rises over the forehead and falls away to the back
        top(lock(-2.4, 0, 6.4, 8.2, 6.2, 6.4, 0.8));
        orient(lock(3.2, 0, 10.6, 5.4, 5.3, 2.5, 3), [-0.3, 0, 1], [1, 0, 0.3]);
      }
      if (st.hair === "undercut") { // one side shaved, the rest combed over to the other
        if (!covered) top(orient(lock(-0.6, -1.6, 6.4, 9.3, 7.3, 6.3, 0.5), [0, -0.2, 1], [1, 0, 0]), 0.8);
        orient(lock(0.4, -7.2, 0.6, 3.6, 1.3, 7.2, 1.2), [0.1, 0.06, 1], [1, 0, 0]);
      }
      if (st.hair === "hawk" && !covered) top(lock(-1.2, 0, 3.4, 11.4, 2.3, 11.4, 0.9), 0.9);
      if (st.hair === "fringe" && !covered) { // cut in a straight line above the eyebrows
        clip(lock(-1, 0, 2.7, 10.5, 8.1, 9.8, 0.4), [0, 0, -1], H(0, 0, 4), 0.35 * s);
        for (const side of [1, -1]) orient(lock(1, side * 6.5, -3.8, 3.2, 1.4, 5.6, 1.2), [0.04, -side * 0.03, 1], [1, 0, 0]);
      }
      if (st.hair === "buns") for (const side of [1, -1]) covered ? lock(-6.5, side * 5.6, -4, 2.4, 2.4, 2.4, 0.6) : lock(-2.4, side * 6.1, 11, 3, 3, 2.8, 0.7);
      if (st.hair === "short" && !covered) { // fuller on top, with uneven locks that fall on the forehead
        top(lock(0.8, 0, 6.8, 8.6, 6.9, 6, 1.6));
        for (const [y, z, tilt, long] of [[-4.4, 6.5, -0.5, 1.9], [-2.3, 6.9, -0.35, 2.3], [0.1, 7, -0.25, 2.1], [2.3, 7.1, 0.3, 2.4], [4.3, 6.5, 0.5, 1.9]]) {
          orient(lock(7.3 - 0.1 * y * y, y, z, 1.1, 1.35, long, 0.55), [-0.45, tilt, 1], [1, 0, 0.45]);
        }
      }
    }
    const beard = f.elf ? 0 : v.beard;
    if (beard > 0.05) {
      const zone = g.ellipsoid(H(2.6, 0, -8.6), R(8.2, 7.4, 6), 0.35 * s, HEAD, HAIR);
      zone.op = GROW; zone.thickness = (0.10 + 0.9 * beard) * s;
      clip(zone, [0.494, 0, 0.869], H(0, 0, -3), 0.35 * s);
      if (beard > 0.25) {
        const lip = g.ellipsoid(H(8.2, 0, -5.3), R(1.6, 2.5 * mouth, 0.55), 0.3 * s, HEAD, HAIR);
        lip.op = GROW; lip.thickness = (0.08 + 0.35 * beard) * s;
      }
    }
  }

  // Skin points become eyebrows or underwear by where they are. The body always wears underwear.
  function classify(f, x, y, z) {
    const surface = hitSurface, region = hitRegion;
    if (surface !== SKIN) return surface;
    if (region === HEAD) {
      const lx = (x - f.origin[0]) / f.hs, ly = abs(y / (f.hs * f.hw)), lz = (z - f.origin[2]) / f.hs;
      if (lx < 4.5 || ly < 0.9 || ly > 5.1) return SKIN;
      const t = (ly - 0.9) / 4.2;
      const half = (0.40 - 0.20 * t) * (1 + 0.45 * f.brow) * (0.85 + 0.15 * (1 - f.fem));
      return !f.pixelBrows && abs(lz - (2.6 + 0.6 * t - 0.55 * t * t)) < half ? HAIR : SKIN;
    }
    if (region === PELVIS || region === BELLY || region === LEG) {
      const line = f.crotch - 0.025 * f.S + 0.075 * f.S * smoothstep(0.15, 1, abs(y) / f.hipHalf);
      if (z <= f.crotch + 0.088 * f.S && z >= line) return CLOTH;
    }
    if (f.top && (region === CHEST || region === BELLY) && z >= f.bustZ - 0.050 * f.S && z <= f.bustZ + 0.042 * f.S) return CLOTH;
    return SKIN;
  }

  // ---- mesher (surface nets on blocks of 8 cells; only blocks near the surface do any work)
  const N = 8, C = N + 1;
  const EDGES = [[0, 1], [2, 3], [4, 5], [6, 7], [0, 2], [1, 3], [4, 6], [5, 7], [0, 4], [1, 5], [2, 6], [3, 7]];

  // Blocks whose shapes did not change are reused: a new hair type then costs only the head. The cache
  // keeps the last few versions of each place, so going back to an earlier choice costs almost nothing.
  const cache = new Map(), KEPT = 24000;
  function cachedBlock(prims, f, ox, oy, oz, cell) {
    const near = nearby(prims, ox, oy, oz, cell);
    if (!near.length) return null;
    const key = [cell, ox.toFixed(3), oy.toFixed(3), oz.toFixed(3), f.key, near.some((p) => p.region === HEAD) ? f.brow : "", ...near.map((p) => p.key)].join("|");
    let block = cache.get(key);
    if (block !== undefined) cache.delete(key); // put back below as the newest
    else block = buildBlock(near, f, ox, oy, oz, cell);
    cache.set(key, block);
    if (cache.size > KEPT) cache.delete(cache.keys().next().value);
    return block;
  }
  function nearby(prims, ox, oy, oz, cell) {
    const half = 0.5 * N * cell, cx = ox + half, cy = oy + half, cz = oz + half;
    const slack = 2 * cell + 0.5;
    const gap = new Float64Array(prims.length); // between the block and the box around each shape
    for (let i = 0; i < prims.length; i++) {
      const p = prims[i], x = max(abs(cx - p.bx) - p.ex - half, 0), y = max(abs(cy - p.by) - p.ey - half, 0), z = max(abs(cz - p.bz) - p.ez - half, 0);
      gap[i] = sqrt(x * x + y * y + z * z);
    }
    let near = [], reach = 0;
    for (let pass = 0; pass < 8; pass++) {
      near = prims.filter((p, i) => gap[i] < 1.25 * p.blend + reach + slack);
      let widest = 0;
      for (const p of near) widest = max(widest, p.blend);
      if (widest <= reach) break;
      reach = widest;
    }
    return near;
  }

  function buildBlock(near, f, ox, oy, oz, cell) {
    const half = 0.5 * N * cell;
    if (abs(evaluate(near, ox + half, oy + half, oz + half)) > 1.75 * half * 1.7320508 + cell) return null;
    const out = { pos: [], nrm: [], cls: [], ao: [] };

    // The corners, by eighths of the block: only the eighths near the surface are measured point by point.
    const d = new Float32Array(C * C * C).fill(NaN), H = N / 2, quarter = half / 2, far = 1.75 * quarter * 1.7320508 + cell;
    const middles = Array.from({ length: 8 }, (_, e) => evaluate(near, ox + (e & 1) * half + quarter, oy + ((e >> 1) & 1) * half + quarter, oz + (e >> 2) * half + quarter));
    let inside = false, outside = false;
    for (const close of [true, false]) middles.forEach((middle, e) => {
      if (abs(middle) <= far !== close) return;
      const i0 = (e & 1) * H, j0 = ((e >> 1) & 1) * H, k0 = (e >> 2) * H;
      for (let k = k0; k <= k0 + H; k++) for (let j = j0; j <= j0 + H; j++) {
        let value = middle, clear = close ? 0 : 99; // how many more points of the row are as far from the surface as this one
        for (let i = i0; i <= i0 + H; i++, clear--) {
          const at = (k * C + j) * C + i;
          if (d[at] === d[at] && (!close || clear > 0)) continue;
          if (clear <= 0) { value = evaluate(near, ox + i * cell, oy + j * cell, oz + k * cell); clear = (abs(value) / cell - 1) / 1.75; }
          d[at] = value;
          if (value < 0) inside = true; else outside = true;
        }
      }
    });
    if (!inside || !outside) return null;

    const vertex = new Int16Array(N * N * N).fill(-1);
    const eps = max(0.02, cell * 0.1), corner = new Float64Array(8);
    let gx = 0, gy = 0, gz = 0;
    const gradient = (x, y, z) => {
      const a = evaluate(near, x + eps, y - eps, z - eps), b = evaluate(near, x - eps, y - eps, z + eps);
      const c = evaluate(near, x - eps, y + eps, z - eps), e = evaluate(near, x + eps, y + eps, z + eps), q = 1 / (4 * eps);
      gx = (a - b - c + e) * q; gy = (-a - b + c + e) * q; gz = (-a + b - c + e) * q;
      return (a + b + c + e) * 0.25;
    };
    for (let k = 0; k < N; k++) for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) {
      let mask = 0;
      for (let c = 0; c < 8; c++) {
        corner[c] = d[((k + (c >> 2)) * C + j + ((c >> 1) & 1)) * C + i + (c & 1)];
        if (corner[c] < 0) mask |= 1 << c;
      }
      if (mask === 0 || mask === 255) continue;
      let sx = 0, sy = 0, sz = 0, n = 0;
      for (const [a, b] of EDGES) {
        const da = corner[a], db = corner[b];
        if (da < 0 === db < 0) continue;
        const t = da / (da - db);
        sx += lerp(a & 1, b & 1, t); sy += lerp((a >> 1) & 1, (b >> 1) & 1, t); sz += lerp(a >> 2, b >> 2, t); n++;
      }
      let x = ox + (i + sx / n) * cell, y = oy + (j + sy / n) * cell, z = oz + (k + sz / n) * cell;
      const e = gradient(x, y, z), g2 = gx * gx + gy * gy + gz * gz;
      if (g2 > 1e-8) {
        let step = e / g2;
        const l = abs(step) * sqrt(g2);
        if (l > cell) step *= cell / l;
        x -= gx * step; y -= gy * step; z -= gz * step;
        gradient(x, y, z);
      }
      const l = sqrt(gx * gx + gy * gy + gz * gz) || 1;
      vertex[(k * N + j) * N + i] = out.cls.length;
      out.pos.push(x, y, z);
      out.nrm.push(gx / l, gy / l, gz / l);
      evaluate(near, x, y, z);
      out.cls.push(classify(f, x, y, z));
      // Ambient light: how much of the space just outside this point is filled by the shapes.
      let filled = 0;
      for (const [h, weight] of [[1, 0.45], [2.5, 0.33], [6, 0.22]]) {
        filled += weight * (1 - clamp(evaluate(near, x + (gx / l) * h, y + (gy / l) * h, z + (gz / l) * h) / (h * min(l, 1)), 0, 1));
      }
      out.ao.push(1 - filled);
    }
    const quads = []; // the grid edges that cross the surface: each makes four points into two triangles
    for (let k = 0; k < N; k++) for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) {
      const at = (k * C + j) * C + i, from = d[at] < 0;
      for (let axis = 0; axis < 3; axis++) if (from !== d[at + (axis === 0 ? 1 : axis === 1 ? C : C * C)] < 0) quads.push((((k * N + j) * N + i) * 3 + axis) * 2 + +from);
    }
    return { quads: Uint16Array.from(quads), vertex, pos: new Float32Array(out.pos), nrm: new Float32Array(out.nrm), cls: new Uint8Array(out.cls), ao: new Float32Array(out.ao) };
  }

  // What surface a point between two others has, remembered from one build to the next while the shapes near it stay the same.
  const places = new Map();
  function placeAt(prims, f, x, y, z) {
    const size = N, i = floor(x / size), j = floor(y / size), k = floor(z / size), at = ((i + 512) * 1024 + j + 512) * 1024 + k + 512;
    let place = places.get(at);
    if (place?.prims === prims) return place;
    const near = nearby(prims, i * size, j * size, k * size, 1), key = f.key + f.brow + near.map((p) => p.key).join("|");
    if (place?.key === key) { place.near = near; place.prims = prims; } else places.set(at, (place = { key, near, prims, known: new Map() }));
    return place;
  }

  // Triangles whose corners disagree on the surface are split twice, so borders look smooth.
  function refine(prims, f, out, tris) {
    const { pos, nrm, cls, ao } = out;
    const classAt = (x, y, z) => {
      const { near, known } = placeAt(prims, f, x, y, z), spot = x + "," + y + "," + z;
      let kind = known.get(spot);
      if (kind === undefined) { evaluate(near, x, y, z); known.set(spot, (kind = classify(f, x, y, z))); }
      return kind;
    };
    const whole = [], mixed = []; // most triangles lie on one surface and need no work
    for (let t = 0; t < tris.length; t += 3) (cls[tris[t]] === cls[tris[t + 1]] && cls[tris[t + 1]] === cls[tris[t + 2]] ? whole : mixed).push(tris[t], tris[t + 1], tris[t + 2]);
    tris = mixed;
    for (let level = 0; level < 2; level++) {
      const middles = new Map(), next = [];
      const split = (a, b) => {
        if (cls[a] === cls[b]) return -1;
        const key = min(a, b) * 67108864 + max(a, b);
        let m = middles.get(key);
        if (m !== undefined) return m;
        m = out.size++;
        const x = (pos[a * 3] + pos[b * 3]) * 0.5, y = (pos[a * 3 + 1] + pos[b * 3 + 1]) * 0.5, z = (pos[a * 3 + 2] + pos[b * 3 + 2]) * 0.5;
        const n = norm([nrm[a * 3] + nrm[b * 3], nrm[a * 3 + 1] + nrm[b * 3 + 1], nrm[a * 3 + 2] + nrm[b * 3 + 2]]);
        for (let c = 0; c < 3; c++) nrm[m * 3 + c] = n[c];
        pos[m * 3] = x; pos[m * 3 + 1] = y; pos[m * 3 + 2] = z;
        cls[m] = classAt(x, y, z);
        ao[m] = (ao[a] + ao[b]) * 0.5;
        middles.set(key, m);
        return m;
      };
      for (let t = 0; t < tris.length; t += 3) {
        if (cls[tris[t]] === cls[tris[t + 1]] && cls[tris[t + 1]] === cls[tris[t + 2]]) { next.push(tris[t], tris[t + 1], tris[t + 2]); continue; }
        const v = [tris[t], tris[t + 1], tris[t + 2]];
        const m = [split(v[0], v[1]), split(v[1], v[2]), split(v[2], v[0])];
        const count = m.filter((e) => e >= 0).length;
        const r = count === 1 ? m.findIndex((e) => e >= 0) : count === 2 ? (m.findIndex((e) => e < 0) + 1) % 3 : 0;
        const a = v[r], b = v[(r + 1) % 3], c = v[(r + 2) % 3], ab = m[r], bc = m[(r + 1) % 3], ca = m[(r + 2) % 3];
        if (count === 1) next.push(a, ab, c, ab, b, c);
        else if (count === 2) next.push(ab, b, bc, a, ab, bc, a, bc, c);
        else next.push(a, ab, ca, ab, b, bc, ca, bc, c, ab, bc, ca);
      }
      tris = next;
    }
    for (const v of whole) tris.push(v);
    const kinds = new Uint8Array(tris.length / 3);
    for (let t = 0; t < kinds.length; t++) {
      const a = tris[t * 3], b = tris[t * 3 + 1], c = tris[t * 3 + 2];
      if (cls[a] === cls[b] || cls[a] === cls[c]) kinds[t] = cls[a];
      else if (cls[b] === cls[c]) kinds[t] = cls[b];
      else kinds[t] = classAt(...[0, 1, 2].map((k) => (pos[a * 3 + k] + pos[b * 3 + k] + pos[c * 3 + k]) / 3));
    }
    return { tris, kinds };
  }

  function addEye(parts, center, radius) {
    const RINGS = 18, SEGMENTS = 28, irisCos = cos(31 * DEG), pupilCos = cos(13 * DEG);
    const point = (ring, seg) => {
      const a = (Math.PI * ring) / RINGS, b = (2 * Math.PI * seg) / SEGMENTS;
      return [cos(a), sin(a) * cos(b), sin(a) * sin(b)];
    };
    for (let ring = 0; ring < RINGS; ring++) for (let seg = 0; seg < SEGMENTS; seg++) {
      const n = [point(ring, seg), point(ring + 1, seg), point(ring + 1, seg + 1), point(ring, seg + 1)];
      const mid = norm(add(add(n[0], n[1]), add(n[2], n[3])));
      const part = parts[mid[0] > pupilCos ? PUPIL : mid[0] > irisCos ? IRIS : SCLERA];
      const first = part.pos.length / 3;
      for (const q of n) { part.pos.push(...add(center, scale(q, radius))); part.nrm.push(...q); }
      part.idx.push(first, first + 1, first + 2, first, first + 2, first + 3);
    }
  }

  // ---- outfits, hats and eyelashes (web only for now)
  // Clothes are layers grown over the body between two heights, limited to some body regions. A
  // skirt first fills the gap between the legs; a gown is a solid of its own.
  function addOutfit(g, f, id) {
    if (id === "none") return;
    const { S, crotch } = f, at = (t) => crotch + f.torso * t;
    // "top" is above the shoulders: a layer that leaves out the neck region ends in a neckline of its own.
    const hips = crotch + 0.088 * S, ankle = 0.045 * S, waist = at(0.47), neck = at(0.955), top = at(1.09), thigh = crotch - 0.10 * S;
    const TORSO = bits(CHEST, BELLY, PELVIS), LEGS = bits(BELLY, PELVIS, LEG, GARMENT);
    const layer = (surface, thickness, lo, hi, mask, wide = 90) =>
      Object.assign(g.box([0, 0, (lo + hi) / 2], [45, wide, (hi - lo) / 2], 0, 0.5, 0), { op: GROW, surface, thickness, mask, flat: true });
    const between = (hem) => { g.box([0, 0, (hem + crotch) / 2 + 0.02 * S], [0.04 * S, f.hipHalf * 0.5, (crotch - hem) / 2 + 0.03 * S], 0.02 * S, 0.02 * S, GARMENT).surface = OUTFIT; };
    const belt = (z, surface) => layer(surface, 0.45, z - 0.011 * S, z + 0.011 * S, TORSO | bits(GARMENT));
    const shoes = (surface = SHOE, top = ankle * 0.9, thickness = 0.5) => layer(surface, thickness, -9, top, bits(FOOT, LEG));
    if (id === "hide") { // a wrap skirt with a fur hem, and a band across the chest on feminine bodies
      between(thigh);
      layer(OUTFIT, 1.1, thigh, hips + 0.012 * S, LEGS);
      layer(TRIM, 0.7, thigh, thigh + 0.022 * S, LEGS);
      if (f.top) layer(OUTFIT, 1, f.bustZ - 0.055 * S, f.bustZ + 0.05 * S, bits(CHEST, BELLY));
      belt(hips, SHOE);
    }
    if (id === "fur") { // a tunic to the thighs that goes over one shoulder, a belt and boots
      between(thigh);
      const high = at(1.06), low = at(0.8), slope = Math.atan2(high - low, 2 * f.shoulder);
      clip(layer(OUTFIT, 1.6, thigh, top, TORSO | bits(LEG, GARMENT)), [0, -sin(slope), cos(slope)], [0, f.shoulder, high], 0.5);
      belt(waist, TRIM);
      shoes(TRIM, 0.17 * S, 0.9);
    }
    if (id === "linen") { // trousers, a long-sleeved tunic to the thighs over them, a belt and shoes
      layer(TRIM, 0.7, ankle + 0.01 * S, hips, LEGS);
      between(thigh);
      layer(OUTFIT, 0.9, thigh, top, TORSO | bits(ARM, LEG, GARMENT));
      belt(waist, SHOE);
      shoes();
    }
    if (id === "robe") { // long sleeves and a skirt to the floor, held by a sash
      clip(g.cone([-1, 0, hips], [-1, 0, 1], f.hipHalf * 0.82, f.hipHalf * 1.3, 0.03 * S, GARMENT, OUTFIT), [0, 0, -1], [0, 0, 1.2]);
      layer(OUTFIT, 1, 1.2, top, TORSO | bits(ARM, LEG, GARMENT));
      belt(waist, TRIM);
    }
    if (id === "modern") { // a short-sleeved shirt, trousers and shoes
      layer(TRIM, 0.7, ankle + 0.005 * S, hips + 0.01 * S, LEGS);
      layer(OUTFIT, 0.7, hips - 0.03 * S, top, TORSO | bits(ARM), f.shoulder + 0.04 * S);
      shoes();
    }
    if (id === "star") { // a suit from the collar to the ankles, with boots, gloves and a belt
      layer(OUTFIT, 0.8, ankle, neck + 0.035 * S, TORSO | bits(NECK, ARM, LEG));
      shoes(TRIM, 0.19 * S, 0.6);
      layer(TRIM, 0.4, 0.3 * S, 0.62 * S, bits(HAND));
      belt(waist, TRIM);
    }
  }

  function addHat(g, f, id) {
    const s = f.hs, H = f.head, R = (x, y, z) => [x * s, y * s * f.hw, z * s];
    if (id === "band" || id === "circlet") { // a band grown over the forehead and the hair, lower at the back
      const thin = id === "circlet", band = g.box(H(-1, 0, thin ? 4.6 : 5.3), R(13, 11, thin ? 0.42 : 0.95), 0, 0.2 * s, 0);
      orient(band, [thin ? -0.3 : -0.16, 0, 1], [1, 0, 0]);
      Object.assign(band, { op: GROW, surface: HAT, thickness: (thin ? 0.22 : 0.3) * s, mask: bits(HEAD) });
    }
    if (id === "cap") clip(g.ellipsoid(H(-1, 0, 2.5), R(10.5, 8.4, 10.1), 0.3 * s, HEAD, HAT), [0.3, 0, -0.95], H(0, 0, 3.4), 0.7 * s);
    if (id === "hood") { // open at the face, with a collar and a short cape that lies on the shoulders
      clip(g.ellipsoid(H(-1.8, 0, 1.4), R(11.4, 9.3, 11.4), 0.4 * s, HEAD, HAT), [1, 0, -0.2], H(3, 0, 0), 1.2 * s);
      g.cone(H(-2.5, 0, -7), [-1.5, 0, f.crotch + f.torso], 7.5 * s, 7.2 * s, 1.5 * s, GARMENT, HAT);
      const low = f.crotch + f.torso * 0.84, high = f.crotch + f.torso * 1.14;
      Object.assign(g.box([0, 0, (low + high) / 2], [45, f.shoulder + 0.05 * f.S, (high - low) / 2], 0, 0.5, 0),
        { op: GROW, surface: HAT, thickness: 1.5 * s, mask: bits(CHEST, BELLY, ARM, NECK, GARMENT), flat: true });
    }
    if (id === "straw") { // a dome and a wide brim
      clip(g.ellipsoid(H(-1, 0, 5.2), R(9.9, 8.5, 8.4), 0.3 * s, HEAD, HAT), [0, 0, -1], H(0, 0, 5.4), 0.4 * s);
      g.ellipsoid(H(-1, 0, 5.6), R(18, 17, 0.7), 1 * s, HEAD, HAT);
    }
  }

  // Eyelashes are thin strips rooted on the edge of each eye opening. The edge is found by probing
  // the shapes: going out from the middle of the eye, it is where skin first stands in front of it.
  function addLashes(part, prims, f, v, kind) {
    const [, count, long, curl, lower, wide] = LASHES[kind];
    if (!count) return;
    const r = f.eyeR, c7 = cos(7 * DEG), s7 = sin(7 * DEG), ry = 1.22 * r, rz = (0.49 - 0.04 * f.fem + 0.09 * v.eye_opening) * r;
    f.eyes.forEach((eye, i) => {
      const side = i ? -1 : 1, Y = [0, c7, side * s7], Z = [0, -side * s7, c7]; // the opening is tilted: its outer corner is higher
      const near = prims.filter((p) => p.flat || Math.hypot(eye[0] - p.bx, eye[1] - p.by, eye[2] - p.bz) - p.radius < 4 * r);
      const front = (y, z) => { // the first surface met when coming from in front of the face
        let x = eye[0] + 3 * r;
        for (let k = 0; k < 30 && x > eye[0]; k++) { const d = evaluate(near, x, y, z); if (d < 0.01) break; x -= max(d, 0.03); }
        return x;
      };
      const lash = (a, length, lift) => {
        const u = side * cos(a) * ry, w = sin(a) * rz, at = (t) => [eye[1] + t * (u * Y[1] + w * Z[1]), eye[2] + t * (u * Y[2] + w * Z[2])];
        const open = (t) => front(...at(t)) < eye[0] + 0.55 * r;
        let lo = 0.45, hi = 0;
        for (let t = 0.55; t < 1.75 && !hi; t += 0.1) open(t) ? (lo = t) : (hi = t);
        if (!hi) return;
        for (let k = 0; k < 5; k++) { const mid = (lo + hi) / 2; open(mid) ? (lo = mid) : (hi = mid); }
        const [y, z] = at(hi), root = [front(y, z) - 0.02, y, z];
        const out = norm(add([0.8, 0, 0], scale(norm([0, u * Y[1] + w * Z[1], u * Y[2] + w * Z[2]]), 0.6)));
        const along = norm([0, -side * sin(a) * ry * Y[1] + cos(a) * rz * Z[1], -side * sin(a) * ry * Y[2] + cos(a) * rz * Z[2]]);
        const half = 0.03 * r * wide, mid = add(add(root, scale(out, length * 0.55)), [0, 0, lift * length * 0.2]);
        const tip = add(add(root, scale(out, length)), [0, 0, lift * length * 0.6]), first = part.pos.length / 3;
        for (const q of [add(root, scale(along, half)), sub(root, scale(along, half)), add(mid, scale(along, half * 0.6)), sub(mid, scale(along, half * 0.6)), tip]) {
          part.pos.push(...q);
          part.nrm.push(...out);
        }
        for (const t of [0, 1, 3, 0, 3, 2, 2, 3, 4, 0, 3, 1, 0, 2, 3, 2, 4, 3]) part.idx.push(first + t); // both faces
      };
      for (let k = 0; k < count; k++) { // from the outer corner to the inner one
        const t = k / (count - 1);
        lash((14 + 140 * t) * DEG, long * r * (0.6 + 0.4 * sin(t * Math.PI)) * (kind === "winged" ? 1.9 - 1.2 * t : 1), curl);
      }
      for (let k = 0; k < lower; k++) lash(-(30 + (110 * k) / (lower - 1)) * DEG, long * r * 0.4, -0.5);
    });
  }

  // A character is { values, elf, style, pixelBrows }: pixelBrows leaves the eyebrows to the page's shader.
  function shapesOf({ values, elf, style, pixelBrows }) {
    const st = cleanStyle(style), f = makeFigure(values, elf), g = new Shapes();
    addTorso(g, f, values);
    addHead(g, f, values, st);
    addOutfit(g, f, st.outfit);
    addHat(g, f, st.hat);
    f.pixelBrows = !!pixelBrows;
    f.key = [f.S, f.crotch, f.hipHalf, f.bustZ, f.fem, f.hs, f.hw, f.pixelBrows].join();
    const prims = g.prims.map(finalize);
    for (const p of prims) p.key = Object.values(p).join();
    return { f, prims };
  }
  // Head height over body height, leg length over body height: the adult-only check of body.cpp.
  function proportions(values) {
    const f = makeFigure(values), head = f.headH / f.S, leg = f.crotch / f.S;
    return { adult: f.S >= 150 && head <= 0.145 && leg >= 0.44, head, leg };
  }

  // The grid around a body, and its blocks. Several workers can share a body: each one builds the
  // blocks of its own part, and assemble() joins them.
  // A styled body uses a grid that stays where it is when the shapes change, so its blocks can be reused.
  function gridOf(prims, cell, fixed) {
    const lo = [1e9, 1e9, 1e9], hi = [-1e9, -1e9, -1e9], pad = 2 * cell + 0.5;
    for (const p of prims) {
      if (p.op !== UNION) continue;
      const r = p.radius + p.blend;
      [p.bx, p.by, p.bz].forEach((c, i) => { lo[i] = min(lo[i], c - r); hi[i] = max(hi[i], c + r); });
    }
    for (let i = 0; i < 3; i++) { lo[i] -= pad; hi[i] += pad; }
    lo[2] = max(lo[2], -pad);
    if (fixed) for (let i = 0; i < 3; i++) lo[i] = floor(lo[i] / (N * cell)) * N * cell;
    const [bx, by, bz] = [0, 1, 2].map((i) => ceil(max(1, ceil((hi[i] - lo[i]) / cell)) / N));
    return { lo, bx, by, bz, count: bx * by * bz, first: fixed ? lo.map((c) => Math.round(c / (N * cell))) : [0, 0, 0] };
  }
  // Returns [[slot, block], ...] for the blocks of this part that hold a piece of the surface.
  function buildPart(who, cell, part = 0, parts = 1) {
    const { f, prims } = shapesOf(who), { lo, bx, by, count, first } = gridOf(prims, cell, !!who.style), size = N * cell, found = [];
    for (let slot = 0; slot < count; slot++) {
      const i = slot % bx, j = floor(slot / bx) % by, k = floor(slot / (bx * by));
      // A place always falls in the same part, so the worker that has its blocks is asked for them again.
      if ((((i + first[0]) + 3 * (j + first[1]) + 5 * (k + first[2])) % parts + parts) % parts !== part) continue;
      const block = cachedBlock(prims, f, lo[0] + i * size, lo[1] + j * size, lo[2] + k * size, cell);
      if (block) found.push([slot, block]);
    }
    return found;
  }

  // Returns { sections: [{surface, positions, normals, indices}], layout, missing }.
  const build = (who, cell) => assemble(who, cell, buildPart(who, cell));
  let lashesFor = "", lashesMade = null; // the last eyelashes, kept while nothing near the eyes changes
  function assemble(who, cell, found) {
    const { f, prims } = shapesOf(who), { bx, by, bz, count } = gridOf(prims, cell, !!who.style);
    const blocks = new Array(count).fill(null), base = new Int32Array(count);
    const room = found.reduce((n, [, block]) => n + block.cls.length, 0) * 3 + 1000; // refine() splits a triangle in four, twice, but only along borders
    const out = { pos: new Float32Array(room * 3), nrm: new Float32Array(room * 3), cls: new Uint8Array(room), ao: new Float32Array(room), size: 0 };
    for (const [slot, block] of found.sort((a, b) => a[0] - b[0])) {
      blocks[slot] = block;
      base[slot] = out.size;
      out.cls.set(block.cls, out.size);
      out.pos.set(block.pos, out.size * 3);
      out.nrm.set(block.nrm, out.size * 3);
      out.ao.set(block.ao, out.size);
      out.size += block.cls.length;
    }

    let tris = [], missing = 0;
    const vertexOf = (x, y, z) => {
      if (x < 0 || y < 0 || z < 0) return -1;
      if (x >> 3 >= bx || y >> 3 >= by || z >> 3 >= bz) return -1;
      const slot = ((z >> 3) * by + (y >> 3)) * bx + (x >> 3), block = blocks[slot];
      const v = block ? block.vertex[((z & 7) * N + (y & 7)) * N + (x & 7)] : -1;
      return v < 0 ? -1 : base[slot] + v;
    };
    const { pos } = out;
    const far2 = (a, b) => (pos[a * 3] - pos[b * 3]) ** 2 + (pos[a * 3 + 1] - pos[b * 3 + 1]) ** 2 + (pos[a * 3 + 2] - pos[b * 3 + 2]) ** 2;
    blocks.forEach((block, slot) => {
      if (!block) return;
      const X = (slot % bx) * N, Y = (floor(slot / bx) % by) * N, Z = floor(slot / (bx * by)) * N;
      for (const quad of block.quads) {
        const from = quad & 1, axis = (quad >> 1) % 3, at = floor(quad / 6), x = X + (at & 7), y = Y + ((at >> 3) & 7), z = Z + (at >> 6);
        const a = axis === 0 ? vertexOf(x, y - 1, z - 1) : axis === 1 ? vertexOf(x - 1, y, z - 1) : vertexOf(x - 1, y - 1, z);
        let b = axis === 0 ? vertexOf(x, y, z - 1) : axis === 1 ? vertexOf(x - 1, y, z) : vertexOf(x, y - 1, z);
        const c = vertexOf(x, y, z);
        let e = axis === 0 ? vertexOf(x, y - 1, z) : axis === 1 ? vertexOf(x, y, z - 1) : vertexOf(x - 1, y, z);
        if (a < 0 || b < 0 || c < 0 || e < 0) { missing++; continue; }
        if (!from) [b, e] = [e, b];
        if (far2(b, e) < far2(a, c)) tris.push(a, b, e, b, c, e); else tris.push(a, b, c, a, c, e);
      }
    });
    const refined = refine(prims, f, out, tris);
    tris = refined.tris;

    const parts = SURFACES.map(() => ({ pos: [], nrm: [], idx: [], own: [], ao: [], at: null }));
    refined.kinds.forEach((kind, t) => {
      const part = parts[kind], at = (part.at ??= new Int32Array(out.size).fill(-1));
      for (let c = 0; c < 3; c++) {
        const v = tris[t * 3 + c];
        let m = at[v];
        if (m < 0) {
          at[v] = m = part.own.length;
          part.pos.push(out.pos[v * 3], out.pos[v * 3 + 1], out.pos[v * 3 + 2]);
          part.nrm.push(out.nrm[v * 3], out.nrm[v * 3 + 1], out.nrm[v * 3 + 2]);
          part.own.push(out.cls[v]);
          part.ao.push(out.ao[v]);
        }
        part.idx.push(m);
      }
    });
    for (const eye of f.eyes) addEye(parts, eye, f.eyeR);
    const lashes = cleanStyle(who.style).lashes, round = placeAt(prims, f, ...f.eyes[0]).key + placeAt(prims, f, ...f.eyes[1]).key + who.values.eye_opening + lashes;
    if (lashesFor !== round) { lashesFor = round; lashesMade = { pos: [], nrm: [], idx: [] }; addLashes(lashesMade, prims, f, who.values, lashes); }
    for (const list of ["pos", "nrm", "idx"]) parts[LASH][list] = lashesMade[list].slice();
    // "classes" is each point's own surface: a triangle on a border has corners of two surfaces, and
    // the page blends their colors, which softens hairlines, lips and hems. "light" is the ambient light.
    const sections = [];
    parts.forEach((p, surface) => {
      if (!p.idx.length) return;
      while (p.own.length < p.pos.length / 3) { p.own.push(surface); p.ao.push(1); }
      sections.push({ surface, positions: new Float32Array(p.pos), normals: new Float32Array(p.nrm), indices: new Uint32Array(p.idx),
        classes: new Float32Array(p.own), light: new Float32Array(p.ao) });
    });
    const face = [f.hs, f.hw, (1 + 0.45 * f.brow) * (0.85 + 0.15 * (1 - f.fem)), 1 + 0.12 * who.values.mouth_width];
    return { sections, missing, layout: { height: f.S, headHeight: f.headH, head: f.origin, face, eyes: f.eyes.flat(), eyeRadius: f.eyeR } };
  }

  return { SURFACES, HAIRS, OUTFITS, HATS, LASHES, cleanStyle, materials, loadTable, defaults, clampValues, younger, writePreset, readPreset, colors,
    proportions, build, buildPart, assemble, shapesOf, evaluate };
})();
if (typeof module !== "undefined") module.exports = RadiciBody;
