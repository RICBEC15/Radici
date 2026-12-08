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


def main():
    code, out = run(DATA)
    assert code == 0, "real data must pass:\n" + out
    failures = 0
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
    sys.exit(1 if failures else 0)


if __name__ == "__main__":
    main()
