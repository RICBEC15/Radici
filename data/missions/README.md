# Mission data

- `archetypes.json`, `era<N>-*.json`: the catalog and the mission lists ([docs/05-missions.md](../../docs/05-missions.md) §9).
- `era1/`: playable scripts, one per mission or film. The simulation core reads them (`sim/src/mission_data.cpp`) and
  refuses a file with a mistake; `tools/missions/check_missions.py` checks them against the list.

Numbers are whole. Places are `[x, y]` in metres from the start, `hold` and `seconds` are real seconds, hours are
mission hours (24 is the next midnight; at ×1 an hour lasts 50 real seconds).

## A mission

| Field | Meaning |
|---|---|
| `trigger` | `after`: missions that must be finished; `film`: shown first; `start_hour`: the world runs on to this hour |
| `half_size`, `spawn` | The playable square is twice `half_size` |
| `warmth` | Optional cold: `start` percent, `drain` per minute, less `per_layer` for each use of the `layer` entity |
| `entities` | Things: `at` with `count` and `spread` (scattered by the world seed), or `points`; `radius`; `uses` each (0 = no limit); `cover` hides who doesn't run; `warm`; `ordered` for trails; `phases` where they exist |
| `agents` | People and animals: `path`, `speed_cm_s`, `sight`, `behaviour` (still, patrol, visit, flee, hide, follow), `behaviour_in` a phase, `on_seen` (ignore, attack, withdraw, flee), `character` from the roster |
| `phases` | Each opens with a checkpoint: `minutes` (add up to the budget), optional `set_hour`, lines to `say`, `objectives` |
| `endings` | The first whose `when` holds (`before_hour`, `max_setbacks`, `max_seen`, `done`, `choice`); the last has none. `rewards`: `influence` and `resistance` in percent, `trust`, `skills` |
| `text` | Every line, by key: `t_` titles, `s_` spoken or thought, `o_` objectives, `c_` choices, `e_` endings |

Objective types: **reach** a target; **use** it (`hold`, `count`, `gives`, `takes`); **watch** it from cover (`seconds`,
`within`); **endure** (`seconds` or `until_hour`); **lead** an `agent` to a target; **choose** between `options`
(`ok: false` = it doesn't work, try another). `after` waits for an earlier objective, `optional` is never required.

The band has no language yet: what its people do is written as gestures and sounds, in brackets.

## A film

`shots` in order, each with `seconds`, `look` (black, dawn, sunrise), `camera` and `aim` from and to in centimetres,
`caption`, `sound` (what will be heard), optional `fade_in`, `fade_out` and `body` (the Immortal: lying, rising,
standing). `summary` is the line shown when the player skips it.
