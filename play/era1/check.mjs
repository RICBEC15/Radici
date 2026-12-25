// Plays the two missions with a bot that only uses what a player has: a direction, the act button, crouch and
// stones. Usage: node play/era1/check.mjs [--verbose]   Each part runs in a process of its own, all at once.
import { spawn } from "node:child_process";
import { createRequire } from "node:module";
import { fileURLToPath } from "node:url";
const require = createRequire(import.meta.url), W = require("./world.js"), G = require("./game.js");
const verbose = process.argv.includes("--verbose"), DT = 1 / 30;
let failures = 0;
const check = (ok, what) => { if (!ok) { failures++; console.log("FAIL " + what); } };

function play({ careless = false, idle = false, limit = 1500 } = {}) {
  const s = G.create(), log = [], input = { x: 0, z: 0, run: false, act: false, jump: false };
  G.stage(s, "water");
  let stuck = 0, dodge = 0, side = 1, bad = null, threw = 0;
  for (let n = 0; n < limit / DT && s.stage !== "end"; n++) {
    const p = s.p, goal = G.goal(s), can = G.prompt(s);
    let to = goal?.at;
    if (s.stage === "water" && p.food < 60) to = goal.at;
    const inside = W.inHollow(p.x, p.z), wait = ["settle", "sniff", "unseen"].includes(s.stage);
    if (wait) to = { x: W.CRAG.x + 0.5, z: W.CRAG.z };
    const dx = to.x - p.x, dz = to.z - p.z, d = Math.hypot(dx, dz);
    input.act = !idle && !!can && !(can.type === "take" && can.label.includes("stone") && s.bag.stone >= 4) && !(can.type === "eat" && p.food > 80);
    const go = !idle && !input.act && d > 0.6;
    let a = Math.atan2(dx, dz);
    if (go && p.moved < 0.01) stuck += DT; else stuck = Math.max(0, stuck - DT);
    if (stuck > 0.3) { dodge = 0.9; stuck = 0; side = -side; }
    if (dodge > 0) { dodge -= DT; a += side * 1.35; }
    input.x = go ? Math.sin(a) : 0; input.z = go ? Math.cos(a) : 0;
    const danger = s.hyenas.length && !["dawn"].includes(s.stage);
    p.crouch = !careless && (wait && inside || danger && !s.hyenas.some((h) => h.mood === "hunt"));
    input.run = !p.crouch && d > 6;
    const close = s.hyenas.filter((h) => h.mood === "hunt").map((h) => [Math.hypot(h.x - p.x, h.z - p.z), h]).sort((x, y) => x[0] - y[0])[0];
    if (!careless && !idle && close && close[0] < 9 && s.t - threw > 0.8) { threw = s.t; G.throwStone(s, Math.atan2(close[1].x - p.x, close[1].z - p.z), 0); }
    G.step(s, input, DT);
    for (const e of s.events.splice(0)) if (["stage", "spotted", "bite", "fall", "gust"].includes(e.kind)) { log.push([Math.round(s.t), e.kind, e.name ?? e.years ?? ""]); if (verbose) console.log(Math.round(s.t) + " s", s.hour.toFixed(1) + " h", e.kind, e.name ?? e.years ?? "", `warmth ${p.warmth.toFixed(0)} health ${p.health.toFixed(0)}`); }
    if (![p.x, p.y, p.z, p.warmth, p.health, s.hour].every(Number.isFinite)) { bad = "a number broke"; break; }
    if (W.crag(p.x, p.y + 0.9, p.z) < 0) bad = `inside the rock at ${p.x.toFixed(1)}, ${p.z.toFixed(1)}`;
  }
  return { s, log, bad };
}

const parts = {
  careful() {
    const { s, bad } = play({ limit: 900 });
    check(s.stage === "end", `the careful bot stops at "${s.stage}"`);
    check(!bad, bad);
    check(s.seconds > 200 && s.seconds < 900, `the two missions take ${Math.round(s.seconds)} s`);
    console.log(`careful bot: ${Math.round(s.seconds)} s, spotted ${s.stats.spotted}, bites ${s.stats.bites}, falls ${s.falls}`);
  },
  careless() {
    const { s, log, bad } = play({ careless: true, limit: 240 });
    check(log.some((e) => e[1] === "spotted"), "the pack never sees a careless player");
    check(log.some((e) => e[1] === "fall") && s.years > 0, "a careless player never falls");
    check(!bad, bad);
  },
  idle() {
    const { s, log } = play({ idle: true, limit: 1100 });
    check(log.some((e) => e[1] === "fall"), "doing nothing all night is not dangerous");
    check(s.stage === "water" && s.falls > 0, "falling does not bring back the last checkpoint");
  },
  world() {
    // A checkpoint must hold everything: the same steps after loading give the same state.
    const a = play({ limit: 90 }).s;
    G.save(a); a.events = [];
    const b = G.create(a.checkpoint); b.checkpoint = a.checkpoint;
    for (const s of [a, b]) for (let i = 0; i < 300; i++) G.step(s, { x: 1, z: 0.3, run: true, act: false, jump: false }, DT);
    check(Math.abs(a.p.x - b.p.x) < 1e-9 && a.p.warmth === b.p.warmth, "a loaded checkpoint plays differently");
    // Everything the missions ask for must be reachable: out of the river, out of the rocks, enough of it.
    for (const [kind, n] of [["branch", 8], ["straw", 5], ["stone", 8], ["berries", 4]]) check(W.items.filter((i) => i.kind === kind).length >= n, `too few: ${kind}`);
    for (const i of W.items) { const [x, z] = W.collide(i.x, i.z, 0.34); check(Math.hypot(x - i.x, z - i.z) < 1.5 && i.y > 0, `${i.kind} ${i.id} is out of reach`); }
  },
};
const only = process.argv.find((a) => Object.hasOwn(parts, a));
if (only) { parts[only](); console.log(`${only}: ${failures ? failures + " failures" : "passes"}`); process.exit(failures ? 1 : 0); }
const codes = await Promise.all(Object.keys(parts).map((part) => new Promise((done) => {
  const run = spawn(process.execPath, [fileURLToPath(import.meta.url), part, ...process.argv.slice(2)]);
  let text = "";
  run.stdout.on("data", (d) => (text += d)); run.stderr.on("data", (d) => (text += d));
  run.on("close", (code) => { console.log(text.trim()); done(code); });
})));
console.log(codes.some(Boolean) ? "some checks failed" : "all checks pass");
process.exit(codes.some(Boolean) ? 1 : 0);
