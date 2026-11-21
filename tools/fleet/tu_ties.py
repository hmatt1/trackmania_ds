#!/usr/bin/env python3
"""What tu_check dropped in a set of matcher runs (folder of am_patched_fleet.py), variants D and E.

  python tools/fleet/tu_ties.py <folder>

Reads the "dropped" list of each <slug>.<variant>.am.json. Prints every object whose tie cost a seed (the
functions of the tie that have no sure name at the end of the run), and per variant the count of dropped
functions by (tie or outside, rule that had named it, lost / back under the same name / other name).
"""
import json, sys, collections
from pathlib import Path

d = Path(sys.argv[1])
for v in "DE":
    tot = collections.Counter()
    for p in sorted(d.glob(f"*.{v}.am.json")):
        j = json.loads(p.read_text())
        sure = {(s[0], s[1]): s[2] for s in j["sure"]}
        by = collections.defaultdict(list)
        for mn, a, k, why, r in j["dropped"]:
            if "window/order" in r:
                by[r].append((why, k, hex(a), sure.get((mn, a), "-")))
        for r, xs in by.items():
            kind = r.split(" in ")[0].split(" the ")[0]
            for why, k, a, now in xs:
                tot[(kind, why, "back" if now == k else "other name" if now != "-" else "lost")] += 1
            if "tie" in r and any(w == "seed" and now == "-" for w, _, _, now in xs):
                print(v, p.name.split(".")[0], r, [(w, k, a) for w, k, a, now in xs if now == "-"])
    print(v, dict(tot))
