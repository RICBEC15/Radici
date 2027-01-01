# Radici — Game Design Document

Version 0.1 · 2026-11-28 · Owner: Riccardo (RICBEC15)

> *Radici* (Italian: "roots"). The working title stays Italian; the game itself ships in English only.

---

## 0. One-page summary

| | |
|---|---|
| **Genre** | Evolutionary civilization simulation with a personal, third/first-person story |
| **Fantasy** | You are an immortal human who walks beside a species for its entire history, from a hominid band to a galactic civilization. You shape it, you do not command it. |
| **Platforms** | Steam on Windows (lead) and macOS. Consoles are deferred for now (decided 2026-11-28); the architecture keeps them possible. |
| **Engine** | Unreal Engine 5 (see `02-technical-architecture.md`) |
| **Visual target** | Maximum fidelity on an RTX 4090 (Lumen + Nanite + hardware ray tracing), scalable down to mid-range PCs and Apple Silicon Macs |
| **Language** | English only |
| **Rating target** | Adults only (18+). On Steam the game carries the "Adult Only Sexual Content" flag: violence, mature themes, death of a child, and explicit sex between the two adult main characters, with Fade to black and Off options (Sections 3.7 and 12.1). |
| **Business** | Free Early Access on Steam → free full release. Nothing is ever sold inside the game. |
| **Length** | **Story mode: 500+ hours** (~520 planned), in a game of ~575 hours across 8 eras (decided by Riccardo on 2026-12-07/08; the target was 1,000+ before). All of it is **missions of at most 30 minutes** (~1,700, almost never repetitive) plus films (`05-missions.md`) |
| **Multiplayer** | Not in scope. Architecture keeps the door open (Section 13). |

### The two hearts of the game

1. **The species.** Thousands of simulated individuals with genes, personality, memories, relationships and beliefs. Culture and biology co-evolve. Every run produces a different humanity.
2. **The immortal and the elf.** A fixed, authored emotional arc: you meet her, you fall in love, you have a son, you lose them both, and across the remaining four eras you search for the way to bring them back. You always succeed, on an unknown planet, at the very end.

The simulation gives the game its length; the love story gives it its meaning. Every system should, at some point, touch the story.

---

## 1. Design pillars

1. **Influence, not command.** You never click a unit and give it an order (outside your own avatar and direct combat). You inspire, fund, legislate, migrate, provoke and calm. The species answers with a will of its own.
2. **Every humanity is different.** No fixed tech tree, no fixed map, no fixed religions. Same starting conditions never yield the same history twice.
3. **Ideas are alive.** Myths, laws, languages and technologies are *memes* that mutate, compete, merge and die. You can lose a discovery forever.
4. **One life inside the many.** You are always present as a body in the world: you can walk among your people in first, second or third person, fight, talk and love. Zooming out turns you into the strategist; zooming in turns you into a person.
5. **Feel everything.** Joy, wonder, tenderness, grief, rage, guilt, hope. The game is built to make the player feel the widest possible range of emotions, and it earns each one.
6. **No free lunch.** Every great power (agriculture, gunpowder, AI, FTL) carries costs, risks and side effects. Pushing too hard creates resistance.

---

## 2. Player character: the Immortal

- An **immortal human**, fully customizable before the run (see Section 9). Does not age. Can be wounded and "fall"; falling sends them into a long sleep (in-game years) rather than killing them, so mistakes cost *time* and *presence*, not the save.
- **Why immortal?** Never explained at first. Fragments of the answer appear across the eras (cave paintings of "the one who does not grow old", later scripture, later scientific study of their cells). The final era reveals that the unknown planet where the resurrection happens is connected to the Immortal's origin. This is the backbone of the late-game mystery.
- **Presence**: the Immortal has a physical location. Influence is strongest where they are and weaker far away (until communication technology spreads their reach). This makes "where do I stand" a strategic choice in every era.
- **Reputation per culture**: god, prophet, demon, legend, myth, or forgotten. Cultures remember (and distort) what the Immortal did.

### Views
- **First person**: walking among people, conversations, intimate story moments, combat.
- **Second person**: an authored "seen through her eyes" camera used in key relationship moments and in some flashbacks (the player sees the Immortal from the elf's or the son's viewpoint).
- **Third person**: default exploration and combat camera.
- **Strategic view**: continuous zoom from the third-person camera up to region, continent, planet, system and galaxy. No loading screen between Immortal and planet scale in eras 1–6.

### Time
Real time with pause. Speeds: pause, ×1 (personal scale, one in-game day ≈ 20 real minutes), and accelerated speeds up to centuries per minute in the strategic view. Story moments and combat force ×1.

---

## 3. The companion: the Elf

### 3.1 Who she is
- An **elf**: a long-lived, non-human but humanoid being. She is not part of the species you guide, which is the point: she is the other outsider. She has her own small, dying people hidden in the world. Their fate is part of her story.
- She is **customized by the player before the run starts** (body, face, voice, temperament; Section 9, including creation from a photo), but the player does **not meet her until roughly hour 3** of Era 1 (moved from hour 10 by Riccardo on 2026-12-08). The editor gives anticipation; the meeting pays it off.
- She has a name the player chooses, and a default name if they don't.

### 3.2 Relationship structure
The relationship is told through **Moments**: authored, voiced, cinematic or playable scenes that unlock when simulation and story conditions meet. Each Moment is either a story mission of at most 30 minutes (Bond family, `05-missions.md` §4) or a film between missions.

| Stage | Era | Typical content |
|---|---|---|
| Meeting | early Era 1 (~3 h) | She is wounded / lost / hunting; first contact without a shared language |
| Trust | Era 1–2 | Learning each other's language, sharing food, protecting her people |
| Courtship | Era 2 | Gifts, journeys, a festival, a quarrel and a reconciliation |
| Engagement | Era 2–3 | A proposal scene the player stages (place, words, gift) |
| Intimacy | from the engagement on | Intimacy Moments that both must want (Section 3.7) |
| Marriage | Era 3 | A wedding in a culture of the player's species; the culture's rites shape the ceremony |
| Life together | Era 3–4 | A home that persists across centuries, daily-life moments, travel |
| Son | mid Era 4 | Pregnancy, birth, the son's childhood (he ages normally for a half-elf: slowly) |
| Loss | start of Era 5 | The alien attack (Section 3.4) |
| Search | Era 5–8 | The resurrection quest (Section 3.5) |

Moments can be **chosen, missed, postponed or answered badly**. Failure is real but rarely final.

### 3.3 Her AI: devoted, not a doll
- She has a **Bond model**: affection, trust, respect, safety, and resentment, each 0–100, plus memories of specific events.
- Her personality is weighted toward **attachment and commitment**: she forgives mistakes, she argues and comes back, she fights *for* the relationship. Neglect makes her sad and distant, not gone.
- **Abuse breaks this**. Hitting her, threatening her, humiliating her repeatedly, or harming her people sets the `safety` axis on a path that ends with her leaving. If she leaves:
  - she survives in the world and can be met again, cold and guarded;
  - redemption is possible but long and hard, and she remembers;
  - the story still reaches the fixed Era 5 event and the resurrection quest, but the emotional framing changes (grief mixed with guilt). This is intended: the game never forces love, it never punishes the player with a game-over, and it never rewards cruelty.
- She has **her own goals** (protect her people, learn the species' songs, see the sea, understand why the Immortal doesn't age) that create requests and side stories.
- She acts in the world: she travels with the player, fights in 3D combat as a capable ally (bow and blade in early eras, her own style later), and gives opinions on the player's influence choices. She can disagree publicly.

### 3.4 The loss (fixed)
- At the **start of Era 5**, an **alien attack** kills the elf and the son. It is always the same event, in every run.
- It is the first proof that the species is not alone. It looks like an "industrial accident" or a meteor to the population; only the Immortal knows what they saw.
- It is fully playable and cannot be prevented. The player can fight, and their actions change *how* the scene unfolds (who else survives, what is recovered, what the son's last words are), never the outcome.
- What is recovered from the attack site (an artifact, a signal, a fragment of alien technology) is the first clue toward the resurrection.

### 3.5 The resurrection (fixed outcome, emergent path)
- From Era 5 onward a personal goal runs alongside the civilization: **find a way to bring them back**.
- The *outcome* is guaranteed: at the end of Era 8 the Immortal reaches an **unknown planet** where resurrection is possible, and the elf and the son return.
- The *path* is emergent: which sciences your civilization develops (genetics, mind upload, physics of time, xeno-technology) changes the clues you can read, the route to the planet and the price paid on the way. Every route converges on the planet.
- After the resurrection the player can keep playing in a **post-story sandbox** with the family alive.

### 3.6 The son
- Born mid Era 4. The player names him. His appearance is inherited from both characters (Section 9.8).
- Child years are a series of Moments (first word, first fall, first question about death, first time he sees the sea). He is the emotional peak before the loss.
- Dies with his mother at the start of Era 5; returns with her at the end.

### 3.7 Intimacy
Decided by Riccardo: after the engagement, the Immortal and the elf can have sex. It is part of their relationship and is written with the same care as every other Moment.

**When**
- Only between the Immortal and the elf, and only after the engagement (Era 2–3 onward), through their married life in Era 3–4. From her death at the start of Era 5 until the resurrection there is none, by story.
- It happens in **Intimacy Moments** that open in the right context: at home, on a journey, after a festival, after a reconciliation. The player can propose or respond, and she can take the initiative too.

**Consent is built into her AI**
- Her devotion keeps her in the relationship; it never makes her say yes. Her answer depends on trust, safety, affection, her mood and what just happened (grief, a quarrel, a battle, tiredness).
- She can say "not tonight". The game accepts it at once: no penalty for her and no repeated prompt.
- Insisting after a no, pressuring her or threatening her counts as abuse and moves her `safety` axis toward leaving (Section 3.3). There is never any non-consensual content.
- The player can always decline too, with no penalty.

**Not a reward**
- Intimacy gives no stats, items or bonuses and is not something to farm. It affects the relationship like any other tender Moment: closeness, shared memories, later dialogue that refers to it.

**Presentation** (decided by Riccardo: explicit scenes are part of the base game)
- **Explicit**: the scene is shown explicitly, as a cinematic scene in third person (never first person). It is directed with the same care as the rest of the story: the focus is on tenderness, on the two of them and on that moment in their life together, followed by a morning-after scene with dialogue. It uses nude versions of the base bodies that follow the editor's sliders.
- **Fade to black**: kisses, embraces and undressing down to underwear, then a fade to black and the same morning-after scene.
- **Off**: a short time skip; the relationship continues exactly the same way.

**Player settings**
- At first launch the player confirms they are 18 or older and picks one of the three levels. There is no pre-selected choice, and the level can be changed at any time.
- Every intimate scene can be skipped.
- Fade to black and Off make the game easy to stream and record, which matters for a free game that grows through content creators.
- The content notice at the start of the game lists explicit sexual content alongside violence and the death of a child.

**Hard rules**
- **Adults only**: both characters are adults, in appearance and in the story (Section 9.1).
- **Never with a character made from a photo**: if the Immortal or the elf was created with the photo feature (Section 9.6), intimate scenes are always replaced by the time skip, whatever the settings say. The photo mark stays on the character after any editing and can't be removed.
- **These rules apply at every level**: consent, adults only, the photo block, skip and Off.

**Shortcut: Ctrl+D** (decided by Riccardo, 2026-12-07)
- Once both characters are finished and the story has started, pressing **Ctrl+D** opens an intimate scene with the elf at once, even before the two have met in the story. It is a shortcut outside the story: it doesn't change the relationship, her memories or the timeline.
- It works only when the level is **Explicit** and the 18+ confirmation was given. With Fade to black or Off it does nothing but explain why.
- All the hard rules above still apply: never with a character made from a photo, adults only, every scene can be skipped.
- **She is still asked.** The scene opens with her answer, and it plays only if she says yes; "not now" is respected at once. Either of them can stop it at any moment. Until her full AI exists, a stand-in mood answers for her (usually yes, about one time in five not now).

### 3.8 Content boundaries
- The only sexual content in the game is the intimacy between the two adult main characters described in 3.7.
- Sexual violence never appears, in any form.
- Violence against the companion is possible (because the abuse system needs it to mean something) but never rewarded, never sexualized, and always has consequences.

---

## 4. Core loops

### 4.0 Missions: how play is cut (decided 2026-12-07)
All play is made of **missions of at most 30 minutes** (target 15–22), almost never repetitive, with **films**
between them. Between missions there is a short **Interlude** (see what changed, let time run, choose the next
mission from 1 story mission and 2–4 others). The loops below happen *inside* missions and Interludes: a
strategic Observe → Influence → React cycle is a strategy mission in compressed time; a personal Walk → Meet →
Act stretch is a personal mission. Long stories (wars, migrations, the courtship) are chains of short missions.
Full rules, numbers, archetypes, variety rules and film budget: `05-missions.md`.

### 4.1 Main loop (inside strategy missions): Observe → Influence → React
1. **Observe**: zoom in or out, read the Chronicle, listen to people, inspect needs, beliefs and tensions.
2. **Influence**: spend Influence (Section 6) on an action: inspire a prophet, propose a law, encourage a migration, fund an inventor, provoke or calm a crisis, or act personally as the Immortal.
3. **React**: the simulation answers. Some people adopt the idea, some resist, it mutates. Consequences appear in the Chronicle and in the world.
4. Repeat, with the world changing on its own in between.

### 4.2 Personal loop (inside personal missions): Walk → Meet → Act
Walk the world as the Immortal, talk to named characters, fight, gather, explore ruins, live Moments with the elf. Personal acts generate stories that become myths (an epic fight becomes a legend that strengthens a culture's courage meme).

### 4.3 Era loop (tens of hours, hundreds of missions): Conditions → Breakthroughs → Transition
Each era has thresholds (population, energy use, information density, reach) rather than a tech checklist. When enough are crossed, a **Transition** plays: a crisis and an opportunity. How you pass it shapes the next era.

### 4.4 Run loop (hundreds of hours): Origin → Destiny → Fossil
A full run ends in a **Destiny** (Section 8). Its record becomes a **Cultural Fossil** that later runs can discover.

### 4.5 Secondary loops
- **Relationship loop**: Moments, gifts, requests, quarrels, Bond values.
- **Archaeology loop**: rediscover lost discoveries from your own earlier eras, or other runs' fossils.
- **Combat loop**: personal fights, then battles you lead from the front.
- **Chronicle loop**: collect and name events, unlocking the in-game History Book.
- **Galactic delegation loop** (Era 7–8): appoint governors, set charters, react to reports that arrive late.

---

## 5. System descriptions

### 5.1 Simulated population
- Individuals ("Lives") in the local area are fully simulated: **genome** (≈64 traits: height, metabolism, disease resistance, cognition tendencies, cold/heat tolerance, appearance), **personality** (Big Five + openness to novelty + piety + aggression), **memories** (salient events with emotional weight that fade), **relationships** (kin, friends, rivals, lovers, mentors), **beliefs** (a set of memes with conviction strength), **skills**.
- Lives are born, learn from parents and peers, migrate, invent, fall in love, fight and die.
- Outside the local area, people are simulated as **cohorts** and **settlements** (see architecture) and promoted to full Lives when the player looks closely. The player never sees the seams.
- **Named characters** (~400 authored, plus procedurally generated notable people) are Lives with extra authored content.

### 5.2 Double evolution
**Biological evolution** (slow): driven by climate, diet, disease, isolation and sexual selection. Populations isolated long enough drift visibly (skin, height, build, resistance). In Era 7–8, colonies on other worlds can speciate (Section 5.7).

**Cultural evolution** (fast): culture is a pool of **memes**: words, myths, rituals, laws, techniques, aesthetic styles, taboos. Each meme has:
- *content* (what it is),
- *fitness factors* (usefulness, emotional pull, simplicity, prestige of carriers, compatibility with other memes),
- *mutation rate*,
- *carriers* (which Lives or cohorts hold it and how strongly).

Memes spread through contact, teaching, conquest, trade and media. They mutate in transmission (a myth gains a villain; a law loses a clause). Memes can be lost when the last carriers die.

**Coupling**: biology shapes culture (lactose tolerance enables herding traditions; a plague creates purity taboos) and culture shapes biology (marriage rules change gene flow; medicine changes selection; in Era 6 genetic engineering makes the coupling explicit).

### 5.3 Influence, not command
The player spends **Influence**, a resource earned from belief in the Immortal, from wonder and from personal deeds. Influence actions:

| Action | Example | Risk |
|---|---|---|
| **Inspire** | Plant a vision in a receptive person (prophet, artist, inventor) | They may distort it |
| **Teach** | Personally demonstrate a technique | Only where you are |
| **Legislate** | Push a law through a council, king or parliament | Opposition, schism |
| **Migrate** | Encourage a group to move | Conflict with neighbors, losses |
| **Fund** | Direct surplus to a project or person | Envy, corruption |
| **Provoke** | Trigger or deepen a crisis to force change | Revolt, war, collapse |
| **Calm** | Defuse a riot, a war, a panic | Costly, temporary |
| **Reveal** | Show yourself as immortal | Cults, fear, hunters |

**Resistance**: every culture has a *tolerance* for outside pressure. Pushing past it creates resistance that grows into **dissent → schism → revolt**. Pressure on the same issue compounds. A good player works with a culture's grain.

### 5.4 Living world
- **Climate**: a planet-scale model (latitude, currents, altitude, seasons) with long cycles (ice ages, droughts) and later human-made change in Era 5–6.
- **Ecosystems**: species populations with predator/prey and plant growth; overhunting causes real extinctions.
- **Resources**: deposits are finite and geographically uneven. Running out is a driver of history.
- **Epidemics**: diseases evolve with the population (density, trade routes, domestic animals).
- **Catastrophes**: volcanoes, earthquakes, floods, impacts, solar storms.
- **AI civilizations**: other branches of the species (and later aliens) run on the same simulation with their own culture. They trade, ally, envy, convert and invade.

### 5.5 Emergent discoveries (no tech tree)
A discovery is a **recipe** of conditions:
- *materials* present (flint, copper ore, fast-growing grasses, uranium),
- *needs* felt (cold, hunger, war, distance),
- *minds* available (Lives with high cognition, curiosity and the right prior memes),
- *prior ideas* known (you can't get bronze without fire and ore knowledge),
- *chance*.

Each simulation tick, settlements roll against recipes whose conditions are partly met. Discoveries become memes and must spread or they vanish. Some discoveries **close** others (a culture that sacralizes iron may forbid steel; a civilization that picks a warp drive may never research portals). Total content target: ~1,800 discovery recipes across 8 eras, of which a given run sees roughly 40–60%.

### 5.6 Conflict and combat
- **Personal combat** (third/first person): melee, ranged, later firearms and energy weapons. Weight, stamina, wounds. The elf fights at your side until Era 5.
- **Battles**: large engagements rendered in 3D with hundreds to thousands of visible soldiers using crowd tech. The player fights inside them as the Immortal, or watches from the strategic view and influences morale, commanders and terrain.
- **War is cultural**: wars start from meme clashes, scarcity and ambition in the simulation, never from a "declare war" button the player presses for others. The player can push toward or away from war.

### 5.7 Cosmic expansion (Era 7–8)
- **Solar System**: orbital stations, space elevators, asteroid mining, Moon and Mars colonies, terraforming (with ethical choices: native microbial life, generational cost, risk of runaway climate).
- **Sub-light travel**: generation ships, autonomous probes, suspended animation. Travel takes decades to centuries; ships arrive to a home that has changed.
- **FTL (emergent, not guaranteed)**: four possible families, each gated by different physics and culture memes:

| Route | Requires | Cost / risk | Shape of empire |
|---|---|---|---|
| Warp drive | Exotic-energy physics, high energy economy | Huge energy, ship losses at high factor | Hub and spoke around fuel |
| Tunnels / portals | Spacetime engineering | Building both ends; unstable links | Networked, fragile |
| Dimensional jump | Speculative physics + a culture that accepts crew risk | Crew trauma, temporal effects | Scattered, fast but chaotic |
| Ancient node network | Discovery of pre-built alien nodes | Dependence on unknown tech, hidden owners | Shaped by the network map |

  A run can find one, several, or none. Without FTL, Era 8 is played with generation ships and delegation, and it is still complete.
- **Cosmic speciation**: isolated colonies evolve their own bodies, languages, religions and governments. They can stay loyal, rebel, ally or make war.
- **Procedural galaxy**: thousands of systems with ruins, anomalies and hazards. Distance matters: orders and news travel at the speed of your communications. Distant colonies are governed by **charters** and **governors**, not micromanaged.
- **Alien civilizations**: different biology and psychology (more than two sexes, hive minds, silicon life, slow minds). Contact, trade, merger, competition or avoidance. In a later update, aliens can be derived from other players' cultural fossils (Section 8.2).
- **Beyond the galaxy** (post-story and late Era 8): neighboring galaxies, megastructures, post-humanity, collective mind, the challenge of entropy.

### 5.8 Chronicle and History Book
The game writes its own history: every significant event becomes a Chronicle entry with a generated title, participants and consequences. The player can pin, rename and annotate entries. At the end of a run the Chronicle becomes the **History Book**, the core of the Cultural Fossil.

---

## 6. Resources and economy (player-side)

The player does not manage stockpiles. The player manages:
- **Influence**: spent on actions; regenerates from belief and wonder.
- **Presence**: where the Immortal is; amplifies local influence.
- **Attention**: a soft limit on how many active initiatives the player can run at once (grows with communication tech). Prevents micromanagement and keeps the "influence, not command" pillar.
- **Bond**: the relationship meters with the elf (and the son).

Everything else (food, ore, energy, money) is the civilization's economy, visible and influenceable but not owned.

---

## 7. The eight eras

Durations are for a completionist run (exploring most content, side stories and characters). Story mode is about 90% of each era (~520 hours in all, `05-missions.md` §3). Every era's hours are missions of at most 30 minutes plus about one hour of films; mission counts per era are in `05-missions.md` §3.

| # | Era | Hours | Core themes | Signature moments | Transition crisis |
|---|---|---|---|---|---|
| 1 | **The Band** | 40 | Fire, tools, language, taboos, survival | First fire, first word, first burial; meeting the elf (~h3) | Climate shift forces settlement or migration |
| 2 | **Tribes & Villages** | 55 | Agriculture, property, rites, first wars | Courtship, first temple, first raid | Population boom vs. famine |
| 3 | **Kingdoms & Empires** | 75 | Writing, law, religion, trade, great cities | The wedding, the first written myth of the Immortal | Imperial overreach / plague |
| 4 | **Age of Ideas** | 75 | Philosophy, science, navigation, revolutions | The son is born; circumnavigation; first printing | Revolution / reformation |
| 5 | **Industry & Network** | 80 | Machines, energy, communication, environmental crisis | **The alien attack** (start); the first clue | Climate / resource crisis |
| 6 | **Global Era** | 80 | AI, biotech, ethics, risk of collapse | First AI person; first human genome edit; decoding the alien signal | Existential risk event (AI, war, pandemic, collapse) |
| 7 | **Planetary Expansion** | 80 | Orbit, Moon, Mars, terraforming, autonomous colonies | First child born off-world; first colony to secede | Interplanetary schism |
| 8 | **Galactic Era** | 90 | Interstellar travel, FTL, thousands of systems, alien contact | Arrival at the unknown planet; **the resurrection** | Destiny |
| | **Total** | **~575** (500+ promised) | | | |

Collapse is possible: a civilization can fall back an era (dark ages). This is not game over; it is a story, and the Immortal remains.

---

## 8. Destinies and replayability

### 8.1 Destinies (no single victory)
- **Harmony**: stable, diverse, peaceful civilization in balance with its worlds.
- **Dominion**: one culture rules the reachable galaxy.
- **Transcendence**: post-human ascension (upload, collective mind, merging with the ancient network).
- **Total Knowledge**: the civilization understands the deepest physics, including entropy.
- **Dignified Extinction**: the species ends, but leaves a legacy and chooses how.

Every Destiny includes the resurrection ending for the Immortal's family. The Destiny decides what world they wake into.

### 8.2 Cultural Fossils
At the end of a run, a compact record (History Book, dominant memes, languages, architecture style, genome averages, Destiny) is saved as a **Fossil**. Other runs on the same machine can discover fossils as ruins, myths and anomalies. A later update can let players share fossils online (opt-in, moderated) so other players' civilizations appear as ancient ruins or alien species. This is an asynchronous feature and needs no multiplayer infrastructure.

### 8.3 Run variety
Procedural planet (continents, climate, biomes, fauna), procedural starting species traits (within human range), random discovery luck, AI civilizations with their own seeds, procedural galaxy. Starting options: planet type, difficulty (resistance strength, catastrophe frequency), and "Chronicle mode" (story-light sandbox, story still available).

---

## 9. Character editors

These are the **first feature to build**. The Immortal and the elf use the same editor; the elf adds her own features (9.5).

### 9.1 How the editor works

The player can shape a character in three ways and mix them freely:

1. **Sliders** for every feature listed below. Each slider shows a numeric value and has a lock, a reset, a per-region randomize and, where it makes sense, a symmetric / left-right mode.
2. **Direct sculpt**: click a part of the face or body and drag. The editor moves the underlying sliders, so the result always stays valid, animatable and savable.
3. **From a photo**: an on-device AI reads a photo and sets the face sliders (9.6). It's a starting point; every slider stays editable.

Common tools: presets, full or per-region randomize, undo/redo history, before/after compare, lighting presets (daylight, firelight, studio, night), turntable, expression preview (smile, laughter, anger, sadness, fear, surprise) to see how the face moves, and a preview in the clothing of each era.

**Not editable, as decided**: blood-vessel size, bone sizes, organ sizes. The skeleton follows the visible proportions automatically.

**Adults only**: both characters always have an adult appearance (apparent age 18 or older). The elf is centuries old but always looks like an adult woman; no slider combination or photo can produce a child-like appearance. This is strict because she is a romance character.

**Nudity only in intimate scenes**: the body is edited with underwear on, and nudity appears only in intimate scenes set to Explicit (Section 3.7). Underwear is a clothing layer over a complete body that follows all the same sliders. Internal organs stay excluded from editing, as decided.

**Hidden intimate sliders: Ctrl+S** (decided by Riccardo, 2026-12-07)
- While editing the Immortal or the elf, **Ctrl+S** shows (and hides again) an extra group, *Intimate*: **Breast size** for both characters and **Penis size** for the Immortal.
- It works only after the 18+ confirmation; otherwise it explains why.
- Every value is inside an adult range, like every other slider. Breast size also shapes the body in underwear; penis size shapes only the nude body used in Explicit scenes.

### 9.2 Body (~120 sliders)

| Group | Sliders |
|---|---|
| **Overall** | Body base for the Immortal (feminine, masculine, or any blend) · height · overall body fat · muscle mass · muscle definition · visible frame (slender ↔ broad) · posture (upright ↔ relaxed) · apparent age (Immortal 18–60, elf 18–40) |
| **Fat distribution** | Face · neck · upper arms · chest · belly · waist sides · hips · buttocks · thighs · calves (each linked to overall body fat by default, can be unlinked) |
| **Muscle by group** | Neck · shoulders · chest · upper back · biceps · triceps · forearms · abdomen · glutes · front thighs · back thighs · calves |
| **Torso** | Shoulder width · shoulder slope · chest width · chest depth · bust size and shape (within the underwear base) · rib cage width · waist width · waist height · belly shape · back curvature · hip width · pelvis tilt · glute size · glute shape |
| **Arms and hands** | Upper arm length/girth · forearm length/girth · wrist size · hand size · finger length · finger thickness · nail shape and length |
| **Legs and feet** | Thigh length/girth · knee shape · calf length/girth · ankle size · foot length · foot width · arch |
| **Neck** | Length · thickness · Adam's apple (Immortal) |
| **Asymmetry** | Overall asymmetry amount · left/right per region |

### 9.3 Face (~180 sliders)

| Region | Sliders |
|---|---|
| **Head** | Size · width · depth · crown height · back of head · temples |
| **Forehead** | Height · width · slope · brow-ridge prominence |
| **Eyebrows** | Height · spacing · angle · arch · thickness · length · density · shape · color |
| **Eyes** | Size · width · vertical position · spacing · depth · tilt · opening · upper-lid shape · lid crease depth · epicanthic fold · lower-lid shape · inner corner · outer corner · under-eye bags / hollows · lash length · lash density · lash curl · lash color |
| **Nose** | Overall size · length · width · projection · bridge height · bridge width · bridge profile (straight / convex / concave) · bump · tip size · tip shape (round / pointed / bulbous) · tip rotation (up / down) · nostril size · nostril flare · nostril shape · columella height · nose-to-lip angle |
| **Cheeks** | Cheekbone height · cheekbone width · cheekbone prominence · cheek fullness · hollowness · smile-line depth · dimples |
| **Mouth** | Width · height · upper-lip thickness · lower-lip thickness · lip protrusion · cupid's bow shape · mouth corners (up / down) · philtrum depth and width · lip color · lip texture |
| **Jaw** | Width · angle · length · jawline definition · under-jaw fat |
| **Chin** | Height · width · protrusion · shape (round / square / pointed) · cleft |
| **Ears** | Size · protrusion · height · lobe size · lobe attachment · rim shape (elf ears: 9.5) |
| **Teeth** | Size · shape · whiteness · alignment · gaps · canine length |
| **Face fat and muscle** | Overall facial fat (follows body fat by default, can be unlinked) · cheek fat · chin and under-chin fat · facial muscle definition |
| **Asymmetry** | Per region, left/right |

### 9.4 Skin, eyes, hair and voice

| Group | Options |
|---|---|
| **Skin** | Tone (continuous picker across the full human range) · undertone (cool / neutral / warm / olive) · translucency · pores and roughness · shine · freckles (density, size, areas) · moles and beauty marks (placed by hand) · birthmarks · vitiligo patterns · scars (library, placed, scaled and rotated) · wrinkles and age detail · blemishes · stretch marks · tattoos (original library, placed and recolored) · body hair density and color per area · makeup (eyes, lips, cheeks, any color) |
| **Eyes** | Iris color (free color picker) · two-tone inner/outer ring and gradient · heterochromia (each eye set separately) · iris pattern · iris size · limbal ring darkness · pupil size · sclera tint · wetness and shine |
| **Hair** | Style library (strand hair) · length per zone · volume · curl / wave · color with root-to-tip gradient, highlights and gray amount · hairline shape · facial hair for the Immortal (style, density, length, color) |
| **Voice** | Base voice (6+ recorded actors per character) · pitch and timbre adjustment within natural limits · preview lines |
| **Personality** | Immortal: dialogue tone (warm / stern / playful / quiet). Elf: temperament sliders (gentle ↔ fierce, shy ↔ bold, serious ↔ playful) that change animations and dialogue variants, never her core devotion and her boundaries (Section 3.3) |

### 9.5 Elf-specific features
Ear length, tip shape, tip angle and thickness · eye luminosity and glow color (visible in the dark) · facial and body markings (pattern, color, glow) · hair that shifts subtly with the seasons · an extended skin-tone range (pale silver to deep bronze) · an elven proportions preset (taller, slender), with every slider still available.

### 9.6 From a photo (AI)

**For the player**
1. Choose **Create from photo** in either editor.
2. Read and accept the consent notice (9.7).
3. Pick one front-facing photo, and optionally a profile photo for a better nose and jaw.
4. In a few seconds the AI sets the face sliders (shape, proportions, skin tone, eye color, eyebrows) and suggests the three closest hairstyles and a hair color.
5. Adjust anything with the normal sliders. The photo is discarded.

**What it does and doesn't do**
- It recreates the **face**. The body comes from the sliders; a single photo can't measure a body reliably.
- The result is always built from the game's own sliders, never a texture copied from the photo. It matches the art style, animates correctly, and the game never keeps the person's image.
- For the elf, the face is fitted first and the elf features (9.5) are added on top.
- The goal is a recognizable resemblance, not a perfect scan.
- Platforms: Windows and macOS on Steam (runs locally on the graphics card).

### 9.7 Privacy, consent and safety (photo feature)
- **On the device only**: the photo is processed on the player's computer and is never uploaded. No server, no account, no network call in this feature.
- **Nothing stored**: the photo stays in memory only while the AI works and is then deleted. Only the resulting slider values are saved. No face template or other biometric data is kept.
- **Consent every time**: "Use only a photo of yourself, or of an adult who has agreed to it. Don't use photos of children, or of anyone who hasn't given permission, including celebrities." The notice also says that characters made from a photo can't take part in intimate scenes. The player must confirm *This is me* or *I have this adult's permission*.
- **Adults only**: the feature refuses a photo when the face appears to be under 18, using an on-device age estimate with a safety margin. The fitted result is also held inside the adult ranges of the sliders. If the estimate wrongly refuses an adult, the player can still build the face by hand.
- **No sharing of photo-based characters**: presets made from a photo are marked as such and can't be uploaded to the Steam Workshop or exported for sharing. Presets made with sliders only can be shared.
- **No recognition**: the AI doesn't identify people and doesn't compare faces against any database.
- **Never in intimate scenes**: a character made from a photo never appears in an intimate scene; those Moments are always replaced by a time skip (Section 3.7). The photo mark stays on the character after any editing.
- **Law**: face data can count as biometric data under the GDPR in the EU and similar laws elsewhere. Keeping everything on the device and storing no photo or face template means no personal data ever reaches the developer. Before release, have the consent text and the Steam and console rules checked by a lawyer.
- **Setting**: an option to switch the photo feature off entirely (for shared or family computers).

### 9.8 Inheritance (the son)
The son's appearance is generated by blending both characters' sliders with genetic rules (dominant/recessive for some traits such as eye color, averaging for proportions), plus half-elf features. The player can re-roll once and choose.

---

## 10. Screens and interface

| Screen | Purpose |
|---|---|
| **Title** | New run, continue, Fossil Museum, settings |
| **Immortal editor** | Section 9: sliders, direct sculpt, create from photo |
| **Elf editor** | Sections 9 and 9.5; shown *after* the Immortal; she is then hidden until the meeting |
| **World setup** | Planet seed, difficulty, Chronicle mode |
| **Personal HUD** (1st/3rd person) | Minimal: health, stamina, context prompts, compass, Bond hint when she is near |
| **Strategic view** | Map layers (population, beliefs, climate, resources, trade, tension, disease), time controls, influence radial menu |
| **Life inspector** | Any person: portrait, genome highlights, personality, memories, relationships, beliefs |
| **Meme Atlas** | Spread and mutation of ideas over time, with family trees of memes |
| **Discoveries** | What is known, what was lost, hints of what is near |
| **Chronicle** | Timeline of events, filters, pins |
| **Relationship journal** | Moments lived, memories with her, letters, photos (from Era 5 onward, the photos are all that's left) |
| **Delegation** (Era 7–8) | Colonies, governors, charters, report delays |
| **Galaxy map** | Systems, routes, FTL network, anomalies, fossils |
| **Photo mode** | Free camera, filters, time of day |
| **Accessibility** | Subtitles, colorblind modes, difficulty of combat separate from simulation, reduced motion, remappable controls, full controller support |

UI principle: **diegetic where possible** (in Era 1 the map is drawn on a hide; in Era 3 it's an illuminated manuscript; in Era 6 it's a holographic interface). The UI evolves with the era.

---

## 11. Duration balance and retention (for 500+ hours)

### 11.1 Where the hours come from
- **Missions, not marathons** (decided 2026-12-07): ~1,700 missions of at most 30 minutes, plus ~8 hours of films. 240 story missions, ~575 character missions (the 400 characters), 160 era turning points and ~726 systemic missions that the Mission Director builds from the simulation. Details: `05-missions.md`.
- **Breadth**: ~1,800 discoveries, ~400 authored characters, ~250 relationship Moments, hundreds of event chains per era.
- **Emergence**: the simulation produces new stories without new content.
- **Replays**: a single run does not show more than ~55% of discoveries or characters.
- **Long eras by design**: eras 5–8 offer the largest spaces (planet-wide industry, solar system, galaxy).

### 11.2 Keeping it from feeling long
- **Time compression**: the player can accelerate anything that is not interesting. The simulation keeps generating events; the Chronicle interrupts only for significant ones (player-tunable).
- **Short missions**: no mission lasts more than 30 minutes, so every session has closure, and no two missions close together feel the same (variety rules in `05-missions.md` §5).
- **Era chapters**: each era is a self-contained chapter with an opening, a midpoint and a finale.
- **Personal goals always visible**: the next Moment with the elf, or the next resurrection clue.
- **Avoid late-game tedium**: delegation and charters in eras 7–8 replace micromanagement (the classic 4X late-game problem).
- **Session design**: a 1-hour session is about 3 missions and should always produce at least one notable Chronicle entry.

### 11.3 Retention (for a free game)
- **Early Access cadence**: release eras progressively; each major update adds an era or a big system.
- **Steam achievements and stats**, Steam Workshop for editor presets and (later) mods.
- **Fossil Museum** across runs.
- **No dark patterns**: no daily login rewards, no FOMO events, no energy timers. Retention comes from the game.

---

## 12. Business model

Decision: **free Early Access on Steam, then free full release; nothing is ever paid.**

Implications and recommendations:
- No in-game purchases, no ads, no DLC, no loot boxes. State it on the Steam page; it is a strong selling point.
- **Funding options that respect this**: a voluntary **Supporter Pack** on Steam containing *only* out-of-game items (soundtrack, art book, design notes) is the usual way free games cover costs; it does not affect the game. Alternatively Patreon / Ko-fi / GitHub Sponsors for development updates. Riccardo decides; the default in this document is "nothing paid at all".
- **Platforms**: Steam only for now (Windows and macOS), decided 2026-11-28. Consoles are deferred. If they are added later, free-to-play games on PlayStation and Xbox are allowed, but they need a registered developer account with each platform holder, dev kits and certification.
- **Steam costs**: one $100 Steam Direct fee per app (recoupable only if the app earns revenue, so for a free game it is a sunk cost).
- **Marketing for a free game**: wishlists still matter for visibility (Steam Next Fest, devlogs, short clips of emergent stories and the editor).

### 12.1 Sexual content and the platforms (Section 3.7)
Decided by Riccardo: the explicit scenes are in the base game, accepting that Steam treats the whole game as adult-only.
- **Steam flag**: the game declares "Adult Only Sexual Content" in Steam's content survey, plus violence and mature themes. Valve reviews every game before release and looks closely at adult-only content.
- **Visibility cost**: a game with that flag is hidden from every Steam user who hasn't turned on adult content in their store preferences, is left out of many store sections, and isn't available in some countries. For a free game that depends on being discovered, this is the biggest cost of the decision.
- **When the flag applies**: the survey must always match what the build contains. EA 0.1 (Era 1) has no sexual content and launches with only the violence and mature-content answers; the Adult Only flag is added with EA 0.2, when the intimate scenes arrive. Expect visibility to drop from that update on.
- **Store page and marketing**: keep screenshots, trailers and capsule art free of explicit content, and show the game through its story, the simulation and the editor. Check Steam's current rules for adult-only games in events and festivals (such as Next Fest) before planning them.
- **Rules can change**: Steam tightened its rules on adult content in 2025. Check the current rules before EA 0.2.
- **Ratings**: an explicit game is rated Adults Only (ESRB AO). Steam doesn't require a rating, but PlayStation, Xbox and Nintendo don't accept AO games.
- **Consoles (deferred)**: if consoles are added later, they need a separate version without the Explicit level, and Sony and Microsoft still review sexual content during certification.

---

## 13. Multiplayer (future, not now)

Not in scope. To keep it possible later:
- Simulation is deterministic per tick given a seed and an input log (helps lockstep).
- Player influence actions are commands in a queue (already true for single player).
- Planned modes for the far future: shared planet (several Immortals, several species), then shared galaxy.
- The asynchronous **Fossil exchange** (Section 8.2) delivers most of the "other players exist" feeling without real-time networking.

---

## 14. Audio and tone

- **Music**: adaptive score whose instrumentation evolves with the era (bone flutes and voice → strings → orchestra → electronic → otherworldly). A recurring "her theme" leitmotif that changes after Era 5.
- **Voice**: the elf and the Immortal are fully voiced (multiple voice options). Era 1 dialogue uses an invented proto-language with subtitles that become clearer as language develops.
- **Tone**: wonder at discovery, warmth in daily life, terror in catastrophe, grief after Era 5, hope through the search, catharsis at the end.

---

## 15. Honest scope risks

These must be said clearly.

1. **500+ hours with all-original assets at maximum graphics is the scope of a large AAA studio** (hundreds of people, many years). With one person and an AI assistant, it will take many years and requires heavy use of procedural generation. Plan for Early Access as a long, open-ended process.
2. **I can write design, code, shaders, tools, text and data, but I cannot run Unreal Engine or produce final 3D art from this environment.** Riccardo (or contributors) will need to run the editor, build, test and import. 3D art, animation, music and voice acting are the largest bottlenecks. Original assets can be produced with procedural tools (Houdini/PCG/Blender geometry nodes), photogrammetry of real objects you scan yourself, and AI-assisted tools whose output you own, but quality "best possible" art still needs skilled artists.
3. **Thousands of simulated people + photoreal graphics** is technically hard, and consoles (if added later) would be harder still. The architecture (separate doc) is designed for it, but consoles would need lower simulation detail than a 4090 PC.
4. **Consoles are deferred** (Steam only for now). If they are added later, they require platform-holder approval, dev kits, certification and a separate version without explicit scenes.
5. **The fixed death of a child** is strong material. It needs care in writing and a content warning at the start.
6. **Running a local LLM inside a shipped game** is heavy (VRAM, disk, console limits). See the architecture doc for the recommended approach.
7. **Creating a character from a photo** touches privacy and the law (face data). It is designed to run entirely on the player's computer and store nothing but sliders (Section 9.7), and it needs a legal check before release. It also needs its own AI training pipeline, which adds work to the editor phase.
8. **Explicit sex in the base game** makes the whole game adult-only on Steam: hidden from users who haven't turned on adult content, less present in the store, unavailable in some countries, and not possible on consoles without a separate version (Section 12.1).

Recommended mitigation: build in **vertical slices**. First the editors (Immortal + elf), then Era 1 with ~200 simulated Lives and the meeting with the elf. Only expand once those feel right.
