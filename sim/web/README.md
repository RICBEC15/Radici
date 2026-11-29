# Era 1 in the browser (`sim/web/`)

A playable 2D preview of Era 1. The simulation is the real core in `sim/`, compiled to WebAssembly: same seed,
same history as the native build (the CI checks the golden hash). The page only draws the world and forwards
the Immortal's actions. Art and text are deliberately simple; the real game is the Unreal Engine 5 project.

| File | What it does |
|---|---|
| `era1_api.cpp` | C interface to the simulation for the page: JSON for state, people, ideas and events; raw `RDCS` bytes for saves |
| `index.html` | The game page: the valley scene (canvas), the Immortal's panel, chronicle, ideas, people, era goal |
| `build.sh` | Compiles the core to `dist/era1.wasm` and inlines it into `dist/era1-demo.html`, a single self-contained file |
| `check.mjs` | Smoke test: the golden hash of `sim/tests/tests.cpp`, save/load, actions |

## Build

Needs clang with the wasm32 target, `wasm-ld`, a wasm32-wasi sysroot with libc++, python3 and Node.js.
On Ubuntu 24.04:

```sh
sudo apt install clang lld wasi-libc libc++-18-dev-wasm32 libc++abi-18-dev-wasm32 libclang-rt-18-dev-wasm32
sim/web/build.sh
node sim/web/check.mjs
```

Open `sim/web/dist/era1-demo.html` in any browser to play. Saves stay in that browser.
