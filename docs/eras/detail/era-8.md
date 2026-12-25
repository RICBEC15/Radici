# Era 8 — Galactic Era (detailed)

Version 0.1 · 2026-12-15 · Owner: Riccardo (RICBEC15)

> **What this is.** Riccardo asked (2026-12-08) for a detailed text of every era: its discoveries and its major
> missions. This file covers **Era 8, the Galactic Era**, the last one: from the habitable-planet candidate of the
> invasion chronicle's epilogue (`docs/story/invasion-chronicle.md`, beat Z1, PR #12) to the arrival on the unknown
> planet and **the resurrection of Saelith and Aren** (design doc §3.5). It applies the mission rules of
> `docs/05-missions.md` (PR #11: every mission at most 30 minutes, almost never repetitive, plus films) and the
> Spacecraft Bible (`docs/spacecraft.md`, PR #10: every ship really buildable; faster-than-light travel is the only
> declared science fiction).
>
> **Story mode is the game (Riccardo, 2026-12-08).** The 500+ hours are story mode, not a short story plus free
> play. `05-missions.md` §3 (PR #11) gives Era 8 **90 hours, of which ~82 are story mode**. The 63 major missions
> below are the spine, and the story arcs of Section 7 fill the rest of the story-mode hours with authored story
> missions; the last ~8 hours are optional missions. If the hours change, only the arcs change (Section 7.3).
>
> **Aren stops growing at twenty (Riccardo, 2026-12-15).** Aren grows like any child until he is twenty, then keeps
> the look of twenty for the rest of his life, like his mother (Era 4 detail §3.2, PR #16). He dies on 17 June SR 11
> twenty in body and 341 years old, and in this era he **returns as he was: twenty** (Section 4.4).
>
> **Only the Immortal is immortal (Riccardo, 2026-12-16).** Every other living being in the game lives at most 500
> years; the one exception is Saelith (design doc §2, "Lifespans"). In this era that means: Aren's whole life, before and
> after the resurrection, ends by 500 lived years; the Keepers, the Archivists, the Gardener and the Watcher are
> machines, not living beings; the Hollow Matriarch of SR 830 is the granddaughter of the one who sent the Visitor;
> Vaelor is the heir of the name (Section 8). Machine cold sleep stops the body's clock, so years in a torpor pod
> do not count.
>
> **Changed on 2026-12-16 (Riccardo).** The "walker made by the planet" origin and the idea that the Hollow strike
> every world where one lives are gone. The Hollow's reason is **collection** (Section 4.2). On 2026-12-22 Riccardo gave
> the origin himself: the Immortal became immortal through **a technology of another civilization** that they
> somehow obtained, and it is **their wish to discover the universe** that keeps it alive in them (Section 4.2). **The Price is always the Immortal's immortality** (Section 4.3); recovering it is Era 9.
>
> **Mercury's iron and the wormhole (Riccardo, 2026-12-25).** Riccardo asked whether the story had wormholes and the
> taking of all of Mercury's iron for solar panels around the Sun, and to add them if not. Wormholes existed only as one
> of the possible faster-than-light routes ("Gates"); the Mercury swarm did not exist. Both now happen **in every
> run**: Section 3.7, missions E8-S01–S06 and E8-W01–W04, film E8-F16.
>
> The mission list is also in data form, `data/missions/era8-major.json`, and passes the mission checker
> (`tools/missions/check_missions.py`, from PR #11): 63 missions, 16 films, every mission 25 minutes or less by
> design (average 24), no archetype repeated within 8 missions, a twist in every mission.

---

## 1. The era in one page

**Years:** ~SR 579 → SR ~882 in a run with a faster-than-light route; up to SR ~1060 in a run without one
(Section 2.2). *SR = Sighting Reckoning: SR 0 is the year the Visitor was first seen, the first year of Era 5.*

**Where it starts.** Four hundred years after the Great Reclamation (Era 7). Humanity has rebuilt across the Solar
System from Vharr and Hollow wrecks: towns relit on Home, the Cloudborn living in the Cloud World's habitats, yards
on the Red World, stations at the Belt and the Giant. Home is green again and nearly empty. The Immortal has
outlived everyone who saw the Reclamation. Then the Infrared Observing Network finds a habitable-planet candidate
around **the Twin Sun's lesser star**, the nearest star system (chronicle Z1). For the Immortal it is the first real
lead: the star map hidden in the containment fragment (Era 5's first clue) turns out to be drawn **as seen from the
Twin Sun**.

**What happens.** Seven chapters:

1. **The Four-Hundredth Year.** The anniversary, where a descendant of the Fen family brings the Immortal Aren's
   sealed letter (Era 4); the candidate; the fragment's map; and the **Watcher** of Era 1 recovered from a dark
   crater on Home's moon: it watched the Immortal for the whole of human history and reported to the Hollow. A
   laser-sail probe swarm leaves for the Twin Sun. On Mercury the taking of the iron begins: **the Crown**, a swarm
   of solar collectors around the Sun.
2. **The Crossing.** The starship *Threshold* (a fusion ship at a tenth of light speed) carries a sleeping crew,
   the sleeping elf Vaelor and Saelith's seed-memory on a 46-year crossing. The Immortal never sleeps. Selka is
   born between the stars.
3. **Second Hearth.** The first colony under two suns, a living world of microbial mats, and on its moon the
   **Archivists**, an ancient machine library that trades memories for knowledge and gives the Immortal a word:
   **the Loom**.
4. **The Road Opens.** The finished Crown opens **the Sun Door**, the first wormhole, between the Sun and the
   Twin Sun. The run's faster-than-light route (warp, gates, jump or the ancient nodes), or, without one,
   generation ships. The **Gardener**, keeper of the node network, shows the one region it refuses to enter.
5. **Other Minds.** The Vashari, a gentle sea people; the Kesh-Nu, a hive mind offering merger; colonies becoming
   their own species; and the **Echo**, a perfect illusion of Saelith and Aren that the Immortal must walk away from.
6. **Hollow Space.** A Hollow defector, a Hollow "collection" holding Mireille's portrait of the family, the
   **Hollow Matriarch** who ordered the antimatter bomb (vengeance, mercy or truce), and the last battle at the
   **Narrows**, the dust lane every route to the planet must cross.
7. **The Unknown Planet.** The Keepers, the truth of the Immortal's origin (**another civilization's technology, kept alive by the wish to discover the universe**), **the Loom**,
   **the Price** (the Immortal's immortality) and **the resurrection**. Saelith wakes and asks how long she was gone; Aren wakes as he was, twenty. Aren's letter
   is read aloud at last. The run's **Destiny** closes the game and the post-story sandbox opens.

**How it ends.** Always the same way: the family returns (design doc §3.5: fixed outcome, emergent path). What
changes from run to run is the route, the clues read on the way, who fought at the Narrows, and the
world they wake into. The price is always the same: the Immortal leaves the planet mortal, and Era 9 begins (the Destiny, design doc §8.1).

---

## 2. Timeline

### 2.1 A run with a faster-than-light route

| SR | Event | Chapter |
|---|---|---|
| ~579 | The Infrared Observing Network names the candidate world at the Twin Sun's lesser star (chronicle Z1). | 1 |
| 5 Jan 580 | 400th anniversary of the Great Reclamation. | 1 |
| 580–582 | Follow-up observations; the fragment's map is matched to the Twin Sun; the Watcher is recovered from Home's moon. | 1 |
| 584–589 | The laser array is built on the moon's far side; 1,000 gram-scale sails leave at 0.2 c. | 1 |
| 591–606 | Mercury's Choir agrees; the first iron well; the first mirror of the Crown. | 1 |
| 595–605 | Helium-3 is skimmed from the Giant for the starship. | 1 |
| 607–706 | The Crown doubles again and again, until all of Mercury's iron, two thirds of the planet, is in orbit around the Sun. | 1–4 |
| ~611 | The sails pass the Twin Sun. | 1 |
| 615 | Their images reach the Solar System (4.4 light-years of delay): the world is alive; its moon has an artificial heat source. | 1 |
| 616–620 | *Threshold* is built and crewed; departs SR 620, with the shut far mouth of the wormhole aboard. | 1 |
| 620–666 | The crossing: ~1 year accelerating, ~44 years coasting at 0.1 c, ~1 year braking. | 2 |
| 666 | Arrival; the colony Second Hearth is founded; the Archivists' moon vault is opened. | 3 |
| 672–676 | The colony charter; the first long winter. | 3 |
| ~700 | The run's FTL route becomes stable (Dr. Talin Rhee). | 4 |
| 706 | The last iron leaves Mercury; the Sun Door opens between the Sun and the Twin Sun. | 4 |
| ~710 | The Gardener, keeper of the node network. | 4 |
| 720–800 | The Vashari, the Kesh-Nu, Vane's secession, the Echo, the Drowned Choir, the Trade League. | 5 |
| 800–851 | The Hollow Defector, the Collection, the Matriarch, the battle of the Narrows. | 6 |
| ~880–882 | The unknown planet, the Loom, the resurrection, the Destiny. | 7 |

### 2.2 A run without a faster-than-light route

Design doc §5.7 promises that a run without FTL is still complete. Chapters 1–3 are identical (they are sub-light
in every run). From Chapter 4 the road is **generation ships, probes and delegation**:

- The galaxy generator places the Vashari, the Kesh-Nu, the Gardener's nearest node, the Hollow border, the Narrows
  and the unknown planet inside a **sub-light bubble of about 60 light-years** around the Solar System.
- Travel at 0.1 c makes each leg decades long; the Immortal travels on the expedition ship (they do not age) and
  the strategic view runs in compressed time between missions (`05-missions.md` §2, rule 4).
- Chapter dates stretch: Chapter 4 ~SR 700–760, Chapter 5 ~760–900, Chapter 6 ~900–1000, Chapter 7 ~SR 1060.
- The Crown and the Sun Door happen here too, but the door does not last: it opens a few times from
  SR 706 and closes for good in SR 708 (E8-W04), with the Immortal back at the Twin Sun. It shows what was possible; every later journey is sub-light.
- The missions are the same; the mission *summaries* in Section 6 note the no-FTL variant where it differs.

---

## 3. Discoveries and technologies

Era 8 is not one big tech tree. Most of what humans learn comes from five sources: **getting to the stars**,
**living on another world**, **faster-than-light routes** (only one or two per run), **other minds**, and the
Immortal's personal **search**. Each discovery is a recipe (design doc §5.5) and most are unlocked or shown by a
mission in Section 6. Every ship technology carries its Spacecraft Bible tier: **R1** flown, **R2** built and tested,
**R3** physics allows it, **R4** speculative (FTL only).

### 3.1 Getting to the stars

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis · tier |
|---|---|---|---|---|---|
| D1 | **Reading another world's air** | 580 | E8-M02 Infrared | Spectra of planets around other stars: water, oxygen, seasons. Opens the candidate as a destination. | Exoplanet spectroscopy (JWST, 2022 on) · R1 |
| D2 | **The gravitational-lens telescope** | 590s | arc A | A telescope 550 times farther from the Sun than Home uses the Sun as a lens; it images the candidate's surface and, later, the region of the Loom map. | NASA NIAC solar-gravitational-lens study (2020) · R3 |
| D3 | **The light array** | 584–588 | E8-M07 Light on the Far Side | 100 GW of lasers on the moon's far side; pushes gram-scale sails to 0.2 c. | Breakthrough Starshot design · R3 |
| D4 | **Gram-scale star probes** | 589 | E8-M08 Sails of Light | A swarm of 1,000 chip probes; images of the Twin Sun system 26 years later. | Starshot "StarChip" · R3 |
| D5 | **Helium-3 from the Giant** | 595–605 | E8-M09 The Giant's Breath | Balloon factories in the Giant's clouds supply fusion fuel; an industry for the rest of the era. | Daedalus study fuel plan · R3 |
| D6 | **The fusion star drive** | 616 | *Threshold* construction (arc A) | D–He3 fusion drive, ~10% of light speed with two years of acceleration and braking. | Direct Fusion Drive / Daedalus · R3 |
| D7 | **Antimatter-sparked fusion** | 610s | arc H (the fragment) | The trap in the containment fragment teaches humans to hold antimatter; a small amount ignites the fusion pellets. *The weapon that killed them becomes the spark that carries the Immortal.* | Penning traps; antimatter-catalysed fusion studies (AIMStar) · R3 |
| D8 | **The dust shield** | 619 | E8-M14 A Grain at a Tenth of Light | A layered front shield; makes 0.1 c travel survivable. | Whipple shields; Starshot dust studies · R3 |
| D9 | **Long torpor** | 616–618 | E8-M12 The Long Sleep | Months-to-decades sleep in cooled pods; crews arrive young. | Therapeutic hypothermia; NASA/SpaceWorks torpor study · R3 |
| D10 | **Spinning habitat rings** | 616 | arc A | Gravity by rotation on the starship and colonies. | Rotating habitat engineering · R3 |
| D11 | **The magnetic sail** | 666 | E8-M19 Braking | Brakes against a star's wind; saves propellant at arrival. | Zubrin & Andrews magsail (1991) · R3 |
| D12 | **The interstellar laser link** | 620 on | arc B | News between stars at light speed (4.4 years each way); every report is old. | Deep-space optical comms (NASA DSOC, 2023) · R2 |

### 3.2 Living on another world

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis |
|---|---|---|---|---|---|
| D13 | **Closed-loop life support** | 616 | arc A | Air and water recycled for decades; the colony and ships survive without resupply. | BIOS-3, MELiSSA |
| D14 | **Mat ecology** | 667 | E8-M21 The Living Mats | The native microbial mats are understood; opens the domes-or-reshape choice. | Stromatolites and Earth's oxygen history |
| D15 | **Domes and paraterraforming** | 670s | arc C | Live under domes and leave the world's life alone (Harmony leaning), or reshape it (faster growth, the native life dies). | Paraterraforming studies |
| D16 | **Algae vats** | 674–676 | E8-M25 First Harvest Under Two Suns | Food that does not need Home's crops. | Spirulina and photobioreactors |
| D17 | **Radiation-hardened cells** | 680s | arc E | Gene edits that resist radiation; colonies on harsh worlds. | Tardigrade Dsup protein in human cells (2016) |
| D18 | **Charters across the dark** | 672 | E8-M24 Charter Across the Dark | Colony charters and governors; the Delegation screen (design doc §10). | Colonial self-government under slow communication |
| D19 | **Cosmic speciation** | 700 on | E8-M30 Father; arc E | Isolated colonies drift into their own bodies, languages and beliefs (New Radix, Lio's Line). | Genetic drift and founder effects |

### 3.3 Faster than light (R4: declared science fiction)

Only one or two of these appear in a given run. Each is gated by physics and culture memes (design doc §5.7) and
choosing one **closes** others (E8-M29 The Closed Roads). The encyclopedia marks each "speculative physics: not
buildable today" (Spacecraft Bible §4).

| # | Route | Unlocked by | What it does | Closes |
|---|---|---|---|---|
| D20 | **Spacetime engineering** (prerequisite) | arc D | The theory every route starts from. | — |
| D21 | **Warp** | E8-M26 The Route | Ships cross light-years in weeks; huge power and losses at high factors. Hub-and-spoke empire around fuel. | Jump |
| D22 | **Gates** | E8-M26 The Route | Gate pairs; the far gate must first be hauled at sub-light speed. A networked, fragile empire. | Warp |
| D23 | **Jump** | E8-M26 The Route | Fast and chaotic; crews come back changed, sometimes older (E8-M27). | Gates |
| D24 | **The node network** | E8-M26 / E8-M28 The Gardener | Ancient alien nodes; fast, but someone owns them. Opens the Gardener's map. | none (alien) |
| — | **No route** | — | Generation ships, probes and charters (Section 2.2). | — |

### 3.4 Other minds

| # | Discovery | Unlocked by | What it does |
|---|---|---|---|
| D25 | **Archivist exchange** | E8-M23 A Memory for a Memory | Knowledge in return for memories; opens Cultural Fossils as places (design doc §8.2). |
| D26 | **The Vashari song-tongue** | E8-M31, E8-M32 | Peaceful contact, trade, and the Vashari grief rite (a culture meme humans can adopt). |
| D27 | **The Kesh-Nu protocol** | E8-M34 The Many | How to talk to a hive; the merger offer (Transcendence leaning). |
| D28 | **The Gardener's map** | E8-M28 The Gardener | Where the network goes, and the region it refuses to enter. |
| D29 | **Hollow script** | E8-M38 The Defector's Trial | Reading Hollow records; makes the Collection and the Matriarch reachable. |
| D30 | **The Choir's songs** | E8-M36 The Drowned Choir | A dead civilization's music, and a direction: the songs were sung toward the planet. |

### 3.5 Minds, bodies and the deepest physics (the Destinies)

| # | Discovery | Where | Destiny it leans toward |
|---|---|---|---|
| D31 | **Mind mapping and upload** | arc I (Dr. Ines Novak-Shai) | Transcendence |
| D32 | **Merger interfaces** | arc I (the Merged, the Kesh-Nu) | Transcendence |
| D33 | **Entropy physics** | arc F (the Entropy Scholars) | Total Knowledge |
| D34 | **Interstellar law** | arc E (Vane, New Radix, the League) | Harmony or Dominion |
| D35 | **The Archive of Endings** | arc J (fossils, the Archivists) | Dignified Extinction |

### 3.6 The search (the Immortal's own discoveries)

These are the clues of the resurrection quest (design doc §3.5). They never fail: a run may read some through
different missions, but the chain always reaches the planet.

| # | Clue | Where | What it tells |
|---|---|---|---|
| P1 | **The map was drawn from the Twin Sun** | E8-M03 | Whoever made the fragment's map lived at, or went to, the Twin Sun. It agrees with the Hollow star record of Era 7 (D7.48, 7.I12, proposed in PR #17), whose marked star lies in the Twin Sun's direction. |
| P2 | **The Watcher's log** | E8-M05 | The Hollow watched the Immortal since the first fire, as one curiosity among thousands. The probe sent one report, on the night of Aren's twentieth birthday (SR −310), when it saw the son stop growing and took it for the father's gift passing to a child; the Visitor was the answer (Era 4 detail §5.1, PR #16). |
| P3 | **The message from elsewhere** | E8-M05 | In SR −120 the probe received the same map, with one star marked. It was the regular signal that Senna Vale heard on the receiver Aren built for her (Era 4, S29, PR #16): traffic to the Watcher, not to humans. Its sender is never named. |
| P4 | **The Loom** | E8-M23 | The Archivists' word for the machinery on the marked world. |
| P5 | **The refused region** | E8-M28 | The Gardener's network goes everywhere except there. |
| P6 | **The song's direction** | E8-M36 | The Drowned Choir died singing toward it. |
| P7 | **The Hollow's fear** | E8-M38 | The Hollow fear the planet. |
| P8 | **The Matriarch's reason** | E8-M41 | The Hollow are collectors: they came to collect the undying family, and took what could die. |
| P9 | **The Origin** | E8-M49 | The Immortal's immortality is the planet's makers' technology, the Seeker's Light, and it lives on their wish to discover the universe (Section 4.2). |

### 3.7 The Crown and the Sun Door (Riccardo, 2026-12-25)

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis · tier |
|---|---|---|---|---|---|
| D36 | **The iron well** | 593 | E8-S02 Ahead of the Sunrise | Drills to Mercury's huge iron core and lifts the metal out. | Mercury is about 70% metal and its core fills about 85% of its radius · R3 |
| D37 | **The rail to the Sun** | 600s | E8-S03 The First Mirror | Throws ingots off Mercury electrically, without rockets: there is no air, and escape speed is only 4.25 km/s. | Mass drivers, coilguns · R3 |
| D38 | **The Crown** (solar swarm) | 606–706 | E8-S03, E8-S04 | Countless thin iron mirrors with solar cells and heat engines. Each new one powers the making of the next. Opens energy on the scale of a star. | Dyson swarm; Armstrong & Sandberg (2013) · R3 |
| D39 | **The Sun Door** (wormhole) | 618 / 706 | E8-W01, E8-W02 | One wormhole between the Sun and the Twin Sun. | Morris & Thorne (1988) · **R4, declared science fiction** |

**The Crown.** All of Mercury's iron is taken: about two thirds of the planet, some 2 × 10²³ kg. What stays is its rock,
which gathers again into a small dark world, **the Cinder**, about one and a half times as heavy as Home's moon. The
Choir still lives there.

- *How big.* The Crown catches about one twenty-fifth of the Sun's light: in round numbers 10²⁵ watts, hundreds of
  billions of times what all of humanity used in the 2020s. Spread over its mirrors, frames, engines and radiators
  the iron comes to about 130 kg per square metre, so there is metal to spare.
- *How fast.* It grows by doubling: slow for a lifetime, then suddenly almost done. The game gives it about 115 years.
  Armstrong and Sandberg's study calculates about 31 years for the whole planet, so ours is the cautious figure.
- *It is a swarm, not a shell.* Every collector is in its own orbit. A solid shell would not hold.
- *The Rule of the Lanes.* Each collector turns edge-on when it passes between the Sun and a living world, so Home's
  daylight does not change. From Home the Crown is a faint gold band beside the Sun at dawn and dusk.
- *The lock.* The Choir's condition (E8-S01): the Crown cannot be focused on one point unless the Choir opens it (E8-S06).

**The Sun Door.** A wormhole needs two mouths, and the far one has to be *carried* there below light speed (Spacecraft
Bible §4.2, rule 3). *Threshold* takes it, shut, in SR 620. Holding it open needs exotic matter that nobody has ever
made: that step is fiction and the encyclopedia says so. The game's price for it is the light of the whole Crown.

- *Until SR 706 it is shut.* Nothing passes, not even light, so the crossing and the colony's first decades keep
  their slow news (E8-M10, E8-M24, arc B).
- *The two ends disagree by about eighty days,* because a clock carried for 44 years at a tenth of light speed runs
  behind. This is real physics, and it is the twist of E8-W02.
- *It joins two places only,* the Sun and the Twin Sun, for one hour at a time, a few times a year. The road to
  the rest of the galaxy is still the run's own route:

| The run's route | What the Sun Door becomes |
|---|---|
| **Gates** | The first of many: every later gate pair is a child of this one. |
| **Warp** or **Jump** | The one fixed bridge home; the ships go everywhere else. (D22 "Gates", the *network*, still closes.) |
| **The node network** | The human copy of what the ancients built. The Gardener has noticed it (E8-M28). |
| **No route** | Opens a few times from SR 706, then closes for good in SR 708 (E8-W04). |

**What it changes for the story.** For the first time since SR 620 the Immortal stands close to the Sun again, and the
price is a planet. In runs with ships that jump or warp, the door is what lets people who cannot afford a ship go home. It gives no shortcut to the unknown planet or to the resurrection, and
the Seeker's Light and the Price (Section 4) are untouched.

*Sources:* S. Armstrong, A. Sandberg, "Eternity in six hours" (2013),
https://www.fhi.ox.ac.uk/wp-content/uploads/intergalactic-spreading.pdf ; M. Morris, K. Thorne, "Wormholes in spacetime
and their use for interstellar travel" (1988), https://www.osti.gov/biblio/5435651 ; Mercury's core seen by MESSENGER,
https://www.space.com/14978-mercury-discoveries-messenger-spacecraft.html . The masses, speeds and the eighty days are
our own arithmetic.

---

## 4. The resurrection

### 4.1 The paths

Design doc §3.5 says the sciences a civilization develops change the clues, the route and the price. In Era 8 the price is fixed (Section 4.3), so the path changes only the clues and how the price is shown. In Era 8
the run's leading science is one of four **paths**, read from the simulation when Chapter 7 begins:

| Path | Comes from | Clues read differently | How the Price is shown (E8-M51) |
|---|---|---|---|
| **Genetics** | D17, D19, gene work since Era 6's chambers | The Loom reads bodies; Aren's pattern is drawn from both parents' genomes. | The first grey hair, seen in a lab mirror the next morning |
| **Mind upload** | D31, D32 | The Loom reads minds; Saelith's seed-memory is a mind pattern. | ARIA measures the Immortal's cells and finds them counting down, like everyone's |
| **Physics of time** | D20–D23, D33 | The Loom reads what *was*; the planet is reached a little before it should be. | The Immortal's clock, which never moved, starts |
| **Xeno-technology** | D24–D30 | The Loom is read through the Archivists' and the Gardener's knowledge. | The Keepers show the far-reaching beam that has held the Immortal since before Era 1 turn away from them and into the weave |

The price itself never changes (Section 4.3).

### 4.2 The Seeker's Light, the wish, the Loom and the Hollow (Riccardo, 2026-12-16 and 2026-12-22)

On 2026-12-16 Riccardo removed the "walker made by the planet" origin and set the 500-year rule. On 2026-12-22 he
said where the immortality comes from, in two sentences: **"l'immortalità viene dalla sua voglia di scoprire
l'universo"** and **"è riuscito a diventare immortale perché è una tecnologia di un'altra civiltà che in qualche
modo lui ha ottenuto"**. So: the Immortal *became* immortal through another civilization's technology, which they
obtained somehow, and their *wish to discover the universe* is what keeps it working. Everything below follows.

- **The Origin (C390): the Seeker's Light, working at a distance** (Riccardo, 2026-12-23: "deve funzionare a
  distanza"). The planet's makers, explorers who are long dead, built a machine on the unknown planet that keeps
  a living being alive from far away, across the stars, for as long as that being wants to discover the universe:
  it repairs every wound and holds back age, and it feeds on that wish, nothing else. Nothing of it is in the
  Immortal's body or on Home: the machine stays on its own world and reaches them through the dark. The game calls
  it **the Seeker's Light** (the Keepers have no name humans can say). How it reaches across light-years is not
  explained by any human science, and the encyclopedia says so.
- **How the Immortal obtained it: "somehow".** The Light listened to the sky for minds that wanted to know as much
  as its makers had. Long before Era 1 a hominid on Home could not stop asking what the lights in the sky were,
  and one night the Light found them and held on. How the link was made, nobody knows, not even the Immortal: even
  the Keepers only know that it chose them. That was the first time they woke; the waking on the empty plain of
  Era 1 was after a long fall. The game keeps the "how" a mystery on purpose (Riccardo: "in qualche modo").
- **The wish keeps it alive.** While there is something in the universe the Immortal has not yet discovered and
  still wants to, the Light works: wounds close, age does not come, a fall is only a long sleep. Grief, war and
  loneliness test it in every era; it has never gone out.
- **What it is not.** It is not in the genes: the Vharr's copies of the Immortal grow old (Era 7, 7.I04–7.I05),
  because a copy has the body, not the Light's link or the wish. Aren did not inherit it (he looked twenty because of his
  mother's blood, and his life still ends by 500 years). The encyclopedia marks it "unknown: not explained by any
  human science", and the game says so.
- **It can go out.** The Archivists hold the image of someone like the Immortal, from another world, long gone
  (E8-F08): one whose wish to know ran out, and whom the Light let go.
- **The Keepers and the Loom (C388, C389, C391).** The planet's makers died out long ago; their machines remain:
  the **Keepers**, guardians who are machines, not living beings, and **the Loom**, the machinery that weaves a
  living body from a true pattern of memory and seed. A pattern is not enough to make a life: the Loom needs the
  Seeker's Light and the wish that feeds it, and it opens only to someone the Light is holding. The Loom and the
  Light stand side by side on the same world. The Keepers have waited for one for
  longer than humans have existed.
- **Why the Hollow came** (approved by Riccardo, 2026-12-16). The Hollow are collectors of anomalies (roster
  C201). Their own lives are short (about two centuries) and every life they know ends before five; they keep what
  outlasts them. The **Watcher** (C386), their scout probe, logged the being who does not age as one curiosity
  among thousands. On Aren's twentieth birthday (SR −310, Era 4 S19) it saw the son stop growing and took it for
  the father's nature passing to a child: a line of undying beings, the greatest prize a collector could want. Its
  one report went out that night, and the Visitor of SR 0 was the answer (Era 4 detail §5.1, PR #16). The Watcher
  was wrong: Aren was mortal.
- **Why the bomb fell on the family's city.** A body that cannot be held or killed cannot be collected. The
  Harvester's commander (C202) took everything else instead: the city, the people who could die, the family's
  portrait (found in the Collection, E8-M40). The Hollow believed that the undying one, with nothing left on Home,
  would come to them. The Immortal survived because grief did not kill the wish: it gave it a direction. They left
  Home to find a way to bring their family back, and that road led to the Loom, the one machine that gives back
  what the Hollow take, and the one the Hollow fear most (P7). None of this changes an event of the videos.

### 4.3 The Price (C392, decided by Riccardo, 2026-12-16)

- **The Price is always the Immortal's immortality** ("lui che perde l'immortalità", Riccardo, 2026-12-16). The two
  other options (one era of memories, ARIA's mind) are gone, and no path changes it.
- The Loom always works. To weave two lives it needs the Seeker's Light and the wish that feeds it. It turns the
  Light away from the Immortal and spends it, with their wish to discover the universe, in the weaving. Saelith and
  Aren wake; they do not become immortal.
- The Immortal comes out of the Loom with everything they wanted in the world in front of them, and for the first
  time no wish to go further. Without the Light and the wish, nothing holds their body: from SR 881 they age like a human.
- The rest of the game is **Era 9**: how to recover immortality (docs/eras/detail/era-9.md, written in its own
  thread). Recovering it needs both halves again: another civilization's technology (a Light, or what can
  make one) and the wish to discover the universe. Era 8 does not say how; it only shows that it is gone.
- ARIA does not pay. She is with the Immortal at the Loom and is the first to measure the change.

### 4.4 After they return

- Saelith's AI is the same as in Eras 1–4 (design doc §3.3): she is herself, not a reward, and she reacts to
  everything the Immortal tells (or hides) about the nine centuries she missed.
- Aren is as he was on the last day: **twenty in body**, as he has been since his twentieth birthday (SR −310),
  with all his memories up to SR 11: the boy on the island, Oskar, the observatory, the Visitor he tracked through
  his own telescope. He keeps the look of twenty (Riccardo, 2026-12-15) for the rest of his life, which like
  every life but the Immortal's and Saelith's ends by 500 lived years: he has lived 341, so he has at most 159 more. Bond missions (`family_day`, `shared_task`) become
  live again instead of memories.
- Design doc §3.7 applies again for the couple in the post-story sandbox, with the same settings and rules.
- Vaelor wakes (C379, C397); the first elf born on the planet (C398) shows the elves will survive.
- The Immortal is mortal now (Section 4.3): for the first time they look at the sky and do not want to go there.
  The post-story sandbox and Era 9 start from there.

---
## 5. Films

16 films, 63 minutes in all (inside the 12–16 per era of `05-missions.md` §7). The resurrection is one of the game's four signature films (up to 12 minutes). Every film can be paused, skipped and rewatched in the Theatre. Choices never happen in films.

| # | Film | SR | Min |
|---|---|---|---|
| E8-F01 | Four Hundred Years | SR 579 | 5 |
| E8-F02 | The Watcher Opens Its Eye | SR 582 | 2 |
| E8-F03 | The Light Fleet | SR 589 | 3 |
| E8-F04 | The Candidate World | SR 615 | 3 |
| E8-F05 | Departure | SR 620 | 4 |
| E8-F06 | Between Stars | SR 643-664 | 3 |
| E8-F07 | Two Suns Rising | SR 666 | 3 |
| E8-F08 | The Archivists | SR 668 | 3 |
| E8-F09 | The Road Opens | SR 702 | 3 |
| E8-F16 | The Last Iron, the First Door | SR 706 | 6 |
| E8-F10 | The Song in the Water | SR 725 | 2 |
| E8-F11 | The Echo Fades | SR 760 | 2 |
| E8-F12 | The Hollow Home | SR 825 | 3 |
| E8-F13 | Through the Narrows | SR 851 | 4 |
| E8-F14 | The Resurrection ★ | SR 881 | 12 |
| E8-F15 | Destiny | SR 882 | 5 |

Plus news over the interstellar link between missions (each under a minute), always years old when it arrives.

---

## 6. The 63 major missions

In story order. ★ = spine mission (cannot be skipped; 41 of them). Times are design budgets (travel + play + talk +
scenes), always 25 minutes or less, so even slow players stay under 30. SR dates are for a run with an FTL route
(Section 2.2 for the others). Only Z1, the opening film, comes from Riccardo's videos; everything else in Era 8 is
new, and nothing in it changes an event of the videos. **E8-S** missions are the Crown (Mercury's iron), **E8-W** missions
are the Sun Door (the wormhole); they have their own numbers so that no older number changed.

### Chapter 1 — The Four-Hundredth Year (SR 579–620)

**E8-F01 · Film · Four Hundred Years** (5 min, SR 579). From the Reclamation to the anniversary in a few minutes: towns relit, the Cloudborn come down from the clouds, ships built from Vharr and Hollow wrecks, Home slowly green again. In the last shot the Infrared Observing Network announces a habitable-planet candidate at the Twin Sun's lesser star (chronicle Z1).

**E8-M01 · The Last Witness ★** · SR 580 · `memorial` / talk · 21 min · lead: the Immortal  
5 January SR 580, the 400th anniversary of the Great Reclamation. The Immortal is the last living person who saw it. Speak at the memorial in Refuge Town, read the names, and decide what the young are told about the Vharr and the Hollow.  
*Twist:* A young woman of the Fen family hears Aren's name read out and brings a sealed letter her family has kept for eight centuries: 'For my father, for the day I am not there'.

**E8-M02 · Infrared ★** · SR 580 · `field_observation` / explore · 23 min · lead: ARIA (C351)  
At the Red World observatory, with ARIA, run the year of follow-up observations on the candidate: separate the two stars' glare, read the planet's spectrum (water, oxygen, a seasonal tilt) and rule out false signals one by one.  
*Twist:* A faint extra heat source sits on the candidate world's moon, too regular to be natural.

**E8-M03 · The Map Was Drawn From There ★** · SR 581 · `decode` / craft · 23 min · lead: ARIA (C351)  
Lay the pattern in the containment fragment (the first clue, Era 5) over the new all-sky survey. Shift the viewpoint star by star until the dots line up.  
*Twist:* The star map is drawn as seen from the Twin Sun, not from Home: whoever made it lived there, or went there.

**E8-M04 · The Shadowed Crater ★** · SR 582 · `derelict` / explore · 23 min · lead: the Watcher (C386)  
The Watcher of Era 1 is found: a small probe parked for hundreds of thousands of years in a permanently dark crater on Home's moon. Climb down in the cold dark, cut it free without damaging its memory and bring it up.  
*Twist:* It is not dead: when the lamp touches it, it turns its lens toward the Immortal.

**E8-F02 · Film · The Watcher Opens Its Eye** (2 min, SR 582). In the lab the probe wakes for a few seconds and replays its first stored image: a firelight, a band of hominids, and among them one figure that never appears older in any later image.

**E8-M05 · What the Watcher Saw ★** · SR 582 · `the_immortal_trace` / explore · 23 min · lead: the Watcher (C386)  
Walk through the probe's log as a gallery of moments: the Immortal at the first fire, at the wedding, holding Aren, Aren's twentieth birthday on the island, the crater. It watched for hundreds of thousands of years and sent one report to the Hollow, on the night of that birthday: it saw the son stop growing and took it for the father's gift passing to a child (Era 4). It was wrong, and three centuries later the Visitor came anyway.  
*Twist:* The log holds a message the probe received from elsewhere in SR −120: the regular signal Aren helped Senna Vale hear (Era 4). It carries the same star map, with one star marked.

**E8-M06 · Quiet Home** · SR 583 · `collapse_watch` / strategy · 24 min · lead: the Steward of Home (C378)  
Home is green again but nearly empty: most people now live on the Red World, in the Cloud World habitats and in the stations. With the Steward of Home, stop a cascade of failing forests, rivers and pollinators in compressed time.  
*Twist:* The last live Bloom cord under the Alpine Refuge has been feeding the forest that hides it.

**E8-M07 · Light on the Far Side** · SR 584-588 · `raise_a_monument` / strategy · 24 min · lead: the Immortal  
Build the 100-gigawatt laser array on the far side of Home's moon, in compressed time over four years: power, mirrors, cooling, crews. The array is what will push the probe swarm to a fifth of light speed.  
*Twist:* The Cloudborn crews strike: they built the Vharr's ships and will not build again without a vote.

**E8-M08 · Sails of Light ★** · SR 589 · `launch_window` / craft · 23 min · lead: the Immortal  
Launch day: one thousand gram-sized sails ride the beam for ten minutes each. Phase the emitters, watch the sails' heat, and keep every sail on its line before the window closes.  
*Twist:* One sail tears on the first pulse; the rest must be re-aimed in the same window.

**E8-F03 · Film · The Light Fleet** (3 min, SR 589). A thousand points of light leave the Solar System at a fifth of light speed. The Immortal watches from the array's ridge. Twenty-two years to the Twin Sun, four more for the answer to come back.

**E8-S01 · The Choir's Planet ★** · SR 591 · `win_a_skeptic` / talk · 24 min · lead: Tove Maran (Mercury Choir, C343)  
The laser array has shown how little light Home really has to spend. The plan: take all of Mercury's iron, two thirds of the planet, and turn it into a swarm of solar collectors around the Sun, the Crown. But Mercury is somebody's home. Ask Tove Maran, first voice of the Mercury Choir, to let her world be taken apart.  
*Twist:* The Choir says yes on one condition: no hand, not even the Immortal's, may ever turn the whole swarm on one point. They will build the lock themselves, and they do not say where.

**E8-S02 · Ahead of the Sunrise** · SR 593 · `crossing` / action · 24 min · lead: Tove Maran  
On Mercury the day side melts lead and the night side is colder than any winter of Home. Bring the first iron well, a train of crawlers with a drill as long as a street, across the plains to the pole, always inside the narrow strip of twilight, with the sunrise coming behind.  
*Twist:* The lead crawler breaks down, and the only way to save the drill head is to pull it on foot: Mercury turns so slowly that a walking crowd can stay ahead of the dawn, as long as it never stops.

**E8-M09 · The Giant's Breath** · SR 595-605 · `keep_the_flame` / action · 24 min · lead: the Immortal  
Floating factories in the Giant's upper clouds skim helium-3, the fuel of the fusion starship. Fly the first full tanker up out of the Giant's winds and gravity to the waiting tug without losing the load.  
*Twist:* A storm band swallows the balloon factory behind you; its crew is on your hull.

**E8-S03 · The First Mirror ★** · SR 606 · `orbital_rendezvous` / craft · 24 min · lead: the Immortal  
The rail launcher throws the first ingots of core iron off Mercury with no rocket at all. Catch them in orbit, roll them into foil thinner than a hair, stretch the first collector on its frame and turn it to the Sun. It powers the rail that launches the next two.  
*Twist:* The mirror sees something before anyone else does: its first focused light falls on the dark side of Mercury, and the whole Choir comes out to stand in it.

**E8-S04 · Ten Thousand Knives** · SR 612 · `disaster_relief` / strategy · 24 min · lead: the Immortal  
One collector breaks, and its pieces break others. In compressed time, choose which lanes to empty, which mirrors to turn edge-on and which to lose before the whole young swarm becomes a cloud of knives. The Rule of the Lanes is written afterwards: every collector turns edge-on when it passes between the Sun and a living world.  
*Twist:* The fastest way to stop the cascade is to fold the collectors that light the Choir's own towns; they fold them before being asked.

**E8-M10 · Twenty-Two Years Later ★** · SR 615 · `lightlag_crisis` / strategy · 24 min · lead: Captain Orin Vasquez (C365)  
SR 615: the probes' images arrive, four and a half years old. The candidate world is alive: seas, clouds, green-brown land. The starship must be committed now, on old data, or wait a decade for the next pass. Decide what it carries and when it leaves.  
*Twist:* The last frames show the moon's heat source switching off as a probe passes.

**E8-F04 · Film · The Candidate World** (3 min, SR 615). The first images of another living world, assembled frame by frame: two suns, a ringed moon, coastlines. The whole Solar System watches it live, years late.

**E8-M11 · Who Sleeps ★** · SR 616 · `shape_a_law` / talk · 23 min · lead: Captain Orin Vasquez (C365)  
Write the crew charter of the starship *Threshold* with its captain: who goes, who sleeps in torpor for 46 years, who keeps the waking watch, what happens if Home stops answering.  
*Twist:* Captain Vasquez asks the Immortal to be the only one who never sleeps.

**E8-M12 · The Long Sleep** · SR 616-618 · `experiment` / craft · 23 min · lead: the Immortal  
Torpor trials: cool volunteers into months-long sleep, read their hearts, bones and minds, and find the protocol that wakes them whole.  
*Twist:* The volunteer who sleeps best is the one who has nobody left on Home.

**E8-W01 · The Door That Does Not Open ★** · SR 618 · `decode` / craft · 24 min · lead: ARIA (C351)  
With ARIA, finish the notebooks of Dr. Oren Shai (C331), the Era 7 physicist who believed a wormhole could be held open. Test each line against the small pair of rings in the hall until the last equation closes. The result is a pair of sleeping mouths: one to stay near the Sun, one to be carried to the Twin Sun.  
*Twist:* The door can be built but not opened: it needs more power than humanity has ever made. Only a finished Crown could do it, a century from now, so the far end must leave today, shut, on Threshold.

**E8-M13 · Vaelor's Pod ★** · SR 619 · `escort` / talk · 25 min · lead: Vaelor (C379)  
Vaelor, the last elf of Home and heir of the name, has slept in his pod since Era 7 waiting for the sister of his line. Bring his sleeping pod from the last grove to the shuttle, through people who think the elves should stay on Home.  
*Twist:* Liraen's line gives the Immortal Saelith's seed-memory to carry, wrapped in grove bark.

**E8-M14 · A Grain at a Tenth of Light** · SR 619 · `first_demonstration` / action · 23 min · lead: the Immortal  
At a tenth of light speed a speck of dust hits like a bomb. Prove the starship's front shield in public: fire test slugs at it and show the skeptics what survives.  
*Twist:* The dust shield holds, but the shower of fragments behind it shreds a radiator.

**E8-F05 · Film · Departure** (4 min, SR 620). *Threshold* lights its fusion drive beyond the Giant. Home answers with a song from Era 1 that the Mercury workers still sing. The Immortal stays at the window long after the Sun is just a star.

### Chapter 2 — The Crossing (SR 620–666)

**E8-M15 · The Waking Watch ★** · SR 629 · `settle_a_quarrel` / talk · 23 min · lead: Kestrel (C366)  
Year 9 of the crossing. The twelve people of the waking watch are tearing apart over who stays awake longer. Find what each of them really fears.  
*Twist:* The quarrel is not about rosters: Kestrel is afraid of growing old before the ship arrives.

**E8-M16 · The Child Between Stars ★** · SR 633 · `heal_the_sick` / craft · 23 min · lead: Selka (C361)  
A sleeper wakes early, already in labour (she chose this before departure and the charter allowed it). Help the medic deliver Selka, the first person born between the stars. The Immortal remembers Aren's birth.  
*Twist:* The birth comes in the middle of a dust storm alarm, with the lights down.

**E8-M17 · Halfway Dark ★** · SR 643 · `family_day` / explore · 23 min · lead: Saelith and Aren (memory)  
Halfway, 2.2 light-years from any sun. A playable memory: one ordinary day at the sea with Saelith and Aren from Era 4. Nothing can be changed; everything can be looked at again.  
*Twist:* Aren runs ahead into the sea, as in the real day, and for the first time the memory lets the Immortal follow him.

**E8-M18 · The Breach** · SR 643 · `escape_the_hazard` / action · 22 min · lead: Kestrel (C366)  
A grain gets past the shield and holes a habitat ring. Seal sections, move sleeping pods and keep the ring spinning.  
*Twist:* Selka, ten, is the one who finds the leak by watching where the dust moves.

**E8-F06 · Film · Between Stars** (3 min, SR 643-664). Years pass in a few minutes: Selka grows up, Kestrel takes command of the watch, the Immortal writes letters to nobody, ARIA learns to sing. Ahead, two suns become two lights.

**E8-M19 · Braking ★** · SR 666 · `orbital_rendezvous` / action · 24 min · lead: Captain Orin Vasquez (C365)  
Two years of braking end with the most delicate hour: open the magnetic sail against the Twin Sun's wind, flip the ship, fire the drive and slide into orbit around the candidate world.  
*Twist:* The magnetic sail tangles on one side and the ship starts to spin.

### Chapter 3 — Second Hearth (SR 666–700)

**E8-F07 · Film · Two Suns Rising** (3 min, SR 666). The sleepers wake to two dawns. The first shuttle falls through another world's sky. Kestrel names the colony; the default is Second Hearth.

**E8-M20 · Landfall ★** · SR 666 · `found_a_place` / strategy · 25 min · lead: Governor Ilyan (C352)  
With Governor Ilyan, compare the sites the shuttles surveyed (water, rock, wind, the two suns' seasons), run the first year in compressed time on each, and claim one with the first beacon.  
*Twist:* The best site is the nesting ground of something that flies only at the second dawn.

**E8-M21 · The Living Mats** · SR 667 · `field_observation` / talk · 24 min · lead: the Immortal  
The world's land life is microbial mats on the tidal flats. Hear the biologists, the farmers and the mats' own data, then put the choice to the colony: live under domes, or reshape the world.  
*Twist:* The mats are slowly building the oxygen the colony breathes: terraforming would kill the planet's own future.

**E8-M22 · The Archive Moon ★** · SR 668 · `ruin_dive` / action · 25 min · lead: the Archivists (C363)  
The heat source on the moon is a vault of the Archivists, an ancient machine library. Get in through shifting ice and the vault's own repair machines before it seals.  
*Twist:* The vault's guardians are not hostile: they are trying to save the Immortal's memories before the ice closes.

**E8-F08 · Film · The Archivists** (3 min, SR 668). Halls of dead civilizations stored as light. One hall holds the ruins of other runs' civilizations (Cultural Fossils). Another holds a single figure the Immortal recognizes: someone like them, from another world, long gone.

**E8-M23 · A Memory for a Memory ★** · SR 669 · `trade_deal` / talk · 24 min · lead: the Archivists (C363)  
The Archivists give knowledge only in exchange for memories. Bargain: one memory of yours for one of theirs. What they give is a second map, with the region of the unknown planet, and one word: the Loom.  
*Twist:* The Archivists ask for the memory of the Meeting; the Immortal can offer another one.

**E8-M24 · Charter Across the Dark** · SR 672 · `colony_charter` / talk · 23 min · lead: Governor Ilyan (C352)  
Write the charter of Second Hearth knowing that every message to Home and back takes nine years: who decides, what is shared, what happens if Home says no.  
*Twist:* Home's answer to the colony's first question arrives during the debate, nine years after it was asked.

**E8-M25 · First Harvest Under Two Suns** · SR 674-676 · `famine_winter` / strategy · 24 min · lead: the Immortal  
The first long winter, when both suns are low. Guide the colony's food through it in compressed time.  
*Twist:* The Home wheat fails, and the mat-fed algae vats Selka built as a hobby carry the colony.

### Chapter 4 — The Road Opens (SR 700–720)

**E8-M26 · The Route ★** · SR 700 · `inventor_patron` / talk · 24 min · lead: Dr. Talin Rhee (C362)  
Dr. Talin Rhee is about to make the run's faster-than-light route stable (warp, portals, jump or the ancient nodes, depending on the run). Protect her work from the people it frightens. In a run with no FTL route, the same mission defends the generation-ship project instead.  
*Twist:* The colony council wants her work stopped: the first test cracked a moon.

**E8-F09 · Film · The Road Opens** (3 min, SR 702). Five versions, one per route: a warp bubble lights the dark; a gate pair opens; a jump ship vanishes and returns a breath later; an ancient node wakes; or, with no route, the first generation ship leaves for a century.

**E8-M27 · The Ship That Came Back Wrong** · SR 704 · `lost_person` / explore · 24 min · lead: Selka (C361)  
The first crewed test flight comes back with one person missing. Search the ship, the logs and the crew's memories. (In a no-FTL run: the first generation ship's lost shuttle.)  
*Twist:* The missing navigator is there, but nine days older than the rest of the crew.

**E8-W02 · One Hour of the Sun ★** · SR 706 · `lightlag_crisis` / strategy · 25 min · lead: Dr. Talin Rhee (C362)  
A message four and a half years old: the Crown is nearly finished, and on a named day it will pour one hour of its light into the near mouth. A swarm that size takes years to line up, so nobody can stop it or move the day, whatever road the run has opened since. With Dr. Talin Rhee, prepare the far mouth, the colony's power and the crews to be ready at that exact hour, on old data.  
*Twist:* The hour comes and nothing happens. The far mouth's clock is eighty days behind, because it aged less while it crossed at a tenth of light speed: its hour is still to come, and everything must be kept ready until then.

**E8-F16 · Film · The Last Iron, the First Door** (6 min, SR 706). Two places, one hour. At the Sun, the last ingot of iron leaves Mercury and the Choir stops singing; more mirrors than anyone can count turn together. At the Twin Sun, a ring that has slept for eighty-six years fills with a sphere of other stars. Through it the people of Second Hearth, most of them born there, look straight at the Sun, wearing a crown of gold. The wormhole is open.

**E8-W03 · Eleven Steps ★** · SR 706 · `escape_the_hazard` / action · 24 min · lead: Selka (C361)  
Four light-years in eleven steps. Selka and the Immortal are the first to cross, and the throat is narrowing: the hour is shorter than promised. Move from handhold to handhold through bent light, free the supply sled that is blocking the throat, and bring the crew behind you out before it closes to a point.  
*Twist:* Halfway through, the Immortal can see both suns at once and hears the Choir singing on the other side: Era 1's song, the one that said goodbye in SR 620.

**E8-S05 · The Empty Orbit ★** · SR 706 · `memorial` / talk · 24 min · lead: Ister Maran (Mercury Choir)  
Close to the Sun again after eighty-six years, and a planet is missing. Where Mercury was, only its rock is left, gathered into a small dark world the Choir calls the Cinder. With Ister Maran, Tove's great-granddaughter, name what was taken and what it bought, and say goodbye to a planet.  
*Twist:* The Choir kept one thing back: a bell cast from the last iron of Mercury, for the Immortal to carry. Its note is the first note of the Era 1 song.

**E8-W04 · Who Guards the Door** · SR 708 · `hidden_enemy` / stealth · 24 min · lead: the Immortal  
Somebody is weakening the rings that hold the wormhole open. Move through the station unseen during the hour of silence between two openings, follow the changed settings and find out who, before the next crossing. (In a no-FTL run this is the door's last opening, and the Immortal must be back at the Twin Sun before it closes for good.)  
*Twist:* The saboteur is one of the door's own builders, who has worked out that whoever holds the Crown holds every world the door can reach.

**E8-M28 · The Gardener ★** · SR 710 · `alien_contact` / talk · 25 min · lead: Quorra Ven (C370)  
At the edge of the node network works the machine that maintains it. With the xenolinguist Quorra Ven, make the first exchange. The Gardener shows where the network goes, and the one place it refuses to go: the unknown planet's region.  
*Twist:* The Gardener already knows the Immortal's name: an old name from Era 1.

**E8-M29 · The Closed Roads** · SR 712 · `schism` / strategy · 23 min · lead: the Immortal  
Choosing one FTL route closes others (design doc 5.5). The researchers of the closed routes are splitting from the rest. Heal it, steer it or let it break.  
*Twist:* The scientists of the closed routes want to leave for another star and try anyway.

**E8-M30 · Father** · SR 720 · `retell_the_myth` / talk · 24 min · lead: New Radix (C359)  
New Radix, a colony that drifted into its own human species, worships the Immortal as its father. Correct the myth, or use it to keep them in the fold.  
*Twist:* The myth is true in one way the Immortal did not know: they did save the colony's founders, centuries ago, in Era 6.

### Chapter 5 — Other Minds (SR 720–800)

**E8-M31 · Water Voices ★** · SR 725 · `first_contact` / stealth · 24 min · lead: the Vashari (C353)  
A sea world with cities under the waves. Approach the Vashari without frightening them: listen, learn which sounds are greetings, and be the first human they meet.  
*Twist:* They have been watching the colony for years and were waiting to be found politely.

**E8-F10 · Film · The Song in the Water** (2 min, SR 725). The Vashari greet the Immortal with a long song. Quorra Ven translates the end of it: 'You carry two who are not here.'

**E8-M32 · Patience ★** · SR 730 · `apprentice` / talk · 24 min · lead: Speaker Thrum (C354)  
Speaker Thrum teaches the Immortal the Vashari rite of slow letting-go, a grief that lasts a tide of years. Learn it well enough to teach it to the colony.  
*Twist:* Thrum asks to learn something in return: a human lullaby, the one Saelith sang to Aren.

**E8-M33 · Vane's Secession** · SR 740-745 · `revolt` / strategy · 24 min · lead: Prefect Vane (C360)  
Prefect Vane leads a colony out of the union. In compressed time, choose where to stand: crush it, let it go, or win it back.  
*Twist:* Vane has proof that Home once planned to sell the colony's charter to the Trade League.

**E8-M34 · The Many ★** · SR 750 · `alliance_oath` / explore · 25 min · lead: the Kesh-Nu Collective (C355)  
The Kesh-Nu, a hive mind, offer humanity a merger: no more death, no more loss. Walk their spire, see what they offer and decide what humanity answers (the Transcendence Destiny leans on this).  
*Twist:* Unit 1, a Kesh-Nu that broke away, begs the Immortal not to accept.

**E8-M35 · Her Voice Again ★** · SR 760 · `hidden_enemy` / talk · 24 min · lead: the Echo of Saelith (C367)  
Saelith and Aren are waiting in a perfect copy of the home city. They are an Echo, an illusion sent through the network. Find out who made it and why, and choose: stay with it, or walk away. Walking away is the key emotional choice of the era.  
*Twist:* The Echo knows things only the Immortal knew, because it was built from the Watcher's images and the Immortal's own grief.

**E8-F11 · Film · The Echo Fades** (2 min, SR 760). If the Immortal walks away, the Echo of Aren says 'See you soon', in his real voice, and the city dissolves. If the Immortal stays, the scene repeats until they choose to leave: the game never locks them inside it.

**E8-M36 · The Drowned Choir** · SR 770 · `archive_rescue` / strategy · 24 min · lead: the Drowned Choir (C364)  
A civilization that died singing left its songs in flooded halls. Its star is flaring: in compressed time, send recording teams hall by hall and get out what you can before the halls boil.  
*Twist:* The Choir's last song is a map: it was sung toward the unknown planet.

**E8-M37 · The League's Price** · SR 785 · `trade_deal` / talk · 24 min · lead: Merchant-Queen Ysolde (C372)  
The route toward the unknown planet crosses the space of a galactic trade league. Negotiate passage with Merchant-Queen Ysolde.  
*Twist:* Merchant-Queen Ysolde's price is the containment fragment itself.

### Chapter 6 — Hollow Space (SR 800–851)

**E8-M38 · The Defector's Trial ★** · SR 800 · `trial_or_judgement` / talk · 24 min · lead: the Hollow Defector (C358)  
A Hollow arrives alone and asks for asylum. The council puts it on trial. Gather what it says: the Hollow fear the unknown planet, and the road there crosses their space.  
*Twist:* The Defector asks to be judged by the Immortal alone, because the Hollow wronged the Immortal most.

**E8-M39 · The Refugee Fleet** · SR 810 · `escort` / action · 24 min · lead: Commander Yara Solis (C385)  
Commander Yara Solis leads a slow fleet of habitats away from a Hollow border world. Keep it together and alive through one dangerous crossing.  
*Twist:* The slowest habitat carries Brother Matthias and the relics of Era 1, and refuses to be left behind.

**E8-M40 · The Collection ★** · SR 820 · `rescue_captives` / stealth · 24 min · lead: Mireille's portrait (C387)  
A Hollow station keeps everything the Hollow found strange: objects, animals, people. Get the captives out, among them a family of Lio's Line.  
*Twist:* Among the stored 'anomalies' is Mireille's portrait of Saelith, Aren and the Immortal, taken from Home after the bomb.

**E8-F12 · Film · The Hollow Home** (3 min, SR 825). For the first time, the Hollow seen at home: cold halls, endless collections, a species that keeps everything and loves nothing it keeps. The Matriarch agrees to meet.

**E8-M41 · The Matriarch ★** · SR 830 · `peace_talks` / talk · 25 min · lead: the Hollow Matriarch (C357)  
Face the ruler of the Hollow, granddaughter of the Matriarch who sent the Visitor and the bomb. She inherited the order, the Collection and its cost: killing the family sent the undying one looking for the Loom, the thing the Hollow fear most. Vengeance, mercy or a truce: the player's choice, and it decides who fights in the last battle.  
*Twist:* She explains why Home was struck: the Hollow collect what outlasts them, the Watcher took Aren's twentieth birthday for the father's gift passing to a son, and the bomb fell on the family's city to take everything that could die and leave the undying one nothing to stay for.

**E8-M42 · The Nameless Fleet** · SR 840 · `ambush` / stealth · 24 min · lead: the Immortal  
A dead empire's self-repairing war machines block the last lane. Coast through cold and dark, set the ambush, and break their picket.  
*Twist:* The machine fleet is still fighting a war whose makers died a million years ago, and it thinks the humans are them.

**E8-M43 · Shaak's Heir** · SR 845 · `hostage_exchange` / action · 25 min · lead: Shaak's Heir (C383)  
A human warlord, allied with the Hollow hardliners, holds the crew of a scout. Swap captives without either side breaking the deal.  
*Twist:* The warlord is descended from Shaak's line and Nura's at once, and does not know it.

**E8-S06 · The Sun as a Weapon ★** · SR 848 · `shape_a_law` / talk · 24 min · lead: Admiral Rhian Kade III (C371)  
While the fleet gathers for the Narrows, Hollow hardliners send a second force toward Home. The Crown could burn it from the sky: the light of a twenty-fifth of the Sun, on one point. Admiral Kade asks for it. The council of worlds listens. Decide whether the Sun may ever be a weapon: never, only this once, or from now on. Home survives either way; what changes is who pays for it, and what the other worlds think of Home afterwards.  
*Twist:* It cannot be done unless the Choir agrees: the lock promised in SR 591 is real, built into every mirror, and only a song opens it.

**E8-M44 · Hold the Narrows ★** · SR 850 · `battle_from_the_front` / strategy · 25 min · lead: Admiral Rhian Kade III (C371) · chain *narrows*  
The last battle, phase 1. Admiral Rhian Kade III's fleet holds the Narrows, the dust lane every route to the planet must cross. Against whom depends on the Matriarch's choice: the Hollow hardliners, the Nameless Fleet, or both.  
*Twist:* The enemy splits: half its ships go for the refugee lane.

**E8-M45 · Darrow's Run** · SR 850 · `duel` / action · 23 min · lead: Pilot Darrow (C376) · chain *narrows*  
Phase 2. Fly with the ace Darrow through the dust lane against the enemy's command ship, one on one at the end.  
*Twist:* Darrow's wingman is Selka, now a navigator, flying her first fight.

**E8-M46 · The Last Burn ★** · SR 850 · `raid_defense` / action · 24 min · lead: Captain Orin Vasquez (C365) · chain *narrows*  
Phase 3. Hold the exit of the Narrows until the refugee fleet and the expedition ship are through.  
*Twist:* *Threshold*, old and patched, turns to block the lane and Vasquez asks the Immortal to leave her.

**E8-F13 · Film · Through the Narrows** (4 min, SR 851). The fleet comes out of the dust. The ships that are left. A star with no name on any human chart, and around it a planet the Hollow never dared approach.

### Chapter 7 — The Unknown Planet (SR ~880)

**E8-M47 · Keeper Ansa ★** · SR 880 · `scout_unknown_land` / explore · 25 min · lead: Keeper Ansa (C388)  
Land on the unknown planet and cross it to the first guardian, Keeper Ansa, a machine that has been waiting for the one the Seeker's Light holds, for longer than humans have existed.  
*Twist:* The landscape is Home's, as it was in Era 1, down to the first fire's hill.

**E8-M48 · What You Remember ★** · SR 880 · `trial_or_judgement` / talk · 24 min · lead: Keeper Thol (C389)  
Keeper Thol tests the Immortal's memories of Saelith and Aren: the Meeting, the wedding, Aren's birth, the last call. The Loom needs them true.  
*Twist:* Thol keeps the memories of cruelty too: honesty, not perfection, is what the Loom needs.

**E8-M49 · The Origin ★** · SR 881 · `the_immortal_trace` / explore · 24 min · lead: the Origin (C390)  
The truth of the Immortal: their immortality is the Seeker's Light, a machine of the planet's dead makers that stands here and keeps them alive from across the stars, for as long as they want to discover the universe. Somehow, long before Era 1, it found them and held on. The Loom opens only to someone the Light is holding.  
*Twist:* The Immortal's own first memory is here, kept by the Light: a hominid looking up at the night sky because they needed to know what the lights were, on the night the Light found them. How the link was made, even the Keepers cannot say.

**E8-M50 · The Loom ★** · SR 881 · `experiment` / craft · 25 min · lead: the Loom (C391)  
Bring together everything carried through four eras: Saelith's seed-memory, the name-song (if Vaelor gave it), the portrait, the letter, the Immortal's memories. Every missing piece makes the weaving harder; none can make the Loom fail.  
*Twist:* Aren's pattern is the hardest: it is woven from the Immortal's memories, Saelith's seed-memory and Oskar Fen's letter.

**E8-M51 · The Price ★** · SR 881 · `memorial` / talk · 23 min · lead: the Price (C392)  
The Loom asks for the Seeker's Light, which has held the Immortal from here since before Era 1, and the wish that feeds it. Give them, and Saelith and Aren wake: the resurrection always happens, and the Immortal will leave the planet mortal. The player can only choose how to face it: alone, with ARIA, or with Saelith's hand already warm in theirs.  
*Twist:* ARIA, who had readied her own mind as a bridge, is told the Loom wants nothing from her: only the Immortal's forever.

**E8-F14 · Film · The Resurrection** (12 min ★ signature film, SR 881). Signature film. Light, breath, a hand. Saelith wakes with her memories and asks how long she was gone. Aren wakes as he always was after his twentieth birthday, twenty in body, and the first thing he looks for is the sky: an astronomer under stars nobody has charted. The Immortal's theme and Saelith's theme play together for the first time since Era 5.

**E8-M52 · How Long Was I Gone? ★** · SR 881 · `family_day` / talk · 24 min · lead: Saelith (C394)  
The first day back. Tell Saelith what happened in nine hundred years, as much or as little as you choose. Her AI reacts as it always has: she is not a reward, she is herself.  
*Twist:* Saelith already knows: the Keepers let her hear one voice while she slept, and it was the Immortal's.

**E8-M53 · The Letter ★** · SR 882 · `festival` / explore · 22 min · lead: Oskar Fen's letter (C396)  
Vaelor wakes from his pod; the crew, the Keepers and the first elf born on the planet gather on the shore. Aren's letter to his father, written at old Oskar Fen's bedside in Era 4, kept by the Fen family for eight centuries and by the Immortal ever since, is finally read aloud.  
*Twist:* Aren asks to read it himself: he wrote it for the day he would not be there, and now he is. Halfway through, a girl in the crowd says her name is Fen: Maren's descendant, born at Second Hearth. She asks Aren what Oskar was like.

**E8-F15 · Film · Destiny** (5 min, SR 882). Five versions, one per Destiny (design doc 8.1). The run's civilization as it is now, and the world the family wakes into. The Last Chronicler closes the History Book. In the dark beyond the galaxy, something new turns its lens.


---

## 7. The rest of the era: story arcs

Riccardo's rule (2026-12-08) is that the 500+ hours are **story mode**; `05-missions.md` §3 gives Era 8 90 hours,
~82 of them in story mode. The 63 major missions and 16 films are about **26 hours**. The rest of the era is
**story arcs**: authored chains of story missions with named people, played between the major missions (~56 hours
in story mode, plus ~8 hours of optional arc missions that a player can skip or let expire, or that only exist in
runs where the simulation produces their conditions). They follow the same rules (≤ 30 min each, chains of at most 3 in a
row, variety rules V1–V10). The Mission Director (`05-missions.md` §6) offers the next arc mission in the Interlude
and the player picks which arc to follow.

### 7.1 The arcs

| Arc | Missions | What it is | Ties into the spine |
|---|---|---|---|
| **A. The rebuilt System** | ~16 | Life four centuries after the Reclamation: the Cloud World habitats, the Red World yards, the Belt, the quiet Home; building *Threshold*; the gravitational-lens telescope; the Mercury Choir (C343's descendants) still singing Era 1 songs while their planet becomes the Crown. | E8-M01 → E8-M14, E8-S01 → S04 |
| **B. The waking watch** | ~18 | 46 years on one ship: the twelve who stay awake, Kestrel's command, Selka growing up, ARIA learning to sing, failures and small feasts, the laser link's old news from Home. | E8-M15 → E8-M19 |
| **C. Second Hearth** | ~26 | The colony's first decades: two suns' seasons, the mats, domes or reshaping, the first child born on the world, the first funeral, the first election, Home's nine-year replies. | E8-M20 → E8-M25 |
| **D. The road** | ~14 | Route-specific: warp yards and fuel depots; hauling the far gate; jump crews and their changed minds; walking the nodes; or, without FTL, the generation ships and their centuries. | E8-M26 → E8-M29, E8-W02 → W04 |
| **E. Colonies and species** | ~26 | New Radix, Prefect Vane, Lio's Line (C377), Nura's Promise (C384), interstellar law, colonies that stay, rebel, ally or make war (design doc §5.7). | E8-M30, E8-M33 |
| **F. Other minds** | ~26 | The Vashari and Speaker Thrum, the Kesh-Nu and Unit 1 (C356), the Gardener and Quorra Ven, the Entropy Scholars (C381), the Archivists' halls of other runs (fossils). | E8-M28, M31, M32, M34, M36 |
| **G. The Hollow** | ~22 | The Defector's life among humans, Hollow border worlds, the refugee fleet, Shaak's Heir, the Nameless Fleet's endless war, what to do with the Hollow after the Narrows. | E8-M38 → E8-M46 |
| **H. The Immortal** | ~20 | Grief turning into hope: Aren's sealed letter and the Fen woman who carried it (open it now or keep it sealed for him: the player decides), the fragment's trap studied (D7), letters never sent, ARIA, Vaelor's pod, the clues P1–P9, the days after the Echo, and whether to love again (the player decides; nothing is forced, and nothing changes the resurrection). | E8-M01, M03, M05, M13, M17, M35 |
| **I. Ascension** | ~12 | Dr. Ines Novak-Shai (C374) and the upload project, the Merged (C375), the Kesh-Nu merger debate. | E8-M34 |
| **J. Relics** | ~13 | Brother Matthias VII (C373) carrying Era 1 relics, the Archive of Endings, Cultural Fossils as ruins, the Last Chronicler (C399) starting the History Book. | E8-M22, M39, M53 |
| | **~193** | **≈ 64 hours** at ~20 minutes each: ~169 in story mode (~56 h) and ~24 optional (~8 h) | |

### 7.2 Era 8 in numbers

| | Count | Hours |
|---|---|---|
| Major missions (Section 6) | 63 | 25.0 |
| Films (Section 5) | 16 | 1.05 |
| Story-arc missions in story mode (Section 7.1) | ~169 | ~56 |
| **Era 8 story mode** | **~248 missions and films** | **~82** |
| Optional arc missions | ~24 | ~8 |
| **Era 8 in all** | **~272 missions and films** | **~90** |

### 7.3 If the era's hours change

Whatever hours `05-missions.md` §3 gives Era 8 in the future, the major missions and films stay as they are and
only the arcs grow or shrink: about 3 arc missions per hour, spread in proportion to the table above. With more
hours, arcs C (Second Hearth) and F (other minds) grow first.

---

## 8. Key characters

Era 8 uses the roster's C351–C400 (`docs/04-characters.md`) plus a few people carried from earlier eras. ★ =
story-critical (always appears).

| Character | Who they are | In Era 8 |
|---|---|---|
| **The Immortal** | The player | Last witness of the Reclamation; the one who never sleeps on the crossing; immortal through another civilization's technology, the Seeker's Light (working from the unknown planet, at a distance), kept alive by their wish to discover the universe (Section 4.2); gives both to the Loom (Section 4.3). |
| **ARIA ★ (C351, C393)** | The AI person who shares the search | Reads the candidate with the Immortal, flies with them, offers her mind at the Loom and is refused (E8-M51). |
| **Governor Ilyan (C352)** | First extrasolar governor | Second Hearth's founding and charter. |
| **The Vashari, Speaker Thrum (C353, C354)** | A gentle sea people; their elder | First peaceful contact; the grief rite. |
| **The Kesh-Nu, Unit 1 (C355, C356)** | A hive mind; one who broke away | The merger offer. |
| **The Hollow Matriarch ★ (C357)** | Ruler of the Hollow; granddaughter of the Matriarch who sent the Visitor (Hollow live about two centuries) | Inherited the order of the bomb; vengeance, mercy or truce. |
| **The Hollow Defector ★ (C358)** | A Hollow who left (not the same individual as Era 7's defector, C338: it carries that one's testimony) | Tells the truth about the planet; stands trial. |
| **New Radix (C359)**, **Prefect Vane (C360)** | A colony-species; a rebel prefect | Speciation and secession. |
| **Selka (C361)** | Born on the crossing | Grows up on *Threshold*; navigator; flies at the Narrows. |
| **Dr. Talin Rhee (C362)** | Physicist | Stabilises the run's FTL route. |
| **The Archivists (C363)**, **the Drowned Choir (C364)** | Ancient library; a dead civilization | The Loom's name; the song's direction. |
| **Captain Orin Vasquez (C365)** | Captain of *Threshold* | Descendant of one of the forty humans flown to the Red World in Era 6. Holds the Narrows' exit. |
| **Kestrel (C366)** | First officer | Leads the waking watch. |
| **The Echo of Saelith, the Echo of Aren ★ (C367, C368)** | An illusion | The key emotional refusal of the era. |
| **The Gardener, Quorra Ven (C369, C370)** | Machine keeper of the nodes; xenolinguist | The refused region. |
| **Admiral Rhian Kade III (C371)**, **Pilot Darrow (C376)** | The last fleet | The Narrows. |
| **Merchant-Queen Ysolde (C372)** | Trade-league ruler | Passage at a price. |
| **The Steward of Home (C378)** | Caretaker of a quiet Home | Quiet Home. |
| **Vaelor ★ (C379, C397)** | Heir of the name Vaelor and of the kin-place of Saelith's brother (elves live at most 500 years; the name, the place and the songs pass to an heir), the last elf of Home | Sleeps through the era in his pod (torpor years do not count); wakes at the end; brothers at last. |
| **Liraen's line ★ (C380)** | Seed-keepers | Saelith's seed-memory goes to the stars. |
| **Shaak's Heir (C383)**, **Commander Yara Solis (C385)** | A warlord; a refugee leader | Echoes of Era 1's Shaak, Nura and Yara. |
| **The Watcher ★ (C386)** | Hollow scout probe since Era 1 | Recovered in Chapter 1; its log. |
| **Mireille's portrait ★ (C387)** | The Era 4 painting | Found in the Hollow Collection; part of Aren's pattern. |
| **Keeper Ansa, Keeper Thol ★ (C388, C389)** | Machine guardians of the planet, left by its dead makers | The arrival; the memory test. |
| **Saelith ★ (C394)** | Wife | Returns with her memories and asks how long she was gone. |
| **Aren ★ (C395)** | Son; stopped ageing at twenty (Riccardo, 2026-12-15); mortal, his life ends by 500 lived years | Returns as he was: twenty in body, an astronomer with all his memories up to SR 11 and at most 159 years still to live. |
| **Oskar Fen's letter ★ (C396)** | Aren's sealed letter "for the day I am not there", written at old Oskar Fen's bedside (Era 4, S23, SR −250) | Brought back to the Immortal at the anniversary (E8-M01); read aloud by Aren himself at last (E8-M53). |
| **Maren Fen** (*new*, no roster ID yet) | Descendant of Oskar Fen's family, from the Red World | Brings the letter (E8-M01), sails on *Threshold* as a sleeper and settles at Second Hearth; her descendant is on the shore when Aren reads it (E8-M53). |
| **Tove Maran, Ister Maran** (*new*, no roster ID yet) | First voices of the Mercury Choir (C343's descendants), four generations apart | Tove gives her planet for the Crown (E8-S01, S02); Ister gives the Immortal the bell of the last iron (E8-S05). |
| **The First Elf Born Free (C398)**, **the Last Chronicler (C399)**, **the Next Watcher (C400)** | | Epilogue and post-story hook. |

---

## 9. New verbs (rule V9)

Each era brings at least 8 mechanics not seen before (`05-missions.md` §5, V9). Era 8:

1. **Commit on old data** — decide on reports years old (E8-M10, the light-lag missions).
2. **Keep the waking watch** — run a ship of sleepers with a tiny awake crew (E8-M15, arc B).
3. **Brake with a magnetic sail** — orbital mechanics at interstellar arrival (E8-M19).
4. **Trade memories** — give a memory to get knowledge (E8-M23).
5. **Fly the run's FTL route** — one of four route mechanics (arc D).
6. **Speak through an interpreter to an alien** — song, hive protocol, the Gardener (E8-M28, M31, M34).
7. **Coast cold** — hide a ship by switching everything off (E8-M42).
8. **Command a fleet across a dust lane** — the Narrows battle (E8-M44 → M46).
9. **Weave the pattern** — the Loom (E8-M50).
10. **Unfold a sun-mirror** — catch, roll and open a collector in orbit (E8-S03), then keep a swarm's lanes safe (E8-S04).
11. **Cross a wormhole** — move through bent light with two suns in view (E8-W03).
12. **Walk a memory** — playable memories of the family (E8-M17), and finally live family missions after the
    resurrection.

---

## 10. Machines of the era (Spacecraft Bible)

Every ship is really buildable (Spacecraft Bible §1–2); FTL is an add-on module (§4.2). Era 8 uses:

| Machine | Bible entry | Notes for Era 8 |
|---|---|---|
| Light array and probe swarm | §5.7 Interstellar probes | 100 GW, gram-scale sails, 0.2 c. |
| Giant balloon factories and He-3 tanker | **new entry needed** | Floating factories in a gas giant's upper atmosphere; tanker climbs to orbit (Daedalus fuel plan). |
| *Threshold* | §5.7 Flagship (C365, C351) | Fusion torch ship, 0.1 c, rotating rings, front dust shield, **magnetic sail for braking (add to the entry)**. |
| Torpor pods | **new entry needed** | Cooled pods with medical monitoring; mass and power per sleeper. |
| Iron wells, crawler trains and the rail launcher (Mercury) | **new entry needed** | Electric launch, no propellant; 4.25 km/s; stays in the twilight strip or at the poles. R3. |
| The Crown (solar swarm) | **new entry needed** | Thin iron mirrors, cells, heat engines and radiators, each in its own orbit; Rule of the Lanes. R3. |
| The Sun Door (wormhole pair) | §5.6 Tunnels and portals | Two ring stations; the far one carried shut on *Threshold*. Stations R3, the open throat R4. |
| FTL test ships | §5.6 | Per route; an ordinary R2–R3 ship with an R4 module. |
| Generation ships (no-FTL runs) | §5.7 First generation ship | Chrysalis-class. |
| Refugee fleet; Kade's final fleet | §5.7 | Slow habitats under tow; warships with lasers, kinetics, drones. |
| The Nameless Fleet | §5.7 | Self-replicating war machines, very old. |
| Hollow collection station; Hollow border ships | **new entry needed**; family of §5.8 | Obey rules 1–10 like every alien ship: radiators, propellant, no stealth with engines on. |

### 10.1 Where the old "Era 7" machines go

The Spacecraft Bible §5.4–5.7 still labels some machines "Era 7" from before the reshape. The Era 7 detail (PR #17,
§4.9 and open point 3) left their placement to this thread. With the invasion filling Eras 5–7, they go here:

| Bible entry (old label) | New place | How the player meets it |
|---|---|---|
| Lunar lander, Moon base power, orbital ring segment, space elevator (§5.4) | **The 400 years between Era 7 and Era 8** | Already built and working when Era 8 opens: film E8-F01 and arc A. The space elevator is the one ARIA runs. |
| First Red World ship, asteroid mining ship, Belt colony transport, ring-ice hauler (§5.5) | **The 400 years** | The Red World already has humans from Era 6 (the forty); these are the ships of the rebuilt System in arc A. "Venus cloud cities" are the Cloudborn's Cloud World habitats, kept and rebuilt. |
| Solar defence fleet and fighters (§5.5) | **Era 8, Chapter 6** | Kade's final fleet and Darrow's fighters at the Narrows. |
| Rogue mining fleet, Hollow Raiders (§5.5) | **Dropped** (the Hollow Raiders), or arc A/G (the rogue fleet, as a side story) | The Hollow war of Era 7 replaces the old raids. |
| Warp test, tunnels and portals, ancient node (§5.6) | **Era 8, Chapter 4** | E8-M26, E8-M27, E8-M28, arc D. |
| Interstellar probes, first generation ship, flagship, final and refugee fleets, the Nameless Fleet (§5.7) | **Era 8** | Chapters 1, 2, 4 and 6 (Section 10 above). |

---

## 11. What the player can and cannot change

- **Fixed:** the opening candidate (chronicle Z1); all of Mercury's iron becomes the Crown; the Sun Door opens in SR 706; the Twin Sun as the first destination; the Watcher's log; the
  Archivists; the Echo appears; the Hollow Matriarch is met; a last battle at the Narrows happens; the planet is
  reached; **the resurrection always happens**; Saelith and Aren return.
- **Player-shaped:** what the young are told about the past, who sleeps and who wakes, domes or reshaping, the
  charters, the FTL route (from the simulation) and which routes close, whether the Crown may be a weapon, how each alien people is treated, whether
  the Kesh-Nu merger is accepted, whether the Immortal stays in the Echo for a while, vengeance or mercy for the
  Matriarch (and so who fights at the Narrows), which pieces of the pattern were kept, how the Immortal faces the Price, the Destiny.
- **Never:** the player cannot lose the family again, cannot fail the Loom, cannot bring them back before the planet,
  cannot keep their immortality at the Loom.

---

## 12. Open points for Riccardo

**Decided (Riccardo, 2026-12-16, second answer of the day):** no "walker" origin and no "Hollow strike every world
where a walker lives"; every living being except the Immortal (and Saelith, the one exception) lives at most 500
years; the Price is always the Immortal's immortality, and Era 9 is about recovering it. The Hollow's reason
in Section 4.2 (collectors; the Watcher's mistake on Aren's twentieth birthday; the SR 830 Matriarch is the
granddaughter) was approved by Riccardo on 2026-12-16 ("okk"). The origin was given by Riccardo on 2026-12-22: another
civilization's technology, obtained somehow, kept alive by the wish to discover the universe (Section 4.2). The
2026-12-23: the technology works at a distance, from the unknown planet. The name "Seeker's Light" is Claude's,
to fit; Riccardo can change it.

Still open:

1. **Roster fixes for C351–C400.** Small changes from the reshape: C365 descends from one of the forty humans on the
   Red World (not "the first Martian"); C378 is the Steward of *Home*; **C395 Aren returns as he was, twenty (not
   "as the boy he was")**; Maren Fen needs an ID; ARIA's and Kestrel's origins depend on the roster rework of
   C201–C350 (chronicle §9).
2. **How the letter survived the bomb.** The Fens lived in the home city (Era 4). Proposed, for the Era 5–7 docs: a
   Fen survived 17 June SR 11 in a deep shelter with the letter (deep shelters survive, era-5 spec §5), and the line
   later settled on the Red World. Nothing in the videos changes.
3. **Ties to other eras (proposals).** The Watcher's one report on Aren's twentieth birthday, a collector's
   mistake, is why the Visitor comes (Era 4 detail §5.1; P2, E8-M05, E8-M41); Senna Vale's regular signal (Era 4, S29) was traffic to the Watcher
   (P3); the Hollow star record (Era 7, D7.48) agrees with the fragment's map (P1); the Immortal's ageing copies
   (Era 7, 7.I04–7.I05) are explained by the wish (Section 4.2): a copy has the body, not the Light or the wish. If those Era 4 and Era 7 proposals change, only
   these lines change here.
4. **Spacecraft Bible.** Five new entries (Section 10) and the magnetic sail on *Threshold*; the old "Era 7" labels
   in §5.4–5.7 should follow Section 10.1.
5. **Hours.** 90 hours, ~82 in story mode (`05-missions.md` §3); only the arcs change if that changes (Section 7.3).
6. **The Crown and the Sun Door.** The names (the Crown, the Sun Door, the Cinder, Tove and Ister Maran) are Claude's;
   Riccardo can change any of them. Tove and Ister need roster IDs.
