# Radici — Era 4 in detail: Ideas & Industry

Version 0.4 · 2026-12-17 · Owner: Riccardo (RICBEC15)

> **What this is.** Riccardo asked (2026-12-08) for a detailed text of every era: its timeline, every discovery,
> the major missions. This is Era 4. It follows the decisions already taken:
>
> - **Era 4 = "Ideas & Industry", 105 hours** (PR #12; 95 until 2026-12-16): from printing and the age of sail to
>   the 2030s-level world that meets the Visitor, and then the Visitor's first eleven years
>   (`docs/story/invasion-chronicle.md` §3).
> - **The eleven years before the explosion are Era 4's last chapter** (Riccardo, 2026-12-16: the bomb falls
>   during Era 5's opening films, and on the decision card he chose to play those years at the end of Era 4).
>   Chapter 10, "The Visitor", plays the chronicle's Chapters A1–D8, from 15 September SR 0 to the last ordinary
>   day of 14 June SR 11 (Section 7). Era 5 opens on 17 June SR 11 with the films of the explosion.
> - **Missions of at most 30 minutes, almost never repetitive, plus films** (PR #11, `docs/05-missions.md`).
> - **The 500+ hours are story mode** (Riccardo, 2026-12-08). Following `05-missions.md` §3 (story mode is about
>   90% of each era), about 95 of Era 4's 105 hours are the story-mode path; the rest are missions a run may not
>   offer. There is no "short story path plus side content" split. Section 6 says how.
> - **Aren is born mid Era 4** (design doc §3.2, §3.6) and dies with Saelith in the explosion that opens Era 5
>   (`docs/eras/era-5-the-loss.md`).
> - **Aren grows until he is 20, then keeps the look of 20** (Riccardo, 2026-12-15; Section 3.2).
> - **Only the Immortal is immortal** (Riccardo, 2026-12-16): every other living being lives at most 500 years,
>   with Saelith as the one exception (design doc §2, "Lifespans"). For Era 4: Aren is mortal and ages out by 500
>   (he is 341 at the loss); the Myrrwen, Elaris, Tahl and Vaelor of this era are the heirs of those names
>   (Section 3.3); the Watcher and the Man in Grey are machines. No "walker" origin: Section 5.1 was rewritten.
>
> Where this text and `05-missions.md` disagree on mission length, variety or film rules, `05-missions.md` wins.
> Era hours follow `05-missions.md` §3 if it changes them.

Related: design document §3, §5.5, §7 · `docs/04-characters.md` (C151–C200) · `docs/spacecraft.md` §5.2–5.3 ·
`docs/story/invasion-chronicle.md` §1.3, §3, §4.

---

## Contents

1. The era at a glance
2. Timeline of a reference run (10 chapters)
3. The family in Era 4 (Saelith, Aren, the elves, the house)
4. Discoveries (every idea of the era, by field)
5. Thresholds, crises and the end of the era
6. Missions in story mode: budget and structure
7. Main story missions (38) and Chapter 10, The Visitor (25)
8. Era turning points (34)
9. Films (16)
10. Characters and their missions
11. Chapter missions from the simulation (templates)
12. Combat, interface and new verbs
13. What must exist when the Visitor comes, and what Era 5 inherits
14. Changes this needs in other documents
15. Open questions for Riccardo

---

## 1. The era at a glance

| | |
|---|---|
| **Name** | Ideas & Industry |
| **Length** | 105 hours: ~308 missions (≤ 30 min each, ~20 min average) and ~1 hour of films; the story-mode path is ~95 hours (Section 6) |
| **Starts** | When Era 3's transition ends (a literate, urban world of kingdoms and faiths, writing on paper, ocean-going ships about to appear) |
| **Ends** | On **16 June SR 11**. The last mission is the last ordinary day (V25, 14 June, the day the interceptor fails: chronicle D8); Era 5 opens on 17 June with the films of the explosion. The last chapter, "The Visitor", begins on **15 September SR 0**, the night the Visitor is seen, which comes only after the world has a planet-wide network and orbital launch (Section 5) |
| **Calendar** | The invasion's Sighting Reckoning, counted backwards from SR 0: the reference run covers **SR −600 to SR 11**. Real-world equivalent ≈ 1430–2043 (year = SR + 2032). Before SR 0 every run is different and the dates here are those of the reference run; from SR 0 the dates are the chronicle's, the same in every run |
| **Population** | ~0.5 billion → ~9.2 billion (the number the antimatter explosion kills in Era 5's opening films: era-5 spec §1.8) |
| **Core themes** | The printed word; faith split; the open ocean and other continents; reason and science; the son; revolutions; steam, iron and coal; electricity and the wire; flight; world wars and the bomb; computers, orbit and the network; a warming planet; first contact |
| **The two hearts** | Civilization: ideas that move faster than the Immortal can walk. Love story: Saelith's pregnancy, Aren's birth and childhood, and a son who stops ageing at twenty, like his mother, though unlike her his life will still end by 500 |
| **Signature moments** | The first printed book of the Immortal · Myrrwen's last verse · circumnavigation · **Aren's birth** · the barricades · the first train · the city lit by electricity · the first flight across the sea · the bomb · the first satellite · the whole world online · **the Visitor seen** · the light that answers · the landing in the Red Waste · **the last ordinary day** |
| **Transition crises** | Revolution / reformation (first half), climate and resource crisis (second half), and first contact (Chapter 10), which ends in the explosion |
| **Mystery thread** | The Watcher's glint, the flash on Aren's twentieth birthday, the Silent Ship in the telescope, the regular signal nobody believes, the Man in Grey, the empty thing under the sea. Nothing becomes public proof: the world learns it is not alone only on SR 0 (Chapter 10). Why the Hollow come: Section 5.1 |

**Design pillars of this era**

1. **Ideas outrun the Immortal.** For three eras influence was strongest where the Immortal stood. Now print,
   then wire, then radio, then the network carry ideas everywhere at once. The Influence radius grows with media
   (Section 12), and so does the risk: a pamphlet against the Immortal also travels.
2. **A son who stops at twenty.** Aren grows up like any child; at twenty he stops ageing, like his mother, and
   keeps that look for the rest of his life (Section 3.2). His human friends grow old and die while he does not
   change. The era's emotional line is a family of three who do not grow old and keep losing everyone except each
   other, which is exactly what Era 5 takes away.
3. **Acceleration you can feel.** The first chapter covers 80 years, Chapter 9 covers 85 and the last chapter
   eleven. In between, each new verb arrives faster than the one before: the player sails for months in Chapter 2
   and crosses the ocean in a day by air in Chapter 7.
4. **Everything leads to the Visitor.** Every institution, machine and place the invasion needs exists by SR 0
   (Section 13). The player decides *how* the world gets there, not *whether*. Chapter 10 is a fixed story spine
   (the chronicle's events and dates); the player shapes how the family and the world live through it.

---

## 2. Timeline of a reference run (10 chapters)

Hours are play hours in story mode. SR dates are the reference run's. "≈" gives the real-world decade the chapter
feels like; the game never names real countries or people.

| Ch | Title | SR (≈ real) | Hours | World | Family | Key discoveries |
|---|---|---|---|---|---|---|
| 1 | **The Printed Word** | −600 → −520 (≈1430–1510) | 0–11 | Movable type; cheap paper; the faith of the Immortal splits (reformation); book burnings; the first universities copy the Immortal's myth | Saelith and the Immortal have been married for centuries; Myrrwen dies and gives Saelith the last verse of the song of the man who does not age | movable type, oil ink, printed scripture, perspective, double-entry books |
| 2 | **Sails and Stars** | −520 → −430 (≈1510–1600) | 11–24 | Ocean ships, compass and astrolabe, the new continents, first contact with Ixchela's empire, conquest or alliance, epidemics carried by ships; circumnavigation; heliocentrism and its trial | Elaris returns: the elves are dying; Saelith wants to look for elves across the ocean; she and the Immortal sail together | carrack, magnetic compass, latitude by the stars, world map, heliocentric model, telescope |
| 3 | **The Age of Reason** | −430 → −340 (≈1600–1690) | 24–38 | Clocks and longitude, microscopes and germs, salons and coffeehouses, markets theory, probability, inheritance; the Immortal is studied, painted, hunted and dueled | Cora Lindqvist wants the Immortal's blood; Corvin Hale tests whether the Immortal can die; the quarrel by the sea: Saelith wants a child before the elves are gone | pendulum clock, microscope, germ theory, calculus, probability, scientific method, learned societies |
| 4 | **Aren** | −340 → −308 (≈1690–1725) | 38–50 | A quiet chapter for the world (trade, public schools, the first encyclopaedia); for the family, everything | **Pregnancy (14 months), the dangerous birth (SR −330, around hour 41), the naming, Tahl's farewell, the first word in elven, the island and the sea, the pirate ship, Pim's death; at twenty Aren stops ageing** | public school, encyclopaedia, smallpox inoculation, insurance, postal service |
| 5 | **Barricades** | −308 → −230 (≈1725–1800) | 50–57 | Revolutions, the king's fate, a new constitution, abolition against the slave trade, newspapers; the pamphleteer exposes the Immortal | The pamphlet reveals a family that does not age; the family is hunted through the revolution; the Man in Grey questions Aren; Oskar Fen, Aren's childhood friend, dies an old man while Aren is still twenty | constitution, newspaper, abolition, metric system, lightning rod, hot-air balloon |
| 6 | **Steam and Iron** | −230 → −160 (≈1800–1870) | 57–65 | Steam pump, then factories, railways, coal, slums and cholera, unions and the great strike, the telegraph across the sea, photography, evolution | Aren chooses the sky as his life's work; the census makes three people who never age hard to hide | steam engine, railway, telegraph, photography, anaesthesia, evolution by selection, cement |
| 7 | **Lightning in the Wires** | −160 → −118 (≈1870–1914) | 65–72 | Generators and electric light, the war of currents, the telephone, radio, the analytic engine, the first films, the first powered flight and the first flight across the sea; relativity | The family builds the house on the hill above their old city, now an industrial metropolis: **the home city of SR 11**. Saelith's songs recorded; Mireille's portrait; the regular signal from the sky | dynamo, electric grid, telephone, radio, combustion engine, aeroplane, relativity, film |
| 8 | **The World Wars** | −118 → −85 (≈1914–1947) | 72–80 | The first mechanized war, trenches and field hospitals, a dictator from the economic collapse, the resistance, cipher rooms, the second world war, the bomb | Aren wants to go to war and Saelith forbids it; air raids and the shelter under the hill; Saelith takes Aren to the last grove | tank, radar, penicillin, rocket (V-2 class), cipher machines, electronic computer, nuclear fission |
| 9 | **Orbit and the Network** | −85 → 0 (≈1947–2032) | 80–95 | The nuclear standoff, satellites, people on the Moon, transistors and personal computers, the network, the treaty in Lake City, a warming planet, robotic probes around the Red World, reusable rockets, a Red World lander being built | Aren, an astronomer who looks twenty, wants to fly to space and must hide his genome; the family archive goes online; the empty thing under the sea; the last summer before SR 0 | transistor, satellite, Moon landing, internet, mobile phone, genome reading, reusable booster, Red World orbiters and rovers, deep shelters |
| 10 | **The Visitor** | 15 Sep SR 0 → 16 Jun SR 11 (≈2032–2043) | 95–105 | The chronicle's Chapters A1–D8: the Visitor is seen, proved engineered and shared in Lake City; Contact-1 lands on the Red World and a machine answers its light; a craft heads for Home, survives the nuclear interception and lands in the Red Waste; the combined assault destroys it; Shield or shelters; Contact-1, -2 and -3 destroyed on the Red World; a new craft turns toward Home; shelter admissions; the interceptor fails | Aren follows the Visitor first and writes his greeting; purchase limits and Saelith's door-to-door register; "strike first?" at the family table; Saelith's clinic in Spring Town; Aren's own shelter plan; two places, not three; the last ordinary day in the house on the hill | nothing new from the simulation: the 2030s technology of SR 0 at work (field Q: tracking, Contact-1, the contact array, Shield, the shelters) |

**Speed of time.** At ×1 a day lasts ~20 minutes, as in every era. Between missions the Interlude lets time run:
in Chapter 1 a few years pass between missions; in Chapter 4 (Aren's childhood) about one; in Chapter 9 a few
months; in Chapter 10 weeks to months, on the chronicle's dates. The Mission Director (05-missions §6) spaces
missions so that each chapter's history fits its hours.

---

## 3. The family in Era 4

### 3.1 Saelith

- She has been the Immortal's wife since Era 3. She does not age. She is now one of the very last elves.
- Her goals this era (design doc §3.3): **find other elves** (Chapter 2), **have a child before her people are
  gone** (Chapter 3), **keep Aren safe from people who want to study or use him** (Chapters 5–8), **teach Aren the
  elven songs** so that something survives (Chapters 4–10), and **contact, not war** with the visitors
  (Chapter 10).
- She fights with bow and blade in Chapters 1–2 and learns firearms in Chapter 3; from Chapter 5 she is a
  sharpshooter with rifles (her "own style later", design doc §3.3). From Chapter 8 she fights only to protect
  Aren and the wounded; she is a field nurse in the World Wars by her own choice.
- Her opinions on the era's big questions are written lines with real consequences on her Bond: she is for
  abolition, for the public school, against the conquest of Ixchela's continent, against the bomb, fascinated
  by the network ("finally, a way for a song to never die"), and against the nuclear interception and the
  assault on the landed craft (V10).
- If she has left the Immortal because of abuse (design doc §3.3), Chapter 3's quarrel and Chapter 4 do not
  happen as written: Aren is still born mid Era 4 (fixed), Saelith raises him apart, and the Immortal must earn
  the right to see their son through a chain of redemption missions (Section 7, alternates S10a–S12a). In
  Chapter 10 her missions are played with her in her own home: the events stay, the lines change.

### 3.2 Aren: grows to twenty, then keeps that look

**Decided by Riccardo (2026-12-15): Aren's growth stops at 20 and he stays like that forever.** This text reads it
as: he grows at a normal human pace from birth to 20, then his body keeps the look of twenty, as his mother's
does. It holds to the end: he dies on 17 June SR 11 looking twenty, and returns at the resurrection looking twenty
(Era 8).

**The 500-year rule (Riccardo, 2026-12-16)** sets the limit of "forever": every living being except the Immortal
and Saelith lives at most 500 years. Aren keeps the look of twenty, but his life ends by 500 lived years, like an
elf's: an elf's body does not show age, and then it simply stops (Section 3.3). He has lived 341 when he dies in
SR 11; after the resurrection he has at most 159 more (Era 8 §4.4). He does not carry his father's gift: the
Immortal's immortality is another civilization's technology, not something in the blood (Era 8 §4.2).

- Born **SR −330** (around hour 41 of 105). Twenty at **SR −310**. On 17 June SR 11 he is
  twenty in body and 341 years old.
- **His whole childhood is in Chapter 4.** The chapter runs slowly in calendar time (about a year between
  missions), so every childhood Moment of design doc §3.6 gets its own mission.
- **From Chapter 5 he is a young man who never changes.** He travels, works and can fight at his parents' side
  (Section 12.1). Every human he grew up with grows old and dies.
- His mind keeps maturing: by Chapter 9 he has the memory and patience of someone who has lived three centuries,
  in a face of twenty. Hiding three people who do not grow old becomes a thread of the era (S20, S25, S35).
- He does not look older, but he is not immortal: he can be wounded and he can die, which is why Era 5 can take
  him, and his life has an end even if nobody takes it.

His Moments on the timeline:

| Moment | SR (age) | Chapter | Where it is played |
|---|---|---|---|
| Birth and naming | −330 (0) | 4 | S12, S13, film F05 |
| First word (in elven, a language with only a few living speakers); first steps, first fall | −329 (1) | 4 | S14 |
| First friend (Oskar Fen, the boy next door) | −325 (5) | 4 | S15 |
| First time he sees the sea | −324 (6) | 4 | S16 |
| First day at school | −324 (6) | 4 | C190's mission, after T16 |
| Lost at sea, found by a pirate | −321 (9) | 4 | S17 |
| The music box (a birthday gift; his last words can recall it) | −320 (10) | 4 | C151's mission |
| First question about death (his dog Pim dies) | −318 (12) | 4 | S18 |
| Twenty: the marks on the door frame stop | −310 (20) | 4 | film F06, S19 |
| Oskar dies an old man while Aren is still twenty; Aren's sealed letter for his father goes to the Fen family | −250 | 5 | S23 |
| Chooses the sky as his life's work | −190 | 6 | S24 |
| Wants to go to war | −115 | 8 | S30 |
| Wants to fly to space; the medical that could expose him | −75 / −30 | 9 | S33, S35 |
| Sees the Visitor first, at his telescope | SR 0 | 9–10 | S38, film F14 (opens Chapter 10) |
| Follows the Visitor night after night and plots its path | SR 0–1 | 10 | V01 |
| Writes his own greeting to the Visitor (it can become one of his last words) | SR 1 | 10 | V03 |
| Measures the Visitor's course changes himself: careful, not hostile | SR 5–6 | 10 | V10 |
| Makes his own shelter plan, with a map | SR 10 | 10 | V23 |
| The last ordinary day | 14 Jun SR 11 | 10 | V25 |

### 3.3 The elves fade

At the start of Era 4 a few hundred elves live in hidden groves. By SR 0 there are a few dozen. Their decline is
not a war: their groves die as forests are cut and cities grow, and few children are born. The Era 4 Kin beats:
**Myrrwen's death** (C181, Ch1), **Elaris's warning** (C180, Ch2), **Tahl's farewell to Saelith** (C196, Ch4),
**Vaelor accepts Aren** (Ch8). The last grove (C207 Liraen, Era 5) survives into the invasion.

**Elves live at most 500 years** (design doc §2, "Lifespans"; Saelith alone is the exception). Their bodies do not
show age; when the time comes they fade in a season. An elf's name, place in the family and songs pass to an heir,
usually the nearest kin of the next generation, in the name-song rite. So the Myrrwen who dies in Chapter 1, the
Elaris of Chapter 2, the Tahl of Chapter 4 and the Vaelor of Chapter 8 are heirs of the Era 1–3 elves of those
names. They carry the old ones' songs and quarrels as their own, and Saelith calls them by the old kin words
(grandmother, brother, friend). Myrrwen's "last verse" in S03 is the last verse of the song as handed down from
heir to heir since Era 1.

### 3.4 The house

The family keeps one home that persists across centuries (design doc §3.2): the city they have lived in since
Era 3 (the house of E3-S01 in the Era 3 detail, PR #19). It stays their city until SR 11:

1. **The old house** (Chapters 1–6): the Era 3 stone house with an elven garden, where Aren is born. It burns in
   the revolution (S21) and is rebuilt.
2. **The summer island** with Ines Faro's lighthouse (C194, Chapters 4–9): where Aren sees the sea and learns to
   sail.
3. **The house on the hill** (Chapters 7–10): built above the same city, now an industrial metropolis (S26). This
   is **the home city of Era 5**, over which the antimatter explosion is centred on 17 June SR 11. In Chapter 10
   the family watches the Visitor from its roof (V01), writes greetings and argues at its kitchen table (V03, V10),
   and spends the last ordinary day here and on the shore (V25, era-5 spec beat 1). The world generator places the
   Delta coast relative to it (chronicle §1.3: on the east coast of the same continent, ~1,000 km away).

---

## 4. Discoveries

### 4.1 How discovery works in Era 4

Same engine as every era (design doc §5.5; Era 1 spec §6.2): no tech tree; each discovery is a **recipe** of
conditions, materials, needs, minds, prior ideas and chance. What changes in Era 4:

- **Institutions are minds.** Universities, learned societies, patent offices, laboratories, companies and
  state programmes count as "minds" with their own cognition, budget and curiosity. From Chapter 6 most
  discoveries come from institutions, not lone geniuses.
- **Media decide survival.** A discovery survives if it spreads. Print, then the wire, then broadcast, then the
  network raise the spread rate. An idea held by one inventor in Chapter 2 can die with them; in Chapter 9 almost
  nothing is lost, but ideas can be **locked** (patents, secrecy, classified programmes) and slowed.
- **Multiple discovery.** From Chapter 6, two places often find the same thing at once; the simulation makes
  them rivals (the war of currents, the patent race template).
- **Closures** (an idea that closes another): examples in Section 4.4.
- **Money is a need.** From Chapter 3 "profit" joins hunger, safety and belonging as a pressure that makes
  recipes fire.
- **The floor.** Chapter 10 needs certain things to exist by SR 0 (marked ⚑ below). If a run is far behind, the
  simulation raises the odds of the missing recipes and the Mission Director offers missions that help them
  (Section 5.3). The player can slow them, never stop them.

**Count.** The catalogue below lists **218 entries** in 17 fields (ideas, plus a few milestones and events such as
the climate crisis). Fields A–P are found by the simulation: their 202 entries, with alternative routes (different
materials, needs or cultures reaching the same idea), make **~380 recipes**, which is Era 4's share of the design
doc's ~1,800 (Era 4 now holds two old eras). A run sees about half of the routes and nearly all ⚑ ideas. Field Q
(16 entries) is what the world learns and builds in Chapter 10: the story spine fixes it, so it has no recipes.

Columns: **SR** = when the reference run finds it · **Recipe** = typical conditions and needs · **Needs** = prior
ideas · **Effect** = what changes in the game (verbs, missions, systems).

### 4.2 Catalogue

#### A. Print, writing and knowledge (16)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Rag paper mills | −600 | water mills + linen trade | paper (Era 3) | cheap paper; book prices −60% |
| Oil-based ink | −595 | linseed oil + soot; need for durable copies | ink | printing possible |
| **Movable type** | −590 | metalworker + coin punches + demand for books | oil ink, rag paper | verb **print**; meme spread ×3 in literate areas |
| Printing press (screw press) | −588 | wine/olive presses in the city | movable type | books in thousands |
| Printed scripture of the Immortal | −580 | a faith + a press | printing press | the myth of the Immortal fixes in one version (Section 7 S02) |
| Pamphlet | −560 | a quarrel + a press | printing press | one-sheet ideas; Provoke and Calm reach whole cities |
| Vernacular books | −550 | literacy rising | printing press | the old scholarly language declines; local languages standardise |
| Library (public) | −470 | a wealthy patron + many books | printing press | lost ideas can be recovered (Heritage missions) |
| Encyclopaedia | −310 | salons + printing + a project leader | learned society | idea loss −50% across the region |
| **Newspaper** | −280 | postal service + presses + trade news | pamphlet | Influence by media; daily public opinion indicator |
| Copyright and patents | −270 | inventors suing each other | newspaper | ideas can be **locked**; inventors earn; spread slows |
| Public school | −326 | a reformer + a city budget | vernacular books | literacy rises quickly; more minds per generation; Aren's school (T16) |
| Rotary steam press | −190 | steam engine + mass newspapers | newspaper, steam engine | penny papers; whole nations read the same story |
| Typewriter | −160 | offices + precision mechanics | — | office work; women enter offices (C239) |
| Paperback and mass literacy | −110 | rotary press + school for all | public school | ~90% literacy in industrial nations |
| Photocopy | −70 | electrostatics + offices | electricity | secrets leak more easily (spy missions) |

#### B. Faith and thought (12)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Reformation of the faith of the Immortal | −570 | a printed scripture + corruption of the clergy + a preacher | printed scripture | **schism** (Transition crisis 1, Section 5.2) |
| Religious tolerance | −510 | exhaustion after faith wars | reformation | schism resistance −40% |
| Humanism | −590 | old texts recovered + wealthy cities | vernacular books | "the person" becomes a value; patrons fund artists |
| Natural philosophy of the Immortal | −420 | a philosopher meets the Immortal (C153) | scientific method | reputation can move from "god" to "natural wonder" |
| Scepticism | −400 | contradicting reports | printing press | prophets lose power; Reveal has weaker effect |
| Social contract | −320 | a king's abuse + salons | humanism | prerequisite for revolution and constitutions |
| Human rights | −260 | revolution | social contract | abolition and suffrage recipes fire faster |
| Abolition | −250 | slave trade + public opinion + a leader (C178) | human rights, newspaper | ends legal slavery where it wins (T15) |
| Secularism | −200 | science + state | scepticism | faith of the Immortal becomes private for most |
| Evolution by selection | −173 | voyages + fossils + breeding records | inheritance | the Immortal's existence becomes a scientific question |
| Psychology | −130 | medicine + philosophy | — | grief and trauma treated (prepares C244 in Era 5) |
| Environmentalism | −62 | visible pollution + a leader (C220) | ecology | climate recipes and laws |

#### C. Mathematics and logic (10)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Algebraic notation | −580 | merchants + scholars | double-entry books | faster science recipes |
| Double-entry bookkeeping | −600 | banks + trade | — | companies, credit |
| Logarithms | −420 | astronomy + navigation tables | algebraic notation | navigation and engineering faster |
| Analytic geometry | −395 | — | algebraic notation | prerequisite for calculus |
| Calculus | −365 | physics problems + two rival minds | analytic geometry | mechanics, orbits, engineering |
| **Probability** | −380 | gambling + insurance (C186) | algebraic notation | insurance, statistics, the epidemic map |
| Statistics | −200 | censuses + states | probability | the strategic view shows reliable numbers; public health; censuses record ages (S25) |
| Non-Euclidean geometry | −200 | pure maths | calculus | prerequisite for relativity |
| Boolean logic | −185 | — | algebraic notation | prerequisite for computing |
| Theory of computation | −96 | logic + war ciphers | boolean logic | prerequisite for the electronic computer |

#### D. Navigation, geography and astronomy (14)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Magnetic compass (marine) | −585 | lodestone + sea trade | — | open-sea sailing |
| Latitude by the stars (astrolabe, quadrant) | −570 | astronomy + sailors | — | verb **sail by the stars** |
| Carrack / ocean ship | −560 | big timber + sea trade + a rich patron | compass | ocean crossings |
| Ocean crossing to the new continents | −540 | ships + a captain (C155) | carrack, latitude | new continents appear on the map; first contact (T05) |
| Circumnavigation | −512 | ocean crossing + a strait | ocean crossing | the planet is known to be round in practice; film F03 |
| World map (projection) | −490 | voyages + a mapmaker (C163) | circumnavigation | verb **map**; the strategic map opens past the horizon |
| Heliocentric model | −490 | careful observations + a heretic mind | logarithms (or not) | faith conflict (T08) |
| Telescope | −425 | glass lenses + an optician | glass (Era 3) | moons, phases; C189 sees the Silent Ship |
| Laws of planetary motion | −410 | telescope + tables | heliocentric model | orbits computable (prerequisite for spaceflight) |
| Longitude by clock | −300 | pendulum or marine chronometer + a prize | pendulum clock | safe navigation; trade +20% |
| Gravitation | −345 | calculus + planetary laws | calculus | mechanics; the Red World's orbit predicted |
| Spectroscopy | −170 | prism + chemistry | — | stars' chemistry; later exoplanets |
| Radio astronomy | −120 | radio + a curious listener (C198) | radio | **C198 Senna Vale's regular signal** (S29) |
| ⚑ Infrared and space telescopes | −40 | electronics + launchers | satellite | the two southern observatories can do what chronicle A4 needs |

#### E. Medicine and life sciences (16)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Anatomy by dissection | −490 | universities + a permissive ruler | humanism | verb **dissect**; surgery recipes |
| Blood circulation | −405 | dissection + a careful physician | anatomy | prerequisite for transfusion |
| Microscope | −380 | lens grinding | telescope | tiny creatures seen (C177) |
| **Germ theory** | −350 | microscope + an epidemic + a stubborn physician | microscope | epidemic missions can be won by sanitation (T10) |
| Inoculation (smallpox) | −310 | folk practice from another continent + a bold doctor | contact with other continents | child mortality −20% |
| Vaccination | −235 | inoculation + cowpox | inoculation | epidemics shrink; population boom |
| Inheritance (peas) | −190 | a patient breeder (C183) | probability | genetics prerequisite |
| Anaesthesia | −186 | gases (C171) + surgery | chemistry | surgery survives; field hospitals |
| Antiseptic surgery | −165 | germ theory + anaesthesia | germ theory | wounds stop killing |
| Public sanitation (sewers, clean water) | −178 | cholera + statistics + a city budget | germ theory, statistics | slums safer; city growth |
| X-rays | −137 | cathode tubes | electricity | the Immortal's bones are photographed (exposure risk) |
| Blood groups and transfusion | −130 | circulation + war | blood circulation | field medicine; Cora's line ends (C154 later descendants) |
| **Penicillin / antibiotics** | −104 | mould + laboratory luck | germ theory | death by infection −70% |
| DNA structure | −79 | X-ray crystallography + genetics | inheritance | genetics era (prepares Era 6) |
| Organ transplant | −65 | surgery + immunology | antibiotics | — |
| Genome reading | −30 | computing + DNA | DNA structure | Aren's half-elf genome could be read: the family must hide it (S35) |

#### F. Society, politics and economy (18)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Joint-stock company | −530 | ocean trade risk | double-entry books | big expeditions; colonial companies |
| Stock exchange | −490 | companies + a trading city | joint-stock company | booms and crashes (bank run template) |
| Postal service | −320 | roads + a state | — | letters; Influence at distance ×1.5 |
| Insurance | −330 | probability + shipping | probability | disasters cost less; C186's line |
| **Theory of markets** | −280 | trade + a thinker (C173) | probability | economy model visible in strategic view |
| Salon and coffeehouse | −400 | sugar/coffee trade + cities | humanism | ideas spread ×1.5 in cities; revolution recipes |
| **Constitution** | −250 | revolution + a written charter | social contract | "Legislate" works on parliaments, not kings |
| Republic | −255 | a revolution wins | constitution | C159 king's fate (T14) |
| Metric system | −240 | revolution + science | constitution | engineering and trade +10% |
| Police force | −200 | big cities | — | crime templates change |
| Trade unions | −190 | factories + misery | — | strikes (T19); C209, C240 |
| Universal suffrage | −110 | unions + abolition + a leader (C228) | human rights | elections as missions (election night template) |
| Welfare state | −87 | war + depression | universal suffrage | famine and collapse risk −50% |
| ⚑ International forum in Lake City | −85 | a world war ends | welfare state or not | the place where the powers meet (chronicle A6) |
| ⚑ Blocs and great powers | −85 | war outcome | — | the world settles into two great powers, two other great powers, a regional bloc (chronicle §1.3) |
| Decolonisation | −70 | the new continents' independence movements | human rights | many new states; Ixchela's heirs |
| Globalisation | −30 | containers + network | internet | world economy; crises spread fast |
| ⚑ Civil defence and deep shelters | −80 | the bomb + standoff | nuclear weapons | shelters exist in every big city (era-5 spec beat 1; chronicle D6) |

#### G. Energy and industry (16)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Coal mining (deep) | −260 | timber shortage + coal seams | — | energy per person ×2; mine missions |
| Coke smelting | −250 | coal + iron demand | coal mining | cheap iron |
| **Steam pump** | −245 | flooded mines + a tinkerer (C182) | coal mining | verb **run an engine** (T17) |
| Steam engine (rotary) | −225 | steam pump + precision boring | steam pump | factories anywhere |
| Factory system | −220 | steam engine + textile demand | steam engine | **industrial cities**, slums, unions; pollution starts |
| Machine tools | −210 | precision metalwork | factory system | interchangeable parts |
| Steel (converter) | −176 | cheap iron + demand for rails | coke smelting | rails, ships, guns, skyscrapers |
| Cement and concrete | −190 | lime + kilns | — | ports, dams, shelters |
| Oil drilling | −173 | lamps + seeps | — | kerosene, then fuel (C237 later) |
| **Dynamo / generator** | −160 | magnetism + steam + an inventor (C210) | electromagnetism | electric grid (T22) |
| Electric grid | −150 | dynamo + city + war of currents | dynamo | cities lit; factories electric |
| Internal combustion engine | −150 | oil + machine tools | oil drilling | cars, aeroplanes |
| Assembly line | −120 | combustion engine + demand | machine tools | cars for millions |
| Hydroelectric dam | −110 | concrete + river + grid | electric grid | rivers rerouted (reroute_water missions) |
| ⚑ Nuclear power plant | −78 | fission + grid | nuclear fission | energy per person high; accident template |
| Solar and wind power | −40 | climate crisis + electronics | environmentalism | climate crisis slowed (T33) |

#### H. Transport (12)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Postal roads and coaches | −330 | states + postal service | — | travel cuts in the Interlude |
| Canals | −270 | trade + engineering | — | heavy goods inland |
| Hot-air balloon | −250 | lighter-than-air experiments | — | first flight of people; spy balloons |
| **Railway** | −200 | steam engine + rails | steam engine, steel (later) | verb **drive a train** (T18); travel ×10 |
| Steamship | −195 | steam engine + iron hulls | steam engine | ocean crossings in days |
| Bicycle | −150 | machine tools | — | personal mobility in towns |
| Automobile | −145 | combustion engine | combustion engine | roads; cars in missions |
| **Aeroplane** | −129 | combustion engine + gliders + two stubborn minds | combustion engine | verb **fly an early aircraft** (T24) |
| Airliner | −90 | aeroplane + aluminium | aeroplane | world travel in a day |
| Jet engine | −90 | war + metallurgy | aeroplane | — |
| Container ship | −55 | ports + trade | steamship | globalisation |
| High-speed rail | −50 | electric grid + engineering | railway | — |

#### I. Communication and media (14)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Optical telegraph (semaphore towers) | −240 | war + revolution | — | first fast messages |
| **Electric telegraph** | −195 | electromagnetism + a network builder (C212) | electromagnetism | verb **send a telegraph**; Influence by wire |
| Undersea cable | −166 | telegraph + steel + a ship | electric telegraph | continents linked (T20) |
| **Photography** | −193 | silver salts + optics | chemistry | verb **take photographs**; Mystery missions can capture evidence (and lose it) |
| Telephone | −156 | electric telegraph + voice | electric telegraph | — |
| Phonograph | −155 | — | — | Saelith's songs recorded (S27) |
| Motion pictures | −137 | photography + projection | photography | C222's film about the Undying (T23) |
| **Radio** | −137 | electromagnetic waves (C213) | electromagnetism | verb **broadcast**; Influence by broadcast |
| Television | −100 | radio + electronics | radio | public screenings (chronicle A2) |
| Communication satellite | −70 | satellite + electronics | satellite | live world broadcasts |
| ⚑ **Internet** | −40 | packet networks + personal computers | computer networks | verb **post to the network**; Influence world-wide |
| Mobile phone | −35 | radio + microchips | integrated circuit | — |
| Social media | −25 | internet + phones | internet | rumours and panics spread in minutes (radio panic template) |
| ⚑ Amateur radio networks | −120 | radio + hobbyists | radio | survive the collapse: the survivor radio of Era 5 (chronicle D10, E) |

#### J. Electricity and physics (12)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Static electricity machines | −300 | salons + glass | — | wonder shows (festival template) |
| Lightning rod | −265 | storms + a scientist | static electricity | fewer fires |
| Battery | −230 | chemistry + frogs' legs | static electricity | prerequisite for telegraph |
| **Electromagnetism** | −210 | battery + compass + a careful mind | battery | dynamo, telegraph, motors |
| Electromagnetic waves | −145 | maths + experiments | electromagnetism, calculus | radio |
| Thermodynamics | −185 | steam engines | steam engine | engines efficient |
| Electron | −135 | cathode tubes | electromagnetic waves | electronics |
| **Relativity** | −127 | non-Euclidean geometry + light experiments (C224) | electromagnetic waves | E = mc²; prerequisite for nuclear physics; the FTL dream (design doc §5.7) |
| Quantum theory | −110 | spectroscopy + black-body problem | electron | transistors, lasers |
| Atomic nucleus | −111 | radioactivity | electron | fission |
| Laser | −72 | quantum theory | quantum theory | — |
| Antimatter (the positron) | −100 | cosmic rays + theory | quantum theory, relativity | **the word the survivors use in SR 16**: the Immortal's culture knows what antimatter is |

#### K. Chemistry and materials (10)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Gunpowder (improved, corned) | −590 | saltpetre + war | gunpowder (Era 3) | firearms reliable |
| Blue-burning gas | −300 | a chemist (C171) | — | gas lamps; then anaesthesia |
| Oxygen and modern chemistry | −260 | careful weighing | — | many recipes faster |
| Periodic table | −163 | chemistry + a classifier | oxygen chemistry | new elements found faster |
| Dynamite | −165 | nitroglycerine + accidents | chemistry | mines, tunnels, war |
| Synthetic dyes and plastics | −125 | coal tar + oil | oil drilling | consumer goods |
| Fertiliser from air | −120 | chemistry + hunger | chemistry | population ×2 possible (and explosives) |
| Aluminium (cheap) | −146 | electricity + bauxite | electric grid | aircraft |
| Semiconductors (purified silicon) | −85 | quantum theory + war radar | quantum theory | transistor |
| Composites and carbon fibre | −40 | plastics + aerospace | — | reusable rockets |

#### L. War (12)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Matchlock firearm | −590 | corned powder + iron tubes | gunpowder | firearms in combat |
| Flintlock pistol and musket | −400 | — | matchlock | verb **duel with firearms** |
| Star fort | −520 | cannon + engineers | — | sieges change |
| Rifled musket | −200 | machine tools | flintlock | — |
| Ironclad warship | −170 | steel + steamship | steamship | — |
| Machine gun | −150 | machine tools + cartridges | — | trenches |
| Tank | −116 | combustion engine + trenches | automobile | — |
| Military aircraft | −115 | aeroplane + war | aeroplane | air raids (S31) |
| Radar | −95 | radio + bombers | radio | — |
| Cipher machine | −100 | radio + war | radio | decode missions (T28) |
| ⚑ **Nuclear weapon** | −87 | fission + war + a state programme | nuclear fission | the bomb (T29); the standoff (T30); the Shield of SR 7 is possible |
| ⚑ Ballistic missile | −75 | rocket + nuclear weapon | rocket | the standoff; then launchers |

#### M. Flight and space (14)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Liquid-fuel rocket (3 m test) | −106 | combustion + a dreamer (C231) | thermodynamics | Spacecraft Bible §5.2 milestone 1 |
| Large rocket (V-2 class, 14 m) | −88 | war + rocket | liquid-fuel rocket | reaches space on a vertical shot (Bible §5.2 milestone 2) |
| ⚑ **Satellite** | −75 | ballistic missile + a state programme | ballistic missile | verb **launch**; film F12 |
| Crewed orbital flight | −71 | satellite + capsule | satellite | — |
| Moon landing | −63 | crewed orbit + a race (C296) | crewed orbital flight | film F13 |
| Space station | −50 | crewed orbit | — | — |
| Planetary probes (flybys) | −70 | launchers + navigation | satellite | the Red World and Cloud World photographed |
| ⚑ **Red World orbiters** | −58 | planetary probes | planetary probes | "the probes already orbiting it" (chronicle A8) |
| ⚑ **Red World landers and rovers** | −56 | orbiters + landing tech | Red World orbiters | Contact-1's hardware heritage (chronicle A9) |
| GPS-type navigation | −40 | satellites + clocks | satellite | — |
| ⚑ Spaceport on the Launch Coast | −75 | low-latitude coast + a programme | satellite | the place Contact-1 launches from (chronicle B5) |
| Reusable booster | −15 | composites + private money (C297) | satellite, composites | launch cost ÷10 (Bible §5.3) |
| ⚑ Red World survey orbiter (high-resolution) | −10 | reusable launchers | Red World orbiters | takes the close images of SR 2 (chronicle B1) |
| ⚑ Contact-1 (orbiter, lander, rover) in development | −2 | a consortium led from the western continent | Red World landers | chronicle A9 |

#### N. Computing and electronics (12)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Mechanical calculator | −390 | gears + tax offices | — | — |
| Punched cards (looms) | −230 | textile factories | factory system | prerequisite for programmable engines |
| **Analytic engine** | −190 (lost) / −100 | punched cards + a visionary (C211) | punched cards, boolean logic | first programmable machine; often lost and rediscovered (save_the_lost_idea) |
| Vacuum tube | −120 | electron + glass | electron | radio, early computers |
| **Electronic computer** | −88 | war ciphers + tubes | theory of computation | verb **program**; cipher cracking |
| Transistor | −85 | semiconductors | semiconductors | electronics small |
| Integrated circuit | −74 | transistor + space race | transistor | computers in rockets |
| Personal computer | −55 | microprocessor + a company (C238) | integrated circuit | — |
| Computer networks | −63 | defence + universities | integrated circuit | prerequisite for the internet |
| Search engines | −34 | internet + statistics | internet | the archive of the Immortal becomes findable (S36) |
| Smartphones | −25 | phones + internet | mobile phone | the strategic view's era interface (Section 12) |
| Early machine learning | −10 | big data + computers | — | prepares Era 6 (no AI person before the invasion) |

#### O. Environment and climate (6)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Ecology | −120 | naturalists + extinctions | evolution by selection | — |
| Greenhouse effect (theory) | −136 | spectroscopy + a meteorologist | spectroscopy | — |
| Climate measurement | −75 | satellites + statistics | satellite | the warming becomes visible (C236) |
| Ozone treaty | −45 | a measured hole + a treaty | climate measurement | shows the world can agree |
| ⚑ Climate crisis (event, not idea) | −30 | CO₂ from coal and oil above the threshold | — | Transition crisis 2 (Section 5.2) |
| Climate agreements | −17 | crisis + forum | international forum | climate missions (T33) |

#### P. Arts and culture (8)

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| Linear perspective | −595 | painters + geometry | — | Mireille's line (portrait S28) |
| Opera | −430 | music + theatres | — | — |
| The novel | −390 | print + literacy | vernacular books | memes spread by stories |
| Symphony | −280 | orchestras + patrons | — | C191's symphony with Saelith's song |
| Museum | −270 | collections + revolution | — | Heritage missions; the Era 1 painting is exhibited (S06) |
| Recorded music | −155 | phonograph | phonograph | — |
| Cinema as art | −120 | motion pictures | motion pictures | — |
| Network culture | −20 | internet | internet | memes mutate fastest in history |

#### Q. The Visitor years (16, fixed by the story spine)

Not recipes: each is learned or built in every run, on the chronicle's date, and written into the Chronicle that
Era 5 carries on. *SR* is the chronicle's date; *Recipe* says which beats bring it.

| Idea | SR | Recipe | Needs | Effect |
|---|---|---|---|---|
| The Visitor's track: an interstellar object whose brightness is its braking fusion plume pointing at Home (Spacecraft Bible §5.8) | 0 | chronicle A1–A4 | infrared and space telescopes, internet | F14, V01; opens the sky layer on the strategic map |
| Engineered: controlled, repeated course changes | 1 | A5 | the Visitor's track | V02's opening scene; the Lake City talks |
| Shared tracking and disclosure (nobody may speak for Home) | 1 | A6 | international forum in Lake City | V02; the alliances the Immortal builds there |
| **Contact-1**: the qualified orbiter, lander and short-range rover reused | 2–3 | A9, B4, B5 | Contact-1 in development, spaceport on the Launch Coast, Red World survey orbiter | V04, V05 |
| Autonomous landing under light delay | 4 | B8 | Contact-1 | V06: the landing can only be watched |
| The rover's automatic stop rule | 3–4 | B6, B10 | Contact-1 | V07: the stop fires before Home's approval arrives |
| A machine on the Red World repeats a light sequence: interaction, no meaning | 4 | B9 | Contact-1 | F15; the light-signal verb, used again with Era 5's plaques |
| Purchase limits on water, fuel and long-life food | 5 | C4 | — | V08 |
| Nuclear interception fails in vacuum: no blast wave, and a craft that turns in the last hours escapes | 6, 11 | C7, C8, D8 | nuclear weapon, ballistic missile | V10's closing scene; the interceptor's failure in V25 |
| Exclusion zone and escorted access | 6 | C9–C12 | — | V11 |
| The contact array: lights, loudspeakers and transmitters repeating radio sequences | 6 | C13 | — | V12; nothing answers |
| Landed craft have striking limbs and can be destroyed by conventional force | 6 | C15–C17 | — | V13–V15 |
| Combined air and ground assault | 6 | C22 | — | V19–V21: the only alien craft humans destroy before the explosion |
| Surface machines destroy anything that approaches: the rovers and landers of Contact-1, -2 and -3 | 7–10 | C23, C26, D1 | Contact-1 | V22's and V23's opening scenes; no human instrument is left near the Carrier |
| **Shield**: nuclear interceptors in space, after treaty withdrawals | 7–11 | C24, C28 | nuclear weapon, satellite | V22; fails on 14 June SR 11 (V25) |
| The shelter programme: tunnels, pumps, stored food, short-wave links, admissions | 5–11 | C5, C24, D3, D6 | civil defence and deep shelters, amateur radio networks | V22–V24; how many shelters exist depends on V22 |

**Total: 16 + 12 + 10 + 14 + 16 + 18 + 16 + 12 + 14 + 12 + 10 + 12 + 14 + 12 + 6 + 8 = 202 entries found by the
simulation, plus the 16 of field Q = 218.** The ⚑ rows are the floor that Chapter 10 needs on SR 0 (Section 13).

### 4.3 Recipes that come from the player

The Immortal can still **Teach** and **Inspire** (design doc §5.3), but in Era 4 the cost rises with what the
culture already believes about the Immortal: in a secular, scientific culture Inspire works through *funding and
argument* (Fund an inventor, publish), not visions. A run where the Immortal is still worshipped as a god in
Chapter 7 gets cheap Inspire but slow science (scepticism and secularism recipes resist).

### 4.4 Closures and forks (examples)

| If the culture… | then… |
|---|---|
| burns the heliocentric books (T08 lost) | telescope findings spread 50% slower for 100 years |
| bans dissection | anatomy routes through another continent; medicine late by ~40 years |
| keeps slavery past SR −150 | industry grows but revolt and war risk stay high; universal suffrage late |
| sacralises the Immortal's body | Cora Lindqvist's line is closed; the genome-reading crisis (S35) never happens |
| picks direct current in the war of currents | grids stay local longer; radio and electronics unaffected |
| keeps the analytic engine secret (C211 lost) | the electronic computer arrives only with war ciphers |
| a great power wins the bomb race alone | no standoff (T30 replaced by an occupation chain); the Lake City forum is weaker |
| locks the network behind patents (T32 lost) | the internet is several company networks; social media later; Chapter 10's bulletins come by television instead |

---

## 5. Thresholds, crises and the end of the era

### 5.1 The end of the era: when and why the Visitor comes

Era 4 ends on **16 June SR 11**, after the last ordinary day. Its last chapter, "The Visitor", begins on
**15 September SR 0**, the night the Visitor is first seen, and plays the chronicle's eleven years before the
explosion (Section 7, Chapter 10). That date is set by the story, not by technology: **SR 0 comes 310 years after
Aren stops ageing** (SR −310 in the reference run; the reason is below). By SR 0 the world must have crossed four
thresholds (design doc §4.3); the floor (Section 5.3) makes sure it does.

| Threshold | Value | Typical SR |
|---|---|---|
| Information reach | a network reaches most people on the planet | −20 |
| Orbital launch | reliable launches from a spaceport, including Red World probes | −58 |
| Energy per person | ~20× the Era 3 value | −40 |
| World forum | an international body where the powers meet (Lake City) | −85 |

**Why the Visitor comes, and why then.** The videos never say. On 2026-12-16 Riccardo asked for a reason other
than the first proposal (that launching toward the Red World draws the Hollow), and later the same day removed the
"walker made by the planet" origin the first answer was built on. This is the reason now, matching Era 8 (PR #20,
§4.2: the Immortal became immortal through **another civilization's technology** that they somehow obtained,
kept alive by their **wish to discover the universe**, and working on them from a distance, as Riccardo said on
2026-12-22 and 2026-12-23; the Hollow are
**collectors**):

- **The Hollow collect.** Their own lives are short (about two centuries), and every life they know ends before
  five; they keep what outlasts them (roster C201: "collectors of anomalies").
- **The Watcher** (C050 in Era 1, C386 when it is found in Era 8), their scout probe, has watched the Immortal since
  the first fire. For thousands of years it logged a being who does not age as one curiosity among thousands, not
  worth a voyage.
- **What changed was Aren.** On his twentieth birthday (S19, SR −310) the undying one's son stopped growing. The
  Watcher took it for the gift passing to a child: a line of undying beings, the greatest prize a collector could
  want. That night a moving star above the island flashes once and goes dark: its report. It was wrong. Aren looks
  twenty because of his mother's blood; he is mortal and his life ends by 500 years.
- **Three centuries to answer.** A report at the speed of light, then a machine crossing the dark between the
  stars: the Hollow's answer is the Visitor, seen on SR 0. The regular signal Senna Vale hears in SR −120 (S29) is
  traffic to the Watcher on the way (Era 8, clue P3).
- **Why the bomb falls on the family's city.** A body that cannot be held or killed cannot be collected. The
  antimatter device of SR 11 is centred on the home city to take everything around the undying one that could die,
  so that, with nothing left on Home, it would come to the Hollow. The Immortal survives because the alien technology
  that holds them from another world, far away, rebuilds them; Saelith and Aren do not.
- **The Hollow's own tragedy.** By killing Saelith and Aren they give the Immortal the reason to look for the Loom,
  the one machine that gives back what the Hollow take (Era 8).
- **Who knows.** Nobody on Home, in Eras 4–5. The player only feels it in the mystery thread (the flash on Aren's
  birthday; the Man in Grey, a machine walking for the Watcher, asking him "when did you stop growing?" in S22)
  and learns it in Era 8 from the Watcher's log (E8-M05) and the Matriarch (E8-M41).

### 5.2 Transition crises

Era 4 has two, because it holds two old eras, and then the Visitor:

1. **Revolution / reformation (Chapters 1 and 5).** The printed scripture splits the faith (T02), then the
   social contract splits the crown (T13–T14). The player chooses where to stand. Possible outcomes: a reformed
   faith and a constitutional monarchy; a republic; a restored king and a long tyranny; or a split into many
   states. Every outcome reaches Chapter 6; they change who builds the factories and who owns them.
2. **Climate and resource crisis (Chapter 9).** Warming, oil peaking, cities on the sea threatened (C247).
   Outcomes: a managed transition (T33 won), a chaotic one (climate refugees, wars), or denial (C237 wins). The
   crisis is still running on SR 0; the invasion overtakes it.
3. **First contact (Chapter 10).** Not a crisis the player can win: its events and dates are the chronicle's, and
   it ends with the interceptor's failure and, in Era 5's opening films, the explosion. The player shapes how it
   is lived: who speaks in Lake City (V02), the family's line on striking first (V10), the homesteads near the zone
   (V17–V18), where the workers go between Shield and the shelters (V22), and where the Immortal stands on 17 June
   (V25).

### 5.3 Falling behind and dark ages

Design doc §7 allows a civilization to fall back an era. In Era 4 that becomes a **dark age chapter**, not a fall
to Era 3: a war or a plague can throw a region back decades. Because Chapter 10 is a fixed story spine with
2030s technology, the run has a **floor**: if by play hour 85 any ⚑ idea is missing, its recipe odds rise each year and
the Mission Director offers missions that lead to it. The player can delay but not prevent the floor. SR 0 never
moves (Section 5.1): a very slow run gets its last ⚑ ideas in a rush in the final decades, never less technology.

### 5.4 Going faster

A player who pushes science hard reaches the thresholds earlier. Then Chapter 9 is longer in calendar time (the
simulation spends the spare years in the network age), never shorter in play hours, and Chapter 10 does not move:
the era keeps its 105 hours.

---

## 6. Missions in story mode: budget and structure

**Riccardo, 2026-12-08: the 500+ hours are story mode.** For Era 4 this means: its ~308 missions are played in
story mode, in an order the Mission Director chooses from the simulation (05-missions §6); Chapter 10 follows the
chronicle's order. Nothing is "side content" you need a second run for. What differs between missions is only
*where they come from*:

| Kind | Count | What | Detailed in |
|---|---|---|---|
| **Main story** | 38 | The Immortal, Saelith, Aren, the elves, the mystery. Always offered, in a fixed order within the era | §7 |
| **Era turning points** | 34 | Discoveries, wonders, revolutions, wars, the crises. Always offered; their order follows the simulation | §8 |
| **The Visitor (Chapter 10)** | 25 | The chronicle's spine A1–D8: 9 family missions (♥) and 16 invasion turning points, in the chronicle's order | §7, Chapter 10 |
| **Character missions** | ~80 | One per named character in Era 4's cast (Section 10). Most cast members always appear in story mode; ~15 are conditional and are replaced by a twin character when their conditions fail | §10 |
| **Chapter missions** | ~131 | Built from the simulation by the Mission Director with Era 4 templates, set in the real places and people of the run (~3 of them in Chapter 10) | §11 |
| **Films** | 16 | ~66 minutes in total | §9 |
| **Total** | **~308 missions + 16 films ≈ 105 hours** | average ~20 minutes per mission | |

**How much is story mode.** `05-missions.md` §3 counts story mode as about 90% of each era: here about 95 of the
105 hours. The other ~30 missions are ones a run may not offer: conditional character missions whose twin is not
used, chapter missions the run's situations do not produce, and V02 if the Immortal skips the talks.

Missions are about 3 per play hour, so each chapter of Section 2 holds roughly: Ch1 33 · Ch2 39 · Ch3 42 ·
Ch4 36 · Ch5 21 · Ch6 24 · Ch7 21 · Ch8 24 · Ch9 45 · Ch10 28 (≈ 313, rounded to ~308 after films).

Counts above replace the old Era 4 row of 05-missions §3 (story 30 · characters 75 · turning points 20 ·
systemic ~97). If the missions thread changes the per-era budget for the new story-mode rule, the counts here
scale with it; the lists in §7–§8 stay the same.

**Notation in the tables below.** *Shape* = archetype · mode · verb (05-missions §4, `data/missions/archetypes.json`).
*Min* = design budget in minutes (travel + play + talk + scene), always ≤ 25. *Lead* = character id. ★ = a mission
that cannot fail (fixed story): how it is played changes what follows, never that it happens. ♥ (Chapter 10) = a
family mission of the main story; Chapter 10's other missions are invasion turning points.

---

## 7. Main story missions (38) and Chapter 10, The Visitor (25)

### Chapter 1 — The Printed Word

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S01 | **A Morning in the Old House** | −600 | C001 | family_day · explore · read | 18 | — | Era 4 opens at home. Saelith wakes the Immortal with a strange thing bought at the market: a printed page. Walk the city with her, see the first press, learn that their story is in it. Teaches the era's new interface (Section 12). |
| S02 | **The Book of the Undying** | −580 | C157 | retell_the_myth · talk · edit | 22 | Saelith's verses are better than the priests' | Mathis Grau will print the scripture of the Immortal. Which version? The player edits the myth (keep the miracles, tell the truth, or refuse to be printed). The chosen version becomes the fixed text the reformation will fight over. |
| S03 | **Myrrwen's Last Verse** ★ | −560 | C181 | journey_together · explore · sing | 24 | the grove is smaller than last time, and the path is a road now | Saelith and the Immortal travel to the hidden grove. Myrrwen is dying. She gives Saelith the final verse of the song of the man who does not age. Film F02 follows. |

### Chapter 2 — Sails and Stars

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S04 | **Elaris at the Harbour** | −530 | C180 | her_request · talk · persuade | 20 | Elaris is not here to warn them: she is here to say goodbye | The last elven envoy brings the news: the elves are dying, no child has been born in the groves in a hundred years. Saelith asks the Immortal to sail with the first ocean expedition to look for elves beyond the sea. |
| S05 | **Past the Edge of the Map** | −525 | C001 | journey_together · explore · sail by the stars | 23 | in the new land, people tell of a "pale woman with pointed ears" who lived with them long ago | Aboard Admiral Hesketh's ship. Night navigation with Saelith, a storm, landfall. The search for elves finds only a grave and a story: an elf came here and died alone. |
| S06 | **The Painted Cave** | −470 | C197 | the_immortal_trace · explore · excavate | 21 | beside the Immortal, the painting shows a moving star | Benedikt Orr finds Muun's Era 1 cave painting of the Immortal. Help him dig, or hide it. The Watcher's glint, painted by a hominid, is the first clue of the mystery thread in this era. |

### Chapter 3 — The Age of Reason

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S07 | **Blood Under Glass** | −375 | C154 | experiment · craft · observe (microscope) | 20 | your cells do not divide like everyone else's: they repair | Cora Lindqvist asks for the Immortal's blood. Give it (science takes the Immortal seriously; risk later), refuse, or swap it. Under her microscope the player sees their own cells. |
| S08 | **Can You Die?** | −360 | C175 | duel · action · duel with firearms | 18 | the second at Hale's side is Hugo Brem, the spymaster, taking notes | Corvin Hale is paid to find out. A flintlock duel at dawn: let him shoot, outshoot him, or let Saelith end it from the trees. Whatever happens, someone now knows the Immortal walks away from a fatal wound. |
| S09 | **Quarrel by the Sea** ★ | −345 | C001 | quarrel_and_repair · talk · reconcile | 22 | Saelith reveals she has waited centuries for him to be ready | Saelith wants a child before her people are gone. The Immortal's fears (a child who may die, a child who may be hunted) against her hope. The quarrel can go badly, but it always ends with both choosing to try (fixed). How it ends sets Bond values and a line Aren will one day hear. Since Myrrwen's funeral (F02) the grove has sung again, the sign the elders asked for in Era 3 (E3-S27). |

### Chapter 4 — Aren

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S10 | **The Cradle** | −335 | C001 | gift · craft · carve | 19 | Saelith already made one, centuries ago, and kept it hidden | Saelith is pregnant. The Immortal carves a cradle (crafting with real woodworking). When it is done she shows the one she made in Era 3 "in case". Both go in the nursery. |
| S11 | **Fourteen Months** | −332 | C152 | heal_the_sick · craft · prepare remedy | 22 | the herb Ilse needs grows only in Vaelor's grove, and Vaelor brings it himself | An elven pregnancy lasts 14 months and a half-human one is dangerous. The midwife Ilse Marrow needs an elven herb. The search ends with Vaelor at the door: the first crack in his distrust. |
| S12 | **Born at Night** ★ | −330 | C152 | endure_the_night · action · protect | 21 | Hugo Brem's men are outside, sent to take the child | The birth during a storm. Inside, Ilse and Saelith; outside, the Immortal keeps the house: shutters, fire, a flooded street, and the spymaster's men. Ends on Aren's first cry. Film F05 follows. |
| S13 | **A Name** ★ | −330 | C196 | festival · talk · name | 18 | Tahl comes, holds the baby, and finally lets Saelith go | The naming rite. **The player names the son** (default Aren) and sees his face for the first time (design doc §9.8, inheritance; re-roll once). Tahl returns, sees Aren and leaves for good. |
| S14 | **First Word** | −329 | C001 | family_day · talk · play with your son | 16 | his first word is elven: a language almost nobody speaks | A year later. A day of play: first steps, a first fall, and a first word in Saelith's language. Saelith cries; she knows what it means for the song to live. |
| S15 | **Oskar** | −325 | C169 | shared_task · action · build | 17 | Oskar has noticed that Aren's mother never gets older, and asks if Aren will be the same | Aren's first friend: Oskar Fen, the boy next door, the same age. A day building a raft together. The two boys will grow up side by side for fifteen years. |
| S16 | **The Sea** ★ | −324 | C195 | journey_together · explore · sail | 21 | at night the water glows in one spot, far out, and does not move with the waves | The family buys a summer house on Ines Faro's lighthouse island, away from the capital and its spies. Aren sees the sea for the first time and old Jory teaches him to sail. Saelith wanted to see the sea in Era 1: now she watches her son see it. The glow far out is the thing under the sea (C200). |
| S17 | **Overboard** | −321 | C187 | lost_person · explore · search at sea | 23 | Tamsin Grey, the pirate captain, found him first and wants to bargain | A squall off the island; nine-year-old Aren's little boat is gone. Search the reefs and the sea lanes by sail. He is aboard a pirate ship, safe and delighted. Bargain, fight, or let Saelith charm the captain. |
| S18 | **Where Did Pim Go?** ★ | −318 | C170 | memorial · talk · bury | 18 | Aren asks whether his mother and father will die too, and waits for the truth | Pim, the dog who grew up with him, dies old. Aren's first question about death. What the Immortal answers is kept and can come back in Aren's last words (era-5 spec §4). Film F06 follows. |
| S19 | **Twenty** ★ | −310 | C002 | festival · explore · celebrate | 18 | Saelith marks his height on the door frame, as on every birthday: the new mark lies exactly on last year's | Aren's twentieth birthday on the island, with Oskar and half the village. Saelith and the Immortal understand before he does: he has stopped growing and will look twenty for the rest of his life, like her. That night he asks his mother what it is like to watch everyone else grow old. Above the island a moving star flashes once and goes dark: the Watcher's report, a collector's mistake (Section 5.1). |

### Chapter 5 — Barricades

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S20 | **The Pamphlet** | −290 | C172 | who_did_it · explore · investigate | 20 | Ash's source is Hugo Brem, and Brem has two sketches of Aren made twenty years apart, with the same face | Leopold Ash prints "The Undying Among Us": not one person who does not age, but a family of three. Find his press and his source. The family's secret is now public in the capital. |
| S21 | **The Night of the Mob** | −270 | C161 | escape_the_hazard · action · flee | 22 | Sister Odile hides them in the convent: the people they are fleeing are her congregation | The revolution starts and a crowd comes for "the demons who do not age". Aren carries the neighbours' children; over rooftops and barricades to the convent. The old house burns. |
| S22 | **The Man in Grey** | −255 | C199 | hidden_enemy · stealth · tail | 22 | he walks into a dead-end alley and is not there | A stranger stops Aren in the park with strange questions: when did you stop growing, does your father sleep, do you dream. Follow him through the city. He leaves only a sliver of grey metal that matches nothing on Home. |
| S23 | **Why Does Everyone Leave?** ★ | −250 | C169 | memorial · talk · keep vigil | 19 | Oskar asks Aren to write a letter for his father "for the day you are not there", and promises the Fens will keep it | Oskar Fen is 80 and dying; Aren, who still looks twenty, sits with the old man who was the boy on the raft. It is the day Aren understands what being like his mother means. His sealed letter starts the Fen family's tradition; it is read only at the resurrection (Era 8). |

### Chapter 6 — Steam and Iron

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S24 | **A Trade for Ever** | −190 | C002 | apprentice · talk · try a trade | 21 | after the shipyard, the railway works and the telegraph office, Aren picks none of them: he wants the observatory | Twenty in body for centuries to come, Aren needs a life's work. Spend a day trying trades with him: Agatha Strand's shipyard, the first railway, Joaquín Ruiz's telegraph office. The player can push him toward any of them; the sky stays his passion either way. From now on he is an astronomer and instrument maker. |
| S25 | **Papers** | −175 | C001 | outsider_in · stealth · forge papers | 20 | the clerk who catches the forgery offers to help: his great-grandmother was Ilse Marrow's apprentice and told him about the baby born in the storm | The first full census records everyone's age, and three people who never age cannot appear on it as they are. Forge papers so that Aren becomes "his own son" and the Immortal "his own grandson", and get them past the census office. |

### Chapter 7 — Lightning in the Wires

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S26 | **The House on the Hill** ★ | −155 | C001 | found_a_place · strategy · choose and build | 22 | the foundations hit a stone carved with elven letters | The old city has become an industrial metropolis. The family builds a new house on the hill above it: choose the place and build. They will live here until SR 11 (Era 5's beat 1 is played in this house). The elven stone shows that elves lived here first. |
| S27 | **Her Voice on Wax** | −150 | C191 | save_the_lost_idea · talk · record | 18 | Lorcan Wyse wants the song for a symphony; Saelith wants it to stay elven | Record Saelith singing the elven songs on a phonograph before they are lost; Aren builds the recording horn. Who may use them? The recording exists in every run; who owns it changes Era 6's archive. |
| S28 | **Portrait** | −140 | C176 | gift · craft · pose | 17 | Saelith asks to be painted "the way you'll remember me" | Mireille paints the three of them: three faces that will look the same in a hundred years. The painting survives to Era 8 (C176). |
| S29 | **Static** | −120 | C198 | decode · craft · listen | 22 | the signal stops the night Senna publishes | Senna Vale hears a regular signal from the sky; Aren builds her a better receiver from Sofia Brandt-Lehr's design. Decode its rhythm together. She is ridiculed; the signal does not come back. No proof survives. Film F10 follows and opens Chapter 8. |

### Chapter 8 — The World Wars

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S30 | **Aren Enlists** | −115 | C002 | quarrel_and_repair · talk · mediate | 21 | the recruiting officer is Oskar Fen's grandson, and he still keeps Aren's sealed letter | War. Aren, twenty in body and 215 years old, wants to volunteer as a field engineer; Saelith forbids it. Side with one of them or find a third way (he serves in the field hospital where his mother nurses). If he goes, he comes back with a scar he carries to the end: the story never lets him die before Era 5. |
| S31 | **The Shelter Under the Hill** ★ | −95 | C001 | disaster_relief · action · lead to shelter | 23 | Saelith refuses to go down while there are wounded in the street, and Aren runs back out for her | The first air raid on the home city. Get the neighbours into the shelter under the hill. Saelith stays out with the wounded; Aren goes after her. The Immortal must choose whom to follow. (Era 5's beat 1 echoes this mission.) |
| S32 | **The Last Grove** | −90 | C003 | pilgrimage · explore · sing | 20 | Vaelor kneels and calls Aren "nephew" in the old tongue | Saelith takes Aren to the last grove to learn the songs. Vaelor, who has distrusted the Immortal since Era 1, accepts him. |

### Chapter 9 — Orbit and the Network

| Id | Title | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|
| S33 | **A Moving Star** | −75 | C002 | family_day · explore · stargaze | 16 | two moving stars cross the sky, and only one is ours | The first satellite crosses the night sky; the family watches from the roof. Aren, the astronomer, decides he will fly one day. The Immortal sees a second, fainter moving light: the Watcher. |
| S34 | **Grey Dust** | −63 | C002 | festival · talk · tell stories | 15 | a little girl asks Aren why he looks like the young man in her great-grandmother's wedding photo | The Moon landing on every screen; a street party. Aren looks like any student in the crowd, but he is the only one there who remembers horses in the streets, and the children want his stories. |
| S35 | **Read Me** | −30 | C002 | hidden_enemy · stealth · erase records | 22 | Cora Lindqvist's notes from S07 were in an archive all along | Aren applies to the astronaut corps. The medical now includes genome reading, and a half-elf genome would expose him and his mother. Erase the family's traces from hospital and school archives before the result is read, or help Aren withdraw. |
| S36 | **The Archive of Us** | −20 | C001 | archive_rescue · strategy · upload | 19 | Aren uploads the elven songs publicly: the elves' secret is out, and Saelith is glad | The family decides what of their centuries goes into the network: letters, photos, the portrait, the song recording. What is saved becomes the archive Hana Weiss (C267) keeps in later eras. |
| S37 | **Under the Sea Light** | −8 | C200 | ruin_dive · explore · dive | 24 | it is empty, its ports open toward the sky, and the mud says it left very recently | With a research submersible, the Immortal and Aren reach the glow Aren first saw from the island as a boy (S16). A hollow craft, not made by any people of Home, abandoned. Nobody will believe the footage. |
| S38 | **The Last Summer** ★ | SR 0 | C002 | journey_together · explore · sail | 20 | on the night of 15 September Aren, at his telescope, sees a bright new star first | A summer on the island, the three of them, sailing and swimming. Chapter 9's last mission ends on the night the Visitor is seen; film F14 (chronicle A1) opens Chapter 10. |

### Chapter 10 — The Visitor

Riccardo, 2026-12-16: the eleven years before the explosion are played at the end of Era 4. This chapter is the
invasion chronicle's spine A1–D8 (`docs/story/invasion-chronicle.md`, Chapters A–D), from 15 September SR 0 to
14 June SR 11, with 2030s technology. Its events and dates are fixed, so nothing is marked ★: every mission
happens, and how it is played changes what follows (alliances, who is helped, the shelters, the last call and
Aren's last words in Era 5's film F02). ♥ = a family mission of the main story; the others are invasion turning
points. Film F14 opens the chapter, F15 follows V06 and F16 follows V10 (Section 9). The chronicle's scenes are
played inside missions: A5, B1, B5, C2, C8, C22, C23, D1 and D5 open or close one (column *Beat* gives the
mission's own beat), and C7 is V10 itself. The other beats of Chapters A–D are news bulletins and world events
between missions.

The data is in `data/missions/era4-the-visitor.json` (ids E4-V01–E4-V25, films E4-F14–E4-F16), checked with
`tools/missions/check_missions.py`: 25 missions and 3 films, ~9.6 hours, every rule passes. These missions were
first written for the Era 5 detail (PR #14) and moved here; Lead names without an id are provisional (Section 10).

| Id | Beat | Title | Date | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|---|
| V01 | A4 | **Brighter Than It Should Be** ♥ | Oct SR 0 – Jun SR 1 | C002 | field_observation · explore · plot a track | 20 | the dot leaves the line Aren drew: it has changed course | Aren is an astronomer and instrument maker. With him, follow the Visitor night after night on the telescope he built and on the live feeds, and plot its path on paper. Teaches the era's screens, feeds and the strategic map. |
| V02 | A6 | **Who Speaks for Home** | 12 Jul SR 1 | — | peace_talks · talk · broker | 24 | the deal holds only because nobody is allowed to speak for Home | Opens with a scene (chronicle A5): repeated, controlled course changes prove the Visitor is engineered; crowds outside the southern observatories. In Lake City the governments agree to share tracking and to disclose any reply, but not on who speaks. The Immortal can attend as an adviser, a journalist or a volunteer translator; the outcome is fixed, the alliances it builds are not. *Optional: the Immortal can skip the talks.* |
| V03 | A7 | **A Greeting from Aren** ♥ | Aug–Nov SR 1 | C002 | family_day · talk · write a greeting | 19 | Saelith adds a line in her own language that nobody else can read | Schools and groups send thousands of greetings to the Visitor. Aren, who has lived three centuries in a body of twenty, helps a class write theirs and then writes his own. What he writes is stored and can become one of his last words on 17 June SR 11. |
| V04 | A9 | **Contact-1** | Mar–Jun SR 2 | Dr. Wren Aldous | inventor_patron · strategy · fund | 21 | to launch next year the rover's range is cut and instruments are removed | Compressed time: help the consortium turn the Red World mission in development since SR -2 (T34) into Contact-1 (reuse the qualified orbiter, lander and short-range rover). The choice is fixed; how many allies and engineers the Immortal brings is not. |
| V05 | B4 | **Outside the Working Area** | May–Jun SR 3 | Dr. Wren Aldous | scout_unknown_land · explore · survey images | 24 | the ridge you reject is the one where fresh tracks appear a month later | Opens with a scene (B1): the Visitor's arrival burn binds it to the Red World and a survey orbiter returns close images. Study orbiter images of the Red World with the team and pick Contact-1's landing site outside the visitors' working area. Scientists want closer, engineers want room to stop. Closes with a scene (B5): Contact-1 launches from the Launch Coast. |
| V06 | B8 | **Seven Minutes Late** | 21–25 Jan SR 4 | — | keep_the_flame · explore · monitor telemetry | 21 | you can only watch: the landing ran by itself minutes before the signal reached you | The landing night at mission control. Light delay makes live control impossible: read the telemetry as it arrives, then release the rover on 25 Jan SR 4. |
| V07 | B10 | **The Machine Moves** | 23 Jul SR 4 | Dr. Wren Aldous | decode · craft · compare frames | 21 | the automatic stop fires before Home's approval arrives | Frame by frame, work out whether the surface machine followed the rover or something else. The rover withdraws; there is no collision and no answer. |
| V08 | C4 | **Purchase Limits** ♥ | Sep–Oct SR 5 | C001 | hunger_run · explore · queue and barter | 23 | a neighbour without a car asks for your place in the line | Opens with a scene (C2): a new craft from the Carrier is heading for Home, encounter expected in January. Shortages in the home city. With Saelith, gather water, fuel and long-life food under the new purchase limits, and decide what to share. |
| V09 | C6 | **Those Who Stay at Home** ♥ | 26 Nov SR 5 | C001 | shared_task · talk · register | 22 | an old man refuses to be registered: he will not leave his garden | Saelith volunteers to register people who need help and are left out of hospital transport. Work beside her, door to door. |
| V10 | C7 | **Strike First?** ♥ | Dec SR 5 – Jan SR 6 | C001 | schism · talk · argue | 22 | Aren has measured its course changes himself: they are careful, not hostile | Two great powers back nuclear interception; two refuse. The argument reaches the family table. Saelith wants contact, not war. The player's line here colours the rest of the chapter and the last call. Closes with a scene (C8): the craft changes course in the last hours and survives the nuclear detonations. |
| V11 | C11 | **Escorted Access** | 26 Feb SR 6 | Elder Marrin | escort · action · escort | 23 | the elder stops at a site that is not on the permit | Traditional owners and local councils have won escorted access to essential sites inside the exclusion zone. Escort Elder Marrin's party in and out while the cordon watches. |
| V12 | C13 | **Lights and Loudspeakers** | Mar SR 6 | — | first_contact · stealth · deploy array | 23 | nothing answers; a technician starts singing into the speakers | Drive robotic vehicles past the cordon to place lights, loudspeakers and transmitters that repeat radio sequences. There is no response. |
| V13 | C15 | **Hold the Cordon** | Apr SR 6 | — | raid_defense · strategy · hold the line | 23 | the damaged section keeps working inside | The first conventional strike on the landed vessel. The Immortal holds a cordon sector while the strike goes in, then reports what the damage images show. |
| V14 | C16 | **The Second Camera** | May SR 6 | — | archive_rescue · action · recover footage | 23 | the footage shows the striking limb, frame by frame | A remote inspection vehicle was destroyed near the damaged section. Get to the second camera and bring its recording out before the craft moves again. |
| V15 | C17 | **Marked for the Aircraft** | Jun–Jul SR 6 | — | ambush · stealth · designate targets | 23 | the panels come off, but the fires go out on their own | The second assault, with aircraft. Crawl close enough to mark the hull panels for the strike, and get out before it lands. |
| V16 | C18 | **Spring Town Clinic** ♥ | 11 Jul SR 6 | C001 | heal_the_sick · craft · triage | 23 | Saelith is treating a soldier who fired on the craft, and tells you why she came anyway | Medical teams treat people hurt in the operation. If Saelith came to Spring Town she leads the triage; if not, a local nurse does and Saelith calls in the evening. |
| V17 | C20 | **The Family Who Stays** | Sep–Oct SR 6 | — | win_a_skeptic · talk · persuade | 22 | respecting their choice to stay is a valid ending | The combined assault divides families near the zone. Persuade one homestead to leave, or respect their reasons and help them prepare. |
| V18 | C21 | **Last Households Out** | Oct–Nov SR 6 | — | guide_a_migration · explore · check lists | 23 | a household listed as gone is still there: a child hid | Compressed time: move residents and non-essential staff out, checking transport lists against the households still waiting. |
| V19 | C22 | **Break the Perimeter** | Nov SR 6 | — | hunt · action · flank | 23 | the limbs strike at what moves, not at what shoots | Combined assault, phase 1 of 3: move with the ground teams to pin down the craft's striking limbs. |
| V20 | C22 | **Into the Breach** | Nov–Dec SR 6 | — | battle_from_the_front · action · advance under fire | 23 | — | Phase 2 of 3: a visible 3D battle with hundreds of soldiers and aircraft; take and hold the breach. |
| V21 | C22 | **The Last Limb** | Dec SR 6 | — | duel · action · close combat | 22 | it stops mid-strike: the craft is dead | Phase 3 of 3: inside the broken hull, one striking limb still works. The craft lies dead at the end. Closes with a scene (C22): cities celebrate, but observatories report the Carrier and the Red World machines still working. |
| V22 | C24 | **Shield or Shelters** | Jun–Aug SR 7 | — | plan_the_stores · strategy · allocate workers | 24 | every crew you give Shield is a shelter that opens late in SR 11 | Opens with a scene (C23): a surface machine destroys Contact-1's rover. Shield (nuclear interceptors in space) and the shelter projects need the same skilled workers. Compressed time: decide where the home continent's crews go. Shield is built either way; the shelters that exist on 17 June SR 11 depend on this. |
| V23 | D2 | **Where Do We Go?** ♥ | Sep–Oct SR 10 | C002 | shelter_before_dark · explore · choose shelter | 24 | Aren has already made his own plan, with a map | Opens with a scene (D1): Contact-3's lander video, the last feed from near the visitors, dies. Three rovers and the Red Continent craft destroyed; no reply to any call. Emergency lines are jammed. Walk the city with Aren and choose the family's shelter. |
| V24 | D6 | **Two Places** ♥ | 10 May SR 11 | C001 | trial_or_judgement · talk · plead | 23 | the board gives two places, not three, and the Immortal knows they do not need one | Opens with a scene (D5): the new craft passes inside the innermost planet's orbit and turns toward Home. Shelter admissions begin. Make the case before the admissions board for Saelith and Aren's places in the central shelter. |
| V25 | D8 | **The Last Ordinary Day** ♥ | 14 Jun SR 11 | C001 | family_day · explore · spend the day | 24 | the interceptor fails during dinner: the radio says it | The last mission of Era 4 (era-5 spec beat 1). A day at home with Saelith and Aren, in the house on the hill and on the shore. Oona Fitch (C218) can take the last photo. Choose where the Immortal will be on 17 June: the interception watch or the shelters. Era 5 opens on 17 June with the films of the explosion. |

**Alternates when Saelith has left** (design doc §3.3): S09 becomes **S09a "The Letter"** (she writes that she will
have the child alone), S10–S12 become **S10a–S12a**, a redemption chain where the Immortal is allowed to be present
at the birth only through Vaelor's mediation. From S13 the missions play with the Immortal as a visiting father;
their emotional lines change, their events do not. The same holds in Chapter 10: its family missions (♥) are played
in Saelith's own home.

---

## 8. Era turning points (34)

Chapter 10's 16 turning points are listed with it in Section 7, in the chronicle's order.

| Id | Title | Ch | SR | Lead | Shape | Min | Twist | What happens |
|---|---|---|---|---|---|---|---|---|
| T01 | **Ink and Lead** | 1 | −590 | C157 | experiment · craft · print | 20 | the first proof sheet is a forged indulgence a priest ordered | Cast type, ink the forme, pull the first page with Mathis Grau. The verb **print** is learned. |
| T02 | **Theses on the Door** | 1 | −570 | C160 | schism · talk · debate | 22 | Father Anselm quotes the Immortal's own words from S02 | The reformation: Anselm's printed theses split the faith of the Immortal. Speak for one side, for tolerance, or stay silent. Transition crisis 1 begins. |
| T03 | **The Burning of the Books** | 1 | −555 | C161 | archive_rescue · action · rescue | 18 | the books the mob is burning are the reformers' bibles, and the reformers are burning the old ones next street over | Save what can be saved from two bonfires in one night. What survives shapes Ch3's science speed. |
| T04 | **The Strait of Storms** | 2 | −525 | C155 | crossing · action · sail by the stars | 24 | the stars are new: the southern sky has none you know | The first crossing of the ocean. Navigate by unknown southern stars; a storm at the strait. |
| T05 | **Shore of Ixchela** | 2 | −522 | C166 | first_contact · talk · interpret | 23 | your sailors are carrying a fever the new continent has never known | First contact with Queen Ixchela's empire. Equal terms, or the start of a conquest. The fever is coming either way; what the Immortal does decides how many die. |
| T06 | **Varn's Fort** | 2 | −515 | C165 | rescue_captives · stealth · free | 22 | some captives refuse to leave: Varn holds their children elsewhere | Captain Varn enslaves the new lands' people. Free the captives at night; or turn the colony's council against him. |
| T07 | **Scurvy** | 2 | −512 | C156 | heal_the_sick · craft · prepare remedy | 18 | Bel, the ship's boy, found the cure in the galley stores weeks ago and was too afraid to say | Halfway round the world, the crew is dying. Find what keeps sailors alive. The circumnavigation completes; film F03. |
| T08 | **The Sun Does Not Move** | 2 | −490 | C162 | trial_or_judgement · talk · testify | 22 | the judges ask the Immortal, the oldest witness, what they have seen in the sky | Rafael Duarte is tried for heliocentrism. Testify, smuggle his book out, or stay silent. |
| T09 | **The Map of Everything** | 2 | −488 | C163 | scout_unknown_land · explore · map | 23 | the coast she draws on the map is not where the ship's log says | Juno Achterberg needs the last coastline. Survey it on foot and by boat. The world map opens in the strategic view. |
| T10 | **The Pump on Tanners' Lane** | 3 | −350 | C177 | epidemic · strategy · map the outbreak | 21 | the outbreak's source is the new public fountain the city is proud of | A fever kills half a district. With Ignatius Roe's microscope and a map of the dead, find the source. Germ theory wins or loses. |
| T11 | **The Tick of Longitude** | 3 | −340 | C167 | experiment · craft · calibrate | 20 | the clock must survive a ship's motion, not a tower's stillness | Mattias Klee builds a pendulum clock; take it to sea and prove longitude can be measured. (Klee becomes Aren's tutor later.) |
| T12 | **The Salon** | 3 | −320 | C185 | win_a_skeptic · talk · charm | 19 | Lady Cressida already knows the Immortal is the Immortal, and so does everyone in the room | One evening in the most powerful salon. Make an idea fashionable (inoculation, the markets, the social contract). The chosen idea spreads at double speed. |
| T16 | **Every Child Reads** | 4 | −326 | C190 | shape_a_law · strategy · pass a law | 18 | the law passes only if the church schools are included | Clémence's public school for all. Build the coalition in compressed time. (Aren will attend it.) |
| T13 | **The Barricade** | 5 | −262 | C158 | battle_from_the_front · action · man a barricade | 24 | the soldiers sent to clear it are conscripts from the same street | Elena Varga's revolution: hold the barricade, then break the line or open it. Transition crisis 1 peaks. |
| T14 | **The King's Fate** | 5 | −258 | C159 | trial_or_judgement · talk · decide | 21 | King Aldric IX asks the Immortal, who crowned his ancestor, to speak for him | Execution, exile, or a constitutional crown. The choice sets the state's form for the rest of the era. |
| T15 | **The Freedom Road** | 5 | −250 | C178 | escort · action · escort | 22 | one of the fugitives is Baltazar Krell's own daughter | Nadia Sorel's abolitionists move escaped people along a secret road; Krell's hunters follow. Abolition wins or is delayed. |
| T17 | **The Steam Pump** | 6 | −245 | C182 | experiment · craft · run an engine | 21 | the boiler is going to burst, and Gustav knows | Gustav Lehr's first steam pump in a flooded mine. Get it working without killing anyone. Industry begins. |
| T18 | **The Iron Road** | 6 | −200 | — | first_demonstration · action · drive a train | 19 | the rival's horse-carriage company has loosened a rail | The trial race of the first locomotive against horses. Drive it. |
| T19 | **The Great Strike** | 6 | −185 | C209 | revolt · talk · negotiate | 22 | Mallin's son marches with the strikers | Rosa Kahlberg's strike against Victor Mallin's mills. Negotiate, organise or break it. Sets workers' rights for the era. |
| T20 | **The Cable** | 6 | −166 | C212 | inventor_patron · strategy · send a telegraph | 20 | the cable breaks at mid-ocean twice; the third try needs the Immortal's money | Joaquín Ruiz lays the undersea telegraph. The first message between continents is the player's to write. |
| T21 | **Firedamp** | 6 | −170 | C245 | disaster_relief · action · dig out | 23 | the mine owner orders the shaft sealed with men alive inside | A coal-gas explosion. Dig Bram Hollis and his crew out before the owner seals the shaft. |
| T22 | **Current** | 7 | −158 | C210 | first_demonstration · talk · demonstrate | 20 | the rival lights his stage with your generator, stolen | The war of currents: Edmund Thorne's generator against a rival system at the World's Fair. The winning system shapes the grid. |
| T23 | **The Undying, a Moving Picture** | 7 | −135 | C222 | retell_the_myth · talk · direct | 19 | the actor playing the Immortal looks exactly like you, because the director has seen you | Lucien Morel's film about "the Undying". Shape it, stop it, or play yourself. The myth moves from scripture to cinema. |
| T24 | **Across the Sea by Air** | 7 | −125 | C223 | crossing · action · fly an early aircraft | 24 | the compass fails over the ocean: fly by sun and stars, as in S05 | Greta Holm's first flight across the sea, as navigator in an open cockpit. |
| T25 | **The Thinking Engine** | 7 | −150 | C211 | save_the_lost_idea · strategy · program | 20 | Ada's notes are being sold as scrap after her death | Ada Linnell's analytic engine is ahead of its time; save her programs before they vanish (or it is rediscovered only in Ch8). |
| T26 | **Hold the Line** | 8 | −114 | C216 | raid_defense · action · hold a trench | 23 | the attackers stop at the wire, wave a white rag: it is a holiday truce | Mechanised war. A night in the trenches with Private Tom Ashby, whose poems the Immortal keeps. |
| T27 | **The Dictator's Speech** | 8 | −97 | C230 | ambush · stealth · sabotage | 22 | Valder's speech is broadcast from a recording: he is not there | Kurt Valder rises from the economic collapse. With Yael Stern's resistance, sabotage the radio station during his speech. |
| T28 | **The Cipher Room** | 8 | −93 | C239 | decode · craft · break a cipher | 21 | inside the enemy cipher is a second, older pattern nobody can read | Nell Hargreave and the first electronic machines break the enemy's cipher. The second pattern is the Watcher's (mystery thread; nobody else notices). |
| T29 | **Brighter Than Noon** | 8 | −87 | C224 | field_observation · explore · witness | 17 | Ezra Kahn, whose equation made this possible, asks the Immortal if they have ever seen a light like this before | The first atomic test in the desert. The Immortal watches. The bomb ends the war (film F11). |
| T30 | **Thirteen Days** | 9 | −72 | C278 | peace_talks · talk · mediate | 24 | General Petrov's order has already been sent; only the diplomat's call can recall it | The nuclear standoff: missiles on an island, fleets at sea. Mediate with Mei Lin Zhao while General Petrov decides. |
| T31 | **Countdown** | 9 | −75 | C296 | launch_window · strategy · launch | 20 | the launch window closes in 14 minutes and a valve is frozen | The first satellite from the Launch Coast, with Talia Brooks's team (and old Hiro Tanabe's rockets). The verb **launch** is learned. |
| T32 | **The Open Network** | 9 | −42 | C238 | save_the_lost_idea · talk · persuade | 21 | Siddharth Rao's company is the one that wants to lock it | Keep the network's protocols open, or let companies lock them (closure, Section 4.4). |
| T33 | **Too Hot** | 9 | −25 | C236 | collapse_watch · strategy · balance energy | 23 | the island Kai Moana lives on floods during the summit | Transition crisis 2: warming, oil, and the summit. Steer the energy mix with Clara Dunn against Magnus Reyes. |
| T34 | **Eyes on the Red World** | 9 | −12 | C293 | launch_window · craft · guide a probe | 20 | the orbiter's images show a strange regular pattern of dust on the Red World's south pole (wind, probably) | The high-resolution survey orbiter to the Red World and the decision to build the Contact-1 lander and rover (chronicle A9 heritage). Ends Chapter 9's space programme and sets up Contact-1 (V04). |

**On variety** (05-missions §5): the 97 main, turning-point and Chapter 10 missions use 53 different archetypes,
all 6 modes and 89 different verbs, each within the 25-minute budget. Turning points and main story missions
alternate in the reference order, with character and chapter missions in between, which is how V1 (no archetype
twice in 8) and V2 are meant to hold. Chapter 10 is already data (`data/missions/era4-the-visitor.json`) and passes
the checker; the checker will confirm the rest when Sections 7–8 become `data/missions/era4-main.json`. T31 and
T34 use `launch_window`, which needs the archetype change in Section 14.

---

## 9. Films (16)

| Id | Title | After | Min | What we see |
|---|---|---|---|---|
| F01 | **Ink** (era opening) | Era 3's transition | 4 | Over centuries in seconds: the Immortal and Saelith's house, scribes copying by hand, then a press slamming down and the same page multiplied a thousand times. |
| F02 | **The Song of the Man Who Does Not Age** | S03 | 5 | Myrrwen's funeral in the grove. Saelith sings the complete song for the first time. |
| F03 | **Around the World** | T07 | 5 | The battered ship returning from the other side, a fifth of its crew left; the map closing into a sphere. |
| F04 | **The Quiet Years** | S09 | 3 | Saelith and the Immortal after the quarrel: a season of happiness, travel, the decision made together. (No sexual content; the intimacy system is played, never shown in films.) |
| F05 | **Aren** | S12 | 6 | Dawn after the storm. Ilse washes her hands. Saelith holds the baby. The Immortal holds him for the first time. The longest non-signature film of the era. |
| F06 | **Growing Up** | S18 | 4 | Montage across twenty years: crawling, the first day at school, island summers, a voice breaking, the pencil marks of his height climbing the door frame year after year. |
| F07 | **The Fall of the Palace** | T14 | 4 | The revolution's crowds, the crown on the floor, the new flag. |
| F08 | **Smoke** | T17 | 4 | Chapter 6's world: chimneys rising, the first trains, slums and fortunes, Aren watching from a hill. |
| F09 | **The Night the City Lit Up** | T22 | 3 | The home city switched on, street by street. Saelith sees her son's face lit by electric light. |
| F10 | **Summer of Guns** | S29 | 4 | The war begins (opens Chapter 8): trains of soldiers, songs, and then the first casualty lists in the newspaper Aren reads. |
| F11 | **Brighter Than Noon** | T29 | 3 | The atomic test seen from far away; the city's celebrations; Saelith not celebrating. |
| F12 | **The First Satellite** | T31 | 3 | The beep heard on the family radio; the world looking up. |
| F13 | **Everyone, Everywhere** | T32 | 3 | The network's growth on the strategic map like rivers of light; Aren posts the elven song. |
| F14 | **Fifteen September** (opens Chapter 10; chronicle A1) | S38 | 6 | The island at night; Aren at the telescope he built: "Dad, there's a new star." Then the world: observatories race to fix the path of a bright object crossing the outer system, the first images spread across the network, astronomers ask for patience. |
| F15 | **The Light Answers** (chronicle B9) | V06 | 5 | A machine on the Red World repeats the rover's light sequence after several trials. The mission room erupts; at home the family watches. Interaction, but no meaning. |
| F16 | **Landing in the Red Waste** (chronicle C9) | V10 | 4 | The craft comes down intact in the Red Waste, the Red Continent's northern territory. Aircraft are ordered away; a perimeter is set. The vessel does not move. |

**Total ≈ 66 minutes** in 16 films, the most 05-missions §7 allows (12–16 Tier A films per era, ≤ 6 min each).
There is no signature film in Era 4: the loss film, the explosion, opens Era 5. F14 joins the old era-closing film
to chronicle A1, so Chapter 10 adds two films, not three.

---

## 10. Characters and their missions

Era 4's cast is **C151–C200**, plus the industrial-age characters of the old Era 5 roster (C201–C250) that belong
to Era 4 now that industry moved here (chronicle §9 point 1), plus five from the old Era 6 who belong to the
standoff and the space race. Their ids stay as they are until the roster rework thread renumbers them.

Each line is the character's mission in story mode (~20 min). Ids in brackets are main or turning-point missions
the character leads (Sections 7–8); those characters also get the mission listed here. *Cond.* = appears only
when the simulation produces the situation; if not, a twin character with the same mission takes the place.

### 10.1 C151–C200 (the roster's Era 4)

| Id | Name | Ch | Character mission |
|---|---|---|---|
| C151 | Aren ★ | 4–9 | (S19, S24, S30, S33, S34, S35, S38) and **"The Music Box"**: a tenth-birthday gift that plays Saelith's elven tune; it breaks, and father and son repair it together |
| C152 | Ilse Marrow | 4 | (S11, S12) **"The Midwife's Fee"**: she is accused of witchcraft for delivering "a demon's child"; defend her |
| C153 | Teodor Vance | 3 | **"Natural, Not Divine"**: a public debate where the philosopher argues the Immortal is a natural being; help or hinder |
| C154 | Cora Lindqvist | 3 | (S07) **"The Notebook"**: her research notes are stolen; get them back or let them go |
| C155 | Admiral Hesketh | 2 | (T04) **"Mutiny"**: the crew wants to turn back; keep the voyage going |
| C156 | Bel Okonkwo-Reyes | 2, 4 | (T07) **"The Ship's Boy's Book"**: young Aren reads Bel's printed account of the voyage and makes him his first hero; the Immortal, who sailed with Bel, takes him aboard the old ship kept in the harbour |
| C157 | Mathis Grau | 1 | (S02, T01) **"The Banned Edition"**: smuggle his last books out before the censors |
| C158 | Elena Varga | 5 | (T13) **"After the Victory"**: the revolution starts eating its own; save her from her comrades |
| C159 | King Aldric IX | 5 | (T14) **"The Crown in a Sack"**: if exiled, escort him across the border |
| C160 | Father Anselm | 1 | (T02) **"The Reformer's Doubt"**: old Anselm asks the Immortal if he was right |
| C161 | Sister Odile | 1, 5 | (T03, S21) **"Both Sides"**: shelter wounded from both camps in her convent during a siege |
| C162 | Rafael Duarte | 2 | (T08) **"The Last Observation"**: under house arrest, he needs one more night of observations |
| C163 | Juno Achterberg | 2 | (T09) **"A Coast That Isn't There"**: prove a famous map wrong |
| C164 | Tolu Adeyemi | 2 | *Cond.* **"The Free City"**: defend the free city in the new lands from both empires |
| C165 | Captain Varn | 2 | (T06) **"Varn's Treasure"**: follow his gold to the people he robbed |
| C166 | Ixchela | 2 | (T05) **"The Queen's Envoy"**: escort her envoy to the old world's court |
| C167 | Mattias Klee | 3, 4 | (T11) **"The Tutor"**: old Klee teaches the boy Aren clocks and stars, and they build Aren's first instrument together |
| C168 | Lise Brandt | 4 | **"Nanny's Day Off"**: four-year-old Aren escapes his nanny; find him in the market |
| C169 | Oskar Fen | 4–5 | (S15, S23) Oskar's missions are main story |
| C170 | Pim | 4 | (S18) **"Pim's Trail"**: Aren's puppy (a descendant of Tesh's wolf line) is lost in the woods; follow his tracks |
| C171 | Hanne Voss | 3 | **"Blue Fire"**: an experiment with the gas that burns blue goes wrong in a crowded lab |
| C172 | Leopold Ash | 5 | (S20) **"The Retraction"**: make him retract, or let him become a martyr of free speech |
| C173 | Amara Sule | 5 | **"The Market Has No King"**: protect her book against the king's censors |
| C174 | Ewald | 5 | **"The Executioner's Refusal"**: he will not execute the king's ministers; hide him |
| C175 | Corvin Hale | 3 | (S08) **"Rematch"**: years later he wants to know if he missed |
| C176 | Mireille | 7 | (S28) **"The Lost Canvas"**: the portrait is stolen for an exhibition of "the Undying"; get it back |
| C177 | Ignatius Roe | 3 | (T10) **"Laughed Out"**: the medical academy laughs at his tiny creatures; prove them wrong in a live demonstration |
| C178 | Nadia Sorel | 5 | (T15) **"The Vote"**: win the abolition vote in parliament |
| C179 | Baltazar Krell | 5 | **"The Baron's Ships"**: board a slave ship before it sails |
| C180 | Elaris ★ | 2 | (S04) **"Elaris's Road"**: escort her home through a country at war |
| C181 | Myrrwen ★ | 1 | (S03) main story |
| C182 | Gustav Lehr | 6 | (T17) **"The Patent"**: a rich man steals his design; win it back in court |
| C183 | Rosa Mendel | 6 | **"Pea Rows"**: help her record seven generations of peas while the abbey wants her garden for a wall |
| C184 | Quentin Arlo | 5 | **"The Coffeehouse"**: the police raid his coffeehouse where the revolution is planned |
| C185 | Lady Cressida | 3 | (T12) **"The Fashionable Idea"**: a salon rival spreads an idea against the Immortal |
| C186 | Dmitri Sol | 3 | **"The Gambler's Problem"**: solve a game of chance with him to save a ruined friend |
| C187 | Tamsin Grey | 4 | (S17) **"Pirate's Due"**: years later she calls in the favour: help her escape the navy |
| C188 | Hugo Brem | 3–5 | **"The Spymaster's File"**: steal his file on the family before it reaches the throne |
| C189 | Yusuf Kader | 3 | **"The Silent Ship"**: through his telescope, see the Watcher's shape; nobody believes him |
| C190 | Clémence | 4 | (T16) **"The First Class"**: her first day: thirty children, one room, and six-year-old Aren, who already speaks three languages |
| C191 | Lorcan Wyse | 7 | (S27) **"The Symphony"**: the premiere of the symphony with Saelith's song; Saelith's choice decides if it is played |
| C192 | Agatha Strand | 6 | **"The Widow's Shipyard"**: launch her first steamship despite the guild |
| C193 | Victor Mallin | 6–7 | **"Mallin's Rivers"**: his mills poison the river; prove it (merges with old C208) |
| C194 | Ines Faro | 4–9 | (S16) **"The Lamp"**: keep the lighthouse burning in a storm with ships coming in |
| C195 | Jory | 4 | (S16) **"Jory's Last Catch"**: the old fisherman's last trip with Aren, now a young man |
| C196 | Tahl ★ | 4 | (S13) main story |
| C197 | Benedikt Orr | 2 | (S06) **"The Museum"**: the cave painting is to be exhibited; decide who may see it |
| C198 | Senna Vale | 7 | (S29) **"Ridiculed"**: defend her at the Academy, or help her keep listening in secret |
| C199 | The Man in Grey ★ | 5, 9 | (S22) **"Again"**: in Chapter 9 the same man, unchanged, is in a crowd photo; find the photographer |
| C200 | The Hollow (first sign) ★ | 4, 9 | (S16, S37) main story |

### 10.2 Industrial-age characters from the old Era 5 roster (now Era 4)

| Id | Name | Ch | Character mission |
|---|---|---|---|
| C208 | Victor Mallin (empire) | 7 | becomes the late phase of C193: **"The Empire"**: Mallin buys the city council |
| C209 | Rosa Kahlberg | 6 | (T19) **"Blacklisted"**: after the strike, nobody will hire her; find her work and safety |
| C210 | Edmund Thorne | 7 | (T22) **"Thorne's Fire"**: his lab burns; rescue his notes |
| C211 | Ada Linnell | 7 | (T25) **"The First Program"**: write the first program with her, on paper |
| C212 | Joaquín Ruiz | 6 | (T20) **"Line Down"**: a storm cuts the telegraph line during a crisis; repair it in the hills |
| C213 | Sofia Brandt-Lehr | 7 | (S29) **"Waves"**: prove radio waves exist in front of a hostile academy |
| C214 | Chancellor Harrow | 7 | **"Unification"**: the treaty uniting the industrial nations |
| C215 | General Kessler | 8 | **"Kessler's Offensive"**: stop an attack ordered for glory |
| C216 | Private Tom Ashby | 8 | (T26) **"The Poems"**: carry his poems home to his mother |
| C217 | Nurse Hilde Sauer | 8 | **"The Field Hospital"**: Saelith and Hilde under shelling; she sees the Immortal heal from a mortal wound |
| C219 | Baron Riedel | 6 | **"The Last Forest"**: stop the coal baron cutting the forest where an elven grove hides |
| C220 | Imani Clarke | 9 | **"The First March"**: the first environmental march |
| C221 | Arthur Pell | 7 | **"Family Legend"**: Pell's descendant searches for the truth about his Era 1 ancestor |
| C222 | Lucien Morel | 7 | (T23) main turning point |
| C223 | Greta Holm | 7 | (T24) **"Air Race"**: her race against a rival aviator |
| C224 | Ezra Kahn | 7–8 | (T29) **"The Equation"**: Ezra explains relativity to Aren on a train; Aren asks if light could go faster |
| C225 | Mira Kahn | 8 | **"Ezra's Daughter"**: she must flee the dictatorship; get her out |
| C228 | Evangeline Price | 8 | **"The First Woman"**: her election night |
| C229 | Kurt Valder | 8 | (T27) **"The Bunker"**: the dictator's end |
| C230 | Yael Stern | 8 | (T27) **"The Safe House"**: hide her cell from the secret police |
| C231 | Hiro Tanabe | 8–9 | **"Three Metres"**: his first test rocket flies for a few seconds (Bible §5.2) |
| C236 | Clara Dunn | 9 | (T33) **"The Curve"**: present her climate curve to a hostile parliament |
| C237 | Magnus Reyes | 9 | **"The Lobby"**: expose the money behind climate denial |
| C238 | Siddharth Rao | 9 | (T32) **"The Garage"**: the first personal computer in a garage |
| C239 | Nell Hargreave | 8 | (T28) **"The Typist"**: she is doubted because she is a typist; prove she broke the code |
| C240 | Johan Brecht | 7–8 | **"The Union Hall"**: defend the union hall from strike-breakers |
| C245 | Bram Hollis | 6 | (T21) **"Afterwards"**: the miners' widows' fund |
| C246 | Councillor Neve | 8–9 | **"The First World Congress"**: found the forum in Lake City after the war (⚑) |
| C247 | Kai Moana | 9 | **"The Sinking Island"**: evacuate his island |

### 10.3 Late-era characters from the old Era 6 roster (now Era 4, Chapter 9)

| Id | Name | Character mission |
|---|---|---|
| C277 | General Petrov | (T30) **"The Order"**: in his bunker, persuade him not to fire |
| C278 | Mei Lin Zhao | (T30) **"Back Channel"**: carry her secret message through the blockade |
| C293 | Livia Costa | (T34) **"The Meteorite"**: microbes in a meteorite from the Red World, maybe |
| C296 | Talia Brooks | (T31) **"Capsule"**: test the crew capsule's heat shield |
| C297 | Marcus Webb | **"The Catch"**: the first booster caught on the tower (Bible §5.3) |

**Chapter 10's people.** Dr. Wren Aldous (the Contact-1 consortium: V04, V05, V07) and Elder Marrin (V11) are
provisional names from the Era 5 detail (the videos leave them unnamed); in Era 5 they are voices on the radio, if
they live. C218 Oona Fitch, a modern photographer and family friend, can take the family's last photo in V25
(era-5 spec beat 1); her roster entry stays with Era 5, where the photo is found again (arc 1, Remembered Home).
C203–C207, C226–C227, C232–C235, C241–C244 and C248–C250 belong to the invasion and the grief and stay with Era 5's
roster rework.

**Count:** 50 + 29 + 5 = 84 characters; 6 of them (C169, C181, C196, C200, C222 and Aren's main missions) have only
main or turning-point missions, so **~80 character missions**.

---

## 11. Chapter missions from the simulation (templates)

About 131 missions (~3 of them in Chapter 10) are built by the Mission Director from the run's real situations
(05-missions §6). Era 4's
templates (each with ≥ 4 options per slot, ≥ 2 twists, ≥ 2 endings, used at most 3 times per run: rule V7, V10):

| Template | Chapters | Hook from the simulation | Shape | Example twist |
|---|---|---|---|---|
| **Press raid** | 1–5 | censors move against a press | hidden_enemy · stealth | the informer is the printer's apprentice |
| **Plague ship** | 2–6 | an epidemic arrives by sea | epidemic · strategy | the captain hid the sick among the cargo |
| **Lost expedition** | 2–9 | an expedition stops reporting | lost_person · explore | they are not lost: they deserted |
| **Duel of honour** | 2–6 | an insult between notables | duel · action | both seconds were paid to rig the pistols |
| **Patent race** | 6–9 | two places near the same discovery | inventor_patron · talk | the two inventors are siblings |
| **Factory fire** | 6–8 | unsafe factory + crowding | escape_the_hazard · action | the exit doors were locked by the owner |
| **Strike-breakers** | 6–8 | a strike + an owner's militia | raid_defense · strategy | the militia's captain is a striker's brother |
| **Train robbery** | 6–7 | gold shipment + bandits | ambush · action | the robbers are the railway's own guards |
| **Bank run** | 5–10 | a crash rumour | collapse_watch · strategy | the rumour was started by a rival bank |
| **Spy in the salon** | 3–8 | a foreign power's interest in a project | hidden_enemy · talk | the spy is protecting, not stealing |
| **Flood of the river city** | 3–9 | rains + a dammed river | disaster_relief · action | the new dam holds; the old levee doesn't |
| **Exhibition of wonders** | 3–9 | a fair or world exhibition | festival · explore | the star exhibit is a fake |
| **Election night** | 7–10 | an election with the Immortal's allies | succession · strategy | the count is being altered by telegraph |
| **Radio panic** | 7–10 | a broadcast misheard as real | settle_a_quarrel · talk | the panic is about the Immortal |
| **Smugglers' cove** | 2–8 | contraband + a blockade | crossing · explore | the contraband is medicine |
| **Mine collapse** | 6–8 | a mine + a quake or gas | heal_the_sick · craft | the trapped miners found something old down there |
| **Air race** | 7–9 | aviation + rivalry | crossing · action | the rival sabotaged their own plane for insurance |
| **Climate refugees** | 9–10 | a flood or drought abroad | guide_a_migration · strategy | the border town wants them, the capital doesn't |
| **Hacked** | 9–10 | the network + a criminal group | who_did_it · explore | the hacker is a 12-year-old in body (not Aren) |
| **Recover the lost machine** | 6–9 | an invention lost in a war or fire | recover_lost_tech · explore | it was never lost, only hidden by its inventor |
| **Visitor prophets** | 10 | a sect or a swindle grows around the Visitor | hidden_enemy · talk | they sell places in shelters that do not exist |
| **Hoarders** | 10 | purchase limits + a shortage in the run's city | who_did_it · stealth | the hoarder is the shelter's quartermaster |

---

## 12. Combat, interface and new verbs

### 12.1 Combat across the era (design doc §5.6)

| Chapters | Weapons | Personal combat feel | Battles |
|---|---|---|---|
| 1–2 | blades, crossbows, matchlocks, cannon | slow reloads; melee still decides | pike and shot; star-fort sieges |
| 3–5 | flintlocks, bayonets | duels; street fights at barricades | line infantry; revolution street battles |
| 6–7 | rifles, revolvers | cover and distance matter | small colonial and civil wars |
| 8 | machine guns, tanks, aircraft | survival more than fighting; trenches, raids, sabotage | the first battles fought by machines; the player is a soldier, a medic or a saboteur, never a general alone |
| 9 | modern firearms (rare) | combat is rare and serious | none by default (the standoff stays cold unless the run fails T30) |
| 10 | modern firearms, aircraft, drones | against machines, never against people: crawling close, marking targets, holding a sector | the cordon and the strikes on the landed craft (V13–V15) and the combined assault (V19–V21), the only alien craft humans destroy before the explosion |

Saelith fights at the Immortal's side through Chapter 7 (bow, then rifle); from Chapter 8 she chooses to heal, not
fight (in Chapter 10 she runs the triage in Spring Town, V16). Aren never fights as a child (Chapter 4), though he can be in danger (S12, S17). From Chapter 5 he is a
young man and can join missions as a companion: a good sailor and a good shot, later a field engineer if he goes
to war (S30). He does not look older but he is mortal: before Era 5 the story never lets him die, but he can be
wounded.

### 12.2 Interface that follows the era (05-missions §6.4)

The Interlude's mission offers appear as: a printed broadsheet (Ch1–4) → a newspaper (Ch5–6) → a telegraph tape
(Ch6–7) → a radio bulletin (Ch7–8) → a television news ticker (Ch8–9) → a phone feed (late Ch9 and Ch10, with the chronicle's bulletins). The Chronicle
becomes the "History Book" printed in Ch1 and digitised in Ch9.

**Influence radius by media** (pillar 1): the Immortal's Presence still matters, but Inspire, Legislate, Calm and
Provoke reach as far as the strongest medium the region has: a city (print), a nation (newspaper), a continent
(telegraph), the planet (radio, then network).

### 12.3 New verbs of Era 4 (rule V9: at least 8)

Era 4 has **29 new verbs**: print · sail by the stars · map · dissect · duel with firearms · man a barricade ·
play with your son · run an engine · drive a train · send a telegraph · take photographs · record · fly an early
aircraft · broadcast · break a cipher · program · launch · guide a probe · post to the network · dive (submersible),
and in Chapter 10: plot a track · monitor telemetry (under light delay) · compare frames · deploy a contact array ·
hold the line · designate targets · triage · allocate workers · choose a shelter. Over a third of Era 4's missions
use one of them.

---

## 13. What must exist when the Visitor comes (SR 0), and what Era 5 inherits (17 June SR 11)

The invasion chronicle (Chapters A–D, played as Chapter 10) needs these on **15 September SR 0**. Each is a ⚑ row
in Section 4 or a world-generator role (chronicle §1.3). The simulation must produce them; the story spine depends
on them.

| Needed on SR 0 | Where it is used | Era 4 source |
|---|---|---|
| ~9.2 billion people | the death counter of SR 11 | population growth (Ch6–9) |
| A planet-wide network with live public screenings | F14, V01 (chronicle A1–A2): millions watch online | internet (I), television |
| Two southern observatories on two continents, with infrared time | A2, A4 (F14, V01) | infrared and space telescopes (D) |
| Probes orbiting the Red World; a survey orbiter able to image the Visitor | A8, B1 (V05) | Red World orbiters, survey orbiter (M) |
| A Red World orbiter/lander/rover mission in development since SR −2, led by a consortium from the western continent | A9 (Contact-1, V04) | Contact-1 row (M), T34 |
| A spaceport on a low-latitude coast | B5 (Contact-1 launch, V05) | spaceport row (M) |
| An international forum in Lake City, two great powers + two others + a regional bloc | A6 (V02) | forum and blocs rows (F), C246 |
| Nuclear-armed states and an outer-space treaty forbidding nuclear weapons in space | C24 (Shield, V22) | nuclear weapon, ballistic missile (L), T30 |
| Deep civil-defence shelters in big cities, with admissions | V22–V24 (C24, D2, D6), era-5 spec beat 1 | civil defence row (F), S31 |
| Amateur radio networks | D10, Chapter E (survivor radio, Era 5) | amateur radio row (I) |
| The word and idea of "antimatter" | era-5 spec §1.8 ("we believe it was an antimatter device") | antimatter row (J) |
| The family's house on the hill in the home city (their city since Era 3) | V01, V03, V10, V25 (era-5 spec beat 1) | S26 |
| Aren twenty in body (for the rest of his life, which ends by 500), ~330 years old, an astronomer with a telescope; his last words can draw on the music box, Pim, Oskar and his Chapter 10 choices | V01, V03 (chronicle A7), V23, era-5 spec §4 (last words) | Section 3.2 |
| Map roles: the Red Continent with its desert and Spring Town, the Archipelago, the Alpine Refuge, the Northlands, the Peninsula, the Lakes Country, the Far Isles… | Chapter 10 (C–D), then Eras 5–7 (E–N) | world generator + Era 4 politics |

**What Era 5 inherits on 17 June SR 11.** Era 5 opens with its films and no play before the crater (Era 5 detail,
PR #14). What Chapter 10 decides is what those films and Era 5's memory arcs show:

| Inherited | Set in | Used by Era 5 |
|---|---|---|
| Where the Immortal is on 17 June: the interception watch or the shelters | V25 | film F02 "Separated" (the last call) |
| Aren's possible last words: his greeting to the Visitor, his shelter map, the music box, Pim, Oskar | V03, V23, C151's mission, S18, S23 | film F02 (the last call) |
| Saelith's line on striking first, and the people she helped | V09, V10, V16 | film F02; arc 1 (Remembered Home), arc 3 (Veterans of the Red Waste) |
| Which shelters exist and who got places | V22, V24 | arc 4 (The Shelter Builders) |
| The alliances of Lake City and the Contact consortium | V02, V04–V07 | arc 2 (The Contact Recordings): Dr. Wren Aldous on the radio |
| The family's last photo, if Oona Fitch took it | V25 | arc 1 (Remembered Home) |

---

## 14. Changes this needs in other documents

These are not made in this PR (other threads own those files); they are listed so they are not forgotten.

1. **`docs/05-missions.md` §3 and §8, row 4**: name "Ideas & Industry", 105 h (PR #12 sets it after PR #11
   merges); mission split as in Section 6 here (main 38, turning points 34, Chapter 10 25, characters ~80, chapter
   missions ~131, films 16); new verbs as in §12.3; film highlights "The son's birth · circumnavigation · the
   first satellite · the Visitor".
2. **`data/missions/archetypes.json`**: `launch_window` is allowed only in Eras 6–8; after the reshape it must
   open from Era 4 (used by T31, T34). `gift`, `her_request`, `quarrel_and_repair`, `journey_together` stay 1–4,
   which fits: Bond missions in Era 4 are the last ones with the family alive.
3. **`docs/04-characters.md`**: Era 4 cast as in Section 10 (moves C208–C247 industrial characters and C277, C278,
   C293, C296, C297 into Era 4). For the roster rework thread.
4. **Aren's age** (Riccardo, 2026-12-15: grows to 20, then stays 20; 2026-12-16: every life but the Immortal's
   and Saelith's ends by 500 years) is already in the design doc §3.2
   and §3.6, the chronicle §4 and the era-5 spec §2 (PR #12), the Era 5 detail (PR #14) and the Era 8 detail
   (PR #20). Still to do: the son's inheritance in the character editor (design doc §9.8: child stages, then his
   look at twenty).
5. **Mission data**: Chapter 10 is done (`data/missions/era4-the-visitor.json`, passes the checker). Still to
   write: `data/missions/era4-main.json` from Sections 7–8 (follow-up, after PR #11 merges).
6. **Era 3 detail (PR #19)** asks whether the Era 3 house becomes the family's home city in Era 5: this text says
   yes (Section 3.4).
7. **Senna Vale's signal (S29)** is clue P3 of the Era 8 detail (PR #20, era-8.md §3.6 and the E8-M05 twist), as a
   proposal: a message to the Watcher carrying the star map. Change them together.
8. **Why the Hollow come** (Section 5.1): the Hollow collect; the Watcher's report on Aren's twentieth birthday was
   a collector's mistake. Era 8's Watcher's log (E8-M05) and the Matriarch (E8-M41) show it (PR #20, updated
   2026-12-16); Era 5 needs no change (its events and dates stay the videos').
9. **The 500-year rule and the elves' heirs** (Section 3.3): the design doc and the roster (`04-characters.md`)
   say it in the canon PR of 2026-12-16.
10. **The Era 5 detail (PR #14)** no longer plays SR 0–11: its 25 missions and 3 films for those years are now
    Chapter 10 here (E4-V01–E4-V25, E4-F14–E4-F16), and Era 5 renumbered its own ids. Era 5 opens with its films
    on 17 June SR 11 and play resumes in the crater on 14 July SR 16. Done in PR #14 (2026-12-17).

---

## 15. Questions for Riccardo

None open. Answered:

- **Aren's age** (2026-12-15): his growth stops at 20 and he stays twenty (Section 3.2). On 2026-12-16 the
  500-year rule set the limit: his life ends by 500 lived years.
- **Why the Visitor comes** (2026-12-16): Riccardo asked for a reason other than the Red World launches, then
  removed the "walker" origin. The one written here: the Hollow are collectors, and the Watcher reported on Aren's
  twentieth birthday because it took the son's stopped growth for the father's gift passing on (Section 5.1).
  Approved by Riccardo on 2026-12-16 ("okk").
- **When the bomb falls, and where the eleven years before it are played** (2026-12-16): during Era 5's opening
  films; on the decision card Riccardo chose to play the eleven years before it at the end of Era 4. They are
  Chapter 10, "The Visitor" (Section 7), and Era 4 grows to 105 hours.
- **Only the Immortal is immortal** (2026-12-16): every other living being lives at most 500 years, Saelith
  excepted (Sections 3.2, 3.3).
