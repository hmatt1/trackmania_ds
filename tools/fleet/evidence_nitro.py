#!/usr/bin/env python3
"""The AM's evidence levels against nitro's names for GTA Chinatown Wars (the one game with ground truth).

  python tools/fleet/evidence_nitro.py <nitro arm9 cfg> <automatcher_log.toml> <out.tsv>

For every sure function name in the log that has an evidence level: nitro's name at the address is
  same        the same name (a nitro name `x_<8 hex digits>` counts as `x`)
  different   another name
  unnamed     nitro has the function but has not named it (func_...)
  no function nitro has no function at the address
Prints the counts per rule and evidence level; out.tsv lists every name that is not "same".
"""
import collections, csv, re, sys, tomllib
from pathlib import Path

AUTO = re.compile(r'^(func|data)_(ov\d+_)?[0-9a-fA-F]{8}$')
SUFFIX = re.compile(r'_[0-9a-f]{8}$')
LINE = re.compile(r'^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-fA-F]+)')


def main():
    cfg, log, out = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    gt = {}
    for p in cfg.rglob("symbols.txt"):
        rel = p.relative_to(cfg).parts
        mod = "main" if len(rel) == 1 else rel[1] if rel[0] == "overlays" else rel[0]
        for line in p.read_text().splitlines():
            x = LINE.match(line)
            if x and x.group(2) == "function":
                gt[(mod, int(x.group(4), 16) & ~1)] = x.group(1)
    tab = collections.Counter()
    rows = []
    for c in tomllib.load(open(log, "rb")).get("candidate", []):
        if c["band"] != "sure" or "evidence" not in c:
            continue
        g = gt.get((c["module"], c["addr"] & ~1))
        st = "no function" if g is None else "unnamed" if AUTO.match(g) else \
            "same" if SUFFIX.sub("", g) == SUFFIX.sub("", c["name"]) else "different"
        tab[(c["why"], c["evidence"], st)] += 1
        tab[("all", c["evidence"], st)] += 1
        if st != "same":
            rows.append(dict(module=c["module"], addr=f"{c['addr']:#010x}", name=c["name"], why=c["why"],
                             evidence=c["evidence"], nitro=g or "", status=st, object=c["objs"][0].rsplit("/", 1)[-1]))
    cols = ("same", "different", "unnamed", "no function")
    print(f"{'rule':<10}{'evidence':<11}" + "".join(f"{s:>13}" for s in cols))
    for why, ev in sorted({k[:2] for k in tab}, key=lambda k: (k[0] == "all", k)):
        print(f"{why:<10}{ev:<11}" + "".join(f"{tab[(why, ev, s)]:>13}" for s in cols))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]) if rows else ["module"], delimiter="\t")
        w.writeheader()
        w.writerows(rows)


main()
