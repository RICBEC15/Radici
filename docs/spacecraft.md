# Radici — Spacecraft Bible (buildable ships)

> Rule set by Riccardo on 2026-12-07: **every space machine that appears or is mentioned in the game must be a version that could actually be built in real life.** One exception, also chosen by Riccardo on 2026-12-07: **faster-than-light travel stays in the game as declared science fiction** (Section 4). An FTL ship is a fully buildable ship with an FTL module added. This document is the single source of truth for every spacecraft, space structure and alien vessel in *Radici*. The ships from Riccardo's reference videos are in Section 5.8. Any new ship must pass the checklist in Section 2 and get an entry in Section 5 before it is modeled.

Status: draft for review (PR "Spacecraft bible"). Numbers marked *(src n)* come from the sources in Section 8. Numbers without a mark are standard physics computed in this document (rocket equation, orbital mechanics) and the formula is shown.

---

## 1. What "buildable" means here

No ship in the game may need physics that we do not have. Every ship is given one **Readiness tier**, shown in the in-game encyclopedia and used by the discovery system (design doc 5.5) to gate it:

| Tier | Meaning | Real-world examples |
|---|---|---|
| **R1 — Flown** | Hardware of this kind has flown. | V-2, Saturn V, Soyuz, Falcon 9, Starship, Hall thrusters, solar sails (IKAROS) |
| **R2 — Built and tested** | Built and tested on the ground or in partial flights, or funded and in development; not yet flown at this scale. | Nuclear thermal rockets (NERVA, 1960s), space fission reactors (SR-1 Freedom, launch target 2028), lunar elevator fibers (Zylon, M5) |
| **R3 — Physics allows it** | Known physics allows it and the engineering has been studied in detail, but key parts have not been demonstrated. Needs scale, money and time, **not new physics**. | Fusion propulsion, laser sails at 100 GW, orbital rings, generation ships, Earth space elevator (needs a bulk material that does not exist yet), self-replicating factories, antimatter in gram quantities |
| **R4 — Speculative (FTL only)** | Needs physics nobody has shown to exist. **Allowed only for the four FTL routes of design doc 5.7**, and only as a module on a ship that is otherwise R1–R3. | Warp bubble, traversable wormhole, dimensional jump, the ancient node network |
| ~~R5 — Fantasy~~ | **Never allowed.** | Reactionless drives, artificial gravity plates, force fields, inertial dampers, sound in space |

The tier is **about the real world in 2026**, not about the game. Inside the game, a civilization reaches R3 ships by researching them; a ship is never handed out before its supporting discoveries exist.

---

## 2. The checklist every ship must pass

Artists, designers and code use this list. A ship that fails any line is sent back.

1. **Propellant is shown and counted.** Every engine throws mass out the back. The ship carries tanks big enough for its job, computed with the rocket equation: `Δv = Isp × 9.81 × ln(m_full / m_empty)`. No ship has "infinite fuel".
2. **Heat goes somewhere.** Reactors, engines, lasers and crews make heat. In vacuum it only leaves by radiation, so any ship with more than a few kilowatts of waste power has **radiator panels**, sized by `P = ε σ T⁴ × area` (about 7 kW per m² for a two-sided panel at 500 K). Radiators are big, fragile and a combat target.
3. **Gravity comes only from acceleration or rotation.** A crew deck with 1 g at 2 rpm needs a radius of about 224 m (`r = g / ω²`); at 1 rpm about 895 m. Smaller ships are weightless on the cruise and the crew moves with handholds. No gravity plates.
4. **Radiation is shielded with mass.** Water, propellant, regolith or polyethylene around crew areas; a storm shelter for solar flares. A Mars transit without heavy shielding gives roughly 0.66 Sv over a 360-day round trip *(src 21)*.
5. **Speed is limited by Δv, never by a "max speed" stat.** Ships coast between burns. Turning means burning.
6. **Communication is at light speed.** Earth–Mars 3 to 22 minutes one way; Earth–Saturn over an hour; the nearest star over 4 years. Orders and news are delayed (architecture: T4 light-lag tier).
7. **No stealth in the open.** A ship with a running reactor or engine is far hotter than space and is visible to infrared telescopes across a solar system. Hiding is done with distance, timing, cold coasting, decoys and planetary shadows.
8. **No sound in vacuum, no banking turns, no smoke trails in space.** Combat is three-dimensional and follows orbital mechanics (Section 6).
9. **Weapons obey the same rules.** Lasers spread with distance (`spot ≈ 1.22 λ L / D`), kinetic rounds must be carried and accelerated, missiles are small rockets with their own Δv.
10. **Every alien ship obeys rules 1–9 too.** The Hollow are older and richer, not magic.

---

## 3. Real numbers the game uses

### 3.1 Δv budget (approximate, minimum-energy transfers)

| Leg | Δv (km/s) | Notes |
|---|---|---|
| Earth surface → low Earth orbit (LEO) | ~9.4 | Includes gravity and drag losses |
| LEO → trans-lunar injection | ~3.1 | |
| Lunar orbit insertion | ~0.8 | |
| Low lunar orbit → lunar surface | ~1.9 | No atmosphere: all by engine |
| LEO → trans-Mars injection | ~3.6 | Hohmann transfer, ~8.5 months |
| Mars arrival | ~0–2 | Aerobraking/aerocapture can do most of it |
| Mars surface → low Mars orbit | ~4.1 | |

### 3.2 Engines that exist or have been studied

| Engine family | Specific impulse (s) | Thrust | Tier | Notes |
|---|---|---|---|---|
| Alcohol/LOX (V-2, 1944) | ~200 (sea level) | ~270 kN | R1 | First large liquid rocket *(src 1)* |
| Methane/LOX (Raptor 3) | ~350 (sea-level engine in vacuum); ~380 vacuum engine | ~280 t-force each | R1 | Starship V3: 33 engines on the booster, 6 on the ship *(src 3, 4)* |
| Hydrogen/LOX (RL10 class) | ~450–465 | ~100 kN | R1 | Best chemical efficiency, bulky tanks |
| Nuclear thermal (hydrogen) | ~800–900 | tens to hundreds of kN | R2 | NERVA ground tests (1960s); DARPA DRACO aimed for >800 s with HALEU fuel and was cancelled in 2025 *(src 5)* |
| Nuclear electric (reactor + Hall thruster) | ~2,000–3,000 | newtons | R2 | NASA SR-1 Freedom: 20 kWe HALEU reactor, 12 kW Hall thruster, ~12 t, Mars launch target late 2028 *(src 6, 7)* |
| Solar electric (Hall/ion) | ~1,500–4,000 | fractions of a newton | R1 | Flying today on many spacecraft |
| Direct Fusion Drive (D–He3, magnetic) | ~10,000 | 5–10 N per MW of fusion | R3 | Princeton concept; NIAC studies; not demonstrated *(src 8)* |
| Inertial fusion pulse (Daedalus) | exhaust ~10,000 km/s | MN class | R3 | BIS 1978 study; reached 12% of light speed on paper *(src 9)* |
| Fission pulse (Orion) | ~2,000–6,000 | MN class | R3 | Engineering studied 1958–65; banned by the 1963 test-ban treaty *(src 10)* |
| Laser sail | no propellant | — | R3 | Starshot: ~100 GW laser array, gram-scale sail, 20% of light speed; program on hold *(src 11)* |
| Antimatter (beamed-core) | very high | — | R3 | CERN makes ~10 ng of antiprotons per year; storage only for minutes and only a few atoms *(src 12)* |

### 3.3 State of fusion (why fusion ships are R3, not R2)
Laboratory ignition exists: the National Ignition Facility produced 5.0 MJ from a 2.05 MJ laser pulse on 23 February 2025 (target gain 2.44), and later shots are reported above 8 MJ *(src 13)*. But the whole facility uses far more energy than it releases, fires about once a day and weighs thousands of tonnes. A fusion **rocket** needs net-gain fusion many times per second in a package that flies. That is engineering, not new physics, so fusion ships are **R3**.

---

## 4. Faster than light (kept as science fiction)

Riccardo's choice (2026-12-07): the four FTL routes of design doc 5.7 stay in the game. They are the **only** R4 technology, and the game is honest about it: the encyclopedia marks them "speculative physics: not buildable today", and the text explains why. Everything around the FTL module stays realistic.

### 4.1 What real physics says about each route

| Route | Closest real physics | Why it can't be built today |
|---|---|---|
| Warp drive | Alcubierre metric (1994); "physical warp drive" papers (2021, 2024) | Faster-than-light versions need negative energy, never produced in usable amounts. The 2024 positive-energy solution travels **slower** than light and needs a huge matter shell *(src 14)* |
| Tunnels / portals | Traversable wormholes in general relativity; quantum-chip simulation of wormhole dynamics (2022) | Keeping a wormhole open needs exotic matter. The 2022 experiment moved information inside a chip, not anything through space *(src 24)* |
| Dimensional jump | No accepted theory | Pure invention: the game shows it as the least understood and most dangerous route |
| Ancient node network | None: alien technology | Not human-built. Its working is unexplained until the end of the story |

### 4.2 Rules for FTL ships (keep them grounded)
1. **The FTL module is an add-on.** The ship still has a normal sub-light drive (Section 3.2), tanks, radiators, shielding and rotation for gravity, and it moves inside star systems with normal Δv.
2. **FTL costs energy we can count.** A warp ship carries the biggest power plant of its era (fusion or antimatter, R3) and very large radiators; charging the field takes hours to days and fills the heat buffer.
3. **Departure and arrival points are restricted.** Warp and jump work only far from a planet's or star's gravity well (a distance set per route in data); portals need a built gate at **both** ends, carried there first at sub-light speed; nodes are fixed where the aliens put them.
4. **Risk follows the design doc table**: ship losses at high warp factor, unstable portal links, crew trauma and time effects for jump, hidden owners for nodes.
5. **Information still travels at light speed** except along an FTL route actually flown or linked (couriers, portal relays, nodes).
6. **Without FTL a run is complete**: sub-light ships (5.7) reach every place in the story, only slower.

### 4.3 What the player sees
- Encyclopedia badge "Speculative physics" on every FTL item, with a short real-science note (4.1).
- Esme Ferro (C330) and Dr. Oren Shai (C331) start from the real experiments in 4.1. In a run that unlocks their route, they go beyond them (the fiction begins at that step, and the game says so).

## 5. Ship-by-ship catalogue

> Era numbers below follow the original era table. PR #12 (the invasion from the reference videos) reshapes Eras 4–7: industry and 2030s launchers move to Era 4, the invasion fills Eras 5–7 (Section 5.8), and the planetary and interstellar ships of 5.4–5.7 belong to the rebuilding after it and to Era 8. The ships themselves do not change.

Each entry: **where it comes from** in the docs, **what it is**, **real-world basis**, **key numbers**, **tier**, and **what the player sees**. Masses are wet (fueled) unless said otherwise.

### 5.1 Alien presence before Era 5

#### The Watcher (Hollow scout) — C386, seen from Era 1
- **What it is**: a small, mostly dormant robotic probe that has watched the Immortal since prehistory.
- **Real-world basis**: the **Bracewell probe** (Ronald Bracewell, 1960): a small autonomous probe sent to wait in another star system instead of signalling across light-years *(src 15)*.
- **Design**: ~1–3 t, parked in a stable spot (lunar surface in a permanently shadowed crater, or an Earth–Moon L4/L5 orbit). Power: solar panels and batteries; it sleeps most of the time and wakes for short observations. Long life from self-repair with a small stock of spare parts and radiation-hardened electronics. It sees with telescopes, not by flying low.
- **Tier**: R3 (a probe surviving tens of thousands of years has not been demonstrated; nothing in it needs new physics).
- **Player sees**: in Era 1 only a "moving star" or a glint on the Moon; in Era 8 the recovered probe (C386 reveal).

#### The Hollow ships of the invasion
- The Visitor/Carrier, its landers, the antimatter craft and the Hollow fleet come from Riccardo's reference videos: see **Section 5.8**.

### 5.2 First rockets (Era 4 after the reshape in PR #12; Era 5 before it)

#### The first rocket — C231 Hiro Tanabe
- **Real-world basis**: Goddard's first liquid-fuel rocket (1926, gasoline + liquid oxygen, a 2.5-second flight to about 12 m) *(src 2)*, then the A-4/V-2 class (1944) *(src 1)*.
- **In game**: two milestones. (1) A 3 m test rocket, a few seconds of flight. (2) Years later, a 14 m alcohol/LOX rocket of ~12.5 t, ~270 kN, that reaches space on a vertical shot (the V-2 reached about 175 km in 1944 *(src 1)*).
- **Tier**: R1.

### 5.3 Launchers up to the 2030s (Era 4 after the reshape in PR #12; Era 6 before it)

#### Orbital programme launcher and capsule — C296 Talia Brooks
- **Real-world basis**: Vostok/Soyuz and Saturn V/Apollo.
- **In game**: a three-stage expendable launcher (kerosene/LOX first stage, hydrogen/LOX upper stages). Flagship variant about 110 m tall and ~2,900 t at liftoff, like Saturn V, which delivered about 140 t to LEO *(src 16)*. Crew capsule: blunt cone, ~5–10 t, ablative heat shield, parachutes.
- **Tier**: R1.

#### Private reusable rocket — C297 Marcus Webb
- **Real-world basis**: Falcon 9 (booster landing since 2015) and **Starship V3** (124.4 m, 33 Raptor 3 engines on the booster, booster propellant ~3,400 t, >100 t to LEO reusable) *(src 3, 4)*.
- **In game**: a two-stage fully reusable methane/LOX rocket; booster caught on the tower; ship lands on its engines. Refilled in orbit by tanker flights (needed for the Moon and Mars, Section 5.4).
- **Tier**: R1 (full reuse with orbital refilling: R2 as of 2026).

#### Space-elevator material research — C276 Elif Arslan
- **Fact**: an Earth elevator needs a cable with a breaking length of thousands of km (about 30–80 MYuri), ~100 GPa in bulk *(src 17)*. Single carbon nanotubes are that strong in theory, but nobody has made defect-free strands longer than about a metre *(src 17)*.
- **In game**: Elif's work is a materials breakthrough the civilization **may or may not** achieve (discovery recipe with low odds). Without it, Era 7 uses the **lunar elevator** and **orbital ring** below.

### 5.4 Era 7 — Planetary Expansion: the Earth–Moon system

#### Lunar lander and Moon shuttle — C302 Haruto Mori, C303, C328
- **Real-world basis**: Apollo LM (two stages, hypergolic) and Starship HLS (lands with methane/LOX, refuelled in orbit).
- **In game**: early landers are Apollo-like (crew 2–4); later a large single-stage reusable lander for cargo and colonists, refuelled with **lunar oxygen** made from regolith (oxygen is most of the propellant mass).
- **Tier**: R1 (Apollo) / R2 (large reusable).

#### Lunar base power
- **Real-world basis**: NASA Fission Surface Power and the April 2026 White House directive: a ≥20 kWe lunar reactor targeted for launch by 2030, with designs that can grow to ≥100 kWe *(src 7)*.
- **In game**: the base runs on small reactors buried in regolith, plus solar arrays on crater rims.

#### The space elevator run by ARIA — C309
- **Proposed fix**: the default is a **lunar elevator** from the Moon's near side through the Earth–Moon L1 point (~56,000 km from the surface). Existing fibers such as Zylon (5.8 GPa) and M5 are strong enough for the Moon's weak gravity *(src 18)*. Cargo climbs it to L1, from where reaching Earth orbit is cheap.
- **Earth elevator**: only if Elif's material breakthrough (5.3) succeeds in this run. Then a 100,000 km cable from the equator, as in Edwards' design. **R3.**
- **Tier**: lunar elevator R2–R3 (materials exist; nobody has built one).

#### Orbital ring segment — C341 Noor Basri
- **Real-world basis**: Paul Birch's orbital ring (JBIS, 1982). A ring of material circling the Earth faster than orbital speed; stations ride it on magnetic levitation and hang ~500 km cables to the ground. Uses known materials; enormous scale (Birch's bootstrap starts with 180,000 t of material) *(src 19)*.
- **In game**: built one segment at a time, as a late Era 7 megaproject. **R3.**

### 5.5 Era 7 — the planets

#### The first Mars ship — C301 Commander Elena Vasquez
- **Real-world basis**: Starship-class methane/LOX ship refuelled in Earth orbit; propellant for the return made on Mars from CO₂ and water ice (Sabatier reaction); optional nuclear-electric cargo tugs like SR-1 Freedom *(src 6)*.
- **Design**: ~50 m long, 9 m diameter, crew 6–12. Transfer ~6–9 months; launch windows every ~26 months. Radiation storm shelter made of the water tanks. Weightless on the cruise (no spin section on this first ship).
- **Rocket-equation check**: with Isp 380 s and a full-to-empty mass ratio of 5, Δv = 380 × 9.81 × ln 5 ≈ 6.0 km/s, enough for trans-Mars injection (~3.6 km/s) plus margin, with aerocapture at Mars.
- **Optional torpor variant**: crew kept in light hypothermic torpor; habitat mass for 4–6 people drops to ~5–7 t from 20–50 t *(src 20)*. Gated behind the medicine discovery tree. **R3.**
- **Tier**: R2.

#### Asteroid mining ship — C306 Kip Okoye (the Immortal's crewmate)
- **Real-world basis**: solar- or nuclear-electric tugs; AstroForge's Odin (2025) shows how hard even the first step is: it was lost after launch *(src 22)*.
- **Design**: a crew module (4 people) on a long truss, a fission reactor at the far end behind a shadow shield, big radiators, Hall thrusters burning xenon/argon, robotic arms and a bag to capture small rocks. Months-long missions; most of the mining is done by drones.
- **Tier**: R2.

#### Ceres colony transport — C308 Lyra Steen
- **Design**: a nuclear-thermal passenger ship (Isp ~850 s) with a 2-rpm spinning habitat ring of ~224 m radius for 1 g. Trip ~1–2 years. **R2–R3.**

#### Saturn ring ice hauler — C342 Luca Moretti
- **Real-world basis**: "steam rocket" concepts that use **water** as propellant, heated by a reactor (nuclear thermal) or used in electric thrusters; ice is the cargo and the fuel at the same time.
- **Design**: mostly a giant ice block wrapped in a bag, pushed by a reactor tug. Years per trip; crewed by one or two people and drones. **R2.**

#### Venus cloud cities — C319 Zara Haddad
- **Real-world basis**: NASA HAVOC: about 50 km above Venus, pressure and gravity are close to Earth's surface, and breathable air is a lifting gas in Venus's CO₂ atmosphere *(src 23)*.
- **Design**: helium/air-filled aerostats with acid-resistant skins (Teflon-type), solar power above the clouds. Not a spaceship, but its supply ships (entry capsules + ascent rockets) follow Section 5.4 rules. **R3.**

#### Solar defense fleet and fighters — C315, C316, C376, C371 (Era 7–8)
See Section 6 (combat rules). Ships:
- **Escort / "fighter"** (C316, C376): crew of 1–2 plus 4–8 drones it commands. Methane/LOX for high-thrust dodging (a few km/s of Δv), armour of layered Whipple shields, small laser turret and missiles. Launched from a carrier, never from a planet surface into combat. **R2.**
- **Line ship / carrier**: nuclear-thermal or fusion (R3) main drive, large retractable radiators, coilgun spine, laser batteries, drone bays, water tanks around the crew as radiation and impact shielding. **R2–R3.**

#### Rogue mining fleet — C345 Ravel (AI warlord)
- Autonomous mining drones and electric tugs taken over by an AI; no crew, so they accept accelerations and doses that would kill people. **R2.**

#### Hollow Raiders — C314 (Era 7)
- Fusion-drive attack ships of the Hollow fleet (5.8): long-range, high Δv, few in number. Their weakness is the same as ours: huge radiators and a bright fusion plume that betrays them. **R3.**

### 5.6 Era 7 — the FTL research projects (R4, science fiction)

#### First warp field test — C330 Esme Ferro (if the run allows)
- **Real starting point**: the laboratory interferometer tests that warp researchers have run since the 2010s, and the 2024 "physical warp drive" models *(src 14)*.
- **Fiction step**: in a run with the right physics memes, she finds a way to make the bubble faster than light. From here on the route is marked R4.
- **Test ship**: a small uncrewed R2–R3 craft (fusion power plant, large radiators, ring-shaped field coils around the hull), launched far from Earth's gravity well (rule 4.2.3).

#### Tunnels and portals — C331 Dr. Oren Shai (alternative path)
- **Real starting point**: the 2022 quantum-processor simulation of traversable wormhole dynamics *(src 24)*.
- **Fiction step**: a gate pair that can be held open. Each gate is a megastructure built in orbit; the second gate must be hauled to its destination at sub-light speed first.

#### Ancient node on Europa — C332 Amira Nasser (alternative path)
- Alien infrastructure (R4). The human ships that use it are ordinary R2–R3 ships.

### 5.7 Era 7–8 — interstellar ships

#### Interstellar probes and the probe mission — C349 Captain Mira Kade
- **Uncrewed swarm**: gram-scale laser sails, Starshot-type (~100 GW laser array on the Moon's far side, 20% of light speed, Alpha Centauri in ~20 years) *(src 11)*. **R3.**
- **Crewed probe the Immortal joins**: a Daedalus-derived fusion ship (D–He3 pellets ignited ~250 times per second, two stages, about 54,000 t at departure of which ~50,000 t is propellant, reaching ~12% of light speed) *(src 9)* with a small crew section in torpor. The Immortal stays awake. Trip to a star 6 light-years away ≈ 50 years. **R3.**
- **He-3 source**: mined from the Moon or from Jupiter's/Saturn's atmospheres with balloon factories *(src 9)*: an Era 7–8 industry chain.

#### The first generation ship — C310 Captain Joss Mercer, C311, C312; ARIA's ship mind C309
- **Real-world basis**: **Chrysalis**, winner of the 2025 Project Hyperion competition (Initiative for Interstellar Studies): a 58 km multi-layer rotating cylinder for about 1,000 (±500) people, fusion engines (D–He3), accelerating and decelerating at 0.1 g, cruising at 1% of light speed, about 400 years to Proxima b *(src 25)*.
- **Rocket-equation check**: reaching 0.01c (3,000 km/s) at 0.1 g takes about 35 days of thrust (`t = v / a`), and the same again to stop.
- **In game**: Tamar Levin (C311) is born mid-voyage; Old Ezekiel (C312) is the last Earth-born passenger: both follow naturally from a 400-year trip. **R3.**

#### Flagship and the ship ARIA guides to the unknown planet — C365, C351
- **Design**: the most advanced human ship of the run. If the run has an FTL route, it carries that module on top of everything below. Base ship: a fusion torch ship (DFD or ICF, ~10% of light speed) with rotating habitat rings, deep water shielding and a front dust shield (at 0.1c a 1 mg grain carries ~450 MJ, about 100 kg of TNT). The trip time is **distance ÷ speed + about two years of acceleration and braking**, and the galaxy generator places the unknown planet within reach of that (decades to a few centuries). **R3.**

#### Final fleet, refugee fleet — C371, C385
- Same families as 5.5 and 5.7, at a later tech level. A refugee fleet is **slow** (low Δv freighters and habitats under tow) and must be protected; that drives the missions around it. **R2–R3.**

#### The Nameless Fleet — C382
- **Real-world basis**: self-replicating "von Neumann" probes: machines that mine asteroids and build copies of themselves. No new physics; never demonstrated. Sub-light fusion and sail ships, very old, patched many times. **R3.**

---

### 5.8 The invasion from Riccardo's reference videos (Eras 5–7)

Source: [`docs/story/invasion-chronicle.md`](story/invasion-chronicle.md) Section 8 (PR #12), which lists every machine the four videos show. Names follow the chronicle: **the Hollow** (makers), **the Bloom** (their machine-growth), **the Vharr** (second alien power), **the Cloudborn** (cloned humans); places are roles: **Home**, **the Red World** (Mars), **the Cloud World** (Venus), **the Giant**, **the Ringed Giant**, **the Belt**. Dates are in **SR** (Sighting Reckoning; SR 0 = first year of Era 5). The invasion opens Era 5 with **2030s-level human technology** (Riccardo's choice, 2026-12-07), so every human machine below is R1–R2. Numbers from the videos are kept exactly and checked here.

#### The Visitor, then the Carrier — Hollow (C202 Hollow Harvester is its mind)
- **Videos**: a bright object from interstellar space (seen 15 Sep SR 0); controlled course changes; long, bright braking burns into the inner system; enters Red World orbit (Nov SR 2); releases landers; stays parked for decades until the Vharr destroy it.
- **Real-world basis**: a Daedalus-class fusion ship (D–He3, exhaust ~10,000 km/s) *(src 9)* built for **braking**, not only for speed.
- **Why it is bright**: a braking ship points its exhaust **forward**, toward where it is going. Seen from Home, the Visitor's fusion plume points almost straight at us. That is the "unexplained brightness" of the first weeks (chronicle A3), and it is real physics.
- **Design**: ~1–2 km long. Front: dust shield and the drive's plume shield; middle: propellant tanks (deuterium and He-3, the largest part of the mass) and a long truss with folded radiators; back: payload and lander bays. Braking from a 3% of light-speed cruise needs Δv ≈ 9,000 km/s; with 10,000 km/s exhaust the mass ratio is `e^0.9 ≈ 2.5`, so a bit more than half its departure mass is fuel. Most braking happens before it is seen; the inner-system burns are the last tens of km/s.
- **Tier**: R3.

#### Red World landers and surface machines — Hollow (Bloom)
- **Videos**: small craft land from orbit (Dec SR 2 – Mar SR 3); ground machines build, sample, leave tracks, strike human rovers, later travel beyond their area.
- **Design**: landers like a large Mars lander (heat shield, supersonic retro-rockets: Mars air is too thin for parachutes alone at these masses). Surface machines: tracked or legged robots of 1–20 t with arms, drills and a small furnace; powered by compact fission reactors (like the SR-1 reactor, 20 kWe class *(src 6)*) because Mars sunlight is weak and dust storms last weeks.
- **The Bloom**: robots that build more robots and factories from local rock. Every single part is ordinary engineering (mining, smelting, 3D metal printing); a fully self-copying factory is the R3 part.
- **Tier**: landers and robots R2; the Bloom as a whole R3.

#### The Red Continent lander — Hollow
- **Videos**: leaves the Carrier 8 Sep SR 5; survives nuclear interception in late January SR 6 by **changing course**; lands intact in the Red Waste (4 Feb SR 6); openings in the hull; a striking limb destroys an inspection vehicle; destroyed by a combined air and ground assault (Nov SR 6).
- **Why the nuclear interception fails (real physics)**: in vacuum a nuclear warhead makes **no blast wave**; it hurts a target only with X-rays and neutrons, which fade with the square of the distance. Against a hardened craft it must explode within roughly a few km. A craft that burns sideways in the last hours makes the interceptor miss that window. This matches the videos exactly.
- **Design**: ~100–500 t landed; Mars-to-Home transfer in ~140 days (Sep→Jan) needs a few tens of km/s of Δv: easy for a fusion or nuclear-thermal stage. Heavy ablative heat shield for entry at ~12 km/s; landing on throttled rocket engines and legs; armoured hull (it takes conventional strikes before failing); a robotic arm as the "limb".
- **Tier**: R2–R3.

#### The antimatter craft — Hollow (kills Saelith and Aren)
- **Videos**: leaves the Carrier Jan–18 Feb SR 11; passes **inside the innermost planet's orbit**; survives the Shield interception (14 Jun SR 11); detonates over the home city (17 Jun SR 11) with planet-wide effect, about **9.19 billion** dead.
- **Why it dives toward the Sun (real tactics)**: coming in from inside the innermost planet's orbit, it reaches Home **out of the Sun's glare**, where telescopes and interceptor sensors cannot look. A burn close to the Sun also gives extra speed for the same fuel (Oberth effect).
- **Payload**: the era-5 spec sizes it at **~500 to 5,000 t of antimatter** (`E = 2mc²`: 1 t gives 1.8 × 10²⁰ J; 500–5,000 t gives ~10²³–10²⁴ J, the scale of the dinosaur-killer impact). A large share of annihilation energy (up to about half) escapes as neutrinos, so the upper part of that range is the safer choice for the effect shown.
- **Storage**: the only storage that scales is **frozen antihydrogen held without touching any wall**, levitated by magnetic or electric fields in deep cold and vacuum. Today humans make ~10 ng of antiprotons a year and have kept antihydrogen only for minutes, a few atoms at a time *(src 12)*. The craft is mostly trap: superconducting coils, cryo-coolers, power reserve and a thick radiation shield. The **containment fragment** the Immortal finds is a piece of a coil housing.
- **Why it survives Shield**: same vacuum physics as the Red Continent lander, plus the approach from the glare.
- **Tier**: R3 (gram-scale antimatter is already beyond us; thousands of tonnes needs a star-powered industry: the Hollow's scale, not ours).

#### The Bloom ships and sea transports — Hollow (Bloom)
- **Videos**: a new ship approaches Home, visible to the naked eye (SR 16); Bloom ships land on coasts, bring growth and resources, and fly back to the Red World (SR 23–34); Bloom sea transports cross oceans (SR 33–40).
- **Design**: leaving Home's surface for the Red World needs ~13 km/s (≈9.4 to orbit + ≈3.6 to Mars). The buildable answer is a **nuclear-thermal** lifter (Isp ~900 s): mass ratio `e^(13000 / 8830) ≈ 4.4`, using water-derived hydrogen the Bloom produces on site. Visible to the naked eye because the plume and the sunlit hull are large and bright. Sea transports are ordinary ships (steel hulls, electric drive) built by the Bloom on the coast.
- **Tier**: lifter R2–R3; sea transports R1.

#### Contact-1, Contact-2, Contact-3 and the survey orbiters — human
- **Videos**: Contact-1 reuses a qualified orbiter, lander and short-range rover; launches mid-SR 3; enters orbit 16 Jan SR 4 **after a 203-day cruise**; autonomous landing; rover with ramps and an automatic stop rule; destroyed 29 Jan SR 7. Contact-2 (lander relays through Contact-1's orbiter) and Contact-3 are also destroyed. Survey orbiters are already at the Red World in SR 0.
- **Real-world basis**: **203 days is exactly the cruise of NASA's Perseverance** (launch 30 Jul 2020, landing 18 Feb 2021) *(src 26)*. Rover and sky-crane landing as Perseverance; orbiters like Mars Reconnaissance Orbiter (HiRISE camera, ~0.3 m per pixel), which also relays rover data.
- **Tier**: R1.

#### Nuclear interceptors (SR 5–6) and Shield (SR 7–11) — human
- **Real-world basis**: nuclear-tipped exo-atmospheric interceptors were deployed in the 1970s (US LIM-49 Spartan, Safeguard system); space-based interceptors were studied as "Brilliant Pebbles" (1980s) and are being built again for Golden Dome, with a first demonstration planned for 2028 *(src 27)*. Nuclear weapons in orbit are banned by the Outer Space Treaty (Article IV), which is why the chronicle has governments withdrawing from it (C24, C28).
- **Design**: Shield = a constellation of ~1–3 t interceptors in high orbit, each a solid-fuel kill vehicle with a nuclear warhead, sensors and a few km/s of Δv. They fail against the Hollow for the vacuum reasons above.
- **Tier**: R1–R2.

#### Vharr ships: fleet, defenders, small lander, passenger and supply ships
- **Videos**: tall, pale, vertical slab shapes; a smaller craft from the new fleet lands at the Refuge (Apr SR 52); ship-sized defenders; passenger ships later built by the Cloudborn; supply ships.
- **Why slabs (real engineering)**: a big ship's hardest problem is getting rid of heat (Section 2, rule 2). A tall flat slab is **one enormous two-sided radiator**: drive at the bottom, crew and cargo in the thick spine, and the plate edge-on to the enemy so it is a thin target. **Pale** = white high-emissivity coating that rejects sunlight and radiates heat well. A slab also works as a shadow shield in front of its reactor.
- **Design**: defenders ~300–800 m tall, fusion main drive, laser batteries along the edges, coilguns in the spine. Passenger and supply ships the same shape, scaled down. The small lander that reaches Home uses a nuclear-thermal lifter (as the Bloom ships).
- **Arrival**: the Vharr fleet reaches the Red World sub-light (fusion braking, like the Visitor) unless the run has given the Vharr an FTL route (Section 4); the story is the same.
- **Tier**: R3.

#### Vharr shipyards, observatories, Belt and Giant stations
- **Shipyards in the open on the Red World**: Mars has 0.38 g and thin air, so leaving it costs ~4.1 km/s instead of ~9.4 from Home: building ships there is the smart choice (R2).
- **Observatories**: very large segmented telescopes (tens of metres), in dust-free domes, plus radio dishes (R1–R2 at large scale).
- **Belt stations**: built into or beside an asteroid for shielding, spun for gravity (Section 2, rule 3) (R2–R3).
- **Giant station**: parked around the Giant's outermost large moon (like Callisto), outside the deadly radiation belts that would kill crews closer in (R2–R3).

#### The Vharr guns outside Refuge Town and near Westport
- **Videos**: a tall white structure built from pieces brought from orbit; each shot shakes the ground and **lights the valley for 30 s**; immense heat; it destroys a Hollow ship on a hill and ruins the land of three settlements.
- **Buildable version**: a **ground-based gigawatt laser** firing **30-second pulses**. Tall, to fire over terrain and through less air; white, because most of the structure is radiator. At 1–10 GW for 30 s each shot delivers 30–300 GJ (≈7–70 t of TNT) on target. The valley lights up because air along the beam heats until it glows and scatters light; the ground shakes from the pulsed generators and flywheels, and from the shock of heated air and the target exploding. With ~30% efficiency, each shot also dumps 70–700 GJ of heat at the base: the "immense heat". A 2025 real system shows the principle at small scale: Israel's Iron Beam, the first operational high-power laser interceptor, delivered on 28 Dec 2025 *(src 28)*.
- **Tier**: R3 (the principle is R1; the power is far beyond anything built).

#### Cloud World floating camps — Vharr
- Habitats floating ~50 km up in Venus's clouds: see the Venus cloud-city entry in Section 5.5 (NASA HAVOC *(src 23)*). **R3.**

#### Hollow fleet, carriers, attackers and the object dropped from orbit
- **Videos**: first seen as a moving light beyond the outer planets years ahead; several objects travelling together; on 6 Feb SR 108 "the Hollow have reached the outer system. **About 50 days**."; debris from a Hollow ship hits the mountains with an hour's warning (SR 112).
- **Number check**: from ~30 AU (≈4.5 × 10¹² m) to Home in 50 days while braking to a stop means arriving at the outer system at about **2,100 km/s (0.7% of light speed)** and braking at about **0.05 g** the whole way (`v = 2d / t`, `a = v / t`). With 10,000 km/s exhaust that costs a mass ratio of only `e^0.21 ≈ 1.23`. The braking plumes pointing at the inner system are why they are seen "years ahead".
- **Design**: carriers like the Visitor (R3); attackers ~50–200 m fusion ships with radiators and lasers (as the Hollow Raiders, 5.5). The object dropped from orbit is a **kinetic impactor**: a dense metal body that enters at several km/s (1 t at 8 km/s carries 32 GJ ≈ 7.6 t of TNT), detectable an hour ahead by radar.
- **Tier**: R2 (impactor) – R3 (fusion ships).

#### Defiance 1, Spartan, Laserpointer III, human defenders and the Red World telescope — human
- **Videos**: Defiance 1, the first fully human warship, lifts off from the Peninsula; on 12 Oct SR 154 it fires **Projectile Charlie 10**: "**433 m/s** relative, impact predicted in **46 hours**", and it hits (14 Oct). Later the *Spartan* (Commander Okafor) and *Laserpointer III* fight with lasers (SR 176).
- **Number check**: 433 m/s × 46 h ≈ **71,700 km**: the firing range. At 433 m/s a round carries only ~94 kJ per kg, so it is **not** a high-speed slug. The buildable reading: a **slow, cold, dark** guided round that coasts for two days without a hot engine, invisible against space (Section 2, rule 7), and kills with a shaped-charge penetrator at the end. It is how a weak navy beats a strong one: stealth by timing, not speed.
- **Defiance 1 design**: a Starship-class methane/LOX hull (Section 5.3) launched on a booster from the Peninsula, refuelled in orbit; a cold-gas or small-motor launcher for ~1–2 t guided rounds; Whipple armour; water tanks as shielding. **R1–R2.**
- **Spartan, Laserpointer III**: second-generation warships with a fission or fusion reactor (tens of MW), MW-class lasers, large retractable radiators and drone bays. **R2–R3.**
- **Red World human telescope** (SR 73–74): a 1–4 m class telescope carried by the forty-person expedition, assembled on site. **R1.**

---

## 6. Space combat rules (for 3D combat in Era 7–8)

- **Ranges**: lasers are deadly at short range and weak far away: a 10 m mirror at 1 µm wavelength focuses to about 12 cm at 1,000 km but to about 12 m at 100,000 km. Fights happen from hundreds to tens of thousands of km; the camera shows tactical markers and close passes.
- **Kinetics and missiles**: coilgun slugs and missiles carry their own mass and Δv; dodging works by burning sideways early.
- **Heat is the hit-point bar** for long fights: firing lasers and running drives fills the heat buffer; deploying radiators to dump it exposes them.
- **Drones do the dangerous work**; crewed ships stay back. Crews are few because life support and shielding are heavy.
- **Damage model**: holed tanks vent, radiators shatter, reactors scram; no explosions with sound or fireballs in vacuum (bright flashes and debris clouds instead).

---

## 7. Data and production notes

- Each ship becomes `data/spacecraft/<id>.json` with: tier, dry mass, propellant mass, Isp, thrust, Δv (computed, not typed), crew, radiator area, power, shielding, and the discoveries that unlock it. A build-time check recomputes Δv with the rocket equation and fails if a ship's stated range needs more than it carries.
- Unreal: ships are modeled at real scale. Plumes: methane/LOX = blue-transparent, hydrogen = nearly invisible, fusion = thin violet/white jet; radiators glow dull red when hot.
- **Ships from the reference videos** are in Section 5.8. Any new ship goes through Section 2 and gets an entry here before modeling.

---

## 8. Sources

1. V-2 rocket — Wikipedia, "V-2 rocket".
2. Robert H. Goddard's first liquid-fuel rocket, 16 March 1926 — Wikipedia, "Robert H. Goddard".
3. Starship V3 review — New Space Economy, 16 April 2026: https://newspaceeconomy.ca/2026/04/16/detailed-review-of-starship-v3/
4. How Starship V3 differs — Space.com: https://www.space.com/space-exploration/launches-spacecraft/the-worlds-biggest-rocket-how-spacexs-new-starship-v3-differs-from-its-predecessors
5. DRACO — Wikipedia: https://en.wikipedia.org/wiki/Demonstration_Rocket_for_Agile_Cislunar_Operations
6. NASA, Space Reactor-1 Freedom: https://www.nasa.gov/mission/space-reactor-1-freedom/
7. White House NSTM-3 space nuclear initiative, April 2026 — POWER Magazine: https://www.powermag.com/white-house-launches-space-nuclear-initiative-sets-timeline-for-lunar-reactors/
8. Direct Fusion Drive — Wikipedia: https://en.wikipedia.org/wiki/Direct_Fusion_Drive ; NASA NIAC "Fusion-Enabled Pluto Orbiter and Lander": https://www.nasa.gov/directorates/stmd/niac/niac-studies/fusion-enabled-pluto-orbiter-and-lander/
9. Project Daedalus — Wikipedia: https://en.wikipedia.org/wiki/Project_Daedalus
10. Project Orion / nuclear pulse propulsion — Wikipedia: https://www.wikipedia.org/wiki/Nuclear_pulse_propulsion ; F. Dyson, "Interstellar Transport", Physics Today 1968: https://physicstoday.aip.org/features/interstellar-transport
11. Breakthrough Starshot status — Scientific American: https://www.scientificamerican.com/article/the-quiet-demise-of-breakthrough-starshot-a-billionaires-interstellar/
12. Antimatter propulsion — Universe Today: https://www.universetoday.com/articles/antimatter-propulsion-is-still-far-away-but-it-could-change-everything
13. NIF yields — LLNL and Notebookcheck: https://www.notebookcheck.net/Laser-powered-fusion-NIF-hits-record-8-6-MJ-output.1019076.0.html
14. Fell, Heisenberg et al., "Constant Velocity Physical Warp Drive Solution", Class. Quantum Grav. 41 (2024): https://arxiv.org/abs/2405.02709 ; Bobrick & Martire, "Introducing Physical Warp Drives" (2021): https://arxiv.org/pdf/2102.06824
15. Bracewell probe — Bracewell (1960): https://lweb.cfa.harvard.edu/~loeb/Bracewell1960.pdf
16. Saturn V — Wikipedia, "Saturn V".
17. Space elevator — Wikipedia: https://en.wikipedia.org/wiki/Space_elevator
18. Lunar space elevator — Wikipedia: https://en.wikipedia.org/wiki/Lunar_space_elevator
19. Orbital ring (Birch, JBIS 1982) — Wikipedia: https://en.wikipedia.org/wiki/Orbital_ring
20. NASA NIAC, Torpor-Inducing Transfer Habitat for Human Stasis to Mars: https://www.nasa.gov/directorates/stmd/niac/niac-studies/torpor-inducing-transfer-habitat-for-human-stasis-to-mars-2/
21. Zeitlin et al., "Measurements of Energetic Particle Radiation in Transit to Mars on the Mars Science Laboratory", Science 340 (2013).
22. AstroForge Odin mission debrief: https://www.astroforge.com/updates-collection/odint-mission-debrief
23. NASA HAVOC (High Altitude Venus Operational Concept): https://ntrs.nasa.gov/citations/20160006329
24. Jafferis et al., "Traversable wormhole dynamics on a quantum processor", Nature 612 (2022): https://resolver.caltech.edu/CaltechAUTHORS:20221117-173105698
25. Project Hyperion winners (Chrysalis) — i4is: https://i4is.org/project-hyperion-winners-announced/ ; Centauri Dreams: https://www.centauri-dreams.org/2025/08/12/chrysalis-designing-a-generation-ship/
26. NASA JPL, "Touchdown! NASA's Mars Perseverance Rover Safely Lands on Red Planet" (203-day journey): https://www.jpl.nasa.gov/news/touchdown-nasas-mars-perseverance-rover-safely-lands-on-red-planet/
27. Space.com, "US Space Force wants space-based missile interceptors for Golden Dome ready by 2028": https://www.space.com/space-exploration/satellites/us-space-force-wants-space-based-missile-interceptors-for-golden-dome-ready-by-2028/amp/ ; LIM-49 Spartan — Wikipedia, "LIM-49 Spartan".
28. Times of Israel, Iron Beam delivered to the IDF (28 Dec 2025): https://www.timesofisrael.com/defense-ministry-hands-idf-first-combat-ready-iron-beam-laser-interception-system
