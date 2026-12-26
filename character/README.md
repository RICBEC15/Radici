# Radici character core (`character/`)

Engine-independent C++20 code behind the character editor (architecture doc section 12): the slider
table, the presets with their adult-only limits, and the placeholder body generator. The Unreal
project in [`../Radici`](../Radici/README.md) compiles these same sources into its game module; here
they also build on their own, with tests, on Windows, macOS and Linux.

## What is in it

| File | What it does |
|---|---|
| `include/radici/character/params.hpp`, `src/params.cpp` | Loads and validates `data/character/params.json` (groups, sliders, palettes, the two characters with their own ranges); presets: defaults, randomize, clamping, JSON read and write, the permanent `fromPhoto` mark |
| `include/radici/character/json.hpp`, `src/json.cpp` | A small JSON reader and writer, with no exceptions and no locale |
| `include/radici/character/body.hpp`, `src/body.cpp` | Turns a preset into the placeholder body: about 80 simple shapes, then a mesh in sections (skin, lips, hair, cloth, eyes), plus the adult proportion check |
| `include/radici/character/intimacy.hpp`, `src/intimacy.cpp` | Rules for intimate scenes: content level and 18+ confirmation, the hidden Ctrl+S sliders, the Ctrl+D shortcut checks (story started, Explicit, no photo mark, adult bodies), her consent and the scene's ask / play / stop / skip |
| `src/sdf.hpp`, `src/sdf.cpp` | The shapes (ellipsoids, rounded cones, rounded boxes), blended smoothly |
| `src/mesher.hpp`, `src/mesher.cpp` | Turns the shapes into a closed triangle mesh (surface nets on a sparse grid, in parallel) |
| `tests/tests.cpp` | Table and preset checks, the adult-only limits on every range corner and 300 random bodies, a closed mesh with no cracks, the same mesh with any number of threads, the intimacy rules |
| `tools/char_mesh.cpp` | Builds one body from the command line and writes it as a binary mesh, with timings |

Units are centimeters and the axes are Unreal's: X forward (the character faces +X), Y to the side,
Z up, feet on Z = 0. Triangles are wound so that (v1 - v0) x (v2 - v0) points out of the body;
the Unreal stage swaps two corners because Unreal draws the opposite side.

## The browser editor (`web/`)

An editor for the player's character, the Immortal, and for Saelith, that opens in any recent browser,
with no Unreal and no installation. It uses the same slider table and writes the same preset files, so
a character exported here as `immortal.json` or `saelith.json` loads in the Unreal editor from
`Radici/Saved/Characters/`.

| File | What it does |
|---|---|
| `web/index.html` | The page: the choice of character, hair type (or none) and color, beard, eye color and eyelashes, clothes, hats, the body sliders with locks, undo and redo, randomize, before/after, four lights, saved characters, export and import |
| `web/body.js` | A JavaScript version of the presets and the placeholder body, plus the hair types, clothes, hats and eyelashes. For the body the C++ stays the reference: change it first, then this file |
| `web/check.mjs` | Compares the two bodies on eight characters, and checks the adult-only limits and the styles: `node character/web/check.mjs build-character/radici_char_mesh` |
| `web/build.mjs` | Writes `web/dist/character-editor.html`, a single file with everything inside |

Hair types, clothes, hats and eyelashes exist only in the browser for now. The page writes them in the
preset as an extra `style` object, which the C++ reader ignores, so the game still shows the body in
underwear. Sliders marked `hidden` in the table are not shown on the page.

## Build and test

Requirements: CMake 3.20+ and a C++20 compiler (Visual Studio 2022, Xcode 15+, GCC 12+ or Clang 15+).

```sh
cmake -S character -B build-character -DCMAKE_BUILD_TYPE=Release
cmake --build build-character --config Release
ctest --test-dir build-character -C Release --output-on-failure
```

Build one body and time it:

```sh
build-character/radici_char_mesh --params data/character/params.json --character elf --cell 0.5 --threads 8 --out elf.bin
```

## Rules, because Unreal compiles this code too

- No exceptions and no RTTI.
- A local name that hides another (C4456 to C4459 on Visual Studio) is an error, as in Unreal. Don't
  name variables after C library functions (`time`, `index`, `y0`, `j1`...).
- Unreal and Windows define macros such as `check`, `verify`, `ensure`, `TEXT`, `PI`, `DELTA`, `near`,
  `far`, `small` and `interface`: never use those words as names.
- Number formatting and parsing never depend on the system language.
- Each `src/*.cpp` is compiled separately in Unreal (no unity build), so file-local helpers stay in
  anonymous namespaces.
