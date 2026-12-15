# Radici — Era 1: The Band

> Fire, tools, language, taboos, survival.

Version 0.2 · 2026-12-07 (missions) · Builds on [01-design-document.md](../01-design-document.md),
[02-technical-architecture.md](../02-technical-architecture.md), [05-missions.md](../05-missions.md) and the Era 1 roster in
[04-characters.md](../04-characters.md) (C001–C050).

| | |
|---|---|
| **Length** | ~40 h for a completionist (~117 missions of at most 30 minutes, plus ~1 h of films), ~36 h in story mode (missions doc §3) |
| **In-game time** | ~100–250 years, 4–10 generations, whatever the play style |
| **Population** | 3 bands at the start (~70 Lives), up to ~300 Lives in the region |
| **Signature moments** | First fire, first word, first burial, meeting the elf (~hour 3) |
| **Transition crisis** | A climate shift forces the band to settle or migrate |
| **Simulation code** | [`sim/`](../../sim/README.md), engine-independent C++20, already running headless |

---

## 1. Purpose of the era

Era 1 teaches the one rule of Radici: **you do not command, you influence.**

The band is a few dozen hominins on a procedural landscape. They have no language, no fire and only the
tools they happen to pick up. By the end of the era they speak, keep and make fire, knap stone, bury their
dead, obey a handful of taboos and tell at least one story about where they came from.

None of this is unlocked from a tree. Every step is a **discovery** that emerges when the right conditions,
materials, needs and minds meet (§6). Two runs end Era 1 with different words, different taboos, different
myths and sometimes different tools.

Era 1 is also the quiet opening of the personal story: the Immortal walks among the band for about three hours
before meeting Saelith, the elf (§9; moved from hour 10 to hour 3 by Riccardo on 2026-12-08).

## 2. Design pillars for this era

1. **Small and personal.** Few enough people that the player learns names, faces and family lines. Every
   death is noticed.
2. **Readable emergence.** Every discovery can be opened to see its chain: who, which conditions, which need,
   which material, who taught whom.
3. **Influence has a cost.** Every nudge spends Influence and raises Resistance. Pushing too hard makes the band
   wary of the stranger and can split it.
4. **The world doesn't wait.** Seasons, herds, droughts, predators and rival bands keep their own clock.
5. **Loss is real.** Ideas die with the people who carry them. The only fire keeper can die in a winter, and
   with him the fire.

## 3. The world of Era 1

### 3.1 Region
- One procedural region (~16 × 16 km) cut from the planet generator, so later eras build cities on the same
  ground. 4–7 biomes: river valley, steppe, forest edge, coast, karst hills with caves, volcanic field, wetland.
- Points of interest come from geology and ecology: flint outcrops, obsidian (rare), ochre, pyrite, salt licks,
  natural fires (lightning, volcanic vents), caves, fords, fruit groves, shellfish beaches.
- Each band's foraging range has its own set of **materials** (flint 70% of bands, ochre 50%, pyrite 25%,
  obsidian 15% in the current tuning). What a band can discover depends on where it lives.

### 3.2 Time, seasons, climate
- Time follows the design doc (§2 "Time"): real time with pause; at ×1 one in-game day lasts about 20 real
  minutes (personal scale), and the strategic view accelerates up to centuries per minute. Story Moments and
  combat force ×1.
- The simulation runs on a canonical tick of one in-game hour; Era 1 social systems update once per in-game day.
- Four seasons. Food is scarce in winter, abundant in summer and autumn. Lightning fires happen in the dry
  season (summer and autumn).
- A slow climate drift (glacial and warm swings over decades and centuries) makes winters harder or milder and
  shifts food. The last big swing of the era is the Transition crisis (§10).

### 3.3 Ecosystem and danger
- Herd animals, small game, fish, edible plants, carrion; predators (cave lion, hyena pack, cave bear).
  Overhunting empties a valley for years.
- In the current simulation, food, cold and predators act through each Life's **needs** (§5.2). Herds and
  predators as moving creatures arrive with the region map (§13).

### 3.4 Neighbours
- Two to four other bands share the region, driven by the same simulation without the Immortal's influence.
  The roster gives them faces: the **Red Ochre** band of Gorru (C022), the coastal band of Yara (C042), the
  desperate northern band of Shaak (C045).
- Bands meet, avoid each other, exchange gifts, intermarry and fight. Their ideas cross into your band and
  yours into theirs.
- The region feeds a limited number of people. Crowded bands go hungry, have fewer children and **split**
  (natural fission at about 50 people), and the splinter becomes a new neighbour with a shared root.

## 4. The Immortal in Era 1

The Immortal is fully customized in the editor before the run (design doc §9) and is the only modern mind on
the planet. In Era 1 they are physically present in the world, in first, second or third person.

### 4.1 Direct play
Walk, run, swim, climb, gather, hunt, fight, carry, make anything the Immortal knows how to make, and be seen.
The band watches the stranger. What the Immortal does in front of them is material for imitation, the root of
all influence in this era.

### 4.2 Influence, Presence, Resistance (design doc §5.3, §6)
- **Influence** is the resource. It regenerates from the band's belief and wonder (in the current code, a small
  amount every day, up to a cap).
- **Presence** is where the Immortal stands. Era 1 influence only works on people near the Immortal.
- **Resistance** rises with every push and fades slowly. High Resistance turns into avoidance, then dissent,
  then a **split**: part of the band leaves with a rival leader such as Kesh (C007). A split is not a game over.

| Action | In Era 1 | Cost and risk | Code |
|---|---|---|---|
| **Teach** | Demonstrate a technique in front of the band. Curious watchers may copy it. | 0.2 Influence, Resistance +0.15. Only works if the learner knows the prerequisites. | `teach()` |
| **Inspire** | Plant a vision in one receptive person: for half a year their curiosity is higher and their chance of insight triples. | 0.25 Influence, Resistance +0.1. They may find something other than what you hoped. | `inspire()` |
| **Calm** | Soothe fear and anger after a push or a crisis. | 0.3 Influence. Lowers Resistance by 0.4. | `calm()` |
| **Migrate** | Lead the band (or part of it) toward a new range. | The elder may refuse; the journey kills the weak. | needs the region map |
| **Provoke** | Deepen a crisis to force change (scare the band toward the cave, toward the coast). | High Resistance, deaths. | needs the region map |
| *Personal acts* | **Gift** (a sharp flake, cooked meat, a burning branch), **Protect** (fight for them), **Name** (repeat a sound while pointing), **Mark** (an ochre handprint, a cairn), **Withhold** (refuse to help and let them find their own answer). | Gifts create obligation and jealousy; protecting raises trust and fear; withholding is free and often yields a sturdier idea. | `giftFire()` today; others with the personal layer |

### 4.3 Falling
The Immortal can be wounded and fall. Falling sends them into a long sleep of in-game years (design doc §2):
mistakes cost time and Presence, never the save. When they wake, the band has changed, and the band's memory of
the stranger has shifted: some saw a ghost, some a spirit, some a demon (the shaman Zhul, C023, preaches that
the Immortal steals years). These memories feed the first myths and, later, religions.

## 5. Population simulation

Era 1 is the only era where *every* Life in the region is simulated at full detail, all the time (LOD tiers
T0/T1 in the architecture). It is the reference implementation that later tiers must match.

### 5.1 A Life
| Part | Current implementation |
|---|---|
| **Genome** | 64 genes (uint16 Q0.16). Era 1 reads 16 of them: body size, endurance, cold and heat tolerance, disease resistance, fertility, longevity, working memory, social learning, curiosity, language aptitude, dexterity, aggression, sociability, anxiety, diligence. Children inherit the mid-parent value with recombination noise and rare mutations, so selection works over generations. |
| **Personality** | Big Five (openness, conscientiousness, extraversion, agreeableness, neuroticism), 60% from genes, 40% from upbringing and chance. Piety and other traits come later. |
| **Needs** | Hunger, warmth, safety, belonging, from season, climate, crowding, what the band knows, the Life's genes, kin and mate nearby, grief, and Resistance. |
| **Memes** | The ideas this Life carries, each with a fidelity (how well they know it). One variant per idea lineage. |
| **Memories** | 16-slot ring of salient events: a kin's death, a poisoning, the stranger's fire, a lesson from the stranger, a birth, an inspiration. Memories bias needs and behaviour and are the raw material of taboos and myths. |
| **Relations** | Mother, father and mate today; friends, rivals and mentors come with the personal layer. |
| **Life cycle** | Infancy, childhood (learns 1.8× faster), adulthood (pairs, has children 15–42 with 1.5-year minimum spacing and 9-month pregnancy), old age. About half the children reach 15. |

### 5.2 Needs drive everything
- **Hunger** rises in winter and with crowding; tools, cooking, spears and gift exchange lower it.
- **Warmth** rises in winter and cold climate; fire and hide clothing lower it; cold-tolerance genes help.
- **Safety** rises when the band is small; fire, knapped tools and spears lower it.
- **Belonging** rises when a Life has no mate or mother nearby, in grief, and under the Immortal's pressure;
  language, burial, ochre and stories lower it.
- Needs kill only above a threshold, and faster the further above: a hard winter without fire is deadly, an
  ordinary day is not.

## 6. Culture: memes and emergent discovery

### 6.1 Memes
A **meme** is any learnable cultural unit: a technique, a word, a belief, a norm, a story. Each has a kind,
a complexity (harder to learn, more fidelity lost per copy), the needs it helps with, prerequisites, and a
lineage.

- **Transmission**: every day each Life over two years old interacts with two others (mother first for
  children, then the mate, then anyone in the band, or a neighbour during contact). For each idea the partner
  knows better, there is a chance to learn it, higher for curious and socially-learning minds, for children,
  for simple ideas, and once the band has words and grammar.
- **Copying loses fidelity**, more for complex ideas.
- **Variants**: words and norms can fork when copied (a different word for the same thing, a stricter taboo).
  Variants of one lineage compete for the same place in a mind: a Life switches only to a version it learned
  better than the one it holds.
- **Practice and forgetting**: every idea fades slowly; it is reinforced when used. Techniques are used when
  their need is felt, words and stories when there is someone to talk to, beliefs and norms when at least three
  people share them. Below a minimum fidelity an idea is forgotten.
- **Loss**: an idea with no carrier left is gone from the band (`MemeLost` in the Chronicle). It can be
  rediscovered or relearned from a neighbour.

### 6.2 Discovery
There is no tech tree. Each **discovery recipe** says when an insight *can* happen:
- **conditions** in the world (a lightning fire burning, a winter, a death in the last days, neighbours met),
- **materials** in the band's range,
- a **need** pressing hard enough,
- a **mind**: enough curiosity and working memory, and the prerequisite ideas held well,
- a **base chance** per eligible person per day (parts per million), scaled by the mind.

On success the discoverer holds the new idea at low fidelity. Whether it survives is up to transmission. A
genius alone in a band that ignores them can find fire and lose it the same winter.

Several recipes can lead to the same idea, and the world decides which is open. A band without flint can still
find a sharp edge in obsidian; a band without pyrite can only make fire by friction.

### 6.3 Era 1 recipes (v0.1, in `sim/src/culture.cpp`)

| Idea | Route(s) | Needs | Prerequisites | Effect in the simulation |
|---|---|---|---|---|
| Sharp flake | struck flint · found obsidian | hunger | — | hunger −10% |
| Knapping | practice on flint or obsidian | hunger | sharp flake | hunger −10%, safety −5% |
| Fire keeping | lightning fire nearby · the Immortal's gift of fire | safety (lightning route) | — | with a living fire: warmth −45%, safety −20%; fire stays lit while keepers live |
| Fire making | friction (dry wood) · sparks (pyrite) | warmth | fire keeping + knapping / sharp flake | relights fire whenever it goes out |
| Cooking | meat dropped in the band's fire | hunger | fire keeping | hunger −15% while the band has fire |
| Hide clothing | winter, hides | warmth | knapping | warmth −30% |
| Spear | straight wood | safety | knapping | hunger −15%, safety −25% |
| Mimicry | — | belonging | — | belonging −10% |
| Proto-words | — | belonging | mimicry | belonging −15%; everyone learns 1.5× faster |
| Pointing grammar | — | — | proto-words | belonging −10%; everyone learns 2× faster |
| Ochre symbol | a death in the band, ochre | belonging | — | belonging −5% |
| Burial | a death in the band | belonging (grief) | mimicry | belonging −10% |
| Gift exchange | contact with neighbours | belonging | — | hunger −5% |
| Origin story | told around the fire after a death | — | pointing grammar + burial | belonging −10% (prerequisite for Era 2 ritual) |
| **Taboos** | generated: a shared poisoning remembered by 4+ survivors | — | — | holders avoid that food; ~30% of taboos blame the wrong food (superstition) |

Taboos are not in the table on purpose: the simulation creates them from memory. When several Lives remember
being poisoned by the same food, a new norm is born ("do not eat the river mushrooms"), carried by those who
remember. Some taboos protect, some are superstition, and both spread. The roster's purity taboo of Isk (C048)
and Ka's taboo against killing kin (C020) are the authored faces of this system.

### 6.4 Biology and culture feed each other
- Cooking and tools ease hunger, so more children survive and the band grows into its new carrying capacity.
- Fire and clothing ease cold, so cold tolerance stops being selected for.
- Language speeds up the spread of every later idea.
- Taboos change who gets poisoned, and so who lives to pass on their genes.
- Crowding lowers fertility and raises hunger, which pushes bands to split and spread.

## 7. Events (simulation thresholds told as moments)

| Event | Trigger in the simulation | Authored face |
|---|---|---|
| **The Burning Hill** | a lightning fire in the dry season | the first fire keeper |
| **The Long Winter** | a cold climate swing | Grath (C010) keeps the fire alive and dies doing it |
| **Fire goes out** | no keeper, or bad luck in winter | Arrak (C024) of Red Ochre steals fire from the band |
| **First Burial** | a death, grief, and someone who can imitate a gesture | Sura (C013) loses a child and invents the first burial |
| **First Word** | proto-words discovered | Ama-Tu (C008), the child who first says "tomorrow" |
| **The Poisoning** | bad food in summer or autumn | Isk (C048), and the first purity taboo |
| **Strangers at the Ford** | contact with a neighbour band | Hasi (C040), the first trader; Neya (C025) |
| **The Split** | crowding, or high Resistance | Lio and Lan (C015, C016), the twins who part |
| **The Stranger Falls** | the Immortal falls in front of the band | Zhul (C023) calls the Immortal a demon |
| **The Meeting** (~hour 3, fixed) | play time and a winter hunt | Saelith (C001); Tiv (C044) sees her first |
| **The Watcher** | rare, late in the era | C050, a shape at the edge of the firelight |

## 8. Combat
Visible 3D combat with weight and fear (design doc §5.6). Band members fight with what they know (stones,
sticks, later spears), flee according to courage and numbers, and drag the wounded. The Immortal fights
directly. Fights with neighbour bands are rare and short; the dead are mourned and remembered. Saelith fights at
the Immortal's side once she trusts them.

## 9. The first ~10 hours, as missions

Play is cut into **missions of at most 30 minutes** with films between them (decided by Riccardo on 2026-12-07;
rules in `docs/05-missions.md`). The first ~10 hours are 29 missions and 4 films. **The Meeting with Saelith comes
at about hour 3** (decided by Riccardo on 2026-12-08), after 10 missions; from then on she is part of the band's
years, and the discoveries, deaths, births and crises of the era happen with her nearby. This is the **reference
path**, one typical order: in a real run the Mission Director (missions doc §6) reorders missions and swaps the
conditional ones by what the simulation does (for example, *Stolen Fire* only if the fire goes out or Red Ochre
is near). The source of truth is `data/missions/era1-opening.json`; `tools/missions/check_missions.py` checks it
(every budget ≤ 25 minutes, no repetition by rules V1–V6).

At ×1 one in-game day lasts about 20 minutes; strategy missions and the Interludes between missions run in
compressed time, so years pass between missions. Start times below include the ~15 minutes of editors and about
2 minutes of Interlude after each mission.

| Start | Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|---|
| 0:15 | E1-F01 | Film: **Waking** | — | 2 | Darkness, breath, cold grass. The Immortal opens their eyes alone on an empty plain. |
| 0:17 | E1-M01 | First Light | `shelter_before_dark` · craft · — | 17 | Learn to move, drink, gather and find a dry hollow before dusk. |
| 0:36 | E1-M02 | The Cold Night | `endure_the_night` · stealth · — | 16 | No fire yet. Build a windbreak, stay warm, stay hidden from a hyena pack until dawn. Twist: the hyenas flee from something you never see. |
| 0:54 | E1-M03 | Tracks in the Mud | `follow_the_tracks` · explore · — | 16 | Read footprints, dung and broken reeds to the first sighting of the band. They see you and run. Twist: the tracks are human, and small: children. |
| 1:12 | E1-M04 | Gifts at the Stone | `win_a_skeptic` · stealth · Oru (C006) | 17 | Leave food where they gather, watch from cover, learn who takes it. Oru is the only one who comes back. |
| 1:31 | E1-M05 | The Child in the Reeds | `lost_person` · explore · Hollo (C026) | 18 | Hollo, a boy afraid of the dark, is missing at dusk. Find him in the reeds and bring him back. Twist: the boy is hiding from his own band, not lost. |
| 1:51 | E1-M06 | Oru's Judgement | `trial_or_judgement` · talk · Oru (C006) | 15 | The band argues with noises and stones about the stranger. Answer with gestures. Oru decides you stay. |
| 2:08 | E1-F02 | Film: **Taken In** | — | 3 | The first night at their fire. A child touches your hand. Kesh watches from the dark. |
| 2:11 | E1-M07 | Show, Don't Tell | `apprentice` · craft · Bram (C028) | 17 | The influence radial opens. Teach Bram a better grip on a stone by doing, not telling. |
| 2:30 | E1-M08 | Kesh's Challenge | `duel` · action · Kesh (C007) | 14 | Combat tutorial: a wrestle to the ground in front of everyone. How you win matters more than winning. Twist: winning too easily frightens the band. |
| 2:46 | E1-M09 | The White Hunt | `scout_unknown_land` · explore · Tiv (C044) | 20 | A winter hunt far from camp, with Tiv. A blizzard, lost tracks, and a trail of blood leading somewhere new. Twist: the blood in the snow is not from the deer. |
| 3:08 | E1-F03 | Film: **The Meeting** | — | 6 | Saelith, wounded, behind a fallen tree, bow drawn at you. Neither of you has a word the other knows. |
| 3:14 | E1-M10 | No Shared Words | `shared_task` · talk · Saelith (C001) | 19 | Make fire, clean her wound, share food, all without language. Every gesture is read. She sleeps only when you do. |
| 3:35 | E1-M11 | Tiv's Secret | `outsider_in` · stealth · Tiv (C044) | 19 | Bring food and herbs to her hiding place without the band noticing. Tiv covers for you. Twist: Kesh finds the arrows. |
| 3:56 | E1-M12 | Where She Goes at Dawn | `her_request` · explore · Saelith (C001) | 21 | Healed enough to walk, she asks you with a gesture to follow. A long walk to the edge of her people's forest. Twist: she leads you to a grave marked with elven signs. |
| 4:19 | E1-M13 | Sharp Edge | `experiment` · craft · Iyo (C011) | 19 | Strike stone on stone with Iyo until a sharp flake appears: the band's first discovery. Twist: the best flake comes from the stone Iyo threw away. |
| 4:40 | E1-M14 | The Herd Crossing | `hunt` · action · Kesh (C007) | 22 | A coordinated ambush at the river: drivers, blockers, throwers. Pick your role. |
| 5:04 | E1-M15 | Ideas Die | `save_the_lost_idea` · strategy · Iyo (C011) | 17 | First strategic mission. Iyo falls ill; in compressed time, get the flake technique to three more carriers before it dies with him. |
| 5:23 | E1-M16 | The Lion in the Cave | `raid_defense` · action · Ruk (C018) | 21 | A cave lion steals the band's kills. Ruk wants to follow it; you must drive it off, or move the hunt elsewhere. Twist: she has cubs. |
| 5:46 | E1-M17 | High Water | `escape_the_hazard` · action · Pell (C041) | 20 | The river rises at night. Get people and food uphill before the camp is gone. Twist: Pell, the coward, goes back for the babies. *Offered when: rainy season and camp below the flood line.* |
| 6:08 | E1-M18 | Pebbles | `settle_a_quarrel` · talk · Tiku (C029) | 15 | Two families fight over Tiku's pebble game. Use Calm, and find what the fight is really about. |
| 6:25 | E1-M19 | The First Grave | `memorial` · talk · Sura (C013) | 14 | Sura will not leave her child's body. A quiet mission: stay with her, and see the first burial invented. *Offered when: a death among Sura's kin.* |
| 6:41 | E1-M20 | A New Voice | `heal_the_sick` · craft · Nembe (C009) | 20 | A hard birth. Gather what Nembe asks for, keep the scavengers away, and hear the first cry. Twist: the birth comes early, at night. |
| 7:03 | E1-M21 | Kesh Leads | `ambush` · action · Kesh (C007) | 22 | Kesh takes the young hunters on a reckless hunt. Follow, stop him, or save him when it fails. Twist: the ambush is on you: the herd turns. |
| 7:27 | E1-F04 | Film: **Dry Lightning** | — | 2 | A storm with no rain. Lightning hits the hill above the plain. The grass burns. |
| 7:29 | E1-M22 | The Burning Hill | `first_demonstration` · action · Grath (C010) | 21 | Take a burning branch from the wildfire and prove to a terrified band that fire can be held. Twist: the band runs from the flame you bring them. *Offered when: lightning fire in the dry season.* |
| 7:52 | E1-M23 | The Ember | `keep_the_flame` · explore · Grath (C010) | 18 | Carry an ember in a horn of moss through rain back to camp with Grath, before it dies. |
| 8:12 | E1-M24 | Before the Snow | `plan_the_stores` · strategy · Ka (C020) | 19 | Strategic, compressed time: hunt, dry, store and decide who eats first before the Long Winter. Twist: half the dried meat is rotten. *Offered when: a cold climate swing (the Long Winter).* |
| 8:33 | E1-M25 | Grath's Fire | `endure_the_night` · action · Grath (C010) | 19 | The coldest night. Keep the fire alive with Grath through wind and wolves. He does not see the morning. Twist: Grath gives his own furs to the fire. |
| 8:54 | E1-M26 | Strangers at the Ford | `first_contact` · talk · Hasi (C040) | 21 | Another band at the ford. Hasi wants to swap ochre for flint. Keep spears down long enough to trade. Twist: one of them is Neya, taken from Red Ochre. |
| 9:17 | E1-M27 | Stolen Fire | `who_did_it` · stealth · Arrak (C024) | 23 | The fire pit is cold and the embers are gone. Follow Arrak to the Red Ochre camp and decide how to get fire back. Twist: Arrak stole it to save his own sick child. *Offered when: the band's fire goes out, or Red Ochre is near.* |
| 9:42 | E1-M28 | Tomorrow | `field_observation` · talk · Ama-Tu (C008) | 18 | Ama-Tu keeps making one sound at sunset. Watch, point and repeat until you understand it means 'tomorrow'. |
| 10:02 | E1-M29 | A Sound for the Stranger | `festival` · talk · Ewa (C027) | 17 | A night of fire, games and Ewa's stories. By the end the band has a sound for you. Twist: the name they choose also means 'the one who does not grow old'. |

Totals: 535 minutes of missions (average 18.4, longest 23), 13 minutes of films, about 10 hours with editors and
Interludes. 28 different archetypes in 10 families; 18 of 29 missions have a twist.

| Old beat (v0.1 of this spec) | Now played in |
|---|---|
| Waking alone, first night | E1-F01, E1-M01, E1-M02 |
| First sighting, approach, gift | E1-M03, E1-M04, E1-M05 |
| Oru takes the stranger in; influence radial; first Teach | E1-M06, E1-F02, E1-M07 |
| Kesh's challenge | E1-M08 |
| The Meeting (now ~hour 3), Tiv keeps the secret | E1-M09, E1-F03, E1-M10, E1-M11, E1-M12 |
| First discovery; ideas spread and die | E1-M13, E1-M15 |
| First death, first birth | E1-M19, E1-M20, E1-M21 |
| A crisis (the Burning Hill or the Long Winter) | E1-F04, E1-M22, E1-M23, E1-M24, E1-M25 (and E1-M17 *High Water*, E1-M27 *Stolen Fire*) |
| First words; a sound for the stranger | E1-M28, E1-M29 |

After the opening, the rest of Era 1 (~30 hours, about 88 more missions) follows the same rules: the remaining
named characters' missions (C002–C050), the events in §7 as turning-point missions, and systemic missions from
the simulation (missions doc §3).

Era 1 covers only the meeting and the first trust Moments; the later stages of the relationship and their content rules are in the design doc §3.

## 10. Ending the era

No research goal. The Transition becomes possible when the band (or one of its descendants) holds, each with
at least 10 carriers at fidelity ≥ 0.4:
- fire making,
- pointing grammar,
- a burial rite or an origin story,
- at least two norms (gift exchange or taboos),

and has a **food surplus** (tools strong enough that summer and autumn leave food to spare). Then the next
**climate shift** triggers the Transition crisis: the band either **settles** at its best site (Era 2 begins)
or **migrates** (the era continues in a new region). If the conditions never align, the era continues, and the
Discoveries screen shows what is missing and why. `Simulation::era1Progress()` computes this today.

## 11. Interface in Era 1 (design doc §10)
- **Personal HUD**: health, stamina, context prompts, compass.
- **Strategic view**: the map is drawn on a hide (diegetic). Layers: bands, needs, materials, fire, tension.
  Time controls and the influence radial.
- **Life inspector**: portrait, genome highlights (readable traits, not raw numbers), personality, needs,
  ideas held with fidelity, memories, family.
- **Meme Atlas**: every idea alive in the region, carriers, fidelity, variant family trees, "endangered" flag
  for ideas held by fewer than 3 people, a grey "forgotten" section.
- **Discoveries**: each insight with its chain (who, conditions, need, material), what was lost, hints of what
  is near.
- **Chronicle**: births, deaths, discoveries, losses, taboos, splits, contacts, the Immortal's acts.

## 12. Balancing

Targets are in in-game years, so they hold for both the completionist and story mode. They are checked with
the headless runner (`radici_headless`, see `sim/README.md`), which plays many seeded worlds in minutes.

Current results: 12 worlds × 250 years each, measured on the player's band and the bands that split from it.
"Light-touch Immortal" gives fire in year 0, teaches the sharp flake and knapping, and every five years
inspires the most curious adult and calms the band. Each cell is the median year, with the share of worlds that
got there within 250 years.

| Milestone | Target (years) | Band left alone | Light-touch Immortal |
|---|---|---|---|
| First discovery (sharp flake) | 3–10 | 5 (100%) | 2 (100%) |
| Fire keeping | 8–25 | 11 (100%) | 5 (100%) |
| Cooking | soon after fire | 11 (100%) | 5 (100%) |
| Knapping | 10–30 | 19 (100%) | 4 (100%) |
| Proto-words | 20–45 | 28 (100%) | 20 (100%) |
| Hide clothing | 30–60 | 47 (100%) | 36 (100%) |
| Spear | 30–60 | 48 (100%) | 44 (100%) |
| Fire making | 40–120 | 43 (91%) | 19 (91%) |
| First burial | 25–90 | 90 (100%) | 54 (100%) |
| Ochre symbol (only where there is ochre) | 30–120 | 75 (75%) | 107 (75%) |
| Pointing grammar | 60–120 | 91 (66%) | 48 (58%) |
| Origin story | 100–180, not in every world | 114 (25%) | 126 (25%) |
| Era 2 conditions met (§10) | 90–160, then the next climate shift | 99 (58%) | 110 (50%) |
| Knowledge of fire lost at least once | ~40% of worlds | 41% | 50% |
| Player's lineage extinct | < 10% of worlds | 0% | 0% |

Known gaps to tune next: burial comes late without help; the Immortal's help speeds the early era a lot and the
late era little (Inspire should matter more for grammar and the origin story); the origin story is rare. The
numbers will move again once the region map adds migration and real herds.

## 13. Technical notes and status

- Conventions follow `docs/02-technical-architecture.md`: `sim/` is a C++20 library in `radici::sim` with no
  engine dependency, later wrapped by `Source/RadiciSim`; one tick = one in-game hour; stateless PCG32 streams
  keyed by (seed, system, entity, tick) through a chained splitmix64; Q16.16 fixed point for every decision;
  64-bit LifeIds never reused; `RDCS` versioned saves with WRLD/LIFE/MEME/EVNT chunks and per-chunk migrations.
- **Implemented now**: genome and inheritance, personality, needs, daily learning with fidelity loss and
  variants, emergent discovery with alternative routes, practice and forgetting, fire (gain, loss, relight),
  generated taboos, pairing, pregnancy and birth, mortality by cause, grief, regional carrying capacity, band
  fission, neighbour contact and cross-band learning, Teach / Inspire / Calm / gift of fire, era readiness,
  saves, determinism and soak tests, a 3-OS CI with a golden hash.
- **Next**: the region map (positions, ranges, migration, herds and predators as creatures), skills, friends
  and rivals, the Chronicle writer, Provoke and Migrate, casting roster characters onto Lives (§14), then the
  Unreal bridge.

## 14. Named characters in Era 1

Era 1 owns roster entries **C001–C050**. Apart from the core characters (★: Saelith, Aren, her kin, the
Watcher), they are conditional: the simulation **casts** a roster character onto a real Life when the matching
situation happens (the first Life to keep a fire through a Long Winter becomes Grath; the mother whose grief
produces the first burial becomes Sura). If the situation never happens, the character never appears in that
run.

## 15. Open questions
- Local LLM use in Era 1 (architecture §9): only for optional retellings of the origin story built from the
  simulation's memories, with a template fallback?
- How many neighbour bands at maximum settings? The simulation is cheap; the cost is in rendering.
- A "naturalist" mode that shows raw gene values?
