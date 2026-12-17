# The Long War — invasion chronicle (end of Era 4 to Era 7)

Version 0.2 · 2026-12-16 · Owner: Riccardo (RICBEC15)

> **Decision (Riccardo, 2026-12-07).** The alien invasion of *Radici* follows, event by event, the four reference
> videos Riccardo gave (listed in Section 0). Only two things change: **the names of the aliens** and **the dates**,
> which are counted on the game's own calendar. On a decision card the same day Riccardo chose that the invasion
> **opens Era 5 with the videos' technology** (2030s level: rockets, Mars rovers, nuclear weapons, internet), so the
> industrial and network age moves into Era 4 (Section 3). Saelith and Aren die in the antimatter explosion seen in
> the first video.
>
> **Change (Riccardo, 2026-12-16).** The explosion falls **during the opening films of Era 5**, not ten hours into
> it. On a decision card the same day he chose that the eleven years before it (from the Visitor to the failed
> interception, Chapters A to D8) are **played as the last chapter of Era 4**, *The Visitor*, still with 2030s
> technology. Era 5 opens with the films of 17 June SR 11.
>
> This document is the single source of truth for the invasion story. `docs/eras/era-5-the-loss.md` is the detailed
> spec of the family's death inside it. Every space machine named here gets a buildable version in the Spacecraft
> Bible (`docs/spacecraft.md`, Section 8 below).

---

## 0. Sources and how they were read

| # | Video (YouTube, in the project files) | Length | On-screen dates | Covered here |
|---|---|---|---|---|
| V1 | *A Hyper-Realistic Alien Invasion* | 26:10 | 15 Sep 2032 → 3 Dec 2048 | Chapters A–D |
| V2 | *Humanity's Last Stand — Alien Invasion Part 2* | 25:56 | 19 May 2049 → 19 May 2084 | Chapters E–G |
| V3 | *Humanity's Desperate Counterattack Against The Aliens* | 23:07 | 19 May 2084 → 6 Feb 2140 | Chapters H–J |
| V4 | *Two Alien Armies Went to War Over Our Solar System* | 38:16 | 6 Feb 2140 → early 2212 (+ epilogue) | Chapters K–N |

How they were read (Riccardo, 2026-12-07): **images only, no audio.** Every frame was sampled every 2 seconds; the
date shown in the top-left corner and the subtitles burned into the picture were read with OCR, the visuals
(maps, ships, explosions, counters) were checked by eye. Dates shown in the videos change every few seconds, so a
date here can be off by a few days to a few weeks inside one scene; the **order of events is exact**.

### 0.1 What was deliberately not copied

These differences are on purpose. They are listed so nothing looks like a mistake:

1. **Alien names** changed (Section 1), as Riccardo asked.
2. **Dates** moved to the game calendar (Section 2), as Riccardo asked.
3. **All wording is ours.** The events, their order, who does what and the numbers are the videos'; every line of
   narration and dialogue in the game is written new. Copying the videos' text, voices, music or images would be a
   copyright problem on Steam, so the game reproduces the *story*, never the *material*.
4. **Human names changed.** Several names in the videos belong to the channel's real Patreon supporters, who
   appear as characters (it is said on screen). Real people cannot be put in the game without their consent, so
   every named human gets an original name (Section 1.2).
5. **The channel's jokes are left out.** The videos contain fourth-wall gags (governments asking people to
   subscribe, the aliens demanding likes, commemorative coins on the channel's website, the narrator "working on a
   thumbnail"). They are advertising, not story.
6. **Real places become map roles.** *Radici* is played on a procedural planet (design doc §8.3), so there is no
   Australia or Switzerland. Each real place becomes a **role** the world generator must provide (Section 1.3). The
   planet is called **Home** in this document; each run's cultures name it themselves.
7. **The family is added.** The videos have no Immortal, no Saelith, no Aren. Their thread is woven through the
   events without changing any of them (Section 4).

---

## 1. Names

### 1.1 Aliens (the only renames Riccardo asked for)

| In the videos | In *Radici* | What it is |
|---|---|---|
| The Spores (the makers who never arrive until V4) | **The Hollow** (C201) | The species that wants Home. They send their machines decades ahead of themselves. |
| The Fungus (the growth plus its machines, "a biological computer") | **The Bloom** (the Hollow Bloom) | A living computer of white cords, a soft surface growth and fast building machines, sent to prepare Home for the Hollow. |
| The visitor / the Mars Carrier | **The Visitor**, then **the Carrier**; its mind is the **Hollow Harvester** (C202) | The first object; it parks over the Red World and directs everything until the Vharr destroy it. |
| The Keths ("KKARRAKEATH") | **The Vharr** (from a long name the humans hear as *VHAARR-A-KETH*) | A second spacefaring power that arrives in V3, fights the Hollow, and turns out to farm humans. |
| Venusborn | **Cloudborn** | Humans cloned by the Vharr and raised in floating camps on the Cloud World. ("Venusborn" is a human word in the videos; it is renamed only because the planet is renamed.) |

### 1.2 Humans (renamed: some are real people)

| In the videos | In *Radici* |
|---|---|
| Lin (whose people send the pump instructions) | **Lio Tan** |
| David Lindstrom (radio host) | **Erik Sandvall** |
| Lt-Col. Alexandra Hansen | **Lt-Col. Ingrid Vahl** |
| "TabBuddie's crew" | **Hollis's crew** |
| "Commander1oK" | **Commander Brannock** |
| Lewis Foy (Atlantic relay) | **Corin Ashe** |
| Filmtense (search volunteer, later Cloud World volunteer) | **Tamsin Vey** |
| Luke Watson, Michigan | **Joel Merritt, of the Lakes Country** |
| Fredrick (the boy in V3's opening) | **Fridolin** |
| Lena (first chamber baby) | **Nell** |
| Madame Favre (nursery mother) | **Madame Arlaud** |
| Jakob's sister (first tractor) | **Anselm's sister, Oda** |
| Ryan, Rhine crew | **Ruairi, Great River crew** |
| Jessel Feller (cloned without knowing) | **Teodor Brask** |
| Ala (first Cloudborn to speak) | **Eia** |
| Heo Siung (launch control) | **Ha Joon-seo** |
| Commander Watson, aboard the *Spartan* | **Commander Okafor**, aboard the *Spartan* |
| The narrator "Jacopist" | removed (Section 0.1) |

Ship and unit names that are ordinary words stay: *Contact-1/2/3*, *Shield*, *Defiance 1*, *Projectile Charlie 10*,
*Laserpointer III*, *Spartan*, *Drummer Battalion*, shelter *1116*, "the Great Reclamation".

### 1.3 Places (map roles the world generator must provide)

| Real place in the videos | Role in *Radici* | Generator rule |
|---|---|---|
| Earth | **Home** | the homeworld |
| Mars | **the Red World** | 4th planet: cold, thin air, dust, two small moons |
| Venus | **the Cloud World** | 2nd planet: crushing hot surface, a temperate cloud layer ~50 km up |
| Jupiter / Saturn / asteroid belt | **the Giant / the Ringed Giant / the Belt** | outer system |
| Alpha Centauri B | **the Twin Sun's lesser star** | nearest star system, a binary |
| Chile and South Africa observatories | **the two southern observatories** | on two different continents |
| Geneva | **Lake City** (where the powers meet) | neutral city |
| Cape Canaveral | **the Launch Coast** | low-latitude spaceport |
| Australia; Simpson Desert; Alice Springs; Canberra; Northern Territory | **the Red Continent; the Red Waste; Spring Town; the Red Continent's capital; its northern territory** | an isolated continent with a vast interior desert and one supply town |
| Japan; Tokyo; Kyushu | **the Archipelago; its capital; its southern island** | island nation |
| America and France (back nuclear interception) / China and India (oppose) | **two great powers / two other great powers** | |
| Sudan and South Sudan | **the two border-war states** | |
| Peru; Cusco | **the Highland Nation; its old mountain capital** | |
| Johannesburg (the explosion's centre, "southern Africa") | **the family's home city** | the explosion always happens over the Immortal's home; its continent must have the Delta (below) on its east coast |
| Lower Zambezi coast, Mozambique; Beira; Caia; Chimoio | **the Delta coast; Delta Port; the two inland towns** | ~1,000 km from the home city, same continent |
| Congo basin | **the Great Forest basin** | |
| Switzerland; Visp; Sion; Basel; the Rhine | **the Alpine Refuge; Valley Town; Refuge Town; the River Gate; the Great River** | the highest mountain nation; the last refuge |
| Norway, Finland, Sweden; southern Skåne; Motala | **the Northlands; the southern Northland plain; Lake Motten** | |
| Denmark's islands; Jutland | **the Strait Islands; the Northern Peninsula** | |
| Bohemia | **the Basin settlements** | |
| Korea; Gunsan | **the Peninsula; Westport** | |
| Taiwan | **the Strait Isle** | |
| Singapore | **the Harbour City** | |
| New Zealand; Canterbury | **the Far Isles; the Far Isles plain port** | |
| Great Lakes; Michigan; Saint Lawrence; Colorado | **the Lakes Country; its northern shore; the Lakes Gulf; the High Plains** | |
| Chile night watch (V3) | **the southern night watch** | |

---

## 2. Calendar

The game counts years from the run's start and eras start at different years in different runs, so the invasion
uses its own reckoning, shown in-game next to the run's calendar:

- **SR = Sighting Reckoning.** **SR 0** is the year the Visitor is first seen: the start of **Era 4's last chapter**,
  *The Visitor*. **Era 5 begins on 17 June SR 11** with the films of the explosion.
- **Day and month are the videos'**; **year = video year − 2032**. Example: *17 June 2043* → **17 June SR 11**.
- Dates already fixed in other documents are not changed: the loss stays at the start of Era 5 (now its opening
  films); Aren is still born mid Era 4.
- Key dates: Visitor seen **15 Sep SR 0** · the Red Continent landing **4 Feb SR 6** · the explosion **17 Jun SR 11**
  · the Bloom lands **SR 16** · the Vharr make contact **19 May SR 52** · the Hollow fleet arrives **Feb SR 108** ·
  the Great Reclamation **SR 180** · the epilogue **SR ~580** (400th anniversary).

---

## 3. What this does to the eras

Riccardo's choices put 2030s technology at the end of Era 4 and the explosion at the opening of Era 5. The eras
change like this (design doc §7 is updated to match):

| # | Era (new) | Hours | Covers | Invasion chapters |
|---|---|---|---|---|
| 4 | **Ideas & Industry** | 105 | Philosophy, science, navigation, revolutions, **then machines, energy, telegraph, radio, flight, computers, rockets, nuclear power, the network**, up to 2030s-level technology. Its **last chapter, *The Visitor*** (SR 0 to 16 June SR 11, about 10 hours), is the first eleven years of the invasion and ends the day before the explosion. | A–D8 (C200: the first sign) |
| 5 | **First Contact & the Catastrophe** | 70 | Opens with the films of the explosion (17 June SR 11). SR 11–52: the crater, the Bloom, the radio survivors, the fall of every refuge but one | D9–G |
| 6 | **The Alliance** | 60 | SR 52–108: the Vharr, clearing the Bloom, cloning chambers, the first humans on the Red World, the Hollow fleet sighted | H–J |
| 7 | **The War for the Sun** | 80 | SR 108–180: the Hollow war, the Cloudborn, the first human warships, the uprising against the Vharr, the Great Reclamation | K–N |
| 8 | **Galactic Era** (unchanged) | 90 | Opens ~400 years later with the Twin Sun candidate world; interstellar travel; the unknown planet; the resurrection | epilogue |

Totals: 40 + 55 + 75 + 105 + 70 + 60 + 80 + 90 = **~575 hours planned**, inside Riccardo's target of **500+ hours** (set on 2026-12-07; the per-era plan is in `docs/05-missions.md` §3). Compared with that plan, Era 4 gets 30 more hours because it now carries industry, the network and the Visitor's eleven years; Era 5 gets 10 fewer and Era 6 20 fewer; the total does not change.

What it means for the simulation: from the Visitor (Era 4's last chapter) on, the run is no longer open history. The invasion is a **fixed
story spine**; the simulation fills in everything the videos do not show (which cultures survive, what the refuges
build, how people live). The collapse (SR 11) drops the world population from billions to a few million, then to
~30,000 by SR 52 (V2's counter), then back to ~2 million by SR 108 (V3–V4 counters). Those numbers are fixed; who
the survivors are is not.

---

## 4. Where the Immortal, Saelith and Aren are

The videos are told from the outside. The family is placed inside them without changing a single event:

| When | Family thread |
|---|---|
| SR 0–11 (Era 4, last chapter) | Home life in the home city. Aren (20 in body and about 330 years old: he stopped ageing at 20, but his life still ends by 500) follows the Visitor from the first night. Moments: greetings to send, the first Red World images, the night the light answers. |
| SR 6 | The Immortal volunteers for the Red Continent cordon and fights in the combined assault (Chapter C). Saelith disagrees: she wanted contact, not war. Her line is set by the player's choices. |
| 17 Jun SR 11 (Era 5, opening films) | Shelter admissions in the home city. The Immortal is across the city at the interception watch; Saelith takes Aren to the central shelter. The explosion is centred over the home city (Chapter D). Nothing of them is left. |
| SR 11 → 14 Jul SR 16 | The Immortal "falls" (design doc §2) and sleeps in the crater for five years. They wake on the day of the "years later" broadcast. |
| SR 16–18 | The Immortal reaches the Delta survivors (40 people) and lives the Bloom's arrival with them. |
| SR 18–52 | They follow the radio network north to the Alpine Refuge, the last refuge. |
| SR 58 | A mother asks the Vharr if a chamber could bring back her lost son (Chapter I). The Immortal can ask the same about Aren. The answer is the videos': a child grown from his cells would not know them, and there are no cells. This is the first time the resurrection seems impossible. |
| SR 73–74 | The Immortal can be one of the forty humans flown to the Red World (Chapter I). |
| SR 167–178 | The Immortal can be one of the volunteers smuggled to the Cloud World, and fights in the uprising (Chapter N). |
| SR 180 → Era 8 | The Immortal outlives everyone who saw the Reclamation. Four hundred years later, the Twin Sun candidate world is the first lead toward the unknown planet. |

The containment fragment found in the crater (era-5 spec) is a piece of the antimatter device; the survivors of the
videos only "believe it was an antimatter device" (V1, SR 16). The Immortal holds the proof.

---

## 5. How the chronicle becomes play

The chronicle follows the mission rules of `docs/05-missions.md` (missions of at most 30 minutes, almost never
repetitive, plus films). Every beat in Section 6 is one or more of these:

- **M** — a **mission**, ≤ 30 min (design budget ≤ 25). **M★** marks a spine story mission. "M×2" or "M×3 chain"
  is a chain of short missions, never more than 3 parts in a row.
- **F** — a **film** (Tier A), 1–6 min, between missions. **F★** is used once: the loss (D9), one of the game's
  four signature films (≤ 12 min).
- **Sc** — a **scene** (Tier B), 30 s–3 min, inside the mission it opens or closes; it counts in that mission's
  30 minutes.
- **N** — a **news bulletin** or radio call heard in the Interlude between missions (under a minute). Most of the
  videos' beats are bulletins: this is how the game keeps every event of the videos without turning every news
  item into a mission.
- **W** — a **world event**: something the strategic map shows and the simulation runs (a growth spreading, a
  settlement going silent).

The "World counter" figures copy the counters shown on screen in the videos (estimated deaths, known survivors,
known humans).

**Budgets**, checked against `docs/05-missions.md` §3 and §7 (Tier A films: 12–16 per era). Riccardo decided on
2026-12-08 that the 500+ hours are **story mode** (`05-missions.md` §3). The invasion's missions are the **spine**
of Era 4's last chapter and of Eras 5–7; the rest of each era's story-mode hours is planned in its detail doc
(`docs/eras/detail/era-<N>.md`), always framed by the story.

| Era | Hours | Beats | Missions (M) | Films (F) | Scenes (Sc) |
|---|---|---|---|---|---|
| 4, last chapter (*The Visitor*) | ~10 of 105 | 59 | 25 | 3 | 10 |
| 5 | 70 | 74 | 33 | 11 + the loss (F★) | 11 |
| 6 | 60 | 45 | 36 | 12 | 0 |
| 7 | 80 | 80 | 50 | 16 | 4 |
| 8 | 90 | 1 | 0 | 1 | 0 |

- At about 20 minutes per mission, the spine is about 8 hours in Era 4's last chapter, 11 in Era 5, 12 in Era 6
  and 17 in Era 7; the rest of each era is played between its missions. An era's detail doc may add missions to its
  spine (Era 5 adds two for the Search) but never drops or moves a beat. Era 4's detail doc fits the chapter's
  3 films inside the era's 12–16.
- **The explosion opens Era 5** (Riccardo, 2026-12-16). Era 4's last chapter ends with the last ordinary day (D8,
  14–16 June SR 11). Era 5 opens with the films of 17 June: the sky opens, separated, the explosion (the signature
  film), then the radio calls over black while the Immortal falls (D9–D10, about 20 minutes). Play resumes when
  the Immortal wakes in the crater (D11, 14 July SR 16).

---

## 6. The chronicle

### Chapter A — The Visitor (Era 4's last chapter opens, V1 0:00–3:50)

| # | Date | Event | Play |
|---|---|---|---|
| A1 | 15 Sep SR 0 | An unusually bright object is found crossing the outer system. Observatories race to fix its path; the first images draw millions online; astronomers ask for patience. | F (opening film of Era 4's last chapter) |
| A2 | 21–29 Sep SR 0 | The two southern observatories confirm it independently. Crowds gather at public screenings; it dominates the network. People send welcome messages before anyone knows it is a ship. | N |
| A3 | early Oct SR 0 | Measurements show it came from interstellar space. Interest surges; observatories add live explanations; its brightness is unexplained. Astronomers say only a longer record can tell a natural visitor from an engineered one. | N |
| A4 | 17 Oct SR 0 – Jun SR 1 | **It changes course.** Researchers test whether outgassing could explain it and request infrared time; audiences follow almost live; teams ask people not to call it a ship yet. | N, M (family: watching the measurements come in) |
| A5 | 17–26 Jun SR 1 | **It is engineered:** repeated, controlled course changes are confirmed. Crowds outside the southern observatories; celebrations, imagined greetings, arguments; some urge caution. For many it is the discovery they hoped to live to see. | Sc |
| A6 | 12 Jul SR 1 | Governments meeting in Lake City agree to share tracking and to disclose any reply, but cannot agree who speaks for Home; two great powers and a regional bloc want their scientists involved. | M (the Immortal at the talks, or not) |
| A7 | 18 Aug – 6 Nov SR 1 | Schools and groups submit thousands of greetings and press for an open decision on what is sent. | M (Aren writes a greeting) |
| A8 | 3 Feb SR 2 | The Visitor slows as it enters the inner system; its bright exhaust strengthens with each braking burn. The Red World becomes a likely destination; attention turns to the probes already orbiting it. | N |
| A9 | 16 Mar – 8 Jun SR 2 | Mission planners ask how existing hardware could get closer. An international consortium led from the western continent approves changes to a Red World mission in development since two years before SR 0: **Contact-1** will reuse its qualified orbiter, lander and short-range rover. A launch next year is realistic, but the rover's range is limited and other instruments are removed. | M (strategic: the Contact-1 decision) |
| A10 | 3 Sep – 3 Oct SR 2 | Tracking puts the Visitor at the Red World in November. Public screenings planned; a human survey orbiter will try for close images; Contact-1 keeps several landing options open. | N |

### Chapter B — The Red World (V1 3:50–10:00)

| # | Date | Event | Play |
|---|---|---|---|
| B1 | 3–27 Nov SR 2 | **The Visitor enters orbit around the Red World.** Its arrival burn leaves it bound to the planet; a survey orbiter returns close images; crowds cheer. Scientists wait to see if anything descends. | Sc |
| B2 | 5–24 Dec SR 2 | It releases a smaller craft onto the surface. The large vessel is now called **the Carrier**. The orbiter photographs the site. Fear grows that the visitors mean to stay. | N |
| B3 | 20 Feb – 31 Mar SR 3 | Two more machines land: four powered vehicles tracked (the Carrier and three on the ground). Fresh tracks link points around the site; nobody can tell if it is construction or sampling, but the site is changing. | N, W (Red World map layer) |
| B4 | 14 May – 14 Jun SR 3 | Contact-1's team picks a landing site outside the visitors' working area. The rover will approach in short stages with images checked between moves. Scientists who wanted a closer landing object; engineers want room to stop. | M (strategic: choose with the team; outcome fixed) |
| B5 | 23 Jun – 17 Sep SR 3 | **Contact-1 launches** from the Launch Coast: orbiter, lander and rover. First transmission confirmed; arrival in January. | Sc |
| B6 | 18 Nov – 28 Dec SR 3 | Operators approve rules letting the rover stop itself when it sees an unexpected moving object. Every close approach still needs approval from Home; light delay makes live control impossible. The rules protect the rover but may interrupt the first chance to see a response. | N |
| B7 | 16 Jan SR 4 | Contact-1 enters orbit after a 203-day cruise. The rover stays inside the lander while engineers check the descent area; the landing must run on its own. | N |
| B8 | 21–25 Jan SR 4 | **The lander touches down** and sends its first panorama: only the human site and a low ridge; the alien installation lies beyond. Ramps and wheels checked; rover released **25 Jan**. | M (mission control: the landing) |
| B9 | Feb–Jul SR 4 | **A machine on the Red World repeats the rover's light sequence** after several controlled trials. The team says the timing proves a response. A new sequence is prepared to test whether it notices a change. Interaction, but no meaning. | F ("The light answers") |
| B10 | 23 Jul SR 4 | The rover withdraws when a surface machine moves toward it: the automatic stop first, Home's approval later. No collision. Did it follow the rover or another task? Further transmissions from a safer spot. | M (mission control) |
| B11 | 2 Sep – 5 Oct SR 4 | The Red World passes behind the sun as seen from Home; radio contact breaks down. Rover movements stop; observations are stored. | N |
| B12 | 14 Oct SR 4 | After conjunction, images show the installation has grown past its old boundary. The rover is still parked. Mission managers extend observation and postpone another approach. | N, W |

### Chapter C — The Red Continent (V1 9:40–19:10)

| # | Date | Event | Play |
|---|---|---|---|
| C1 | 8 Sep SR 5 | **A new craft separates from the Carrier** and starts an outbound flight; five powered visitor vehicles now known. Contact-1 keeps watching the surface machines, still active. | N |
| C2 | 16–22 Sep SR 5 | It is heading for Home; encounter expected in January; no one knows if it will orbit or descend. Governments review airspace, communications and emergency plans. | Sc |
| C3 | 26 Sep SR 5 | The Red Continent's cabinet asks for coordinated briefings so conflicting forecasts do not trigger local evacuations. | N |
| C4 | 30 Sep – 30 Oct SR 5 | Purchase limits on stored water, fuel and long-life food after shortages; families without cars left behind; states deliver reserves to remote settlements; the capital says it is only planning. | M (the Immortal's home city: a supply run) |
| C5 | 16 Nov SR 5 | Private shelters in the Archipelago sell out in weeks; towns convert underground spaces; residents of the capital demand published admission rules. | N |
| C6 | 26 Nov SR 5 | Hospitals are promised reserved transport, but care workers say patients living at home are left out; volunteers register people who need help. | M (Saelith volunteers) |
| C7 | 6 Dec SR 5 – 7 Jan SR 6 | Two great powers back **nuclear interception** if the craft keeps coming; two other great powers refuse a first strike without evidence of attack. The coalition says waiting removes its last options; protesters demand parliamentary votes before any launch. | Sc, M (the family argues) |
| C8 | 28 Jan – 2 Feb SR 6 | **The interception fails.** The craft changes course during the late-January encounters and survives the detonations. Opposing governments demand the records; coalition leaders say they acted to prevent a landing. | Sc |
| C9 | 4 Feb SR 6 | **It lands in the Red Waste**, in the Red Continent's northern territory. Aircraft ordered away; a perimeter set; nearby communities reached through their representatives. The vessel does not move. | F |
| C10 | 8–19 Feb SR 6 | Demands grow to know who authorised the nuclear attempt. The exclusion zone cuts communities off their routes. | N |
| C11 | 26 Feb SR 6 | Traditional owners and local councils win escorted access to essential sites after challenging the first blanket ban. Supplies flow through Spring Town. | M (escort mission inside the zone) |
| C12 | 5 Mar SR 6 | Foreign military teams must work under the Red Continent's command. | N |
| C13 | Mar SR 6 | Robotic vehicles place lights and loudspeakers past the cordon; transmitters repeat radio sequences. No response. | M (set up the contact array) |
| C14 | early Apr SR 6 | A survey drone photographs openings in the hull; nothing emerges. Scientists ask for time before anyone approaches. | N |
| C15 | 10–29 Apr SR 6 | **First conventional strike** on the landed vessel after weeks of unanswered warnings. An outer section is damaged; activity continues inside. Several governments demand a pause: it may destroy the only chance to understand it. | M (combat: the Immortal is in the cordon) |
| C16 | 8–26 May SR 6 | A remote inspection vehicle is destroyed approaching the damaged section: its video shows a moving limb striking it before the feed dies; a second camera confirms the wreck. Personnel pull back; plans to place instruments inside are cancelled. | M (recover the second camera) |
| C17 | 17 Jun – 2 Jul SR 6 | **A second assault, with aircraft**, tears panels off and starts fires; the structure stays active. Commanders release damage images to claim it can be disabled. | M (combat phase) |
| C18 | 11 Jul SR 6 | Medical teams in Spring Town treat people hurt in the operation and recovery work. | M (Saelith at the field hospital, if she came) |
| C19 | 20 Jul – 10 Sep SR 6 | The Red Continent accepts foreign equipment and specialists for a **combined operation**; command stays national, each government approves its own forces; follows weeks of dispute over the failed interception. Scientists keep remote cameras running. | N |
| C20 | 24 Sep – 27 Oct SR 6 | The planned assault divides families near the zone: some want it gone before another arrives, others fear retaliation. Representatives win transport, compensation and places outside; the capital says evacuation does not depend on supporting the operation. | M (persuade or respect a family that stays) |
| C21 | 27 Oct – 11 Nov SR 6 | Residents and non-essential staff leave; councils check transport lists against households still waiting. Commanders revise the plan using the damage already done. The craft has not moved or answered. | M (last households out) |
| C22 | 17 Nov – 12 Dec SR 6 | **The combined assault destroys the landed craft.** It lies broken, no movement inside the cordon; recovery teams wait for clearance. Cities celebrate, but observatories report the Carrier and the machines on the Red World still working. | M×3 chain (combat phases) + Sc |
| C23 | 29 Jan SR 7 | **Contact-1's rover is destroyed** on a renewed approach: relayed video shows a surface machine striking it; the lander's camera confirms. The orbiter survives; the only mobile instrument near the visitors is gone. | Sc |
| C24 | 2 Jun – 31 Aug SR 7 | Participating governments announce **Shield**: nuclear-armed interceptors in space. Withdrawal notices under the outer-space treaty start a one-year wait; others say withdrawal does not cancel every obligation. Supporters ask for funds; shelter projects need the same skilled workers. | M (strategic: where workers go) |
| C25 | 20 Oct SR 7 – Jan SR 8 | **Contact-2** launches, built from a mission already in development; its lander will descend directly and relay through Contact-1's orbiter, observing from farther away. | N |
| C26 | 16 Apr SR 8 | Contact-2's lander is destroyed one week after landing; a surface machine closes in; the orbiter receives the record. | N |
| C27 | 16 Apr – 12 Sep SR 8 | The two border-war states begin a ceasefire and move transport and engineering units into civilian preparations; donors make aid conditional on the truce; two crossings reopen; the dispute is unresolved. | N |
| C28 | 13 Oct SR 8 – Sep SR 9 | **The first Shield interceptors are deployed.** The treaty withdrawals took effect in June; challenges continue. Officials say its only mission is to stop craft from the Red World. Civil groups want the rest of the budget for shelters and water. | N |
| C29 | 29 Oct SR 9 – Jan SR 10 | **Contact-3** launches to watch from even farther outside the installation. Critics call another loss foreseeable; the consortium says giving up leaves Home with only overhead images. | N |

### Chapter D — The catastrophe (V1 19:30–26:10) — *Saelith and Aren die here*

D1–D8 close Era 4. **Era 5 opens at D9** with the films of 17 June SR 11; play resumes at D11, when the Immortal
wakes in the crater.

| # | Date | Event | Play |
|---|---|---|---|
| D1 | 25 Apr – 2 Sep SR 10 | **Contact-3 is destroyed** seven days after reaching the Red World: a machine travels beyond its known working area and strikes the rover; the lander's video reaches the orbiter before that feed also dies. Orbital images confirm both wrecks; the old relay still works. | Sc |
| D2 | 20 Sep – 12 Oct SR 10 | People ask if Home is now at war: three rovers destroyed, the Red Continent craft destroyed, no reply to any call. Governments insist all precautions are taken. Emergency lines overwhelmed by people asking where their families should go. | M (family: where do we go?) |
| D3 | 1 Nov – 12 Dec SR 10 | Shelter drills in the Highland Nation test pumps, stored food and short-wave links; residents of the old mountain capital turn a tunnel into a shared refuge with a volunteer delivery roster; access not tied to payment. | N |
| D4 | 1 Jan – 18 Feb SR 11 | **Another craft leaves the Carrier.** Its course is measured; Shield crews review readiness; governments reopen emergency centres. No human instrument remains near the installation. | N |
| D5 | 10 Apr SR 11 | The new craft takes a different route: it passes inside the innermost planet's orbit and turns toward Home. Nobody knows what it carries; governments treat it as a possible attack. | Sc |
| D6 | 10 May SR 11 | Nuclear interceptors on alert; **shelter admissions begin**. Calls to the craft go unanswered. | M (family: shelter places for Saelith and Aren) |
| D7 | 26 May – 4 Jun SR 11 | Scientists give the interception **a 15% chance**. Authorities urge calm and immediate shelter. | N |
| D8 | 14 Jun SR 11 | **The interceptor fails** to stop the craft. It is still above Home; emergency services order everyone under cover. | M (the last ordinary day: era-5 spec beat 1; the last mission of Era 4) |
| D9 | **17 Jun SR 11** | **The explosion.** A flash centred over the home city spreads white across the continent and the planet. The on-screen death estimate climbs from 158,730 to 118.6 million to **9.19 billion** by 19 June. Almost every living thing on the surface dies. **Saelith and Aren die at its centre.** | Era 5 opening films: F (the sky opens), F (separated), F★ (the explosion): era-5 spec beats 2–4 |
| D10 | 19 Jun SR 11 | "Morning test" radio calls from shelters. Shelter 1116: twenty people, three need urgent care, fifteen died in the impact. A shelter nearby: about three hundred people, three doctors, fifty wounded; it cannot send anyone. Nobody knows what it was. "Don't go outside." | F (radio over black while the Immortal falls: era-5 spec beat 5) |
| D11 | 14 Jul – 15 Aug SR 16 | "Years later" (a title card dated 24 May SR 13 opens the scene): a broadcast to anyone listening. Only a few million survivors on Home. It retells the story: the ship at the Red World, the landing, the attack, the second ship, the bunkers, the explosion; some lost their hearing, some died. **They believe it was an antimatter device.** Most vegetation has grown back; they are struggling. **The Immortal wakes in the crater this day.** | Sc + M (era-5 spec beat 6: the crater; play resumes) |
| D12 | 22 Aug – 2 Sep SR 16 | A new ship is approaching, visible to the naked eye or a small telescope. Nobody knows what it wants. If it is another explosion, some (like the speaker) will stay on the surface; others go back underground. | N |
| D13 | 13 Sep – 3 Dec SR 16 | **It does not explode: it lands** on the Delta coast, close to the speaker. A growth spreads out of it, "maybe plants, maybe a fungus", nothing from Home, and takes a large area. No means to stop it. | F (the Bloom) |

### Chapter E — The Bloom and the radio (V2 1:50–9:40)

| # | Date | Event | Play |
|---|---|---|---|
| E1 | 19 May SR 17 | The Delta survivors are still alive; some food grows again. **World counter: 40 known survivors** at the Delta. The growth is thick and wet underneath. | M (the Immortal arrives at the Delta camp) |
| E2 | 20 May SR 17 | They cut a strip through it across the road; by morning it has joined again. There are machines inside: fast, carrying pieces and fitting them together. Shouting and rocks change nothing. "Is anyone else out there?" | M |
| E3 | 23 Jul SR 17 | They dig to bare earth: white strings like wet cord underneath. Burning it makes everyone sick. It comes through the soil outside the trench; the children cannot stay. | M (the trench) |
| E4 | 25 Sep SR 17 | A voice answers: "We hear you." Names are written down and will be passed on; stay on this channel. | F (first contact with other survivors) |
| E5 | 26 Sep SR 17 | Machines strip roof sheets from empty houses; small machines carry them; a bigger one crushes them into strips all night. The metal they wanted for shelter is gone. | M |
| E6 | 17 Nov SR 17 | They break a lone machine far from the growth: a rock to a joint and it folds. A piece: like metal, but very light. The crossing reopens; the food cart is sent. | M (combat: first machine kill) |
| E7 | 6–7 Jan SR 18 | The other machines turn; they throw something; heat rises; children sent to the river; the vehicle will not start. "Please, send somebody." | M (escape; outcome fixed) |
| E8 | 8 Jan SR 18 | The radio man: millions are alive on the coast; the Delta group is about forty. Their list of names was received; the coast asked them to tell the river settlement, but it burned yesterday. | Sc |
| E9 | 13 Jun SR 18 | The northern settlements hear from the **Alpine Refuge**; Northland stations relay; bring the names of the missing. | N |
| E10 | 15 Jun SR 18 – 5 Feb SR 19 | The Peninsula answers the Refuge: send names and home villages, we will check. | N |
| E11 | 12 Jun SR 19 | A village name matches: "He's here." | M★ (a reunion; the Immortal can search for Saelith's and Aren's names: none) |
| E12 | 13 Jun SR 19 | The Peninsula passes messages; a pump works thanks to instructions from **Lio Tan**'s people on the Strait Isle; half the workshop watches the water. | M (fix the pump) |
| E13 | 22 Jan – 10 Jul SR 20 | Confirmed surviving communities: the Alpine Refuge, the Northlands, the Peninsula, the Strait Isle, the Archipelago, all that remains of humanity; smaller pockets may hear but not answer. | F |
| E14 | 5 Dec SR 20 – 24 Feb SR 21 | The Peninsula passes messages to the harbour; names are read every evening; people are still being found; no movement from the aliens. | N |
| E15 | 7 Jun SR 21 | A common council forms. | M (the council) |
| E16 | 7 Jun – 11 Nov SR 21 | The Refuge's **radio agreement** is signed: every station gets warnings, repairs shared, each district gives parts or workers, help smaller stations get a receiver working. | M |
| E17 | 12 Nov SR 21 | The Harbour City opens to survivors. | N |
| E18 | 30 Jan SR 23 | Atlantic stations: **Corin Ashe** confirms the Lakes Country relay link; inland towns already share food and repairs; their radios reach the network. | N |
| E19 | 30 Jan – 1 Feb SR 23 | The great observers see a craft leave the Red World for Home, toward the Delta. Delta operators asked to watch and relay sightings. | N |
| E20 | 26 Feb SR 23 | **Another craft from the Red World lands at the Delta site.** Ships offshore see machines come out. The growth was hoped to run out of momentum; now there is more. Everyone moves away from that coast. | Sc |
| E21 | 4 Apr SR 23 – 20 Nov SR 24 | The farms that traded through a small port confirm a return channel: "We can send messages back now. We survived." | M |
| E22 | 21 Jan – 24 Apr SR 25 | **Communication plaques.** The first plaque was shown to people who had never seen the instructions: they understood the numbers but read the drawing of a person as a warning, so it was changed. Built after the old interstellar plaques, they hold what an alien needs to learn the language. Teams leave copies by alien machines and repeat the patterns with light and sound. | M★ (design and test the plaque) |
| E23 | 29 Apr SR 25 | A contact team waits by a plaque for three days. A machine comes close; they raise their hands and repeat the light signal; it picks up stones beside them and goes back to work. No one comes out. The team returns. | M |

### Chapter F — The spreading (V2 9:40–14:30)

| # | Date | Event | Play |
|---|---|---|---|
| F1 | 30 Apr – 7 Nov SR 25 | **A craft leaves Home for the Red World.** "Stop passing the message that they are leaving us": the machines on Home are still working. | N |
| F2 | 12 Jan SR 28 | The home continent's stations report the growth moving into the Great Forest basin; whole districts go silent; refugees bring rough maps. How fast is it? How do we stop it? All survivors must work together. | W + M (map the growth) |
| F3 | 5–7 Feb SR 28 | Another craft leaves the Red World, different size and track; landing site unknown. The Peninsula and the Strait Isle are the most populated places left; their councils share night watches. Still no knowledge of the growth, no way to stop it. | N |
| F4 | 14 Feb – 17 Apr SR 28 | It comes down near **Westport** on the Peninsula's west coast. Evacuation roads opened. A local station: "Take the children; get off the river road; tell the harbour we're coming." | Sc + M (evacuation) |
| F5 | 17 Apr – 30 May SR 28 | From the hill: the growth lifts itself around new frames; machines keep adding pieces underneath; they are building. Drawings sent to the shelters. It is not "only a plant": it took the farm road this morning. **World counter (30 May SR 28): 9,238,856 known survivors.** | M |
| F6 | 10–11 Dec SR 28 | Electric fences and thermite do not stop it at Westport. Thick cords under the road; burn the top, it comes back through the drains. | M (defence: fixed failure) |
| F7 | 12 Dec SR 28 – 25 Jan SR 29 | Every attack gets villages burned. **Heat balls**: football-sized, gooey; within 30 minutes everything within 5 km is hot like an oven. No response to the plaques. The Archipelago and the Strait Isle are asked for help. | Sc |
| F8 | 23–24 Sep SR 29 | **Westport falls.** It heads for the most populated cores. "We can't escape." | F |
| F9 | 25 May SR 30 – 28 Sep SR 31 | To the Refuge: "You said help was coming, so we stayed. No help came. Who decided we were not worthy?" They gave drawings and reports of the growth to those leaving. The plaques are still where they were left. | Sc (a broadcast the Immortal hears) |
| F10 | 28 Sep SR 31 | The Refuge, the Strait Isle and the Archipelago keep trying to communicate. | N |
| F11 | 25 Dec SR 33 – 7 Jan SR 34 | The last craft goes from Home back to the Red World; the growth never stops. Sea transports from the Peninsula growth carry it to the Harbour City; its food is gone; "do not sail here for water". The Red World ship must have brought resources. | N, W |
| F12 | 14 Apr SR 36 | Reopened roads are cut again; food cannot reach the shelters. | M |
| F13 | Apr SR 36 – 22 Jul SR 37 | Alien transports from the Peninsula land on the Archipelago's southern island. Children inland, only the army stays; do what was learned from the Peninsula; send plaques to the growth; keep trying. | M (Archipelago landing defence) |
| F14 | 23 Jul SR 37 – 2 Apr SR 38 | Northern communities: another large craft has left the Red World toward Home; landing unknown; shelters prepared and grain moved inland. The aliens can cross water. | N |
| F15 | 3 Apr – 14 Jun SR 38 | **The craft lands on the southern Northland plain**; machines spread over the fields; receiving towns must share food. | Sc |

### Chapter G — The last refuge (V2 14:40–25:56)

| # | Date | Event | Play |
|---|---|---|---|
| G1 | 9–10 Aug SR 39 | All stations: **a new bright light beyond the outer planets**, moving inward very fast, probably years away. Nobody knows what it is. | F ("The second light") |
| G2 | 8–17 Nov SR 39 | Radio Lake Motten, host **Erik Sandvall**: **Lt-Col. Ingrid Vahl** tells a press conference that the machines that landed three weeks ago built strange buildings covered in metal sheets, no doors or windows, no aliens seen. When one machine fell, another pulled it aside and the rest kept working. The plaques were ignored. | N (a whole radio show) |
| G3 | 2 Dec SR 39 | A tall frame at a growth site falls; its lights go out and the nearby machines stop. The growth stays. **Hollis's crew** watch from the road: the first time a whole group of machines fails together. | M (observe; learn the frames power the machines) |
| G4 | 14 Jan SR 40 | Sea transports from the Peninsula growth land on the Strait Isle's west coast. Evacuation. The growth reaches the canal feeding the fields; the water smells wrong and animals will not drink. | M |
| G5 | 25 Mar SR 40 | Transports from the Strait Islands reach the Northern Peninsula. The growth is in the northern continent: slow, unstoppable. | N |
| G6 | 4 Aug SR 40 | **The Archipelago is falling.** Plaques do not work; overseas readers must not stop trying. | Sc |
| G7 | 25 Oct SR 42 | At a water plant: a steel bar jammed in a machine's joint bends, then the machine stops. The pumps run; shelters will have water tonight; families kept away. | M★ (the water plant) |
| G8 | 26 Oct SR 42 | A heat ball lands by the plant; spare pumps unreachable: "Leave them." | M (continuation, fixed loss) |
| G9 | 23–24 Feb SR 43 | Far Isles plain port: refugee ships from the Strait Isle arrive; families are here. No promise of another ship; the speaker will tell waiting families himself. | Sc |
| G10 | 12 Jul SR 43 | The Refuge: we will broadcast all we learned until our last tower falls; keep fighting, keep trying the plaques. | N |
| G11 | 10 Aug – 22 Sep SR 43 | Transports from the Northland growth unload on the Lakes Gulf. The shore cannot be defended while escorting families; the council orders the families taken: "Let them hear who decided." | M (convoy; choice of who stays is the player's, outcome fixed) |
| G12 | 22 Nov SR 44 – 15 Sep SR 46 | The last craft from Home reaches the Red World. The Lakes Country to the Refuge: no help expected, but losing ground; they know about the Peninsula, the Strait Isle and the Archipelago; grain left but machines block the roads; they will try to blow them up. The High Plains convoys have stopped too; people are hungry. "They did not even need to land here": first the grain roads, then repairs; one town after another stopped answering. | Sc + M (blow the road block) |
| G13 | 14 Aug SR 47 | **Commander Brannock** takes out the machines; the convoy moves; hold until the last vehicle is through. | M (combat) |
| G14 | Aug–Dec SR 47 | The Northlands: they hit the depots, the food is gone. They know humans need water and food and target it. Still no reaction to plaques. | N |
| G15 | 14 Dec SR 47 | The last delivery from the Red World supplies the Northland growth; supplies are cut; the Basin settlements are abandoned; some reach the Refuge on foot with information on the growth. | W + M (receive the walkers) |
| G16 | 15 Nov SR 48 – 16 Jan SR 49 | The last scheduled broadcast to the north; local stations must try on their own. "I need confirmation that somebody received this." Photos of the light are shown outside; the telescope is broken. | N |
| G17 | 2–3 Apr SR 49 | To the Refuge: still watching the new light. "I was a child when we first saw it. It is much brighter now. Please watch it yourselves." | N |
| G18 | 26 Jun – 3 Jul SR 49 | An alien transport from the Strait Isle's coast reaches the Far Isles plain port by sea. Move everyone inland. One more ship outward, not room for everyone. | M (who boards; fixed capacity) |
| G19 | 15 Dec SR 49 | "We can't promise the next convoy. These are the families we agreed to shelter; now ours come with them. Which road can you keep open?" | N |
| G20 | 2 Jan SR 51 | Clear of the harbour; repairs needed before the crossing; some stayed with seed and tools and are planting. Same times on the radio. | N |
| G21 | 3 Jan – 10 Apr SR 51 | The port is not usable; harvests can no longer be shared; the ship still answers: pass messages through it. "Tomorrow I'll try again." | N |
| G22 | 11 Apr – 17 Jul SR 51 | "Those plaques do nothing; the machines step on them." **All surviving pockets have fallen**: the Peninsula, the Archipelago, the Strait Isle, the Far Isles, the Northlands and the Lakes Country. Nobody is left but the Alpine Refuge. "If anyone outside the Refuge can hear this, answer." | F ("Nobody left but us") |
| G23 | 24–25 Dec SR 51 | Calls to the Northern stations, the Great River stations, the Far Isles: no answer. "Do we take them off the list?" "Maybe they listen but can't answer." | M (radio night shift) |
| G24 | 16 Mar SR 52 | The machines clear space; people think it is for the big ship. A daughter asks if they will see the sky again underground; "Yes." | M (family-less Moment: the Immortal and a child) |
| G25 | 17 Mar SR 52 | **The light is more than one**: compared images separate into several lights. | N |
| G26 | 11–14 Apr SR 52 | An image is lost; "do not call it anything yet, just keep recording." | N |
| G27 | 14 Apr SR 52 | **The Red World installations can no longer be seen** (the Vharr have struck them; the survivors learn why only in H6). | Sc |
| G28 | 19 Apr SR 52 | A smaller craft leaves the new fleet at the Red World for Home; it looks different from the old carriers. Keep the shelters open. | N |
| G29 | 20 Apr SR 52 | **It lands outside the settlement** in the Refuge. Different from the Bloom's ships. Nobody approach. The machines around them stop. A plaque is dropped 100 m away and backed away from. | F |
| G30 | 18 May SR 52 | **Something takes the plaque.** Four hours of nothing; the machines stay stopped; then the radios scream; jamming; "Get down!" | M (the bunker) |
| G31 | 19 May SR 52 | It is not an explosion, it is a **pattern**, the one on the plaques: a message in the old dot-and-dash code. Who can read it? An operator is sent. | F (Era 5 closing film) |

**World counter at the end of Era 5: ~30,450 known survivors** (V2 at SR 52).

### Chapter H — The Vharr (Era 6 opening, V3 0:00–9:20)

| # | Date | Event | Play |
|---|---|---|---|
| H1 | 19 May SR 52 | An elder tells the boy **Fridolin** the whole story (billions, the first aliens, the explosion, the Bloom, the plaques, the radio going silent, the flash at the Red World). One of the new ships has landed and **took the plaque**: they know we're here. | F (Era 6 opening film) |
| H2 | 20 May SR 52 | "We made contact. These are different aliens." The message, in dots and dashes: **"SURVIVOR — REINFORCEMENT ARRIVE."** | F |
| H3 | 21 May SR 52 | The ship is still outside Valley Town. In a couple of hours they learned enough of the language from the plaques. Recordings of speech are played to them; a small machine repeats the sounds: "Humans." "We can move the injured." "How many?" The clinic is put on the radio. | M★ (first conversation) |
| H4 | 23 May SR 52 | They give a name. Asked, they answer *VHAARR-A-KETH*; the humans settle on **the Vharr**. "Who are you? Why are you here?" gets no answer. | M |
| H5 | 23 May – 18 Jun SR 52 | "Can you stop the growth?" **The Bloom is a biological computer**; the growth and machines are parts of it; it was sent to prepare Home for its makers, who are still travelling. The flash at the Red World: the Vharr destroyed the Bloom's bases there and are building their own. The Bloom sent its makers a final report: they know humans survived. | F |
| H6 | Jun SR 52 | To all survivors: the makers are named **the Hollow**; the Bloom was their equipment; the Vharr destroyed it on the Red World; the Hollow are still coming. Two human crews will go with the Vharr to push the Bloom back and search old shelters. | N |
| H7 | 18 Jun SR 52 | On a strip the Vharr treated: the treatment stops the Bloom using the iron in its body; live cords remain underneath; crews go first. | M |
| H8 | 9 Jul SR 52 | The Bloom throws a heat ball at scouts; the Vharr fire; the scout is fine and shows them another ball in a shed. | M (spotting for the Vharr) |
| H9 | 19 Aug SR 52 | Two inspectors die: the dead surface collapses over live cords. "If a patch turns brown near your house, keep the children off it." | M (fixed loss) |
| H10 | 3 Oct SR 52 | A blast felt across the Refuge: the Vharr hit a Bloom operations centre hundreds of kilometres away. Nuclear? "We are clearing the growth." Vharr headquarters: the old freight yard at Valley Town. **The alliance**: humans cooperate with Vharr settlements on the Red World, the Cloud World and in the Belt in return for help taking Home back. Both observatories watch for the Hollow. | F + M (council vote) |
| H11 | 11 Dec SR 52 – 21 Aug SR 53 | **Corin Ashe** searches old stations with the Vharr. 37 people found on the Strait Isle: a human stepped out of the Vharr ship and asked if they needed a doctor; a woman held up a white sheet; her husband stayed inside until he heard a voice from his own shelter on the radio. | M★ (search party) |
| H12 | 21 Aug SR 53 – 17 Feb SR 54 | **Joel Merritt**, the Lakes Country: they came out with rifles (their radio broke two winters ago), then put the guns down; "that man won't let go of me." | M |
| H13 | 6 Nov SR 54 | 49 people at the Far Isles plain port, moving between farm sheds; offered a lift, they ask for their fields back; a boy wants to speak to a child his age. | M |
| H14 | 8–11 May SR 55 | **All six are breathing**: the first babies the Vharr grew from volunteers' cells leave their chambers in Refuge Town; parents can come in; **Nell** has been screaming since her chamber opened. **~30,000 humans and the Vharr.** The planet must be cleared. | F |

### Chapter I — Living with the Vharr (V3 9:20–17:10)

| # | Date | Event | Play |
|---|---|---|---|
| I1 | 11–16 May SR 55 | The Vharr take doctors overseas; medicines are still at the shelter; a warning about the Hollow must reach people asleep across the ocean. | N |
| I2 | 20 Oct SR 55 | The council votes yes to a Vharr **birthing centre** on the Strait Isle. Parents choose names; they want people in the nursery and lessons in their own language. "I want to speak to my own grandchild." | M (council) |
| I3 | 3 Jun SR 57 | A donor finds **two** girls in different nurseries. She asked for one. "You gave us the sample. We kept a copy." "That was my decision. I'm withdrawing permission. Do not use my cells again." "We will stop." | M★ |
| I4 | 14 Feb SR 58 | A mother asks if the chambers can bring back the son she lost. A baby grown from his cells would not know her. Clinics now ask every donor before releasing a sample; nobody can check if the Vharr keep older copies. (**The Immortal's Aren Moment**, Section 4.) | F + M |
| I5 | 30 Apr SR 58 – 6 Mar SR 59 | A blast blows windows in; the Vharr want to strike near the lake where people went looking for farmland. | M (get them out in time) |
| I6 | 12 Aug SR 59 | A Bloom factory found under ruins on the southern Northland plain, still working; an operator films machines leaving and sends it to the Vharr; three strikes destroy it; every machine in the valley stops. Scouts go to the old towns. | M (combat + film the factory) |
| I7 | 24 Jun SR 61 | Strait Isle: the Vharr order humans off the coast they just retook to place guns against the Hollow; offered transport to the northern continent. "We spent years trying to come home." | M (stand-off) |
| I8 | 28 Jan SR 63 – 3 Sep SR 64 | The Vharr destroy the Bloom's machines in the Archipelago; boats bring people back, armed and supplied; the growth still surrounds the city; tomorrow they move with the Vharr. | M |
| I9 | 28 Mar SR 68 | "I marked the shed. Hold fire! My spotter is still crossing the road." The Vharr fire. "When I send a mark, wait until one of us says everyone is out." | M★ (fixed: they fire) |
| I10 | 3 May – 11 Oct SR 68 | Night shift at the Valley Town nursery: one adult on the floor; a girl asks for her mother and the Vharr play a recording of her voice; the real mother is next door: take her rooms for ten minutes. | M (Moment) |
| I11 | 8 Jun SR 69 | The Vharr said a village was empty; **Tamsin Vey** went back and found twenty people in a cellar, banging on the door. "When they say nobody is left, check yourselves." | M |
| I12 | 16 Aug SR 73 – 12 Sep SR 74 | The Vharr take **forty humans to the Red World**, including the Northland operator who filmed the factory: inspect the old Bloom ruins, set up a human telescope for the Hollow, pictures straight home. Launch. | M (choose the crew; the Immortal can go) + F |
| I13 | 20 Jan SR 76 | On the Red World: ships assembled everywhere where nothing stood a year ago; huge observatories facing the stars. Ready for the Hollow? "Behind schedule." | F |
| I14 | 14 Jun SR 77 | A Red World photograph reaches a school in the Northlands; a child asks which star is the Hollow. Nothing visible yet; they will compare tomorrow. | M (teach the class) |
| I15 | SR 77 – 3 Sep SR 79 | Two young adults on the Peninsula ask about an inherited illness: they were grown **after** the donor told the Vharr to stop; she learns it 22 years later from their call. Doctors lock up samples. How many copies? No answer. | M★ |
| I16 | 15 Mar SR 81 | The Bloom brings down a Vharr ship at the Lakes Country; the other machines pull back; Bloom machines enter the settlement; evacuation to the harbour: "anyone with a boat". | M (evacuation) |
| I17 | 12 Sep SR 90 | 19 people die on the road from Delta Port: the Vharr fired on a Bloom building though they could see the people. | F |
| I18 | SR 90–92 | On the way to the Red World telescope, a crew member sees **a naked man behind glass**, not one of the crew; the Vharr escort blocks the door. The others think he has lost his mind. | M★ (the Red World corridor) |

### Chapter J — Steel for the Vharr (V3 17:10–23:07)

| # | Date | Event | Play |
|---|---|---|---|
| J1 | 3–12 Sep SR 92 | The Vharr's largest attack: a map of Bloom centres across three continents, some beside settlements. Evacuation help is refused (ships needed for the attack). **Six days.** | M×2 chain (evacuate) |
| J2 | SR 92–95 | An enormous Vharr structure outside Refuge Town; ships bring pieces from orbit; "preparation for the Hollow." | F |
| J3 | 21 Oct SR 95 | Seven road crew die in a Vharr strike while getting children off a bus; the Vharr promised to wait; the children survive. "We keep trusting them." | M (fixed loss) |
| J4 | 30 Jun SR 97 | **Oda** drives the first tractor back onto the last Great River farms; crews walk every road and count everyone back before giving the Vharr the shed's location. Farm back, everyone home. | M★ (the right way) |
| J5 | 22 Jan SR 100 | **Ruairi**: the Vharr want 80,000 t of steel at the River Gate by 1 March, "for the war with the Hollow". | M (strategic: steel) |
| J6 | 15 Aug SR 103 | A Bloom machine prepares beyond the ridge; no target is given to the Vharr until the last driver is home. | M |
| J7 | 1 Mar SR 104 | A five-year-old girl, grown from cells her mother refused, sees "clone" next to her name on the shelter list. "Be grateful they're helping us." | M (Moment) |
| J8 | 9 Apr SR 105 | A Vharr ship leaves the Red World for the Cloud World; containers look like the nursery chambers; "equipment for our settlements". | M (film the loading) |
| J9 | 6 Jun SR 106 | Would the Vharr leave if asked? "Their colonies are staying." The council votes to keep the alliance: who else can defend us? | M (vote) |
| J10 | 12 Jul SR 107 | Two thirds of the Bloom's land cleared; Delta coastal farms hold; inland it is back on the road. | W |
| J11 | 16 Jan SR 108 | **Over 1.9 million** humans; three in four born in Vharr chambers. **Madame Arlaud**, who put them all to bed, turns eighty. | F (celebration) |
| J12 | 2 Feb SR 108 | The southern night watch sees a moving point beyond the outer planets on three nights; the Vharr list no ship there; the Red World crew finds it too: several objects travelling together; positions sent to the Vharr. | M (observatory) |
| J13 | 6 Feb SR 108 | **The Hollow have reached the outer system. About 50 days.** "Good luck, everyone." | F (Era 6 closing film) |

### Chapter K — The Hollow arrive (Era 7 opening, V4 0:00–9:40)

| # | Date | Event | Play |
|---|---|---|---|
| K1 | 6 Feb SR 108 | An elder to those born after the catastrophe: the whole story, and "Does anyone trust them?" Nobody knows what the Vharr look like: only ships and machines. Maybe the machines are the Vharr. | F (Era 7 opening) |
| K2 | 7 Feb SR 108 | The Hollow have passed the Ringed Giant; weeks left. The Vharr keep their biggest ships at their own bases and do not say which settlements they will defend. Observatories must stay on the air. | N |
| K3 | 7–15 Feb SR 108 | The Vharr will defend Home but need all the steel humans can bring; shore towns, farms and fisheries must be cleared. Humans accept the steel, not the coast (famine risk). Vharr machines lift rails and demolish buildings for steel at Valley Town. The Peninsula and the Archipelago send ships without waiting; the Far Isles offer food. Human radio on separate power. Accept protection, prepare for the day they leave. | M (strategic) |
| K4 | 18 Feb – 16 Mar SR 108 | The first Hollow ships are inside the Giant's orbit. Positions to every settlement; emergency power. The Vharr want all observations routed through them; humans comply and also send them straight home. | N |
| K5 | Mar – 25 Apr SR 108 | **The Vharr fight the Hollow over the Archipelago**: flashes in the night sky; "get inside, away from windows"; Vharr debris falls on houses; people trapped. | M★ (rescue under the debris) |
| K6 | 7 May – 17 Jun SR 108 | The Hollow drop something from orbit deep into Bloom territory; it moves from the Delta; machines emerge from Bloom the Vharr called dead and strike food stores; positions sent to the Vharr; no reply. | M |
| K7 | 18 Sep SR 109 – 8 Feb SR 110 | A huge Vharr gun near Westport fires at a Hollow ship on the hill: the machine destroyed, but the land of three settlements ruined; farmers ask the Vharr to move the gun; no reply. | M |
| K8 | 25 Jul SR 110 | The Vharr demand more metal for Home's defence guns; builders cut frames out of homes. | M (strategic: whose houses) |
| K9 | 1 Jul SR 111 | **The great structure outside Refuge Town fires three times**: two people die from the blasts; the ground shakes; the third flash lights the valley for 30 seconds; the heat is immense. | F |
| K10 | 19 Sep SR 112 – 23 Jan SR 113 | Something hits the mountains (Hollow ship debris); buildings collapse at the north shelter; the gun keeps firing; "there are people under the rubble". At least a warning: one hour. Keep a radio on you. | M★ (rescue against the clock) |
| K11 | 15 Jun SR 113 – 6 Jul SR 114 | From the Giant station: no relief fleet is coming from the Vharr's **other colonies** (first time anyone hears of them). They ask for another round of iron and copper ore. Humans agree, but demand the plans and training to maintain Vharr technology themselves. | M (negotiation) |
| K12 | 3 Feb – 18 Nov SR 115 | The Vharr cut communications from their Cloud World stations. The Red World expedition recalls the capsules shipped there; rumours of humans grown on the Red World. "Return to your work." | N |
| K13 | 3–13 Feb SR 116 | **A Vharr base burns**; screams inside; about **a hundred people** found locked up, wet; some cannot stand; nobody recognises them; they speak no language; they recognise the base's interior, not pictures of Home. Frightened of us. | M★ |
| K14 | 15 Feb – 14 Jun SR 116 | The Vharr come to take them back; people block the door; one is trampled; when the rescued join the line the Vharr back off but cut food. The Far Isles send reserves. "We're not giving them back." A volunteer: "Make four of me." | M (stand-off) |
| K15 | 6 Mar SR 117 – 5 May SR 118 | One rescued woman asks to be called **Eia**; shown the planets she points at the Cloud World: the **Cloudborn**. She draws rooms of people in capsules and something going into their arms; asked how many, she fills a page with circles and turns it over. | M★ (learning to speak) |
| K16 | 5 May – 16 Jul SR 118 | One Cloudborn looks like **Teodor Brask** from two villages away, only younger: almost identical blood. He gave blood thirty years ago when the Vharr offered to help people have children. How many copies? | M |
| K17 | 13 Aug – 27 Sep SR 118 | Eia recognises the containers going to the Cloud World; some come back to Home with damaged parts; a camera is hidden in one. "Not on the open channels." | M (plant the camera) |
| K18 | 19 Jan – 12 Mar SR 119 | The Hollow hit a Vharr shipyard on the Red World with ships still inside; the Vharr order the humans out of the observatory: "the machinery is the priority." | M (evacuate the observatory) |

### Chapter L — The Cloudborn (V4 10:00–20:00)

| # | Date | Event | Play |
|---|---|---|---|
| L1 | Mar SR 119 | A Hollow carrier is hit near Home; more coming; every battle the Vharr demand more metal; humans win some fights but cannot supply them fast enough. | N |
| L2 | 13 Sep – 1 Oct SR 119 | **The camera returns**: the Vharr are cloning humans by the thousands, the same faces side by side, floor after floor of people held in place by the arms. Eia grew up in such a building; she covers the screen at the children. They work until they collapse; a machine takes away whoever stops answering. They have their own language. She points at the Vharr ship outside. | F ("The halls") |
| L3 | 17 Oct SR 119 – 11 May SR 120 | Eia knows which parts the Cloudborn use; her recording goes out in the next parts shipment with a way to reply. | M |
| L4 | 15–21 Jul SR 120 | A recording returns: 12,000 people live in that building. **They think Home's humans sent them there**: the Vharr said Home supplies people and the Cloud World supplies work. They want nothing to do with us. | Sc |
| L5 | Jul SR 120 | The Vharr pull a defender away from the Red World; another leaves Home; both go to the Cloud World: "it must not fall." | N |
| L6 | 26 Jul SR 120 | A hidden channel: the Cloudborn hide messages inside the Vharr supply traffic to repair bases on Home; Eia translates. | M |
| L7 | 30 Jul – 8 Aug SR 120 | Humans send recordings: Eia carried out of the burning base, the Vharr machine reaching for her, what the Bloom did to Home, Eia speaking over it in their language. Reply in 25 minutes; she cries: they understood, keep talking. | M★ |
| L8 | 17 Aug – 22 Nov SR 120 | More pictures: those halls were one camp; camps all around the Cloud World. **More than 16 million people.** | F |
| L9 | 5–22 Dec SR 120 | The Cloudborn find instructions to move their work to Home after the war if the Vharr win, with locations matching human towns, dated before the Hollow came. That is why the Vharr cleared the Bloom: they need room for these people. "We are cattle to them." | F |
| L10 | Jan – 23 Feb SR 121 | **50 million people** on the Cloud World. They ask if they can come; if there really is ground outside their buildings. Humans don't know how to bring or feed them, but cannot leave them. | M (council) |
| L11 | 10 Apr SR 121 | The first view outside a camp: **no ground**; the camp floats in the clouds ~50 km up; if it is damaged everyone dies; nowhere to run. | F |
| L12 | 27 Oct SR 122 | Red World: the Vharr destroyed a big Hollow carrier near Home in March; the Hollow destroyed another Vharr defender. Fewer ships on both sides; the fighting keeps returning. More steel. | N |
| L13 | 20 Apr – 7 Oct SR 123 | Another impossible list: 40,000 t of steel, 12,000 t of copper. Humans can't move 50 million people in their small ships; the Vharr can. Humans tell them they know about the camps: more Cloudborn on Home means more factories for their war. Silence, then they listen. | M★ (the bargain) |
| L14 | 24 May SR 124 | Eia explains the plan on the Cloud World: the Vharr must carry them; the promise is useful, faster work on Home. | M |
| L15 | 11 Jan – 11 Sep SR 125 | Fighting around the Cloud World worsens. The camps run the factories and weapons; the Vharr won't lose them, won't let them go: ships take what the Cloudborn build and leave the people. "Production must continue." | N |
| L16 | 9 Nov SR 125 – 23 Apr SR 126 | The Cloudborn built the Vharr passenger ships; they know the controls; they hide **extra passenger sections** between production lines: more ships than asked for. Drawings sent; they learn the route to Home while they build. | M (smuggle the route) |
| L17 | 28 Jul – 13 Nov SR 126 | The Vharr find the extra sections: machines drag workers off the floor; the rest are ordered back into capsules; no food until the material returns. | Sc |
| L18 | 5 Jun – 10 Aug SR 127 | Smaller pieces hidden across camps; drawings passed group to group. One question: if they get a ship to Home, will humans stop the Vharr taking them back? | M (the answer is the player's words; the promise is fixed) |
| L19 | SR 127–128 | **The Cloudborn break out**: a few thousand run for the ships they built, some barely able to walk. Humans resend the offer; the Vharr's ships need parts from human factories. | M★ (on the radio with them) |
| L20 | SR 128–129 | **They are aboard.** The Vharr send them the route to Home and let the ship go: "everyone will continue their work on Home." "We agreed to everything!" | F |

### Chapter M — The crossings (V4 20:00–26:20)

| # | Date | Event | Play |
|---|---|---|---|
| M1 | by 1 Nov SR 129 | **The first Cloudborn step off the ships**; some kneel when they touch the ground; a child puts a handful of earth in her mouth. | F |
| M2 | 1 Nov SR 129 – 4 Jan SR 131 | Vharr food keeps them alive, for work in return. "This is what we feared." Work on anything that feeds us ourselves. | M |
| M3 | Jan – 12 Apr SR 131 | **A Hollow ship destroys a passenger ship: 33,000 people.** Lost in the flash. The Vharr refuse escorts: "the people can be replaced." | F |
| M4 | 3 Sep – 11 Oct SR 133 | Lessons: the first learners teach the next; Eia translates; then history, songs, mistakes. They keep their own language. "No one here is born belonging to the Vharr." | M (teach) |
| M5 | 8 Nov SR 133 | Another ship lost after a Hollow attack: over 15,000 aboard. | N |
| M6 | SR 134–136 | Escorts refused again: the main battle comes first. Red World workshops study every weapon from the wrecks: "we need guns we can fire ourselves." | M |
| M7 | 7 Apr SR 136 – 4 Jun SR 138 | Human towns again where nobody lived for a lifetime; the Vharr send instructions for more work camps; people learn weapon-making from the Cloudborn; the Vharr no longer visit every town; their ships keep going to the fighting. "Our own food, guns and ships, before they stop needing us." | M (strategic) |
| M8 | 8 Aug SR 138 – 26 May SR 143 | Observatories see fewer Hollow ships return from each attack; no second fleet; they still have fuel and bases. The Vharr take almost everything some towns produce. Some Cloudborn speak without translation; others know only "work" and "emergency"; the children play our games and ask why the Vharr gave themselves the right to own anyone. | M (Moment) |
| M9 | 26 Oct SR 144 – 19 Apr SR 145 | Another passenger ship lost. Red World workshops take parts from Hollow wrecks; some Cloudborn know how to use them. Keep our ship drawings away from the Vharr: they are for protecting passenger ships, "but we all know what comes after." The Vharr are still making lists of who belongs in their camps. | M |
| M10 | SR 145–146 | **The weapon fires!** It jams at once, but the shot worked; the Cloudborn helped build it. | M★ (the test) |
| M11 | SR 146 – 11 Feb SR 148 | **231 people die in a weapon test.** The Vharr come for the wreckage before the bodies are found; surviving parts hidden; workshops go underground: "having nothing is killing people too." | F |
| M12 | 3–17 May SR 148 | Another passenger ship goes silent near Home: over 11,000 aboard. Armed ships not ready; the next passenger ship is already under way. | N |
| M13 | 4 Nov SR 148 – 3 Nov SR 149 | Vharr machines raid the weapon workshop before dawn, take engineers, fire on those who run after them. Get engineers and drawings out. | M★ (escape) |
| M14 | 18 Sep SR 150 | **Ha Joon-seo**, launch control: **the first human-made warship lifts off from the Peninsula.** "Every survivor, every Cloudborn helped make this possible." | F |

### Chapter N — The Great Reclamation (V4 26:20–38:16)

| # | Date | Event | Play |
|---|---|---|---|
| N1 | 12 Oct SR 154 | "**Projectile Charlie 10** fired, 01:00, tracking confirmed, **433 m/s** relative, on course, impact predicted in **46 hours**." | M★ (fire control) |
| N2 | 14 Oct SR 154 | **"*Defiance 1*, you hit."** The first fully human warship kills a Hollow ship. "We can fight for you now. We need more ships. But we got one." | F |
| N3 | 29 Mar – 9 Jul SR 155 | The Cloudborn build more escorts; the hardest parts still come from wrecks, yet the parts look "almost human-made". Leave enough metal for a second warship. A human defender kills a Hollow attacker near the Cloud World; the Vharr lose a ship near the Red World; "Red World, hold on." | M (strategic) |
| N4 | SR 155 – 1 Aug SR 157 | The Vharr order the warship building to stop; when their machines occupy the yards, crews stop supplying engine parts to the Vharr fleet; the machines leave. | M★ (the strike) |
| N5 | 12–14 Sep SR 158 | **A human defender destroys the Hollow ship attacking the Red World.** Years of it; two human ships and one Vharr defender lost. "The Red World is still ours to fight for." | M×2 chain (space battle phases) |
| N6 | 28 May SR 160 – 18 Apr SR 161 | From the camps: not enough ships for everyone; some stay to fight the Vharr from inside when the time comes. The Giant station: "We will stand with them." | Sc |
| N7 | 18 Apr SR 161 | The remaining Hollow ships fall back toward the Belt; records from Home, the Red World and the Cloud World show no new fleet: these are the survivors of the first invasion. Positions go out. | N |
| N8 | SR 161–163 | Human ships stay with the passenger routes; the Vharr want them in the main defence; refused: "tens of thousands of people are in those ships." | M |
| N9 | 23 Aug SR 163 | The Vharr take another Hollow base in the Belt; four human fighting ships lost in the war so far. | N |
| N10 | SR 163 – 24 Jan SR 167 | The Vharr go after the last ships; humans hold around Home and the Cloud World; the Vharr take the Hollow bases one by one. "I think we are going to survive this. But what happens next?" | M |
| N11 | 1 Feb – 25 May SR 167 | **The Vharr: the Hollow war is over.** No active Hollow warship found. Now: human weapons shut down; everyone born in a chamber returns to assigned work in the camps; lists for every city, including people who never saw the Cloud World. Refuse? The order is repeated. Some towns give up their weapons. | F |
| N12 | 31 Aug SR 167 | "After everything, they still think we belong to them." | N |
| N13 | 16 Dec SR 167 | **Tamsin Vey** and 23 volunteers leave Home hidden aboard a passenger ship. | M (the Immortal can be one) |
| N14 | 11 Apr SR 168 | They reach the Cloud World; the Cloudborn take them into a camp; they will prepare the attack on the control halls. | M |
| N15 | SR 168 – 27 Nov SR 175 | The Vharr start collecting people: roads closed, people taken from homes, on every continent. Their fleet is damaged but their guns can still level towns. Not one settlement at a time. | M |
| N16 | 15–18 Dec SR 175 | Human stations on Home, the Red World and the Cloud World on the private channel: every group ready before firing. The Cloud World cuts the Vharr control links as the fleet opens fire; Home battalions hit the machines outside towns at the same moment. The light delay is used: **nobody waits for a reply from another planet.** "Together, or they take us apart." | M★ (the plan) |
| N17 | SR 176 | **"It begins. *Laserpointer III* has opened fire on the Vharr."** Battalions move; the Vharr fire back; protect the people from the camps. | F |
| N18 | SR 176 | The Vharr turn their guns on the Great River towns: most were out; about 600 missing; parts of the Archipelago settlement go silent. | M |
| N19 | 20 Oct SR 176 | **Commander Okafor** aboard the *Spartan*: another Vharr ship destroyed; batteries keep firing. | M (space battle phase) |
| N20 | 9 Nov – 27 Dec SR 176 | **Drummer Battalion** on the Cloud World reaches the Vharr controls; Assault Group 2 holds the lower entrance; people climb out of capsules; they need the docking ring before it closes; heavy losses. | M★ (the Cloud World halls) |
| N21 | SR 177 | The Red World yards are in human hands; the Vharr can no longer repair there. | M |
| N22 | 14 Nov SR 177 | The last armed Vharr ship near the Cloud World destroys a human defender; hold the passenger ship back; keep firing. | M (space battle phase) |
| N23 | 15 Nov SR 177 | **The gun outside Refuge Town stops.** Battalions reached the control chamber and destroyed the Vharr inside; thousands lost getting there. Medical teams move up. Quiet. | M★ + F |
| N24 | 3–21 Sep SR 178 | The Vharr have lost their main yards on Home, the Cloud World and the Red World, and their Giant base; their last ships fall back toward the outer stations; human groups follow; if the Vharr reach a working base they can return. | N |
| N25 | SR 179 | The human attack group destroys the last armed Vharr ship near the Cloud World. | M |
| N26 | SR 179 | Four Vharr ships escape; no fuel to catch them: break off, keep watching, bring the ships home. | Sc |
| N27 | 22 Dec SR 179 | The last active Bloom installations are destroyed; towns without power; much to rebuild. | M (last Bloom site) |
| N28 | 5 Jan SR 180 | The remaining Vharr ships leave the system. Every alien base is human or destroyed; millions still on the Cloud World; towns without power; land still unlivable. "Nobody here belongs to the Vharr anymore." **The Great Reclamation is declared complete. "We are free. Long live humanity."** | F (Era 7 closing film) |

### Epilogue — Era 8 opening (V4 37:40–38:16)

| # | Date | Event | Play |
|---|---|---|---|
| Z1 | ~SR 580 | After a year of analysis, the Infrared Observing Network identifies a promising habitable-planet candidate around **the Twin Sun's lesser star**, at the start of the **400th anniversary** of the Great Reclamation. In *Radici* it is the first real lead toward the unknown planet of the resurrection. | F (Era 8 opening) |

---

## 7. What the player can and cannot change

- **Fixed (identical to the videos):** every event in Section 6, its order, its date and its numbers (deaths,
  survivors, ship losses). The simulation cannot prevent the landing, the explosion, the Bloom's spread, the fall
  of every refuge but one, the Vharr's arrival, the cloning, the Hollow war, the Cloudborn breakout, the uprising
  or the Reclamation.
- **Player-shaped:** who the named survivors are beyond the videos' named people, what the Immortal does in each
  mission (how a rescue goes, who boards a ship, what is said), which settlements the simulation lets grow between
  beats, side missions, Saelith's and Aren's last words (era-5 spec), and the personal Moments of Section 4.
- **Never:** the player cannot save Saelith and Aren, cannot stop the explosion, cannot make the plaques work.

---

## 8. Spacecraft and machines in the videos (for the Spacecraft Bible)

Riccardo's rule: every space machine seen or named must have a version that could really be built. Each machine
below has its engineering entry in the Spacecraft Bible, **§5.8** (`docs/spacecraft.md`, PR #10). The table lists
what the videos show, so the entries match them.

What real physics says about the events of the videos (details and sums in §5.8):

- **The Visitor's brightness (A3)** is real: a ship that brakes points its fusion exhaust ahead, so its plume points
  at Home.
- **Nuclear interceptions fail (Chapters C–D)** because in vacuum a nuclear warhead makes no blast wave: it must
  explode within a few km, and a craft that changes course in the last hours escapes that window.
- **The antimatter craft dives inside the innermost planet's orbit** to reach Home out of the Sun's glare, where
  sensors cannot look. Its payload (about 500–5,000 t of antimatter) is sized in the era-5 spec, §5.
- **The Vharr ships are slabs** because a tall pale plate is one huge radiator, kept edge-on to the enemy.
- **The Vharr gun** is a ground laser of gigawatts firing 30-second pulses: the valley glows because the air along
  the beam heats up.
- **Projectile Charlie 10 (N1):** 433 m/s for 46 hours is about 71,700 km. It is a slow, cold, dark guided round,
  invisible until it hits.
- **"About 50 days" (J13):** to stop at Home 50 days after the outer system, the Hollow fleet arrives at about
  2,100 km/s and brakes at about 0.05 g the whole way.

| Machine | Side | What the videos show |
|---|---|---|
| The Visitor / the Carrier | Hollow | Bright object from interstellar space; controlled course changes; long, bright braking burn into the inner system; enters Red World orbit; releases landers; parks for decades. |
| Red World landers and surface machines | Hollow (Bloom) | Small craft landed from orbit; ground machines that build, sample, strike rovers, travel beyond their area. |
| The Red Continent lander | Hollow | Leaves the Carrier, survives nuclear interception by changing course, lands intact in a desert, openings in the hull, a striking limb; destroyed by combined air and ground assault. |
| The antimatter craft | Hollow | Leaves the Carrier, passes inside the innermost planet's orbit, survives Shield interception, detonates over the home city with planet-wide effect. |
| The Bloom ships | Hollow | Visible to the naked eye when close; land on coasts; bring growth and resources; fly back to the Red World. Bloom sea transports cross oceans. |
| Contact-1 (orbiter, lander, rover), Contact-2, Contact-3 | Human | Reused qualified hardware; 203-day cruise; autonomous landing; rover with ramps and an automatic stop rule; relays through Contact-1's orbiter. |
| Survey orbiters around the Red World | Human | Already in orbit at SR 0. |
| Nuclear interceptors (SR 5) and **Shield** (space-based nuclear interceptors, SR 7–11) | Human | Interception attempts at the encounter; an "interception mission" sent toward the second craft. |
| Vharr fleet; smaller Vharr ship (landed in the Refuge); Vharr defenders; Vharr passenger ships; supply ships; Belt and Giant stations | Vharr | Tall, pale vertical slab shapes; a small machine that mimics speech; ship-sized defenders; passenger ships built by the Cloudborn. |
| Vharr shipyards and observatories on the Red World | Vharr | Ships assembled in the open; huge telescopes. |
| The Vharr gun outside Refuge Town and the gun near Westport | Vharr (ground) | Tall white structure built from pieces brought from orbit; each shot shakes the ground and lights the valley for 30 s; immense heat. |
| Cloud World floating camps | Vharr | Habitats floating ~50 km up in the clouds. |
| Hollow fleet, carriers, attackers, the object dropped from orbit | Hollow | Seen first as a moving light beyond the outer planets years ahead; several objects travelling together; reach the system in ~50 days from detection. |
| ***Defiance 1***, ***Spartan***, ***Laserpointer III***, human defenders, Red World human telescope | Human | First human warship lifts off from the Peninsula; fires the kinetic round **Projectile Charlie 10** at **433 m/s** relative with a **46-hour** flight time; later ships use laser weapons. |

---

## 9. Open points

1. **Roster.** The 50 characters of Era 5 in `04-characters.md` (C201–C250) belong to the industrial age that now moves
   to Era 4, and Eras 6–7 (C251–C350) need the invasion's people (the named survivors of Section 1.2, Eia, the
   Cloudborn, the Vharr voices). A separate rework of the roster is needed.
2. **The Hollow Harvester (C202).** Here it is the Carrier's mind. If Riccardo prefers it to be the antimatter craft,
   only Section 1.1 changes.
3. **Era 4 content.** Era 4 now carries industry, the network and, as its last chapter, the Visitor's first eleven
   years (105 hours in all). Its detail doc (`docs/eras/detail/era-4.md`, PR #16) has to take over Chapters A–D8.
