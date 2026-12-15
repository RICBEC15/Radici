# Radici

An evolutionary civilization game. You are an immortal human who walks beside a species for its whole history, from a hominid band to a galactic civilization, shaping it through influence, not command. Alongside the simulation runs a love story: an elf you design yourself, a son, a loss at the start of the industrial age, and a search across the stars to bring them back.

**Read the documents:** [Design document](docs/01-design-document.md) · [Technical architecture](docs/02-technical-architecture.md) · [Roadmap](docs/03-roadmap.md) · [400 characters](docs/04-characters.md) · [Era 1: the Band](docs/eras/era-1-band.md) · [Era 2: Tribes & Villages](docs/eras/era-2-tribes-and-villages.md)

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
| [Era 1: the Band](docs/eras/era-1-band.md) | Fire, tools, language, taboos; the first ~10 hours, with the Meeting at ~hour 3 |
| [Era 2: Tribes & Villages](docs/eras/era-2-tribes-and-villages.md) | Farming, property, rites, raids; the courtship, the engagement, then free play; "Start at…" |
| [Tools list](docs/tools-list.md) | Every program needed to make the game, with versions, cost, and what to install now vs later |
| `docs/eras/` | Detailed per-era specs |

## Status

Pre-production. The simulation core ([`sim/`](sim/README.md)) runs eras 1 and 2 headless, with the personal story up to the engagement and "Start at…" chapters. First feature to build in Unreal: the Immortal and elf character editors.
