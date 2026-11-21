#!/usr/bin/env python3
"""Count the evidence levels of the sure names in a set of matcher runs.

  python tools/fleet/evidence_counts.py <folder> <variants> <out.tsv>

<folder> is a fleet run's results folder (<slug>/<variant>1/am.json) or a folder of am_patched_fleet.py
(<slug>.<variant>.am.json); the JSON's sure rows must have the evidence level (fifth field).
Prints, per variant, names per rule and level; out.tsv has a row per game and variant.
"""
import collections, csv, json, sys
from pathlib import Path

LEVELS = ("confirmed", "bytes", "derived")


def main():
    folder, variants, out = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    rows = []
    for v in variants:
        runs = {p.name[:-len(f".{v}.am.json")]: p for p in folder.glob(f"*.{v}.am.json")} \
            or {p.parent.parent.name: p for p in folder.glob(f"*/{v}1/am.json")}
        tab = collections.Counter()
        for slug, p in sorted(runs.items()):
            g = collections.Counter(s[4] for s in json.loads(p.read_text())["sure"])
            for s in json.loads(p.read_text())["sure"]:
                tab[(s[3], s[4])] += 1
            rows.append(dict(slug=slug, variant=v, sure=sum(g.values()), **{k: g[k] for k in LEVELS}))
        n = sum(tab.values())
        print(f"variant {v}: {len(runs)} games, {n} sure names")
        print(f"  {'rule':<10}" + "".join(f"{k:>11}" for k in LEVELS))
        for why in sorted({k[0] for k in tab}):
            print(f"  {why:<10}" + "".join(f"{tab[(why, k)]:>11}" for k in LEVELS))
        tot = [sum(c for (_, k2), c in tab.items() if k2 == k) for k in LEVELS]
        print(f"  {'all':<10}" + "".join(f"{c:>11}" for c in tot))
        print(f"  {'share':<10}" + "".join(f"{100 * c / n:>10.1f}%" for c in tot))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
        w.writeheader()
        w.writerows(rows)


main()
