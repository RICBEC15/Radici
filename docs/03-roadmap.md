# Radici — Roadmap

Version 0.1 · 2026-11-28

The roadmap is organized in **phases**, each ending in a playable milestone. Durations are honest estimates for a very small team (Riccardo + AI assistance + a few contracted artists, animators, composer and voice actors). Without outside help on art, audio and voice, multiply the art-heavy phases by 2–3.

The **400 authored characters** (`04-characters.md`) are produced in step with the eras: each era phase delivers its 50 characters as data, models, voices and event chains.

---

## Phase 0 — Pre-production (now)
- ✅ Design document, technical architecture, roadmap, character roster.
- Per-era detailed specs in `docs/eras/` (Era 1 spec in progress).
- ✅ Mission structure (`05-missions.md`, decided 2026-12-07): missions of at most 30 minutes, archetypes, variety rules, films; Era 1 opening as 29 missions; mission checker in CI.
- Create the repository, Unreal project skeleton, Git LFS, CI for `sim/`.
- Install the toolchain (architecture doc, Section 1).
- **Exit criteria**: repo builds an empty Unreal project and runs `sim/` unit tests in CI.

## Phase 1 — Character editors (first feature) · ~6–8 months
Priority decided by Riccardo: the Immortal and elf editors come first.
- Original base characters (feminine and masculine, one topology and skeleton) and the elf layers, sculpted in Blender as complete bodies with underwear as a clothing layer (needed later for the explicit intimate scenes).
- Slider system: ~120 body and ~180 face sliders (design doc 9.2–9.4), morph targets, proportion bones, correctives, ML Deformer.
- Direct sculpt (drag on the face or body).
- Skin, eyes and hair: layered skin material, parametric iris, strand-hair library.
- Expression set (FACS) and expression preview.
- Presets, randomize, undo/redo, save/load/share JSON presets, adult-only limits.
- Editor screens with final-quality lighting (Lumen, path-traced preview).
- Son inheritance generator (prototype).
- **Characters delivered**: C001 Saelith (default look), C002 Aren (generator), the Immortal's default presets.
- **Exit criteria**: a player can build an Immortal and an elf with every slider, save them, and see them in a lit scene on a 4090 at 60 fps.

## Phase 1b — Create from a photo · ~3–4 months (parallel with Phase 3)
- Synthetic training data rendered from our own sliders; photo-to-slider model; refinement loop.
- On-device inference through Unreal NNE; age check; consent screen; no storage, no network (design doc 9.6–9.7).
- Private test set of consented real photos; legal check of the consent text.
- **Exit criteria**: a front photo gives a recognizable face in under 10 seconds on a 4090, with nothing written to disk.
- **Ships with**: EA 0.1 if ready, otherwise the first update after it.

## Phase 2 — Simulation core · ~4–6 months (parallel with Phase 1)
- `sim/` core: tick scheduler, LOD tiers T0–T3, SoA Lives, genome, personality, needs, relationships, memories.
- Meme engine, discovery engine, climate-lite, ecosystems-lite.
- Save format v1, determinism tests, 50,000-year soak test.
- UE bridge (`RadiciSim`), Mass integration for T0 agents.
- Simulation hooks for the Mission Director (`05-missions.md` §6): the simulation raises hooks (idea dying, famine coming, character conditions met) that missions can be built on.
- **Exit criteria**: 2,000 T0 agents + 50,000 T1 Lives at ≤ 4 ms/frame on the 4090 PC.

## Phase 3 — Era 1 vertical slice · ~6–9 months
- Procedural starting region, the Band (~50–200 Lives), fire, tools, first words, taboos.
- Personal play: walking, gathering, 3D combat (melee, thrown weapons), predators.
- Influence actions: Inspire, Teach, Migrate, Calm, Provoke.
- Strategic zoom from third person to region.
- **Mission Director** (first version): hooks → missions, Interlude with mission choice, checkpoints, rules V1–V8, telemetry of real mission length.
- The Era 1 opening as missions and films (`data/missions/era1-opening.json`), then the rest of the era's ~117 missions.
- **The meeting with the elf** (~hour 3) and first trust Moments.
- **Characters delivered**: C001–C050 (Era 1 roster).
- **Exit criteria**: 10–15 hours of play from the editors through the meeting with the elf (~hour 3) and the first trust Moments, internally playtested; every mission's 90th-percentile length ≤ 30 minutes; fewer than 1 tester in 10 reports a repeated-feeling mission.

## Phase 4 — Early Access 0.1: "The Band" · ~3 months
- Era 1 complete (~40 h of content: ~117 missions of at most 30 minutes plus films), polish, accessibility, Steam integration (achievements, cloud saves).
- Steam page, trailer, Next Fest demo.
- **Release**: free Early Access on Steam (Windows).

## Phase 5 — EA 0.2: "Tribes & Villages" (Era 2) · ~8–10 months
- Agriculture, property, rites, villages, first wars and battles with hundreds of visible fighters.
- Courtship and engagement Moments.
- First Intimacy Moments (design doc 3.7) with the three levels (Explicit / Fade to black / Off): consent logic in her AI, 18+ confirmation and level choice at first launch, skip, and the block for characters made from a photo (automated tests). The editor already has the rules for the hidden Ctrl+S sliders and the Ctrl+D shortcut (design doc 3.7 and 9.1); the scenes themselves and the nude body morphs for breast and penis size arrive here.
- Steam content survey updated to "Adult Only Sexual Content" with this update; Valve review; check Steam's current adult-content rules first.
- Content notice at game start (violence, sexual content, death of a child).

## Phase 6 — EA 0.3: "Kingdoms & Empires" (Era 3) · ~10–12 months
- Writing, law, religion, trade, cities, empire-scale strategic view.
- The wedding; the home that persists.
- AI civilizations at T3.
- **Characters**: C101–C150.
- **Platform**: macOS build added.

## Phase 7 — EA 0.4: "Age of Ideas" (Era 4) · ~10–12 months
- Philosophy, science, navigation, revolutions, printing, continents.
- **Aren**: birth and childhood Moments.
- **Characters**: C151–C200.

## Phase 8 — EA 0.5: "Industry & Network" (Era 5) · ~12 months
- Machines, energy, communication, environmental crisis; planet-wide industry.
- **The alien attack** (fixed), the funeral, grief systems, the first clue.
- Content warning system and options.
- **Characters**: C201–C250.

## Phase 9 — EA 0.6: "Global Era" (Era 6) · ~12 months
- AI, biotech, ethics, collapse risk; existential-risk events.
- ARIA; decoding the signal; the seed-memory.
- Optional in-game LLM dialogue (PC) via embedded llama.cpp, with template fallback.
- **Characters**: C251–C300.

## Phase 10 — EA 0.7: "Planetary Expansion" (Era 7) · ~12–14 months
- Orbit, Moon, Mars, terraforming, asteroid mining, generation ships; T4 colonies with light-lag.
- Delegation gameplay: governors and charters.
- Cosmic speciation (first stage).
- **Characters**: C301–C350.

## Phase 11 — EA 0.8: "Galactic Era" (Era 8) · ~14–18 months
- Procedural galaxy, FTL routes (warp, portals, jump, ancient nodes), alien civilizations.
- The unknown planet and **the resurrection**; all five Destinies.
- Cultural Fossils (local).
- **Characters**: C351–C400.

## Phase 12 — 1.0 full release · ~6 months
- Balancing across the full 500+ hours (~575 planned, ~1,700 missions; soak bot checks the variety rules over thousands of runs), performance passes, bug fixing, localization-ready text (English only at launch).
- Steam 1.0 (Windows + macOS), still free.

## Phase 13 — Consoles (deferred) · ~6–9 months, only if added later
Steam only for now (decided 2026-11-28). If consoles are added later:
- Apply to PlayStation Partners and ID@Xbox.
- Console-specific simulation caps, controller-first UI, certification.
- Consoles would need a separate version without the Explicit level; expect platform content review.
- PS5 and Xbox Series X|S releases, free.

## Phase 14 — Post-launch (optional)
- Online Fossil exchange (opt-in, moderated): other players' civilizations as ruins and aliens.
- Steam Workshop: editor presets, mods.
- "Beyond the galaxy" sandbox expansions (free).
- Multiplayer research: shared planet, then shared galaxy.

---

## Timeline summary

| Milestone | Cumulative (estimate) |
|---|---|
| Editors done | ~8 months |
| Create from a photo | ~1 year |
| EA 0.1 (Era 1) | ~1.5–2 years |
| EA 0.4 (Era 4) | ~4.5 years |
| EA 0.8 (Era 8) | ~9 years |
| 1.0 | ~9.5 years |
| Consoles | deferred (Steam only for now) |

These numbers are long because the scope is very large. Ways to shorten them:
1. Bring in contract artists, an animator and a composer from Phase 3.
2. Use procedural generation aggressively (architecture, terrain, flora, crowds, faces of ordinary people).
3. Release each era in a smaller first version and deepen it later in Early Access.
4. Reduce authored content per era (e.g. 30 characters instead of 50) for the first pass, then add the rest in updates.

## Character production pipeline (per character)
1. **Data**: id, name, role, appearance seed, personality, goals, relationships, appearance conditions (`data/characters/Cxxx.json`).
2. **Writing**: backstory, 1–3 event chains, dialogue; first drafts can be generated with Ollama locally, then edited by hand.
3. **Look**: generated from the editor's parametric system (same tech as the player editors) plus unique clothing and props.
4. **Voice**: core and major characters fully voiced; others use bark sets.
5. **Integration and test**: conditions verified in soak tests (does the character appear in ≥ 30% of runs where intended?).

Per era: ~50 characters ≈ 6–10 weeks of content work inside the era phase.

## Mission production (per era, `05-missions.md`)
Each era phase delivers its missions as data in `data/missions/`, checked by `tools/missions/check_missions.py` in CI:
- ~30 story missions and ~1 hour of films (12–16 films),
- ~55–75 character missions (the era's 50 characters, 1–3 each),
- ~20 era turning points,
- systemic templates for the rest (at least 4 options per slot, 2 twists, 2 endings each),
- at least 8 new verbs (mechanics) for the era.
