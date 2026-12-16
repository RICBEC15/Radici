# Radici — Era 1 in detail: The Band

> Fire, tools, language, taboos, survival. The Immortal wakes alone, is taken in by a band of hominins, meets
> Saelith three hours later, and walks beside the band for a century or two until the sky changes.

Version 0.1 · 2026-12-08 · Owner: Riccardo (RICBEC15)

This is the **full written plan of Era 1**: its timeline, every discovery, every major mission, the people and
the films. It builds on, and must stay consistent with:

| Document | What it owns | Status on 2026-12-08 |
|---|---|---|
| [`docs/eras/era-1-band.md`](../era-1-band.md) | Simulation rules of Era 1 (Lives, memes, recipes, balancing) | on `main` (PR #4) |
| `docs/05-missions.md` | Mission rules: ≤ 30 min, variety rules V1–V10, archetypes, films, hours per era | PR #11, open |
| `data/missions/era1-opening.json` | The opening as data, checked by `tools/missions/check_missions.py` | PR #11, open |
| `docs/eras/era-2-tribes-and-villages.md` | The courtship Moments, the Transition, "Start at…" | PR #7, open |
| `docs/story/invasion-chronicle.md` | The Hollow and the invasion (Eras 5–7) | PR #12, open |
| [`docs/04-characters.md`](../../04-characters.md) | The Era 1 roster C001–C050 | on `main` |

Where this text and the simulation spec disagree on a **rule or a number of the simulation**, the spec wins.
Where they disagree on **what the player plays and in which order**, this text wins, and the spec and the mission
data are updated to match (see §11).

### Decisions this text applies

- **The Meeting with the elf is at about hour 3 of play** (Riccardo, 2026-12-08). It was about hour 10. The first
  three hours are now the shortest possible road from waking alone to her (§5.1).
- **The 500+ hours are story mode** (Riccardo, 2026-12-08): a run in story mode is about 90% of each era
  (`05-missions.md` §3: ~36 of Era 1's 40 hours); the rest are missions the player skips or lets expire. There is
  no "short story run" that skips most of the era. Free roam stays possible  and is never needed.
- **Missions last at most 30 minutes** (design budget ≤ 25), almost never repeat, with films between them
  (Riccardo, 2026-12-07; `05-missions.md`).

> **Only the Immortal is immortal (Riccardo, 2026-12-16).** Every other living being lives at most 500 years;
> Saelith is the one exception (design doc §2, "Lifespans", PR #21). Elves' bodies show no age and then fade in a
> season, and an elf's name, kin-place and songs pass to an heir. So Vaelor, Myrrwen and Tahl in this era are
> members of lines of heirs: when the same name returns in a later era, more than 500 years on, it is an heir, not
> the same elf (`docs/story/lifespans.md`).

---

## 1. The era at a glance

| | |
|---|---|
| **Play time** | ~40 hours planned, of which **~36 h in a story-mode run** (`05-missions.md` §3); the other ~4 h are missions a run skips or lets expire. |
| **Missions** | ~117 of at most 30 minutes: **30 spine** (the Immortal, Saelith, the elves, the mystery), **20 turning points** (discoveries, crises, the Transition), **55 character** missions (the Era 1 roster), **~12 systemic** (built by the Mission Director from the simulation) |
| **Films** | 14 films, ~60 minutes (§9) |
| **In-game time** | ~100–250 years, 4–10 generations of humans. The Immortal and the elves do not age. |
| **People** | 3 bands at the start (~70 Lives), up to ~300 in the region; 48 named roster characters appear in Era 1 (C001, C003–C050; C002 Aren is born in Era 4) |
| **Signature moments** | Waking alone · being taken in · **the Meeting (~hour 3)** · the first fire · the first word · the first grave · the first story · the Watcher |
| **Ends with** | The band holds fire making, grammar, a burial rite or origin story, two norms and a food surplus; then the climate shifts and the band must **settle or migrate** (the decision is mission E2-M01, first of Era 2) |

### 1.1 What the player learns in Era 1

1. **You do not command, you influence.** Teach, Inspire, Calm, gifts, protection, withholding. Every push
   raises Resistance (`era-1-band.md` §4.2).
2. **Ideas live in people.** A technique with one carrier can die with him (mission E1-M15 *Ideas Die*).
3. **Time moves on without you.** Between missions years pass. Children you saved grow old. The Immortal and
   Saelith stay the same, and the band notices.
4. **She is a person, not a reward.** Saelith arrives early, wounded and armed, with no shared word. Everything
   between you is built by what you do.

---

## 2. Timeline

### 2.1 Play hours and in-game years (reference run)

Play hours are a completionist's reference path. In-game years are the medians of a "light-touch Immortal" in
the headless runner (`era-1-band.md` §12); a real run moves them by decades. Missions are ordered by the
simulation (the Mission Director, `05-missions.md` §6), so a discovery that comes early in one world comes late
in another, and its turning-point mission moves with it.

| Act | Play hours | In-game years | What it is about | Main beats |
|---|---|---|---|---|
| **I. Alone** | 0:15–2:30 | year 0 (one autumn) | survive, find the band, be taken in | Waking · The Cold Night · Tracks · Oru's Judgement · first Teach |
| **II. The Meeting** | 2:30–5:00 | year 0–9 (the first winters) | the elf, before the band knows | The White Hunt · **The Meeting** · No Shared Words · Tiv's Secret · Where She Goes at Dawn |
| **III. Stone and Fire** | 4:30–13 | years 1–15 | the first discoveries, the first deaths, fire | Sharp Edge · Ideas Die · The First Grave · The Burning Hill · Grath's Fire · Stolen Fire · Shared Food |
| **IV. Words** | 13–21 | years 15–50 | language, names, rules, the first story | Tomorrow · A Sound for the Stranger · The First Common Word · the first taboo · Words That Join |
| **V. Her People** | 21–30 | years 50–90 | the elves, the wider land, the northern raiders | Her People · The Silent Hunt · Defending the Grove · Shaak · the coast · Wenn |
| **VI. The Old Ones Go** | 30–37 | years 90–140 | the first generation dies; the stranger who does not age | Oru's Last Fire · The Smooth Stone · The Watcher · Older Than Oru's Grandmother |
| **VII. The Shifting Sky** | 37–40 | years 100–160+ | the conditions of the Transition are met; the climate turns | Fen's warning · the last turning points · film *The Sky Turns* → E2-M01 |

### 2.2 How time passes between missions

- Inside a personal mission time runs at ×1 (one in-game day ≈ 20 real minutes).
- Strategic missions and Interludes run compressed: in Acts I–II days pass between missions, in Act III months
  to a few years, from Act IV on years to decades.
- The Meeting is fixed in **play time**, not in in-game time: it is offered after about 2 h 50 of play in winter,
  and at 4 h whatever the season (`story.cpp`, PR #7; median in-game year 9). The Interlude before *The White Hunt* runs time forward to the first winter
  if needed.
- From Act IV on, every Interlude shows what time did: who was born, who died, which idea spread or was lost.
  The **Years Turn** film (E1-F06) shows the first big jump the first time.

---

## 3. The world of Era 1 (summary)

The rules are in `era-1-band.md` §3; this is what the player sees.

| Place | What it gives | Where it is used |
|---|---|---|
| River valley and ford | herds crossing, flood risk, meetings with other bands | E1-M14, E1-M17, E1-M26, E1-T07 |
| Steppe and plain | lightning fires in the dry season, herds, hyenas | E1-M01–M03, E1-M22 |
| Forest edge and old forest | wood for spears and fire, the elves' land | E1-M09–M12, E1-M34, E1-M35 |
| Karst hills and caves | shelter, cave lion and cave bear, walls to paint | E1-M16, E1-C19, E1-C29, E1-T10 |
| Coast and shellfish beaches | food in famines, Yara's band | E1-T12, E1-T13 |
| Volcanic field | obsidian, warm ground, vents that keep fire | E1-C44 |
| Wetland and reed marsh | reeds, birds, children who hide | E1-M05 |
| Mountain pass | the way to the southern valleys, migration | E1-C22, E1-T15 |

**Materials** decide what each band can discover: flint (70% of bands), ochre (50%), pyrite (25%), obsidian
(15%), plus clay, fibre plants and straight wood. **Neighbours**: Red Ochre (Gorru, C022), the coastal band
(Yara, C042), the northern band (Shaak, C045), and the elves of the old forest (hidden, not a band of the
simulation; §7.2).

---

## 4. Discoveries

There is no tech tree. Every discovery is an idea (a **meme**) that emerges when conditions, materials, a need
and a mind meet, and then lives or dies by transmission (`era-1-band.md` §6). This section lists **every idea of
Era 1**: the 16 already running in the simulation and 18 more planned for the next version of
`sim/src/culture.cpp`. Each has the mission where the player lives it, so the discovery is played, not only read
in the Chronicle.

Columns: **Route** = how it can be discovered · **Pre** = ideas needed first · **Effect** = what it changes in
the simulation · **Mission** = where the player lives it.

### 4.1 Stone and tools

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Sharp flake | in sim | struck flint · found obsidian | — | hunger | hunger −10% | Iyo (C011) | E1-M13 *Sharp Edge* |
| Knapping | in sim | practice on flint or obsidian | sharp flake | hunger | hunger −10%, safety −5% | Iyo, Bram (C028) | E1-M07, E1-M15 |
| Obsidian blade | planned | obsidian in range, a master knapper | knapping | hunger | hunger −5%, hide work faster (clothing +20% learning) | Iyo (C011) | E1-C44 *Black Glass* |
| Cord | planned | fibre plants, idle hands in winter | mimicry | — | prerequisite of hafting, raft and nets; carrying sling: child deaths on the march −20% | Silu (C030) | E1-C21 *Twisted Fibres* |
| Spear | in sim | straight wood | knapping | safety | hunger −15%, safety −25% | Kesh (C007) | E1-T05 *Reach* |
| Hafted point | planned | spear + a sharp edge + cord | spear, cord | safety | hunger −5%, safety −10%, hunts of big game possible | Draz (C037) | E1-C29 *The Cave Bear* |
| Log raft | planned | river, straight wood, a need to cross | cord | — | rivers stop being borders: range +25%, contact with far bands | Kalo (C047) | E1-C39 *The Raft* |

### 4.2 Fire

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Fire keeping | in sim | lightning fire nearby · the Immortal's gift of fire | — | safety (lightning route) | with a living fire: warmth −45%, safety −20% | Grath (C010) | E1-M22 *The Burning Hill*, E1-M23 *The Ember* |
| Fire making | in sim | friction (dry wood) · sparks (pyrite) | fire keeping + knapping or sharp flake | warmth | relights the fire whenever it goes out | Mika (C038) | E1-T04 *Fire from Nothing* |
| Cooking | in sim | meat dropped in the band's fire | fire keeping | hunger | hunger −15% while the band has fire | — | inside E1-M23 (a sting) |
| Roasted roots | planned | a hungry spring, roots that are bitter raw | fire keeping | hunger | hunger −10% in spring, region feeds +10% | Varu (C033) | E1-C25 *Bitter Roots* |
| Burn lore | planned | a burn in the band after fire is kept | fire keeping | — | burn and wound deaths −30% | Nembe (C009) | E1-C07 *Burns* |
| Night watch (norm) | planned | a predator attack at night | fire keeping, mimicry | safety | safety −10% | Hollo (C026) | E1-C18 *The First Night Watch* |

### 4.3 Food and the living world

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Marrow | planned | following predators to their kills | sharp flake | hunger | hunger −5% in winter | Ruk (C018) | E1-C12 *Marrow* |
| Shellfish gathering | planned | coast in range, a famine | — | hunger | hunger −10% on the coast | Phae (C021) | E1-T12 *The Hungry Year* |
| Wolf companions | planned | wolf pups near a camp with fire and scraps | fire keeping | safety | safety −10%, hunting +10%; the dog line begins | Tesh (C019) | E1-C13 *The Wolf Pup* |
| Weather lore | planned | a storm or a hard winter remembered by 3+ | proto-words | — | hunger −5% in winter; warns of lightning fires and floods (missions offered earlier) | Fen (C039) | E1-C31 *Reading the Sky* |
| Hide clothing | in sim | winter, hides | knapping | warmth | warmth −30% | Sura (C013) | E1-T02 *Skins Before the Frost* |

### 4.4 Language and mind

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Mimicry | in sim | — | — | belonging | belonging −10% | the band | E1-M07 (the first Teach is mimicry) |
| Proto-words | in sim | — | mimicry | belonging | belonging −15%, everyone learns 1.5× faster | Ama-Tu (C008) | E1-M28 *Tomorrow* |
| Pointing grammar | in sim | — | proto-words | — | belonging −10%, everyone learns 2× faster | Ama-Tu (grown) | E1-T08 *Words That Join* |
| Rhythm | planned | bones and a fire night | mimicry | belonging | belonging −5%, festivals possible | Kemi (C034) | E1-C26 *Bone Drum* |
| Games | planned | children with free time | mimicry | belonging | belonging −3%, children learn 1.2× faster | Tiku (C029) | E1-M18 *Pebbles* |
| Route lore | planned | a long journey survived and told | proto-words | — | Migrate reaches far regions; the pass is known | Ondo (C031) | E1-C22 *The Pass* |

### 4.5 Death, belief and story

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Burial | in sim | a death in the band | mimicry | belonging (grief) | belonging −10% | Sura (C013) | E1-M19 *The First Grave* |
| Ochre symbol | in sim | a death, ochre in range | — | belonging | belonging −5% | Muun (C017) | E1-T10 *Hands on the Wall* |
| Cave painting | planned | a cave, ochre and charcoal | ochre symbol | belonging | belonging −5%; stories painted are forgotten 50% slower | Muun (C017) | E1-T10 |
| Origin story | in sim | told around the fire after a death | pointing grammar + burial | — | belonging −10%; prerequisite of Era 2 ritual | Dhaan (C014), Ewa (C027) | E1-T09 *The Night of the First Story* |
| Myth of the stranger | planned (generated) | memories of the Immortal's acts held by 5+ Lives | proto-words | — | belief with 3 variants: **spirit** (Resistance −10%), **ghost** (no effect), **demon** (Resistance +20%, Zhul's variant). Feeds Era 3 religions | Ewa, Zhul (C023) | E1-M29, E1-M33 |

### 4.6 Society and norms

| Idea | Status | Route | Pre | Need | Effect | Face | Mission |
|---|---|---|---|---|---|---|---|
| Gift exchange | in sim | contact with neighbours | — | belonging | hunger −5% | Hasi (C040) | E1-M26 *Strangers at the Ford* |
| Taboos (generated) | in sim | a shared poisoning remembered by 4+ survivors | — | — | holders avoid that food; ~30% blame the wrong food | Isk (C048) | E1-T03 *The Poisoning* |
| Kin law (norm) | planned (generated) | a killing inside the band remembered by 4+ | proto-words | safety | killings inside the band −80%; exile becomes possible | Ka (C020) | E1-T07 *The First Law* |
| Exile (norm) | planned | kin law + a broken taboo | kin law | — | the band can cast out; the exiled may join raiders | Taav (C035) | E1-C27 *The Exile* |
| Intermarriage (norm) | planned | gift exchange with the same band for 10+ years | gift exchange | belonging | mates from the other band; genes and ideas flow faster; raids between them −50% | Yara (C042) | E1-T13 *Two Fires, One Band* |

### 4.7 What Era 2 needs from Era 1

The Era 2 recipes (`era-2-tribes-and-villages.md` §6.3) use these Era 1 ideas as prerequisites, so the
Transition (§10) and these lines must stay in step:

| Era 1 idea | Era 2 idea that needs it |
|---|---|
| fire keeping | pottery |
| fire making | copper |
| hide clothing | weaving |
| knapping | palisade |
| proto-words | tally sticks, lament |
| pointing grammar | council |
| burial | planting festival, tomb mound |
| gift exchange | peace offering |

### 4.8 What the player can see

Every discovery opens a short **sting** (Tier C, a few seconds) the first time it appears, and a page in the
**Discoveries** screen with its chain: who, which conditions, which need, which material, who taught whom
(`era-1-band.md` §11). An idea held by fewer than 3 people is flagged **endangered**, which raises a systemic
mission (E1-S01). A lost idea goes to the grey "forgotten" section and can be rediscovered or relearned.

---

## 5. Missions

All ~117 missions of Era 1 are listed or specified below. IDs: **E1-M** = spine and the opening, **E1-T** =
turning points after the opening, **E1-C** = character missions after the opening, **E1-S** = systemic
templates, **E1-F** = films. "Min" is the design budget (≤ 25; the rule is 30 including slower players).

### 5.1 The first ~5 hours: reference order with the Meeting at hour 3

The opening (`data/missions/era1-opening.json` and `era-1-band.md` §9, PR #11) keeps its 29 missions and 4
films. The missions thread reordered and renumbered it on 2026-12-08 so the Meeting comes after ten missions, at
about **3:08**; this text uses those ids. In the simulation (`sim/src/story.cpp`, PR #7) the Meeting waits for a
winter after **2 h 50** of play and happens at **4 h** whatever the season.

| Start | Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|---|
| 0:15 | E1-F01 | Film: **Waking** | — | 2 | Darkness, breath, cold grass. The Immortal opens their eyes alone on an empty plain. |
| 0:17 | E1-M01 | First Light | `shelter_before_dark` · craft | 17 | Move, drink, gather, find a dry hollow before dusk. |
| 0:36 | E1-M02 | The Cold Night | `endure_the_night` · stealth | 16 | No fire. Windbreak, warmth, hiding from hyenas. *Twist: they flee from something you never see.* |
| 0:54 | E1-M03 | Tracks in the Mud | `follow_the_tracks` · explore | 16 | Footprints to the first sighting of the band. *Twist: the tracks are children's.* |
| 1:12 | E1-M04 | Gifts at the Stone | `win_a_skeptic` · stealth · Oru (C006) | 17 | Leave food, watch who takes it. Oru comes back. |
| 1:31 | E1-M05 | The Child in the Reeds | `lost_person` · explore · Hollo (C026) | 18 | Find Hollo at dusk. *Twist: he is hiding from his own band.* |
| 1:51 | E1-M06 | Oru's Judgement | `trial_or_judgement` · talk · Oru | 15 | The band argues about the stranger. Oru decides you stay. |
| 2:08 | E1-F02 | Film: **Taken In** | — | 3 | The first night at their fire. A child touches your hand. Kesh watches from the dark. |
| 2:11 | E1-M07 | Show, Don't Tell | `apprentice` · craft · Bram (C028) | 17 | The influence radial opens. Teach Bram a better grip on a stone. |
| 2:30 | E1-M08 | Kesh's Challenge | `duel` · action · Kesh (C007) | 14 | Combat tutorial: a wrestle in front of everyone. *Twist: winning too easily frightens the band.* |
| 2:46 | E1-M09 | The White Hunt | `scout_unknown_land` · explore · Tiv (C044) | 20 | First snow. A winter hunt with the child Tiv, a blizzard, a trail of blood. *Twist: the blood is not from the deer.* |
| **3:08** | E1-F03 | Film: **The Meeting** (signature) | — | 6 | Saelith, wounded behind a fallen tree, bow drawn at you. Neither of you has a word the other knows. |
| 3:14 | E1-M10 | No Shared Words | `shared_task` · talk · Saelith (C001) | 19 | Make fire for her, clean her wound, share food, all without language. She sleeps only when you do. |
| 3:35 | E1-M11 | Tiv's Secret | `outsider_in` · stealth · Tiv | 19 | Bring food and herbs to her hiding place unseen. Tiv covers for you. *Twist: Kesh finds the arrows.* |
| 3:56 | E1-M12 | Where She Goes at Dawn | `her_request` · explore · Saelith | 21 | Healed enough to walk, she asks you to follow her to the edge of her people's forest. *Twist: a grave with elven signs.* |
| 4:19 | E1-M13 | Sharp Edge | `experiment` · craft · Iyo (C011) | 19 | The band's first discovery. *Twist: the best flake is in the stone Iyo threw away.* |
| 4:40 | E1-M14 | The Herd Crossing | `hunt` · action · Kesh | 22 | A coordinated ambush at the river. |
| 5:04 | E1-M30 | Shared Food | `gift` · craft · Saelith | 18 | (Moment 2, §5.2) |

The rest of the opening follows in order (E1-M15 *Ideas Die* … E1-M29 *A Sound for the Stranger*, with E1-F04
*Dry Lightning*), between hours 5 and 13 and mixed with the missions below. What
changes in them because Saelith is already met:

- **E1-M16 The Lion in the Cave, E1-M21 Kesh Leads:** if her trust is ≥ 30 she may appear on a ridge and shoot
  once. The band sees an arrow and no archer: the first rumour of "the forest people".
- **E1-M25 Grath's Fire:** at dawn the Immortal finds a bundle of dry elven tinder by the camp.
- **E1-M29 A Sound for the Stranger:** Tiv dances the "woman in the snow"; the band laughs, Kesh does not.

### 5.2 Spine missions after the opening (12)

The spine is the personal story: Saelith, the elves, the Immortal's mystery. The four courtship Moments that
need no village (Moments 2–5 of `era-2-tribes-and-villages.md` §9.2) are lived here, in Era 1; the courtship
proper begins in Era 2 with Moment 6. Their answers and Bond deltas are the ones in that spec. Hours are the
reference path.

| ~Hour | Id | Mission | Archetype · mode · lead | Min | What happens | Twist |
|---|---|---|---|---|---|---|
| 5:04 | E1-M30 | **Shared Food** (Moment 2) | `gift` · craft · Saelith (C001) | 18 | Twenty days after the Meeting. Hunt, cook and bring food to her hollow; how you offer it is your answer (cook for her · let her choose first · eat apart). | She has cooked for you too: a fish wrapped in leaves, the way the band never does. |
| 8:30 | E1-M31 | The Arrows in the Camp | `trial_or_judgement` · talk · Kesh (C007) | 17 | Kesh throws the elven arrows at Oru's feet. The band judges the stranger who hides "forest people". Defend her, deny her, or bring her. | Oru already knew: she saw the woman in the snow years ago, and said nothing. |
| 13:30 | E1-M32 | **The First Common Word** (Moment 3) | `journey_together` · talk · Saelith | 20 | A day of walking and naming things: river, stone, fire, you. Say her name, teach her the band's word, or laugh at her accent. | She already knows one band word, taught by Tiv: *tomorrow*. |
| 17:00 | E1-M33 | Zhul's Curse | `win_a_skeptic` · talk · Zhul (C023) | 19 | At a gift exchange with Red Ochre, their shaman calls the stranger a demon who steals years. Answer him before the bands come to blows. | Zhul is not lying: he is afraid. As a boy he saw a shape at the edge of the firelight that watched only the stranger. |
| 21:00 | E1-M34 | **Her People** (Moment 4) | `her_request` · talk · Saelith | 21 | She brings you into the old forest. Vaelor (C003) bars the way; Myrrwen (C004) lets you in. Bow to the elders, bring a gift, or ask about their magic. | Myrrwen's oldest song is about a man who does not age. |
| 22:30 | E1-M35 | The Silent Hunt | `hunt` · stealth · Vaelor (C003) | 20 | Vaelor's test: an elven hunt with no sound and no kill that is not needed. Tahl (C005) comes too. | Tahl spoils the stalk on purpose, then saves you from the boar. He loves her, and you see it. |
| 25:00 | E1-M36 | **Defending the Grove** (Moment 5) | `raid_defense` · action · Saelith | 22 | Shaak's northern hunters come into the old forest. Fight at her side, shield her, or let her fight alone. She fights as a capable ally (bow and blade). | The raiders are starving, not cruel: their valley froze. The first sign of the Shifting Sky. |
| 27:30 | E1-M37 | The Song of the Unaging Man | `field_observation` · talk · Myrrwen (C004) | 18 | Several nights of Myrrwen's song, verse by verse; each verse you understand unlocks elven words for the shared language. | The song ends with a place: a light in the sky that "will come back". (Seed of Era 5–8.) |
| 31:00 | E1-M38 | **Oru's Last Fire** | `memorial` · craft · Oru (C006) | 18 | Oru is dying, very old. Sit with her, carve her mark, bury her by the rite the band has. | She asks the carver to put the stranger's face on her grave, the same face she met when she was young. The carving survives into Era 2. |
| 33:00 | E1-M39 | The Smooth Stone | `the_immortal_trace` · explore · Orm (C043) | 20 | Orm, the old Bone-Speaker, shows you his relic: smooth, warm, made by no hand. It hums near the Immortal. He leads you to the cave where it was found. | On the cave wall, under the band's oldest paintings, a handprint the size of yours, older than any memory. Orm hides the relic before he dies; the band forgets where (it is found again in Era 2). |
| 34:30 | E1-M40 | **The Watcher** | `strange_sign` · explore · Hollo (C026, old) | 19 | Hollo, now the old night watcher, swears something stands at the edge of the firelight on still nights. Watch with him. | It is real. It does not look at the fire or the band. It looks only at you, then is gone; the grass is pressed flat in a perfect circle. |
| 36:00 | E1-M41 | Older Than Oru's Grandmother | `quarrel_and_repair` · talk · Saelith | 19 | The band whispers that the stranger and the forest woman are the same kind of demon. Saelith confronts the Immortal: why do you not age? | She does not age either, not as they do. She was already grown when Oru's grandmother was born. The two outsiders understand each other. |

### 5.3 Turning points after the opening (15)

The opening already holds five turning points (E1-M17 *High Water*, E1-M23 *The Ember*, E1-M24 *Before the
Snow*, E1-M26 *Strangers at the Ford*, E1-M27 *Stolen Fire*). These fifteen complete the twenty of the era.
Most are offered **when the simulation produces the discovery or the event**, so their hour moves from run to
run; "When" is the condition.

| Id | Mission | Archetype · mode · lead | Min | When | What happens | Twist |
|---|---|---|---|---|---|---|
| E1-T01 | The Long Sleep | `the_immortal_trace` · explore · — | 18 | the Immortal falls (`era-1-band.md` §4.3); first time only | Wake after years. Walk the camp and find out what changed and what they now say about you. | Children paint you lying down, with a sun over your head: they think you went to the sky. |
| E1-T02 | Skins Before the Frost | `shelter_before_dark` · craft · Sura (C013) | 17 | hide clothing discovered or near (knapping + a hard winter) | Scrape, cut and tie hides to dress the children before the first frost. | The smallest child's skin is the best: Sura made it from her dead child's cradle hide. |
| E1-T03 | The Poisoning | `who_did_it` · explore · Isk (C048) | 18 | a poisoning remembered by 4+ (a taboo is about to be born) | Isk and three others are sick. Find which food did it before the band decides for you. | You may find the right food, but the band blames the river mushrooms anyway: the first taboo can be a superstition. |
| E1-T04 | Fire from Nothing | `experiment` · craft · Mika (C038) | 20 | fire making near (friction or pyrite) | With Mika, the Immortal's first student, try to *make* fire, not keep it. | The spark comes from the pyrite amulet Mika has worn since he was found. Without pyrite: a bow drill and a night of blisters. |
| E1-T05 | Reach | `first_demonstration` · action · Kesh (old) | 19 | spear discovered or near | Show the band a thrown spear against a stabbing stick, in front of a charging boar. | Kesh's son throws further than you. Kesh, old, smiles for the first time. |
| E1-T06 | The Twins Part | `escort` · talk · Lio (C015) | 20 | the band splits (crowding or Resistance) | Escort Lio's splinter group to its new range. Lan (C016) stays. | Lio takes the band's best fire maker with him: the old band must relearn fire. |
| E1-T07 | The First Law | `shape_a_law` · talk · Ka (C020) | 17 | a killing inside the band | A man killed his brother. The band wants blood. Help Ka shape the first law against killing kin. | The killer's mother speaks for him. Whatever the law, she remembers. |
| E1-T08 | Words That Join | `apprentice` · talk · Ama-Tu (grown) | 18 | pointing grammar near (proto-words held well by 10+) | Ama-Tu, now a mother, teaches the children to put two words together. Help with pointing and play. | The first sentence a child says is about the stranger: "stranger-tomorrow-same". |
| E1-T09 | The Night of the First Story | `festival` · explore · Ewa (C027) | 19 | origin story near (grammar + burial) | Ewa mixes Dhaan's dream with her own memories at the great fire. Walk among the listeners, bring the pieces she asks for. | What the story makes of the stranger (spirit, ghost or demon) depends on what the band remembers of you. |
| E1-T10 | Hands on the Wall | `memorial` · craft · Muun (C017) | 19 | ochre symbol or cave painting near; a cave and ochre in range | Mix ochre and fat with Muun, light the cave, help paint the dead hunters. | Muun paints one figure that never ages, beside the band at every age. You. |
| E1-T11 | The Hunters of Men | `rescue_captives` · stealth · Nura (C046) | 22 | Shaak's band takes people (after E1-M36 or a famine in the north) | Two children taken by Shaak's band. Follow the trail into the frozen north and bring them back. | Nura, Shaak's daughter, opens the gate and asks to come with you. |
| E1-T12 | The Hungry Year | `famine_winter` · strategy · Phae (C021) | 20 | a famine | Compressed time: ration, send hunters, choose who eats. Phae swims along the coast looking for food. | The sea feeds them: shellfish beaches. A new food for the whole region. |
| E1-T13 | Two Fires, One Band | `trade_deal` · talk · Yara (C042) | 21 | 10+ years of gift exchange with Yara's coastal band | Yara proposes that young people of both bands may pair. Bargain the terms. | Your band's Rhee (C032) already has a lover among them. |
| E1-T14 | Fen's Warning | `plan_the_stores` · strategy · Fen (C039) | 19 | era conditions close (§10); a cold swing coming | Fen reads the sky: winters will get longer for a lifetime. Prepare stores and places. | The surplus the band builds here is the one the Transition needs. |
| E1-T15 | Over the Pass | `guide_a_migration` · explore · Ondo (C031) | 23 | only if the band chooses to **migrate** in E2-M01 | Lead the band through Ondo's pass to the southern valleys. Era 1 continues in a new region. | Wenn's people lived there; their fire pits are still warm. |

### 5.4 Character missions after the opening (49)

Each named character of the Era 1 roster gets 1–3 missions over the era (`05-missions.md` §3). The opening
already holds six (E1-M05 Hollo, E1-M14 Kesh, E1-M16 Ruk, E1-M18 Tiku, E1-M20 Nembe, E1-M21 Kesh). Characters
are **conditional**: a character mission is offered only when its character exists in this run and its condition
is met; if a character never appears, the Mission Director gives its slot to a systemic mission.

| Id | Mission | Character | Archetype · mode | Min | What happens | Twist |
|---|---|---|---|---|---|---|
| E1-C01 | The Matriarch's Choice | Oru (C006) | `succession` · talk | 18 | Oru must name who leads after her: Kesh or Ka. | She names the stranger. You must refuse, and help them choose. |
| E1-C02 | One Last Hunt | Kesh (C007) | `win_a_skeptic` · action | 21 | Old Kesh wants one great hunt before his knees go. Keep up and keep him alive. | He asks you to teach his son what he never let you teach him. |
| E1-C03 | Kesh Walks Away | Kesh (C007) | `schism` · talk | 19 | *Only if Resistance is high:* Kesh leads part of the band away. Talk them back or let them go. | Half the ones who leave are the stranger's own students. |
| E1-C04 | Tahl's Contest | Tahl (C005) | `duel` · action | 16 | Bow against spear at the grove's edge, before the elves. | Tahl lets you win. Saelith noticed. |
| E1-C05 | Vaelor's Border | Vaelor (C003) | `escort` · action | 21 | Walk Saelith home through Shaak's land while Vaelor shadows you. | He tells you never to come back, then pulls you out of the river. |
| E1-C06 | Ulla's Words | Ulla (C036) | `escort` · talk | 18 | Saelith has a fever. Bring Ulla the midwife to her in secret. | Ulla knows a few elven words from her own grandmother: the bands and the elves met before. |
| E1-C07 | Burns | Nembe (C009) | `heal_the_sick` · craft | 19 | The first burns since the fire came. Find the cooling moss with Nembe. | The cure works best with the ash of the fire itself. |
| E1-C08 | A Land Without Snow | Bek (C012) | `outsider_in` · talk | 17 | Bek, a runaway from another band, begs to stay. Win the band over. | The land he describes is beyond a pass nobody has found yet. |
| E1-C09 | Dhaan's Dream | Dhaan (C014) | `strange_sign` · explore | 18 | Follow the places of Dhaan's dream through the hills. | In the dream he describes a woman with pointed ears, before anyone but you has seen her. |
| E1-C10 | Waiting for Lio | Lan (C016) | `first_contact` · talk | 18 | Old Lan still waits at the ford. A strange band arrives. | Their young leader has Lio's face: his grandson. |
| E1-C11 | The Thief's Child | Arrak (C024) | `heal_the_sick` · talk | 17 | *After E1-M27 with mercy:* Arrak brings his sick child to your band's healer. | The child lives, and Red Ochre now owes you. |
| E1-C12 | Marrow | Ruk (C018) | `field_observation` · stealth | 18 | Follow the hyenas to their kills and learn what Ruk knows: the bones are food. | The hyenas lead you to the lion's old den, and the lioness's grown cubs. |
| E1-C13 | The Wolf Pup | Tesh (C019) | `win_a_skeptic` · talk | 17 | Tesh has a wolf pup. The band wants it dead. Convince them. | At night the pup warns the camp of the hyenas. |
| E1-C14 | Tesh's Pack | Tesh (C019) | `hunt` · stealth | 20 | Hunt with Tesh and three grown wolves. | The wolves will not attack a deer the band does not want: they follow Tesh, not you. |
| E1-C15 | Red Ochre's Chief | Gorru (C022) | `trade_deal` · talk | 20 | Bargain a lasting peace with Gorru: ochre, flint, hunting grounds. | He does not want flint: he wants the stranger to live with his band for a year. |
| E1-C16 | Between Two Fires | Neya (C025) | `escort` · talk | 18 | Take Neya, once a captive, to visit her mother in the Red Ochre camp. | She chooses to stay with your band, and asks you to tell her mother. |
| E1-C17 | The Fearless One | Hollo (C026) | `endure_the_night` · stealth | 18 | Young Hollo wants to prove he no longer fears the dark: a night alone in the hills. Watch over him unseen. | He knew you were there all along, and was glad. |
| E1-C18 | The First Night Watch | Hollo (C026) | `raise_defenses` · craft | 19 | Hollo, grown, sets the first night watch and a ring of thorn and fire. | The predator comes from downwind, as Fen said it would. |
| E1-C19 | Carry Them Home | Bram (C028) | `disaster_relief` · action | 21 | A rockfall in the karst caves traps hunters. Bram carries the wounded out. | Bram holds the last stone up with his back so the others can crawl out. |
| E1-C20 | Tiku's Trick | Tiku (C029) | `who_did_it` · talk | 17 | The ochre is gone and two families accuse each other. | Tiku hid it to stop a fight he saw coming. |
| E1-C21 | Twisted Fibres | Silu (C030) | `experiment` · craft | 18 | Twist plant fibres into cord with Silu. | Its best use is not for tools: a sling for carrying babies. |
| E1-C22 | The Pass | Ondo (C031) | `scout_unknown_land` · explore | 22 | Search the mountains with Ondo for a way south. | The southern valley is already someone's: Wenn's people. |
| E1-C23 | Lost on the Ice | Rhee (C032) | `escape_the_hazard` · explore | 19 | Rhee went through the lake ice. Reach her before it breaks under you too. | She was crossing to meet a lover from Yara's band. |
| E1-C24 | Rhee's Debt | Rhee (C032) | `escort` · action | 18 | Rhee, who owes you her life, wants to go to her lover's band. Take her through hyena country. | The lover's band asks for you to stay instead of her. |
| E1-C25 | Bitter Roots | Varu (C033) | `hunger_run` · craft | 20 | Hungry spring. Varu says the bitter roots can be eaten if roasted. | They are under a taboo. To eat, someone must break it. |
| E1-C26 | Bone Drum | Kemi (C034) | `festival` · explore | 17 | Find the bones and skins for the first rhythm. | The beat calms Kesh's rage at the fire. |
| E1-C27 | The Exile | Taav (C035) | `trial_or_judgement` · talk | 18 | Taav broke a taboo. The band will cast him out. Plead or judge. | The taboo he broke is a false one: the food was never poisonous. |
| E1-C28 | Taav Returns | Taav (C035) | `ambush` · stealth | 20 | *If exiled:* he raids with Shaak, and you meet him in the dark. *If forgiven:* he warns you of the raid. | Either way he brings back the band's lost knife. |
| E1-C29 | The Cave Bear | Draz (C037) | `hunt` · action | 22 | Draz hunts the cave bear with the first hafted points. | Draz dies. His death becomes the band's first legend. |
| E1-C30 | First Student | Mika (C038) | `apprentice` · talk | 18 | One season to teach the orphan Mika everything he can hold. | He teaches you the band's word for "friend". |
| E1-C31 | Reading the Sky | Fen (C039) | `field_observation` · explore | 17 | Watch wind and clouds with Fen and predict a storm. | Fen sees farther than the storm: decades of colder winters. |
| E1-C32 | The Ochre Road | Hasi (C040) | `trade_deal` · talk | 19 | Hasi opens trade with a band three valleys away. | They have never heard of the stranger, and treat you as one of Hasi's people. |
| E1-C33 | The Coward's Name | Pell (C041) | `settle_a_quarrel` · talk | 16 | After the flood, the band still calls Pell a coward. | The babies' mothers give him a new name. |
| E1-C34 | Yara's Shore | Yara (C042) | `first_contact` · stealth | 19 | Approach the coastal band unseen and learn who they are. | Yara has watched you for a year. |
| E1-C35 | The Bone-Speaker | Orm (C043) | `memorial` · talk | 16 | Orm is dying and tells his last story. | He hides the relic and tells no one where. |
| E1-C36 | Tiv Grows Up | Tiv (C044) | `crossing` · explore | 19 | Tiv, grown, wants to see the elves. Cross the flooded river with her. | Tiv wants to stay with them, and Myrrwen says yes. |
| E1-C37 | Why Shaak Hunts | Shaak (C045) | `first_contact` · stealth | 20 | Spy on the northern band to learn why they hunt men. | Their valley froze; they are dying. Mercy or war are both possible. |
| E1-C38 | Shelter | Nura (C046) | `outsider_in` · talk | 17 | Nura, Shaak's daughter, asks for shelter. | Shaak comes for her the next winter (feeds E1-T11 or peace). |
| E1-C39 | The Raft | Kalo (C047) | `crossing` · action | 20 | Build a raft with Kalo and cross the flood with food for the far camp. | The raft breaks midstream; Silu's cord holds. |
| E1-C40 | The Last of the Old Ones | Wenn (C049) | `first_contact` · talk | 20 | Deep in the forest, someone not of the band and not of the elves. | Wenn has made fire longer than your band has existed. |
| E1-C41 | Wenn's Grave | Wenn (C049) | `memorial` · craft | 16 | The last of his kind dies. Bury him by his custom or by yours. | His custom is to leave the dead in a tree, as the elves do. |
| E1-C42 | The Healer's Apprentice | Nembe (C009) | `heal_the_sick` · talk | 18 | A fever spreads. Nembe is old; her apprentice must lead. | The fever came from the wolves' den. |
| E1-C43 | Sura's Second Child | Sura (C013) | `escape_the_hazard` · action | 19 | A lightning fire sweeps the plain where Sura's daughter gathers. | Sura runs into the fire first. |
| E1-C44 | Black Glass | Iyo (C011) | `follow_the_tracks` · explore | 19 | Follow traders' tracks to the volcanic field for obsidian. Iyo's blades follow. | The ground is warm: a vent keeps fire burning without wood. |
| E1-C45 | The Kin of the Dead | Ka (C020) | `settle_a_quarrel` · talk | 17 | Two families argue over who mourns a man claimed by both. | The dead man had two families: one in each band. |
| E1-C46 | Ama-Tu's Night Words | Ama-Tu (C008) | `field_observation` · stealth | 17 | Ama-Tu, a child, talks to herself at night. Listen without being seen. | She is inventing words for things that are not there: "yesterday". |
| E1-C47 | The Shaman's Fire | Zhul (C023) | `who_did_it` · talk | 19 | A child dies; Zhul says the stranger stole her years. Find the real cause. | The fever is real, but Zhul's smoke ritual did ease the others. |
| E1-C48 | Arrak's Debt | Arrak (C024) | `rescue_captives` · action | 21 | Arrak asks your help to free his son from Shaak. | His son does not want to come back. |
| E1-C49 | The Song for Draz | Kemi (C034) | `festival` · talk | 17 | Kemi makes the first song for a dead man, Draz. | The band sings it wrong, and the wrong version is the one that lasts. |

Count: 6 in the opening + 49 here = **55 character missions**. Every character of C003–C049 has at least one
mission in the era (C015 Lio and C016 Lan through E1-T06 and E1-C10, C017 Muun through E1-T10, C021 Phae
through E1-T12, C027 Ewa through E1-M29 and E1-T09, C031 Ondo also through E1-T15, C048 Isk through E1-T03,
C010 Grath through the opening). C050 the Watcher is a spine mystery (E1-M40), not a character mission.

### 5.5 Systemic missions (~12): templates for the Mission Director

Built from what the simulation really does (`05-missions.md` §6). Each template meets rule V10 (at least 4
options per slot, 2 twists, 2 endings) and is used at most 3 times per run, never within 10 hours of itself (V7).
The era plans about 12 systemic missions; more appear when a conditional character is missing.

| Id | Template | Hook in the simulation | Archetype · mode | Slots (examples) | Twists | Endings |
|---|---|---|---|---|---|---|
| E1-S01 | An Idea in Danger | an idea held by < 3 Lives (endangered) | `save_the_lost_idea` · strategy | the idea, its last carrier, the season | the carrier refuses to teach · a child learns it best | saved · lost |
| E1-S02 | Lost at Dusk | a Life does not come back from foraging | `lost_person` · explore | the Life, the biome, the danger | not lost but hiding · found by the other band | found · found dead · gone to the other band |
| E1-S03 | Predator at the Kills | a predator takes food twice in a season | `raid_defense` · action | lion, hyenas, bear, wolves; the place | the predator is starving · it has young | driven off · killed · the band moves |
| E1-S04 | The Herd Is Here | herds in range, hunger rising | `hunt` · action or stealth | herd, place, lead hunter | the herd turns · a rival band hunts it too | feast · injuries · shared kill |
| E1-S05 | Fire in the Rain | the band's fire at risk (rain, wind, one keeper) | `keep_the_flame` · action | the keeper, the weather, the shelter | the keeper is sick · a child saves it | kept · lost, relit · lost |
| E1-S06 | Feud | two families' tension high | `settle_a_quarrel` · talk | families, cause (food, mate, insult) | the cause is older than they know · a third family profits | peace · split · exile |
| E1-S07 | Fever | an illness with 3+ sick | `heal_the_sick` · craft | the sick, the healer, the herb | the source is water · the healer is sick | most live · deaths, a new memory |
| E1-S08 | The Hungry Neighbour | a neighbour band in famine near your range | `first_contact` · talk or stealth | which band, the place, their leader | they bring a child to trade · they are scouts for a raid | gift · trade · fight |
| E1-S09 | High Ground | a hazard (flood, fire, ice) near the camp | `escape_the_hazard` · action | hazard, place, who is cut off | the old refuse to leave · the hazard opens a new place | all saved · losses |
| E1-S10 | A Mate from Afar | a Life over 20 with no mate and contact with a band | `escort` · talk | the Life, the band, the gift | the families object · the other band offers two | pairing · refusal · elopement |
| E1-S11 | The Sick Elder | an elder carrying 3+ endangered ideas is dying | `memorial` · craft or talk | the elder, the ideas, the heir | the heir is the least liked · the elder knows a lost idea | ideas passed · ideas lost |
| E1-S12 | Bad Winter Stores | stores low before winter | `plan_the_stores` · strategy | food sources, who goes, the place | stores spoiled · a gift from the elves | through the winter · deaths |

---

## 6. How the missions add up

| Group | In the opening (§5.1) | After the opening | Era total |
|---|---|---|---|
| Spine | 18 | 12 (§5.2) | **30** |
| Turning points | 5 | 15 (§5.3) | **20** |
| Character | 6 | 49 (§5.4) | **55** |
| Systemic | 0 | ~12 (§5.5) | **~12** |
| **Missions** | **29** | **~88** | **~117** (≈ 38 h at ~19.5 min average) |
| Films | 4 (13 min) | 10 (~47 min) | **14 (~60 min)** |

Variety: the era uses 45 of the 46 archetypes allowed in Era 1 and all six play modes. The Era 1 verbs
required by rule V9 (build shelter, track, gesture, knap, carry an ember, capture fire, drive a herd, point) are
all present, and the era adds more: tend a wound, cook for someone, paint, twist cord, raft, ration, keep watch.
The reference order of all ~117 missions goes into `data/missions/era1-*.json` and is checked by
`check_missions.py` once PR #11 is merged (§11).

---

## 7. Key characters

### 7.1 The two who do not age

| | In Era 1 |
|---|---|
| **The Immortal** (player) | Wakes alone with no memory and a modern mind. Influences, never commands. Can fall and sleep for years. The band's memory of them becomes the **myth of the stranger** (spirit, ghost or demon). The handprint in Orm's cave (E1-M39) is the first trace of their own origin, not explained in Era 1. |
| **Saelith** (C001) | Met at ~hour 3, wounded during a winter hunt; bow and blade; no shared language. Her AI is devoted, not a doll (design doc §3.3). In Era 1 she moves from **Not met** to **Trust**: Moments 1–5 (E1-F03/E1-M10, E1-M30, E1-M32, E1-M34, E1-M36). She hides from the band until E1-M31, then lives between her grove and the Immortal's fire. Her own goals seeded here: protect her people (E1-M36), understand why the Immortal does not age (E1-M41), see the sea (lived in Era 2). |

### 7.2 The elves of the old forest

| Who | Role in Era 1 |
|---|---|
| **Vaelor** (C003) | Saelith's elder brother, guardian of the grove. Distrusts the Immortal (for centuries). E1-M34, E1-M35, E1-C05. |
| **Myrrwen** (C004) | Grandmother and keeper of songs. Her song of the unaging man and the light that will come back (E1-M37). |
| **Tahl** (C005) | Scout, Saelith's childhood friend, quietly in love with her. Ally or rival (E1-M35, E1-C04). |

The elves are few, hidden and slowly dying out. They are not a band of the simulation: they are an authored
people with a place (the grove), a population that never grows, and their own customs (tree burial, silent
hunting, songs). Their ideas can cross to the band through the Immortal and Saelith.

### 7.3 The band (Oru's people), across the generations

The era lasts a century or more, so the band's faces change. The roster's characters fall roughly into three
generations; conditional characters move between them by run.

| Generation | Roughly | People |
|---|---|---|
| **First** (met in the opening) | years 0–50 | Oru (C006, matriarch), Kesh (C007, rival hunter), Grath (C010, dies in the Long Winter), Iyo (C011), Sura (C013), Nembe (C009), Bram (C028), Ruk (C018), Ka (C020), Pell (C041), Hasi (C040); the children Hollo (C026), Ama-Tu (C008), Tiv (C044), Tiku (C029) |
| **Second** | years 20–100 | Mika (C038), Dhaan (C014), Muun (C017), Lio and Lan (C015, C016), Silu (C030), Tesh (C019), Draz (C037), Kemi (C034), Fen (C039), Taav (C035), Ulla (C036), Isk (C048), Ewa (C027, the grandmother storyteller), Bek (C012) |
| **Third** | years 60–160 | Ondo (C031), Kalo (C047), Phae (C021), Rhee (C032), Varu (C033); the old Hollo and Ama-Tu; Oru's great-grandchildren |

### 7.4 Neighbours and strangers

| Who | Role |
|---|---|
| **Red Ochre**: Gorru (C022), Zhul (C023), Arrak (C024), Neya (C025) | The rival band: fire thief, demon preacher, then trade and peace or feud |
| **The coast**: Yara (C042) | Ally or rival; shellfish; intermarriage (E1-T13) |
| **The north**: Shaak (C045), Nura (C046) | Starving raiders who hunt men; the first sign of the coming cold |
| **The forest**: Wenn (C049) | The last of an older people, who made fire before the band |

### 7.5 The mystery

| Who or what | What the player sees | What it seeds |
|---|---|---|
| **The Watcher** (C050) | Something at the edge of the firelight that looks only at the Immortal; the hyenas fled from it in E1-M02; Zhul saw it as a boy; a perfect circle in the grass (E1-M40). | The first hint of the aliens. Its look must follow the Hollow's design language (invasion chronicle §1, C201) once that art exists. The Hollow collect "anomalies" like the Immortal. Echoed in Era 2 by the Grey Visitor (C099, C100). |
| **Orm's relic** (C043) | Smooth, warm, made by no hand; hums near the Immortal; hidden before Orm dies (E1-M39, E1-C35). | Found again in Era 2. Its meaning opens with the clues of Eras 5–8. |
| **The handprint and the song** | A handprint the size of the Immortal's, older than memory; Myrrwen's song of the unaging man and of a light in the sky that will come back. | The Immortal's origin and the unknown planet of the resurrection. |

---

## 8. Combat in Era 1 (as played in missions)

Visible 3D combat with weight and fear (`era-1-band.md` §8). Combat missions in the era: the wrestle with Kesh
(E1-M08, the tutorial), hunts (E1-M14, E1-M21, E1-T05, E1-C14, E1-C29), predators (E1-M16, E1-S03), and people
(E1-M36 the grove, E1-T11 Shaak, E1-C28 Taav, E1-C48 Arrak's son). Fights between people are rare, short and
remembered; the dead get a grave and a name in the Chronicle. Saelith fights beside the Immortal from E1-M36 on
(and once, unseen, from a ridge before that, §5.1).

---

## 9. Films

Tier A films, between missions (`05-missions.md` §7). All can be paused, skipped (with a one-line summary) and
rewatched in the Theatre.

| Id | Film | Min | When | What it shows |
|---|---|---|---|---|
| E1-F01 | Waking | 2 | start | Darkness, breath, cold grass, an empty plain. |
| E1-F02 | Taken In | 3 | after E1-M06 | The first night at the band's fire. A child's hand. Kesh in the dark. |
| E1-F03 | **The Meeting** (signature) | 6 | ~3:08 | Saelith behind a fallen tree in the snow, wounded, bow drawn. No shared word. |
| E1-F04 | Dry Lightning | 2 | before E1-M22 | A storm with no rain. Lightning on the hill. The grass burns. |
| E1-F05 | The First Grave | 3 | after E1-M19 | Sura covers her child with earth and flowers; the band copies her, one by one. |
| E1-F06 | The Years Turn | 4 | first long jump (Act IV) | Seasons pass over the camp. Children grow, Oru greys, Kesh limps. The Immortal and Saelith, unchanged, at the edge of the frame. |
| E1-F07 | The Grove | 5 | after E1-M34 | The elves' hidden grove at night: lights in the trees, Myrrwen's voice, Vaelor's sword. |
| E1-F08 | Red Ochre | 3 | first contact with Red Ochre | Gorru's band painted red, Zhul's dance, the stolen ember glowing in a horn. |
| E1-F09 | The First Story | 5 | after E1-T09 | Ewa tells the origin story; the fire draws the animals and the stranger on the cave wall. Animated in the style of the band's painting. |
| E1-F10 | Two at the River | 4 | after E1-M41 | The Immortal and Saelith sit by the river where they met. She counts the band's generations on her fingers. |
| E1-F11 | Oru's Name | 3 | after E1-M38 | Oru's grave, the stranger's face carved on it. The children say her name. |
| E1-F12 | The Long Sleep | 2 | first fall (E1-T01) | Darkness, snow over the fallen Immortal, seasons in the dark, waking. |
| E1-F13 | The Shape in the Dark | 3 | after E1-M40 | The Watcher from its own point of view: a slow look at the firelight, at the stranger only. Then nothing. |
| E1-F14 | The Sky Turns | 5 | end of era | Fen on the hill, snow in summer, the herds walking south. The band looks at the stranger: stay or go? Leads into E2-M01. |

Total ≈ **50 minutes**, ~1 hour with stings; within the "12–16 films, ~1 h per era" of the missions doc.

---

## 10. Ending the era

The Transition becomes possible when the band (or one of its daughter bands) holds, each with at least 10
carriers at fidelity ≥ 0.4: **fire making**, **pointing grammar**, **a burial rite or an origin story**, **two
norms** (gift exchange or taboos), and has a **food surplus** (`era-1-band.md` §10, computed by
`Simulation::era1Progress()`). Then the next climate shift triggers the Transition crisis.

- The turning points that build these conditions are E1-T04 (fire making), E1-T08 (grammar), E1-M19 / E1-T09
  (burial, origin story), E1-M26 / E1-T03 / E1-T07 (norms) and E1-T14 (the surplus).
- The film **The Sky Turns** (E1-F14) closes Era 1. The decision mission **The Shifting Sky** is E2-M01, the
  first mission of Era 2 (`docs/eras/detail/era-2.md`).
- **Settle** → Era 2 begins at the band's best site. **Migrate** → Era 1 continues in a new region with
  E1-T15 *Over the Pass*, and the Transition comes again at the next shift.
- If the conditions never align, the era continues and the Discoveries screen shows what is missing; the
  Mission Director offers turning points and systemic missions aimed at the missing idea (E1-S01, E1-S11).
- **"Start at…"** (`era-2-tribes-and-villages.md` §11): the chapter **A Winter Hunt** now starts right before
  E1-M09 at about 2 h 46, not ~10 h.

---

## 11. What other files must change to match

| File | Change | Who |
|---|---|---|
| `data/missions/era1-opening.json` and `era-1-band.md` §9 (PR #11) | Reorder with the Meeting at 3:08 and new ids: **done** in PR #11 (2026-12-08). Still to add: the small changes to E1-M16, M21, M25, M29 in §5.1 | after PR #11 merges |
| `sim/src/story.cpp` (PR #7) | Meeting trigger → winter after 2 h 50, at 4 h whatever the season: **done** in PR #7 (commit 9929ccd) | — |
| `docs/01-design-document.md`, roadmap, roster C001 | "hour 10" → hour 3: **done** in PR #11 | — |
| `data/missions/era1-*.json` | the ~88 missions after the opening in a checked reference order | follow-up, after PR #11 |
| `sim/src/culture.cpp` | the 18 planned ideas of §4 | follow-up with the region map (`era-1-band.md` §13) |

---

## 12. Open questions

1. **Hours per era.** Era 1 is ~40 h planned, ~36 h in story mode (`05-missions.md` §3). If that budget grows, the added missions go into the same groups, mainly character and systemic missions in Acts III–VI.
2. **How much the band sees of Saelith before E1-M31.** Proposed: rumours only (an arrow, tinder, Tiv's dance).
3. **Should Oru live long enough for E1-M38?** In most runs she dies 30–60 years in. Proposed: the mission
   follows whoever leads the band when Oru dies, and becomes *Oru's Last Fire* only when she dies of old age.
