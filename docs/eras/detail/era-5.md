# Era 5 in detail — First Contact & the Catastrophe

Version 0.1 · 2026-12-08 · Owner: Riccardo (RICBEC15)

> This is the detailed text of Era 5: what happens, what is discovered, every major mission and every film.
> It does not change the story. It follows three documents that win over it:
> - [`docs/story/invasion-chronicle.md`](../../story/invasion-chronicle.md) (PR #12): the invasion, event by event,
>   faithful to Riccardo's four reference videos. Only alien names and dates differ.
> - [`docs/eras/era-5-the-loss.md`](../era-5-the-loss.md) (PR #8, updated in PR #12): the death of Saelith and Aren.
> - [`docs/05-missions.md`](../../05-missions.md) (PR #11): missions of at most 30 minutes, almost never repetitive,
>   plus films.
>
> Machines follow the Spacecraft Bible, [`docs/spacecraft.md`](../../spacecraft.md) §5.8 (PR #10).
> The mission list in Section 5 is also in [`data/missions/era5-story-spine.json`](../../../data/missions/era5-story-spine.json)
> and passes `tools/missions/check_missions.py` (PR #11).

**Only the Immortal is immortal (Riccardo, 2026-12-16).** Every other living being lives at most 500 years; Saelith
is the one exception (design doc §2, "Lifespans"). In Era 5: Aren is mortal and would age out by 500 (he is 341
when he dies); Vaelor (C206) and Liraen (C207) are the heirs of those elven names (elves pass their name,
kin-place and songs to an heir; Era 4 detail §3.3); the Hollow live about two centuries. There is no "walker":
the Immortal carries an Ember of the Loom, and the Hollow came as collectors (Era 8 detail §4.2, PR #20; Era 4
detail §5.1, PR #16). Nothing in Era 5 shows the reason: its events stay the videos'.

**Story mode (Riccardo, 2026-12-08).** The 500+ hours are story mode. Era 5 is therefore built entirely of story:
the **spine** (Section 5: 61 missions and 16 films, about 23 hours) and the **story arcs** played between spine
missions (Section 6: about 155 missions, about 49 hours), together about 72 of the era's 80 hours (story mode is
~90% of each era in `05-missions.md`). Nothing in Era 5 is filler or grinding. If the per-era hours change,
Section 6 scales; the spine does not.

**The loss stays at the start of the era.** Before 17 June SR 11 only the spine is played (M01–M26 and films
F01–F08, about 10 hours by the data's budgets). Every story arc is played after the Immortal wakes in SR 16; the
years before the explosion come back in those arcs as **playable memories**, never as extra missions before it.

---

## 1. The era in one page

| | |
|---|---|
| **Hours** | 80 (about 10 before the explosion, 70 after) |
| **Calendar** | SR 0 → SR 52 (SR = Sighting Reckoning; SR 0 is the first year of Era 5 = video year 2032) |
| **Starts** | 15 Sep SR 0: an unusually bright object crosses the outer system |
| **Turns** | 17 Jun SR 11: the antimatter explosion over the home city. Saelith and Aren die; ~9.19 billion die |
| **Ends** | 19 May SR 52: a new alien power answers the plaques in dot-and-dash code (opens Era 6, *The Alliance*) |
| **Technology** | 2030s level from the start (rockets, Red World rovers, nuclear weapons, the network), then a collapse to radios, pumps, hand tools and salvage |
| **World counter** | billions → a few million (SR 16) → 9,238,856 known survivors (SR 28) → ~30,450 (SR 52) |
| **The Immortal** | a parent and spouse in a home city, then a soldier in a cordon, then the only one who sleeps through the end of the world and wakes in its crater, then a wanderer of a radio network that goes silent one station at a time |
| **Feeling** | wonder → fear → loss → grief → stubborn hope |

The era has **three acts**:

1. **The Visitor (SR 0–11, ~10 h).** Wonder turns into fear. The family lives its last years together while humanity
   watches the Red World, fights a landed craft, and builds Shield and shelters. Ends with the explosion.
2. **The Crater and the Bloom (SR 16–25, ~30 h).** The Immortal wakes five years later, reaches forty survivors at
   the Delta, and helps build the radio network. The growth arrives. The first clue toward the resurrection appears.
3. **The Spreading (SR 25–52, ~40 h).** The Bloom takes every refuge but one. The plaques never work. Survivors
   learn small, hard truths (a steel bar in a joint, a fallen frame). A second light arrives; something answers.

---

## 2. Timeline

Dates are on the SR calendar (day and month are the videos'). Hours are approximate positions in the era.

| SR | Hours | Chronicle | What happens | For the family |
|---|---|---|---|---|
| 0 | 0–1 | A1–A3 | The Visitor is seen; it came from interstellar space; its brightness is unexplained | Aren, an astronomer, tracks it with his own telescope |
| 1 | 1–2 | A4–A7 | It changes course: engineered. Lake City talks. Greetings from schools | Aren writes a greeting |
| 2 | 2–3 | A8–A10, B1–B2 | It brakes into the inner system and enters Red World orbit; becomes the Carrier; drops a craft | |
| 3–4 | 3–4 | B3–B12 | Landers on the Red World; Contact-1 launches, lands, and its rover's lights are answered; a machine moves | |
| 5–6 | 4–7 | C1–C22 | A craft flies to Home, survives nuclear interception, lands in the Red Waste; strikes, a second assault, the combined assault destroys it | The Immortal in the cordon; Saelith at the clinic or at home; the family argues |
| 7–10 | 7–9 | C23–C29, D1–D3 | Rovers destroyed; Shield deployed; Contact-2 and -3 lost; shelter drills | Where do we go? |
| 11 | 9–10 | D4–D10 | Another craft dives inside the innermost planet's orbit; shelters open; Shield fails; **17 June: the explosion** | Two places in the shelter; the last day; the last call; **Saelith and Aren die** |
| 11–16 | — | — | The Immortal "falls" and sleeps in the crater (no play) | |
| 16 | 10–12 | D11–D13 | 14 July: the Immortal wakes; survivors believe it was antimatter; a new ship lands at the Delta: the Bloom | The crater; the containment fragment |
| 17–18 | 12–20 | E1–E8 | Forty people at the Delta; the growth joins again by morning; white cords; the first machine broken; the escape | No grave: their names on the list |
| 18–25 | 20–35 | E9–E23 | The radio network, the council, the radio agreement; plaques designed and ignored | Orm's relic matches the fragment; the first clue (a star map) |
| 25–31 | 35–48 | F1–F10 | The growth crosses the Great Forest basin; a craft lands at Westport; heat balls; Westport falls | |
| 33–38 | 48–55 | F11–F15 | Sea transports; the Archipelago's southern island; the Northland plain | |
| 39–49 | 55–72 | G1–G21 | A second light beyond the outer planets; the frames power the machines; the water plant; convoys; ships with too little room | |
| 51–52 | 72–80 | G22–G31 | Every pocket falls but the Alpine Refuge; the light is many lights; the Red World installations vanish; a different craft lands; the plaque is taken; the pattern comes back | A child asks about the sky |

---

## 3. The world during Era 5

- **The simulation becomes a story spine.** From SR 0 every event of the chronicle happens, on its date, with its
  numbers, in every run. The simulation fills in everything the videos do not show: which cultures and towns exist
  before SR 11, who the named survivors are, what each refuge builds, how people live, which of the player's
  friends from Era 4 are alive.
- **The home city** is the family's city since Era 3, with the house on the hill built in Era 4. The explosion is
  centred over it.
- **Before SR 11** the world is the run's own 2030s civilization: its cultures, cities, beliefs and politics come
  from Eras 1–4. The great powers, the Red Continent and the Archipelago are roles the world generator fills
  (chronicle §1.3).
- **After SR 11** the strategic map is a dead planet with points of light: shelters, the radio stations, the Delta
  camp, the surviving pockets. Each pocket is a small simulated community (T1 Local) with food, water, parts,
  morale, children and a radio. The growth is a world layer that spreads on the map (chronicle W beats).
- **The UI changes with the world.** Before SR 11: screens, feeds, a news ticker. After: a hand-drawn map on paper
  and a radio dial. The Interlude between missions plays the **N** bulletins of the chronicle as radio calls.
- **What cannot be changed** (chronicle §7): the landing, the explosion, the Bloom's spread, the fall of every refuge
  but one, the failure of the plaques. The player shapes who lives in the gaps, what is said, and what is saved.

---

## 4. Discoveries and technologies

Era 5 has three kinds of discovery. None is a tech-tree button: they come from play and from the recipe system
(design doc §5.5).

### 4.1 Knowledge about the aliens (fixed, from the videos)

Each one is learned in the mission or film shown, in every run, and is written into the in-game Chronicle.

| # | What humanity learns | When | Where in play | What it changes |
|---|---|---|---|---|
| K1 | The Visitor came from interstellar space; its brightness is its braking fusion plume pointing at Home (Spacecraft Bible §5.8) | SR 0 | F01, N bulletins | Opens the era's sky layer on the map |
| K2 | It is engineered: controlled, repeated course changes | SR 1 | M01, F02 | Lake City talks open |
| K3 | A machine on the Red World repeats a light sequence: interaction, no meaning | SR 4 | F04, M07 | The light-signal verb, used again with the plaques |
| K4 | Nuclear interception fails in vacuum: no blast wave, and a craft that turns in the last hours escapes the kill window | SR 6, SR 11 | F05; Shield in M22 | Explains every failed interception; nobody can stop the craft |
| K5 | Landed craft have striking limbs and can be destroyed by conventional force | SR 6 | M14, M19–M21 | Combat against alien machines |
| K6 | Surface machines destroy anything that approaches (three rovers, Contact-2 and -3) | SR 7–10 | N bulletins, Sc | No human instrument left near the Carrier |
| K7 | The explosion was **an antimatter device** (survivors believe it; the Immortal holds the proof, the containment fragment) | SR 16 | M27 | The Search; the fragment |
| K8 | The growth is a living computer: white cords underneath, machines inside that build | SR 17 | M30, M31 | The Bloom layer on the map |
| K9 | Burning the cords makes people sick | SR 17 | M31 | No fire against the growth |
| K10 | A lone machine folds if struck at a joint; its material is like metal but very light | SR 17 | M33 | First way to fight a Bloom machine |
| K11 | The machines take metal (roof sheets) and crush it into strips | SR 17 | M32 | Metal becomes scarce in camps |
| K12 | Heat balls: within 30 minutes everything within 5 km is hot like an oven | SR 29 | Sc, M53 | Settlements stay away from machines |
| K13 | The tall frames power the machines: when one falls, the nearby machines stop | SR 39 | M50 | The only hopeful finding of the era; matters in Era 6 |
| K14 | A steel bar jammed in a joint stops a machine | SR 42 | M52 | A tactic, not a cure |
| K15 | The machines target water and food (depots, grain roads) | SR 47 | N, M55 | Survival becomes logistics |
| K16 | The plaques are ignored: "the machines step on them" | SR 25–51 | M42, M43, N | Fixed failure, never solved |
| K17 | The new arrivals answer with the plaques' own pattern, in dot-and-dash code | SR 52 | F16 | Opens Era 6 |

### 4.2 Human technology used and built

Every machine here is R1–R2 in the Spacecraft Bible: real or nearly real in 2026.

| Technology | When | Where | Notes |
|---|---|---|---|
| Survey orbiters and Red World telescopes | SR 0 | already in orbit | High-resolution orbital cameras |
| **Contact-1** (orbiter, lander, short-range rover), **Contact-2**, **Contact-3** | SR 2–10 | M04–M07 | 203-day cruise, autonomous landing, a rover with an automatic stop rule |
| Nuclear interceptors | SR 5–6 | F05 | Fail (K4) |
| **Shield**: nuclear interceptors in space | SR 7–11 | M22 | Built after treaty withdrawals; fails on 14 June SR 11 |
| Shelters: tunnels, pumps, stored food, short-wave links | SR 5–11 | M22–M24; arc 4 (as memories) | How many exist depends on M22 |
| Combined air and ground assault | SR 6 | M19–M21 | The only alien craft humans destroy in Era 5 |
| **The radio network**: short-wave stations, relays, the evening list of names | SR 17–52 | M38, M39, arc 7 | The backbone of Acts 2 and 3 |
| Hand pumps and water plants | SR 19–42 | M36, M52 | Water is life after SR 11 |
| Electric fences and thermite | SR 28 | M47 | Fail against the growth |
| **Communication plaques** (after the old interstellar plaques) | SR 25 | M42, M43 | Fail, but the pattern is what is answered in SR 52 |
| Demolition charges from old mining stores | SR 46 | M55 | |

### 4.3 Survival discoveries (emergent, by recipe)

After SR 11 much of what was known is gone with the people who knew it. These discoveries follow the recipe rules of
design doc §5.5 (materials, needs, minds, prior ideas) and are what each pocket learns or relearns. They differ
between runs and between pockets.

| Discovery | Recipe (what must be true) | Unlocks |
|---|---|---|
| Underground growing (lamps, buckets, seed stores) | shelter + stored seed + a grower + power | Food that does not depend on the surface |
| Water filtering from salvage | sick children + sand, charcoal, cloth + one who remembers how | Fewer deaths from bad water |
| Hand-crank and solar-salvage radios | a dead grid + scrap panels + a radio operator | A pocket joins the network |
| Relearned medicine (antibiotics run out) | sick + a nurse or doctor alive + old books | Healing missions with fewer tools |
| Grain roads and convoy rules | hunger + vehicles + fuel caches | Food moves between pockets |
| Seed banks and cuttings | a farmer + a dry cave | Crops survive the growth |
| Teaching the young | children + a teacher + paper | Ideas survive the collapse (`save_the_lost_idea`) |
| Bloom field notes | watchers + drawings + the radio | Earlier warnings; K13 sooner in some pockets |
| Machine joints (K10, K14) taught by radio | a fight survived + a broadcaster | Better odds in fights, never victory |

### 4.4 The personal discoveries (the Search)

| Discovery | When | Mission |
|---|---|---|
| The **containment fragment**: a piece of the antimatter trap's coil housing | 14 Jul SR 16 | M27 *The Crater* |
| **Orm's relic** (carried since Era 1) shares a pattern with the fragment (C249) | ~SR 19 | M37 *Orm's Relic* |
| **The First Clue** (C250): the pattern is a star map pointing to a star in no catalogue: the unknown planet | ~SR 22 | M40 *The First Clue* |

These do not change the invasion. They open the resurrection quest that runs to Era 8.

---

## 5. Major missions and films (the spine)

61 missions and 16 films in story order, about 23 hours. Every mission has a design budget of at most 25 minutes
(30 with margin), checked by the mission checker. ★ marks a family or Search mission (the personal story);
the others are the era's turning points. The full data, with verbs, places, stakes and budgets split into travel,
play, talk and scene, is in `data/missions/era5-story-spine.json`.

Some missions carry a `condition` in the data and change with the player's earlier choices (M02, M16). Every outcome listed in the chronicle as fixed
stays fixed: the player changes how a mission goes, never whether the event happens.

| Id | Title | Chronicle | Archetype / mode | Min | What you do |
|---|---|---|---|---|---|
| **E5-F01** | 🎬 **The Visitor** | A1 | film | 5 | Era 5 opens on a night sky. Observatories race to fix the path of a bright object crossing the outer system; the first images spread across the network. |
| E5-M01 | **Brighter Than It Should Be** ★ | A4 | `field_observation` / explore | 20 | Aren is an astronomer and instrument maker. With him, follow the Visitor night after night on the telescope he built and on the live feeds, and plot its path on paper. Teaches the era's screens, feeds and the strategic map. Lead: Aren. *Twist: the dot leaves the line Aren drew: it has changed course.* |
| **E5-F02** | 🎬 **Engineered** | A5 | film | 4 | Repeated, controlled course changes are confirmed. Crowds outside the southern observatories; celebrations, arguments, a few voices urging caution. |
| E5-M02 | **Who Speaks for Home** | A6 | `peace_talks` / talk | 22 | In Lake City the governments agree to share tracking and to disclose any reply, but not on who speaks. The Immortal can attend as an adviser, a journalist or a volunteer translator; the outcome is fixed, the alliances it builds are not. *Twist: the deal holds only because nobody is allowed to speak for Home.* |
| E5-M03 | **A Greeting from Aren** ★ | A7 | `family_day` / talk | 19 | Schools and groups send thousands of greetings to the Visitor. Aren, who has lived three centuries in a body of twenty, helps a class write theirs and then writes his own. What he writes is stored and can become one of his last words on 17 June SR 11. Lead: Aren. *Twist: Saelith adds a line in her own language that nobody else can read.* |
| E5-M04 | **Contact-1** | A9 | `inventor_patron` / strategy | 21 | Compressed time: help the consortium turn a Red World mission already in development into Contact-1 (reuse the qualified orbiter, lander and short-range rover). The choice is fixed; how many allies and engineers the Immortal brings is not. Lead: Dr. Wren Aldous. *Twist: to launch next year the rover's range is cut and instruments are removed.* |
| **E5-F03** | 🎬 **Into Orbit** | B1 | film | 4 | The Visitor's arrival burn binds it to the Red World. A human survey orbiter returns close images; crowds cheer. |
| E5-M05 | **Outside the Working Area** | B4 | `scout_unknown_land` / explore | 22 | Study orbiter images of the Red World with the team and pick Contact-1's landing site outside the visitors' working area. Scientists want closer, engineers want room to stop. Lead: Dr. Wren Aldous. *Twist: the ridge you reject is the one where fresh tracks appear a month later.* |
| E5-M06 | **Seven Minutes Late** | B8 | `keep_the_flame` / explore | 21 | The landing night at mission control. Light delay makes live control impossible: read the telemetry as it arrives, then release the rover on 25 Jan SR 4. *Twist: you can only watch: the landing ran by itself minutes before the signal reached you.* |
| **E5-F04** | 🎬 **The Light Answers** | B9 | film | 5 | A machine on the Red World repeats the rover's light sequence after several trials. Interaction, but no meaning. |
| E5-M07 | **The Machine Moves** | B10 | `decode` / craft | 21 | Frame by frame, work out whether the surface machine followed the rover or something else. The rover withdraws; there is no collision and no answer. Lead: Dr. Wren Aldous. *Twist: the automatic stop fires before Home's approval arrives.* |
| E5-M08 | **Purchase Limits** ★ | C4 | `hunger_run` / explore | 21 | Shortages in the home city. With Saelith, gather water, fuel and long-life food under the new purchase limits, and decide what to share. Lead: Saelith. *Twist: a neighbour without a car asks for your place in the line.* |
| E5-M09 | **Those Who Stay at Home** ★ | C6 | `shared_task` / talk | 22 | Saelith volunteers to register people who need help and are left out of hospital transport. Work beside her, door to door. Lead: Saelith. *Twist: an old man refuses to be registered: he will not leave his garden.* |
| E5-M10 | **Strike First?** ★ | C7 | `schism` / talk | 20 | Two great powers back nuclear interception; two refuse. The argument reaches the family table. Saelith wants contact, not war. The player's line here colours the rest of the chapter and the last call. Lead: Saelith. *Twist: Aren has measured its course changes himself: they are careful, not hostile.* |
| **E5-F05** | 🎬 **Interception** | C8 | film | 4 | The craft changes course in the last hours and survives the nuclear detonations in vacuum. Governments trade blame. |
| **E5-F06** | 🎬 **Landing in the Red Waste** | C9 | film | 4 | It comes down intact in the Red Continent's northern territory. Aircraft are ordered away; a perimeter is set. The vessel does not move. |
| E5-M11 | **Escorted Access** | C11 | `escort` / action | 23 | Traditional owners and local councils have won escorted access to essential sites inside the exclusion zone. Escort Elder Marrin's party in and out while the cordon watches. Lead: Elder Marrin. *Twist: the elder stops at a site that is not on the permit.* |
| E5-M12 | **Lights and Loudspeakers** | C13 | `first_contact` / stealth | 23 | Drive robotic vehicles past the cordon to place lights, loudspeakers and transmitters that repeat radio sequences. There is no response. *Twist: nothing answers; a technician starts singing into the speakers.* |
| E5-M13 | **Hold the Cordon** | C15 | `raid_defense` / strategy | 23 | The first conventional strike on the landed vessel. The Immortal holds a cordon sector while the strike goes in, then reports what the damage images show. *Twist: the damaged section keeps working inside.* |
| E5-M14 | **The Second Camera** | C16 | `archive_rescue` / action | 23 | A remote inspection vehicle was destroyed near the damaged section. Get to the second camera and bring its recording out before the craft moves again. *Twist: the footage shows the striking limb, frame by frame.* |
| E5-M15 | **Marked for the Aircraft** | C17 | `ambush` / stealth | 23 | The second assault, with aircraft. Crawl close enough to mark the hull panels for the strike, and get out before it lands. *Twist: the panels come off, but the fires go out on their own.* |
| E5-M16 | **Spring Town Clinic** ★ | C18 | `heal_the_sick` / craft | 23 | Medical teams treat people hurt in the operation. If Saelith came to Spring Town she leads the triage; if not, a local nurse does and Saelith calls in the evening. Lead: Saelith. *Twist: Saelith is treating a soldier who fired on the craft, and tells you why she came anyway.* |
| E5-M17 | **The Family Who Stays** | C20 | `win_a_skeptic` / talk | 22 | The combined assault divides families near the zone. Persuade one homestead to leave, or respect their reasons and help them prepare. *Twist: respecting their choice to stay is a valid ending.* |
| E5-M18 | **Last Households Out** | C21 | `guide_a_migration` / explore | 23 | Compressed time: move residents and non-essential staff out, checking transport lists against the households still waiting. *Twist: a household listed as gone is still there: a child hid.* |
| E5-M19 | **Break the Perimeter** | C22 | `hunt` / action | 23 | Combined assault, phase 1 of 3: move with the ground teams to pin down the craft's striking limbs. *Twist: the limbs strike at what moves, not at what shoots.* |
| E5-M20 | **Into the Breach** | C22 | `battle_from_the_front` / action | 23 | Phase 2 of 3: a visible 3D battle with hundreds of soldiers and aircraft; take and hold the breach. |
| E5-M21 | **The Last Limb** | C22 | `duel` / action | 20 | Phase 3 of 3: inside the broken hull, one striking limb still works. The craft lies dead at the end. *Twist: it stops mid-strike: the craft is dead.* |
| **E5-F07** | 🎬 **Broken in the Desert** | C22 | film | 4 | Cities celebrate. Observatories report the Carrier and the Red World machines still working. |
| E5-M22 | **Shield or Shelters** | C24 | `plan_the_stores` / strategy | 22 | Shield (nuclear interceptors in space) and the shelter projects need the same skilled workers. Compressed time: decide where the home continent's crews go. Shield is built either way; the shelters that exist on 17 June SR 11 depend on this. *Twist: every crew you give Shield is a shelter that opens late in SR 11.* |
| E5-M23 | **Where Do We Go?** ★ | D2 | `shelter_before_dark` / explore | 23 | Three rovers and the Red Continent craft destroyed; no reply to any call. Emergency lines are jammed. Walk the city with Aren and choose the family's shelter. Lead: Aren. *Twist: Aren has already made his own plan, with a map.* |
| E5-M24 | **Two Places** ★ | D6 | `trial_or_judgement` / talk | 21 | Shelter admissions begin. Make the case before the admissions board for Saelith and Aren's places in the central shelter. Lead: Saelith. *Twist: the board gives two places, not three, and the Immortal knows they do not need one.* |
| E5-M25 | **The Last Ordinary Day** ★ | D8 | `family_day` / explore | 24 | Era-5 loss spec beat 1. A day at home with Saelith and Aren. Oona Fitch (C218) can take the last photo. Choose where the Immortal will be on 17 June: the interception watch or the shelters. Lead: Saelith. *Twist: the interceptor fails during dinner: the radio says it.* |
| E5-M26 | **Separated** ★ | D9 | `keep_the_flame` / action | 12 | Era-5 loss spec beats 2-3. The sky opens (scene). Saelith and Aren go to the central shelter together; the Immortal is across the city. Keep the radio or phone line alive while moving. Aren's last words come from earlier choices. Lead: Aren. |
| **E5-F08** | 🎬 **White** (signature) | D9-D10 | film | 12 | Era-5 loss spec beats 4-5. The flash over the home city, the white spreading over the planet, the counter rising to 9.19 billion, silence. Then, over black, the 'morning test' radio calls between shelters while the Immortal falls. Skippable with a warning. |
| E5-M27 | **The Crater** ★ | D11 | `the_immortal_trace` / explore | 22 | Era-5 loss spec beat 6. 14 July SR 16: the Immortal wakes alone, five years later; the vegetation is back. Walk what is left of the city, find the containment fragment and hear the survivors' broadcast. *Twist: the survivors' broadcast names the device before you find the proof.* |
| **E5-F09** | 🎬 **It Lands** | D13 | film | 4 | The new ship does not explode. It lands on the Delta coast, and something grows out of it: the Bloom. |
| E5-M28 | **Forty People** ★ | E1 | `outsider_in` / talk | 23 | Era-5 loss spec beat 7. The Immortal reaches the Delta camp: forty known survivors. Convince them to let a stranger in. Lead: Amos Kettle. *Twist: they think someone who walked out of the crater might have come from the ship.* |
| E5-M29 | **No Grave** ★ | E1-E4 | `memorial` / talk | 18 | Era-5 loss spec beat 8. Add Saelith and Aren to the list of the missing. There is no grave. Starts the Search chapter and the grief systems. Lead: C206 Vaelor. *Twist: Vaelor's voice comes through the same radio that reads the names.* |
| E5-M30 | **It Joins Again by Morning** | E2 | `field_observation` / stealth | 22 | Cut a strip through the growth across the road and watch it through the night. Lead: Amos Kettle. *Twist: there are machines inside the growth, fitting pieces together.* |
| E5-M31 | **The Trench** | E3 | `raise_defenses` / craft | 23 | Dig to bare earth around the fields. Underneath: white strings like wet cord. It comes through the soil outside the trench. *Twist: burning the white cords makes everyone sick.* |
| **E5-F10** | 🎬 **We Hear You** | E4 | film | 3 | A voice answers the Delta radio: names will be written down and passed on. |
| E5-M32 | **Roof Sheets** | E5 | `who_did_it` / stealth | 22 | Roof sheets vanish from empty houses at night. Stake out the street and see who takes them. *Twist: a bigger machine crushes the sheets into strips all night.* |
| E5-M33 | **A Rock to the Joint** | E6 | `duel` / action | 21 | First fight against a Bloom machine: catch a lone one far from the growth and fold it with a rock to a joint. The crossing reopens; the food cart goes. *Twist: the broken piece is like metal but almost weightless.* |
| E5-M34 | **Send Somebody** | E7 | `escape_the_hazard` / action | 23 | The other machines turn and throw something; heat rises. Get the children to the river. *Twist: the vehicle will not start, so you carry them.* |
| E5-M35 | **He's Here** ★ | E11 | `lost_person` / talk | 22 | A village name matches across the network: a reunion, by radio. Search the lists for Saelith and Aren too. *Twist: the name matches someone else's son; yours are on no list.* |
| E5-M36 | **Lio Tan's Pump** | E12 | `experiment` / craft | 22 | Fix a pump from instructions sent by Lio Tan's people on the Strait Isle. Half the workshop watches the water. Lead: Lio Tan. *Twist: the instructions arrive in pieces, out of order, through three stations.* |
| E5-M37 | **Orm's Relic** ★ | after E12 | `decode` / craft | 21 | Study the containment fragment by lamplight next to Orm's relic, carried since Era 1. They match: the first thread of the Search. Lead: C249 Orm's Relic. *Twist: the relic from Era 1 and the fragment share one pattern.* |
| **E5-F11** | 🎬 **All That Remains** | E13 | film | 4 | The confirmed surviving communities on one map: the Alpine Refuge, the Northlands, the Peninsula, the Strait Isle, the Archipelago. |
| E5-M38 | **The Common Council** | E15 | `alliance_oath` / talk | 21 | Bring the surviving communities into one council over the radio. *Twist: the smallest station gets the same vote as the Refuge.* |
| E5-M39 | **The Radio Agreement** | E16 | `shape_a_law` / strategy | 22 | Warnings to every station, shared repairs, parts or workers from every district. Get the agreement signed. *Twist: a district refuses parts until its own receiver works.* |
| E5-M40 | **The First Clue** ★ | after E16 | `strange_sign` / explore | 21 | With what is left of an observatory, read the pattern in the fragment against the sky. It points to an unknown planet: the first clue of the resurrection. Lead: C250 The First Clue. *Twist: the fragment's pattern is a star map, and one star is not in any catalogue.* |
| E5-M41 | **We Survived** | E21 | `follow_the_tracks` / explore | 22 | Follow a weak signal to the farms that traded through a small port, and give them a working return channel. Lead: Corin Ashe. *Twist: the farms have been sending for a year on the wrong band.* |
| E5-M42 | **The Plaque** | E22 | `first_demonstration` / talk | 23 | Design a communication plaque from the old interstellar plaques, test it on people who have never seen it, and redraw it. *Twist: people who never saw the instructions read the drawing of a person as a warning.* |
| E5-M43 | **Three Days by the Plaque** | E23 | `first_contact` / stealth | 22 | Wait by a plaque near the machines, hands raised, repeating the light signal. No one comes out. *Twist: a machine comes close, picks up stones beside you and goes back to work.* |
| E5-M44 | **Map the Growth** | F2 | `scout_unknown_land` / explore | 22 | Districts are going silent in the Great Forest basin. Scout the edge of the growth and bring back a map that tells how fast it spreads. *Twist: the refugees' rough maps disagree, and both are right: it moved.* |
| E5-M45 | **Off the River Road** | F4 | `escape_the_hazard` / action | 24 | A craft lands near Westport. Get families off the river road and to the harbour. *Twist: the harbour has not heard you are coming.* |
| E5-M46 | **They Are Building** | F5 | `field_observation` / explore | 21 | From the hill, draw the frames the growth lifts and the machines adding pieces underneath. The drawings go to the shelters. *Twist: it takes the farm road while you are drawing it.* |
| E5-M47 | **Fences and Thermite** | F6 | `raise_defenses` / strategy | 23 | Defend Westport with electric fences and thermite. It fails: the cords are under the road. *Twist: burnt on top, it comes back through the drains.* |
| **E5-F12** | 🎬 **Westport Falls** | F8 | film | 4 | It heads for the most populated cores. 'We can't escape.' |
| E5-M48 | **Cut Roads** | F12 | `famine_winter` / strategy | 22 | Compressed time: get the shelters through a hungry season when the roads keep being cut. *Twist: a reopened road is cut again the day the first cart arrives.* |
| E5-M49 | **The Southern Island** | F13 | `raid_defense` / action | 23 | Alien transports land on the Archipelago's southern island. Only the army stays; hold the shore while the plaques are sent toward the growth. *Twist: the transports land where the army is not, but the children are already inland.* |
| **E5-F13** | 🎬 **The Second Light** | G1 | film | 3 | A new bright light beyond the outer planets, moving inward very fast. |
| E5-M50 | **When the Frame Fell** | G3 | `strange_sign` / explore | 23 | With Hollis's crew, watch a growth site from the road when a tall frame falls. Lead: Hollis's crew. *Twist: every nearby machine stops at once: the frames power them.* |
| E5-M51 | **The Canal** | G4 | `reroute_water` / craft | 23 | The growth reaches the canal that feeds the Strait Isle's fields. Divert clean water while the coast evacuates. *Twist: the water smells wrong; the animals know first.* |
| E5-M52 | **The Water Plant** | G7 | `ambush` / action | 23 | Jam a steel bar into a machine's joint at the water plant. The pumps run; the shelters have water tonight. *Twist: the bar bends, then the machine stops.* |
| E5-M53 | **Leave Them** | G8 | `escape_the_hazard` / action | 18 | A heat ball lands by the plant. The spare pumps are out of reach. Get the workers out. |
| E5-M54 | **Who Decided** | G11 | `escort` / talk | 24 | The shore cannot be defended while escorting families. The council orders the families taken; the player chooses who stays behind. The outcome is fixed. *Twist: the council wants the names of those who stay read on the radio.* |
| E5-M55 | **Stale Charges** | G12 | `recover_lost_tech` / craft | 23 | Machines block the grain roads. Rebuild demolition charges from an old quarry's stores. *Twist: the old mining charges are decades stale; you remake them.* |
| E5-M56 | **Brannock's Convoy** | G13 | `battle_from_the_front` / action | 23 | Commander Brannock takes out the machines; hold until the last vehicle is through. Lead: Commander Brannock. *Twist: the last vehicle breaks down in the middle of the road.* |
| E5-M57 | **The Walkers** | G15 | `outsider_in` / talk | 22 | The Basin settlements are abandoned. Some reach the Refuge on foot. Decide how many it can take, and make the Refuge accept it. *Twist: their notes on the growth are better than the Refuge's.* |
| E5-M58 | **Room for Some** | G18 | `crossing` / explore | 24 | One more ship outward from the Far Isles, not room for everyone. Load it before the transport arrives. *Twist: a family gives up its places for strangers' children.* |
| **E5-F14** | 🎬 **Nobody Left but Us** | G22 | film | 4 | Every surviving pocket has fallen. Only the Alpine Refuge is left. 'If anyone outside the Refuge can hear this, answer.' |
| E5-M59 | **Night Shift** ★ | G23 | `memorial` / talk | 20 | Christmas night on the radio: call every lost station. Nobody answers. Choose whether they stay on the list. Lead: Hedda Lunn. |
| E5-M60 | **Will We See the Sky?** ★ | G24 | `apprentice` / talk | 22 | A girl in the Refuge asks if they will ever see the sky again. Take her up the ventilation shaft and teach her the stars you know. Lead: Pia. *Twist: she asks whether you ever had a child.* |
| **E5-F15** | 🎬 **It Lands in the Refuge** | G29 | film | 4 | A smaller craft, different from the Bloom ships, lands outside the settlement. The machines around them stop. A plaque is left 100 m away. |
| E5-M61 | **The Bunker** | G30 | `endure_the_night` / action | 22 | Something takes the plaque. Four hours of nothing, then the radios scream. Get everyone into the bunker. *Twist: it is not an attack: the noise is a pattern.* |
| **E5-F16** | 🎬 **The Pattern** | G31 | film | 5 | It is the plaques' pattern, sent back in the old dot-and-dash code. An operator is sent to read it. Era 5 ends. |

---

## 6. The story arcs between spine missions (~49 hours)

Because the 500+ hours are story mode, the rest of Era 5 is not systemic filler: it is **twelve authored story
arcs**, each a chain of short missions (≤ 25 min of design budget, never more than 3 parts in a row, rules V1–V10 of
`05-missions.md`). The Mission Director places them between spine missions by date and place; an arc never moves,
blocks or changes a chronicle event. The named characters of the era (Section 7) lead them. Counts are planned
targets (about 3 missions per hour).

**No arc is played before 17 June SR 11.** The first four arcs are about the years SR 0–11, but they open only after
the Immortal wakes (14 July SR 16). They are told as **playable memories**, opened by something found or someone met
after the explosion (a photo, the music box, a survivor on the radio, a ruin). This keeps the loss about 10 hours
into the era, as the loss spec and the chronicle require. A memory can never change a fixed event or bring anyone
back: it shows what was, and what the Immortal chose then (as remembered from the spine missions).

| # | Arc | Set in (SR) | Opens (SR) | Missions | Premise | Ends with |
|---|---|---|---|---|---|---|
| 1 | **Remembered Home** | 0–11 | 16–52 | 14 | Memories of ordinary life while the sky changed: Aren's work as an astronomer and instrument maker and his human friends who age while he does not, Saelith's own goals (contact, not war; the sea), the music box, Oona Fitch (C218) and her camera. Each memory is opened by an object or place found after SR 16. | The last photo, found again |
| 2 | **The Contact Recordings** | 2–10 | 19–30 | 8 | The Immortal finds what is left of the Contact team's archive; survivors on the network (Dr. Wren Aldous, if alive in this run) remember rover nights, light delay and the losses of Contact-2 and -3. Archive rescue in the present, memories of mission control. | The last rover feed (D1), watched again |
| 3 | **Veterans of the Red Waste** | 5–7 | 20–40 | 8 | Survivors who served in the cordon or lived near it (Elder Marrin's people, Spring Town) meet on the radio. Memories of the cordon; in the present, what they think it all meant. | Was destroying the craft right? (no answer) |
| 4 | **The Shelter Builders** | 7–11 | 16–30 | 10 | Visiting the shelters that held (the ones M22 built, shelter 1116, the Highland Nation's tunnel), meeting who is inside; memories of building them and of the border-war ceasefire (C27). | The names of the builders read on the radio |
| 5 | **Grief** | 16–52 | 16–52 | 13 | Nights the Immortal cannot sleep, the relationship journal's photos, Vaelor (C206) on the radio, the first steps of the hardest reconciliation of the game. Never forced; always available. | Vaelor answers once, without blame (if the player earned it) |
| 6 | **The Delta Forty** | 16–18 | 16–18 | 14 | Amos Kettle's forty survivors: who they are, food that grows again, the children, the first winter, what they think of someone who walked out of the crater. | The escape to the river (M34) |
| 7 | **The Radio Network** | 17–52 | 17–52 | 18 | Erik Sandvall's shows, Corin Ashe's relays, repairs by instructions, the evening reading of names, stations that join and stations that go silent. The Immortal is one of its couriers. | The last scheduled broadcast to the north (G16) |
| 8 | **The Road North** | 18 | 18 | 14 | The walk from the Delta to the Alpine Refuge across a dead continent: ruins of the player's own earlier eras (`ruin_dive`), other small survivor groups (procedural), animals coming back, the Immortal's past cities. | The Refuge gate |
| 9 | **Westport** | 28–29 | 28–29 | 13 | The Peninsula's most populated coast: its councils, night watches with the Strait Isle, families who stay because "help was coming". | Westport falls (F12) |
| 10 | **The Islands** | 33–49 | 33–49 | 15 | The Strait Isle (Lio Tan's people), the Archipelago and the Far Isles: boats, canals, the last ships out, who boards. | Room for Some (M58) |
| 11 | **The Northlands and the Lakes** | 38–47 | 38–47 | 13 | Radio Lake Motten, Lt-Col. Ingrid Vahl, Hollis's crew, Commander Brannock, grain roads, depots, the walkers from the Basin. | Brannock's convoy (M56) |
| 12 | **The Last Refuge** | 47–52 | 47–52 | 15 | Life underground in the Alpine Refuge: Hedda Lunn's night shifts, Pia and the other children, rationing, the second light growing brighter, the night the Red World installations vanish. | The Pattern (F16) |
| | **Total** | | | **155** | about 49 hours at ~19 min each | |

Each arc gets its own mission list in `data/missions/era5-<arc>.json` when it is written in full; the spine file in
this PR is the first.

---

## 7. Key characters

The old Era 5 roster in `04-characters.md` (C201–C250) was written for an industrial age that now belongs to Era 4.
The chronicle (§9) asks for a roster rework; until then this table is the working cast of Era 5. Names marked
*provisional* are new, original names for people the videos show without a name; they can be changed freely.

### 7.1 The family and the Search

| Who | Role in Era 5 |
|---|---|
| **The Immortal** (player) | Parent and spouse until SR 11; then the one who wakes in the crater, holds the proof, and carries the Search |
| **Saelith** (elf; renameable) | Wants contact, not war. Volunteers (C6), may come to Spring Town (C18). Dies at the centre of the explosion |
| **Aren** (son; renameable) | Grew like any child to twenty, then stopped ageing (Riccardo, 2026-12-15; Era 4 detail §3.2), though his life still ends by 500 years (Riccardo, 2026-12-16). In SR 0–11 he is twenty in body and about 330 years old: an astronomer and instrument maker with his own telescope, who tracks the Visitor longer and closer than anyone in the family. His last words can draw on his greeting (M03), his plan (M23) and his childhood: the music box (age 10), the death of his dog Pim (his first question about death), the sealed letter he left with the Fen family |
| **C206 Vaelor** | Saelith's brother by the elves' heir rite (the heir of the name; elves live at most 500 years). Blames the Immortal over the radio (M29). His reconciliation starts here and is the hardest arc of the game |
| **C218 Oona Fitch** | Photographer and family friend; takes the last photo of Saelith (M25) |
| **C249 Orm's Relic** | The Era 1 relic; matched to the fragment (M37) |
| **C250 The First Clue** | The star map in the fragment (M40) |

### 7.2 The aliens

| Who | Role |
|---|---|
| **C201 The Hollow** | The makers; never seen in Era 5. Collectors with lives of about two centuries (Era 8 §4.2). They send machines decades ahead of themselves |
| **C202 Hollow Harvester** | The mind of the Carrier parked over the Red World; directs everything |
| **The Bloom** | The growth and its machines; a living computer preparing Home for the Hollow |
| **The new arrivals** | The different craft that lands at the Refuge in SR 52 (they are the Vharr: revealed in Era 6) |

### 7.3 People of the invasion (named in the videos, renamed in the chronicle §1.2)

| Who | Where | Missions |
|---|---|---|
| **Lio Tan** | the Strait Isle | M36 *Lio Tan's Pump*; arc 10 |
| **Erik Sandvall** | Radio Lake Motten host | G2 bulletin; arc 7, arc 11 |
| **Lt-Col. Ingrid Vahl** | the Northlands | G2 bulletin; arc 11 |
| **Hollis's crew** | the Northlands roads | M50 *When the Frame Fell* |
| **Commander Brannock** | the High Plains convoys | M56 *Brannock's Convoy* |
| **Corin Ashe** | Atlantic relay to the Lakes Country | M41 *We Survived*; arc 7 |

### 7.4 New people (provisional names)

| Who | Role |
|---|---|
| **Dr. Wren Aldous** | Contact-1 flight director (M04–M07; arc 2, if alive in this run) |
| **Elder Marrin** | Elder of the Red Waste's traditional owners (M11, arc 3). Written with care: a culture generated for this run, not a copy of a real people |
| **Amos Kettle** | The Delta radio speaker whose broadcasts the videos show (M28, M30, arc 6) |
| **Hedda Lunn** | The Refuge's night radio operator (M59, arc 12) |
| **Pia** | A child in the Refuge who asks if they will see the sky (M60) |

---

## 8. Films

Era 5 has **15 films and the signature film of the loss**, inside the 12–16 per era of `05-missions.md` §7. Every
film can be paused and skipped (with a one-line summary); choices always happen in play, never in films.

| Id | Film | Min | Chronicle |
|---|---|---|---|
| F01 | The Visitor (era opening) | 5 | A1 |
| F02 | Engineered | 4 | A5 |
| F03 | Into Orbit | 4 | B1 |
| F04 | The Light Answers | 5 | B9 |
| F05 | Interception | 4 | C8 |
| F06 | Landing in the Red Waste | 4 | C9 |
| F07 | Broken in the Desert | 4 | C22 |
| **F08** | **White** (signature, ≤ 12 min, warned and skippable) | 12 | D9–D10 |
| F09 | It Lands | 4 | D13 |
| F10 | We Hear You | 3 | E4 |
| F11 | All That Remains | 4 | E13 |
| F12 | Westport Falls | 4 | F8 |
| F13 | The Second Light | 3 | G1 |
| F14 | Nobody Left but Us | 4 | G22 |
| F15 | It Lands in the Refuge | 4 | G29 |
| F16 | The Pattern (era closing) | 5 | G31 |
| | **Total** | **73** | |

Short scenes (Sc, under 3 minutes, inside missions) and radio bulletins (N, in the Interlude) carry the other
chronicle beats. *White* follows the presentation rules of the loss spec §6: never graphic; the deaths are told
through light, the map, the counter, radio voices and silence.

---

## 9. New verbs in Era 5

Rule V9 asks for at least 8 mechanics not seen before. Era 5 brings:

1. **Plot a track** on a sky chart (M01)
2. **Operate with light delay**: command a rover whose answer comes minutes later (M06, M07)
3. **Hold a cordon** in a modern army (M13)
4. **Mark targets** for aircraft (M15)
5. **Triage** in a field clinic (M16)
6. **Strike a joint**: fight a Bloom machine (M33, M52)
7. **Run a radio station**: tune, relay, read the list of names (M38, M59, arc 7)
8. **Design and test a plaque** (M42)
9. **Signal with light** (M43)
10. **Draw the enemy**: field sketches sent by radio (M46)
11. **Ration in compressed time** for a pocket of survivors (M48)
12. **Remake lost tools** from salvage (M55)

---

## 10. What the player can change in Era 5

| Fixed (every run) | Shaped by the player |
|---|---|
| Every chronicle event, date and number | Where the Immortal is on 17 June SR 11 (interception watch or shelters) |
| The explosion; Saelith and Aren at its centre | Aren's last words (from M03, M23 and his childhood memories); the last call |
| The Bloom's spread; every refuge but one falls | How many shelters exist in SR 11 (M22) |
| The plaques never work | Who stays and who boards (M54, M58); who is saved in each mission |
| The Vharr arrive in SR 52 | Alliances made at Lake City (M02); Saelith's stance and its echo |
| The fragment is always found | Whether Vaelor's reconciliation starts; which pockets learn which survival discoveries |

If Saelith left the Immortal because of abuse (design doc §3.3), the era still happens; family missions change
lead and tone (she lives elsewhere with Aren; the grief is mixed with guilt).

---

## 11. Open points

1. **Era hours.** Era 5 is planned at 80 hours (PR #12), about 72 of them story mode (PR #11: ~90% of each era).
   If those numbers change, Section 6 scales up or down. The spine stays, and so does the rule that only the spine
   (~10 hours) comes before the explosion.
2. **Roster rework.** C201–C250 need reassigning (chronicle §9); the provisional names in §7.4 can enter it.
3. **Arc mission lists.** Each arc in Section 6 needs its own `data/missions/era5-<arc>.json`.
4. **Depends on unmerged PRs.** Links in this file point to documents from PRs #8, #10, #11 and #12. They resolve
   once those are merged.
