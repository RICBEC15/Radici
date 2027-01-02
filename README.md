# Radici

An evolutionary civilization game. You are an immortal human who walks beside a species for its whole history, from a hominid band to a galactic civilization, shaping it through influence, not command. Alongside the simulation runs a love story: an elf you design yourself, a son, a loss at the start of the industrial age, and a search across the stars to bring them back.

**Read the documents:** [Design document](docs/01-design-document.md) · [Technical architecture](docs/02-technical-architecture.md) · [Roadmap](docs/03-roadmap.md) · [400 characters](docs/04-characters.md) · [Missions](docs/05-missions.md)

- **Engine**: Unreal Engine 5 (C++), with an engine-independent simulation core
- **Platforms**: Steam (Windows, macOS). Consoles maybe later.
- **Business**: free Early Access on Steam, then free full release. Nothing paid, ever.
- **Rating**: adults only (18+). Violence, mature themes, and explicit sex between the two adult main characters, with Fade to black and Off options
- **Language**: English

## Documents

| Document | Contents |
|---|---|
| [Design document](docs/01-design-document.md) | Pillars, loops, every system, the companion story, eras, screens, duration and retention, business model, scope risks |
| [Technical architecture](docs/02-technical-architecture.md) | Engine choice and what to install, simulation LOD tiers, culture and discovery engines, galaxy scale, LLM use, saves |
| [Roadmap](docs/03-roadmap.md) | Phases from the character editors to 1.0 |
| [Characters](docs/04-characters.md) | The 400 authored characters, 50 per era |
| [Missions](docs/05-missions.md) | How the 500+ hours are cut: missions of at most 30 minutes, almost never repetitive, plus films |
| [Tools list](docs/tools-list.md) | Every program needed to make the game, with versions, cost, and what to install now vs later |
| `docs/eras/` | Detailed per-era specs |

## Code

| Folder | Contents |
|---|---|
| [`Radici/`](Radici/README.md) | The Unreal Engine 5 project. It opens on the character editor for the Immortal and Saelith |
| [`character/`](character/README.md) | Engine-independent character core: sliders, presets, adult-only limits, the body and the hair they make, with tests |
| [`sim/`](sim/README.md) | Engine-independent simulation core, era 1 so far, with tests |
| `data/` | Content tables, such as the character editor's sliders (`data/character/params.json`) |

## Status

Pre-production. Playable in Unreal: the character editor for the Immortal and Saelith, with skin, hair and clothes made by the code from the sliders, and the first missions of Era 1. The sculpted base bodies come later (see the [roadmap](docs/03-roadmap.md)).
