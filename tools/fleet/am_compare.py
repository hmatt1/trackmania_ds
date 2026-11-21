#!/usr/bin/env python3
"""Compare the sure names of two sets of matcher runs, game by game.

  python tools/fleet/am_compare.py <base> <test> <variants> <out.tsv>

<base> and <test> are each a fleet run's results folder (<slug>/<variant>1/am.json) or a folder of
am_patched_fleet.py (<slug>.<variant>.am.json). Only games both have are compared. A sure name is
(module, address, name); a change of rule or evidence alone is not a difference.
out.tsv: a row per difference (lost = base only, gained = test only, renamed = the address has another
name), with rule and evidence level on each side where the JSON has them, and whether the name is a hint
on the other side. Prints totals per variant and the games that change.
"""
import collections, csv, json, sys
from pathlib import Path


def runs(folder, v):
    flat = {p.name[:-len(f".{v}.am.json")]: p for p in folder.glob(f"*.{v}.am.json")}
    return flat or {p.parent.parent.name: p for p in folder.glob(f"*/{v}1/am.json")}


def main():
    base, test, variants, out = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
    rows = []
    for v in variants:
        rb, rt = runs(base, v), runs(test, v)
        tot, per_game = collections.Counter(), {}
        for slug in sorted(set(rb) & set(rt)):
            b, t = json.loads(rb[slug].read_text()), json.loads(rt[slug].read_text())
            sb = {(s[0], s[1]): s[2:] for s in b["sure"]}
            st = {(s[0], s[1]): s[2:] for s in t["sure"]}
            hb = {(h[0], h[1]): h[2] for h in b["hints"]}
            ht = {(h[0], h[1]): h[2] for h in t["hints"]}
            tot["games"] += 1
            tot["base sure"] += len(sb)
            tot["test sure"] += len(st)
            g = collections.Counter()
            for k in sorted(set(sb) | set(st)):
                x, y = sb.get(k), st.get(k)
                if x and y and x[0] == y[0]:
                    continue
                kind = "renamed" if x and y else "lost" if x else "gained"
                g[kind] += 1
                rows.append(dict(slug=slug, variant=v, kind=kind, module=k[0], addr=f"{k[1]:#010x}",
                                 base_name=x[0] if x else "", base_rule=x[1] if x else "",
                                 base_evidence=x[2] if x and len(x) > 2 else "",
                                 test_name=y[0] if y else "", test_rule=y[1] if y else "",
                                 test_evidence=y[2] if y and len(y) > 2 else "",
                                 hint_other_side=bool(x and x[0] in ht.get(k, ())) or bool(y and y[0] in hb.get(k, ()))))
            tot.update(g)
            if g:
                per_game[slug] = g
        print(f"variant {v}: " + ", ".join(f"{k} {n}" for k, n in tot.items()))
        print(f"  games that change: {len(per_game)}")
        for slug, g in sorted(per_game.items(), key=lambda kv: -sum(kv[1].values())):
            print(f"    {slug:<46} " + ", ".join(f"{k} {n}" for k, n in g.items()))
    with open(out, "w", encoding="utf-8", newline="") as f:
        cols = list(rows[0]) if rows else ["slug"]
        w = csv.DictWriter(f, fieldnames=cols, delimiter="\t")
        w.writeheader()
        w.writerows(rows)


main()
