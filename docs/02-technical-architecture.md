# Radici — Technical Architecture

Version 0.1 · 2026-11-28

Goal: simulate thousands of individuals (and, later, billions of people across thousands of star systems) at sustainable performance, alongside photoreal 3D on an RTX 4090 and acceptable fidelity on PS5 / Xbox Series X|S / Apple Silicon Macs.

---

## 1. Engine choice: Unreal Engine 5

**Recommendation: Unreal Engine 5 (latest 5.x release), C++.**

Why:
- **Fidelity**: Lumen (dynamic global illumination), Nanite (film-quality geometry), Virtual Shadow Maps, hardware ray tracing, path-traced photo mode. This is the closest to "best graphics possible" on a 4090.
- **Characters**: Unreal provides the building blocks for top-quality characters: strand hair (Groom), layered materials (Substrate), film-quality deformation (ML Deformer), Control Rig, and GPU morph targets. **Decision: we build our own original base character instead of using MetaHuman.** Reasons: (1) to our knowledge, MetaHuman Creator is a tool developers use inside the Unreal Editor, not a character creator that ships in the game for players, so the in-game editor with hundreds of sliders has to be built by us in any case; (2) a base designed from day one for editing at runtime lets the sliders, the direct sculpt and the photo-to-character AI all work in one parameter space we control; (3) it keeps "all original" literally true, base mesh included; (4) a player-facing creator doesn't depend on a third-party license. The cost is more art work in Phase 1 (base meshes, morph library, expression set). Details in Section 12.
- **Crowds**: the **Mass Entity** framework (ECS) renders and moves thousands of agents; combined with animation sharing and Nanite skeletal meshes, it handles large battles.
- **World scale**: World Partition, Large World Coordinates (double precision) and PCG (procedural content generation) fit a procedural planet.
- **Platforms**: Steam on Windows and macOS for now (decided 2026-11-28). The same codebase can add PS5 and Xbox later if wanted.
- **Cost**: free to use; 5% royalty applies only to gross revenue above $1M per product. A free game with no revenue owes nothing.

Alternatives considered: Unity (good, weaker out-of-the-box photorealism and more licensing uncertainty), Godot (great for prototypes, not for this fidelity target), web/Three.js (fast to iterate, far from the graphics target). Decision: go straight to Unreal; no web prototype.

### What Riccardo must install (Windows PC)

The exact, current list with versions and install order is in [tools-list.md](tools-list.md). The table below is the overview.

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
| **Python 3.11+** with **PyTorch (CUDA)** and **ONNX** | Training the photo-to-character model on the 4090 (Section 12.5); development only | Free |
| **Node.js** (already installed) | Content-pipeline scripts (character roster, data validation) | Free |

On **macOS** builds: a Mac with Apple Silicon and **Xcode**. **Consoles** are deferred (Steam only for now). If they are added later: register as a developer with Sony (PlayStation Partners) and Microsoft (ID@Xbox); they provide the SDKs and dev kits under NDA, which cannot be installed without approval.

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
├── character/              engine-independent C++20 character core: sliders, presets, limits, the body and the hair they make (radici::character)
├── data/                   content tables: memes, discoveries, characters, moments, missions (JSON/CSV → baked)
│   └── character/          the character editor's slider table (params.json)
├── tools/                  Node.js / Python content pipeline scripts (tools/missions: mission rule checker)
└── Radici/                 Unreal project (Radici.uproject)
    └── Source/
        ├── Radici/         game module (gameplay, UI, camera, combat); for now it also compiles character/
        ├── RadiciSim/      thin UE wrapper over sim/ (threads, UObject bridges, Mass integration)
        └── RadiciEditor/   editor tooling (data import, debug views)
```

For now the `Radici` module compiles the character core's sources directly, one small wrapper file per source (`Source/Radici/CharacterCore*.cpp`), so the core needs no export macros; the cores can move into their own modules when `RadiciSim` arrives.

**Key principle: the simulation does not depend on Unreal.** It is a plain C++ library that runs headless, is unit-tested and can fast-forward thousands of years in a test. Unreal reads its state for rendering and sends player commands into it. This gives determinism, testability, faster iteration and an easier future multiplayer.

---

## 3. Simulation clock

- **Canonical tick = 1 in-game hour.**
- Simulation runs on worker threads, decoupled from the render frame. The game thread reads a double-buffered **snapshot** of the state each frame (no locks during rendering).
- Time speeds map to ticks per real second; at high speeds the scheduler skips nothing: it runs lower tiers less often (see below), which is what makes centuries per minute possible.
- **Determinism**: the same seed + the same player command log reproduces the same history.
  - RNG: **PCG32**. Streams are stateless and seeded by a **chained** hash: `h = splitmix64(worldSeed); h = splitmix64(h ^ systemId); h = splitmix64(h ^ entityId); h = splitmix64(h ^ tick); rng = PCG32(h)`. Chaining matters: a single XOR of all inputs is symmetric, so swapped values (entity 5 at tick 7 vs. entity 7 at tick 5) would get the same stream. Evaluation order does not affect results, which also makes parallelism safe. Implemented in `sim/include/radici/sim/core.hpp`, with a test for the swap case.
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
- Lives stored in **struct-of-arrays** (SoA) per tier for cache efficiency and SIMD: genome block (64 genes, each a `uint16` in Q0.16), personality (8 × int8), needs, position/region, belief vector (sparse: top-N memes with conviction), relationship list (sparse, capped ~32 per Life, decaying), memory ring buffer (~16 salient memories, each a small struct referencing event ids).
- Approximate cost: **~1–2 KB per full Life** → 50,000 Lives ≈ 100 MB. Fine on PC, tight but workable on console with lower T1 caps.
- IDs: `LifeId` 64-bit, never reused. `MemeId`, `DiscoveryId`, `CharacterId` 32-bit content ids from data tables.

### Systems (ECS-style passes)
Each tick, systems run as parallel jobs over the arrays in a fixed order: Needs → Health/Disease → Behaviour/Work → Social (relationships, meme transmission) → Reproduction/Death → Migration → Discovery → Conflict → Chronicle. Each system is a pure function of the previous state + RNG streams + commands, writing into the next buffer.

### Performance targets
| Platform | T0 agents | T1 Lives | Sim cost per frame |
|---|---|---|---|
| RTX 4090 PC (16+ cores) | 2,000 | 50,000 | ≤ 4 ms on worker threads |
| PS5 / Xbox Series X (if consoles are added later) | 800 | 15,000 | ≤ 4 ms |
| Xbox Series S (if consoles are added later) | 400 | 8,000 | ≤ 4 ms |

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
  - Chunk table: one chunk per system (`WRLD` world, `LIFE` lives, `MEME` memes, `EVNT` events and Chronicle), split by region later for lazy loading. Each chunk has its own version number and a compression flag for **zstd** (reserved, off until the Unreal build provides zstd).
  - RNG state is **not stored** (stateless streams derive from seed + tick).
  - Content references by id (memes, discoveries, characters), so saves stay valid when content is added.
- **Migration**: a function per version step (`v3 → v4`) runs on load; old saves keep working through Early Access.
- **Lazy loading**: only the player's current region chunks and the global aggregates load at start; others stream on demand.
- **Autosave**: rolling 3 slots + era-start saves that are never overwritten (the player can revisit any era start).
- **Replay**: optionally store the player command log; with determinism, a run can be replayed or debugged exactly.
- **Size targets**: < 200 MB for a late-game save on PC, < 100 MB on console.
- **Cloud**: Steam Cloud (console cloud saves only if consoles are added later).
- **Cultural Fossils**: exported at run end as a separate small file (< 5 MB): History Book, culture summary, genome averages, architecture/language seeds.

## 11. Tooling and testing

- `sim/tests`: unit tests per system + **long-run soak tests** (simulate 50,000 years headless, check invariants: population conservation, no NaNs, deterministic hash per 1,000 ticks).
- **Determinism test**: run the same seed twice, on Windows and macOS, compare state hashes.
- Debug views in Unreal: tier map overlay, meme spread heatmap, discovery candidate list per settlement.
- CI: GitHub Actions builds and tests `sim/` and `character/` on Windows, macOS and Linux on every PR. Full Unreal builds run locally (they are too heavy for free CI).
- **Missions** (`docs/05-missions.md`): `tools/missions/check_missions.py` checks every mission list in `data/missions/` (each mission's budget ≤ 25 minutes under the 30-minute cap, film lengths, variety rules V1–V6) and `.github/workflows/missions.yml` runs it on every PR. At runtime the **Mission Director** lives in the `Radici` game module: it reads simulation hooks from `RadiciSim`, fills mission templates with real Lives and places, applies the variety rules, and saves its history (missions played, templates used) in the save file and, for rule V8, in a small per-machine record. Mission length telemetry is local and opt-in.

## 12. Character editor (first feature)

Design: design doc Section 9. This section is how it's built.

### 12.1 Base characters (original)
- Two human base bodies (feminine and masculine) that share **one topology and one skeleton**, so any blend between them works. The elf is a set of extra layers on the feminine base, on the same topology, so every slider, expression and garment transfers to her.
- Sculpted in Blender from anatomy references and from photo or scan sessions the team does itself, with written consent from the people involved. No third-party base meshes.
- Complete base bodies with underwear as a separate clothing layer, so the same sliders drive the body in every scene. Nudity is rendered only in intimate scenes set to Explicit (design doc 3.7 and 9.1). The hidden intimate sliders (Ctrl+S: breast size, penis size; design doc 9.1) drive morph targets of the nude body; sliders marked `nude_only` in the table don't touch the body in underwear. The `fromPhoto` block applies at every level.
- Quality benchmark: the realism of MetaHuman-class characters, achieved with our own assets.

### 12.2 How a slider becomes a shape
Each slider is a row in a data table (`data/character/params.json`): id, region, range, default, symmetric pair, and its mapping to one or more of:
- **Morph targets** (blend shapes) for shape (nose bridge, cheek fullness, fat and muscle). About 300 sliders drive roughly 400–600 morph targets.
- **Proportion bones** (scale and offset on helper bones) for lengths and sizes (height, limb segments, hand size). Animation retargets automatically to the new proportions.
- **Material parameters** for colors and detail layers (skin tone, freckles, iris color, scars).
- **Correctives**: extra shapes that fix joints and creases at extreme values, plus Unreal's **ML Deformer** trained on our own muscle and fat simulation for film-quality deformation of shoulders, hips and knees.

Direct sculpt is a solver on top: the drag of a point on the surface is converted into the slider changes that best reproduce it, within the slider ranges.

When the player confirms, the character is **baked**: morphs and proportions are collapsed into a single mesh with its LODs and textures. In game the character costs the same as any other mesh. Evaluate Unreal's **Mutable** (Customizable Object) plugin for this runtime mesh and texture generation before writing our own.

### 12.3 Face animation, skin, eyes, hair
- **Expressions**: a FACS-based set of about 120–150 expression shapes authored on the base, stored as differences from the neutral face, so they work on every edited face. Lip sync from the voice recordings.
- **Skin**: layered Substrate material. The color comes from the tone and undertone parameters; freckles, moles, scars, tattoos and makeup are layers composited at runtime into one texture set; pores and wrinkles as detail normal maps; subsurface scattering for realistic light through the skin.
- **Eyes**: a dedicated eye shader with a parametric iris (two color rings, gradient, pattern, limbal ring, elf luminosity).
- **Hair**: a library of original strand-hair grooms with length, curl and color parameters; hair cards for consoles and distant LODs.
- **Clothing fit**: garments are authored on the base and follow the body through the same morphs and proportion bones, with a wrap deformer for extreme shapes.

### 12.4 Presets and the son
- Preset file: JSON with a schema version, slider values, hair id, colors, and a `fromPhoto` flag. Validated against the slider ranges, including the adult-only limits.
- The `fromPhoto` flag is permanent: editing never clears it, the Workshop uploader refuses such presets, and the scene system always replaces intimate scenes with a time skip when either character has it (design doc 3.7). Covered by automated tests.
- The son is generated by blending both parents' sliders with genetic rules (design doc 9.8).
- The same system makes all named characters and ordinary people, at lower detail, so the 400 authored characters cost no separate character technology.

### 12.6 Where the editor is now: characters made by the code
The editor works before the sculpted art exists. Until then the code makes both characters from the sliders, and the creation screen and the missions share that code, so the Immortal looks the same in both.
- `character/` (plain C++, tested on Windows, macOS and Linux): the slider table (`data/character/params.json`, 52 sliders in 9 groups; ranges per character hold the adult-only limits; sliders marked `hidden` appear only after Ctrl+S), presets in the 12.4 format, randomize, and a check of the generated proportions (head ratio, leg ratio, height) that the tests run on every range corner and on 300 random bodies.
- The body: about 80 simple shapes (ellipsoids, rounded cones and boxes) placed and sized by the sliders and blended smoothly, then meshed into a closed surface (surface nets). For the game the head gets a finer grid of its own, and every point of the skin a color: flushed cheeks, lips, the shade of the lids, the roots of hair and beard.
- Hair, beard, brows and lashes: thousands of separate ribbons that start on the skin, follow the head, fall with their weight and stay out of the body and the clothes. Their places do not change with the sliders, so nothing jumps while one moves.
- `Radici/`: the editor screen in Unreal. A Slate panel with the character switch, name, sliders, randomize, reset, save, load, start story and the content settings; a studio with earth, a dark wall, a sun, a sky and a light from behind, at an exposure that never changes; the character on a turntable, in the skin, eye, hair, hide and fur materials of the missions. Hands, feet and clothes are cut in C++ around whatever body the sliders make (the Immortal's tunic and fur, Saelith's dress and cape), and the puppet that walks him through the missions lets both stand at ease here.
- Speed: a figure is made on other threads, so the screen never waits. While a slider moves the editor shows drafts (1.2 cm between the points, 0.6 cm on the face, one lock of hair in four, all of the fur); when it rests, the fine one (0.6 and 0.22 cm). What only turns with the head is a mesh of its own, so most of the points need no work on each frame.
- `character/intimacy.hpp`: the rules for intimate scenes, kept engine-free so the tests hold them: content level (Off / Fade to black / Explicit, Explicit only after the 18+ confirmation), when Ctrl+S may show the hidden sliders, when the Ctrl+D shortcut may open a scene (story started, Explicit, no `fromPhoto` mark, the Immortal and the elf, adult proportions), and the scene itself (she is asked first; it plays only on her yes; either can stop; skip always works). Her answer is a stand-in until her AI exists. In the editor, "Start story" saves both characters and locks the sliders, and a card on the stage shows the scene's state; the scene itself is not built yet. The content settings live in memory only for now.
- Keyboard: Ctrl+S and Ctrl+D are caught by the editor panel before any text box. Try them in a Standalone game or a packaged build: inside the Unreal Editor, Ctrl+S may be taken by the editor's own Save.
- What changes later: the sculpted base bodies with morph targets and proportion bones (12.1, 12.2) replace the shape generator, and the layered skin, the eye shader and the grooms (12.3) replace today's simple materials and ribbons. The slider table, presets, limits and their tests stay.

### 12.5 From a photo: how the AI works
1. **Training data, all synthetic and original**: generate 1–5 million random characters from our own sliders and render them in Unreal with random lighting, camera angle, expression, hair and background. The labels are the known slider values. No photos of real people are scraped or bought.
2. **Model**: an image network that predicts the face slider values from a photo, plus a short refinement loop (render the guess, compare facial landmarks and outline with the photo, adjust). Skin tone and eye color are measured from the photo after white-balance correction.
3. **Testing on real faces**: a small private test set of photos from people who gave written consent, never published.
4. **Licenses**: many academic face-reconstruction models and 3D face models are licensed for non-commercial research only. Use only models we train ourselves or that have a license that clearly allows use in a distributed game.
5. **In the game**: the model is exported to ONNX and runs on the player's GPU through Unreal's **Neural Network Engine (NNE)**. Expected size 100–300 MB, a few seconds on an RTX 4090.
6. **Age check**: a small on-device age-estimation model with a conservative threshold refuses faces that may be under 18.
7. **Privacy in code**: the photo is read into memory and never written to disk; the buffer is cleared after the fit; this code path makes no network calls (enforced by an automated test); only slider values are saved; the Workshop uploader refuses presets with `fromPhoto` set.
8. **Training hardware**: a single RTX 4090 trains a model of this kind in days. Tools: Python and PyTorch with CUDA (development only, not shipped).
