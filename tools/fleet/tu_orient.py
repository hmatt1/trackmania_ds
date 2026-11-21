#!/usr/bin/env python3
"""Census: in which order does each game's ROM hold the functions of each library object?

  python tools/fleet/tu_orient.py <fleet folder> <run results folder> <variant> <out.tsv>

Per game (run 1 of the variant): every function the run had named (sure at the end, or dropped by
tu_check) is put with the loaded object of its name and mode. For every object with two or more such
functions in one module, their ROM order is compared with the object's file order:
  forward   the file order          reversed   exactly the reverse          mixed   neither
Objects whose functions span more than the object's code size + 64 bytes are counted apart ("far"): they
are not one linked piece, so their order says nothing.
out.tsv: a row per game and archive with the counts; printed: per archive over all games, and the games
that have reversed objects. Read-only; does not run the matcher.
"""
import collections, csv, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, manifest = S.am, S.manifest


def one(game, v, js):
    j = json.load(open(js))
    named = {(s[0], s[1]): s[2] for s in j["sure"]}
    for mn, a, k, why, r in j["dropped"]:
        if re.search(r"the window/order of", r):
            named.setdefault((mn, a), k)
    am.ROOT = game
    data = manifest.load(game / f"manifest.{v}.toml")
    mods = {m.name: m for m in am.load_modules(data)}
    lib = am.Library([d for ds in manifest.prebuilt_dirs(data, game).values() for d in ds])
    groups = collections.defaultdict(list)  # (module, label) -> [(addr, obj_off, size)]
    for (mn, a), k in named.items():
        d = mods[mn].func_at(a) if mn in mods else None
        fs = [f for f in lib.by_key.get(k, ()) if d and f.mode == d[2]]
        if fs and mods[mn].kind not in ("itcm", "dtcm"):
            f = fs[0]
            groups[(mn, f.obj.label, f.group)].append((a, f.obj_off, len(f.code)))
    tab = collections.defaultdict(collections.Counter)
    for (mn, lab, grp), xs in groups.items():
        if len(xs) < 2:
            continue
        xs.sort()
        seq = [x[1] for x in xs]
        arch = Path(lab.split("(")[0]).name
        if xs[-1][0] + xs[-1][2] - xs[0][0] > lib.group_size[(lab, grp)] + 64:
            tab[arch]["far"] += 1
        else:
            tab[arch]["forward" if seq == sorted(seq) else "reversed" if seq == sorted(seq, reverse=True) else "mixed"] += 1
    return tab


def main():
    fleet, run, v, out = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
    rows, total = [], collections.defaultdict(collections.Counter)
    cols = ("forward", "reversed", "mixed", "far")
    for js in sorted(run.glob(f"*/{v}1/am.json")):
        slug = js.parent.parent.name
        for arch, c in sorted(one(fleet / slug, v, js).items()):
            rows.append(dict(slug=slug, archive=arch, **{k: c[k] for k in cols}))
            total[arch].update(c)
            total[arch]["games"] += 1
            total[arch]["games with reversed"] += bool(c["reversed"])
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
        w.writeheader()
        w.writerows(rows)
    print(f"{'archive':<34}{'games':>6}" + "".join(f"{k:>10}" for k in cols) + "  games with reversed")
    for arch, c in sorted(total.items()):
        print(f"{arch:<34}{c['games']:>6}" + "".join(f"{c[k]:>10}" for k in cols) + f"  {c['games with reversed']}")
    print("\ngames with reversed objects (archive: forward/reversed/mixed):")
    by = collections.defaultdict(list)
    for r in rows:
        if r["reversed"]:
            by[r["slug"]].append(f"{r['archive']}: {r['forward']}/{r['reversed']}/{r['mixed']}")
    for slug, xs in sorted(by.items()):
        print(f"  {slug:<44} " + "; ".join(xs))


main()
