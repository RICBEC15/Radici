# Era 9 — The Mortal Years (detailed)

Version 0.1 · 2026-12-16 · Owner: Riccardo (RICBEC15)

> **What this is.** Riccardo decided on 2026-12-16 that the price of the resurrection is that **the Immortal loses
> their immortality**, and asked for a new **Era 9 in which they must work out how to get it back**. This file is
> that era: from the morning after the resurrection (end of Era 8, `docs/eras/detail/era-8.md`, PR #20) to the day
> the Immortal is immortal again and the run's Destiny closes the story. It uses the same format as the other era
> details (PR #13, #14, #17, #20) and the mission rules of `docs/05-missions.md` (PR #11: every mission at most 30
> minutes, almost never repetitive, plus films).
>
> **Two rules from Riccardo shape everything here.**
> 1. **The Price is immortality** (2026-12-16). The Loom always brings Saelith and Aren back, and the Immortal always
>    pays with their immortality. Era 9 is the road back.
> 2. **Every other life form lives at most 500 years** (2026-12-16), counted in lived years; **Saelith is the one
>    exception** (Era 8 §4.2, design doc §2 "Lifespans", PR #20). Era 9 turns this into its central fact (the
>    **Wall**, Section 4.4) and its central sorrow: Aren has at most 159 years left, and a mortal Immortal would leave
>    Saelith alone for ever.
>
> **The origin.** Era 8 now says the Immortal carried an **Ember**, a woven seed of the Loom that fell on Home before
> Era 1, and that the Loom unwound it to weave Saelith and Aren (Era 8 §4.2–4.3, PR #20, head 3509b3f). Era 9 is
> written on that canon: the road back is **weaving a new Ember**. Riccardo can still swap the origin; Era 9 depends on
> it only in a few lines, listed in Section 4.3.
>
> **Story mode.** This doc proposes **60 hours for Era 9, ~54 of them story mode** (open point 2). The 46 major
> missions and 12 films below are ~19 hours; the story arcs of Section 7 fill the rest.
>
> The mission list is also in data form, `data/missions/era9-major.json`, and passes the mission checker
> (`tools/missions/check_missions.py`, PR #11, with the archetypes extended to Era 9): 46 missions,
> 12 films, every mission 25 minutes or less by design (average 24), no archetype repeated within 8
> missions, a twist in every mission.

---

## 1. The era in one page

**Years:** SR 882 → SR ~935, about 53 years, in every run. *SR = Sighting Reckoning: SR 0 is the year the Visitor
was first seen, the first year of Era 5.* With a faster-than-light route the Immortal can travel back to the Solar
System; without one, everything happens on the unknown planet and the Solar System comes through the ship's archive
(Section 2.2).

**Where it starts.** The family is alive. Saelith wakes with her memories, Aren wakes twenty, as he always will be.
The next morning the Immortal cuts a hand on a stone, and the cut does not close. The Price has been paid: the Ember
is gone, and for the first time since the first fire the Immortal is mortal. They will age, tire, fall ill, and at the end die, like
every person they ever walked beside.

**What happens.** Six chapters:

1. **The First Grey Hair.** Learning to be mortal: a wound that stays, a grey hair, a race Aren lets them win,
   ARIA's model of the time left (about fifty years), the town of Loomside, and the decision, with Saelith, to look
   for a way back.
2. **The Pattern.** An exact record of the Immortal's body as it was while immortal: the Watcher's scans, the Vharr
   clone vault of Era 7, the Hollow Defector's copies, and the graves of the copies who grew old. The Pattern is
   complete and useless alone: **the immortality was the Ember, never the body**.
3. **The Wall.** No living thing but Saelith lives past about 500 years. Aren will reach the Wall around SR 1040.
   The **Ever**, a movement that wants the cure for everyone, rises around Calder Ashe. The Immortal breaks a leg, and
   the Engine is funded along the run's leading science: a machine that holds a body to its Pattern and that the
   Loom may take for its own weave.
4. **The Cause.** Aren proves the Ember held the body like an anchor holds a boat. The Keepers say only the Loom can
   weave an Ember, from seed and thread. The burned-out Ember of the other bearer gives the makers' pattern. The seed
   is the Pattern; the thread cannot be anything alive. It can be the one thing that has lasted longer than any
   Wall: **a people's memory of the Immortal**.
5. **The Engine.** Saelith names her fear; Ashe dies at five hundred; Tamsin Fen is rescued; the Immortal's heart
   fails, and Aren writes a second letter; the first live test shows the thread holds one pattern only.
6. **The Reweaving.** The last road across the storm country, everyone's memories gathered on the shore, the Engine
   joined to the Loom, a new Ember woven into the Immortal, a cut that closes, the promise, and the Destiny.

**How it ends.** Always the same way: the Immortal is immortal again (Riccardo, 2026-12-16). What changes from run to
run is the Engine's road, what the Ever became, the face the Immortal keeps, what Saelith said, and the world of the
Destiny. After the story, Aren's last day is a Moment he spends with his father (Section 4.6, decided by Riccardo
on 2026-12-16).

---

## 2. Timeline

### 2.1 A run with a faster-than-light route

| SR | Event | Chapter | The Immortal's body |
|---|---|---|---|
| 881 | The resurrection (end of Era 8). The Price is paid. | — | Their editor age (the face made at the start) |
| 882 | The cut that stays. Keeper Thol explains what was spent. | 1 | +1 year |
| 883–886 | First grey hair, Loomside founded, ARIA's model, the family house. | 1 | +2 to +5 |
| 888 | The decision. | 1 | +7 |
| 888–897 | The Pattern: the Watcher's archive, the trip to the Solar System, the Vharr vault, the copies' graves, Home, the Defector. | 2 | +7 to +16 |
| 898–907 | The Wall, the charter, the Ever, the fall, the Engine funded, Ashe's offer, the raid. | 3 | +17 to +26 |
| 910–919 | The anchor explained, the oldest memory, the Keepers, the other bearer's Ember, the thread, what lasts, the new light. | 4 | +29 to +38 |
| 920–929 | Saelith's fear, Tamsin rescued, Ashe dies, the Engine built, the heart fails, the first live test. | 5 | +39 to +48 |
| 931–935 | The last road, the memories, the Loom wakes, the reweaving, the Destiny. | 6 | +50 to +54, then held |

The Immortal visibly ages through the era (character model, voice, movement, combat; Section 9). Saelith and Aren do
not visibly change: an elf and a son who stopped at twenty.

### 2.2 A run without a faster-than-light route

Design doc §5.7 promises that a run without FTL is complete. In Era 9 the Immortal no longer has centuries to spend
on sub-light crossings, so:

- **Dates stay the same on the planet.** (In a no-FTL run Era 8 ends around SR 1060, so every Era 9 date moves by the
  same amount, about +180 years.)
- The Vharr vault records, the Hollow copies and Home's recorded city crossed with *Threshold*'s library in Era 8
  (arc A of Era 8 copies the Solar System's archives aboard). Missions E9-M09 to E9-M13 are played in the ship's
  archive and through remote bodies over the laser link instead of on a flight home; their summaries in Section 6
  note this.
- Everything else is identical.

---

## 3. Discoveries and technologies

Era 9 is the era of **the body and of memory**. Most discoveries are longevity science (which always stops at the
Wall), the Engine (built along the run's leading science), and the Immortal's own clues.

### 3.1 Longevity science (always stops at the Wall)

| # | Discovery | SR | Unlocked by | What it does in the game | Real basis |
|---|---|---|---|---|---|
| D1 | **Reading the body's clocks** | 885 | E9-M06 Fifty Years | Measures biological age; the Immortal's real remaining time appears on the Body panel. | Epigenetic clocks (Horvath, 2013) |
| D2 | **Clearing worn cells** | 890s | arc B | Removes cells that stopped dividing; fewer illnesses of age for the colony. | Senolytic drugs (trials since 2015) |
| D3 | **Partial reprogramming** | 898 | E9-M16 The Wall | Winds cells back without erasing who they are; lifespans grow toward the Wall. | Yamanaka factors; partial reprogramming in mice (2016 on) |
| D4 | **Regrown organs** | 900s | arc B | Hearts, kidneys and bones regrown from the patient's own cells; used to save the Immortal in E9-M37. | Organoids; lab-grown tissue |
| D5 | **The Wall** | 898 | E9-M16 | A fact of every world in the game: no living thing lives past about 500 years, whatever medicine does. The encyclopedia marks it "a law of this universe (game rule)". | Game rule (Riccardo, 2026-12-16) |
| D6 | **Longevity charters** | 899 | E9-M17 Five Hundred | Who gets longevity medicine and when; a culture meme that spreads to every colony (Harmony or Dominion leaning). | Health law; rationing ethics |

### 3.2 The Engine (one road per run)

The Engine is the machine that holds a body to its Pattern. Its road is the run's leading science, the same four
paths as Era 8 §4.1. Like the Loom, the Engine's last step is marked in the encyclopedia as **"not explained by any
human science"**: humans build what they understand around a principle they do not.

| # | Road | Comes from | What the Engine looks like |
|---|---|---|---|
| D7 | **Gene loom** (genetics) | Era 8 D17, D19 | A tank and a sequencer the size of a house; the body's repair is guided cell by cell toward the Pattern. |
| D8 | **Mind mirror** (mind upload) | Era 8 D31, D32 | A full map of the Immortal, mind and body, kept and compared every moment. |
| D9 | **Time lock** (physics of time) | Era 8 D20–D23, D33 | A field that pins the body to one moment of the Pattern. |
| D10 | **Alien frame** (xeno-technology) | Era 8 D24–D30 | Built from the Archivists' and the Gardener's knowledge; nobody fully understands it, the Immortal included. |
| D11 | **The Ember's thread** | E9-M29, E9-M39 | Spins the Chronicle into thread the Loom can weave from (Section 4.2). |

### 3.3 Life on the planet

| # | Discovery | SR | Unlocked by | What it does |
|---|---|---|---|---|
| D12 | **Loomside** | 884 | E9-M05 | The first town; its shape (set by the player) decides the era's colony missions. |
| D13 | **Storm-season forecasting** | 900s | arc A | The planet's storm country becomes crossable at the right time (needed for E9-M40). |
| D14 | **Two-moon calendar** | 880s | arc C (Aren) | Aren's calendar for the planet; a culture meme. |
| D15 | **The living Chronicle** | 917 | E9-M30 What Lasts | Memories of the Immortal from every era gathered as one record; it becomes the new Ember's thread. |

### 3.4 The search (the Immortal's own clues)

These never fail: a run may read some through different missions, but the chain always reaches the reweaving.

| # | Clue | Where | What it tells |
|---|---|---|---|
| K1 | **The Ember was spent** | E9-M02 | The Loom unwound the Ember into the resurrection. Nothing is stored to take back, and the Loom no longer opens for the Immortal. |
| K2 | **The rewoven body** | E9-M08 | In every scan the Immortal's body returned to one fixed shape: it was rewoven, not healed. |
| K3 | **Not in the blood** | E9-M12, E9-M15 | The Vharr's copies aged; a body from the Pattern ages. The immortality was the Ember, never the body (as Era 8 §4.2 says). |
| K4 | **The hand** | E9-M14 | The Hollow saw the reweaving in their scans too, and named it without understanding it. |
| K5 | **The Wall** | E9-M16 | Every living thing but Saelith ends by about 500 lived years. |
| K6 | **The anchor** | E9-M25 | The Ember held the body to one pattern, like an anchor holds a boat. |
| K7 | **Before the first fire** | E9-M26 | The Ember was already holding on the first night the Watcher watched. |
| K8 | **Seed and thread** | E9-M27, E9-M28 | Only the Loom can weave an Ember, from seed and thread; the other bearer's burned-out Ember holds the makers' pattern for it. |
| K9 | **What lasts** | E9-M30 | A people's memory is older than any Wall, and a true pattern of memory is what the Loom weaves from: it can be the thread. |

---

## 4. How immortality is lost and recovered

### 4.1 What was lost: the Ember

- **What the Immortal had** (Era 8 §4.2): an Ember, a woven seed of the Loom, rewove their body whenever it was hurt
  or grew old, holding it to one fixed pattern. It also made them the only one the Loom answers to.
- **What the Loom did** (Era 8 §4.3, E8-M51, the Price): it unwound the Ember into the thread that held Saelith's
  and Aren's patterns together while their new bodies formed. The thread was **spent**, not stored. Aren did not
  become immortal; Saelith was already the one exception to the Wall and still is.
- **What was left:** a normal human body, at the age the Immortal appeared (their editor age), starting to age that
  morning, and a Loom that no longer opens for them.

### 4.2 How it is rebuilt: a new Ember

The Loom weaves from **seed** and **thread** (Era 8: "a true pattern of memory and seed"). A new Ember needs both,
plus a way to make the Loom open for someone who no longer carries one.

| Piece | What it is | Found in | Why it is needed |
|---|---|---|---|
| **The seed: the Pattern** | An exact record of the Immortal's body while the Ember held it | Chapter 2 (E9-M08 → E9-M15) | It is the shape the new Ember will hold. Alone it is not enough: a body built from it ages (K3). |
| **The key: the Engine** | A human machine that holds a living body to its Pattern | Chapters 3 and 5 (E9-M22, M35, M39) | The Loom has never rewoven a living body and opens only for its own weave. Holding the Immortal to the Pattern, the Engine looks to the Loom like an Ember. Built along the run's leading science (D7–D10). |
| **The thread: what lasts** | The species' memory of the Immortal, gathered in the Chronicle | Chapter 4 (E9-M29, M30), Chapter 6 (E9-M41) | The thread must outlast the one it holds, so nothing alive can be it (the Wall), and Saelith's life will not be spent on it (the promise of E9-M07). The memory of a people can. |

At the end (E9-M42, F11) the Engine is joined to the Loom, the Loom takes it for its own weave, and it weaves a new
Ember from the Pattern and the Chronicle in the same place the old one was.

**Why the thread is the species' memory.** It is the game's fantasy made literal: the Immortal is the one who walks
beside a species for its whole history, and now they are immortal *because* the species remembers them. The old
Ember was a gift to no one; the new one is woven from everyone. If the species were ever completely forgotten (a
Dignified Extinction that leaves no legacy), the thread would thin: the post-story can use this, the story never
does.

### 4.3 If the origin changes

The Ember was written in the Era 8 thread and Riccardo can still swap it. Era 9 needs only three things from any
origin:

1. Something held the Immortal's body to one pattern (K2, K6).
2. It was already holding on the first night the Watcher watched (K7).
3. It was spent at the resurrection and cannot simply be found again, so the Immortal must have a new one made.

If the origin changes, only E9-M02's twist, E9-M26's twist, E9-M27 and E9-M28 (the other bearer) and the word
"Ember" change. The Pattern, the Engine, the thread, the Wall and the whole family story stay.

### 4.4 The 500-year rule in Era 9 (the Wall)

- **No living being but Saelith lives longer than about 500 lived years** (torpor years in machines do not count).
  Humans with the best medicine, elves, Hollow (about two centuries), the Vashari, the Kesh-Nu: all of them.
  Machines (ARIA, the Watcher, the Keepers, the Archivists, the Loom, the Engine) are not alive and are not under the
  Wall.
- **Aren:** he has lived 341 years, so after the return he has at most **159 more**: he reaches the Wall around
  **SR 1040**, about a century after the story ends. He keeps the look of twenty until then (Riccardo, 2026-12-15).
- **Saelith** is the one exception, as decided in the Era 8 thread. This is why the Immortal's recovery matters to
  her most: without it she would outlive her husband and her son.
- **People in Era 9 who show the Wall:** Dr. Mira Okonkwo-Lind (412 at SR 898), Calder Ashe (dies on his 500th
  birthday, SR 922), the Hollow Defector (old for a Hollow), Vaelor (the heir of the name, see Era 8 §8).

### 4.5 Why nobody else can have it

- The new Ember is woven to one Pattern, and the Pattern is unique: it was recorded while the old Ember held.
  Nobody else has ever been held, so nobody else has a Pattern.
- The thread holds one: E9-M38 shows a volunteer's test fail ("a species remembers one witness").
- The other bearer's Ember is burned out and cannot be relit (E9-M28): the Ever's hope of a second Ember ends there.
- The Wall is never broken in the game, for anyone, by any science.

### 4.6 Aren's last day (decided by Riccardo, 2026-12-16)

Riccardo: "fai che lo passa insieme al padre". Aren reaches the Wall around SR 1040, about a century after the
story ends, and **he spends his last day with his father**.

- It is a Moment of the post-story sandbox, **"The Last Night Sky"**, and it always happens in a run that keeps
  playing that long. The game tells the player it is coming (the Body panel shows Aren's years) and never hides it.
- Aren and the Immortal spend the day together, just the two of them: the places of his life the player chooses
  (the island of Era 4, the ridge observatory of Era 9), then the night under the stars, as on the hill in E9-F02.
  He dies at dawn, at twenty in body, with his father beside him.
- Saelith says goodbye to him in the morning and leaves the day to the two of them; she waits for the Immortal at
  home. After it, the Immortal and Saelith carry him in memory, and Aren becomes part of the Chronicle, the thread
  of the Immortal's Ember.
- Era 9 prepares it: E9-F02 *Twenty Forever* (father and son under the stars), E9-M20 *The Fall* (the son carries
  the father), E9-M37 *The Second Letter* (the son at the father's bedside). On the last day it is the other way
  round: the father at the son's side.
- The Loom never brings Aren back a second time.

---

## 5. Films

12 films, 36 minutes in all (inside the 12–16 per era of `05-missions.md` §7). No signature film:
the game's four signature films stay where they are (the reweaving fits in 6 minutes). Every film can be paused,
skipped and rewatched in the Theatre. Choices never happen in films.

| # | Film | SR | Min |
|---|---|---|---|
| E9-F01 | The Morning After | SR 882 | 3 |
| E9-F02 | Twenty Forever | SR 883 | 2 |
| E9-F03 | The Decision | SR 888 | 3 |
| E9-F04 | The Pattern | SR 897 | 3 |
| E9-F05 | The Engine Hall | SR 905 | 2 |
| E9-F06 | Ten Years | SR 910 | 3 |
| E9-F07 | What Lasts | SR 918 | 3 |
| E9-F08 | For the Day You Are Not There | SR 926 | 2 |
| E9-F09 | The Cell That Stayed | SR 929 | 2 |
| E9-F10 | The Old Traveller | SR 931 | 2 |
| E9-F11 | The Reweaving | SR 934 | 6 |
| E9-F12 | Destiny | SR 935 | 5 |

Plus news over the laser link between missions (each under a minute), years old when it arrives from Home.

---

## 6. The 46 major missions

In story order. ★ = spine mission (cannot be skipped; 38 of them). Times are design budgets (travel + play +
talk + scenes), always 25 minutes or less, so even slow players stay under 30. SR dates are for every run (Section
2.2 for the Solar System missions without FTL). Everything in Era 9 is new: nothing in it changes an event of
Riccardo's videos.

### Chapter 1 — The First Grey Hair (SR 882–888)

**E9-F01 · Film · The Morning After** (3 min, SR 882). The first morning after the resurrection. The family sleeps in the Keepers' garden. The Immortal goes down to the stream to wash, cuts a hand on a stone, and watches the blood. It does not stop. For the first time in all of history, a cut stays open.

**E9-M01 · The Cut That Stays ★** · SR 882 · `heal_the_sick` / craft · 23 min · lead: Saelith (C394)  
The wound will not close. Clean it, bind it and learn, for the first time, what every other person in history knew: a body can be hurt and stay hurt. Saelith and Aren notice before the Immortal says a word.  
*Twist:* Saelith laughs and cries at once: 'Now you bleed like the rest of us.' She teaches them to bind it the way she bound her own cuts in Era 1.

**E9-M02 · What the Loom Took ★** · SR 882 · `trial_or_judgement` / talk · 24 min · lead: Keeper Thol (C389)  
Go to Keeper Thol and ask what exactly was paid. The Ember that rewove the Immortal's body for all of history is gone (Era 8 §4.2–4.3). The Loom weaves the dead from memory and seed; it has never rewoven a living body.  
*Twist:* The Ember was not stored, it was spent: the Loom unwound it into the thread that held Saelith's and Aren's patterns together while their bodies formed. There is nothing left in the Loom to take back, and the Loom no longer opens for the Immortal: it answers only to an Ember-bearer.

**E9-M03 · First Grey Hair ★** · SR 883 · `family_day` / talk · 24 min · lead: Aren (C395)  
A lazy morning on the porch of the first house on the planet. Saelith braids Aren's hair as she did when he was small, and Aren, looking up, spots a single grey hair on the Immortal's head.  
*Twist:* Aren finds it first and jokes about it, then goes quiet: for the first time in the family he is the one who will stay the same while someone he loves changes.

**E9-F02 · Film · Twenty Forever** (2 min, SR 883). Aren on a hill at dusk, twenty as he will always be, watching his father climb the path below a little more slowly than last year. He does not go down to help. He waits, and they sit together under stars nobody has named.

**E9-M04 · Race to the Ridge** · SR 884 · `crossing` / action · 23 min · lead: Aren (C395)  
Aren challenges his father to the old race from the island of Era 4: across the river, up the scree, first to the ridge. Play it in the body the Immortal has now: lungs that burn, legs that tire.  
*Twist:* At the top the Immortal realises Aren slowed down at the end on purpose. He has never had to do that before.

**E9-M05 · A Name for the Valley ★** · SR 884 · `found_a_place` / strategy · 23 min · lead: Governor Ilyan (C352)  
The crew of *Threshold*, the Keepers and the first elves born on the planet need a town. Lay out Loomside: water, fields, the Keepers' ground left untouched, the Loom at the centre. The player's choices set the town's shape for the rest of the era.  
*Twist:* Saelith proposes the name of the valley where they met in Era 1; the crew votes, and the oldest name the Immortal knows comes back to life.

**E9-M06 · Fifty Years ★** · SR 885 · `apprentice` / talk · 24 min · lead: ARIA (C351)  
ARIA teaches the Immortal the biology they never needed: cells that wear, clocks written in the genes, a heart with a number of beats. Then she shows the model of their own body.  
*Twist:* ARIA admits she ran the model ten times hoping for a different number. Every time the answer was about fifty good years.

**E9-M07 · A House of Two Hands ★** · SR 886 · `shared_task` / action · 25 min · lead: Saelith (C394)  
Build the family's real house with Saelith, beam by beam, the way they built a shelter in Era 1. While the walls go up, talk about the question neither of them has asked aloud: should the Immortal try to get it back?  
*Twist:* Saelith says she will help them look for a way back, and asks one promise: never to trade any of them for it. Her answer comes from her AI (design doc 3.3): she may also ask them to wait, or to stay mortal with her.

**E9-F03 · Film · The Decision** (3 min, SR 888). Night at the Loom. The Immortal sits alone in front of the machine that took their forever. Footsteps: Saelith, then Aren, then ARIA's light. Nobody speaks. In the morning the search begins.

### Chapter 2 — The Pattern (SR 888–897)

**E9-M08 · The Watcher's Archive ★** · SR 888 · `decode` / craft · 24 min · lead: the Watcher (C386)  
The Watcher, recovered in Era 8, kept scans of the Immortal through all of history. With ARIA, rebuild its damaged log into a record of the Immortal's body as it was while immortal: the first piece, the Pattern.  
*Twist:* In every scan the Immortal's body returns to the same shape, as if each wound were rewoven back to one fixed picture. The Watcher had a field for it and left it blank.

**E9-M09 · The Way Home ★** · SR 889 · `launch_window` / strategy · 24 min · lead: Selka (C361)  
The rest of the Pattern is in the Solar System: the Vharr cloning vault of Era 7. Plan the trip home on the run's faster-than-light route. Without FTL the vault's records were copied aboard *Threshold* in Era 8, and this mission plans the search through the ship's library instead.  
*Twist:* Selka, born between the stars and now old, insists on flying the Immortal herself: 'You carried me when I was born. I carry you now'

**E9-M10 · The Vharr Vault ★** · SR 890 · `ruin_dive` / explore · 25 min · lead: Yara Adeyemi (*new*)  
In the Belt, with the salvager Yara Adeyemi, enter the wreck where the Vharr cloned the Immortal in Era 7 (7.I04–7.I05). Recover the clone records: the most complete samples of the Immortal's body ever taken.  
*Twist:* One cloning cradle in the vault is still powered after seven centuries, and empty.

**E9-M11 · Docking in the Dark** · SR 890 · `orbital_rendezvous` / action · 24 min · lead: Selka (C361)  
The vault's power fails while the records are being copied and the station starts to tumble. Dock the shuttle by hand to the spinning wreck to bring the salvage team out.  
*Twist:* The old station's docking ring is Vharr-made and shaped for hands with six fingers; Selka flies it in by eye.

**E9-M12 · Brothers in the Ice ★** · SR 891 · `the_immortal_trace` / explore · 24 min · lead: the Immortal  
Find what became of the Vharr's copies. On the Red World, in an ice cemetery, they lie under their own names: each of them grew old and died, at a normal human age.  
*Twist:* One copy left a message for 'the original': 'Whatever you are, it isn't in the blood'

**E9-M13 · Where We Died ★** · SR 892 · `pilgrimage` / explore · 25 min · lead: Saelith (C394)  
With Saelith and Aren, go back to Home and walk the city where the bomb fell on 17 June SR 11. They see the place of their death for the first time; the Immortal sees it for the first time with them alive. Without FTL, the walk is through the archive's recorded city, aboard the ship.  
*Twist:* In the old city's soil Aren finds the foundation stone of his observatory, and his own handwriting on it.

**E9-M14 · The Defector's Copy ★** · SR 893 · `outsider_in` / talk · 24 min · lead: the Hollow Defector (C358)  
The Hollow Defector of Era 8, now old among humans, holds the Hollow copies of the Watcher's reports. Win them: the Defector gave up everything once and is in no hurry to help the walker of the bomb's target world.  
*Twist:* The Hollow had their own scans of the Immortal, finer than the Watcher's, and their own word for the correction in them: 'the hand'. The Defector does not know whose hand.

**E9-M15 · The Pattern Assembled ★** · SR 897 · `experiment` / craft · 25 min · lead: ARIA (C351)  
Combine the Watcher's scans, the Vharr samples and the Hollow copies into one exact record of the Immortal: the Pattern. The puzzle is played piece by piece, each source filling another's gaps.  
*Twist:* The Pattern is complete and useless by itself: a body built from it would age, exactly like the Vharr's copies. The immortality was the Ember, never the body.

**E9-F04 · Film · The Pattern** (3 min, SR 897). In ARIA's lab a figure of light turns slowly: the Immortal as they have been in every era, every scar, every unchanging year. Beside it, the real Immortal, older now. Saelith looks from one to the other and takes the real one's hand.

### Chapter 3 — The Wall (SR 898–910)

**E9-M16 · The Wall ★** · SR 898 · `win_a_skeptic` / talk · 24 min · lead: Dr. Mira Okonkwo-Lind (*new*)  
Dr. Mira Okonkwo-Lind shows what the run's longevity science can do: repair, regrow, reset. Life can be stretched a long way, and never past about five hundred years, in any living thing anyone has ever found. She calls it the Wall.  
*Twist:* Dr. Okonkwo-Lind is 412 years old herself, kept young by her own work, and has 88 years left.

**E9-M17 · Five Hundred ★** · SR 899 · `shape_a_law` / strategy · 24 min · lead: Keeper Ansa (C388)  
Loomside must decide who gets longevity medicine, how much and when. Write the charter with the council. Every clause has a cost: in food, in fairness, in the young waiting for room.  
*Twist:* Keeper Ansa confirms what the Immortal feared: Aren has lived 341 years and has at most 159 more, until about SR 1040. Saelith is the one exception. The Immortal, mortal now, will be gone long before either.

**E9-M18 · The Honest Record** · SR 900 · `apprentice` / talk · 24 min · lead: Tamsin Fen (*new*)  
Tamsin Fen, the girl from the shore who asked Aren about Oskar (E8-M53), is grown and wants to be a chronicler. Teach her the Immortal's way of remembering: names, faces, what people were afraid of.  
*Twist:* Tamsin asks to record the Immortal's ageing honestly in the Chronicle, every grey hair and every fall: 'The species should remember you as you are now too'

**E9-M19 · The Ever ★** · SR 901 · `hidden_enemy` / stealth · 24 min · lead: Calder Ashe (*new*)  
Someone is copying the Pattern project's notes. Follow the trail through the market to the Ever, a movement that believes whatever brings the Immortal's forever back can be given to everyone. Their speaker is Calder Ashe.  
*Twist:* Tamsin was recruited by the Ever weeks ago and is the one who tells the Immortal where they meet.

**E9-M20 · The Fall ★** · SR 902 · `escape_the_hazard` / action · 23 min · lead: Aren (C395)  
A landslide in the storm season catches the Immortal on the ridge path. For the first time a fall can kill them. Get out alive; the leg breaks anyway.  
*Twist:* Aren carries his father down the mountain on his back, the way the Immortal carried him home from the cliffs in Era 4.

**E9-M21 · Healing Slowly** · SR 902 · `family_day` / talk · 24 min · lead: Saelith (C394)  
Weeks in bed while the bone mends at a mortal's pace. Saelith reads aloud, Aren brings the sky in sketches, Vaelor brings soup and bad jokes. A mission of small talk and long silences.  
*Twist:* Saelith confesses that through Eras 1 to 4 she was afraid, every single day, of growing old before them. Now it is the other way round, and she finds she is not afraid at all.

**E9-M22 · The Four Roads ★** · SR 903 · `inventor_patron` / strategy · 24 min · lead: ARIA (C351)  
The Pattern says what to rebuild, not how. Fund the Engine: the machine that will hold a body to its Pattern and that the Loom may take for its own weave. Its road is the run's leading science (Section 4.2): genetics, mind mapping, the physics of time or xeno-technology. The other roads stay open as side research.  
*Twist:* Whichever road the run takes, ARIA warns it needs about twenty-five years, and the Immortal has perhaps thirty-five.

**E9-F05 · Film · The Engine Hall** (2 min, SR 905). A hall rises next to the Loom. Scaffolds, cables, the Keepers watching from the doorway. On the wall, Tamsin chalks a date: the year ARIA says it could be finished.

**E9-M23 · Ashe's Offer ★** · SR 906 · `peace_talks` / talk · 25 min · lead: Calder Ashe (*new*)  
Calder Ashe asks for a meeting. The Ever will give workers, metal and their best minds to the Engine if what it makes is shared. Accept, refuse, or find a third way.  
*Twist:* Ashe is 496. He has four years left. He is not greedy, he is afraid, and he asks the Immortal what it was like to never be.

**E9-M24 · Night Raid on the Archive ★** · SR 907 · `raid_defense` / action · 23 min · lead: Vaelor (C379)  
The Ever's radical wing, without Ashe's blessing, breaks into the archive at night to steal the Pattern. Defend it in a body twenty-five years older than it ever was.  
*Twist:* The Immortal cannot fight as they used to; Vaelor fights beside them and shows them how an old elf fights: fewer blows, better placed.

**E9-F06 · Film · Ten Years** (3 min, SR 910). Ten years in three minutes. The Engine grows; Aren's telescope rises on the ridge; Tamsin's chronicle fills; the Immortal's hair goes white at the temples, then everywhere. Saelith does not change. Neither does Aren. They hold the Immortal's hands on either side.

### Chapter 4 — The Cause (SR 910–919)

**E9-M25 · Why the Copies Aged ★** · SR 910 · `field_observation` / talk · 24 min · lead: Aren (C395)  
Aren, the astronomer, has a theory about how the Ember worked and needs his father to help him test it against the Watcher's log, one scan at a time, night after night.  
*Twist:* Aren proves it with the Watcher's timing data: every wound was undone faster than any cell can act. The Ember did not make the body strong; it held it to one pattern, like an anchor holds a boat.

**E9-M26 · The Oldest Memory ★** · SR 911 · `the_immortal_trace` / explore · 24 min · lead: the Immortal  
On the planet's plain that looks like Home in Era 1 (E8-M47), walk back through the Immortal's oldest memory: waking on the empty plain, the first cold, the first fire. Look for the moment it began.  
*Twist:* The oldest scan in the Watcher's log shows the Ember already holding on the first night it watched: it fell, and was woven into them, before the first fire.

**E9-M27 · The Keepers' Silence** · SR 912 · `win_a_skeptic` / talk · 24 min · lead: Keeper Thol (C389)  
The Keepers have always answered every question but one: can a new Ember be made? Persuade the circle of machines to say what they know.  
*Twist:* Keeper Thol finally answers: only the Loom can weave an Ember, from seed and thread, and the makers' way of doing it died with them. The Keepers keep the Loom, not the recipe.

**E9-M28 · The Other Bearer ★** · SR 914 · `decode` / talk · 25 min · lead: the Archivists (C363)  
The Archivists hold the image of another Ember-bearer, from another world, long gone (E8-F08). Follow it to what is left of their Ember and decode it with the Archivists. The Ever are looking for it too: they hope a second Ember could make someone else immortal.  
*Twist:* The other bearer's Ember is not lost: it is burned out, and still holds the makers' pattern for weaving one. The Loom can weave a new Ember if it is given seed and thread.

**E9-M29 · The Thread ★** · SR 915 · `experiment` / craft · 24 min · lead: ARIA (C351)  
With ARIA, model the weaving of a new Ember: the Pattern is the seed, but what can be the thread? Try every candidate the colony can think of, and watch each one fail in the model.  
*Twist:* Nothing that lives can be the thread: every life but Saelith's ends by five hundred years, the thread must outlast the one it holds, and Saelith's life cannot be spent on it (the Immortal's promise, E9-M07).

**E9-M30 · What Lasts ★** · SR 917 · `retell_the_myth` / talk · 24 min · lead: the Last Chronicler (C399)  
What lasts longer than five hundred years? Stones. Stars. And the memory of a people. With the Last Chronicler, tell the Immortal's story from the first fire to today, so that it can be held.  
*Twist:* The History Book has a chapter on the Immortal in every era since the first fire. The species has remembered them for its whole history: that memory is older than any Wall, still alive, and a true pattern of memory is what the Loom weaves from.

**E9-F07 · Film · What Lasts** (3 min, SR 918). Faces from every era, people the Immortal walked beside, fading one into the next: the band around the first fire, the village, the empire, the printers, the factory workers, the soldiers of the Reclamation, the crew of *Threshold*. All of them remembered. All of them gone. Except the memory.

**E9-M31 · A New Light** · SR 919 · `strange_sign` / explore · 24 min · lead: Aren (C395)  
Aren finds a point of light that was not in last year's sky. Track it with him across a season of nights. It is not part of the Immortal's search; it is the first sign of what comes after the story (C400).  
*Twist:* The light moves: a lens far beyond the galaxy is slowly turning toward the planet.

### Chapter 5 — The Engine (SR 920–929)

**E9-M32 · Saelith's Fear ★** · SR 920 · `shared_task` / talk · 24 min · lead: Saelith (C394)  
Plant the orchard Saelith wanted since Era 3, row by row. She has something to say and takes her time.  
*Twist:* Saelith names the fear: she will outlive Aren too, and the Immortal is the only one who could stay with her after. Her answer after that comes from her AI and the whole relationship, and none of her answers stops the Engine.

**E9-M33 · Take Tamsin Back ★** · SR 921 · `rescue_captives` / stealth · 24 min · lead: Calder Ashe (*new*)  
The Ever's radicals take Tamsin Fen and offer her for the Pattern. Get her out of the caves without killing anyone if you can; the Immortal is too old now to fight their way through.  
*Twist:* Ashe himself, dying, guides the Immortal through the caves to stop his own followers.

**E9-M34 · Ashe at Five Hundred** · SR 922 · `memorial` / talk · 23 min · lead: the Immortal  
Calder Ashe dies on his five hundredth birthday, as the Wall says he would. Speak at the funeral of the man who fought you, in front of the people who followed him.  
*Twist:* Before he dies Ashe asks the Immortal to remember him. He is the first person to ask to be part of the thread, and he will not be the last.

**E9-M35 · Raising the Engine ★** · SR 923 · `raise_a_monument` / strategy · 24 min · lead: ARIA (C351)  
Build the Engine itself, with the whole colony, the Ever's volunteers included if they were accepted. Plan the work, the power and the materials across five years of building.  
*Twist:* The road decides the machine: a gene loom, a mind mirror, a time lock or an alien frame. Each road gives the Engine a different face and the same purpose.

**E9-M36 · Brothers in Arms** · SR 924 · `duel` / action · 23 min · lead: Vaelor (C379)  
Vaelor teaches the Immortal to fight in an old body: balance, timing, letting the other tire. A sparring match between brothers-in-law, watched by half of Loomside.  
*Twist:* Vaelor lets the Immortal land the last blow, then says he did not let them: the old fighter is better than the young one ever was.

**E9-M37 · The Second Letter ★** · SR 926 · `heal_the_sick` / talk · 24 min · lead: Aren (C395)  
The Immortal's heart fails. Dr. Okonkwo-Lind and Aren keep them alive through a long night. Play the night from the bed: what the Immortal says, to whom, and what they leave unsaid.  
*Twist:* At his father's bedside Aren writes a second letter, 'for the day you are not there', as he wrote the first at Oskar Fen's bedside in Era 4.

**E9-F08 · Film · For the Day You Are Not There** (2 min, SR 926). Morning in the infirmary. The Immortal is alive. On the table, a folded letter in Aren's handwriting. Aren is asleep in the chair. Saelith puts the letter in the Immortal's hand and says: 'Not yet.'

**E9-M38 · The Ever Divided ★** · SR 927 · `schism` / strategy · 25 min · lead: Tamsin Fen (*new*)  
Without Ashe the Ever splits: some want to burn the Engine, some want to help. Keep Loomside from tearing itself apart, with Tamsin speaking for the ones who want to help.  
*Twist:* A volunteer from the Ever offers to be the Engine's first human test, and the test proves the thread holds only one pattern: a species remembers one witness.

**E9-M39 · The Cell That Stayed ★** · SR 929 · `first_demonstration` / action · 25 min · lead: Dr. Mira Okonkwo-Lind (*new*)  
The first live test of the Engine: a line of cells grown from the Pattern, held by a thread of the Chronicle. Run it, keep the power steady and watch the cells for a year in a few minutes.  
*Twist:* The cells from the Pattern stop ageing, and every other cell line in the test still meets the Wall. Only the Pattern is held.

**E9-F09 · Film · The Cell That Stayed** (2 min, SR 929). A microscope, a single cell, a counter that should be climbing and is not. Dr. Okonkwo-Lind sits down on the floor of the Engine Hall and laughs.

### Chapter 6 — The Reweaving (SR 931–935)

**E9-F10 · Film · The Old Traveller** (2 min, SR 931). The Immortal, very old now, walks out of Loomside with a stick, Saelith on one side and Aren on the other. Behind them, the whole town.

**E9-M40 · The Last Road ★** · SR 931 · `escort` / action · 25 min · lead: Vaelor (C379)  
The Engine must be joined to the Loom at the planet's heart, across the storm country. Bring the oldest person on the planet there alive: pace, shelter, weather and a body that has very little left.  
*Twist:* The road passes the place where the family woke in SR 881; Aren and Saelith stop there and will not go on until the Immortal has rested.

**E9-M41 · Everyone Who Remembers ★** · SR 932 · `festival` / talk · 25 min · lead: the Last Chronicler (C399)  
The thread is a people's memory. On the shore, everyone who knows the Immortal adds a memory to the Chronicle, from Loomside, from Second Hearth, from Home over the link. Walk among them and listen.  
*Twist:* Memories arrive from every colony and every people met in Era 8, and the last one is from the Hollow Defector: a memory of the Immortal it has never told anyone.

**E9-M42 · The Loom Wakes ★** · SR 933 · `recover_lost_tech` / craft · 24 min · lead: the Loom (C391)  
Join the Engine to the Loom. The Loom has never rewoven a living body; with the Engine holding the Immortal to the Pattern, it can weave a new Ember into them from the Pattern and the Chronicle. Wire, tune and balance the two machines while the Keepers sing the old pattern-song.  
*Twist:* The Loom takes the Engine for its own weave and opens. It remembers the Ember it unwound at the resurrection and weaves the new one in exactly the same place.

**E9-M43 · Which Face ★** · SR 934 · `family_day` / talk · 23 min · lead: Saelith (C394)  
The night before the reweaving. The Engine can hold the Immortal as they are now or as the Pattern shows them, the face the player made at the start of the game. Talk it over with Saelith under the two moons.  
*Twist:* Saelith says she would love them grey, but the choice is the Immortal's. The player picks: the face of the editor, or the face of today.

**E9-F11 · Film · The Reweaving** (6 min, SR 934). The Loom and the Engine together. Light runs through the Chronicle's memories like thread and gathers into a small woven seed of light: a new Ember. The Immortal's breath slows, stops, and starts again. A hand flexes. The heartbeat on ARIA's screen steadies and stays. Saelith's theme and the Immortal's theme, then the theme of the whole species, played by everyone on the shore.

**E9-M44 · The Cut That Closes ★** · SR 934 · `keep_the_flame` / explore · 24 min · lead: Aren (C395)  
The morning after, at the same stream as the first mission of the era. Wash, climb, run, test the body. Then a small cut on a stone, and a long wait for the blood.  
*Twist:* Aren cuts his own hand next to his father's to compare. His bleeds like any mortal's; his father's closes before the drop falls. Aren laughs, then hugs them hard.

**E9-M45 · The Promise ★** · SR 935 · `retell_the_myth` / talk · 25 min · lead: Saelith (C394)  
On the shore at sunset, with Saelith, Aren, Vaelor, ARIA and Tamsin, the Immortal makes a promise about the centuries ahead: to remember every person they met, and what they will do when the Wall comes for Aren.  
*Twist:* Aren asks his father for one thing: when his own day comes, around SR 1040, to spend it together, just the two of them. The Immortal promises (Section 4.6).

**E9-M46 · The Witness ★** · SR 935 · `shape_a_law` / strategy · 24 min · lead: the Last Chronicler (C399)  
The last mission of the story: with the council, set the course of the civilization for the centuries the Immortal will now see, and choose where the Destiny leads. The Destiny film follows.  
*Twist:* The Last Chronicler hands the History Book to the Immortal: from now on the witness writes it.

**E9-F12 · Film · Destiny** (5 min, SR 935). Five versions, one per Destiny (design doc 8.1). The run's civilization as it is now, the world the family lives in, and the Immortal, immortal again, beside it. The History Book closes on a new first page. In the dark beyond the galaxy, the lens Aren found finishes turning.

---

## 7. The rest of the era: story arcs

The 500+ hours are **story mode** (Riccardo, 2026-12-08). This doc proposes Era 9 = **60 hours, ~54 in story mode**.
The 46 major missions and 12 films are about **19 hours**. The rest is **story arcs**:
authored chains of story missions with named people, played between the major missions (~35 hours in story mode,
plus ~6 hours of optional arc missions). Same rules: ≤ 30 min each, chains of at most 3 in a row, variety rules
V1–V10. The Mission Director offers the next arc mission in the Interlude and the player picks which arc to follow.

### 7.1 The arcs

| Arc | Missions | What it is | Ties into the spine |
|---|---|---|---|
| **A. Loomside** | ~18 | The town's first decades: fields under two moons, the first school, the storm season, the first child born in Loomside, the first funeral, the Keepers learning to live beside a town. | E9-M05, M17, M38 |
| **B. The mortal body** | ~14 | Being mortal, small and large: the first cold, glasses, a tooth, learning to fall, a slower sword, Dr. Okonkwo-Lind's care, the night the Immortal realises they are afraid of dying. | E9-M01, M06, M20, M37 |
| **C. Aren under new stars** | ~14 | Aren's observatory on the ridge, the two-moon calendar, his first students, a comet, the New Light (C400) side story, a father and son watching the sky as they did in Era 4. | E9-M03, M25, M31 |
| **D. The family** | ~16 | Bond missions live again: family days, shared work, Moments, and (design doc §3.7, same settings and rules) the couple's intimacy; Saelith and Vaelor, the heir of her brother's name; the elves born on the planet (C398). | E9-M07, M21, M32, M43 |
| **E. The Pattern hunt** | ~12 | The journey home and its people: the Steward of Home (C378), the Red World's ice cemetery, Yara Adeyemi's salvage crew, Home's empty cities, the Vharr wreck's last secrets. No-FTL runs play these in the ship's archive. | E9-M09 → M14 |
| **F. The Ever** | ~14 | Calder Ashe and his people, why they are afraid, the radicals, Tamsin's double life, what the Ever becomes after Ashe (helpers, enemies or a new faith). | E9-M19, M23, M24, M33, M34, M38 |
| **G. The Engine's road** | ~14 | Route-specific research and building: the gene loom's tank, the mind mirror's maps, the time lock's failures, the alien frame's puzzles; side research on the other three roads. | E9-M22, M35, M39 |
| **H. Echoes of the eras** | ~12 | Descendants of people from every era bring their stories to the Chronicle; the Hollow Defector's last years; ARIA, who outlives everyone too and talks with the Immortal about it. | E9-M30, M41 |
| **I. The wider civilization** | ~9 | Second Hearth, the colonies and the alien peoples of Era 8 decades later; the run's Destiny leanings take shape. | E9-M46 |
| | **~123** | **≈ 41 hours** at ~20 minutes each: ~105 in story mode (~35 h) and ~18 optional (~6 h) | |

### 7.2 Era 9 in numbers

| | Count | Hours |
|---|---|---|
| Major missions (Section 6) | 46 | 18.4 |
| Films (Section 5) | 12 | 0.6 |
| Story-arc missions in story mode (Section 7.1) | ~105 | ~35 |
| **Era 9 story mode** | **~163 missions and films** | **~54** |
| Optional arc missions | ~18 | ~6 |
| **Era 9 in all** | **~181 missions and films** | **~60** |

### 7.3 If the era's hours change

The major missions and films stay as they are and only the arcs grow or shrink: about 3 arc missions per hour. With
more hours, arcs D (the family) and B (the mortal body) grow first; with fewer, arcs I and E shrink first.

---

## 8. Key characters

★ = story-critical (always appears). New characters need roster IDs in the next roster rework.

| Character | Who they are | In Era 9 |
|---|---|---|
| **The Immortal** | The player | Mortal for the first time; ages through the era; immortal again at the end. |
| **Saelith ★ (C394)** | Wife; the one exception to the Wall | Alive again; teaches the Immortal to be mortal; her AI decides how she feels about the search (E9-M07, M32). |
| **Aren ★ (C395)** | Son, twenty forever | The astronomer who proves how the Ember worked (E9-M25); carries his father down the mountain; writes the second letter; has at most 159 years left (until ~SR 1040). |
| **ARIA ★ (C351)** | The AI person | Not alive, not under the Wall; models the time left, builds the Engine. |
| **Vaelor ★ (C379)** | Heir of the name of Saelith's brother (Era 8 §8) | Fights beside the old Immortal. |
| **Keeper Thol, Keeper Ansa ★ (C389, C388)** | Guardians of the Loom (machines) | Explain what was spent, what the Wall means for the family, and that only the Loom can weave an Ember. |
| **The Loom ★ (C391)** | The machinery of the resurrection | Opens only for its own weave; with the Engine, weaves a new Ember. |
| **The Archivists (C363)** | Ancient machine library | Hold the image of the other bearer; decode the burned-out Ember with the Immortal. |
| **The Watcher ★ (C386)** | Hollow scout probe since Era 1 (a machine) | Its scans are the heart of the Pattern. |
| **The Hollow Defector (C358)** | A Hollow among humans | Holds the Hollow copies; the last memory on the shore. |
| **Selka (C361)** | Born on the crossing, now old | Flies the Immortal home. |
| **Governor Ilyan (C352)** | First extrasolar governor | Helps found Loomside. |
| **The Last Chronicler (C399)** | Keeper of the History Book | What lasts; hands the History Book to the Immortal. |
| **The Next Watcher (C400)** | The New Light | A lens beyond the galaxy turning toward the planet: the post-story hook. |
| **Tamsin Fen ★** (*new*) | The girl from the shore (E8-M53), grown up | Chronicler; recruited by the Ever, then the Immortal's ally; kidnapped and rescued. |
| **Dr. Mira Okonkwo-Lind ★** (*new*) | Longevity scientist, 412 at SR 898 | Shows the Wall; keeps the Immortal alive; runs the first live test. |
| **Calder Ashe ★** (*new*) | Speaker of the Ever | The antagonist who is not a villain; dies at 500. |
| **Yara Adeyemi** (*new*) | Salvager, descendant of Era 7's Yusuf Adeyemi | Leads the dive into the Vharr vault. |

---

## 9. New verbs (rule V9)

Each era brings at least 8 mechanics not seen before (`05-missions.md` §5, V9). Era 9:

1. **Live in an ageing body** — stamina, speed, recovery and combat change through the era; the Body panel shows the
   real remaining time (E9-M04, arc B).
2. **Be wounded for real** — injuries that last weeks, played through (E9-M01, M20, M21).
3. **Be the patient** — a mission played from a sickbed (E9-M37).
4. **Fight old** — a combat style built on timing and balance instead of strength (E9-M24, M36).
5. **Assemble a pattern** — a three-source data puzzle (E9-M15).
6. **Test a hypothesis on old data** — Aren's night-by-night proof (E9-M25).
7. **Fund and build the Engine** — one of four road mechanics (E9-M22, M35, arc G).
8. **Gather memories** — collect the species' memories of the Immortal into the Chronicle (E9-M30, M41).
9. **Choose a face** — keep today's face or return to the editor's (E9-M43).

---

## 10. What the player can and cannot change

- **Fixed:** the Immortal loses their immortality at the resurrection; they age through Era 9; the Pattern is not
  enough alone; the Wall holds for everyone else; Saelith and Aren live under the Wall; the Ever appears; the Engine
  is built; **the Immortal recovers their immortality**; the new Ember's thread is the species' memory.
- **Player-shaped:** the shape of Loomside, the longevity charter, what is done with the Ever (accept Ashe's offer or
  not, how the radicals are stopped), the Engine's road (from the simulation), who flies home, the face kept at the
  reweaving, the promise on the shore, the Destiny.
- **Never:** the player cannot fail to recover immortality, cannot give it to anyone else, cannot break the Wall, and
  cannot lose Saelith or Aren during Era 9, and cannot use Saelith's life as the thread.

---

## 11. Changes this era needs in other documents

These are listed here and **not** made in this PR, because other open PRs own those files.

1. **Era 8 (PR #20).** Already aligned on 2026-12-16 (head 3509b3f): the Price is always immortality, the origin is
   the Ember, the 500-year rule with Saelith as the one exception. Still open: Era 8 ends with **E8-F15 Destiny**.
   This doc proposes moving the Destiny film to the end of Era 9 (E9-F12) and opening the post-story sandbox after
   Era 9; Riccardo decides (open point 4). If he keeps it in Era 8, E9-F12 becomes a shorter epilogue film.
2. **`05-missions.md` §3 and §8, `archetypes.json` (PR #11).** An Era 9 row (60 h, ~54 story mode), Era 9 in the
   era-by-era table, and every archetype whose last era is 8 extended to 9. Pushed as a separate commit on PR #11's
   branch, so that the checker accepts Era 9.
3. **Roster.** IDs for Tamsin Fen, Dr. Mira Okonkwo-Lind, Calder Ashe and Yara Adeyemi. The roster has 50 characters
   per era for 8 eras: Era 9 reuses Era 8's C351–C400 here; the roster rework can give Era 9 its own block.

---

## 12. Open points for Riccardo

**Decided (Riccardo, 2026-12-16):** Aren spends his last day with his father (Section 4.6).

1. *(answered: Section 4.6)*
2. **Era length.** Proposed 60 hours, ~54 in story mode. With it, story mode becomes ~574 hours and the whole game
   ~635 hours.
3. **The face at the reweaving** (E9-M43). Proposed: the player chooses between the editor's face and the face of
   today. The alternative is always the editor's face.
4. **The Destiny film**: at the end of Era 8 (as now) or at the end of Era 9 (proposed, Section 11).
