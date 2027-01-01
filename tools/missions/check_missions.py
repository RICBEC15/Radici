#!/usr/bin/env python3
"""Checks Radici mission data against the rules in docs/05-missions.md.

Usage: python3 tools/missions/check_missions.py [data/missions]

Checks every era*.json sequence file in the folder against archetypes.json:
  L1  a mission's design estimate (travel + play + talk + scene) is at most 25 minutes
      (5 minutes of margin under the 30-minute hard cap for slower players)
  L2  a film is at most 6 minutes, or at most 12 if it is a signature film
  V1  the same archetype never appears twice within 8 consecutive missions
  V2  the same family never appears twice in a row, except inside one named chain
      (a story split into parts), which may run at most 3 missions in a row
  V3  two missions less than 10 hours apart share at most 2 of the 6 variety axes
      (archetype, verb, place, stakes, lead, twist); empty lead/twist never count
  V4  every 5 consecutive missions use at least 3 different primary modes
  V5  at least 1 mission in 3 has a twist
  V6  the archetype exists and is allowed in the file's era (an archetype's eras are one span
      [lo, hi] or a list of spans, e.g. Bond archetypes in eras 1-4 and again in 9)
  V7  ids are unique and required fields are present

Checks every playable script in era<N>/ (e1-m01-....json, e1-f01-....json) against its entry in the sequence:
  S1  id, title and budget (the minutes of its phases added up) match; a film's shots last its minutes
  S2  every phase is a checkpoint and lasts at most 5 minutes
  S3  everything a script names exists: targets, agents, phases and texts; no text is left over;
      every phase has an objective that is not optional; the last ending has no conditions
  S4  nobody appears too early: no script names Saelith, or any elf, before the film The Meeting,
      and a mission's lead is in it
  S5  the trigger is the mission just before it, and the film between the two if there is one
  S6  file names start with the id, and scripts cover the sequence from its start without gaps
Exits with status 1 if any rule fails.
"""
import json
import pathlib
import re
import sys

CAP_ESTIMATE = 25
FILM_MAX, FILM_SIGNATURE_MAX = 6, 12
ARCHETYPE_GAP = 8
WINDOW_MIN = 600
MAX_SHARED_AXES = 2
MODE_WINDOW, MODE_MIN = 5, 3
CHAIN_MAX = 3
MAX_ERA = 9
TWIST_RATIO = 1 / 3
AXES = ("archetype", "verb", "place", "stakes", "lead", "twist")
REQUIRED = ("id", "title", "archetype", "mode", "verb", "place", "stakes", "budget", "summary")
BUDGET_KEYS = ("travel", "play", "talk", "scene")
PHASE_MAX = 5
MEETING_FILM = "The Meeting"
ELF_NAMES = re.compile(r"saelith|\bC001\b|\bel(f|ves|ven)\b", re.IGNORECASE)


def era_spans(eras):
    """An archetype's eras: one span [lo, hi] or a list of spans [[lo, hi], ...]."""
    return [eras] if eras and isinstance(eras[0], int) else eras


def era_allowed(eras, era):
    return any(lo <= era <= hi for lo, hi in era_spans(eras))


def format_eras(eras):
    return ", ".join(f"{lo}-{hi}" if lo != hi else f"{lo}" for lo, hi in era_spans(eras))


def check_file(path, archetypes, errors):
    data = json.loads(path.read_text(encoding="utf-8"))
    era = data["era"]
    seq = data["sequence"]
    name = path.name
    seen_ids = set()
    missions = []  # (start_minute, mission)
    clock = 0
    film_minutes = 0

    for item in seq:
        iid = item.get("id", "?")
        if iid in seen_ids:
            errors.append(f"{name}: V7 duplicate id {iid}")
        seen_ids.add(iid)
        if item.get("kind") == "film":
            m = item.get("minutes", 0)
            limit = FILM_SIGNATURE_MAX if item.get("signature") else FILM_MAX
            if m > limit:
                errors.append(f"{name}: L2 film {iid} lasts {m} min (max {limit})")
            film_minutes += m
            clock += m
            continue
        missing = [k for k in REQUIRED if k not in item]
        if missing:
            errors.append(f"{name}: V7 {iid} misses {', '.join(missing)}")
            continue
        b = item["budget"]
        if any(k not in b for k in BUDGET_KEYS):
            errors.append(f"{name}: V7 {iid} budget needs {', '.join(BUDGET_KEYS)}")
            continue
        est = sum(b[k] for k in BUDGET_KEYS)
        item["_estimate"] = est
        if est > CAP_ESTIMATE:
            errors.append(f"{name}: L1 {iid} estimate {est} min (max {CAP_ESTIMATE})")
        arch = archetypes.get(item["archetype"])
        if arch is None:
            errors.append(f"{name}: V6 {iid} unknown archetype {item['archetype']}")
            continue
        if not era_allowed(arch["eras"], era):
            errors.append(f"{name}: V6 {iid} archetype {item['archetype']} is for eras {format_eras(arch['eras'])}")
        if item["mode"] not in arch["modes"]:
            errors.append(f"{name}: V6 {iid} mode {item['mode']} is not one of {arch['modes']}")
        item["_family"] = arch["family"]
        missions.append((clock, item))
        clock += est

    for i, (_, m) in enumerate(missions):
        for j in range(max(0, i - (ARCHETYPE_GAP - 1)), i):
            if missions[j][1]["archetype"] == m["archetype"]:
                errors.append(f"{name}: V1 {m['id']} repeats archetype {m['archetype']} of {missions[j][1]['id']}")
        if i:
            prev = missions[i - 1][1]
            same_chain = m.get("chain") and prev.get("chain") == m.get("chain")
            if prev["_family"] == m["_family"] and not same_chain:
                errors.append(f"{name}: V2 {m['id']} has the same family {m['_family']} as {prev['id']}")
        if i >= CHAIN_MAX and m.get("chain") and all(
                missions[k][1].get("chain") == m["chain"] for k in range(i - CHAIN_MAX, i)):
            errors.append(f"{name}: V2 chain {m['chain']} runs more than {CHAIN_MAX} missions in a row at {m['id']}")
        for j in range(i):
            t0, other = missions[j]
            if missions[i][0] - t0 >= WINDOW_MIN:
                continue
            shared = [a for a in AXES if m.get(a) is not None and m.get(a) == other.get(a)]
            if len(shared) > MAX_SHARED_AXES:
                errors.append(f"{name}: V3 {m['id']} shares {shared} with {other['id']}")
    for i in range(0, max(0, len(missions) - MODE_WINDOW + 1)):
        modes = {m["mode"] for _, m in missions[i:i + MODE_WINDOW]}
        if len(modes) < MODE_MIN:
            ids = [m["id"] for _, m in missions[i:i + MODE_WINDOW]]
            errors.append(f"{name}: V4 {ids[0]}..{ids[-1]} use only modes {sorted(modes)}")
    twists = sum(1 for _, m in missions if m.get("twist"))
    if missions and twists / len(missions) < TWIST_RATIO:
        errors.append(f"{name}: V5 only {twists} of {len(missions)} missions have a twist")

    if missions:
        ests = [m["_estimate"] for _, m in missions]
        print(f"{name}: era {era}, {len(missions)} missions, {len(seq) - len(missions)} films; "
              f"mission time {sum(ests)} min, films {film_minutes} min, total {clock / 60:.1f} h; "
              f"average {sum(ests) / len(ests):.1f} min, longest {max(ests)} min; "
              f"{twists} twists, {len({m['archetype'] for _, m in missions})} archetypes, "
              f"{len({m['_family'] for _, m in missions})} families")


def check_script(path, entry, before, met_saelith, errors):
    """One playable script against its entry in the sequence. `before` = the entries that come before it."""
    raw = path.read_text(encoding="utf-8")
    script = json.loads(raw)
    sid = entry["id"]

    def bad(rule, why):
        errors.append(f"{path.name}: {rule} {sid} {why}")

    if script.get("title") != entry["title"]:
        bad("S1", f"title is {script.get('title')!r}, the sequence says {entry['title']!r}")
    if not met_saelith and ELF_NAMES.search(raw):
        bad("S4", f"names {ELF_NAMES.search(raw).group(0)!r} before {MEETING_FILM}")
    if entry["kind"] == "film":
        seconds = sum(shot["seconds"] for shot in script["shots"])
        if seconds != entry["minutes"] * 60:
            bad("S1", f"shots last {seconds} s, the sequence says {entry['minutes']} min")
        if not script.get("summary"):
            bad("S3", "a skipped film needs a one-line summary")
        return

    phases = script["phases"]
    for k in BUDGET_KEYS:
        total = sum(p["minutes"][k] for p in phases)
        if total != entry["budget"][k]:
            bad("S1", f"phases add up to {total} min of {k}, the sequence says {entry['budget'][k]}")
    for p in phases:
        if sum(p["minutes"].values()) > PHASE_MAX:
            bad("S2", f"phase {p['id']} lasts more than {PHASE_MAX} minutes without a checkpoint")

    things = {e["id"] for e in script["entities"]} | {a["id"] for a in script["agents"]}
    phase_ids = {p["id"] for p in phases}
    used = set()
    for p in phases:
        used |= {p["title"], *p.get("say", [])}
        if all(o.get("optional") for o in p["objectives"]):
            bad("S3", f"phase {p['id']} has nothing that must be done")
        for o in p["objectives"]:
            used |= {o["text"], o.get("say")}
            for option in o.get("options", []):
                used |= {option["text"], option.get("say")}
            for name in (o.get("target"), o.get("agent")):
                if name and name not in things:
                    bad("S3", f"objective {o['id']} names {name}, which is not in the script")
    for thing in script["entities"] + script["agents"]:
        for p in [*thing.get("phases", []), *thing.get("behaviour_in", {})]:
            if p not in phase_ids:
                bad("S3", f"{thing['id']} names the phase {p}, which does not exist")
    used |= {e["text"] for e in script["endings"]}
    used.discard(None)
    for key in sorted(used - set(script["text"])):
        bad("S3", f"has no text for {key}")
    for key in sorted(set(script["text"]) - used):
        bad("S3", f"never uses the text {key}")
    if script["endings"][-1].get("when"):
        bad("S3", "the last ending must have no conditions")

    if entry.get("lead") and entry["lead"] not in {a.get("character") for a in script["agents"]}:
        bad("S4", f"lead {entry['lead']} is not in the script")

    missions = [e["id"] for e in before if e["kind"] == "mission"]
    film = before[-1]["id"] if before and before[-1]["kind"] == "film" else None
    trigger = script["trigger"]
    if trigger["after"] != missions[-1:]:
        bad("S5", f"starts after {trigger['after']}, the sequence says {missions[-1:]}")
    if trigger.get("film") != film:
        bad("S5", f"opens with film {trigger.get('film')}, the sequence says {film}")


def check_scripts(folder, sequence, errors):
    """Every script in era<N>/. A folder may cover only the start of the sequence."""
    entries = {item["id"]: i for i, item in enumerate(sequence)}
    meeting = next((i for i, item in enumerate(sequence) if item["title"] == MEETING_FILM), None)
    found = set()
    for path in sorted(folder.glob("*.json")):
        sid = json.loads(path.read_text(encoding="utf-8")).get("id")
        if sid not in entries:
            errors.append(f"{path.name}: S1 {sid} is not in the sequence")
            continue
        if not path.name.startswith(sid.lower() + "-"):
            errors.append(f"{path.name}: S6 {sid} needs a file name that starts with {sid.lower()}-")
        if sid in found:
            errors.append(f"{path.name}: S6 {sid} has two scripts")
        found.add(sid)
        i = entries[sid]
        check_script(path, sequence[i], sequence[:i], meeting is None or i >= meeting, errors)
    if found:
        last = max(entries[sid] for sid in found)
        for item in sequence[:last]:
            if item["id"] not in found:
                errors.append(f"{folder.name}: S6 {item['id']} has no script, but a later one does")
    print(f"{folder.name}/: {len(found)} playable scripts")


def main():
    root = pathlib.Path(sys.argv[1] if len(sys.argv) > 1 else "data/missions")
    catalog = json.loads((root / "archetypes.json").read_text(encoding="utf-8"))
    archetypes = {}
    errors = []
    for a in catalog["archetypes"]:
        if a["id"] in archetypes:
            errors.append(f"archetypes.json: duplicate {a['id']}")
        if a["family"] not in catalog["families"]:
            errors.append(f"archetypes.json: {a['id']} has unknown family {a['family']}")
        spans = era_spans(a.get("eras") or [])
        if not spans or any(len(sp) != 2 or not 1 <= sp[0] <= sp[1] <= MAX_ERA for sp in spans):
            errors.append(f"archetypes.json: {a['id']} has bad eras {a.get('eras')} (1-{MAX_ERA})")
        archetypes[a["id"]] = a
    print(f"archetypes.json: {len(archetypes)} archetypes in {len(catalog['families'])} families")
    files = sorted(root.glob("era*.json"))
    if not files:
        errors.append(f"no era*.json files in {root}")
    for f in files:
        check_file(f, archetypes, errors)
        data = json.loads(f.read_text(encoding="utf-8"))
        scripts = root / f"era{data['era']}"
        if scripts.is_dir():
            check_scripts(scripts, data["sequence"], errors)
    for e in errors:
        print("ERROR", e)
    if errors:
        print(f"{len(errors)} problem(s)")
        sys.exit(1)
    print("all mission rules pass")


if __name__ == "__main__":
    main()
