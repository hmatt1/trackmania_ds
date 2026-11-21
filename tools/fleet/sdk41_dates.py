#!/usr/bin/env python3
"""SDK 4.1: what the CVS logs in the 4.2 source tree say of each object whose 4.0 and 4.2 versions differ.

    python tools/fleet/sdk41_dates.py <plan folder (step3 of a build)> <out.tsv>

Per object of the ARM archives whose versions differ between the columns 4.0 and 4.2, and per group plan:
the revisions of the source file of the same name dated after 4.0 final (2007-02-15), split at 4.1 final
(2007-07-10), with the plan's status and column. "reading" says what the dates alone suggest:

    as 4.2          every revision after 4.0 is dated up to 4.1 final
    as 4.0          every revision after 4.0 is dated after 4.1 final (a 4.1 patch may still hold some)
    between         revisions on both sides: neither column is 4.1's
    no log entry    the file has no revision after 4.0: the objects differ for another reason (a header,
                    the compiler build, or the file is not in build/libraries under that name)

Read-only. The logs date a change to the file; a change in a header the file includes is not seen here.
"""
import csv
import re
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
COLL = HERE.parents[2]
TREE = COLL / "NitroSDK-4_2-071210/NitroSDK/build/libraries"
V40, V41 = "2007/02/15", "2007/07/10"


def revisions(path):
    t = path.read_bytes().decode("cp932", "replace")
    out = []
    for m in re.finditer(r"Revision\s+(\d[\d.]*)\s+(\d{4}/\d\d/\d\d)[^\n]*\n((?:(?!\s*Revision\s|\s*\$NoKey)[^\n]*\n){0,6})", t):
        msg = " ".join(x.strip(" \t\r#*/") for x in m.group(3).splitlines() if x.strip(" \t\r#*/"))
        out.append((m.group(2), m.group(1), msg[:90]))
    return sorted(out)


def main():
    plans, out = Path(sys.argv[1]), Path(sys.argv[2])
    src = {}
    for p in TREE.rglob("*.c"):
        if "ARM7" not in p.parts:
            src.setdefault(p.name[:-2], []).append(p)
    rows, seen = [], set()
    for plan in sorted(plans.glob("plan_NitroSDK_4_1_*.tsv")):
        group = plan.stem[5:]
        for r in csv.reader([l for l in plan.read_text(encoding="utf-8").splitlines() if not l.startswith("#")][1:], delimiter="\t"):
            arch, obj, status, taken, _tied, nroms, vers = r[:7]
            if ".thumb" in arch or arch.count(".") > 1 or "_TS" in arch or status == "one version":
                continue
            ps = src.get(obj.split("#")[0][:-2], [])
            ps = [p for p in ps if p.relative_to(TREE).parts[0] == arch[3:-2]] or ps
            revs = [x for p in ps for x in revisions(p) if x[0] > V40]
            early = [x for x in revs if x[0] <= V41]
            late = [x for x in revs if x[0] > V41]
            reading = "no source file" if not ps else "no log entry" if not revs else "as 4.2" if not late else "as 4.0" if not early else "between"
            agrees = {"as 4.2": taken.startswith("4.2"), "as 4.0": taken == "4.0"}.get(reading, "")
            rows.append((group, arch, obj, status, taken, nroms, vers, reading, "" if agrees == "" else ("yes" if agrees else "NO"),
                         "; ".join(f"{d} {v} {m}" for d, v, m in early), "; ".join(f"{d} {v} {m}" for d, v, m in late)))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["group", "archive", "object", "plan_status", "taken_from", "roms_showing", "versions", "reading_of_the_dates", "plan_agrees",
                    "revisions 2007-02-16..2007-07-10", "revisions after 2007-07-10"])
        w.writerows(rows)
    import collections
    g = "NitroSDK_4_1_30003"
    c = collections.Counter((r[7], r[3], r[8]) for r in rows if r[0] == g)
    print(f"{g}: objects whose versions differ, ARM archives: {sum(c.values())}")
    for k, v in sorted(c.items()):
        print(f"  {k[0]:<15} {k[1]:<16} plan agrees {k[2] or '-':<4} {v}")
    print(f"wrote {out} ({len(rows)} rows)")


if __name__ == "__main__":
    main()
