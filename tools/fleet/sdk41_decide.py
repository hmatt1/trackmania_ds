#!/usr/bin/env python3
"""SDK 4.1: let two matcher runs decide the objects the hit test left open.

    python tools/fleet/sdk41_decide.py <eval folder of run 1> <eval folder of run 2> <out folder>

Run 1 is over the sets built with --prefer 4.2 (the default), run 2 over sets built with --prefer 4.0:
the two differ only in objects the hit test could not decide ("confirmed (tie)", "not seen",
"no version fits"). Per group and object whose column differs between the two (eval_objects.tsv of
each), the auto matcher's verdict in each run is compared:

    good      the object is placed in every ROM that names a function of it, every placement is exact,
              and no function of it is "derived" (named, but the bytes are not the set's)
    bad       placed somewhere not exact, or a function derived
    absent    no ROM of the group places it or names a function of it

decision: the column of the run that is good where the other is bad; "either" when both are good (the
ROMs do not tell the two versions apart); "neither" when both are bad (4.1 holds a form of the object no
column has); "unseen" when absent in both. Writes decide.tsv (every such object) and override.tsv (the
objects where run 2's column is good and run 1's is bad), which `sdk41.py build --override` reads.
"""
import csv
import sys
from pathlib import Path


def load(d):
    return {(r["group"], r["archive"], r["object"]): r for r in csv.DictReader(open(Path(d) / "eval_objects.tsv", encoding="utf-8"), delimiter="\t")}


def verdict(r):
    if r is None or (not int(r["placements"]) and not int(r["roms_naming"])):
        return "absent"
    ok = int(r["placements"]) and r["placements"] == r["placements_exact"] and not int(r["names_derived"])
    return "good" if ok else "bad"


def main():
    a, b, out = load(sys.argv[1]), load(sys.argv[2]), Path(sys.argv[3])
    out.mkdir(parents=True, exist_ok=True)
    rows, over = [], []
    for k in sorted(a.keys() | b.keys()):
        ra, rb = a.get(k), b.get(k)
        ca, cb = (ra or {}).get("taken_from", "?"), (rb or {}).get("taken_from", "?")
        if ca == cb:
            continue
        va, vb = verdict(ra), verdict(rb)
        dec = {("good", "bad"): ca, ("bad", "good"): cb, ("good", "good"): "either", ("bad", "bad"): "neither",
               ("absent", "absent"): "unseen"}.get((va, vb), f"{va}/{vb}")
        def d(r):
            return f"placed {r['placements']} exact {r['placements_exact']} derived {r['names_derived']}" if r else "-"
        rows.append((*k, (ra or rb)["plan_status"], ca, va, d(ra), cb, vb, d(rb), dec))
        if (va, vb) == ("bad", "good"):
            over.append((*k, cb, f"matcher run: {cb} {d(rb)}; {ca} {d(ra)}"))
    with open(out / "decide.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["group", "archive", "object", "plan_status", "run1_column", "run1", "run1_detail", "run2_column", "run2", "run2_detail", "decision"])
        w.writerows(rows)
    with open(out / "override.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["group", "archive", "object", "column", "reason"])
        w.writerows(over)
    import collections
    print(f"{len(rows)} objects differ between the runs; decisions:", dict(collections.Counter(r[-1] for r in rows)))
    print(f"override.tsv: {len(over)} objects")


if __name__ == "__main__":
    main()
