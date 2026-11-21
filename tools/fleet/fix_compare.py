#!/usr/bin/env python3
"""Compare the sure names of an in-memory fix test (am_probe_fleet.py with AM_FIX) with a fleet run.

  python tools/fleet/fix_compare.py <fleet run results folder> <fix test folder> <variants> <out.tsv>

Base: <run>/<slug>/<variant>1/am.json. Test: <fix folder>/<slug>.<variant>.am.json. A sure name is
(module, address, name); the rule is reported but a change of rule alone is not a difference.
out.tsv: one row per difference (lost = base only, gained = test only, renamed = the address has another
name). Prints totals per variant, the totals by rule, and the games that change.
"""
import collections, csv, json, sys
from pathlib import Path


def main():
    run, fix, variants, out = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
    rows = []
    for v in variants:
        tot = collections.Counter()
        rules_b, rules_t = collections.Counter(), collections.Counter()
        per_game = {}
        for p in sorted(fix.glob(f"*.{v}.am.json")):
            slug = p.name[:-len(f".{v}.am.json")]
            b = json.loads((run / slug / f"{v}1" / "am.json").read_text())
            t = json.loads(p.read_text())
            sb = {(s[0], s[1]): (s[2], s[3]) for s in b["sure"]}
            st = {(s[0], s[1]): (s[2], s[3]) for s in t["sure"]}
            rules_b.update(w for _, w in sb.values())
            rules_t.update(w for _, w in st.values())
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
                                 test_name=y[0] if y else "", test_rule=y[1] if y else ""))
            tot.update(g)
            if g:
                per_game[slug] = g
            tot["hint addresses base"] += len(b["hints"])
            tot["hint addresses test"] += len(t["hints"])
        print(f"variant {v}: " + ", ".join(f"{k} {n}" for k, n in tot.items()))
        print("  by rule, base:", dict(rules_b))
        print("  by rule, test:", dict(rules_t))
        print(f"  games that change: {len(per_game)}")
        for slug, g in sorted(per_game.items(), key=lambda kv: -sum(kv[1].values()))[:12]:
            print(f"    {slug:<46} " + ", ".join(f"{k} {n}" for k, n in g.items()))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
        w.writeheader()
        w.writerows(rows)


main()
