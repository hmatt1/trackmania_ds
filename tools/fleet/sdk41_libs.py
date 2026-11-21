#!/usr/bin/env python3
"""SDK 4.1: per group and archive, what the recreated set is made of and what the ROMs confirm.

    python tools/fleet/sdk41_libs.py <plan folder> <eval folder of the final run> <out.tsv>

One row per group and archive that the group's ROMs link (an object of it is placed or a function of it
named in the run). Columns: the objects of the archive by the plan's status and the column they were
taken from, then what the matcher run says: objects placed, placed exact in every ROM that places them,
objects with a placement that is not exact or a function whose bytes are not the set's (listed), and
the reading: "as 4.0", "as 4.2", "between" (objects from both, or an object no column fits).
"""
import collections
import csv
import sys
from pathlib import Path


def main():
    plan_dir, ev_dir, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    ev = collections.defaultdict(dict)
    for r in csv.DictReader(open(ev_dir / "eval_objects.tsv", encoding="utf-8"), delimiter="\t"):
        ev[(r["group"], r["archive"])][r["object"]] = r
    rows = []
    for p in sorted(plan_dir.glob("plan_NitroSDK_*.tsv")):
        g = p.stem[5:]
        per = collections.defaultdict(list)
        for r in csv.DictReader((l for l in open(p, encoding="utf-8") if not l.startswith("#")), delimiter="\t"):
            per[r["archive"]].append(r)
        for arch, objs in sorted(per.items()):
            e = ev.get((g, arch))
            if not e:
                continue
            st = collections.Counter(r["status"] for r in objs)
            src = collections.Counter(r["taken_from"] for r in objs if r["status"] in ("confirmed", "set by run"))
            placed = [o for o, r in e.items() if int(r["placements"])]
            good = [o for o in placed if e[o]["placements"] == e[o]["placements_exact"] and not int(e[o]["names_derived"])]
            bad = sorted(o for o, r in e.items() if (int(r["placements"]) and r["placements"] != r["placements_exact"]) or int(r["names_derived"]))
            cols = set(src)
            if st["no version fits"] or (cols & {"4.0"} and cols - {"4.0"}):
                reading = "between 4.0 and 4.2"
            elif cols == {"4.0"}:
                reading = "as 4.0 where the two differ and a ROM shows it"
            elif cols:
                reading = "as 4.2 where the two differ and a ROM shows it"
            else:
                reading = "no difference between the columns is shown by a ROM"
            if bad:
                reading += "; holds a form no column has" if any(int(e[o]["names_derived"]) for o in bad) else "; a placement is not exact"
            rows.append((g, arch, len(objs), st["one version"], st["confirmed"] + st["set by run"], " ".join(f"{k}:{v}" for k, v in sorted(src.items())),
                         st["confirmed (tie)"], st["no version fits"], st["not seen"], len(placed), len(good), " ".join(bad), reading))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["group", "archive", "objects", "one_version", "confirmed", "confirmed_from", "tie", "no_version_fits", "not_seen",
                    "objects_placed_by_matcher", "placed_exact_everywhere", "objects_not_matching", "reading"])
        w.writerows(rows)
    print(f"wrote {out} ({len(rows)} rows)")


if __name__ == "__main__":
    main()
