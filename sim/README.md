# Radici simulation core (`sim/`)

Engine-independent C++20 library that simulates Radici's world. Unreal Engine 5 will wrap it later as the
`Source/RadiciSim` module; the simulation never depends on rendering, so it can run headless, be unit-tested
and fast-forward centuries.

It covers **era 1, the Band** ([docs/eras/era-1-band.md](../docs/eras/era-1-band.md)) and **era 2, Tribes &
Villages** ([docs/eras/era-2-tribes-and-villages.md](../docs/eras/era-2-tribes-and-villages.md)), with the
personal story up to the engagement and "Start at…" chapters. Every individual is simulated at full detail.

## What is in it

| File | What it does |
|---|---|
| `include/radici/sim/core.hpp` | Q16.16 fixed-point math, stateless PCG32 random streams, ids, time (1 tick = 1 in-game hour) |
| `include/radici/sim/genome.hpp`, `src/genome.cpp` | 64-gene genome, inheritance with mutation, personality from genes + upbringing |
| `include/radici/sim/culture.hpp`, `src/culture.cpp` | Memes (techniques, words, beliefs, norms, stories), their variants and lineage, the era 1 discovery table |
| `include/radici/sim/simulation.hpp`, `src/simulation.cpp` | Population (struct-of-arrays), bands, needs, learning, emergent discovery, taboos, pairing, births, deaths, band splits, fire, neighbour contact, player influence |
| `src/villages.cpp` | Era 2: the Transition crisis, settling, food stores and famine, rites, tension, raids, wars, peace, mediation |
| `include/radici/sim/story.hpp`, `src/story.cpp` | The personal story: Bond, Moments from the Meeting to the engagement, consent, abuse and leaving |
| `include/radici/sim/autopilot.hpp`, `src/autopilot.cpp` | A gentle stand-in Immortal for balancing and for generating chapter starts |
| `include/radici/sim/chapters.hpp`, `src/chapters.cpp` | "Start at…": build a world right before a key event |
| `src/save.cpp` | `RDCS` versioned binary saves with a chunk table and per-chunk migrations |
| `tests/tests.cpp` | Unit tests, determinism tests, save/load round trip, century-long soak tests |
| `tools/headless.cpp` | Balancing runner: plays many seeded worlds and reports when each idea appears |

### How the simulation works, in short

- Each in-game day every Life feels **needs** (hunger, warmth, safety, belonging) from the season, the climate,
  crowding and what the band knows.
- Lives **learn** memes from kin, mates, band members and, during contact, neighbours. Every copy loses a little
  fidelity; words and norms can fork into variants, which then compete for minds.
- **Discoveries** emerge when a curious, capable mind meets the right conditions, materials and a pressing need.
  Several routes can lead to the same idea (fire from lightning, or from a gift of the Immortal).
- Ideas **die** with their carriers or fade when unused. Fire can go out and must be found or made again.
- Shared bad memories (a poisoning) turn into **taboos**, sometimes blaming the wrong food.
- Crowded bands **split**; pushing the band too hard (Strain) can split it too.

## Build and test

Requirements: CMake 3.20+ and a C++20 compiler (Visual Studio 2022, Xcode 15+, GCC 12+ or Clang 15+).

```sh
cmake -S sim -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

## Balancing runner

```sh
build/radici_headless --runs 10 --years 300            # the band left alone
build/radici_headless --runs 10 --years 300 --assist   # with a light-touch Immortal
build/radici_headless --runs 1 --years 100 --verbose   # read one history, discovery by discovery
build/radici_headless --chapter engagement --runs 5    # generate "Start at…" worlds and time them
```

## Rules for changing the simulation

- No `float`/`double` in anything that drives a decision. Use `Fixed`.
- Every random draw comes from `stream(seed, system, entity, tick)`; never keep RNG state.
- If you change a save layout, bump that chunk's version in `save.cpp` and add a migration step.
- An intended change to the simulation changes the golden hash in `tests/tests.cpp`; update it in the same commit.
