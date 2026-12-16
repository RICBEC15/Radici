# Radici — Era 2 in detail: Tribes & Villages

> The species stops walking. Fields, pots, granaries, "mine", festivals, the first temple, the first raids and
> the first peace. And a courtship that ends in a question.

Version 0.2 · 2026-12-15 (0.1: 2026-12-08) · Part of the era-by-era detail asked for by Riccardo on 2026-12-08 ("detail every era,
discovery and major mission in a text").

This file is the **full content list** of Era 2: timeline, every discovery, every major mission, the character and
village missions, the films and the key characters. It builds on, and must stay consistent with:

- [design document](../../01-design-document.md) §3 (the personal story) and §7 (eras);
- [era-2-tribes-and-villages.md](../era-2-tribes-and-villages.md) (the Era 2 spec and simulation rules, PR #7);
- [05-missions.md](../../05-missions.md) (missions of at most 30 minutes, variety rules V1–V10, films; PR #11);
- the Era 2 roster in [04-characters.md](../../04-characters.md) (C051–C100);
- the Era 1 detail (Moments 2–5 of the courtship are lived in Era 1, see §4.1).

Machine-readable list of the 50 major missions and 14 films:
[`data/missions/era2-major.json`](../../../data/missions/era2-major.json). It passes
`tools/missions/check_missions.py` (every budget ≤ 25 minutes; rules V1–V6).

### Decisions this file follows

| Date | Riccardo decided | What it means here |
|---|---|---|
| 2026-11-28 | Era 2 runs the story up to the engagement; after it the game is free. | The last courtship Moment is **The Question** (E2-M30). After it there are no new scripted relationship Moments; Saelith's own requests and the world's stories continue (§4.6). |
| 2026-12-07 | All play is missions of at most 30 minutes, rarely repetitive, plus films. | Every mission below has a budget ≤ 25 minutes and is checked for repetition. |
| 2026-12-08 | The 500+ hours are **story mode**, not ~90 hours of story plus free play. | All ~162 Era 2 missions are authored story-mode content (main story, characters, turning points, village chronicle). Free roam is extra and never needed. The per-era budgets in 05-missions.md are being updated; Era 2 keeps **55 hours** here until they change. |
| 2026-12-08 | The Meeting with the elf moves to **hour 3** of play. | Era 1 ends with the trust stage already lived (Moments 2–5). Era 2 starts at about hour 40 of a full story-mode run (Era 1 = 40 h). The Meeting trigger in the simulation (era-2 spec §9.2, `story.cpp`) must move from "9 h 30 + winter, 12 h at the latest" to about "2 h 30 + winter, 3 h 30 at the latest". |
| 2026-12-15 | Liraen marries Ezer's son. | §4.4: Liraen and Yaro, Ezer's son, are the second human–elf couple of the story. Their wedding (film E2-F09) always happens; they have no children, so Era 3's question about a child stays open. |
| 2026-12-15 | The Grey Visitor stays a mystery until Era 5. | §4.6: in Era 2 it is never seen clearly and never explained. |

> **Only the Immortal is immortal (Riccardo, 2026-12-16).** Every other living being lives at most 500 years;
> Saelith is the one exception (design doc §2, "Lifespans", PR #21). Elves' bodies show no age and then fade in a
> season, and an elf's name, kin-place and songs pass to an heir. So Liraen, Iorveth-Nal and Vaelor in this era are
> members of lines of heirs: when the same name returns in a later era, more than 500 years on, it is an heir, not
> the same elf (`docs/story/lifespans.md`).

---

## 1. Overview

| | |
|---|---|
| **Length** | **55 hours** of story mode: ~162 missions (~54 h) + 14 films (~51 min). The era-2 spec's older "~110 h" is replaced by 05-missions.md. |
| **Where in the game** | About hour 40 to hour 95 of a full run. The engagement falls near hour 75. |
| **In-game time** | From the settlement to the gate of Era 3. Design target: the courtship takes the first 5–10 in-game years of the village (the simulation's warm stand-in player gets engaged ~3 years after settling); the rest of the era runs over a few generations, mostly in the compressed time of strategy missions and Interludes. |
| **People** | One village of 60–80 at the start; several villages and 300–600 people in the region by the end. |
| **Mission mix** | 30 story · 20 turning points · 70 character · 42 village chronicle. |
| **New verbs** | sow and harvest, herd, fire pottery, raid at night, hold a rite, swear an oath, build a palisade, fight in a line, smelt, tame, brew, weave, boil water, paddle a dugout, press marks on clay (15; rule V9 asks for at least 8). |
| **Film highlights** | The First Village · Promised · The First Temple |
| **Ends with** | The population boom vs. famine crisis and the first marks on clay: the gate to Era 3. |

**What the player feels.** Era 1 was survival. Era 2 is *belonging*: a house, a field, neighbours, a calendar, a
partner. Every gain has a price. The field feeds more people and starves them harder; "mine" makes the village
rich and restless; the palisade keeps raiders out and makes the village a target; the temple gives comfort and
gives Haam power. The Immortal, who never ages, watches the first people they loved here grow old.

---

## 2. Timeline

Era hours count from the first film of Era 2. "Run hour" is the hour of a full story-mode run (Era 1 = 40 h).

| Phase | Era hours | Run hours | What happens | Major missions |
|---|---|---|---|---|
| **1. Stay or Go** | 0–3 | 40–43 | The Shifting Sky: the herds leave, the grain stays. The band settles; the first houses rise. Saelith enters the village. | E2-M01 – M04 |
| **2. First fields** | 3–13 | 43–53 | The first field, the first goats, fired clay, the first honey, the first "mine". The courtship grows: the bow, the oaks, the honey, the sea. | E2-M05 – M12 |
| **3. Stores and rites** | 13–21 | 53–61 | The granary, the Hungry Spring, the first planting festival. The first raid of the region and the first peace offering. | E2-M13 – M18 |
| **4. Forest and fire** | 21–35 | 61–75 | The fields eat the elven forest: the quarrel and the reconciliation. Palisade, Dorrik's raid, copper. Saelith sees the Immortal heal. Ezer wants her as a hostage. The round house, a winter together, Mirrin's wedding, **the engagement**. | E2-M19 – M30 |
| **5. Promised** | 35–47 | 75–87 | Free part of the story. Liraen taken, the elders' judgement, war and Kael's death, the first lament, Liraen's wedding, the first temple, the fever, the trace of the Immortal, Haam's lie. | E2-M31 – M41 |
| **6. The wider world** | 47–55 | 87–95 | The circle in the grass and the night watch. Horses, the council, Hadra's death, the daughter village, Iorveth-Nal's elves go west, marks on clay. | E2-M42 – M50 |

Character and village missions play between the major ones in every phase (§6 and §7). The order is a reference
path: in a real run the Mission Director reorders missions by what the simulation does (05-missions.md §6), and the
conditional ones appear only when their situation happens.

### "Start at…" chapters, new times
The era-2 spec §11 lists the chapters of "Start at…". With Era 1 at 40 hours and the Meeting at hour 3, their
typical point in a full run becomes:

| Chapter | Starts right before | Run hour (was) |
|---|---|---|
| A Winter Hunt | The Meeting | ~3 (~10) |
| The Shifting Sky | E2-M01 Stay or Go | ~40 (~22) |
| The Planting Festival | E2-M15 | ~57 (~40) |
| A Question to Ask | E2-M30 The Question | ~75 (~55) |
| Promised | Just after E2-F07 | ~76 (~56) |

---

## 3. Discoveries

The rule of Era 1 holds: **nothing is unlocked from a tree.** Every idea appears when the right conditions,
materials, needs and minds meet, it spreads by people, and it can be lost if its carriers die or stop practising it.
Every Era 2 idea needs a village (no Era 2 idea can appear in Era 1). Routes, needs and effects below are the ones in
the simulation (era-2 spec §6.3, `sim/src/culture.cpp`); the "played in" column says where the player meets each
discovery as a mission.

### 3.1 In the simulation now (22)

| # | Discovery | How it appears | Needs first | What it changes | Discoverer | Played in | How it can be lost |
|---|---|---|---|---|---|---|---|
| 1 | **Cultivation** | wild grain near the village; faster in a famine | — | hunger −20%, +70 people the land feeds, fills the store | Toren (C053) | E2-M04 The First Field; C-mission *The Seed Basket* | carriers die before teaching the sowing time |
| 2 | **Herding** | wild goats near the village | — | hunger −10%, +25 capacity, yield +15%, **illness +35%** | Belu (C055) | E2-M07 Goats of the Ridge | herds die in a famine or a raid |
| 3 | **Pottery** | clay in the village fire | fire keeping | hunger −5%, store holds 1.4, spoils less | Kirra (C056) | E2-M09 Fire and Clay | rarely: practised every day |
| 4 | **Granary** | a village that farms | cultivation | +25 capacity, store ×2, spoils least, yield +10% | Hadra (C052) | E2-M13 The Granary | burned in a raid (rebuilt if the idea survives) |
| 5 | **Weaving (the loom)** | fibre, in the cold | hide clothing | warmth −20% | Tavi (C069) | C-mission *The Loom* | |
| 6 | **Palisade** | after a raid, straight wood | knapping | safety −20%, defence +50% | Ottar (C063) | E2-M20 Ottar's Wall | |
| 7 | **Brewing** | food in store | cultivation, pottery | belonging −5%, the harvest feast | Mael (C064) | C-mission *The First Beer* | |
| 8 | **Copper** | green stones in a hot fire | pottery, fire making | safety −10%, fighters +30% | Ubo (C073) | E2-M24 Green Stones | the smith dies without apprentices (*The Copper Knife*) |
| 9 | **Horse taming** | wild horses on the steppe | herding | safety −5%, raiders +30% | Fyr (C076) | E2-M41 The Horse That Stayed | |
| 10 | **Boiled water** | sickness from the herds and a death | pottery | illness −25% | Wynna (C083) | E2-M39 The Fever | forgotten when the fevers stop |
| 11 | **Tally sticks** | food in store | cultivation, proto-words | yield +10% (less waste) | Talo (C082) | C-mission *Notches* | |
| 12 | **Property** (norm) | a crowded village | cultivation | hunger −5%, yield +25%, **tension up** | Assim (C054) | E2-M11 Mine | can lose out to shared fields |
| 13 | **Shared fields** (norm) | — | cultivation | belonging −5% | Oya (C093) | E2-M47 The Daughter Village; C-mission *Shared Fields* | can lose out to property |
| 14 | **Chiefdom** (norm) | — | — | safety −10%, fighters +10%, tension up | Omo (C057) | E2-M45 Council or Chief | |
| 15 | **Council** (norm) | — | pointing grammar | belonging −5%, tension down | Corrin (C070) | E2-M45 Council or Chief; C-mission *The First Vote* | |
| 16 | **Raiding** (norm) | a famine, or after being raided | — | raids possible without famine, tension up | Dorrik (C060) | E2-M16 Omo's Water | fades with long peace |
| 17 | **Peace offering** (norm) | after a raid with deaths | gift exchange | peace possible, tension down | Shen-Ka (C058) | E2-M17 The Widow's Basket | |
| 18 | **Planting festival** (rite) | food in store | cultivation, burial | belonging −10%, yield +10%, a festival every spring | Valla (C059) | E2-M15 The Planting Festival; C-mission *Valla's Stars* | a failed year can discredit it (*The Failed Rain*) |
| 19 | **Sacred place** (first temple) | during the festival | planting festival | belonging −10% | Haam (C071) | E2-M36 Haam's Shrine | |
| 20 | **Tomb mound** | a death | burial | belonging −5% | Edda (C075) | E2-M34 The First Lament | |
| 21 | **Lament** | a death | proto-words | belonging −5% | Ama-Lia (C090) | E2-M34 The First Lament | |
| 22 | **Marks on clay** (proto-writing) | food in store and clay | tally sticks, pottery, property | the seed of writing; one of the gates to Era 3 | Hesta (C096) | E2-M50 Marks on Clay | the elders call it witchcraft and break the tablets |

Known gap (era-2 spec §12): council and marks on clay do not yet spread on their own in the simulation, so the Era 3
gate is not reached in the test runs. The missions E2-M45 and E2-M50 are where the player helps them; the balance is
to be tuned with Era 3.

### 3.2 Planned for the next version of the simulation (8)

These ideas fit the era and the missions below but are not in `culture.cpp` yet. Each needs a recipe and tests
before the missions that use it can be built.

| Discovery | How it should appear | Needs first | Effect (proposed) | Face | Played in |
|---|---|---|---|---|---|
| **Grinding stone** | grain in store, flat stones | cultivation | hunger −5%; bread possible | Dagny (C097) | village chronicle *Flour Day* |
| **Bread oven** | pottery and grain | grinding stone, pottery | spoils less; feasts | Mael (C064) | C-mission *The Feast That Went Wrong* |
| **Flint sickle** | harvest time | knapping, cultivation | harvest yield +10% | Toren (C053) | C-mission *Toren's Rival Field* |
| **Beekeeping** (hives) | wild bees near the village | pottery | gifts and trade; honey as medicine | Mosse (C095) | E2-M10 The Honey Gift; C-mission *The Swarm* |
| **Dugout canoe** | a lake or river, big trees | fire keeping, knapping | travel on water; fishing yield | Senna (C086) | E2-M44 Across the Water |
| **Stilt houses** | a lake shore village | dugout canoe | safety from raids and floods | Senna (C086) | C-mission *Houses on Water* |
| **Captive trade** (norm) | after a war, a slaver nearby | raiding | wealth for a few; fear and revenge | Garrow (C066) | C-missions *The Captive Market*, *Garrow's Camp* |
| **Oath** (norm) | a peace offering with witnesses | peace offering | peace lasts longer; breaking it is remembered | Shen-Ka (C058) | E2-M17, C-mission *Two Widows* |

### 3.3 New verbs (rule V9)

Fifteen new verbs, each a new mechanic: **sow and harvest** (E2-M04), **herd** (M07), **fire pottery** (M09),
**raid at night** (M16), **swear an oath** (M17), **build a palisade** (M20), **fight in a line** (M22, M43),
**hold a rite** (M15), **smelt** (M24), **tame** (M41), **brew** (*The First Beer*), **weave** (*The Loom*),
**boil water** (M39), **paddle a dugout** (M44), **press marks on clay** (M50). More than a third of the era's missions
use one of them.

---

## 4. The story of Era 2

Five story lines run through the era. They are made of the 30 story missions (tier **S** in §5), and they cross
each other on purpose: the courtship is never only about two people.

### 4.1 Before Era 2 starts (lived in Era 1)
The Meeting (hour ~3) and the trust stage: Moments 2–5 of the era-2 spec §9.2 (*Shared Food*, *The First Common
Word*, *Her People*, *Defending the Grove*) are Era 1 story missions. When Era 2 starts, Saelith trusts the
Immortal, has shown them her people, and has fought at their side once.

### 4.2 The courtship (chain `courtship`, Moments 6–12 and the engagement)
The relationship Moments of the era-2 spec §9.2 become missions. Their conditions and answers are unchanged; the
mission is how the Moment is played.

| Moment (spec §9.2) | Mission | Era h |
|---|---|---|
| 6 Village Songs | E2-M03 Village Songs | 1 |
| — (new) her place in the village | E2-M05 Pointed Ears, E2-M06 Saelith's Bow | 3–4 |
| 7 The Honey Gift | E2-M10 The Honey Gift | 8 |
| 8 Journey to the Sea | E2-M12 Journey to the Sea + film *The Sea* | 12 |
| 9 The Planting Festival | E2-M15 The Planting Festival | 17 |
| 10 The Quarrel | E2-F05 + E2-M19 The Quarrel | 21 |
| 11 Reconciliation | E2-M21 Say It at the Grove | 23 |
| 12 The Round House | E2-M26 The Round House | 29 |
| — (new) everyday life together | E2-M28 A Winter Together, E2-M29 Mirrin's Cords | 32–33 |
| The engagement (§9.3) | E2-M30 **The Question** + film *Promised* | 35 |

- **The quarrel always costs something** (spec §9.2): the fields burn the elven forest and every answer raises
  resentment. Only the reconciliation brings it down. This is the low point before the engagement.
- **The Question** is staged by the player: place, words, gift. Places and gifts that echo what they lived (the sea
  after the journey, honey after the honey gift, her language) mean more to her. Asked too early she says
  **"not yet"**, tenderly; the mission ends and opens again later. It cannot fail.
- **She is not a reward.** Abuse can make her leave before the engagement (spec §9.5). The missions never reward
  it; if she leaves, the courtship missions wait, and the long way back is played as her-request missions.
- New missions added between the Moments (Pointed Ears, Saelith's Bow, A Winter Together, Mirrin's Cords) have no
  Bond conditions of their own; they give the village a way to accept her, and give the player time with her that
  is not a test.

### 4.3 The elves and the humans (chain `elves`)
The fields grow, the forest shrinks. Liraen (C051) wants a border; Iorveth-Nal (C088) wants the elves gone from
the humans forever.
*Liraen's Oaks* (border stones) → *Liraen's Warning* (the elders want Saelith home) → *The Quarrel* → *The Body in
the River* (the first elf killed by a human hand: a frightened boy who thought she was the spirit that takes the
cattle) → *The Elders' Judgement* (the elves judge the engagement; Saelith gives up her seat) → *Defend Her People*
(the grove burns; Iorveth-Nal fights the Immortal too) → film *The Elves Go West* → *The Long Walk West* (escort
the leaving elves past villages that remember the body in the river). At the end of Era 2 Iorveth-Nal and the
elves who follow him are gone west. Saelith's own grove (Vaelor, Myrrwen) stays near the humans, and so does
Liraen, now married to Yaro (§4.4). The great withdrawal of the elves comes later, in Era 3. This answers the spec's
open question on "how much the wars involve her people".

### 4.4 Ezer's price and Liraen's wedding (chain `ezer`)
Ezer (C084) wants Saelith as a hostage to bind the elves. *Ezer's Price* (she offers herself before the Immortal can
answer) opens two roads, and both lead Liraen (C051) to Ezer's village and to his son, **Yaro**:
- if the Immortal bargains another price, Liraen goes of her own will, as an elven envoy who lives in his village;
- if the Immortal refuses, Ezer takes Liraen by force. *Liraen Taken* is the night rescue from his stockade, where
  she will not leave without Yaro, who protected her.

Then comes the character mission *Ezer's Blessing* (E2-C53). The Immortal goes to ask Ezer to bless the marriage,
ready for a fight, and Ezer agrees at once: an elf in his family is the bond he always wanted. It is Iorveth-Nal who
refuses. The film *The First Joining* (E2-F09) is their wedding.

**Liraen marries Yaro** (Riccardo, 2026-12-15). They are the second human–elf couple of the story, after the
Immortal and Saelith, and the first to marry, under the oaks Liraen once marked as the border (E2-M08). The wedding
always happens; what the player did decides what it means:
- Liraen went as an envoy, or was rescued together with Yaro, and Ezer gave his blessing: the wedding binds Ezer's
  village to the elves who stay, and Ezer stops raiding the valley.
- Liraen was taken out of the stockade alone, or the blessing was not won: Yaro leaves his father's village to follow
  her, they marry without Ezer, and Ezer stays a rival of the Immortal's village for the rest of the era.

What keeps the later story intact:
- Their wedding is a normal film (4 minutes), not a signature film: the great wedding of the story stays the
  Immortal's and Saelith's, in Era 3.
- Liraen and Yaro have no children. Whether an elf and a human can have a child stays the question that Era 3 asks
  (*Can We Have a Child?*) and that the son answers in Era 4.
- Yaro is mortal and grows old; Liraen will outlive him by centuries, and her line of heirs keeps her name (the
  Liraen of Era 5, C207, keeper of the last grove, is one of them). It is the Immortal's and Saelith's story seen in a mirror, and Saelith sees it.
- Iorveth-Nal's refusal is one more reason his elves go west (§4.3), and one reason Liraen stays.

### 4.5 The trace of the Immortal (chain `trace`)
The village begins to notice that the stranger does not age. *Wounds That Close* (Saelith sees a spear wound close
overnight: "then I will be the one who grows old") → *The First Lament* (Kael's death) → *Why Don't You Age?* (the
carvings on Oru's grave show the Immortal's face, unchanged) → *Rook and the Relic* (Orm's relic from Era 1, warm
and humming when Saelith touches it; it returns in Era 5 as C249) → *Nell's Secret* (Haam sells the grain offered to
"the god") → *Sorrel's Story* (the myth of the Immortal, told wrong, sells better). The first myth of the Immortal is
born here; Era 3 writes it down.

### 4.6 The Grey Visitor (chain `grey`)
The second sighting of the aliens after Era 1's Watcher (C050). *The Circle in the Grass* (Ilka, C099: a perfectly
circular burn, still warm, glass at its centre) → *Night Watch* (cattle vanish; one comes back at dawn with a perfect
circle shaved in its hide) → film *Lights over the Steppe*.

**It stays a mystery until Era 5** (Riccardo, 2026-12-15). In Era 2 the Grey Visitor is never seen clearly and never
explained, nobody gets proof, and no mission solves it. It foreshadows the Hollow without showing them; the invasion
chronicle reveals them in Era 5, where Orm's relic is identified too (C249).

### 4.7 After the engagement: the free part
From E2-M30 on, the era offers **no more relationship Moments** (spec §9.4). Saelith lives at the Immortal's side
with her own AI and goals. Her **requests** become optional story missions: protect her people (*Defend Her
People*), see the sea again (*Across the Water*), understand why the Immortal does not age (*Why Don't You Age?*).
Intimacy follows design doc §3.7 and the spec §9.4 exactly; this file adds nothing to it. The wedding (Era 3), the
son (Era 4) and the loss (Era 5) stay where the design doc puts them.

---

## 5. The 50 major missions and 14 films

**S** = story mission (30), **T** = era turning point (20). Minutes are the design budget (travel + play + talk +
scenes), always ≤ 25 so that slower players stay under 30. Twists change the situation halfway. Totals: 1,134
minutes of missions (average 22.7, longest 25), 51 minutes of films, 49 of 50 missions with a twist, 43 different
archetypes in 11 families.

| Era h | Id | | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|---|---|
| 0:00 | E2-F01 | Film | **The Shifting Sky** | — | 4 | A cold year. The herds do not come back to the valley; the wild grain does. The band turns to look at the stranger who never ages. |
| 0:06 | E2-M01 | T | Stay or Go | `schism` · talk · Sibb (C068) | 20 | The Transition crisis as a mission. Half the band wants to follow the herds, half wants to stay by the grain. Hear both sides around the fire and answer: stay, or lead them away. *Twist: Sibb, who loves the old hunting life most, is the one who says stay: she is too old to walk.* |
| 0:30 | E2-M02 | T | Where the Houses Go | `found_a_place` · strategy · Hadra (C052) | 23 | Compressed time: choose house plots, the fire, the water path and the first store pit with Hadra. Where you put things decides floods, smoke and quarrels for generations. *Twist: the best dry ground is where the band buried its dead in Era 1.* |
| 1:00 | E2-F02 | Film | **The First Village** | — | 5 | Seasons pass in one shot: walls of wattle and mud rise, smoke comes from ten roofs. At the edge of the trees, Saelith watches the place where the stranger now lives. |
| 1:18 | E2-M03 | S | Village Songs | `outsider_in` · talk · Mirrin (C079) | 20 | Moment 6. Saelith comes into the village for the first time. Mirrin befriends her and teaches her the songs. Sing with her, listen, or leave the fire. *Twist: the song Mirrin teaches her is a lament for hunters killed by elves.* |
| 2:30 | E2-M04 | T | The First Field | `experiment` · craft · Toren (C053) | 21 | Toren wants to make grain grow where he chooses. Clear, sow, weed and protect a small plot through one compressed season. The cultivation idea is born, or not. *Twist: the only seeds that sprout are the ones spilled by accident at the old camp.* |
| 3:30 | E2-M05 | S | Pointed Ears | `win_a_skeptic` · talk · Hadra (C052) | 20 | Half the village wants the elf outside the walls at night. Convince Hadra and the elders that she may sleep inside. *Twist: Hadra agrees because Saelith secretly healed her grandson last winter.* |
| 4:00 | E2-M06 | S | Saelith's Bow | `first_demonstration` · action · Saelith (player-named) (C001) | 22 | The village boys laugh at a woman with a bow. Saelith shows them. Help her teach the bow without turning it into a contest she has to lose. *Twist: she refuses to let them shoot the white stags her people hold sacred.* |
| 4:30 | E2-M07 | T | Goats of the Ridge | `hunt` · stealth · Belu (C055) | 22 | Belu wants live goats, not dead ones. Stalk a wild herd, cut off three females and walk them down to a pen without a spear thrown. *Twist: a kid follows Belu home on its own, and the mother follows the kid.* |
| 6:00 | E2-M08 | S | Liraen's Oaks | `her_request` · explore · Liraen (C051) | 22 | Saelith asks you to walk the line between fields and forest with her cousin Liraen, and to set stones where the fields must stop. *Twist: Toren's new field already crosses the old oaks.* |
| 7:00 | E2-M09 | T | Fire and Clay | `apprentice` · craft · Kirra (C056) | 22 | Kirra's clay hardens in the village fire. Build a pit kiln with her, fire a batch, and teach two others before the rains. *Twist: the pots crack until Kirra mixes crushed shell into the clay.* |
| 8:30 | E2-M10 | S | The Honey Gift | `gift` · explore · Mosse (C095) | 23 | Moment 7. Mosse shows you how to smoke out wild bees. Bring the comb back whole, then choose: give it to Saelith in secret, before the village, or keep it. *Twist: a bear got to the hive first.* |
| 10:00 | E2-M11 | T | Mine | `shape_a_law` · talk · Assim (C054) | 22 | The village is crowded and Assim plants boundary stones around 'his' field. Others follow, others pull them out. Shape what the village decides: property, shared fields, or both. *Twist: Assim says the field is his because the stranger blessed it.* |
| 12:00 | E2-M12 | S | Journey to the Sea | `journey_together` · explore · Saelith (player-named) (C001) | 25 | Moment 8. Saelith has never seen the sea. Follow the river with her to the shore. Walk with her, race her into the waves, or turn back halfway. *Twist: Ivi, a village girl walking to prove the world is round like a pot, is following you.* |
| 12:24 | E2-F03 | Film | **The Sea** | — | 3 | Saelith at the edge of the water, the first time. She says a word in elvish you do not know yet. Much later you learn it means 'enough'. |
| 13:30 | E2-M13 | T | The Granary | `plan_the_stores` · strategy · Hadra (C052) | 23 | Compressed time across a harvest: decide what to store, where, and who guards it. Hadra's granary becomes the village's heart. *Twist: rats eat through the first one: it must be raised on stones.* |
| 15:00 | E2-M14 | T | The Hungry Spring | `famine_winter` · strategy · Raska (C074) | 24 | Two bad harvests. The store is empty before the grass is green. Ration, send hunters, choose who eats first. The village will remember your choices. *Twist: Raska the fool predicted it, and his hidden pit feeds the children.* *Offered when: an empty store in a farming village in winter or spring.* |
| 16:00 | E2-F04 | Film | **Counting the Stars** | — | 3 | Valla on a roof at night, pebbles in rows, watching the same star rise. She marks the day the year turns. |
| 17:00 | E2-M15 | S | The Planting Festival | `festival` · talk · Valla (C059) | 24 | Moment 9 and the first festival of the region. Seven days of rite; on the last night: dance with Saelith, watch her dance, or leave early. *Twist: Valla asks the elf to lead the dance, and half the village falls silent.* |
| 18:30 | E2-M16 | T | Omo's Water | `ambush` · stealth · Omo (C057) | 24 | The first raid of the region. Omo leads the young men at night to break a dam upriver. Join him, stop him, or warn the other village. *Twist: the other village dammed the stream to keep a sickness away from its children.* |
| 19:30 | E2-M17 | T | The Widow's Basket | `peace_talks` · talk · Shen-Ka (C058) | 23 | Shen-Ka lost her husband in the raid. She carries grain to the enemy instead of a spear. Escort her and speak for the peace offering. The first oath. *Twist: the other chief accepts only if the stranger who does not age swears too.* |
| 20:30 | E2-M18 | S | Liraen's Warning | `field_observation` · explore · Liraen (C051) | 23 | Liraen brings you, hidden, to the edge of an elven council. Listen to what the elders say about the humans, and about her. *Twist: Iorveth-Nal plans to take Saelith home by force.* |
| 21:00 | E2-F05 | Film | **The Fields Eat the Forest** | — | 3 | Smoke over the elven grove: the village is burning trees for new fields. Saelith stands among the stumps. |
| 21:12 | E2-M19 | S | The Quarrel | `quarrel_and_repair` · talk · Iorveth-Nal (C088) | 22 | Moment 10. Iorveth-Nal comes out of the trees with the elven elders. Saelith demands that you stop the burning. Take her side, ask for time, or take the village's side. Every answer costs something. *Twist: Liraen sides with the humans.* |
| 22:30 | E2-M20 | T | Ottar's Wall | `raise_defenses` · craft · Ottar (C063) | 22 | After the raids, Ottar wants a wall of sharpened stakes. Cut, carry and set the palisade with him before the autumn, and choose where the gate goes. *Twist: Dorrik's scouts watch from the hill while you build.* |
| 23:30 | E2-M21 | S | Say It at the Grove | `her_request` · talk · Saelith (player-named) (C001) | 22 | Moment 11. Fifteen days of silence. She asks one thing: come to the grove and say it in front of her elders. Say you were wrong, walk with her, or explain yourself. *Twist: the elders let you in only unarmed and blindfolded.* |
| 25:00 | E2-M22 | T | Dorrik Burns the Hills | `battle_from_the_front` · action · Dorrik (C060) | 24 | Dorrik's hill raiders attack a neighbour village. Your first battle in a line of shields and spears: hold the slope, then decide whether to chase them into the hills. *Twist: Dorrik's raiders are starving too: their own granary burned first.* |
| 25:30 | E2-M23 | S | Wounds That Close | `heal_the_sick` · talk · Saelith (player-named) (C001) | 20 | You fell on the slope with a spear through you. Saelith tends the wound and watches it close overnight. The first time she sees what you are. *Twist: she is not afraid; she laughs: then I will be the one who grows old.* |
| 26:00 | E2-F06 | Film | **Fire on the Hill** | — | 3 | The burned hill village at dawn. Survivors walk to your gate. For the first time the village takes in strangers who are not kin. |
| 27:00 | E2-M24 | T | Green Stones | `experiment` · craft · Ubo (C073) | 22 | Ubo is sure the green stones hide something. Heat them hotter than any fire before, with bellows of hide, until bright metal runs. *Twist: copper first drips out of Kirra's pottery kiln, by accident.* |
| 28:00 | E2-M25 | S | Ezer's Price | `hostage_exchange` · talk · Ezer (C084) | 23 | Ezer will stop raiding the valley if the elves give him a hostage: Saelith. Bargain for another price (an elven envoy who lives in his village), or refuse and prepare for what follows. *Twist: Saelith offers herself before you can answer.* |
| 29:30 | E2-M26 | S | The Round House | `shared_task` · action · Adu (C080) | 23 | Moment 12. With Adu, build the round house you will share: posts, wattle, the ridge pole lifted by the whole village. Build it together, let her choose the place, or build it alone. *Twist: Saelith wants a living tree to grow through the middle of the house.* |
| 31:00 | E2-M27 | S | The Body in the River | `who_did_it` · explore · Gam (C087) | 23 | Gam the fisherman finds an elf in the river, killed by a human hand. Read the wounds and the tracks before Iorveth-Nal's people find the body. *Twist: the killer is a frightened boy who thought the elf was the spirit that takes the cattle.* |
| 32:00 | E2-M28 | S | A Winter Together | `journey_together` · talk · Saelith (player-named) (C001) | 22 | Snowed in for days in the new round house. She tells you her people's oldest stories, and asks for yours. You have none older than the plain where you woke. *Twist: the oldest elven story speaks of a grey visitor too.* |
| 33:00 | E2-M29 | S | Mirrin's Cords | `festival` · explore · Mirrin (C079) | 23 | Mirrin marries. Saelith sees her first human wedding and asks you, quietly, what it means. *Twist: Mirrin asks Saelith, the elf, to tie the cords: the village accepts her.* |
| 35:00 | E2-M30 | S | The Question | `alliance_oath` · talk · Saelith (player-named) (C001) | 24 | The engagement. You stage it: the place (village, grove, sea, festival ground), the words (simple, a promise, her own language) and a gift. Too early, and she answers 'not yet', tenderly. *Offered when: festival and reconciliation lived; affection 70, trust 65, safety 60, resentment 30 or less.* |
| 35:24 | E2-F07 | Film | **Promised** | — | 6 | Her answer, and the night after: the village fire, Mirrin's song, her people's silence at the edge of the trees. From here the story is yours. |
| 36:30 | E2-M31 | S | Liraen Taken | `rescue_captives` · stealth · Liraen (C051) | 24 | Refused, Ezer takes Liraen instead. Get into his stockade at night and bring her home. *Twist: she will not leave without Ezer's son Yaro, who protected her.* *Offered when: Ezer's Price refused or failed.* |
| 37:30 | E2-M32 | S | The Elders' Judgement | `trial_or_judgement` · talk · Iorveth-Nal (C088) | 24 | Iorveth-Nal calls the elven council to judge the engagement. A human may speak once. What you say decides how her people will see you for centuries. *Twist: Saelith gives up her seat among the elders before the vote.* |
| 38:30 | E2-M33 | T | The Third Raid | `raid_defense` · action · Kael (C092) | 23 | Three raids in five years: war. Hold the gate with Kael, your brother-in-arms, through the night. *Twist: Kael opens the gate to let fleeing children in.* |
| 39:00 | E2-F08 | Film | **Kael** | — | 3 | Morning after the battle. Kael dies in your arms, the first friend of this era. Nobody has words yet for what they feel. |
| 39:30 | E2-M34 | S | The First Lament | `memorial` · craft · Ama-Lia (C090) | 20 | Edda raises the first tomb mound for Kael; Ama-Lia finds the first lament. Help carry the earth, and choose what the song says about him. *Twist: Saelith sings in elvish and the village learns her words.* |
| 41:00 | E2-M35 | S | Dagny's Grandchild | `heal_the_sick` · craft · Dagny (C097) | 23 | Dagny's daughter is in a hard labour and the healer is away. Saelith knows elven ways; you know the band's. Bring the child safely into the world together. *Twist: Saelith asks, very quietly, if a child of an elf and an immortal could exist.* |
| 41:36 | E2-F09 | Film | **The First Joining** | — | 4 | Liraen and Yaro marry under the oaks she once marked as the border, elves on one side of the stones, humans on the other. Saelith holds the Immortal's hand and asks, without words, when. |
| 42:00 | E2-M36 | T | Haam's Shrine | `raise_a_monument` · strategy · Haam (C071) | 23 | During the festival, Haam wants a sacred place on the hill. Guide the work in compressed time; the first temple of the region rises. *Twist: Haam announces that the stranger is the god of the shrine.* |
| 42:24 | E2-F10 | Film | **The First Temple** | — | 5 | Stone on stone on the hilltop. Inside, a figure of clay that has your face. People kneel when you walk past. |
| 44:00 | E2-M37 | S | Why Don't You Age? | `the_immortal_trace` · explore · Saelith (player-named) (C001) | 23 | Saelith asks to understand. Take her to the overgrown camp of the first band and find what they left about you. *Twist: the carvings on Oru's grave show your face, unchanged after a hundred years.* |
| 44:30 | E2-M38 | S | Rook and the Relic | `ruin_dive` · action · Rook (C089) | 23 | A tomb robber is digging in the oldest graves. Chase Rook through the collapsing cave where Orm hid the smooth thing no hand made. *Twist: the relic is warm, and hums when Saelith touches it.* |
| 45:00 | E2-M39 | T | The Fever | `epidemic` · strategy · Wynna (C083) | 24 | Fever spreads from the herds. In compressed time, help Wynna find why boiled water saves people, and convince the village before it is too late. *Twist: Belu's family is already sick.* *Offered when: herding village with a death from illness.* |
| 46:00 | E2-M40 | S | Nell's Secret | `hidden_enemy` · stealth · Nell (C072) | 23 | Nell, Haam's servant, says the priest lies in your name. Watch the shrine store at night and find out where the offerings go. *Twist: Haam trades the god's grain to Garrow for captives.* |
| 46:30 | E2-M41 | T | The Horse That Stayed | `field_observation` · stealth · Fyr (C076) | 24 | On the steppe, Fyr is the only one who can come close to the wild horses. Watch how he does it, and learn to lead a horse without a rope. *Twist: Fyr is from Kuna's horse clan, and gives the horses to the village, not his own people.* |
| 47:30 | E2-M42 | S | The Circle in the Grass | `strange_sign` · explore · Ilka (C099) | 23 | Ilka the shepherd finds a perfectly circular burn where her sheep grazed. No fire makes this shape. Walk it with her. *Twist: the burn is still warm and the soil at its centre has turned to glass.* |
| 49:00 | E2-M43 | S | Defend Her People | `her_request` · action · Saelith (player-named) (C001) | 24 | Raiders set the grove on fire. Saelith asks you to fight for her people, even though they do not want you. *Twist: Iorveth-Nal refuses human help and fights you too.* |
| 49:30 | E2-M44 | S | Across the Water | `crossing` · action · Senna (C086) | 24 | Saelith wants to see the sea again, and beyond it. Senna's lake people lend a dugout canoe. Paddle her to the island on the horizon before the weather turns. *Twist: the storm shows that the elf who loves the sea is afraid of deep water.* |
| 50:00 | E2-M45 | T | Council or Chief | `succession` · talk · Corrin (C070) | 23 | Hadra is dying. Omo wants to be war chief of all the villages; Corrin wants the elders to decide together. Speak at the first council. *Twist: Hadra votes for the council against her own son.* |
| 50:24 | E2-F11 | Film | **Hadra** | — | 3 | Hadra dies the winter after the council. Her granary is full. The whole valley walks past her pyre, and Omo is the last to leave. |
| 51:00 | E2-M46 | S | Night Watch | `endure_the_night` · stealth · The Grey Visitor (C100) | 23 | Cattle vanish at night without a sound. Watch the high pasture until dawn. Something comes. You never see it clearly. *Twist: a cow comes back at dawn, unharmed, with a perfect circle shaved in its hide.* |
| 51:18 | E2-F12 | Film | **Lights over the Steppe** | — | 2 | Far away, seen only by a sleepless herd boy: three slow lights in a row, then none. |
| 51:30 | E2-M47 | T | The Daughter Village | `guide_a_migration` · strategy · Oya (C093) | 24 | The village is too big. Oya leads half of it to a new valley; guide the march, the split of the store and the first year. *Twist: Pirro is the first to claim a field in the village of shared fields.* |
| 52:18 | E2-M48 | S | Sorrel's Story | `retell_the_myth` · talk · Sorrel (C098) | 21 | A wanderer sells a story about the stranger who never grows old. It is almost true. Correct him, or let the myth grow. *Twist: the true story bores them; they pay for the false one.* |
| 52:48 | E2-F13 | Film | **The Elves Go West** | — | 4 | Iorveth-Nal leads his followers west, away from the human lands. Saelith's own grove stays, and Liraen stays with Yaro. Iorveth-Nal does not look back. |
| 53:00 | E2-M49 | S | The Long Walk West | `escort` · talk · Iorveth-Nal (C088) | 23 | Iorveth-Nal's elves are leaving. Their column must cross three human villages that remember the body in the river. Walk with them and keep the spears down. *Twist: Iorveth-Nal thanks you once, in human words.* |
| 54:00 | E2-M50 | T | Marks on Clay | `inventor_patron` · talk · Hesta (C096) | 22 | Hesta presses signs into wet clay to show whose grain is whose. The elders say it is witchcraft. Protect her and the idea: the seed of writing, and the gate to Era 3. *Twist: the first word anyone writes is a debt.* |
| 55:00 | E2-F14 | Film | **Clay Remembers** | — | 3 | Rows of clay tablets drying in the sun. Too many mouths, too little land. The next age is close. (Ends Era 2 once Era 3 exists.) |

---

## 6. Character missions (70)

Every Era 2 roster character (C051–C099) gets one or two missions of their own, on top of the major missions they
lead. As in Era 1 they are **cast** onto real Lives when the matching situation happens (era-2 spec §14), so the
missions appear when the simulation makes them possible. Ids `E2-C01`–`E2-C70`; budgets 14–24 minutes, average
about 19. The Grey Visitor (C100) has no mission of its own: it is only in the story (§4.6).

| Id | Character | Mission | Shape | What happens |
|---|---|---|---|---|
| E2-C01 | Liraen (C051) | Seeds for the Grove | `gift` · craft | A field fails. Liraen asks to plant acorns in it; the farmer who owns it says no. |
| E2-C02 | Hadra (C052) | The Chief's Grandson | `lost_person` · explore | The boy Saelith healed goes missing on the night of the first frost. |
| E2-C03 | Toren (C053) | The Seed Basket | `save_the_lost_idea` · strategy | Toren is dying, and only he knows when to sow. Get the sowing time to enough carriers. |
| E2-C04 | Toren (C053) | Toren's Rival Field | `settle_a_quarrel` · talk | Two families sow the same plot. The flint sickle is the prize. |
| E2-C05 | Assim (C054) | Stones Moved at Night | `who_did_it` · stealth | Someone moves Assim's boundary stones. Twist: it is his own brother. |
| E2-C06 | Assim (C054) | Assim's Debt | `trial_or_judgement` · talk | Assim lent grain and now claims a field for it: the first debt is judged. |
| E2-C07 | Belu (C055) | The Sick Kid | `heal_the_sick` · craft | A goat kid is dying and Belu's children cry. The first sign of the herds' sickness. |
| E2-C08 | Belu (C055) | Belu Alone | `memorial` · talk | The fever took his family. Keep Belu from walking into the hills to die. |
| E2-C09 | Kirra (C056) | The Big Jar | `experiment` · craft | Kirra wants a jar as tall as a child for the store. It keeps collapsing. |
| E2-C10 | Kirra (C056) | The Potter's Mark | `trade_deal` · talk | Another village copies Kirra's pots. She wants her sign on every one. |
| E2-C11 | Omo (C057) | Omo's Spearmen | `apprentice` · talk | Omo asks you to train the young men. Teach them to hold a line, or to stay home. |
| E2-C12 | Omo (C057) | Omo's Revenge | `ambush` · action | After Hadra's death Omo plans to burn a village. Get there first. |
| E2-C13 | Shen-Ka (C058) | Two Widows | `alliance_oath` · talk | Shen-Ka and the enemy's widow swear their children will marry. The oath idea is born. |
| E2-C14 | Shen-Ka (C058) | The Orphans | `escort` · talk | Children of both villages, orphaned by the raids. Bring them to Shen-Ka's house. |
| E2-C15 | Valla (C059) | Valla's Stars | `field_observation` · talk | Set posts with Valla to mark where the sun rises on the longest day. |
| E2-C16 | Valla (C059) | The Failed Rain | `schism` · talk | The festival brought no rain. The village turns on Valla. |
| E2-C17 | Dorrik (C060) | Dorrik's Envoy | `trade_deal` · talk | Dorrik sends his son to trade grain for copper. A trap, or a real offer? |
| E2-C18 | Dorrik (C060) | The Hill Fort | `battle_from_the_front` · strategy | End Dorrik's raids: besiege his hill, or starve it, or make him a neighbour. |
| E2-C19 | Jun (C061) | Across the Clans | `escort` · talk | Get Jun to Ressa's village and back without a feud starting. |
| E2-C20 | Jun (C061) | The Lovers' Trial | `trial_or_judgement` · talk | Both clans judge the lovers. The courtship of the Immortal is the precedent everyone cites. |
| E2-C21 | Ressa (C062) | Ressa's Flight | `escape_the_hazard` · action | Her clan promises her to Dorrik's son. She runs at night through the marsh. |
| E2-C22 | Ottar (C063) | The Wall Burns | `escape_the_hazard` · explore | Fire arrows on the dry palisade. Get people out and save the gate. |
| E2-C23 | Ottar (C063) | The Watchtower | `raise_defenses` · craft | Ottar wants to see the raiders coming. Build the first tower. |
| E2-C24 | Mael (C064) | The First Beer | `experiment` · craft | Grain left wet in a pot starts to bubble. Mael says it is a gift. **Brewing.** |
| E2-C25 | Mael (C064) | The Feast That Went Wrong | `settle_a_quarrel` · talk | A drunken brawl at the harvest feast becomes a blood feud by morning. |
| E2-C26 | Ivi (C065) | The Edge of the World | `scout_unknown_land` · explore | Ivi walks off west to find the world's edge. Follow her and decide when to turn back. |
| E2-C27 | Garrow (C066) | The Captive Market | `hidden_enemy` · stealth | People disappear after every raid. Find the man who buys them. |
| E2-C28 | Garrow (C066) | Garrow's Camp | `rescue_captives` · action | Free the captives with Pema's help, at night, before they are sold on. |
| E2-C29 | Pema (C067) | Pema's Road Home | `escort` · action | Pema leads the freed captives home through Dorrik's hills. |
| E2-C30 | Sibb (C068) | Sibb's Last Hunt | `hunt` · action | The old woman wants one last hunt like before the fields. Make it happen. |
| E2-C31 | Tavi (C069) | The Loom | `experiment` · craft | Tavi stretches threads on a frame and weights them with stones. **Weaving.** |
| E2-C32 | Tavi (C069) | Cloth for a Bride | `trade_deal` · talk | Bargain with Tavi for the cloth that can be the engagement gift. |
| E2-C33 | Corrin (C070) | The First Vote | `shape_a_law` · talk | Drought. The council must decide who gets the water first. |
| E2-C34 | Haam (C071) | The Priest's Trial | `trial_or_judgement` · talk | After Nell's secret: judge Haam, or let the god he invented judge him. |
| E2-C35 | Nell (C072) | Nell Runs | `escort` · action | Haam's men hunt Nell. Get her to the lake-dwellers. |
| E2-C36 | Ubo (C073) | The Copper Knife | `apprentice` · craft | Ubo's eyes fail. Teach casting to Brann before the knowledge is lost. |
| E2-C37 | Ubo (C073) | Copper for the Hills | `win_a_skeptic` · talk | Dorrik wants copper blades. Ubo wants to sell. Convince him, or not. |
| E2-C38 | Raska (C074) | The Fool's Flood | `escape_the_hazard` · action | Raska says the river will rise tonight. Nobody believes him. It rises. |
| E2-C39 | Raska (C074) | Raska's Signs | `field_observation` · explore | The bees leave, the frogs go quiet. Learn the signs Raska reads. |
| E2-C40 | Edda (C075) | The Keeper's Hill | `raise_a_monument` · craft | The first mound for all the village dead, not only the great ones. |
| E2-C41 | Fyr (C076) | Fyr's Debt | `duel` · action | Kuna's clan wants Fyr back. Fight their champion on foot, at the ford. |
| E2-C42 | Kuna (C077) | Riders at the Ford | `first_contact` · stealth | Men on horses for the first time. Watch them before they see you. |
| E2-C43 | Kuna (C077) | Kuna's Offer | `alliance_oath` · talk | Kuna offers an alliance against Dorrik. The price is grazing on your fields. |
| E2-C44 | Lorr (C078) | Two Weddings | `festival` · explore | Lorr marries into both the steppe and the village. Keep both feasts peaceful. |
| E2-C45 | Mirrin (C079) | Mirrin's Husband | `lost_person` · talk | Mirrin's husband does not come back from the market. Garrow's men were there. |
| E2-C46 | Adu (C080) | The Long House | `raise_a_monument` · strategy | Adu builds the first house for the whole village to meet in. |
| E2-C47 | Adu (C080) | Room for Three | `shared_task` · action | Years later, Adu offers to add a room to the round house. Saelith smiles; nobody explains. |
| E2-C48 | Brann (C081) | Afraid of Fire | `win_a_skeptic` · action | The smith's apprentice is terrified of the kiln. Help him face it. |
| E2-C49 | Talo (C082) | Notches | `plan_the_stores` · strategy | Count the harvest with notched sticks; for the first time the store has a number. **Tally sticks.** |
| E2-C50 | Talo (C082) | The Missing Sacks | `who_did_it` · talk | The sticks say grain is missing. Who took it? |
| E2-C51 | Wynna (C083) | The Healer's Herbs | `hunger_run` · explore | Gather the fever herbs before the first frost kills them. |
| E2-C52 | Wynna (C083) | The Wrong Cure | `heal_the_sick` · talk | Wynna's new cure makes a child worse. She must admit it to the village. |
| E2-C53 | Ezer (C084) | Ezer's Blessing | `win_a_skeptic` · talk | Liraen and Yaro want to marry. Ask Ezer's blessing, ready for a fight. Twist: he agrees at once (an elf in his family is the bond he always wanted); it is Iorveth-Nal who refuses. |
| E2-C54 | Quill (C085) | Run, Quill | `keep_the_flame` · action | Carry the warning of a raid to three villages before nightfall. |
| E2-C55 | Quill (C085) | The Flooded Ford | `crossing` · action | The message must cross the river in flood. |
| E2-C56 | Senna (C086) | Houses on Water | `found_a_place` · explore | Help the lake-dwellers raise a stilt house. **Stilt houses** (planned). |
| E2-C57 | Senna (C086) | The Lake Feud | `settle_a_quarrel` · talk | Fish rights between the lake and the river village. |
| E2-C58 | Gam (C087) | Gam's Nets | `hunger_run` · craft | The fish run lasts three days. Weave nets and fill the drying racks with Gam. |
| E2-C59 | Iorveth-Nal (C088) | The Elder's Test | `duel` · action | At dawn, the elven elder tests the Immortal with blades. He does not hold back. |
| E2-C60 | Rook (C089) | The Robber's Map | `follow_the_tracks` · explore | Rook has robbed other graves. Follow his trail to all of them. |
| E2-C61 | Ama-Lia (C090) | The Song Contest | `festival` · talk | Singers of three villages compete at the festival. |
| E2-C62 | Ama-Lia (C090) | A Song for the Elf | `memorial` · craft | Ama-Lia wants to sing for the elf found in the river. The village does not want to hear it. |
| E2-C63 | Tunde (C091) | Dry Fields | `hunger_run` · explore | Drought. Find water for Tunde's family before the grain dies. |
| E2-C64 | Tunde (C091) | Tunde's March | `guide_a_migration` · explore | Guide Tunde's family to a new river through unknown land. |
| E2-C65 | Kael (C092) | Brothers in Arms | `duel` · action | Kael challenges the stranger; the fight turns into a friendship. |
| E2-C66 | Kael (C092) | Kael's Bride | `gift` · explore | Kael wants to win a girl from the lake. Help him find the right gift. |
| E2-C67 | Oya (C093) | Shared Fields | `shape_a_law` · strategy | Oya's village shares every field. Make it work through one hard year. **Shared fields.** |
| E2-C68 | Pirro (C094) | Pirro's Claim | `revolt` · talk | Pirro and the young men seize the best fields. |
| E2-C69 | Pirro (C094) | Mother and Son | `trial_or_judgement` · talk | Oya must judge her own son. She asks you to do it. |
| E2-C70 | Mosse (C095) | The Swarm | `keep_the_flame` · explore | Carry the queen in a pot to a new hive across the valley. **Beekeeping** (planned). |

Dagny (C097), Hesta (C096), Sorrel (C098) and Ilka (C099) lead major missions (E2-M35, M50, M48, M42) and also
appear in the village chronicle; Sibb, Haam, Nell, Ivi, Pema, Edda, Brann, Lorr, Gam and Rook have one mission each.

---

## 7. Village chronicle missions (42)

Authored missions about everyday village life, written once and placed by the Mission Director when the simulation
makes them possible, with real Lives of the village as leads. Fourteen kinds, three different versions each (each
version changes place, lead and twist, rules V7 and V10). They are story-mode content: written, voiced and filmed
like the others.

| Kind | Shape | The three versions |
|---|---|---|
| Fire in the fields | `escape_the_hazard` · action | dry summer field fire · the granary roof catches · a raider's torch at harvest |
| A wolf at the pen | `raid_defense` · action | wolves in the goat pen · a bear at Mosse's hives · a lynx that takes only kids |
| Bad water | `heal_the_sick` · craft | a dead animal in the well · the lake turns green · a fever after the flood |
| Who owns the goat? | `trial_or_judgement` · talk | a goat that wandered · a calf born on the neighbour's land · a pot broken at the market |
| A trader from far | `trade_deal` · talk | obsidian from the mountains · shells from the sea · salt from the south |
| Flour Day | `apprentice` · craft | the first grinding stone · bread in the new oven · a feast for the council |
| The lost child | `lost_person` · explore | in the high grain · on the frozen lake · in the elven forest |
| Storm on the harvest | `disaster_relief` · action | hail before the harvest · a flooded store · wind that flattens the round houses |
| A marriage between villages | `festival` · explore | a match that ends a feud · a bride who refuses · a groom from the steppe |
| The newcomers | `outsider_in` · talk | refugees from a burned village · a family from across the hills · a lone elf who stayed |
| A broken dam | `reroute_water` · craft | the first ditch to a field · a dam the beavers built · a channel two villages share |
| Thieves in the store | `who_did_it` · stealth | grain gone from the granary · copper gone from the smith · honey gone from the hives |
| The old one's wish | `pilgrimage` · explore | carry an elder to see the sea · to the old band camp · to the first temple |
| Games of the festival | `festival` · talk | the stone throw · the night race · the riddle fire |

---

## 8. Films

Fourteen films, 51 minutes in all (05-missions.md asks 12–16 films and about an hour per era). No signature film in
Era 2: the four signature films are the Meeting, the wedding, the loss and the resurrection. Every film can be paused
and skipped, and rewatched in the Theatre.

| Id | Film | Min | Where | Content |
|---|---|---|---|---|
| E2-F01 | The Shifting Sky | 4 | era start | The herds do not come back; the grain does. The band looks at the stranger. |
| E2-F02 | **The First Village** | 5 | after M02 | Walls rise, smoke from ten roofs; Saelith watches from the trees. |
| E2-F03 | The Sea | 3 | after M12 | Saelith at the edge of the water; a word that means "enough". |
| E2-F04 | Counting the Stars | 3 | before M15 | Valla on a roof marking the day the year turns. |
| E2-F05 | The Fields Eat the Forest | 3 | before M19 | Smoke over the grove; Saelith among the stumps. |
| E2-F06 | Fire on the Hill | 3 | after M23 | Survivors of the burned hill village walk to the gate. |
| E2-F07 | **Promised** | 6 | after M30 | Her answer and the night after; her people's silence at the edge of the trees. |
| E2-F08 | Kael | 3 | after M33 | Kael dies in the Immortal's arms. |
| E2-F09 | The First Joining | 4 | after M35 | Liraen and Yaro marry under the border oaks; Saelith asks, without words, when. |
| E2-F10 | **The First Temple** | 5 | after M36 | The shrine on the hill, a clay figure with the Immortal's face. |
| E2-F11 | Hadra | 3 | after M45 | Hadra's pyre; the whole valley walks past. |
| E2-F12 | Lights over the Steppe | 2 | after M46 | Three slow lights in a row, seen by a sleepless herd boy. |
| E2-F13 | The Elves Go West | 4 | before M49 | Iorveth-Nal's elves leave; Saelith's grove and Liraen stay. |
| E2-F14 | Clay Remembers | 3 | era end | Clay tablets drying; too many mouths; the next age is close. |

Inside missions there are also about 100 short scenes (tier B, 30 s–3 min) and automatic stings (tier C), as in
05-missions.md §7.

---

## 9. Key characters of Era 2

| Character | Who they are in this era | Main missions |
|---|---|---|
| **Saelith** (C001) | The elf. From trusted stranger to the Immortal's betrothed; caught between her people and the village. | the courtship chain; M43, M44 |
| **Liraen** ★ (C051) | Her cousin; tends the grove; wants a border, not a war. Marries Yaro, Ezer's son: the second human–elf couple. Stays when Iorveth-Nal's elves leave. | M08, M18, M31; C01; F09 |
| **Iorveth-Nal** ★ (C088) | Elven elder; wants the elves gone from humans forever. The era's moral opponent, not a villain. | M19, M32, M43, M49; C59 |
| **Mirrin** (C079) | Saelith's first human friend; her songs and her wedding open the village to the elf. | M03, M29; C45 |
| **Hadra** (C052) | First chief; her granary never empties. Dies before the era ends. | M02, M05, M13; F11 |
| **Toren** (C053) | First farmer. | M04; C03, C04 |
| **Omo** (C057) | War chief; the first raid. Wants to rule all the villages. | M16, M45; C11, C12 |
| **Shen-Ka** (C058) | Widow who invents the peace offering. | M17; C13, C14 |
| **Dorrik** (C060) | Raider chief from the hills; hungry, not evil. | M22; C17, C18 |
| **Ezer** (C084) | Chief who wants Saelith as a hostage, and gets an elven daughter-in-law instead. | M25, M31; C53; F09 |
| **Yaro** (not in the roster yet) | Ezer's son. Protects Liraen and marries her. The name is a proposal and can change. | M31; C53; F09 |
| **Kael** (C092) | The Immortal's brother-in-arms; dies in the first war. | M33; C65, C66 |
| **Haam** (C071) and **Nell** (C072) | The priest who makes the Immortal a god and sells the god's grain; the servant who tells. | M36, M40; C34, C35 |
| **Hesta** (C096) | The first marks on clay. | M50 |
| **Ilka** (C099) and **the Grey Visitor** ★ (C100) | The circle in the grass and the cattle taken at night. | M42, M46; F12 |

---

## 10. How the 55 hours add up

| Part | Count | Time |
|---|---|---|
| Story missions (S) | 30 | ~11 h |
| Era turning points (T) | 20 | ~8 h |
| Character missions | 70 | ~22 h |
| Village chronicle missions | 42 | ~13 h |
| Films | 14 | ~0.9 h |
| **Total** | **162 missions + 14 films** | **~55 h** |

Interludes between missions (1–3 minutes each) and free roam are not counted, as in 05-missions.md §1. If the
missions thread changes Era 2's budget for the 500+ hours of story mode, §6 and §7 grow or shrink first; the major
missions in §5 stay.

---

## 11. What other documents need to change (not done here)

- **era-2-tribes-and-villages.md** (PR #7): the "~110 h" length becomes 55 h; the Meeting trigger moves to about
  2 h 30 + winter (3 h 30 at the latest); the "Start at…" table takes the new hours of §2; §15's question on the
  elves in the wars is answered by §4.3.
- **culture.cpp**: the 8 planned ideas of §3.2 need recipes and tests.
- **04-characters.md**: Yaro, Ezer's son, has no roster entry. The 50 Era 2 slots are full, so he is cast onto a real
  Life like the others, or gets an entry if the roster grows.
- **data/missions/**: the character and village missions need their own JSON lists once the Era 2 budget is final.

## 12. Open questions

None at the moment. Riccardo answered the two questions of version 0.1 on 2026-12-15: Liraen marries Ezer's son
(§4.4), and the Grey Visitor stays a mystery until Era 5 (§4.6).
