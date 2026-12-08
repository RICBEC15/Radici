# Era 6 — The Alliance (detailed)

Version 0.1 · 2026-12-08 · Owner: Riccardo (RICBEC15)

> **What this is.** Riccardo asked (2026-12-08) for a detailed text of every era: its discoveries and its major
> missions. This file covers **Era 6, The Alliance**. It follows, and never changes, the invasion story taken from
> Riccardo's reference videos (`docs/story/invasion-chronicle.md`, Chapters H–J, PR #12). It applies the mission
> rules of `docs/05-missions.md` (PR #11: every mission at most 30 minutes, almost never repetitive, plus films)
> and the Spacecraft Bible (`docs/spacecraft.md`, PR #10: every machine really buildable).
>
> **Story mode is the whole game (Riccardo, 2026-12-08).** The 500+ hours are story mode, not a short story plus
> free play. So in Era 6 every hour is story: the 50 major missions below are the spine, and the story arcs of
> Section 6 fill the rest of the era with authored story missions. The exact hours per era are being updated in
> `05-missions.md` §3; this file uses the current plan (**60 hours**) and scales with it (Section 6.3).
>
> The mission list is also in data form, `data/missions/era6-major.json`, and passes the mission checker
> (`tools/missions/check_missions.py`): 50 missions, 12 films, every mission 25 minutes or less by design
> (average 22), no archetype repeated within 8 missions.

---

## 1. The era in one page

**Years:** 19 May SR 52 → 6 Feb SR 108 (56 years). *SR = Sighting Reckoning: SR 0 is the year the Visitor was
first seen, the first year of Era 5.*

**Where it starts.** The end of Era 5: the antimatter bomb has killed almost everyone (Saelith and Aren among
them), the Bloom has taken the planet, every refuge but the Alpine Refuge has fallen, about **30,450 humans** are
left. A new fleet has struck the Red World. One of its ships lands outside the Refuge, picks up a plaque, and
answers in dots and dashes: **"SURVIVOR — REINFORCEMENT ARRIVE."**

**What happens.** A second alien power, **the Vharr**, offers an alliance: they clear the Bloom, humans work with
their colonies and give them steel. With the Vharr, humans search the dead world for survivors, retake coasts,
farms and cities, and refill the planet with children grown in **Vharr chambers**. Forty humans fly to the Red
World. Under the gratitude, things do not fit: the Vharr fire while people are still on the road, they kept copies
of donors' cells and grew children nobody agreed to, a naked man stands behind glass on the Red World, and warm
containers that look like nursery chambers fly to the Cloud World.

**How it ends.** **1.9 million** humans, three in four born in chambers. On 2 February SR 108 the southern night
watch sees moving points beyond the outer planets. On 6 February: **the Hollow have reached the outer system.
About fifty days.** Era 7, The War for the Sun, begins.

**The feeling.** Era 5 was loss. Era 6 is the long way back: rebuilding, children, farms, the first steel. And a
slow, quiet doubt. The player should end the era grateful to the Vharr and unable to trust them.

**The Immortal in Era 6.** No family any more. The Immortal is one of the oldest people alive and the only one who
remembers the world before. Their own story in this era: carrying grief (the list of the missing, the music box),
the question **"could Aren come back?"** answered no (the first time the resurrection seems impossible), the
**containment fragment** the Vharr recognise as Hollow work, and the **Watcher**, the probe that has watched Home
since Era 1, found again in the telescope plates.

---

## 2. Timeline

| SR | Date | Event (chronicle beat) | Kind |
|---|---|---|---|
| 52 | 19 May | The elder tells Fridolin the story; the Vharr message decoded (H1–H2) | Films |
| 52 | 21–23 May | First conversation; the name *Vharr* (H3–H4) | Missions ★ |
| 52 | May–Jun | The Bloom explained; the Hollow named (H5–H6) | Film, bulletin |
| 52 | Jun–Aug | Treated strips; spotting for the Vharr; two inspectors die (H7–H9) | Missions |
| 52 | 3 Oct | Blast at the horizon; **the alliance** voted (H10) | Film, mission ★ |
| 52–54 | Dec SR 52 – Nov SR 54 | Search parties: Strait Isle (37), Lakes Country, Far Isles (49) (H11–H13) | Missions |
| 55 | 8–11 May | **The first six chamber babies**, Nell among them; ~30,000 humans (H14) | Film |
| 55 | 20 Oct | Birthing centre on the Strait Isle voted (I2) | Mission |
| 57 | 3 Jun | A donor finds two girls: "We kept a copy" (I3) | Mission ★ |
| 58 | 14 Feb | "Can the chambers bring back my son?" (I4); the Immortal asks about Aren | Film, mission ★ |
| 59 | 12 Aug | The Bloom factory under the Northland plain destroyed (I6) | Mission |
| 61 | 24 Jun | Strait Isle stand-off: the Vharr want the coast for guns (I7) | Mission |
| 63–64 | | Return to the Archipelago (I8) | Mission |
| 68 | 28 Mar | "Hold fire!" — the Vharr fire with a spotter on the road (I9) | Mission ★ |
| 68–69 | | Night shift at the nursery; twenty people in a cellar the Vharr called empty (I10–I11) | Missions |
| 73–74 | Aug SR 73 – Sep SR 74 | **The forty fly to the Red World** (I12) | Mission ★, film |
| 76–79 | | Red World shipyards; school lesson; children grown after a donor said stop (I13–I15) | Film, missions |
| 81 | 15 Mar | A Vharr ship downed over the Lakes Country (I16) | Mission |
| 90 | 12 Sep | Nineteen die on the Delta Port road (I17) | Film |
| 90–92 | | **The naked man behind glass** on the Red World (I18) | Mission ★ |
| 92 | 3–12 Sep | The Vharr's largest attack: six days to evacuate (J1) | Mission chain ★ |
| 92–95 | | The great white structure rises outside Refuge Town (J2) | Film |
| 95 | 21 Oct | Seven road crew die getting children off a bus (J3) | Mission |
| 97 | 30 Jun | Oda's first tractor: the right way (J4) | Mission ★ |
| 100 | 22 Jan | 80,000 t of steel for the Vharr (J5) | Mission |
| 103–105 | | No target until the last driver is home; "clone" on a list; warm containers to the Cloud World (J6–J8) | Missions |
| 106 | 6 Jun | Would they leave? The council keeps the alliance (J9) | Mission |
| 107 | 12 Jul | Two thirds of the Bloom's land cleared (J10) | World event |
| 108 | 16 Jan | **1.9 million humans**; Madame Arlaud turns eighty (J11) | Mission, film |
| 108 | 2–6 Feb | Three nights of moving points; **the Hollow, about fifty days** (J12–J13) | Mission ★, closing film |

**World counter:** ~30,450 (SR 52) → ~30,000 (SR 55) → **1.9 million** (SR 108). These numbers are the videos' and
are fixed; who the survivors are is the simulation's.

---

## 3. Discoveries and technologies

Era 6 is not an age of human invention like Era 4. Humans start with 2030s knowledge and almost no industry, and
most of what changes comes from three sources: **learning the Bloom**, **learning the Vharr**, and **rebuilding what
was lost**. Each discovery below is unlocked by a mission (Section 5) and changes the simulation. Every one has a
real basis: nothing needs new physics.

### 3.1 Learning the Bloom

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis |
|---|---|---|---|---|---|
| D1 | **The Bloom is one computer** | 52 | Film E6-F03 (H5) | The Bloom's growth, cords, frames and machines are shown on the map as one network; cutting a frame stops its machines (learned in Era 5, G3). | Mycelial networks really share signals and nutrients over kilometres. |
| D2 | **Reading the brown crust** | 52 | E6-M04 The Brown Strip | Crews can mark treated ground as safe, unsafe or hollow. Fewer deaths on clearing missions. | Sounding hollow ground by tapping, as miners and avalanche crews do. |
| D3 | **The Bloom needs iron** | 52 | E6-M07 Iron Hunger | **Human Bloom treatment**: phosphate fertiliser and lime lock iron in wet soil. Humans can clear small patches without the Vharr. Works only on wet ground. | Phosphate binds iron into insoluble iron phosphate; iron-starving microbes is a real way to stop their growth. |
| D4 | **Ground radar for live cords** | 52–53 | E6-M08 Listening for Cords | Live cords under the crust show on the crew's tablet. Unlocks safer clearing and shows the Bloom regrowing toward water. | Ground-penetrating radar (in use since the 1970s). |
| D5 | **Factory hunting** | 59 | E6-M21 The Factory Under the Plain | Filmed machine traffic leads to buried factories; destroying one stops every machine in its valley. | Tracing supply lines back to the source. |
| D6 | **Clean water after the Bloom** | 55–57 | E6-M18 Clean Water | Filters and bypass pipes; the nursery and Refuge Town stop losing people to bad water. | Sand, charcoal and membrane filtration; isolating a contaminated reservoir. |
| D7 | **Seed from the ice** | 59–60 | E6-M22 Seeds from the Ice | Old crop varieties return to retaken farms; harvests grow faster across the era. | Seed vaults kept in permafrost (a real one opened in 2008). |

### 3.2 Learning the Vharr

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis |
|---|---|---|---|---|---|
| D8 | **The first shared vocabulary** | 52 | E6-M01 First Words, E6-M02 A Name | Talking to the Vharr becomes possible: a speech machine, then dot-and-dash, then a pidgin. Every later Vharr conversation uses this vocabulary, growing all era. | Learning a language from recordings and pointing, as field linguists do. |
| D9 | **Chamber birth** (Vharr) | 55 | Film E6-F05 | Children can be grown in chambers from donated cells. Population climbs from ~30,000 to 1.9 million. Humans use the chambers but cannot build them. | Artificial wombs: in 2017 lambs were kept alive for weeks in a fluid-filled "biobag". Growing a whole pregnancy is still beyond real medicine (R3). |
| D10 | **Donor consent and the sample lock** | 57–79 | E6-M17 Two Girls, E6-M33 Grown After No, E6-M34 The Sample Lock | A locked cold store and a donor register: from now on no human sample leaves without a signed yes. Nothing stops the Vharr using what they already hold. | Biobanks and informed-consent rules. |
| D11 | **Inherited illness in chamber children** | 77–79 | E6-M33 Grown After No | Genetic counselling for the first generation; some chamber-born families carry the same illness. | Clinical genetics. |
| D12 | **Space travel as passengers** | 73–74 | E6-M30 The Forty | Humans fly to the Red World on Vharr ships. They learn to live in rotating gravity and behind shielding, but not to fly the ships. | Spacecraft Bible §5.8 (Vharr ships, R3). |
| D13 | **What the gun is** | 92–95 | E6-M39 What the Gun Is | Humans understand the white structure: a gigawatt laser firing 30-second pulses, mostly radiator. Era 7 human ships copy the principle. | Spacecraft Bible §5.8 (R3; real high-power laser interceptors exist at small scale). |

### 3.3 Rebuilding what was lost

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis |
|---|---|---|---|---|---|
| D14 | **The rule of the mark** | 68 | E6-M27 The Rule of the Mark | A social rule, not a machine: no target goes to the Vharr until everyone is counted out. Deaths from Vharr fire drop when it spreads. | Danger-close procedures in real fire support. |
| D15 | **The saved archive** | 70s | E6-M29 The Old Archive | Era 4 science, medicine and maps return. Speeds every later rebuilding discovery. | Libraries and paper last; dead drives don't. |
| D16 | **Steel again** | 97–100 | E6-M42 Steel from Rails | An electric arc furnace at the River Gate. Humans make their own steel: needed for the 80,000 t and for Era 7's first warship. | Electric arc furnaces melt scrap steel (most steel recycling today). |
| D17 | **The first tractor** | 97 | E6-M41 The First Tractor | Mechanised farming returns to the Great River. Food stops being the limit on population. | Rebuilt engines on salvaged parts. |
| D18 | **The blink test** | 100s | E6-M47 The Blink Test | The southern night watch can find anything that moves against the stars. It is how humans see the Hollow first (J12). | The blink comparator, used to discover Pluto in 1930. |
| D19 | **Human telescope on the Red World** | 74 | E6-M30 The Forty | A 1–4 m human telescope on the Red World sends pictures straight home: humans watch the sky without the Vharr. | Spacecraft Bible §5.8 (R1). |

### 3.4 What the Immortal learns (personal discoveries)

| # | Discovery | SR | Unlocked by | What it means |
|---|---|---|---|---|
| P1 | **The fragment is Hollow work, from a weapon** | 52 | E6-M03 Under Glass | Confirms what only the Immortal suspected: the explosion was an antimatter device. The fragment stays with the Immortal for later eras. |
| P2 | **Aren cannot be grown back** | 58 | E6-M19 Could He Come Back? | No cell of Aren survived. The first time the resurrection seems impossible. |
| P3 | **The Watcher moved** | 70s | E6-M32 The Watcher in the Plates | The probe seen since Era 1 moved toward the Red World in the year the Visitor arrived. A thread toward the Immortal's origin. |
| P4 | **The Vharr hide something about humans** | 90–105 | E6-M36 Behind the Glass, E6-M46 Containers Like Chambers | The naked man behind glass and the warm containers. In Era 7 the truth comes out: the Vharr farm humans (the Cloudborn). |

---

## 4. Films

12 films, 40 minutes in all (inside the 12–16 per era of `05-missions.md` §7). Every film can be paused and
skipped and rewatched in the Theatre. Choices never happen in films.

| # | Film | Beat | Min |
|---|---|---|---|
| E6-F01 | The Elder's Story (era opening) | H1 | 5 |
| E6-F02 | Survivor, Reinforcement Arrive | H2 | 2 |
| E6-F03 | A Biological Computer | H5 | 4 |
| E6-F04 | The Blast at the Horizon | H10 | 3 |
| E6-F05 | All Six Are Breathing | H14 | 4 |
| E6-F06 | The Mother's Question | I4 | 3 |
| E6-F07 | Launch | I12 | 3 |
| E6-F08 | Behind Schedule | I13 | 3 |
| E6-F09 | The Road from Delta Port | I17 | 3 |
| E6-F10 | The Structure | J2 | 3 |
| E6-F11 | Eighty Candles | J11 | 3 |
| E6-F12 | About Fifty Days (era closing) | J13 | 4 |

Plus about 20 **news bulletins** on the radio between missions (the chronicle's N beats, H6, I1, and the news of
every retaken town), each under a minute.

---

## 5. The 50 major missions

In story order. ★ = spine mission (cannot be skipped). Times are design budgets (travel + play + talk + scenes),
always 25 minutes or less, so even slow players stay under 30. "New" missions are not in the videos: they carry the
era's discoveries and the Immortal's own story, and change none of the videos' events. Where an outcome is
**fixed** it is because the videos fix it (chronicle §7); the player still decides how it unfolds.

34 missions come from the chronicle beats (the J1 evacuation is a 2-part chain) and 16 are new.

### Chapter H — The Vharr (SR 52–55)

**E6-F01 · Film · The Elder's Story** (5 min, beat H1). Underground in the Alpine Refuge an elder tells the boy Fridolin everything, from the billions to the flash at the Red World. A ship has landed and taken the plaque: they know we are here.

**E6-F02 · Film · Survivor, Reinforcement Arrive** (2 min, beat H2). The radio room decodes the dots and dashes. The first words any alien has ever said to humans.

**E6-M01 · First Words ★** · chronicle H3 · `first_contact` / talk · 23 min · lead: Ingrid Vahl  
Walk out to the Vharr lander outside Valley Town with a speaker and the plaque recordings. Build a first vocabulary, one word at a time, and get the clinic on the radio.  
*Twist:* The little machine answers in your own recorded voice, asking how many are hurt.

**E6-M02 · A Name ★** · chronicle H4 · `decode` / craft · 23 min · lead: Erik Sandvall  
Turn hours of clicks and sounds into a name: VHAARR-A-KETH, the Vharr. Every question about who they are goes unanswered.  
*Twist:* Asked why they came, the machine is silent for an hour, then asks only how many children there are.

**E6-F03 · Film · A Biological Computer** (4 min, beat H5). The Vharr explain the Bloom: one living computer, sent ahead to prepare Home for its makers. The flash at the Red World was the Vharr burning its bases. The Bloom has already reported that humans survived.

**E6-M03 · Under Glass ★** · new (not in the videos) · `trade_deal` / talk · 22 min · lead: the Immortal  
The Immortal shows the Vharr the containment fragment from the crater. They want it. Bargain: what they tell you about it against what they get to scan. The fragment always stays with the Immortal.  
*Twist:* Their machine names the alloy at once: Hollow work, from a weapon.

**E6-M04 · The Brown Strip** · chronicle H7 · `scout_unknown_land` / explore · 21 min · lead: Hollis  
The crews go first onto a strip the Vharr treated. Tap, probe and mark the ground so the next crews know where it holds.  
*Twist:* The brown crust rings hollow: the cords are still alive underneath.

**E6-M05 · Spotter** · chronicle H8 · `field_observation` / stealth · 22 min · lead: Hollis  
The Bloom throws a heat ball at scouts. Creep in, read the Vharr fire onto the right target, and find out what the Bloom was guarding.  
*Twist:* The scout you came to save is fine, and points you to a second heat ball hidden in a shed.

**E6-M06 · Where the Ground Turns Brown** · chronicle H9 · `escape_the_hazard` / action · 21 min · lead: Hollis  
The dead surface caves in over live cords. Get the inspection team out. Two of them die whatever you do (fixed); how many others live depends on you.  
*Fixed outcome, no twist.*

**E6-M07 · Iron Hunger ★** · new (not in the videos) · `experiment` / craft · 23 min · lead: Lio Tan  
Why does the Vharr treatment work? Test soil, ash and old fertiliser on Bloom samples until you see it: the Bloom needs iron. Phosphate and lime lock the iron away. Humans now have a treatment of their own.  
*Twist:* It only works on wet ground: the dry strips still need the Vharr.

**E6-M08 · Listening for Cords** · new (not in the videos) · `recover_lost_tech` / craft · 23 min · lead: Corin Ashe  
Rebuild a ground-penetrating radar from a pre-war survey depot, so crews can see live cords under the brown crust before they step on it.  
*Twist:* The radar shows the live cords slowly growing back toward the river.

**E6-F04 · Film · The Blast at the Horizon** (3 min, beat H10). A blast felt across the Refuge: the Vharr hit a Bloom centre hundreds of kilometres away. Their headquarters will be the old freight yard at Valley Town.

**E6-M09 · The Alliance Vote ★** · chronicle H10 · `alliance_oath` / talk · 23 min · lead: Ingrid Vahl  
The council votes on the alliance: humans work with the Vharr colonies on the Red World, the Cloud World and the Belt; the Vharr help take Home back. Argue, persuade, vote. It passes (fixed); the margin and who stands with you are yours.  
*Twist:* The Vharr ask for no signature, only the count of votes.

**E6-M10 · Thirty-Seven ★** · chronicle H11 · `lost_person` / explore · 23 min · lead: Corin Ashe  
Fly with the Vharr to the Strait Isle and search the old shelters. Thirty-seven people, a white sheet held up at a door, and a man who will not come out.  
*Twist:* The husband only comes out when he hears a voice from his own shelter on the radio.

**E6-M11 · The Boy Who Won't Look Up** · new (not in the videos) · `escort` / talk · 22 min · lead: Fridolin  
Fridolin, the boy from the opening film, has not looked at the sky since the lander came. Take him to see it.  
*Twist:* He is not afraid of the Vharr: he is afraid every bright light is the bomb again.

**E6-M12 · The Music Box** · new (not in the videos) · `family_day` / explore · 20 min · lead: Aren (memory)  
On a search, the Immortal finds a music box like Aren's in a dead family's house. A playable memory of an ordinary evening at home in Era 4, and the way back out of it.  
*Twist:* In the memory Aren asks you a question he never asked in life.

**E6-M13 · Rifles at the Door** · chronicle H12 · `win_a_skeptic` / action · 23 min · lead: Joel Merritt  
In the Lakes Country survivors come out with rifles. Nobody fires. Get the guns down.  
*Twist:* Their radio broke two winters ago: they believe they are the last people alive.

**E6-M14 · Our Fields Back** · chronicle H13 · `found_a_place` / strategy · 23 min · lead: the Far Isles farmers  
Forty-nine people on the Far Isles plain refuse a lift: they want their fields. In compressed time, help them keep and replant the farm instead of leaving.  
*Twist:* A boy asks only to talk to a child his age, and the radio finds one.

**E6-F05 · Film · All Six Are Breathing** (4 min, beat H14). Refuge Town: the first six babies grown by the Vharr from volunteers' cells leave their chambers. Nell has not stopped screaming. About 30,000 humans, and the Vharr.

**E6-M15 · The Evening List** · new (not in the videos) · `memorial` / talk · 19 min · lead: the Immortal  
Every evening the radio reads the list of the missing. Tonight the Immortal reads it, for the last time, and hands it on.  
*Twist:* A survivor reads Saelith's and Aren's names before you can.

### Chapter I — Living with the Vharr (SR 55–92)

**E6-M16 · A Nursery in Our Language** · chronicle I2 · `shape_a_law` / talk · 23 min · lead: Madame Arlaud  
The council votes on a Vharr birthing centre on the Strait Isle. Win the terms: names chosen by parents, people in the nursery, lessons in their own language.  
*Twist:* The Vharr agree to everything except parents staying in the nursery at night.

**E6-M17 · Two Girls ★** · chronicle I3 · `who_did_it` / explore · 23 min · lead: Agnete Roos  
A donor finds two girls in two nurseries. She asked for one. Trace the second child, and stand beside her when she withdraws permission.  
*Twist:* The Vharr answer at once and politely: 'You gave us the sample. We kept a copy.'.

**E6-M18 · Clean Water** · new (not in the videos) · `reroute_water` / strategy · 23 min · lead: Madame Arlaud  
The nursery needs clean water and the Bloom spoiled the reservoir. Find the cord, bypass the reservoir and rebuild the filters in compressed time.  
*Twist:* The old pipes are clean; the Bloom got into the reservoir through a single cord.

**E6-F06 · Film · The Mother's Question** (3 min, beat I4). A mother asks if the chambers could bring back the son she lost. A baby grown from his cells would not know her.

**E6-M19 · Could He Come Back? ★** · chronicle I4 · `pilgrimage` / explore · 20 min · lead: the Immortal  
The Immortal asks the Vharr the same question about Aren. The answer is the same, and worse. Go to the crater with what is left: carve his name. The first time the resurrection seems impossible.  
*Twist:* There is nothing to grow him from: no cell of Aren survived the blast.

**E6-M20 · Before the Strike** · chronicle I5 · `escape_the_hazard` / action · 22 min · lead: Tamsin Vey  
Families went looking for farmland by the lake; the Vharr want to strike there. Get them out before the strike.  
*Twist:* The Vharr move the strike forward by an hour while you are still inside.

**E6-M21 · The Factory Under the Plain** · chronicle I6 · `hidden_enemy` / stealth · 23 min · lead: Sigrun Ahl  
A Bloom factory still runs under ruins on the southern Northland plain. Get close, film the machines leaving, send it to the Vharr, and watch the strikes from cover.  
*Twist:* After the third strike every machine in the valley stops at once.

**E6-M22 · Seeds from the Ice** · new (not in the videos) · `hunger_run` / explore · 23 min · lead: Sigrun Ahl  
The retaken farms have no seed. Reach the old seed vault in the northern ice and bring back what still lives.  
*Twist:* The cooling failed years ago: only the deepest boxes still grow.

**E6-M23 · We Spent Years Coming Home** · chronicle I7 · `peace_talks` / talk · 23 min · lead: Corin Ashe  
The Vharr order humans off the coast they just retook, to place guns against the Hollow. A stand-off at the water's edge.  
*Twist:* The Vharr offer transport so fast that it was planned before the coast was retaken.

**E6-M24 · Back to the Archipelago** · chronicle I8 · `battle_from_the_front` / action · 23 min · lead: the Archipelago crews  
After the Vharr break the Bloom's machines, boats bring people back to the Archipelago, armed and supplied. Lead one landing.  
*Twist:* The city is still ringed by growth: you go in by boat, at night.

**E6-M25 · Ten Minutes** · chronicle I10 · `outsider_in` / stealth · 23 min · lead: Madame Arlaud  
Night shift at the nursery, one adult on the floor. A girl asks for her mother; the Vharr play a recording. The real mother is next door. Get her in for ten minutes.  
*Twist:* The girl knows the recording is not her mother: she wants the voice next door.

**E6-M26 · Hold Fire ★** · chronicle I9 · `ambush` / action · 22 min · lead: Hollis  
Mark a Bloom shed for the Vharr while your spotter crosses the road. They fire. Whether the spotter lives depends on what you did before the mark.  
*Twist:* You send the mark, your spotter is still crossing the road, and they fire anyway (fixed).

**E6-M27 · The Rule of the Mark** · new (not in the videos) · `shape_a_law` / strategy · 23 min · lead: Hollis  
Make 'nobody sends a mark until one of us says everyone is out' the rule of every crew on every continent, before the next strike.  
*Twist:* The Vharr never object: they simply never mention it.

**E6-M28 · Nobody Left** · chronicle I11 · `lost_person` / explore · 22 min · lead: Tamsin Vey  
The Vharr said the village was empty. Go back with Tamsin Vey and check yourselves.  
*Twist:* The village the Vharr called empty has twenty people locked in a cellar.

**E6-M29 · The Old Archive** · new (not in the videos) · `archive_rescue` / action · 22 min · lead: Lio Tan  
The Vharr will clear a Bloom-covered city tomorrow. Its archive holds the science, medicine and maps of Era 4. Get out what you can before the strike.  
*Twist:* The drives are dead; the paper library in the basement survived.

**E6-M30 · The Forty ★** · chronicle I12 · `launch_window` / strategy · 23 min · lead: Sigrun Ahl  
The Vharr will fly forty humans to the Red World: inspect the Bloom's ruins and set up a human telescope for the Hollow. Choose the crew and prepare the gear before the launch. The Immortal can go.  
*Twist:* The Vharr refuse one candidate without saying why.

**E6-F07 · Film · Launch** (3 min, beat I12). The forty leave Home on a Vharr ship. Pictures come straight home.

**E6-F08 · Film · Behind Schedule** (3 min, beat I13). The Red World a year later: ships assembled in the open where nothing stood, huge observatories facing the stars. Ready for the Hollow? 'Behind schedule.'

**E6-M31 · Which Star Is the Hollow?** · chronicle I14 · `apprentice` / talk · 22 min · lead: the Northland teacher  
A Red World photograph reaches a school in the Northlands. Teach the class how to look at the sky, and how to compare tomorrow with today.  
*Twist:* A child spots a moving dot the adults missed; tomorrow it has moved again.

**E6-M32 · The Watcher in the Plates** · new (not in the videos) · `the_immortal_trace` / explore · 21 min · lead: the Immortal  
Old sky plates saved from the archive and new frames from the Red World telescope: somewhere in both is the Watcher, the probe that has watched Home since Era 1.  
*Twist:* The Watcher moved toward the Red World in the year the Visitor arrived.

**E6-M33 · Grown After No ★** · chronicle I15 · `heal_the_sick` / talk · 23 min · lead: Agnete Roos  
Two young adults on the Peninsula ask about an inherited illness. Find the cause, and the donor.  
*Twist:* They were grown after she said stop, and she learns it from their call, 22 years later.

**E6-M34 · The Sample Lock** · new (not in the videos) · `raise_defenses` / craft · 23 min · lead: Agnete Roos  
Build a locked cold store and a donor register so no human sample leaves without a signed yes. Nobody can check what the Vharr already hold.  
*Twist:* The Vharr ask for a key, and the doctors give them none.

**E6-M35 · Anyone with a Boat** · chronicle I16 · `disaster_relief` / action · 22 min · lead: Joel Merritt  
The Bloom brings down a Vharr ship over the Lakes Country; its machines walk into the settlement. Get everyone to the harbour and onto anything that floats.  
*Twist:* The Bloom machines stop at the water's edge: they will not cross.

**E6-F09 · Film · The Road from Delta Port** (3 min, beat I17). Nineteen people die on the road from Delta Port. The Vharr fired on a Bloom building though they could see them.

**E6-M36 · Behind the Glass ★** · chronicle I18 · `strange_sign` / explore · 21 min · lead: Sigrun Ahl  
On the way to the human telescope on the Red World, a door is open: behind the glass a naked man who is not one of the crew. Play as the Immortal if they went with the forty, otherwise as Sigrun.  
*Twist:* The Vharr escort blocks the door, and the others say you have lost your mind.

### Chapter J — Steel for the Vharr (SR 92–108)

**E6-M37 · Six Days, Part 1 ★** · chronicle J1 · `guide_a_migration` / strategy · 23 min · lead: Ingrid Vahl  
The Vharr's largest attack: Bloom centres on three continents, some beside settlements. Six days. Plan the evacuation on the map.  
*Twist:* The Vharr refuse ships: they are needed for the attack.

**E6-M38 · Six Days, Part 2 ★** · chronicle J1 · `crossing` / action · 23 min · lead: Commander Brannock  
Drive the last convoy over the pass before the strikes begin.  
*Twist:* The pass is the Bloom's own road, and its machines are on it.

**E6-F10 · Film · The Structure** (3 min, beat J2). Pieces come down from orbit and an enormous white structure rises outside Refuge Town. 'Preparation for the Hollow.'

**E6-M39 · What the Gun Is** · new (not in the videos) · `field_observation` / explore · 23 min · lead: Lio Tan  
Measure the structure from the hills: power lines, coolant, the white skin. Work out what it is before the Vharr say: a gigawatt laser.  
*Twist:* Most of the tower is radiator: it is a weapon that must cool for hours between shots.

**E6-M40 · The Bus** · chronicle J3 · `escape_the_hazard` / action · 22 min · lead: Ruairi  
The road crew is getting children off a bus when the strike comes. The children live; seven crew die (fixed).  
*Twist:* The Vharr promised to wait.

**E6-M41 · The First Tractor ★** · chronicle J4 · `scout_unknown_land` / explore · 23 min · lead: Oda  
The right way: walk every road, count everyone back, only then give the Vharr the shed. Then Oda drives the first tractor onto the last Great River farm.  
*Twist:* Oda will not start the tractor until the last name is called.

**E6-M42 · Steel from Rails** · new (not in the videos) · `recover_lost_tech` / craft · 23 min · lead: Ruairi  
Rebuild an electric arc furnace from Era 4 ruins at the River Gate. Humans will make steel again.  
*Twist:* The scrap that melts cleanest comes from the old Shield interceptor works.

**E6-M43 · Eighty Thousand Tonnes** · chronicle J5 · `trade_deal` / talk · 24 min · lead: Ruairi  
80,000 tonnes of steel at the River Gate by 1 March, 'for the war with the Hollow'. Whose rails, whose roofs, whose tools?  
*Twist:* The Vharr accept the rails but will not say what the steel becomes.

**E6-M44 · No Target Yet** · chronicle J6 · `raid_defense` / action · 22 min · lead: Commander Brannock  
A Bloom machine prepares beyond the ridge. Hold the road; give the Vharr no target until the last driver is home.  
*Twist:* The last driver home is the one who wanted the strike fastest.

**E6-M45 · The Word Next to Her Name** · chronicle J7 · `settle_a_quarrel` / talk · 21 min · lead: Agnete Roos  
A five-year-old reads 'clone' next to her name on the shelter list. 'Be grateful they are helping us.' Settle it.  
*Twist:* Her mother refused the cells, and now fights for her to keep the name.

**E6-M46 · Containers Like Chambers** · chronicle J8 · `hidden_enemy` / stealth · 23 min · lead: Sigrun Ahl  
A Vharr ship leaves the Red World for the Cloud World. Get close enough to film the containers: they look like nursery chambers. 'Equipment for our settlements.'  
*Twist:* The containers are warm.

**E6-M47 · The Blink Test** · new (not in the videos) · `experiment` / craft · 24 min · lead: the southern night watch  
Teach the southern night watch to blink two plates of the same sky to catch anything that moves.  
*Twist:* The first moving point the new method finds is a Vharr ship nobody announced.

**E6-M48 · Would They Leave?** · chronicle J9 · `schism` / talk · 23 min · lead: Ingrid Vahl  
Would the Vharr leave if asked? The council splits. It votes to keep the alliance (fixed): who else can defend us? What the losers do next is yours.  
*Twist:* The Vharr answer before anyone has asked them officially: 'Our colonies are staying.'.

**E6-M49 · Madame Arlaud's Children** · new (not in the videos) · `festival` / explore · 22 min · lead: Madame Arlaud  
Over 1.9 million humans, three in four born in Vharr chambers. Madame Arlaud, who put them all to bed, turns eighty. The whole Refuge comes.  
*Twist:* The Vharr send a gift nobody can work out how to open.

**E6-F11 · Film · Eighty Candles** (3 min, beat J11). Madame Arlaud's birthday, seen from the back of the hall: the first generation born after the catastrophe.

**E6-M50 · Three Nights ★** · chronicle J12 · `field_observation` / talk · 24 min · lead: the southern night watch  
On three nights the southern night watch sees a moving point beyond the outer planets. The Red World crew finds it too. Send the positions to the Vharr.  
*Twist:* The Vharr list no ship there.

**E6-F12 · Film · About Fifty Days** (4 min, beat J13). Era 6 closing film. The Hollow have reached the outer system. About fifty days. 'Good luck, everyone.'

---

## 6. The rest of the era: story arcs

Riccardo's rule (2026-12-08) is that the 500+ hours are **story mode**. The 50 major missions are about 19 hours
including films. The other ~40 hours of Era 6 are **story arcs**: authored chains of story missions with named
people, played between the major missions. They follow the same rules (≤ 30 min each, chains of at most 3 in a
row, variety rules V1–V10), and the major missions above stay the spine. The Mission Director (`05-missions.md`
§6) offers the next arc mission in the Interlude; the player picks which arc to follow next.

### 6.1 The arcs

| Arc | Missions | What it is | Where it ties into the spine |
|---|---|---|---|
| **A. The Refuge years** | ~12 | Life underground and then above ground in the Alpine Refuge: rationing, the council, the first market, the first wedding after the catastrophe, the tunnels opened to the sky. | Before and after E6-M09 (the alliance vote) |
| **B. Taking back the coasts** | ~28 | Seven regions, about 4 missions each: the Strait Isle, the Archipelago, the Northlands, the Lakes Country, the Far Isles, the Delta coast, the Peninsula. Clearing growth, reopening a harbour, a town's first night with lights on. | Each region opens with its search mission (E6-M10, M13, M14...) |
| **C. The chamber children** | ~14 | Nell's life from the screaming baby of SR 55 to a woman of 53 in SR 108, and the first generation around her: school, the word "clone", her own chamber-born daughter. | E6-F05, E6-M25, E6-M45, E6-M49 |
| **D. The forty** | ~12 | The Red World expedition: the old Bloom ruins, building the telescope, the Vharr shipyards, letters home, the crew member nobody believes. | E6-M30 → E6-M36, E6-M46 |
| **E. The searchers** | ~10 | Corin Ashe and Tamsin Vey's search flights to every old station: who is still alive, and who does not want to be found. | E6-M10, E6-M28 |
| **F. Steel and power** | ~10 | Ruairi and the River Gate: rails, scrap, the first furnace, the first power line, the steel quota. | E6-M42, E6-M43 |
| **G. The Immortal** | ~12 | Grief and what comes after: Fridolin growing up (and old) beside the Immortal, the fragment, the Watcher, the people who remember the Immortal from older myths, and the question of whether to love again (the player decides; nothing is forced). | E6-M03, M11, M12, M15, M19, M32 |
| **H. Consent** | ~8 | Agnete Roos and the donors: the register, the doctors who lock the samples, the families of children nobody asked for. | E6-M17, M33, M34 |
| **I. Learning the Vharr** | ~8 | The pidgin grows: lessons, misunderstandings, the first Vharr joke nobody laughs at, the fact that nobody has ever seen a Vharr body. | E6-M01, M02, M23 |
| **J. Trust and doubt** | ~6 | Every incident of Vharr fire, the council factions for and against the alliance, the people who start keeping their own records. | E6-M26, M40, M48 |
| | **~120** | **≈ 40 hours** at ~20 minutes each | |

### 6.2 Era 6 in numbers

| | Count | Hours |
|---|---|---|
| Major missions (Section 5) | 50 | 18.7 |
| Films (Section 4) | 12 | 0.7 |
| Story-arc missions (Section 6.1) | ~120 | ~40 |
| **Era 6 story mode** | **~170 missions** | **~60** |

### 6.3 If the era's hours change

`05-missions.md` §3 is being updated for Riccardo's 2026-12-08 decision. Whatever hours it gives Era 6, the
**major missions and films stay as they are** and only the arcs grow or shrink: about 3 more arc missions per
extra hour, spread over the arcs in proportion to the table above. With more hours, arcs B (one more region) and C
(Nell's generation) grow first.

---

## 7. Key characters

The survivors' names are the original names from the chronicle (§1.2; the videos' names were changed because some
are real people). Characters marked *new* are not in the videos.

| Character | Who they are | In Era 6 |
|---|---|---|
| **The Immortal** | The player. | One of the oldest people alive; grief, the fragment, Aren's question, the Watcher. Can be one of the forty. |
| **Fridolin** | The boy of the opening film (about 8 in SR 52). | Afraid of every bright light (E6-M11); grows up beside the Immortal; an old man of about 64 when the Hollow are seen. |
| **Lt-Col. Ingrid Vahl** | The Refuge's officer from the Era 5 press conferences. | Leads the first contact and the council votes; plans the six-day evacuation. |
| **Erik Sandvall** | The Radio Lake Motten host. | Runs the radio room that decodes the Vharr; voice of the bulletins. |
| **Hollis** and crew | The road crew from Era 5 (G3). | The clearing crews: brown crust, spotting, "Hold fire!", the rule of the mark. |
| **Commander Brannock** | Era 5 convoy fighter (G13). | Drives the last convoy in the six days; holds the ridge. |
| **Lio Tan** | Era 5 engineer whose people sent the pump instructions. | The Refuge's scientist: iron hunger, the archive, what the gun is. |
| **Corin Ashe** | Search-party leader. | Strait Isle search, ground radar, the coast stand-off. |
| **Joel Merritt** | Survivor of the Lakes Country. | The rifles at the door; later the harbour evacuation (E6-M35). |
| **Tamsin Vey** | Search volunteer. | "When they say nobody is left, check yourselves." In Era 7 she volunteers for the Cloud World. |
| **Nell** | The first chamber baby (SR 55). | The face of the chamber generation (arc C). |
| **Madame Arlaud** | Nursery mother. | The nursery's terms, the night shift, her 80th birthday. |
| **Oda** | Anselm's sister. | Drives the first tractor back onto the Great River farms. |
| **Ruairi** | Great River crew. | The steel: the furnace, the 80,000 tonnes, the bus. |
| **Agnete Roos** *(new)* | The donor of I3 and I15 (the videos do not name her). | "Do not use my cells again." Finds out 22 years later that they did. |
| **Sigrun Ahl** *(new)* | The Northland operator who films the factory and flies with the forty (unnamed in the videos). | The factory, the seed vault, the Red World, the warm containers. |
| **The southern night watch** | Observers at the southern observatory. | The blink test; the first to see the Hollow. |
| **The Vharr** | The second alien power. Nobody has seen one: only ships, machines and a speech machine. | Allies who save humanity and hide what they do with it. |
| **Saelith and Aren** | Dead since Era 5. | Only in memories (E6-M12) and on the list of the missing (E6-M15). |

**Roster note.** The 400-character roster (`04-characters.md`) still has the old Era 6 "Global Era" people
(C251–C300: ARIA, the pandemic, the nuclear standoff). Those no longer fit, because the invasion moved that age into
Era 4 and replaced it (chronicle §9 point 1). The rework of the roster is a separate job; the people above are what
it should put in C251–C300, together with arc characters from Section 6.

---

## 8. New verbs (rule V9)

At least 8 mechanics never seen before, used by at least a third of the era's missions:

1. **Talk with the Vharr** through the speech machine and a growing pidgin (first contact, stand-offs, votes).
2. **Sound and scan the ground** (tapping, then ground radar) on Bloom land.
3. **Spot and mark targets** for Vharr fire, with the rule of the mark.
4. **Treat the Bloom** with phosphate and lime.
5. **Run a nursery shift** (chamber children: feeding, calming, the night rules).
6. **Fly as a passenger in space** (rotating gravity, shielding drills, the Red World).
7. **Melt steel** in an electric arc furnace.
8. **Blink-compare sky plates** to find moving points.
9. **Film as evidence** (the factory, the containers): what you record changes what others believe.

---

## 9. Machines of the era (Spacecraft Bible)

Every machine seen in Era 6 already has a buildable version in `docs/spacecraft.md` §5.8 (PR #10):

| Machine | Where in Era 6 | Bible entry |
|---|---|---|
| Vharr small lander (lands at the Refuge) | E6-F01, M01–M03 | Vharr ships (nuclear-thermal lifter), R3 |
| Vharr fleet, defenders, passenger and supply ships (pale slabs: giant radiators) | Strikes, the forty's flight, the Cloud World containers | Vharr ships, R3 |
| Vharr shipyards and observatories on the Red World | E6-F08, M36, M46 | Vharr shipyards, R1–R3 |
| The great white structure outside Refuge Town (gigawatt laser, 30 s pulses) | E6-F10, M39 | Vharr guns, R3 |
| Human telescope on the Red World (1–4 m) | E6-M30 | Human telescope, R1 |
| Hollow fleet seen as moving points (braking at ~0.05 g from ~2,100 km/s) | E6-M50, F12 | Hollow fleet, R3 |

Ground machines that are not spacecraft (ground radar, arc furnace, tractor, filters) are real present-day
technology.

---

## 10. What the player can and cannot change

- **Fixed** (the videos): every chronicle event, its date and its numbers. The alliance passes; the chambers are
  used; the donor's copy exists; the Vharr fire in I9 and J3 and on the Delta Port road; the council keeps the
  alliance in J9; 1.9 million people by SR 108; the Hollow arrive.
- **Player-shaped:** how each mission goes and who lives inside it (the spotter in E6-M26, the people in the
  cellar, who boards the convoy), the margins of every vote, who is among the forty, whether the Immortal goes to
  the Red World, which arcs are played first, the human treatment and the rule of the mark spreading faster or
  slower (fewer deaths), how much the Immortal tells others about the fragment and the Watcher.
- **Never:** Aren cannot be grown back; the player cannot see a Vharr; the player cannot break the alliance in
  Era 6.

---

## 11. Open points for Riccardo

1. **Hours.** This file uses 60 hours for Era 6 (current plan). The new per-era hours for story mode are being set
   in `05-missions.md`; only the arcs (Section 6) change with them.
2. **Loving again.** Arc G leaves open whether the Immortal can start a new relationship in Era 6, decades after
   the loss. Default here: possible, never pushed, and Saelith stays the one the story returns to. Riccardo
   decides.
3. **The Watcher's move** (P3) is a new hint about the Immortal's origin. If Riccardo prefers the Watcher to stay
   still until Era 8, only E6-M32's twist changes.
