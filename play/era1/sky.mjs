// Draws the picture behind the main menu: a black hole with a tilted, turning disk, by following light around it.
// Usage: node play/era1/sky.mjs [width] [out.png]. It ends as menu.jpg, which build.mjs puts in the page.
import { Worker, isMainThread, parentPort, workerData } from "node:worker_threads";
import { writeFileSync } from "node:fs";
import { fileURLToPath } from "node:url";
import { deflateSync, crc32 } from "node:zlib";

const { sin, cos, sqrt, floor, min, max, abs, hypot, atan2, exp, PI } = Math;
const smooth = (a, b, x) => { x = min(1, max(0, (x - a) / (b - a))); return x * x * (3 - 2 * x); };
const hash = (x, y) => { let h = Math.imul(x, 374761393) ^ Math.imul(y, 668265263); h = Math.imul(h ^ (h >>> 13), 1274126177); return ((h ^ (h >>> 16)) >>> 0) / 4294967296; };
// smooth noise; the second direction comes back to its start after `loop` steps, so rings close
function noise(x, y, loop) {
  const i = floor(x), j = floor(y), a = x - i, b = y - j, u = a * a * (3 - 2 * a), v = b * b * (3 - 2 * b), m = (k) => ((k % loop) + loop) % loop;
  const p = hash(i, m(j)), q = hash(i + 1, m(j)), r = hash(i, m(j + 1)), s = hash(i + 1, m(j + 1));
  return p + (q - p) * u + (r - p) * v + (p - q - r + s) * u * v;
}
const D = 15, TILT = 0.062, ROLL = -0.27, FOV = 0.66, INNER = 2.3, OUTER = 11.5;

function rows(W, H, y0, step) {
  const out = [], eye = [0, D * sin(TILT), D * cos(TILT)], f = [0, -sin(TILT), -cos(TILT)], up0 = [0, cos(TILT), -sin(TILT)], cr = cos(ROLL), sr = sin(ROLL);
  const right = [cr, sr * up0[1], sr * up0[2]], up = [-sr, cr * up0[1], cr * up0[2]];
  for (let py = y0; py < H; py += step) {
    const row = new Float32Array(W * 3);
    for (let px = 0; px < W; px++) {
      const u = (px + 0.5 - W * 0.845) / H * FOV, v = (H * 0.3 - py - 0.5) / H * FOV;
      let dx = f[0] + right[0] * u + up[0] * v, dy = f[1] + right[1] * u + up[1] * v, dz = f[2] + right[2] * u + up[2] * v;
      const l = hypot(dx, dy, dz); dx /= l; dy /= l; dz /= l;
      let [x, y, z] = eye, R = 0, G = 0, B = 0, left = 1, fell = false, bent = false;
      const hx = y * dz - z * dy, hy = z * dx - x * dz, hz = x * dy - y * dx, h2 = hx * hx + hy * hy + hz * hz;
      for (let n = 0; n < 500 && left > 0.02; n++) {
        const r2 = x * x + y * y + z * z, r = sqrt(r2);
        if (r < 1.01) { fell = true; break; }
        if (r < 6) bent = true;
        if (r > 17 && x * dx + y * dy + z * dz > 0) break;
        const t = min(0.5, 0.04 * r), k = (-1.5 * h2 / (r2 * r2 * r)) * t;
        dx += x * k; dy += y * k; dz += z * k;
        const X = x + dx * t, Y = y + dy * t, Z = z + dz * t;
        if (y * Y < 0) { // through the disk
          const q = y / (y - Y), cx = x + (X - x) * q, cz = z + (Z - z) * q, c = hypot(cx, cz);
          if (c > INNER && c < OUTER) {
            const a = atan2(cz, cx) / (2 * PI) + 0.5, wind = a + 1.1 * Math.log(c);
            const broad = noise(c * 1.6, wind * 9, 9), mid = noise(c * 6 + 40, wind * 22, 22), fine = noise(c * 21 + 90, wind * 46, 46), dust = noise(c * 55, wind * 260, 260);
            const grain = 0.34 * broad + 0.3 * mid + 0.22 * fine + 0.14 * dust, edge = smooth(INNER, INNER + 0.5, c) * smooth(OUTER, 5, c) ** 1.3;
            const thick = min(1, edge * (0.25 + 2.6 * smooth(0.3, 0.78, grain)) * (c < 4 ? 1.1 : 1));
            const s = hypot(dx, dy, dz), beta = min(0.62, 0.72 / sqrt(c - 1 + 0.4)), toward = (cx * dz - cz * dx) / (c * s) , g = sqrt(1 - 1 / c) / (1 - beta * toward * 0.85);
            const glow = 3.4 * g ** 3.2 * (INNER / c) ** 1.75 * (0.35 + 1.5 * grain * grain), heat = min(1.25, g * (INNER / c) ** 0.55);
            const w = left * thick;
            R += w * glow * 1.0; G += w * glow * (0.3 + 0.62 * smooth(0.45, 1.15, heat)); B += w * glow * (0.07 + 0.95 * smooth(0.55, 1.2, heat));
            left *= 1 - thick * 0.93;
          }
        }
        x = X; y = Y; z = Z;
      }
      if (!fell && left > 0.05) { // far stars, few and faint
        const s = hypot(dx, dy, dz), a = floor(atan2(dx, dz) * 260), b = floor((dy / s) * 260), pick = hash(a, b);
        if (pick > 0.9965 && s < 1.25 && !bent) { const p = (atan2(dx, dz) * 260 - a - 0.5) ** 2 + ((dy / s) * 260 - b - 0.5) ** 2, k = left * exp(-p * 26) * 0.5 * hash(b, a); R += k; G += k * 0.93; B += k * 0.85; }
      }
      // a small dark world, lit on the side of the disk
      const qx = (px / H - 0.77), qy = (py / H - 0.35), pr = 0.02, pd = hypot(qx, qy);
      if (pd < pr * 1.1) { const nz = sqrt(max(0, 1 - (pd / pr) ** 2)), lit = max(0, (qx / pr) * 0.83 + (qy / pr) * 0.42 - nz * 0.5), k = smooth(pr * 1.05, pr * 0.95, pd); R = R * (1 - k) + k * (0.004 + lit * 1.5); G = G * (1 - k) + k * (0.003 + lit * 1.2); B = B * (1 - k) + k * (0.003 + lit); }
      row[px * 3] = R; row[px * 3 + 1] = G; row[px * 3 + 2] = B;
    }
    out.push([py, row]);
  }
  return out;
}

if (!isMainThread) parentPort.postMessage(rows(...workerData));
else {
  const W = +(process.argv[2] || 1600), H = Math.round(W * 9 / 16), file = process.argv[3] || "menu.png", image = new Float32Array(W * H * 3), n = 3;
  await Promise.all(Array.from({ length: n }, (_, i) => new Promise((ok, no) => { const w = new Worker(fileURLToPath(import.meta.url), { workerData: [W, H, i, n] }); w.on("message", (list) => { for (const [y, row] of list) image.set(row, y * W * 3); ok(); }); w.on("error", no); })));
  // light spilling over: a quarter-size copy, blurred wide and wider
  const w = W >> 2, h = H >> 2, small = new Float32Array(w * h * 3);
  for (let y = 0; y < h * 4; y++) for (let x = 0; x < w * 4; x++) for (let c = 0; c < 3; c++) small[((y >> 2) * w + (x >> 2)) * 3 + c] += min(4, image[(y * W + x) * 3 + c]) / 16;
  const blur = (from, r) => { let a = from; for (let pass = 0; pass < 3; pass++) for (const [len, lines, s, t] of [[w, h, 3, w * 3], [h, w, w * 3, 3]]) { const b = new Float32Array(a.length); for (let j = 0; j < lines; j++) for (let c = 0; c < 3; c++) { const at = (i) => a[min(len - 1, max(0, i)) * s + j * t + c]; let sum = 0; for (let i = -r; i <= r; i++) sum += at(i); for (let i = 0; i < len; i++) { b[i * s + j * t + c] = sum / (2 * r + 1); sum += at(i + r + 1) - at(i - r); } } a = b; } return a; };
  const near = blur(small, max(1, round(w / 130))), far = blur(small, max(1, round(w / 26)));
  function round(v) { return Math.round(v); }
  const get = (a, x, y, c) => { x = min(w - 1.001, max(0, x)); y = min(h - 1.001, max(0, y)); const i = floor(x), j = floor(y), u = x - i, v = y - j, g = (p, q) => a[(min(h - 1, q) * w + min(w - 1, p)) * 3 + c]; return (g(i, j) * (1 - u) + g(i + 1, j) * u) * (1 - v) + (g(i, j + 1) * (1 - u) + g(i + 1, j + 1) * u) * v; };
  const raw = Buffer.alloc((W * 3 + 1) * H);
  for (let y = 0; y < H; y++) for (let x = 0; x < W; x++) for (let c = 0; c < 3; c++) {
    const v = image[(y * W + x) * 3 + c] + 0.3 * get(near, x / 4 - 0.4, y / 4 - 0.4, c) + 0.24 * get(far, x / 4 - 0.4, y / 4 - 0.4, c);
    raw[y * (W * 3 + 1) + 1 + x * 3 + c] = min(255, max(0, 255 * (1 - exp(-1.25 * v)) ** (1 / 2.05) + (hash(x * 3 + c, y) - 0.5) * 2));
  }
  const chunk = (name, data) => { const b = Buffer.concat([Buffer.from(name), data]), n = Buffer.alloc(4), c = Buffer.alloc(4); n.writeUInt32BE(data.length); c.writeUInt32BE(crc32(b)); return Buffer.concat([n, b, c]); }, head = Buffer.alloc(13);
  head.writeUInt32BE(W, 0); head.writeUInt32BE(H, 4); head[8] = 8; head[9] = 2;
  writeFileSync(file, Buffer.concat([Buffer.from([137, 80, 78, 71, 13, 10, 26, 10]), chunk("IHDR", head), chunk("IDAT", deflateSync(raw)), chunk("IEND", Buffer.alloc(0))]));
  console.log(file, W, H);
}
