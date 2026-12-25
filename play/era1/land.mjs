// Fetches the real ground of the map and writes land.js. The place is a bend of the river Vézère by La Madeleine, near
// Tursac, in the Dordogne (France), at true scale: 1 metre in the game is 1 metre there, and north is north.
// Heights: IGN, RGE ALTI, Licence Ouverte Etalab 2.0. Usage: node play/era1/land.mjs   (needs the internet; only
// needed again to move the map)
import { writeFileSync } from "node:fs";
import { fileURLToPath } from "node:url";

const CENTER = [544320.36, 6431230.97], WATER = 58.3; // Lambert-93 metres of the game's 0, 0; height of the river there
const NEAR = { half: 260, n: 201, unit: 0.05 }, FAR = { half: 3000, n: 151, unit: 0.25 };
async function heights({ half, n }) {
  const edge = half * (1 + 1 / (n - 1)), [x, y] = CENTER; // so that the middle of each pixel is a point of our grid
  const url = "https://data.geopf.fr/wms-r/wms?SERVICE=WMS&VERSION=1.3.0&REQUEST=GetMap&LAYERS=ELEVATION.ELEVATIONGRIDCOVERAGE.HIGHRES&STYLES=normal&CRS=EPSG:2154"
    + `&BBOX=${x - edge},${y - edge},${x + edge},${y + edge}&WIDTH=${n}&HEIGHT=${n}&FORMAT=${encodeURIComponent("image/x-bil;bits=32")}`;
  const data = Buffer.from(await (await fetch(url, { signal: AbortSignal.timeout(60000) })).arrayBuffer());
  if (data.length !== n * n * 4) throw new Error("unexpected answer: " + data.subarray(0, 300));
  const h = Array.from({ length: n * n }, (_, i) => data.readFloatLE(i * 4) - WATER);
  if (h.some((v) => !(v > -40 && v < 400))) throw new Error("a height is missing");
  return h;
}
// Each height as the difference from what its neighbours suggest, in one or two printable characters.
const ABC = Array.from({ length: 92 }, (_, i) => String.fromCharCode(35 + i)).filter((c) => c !== "\\" && c !== "<").join("");
function pack(h, { n, unit }) {
  const q = h.map((v) => Math.round(v / unit)); let text = "";
  q.forEach((v, i) => {
    const x = i % n, left = x ? q[i - 1] : 600, up = i >= n ? q[i - n] : left, d = v - (x && i >= n ? left + up - q[i - n - 1] : x ? left : up), z = d < 0 ? -2 * d - 1 : 2 * d;
    if (z >= 60 + 30 * 90) throw new Error("too steep for the packing"); text += z < 60 ? ABC[z] : ABC[60 + Math.floor((z - 60) / 90)] + ABC[(z - 60) % 90];
  });
  return text;
}
const [near, far] = await Promise.all([heights(NEAR), heights(FAR)]), step = (2 * NEAR.half) / (NEAR.n - 1), river = [];
let last = null;
for (let j = 0; j < NEAR.n; j++) { // the middle of the low ground, row by row
  let sum = 0, all = 0;
  for (let i = 0; i < NEAR.n; i++) { const x = i * step - NEAR.half; if (last === null ? x > -190 && x < -60 : Math.abs(x - last) < 26) { const w = Math.max(0, 2.6 - near[j * NEAR.n + i]) ** 2; sum += w * x; all += w; } }
  if (all) last = last === null ? sum / all : last + (sum / all - last) * 0.3;
  river.push(last);
}
const calm = river.map((_, j) => { let s = 0, a = 0; for (let k = -9; k <= 9; k++) if (river[j + k] !== undefined) { const w = 10 - Math.abs(k); s += river[j + k] * w; a += w; } return Math.round((s / a) * 10) / 10; });
writeFileSync(fileURLToPath(new URL("land.js", import.meta.url)), `// Written by land.mjs: the real ground around La Madeleine on the Vézère, Dordogne, France.
// Heights: IGN, RGE ALTI, Licence Ouverte Etalab 2.0.
const RadiciLand = (() => {
  const ABC = ${JSON.stringify(ABC)};
  function open(text, n, unit) {
    const q = new Int32Array(n * n);
    for (let i = 0, t = 0; i < n * n; i++) {
      let z = ABC.indexOf(text[t++]); if (z >= 60) z = 60 + (z - 60) * 90 + ABC.indexOf(text[t++]);
      const x = i % n, left = x ? q[i - 1] : 600, up = i >= n ? q[i - n] : left;
      q[i] = (x && i >= n ? left + up - q[i - n - 1] : x ? left : up) + (z & 1 ? -(z + 1) / 2 : z / 2);
    }
    return Float32Array.from(q, (v) => v * unit);
  }
  const near = { half: ${NEAR.half}, n: ${NEAR.n}, heights: open(${JSON.stringify(pack(near, NEAR))}, ${NEAR.n}, ${NEAR.unit}) };
  const far = { half: ${FAR.half}, n: ${FAR.n}, heights: open(${JSON.stringify(pack(far, FAR))}, ${FAR.n}, ${FAR.unit}) };
  const river = ${JSON.stringify(calm)};
  return { near, far, river };
})();
if (typeof module !== "undefined") module.exports = RadiciLand;
`);
console.log("land.js written; river from", Math.min(...calm), "to", Math.max(...calm));
const { createRequire } = await import("node:module"), back = createRequire(import.meta.url)("./land.js");
console.log("largest packing error", Math.max(...near.map((v, i) => Math.abs(v - back.near.heights[i]))).toFixed(3), Math.max(...far.map((v, i) => Math.abs(v - back.far.heights[i]))).toFixed(3));
