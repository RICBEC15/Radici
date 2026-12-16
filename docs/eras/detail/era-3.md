# Radici — Era 3 in detail: Kingdoms & Empires

Version 0.1 · 2026-12-08 · Owner: Riccardo (RICBEC15)

> **What this is.** The detailed text of Era 3: how it opens and ends, its timeline, every discovery, every main
> story mission and turning point, the arcs of its 50 named characters, and its films. Riccardo asked for it on
> 2026-12-08 ("detail every era, discovery and major mission"). Each era has its own file in `docs/eras/detail/`.
>
> **Story mode is the whole era (Riccardo, 2026-12-08).** The 500+ hours are hours of *story mode*, not ~90 hours
> of story plus free play. So all ~75 hours of Era 3 are authored story missions and films: the main story of the
> Immortal and Saelith, the turning points of the kingdom, and the arcs of the era's named characters. Systemic
> missions made by the Mission Director (`05-missions.md` §6) still exist, but only as optional extra play on top
> of the 75 hours. If `05-missions.md` §3 changes Era 3's hours, the character arcs (§8) grow or shrink; the
> main path (§7) stays.

Related: design document §3 (the elf, the wedding, intimacy) and §7 (eras); `docs/05-missions.md` (PR #11: missions of
at most 30 minutes, variety rules, films); Era 2 spec (PR #7: the engagement, which is where Era 3 starts); roster
`docs/04-characters.md` C101–C150; invasion chronicle and Era 5 spec (PR #12, PR #8) for the threads this era
plants. Mission data: `data/missions/era3-story-main.json`.

> **Only the Immortal is immortal (Riccardo, 2026-12-16).** Every other living being lives at most 500 years;
> Saelith is the one exception (design doc §2, "Lifespans", PR #21). Elves' bodies show no age and then fade in a
> season, and an elf's name, kin-place and songs pass to an heir. So Vaelor, Myrrwen, Elaris and Liraen in this era are
> members of lines of heirs: when the same name returns in a later era, more than 500 years on, it is an heir, not
> the same elf (`docs/story/lifespans.md`).

---

## 0. At a glance

| | |
|---|---|
| **Era** | 3 · Kingdoms & Empires |
| **Story-mode length** | ~75 hours: ~216 missions (each ≤ 30 minutes, design budget ≤ 25) and 14 films (~61 minutes) |
| **In-game time** | about 1,400 years in a typical run, counted in **Kingdom Years (KY)** from the founding of the first city. The simulation decides the real length; between missions years pass in compressed time. |
| **Themes** | Writing, law, religion, trade, great cities, empire, plague |
| **Heart of the era** | **The wedding** of the Immortal and Saelith, and their **home**, which persists for centuries, until the loss in Era 5 |
| **Signature moments** | The wedding (signature film, 12 min); the first written myth of the Immortal |
| **Transition crisis** | Imperial overreach, the first great plague and the sack of the capital |
| **New verbs** | write on clay, judge in court, ride, drive a chariot, besiege, lead a caravan, raise a temple, quarantine, cast bronze, mint coin, sail a galley, plead |
| **Named characters** | C101–C150, plus Saelith (C001), Myrrwen (C004), Liraen (C051) |
| **Interface** | The map is an illuminated manuscript; mission offers arrive as a scroll (design doc §10) |

---

## 1. What the era is about

Era 2 ends with a few villages, marks on clay, a chief or a council, a sacred place, and the Immortal engaged to
Saelith. Era 3 turns those villages into a **city**, the city into a **kingdom** and the kingdom into an
**empire**, and then lets the empire break under its own weight.

It is the era where the species starts to **write things down**. That changes everything the Immortal does:
for the first time what they do is recorded, copied, argued over and turned into scripture, law and heresy. The
kingdom crowns its first king "in the sight of the Undying"; a temple grows around the Immortal whether they want
it or not; a later empress outlaws that temple and hunts the Immortal and "the elf-witch".

Personally, it is the era of **married life**. The Immortal and Saelith marry early in the era, build a house in
the first city, and live in it for centuries while kings come and go around them. The emotional curve is:

1. **Hope** (Chapters 1–2): a new city, a house with a door, the wedding.
2. **Fullness** (Chapters 3–4): years of life together, journeys, the sea, a garden on the roof, the question of
   a child, and the first shadows (an oracle sees fire falling from the sky that takes the elf; a silent ship
   crosses the sky).
3. **Persecution** (Chapter 5): the ban, the trial of Saelith, the flight across the river, the elves'
   withdrawal.
4. **Loss and rebuilding** (Chapters 6–7): famine, plague, the sack of the capital, the library burning, and the
   two of them rebuilding their house in the ruins. The era ends quietly, on the roof garden, with a promise.

The fixed beats of the whole game are respected: Saelith and the Immortal marry in Era 3; the son is born in mid
Era 4 (Era 3 only asks the question); the loss happens at the start of Era 5 (Era 3 only foreshadows it).

---

## 2. Timeline

Hours are story-mode play hours inside the era (main path and character arcs together). KY are typical; the
simulation moves them.

| Chapter | Play hours | KY (typical) | What happens in the world | What happens to the two of them |
|---|---|---|---|---|
| **1 · The First City** | 0–9 | 0–60 | The Era 2 villages join into one walled city on the river; writing; the first census; the first king is crowned; the temple of the Undying rises. | They choose where their house will stand. Saelith learns to write. They ride together. They find the Era 1 cave paintings of the Immortal. |
| **2 · Kin and Crown** | 9–20 | 60–75 | The first elven ambassador; the first wall; the salt road; alliance with the coast. | The court allows a rite for a human and an elf. Vaelor is invited and refuses; Myrrwen comes. **The wedding.** |
| **3 · Life Together** | 20–33 | 75–400 | The aqueduct; contact with a far empire; chariots and the first battle of wheels; iron; the first chronicle. | Life in the house. The bilingual tablet, the roof garden, an elven hunt, the quarrel over the forests, the Immortal's long sleep and the reunion. |
| **4 · Roads of the Empire** | 33–50 | 400–900 | Royal roads, coins, siege of the coast, the great library, the merchant republic, the heir's succession, overreach. | The Silent Ship, the prince they teach, the poisoned cup, the oracle's prophecy, the comet night, Myrrwen's verse, the question of a child, the metal that sings. |
| **5 · The Ban** | 50–58 | 900–1,000 | Empress Thaddea outlaws worship of the Immortal; inquisition; the quarry revolt. | Hiding, the trial of Saelith, the heretic's knife, the flight across the river, the last elven feast, the elves' withdrawal. |
| **6 · Plague and Fall** | 58–70 | 1,000–1,100 | Famine, the first great plague, the barbarian queen, the sack of the capital, the library burns, refugees. | Saelith blamed for the plague; the mob at the door; she runs to draw danger away; the escape through the drains; the house in ruins, rebuilt. |
| **7 · Ashes and Questions** | 70–75 | 1,100–1,400 | Copying what survived; the first lens; the first philosophy; a new order of kings, councils and charters. | Midwinter in the rebuilt house; two tablets, one sealed. |

The order inside a chapter is one typical path. In a real run the Mission Director orders the missions by what
the simulation does (a battle may come before the aqueduct, the plague may come early), but the **chapters keep
their order** because the story needs them to: the wedding always comes before the ban, the ban before the sack.

---

## 3. How the era starts and ends

### 3.1 Start
Era 3 starts when Era 2's conditions are met (Era 2 spec §10: a village of 120+ people, marks on clay, a chief or
a council, and a sacred place, each held by at least ten people) **and** the engagement has happened. If the
conditions are met before the engagement, Era 2 continues until it happens, or until Saelith has left and the
estranged branch applies (§12.1).

Film E3-F01 *Many Fires, One Wall* plays the Era 2 transition crisis (population boom against famine) as the
reason the villages join: shared granaries, one wall, one market.

### 3.2 New conditions in the simulation

| Condition | When |
|---|---|
| City | a settlement of 2,000+ people inside one wall |
| Kingdom | three or more settlements obey one ruler |
| Literate | at least 20 people can read and write a script |
| Market | a city with a weekly market and traders from outside |
| Road | a built road links two cities |
| Empire | a kingdom holds three or more provinces with governors |
| Plague | an epidemic in a city linked by trade |
| Siege | a city is surrounded by an army |
| Banned | a belief is outlawed by the ruler |

### 3.3 End: the transition to Era 4
`era3Progress()` measures how close the Immortal's civilization is to Era 4:
- a script with **few signs** (an alphabet or a short syllabary) known by 500+ people;
- a **library or archive** that survived the crisis;
- a **question** idea (philosophy, Qiran C139) held by at least ten people;
- the **lens** or the **water clock** known somewhere;
- **sea trade** between at least two ports;
- and the **transition crisis** has been lived: overreach, plague and the fall of a capital (in any order).

When they are met, the last main story mission (E3-S43 *A Promise Written Twice*) is offered and film E3-F11
*The Age of Questions* opens Era 4. A civilization can also **fall back** after the sack (design doc §7: collapse
is possible). Then Chapter 7 is played among ruins and dark-age villages, and the conditions above take longer.

---

## 4. Discoveries

Discoveries are recipes, not a tech tree (design doc §5.5): materials, needs, minds, prior ideas and chance. Each
idea below must spread or it dies (the library fire can make ideas vanish). Each idea has 2–4 **routes** and
regional variants, so these ~75 ideas are about **225 recipes**, an eighth of the game's ~1,800. A typical run sees
60–70% of them. "Face" is the named character who is cast onto the Life that makes the discovery, and the mission
where it is played.

### 4.1 Writing and knowledge

| Idea | Route(s) | Needs / prerequisites | Effect in the simulation | Face · mission |
|---|---|---|---|---|
| **Signs for sounds** (first script) | tally sticks + marks on clay in a city with a market | Era 2 marks on clay | records last; laws, debts and myths stop mutating as fast | Nabu-Ren (C103) · E3-T01 |
| Scribal school | a city with 5+ scribes | script | Literate grows 5× faster; scribes become a class | Nabu-Ren · *Scribes' School* |
| Ledgers and debt tablets | a market with credit | script, tally | yield +10%; debt becomes possible, and debt slavery | Gilen (C120) |
| **Census** | a king wants grain | script, kingdom | taxes; revolt risk +; famine seen early | E3-T03 |
| Chronicle (history) | a court with scribes | script | the Chronicle gets dated entries; the myth of the Immortal is fixed in writing | Ishmar (C126) · E3-S18 |
| Translation (bilingual tablet) | Saelith and a scribe work together | script, shared language | elven writing readable in later eras; elf–human trust + | E3-S14 |
| **Library** | a rich city with many tablets | chronicle, scribal school | ideas held in the library cannot be lost while it stands | Rhoswen (C142) · E3-T15 |
| Few-sign script (alphabet) | traders who need a quick script | script, sea trade | Literate ×3; Era 4 condition | Tirzah's (C137) port |
| Calendar | priests count moons and floods | script, astronomy | farming yield +5%; festivals fixed | Orel (C117) |
| Star tables (astronomy) | night watchers on a temple roof | calendar | sailing by stars later; the moving star is recorded | Orel · *Star Tables* |
| Geometry and the first proof | field surveys after floods | script, census | building and land law better; Era 4 seed | Zeta (C133) |
| Water clock | a temple that needs hours | pottery, calendar | the day gets hours; courts and temples keep time | Aurek (C147) |
| **Lens** | a glassmaker's accident | glass | reading aid; fire lighting; Era 4 seed (optics) | Brisa (C123) · E3-T28 |
| Anatomy | bodies of the executed, dissected in secret | medicine, script | healing +; taboo risk (temple) | Iru (C130) |
| **Philosophy** (the question) | a free city with a market square | few-sign script or library | belief in gods can weaken; Era 4 condition | Qiran (C139) · E3-T29 |

### 4.2 Law and government

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| **Kingship** | a crowded city with a war chief | Era 2 chiefdom | one ruler for many villages; Kingdom possible | Thessaly-Anor (C101) · E3-T02 |
| Council of elders (city) | a city that kept the council | Era 2 council | slower decisions, less revolt | — |
| **Written law** | a king and a scribe after a famous quarrel | script, kingship or council | tension −; justice the same for all (or not) | Kalev (C104) · E3-T03 |
| Courts and judges | written law + a temple or palace | written law | the "judge in court" verb; disputes go to court, not to raids | *The First Case* |
| Taxes in grain | census | census, granary | the state can feed armies and builders | E3-T03 |
| **Coinage** | weighed silver in a market | copper/silver, market | trade +30%; inflation possible | Kett (C146) · E3-T12 |
| Provinces and governors | a kingdom too big to rule from one city | kingship, road | Empire possible; revolt in far provinces | Teodric (C109) |
| Royal road and relay riders | an empire with provinces | road, horse riding | orders travel 5× faster; Presence reaches further | E3-T13 |
| Merchant republic (charter) | a port that refuses the king | written law, coinage | a state without a king; trade + | Tirzah (C137) · E3-T16 |
| Slavery (norm) | captives of war + quarries | kingship, debt | building +; revolt risk; guilt memes | Ashk (C113) |
| Freedom (norm) | a slave revolt that wins | slavery | slavery can die out in one culture | Ashk · E3-T21 |
| Hereditary succession | a king with sons | kingship | stable or tyrant heirs | Caelum (C111) · E3-T18 |
| Diplomacy (envoys and treaties) | two kingdoms in contact | script | peace talks with signed tablets | Ishara (C102) · E3-T07 |

### 4.3 Religion

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| **Temple religion of the Undying** | the Immortal has been seen for generations | Era 2 sacred place | Influence + (belief); Resistance to Reveal −; priests gain power | Seraphine (C105) · E3-T04 |
| Priesthood | a temple with income | temple religion | a class that keeps writing (and may keep it secret) | Seraphine |
| Scripture | the chronicle copied in a temple | chronicle | the myth of the Immortal mutates slowly; schisms on what it says | E3-S18 |
| Heresy: "the Undying must die" | a famine blamed on the gods | scripture | assassins; Dariun's cells | Dariun (C106) · E3-S32 |
| Oracle | a cave, a seer, a temple's need | temple religion | prophecies the simulation tracks (some are authored) | Hesper (C148) · E3-S24 |
| Pilgrimage | a famous temple or oracle | road | trade +, ideas travel with pilgrims | — |
| **The ban** | a ruler threatened by the temple | empire, temple religion | worship of the Immortal outlawed; Influence −; Reveal dangerous | Thaddea (C121) · E3-T20 |
| Inquisition | the ban + a fear of the elves | the ban | "elf-witch" hunts; Saelith's safety at risk | Cassien (C131) |

### 4.4 Economy, trade and the sea

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| **Caravans** | salt or tin far away | horse or donkey, market | trade between cities; plague travels too | Ostra (C107) · E3-T06 |
| Market (weekly) | a city with surplus | Era 2 tally sticks | Market condition; prices | — |
| Weights and measures | disputes in the market | script | fewer quarrels; coinage possible | — |
| Long-distance trade (silk) | contact with a far empire | caravans | luxury; new ideas; new diseases | Kesra (C127) · E3-T09 |
| Grain speculation | a famine in a market city | coinage, ledgers | rich traders, hungry poor, revolt risk | Gilen (C120) · E3-T22 |
| Sailing galleys | a port, timber, oars and a sail | Era 2 boats | sea trade; the "sail a galley" verb | Ishara (C102) · *Storm Fleet* |
| Harbour and lighthouse | a port with wrecks | sailing, fired brick | sea trade +; night sailing | Pharos (C134) |
| Silk weaving | silk brought by caravans | weaving | luxury trade at home | Kesra |
| Dyes and glass | sand, ash and a hot kiln | pottery, bronze kiln | trade goods; leads to the lens | Brisa (C123) |

### 4.5 Building and cities

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| Fired brick | a city that floods | pottery | houses last centuries (the first house, E3-S01) | — |
| **City wall** | raids on a city | fired brick or stone | safety +; sieges become possible | Hamil (C108) · E3-T05 |
| Monumental temple | temple religion + labour | fired brick | belonging +; Influence + | E3-T04 |
| The arch | brick builders who need wide spans | fired brick | bridges, aqueducts, gates | Marek (C118) |
| **Aqueduct** | a city larger than its river | the arch | capacity +40%; illness −15% | Marek · E3-T08 |
| Drains and sewers | a crowded city with fevers | the arch | illness −20%; escape route in the sack | E3-S39 |
| Paved roads | an empire | provinces | the Road condition | E3-T13 |
| Hanging gardens | a rich court + an aqueduct | aqueduct | wonder (Influence +) | Ottoline (C129) |
| Palace | a king with taxes | kingship, monumental building | court life; intrigue | — |

### 4.6 Materials and craft

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| **Bronze** | copper + tin in one fire | Era 2 copper | fighters +30%; tools +; tin becomes worth wars | E3-S08 |
| **Iron** | bog ore + charcoal + a hotter furnace | bronze, bellows | iron for everyone: armies grow, farming +15% | E3-T11 |
| Bellows | a smith who needs more heat | bronze | iron possible | — |
| Potter's wheel | a busy potters' street | pottery | jars ×2; storage + | — |
| The wheel (cart) | heavy loads + roads | potter's wheel | carts; chariots possible | — |
| Plough | oxen + fields | herding, bronze | farming yield +25% | — |
| Irrigation canals | a dry year near a river | written law (water rights) | yield +20%; water wars | — |
| Wine and olive oil | orchards + pottery | Era 2 brewing | trade goods; festivals | Benno (C115) |
| Wedding tokens (rings) | a culture with bronze and a marriage rite | bronze | cultural: rings carry vows | E3-S08 |

### 4.7 War

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| Horse riding | tame horses + a brave rider | Era 2 horse taming | the "ride" verb; scouts and messengers | E3-S03 |
| **Chariot** | the wheel + horses + bronze | the wheel | attack +40% on open ground; useless in hills | Teodric (C109) · E3-T10 |
| Cavalry | riding + iron | horse riding, iron | ends the chariot; steppe peoples strong | Varra (C125) |
| Bronze armour and shields | bronze | bronze | defence +25% | — |
| Professional army | taxes + a king | taxes in grain | standing armies; overreach risk | Teodric |
| **Siege craft** | a walled city to take | city wall, the wheel | ramps, rams, towers; the "besiege" verb | E3-T14 |
| New sword style | a veteran's lifetime | iron | the Immortal's combat moves + | Halvard (C138) |
| Signal fires | a long frontier | road | warnings travel fast | — |

### 4.8 Medicine

| Idea | Route(s) | Needs / prerequisites | Effect | Face · mission |
|---|---|---|---|---|
| Herbal medicine (written) | healers who can write | script, Era 2 boiled water | illness −10% | — |
| **Quarantine** | a plague in a city | city wall, written law | plague spread −60%; economy −; the "quarantine" verb | Sefa (C119) · E3-T23 |
| Plague doctors | a plague | quarantine | death rate −; fear − | Sefa |
| Antidotes | a court with poisoners | herbal medicine | assassination by poison less sure | Morra (C112) |

### 4.9 Ideas that close others
- **Sacred script**: if the priesthood keeps writing in the temple, the few-sign script arrives later (Era 4
  condition slower), but scripture is copied more faithfully.
- **Iron taboo**: a temple that sanctifies bronze can forbid iron for generations; the steppe peoples get it
  first.
- **The ban** (Thaddea) kills the temple religion of the Undying in the empire; it survives in hiding and in the
  far provinces. Some runs never lift it, and the Immortal enters Era 4 as a forbidden legend.
- **Chariot culture** can resist cavalry for centuries, which leaves the empire open to the barbarian queen.
- **Library or no library**: if the library is never built, or burns with nothing saved, every idea held only in
  writing there can be lost, and Era 4 has to rediscover them (archaeology loop, design doc §4.5).

---

## 5. New ways to play in Era 3

- **Verbs** (rule V9: at least 8 new per era; at least a third of the era's missions use one): write on clay,
  read a tablet, plead and judge in court, ride, drive a chariot, besiege, lead a caravan, raise a temple, cast
  bronze, mint coin, sail a galley, quarantine.
- **Combat**: bronze then iron weapons and shields; riding and fighting from horseback; chariots; formations
  (the shield line); city walls and sieges with ramps and rams; battles with thousands of visible soldiers.
  Saelith fights beside the Immortal with bow and elven blade (design doc §3.3, §5.6); in Era 3 she can also
  shoot from horseback. Halvard (C138) teaches a new sword style.
- **Strategic view**: the map grows to empire scale. Rival powers (the coast of Ishara, the far empire of
  Ambrel, the steppe of Varra, the mountain tribes of Urgal) run as AI civilizations at the T3 level
  (architecture; roadmap Phase 6). Strategy missions use compressed time (years per minute).
- **Written memory**: whatever the Immortal does near a scribe can be written down. The Chronicle gains dated
  entries, and later eras can find Era 3 tablets in ruins.
- **Reputation**: in Era 3 the Immortal's reputation per culture (design doc §2) moves fast: god in the temple,
  legend in the countryside, demon to Dariun's heretics, outlaw under Thaddea.
- **The home** (§11).

---

## 6. How the 75 hours of story mode add up

| Part | Missions | Films | Hours | What it is |
|---|---|---|---|---|
| **Main story** (E3-S) | 43 | 11 (in the main path) | ~15 | The Immortal and Saelith: the house, the wedding, married life, the prophecy, the ban, the plague, the rebuilding |
| **Turning points** (E3-T) | 30 | — | ~11 | The kingdom's history: discoveries, wonders, battles, crises, the transition |
| **Character arcs** (C101–C150) | 143 | 3 (~10 min) | ~49 | The 50 named characters of the era, 2–3 missions each (§8) |
| **Total story mode** | **~216** | **14 (~61 min)** | **~75** | |

Main path: 73 missions, average 21.3 minutes, longest 24; the 11 films of the main path last 51 minutes; the
Era 3 data passes the mission checker of PR #11 (rules L1, L2, V1–V7). Character missions use the same budget
(15–25 minutes, average ~20.5).

A player who only follows the main path plays about 26 hours of Era 3. The character arcs are also story (each
has a beginning, an end and named people), and most of them touch the main story: Benno cooks the wedding feast,
Dalmar defends the house, Solenne is the girl Saelith goes back for in the sack.

Systemic missions (the Mission Director's templates) are extra: they appear when the player lets the simulation
run between story missions, and they are not counted in the 75 hours.

---

## 7. The main path: story missions, turning points and films

Story missions are in **bold** (the main story, `spine: true` in the data). The others are the era's turning
points. Min is the design budget (travel + play + talk + scenes); the 30-minute rule and its 5-minute margin are
in `05-missions.md` §2. The source of truth is `data/missions/era3-story-main.json`.

#### Chapter 1 · The First City

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-F01 | Film: **Many Fires, One Wall** | — | 4 | The villages of Era 2 crowd onto the river terrace after the famine years. Granaries are shared, a mud-brick wall goes up, and for the first time thousands sleep inside one boundary. Saelith watches from the roof of the round house, wearing the engagement gift. |
| E3-T01 | Signs That Speak | `experiment` · craft · Nabu-Ren (C103) | 21 | With Nabu-Ren, turn the clay tally marks of Era 2 into signs for sounds. Win when someone who was not there reads a message back aloud. Twist: the first sentence ever read back is a debt, not a prayer. |
| E3-S01 | **A House With a Door** | `found_a_place` · explore · Saelith (C001) | 21 | Walk the new city with Saelith and choose where your home will stand. The house you found here persists, and changes, for centuries: Aren will be born in it in Era 4. Twist: the spot she picks hides an old elven marker stone. |
| E3-T02 | Crowned in the Sight of the Undying | `succession` · talk · Thessaly-Anor (C101) | 21 | The clans want a king and want the Immortal to crown him. Reveal yourself, stand aside, or push for a council: the choice shapes how the kingdom remembers you for centuries. |
| E3-S02 | **Her Name in Clay** | `apprentice` · talk · Saelith (C001) | 18 | Saelith wants to learn the new signs. Teach her to write her name on a tablet, while she teaches you how elves count. Twist: she writes it twice, once in elven signs nobody else can read. |
| E3-T03 | The First Census | `plan_the_stores` · strategy · Nabu-Ren (C103) | 20 | Strategic, compressed time: the new scribes count every household and every jar. Decide who pays grain to the king and who is spared. Twist: the count shows the city has more mouths than the harvest can feed. |
| E3-S03 | **Ride With Me** | `journey_together` · explore · Saelith (C001) | 21 | The horses tamed in Era 2 are ridden now. Ride out with Saelith to the hills above the river and back before the gates close. Twist: after an hour she rides better than you. |
| E3-F02 | Film: **The Crown** | — | 3 | Thessaly-Anor is crowned on the river steps. The crowd looks past the king, at the one who does not grow old. |
| E3-T04 | The Temple of the Undying | `raise_a_monument` · strategy · Seraphine of the Wells (C105) | 21 | Seraphine of the Wells organizes the first religion of the Immortal. Guide, restrain or fund the temple as it rises; what it teaches will outlive her. Twist: Seraphine builds it whether you consent or not. |
| E3-S04 | **Where We Began** | `fossil_echo` · explore · Saelith (C001) | 21 | A shepherd finds a cave painted in Era 1. Take Saelith there: it shows the band's stranger, the one who does not grow old, drawn thousands of years ago. Twist: the painted figure beside yours has pointed ears. |

#### Chapter 2 · Kin and Crown (the wedding)

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-S05 | **The Elf at Court** | `peace_talks` · talk · Elaris (C114) | 21 | Elaris, Saelith's old rival, arrives as the first elven ambassador. Broker the first treaty between the grove and the king: hunting rights, the forest line, safe passage. Twist: Elaris came to take Saelith home. |
| E3-F03 | Film: **Elaris** | — | 3 | Two elves face each other across a human throne room. One wears city clothes. Nobody in the room understands what they say to each other. |
| E3-T05 | The Wall of Hamil | `raise_defenses` · craft · Hamil (C108) | 21 | Mountain raiders test the city. Help Hamil lay out the first great wall, choose stone or brick, and finish the gate before the first snow. |
| E3-S06 | **A Rite for Two Peoples** | `trial_or_judgement` · talk · Seraphine of the Wells (C105) | 20 | Can a human rite marry an elf? Liraen and Yaro married under the oaks in Era 2, but the new temple does not recognise a village rite. Plead your case before Seraphine and the judges; the rite they allow becomes the shape of your wedding. Twist: the law has no word for elf; you must write one. |
| E3-T07 | The Queen of the Coast | `alliance_oath` · talk · Queen Ishara (C102) | 22 | Queen Ishara of the coast offers alliance or war. Travel to her palace with the king's seal and decide what the river kingdom will promise. |
| E3-S07 | **Her Brother's Silence** | `pilgrimage` · explore · Vaelor (C145) | 24 | Walk with Saelith to the grove to invite Vaelor. He will not answer her. Find him in the forest before nightfall. Twist: Vaelor has watched the city for years from the trees. |
| E3-S08 | **Tokens of Bronze** | `gift` · craft · — | 20 | Bronze is new and precious. Cast two wedding tokens yourself in the smith's shop: copper, tin, fire and a clay mould. Twist: the mould cracks; the flaw becomes the design she loves. |
| E3-T06 | The Salt Road | `escort` · action · Ostra (C107) | 22 | Ostra's first caravan leaves for the salt flats. Lead the donkeys through the pass and decide what to do when the road is blocked. Twist: the bandits are starving villagers from the old lands. |
| E3-S09 | **Thread and Silver** | `her_request` · explore · Ruth-Anya (C116) | 17 | With Ruth-Anya, her bridesmaid from the city, choose the wedding clothes: the editor opens for both characters. Saelith asks for one elven detail no tailor has seen. |
| E3-S10 | **The Grandmother Comes** | `outsider_in` · stealth · Myrrwen (C004) | 19 | Myrrwen leaves the grove for the first time in centuries. Bring her through the gate and the market to your house without the city frightening her, or her frightening the city. Twist: the city children follow her singing. |
| E3-S11 | **The Eve** | `duel` · action · Vaelor (C145) | 19 | The night before the wedding Vaelor comes over the roofs and challenges you. Fight, talk, or refuse to fight: he nearly stops the wedding. Twist: Vaelor does not want to win; he wants to see if you would let her go. |
| E3-S12 | **The Vows** | `festival` · talk · Saelith (C001) | 24 | The wedding day, staged by the player: the place, the rite the court allowed, the guests you have met, the words of the vows. Saelith answers in both languages. Twist: an uninvited guest stands at the back: Hesper, the oracle. |
| E3-F04 | Film: **The Wedding** (signature film) | — | 12 | The signature film of Era 3: the procession, the rite of the city's culture woven with Myrrwen's song, the vows the player chose, Benno's feast, the dance, Vaelor leaving before the end. It ends at the door of the house. |
| E3-S13 | **The First Morning** | `family_day` · explore · Saelith (C001) | 19 | Morning after the wedding (the wedding night itself is an Intimacy Moment, design doc 3.7). Walk the market together as a married couple for the first time; people greet you differently. |

#### Chapter 3 · Life Together

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-T08 | The Aqueduct | `reroute_water` · craft · Marek (C118) | 24 | The city has outgrown the river's clean water. Help Marek survey the hills and raise the first arches of an aqueduct. Twist: the spring belongs to a village that will die without it. |
| E3-S14 | **Words Between Us** | `decode` · craft · Nabu-Ren (C103) | 21 | With Saelith and Nabu-Ren, write the first tablet in both human and elven signs. It becomes the key that lets later eras read elven writing. Twist: Nabu-Ren copies the tablet in secret for the temple. |
| E3-T09 | Silk From the Edge of the World | `first_contact` · talk · Kesra (C127) | 22 | A caravan arrives from a distant branch of humanity with a cloth no one has seen. Make the first contact with Kesra: gestures, gifts, a price. Twist: Kesra's people also tell of a man who does not age. |
| E3-F05 | Film: **The Far Empire** | — | 3 | Kesra's caravan comes home across mountains and deserts to a city of a million people, and the emperor Ambrel hears about the river kingdom for the first time. |
| E3-S16 | **Hunting With the Kin** | `hunt` · stealth · Liraen (C051) | 22 | Saelith and her cousin Liraen, long a widow since Yaro grew old and died, take you on an elven hunt: no dogs, no noise, one arrow. Keep up without shaming her in front of her people. |
| E3-S15 | **The Garden on the Roof** | `her_request` · explore · Ottoline (C129) | 21 | Saelith misses the forest. With Ottoline, gardener of the palace terraces, find soil, seeds and water for a garden on your own roof. Twist: the seeds she wants come from her grove, which is being cut. |
| E3-T10 | Chariots at the Ford | `battle_from_the_front` · action · Teodric (C109) | 23 | General Teodric meets the hill kingdom at the ford. Drive a chariot in the first battle of wheels, at the front with Saelith's bow beside you, or hold the reserve. |
| E3-S17 | **Waking to Her** | `lost_person` · explore · Saelith (C001) | 22 | You fell at the ford and slept for seven years. You wake in a city you no longer know. Find Saelith, who never stopped looking for you. Twist: she kept the house exactly as it was. *Offered when: the Immortal falls in a battle.* |
| E3-S18 | **Written in Clay** | `retell_the_myth` · talk · Ishmar (C126) | 20 | Ishmar writes the first chronicle of the kingdom, and the first written myth of the Immortal. What you tell him, hide or deny becomes scripture. Twist: he writes Saelith into the myth as a goddess, and she hates it. |
| E3-F06 | Film: **The First Written Myth** | — | 5 | Ishmar's words in his own voice over images: the stranger at the fire, the fire carried, the woman of the forest, the crown. The tablets are copied, carried away, and changed in every copy. |
| E3-T11 | Black Metal | `experiment` · craft · — | 21 | Red bog ore, charcoal and a hotter furnace than anyone has built. Find with a smith how to make iron, a metal common enough to arm everyone. Twist: the iron is weaker than bronze until it is folded and quenched. |
| E3-S19 | **The Price of Walls** | `quarrel_and_repair` · talk · Saelith (C001) | 19 | Teodric's armies cut her people's forests for chariots and ships. Saelith says so before the whole court. That night, at home, the quarrel and the repair. |

#### Chapter 4 · Roads of the Empire

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-T13 | The Royal Road | `scout_unknown_land` · explore · Teodric (C109) | 23 | The kingdom has become an empire. Ride ahead of the road builders to find the line of the first royal road with way-stations a day apart. Twist: the road's best line runs through the elven forest. |
| E3-T12 | The Mint | `trade_deal` · talk · Kett (C146) | 20 | Weighed silver becomes coin. Bargain with the merchants and the king over who strikes it and whose sign it bears. Twist: the coins carry your face. |
| E3-S20 | **Storm on the Roof** | `shelter_before_dark` · craft · Saelith (C001) | 19 | A spring storm tears the roof and floods the garden. Save it with her before dark: tiles, ropes, the two of you laughing in the rain. |
| E3-S21 | **The Light Over the Sea** | `field_observation` · explore · Pharos (C134) | 22 | On the new lighthouse of Pharos, a night with Saelith above the harbour. Thousands see the object that crosses the sky in silence: the Silent Ship. Twist: it goes into the sea without a splash. |
| E3-F07 | Film: **The Silent Ship** | — | 4 | The same night from a hundred places: fishermen, priests, a child on a roof, Orel at his instruments. Every chronicle of the era records it. Nothing is ever found. |
| E3-T14 | Siege of the Harbour | `raid_defense` · strategy · Teodric (C109) | 23 | The alliance with the coast breaks. In compressed time, run the siege of Ishara's harbour: ramps, rams, hunger, or a negotiated surrender. Twist: the harbour opens its gates to Saelith, not to the army. |
| E3-S22 | **Teacher of a Prince** | `win_a_skeptic` · talk · Prince Caelum (C111) | 20 | Prince Caelum is sent to study with the Immortal. Earn the trust of a boy who has been taught that you are a god. Twist: Caelum asks you to make him immortal. |
| E3-T15 | The Great Library | `inventor_patron` · strategy · Rhoswen (C142) | 21 | Rhoswen wants every tablet and scroll in one building. Fund the library, choose what is copied first, and keep the temple from deciding what is kept. |
| E3-S23 | **The Poisoned Cup** | `who_did_it` · explore · Morra (C112) | 23 | Saelith collapses at a palace banquet. Elves survive what kills humans, barely. Find who poisoned the cup before the court blames the elf. Twist: the cup was meant for Caelum; Saelith drank to test it. |
| E3-S24 | **The Oracle** | `pilgrimage` · talk · Hesper (C148) | 24 | Saelith wants to visit the oracle in the mountains. Hesper sees a fire falling from the sky that takes the elf. Saelith hears every word. Twist: Hesper speaks to Saelith, not to you. |
| E3-T16 | The Merchant Republic | `shape_a_law` · talk · Tirzah (C137) | 21 | Tirzah's port refuses both king and empire and writes its own charter. Help write it, break it, or bargain for it. |
| E3-S25 | **The Comet Night** | `endure_the_night` · action · Orel (C117) | 21 | A comet: the city riots, thinking the oracle's fire has come. Keep Saelith and the house safe through the night. Orel, the astronomer, records what follows it. Twist: a second light follows the comet and stops in the sky. |
| E3-T17 | Hostages of the Mountain | `hostage_exchange` · talk · Urgal (C136) | 22 | Urgal's tribes hold imperial soldiers in the passes. Exchange hostages in the snow without anyone drawing a blade. Twist: Urgal's hostage is his own daughter, who wants to stay. |
| E3-S26 | **Myrrwen's Verse** | `the_immortal_trace` · explore · Myrrwen (C004) | 23 | Myrrwen sings a verse of the song of the man who does not age that she has never sung before. Follow it with Saelith to ruins older than the elves. Twist: the verse names a star, not a place. |
| E3-T18 | The Prince's Choice | `succession` · strategy · Prince Caelum (C111) | 21 | The old emperor dies. Caelum or his brother? In compressed time, back one heir; Caelum becomes a good king or a tyrant by what he learned from you. |
| E3-S27 | **Can We Have a Child?** | `her_request` · talk · Saelith (C001) | 22 | Saelith asks the question she has carried for years: Liraen and Yaro never had a child. Go together to the elders: can an elf and a human have a child? The answer prepares the son of Era 4. Twist: Myrrwen says yes, but not yet: the child will come when the grove sings again. |
| E3-T19 | The Overreach | `collapse_watch` · strategy · Teodric (C109) | 23 | The empire is larger than its roads, its grain and its letters. Watch the provinces in compressed time and choose which to keep and which to let go. Twist: the provinces that rebel first are the ones you helped. |
| E3-S28 | **The Metal That Sings** | `recover_lost_tech` · explore · Doran (C149) | 23 | Doran's miners hit a metal that should not exist, deep in the mountain. Go down with him and bring a piece back up. Its meaning stays open for later eras. Twist: the metal hums the note of Myrrwen's verse. |

#### Chapter 5 · The Ban

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-T20 | The Ban | `schism` · talk · Thaddea (C121) | 21 | Empress Thaddea outlaws worship of the Immortal. In the court, defy her, bend, or speak for the believers who will now be hunted. Twist: Seraphine's own temple supports the ban. |
| E3-F08 | Film: **The Ban** | — | 3 | Statues of the Immortal pulled down in every square. Coins melted. Your own face, in bronze, broken on the steps of the temple you never wanted. |
| E3-S29 | **Hide the Undying** | `outsider_in` · stealth · Nikos (C122) | 21 | Thaddea's guards search the city for you. Nikos, a temple boy, hides you in the crypt. Get out of the city alive, and get him out with you. Twist: Nikos's father is one of the guards. |
| E3-S30 | **The Elf-Witch** | `hidden_enemy` · stealth · Cassien (C131) | 22 | The inquisitor Cassien hunts the elf-witch. Shadow his men through the night market to learn who is selling Saelith's movements. Twist: Cassien's informer is Elaris. |
| E3-T21 | The Quarry Revolt | `revolt` · strategy · Ashk (C113) | 22 | The slaves who cut the empire's stone rise under Ashk. Stand with them, negotiate for them, or let the army end it. |
| E3-S31 | **Saelith on Trial** | `trial_or_judgement` · talk · Cassien (C131) | 22 | Cassien takes Saelith before a tribunal as a witch. Defend her in court: witnesses, the bilingual tablet, the chronicle, or the truth about yourself. Twist: Saelith refuses your defence and speaks for herself. |
| E3-S32 | **The Heretic's Knife** | `ambush` · action · Dariun (C106) | 22 | Dariun teaches that the Immortal must be killed to free humanity. His men wait on the pilgrim road. Turn the ambush around. Twist: the knife is meant for Saelith; Dariun thinks her death will make you mortal. |
| E3-S33 | **Across the River by Night** | `crossing` · action · Hollan (C124) | 22 | Leave the capital with Saelith before the guards close the river. Hollan the ferryman takes you across in the dark, past the patrol boats. Twist: Hollan asks no fee: you saved his grandfather's grandfather. |
| E3-S34 | **The Last Elven Feast** | `festival` · explore · Liraen (C051) | 22 | In hiding, the grove takes you in. A feast under the trees with music no human has heard; Liraen keeps an empty place for Yaro, and Saelith dances with her people for perhaps the last time. |

#### Chapter 6 · Plague and Fall

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-T22 | The Hungry Years | `famine_winter` · strategy · Gilen (C120) | 21 | Three bad harvests. Gilen has bought the grain. In compressed time, ration the city, break the hoard, or bargain with the man you despise. Twist: Gilen's hoard is the only food left. |

#### Chapter 5 · The Ban

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-S35 | **The Envoy's Offer** | `alliance_oath` · explore · Elaris (C114) | 21 | The elves decide to withdraw from humans. Elaris offers Saelith a place among them. Walk the council grove with her while she decides; the player can only say what they feel. Twist: Elaris begs her to stay with the humans: the elves are dying. |

#### Chapter 6 · Plague and Fall

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-T23 | The First Great Plague | `epidemic` · strategy · Sefa (C119) | 22 | A fever moves along the trade roads. With Sefa, decide where to close gates, what to burn, and who is left outside. |
| E3-S36 | **Fever in the Lower City** | `heal_the_sick` · craft · Saelith (C001) | 21 | Saelith and you work in Sefa's sick house: boiled water, herbs, the dying. She cannot fall ill. Neither can you. Twist: elves do not catch it, so the city says she brought it. |
| E3-S37 | **The Crowd at the Door** | `raid_defense` · action · Dalmar (C132) | 21 | A mob comes to your house for the elf who brought the plague. Hold the door, talk them down, or get her out over the roofs. Twist: Dalmar arrives with the city guard on your side. |
| E3-S38 | **Gone to the Hills** | `follow_the_tracks` · explore · Saelith (C001) | 23 | Saelith is gone in the morning. Follow her trail into the hills and bring her home, or stay with her where she is. Twist: she left to draw the danger away from you. |
| E3-F09 | Film: **The Plague Year** | — | 4 | Empty markets, sealed doors, the temple bell, the carts at dawn. A third of the city is gone by the spring. |
| E3-T24 | The Barbarian Queen | `battle_from_the_front` · action · Varra (C125) | 23 | Varra's horsemen reach a city emptied by plague. Hold Hamil's wall with Saelith at your side for as long as it holds. Twist: the gate is opened from inside. |
| E3-T25 | The Sack | `escape_the_hazard` · action · Imra (C144) | 21 | The capital burns. With Imra and her children, cross the city through fire and looting to the river gate. |
| E3-S39 | **Out of the Burning City** | `escort` · talk · Saelith (C001) | 23 | Lead a line of refugees out through the old drains Marek built. Keep them quiet past Varra's patrols. Twist: Saelith goes back for Solenne. |
| E3-F10 | Film: **The Sack** | — | 5 | Dawn over the smoking capital, seen from the far bank. Varra on the river steps where the king was crowned. The library roof falls in. |
| E3-T26 | The Library Burns | `archive_rescue` · action · Rhoswen (C142) | 21 | Rhoswen and the keepers go back into the burning library. Choose what to carry out: the law, the chronicle, the bilingual tablet, the star records. Twist: Eskel burns it to destroy the myth of you. |
| E3-T27 | Refugees on the Plain | `guide_a_migration` · strategy · Imra (C144) | 21 | Tens of thousands without a city. In compressed time, lead them to new land, to the merchant republic, or back into the ruins. |
| E3-S40 | **Is the House Still Standing?** | `memorial` · craft · Saelith (C001) | 21 | Go back to the ruined city to see the house. Bury the dead of your street, then begin to rebuild the home together, this time in stone. Twist: the roof garden survived. |

#### Chapter 7 · Ashes and Questions

| Id | Mission or film | Archetype · mode · lead | Min | What happens |
|---|---|---|---|---|
| E3-S41 | **The Dictionary** | `save_the_lost_idea` · strategy · Bastien (C141) | 20 | The bilingual tablet and Saelith's word lists survived the fire in one copy. With Bastien, get them copied by three scribes before they are lost. Twist: the only surviving copy is in Bastien's own hand, with mistakes. |
| E3-S42 | **Midwinter Gifts** | `gift` · explore · — | 20 | The first midwinter in the rebuilt house. Find her a gift in a market that has almost nothing left. |
| E3-T28 | Through the Glass | `first_demonstration` · action · Brisa (C123) | 21 | Brisa has ground a lens by accident. Show the city what it does: tiny letters made large, far ships made near. Twist: through the lens, Orel's moving star is not a star. |
| E3-T29 | Are the Gods Just Ideas? | `settle_a_quarrel` · talk · Qiran (C139) | 21 | Priests want Qiran silenced for asking whether gods are only ideas. Settle the quarrel in the square, where the first philosophy begins. Twist: Qiran asks you, in public, what you are. |
| E3-T30 | The New Order | `peace_talks` · talk · Tirzah (C137) | 21 | Kingdom remnants, the merchant republic and Varra's heirs meet in the ruined hall. Broker the order that Era 4 inherits: kings, councils or charters. |
| E3-S43 | **A Promise Written Twice** | `shared_task` · talk · Saelith (C001) | 19 | On the roof garden, at the end of the era, you each write your story on a tablet: one in human signs, one in elven. Hers is sealed. Twist: she asks you to read hers only when she is gone. |
| E3-F11 | Film: **The Age of Questions** | — | 5 | Centuries pass in a minute: new cities, new scripts, ships with more sails. Saelith's sealed tablet in the hearth. A boy in a far port grinds a lens and looks up. Era 4 begins. |

After the wedding (E3-F04) the wedding night is an **Intimacy Moment** (design doc §3.7): offered, never
required, consent in her AI, shown at the level the player chose (Explicit, Fade to black or Off), always
skippable, and never a scene with a character made from a photo. Intimacy Moments go on through the era in the
contexts the design doc lists (at home, on a journey, after a festival, after a reconciliation); this document
adds nothing to those rules. From Chapter 5 on, her mood after a trial, a flight or a plague makes "not tonight"
more likely, as §3.7 says.

---

## 8. Character arcs (C101–C150)

Each named character of the era gets 2–3 missions, 143 in all, played between the main-path missions. The
Mission Director offers each one when its conditions happen in the simulation (roster rule: most characters are
conditional, so a single run may miss some; core characters ★ always appear). Each mission follows the same
budget and variety rules as the main path. Three arcs end with a short film.

| Id | Character | Arc | Missions (archetype) |
|---|---|---|---|
| C101 | Thessaly-Anor | The first king grows old in the shadow of the one he was crowned before. | *Two Rivers, One King* (alliance_oath) · *The King's Fever* (heal_the_sick) · *The Tomb on the River* (raise_a_monument) · film *The First King's Funeral* (3 min) |
| C102 | Queen Ishara | Rival, ally, enemy, and in the end the one who writes to the Immortal as an equal. | *The Pearl Envoy* (trade_deal) · *Storm Fleet* (crossing) · *The Queen's Last Letter* (retell_the_myth) |
| C103 | Nabu-Ren | The scribe who invents writing has to protect it from the people who want to own it. | *The Missing Sign* (decode) · *Scribes' School* (apprentice) · *The Forged Tablet* (who_did_it) |
| C104 | Kalev | The law on the pillar is tested by the first case that shows who it was written for. | *The First Case* (trial_or_judgement) · *Law for the Poor* (shape_a_law) · *The Pillar Defaced* (hidden_enemy) |
| C105 | Seraphine of the Wells | A priestess who believes in the Immortal more than they believe in themselves. | *The Wells Run Dry* (reroute_water) · *A Miracle Demanded* (win_a_skeptic) · *The Priestess's Doubt* (pilgrimage) |
| C106 | Dariun | The heretic's sermons, his secret cells, and the end of his war on the Undying. | *The Heretic's Sermon* (field_observation) · *Cell of the Free* (hidden_enemy) · *Dariun's End* (duel) |
| C107 | Ostra | The merchant of the salt road and the family business after her. | *The Oasis Quarrel* (settle_a_quarrel) · *The Lost Caravan* (lost_person) · *Ostra's Daughter* (succession) |
| C108 | Hamil | The architect whose wall must be finished, fixed, and defended from thieves of his plans. | *Cracks in the Gate* (experiment) · *The Tower Falls* (disaster_relief) · *Hamil's Plans Stolen* (who_did_it) |
| C109 | Teodric | The general who wins too much. | *The Mutiny* (revolt) · *The General's Dream* (strange_sign) · *Recalled to the Capital* (escort) |
| C110 | Ylva | A soldier's wife writes letters she cannot send, until someone teaches her to send them. | *The Unsent Letters* (memorial) · *Find Him* (lost_person) · *Ylva Learns to Write* (apprentice) |
| C111 | Prince Caelum | The boy the Immortal teaches becomes a good king or a tyrant. | *The Prince Runs Away* (follow_the_tracks) · *His First Judgement* (trial_or_judgement) · *Caelum's Reign* (shape_a_law) · film *Caelum's Reign* (4 min, two versions) |
| C112 | Morra | The court poisoner, met before and after the poisoned cup. | *The Taster* (heal_the_sick) · *The Antidote* (experiment) · *Morra's Bargain* (hostage_exchange) |
| C113 | Ashk | From quarry slave to the founder of a free town. | *Chains at Dawn* (rescue_captives) · *The Stone Speaks* (retell_the_myth) · *A Free Town* (found_a_place) |
| C114 | Elaris ★ | Saelith's old rival becomes the voice of the dying elves. | *Old Rivals* (settle_a_quarrel) · *Elaris Lost in the City* (lost_person) |
| C115 | Benno | The wedding cook, and the bread of the plague years. | *Spices for a Wedding* (trade_deal) · *The Kitchen Fire* (escape_the_hazard) · *Benno's Bread* (famine_winter) |
| C116 | Ruth-Anya | Saelith's bridesmaid has a wedding of her own to arrange, secretly. | *The Bridesmaid's Secret* (outsider_in) · *Ruth-Anya's Wedding* (festival) |
| C117 | Orel | The astronomer who records the moving star, and hides his records from the ban. | *Star Tables* (field_observation) · *The Moving Star* (strange_sign) · *Orel's Records* (archive_rescue) |
| C118 | Marek | The aqueduct's engineer and the wars over water. | *The Arch Test* (experiment) · *The Drowned Pipe* (escape_the_hazard) · *Water Rights* (peace_talks) |
| C119 | Sefa | The plague doctor in the bird mask. | *The Bird Mask* (heal_the_sick) · *Who Carried It?* (who_did_it) · *Sefa's Ledger of the Dead* (memorial) |
| C120 | Gilen | The merchant prince who corners grain, and pays for it. | *Grain Rumours* (hidden_enemy) · *The Ledger of Debts* (decode) · *Gilen's Fall* (trial_or_judgement) |
| C121 | Thaddea | The empress who bans the Immortal, and why. | *The Empress's Fear* (field_observation) · *The Hunt* (follow_the_tracks) · *Audience With the Empress* (win_a_skeptic) |
| C122 | Nikos | The temple boy who hid the Immortal grows into the keeper of a hidden faith. | *The Temple Errand* (escort) · *The Hidden Shrine* (keep_the_flame) · *Nikos Grown* (succession) |
| C123 | Brisa | The glassmaker and the lens. | *Broken Glass* (experiment) · *Glass for a Blind Scribe* (heal_the_sick) · *The Lens Thief* (who_did_it) |
| C124 | Hollan | The ferryman who knows every secret of the city. | *River Secrets* (field_observation) · *Flood Season* (disaster_relief) · *The Ferryman's Debt* (trade_deal) |
| C125 | Varra | The barbarian queen before and after the sack. | *The Steppe Envoy* (first_contact) · *Varra's Son* (hostage_exchange) · *Queen in the Ruins* (shape_a_law) |
| C126 | Ishmar | The historian, his sources, and the price of telling two versions. | *Sources* (ruin_dive) · *Two Versions* (retell_the_myth) · *The Historian's Exile* (escort) |
| C127 | Kesra | The silk trader from the far empire who decides to stay. | *The Silk Secret* (outsider_in) · *The Desert Crossing* (crossing) · *Kesra Stays* (found_a_place) |
| C128 | Lord Ambrel | The far emperor: trade or war across the world. | *The Emperor's Gift* (trade_deal) · *Envoys Across the World* (pilgrimage) · *War or Silk* (peace_talks) |
| C129 | Ottoline | The gardener of the hanging gardens Saelith loves. | *The Hanging Gardens* (raise_a_monument) · *Blight* (experiment) · *Seeds From the Fire* (save_the_lost_idea) |
| C130 | Iru | The physician who maps the body against the temple's will. | *Bodies From the Gallows* (outsider_in) · *The Map of the Body* (field_observation) · *Iru on Trial* (trial_or_judgement) |
| C131 | Cassien | The inquisitor, before and after Saelith's trial. | *The Inquisitor Arrives* (hidden_enemy) · *Cassien's Doubt* (win_a_skeptic) |
| C132 | Dalmar | The city guard who becomes the couple's loyal friend. | *Night Watch* (who_did_it) · *Dalmar's Wedding* (festival) · *The Guard Captain* (duel) |
| C133 | Zeta | The mathematician and the first proof. | *The Proof* (decode) · *Measuring the Flood* (field_observation) · *Zeta's School* (apprentice) |
| C134 | Pharos | The builder of the first lighthouse. | *Ships on the Rocks* (disaster_relief) · *Fire on the Tower* (keep_the_flame) · *The Keeper's Daughter* (lost_person) |
| C135 | Mina | Courtesan turned spy at the royal court (non-explicit). | *The Spy's Message* (decode) · *Two Courts* (hidden_enemy) · *Getting Mina Out* (rescue_captives) |
| C136 | Urgal | The mountain warlord and his blood feuds. | *Blood Feud* (settle_a_quarrel) · *The Pass in Winter* (crossing) · *Urgal's Oath* (alliance_oath) |
| C137 | Tirzah | Founding mother of the merchant republic. | *Fair Weights* (trade_deal) · *Pirates* (ambush) · *The Republic Votes* (succession) |
| C138 | Halvard | The old veteran and his sword style. | *The New Sword* (apprentice) · *Old Comrades* (memorial) · *The Last Duel* (duel) |
| C139 | Qiran | The philosopher who asks whether gods are ideas, and asks the Immortal what they are. | *The Question in the Market* (win_a_skeptic) · *Qiran's Students* (apprentice) · *Qiran Condemned* (trial_or_judgement) · film *Qiran's Last Lesson* (3 min) |
| C140 | Solenne | The city girl who learns elven archery from Saelith. | *The Girl With the Bow* (apprentice) · *First Hunt* (hunt) · *Solenne on the Wall* (raid_defense) |
| C141 | Bastien | The bookbinder of the great library. | *The Torn Codex* (recover_lost_tech) · *The Forger* (who_did_it) · *Bastien's Last Book* (save_the_lost_idea) |
| C142 | Rhoswen | Leader of the library's keepers. | *The Keepers' Oath* (alliance_oath) · *Scrolls From the Far Empire* (escort) · *After the Fire* (archive_rescue) |
| C143 | Eskel | The arsonist general. | *The Arsonist's Trail* (follow_the_tracks) · *Eskel's Reason* (hidden_enemy) |
| C144 | Imra | A refugee mother from the sacked capital. | *Imra's Children* (rescue_captives) · *A Mother in the Camp* (hunger_run) · *Imra's New House* (found_a_place) |
| C145 | Vaelor (return) ★ | Saelith's brother, from refusal to a grudging gift. | *Vaelor's Watch* (field_observation) · *Brothers in the Forest* (raid_defense) |
| C146 | Kett | The coin minter whose coins carry the Immortal's face. | *The Counterfeit* (who_did_it) · *Face on the Coin* (the_immortal_trace) · *Melting the Coins* (memorial) |
| C147 | Aurek | The maker of the first water clock. | *Drops of Time* (experiment) · *The Temple Hours* (shape_a_law) · *A Clock for the Court* (first_demonstration) |
| C148 | Hesper | The oracle who sees "a fire falling from the sky that takes the elf". | *The Oracle's Fever* (heal_the_sick) · *What Hesper Saw* (strange_sign) |
| C149 | Doran | The miner who finds a metal that should not exist. | *Gas in the Mine* (escape_the_hazard) · *The Buried Miners* (rescue_captives) · *The Mountain Hums* (strange_sign) |
| C150 | The Silent Ship ★ | The object seen over the sea by thousands. | *Wreck Hunters* (ruin_dive) · *The Fishermen's Testimony* (field_observation) |

Count: 38 characters with 3 missions, 12 with 2: 143 missions, about 49 hours.

---

## 9. Films

| Id | Film | Min | Where |
|---|---|---|---|
| E3-F01 | Many Fires, One Wall | 4 | opens the era |
| E3-F02 | The Crown | 3 | after the first king is crowned |
| E3-F03 | Elaris | 3 | the first elven ambassador |
| E3-F04 | **The Wedding** (signature) | 12 | after *The Vows* |
| E3-F05 | The Far Empire | 3 | after the first contact with Kesra |
| E3-F06 | **The First Written Myth** | 5 | after *Written in Clay* |
| E3-F07 | The Silent Ship | 4 | after *The Light Over the Sea* |
| E3-F08 | The Ban | 3 | after Thaddea's decree |
| E3-F09 | The Plague Year | 4 | during the plague |
| E3-F10 | The Sack | 5 | after the escape from the capital |
| E3-F11 | The Age of Questions | 5 | closes the era, opens Era 4 |
| — | The First King's Funeral | 3 | end of Thessaly-Anor's arc |
| — | Caelum's Reign (two versions) | 4 | end of Caelum's arc |
| — | Qiran's Last Lesson | 3 | end of Qiran's arc |
| | **Total** | **61** | 14 films, inside the 12–16 per era of `05-missions.md` §7 |

Films never hide a choice (`05-missions.md` §7): every choice is made in the mission before the film, and the film
shows its result (the rite, the vows, the king, the version of the myth).

---

## 10. The wedding in detail

The wedding is a chain of missions (`chain: "wedding"`) plus the signature film. It opens after *The Elf at Court*
(E3-S05): Elaris's arrival, with an offer to take Saelith back to the grove, is what makes Saelith say "let's not
wait any longer".

**What the player decides, and where**
- *The rite*: in **A Rite for Two Peoples** (E3-S06) the temple court decides whether a human rite can marry an
  elf. The only precedent is Liraen and Yaro's wedding under the border oaks in Era 2, a village rite the new
  temple does not recognise. Theirs was a small wedding; the great wedding of the story is this one.
  The rite comes from the city's own culture in this run (design doc §3.2): a temple of the Undying gives a
  rite before Seraphine; a council city gives a civic oath before the elders; a kingdom with a strong king gives
  a royal blessing. If the court refuses, the couple can marry in the elven rite in the grove, or in a small rite
  of the Immortal's own devising; the film changes accordingly.
- *The family*: **Her Brother's Silence** (E3-S07) and **The Grandmother Comes** (E3-S10). Vaelor refuses;
  Myrrwen comes to the city. Myrrwen's song becomes part of the ceremony in every version.
- *The tokens*: **Tokens of Bronze** (E3-S08): the player casts them; their shape is kept and seen in later eras.
- *The clothes*: **Thread and Silver** (E3-S09) opens the character editor for wedding outfits for both
  characters (body and face stay locked; only clothes, hair, jewellery and paint).
- *The eve*: **The Eve** (E3-S11), Vaelor's challenge. If the player wins by force, Vaelor leaves angry and comes
  back later (Era 4); if they refuse to fight or let him win, he leaves a gift at the door before dawn.
- *The day*: **The Vows** (E3-S12): place (the temple, the river steps, the grove, the roof of the house), guests
  (named characters met so far, from Ruth-Anya and Benno to Dalmar), and the words of the vows (simple, a
  promise, in her language). Saelith answers in both languages.

**The film** (E3-F04, 12 minutes): procession, rite, vows as chosen, Benno's feast, the dance, Vaelor's shadow
leaving before the end, the door of the house closing. Hesper, the oracle, is seen once among the guests, which
the player will only understand in Chapter 4.

**After**: the wedding night (Intimacy Moment, §7), **The First Morning** (E3-S13), and from then on the
Relationship journal calls them husband and wife (or the words of the rite chosen).

**If the player keeps postponing**: Saelith asks again after each chapter (her request). The wedding can be
postponed until the end of Chapter 4; after that it is offered at the start of Chapter 5, in hiding, as a small
night rite in the grove (*The Vows* becomes a stealth mission). Marriage is fixed in Era 3; only its form and
moment change.

---

## 11. The home

- Chosen in **A House With a Door** (E3-S01). It is a real place in the city that stays in the world.
- It **persists**: the garden on the roof, the tokens, the bilingual tablet, gifts and trophies stay in it. The
  player can furnish and change it between missions (free roam, never required).
- It **changes with history**: it is flooded in a storm (E3-S20), besieged by a mob (E3-S37), burned in the sack
  and rebuilt in stone (E3-S40). The roof garden always survives the sack.
- It is the place of most family-day and Intimacy Moments.
- **In later eras** (Era 4 detail, PR #16 §3.4): this city stays the family's city until the loss. The rebuilt
  stone house with its elven garden is where Aren is born in mid Era 4; it burns in Era 4's revolution and is
  rebuilt again; late in Era 4 the family builds a house on the hill above the same city, now an industrial
  metropolis. That city is **the home city of Era 5**, the one the antimatter explosion is centred on.

---

## 12. Branches

### 12.1 If Saelith left (abuse, design doc §3.3, Era 2 spec §9.5)
- If she left in Era 2 and has not come back, Chapter 2 is replaced by a chain **The Long Way Back** (four
  missions: finding where she lives, being turned away, a crisis where the Immortal helps her people without
  asking anything, her first visit). The wedding waits until she returns and her safety is at least 50.
- Story missions that need her become solo or changed versions (*Ride With Me* becomes a ride alone to watch
  her grove from afar).
- She can leave in Era 3 too, by the same rules. The story still reaches its fixed points; the emotional framing
  changes (grief mixed with guilt), never into a game over.

### 12.2 Revealed or hidden
In *Crowned in the Sight of the Undying* (E3-T02) and later the player can Reveal the Immortal or stay a legend.
Revealed: more Influence, a stronger temple, a harder ban (Cassien hunts both of them). Hidden: weaker temple,
milder ban, but the first written myth is mostly invented by Ishmar.

### 12.3 Collapse
After the sack the civilization can fall back (dark age). Then Chapter 7 is played among ruins: *The Dictionary*
and *Through the Glass* move to a surviving monastery, and *The New Order* becomes a meeting of village chiefs.

---

## 13. Threads this era plants for later eras

| Thread | In Era 3 | Pays off |
|---|---|---|
| The son | *Can We Have a Child?* (E3-S27): "yes, but not yet" (Liraen and Yaro, the first human–elf couple to marry, in Era 2, never had one) | The son's birth in this house, mid Era 4 (C151), once the grove has sung again after Myrrwen's funeral (Era 4 detail, PR #16) |
| The loss | Hesper's oracle (E3-S24): "a fire falling from the sky that takes the elf"; *The Comet Night* (E3-S25) | The antimatter explosion at the start of Era 5 (PR #8, PR #12) |
| The watchers | The Silent Ship (E3-S21, C150) goes into the sea; the light that follows the comet and stops | The Hollow observer under the sea (C200, Era 4) |
| The Immortal's origin | The Era 1 cave paintings (E3-S04); Myrrwen's verse names a star (E3-S26); the metal that sings (E3-S28) | The mystery of the Immortal's origin and the unknown planet (design doc §2, §3.5) |
| The elves dying | The elves' withdrawal (E3-S35), Elaris's warning | Elaris's return and Myrrwen's death (Era 4, C180, C181) |
| Written memory | The bilingual tablet, the chronicle, Saelith's sealed tablet (E3-S43) | Archaeology in later eras; the sealed tablet is a Moment for after the loss |

The player never learns in Era 3 what the Silent Ship is, just as the Grey Visitor of Era 2 stays unexplained
until Era 5 (Riccardo, 2026-12-15). Nothing in this era contradicts the invasion chronicle:
the population of Era 3 only sees lights in the sky.

---

## 14. Key characters

- **Saelith** (C001 ★): wife from Chapter 2. Her goals in Era 3 (design doc §3.3): learn to write, keep a piece
  of forest on the roof, protect her people while they withdraw, have a child, understand why the Immortal does
  not age. She fights beside the Immortal and disagrees with them in public when the empire cuts her forests.
- **Myrrwen** (C004 ★): comes to the city for the wedding; gives the verse that names a star.
- **Liraen** (C051 ★): Saelith's cousin. She married Yaro, Ezer's human son, in Era 2 (Era 2 detail, PR #18) and
  is his widow by Chapter 3: the Immortal's and Saelith's marriage seen in a mirror. Leads *Hunting With the Kin*
  and *The Last Elven Feast*, and stays near the humans until the elves' withdrawal.
- **Vaelor** (C145 ★) and **Elaris** (C114 ★): the elven side: refusal and the elves' farewell.
- **Thessaly-Anor** (C101), **Seraphine** (C105), **Ishmar** (C126): the king, the priestess and the historian
  who turn the Immortal into a crowned legend, a religion and a written myth.
- **Thaddea** (C121), **Cassien** (C131), **Dariun** (C106): the empress who bans, the inquisitor who hunts and
  the heretic who wants the Immortal dead.
- **Teodric** (C109) and **Caelum** (C111): overreach and its heir.
- **Varra** (C125) and **Eskel** (C143): the fall.
- **Hesper** (C148), **Orel** (C117), **Doran** (C149), **The Silent Ship** (C150 ★): the mysteries.
- **Dalmar** (C132), **Benno** (C115), **Ruth-Anya** (C116), **Solenne** (C140), **Ottoline** (C129): the
  everyday people of their married life.

---

## 15. "Start at…" for Era 3

Following the Era 2 feature (Era 2 spec §11), Era 3 adds three chapter starts, with history generated from the
seed: **The Wedding** (right before *A Rite for Two Peoples*), **The Ban** (right before Thaddea's decree), and
**The Sack** (right before *The Barbarian Queen*).

---

## 16. Open questions

- Should the player be able to choose the rite directly if the court refuses, or must it come from a culture they
  have met?
- Should *Waking to Her* (the Immortal sleeps seven years) happen in every run, as an authored beat, or only if the
  Immortal falls in battle (current proposal)?
- If Riccardo wants more weight on the couple, some character arcs can become main-story missions without
  changing the 75 hours.
