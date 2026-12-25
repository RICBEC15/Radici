// The valley where the Immortal wakes: a real bend of the Vézère, in the Dordogne (land.js), with rocks, trees and
// things to pick up. No drawing here, so the game rules and the tests can use it without a screen.
// Metres; x east, y up, z south. The river level is y = 0.
const RadiciWorld = ((LAND) => {
  const { sin, cos, abs, min, max, floor, sqrt, hypot } = Math;
  const clamp = (v, a = 0, b = 1) => (v < a ? a : v > b ? b : v), lerp = (a, b, t) => a + (b - a) * t;
  const smooth = (a, b, v) => { const t = clamp((v - a) / (b - a)); return t * t * (3 - 2 * t); };
  const hash = (x, y, z = 0) => { let h = Math.imul(x, 374761393) ^ Math.imul(y, 668265263) ^ Math.imul(z, 1440662683); h = Math.imul(h ^ (h >>> 13), 1274126177); return ((h ^ (h >>> 16)) >>> 0) / 4294967296; };
  const random = (seed) => () => { seed = (seed + 0x6d2b79f5) | 0; let t = Math.imul(seed ^ (seed >>> 15), 1 | seed); t = (t + Math.imul(t ^ (t >>> 7), 61 | t)) ^ t; return ((t ^ (t >>> 14)) >>> 0) / 4294967296; };
  function noise(x, y, z = 0) {
    const i = floor(x), j = floor(y), k = floor(z);
    let u = x - i, v = y - j, w = z - k;
    u = u * u * (3 - 2 * u); v = v * v * (3 - 2 * v); w = w * w * (3 - 2 * w);
    const plane = (k) => lerp(lerp(hash(i, j, k), hash(i + 1, j, k), u), lerp(hash(i, j + 1, k), hash(i + 1, j + 1, k), u), v);
    return w ? lerp(plane(k), plane(k + 1), w) : plane(k);
  }
  const fbm = (x, y, z = 0, n = 4) => { let s = 0, a = 0.5; for (let i = 0; i < n; i++) { s += a * noise(x, y, z); x = x * 2.03 + 11.3; y = y * 2.03 + 5.7; z *= 2.03; a *= 0.5; } return s; };

  // ---- the ground
  const { half: HALF, n: N, heights: REAL } = LAND.near, STEP = (2 * HALF) / (N - 1), EDGE = 215, BANK = 13; // BANK: half the width of the river
  const riverX = (z) => { const v = clamp((z + HALF) / STEP, 0, N - 1.001), j = floor(v); return lerp(LAND.river[j], LAND.river[j + 1], v - j); };
  const CRAG = { x: 105, z: -40, y: 12.2 };
  const MUD = { x: riverX(58) + BANK + 11, z: 58, r: 13 };
  function rawHeight(x, z, real) { // the measured ground, plus small bumps, the bed of the river and a level place for the crag
    const d = abs(x - riverX(z));
    let h = max(real, 1.2) + 0.5 * noise(x * 0.09, z * 0.09) + 0.5 * noise(x * 0.03, z * 0.03) - 0.4;
    h = lerp(h, CRAG.y, 1 - smooth(13, 34, hypot(x - CRAG.x, z - CRAG.z)));
    h = lerp(-1.7 + 0.5 * noise(x * 0.2, z * 0.2), h, smooth(BANK - 2, BANK + 11, d));
    const m = 1 - smooth(MUD.r * 0.6, MUD.r * 1.5, hypot(x - MUD.x, (z - MUD.z) * 0.7));
    return d > BANK ? lerp(h, 0.22 + 0.12 * noise(x * 0.5, z * 0.5), m) : h;
  }
  const heights = new Float32Array(N * N), tall = new Float32Array(N * N); // tall: how high the grass stands, in metres
  for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) heights[j * N + i] = rawHeight(i * STEP - HALF, j * STEP - HALF, REAL[j * N + i]);
  function sample(grid, x, z) {
    const u = clamp((x + HALF) / STEP, 0, N - 1.001), v = clamp((z + HALF) / STEP, 0, N - 1.001), i = floor(u), j = floor(v), a = u - i, b = v - j, o = j * N + i;
    return lerp(lerp(grid[o], grid[o + 1], a), lerp(grid[o + N], grid[o + N + 1], a), b);
  }
  const height = (x, z) => sample(heights, x, z);
  const slope = (x, z) => hypot(height(x + 1, z) - height(x - 1, z), height(x, z + 1) - height(x, z - 1)) / 2;
  for (let j = 0; j < N; j++) for (let i = 0; i < N; i++) {
    const x = i * STEP - HALF, z = j * STEP - HALF, h = heights[j * N + i];
    const mud = smooth(MUD.r * 0.9, MUD.r * 1.5, hypot(x - MUD.x, (z - MUD.z) * 0.7)), rock = smooth(6, 13, hypot(x - CRAG.x - 1, z - CRAG.z));
    tall[j * N + i] = smooth(0.35, 1.3, h) * mud * rock * (1 - smooth(0.4, 0.8, slope(x, z))) * (0.22 + 0.95 * smooth(0.38, 0.66, noise(x * 0.045 + 40, z * 0.045)));
  }
  const grass = (x, z) => sample(tall, x, z);

  // ---- the hollow: a crag of leaning rocks with a dry chamber that opens to the west, as a distance field.
  // Local coordinates: origin on the chamber floor, x east.
  const boxes = [ // center, half size, turn around y, tilt around z
    [5.6, 2.6, 0.4, 5, 3.6, 7, 0.12, 0], [-1.7, 1.2, -5.4, 2.5, 2.6, 2, 0.35, 0.1], [-1.9, 0.8, 5.6, 2.3, 2.2, 1.9, -0.3, -0.12],
    [-0.4, 4.1, -0.2, 4.6, 0.9, 6.6, 0.07, 0.13], [3.2, 6.6, -2.4, 3.6, 1.7, 3.4, 0.5, -0.1], [6.6, 6.2, 3, 2.8, 1.5, 3, -0.4, 0.16], [3, 0.4, -9, 2.6, 1.7, 2.2, 0.7, 0.1], [4, 0.2, 9.4, 2.3, 1.3, 2, 0.2, 0.2],
  ].map(([x, y, z, a, b, c, turn, tilt]) => ({ x, y, z, a, b, c, s: sin(turn), q: cos(turn), ts: sin(tilt), tq: cos(tilt) }));
  function cragLocal(x, y, z) {
    let d = 1e9;
    for (const b of boxes) {
      let px = x - b.x, py = y - b.y, pz = z - b.z;
      [px, pz] = [px * b.q - pz * b.s, px * b.s + pz * b.q];
      [px, py] = [px * b.tq + py * b.ts, py * b.tq - px * b.ts];
      const qx = abs(px) - b.a + 0.5, qy = abs(py) - b.b + 0.5, qz = abs(pz) - b.c + 0.5;
      const e = hypot(max(qx, 0), max(qy, 0), max(qz, 0)) + min(max(qx, qy, qz), 0) - 0.5, h = clamp(0.5 + (d - e) * 0.9);
      d = d > 1e8 ? e : lerp(d, e, h) - (h * (1 - h)) / 1.8;
    }
    const room = (hypot((x + 1) / 4.6, (y - 0.7) / 2.5, z / 3.1) - 1) * 2.5, k = clamp(0.5 - (d + room) * 0.8);
    return lerp(d, -room, k) + (k * (1 - k)) / 1.6;
  }
  function crag(x, y, z) {
    x -= CRAG.x; y -= CRAG.y; z -= CRAG.z;
    const far = hypot(max(abs(x - 3) - 10, 0), max(abs(y - 3) - 6, 0), max(abs(z) - 12, 0));
    if (far > 1.5) return far;
    return cragLocal(x, y, z) + (0.5 - noise(x * 0.55 + 9, y * 0.9 + 9, z * 0.55)) * 0.8 + (0.5 - noise(x * 1.9, y * 2.6 + 30, z * 1.9 + 8)) * 0.24;
  }
  const inHollow = (x, z) => x > CRAG.x - 4 && x < CRAG.x + 3.4 && abs(z - CRAG.z) < 2.9;
  // Where the six branches of the windbreak lean, from the closed side of the mouth to the gap you enter by.
  const SLOTS = Array.from({ length: 6 }, (_, i) => ({ x: CRAG.x - 4.1 + 0.25 * sin(i * 2), z: CRAG.z - 2.7 + i * 0.72 }));

  // ---- trees, stones and things to pick up
  const rnd = random(20261225), trees = [], rocks = [], reeds = [], items = [];
  const clear = (x, z, r, list) => list.every((o) => hypot(o.x - x, o.z - z) > r + (o.r || 0));
  const dead = [[58, -20, 1.2], [78, -70, 0.4], [40, 20, 2.5], [-32, -30, 4]].map(([x, z, turn], kind) => ({ x, z, y: height(x, z), turn, kind, r: 0.42, size: 1 + 0.12 * kind, dead: true }));
  trees.push(...dead);
  for (let n = 0; n < 9000 && trees.length < 170; n++) {
    const x = (rnd() * 2 - 1) * 250, z = (rnd() * 2 - 1) * 250, y = height(x, z), wood = smooth(0.42, 0.62, noise(x * 0.022 + 80, z * 0.022)) + smooth(110, 200, hypot(x, z)) * 0.5;
    if (rnd() > wood || y < 1.4 || hypot(x, z) < 26 || hypot(x - CRAG.x, z - CRAG.z) < 21 || slope(x, z) > 0.7 || !clear(x, z, 3.4, trees)) continue;
    trees.push({ x, z, y, turn: rnd() * 6.28, kind: floor(rnd() * 3), size: 0.75 + rnd() * 0.65, r: 0.38, tint: rnd() });
  }
  for (let n = 0; n < 900 && rocks.length < 64; n++) {
    const z = (rnd() * 2 - 1) * 190, bank = n % 2, x = bank ? riverX(z) + (rnd() < 0.5 ? -1 : 1) * (BANK - 1 + rnd() * 8) : (rnd() * 2 - 1) * 210, size = bank ? 0.3 + rnd() * 0.7 : 0.5 + rnd() * rnd() * 2.2;
    if (hypot(x, z) < 7 || hypot(x - CRAG.x, z - CRAG.z) < 13 || hypot(x - MUD.x, z - MUD.z) < MUD.r || !clear(x, z, size + 1, trees) || !clear(x, z, size + 1, rocks)) continue;
    rocks.push({ x, z, y: height(x, z) - size * 0.25, turn: rnd() * 6.28, kind: floor(rnd() * 3), size, r: size * 0.85 });
  }
  for (let n = 0; n < 4000 && reeds.length < 420; n++) {
    const z = (rnd() * 2 - 1) * 200, x = riverX(z) + (rnd() < 0.5 ? -1 : 1) * (BANK - 2 + rnd() * 7), y = height(x, z);
    if (y < -0.7 || y > 0.45 || noise(z * 0.07, x > riverX(z) ? 3 : 8) < 0.45 || hypot(x - MUD.x, z - MUD.z) < MUD.r + 1) continue;
    reeds.push({ x, z, y, turn: rnd() * 6.28, size: 0.7 + rnd() * 0.6 });
  }
  function drop(kind, count, place, apart = 1.2) {
    for (let n = 0, made = 0; n < 4000 && made < count; n++) {
      const [x, z] = place(made);
      if (height(x, z) < 0.25 || crag(x, height(x, z) + 0.4, z) < 0.8 || !clear(x, z, 0.7, trees) || !clear(x, z, 0.5, rocks) || !clear(x, z, apart, items)) continue;
      items.push({ id: items.length, kind, x, z, y: height(x, z), turn: rnd() * 6.28, taken: false });
      made++;
    }
  }
  const around = (cx, cz, a, b) => { const t = rnd() * 6.283, r = a + rnd() * (b - a); return [cx + cos(t) * r, cz + sin(t) * r]; };
  drop("branch", 15, (i) => around(dead[i % 3].x, dead[i % 3].z, 1.2, 6));
  drop("branch", 4, () => around(CRAG.x - 14, CRAG.z, 2, 13), 4);
  drop("straw", 6, () => around(45, -14, 2, 26), 6);
  drop("straw", 4, () => around(CRAG.x - 20, CRAG.z + 4, 2, 12), 5);
  drop("stone", 9, () => { const z = -34 + rnd() * 74; return [riverX(z) + BANK + 5 + rnd() * 7, z]; }, 3);
  drop("stone", 6, () => around(CRAG.x - 9, CRAG.z, 1, 7), 1.5);
  drop("berries", 7, (i) => (i < 4 ? around(-40, 8, 2, 22) : around(66, -34, 6, 22)), 6);

  // Pushes a circle of radius r out of trunks, boulders and the crag. Returns [x, z].
  function collide(x, z, r, tallness = 1.2) {
    for (const list of [trees, rocks]) for (const o of list) {
      const dx = x - o.x, dz = z - o.z, reach = r + o.r;
      if (abs(dx) > reach || abs(dz) > reach) continue;
      const d = hypot(dx, dz) || 1e-3;
      if (d < reach) { x = o.x + (dx / d) * reach; z = o.z + (dz / d) * reach; }
    }
    if (hypot(x - CRAG.x, z - CRAG.z) < 19) for (let pass = 0; pass < 3; pass++) for (const up of [0.45, tallness]) {
      const y = height(x, z) + up, d = crag(x, y, z);
      if (d >= r) continue;
      let gx = crag(x + 0.15, y, z) - crag(x - 0.15, y, z), gz = crag(x, y, z + 0.15) - crag(x, y, z - 0.15);
      const l = hypot(gx, gz) || 1;
      x += (gx / l) * (r - d) * 0.8; z += (gz / l) * (r - d) * 0.8;
    }
    const far = hypot(x, z);
    return far > EDGE ? [(x / far) * EDGE, (z / far) * EDGE] : [x, z];
  }

  // ---- a closed surface around any distance field: one point per crossed cell (surface nets)
  function surface(field, lo, hi, cell) {
    const n = [0, 1, 2].map((i) => Math.ceil((hi[i] - lo[i]) / cell) + 1), [nx, ny, nz] = n, grid = new Float32Array(nx * ny * nz), point = new Int32Array(nx * ny * nz).fill(-1), pos = [], idx = [];
    for (let k = 0, o = 0; k < nz; k++) for (let j = 0; j < ny; j++) for (let i = 0; i < nx; i++, o++) grid[o] = field(lo[0] + i * cell, lo[1] + j * cell, lo[2] + k * cell);
    const step = [1, nx, nx * ny];
    for (let k = 0; k < nz - 1; k++) for (let j = 0; j < ny - 1; j++) for (let i = 0; i < nx - 1; i++) {
      const o = k * step[2] + j * nx + i;
      let sx = 0, sy = 0, sz = 0, c = 0;
      for (let e = 0; e < 12; e++) { // the twelve edges of the cell
        const axis = e >> 2, u = e & 1, v = (e >> 1) & 1, p = [0, 0, 0];
        p[(axis + 1) % 3] = u; p[(axis + 2) % 3] = v;
        const a = grid[o + p[0] + p[1] * step[1] + p[2] * step[2]], b = grid[o + p[0] + p[1] * step[1] + p[2] * step[2] + step[axis]];
        if (a < 0 === b < 0) continue;
        p[axis] = a / (a - b); sx += p[0]; sy += p[1]; sz += p[2]; c++;
      }
      if (!c) continue;
      point[o] = pos.length / 3;
      pos.push(lo[0] + (i + sx / c) * cell, lo[1] + (j + sy / c) * cell, lo[2] + (k + sz / c) * cell);
    }
    for (let k = 1; k < nz - 1; k++) for (let j = 1; j < ny - 1; j++) for (let i = 1; i < nx - 1; i++) {
      const o = k * step[2] + j * nx + i;
      for (let axis = 0; axis < 3; axis++) {
        const a = grid[o] < 0, b = grid[o + step[axis]] < 0;
        if (a === b) continue;
        const u = step[(axis + 1) % 3], v = step[(axis + 2) % 3], q = [point[o - u - v], point[o - v], point[o], point[o - u]];
        if (q.some((x) => x < 0)) continue;
        if (a) idx.push(q[0], q[1], q[2], q[0], q[2], q[3]); else idx.push(q[0], q[2], q[1], q[0], q[3], q[2]);
      }
    }
    return { positions: new Float32Array(pos), indices: new Uint32Array(idx) };
  }

  return { HALF, STEP, N, EDGE, BANK, FAR: LAND.far, CRAG, MUD, SLOTS, heights, tall, height, slope, grass, riverX, crag, inHollow, collide, trees, rocks, reeds, items, surface, noise, fbm, hash, random, clamp, lerp, smooth };
})(typeof RadiciLand !== "undefined" ? RadiciLand : require("./land.js"));
if (typeof module !== "undefined") module.exports = RadiciWorld;
