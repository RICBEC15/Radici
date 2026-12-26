// Proves that body.js makes the same Immortal and the same Saelith as the C++ core.
//   node check.mjs path/to/radici_char_mesh
// Builds default, extreme and random characters with both and compares surfaces, borders and colors.
import { execFile } from "node:child_process";
import { mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { createRequire } from "node:module";
import { tmpdir } from "node:os";
import { dirname, join } from "node:path";
import { fileURLToPath } from "node:url";
import { promisify } from "node:util";

const here = dirname(fileURLToPath(import.meta.url));
const paramsPath = join(here, "../../data/character/params.json");
const Body = createRequire(import.meta.url)("./body.js");
const params = JSON.parse(readFileSync(paramsPath, "utf8")), table = Body.loadTable(params), elf = Body.loadTable(params, "elf");
const tool = process.argv[2];
if (!tool) { console.error("usage: node check.mjs path/to/radici_char_mesh"); process.exit(2); }

let failures = 0;
const check = (ok, what) => { if (!ok) { failures++; console.log("FAIL " + what); } };

let seed = 7;
const random = () => { seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0; return seed / 2 ** 32; };
const at = (pick, t = table) => Object.fromEntries(t.sliders.map((s) => [s.id, s.enabled ? s.min + (s.max - s.min) * pick(s) : s.default]));
const cases = [["default", table, Body.defaults(table)], ["lowest", table, at(() => 0)], ["highest", table, at(() => 1)],
  ["random 1", table, at(random)], ["random 2", table, at(random)],
  ["elf default", elf, Body.defaults(elf)], ["elf highest", elf, at(() => 1, elf)], ["elf random", elf, at(random, elf)]];

function readMesh(file) {
  const data = readFileSync(file), view = new DataView(data.buffer, data.byteOffset, data.length);
  let p = 4;
  const u32 = () => { p += 4; return view.getUint32(p - 4, true); };
  const f32 = () => { p += 4; return view.getFloat32(p - 4, true); };
  u32();
  return Array.from({ length: u32() }, () => {
    const surface = u32(), color = [f32(), f32(), f32()], vertices = u32(), indices = u32();
    const positions = Float32Array.from({ length: vertices * 3 }, f32);
    p += vertices * 12 + indices * 4;
    return { surface, color, positions, triangles: indices / 3 };
  });
}

const folder = mkdtempSync(join(tmpdir(), "radici-"));
try {
  await Promise.all(cases.map(async ([name, t, values], n) => {
    const who = { values, elf: t.elf }; // no style: the plain body of the C++ core
    const presetFile = join(folder, n + ".json"), meshFile = join(folder, n + ".bin");
    writeFileSync(presetFile, Body.writePreset(t, { name: "Check", values }));
    const { stderr } = await promisify(execFile)(tool, ["--params", paramsPath, "--preset", presetFile, "--cell", "1", "--threads", "1", "--out", meshFile]);
    check(!stderr, `${name}: the C++ reader complains: ${stderr}`);
    const native = readMesh(meshFile), web = Body.build(who, 1), colors = Body.colors(t, values);
    const { prims } = Body.shapesOf(who);
    check(web.missing === 0, `${name}: holes in the mesh`);
    check(native.length === web.sections.length, `${name}: ${web.sections.length} surfaces instead of ${native.length}`);
    for (const a of native) {
      const label = `${name}, ${Body.SURFACES[a.surface]}`, b = web.sections.find((s) => s.surface === a.surface);
      if (!b) { check(false, `${label}: missing`); continue; }
      const triangles = b.indices.length / 3;
      check(Math.abs(triangles - a.triangles) <= 4 + a.triangles * 0.01, `${label}: ${triangles} triangles instead of ${a.triangles}`);
      check(a.color.every((c, i) => Math.abs(c - colors[a.surface][i]) < 1e-3), `${label}: color ${colors[a.surface]} instead of ${a.color}`);
      if (a.surface > 3) continue; // eyes are separate spheres: counted above, not part of the shapes
      for (const [from, other] of [[a.positions, b.positions], [b.positions, a.positions]]) {
        const cells = new Set();
        for (let i = 0; i < other.length; i += 3) cells.add([0, 1, 2].map((c) => Math.round(other[i + c])).join());
        let lost = 0;
        for (let i = 0; i < from.length; i += 3) {
          let near = false;
          for (let k = 0; k < 27 && !near; k++) near = cells.has([k % 3, Math.floor(k / 3) % 3, Math.floor(k / 9)].map((o, c) => Math.round(from[i + c]) + o - 1).join());
          if (!near) lost++;
        }
        check(lost <= 3, `${label}: ${lost} points with nothing near them in the other body`);
      }
    }
    // Both skins must sit equally close to the shapes, measured with this file's distance field.
    // (Neither is exact in tight creases at this coarse grid, so the two errors are compared.)
    const [ours, theirs] = [web.sections, native].map((sections) => {
      const { positions: p } = sections.find((s) => s.surface === 0), errors = [];
      for (let i = 0; i < p.length; i += 3) errors.push(Math.abs(Body.evaluate(prims, p[i], p[i + 1], p[i + 2])));
      errors.sort((x, y) => x - y);
      return [0.5, 0.9, 0.99].map((q) => errors[Math.floor(errors.length * q)]);
    });
    check(ours.every((e, i) => Math.abs(e - theirs[i]) < 0.005), `${name}: distance from the shapes ${ours} instead of ${theirs}`);
    console.log(`${name}: median distance from the shapes ${ours[0].toFixed(5)} cm here, ${theirs[0].toFixed(5)} cm in C++`);
  }));
} finally { rmSync(folder, { recursive: true, force: true }); }

// Adult-only limits and preset reading, on the JavaScript side.
for (let i = 0; i < 2000; i++) check(Body.proportions(at(i < 200 ? () => (random() < 0.5 ? 0 : 1) : random)).adult, "a character is not adult");
const wild = Body.readPreset(table, JSON.stringify({ kind: "radici.character", schema: 1, character: "immortal", fromPhoto: true, values: { height: 90, head_size: 99, unknown: 3, muscle: "x" } }));
check(wild.values.height === 150 && wild.values.head_size === 1 && wild.values.muscle === table.sliders.find((s) => s.id === "muscle").default, "out-of-range values are not pulled back");
check(wild.fromPhoto && JSON.parse(Body.writePreset(table, wild)).fromPhoto, "the photo mark is lost");
check(Body.readPreset(table, "hello").error && Body.readPreset(table, '{"kind":"radici.character","schema":1,"character":"elf"}').error, "bad codes are accepted");
// Styles exist only here: every hair type, outfit, hat and lash kind must give a closed body and its surface.
const kinds = [Body.HAIRS, Body.OUTFITS, Body.HATS, Body.LASHES].map(Object.keys);
for (let i = 0; i < 2 * kinds[0].length; i++) {
  const [hair, outfit, hat, lashes] = kinds.map((k) => k[i % k.length]), t = i % 2 ? elf : table;
  const made = Body.build({ values: Body.defaults(t), elf: t.elf, style: { hair, outfit, hat, lashes }, pixelBrows: true }, 2.5);
  const has = (surface) => made.sections.some((s) => Body.SURFACES[s.surface] === surface);
  check(made.missing === 0, `style ${i}: holes in the mesh`);
  check(has("outfit") === (outfit !== "none") && has("hat") === (hat !== "none") && has("lash") === (lashes !== "none"), `style ${i}: ${outfit}, ${hat} or ${lashes} lashes missing`);
  check(made.sections.every((s) => s.classes.length === s.positions.length / 3 && s.light.every((l) => l >= 0 && l <= 1)), `style ${i}: bad point data`);
}
const styled = Body.readPreset(elf, Body.writePreset(elf, { name: "S", values: Body.defaults(elf), style: { hair: "braids", outfit: "constructor", hatColor: "#ABCDEF", lashes: 3 } }));
check(styled.style.hair === "braids" && styled.style.outfit === "none" && styled.style.hatColor === "#abcdef" && styled.style.lashes === "none", "styles are not kept or not checked");
console.log(failures ? `${failures} failures` : "all checks pass");
process.exit(failures ? 1 : 0);
