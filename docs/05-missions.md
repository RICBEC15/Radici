# Radici — Missions

Version 0.1 · 2026-12-07 · Owner: Riccardo (RICBEC15)

> **Decision (Riccardo, 2026-12-07 and 2026-12-08).** **Story mode lasts 500+ hours** (the target was 1,000+
> until Riccardo lowered it). Those hours are not made of very long missions. They are made of **missions that
> last at most 30 minutes**, that are **almost never repetitive**, plus the game's **films** (cutscenes). With Era 9
> (added 2026-12-16) story mode is about 574 hours in a game of about 635 (§3). This document turns that decision
> into rules, numbers and tools. Where another document disagrees, this one wins for mission length, variety and
> films.

Related: design document §4 (loops), §7 (eras), §11 (duration); roadmap; `docs/eras/`; mission data in
`data/missions/`; the checker in `tools/missions/`.

---

## 1. What counts as what

| Piece | What it is | Length | Counts toward the game's hours |
|---|---|---|---|
| **Mission** | A self-contained piece of play with a goal, a place, people, stakes and an ending. Personal (walking, talking, fighting, crafting) or strategic (compressed time on the map). | **≤ 30 min**, target 15–22 | Yes |
| **Film** | An authored cutscene between missions (fully animated, voiced). | ≤ 6 min; ≤ 12 min for a few signature films | Yes |
| **Interlude** | The short pause between missions: see what changed, read the Chronicle, let time run, pick the next mission. | usually 1–3 min | No |
| **Free roam** | Walking the world or running the simulation with no mission. Always allowed, never required. | any | No |

Every one of the game's hours (~635 with Era 9, §3) is a mission or a film. Nothing in the game requires free roam, grinding or waiting.

---

## 2. The 30-minute rule

A mission **starts** when the player accepts it and **ends** on its result screen. Everything in between
counts: travel, play, dialogue and the short scenes inside the mission. Films between missions do not count.

How the rule is kept:

1. **Design budget.** Every mission is written with a budget in minutes: `travel + play + talk + scene`. The
   budget must be **≤ 25 minutes**, which leaves 5 minutes for slower players under the 30-minute cap. The
   checker (§9) rejects any mission over 25.
2. **Measured in playtests.** Telemetry records each mission's real length. Targets: median ≤ 20 minutes,
   90th percentile ≤ 30. A mission whose 90th percentile goes over 30 is cut down or split in two before release.
3. **The mission comes to the player.** A mission starts at or near the player, or opens with a short travel cut
   (a few seconds of the journey). Long walks belong in free roam, not inside missions.
4. **No waiting inside a mission.** If the simulation needs years to pass (a crop to grow, an idea to spread, a
   colony to answer), the mission ends there and a follow-up opens later. Strategic missions run in
   **compressed time** (days or years per minute) so their whole arc fits.
5. **Chains, not marathons.** A big story (a war, a migration, a courtship) is split into a **chain** of
   missions, each with its own ending. Other missions play between the parts. At most 3 parts of the same
   chain in a row.
6. **Battles are phases.** A battle with hundreds of fighters is one phase per mission (hold the ford, break the
   line, cover the retreat).
7. **Checkpoints and quitting.** Automatic checkpoint at least every 5 minutes. The player can quit at any time
   and resume at the last checkpoint.
8. **No visible timer** unless the mission's story has one (the tide, the storm, the launch window). The 30
   minutes are a design limit, not a countdown.

---

## 3. How the ~635 hours add up

Average mission ≈ 20 minutes, so one hour ≈ 3 missions. Each era keeps about one hour for films.

| Era | Hours | Story mode | Films | Missions | Main story | Characters | Era turning points | Systemic |
|---|---|---|---|---|---|---|---|---|
| 1 The Band | 40 | ~36 | ~1 h | ~117 | 30 | 55 | 20 | ~12 |
| 2 Tribes & Villages | 55 | ~50 | ~1 h | ~162 | 30 | 70 | 20 | ~42 |
| 3 Kingdoms & Empires | 75 | ~68 | ~1 h | ~222 | 30 | 75 | 20 | ~97 |
| 4 Age of Ideas | 75 | ~68 | ~1 h | ~222 | 30 | 75 | 20 | ~97 |
| 5 Industry & Network | 80 | ~72 | ~1 h | ~237 | 30 | 75 | 20 | ~112 |
| 6 Global Era | 80 | ~72 | ~1 h | ~237 | 30 | 75 | 20 | ~112 |
| 7 Planetary Expansion | 80 | ~72 | ~1 h | ~237 | 30 | 75 | 20 | ~112 |
| 8 Galactic Era | 90 | ~82 | ~1 h | ~267 | 30 | 75 | 20 | ~142 |
| 9 The Mortal Years | 60 | ~54 | ~0.6 h | ~169 | 38 | 30 | 20 | ~81 |
| **Total** | **~635** | **~574** | **~8.6 h** | **~1,869** | **278** | **605** | **180** | **~807** |

**Story mode is the game** (decided by Riccardo on 2026-12-08, option "story 500+, total ~575"). A run in story
mode lasts about **520 hours**: about 90% of each era's hours, about 1,540 missions plus all the films. The other
~55 hours (~160 missions) are optional: missions the player skips or lets expire, extra side missions, and
missions that only exist in runs where the simulation produces their conditions. 520 is above the promised 500
so that cuts during production cannot break the promise. Per-era detail specs plan their story-mode hours from
the "Story mode" column (≈ 90% of the era's hours).

**Era 9 (added 2026-12-16).** Riccardo made the resurrection's price the Immortal's immortality and added Era 9,
The Mortal Years, to win it back (`docs/eras/detail/era-9.md`, proposed at 60 hours, ~54 in story mode: open
point for Riccardo). The 520 hours above are Eras 1–8; with Era 9 story mode is about **574 hours** and the game
about **635**. Era 9 is almost all main story (the Immortal's own life), so its row has more main-story missions
and fewer character missions than the others. Its 46 major missions average 24 minutes, so ~169 missions fill
its 60 hours (`docs/eras/detail/era-9.md` §7).

Where the missions come from:

- **Main story missions (240).** The Immortal and the elf, the son, the loss, the search, the mystery of the
  Immortal's origin. Fully authored. The ~250 relationship Moments of the design doc become story missions or
  films.
- **Character missions (575).** The 400 named characters (`04-characters.md`) each get 1–3 missions (about
  1.5 on average): their event chains, written as short missions.
- **Era turning points (160).** Discoveries, first wonders, transitions, great battles, disasters: about 20
  authored missions per era.
- **Systemic missions (~726).** Built by the **Mission Director** (§6) from the simulation's real situations,
  using templates. These carry the replayability.

In story mode every mission belongs to the story: the main story missions carry the Immortal's own life, and the
character, turning-point and systemic missions are the life of the species around them, always framed by the
current story goal (the next Moment with her, the next clue after the loss). The Mission Director keeps one
main story mission available at all times. When a run does not produce a character's conditions, the Director
fills the gap with missions of the same weight, so every story-mode run lasts about 520 hours. Across runs the
Director prefers missions the player has not played yet (§5, rule V8).

---

## 4. Archetypes: the shapes of missions

Every mission is built on one **archetype** (its basic shape). There are 71 archetypes in 12 families. The full
list, with the eras where each is allowed and its play modes, is in `data/missions/archetypes.json`.

| Family | # | Archetypes (eras if not all) |
|---|---|---|
| Survival | 6 | `shelter_before_dark`, `endure_the_night`, `hunger_run` (1–6), `escape_the_hazard`, `heal_the_sick`, `keep_the_flame` |
| Discovery | 6 | `experiment`, `apprentice`, `save_the_lost_idea`, `inventor_patron` (2–9), `field_observation`, `first_demonstration` |
| Social | 6 | `settle_a_quarrel`, `win_a_skeptic`, `festival`, `trial_or_judgement`, `succession`, `outsider_in` |
| Diplomacy | 5 | `first_contact`, `trade_deal`, `peace_talks` (2–9), `hostage_exchange` (2–9), `alliance_oath` (2–9) |
| Conflict | 6 | `hunt` (1–5), `duel`, `raid_defense`, `ambush`, `rescue_captives`, `battle_from_the_front` (2–9) |
| Journey | 6 | `follow_the_tracks`, `crossing`, `guide_a_migration`, `scout_unknown_land`, `pilgrimage` (2–9), `escort` |
| Shaping | 6 | `found_a_place`, `raise_a_monument` (2–9), `plan_the_stores`, `shape_a_law`, `reroute_water` (2–9), `raise_defenses` |
| Mystery | 6 | `who_did_it`, `strange_sign`, `lost_person`, `hidden_enemy` (2–9), `decode` (3–9), `the_immortal_trace` |
| Bond | 6 | `shared_task`, `gift` (1–4, 9), `her_request` (1–4, 9), `quarrel_and_repair` (1–4, 9), `journey_together` (1–4, 9), `family_day` (3–9) |
| Crisis | 6 | `famine_winter`, `epidemic` (2–9), `revolt` (2–9), `disaster_relief`, `schism`, `collapse_watch` (3–9) |
| Heritage | 6 | `ruin_dive` (2–9), `retell_the_myth` (2–9), `memorial`, `recover_lost_tech` (2–9), `archive_rescue` (3–9), `fossil_echo` (3–9) |
| Space | 6 | `launch_window` (6–9), `orbital_rendezvous` (7–9), `colony_charter` (7–9), `lightlag_crisis` (7–9), `derelict` (7–9), `alien_contact` (8–9) |

Bond missions in eras 5–8 before the resurrection are playable memories only (the family is dead by story). In
Era 9 Saelith and Aren are alive again, so every Bond archetype is allowed there.

**Play modes.** Each mission has one primary mode: `action` (fighting, chasing, escaping), `talk`
(conversation, persuasion, gestures), `explore` (searching, tracking, scouting), `stealth`, `strategy`
(compressed time on the map), `craft` (making, experimenting, healing). The same archetype plays very
differently in another mode: `hunt` in stealth (stalking alone) is not `hunt` in action (driving a herd).

---

## 5. Variety: how missions avoid repeating

Each mission is described on **six variety axes**:

| Axis | Examples |
|---|---|
| Archetype | `crossing`, `trial_or_judgement`, `derelict` |
| Main verb | knap, gesture, bargain, sail, decode, dock |
| Place | reed marsh, ford, temple roof, factory floor, Martian lava tube |
| Stakes | own survival, one life, an idea, trust, a city, her safety |
| Lead character | Oru, Kesh, a generated Life, Saelith, a colony governor |
| Twist | the thief stole to save his child; the herd turns; the signal is a reply |

### Rules (checked by the tool in §9 on every mission list)

- **V1** The same archetype never appears twice within 8 consecutive missions.
- **V2** The same family never appears twice in a row, except inside one chain, which may run at most 3
  missions in a row.
- **V3** Two missions played less than 10 hours apart share **at most 2 of the 6 axes**.
- **V4** Any 5 consecutive missions use at least 3 different play modes.
- **V5** At least 1 mission in 3 has a twist (the situation changes halfway).
- **V6** The archetype must be allowed in the era, and the mode must be one of the archetype's modes.

### Rules for the Mission Director at runtime

- **V7** A systemic template is used at most **3 times per run**, never within 10 hours of itself, and each use
  must change at least place, lead and twist.
- **V8** Across runs, the Director keeps a record of missions already played on this machine and prefers unseen
  ones. An authored mission is replayed in a later run only if the player chooses it.
- **V9** Each era brings **at least 8 new verbs** (mechanics not seen before, §8), and at least a third of an
  era's missions must use one of them. The same archetype in a new era is a new activity: `crossing` is a log
  raft in Era 1, a ship in Era 4, an orbital transfer in Era 7.
- **V10** Every systemic template needs at least 4 options for each open slot (place, lead, stakes), at least 2
  possible twists and at least 2 different endings, or it is not accepted.

### Why this is enough

71 archetypes × 6 modes × hundreds of places × the 400 characters and thousands of generated Lives × dozens of
twists, across 9 eras with new verbs in each, gives far more combinations than the ~1,870 missions needed. The
risk of repetition is not the numbers but lazy templates, which is why V7 and V10 exist and why playtests
include a **"felt repetition"** question after every session (target: fewer than 1 player in 10 says a mission
felt like one they had already played).

---

## 6. Mission Director: how the simulation makes missions

The simulation keeps running between missions. The **Mission Director** watches it and turns real situations
into missions:

1. **Hooks.** The simulation raises hooks when something worth playing happens: an idea is about to die, a
   famine is coming, a rival band is near, a character's conditions are met, a story Moment is ready.
2. **Matching.** Each hook can be played by one or more authored missions or systemic templates. The Director
   fills the template slots with real people and places from the simulation (the real Life who is sick, the real
   ford, the real rival).
3. **Filtering.** Rules V1–V8 remove anything too close to what was played recently.
4. **Offering.** In the Interlude the player sees **1 story mission** (when one is ready) and **2–4 others**.
   The player chooses. In Era 1 they appear as signs around the fire; in Era 3 as a scroll; in Era 6 as a
   holographic feed (the interface follows the era).
5. **Results.** A mission's ending changes the simulation (who lives, what idea spreads, who trusts you). A
   mission not taken can **expire**: the simulation resolves the situation on its own, sometimes badly, and the
   Chronicle says so.

**Failure** is real but never a game over. A failed mission changes the world and the story moves on. The fixed
story events (the Meeting, the loss at the start of Era 5, the resurrection) cannot fail; how the player acts
changes how they unfold.

**Free roam and time.** In the Interlude the player can let time run fast until the next hook, or walk the
world freely. Both are optional: the Director always has a mission ready within a few minutes of fast time.

---

## 7. Films (cutscenes)

| Tier | What | Length | Where | Per era | Total |
|---|---|---|---|---|---|
| **A · Film** | Authored, fully animated and voiced, between missions. | 1–6 min; signature films up to 12 | between missions | 12–16 | ~110, ~8 h |
| **B · Scene** | Short in-engine scene with authored camera and dialogue, inside a mission. | 30 s–3 min | inside missions (counted in the 30 min) | ~100 | ~800, ~17 h |
| **C · Sting** | A few seconds of automatic camera: a mission's opening shot, a discovery, an arrival. | 3–20 s | inside missions | unlimited | generated |

- **Signature films** (up to 12 minutes, about 4 in the whole game): the Meeting (Era 1), the wedding (Era 3),
  the loss (start of Era 5) and the resurrection (end of Era 8).
- Every film and scene can be **paused and skipped**. Skipping a film shows a one-line summary.
- Everything already watched can be rewatched in the **Theatre** (title screen) and from the Relationship
  journal.
- Films never hide an important choice: choices always happen in play.

---

## 8. Era by era

Each era spec in `docs/eras/` keeps its full mission list in `data/missions/era<N>-*.json`. The new verbs below
are the minimum for rule V9; the era specs can add more.

| Era | Missions | New verbs (examples) | Film highlights |
|---|---|---|---|
| 1 The Band | ~117 | build shelter, track, gesture, knap, carry an ember, capture fire, drive a herd, point (first words) | Waking · Taken In · **The Meeting** |
| 2 Tribes & Villages | ~162 | sow and harvest, herd, fire pottery, raid at night, hold a rite, swear an oath, build a palisade, fight in a line | The first village · the first temple |
| 3 Kingdoms & Empires | ~222 | read and write clay, judge in court, ride, drive a chariot, besiege, lead a caravan, raise a temple, quarantine | **The wedding** · the first written myth of the Immortal |
| 4 Age of Ideas | ~222 | sail by the stars, print, map, dissect, duel with firearms, man a barricade, play with your son | The son's birth · circumnavigation |
| 5 Industry & Network | ~237 | drive a train, send a telegraph, run a factory, fly early aircraft, take photographs, report as a journalist | **The loss** · the funeral · the first clue |
| 6 Global Era | ~237 | hack, fly drones, edit genes in a lab, run a media campaign, talk with an AI person, prepare a launch | The first AI person · the signal decoded |
| 7 Planetary Expansion | ~237 | spacewalk, drive a rover, repair a habitat, plan terraforming, mine an asteroid, write a colony charter | The first child born off-world · a colony secedes |
| 8 Galactic Era | ~267 | steer an interstellar ship, learn an alien language, board derelicts, wake an ancient node, galactic diplomacy | Arrival at the unknown planet · **the resurrection** |
| 9 The Mortal Years | ~169 | live in an ageing body, be wounded for real, play from a sickbed, fight old, assemble a pattern, build the Engine, gather memories, choose a face | The first grey hair · the reweaving · Destiny |

The detailed Era 1 opening (the first ~9 hours as 29 missions and 4 films) is in
`docs/eras/era-1-band.md` §9 and `data/missions/era1-opening.json`.

---

## 9. Data, tools and tests

- `data/missions/archetypes.json`: the 71 archetypes, their families, allowed eras and modes.
- `data/missions/era<N>-*.json`: mission lists in a reference order (one typical path). Each mission has its six
  axes, its mode, its budget, a summary, and optionally a `chain`, a `condition` (when the simulation offers it)
  and `spine: true` for story missions. Films have `minutes` and optionally `signature: true`.
- `data/missions/era<N>/`: **playable scripts**, one file per mission or film, named after its id
  (`era1/e1-m01-first-light.json`). Written so far: the film *Waking* and the first five missions of Era 1. The format
  is described in `data/missions/README.md`.
- `sim/` (`missions.hpp`): the rules that play a script: who sees whom, warmth, items, objectives, checkpoints,
  endings. `tests/mission_tests.cpp` has a bot play every script to its end. The `Radici` Unreal module draws it.
- `tools/missions/check_missions.py`: checks every list against L1 (budget ≤ 25 min), L2 (film length), V1–V6
  and data completeness, and prints mission count, total hours, average and longest mission.
- `tools/missions/test_check_missions.py`: breaks the Era 1 data on purpose, one rule at a time, and proves the
  checker catches each one. Both also cover the playable scripts (rules S1–S6: they match their entry in the list, a
  checkpoint at least every 5 minutes, nothing missing, nobody appearing before their time).
- `.github/workflows/missions.yml`: runs both on every change to mission data.
- Later (with the Unreal game): the Mission Director in the `Radici` module reads the same data; a soak bot plays
  thousands of simulated runs and checks V1–V8 on the missions the Director actually offers; playtest telemetry
  checks the 30-minute 90th percentile.

To run the check locally: `python3 tools/missions/check_missions.py data/missions`

---

## 10. Open questions

- Should the player be able to see a mission's expected length before accepting it (for example "~20 min")?
  Proposed: yes, as a small icon.
- Should there be an option to turn off mission offers entirely for a pure sandbox ("Chronicle mode", design doc
  §8.3)? Proposed: yes; the story missions stay available.
