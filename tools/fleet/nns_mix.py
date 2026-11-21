#!/usr/bin/env python3
"""Per function: which NitroSystem releases hold the bytes a ROM has? (select_mw.py's own hit test.)

  python tools/fleet/nns_mix.py <fleet folder> <nitrosystem_slim> <mw_selection.csv> <out.tsv> [all | slug ...]

For every game whose NitroSystem libraries (variant E) were chosen from more than one release, or the
games named (all: every game with a NitroSystem library): per library, the archive of the chosen build (ARM or Thumb, never a .TWL build) in every
release, and per function name one character per release:

  X  the ROM has a function with these bytes (a strong hit: 32 bytes or more, masked)
  o  the release has the function, with bytes the ROM does not have
  .  the release's archive has no function of that name (or its bytes go by several names)

Releases whose archives are the same file are one column. Printed per library: the hits per column, how
many functions are hit in every column that has any hit, and the patterns of the others with their
names. <out>.summary.tsv has one row per (game, library): the columns that fit. The tsv has one row per (game, library, function) whose pattern is not the same in all columns.
Per library and column, the "misses": functions the ROM has with another column's bytes while this
column holds other bytes for that name. A column without misses fits. A library where every column has
misses is linked from an archive that is in none of the columns. Hits are counted by name here, so a
count can be a little lower than select_mw's (which counts name and bytes). Read-only.
"""
import collections
import csv
import hashlib
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S


def main():
    fleet, slim, selcsv, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    want = set(sys.argv[5:])
    cache = fleet / "_shared" / "mw_cache"
    sel = collections.defaultdict(dict)
    for r in csv.DictReader(open(selcsv, encoding="utf-8")):
        if r["variant"] == "E" and r["family"] in S.NNS_FAMILIES and r["release"] and r["status"] in ("clear", "same-code", "ambiguous"):
            sel[r["slug"]][r["family"]] = r
    roots = S.nns_roots(slim)
    rels = sorted(roots, key=lambda n: (S.NNS_ORDER.index(n) if n in S.NNS_ORDER else 99, n))
    rows, summary = [], []
    for slug in sorted(sel):
        e = sel[slug]
        if want and want != {"all"} and slug not in want or not want and len({r["release"] for r in e.values()}) < 2:
            continue
        idx = S.rom_index(fleet / slug)
        print(f"\n=== {slug}")
        for fam in S.NNS_FAMILIES:
            if fam not in e:
                continue
            arch = e[fam]["archive"].replace(".TWL.HYB", "").replace(".TWL.LTD", "")
            cols = []  # [sha1, [releases], hit names, all names]
            for rel in rels:
                p = roots[rel] / arch
                if not p.exists():
                    continue
                key = hashlib.sha1(p.read_bytes()).hexdigest()
                for c in cols:
                    if c[0] == key:
                        c[1].append(rel)
                        break
                else:
                    strong, _ = S.archive_hits(p, idx, cache)
                    tab = S.archive_table(p, cache)
                    big = {n for (_, b), n in tab.items() if len(b) >= S.STRONG_SIZE}
                    cols.append([key, [rel], {n for n, _, _ in strong}, big])
            print(f"\n  {fam}  {arch}   chosen: {e[fam]['release']}")
            for i, c in enumerate(cols):
                print(f"    column {i + 1}: {len(c[2]):4d} hits   {' = '.join(x.replace('NNS_Library-', '') for x in c[1])}")
            pats = collections.defaultdict(list)
            for n in sorted(set().union(*(c[2] for c in cols))):
                pats["".join("X" if n in c[2] else "o" if n in c[3] else "." for c in cols)].append(n)
            for pat, names in sorted(pats.items(), key=lambda kv: -len(kv[1])):
                if set(pat) == {"X"}:
                    print(f"    {pat}  {len(names):4d}  in every column")
                    continue
                print(f"    {pat}  {len(names):4d}  {' '.join(names[:8])}{' ...' if len(names) > 8 else ''}")
                rows += [(slug, fam, arch, pat, n) for n in names]
            # per column: functions found in the ROM with another column's bytes, which this column has differently
            miss = [sum(len(ns) for p, ns in pats.items() if p[i] == "o") for i in range(len(cols))]
            print(f"    found with other bytes than the column's: {' '.join(f'{i + 1}:{m}' for i, m in enumerate(miss))}")
            fits = [str(i + 1) for i, m in enumerate(miss) if not m]
            print(f"    -> {'fits column ' + ', '.join(fits) if fits else 'NO column fits: least misses in column ' + str(miss.index(min(miss)) + 1) + ' (' + str(min(miss)) + ')'}")
            summary.append((slug, fam, arch, e[fam]["release"].replace("NNS_Library-", ""), ",".join(fits) or "none", " ".join(map(str, miss))))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["slug", "library", "archive", "pattern", "function"])
        w.writerows(rows)
    with open(out.with_suffix(".summary.tsv"), "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["slug", "library", "archive", "chosen", "fits_columns", "misses_per_column"])
        w.writerows(summary)
    print(f"\n{len(rows)} rows -> {out}")
    print("\nsummary: game, library, archive, chosen release, columns that fit, misses per column")
    for s in summary:
        print("  " + "\t".join(s))


main()
