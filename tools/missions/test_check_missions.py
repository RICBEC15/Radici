#!/usr/bin/env python3
"""Proves the mission checker catches each rule: breaks the Era 1 data on purpose, one rule at a time.

Usage: python3 tools/missions/test_check_missions.py
"""
import copy
import json
import pathlib
import shutil
import subprocess
import sys
import tempfile

HERE = pathlib.Path(__file__).resolve().parent
ROOT = HERE.parent.parent
DATA = ROOT / "data" / "missions"
CHECKER = HERE / "check_missions.py"


def run(folder):
    r = subprocess.run([sys.executable, "-I", str(CHECKER), str(folder)], capture_output=True, text=True)
    return r.returncode, r.stdout


def missions(seq):
    return [x for x in seq if x["kind"] == "mission"]


def break_l1(seq):
    missions(seq)[0]["budget"]["play"] = 40


def break_l2(seq):
    next(x for x in seq if x["kind"] == "film")["minutes"] = 9


def break_v1(seq):
    ms = missions(seq)
    ms[5]["archetype"] = ms[2]["archetype"]
    ms[5]["mode"] = ms[2]["mode"]


def break_v2(seq):
    ms = missions(seq)
    ms[7]["archetype"], ms[7]["mode"] = "endure_the_night", "action"
    ms[8]["archetype"], ms[8]["mode"] = "hunger_run", "craft"


def break_v3(seq):
    ms = missions(seq)
    for k in ("verb", "place", "stakes"):
        ms[12][k] = ms[4][k]


def break_v4(seq):
    for m in missions(seq)[10:15]:
        m["mode"] = "action"


def break_v5(seq):
    for m in missions(seq):
        m["twist"] = None


def break_v6(seq):
    missions(seq)[3]["archetype"] = "alien_contact"


def break_v7(seq):
    ms = missions(seq)
    ms[1]["id"] = ms[0]["id"]


CASES = {"L1": break_l1, "L2": break_l2, "V1": break_v1, "V2": break_v2, "V3": break_v3,
         "V4": break_v4, "V5": break_v5, "V6": break_v6, "V7": break_v7}


# Playable scripts: each case breaks one file of data/missions/era1 (file prefix, what to change).
def script_title(s):
    s["title"] = "Another Title"


def script_budget(s):
    s["phases"][0]["minutes"]["play"] += 1


def script_film_length(s):
    s["shots"][0]["seconds"] += 5


def script_checkpoint(s):
    a, b = s["phases"][0]["minutes"], s["phases"][1]["minutes"]
    moved = b["play"]
    a["play"], b["play"] = a["play"] + moved, 0


def script_target(s):
    s["phases"][0]["objectives"][0]["target"] = "nowhere"


def script_phase(s):
    s["agents"][0]["phases"] = ["supper"]


def script_missing_text(s):
    del s["text"][s["phases"][0]["title"]]


def script_left_over_text(s):
    s["text"]["s_forgotten"] = "Nobody says this."


def script_all_optional(s):
    for o in s["phases"][0]["objectives"]:
        o["optional"] = True


def script_ending(s):
    s["endings"][-1]["when"] = {"max_seen": 0}


def script_saelith(s):
    s["text"][s["phases"][0]["title"]] = "An elf in the reeds"


def script_lead(s):
    for a in s["agents"]:
        a.pop("character", None)


def script_trigger(s):
    s["trigger"]["after"] = []


def script_film(s):
    s["trigger"].pop("film")


SCRIPT_CASES = [
    ("S1", "e1-m01", script_title), ("S1", "e1-m03", script_budget), ("S1", "e1-f01", script_film_length),
    ("S2", "e1-m02", script_checkpoint),
    ("S3", "e1-m01", script_target), ("S3", "e1-m04", script_phase), ("S3", "e1-m05", script_missing_text),
    ("S3", "e1-m03", script_left_over_text), ("S3", "e1-m04", script_all_optional), ("S3", "e1-m02", script_ending),
    ("S4", "e1-m05", script_saelith), ("S4", "e1-m04", script_lead),
    ("S5", "e1-m03", script_trigger), ("S5", "e1-m01", script_film),
]


def check_scripts():
    failures = 0
    cases = [(rule, prefix, breaker.__name__, breaker) for rule, prefix, breaker in SCRIPT_CASES]
    cases.append(("S6", "e1-m03", "script_gap", None))  # the file goes missing
    for rule, prefix, name, breaker in cases:
        with tempfile.TemporaryDirectory() as tmp:
            tmp = pathlib.Path(tmp) / "missions"
            shutil.copytree(DATA, tmp)
            path = next((tmp / "era1").glob(prefix + "-*.json"))
            if breaker:
                script = json.loads(path.read_text(encoding="utf-8"))
                breaker(script)
                path.write_text(json.dumps(script), encoding="utf-8")
            else:
                path.unlink()
            code, out = run(tmp)
            caught = code == 1 and f" {rule} " in out
            print(f"{rule} {name}: {'caught' if caught else 'NOT CAUGHT'}")
            if not caught:
                print(out)
                failures += 1
    return failures


def load_checker():
    import importlib.util
    spec = importlib.util.spec_from_file_location("check_missions", CHECKER)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def check_era_spans():
    """Eras can be one span or several (Bond archetypes: eras 1-4 and 9)."""
    c = load_checker()
    ok = (c.era_allowed([2, 9], 9) and not c.era_allowed([2, 9], 1)
          and c.era_allowed([[1, 4], [9, 9]], 3) and c.era_allowed([[1, 4], [9, 9]], 9)
          and not c.era_allowed([[1, 4], [9, 9]], 5)
          and c.format_eras([[1, 4], [9, 9]]) == "1-4, 9" and c.format_eras([8, 9]) == "8-9")
    print(f"era spans: {'ok' if ok else 'WRONG'}")
    return ok


def check_bad_catalog():
    """An archetype with eras outside 1-9 or reversed must be rejected."""
    with tempfile.TemporaryDirectory() as tmp:
        tmp = pathlib.Path(tmp)
        catalog = json.loads((DATA / "archetypes.json").read_text(encoding="utf-8"))
        catalog["archetypes"][0]["eras"] = [5, 2]
        catalog["archetypes"][1]["eras"] = [[1, 4], [9, 12]]
        (tmp / "archetypes.json").write_text(json.dumps(catalog), encoding="utf-8")
        shutil.copy(DATA / "era1-opening.json", tmp / "era1-opening.json")
        code, out = run(tmp)
        caught = code == 1 and out.count("has bad eras") == 2
        print(f"bad archetype eras: {'caught' if caught else 'NOT CAUGHT'}")
        if not caught:
            print(out)
        return caught


def main():
    code, out = run(DATA)
    assert code == 0, "real data must pass:\n" + out
    failures = 0 if check_era_spans() and check_bad_catalog() else 1
    original = json.loads((DATA / "era1-opening.json").read_text(encoding="utf-8"))
    for rule, breaker in CASES.items():
        with tempfile.TemporaryDirectory() as tmp:
            tmp = pathlib.Path(tmp)
            shutil.copy(DATA / "archetypes.json", tmp / "archetypes.json")
            data = copy.deepcopy(original)
            breaker(data["sequence"])
            (tmp / "era1-opening.json").write_text(json.dumps(data), encoding="utf-8")
            code, out = run(tmp)
            caught = code == 1 and f" {rule} " in out
            print(f"{rule}: {'caught' if caught else 'NOT CAUGHT'}")
            if not caught:
                print(out)
                failures += 1
    failures += check_scripts()
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
