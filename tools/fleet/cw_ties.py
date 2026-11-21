#!/usr/bin/env python3
"""Which CodeWarrior releases fit all of a ROM's libraries, and do they differ in what the ROM links?

  python tools/fleet/cw_ties.py <fleet folder> <cw_slim> <mw_selection.csv> <out.tsv>

Reads variant D's rows. Per ROM, the libraries chosen on strong hits (status clear, same-code, ambiguous).
A release FITS when, for every such library, it either has the most strong hits of all releases or its
folder holds no archive of that library (the patch folders). Then, with select_mw.py's own hit test:

  files     the fitting releases grouped by the SHA-1 of the chosen builds' archive files
  linked    the same, grouped by what the ROM has of them: the set of (name, bytes) of all hits, strong
            and weak (16 bytes or more). Releases in one group give the matcher the same functions.
A library a release's folder does not hold is not compared (a group is joined when all libraries that
both hold agree).

One row per ROM: the releases that fit, the number of groups of each kind, and the groups. Read-only.
"""
import collections
import csv
import hashlib
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S


def merge(groups, key, rel):
    """Add rel to the first group whose key agrees wherever both have the library (None: no archive)."""
    for k in groups:
        if all(a[1] is None or b[1] is None or a[1] == b[1] for a, b in zip(k, key)):
            groups[k].append(rel)
            return
    groups[key].append(rel)


def main():
    fleet, slim, selcsv, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    cache = fleet / "_shared" / "mw_cache"
    roots = S.MW_KIT["roots"](slim)
    order = [r for r in S.RELEASE_ORDER if r in roots] + sorted(set(roots) - set(S.RELEASE_ORDER))
    sel = collections.defaultdict(dict)
    for r in csv.DictReader(open(selcsv, encoding="utf-8")):
        if r["variant"] == "D" and r["release"] and r["status"] in ("clear", "same-code", "ambiguous"):
            sel[r["slug"]][r["family"]] = r
    rows, tally = [], collections.Counter()
    for slug in sorted(sel):
        fams = sel[slug]
        hits = {}
        for f, r in fams.items():
            hits[f] = {x.rsplit("=", 1)[0]: int(x.rsplit("=", 1)[1].split("+")[0]) for x in r["all_releases"].split()}
        fit = [rel for rel in order if all(rel not in h or h[rel] == max(h.values()) for h in hits.values())
               and any(rel in h for h in hits.values())]
        idx = S.rom_index(fleet / slug)
        by_file, by_link = collections.defaultdict(list), collections.defaultdict(list)
        for rel in fit:
            fk, lk = [], []
            for f, r in sorted(fams.items()):
                p = S.family_dir(roots[rel], f) / r["archive"]
                if not p.exists():
                    fk.append((f, None))
                    lk.append((f, None))
                    continue
                fk.append((f, hashlib.sha1(p.read_bytes()).hexdigest()))
                strong, weak = S.archive_hits(p, idx, cache)
                lk.append((f, frozenset((n, b) for n, _, b in strong | weak)))
            merge(by_file, tuple(fk), rel)
            merge(by_link, tuple(lk), rel)
        kind = "one release" if len(fit) == 1 else "none fits" if not fit else \
            "same files" if len(by_file) == 1 else "same linked code" if len(by_link) == 1 else "differ in linked code"
        tally[kind] += 1
        chosen = {r["release"] for r in fams.values()}
        if kind == "differ in linked code":  # what the groups differ in: per library, hits one group has and another not
            det = []
            ks = list(by_link)
            for i, (f, _) in enumerate(ks[0]):
                sets = [k[i][1] for k in ks if k[i][1] is not None]
                if len(set(sets)) > 1:
                    common = frozenset.intersection(*sets)
                    det.append(f + ": " + " / ".join(",".join(sorted({n for n, _ in x - common})) or "-" for x in sets))
            print("      " + "; ".join(det))
        rows.append((slug, kind, len(fit), len(by_file), len(by_link), " ".join(sorted(chosen)), " ".join(fit),
                     " | ".join(" = ".join(g) for g in by_link.values())))
        print(f"{slug:55s} {kind:22s} fit {len(fit):2d}  file groups {len(by_file)}  linked groups {len(by_link)}")
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["slug", "kind", "fitting", "file_groups", "linked_groups", "chosen", "fitting_releases", "linked_groups_list"])
        w.writerows(rows)
    print()
    for k, n in tally.most_common():
        print(f"{n:3d}  {k}")


main()
