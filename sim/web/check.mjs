// Smoke test for the browser build (run after build.sh): node sim/web/check.mjs
// The WebAssembly engine must replay exactly the history of the native core, save and load, and accept the
// Immortal's actions. The golden hash is read from sim/tests/tests.cpp, the value the native core must produce on
// Windows, macOS and Linux, so a change to the simulation updates both in one place.
import { readFileSync } from "node:fs";

const tests = readFileSync(new URL("../tests/tests.cpp", import.meta.url), "utf8");
const golden = /TEST\(golden_hash_is_platform_independent\)[\s\S]*?kGolden = (0x[0-9a-fA-F]+)ull/.exec(tests);
if (!golden) { console.error("FAIL golden hash not found in sim/tests/tests.cpp"); process.exit(1); }
const kGolden = BigInt(golden[1]);  // the native test's run: seed 42, the default 3 bands of 24, 5 years
const bytes = readFileSync(new URL("./dist/era1.wasm", import.meta.url));
const wasi = new Proxy({}, { get: (_, name) => (name === "proc_exit" ? (c) => { throw new Error(`engine exit ${c}`); } : () => 0) });
const { instance } = await WebAssembly.instantiate(bytes, { wasi_snapshot_preview1: wasi });
const x = instance.exports;
x._initialize();
const dec = new TextDecoder();
const json = (n) => JSON.parse(dec.decode(new Uint8Array(x.memory.buffer, x.rd_text_ptr(), n)));
const hash = () => (BigInt(x.rd_hash_hi() >>> 0) << 32n) | BigInt(x.rd_hash_lo() >>> 0);
let failures = 0;
const check = (ok, what) => { console.log(`${ok ? "ok  " : "FAIL"} ${what}`); if (!ok) failures++; };

x.rd_new(42, 3, 24);
x.rd_run_days(5 * 365);
check(hash() === kGolden, `same history as the native core (0x${hash().toString(16).padStart(16, "0")})`);

const state = json(x.rd_state());
check(state.bands.length === 3 && state.pop > 0, `state readable: ${state.pop} people in ${state.bands.length} bands`);
check(json(x.rd_people(0)).length === state.bands[0].n, "people of a band match its size");
check(json(x.rd_discoveries()).length >= 17, "discovery table readable");
const events = json(x.rd_events(0, 1 << 20));
check(events.to === state.events, `all ${events.to} events readable`);

const n = x.rd_save();
const saved = new Uint8Array(x.memory.buffer, x.rd_bytes_ptr(), n).slice();
const before = hash();
x.rd_new(1, 3, 24);
new Uint8Array(x.memory.buffer, x.rd_bytes_reserve(saved.length), saved.length).set(saved);
check(x.rd_load() === 1 && hash() === before, `save of ${n} bytes loads back to the same world`);

const flake = json(x.rd_memes()).find((m) => m.key === "tech.sharp_flake").id;
check(x.rd_teach(0, flake) === 1 && x.rd_calm(0) === 1, "teach and calm accepted");
// Influence starts at 1.0: teach 0.2 + calm 0.3 + fire 0.3 + teach 0.2 spends it all, so the next act is refused.
check(x.rd_gift_fire(0) === 1 && x.rd_teach(0, flake) === 1 && x.rd_teach(0, flake) === 0, "influence runs out after a few acts");

if (failures) { console.error(`${failures} check(s) failed`); process.exit(1); }
