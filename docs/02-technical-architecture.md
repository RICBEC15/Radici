# Radici — Technical Architecture

Version 0.1 · 2026-11-28

Goal: simulate thousands of individuals (and, later, billions of people across thousands of star systems) at sustainable performance, alongside photoreal 3D on an RTX 4090 and acceptable fidelity on PS5 / Xbox Series X|S / Apple Silicon Macs.

---

## 1. Engine choice: Unreal Engine 5

**Recommendation: Unreal Engine 5 (latest 5.x release), C++.**

Why:
- **Fidelity**: Lumen (dynamic global illumination), Nanite (film-quality geometry), Virtual Shadow Maps, hardware ray tracing, path-traced photo mode. This is the closest to "best graphics possible" on a 4090.
- **Characters**: the MetaHuman framework and the Groom hair system give a production-grade base for the Immortal / elf editors. One honest caveat on "all original": MetaHuman's base mesh, rig and texture library come from Epic. The faces and bodies you build with it are your own designs, but the underlying base is not. If "all original" must include the base, we build our own parametric body in Blender instead (several extra months in Phase 1). Recommendation: use MetaHuman for the editors and keep everything else (props, environments, creatures, clothing, animation) original.
- **Crowds**: the **Mass Entity** framework (ECS) renders and moves thousands of agents; combined with animation sharing and Nanite skeletal meshes, it handles large battles.
- **World scale**: World Partition, Large World Coordinates (double precision) and PCG (procedural content generation) fit a procedural planet.
- **Platforms**: one codebase for Windows, macOS, PS5 and Xbox.
- **Cost**: free to use; 5% royalty applies only to gross revenue above $1M per product. A free game with no revenue owes nothing.

Alternatives considered: Unity (good, weaker out-of-the-box photorealism and more licensing uncertainty), Godot (great for prototypes, not for this fidelity target), web/Three.js (fast to iterate, far from the graphics target). Decision: go straight to Unreal; no web prototype.

### What Riccardo must install (Windows PC)

| Software | Why | Cost |
|---|---|---|
| **Epic Games Launcher** → **Unreal Engine 5 (latest 5.x)** | The engine | Free |
| **Visual Studio Community** (the version recommended in the release notes of your Unreal version; VS 2022 for most 5.x releases) with workloads "Game development with C++" and "Desktop development with C++" (include the Windows SDK and the Unreal Engine installer component) | Compiling C++ for Unreal | Free |
| **Git for Windows** + **Git LFS** | Version control; LFS for large binary assets | Free |
| **GitHub Desktop** (optional) | Easier commits if you prefer clicking | Free |
| **CMake** (3.28+) | Building the standalone simulation core and its tests | Free |
| **Blender** (latest) | Original 3D modeling, sculpting, rigging | Free |
| **Krita** | Original textures, concept art | Free |
| **Material Maker** + **ArmorPaint** (or **Substance 3D Painter**, paid industry standard) | Original materials and texture painting (no Quixel/Megascans, since assets must be original) | Free–paid |
| **Reaper** or **Audacity** | Sound and voice editing | Free / cheap |
| **Ollama** (already installed) | Development-time text generation (see Section 9) | Free |
| **Node.js** (already installed) | Content-pipeline scripts (character roster, data validation) | Free |

On **macOS** builds: a Mac with Apple Silicon and **Xcode**. On **consoles**: register as a developer with Sony (PlayStation Partners) and Microsoft (ID@Xbox); they provide the SDKs and dev kits under NDA, which cannot be installed without approval.

Hardware note: 64 GB RAM and a fast NVMe SSD (≥2 TB) are strongly recommended for Unreal with Nanite assets.

---

## 2. High-level structure

```
radici/
├── docs/                   design, architecture, roadmap, characters, per-era specs (docs/eras/)
├── sim/                    engine-independent C++20 simulation core (CMake, namespace radici::sim)
│   ├── include/radici/sim/
│   ├── src/
│   └── tests/
├── data/                   content tables: memes, discoveries, characters, moments (JSON/CSV → baked)
├── tools/                  Node.js / Python content pipeline scripts
└── Radici/                 Unreal project (Radici.uproject)
    └── Source/
        ├── Radici/         game module (gameplay, UI, camera, combat)
        ├── RadiciSim/      thin UE wrapper over sim/ (threads, UObject bridges, Mass integration)
        └── RadiciEditor/   editor tooling (data import, debug views)
```

**Key principle: the simulation does not depend on Unreal.** It is a plain C++ library that runs headless, is unit-tested and can fast-forward thousands of years in a test. Unreal reads its state for rendering and sends player commands into it. This gives determinism, testability, faster iteration and an easier future multiplayer.

---

## 3. Simulation clock

- **Canonical tick = 1 in-game hour.**
- Simulation runs on worker threads, decoupled from the render frame. The game thread reads a double-buffered **snapshot** of the state each frame (no locks during rendering).
- Time speeds map to ticks per real second; at high speeds the scheduler skips nothing: it runs lower tiers less often (see below), which is what makes centuries per minute possible.
- **Determinism**: the same seed + the same player command log reproduces the same history.
  - RNG: **PCG32**. Streams are stateless: `rng = PCG32(splitmix64(worldSeed ^ systemId ^ entityId ^ tick))`. Evaluation order does not affect results, which also makes parallelism safe.
  - Decision-driving state uses integers or fixed-point (**Q16.16**). Floating point is allowed for rendering-only values.

---

## 4. Levels of detail (LOD tiers)

The player can only look closely at a small part of the world. The simulation spends detail where the player looks and uses statistics everywhere else.

| Tier | Where | Representation | Update period | Typical count |
|---|---|---|---|---|
| **T0 Embodied** | Within view of the Immortal (~1–2 km) | Full **Lives** + Unreal Mass agents (movement, animation, combat at frame rate) | every tick (1 h) + frame-rate behaviour | 200–2,000 |
| **T1 Local** | Same region | Full Lives (no actors) | every 24 ticks (1 day) | 5,000–50,000 |
| **T2 Regional** | Rest of the player's civilization | **Cohorts** per settlement: buckets by age band × sex × culture, with trait distributions (mean/variance), meme prevalence, named Lives kept individually | every 720 ticks (30 days) | thousands of settlements |
| **T3 Distant** | Other continents, AI civilizations far away | **Polity aggregates**: population, economy, meme vector, military, tech set | every 8,760 ticks (1 year) | hundreds of polities |
| **T4 Colonial** | Era 7–8: other planets/systems | **System aggregates** with governors and charters; messages travel with light-lag (or FTL delay) | yearly to per-decade | thousands of systems |

### Promotion and demotion
- **Promotion (T2 → T1 → T0)**: when the player approaches, Lives are instantiated from cohort distributions with seeded RNG. Named and notable Lives are always stored individually, so the people you met are the same when you come back.
- **Demotion (T0 → T1 → T2)**: when the player leaves, anonymous Lives fold back into cohort statistics (their memes, genes and relationships contribute to distributions). Notable Lives (named characters, anyone with a Chronicle entry, the player's relationships) stay as full records but tick at the slower rate.
- **Consistency budget**: promotion must preserve aggregates (population, meme prevalence, genome means) exactly; individuals are a plausible sample, not a record.
- **Hysteresis**: tiers change only after the player has been away/near for a minimum time, to avoid thrashing at boundaries.

### Data layout
- Lives stored in **struct-of-arrays** (SoA) per tier for cache efficiency and SIMD: genome block (64 traits packed as bytes), personality (8 × int8), needs, position/region, belief vector (sparse: top-N memes with conviction), relationship list (sparse, capped ~32 per Life, decaying), memory ring buffer (~16 salient memories, each a small struct referencing event ids).
- Approximate cost: **~1–2 KB per full Life** → 50,000 Lives ≈ 100 MB. Fine on PC, tight but workable on console with lower T1 caps.
- IDs: `LifeId` 64-bit, never reused. `MemeId`, `DiscoveryId`, `CharacterId` 32-bit content ids from data tables.

### Systems (ECS-style passes)
Each tick, systems run as parallel jobs over the arrays in a fixed order: Needs → Health/Disease → Behaviour/Work → Social (relationships, meme transmission) → Reproduction/Death → Migration → Discovery → Conflict → Chronicle. Each system is a pure function of the previous state + RNG streams + commands, writing into the next buffer.

### Performance targets
| Platform | T0 agents | T1 Lives | Sim cost per frame |
|---|---|---|---|
| RTX 4090 PC (16+ cores) | 2,000 | 50,000 | ≤ 4 ms on worker threads |
| PS5 / Xbox Series X | 800 | 15,000 | ≤ 4 ms |
| Xbox Series S | 400 | 8,000 | ≤ 4 ms |

---

## 5. Culture engine (memes)

- A **meme** is a content entry (data table) plus runtime variants. Variants are created by mutation: parameterized fields (e.g. a myth's hero, villain, moral, place), ±drift on numeric parameters, or recombination of two memes.
- Transmission is a probability per contact: `p = baseRate × carrierPrestige × receiverOpenness × compatibility(receiver beliefs) × channel`, where the channel grows with eras (speech → writing → print → broadcast → network).
- Per cohort (T2+), memes are tracked as prevalence fractions with the same equations in mean-field form, so behaviour is consistent across tiers.
- **Meme compatibility matrix**: sparse, authored per meme pair or per tag (e.g. `sacred-iron` conflicts with `steel-working`).
- Language: each culture has a procedural language (phoneme set, syllable rules, vocabulary drift). Names, place names and myth titles are generated in that language.

## 6. Discovery engine

- Discoveries are data: `{ id, era, requires: [discoveries], materials: [...], needs: [...], mindThreshold, memeAffinities, baseChance, closes: [...] }`.
- Each settlement (T1/T2) evaluates candidate recipes whose prerequisites are met, then rolls with its seeded stream. Indexing by prerequisites keeps this to tens of candidates per settlement, not thousands.
- A discovery becomes a meme; if all carriers die before it spreads, it's lost and can be **rediscovered** (archaeology loop).

## 7. Galactic scale (Era 7–8)

- The galaxy is generated lazily from a seed: thousands of systems, each with a deterministic generator for stars, planets, ruins and anomalies. Only visited or colonized systems are stored.
- Colonies run at T4: an aggregate model of population, economy, culture vector (distance from the homeworld culture), loyalty and biology drift (cosmic speciation).
- **Information delay**: every order and report is a message with a send time and an arrival time computed from distance and the available FTL route. The player always sees a *stale* picture of distant colonies, which is the core of the delegation gameplay.
- A colony can be promoted to T2/T1 when the Immortal travels there, so the player can walk on any colony world.

## 8. Rendering bridge (Unreal)

- `RadiciSim` module owns the simulation thread(s) and exposes snapshot views.
- T0 Lives map 1:1 to **Mass** entities with LOD'd representation (full skeletal mesh near, vertex-animated instances far, impostors at distance).
- Battles: Mass + animation sharing for thousands of soldiers, ragdoll only for near-camera hits.
- Named characters and story actors (the elf, the son) are regular Actors with full animation, facial animation and dialogue.
- Procedural planet: PCG graphs driven by the sim's terrain, biome and settlement data; World Partition streams cells; settlements grow by rule-based building placement driven by culture's architecture memes.

## 9. Language models (Ollama and alternatives)

### 9.1 Where LLMs help
1. **Development-time content generation (recommended, use Ollama now)**: drafting the 400 character backstories, myth variants, event text, place-name lists, bark lines. Output is reviewed and edited, then stored as data in the repo. Ollama with a strong open model (a recent Llama, Qwen or Mistral-family model that fits a 4090's 24 GB VRAM, e.g. 14B–32B at 4-bit) is ideal for this. A Node.js script in `tools/` calls Ollama's local HTTP API and writes JSON.
2. **In-game, optional, PC only**: dynamic dialogue with ordinary NPCs ("ask anyone about their life"), myth retelling as memes mutate, Chronicle prose. Grounded by the sim: the prompt contains the Life's memories, beliefs and relationships, so the answer reflects the simulation.

### 9.2 Why not ship Ollama itself
Players won't have Ollama installed, and consoles can't run it. For shipping:
- Embed **llama.cpp** directly in the game (C++ library, MIT license) behind an `ITextGenerator` interface. Ship a small model (1–4B parameters, ~1–3 GB) as an **optional download** on PC.
- Always provide a **non-LLM fallback**: grammar/template generators (Tracery-style) driven by the same sim data. Consoles and low-end PCs use the fallback.
- **Never use an LLM for the elf, the son, or any authored story Moment.** Those are written and voice-acted; they must be controlled, consistent and emotionally precise.
- Safety: generated text passes a filter and is constrained by templates and short max lengths; the 18+ rating does not remove the need to keep generated NPC speech on-topic.

## 10. Saves

- **Format**: versioned binary, magic `RDCS`.
  - Header: format version, world seed, current tick, build id, playtime, thumbnail.
  - Chunk table: one chunk per (system, region), each with its own version number and **zstd** compression.
  - RNG state is **not stored** (stateless streams derive from seed + tick).
  - Content references by id (memes, discoveries, characters), so saves stay valid when content is added.
- **Migration**: a function per version step (`v3 → v4`) runs on load; old saves keep working through Early Access.
- **Lazy loading**: only the player's current region chunks and the global aggregates load at start; others stream on demand.
- **Autosave**: rolling 3 slots + era-start saves that are never overwritten (the player can revisit any era start).
- **Replay**: optionally store the player command log; with determinism, a run can be replayed or debugged exactly.
- **Size targets**: < 200 MB for a late-game save on PC, < 100 MB on console.
- **Cloud**: Steam Cloud, PlayStation/Xbox cloud saves.
- **Cultural Fossils**: exported at run end as a separate small file (< 5 MB): History Book, culture summary, genome averages, architecture/language seeds.

## 11. Tooling and testing

- `sim/tests`: unit tests per system + **long-run soak tests** (simulate 50,000 years headless, check invariants: population conservation, no NaNs, deterministic hash per 1,000 ticks).
- **Determinism test**: run the same seed twice, on Windows and macOS, compare state hashes.
- Debug views in Unreal: tier map overlay, meme spread heatmap, discovery candidate list per settlement.
- CI: GitHub Actions builds and tests `sim/` on Windows, macOS and Linux on every PR. Full Unreal builds run locally (they are too heavy for free CI).

## 12. Character editor (first feature)

- Base: MetaHuman parametric body and face (or our own Blender base, see Section 1), extended with custom morph targets for full proportion control (per-segment length and girth), driven by a corrective-blendshape and bone-scale system so clothing and animation still fit.
- Elf: same base with elf morph set (ears, eye luminosity, markings).
- Preset files: JSON of parameters, shareable, validated against ranges.
- Son: parameter blend with genetic rules (see design doc 9.3).
- No genital meshes or nudity, by construction (design doc 3.7).
