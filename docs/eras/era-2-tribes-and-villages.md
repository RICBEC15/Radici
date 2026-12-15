# Radici — Era 2: Tribes & Villages

> Agriculture, property, rites, first wars. And a courtship that ends in a question.

Version 0.1 · 2026-11-28 · Builds on [01-design-document.md](../01-design-document.md),
[02-technical-architecture.md](../02-technical-architecture.md), [era-1-band.md](era-1-band.md) and the Era 2
roster in [04-characters.md](../04-characters.md) (C051–C100).

| | |
|---|---|
| **Length** | ~110 h for a completionist (design doc §7); the courtship and the engagement take ~15–25 h of a focused story run |
| **In-game time** | open-ended; the courtship usually ends in an engagement about 3 in-game years after the village is founded (warm player) |
| **Population** | one village of ~60–80 people at founding, growing to several villages and ~300–600 people in the region |
| **Signature moments** | The first field, the first granary, the planting festival, the first raid, the first temple; the courtship and **the engagement** |
| **Transition crisis** | Population boom vs. famine (era 3 is not built yet; see §10) |
| **Simulation code** | [`sim/`](../../sim/README.md): `src/villages.cpp` (villages, stores, raids), `src/story.cpp` (the personal story), `src/chapters.cpp` ("Start at…") |

---

## 1. Purpose of the era

Era 2 is where the species stops walking. The band that survived Era 1 settles at its best site and, over a few
generations, learns to sow, store, own, worship and fight for what it owns. The same rule as Era 1 holds:
**nothing is unlocked from a tree**. Fields, pots, granaries, property, chiefs, councils, festivals, temples and
raids are all discoveries that emerge when the right conditions, materials, needs and minds meet, and they can be
lost again.

For the personal story, Era 2 is the **courtship**. The Immortal and the elf, Saelith (C001), met at the end of
Era 1. In Era 2 the village becomes the stage of their relationship, until the player asks her to marry them.

### What Riccardo asked for (2026-11-28) and how this spec reads it
1. **Era 2 up to the engagement.** The scripted personal story runs from the Meeting (Era 1) to the engagement
   (Era 2). Every Moment before the engagement is specified here and implemented in the simulation.
2. **After the engagement the game is free.** No more scripted story beats for now: no wedding, no son, no
   loss yet. The player lives in the world with Saelith at their side, guides the villages, travels, fights,
   and lives the open-ended part of their relationship (time together, her requests, intimacy as decided in
   design doc §3.7). The later beats in design doc §3.2 (wedding in Era 3, son in Era 4, the loss at the start of
   Era 5) stay the plan for later updates; when they are written they pick up from the free part.
3. **A way to start right before an event.** "Start at…" in the main menu lets a new game begin just before a key
   event, with the world generated in a plausible state (§11).

## 2. Design pillars for this era

1. **The first field is a bet.** Farming feeds more people than foraging, but a village that lives on its fields
   starves harder than a band when the harvest fails. Every advantage has a price (design doc pillar 6).
2. **Mine and ours.** Property makes villages richer and more restless; shared fields keep them calmer. Chiefs
   and councils compete for how the village is governed.
3. **Rites make time.** The planting festival turns the year into a calendar, and the calendar is where the
   courtship lives.
4. **War is born from hunger and memory.** Raids come from crowding, famine, a custom of raiding and the wish for
   revenge. Peace is an idea too, and it has to be invented.
5. **She is not a reward.** The courtship can go well or badly; the engagement is her choice as much as the
   player's.

## 3. The world of Era 2

### 3.1 The site
- The same procedural region as Era 1 (design doc §5.4). The village is founded where the band was when the
  Transition crisis came (the region map, still to come, will let the player choose the site among several).
- Each band's land has its own **Era 2 materials**, drawn at world creation from their own random stream so Era 1
  is unchanged: wild grain (85% of bands), clay (75%), wild goats (60%), flax and fibre (60%), wild horses on the
  steppe (30%), green stones with copper (25%).

### 3.2 Seasons and the farming year
- Spring: sowing; the planting festival on the 10th day of spring for villages that hold it.
- Summer and autumn: harvest. A village that farms fills its **store**.
- Winter and spring: the village eats from its store. With food in store, hunger in the lean seasons falls by
  45%. With an empty store a farming village is in **famine**: hunger rises 20% above what it would be,
  because it has given up the long walks of the foragers.
- Every year each village draws a harvest between 65% and 135% of normal (rain, pests, blight). A run of bad
  years is what starves a village.

### 3.3 Stores
| | Holds (lean seasons) | Spoils per day |
|---|---|---|
| Baskets and pits (any village) | 1.0 | 0.2% |
| + Pottery | 1.4 | 0.15% |
| + Granary | 2.0 | 0.05% |

1.0 feeds the whole village through one winter and spring. Property, the granary, tally sticks, the planting
festival and herds each raise the yield (+25%, +10%, +10%, +10%, +15%). Crowding lowers what each person
gathers and raises what the village eats.

### 3.4 Carrying capacity
Villages feed far more people than bands. On top of the Era 1 capacity of a band's range, a village adds the
land it works: +70 people with fields, +25 with herds, +25 with a granary. The region's capacity grows the same
way. Crowding still lowers fertility and still makes villages split: at about 150 people a village founds a
**daughter village**, which takes its share of the store.

### 3.5 Neighbours
The other bands of Era 1 settle too: on their own when they reach the Era 1 conditions and their own Transition
crisis, or when they learn farming from a village (three people holding it at working fidelity is enough). The
roster gives the neighbours faces: Dorrik's hill raiders (C060), Kuna's horse clan on the steppe (C077),
Senna's lake-dwellers on stilts (C086), Ezer's village (C084).

## 4. The Immortal in Era 2

The Immortal keeps every Era 1 action (Teach, Inspire, Calm, gifts; era 1 spec §4.2). New in Era 2:

| Action | In Era 2 | Cost and risk | Code |
|---|---|---|---|
| **Settle** | Answer the Transition crisis: found the village (Era 2 begins). | Without an answer, the band settles on its own after two years. Migrating instead needs the region map. | `settle()` |
| **Mediate** | Stand between two feuding bands. | 0.4 Influence, Resistance +0.1. Two years of peace; tension drops to 0.2. | `mediate()` |
| **Teach in a village** | Demonstrate sowing, firing clay, building a granary. | As in Era 1. Prerequisites still apply: nobody learns pottery without fire. | `teach()` |
| **Fight** | Defend the village or join a raid, in visible 3D combat. | When the Immortal's village fights, its side is 25% stronger. The Immortal can fall (era 1 spec §4.3). | in the raid model |
| *Personal acts* | Bless a field, mark a boundary stone, carry the first sheaf, speak at the council, refuse to take sides. | Each becomes material for the village's memory and myths. | with the personal layer |

The Immortal's people are the **lineage** of the first band: the band and every band or village that split from
it. The Immortal walks with the largest of them (`Simulation::playerBand()`).

## 5. Population: from band to village

Era 2 still simulates every Life at full detail (LOD tiers T0/T1). New in Era 2:

- **Village life practises its techniques every day.** In a village, fields, herds and pots are worked daily, so
  the techniques that ease hunger are reinforced even when nobody is hungry.
- **Herds bring sickness.** A village with herds has 35% more illness (the zoonoses that kill Belu's family,
  C055). Boiling water lowers illness in a village by 25% (Wynna, C083).
- **Violence** is a new cause of death (raids, §8).
- New memories: **raided** (by whom) and **famine**. They feed revenge, the peace offering and the first
  laments.

## 6. Culture: Era 2 ideas

### 6.1 Rules carried over from Era 1
Memes, fidelity, variants, practice and forgetting, loss and rediscovery all work as in Era 1 (era 1 spec §6).
Every Era 2 recipe needs a **village** (`CondSettled`), so no Era 2 idea can appear in Era 1; Era 2 ideas can
still travel to unsettled bands by contact and pull them into settling.

### 6.2 New conditions
| Condition | When |
|---|---|
| Settled | the band lives in a village |
| Store | food in store |
| Famine | a farming village in winter or spring with an empty store |
| Crowded | more people than the land feeds |
| Herds | the village keeps animals |
| Raided | the village was raided in the last two years |
| Festival | the planting festival is being held (7 days) |

### 6.3 Era 2 recipes (v0.1, in `sim/src/culture.cpp`)

| Idea | Route(s) | Needs | Prerequisites | Effect in the simulation | Roster face |
|---|---|---|---|---|---|
| Cultivation | wild grain · wild grain in a famine (faster) | hunger | — | hunger −20%; +70 capacity; fills the store | Toren (C053) |
| Herding | wild goats | hunger | — | hunger −10%; +25 capacity; yield +15%; illness +35% | Belu (C055) |
| Pottery | clay in the village fire | hunger | fire keeping | hunger −5%; store holds more, spoils less | Kirra (C056) |
| Granary | a village that farms | hunger | cultivation | +25 capacity; store ×2, spoils least; yield +10% | Hadra (C052) |
| Weaving (the loom) | fibre, in the cold | warmth | hide clothing | warmth −20% | Tavi (C069) |
| Palisade | after a raid, straight wood | safety | knapping | safety −20%; defence +50% | Ottar (C063) |
| Brewing | food in store | — | cultivation, pottery | belonging −5%; harvest feast | Mael (C064) |
| Copper | green stones in a hot fire | — | pottery, fire making | safety −10%; fighters +30% | Ubo (C073) |
| Horse taming | wild horses | — | herding | safety −5%; raiders +30% | Fyr (C076) |
| Boiled water | sickness from the herds, a death | — | pottery | illness −25% | Wynna (C083) |
| Tally sticks | food in store | — | cultivation, proto-words | yield +10% (less waste) | Talo (C082) |
| **Property** (norm) | a crowded village | hunger | cultivation | hunger −5%; yield +25%; tension +0.001/day | Assim (C054) |
| **Shared fields** (norm) | — | belonging | cultivation | belonging −5% | Oya (C093) |
| **Chiefdom** (norm) | — | safety | — | safety −10%; fighters +10%; tension +0.001/day | Omo (C057) |
| **Council** (norm) | — | belonging | pointing grammar | belonging −5%; tension −0.001/day | Corrin (C070) |
| Raiding (norm) | a famine · after being raided | hunger | — | makes raids possible without famine; tension +0.002/day | Dorrik (C060) |
| Peace offering (norm) | after a raid with deaths | — | gift exchange | makes peace possible; tension −0.001/day | Shen-Ka (C058) |
| Planting festival (rite) | food in store | belonging | cultivation, burial | belonging −10%; yield +10%; festival every spring | Valla (C059) |
| Sacred place (first temple) | during the festival | — | planting festival | belonging −10% | Haam (C071) |
| Tomb mound | a death | belonging | burial | belonging −5% | Edda (C075) |
| Lament | a death | belonging | proto-words | belonging −5% | Ama-Lia (C090) |
| Marks on clay (proto-writing) | food in store, clay | — | tally sticks, pottery, property | the seed of writing (Era 3) | Hesta (C096) |

Chiefdom and council are separate ideas that can live in the same village; the one with more carriers decides how
the village is governed. Property and shared fields can also live side by side, each with its own effects; the
balance between them shows in the village's yield and in its tension.

## 7. Events (simulation thresholds told as moments)

| Event | Trigger in the simulation | Authored face |
|---|---|---|
| **The Shifting Sky** (Transition crisis) | Era 1 conditions met (era 1 spec §10), then the next climate shift (a cold swing of −0.25) | the band asks the stranger: stay or go? |
| **The Village** | the band settles | Hadra (C052), Sibb (C068) who remembers the hunters |
| **The First Field** | cultivation discovered | Toren (C053) |
| **Mine** | property discovered | Assim (C054) |
| **The Hungry Spring** (Famine) | a farming village runs out of food in winter or spring | Raska (C074), the fool who predicted it |
| **The Planting Festival** | every spring, in villages that hold the rite | Valla (C059) |
| **The First Temple** | sacred place discovered | Haam (C071), Nell (C072) |
| **The First Raid** | the first raid of the region | Omo (C057), Shen-Ka (C058) |
| **War** | three raids between the same two villages within five years | Kael (C092) |
| **The Peace Offering** | peace made | Shen-Ka (C058) |
| **The Daughter Village** | a village over ~150 people splits | Oya (C093), Pirro (C094) |
| **The Grey Visitor** | rare, late in the era | C099, C100: a circular burn, cattle taken at night |

## 8. Raids and the first wars

- Each band has a **tension** (0–1). It rises with crowding, famine, property, a war chief and the custom of
  raiding, and falls with councils, gift exchange, the peace offering and peace itself.
- Above 0.55 a band with the custom of raiding (or in famine) may raid: the chance grows with tension. The target
  is the band it wants revenge on, or the neighbour with the fullest store.
- **Strength** = the men aged 16–45 (each 0.5 + aggression), times weapons and tactics: spear +20%, copper +30%,
  horses +30% when attacking, a chief +10%, palisade +50% when defending, the Immortal +25%.
- The winner takes half the loser's store. Fighters fall on both sides (4% of the winner's, 12–14% of the
  loser's). The raided village remembers, wants revenge (+0.3 tension) and names the raiders its enemy.
- Three raids between the same two bands within five years are a **war**. Peace comes from the peace offering
  (either side), from the Immortal's mediation, or from exhaustion.
- In the game a raid is a visible 3D battle with hundreds of fighters (roadmap Phase 5) when the Immortal is
  there; elsewhere it is resolved by the simulation and told in the Chronicle.

## 9. The personal story: from the Meeting to the engagement

### 9.1 How the story works
- The story is made of authored **Moments** (design doc §3.2). Each Moment has conditions in the simulation
  (season, village, festival, stores) and in the relationship (Bond, shared language, which Moments came first).
  When they are met, the Moment is offered. The player can live it (choosing one of its answers), postpone it,
  or miss it.
- **Bond** (design doc §3.3): affection, trust, respect, safety, resentment, 0–100. Every answer moves them.
- **Shared language** (0–1) grows every day they spend together; some Moments need it.
- **Time together** builds familiarity (affection and trust slowly up to 60 and 55); the deeper steps only come
  from the Moments. **Neglect** (30 days apart) makes her sad and distant: affection slowly falls, never below
  25, and resentment rises. She never leaves for neglect.
- A Moment with a window is missed if the window closes. A missed Moment costs a little affection and comes back
  once; after a second miss it is gone for this run. Some Moments (the quarrel, the reconciliation, defending
  the grove) wait for the player.
- Stages: **Not met** → **Trust** (from the Meeting) → **Courtship** (once the Immortal's band lives in a village
  and she has shown them her people) → **Engaged** (from here the story is free).

### 9.2 The Moments

Choice 1 is always the warmest answer. Deltas are affection / trust / respect / safety / resentment.

| # | Moment | When (simulation and story) | Window | Answers |
|---|---|---|---|---|
| 1 | **The Meeting** (Era 1, fixed) | 2 h 50 of play and a winter; at 4 h whatever the season (moved from ~hour 10 to ~hour 3 by Riccardo, 2026-12-08) | waits | tend her wound (+8/+10/+5/+10/0) · leave food and step back (+4/+12/+8/+12/0) · call the band (−2/−5/0/−10/+3) |
| 2 | **Shared Food** | 20 days after the Meeting | 40 days | cook for her · let her choose first · eat apart |
| 3 | **The First Common Word** | 30 days later, trust ≥ 20, shared language ≥ 30% | 60 days | say her name · teach her the band's word · laugh at her accent |
| 4 | **Her People** | 60 days later, affection ≥ 30, trust ≥ 35 | 90 days | bow to her elders · bring a gift · ask about their magic |
| 5 | **Defending the Grove** | 90 days later, affection ≥ 30, trust ≥ 40 | waits | fight at her side · shield her · let her fight alone |
| 6 | **Village Songs** (Mirrin, C079) | courtship, in the village, shared language ≥ 50% | 60 days | sing with her · listen · leave the fire |
| 7 | **The Honey Gift** (Mosse, C095) | after 6, affection ≥ 45, food in store | 90 days | give it in secret · give it before the village · keep it |
| 8 | **Journey to the Sea** (her own goal) | after 6, affection ≥ 50, trust ≥ 45 | 120 days | walk with her to the shore · race her into the waves · turn back halfway |
| 9 | **The Planting Festival** (Valla, C059) | after 6, during the festival; a village that never learns the rite gathers for its first good harvest after three years | 7 days | dance with her · watch her dance · leave early |
| 10 | **The Quarrel** (Iorveth-Nal, C088) | after 9, the village farms (the fields eat the elven forest) | waits | take her side (−2/+4/+6/−2/+6) · ask for time · take the village's side (−8/−4/+2/−4/+14) |
| 11 | **Reconciliation** | 15 days after 10 | waits | say you were wrong (+8/+8/+4/+6/−12) · walk her to the grove · explain yourself |
| 12 | **The Round House** (Adu, C080) | after 6, affection ≥ 60, in the village | 120 days | build it together · let her choose the place · build it alone |

The quarrel always costs something: every answer raises resentment, and only the reconciliation brings it down.
That is intended: the courtship has a low point before the engagement.

### 9.3 The engagement
- The proposal is **staged by the player** (design doc §3.2): a **place** (the village, her people's grove, the
  sea, the festival ground), **words** (simple, a promise, or her own language) and a **gift** (none, honey, a
  carved stone, woven cloth, flowers).
- It is open when the courtship is ready: the planting festival and the reconciliation have been lived, and
  affection ≥ 70, trust ≥ 65, safety ≥ 60, resentment ≤ 30, and no other Moment is waiting.
- Asked too early, she answers **"not yet"**, tenderly; no penalty, the player can ask again later.
- When she says yes, places and gifts that echo what they lived together matter to her (the sea after the journey,
  the grove after she showed them her people, honey after the honey gift, her own language): they add to the
  Bond and to her memories of the day.
- Abuse can make her leave before the engagement can happen (§9.5).

### 9.4 After the engagement: the free part of the game
- The engagement is the last scripted beat of this version. From here the simulation offers **no more
  scripted Moments**: the player is free.
- She stays at the Immortal's side with her own AI and goals (design doc §3.3): she travels, fights, gives her
  opinion, and asks for things (protect her people, learn the village songs, see the sea again, understand why
  the Immortal does not age).
- **Intimacy** follows design doc §3.7 exactly, and this spec adds no detail to it. In the simulation it is only
  a question of consent: `askForIntimacy()` answers *yes* or *not tonight* from her Bond, her mood and what just
  happened (a death, a battle). She can also take the initiative herself when the Bond is high and they have been
  together recently. Asking again the same day after a no counts as pressure, which is abuse (§9.5). If either
  character was created from a photo the answer is never a scene, only a time skip. How a *yes* is shown
  (Explicit / Fade to black / Off) is a setting of the game layer, never of the simulation.
- When the later story is written (the wedding in Era 3 and what follows), it starts from this free part, from
  whatever life the player built.

### 9.5 Abuse and leaving (design doc §3.3)
- Hitting, threatening, humiliating, harming her people and pressuring her each cost safety, trust and affection
  and raise resentment. They are never rewarded.
- After three abuses with safety under 15, **she leaves**. She survives in the world. The way back is long: the
  Immortal must seek her out day after day; she returns only after at least two years and once safety is back to
  50, and she remembers (resentment stays).

## 10. Ending the era

The design doc's Era 2 crisis is **population boom vs. famine**. The simulation already produces both: villages
grow fast while the harvests are good and starve when bad years come in a row. `Simulation::era2Progress()`
measures how close the Immortal's lineage is to Era 3: a village of 120+ people, marks on clay, a governing norm
(chiefdom or council) and a sacred place, each held by at least ten people.

**Era 3 is not built yet.** When the conditions are met, nothing forces a transition: Era 2 goes on, free, for as
long as the player wants. The Discoveries screen shows what is missing for Era 3 and why.

## 11. "Start at…": begin right before an event

### 11.1 In the game
In the main menu, next to **New game**, **Start at…** lists the key events of the story so far. The player still
creates the Immortal and the elf first (or picks saved presets), then chooses where to begin:

| Chapter | Starts right before | Typical point in a story run |
|---|---|---|
| The Beginning | Day 1: the Immortal wakes alone | 0 h |
| A Winter Hunt | **The Meeting**: winter is coming, and something is wounded in the snow | ~3 h |
| The Shifting Sky | **The Settlement**: the Transition crisis asks to stay or go | ~22 h |
| The Planting Festival | **The festival** of the courtship | ~40 h |
| A Question to Ask | **The engagement**: she is ready, the proposal is up to the player | ~55 h |
| Promised | Just after the engagement: the free part of the game | ~56 h |

All chapters are available from the first launch (no unlocking). The menu text is spoiler-light.

### 11.2 How the world is generated
- The world is **not faked**. Its history is simulated from the seed, from day 1, with a **stand-in Immortal**
  (`Autopilot`) that plays gently: gift of fire, demonstrations, inspire and calm, settle when asked, mediate the
  village's wars, spend every day with her and give the warmest answer to every Moment. It also teaches the
  band the key ideas it lacks for the era, so the history gets there in a plausible time.
- The simulation stops on the day the chapter's event is ready: the Meeting is waiting to be offered, the
  Transition crisis is waiting for an answer, the festival Moment is waiting, or she is ready for the proposal.
  The player starts right there.
- Everything that happened is real: the band's names, its dead, its ideas, its feuds, the Moments already
  lived with her (all with warm answers), her Bond. The Chronicle and the History Book hold that history, and
  the opening recap ("the years you don't remember") is written from it.
- If a history does not reach the event within 450 in-game years, it is replayed from a derived seed (up to
  three histories). In the tests and in the 4-seed chapter runs below, every chapter was reached on the first history.
- Generating a world takes about 1 second (A Winter Hunt) and 2–15 seconds (the Era 2 chapters) on
  today's code. The loading screen shows the Chronicle being written as the years pass
  (`startAtChapter(..., progress)`).
- The photo rules travel with the characters: if the Immortal or the elf was created from a photo, the mark is set
  before the history is generated.

## 12. Balancing

Targets are in in-game years. They are checked with the headless runner (`radici_headless`, see
`sim/README.md`). Results below: 12 worlds × 250 years, "warm stand-in player" = the Autopilot.

| Measure (12 worlds × 250 years) | Result |
|---|---|
| Era 1 key ideas | identical to the Era 1 spec (Era 1 is untouched) |
| The Meeting | 100% of worlds, median year 9 (re-measured 2026-12-15 after the move to ~hour 3: 12 worlds × 40 years) |
| Era 2 conditions ready (village-sized band) | 50% of worlds, median year 110 |
| The Immortal's village founded | 50% of worlds, median year 112 |
| Engaged | 50% of worlds (every world with a village), median year 115, **3 years after the village** |
| Moments lived / missed | median 12 lived (all of them), 0 missed |
| Raids on or by the lineage | every world, median 6 |
| Wars / peace made | wars in 41% of worlds; peace in every world that had a village |
| Famines (whole lineage, all villages) | median 35 over ~140 settled years |
| Violent deaths | median 26 per world |
| Lineage population | median peak 549, final 458 |
| Cultivation, granary, weaving, palisade, brewing, lament, shared fields, tomb mound | ~50% (every settled world) |
| Pottery, festival, sacred place | 41–50% |
| Copper, herding, chiefdom, property, boiled water, tally sticks | 25% |
| Horse taming | 16% |
| Council, clay marks | **0%: still to tune** |

"Start at…" (4 seeds, guided history):

| Chapter | Reached | Years simulated | Seconds |
|---|---|---|---|
| A Winter Hunt | 4/4 first history | 28 | ~1 |
| The Shifting Sky | 4/4 | 42–97 | 2–14 |
| The Planting Festival | 4/4 | 45–101 | 2–14 |
| A Question to Ask | 4/4 | 45–101 | 3–15 |
| Promised | 4/4 | 45–101 | 2–15 |

Known gaps, honest:
- Only half of the unguided worlds reach the Era 2 conditions in 250 years: the slow part is Era 1's language
  and symbols. The chapter starts get there through guidance; the free game gives the player time.
- Council and clay marks never spread on their own yet, so `era2Progress().ready()` (the gate to Era 3) is not
  reached in these runs. Era 3 is not built, so nothing is blocked today; they will be tuned with Era 3.
- In the guided histories the festival, the quarrel and the reconciliation fall close together, so the
  engagement chapter starts within the same year as the festival. Real players will take longer.

## 13. Technical notes and status

- Conventions are unchanged (era 1 spec §13). New random streams: `Era` (transitions), `Story` (her mood, her
  initiative), `War` (raids, peace). Era 2 materials use their own founding stream, so Era 1 founding is identical.
- Content memes now have compile-time ids (`memeId("tech.cultivation")`), checked against the registry in the tests.
- Saves: two new **optional** chunks, `VILL` (era and per-village state) and `STRY` (the personal story). Saves
  written before Era 2 have neither and load as an Era 1 world before the Meeting (tested).
- **Implemented now**: Era 2 materials and recipes, the Transition crisis and settling, village stores and
  famine, capacity from fields and herds, daughter villages, herds' sickness, rites (festival, harvest feast),
  tension, raids, wars and peace, mediation, the full story to the engagement (Bond, Moments, missing and
  postponing, neglect, abuse and leaving, the proposal), consent after the engagement, the photo rule, "Start at…"
  chapters with a stand-in Immortal, tests for all of it.
- **Next**: the region map (choosing the village site, Migrate, fields as places), casting roster characters
  C051–C100 onto Lives, Saelith's own goals as requests, Era 3 (writing, law, the wedding).

## 14. Named characters in Era 2

Era 2 owns roster entries **C051–C100**. As in Era 1, apart from the core characters (★: Liraen, Iorveth-Nal,
the Grey Visitor) they are **cast** onto real Lives when the matching situation happens: the first Life to
discover cultivation becomes Toren (C053), the war chief of the first raid becomes Omo (C057), the widow who
brings the first peace offering becomes Shen-Ka (C058). The faces of each discovery and event are in §6.3 and §7.
Mirrin (C079), Mosse (C095), Valla (C059), Adu (C080) and Iorveth-Nal (C088) are the faces of the courtship
Moments.

## 15. Open questions
- Should the player be able to choose the village site when settling (needs the region map)?
- How much should the villages' wars involve Saelith's people (Ezer, C084, wants her as a hostage)?
- Should "Start at…" offer a choice of temperament for the stand-in Immortal (warm, distant, ruthless), so the
  generated past can be darker?
