#!/usr/bin/env python3
"""Classify every object whose functions tu_check dropped as a tie, over a fleet run.

  python tools/fleet/tu_order_fleet.py <fleet folder> <run results folder> <variants> <out.tsv>

Per game, variant (run 1) and object with a "tie in the window/order of <member>" drop: the functions the
run had named for the object in that module (sure at the end, or dropped by tu_check), in ROM order, as
their index in the library object's file order (the loaded build of the same mode holding most of them).
  order      reversed  the ROM order is exactly the reverse of the file order
             forward   it is the file order (the tie has another cause)
             mixed     neither
  sections   code sections of that object / its functions (1/n: one section; n/n: a section per function)
  bytes      how many of the functions have the library's masked bytes at their place
  span, size the ROM span of the functions and the object's code size
Read-only; does not run the matcher.
"""
import collections, csv, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, manifest = S.am, S.manifest


def one(game, v, js):
    j = json.load(open(js))
    ties = collections.defaultdict(set)
    named = {}
    for s in j["sure"]:
        named[(s[0], s[1])] = (s[2], "sure")
    for mn, a, k, why, r in j["dropped"]:
        x = re.search(r"(tie in|outside) the window/order of (\S+)", r)
        if x:
            named.setdefault((mn, a), (k, x.group(1).split()[0]))
            if x.group(1) == "tie in":
                ties[(mn, x.group(2))].add(k)
    if not ties:
        return []
    am.ROOT = game
    data = manifest.load(game / f"manifest.{v}.toml")
    mods = {m.name: m for m in am.load_modules(data)}
    lib = am.Library([d for ds in manifest.prebuilt_dirs(data, game).values() for d in ds])
    rows = []
    for (mn, mem), keys in sorted(ties.items()):
        m = mods[mn]
        labels = {f.obj.label for k in keys for f in lib.by_key.get(k, ()) if f.obj.member == mem}
        best = None
        for lab in sorted(labels):
            fs = [f for f in lib.funcs if f.obj.label == lab]
            pos = {f.key: (f.obj_off, f) for f in fs}
            here = sorted((a, k) for (m2, a), (k, _) in named.items() if m2 == mn and k in pos)
            d = m.func_at(here[0][0])
            score = (sum(pos[k][1].mode == (d[2] if d else "") for _, k in here), len(here))
            if best is None or score > best[0]:
                best = (score, lab, fs, pos, here)
        _, lab, fs, pos, here = best
        rank = {k: n for n, k in enumerate(sorted(pos, key=lambda k: (pos[k][1].group, pos[k][0])))}
        seq = [rank[k] for _, k in here]
        order = "forward" if seq == sorted(seq) else "reversed" if seq == sorted(seq, reverse=True) else "mixed"
        eq = sum(S.rom_body(m, a, pos[k][1].mode, len(pos[k][1].code)) == S.selfmask(pos[k][1].mode, pos[k][1].body)
                 for a, k in here)
        secs = len({f.sym.shndx for f in fs})
        size = sum(n for (l2, _), n in lib.group_size.items() if l2 == lab)
        span = here[-1][0] + len(pos[here[-1][1]][1].code) - here[0][0]
        rows.append(dict(slug=game.name, variant=v, module=mn, member=mem, archive=Path(lab.split("(")[0]).name,
                         order=order, functions=len(here), bytes=eq, sections=f"{secs}/{len(fs)}",
                         span=f"{span:#x}", size=f"{size:#x}", tied=len(keys),
                         states=" ".join(f"{named[(mn, a)][1]}" for a, _ in here),
                         rom_order=" ".join(str(x) for x in seq)))
    return rows


def main():
    fleet, run, variants, out = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
    rows = []
    for v in variants:
        for js in sorted(run.glob(f"*/{v}1/am.json")):
            rows += one(fleet / js.parent.parent.name, v, js)
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
        w.writeheader()
        w.writerows(rows)
    for v in variants:
        tab = collections.Counter((r["order"], "per function" if r["sections"].split("/")[0] != "1" else "one section",
                                   "all bytes" if r["bytes"] == r["functions"] else "not all bytes")
                                  for r in rows if r["variant"] == v)
        print(f"variant {v}: {sum(tab.values())} tied objects")
        for k, n in sorted(tab.items()):
            print(f"  {n:4}  {' / '.join(k)}")


main()
