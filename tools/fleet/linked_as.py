#!/usr/bin/env python3
"""For every eliminate name whose only proof is "a sure function links to the place" (eliminate_facts.tsv,
proof = linked): the names under which the sure functions of the fleet run's log link to it. Read-only.

  python tools/fleet/linked_as.py <fleet folder> <run results folder> <eliminate_facts.tsv> <out.tsv>

kind = own     some sure function links to the place under the very name eliminate gave
       weak    only under other names, all of them weak symbols (a game may define its own)
       other   only under other names, at least one not weak
       none    no link found in the final log (the linking fact was there during the run and fell later)
"""
import csv, subprocess, sys, re, collections
from pathlib import Path


def main():
    fleet, run, facts, out = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4]
    rows = [r for r in csv.DictReader(open(facts, encoding="utf-8"), delimiter="\t") if r["proof"] == "linked"]
    by = collections.defaultdict(list)
    for r in rows:
        by[(r["slug"], r["variant"])].append(r)
    res = []
    for (slug, v), rs in sorted(by.items()):
        p = subprocess.run([sys.executable, str(Path(__file__).with_name("who_links.py")), str(fleet / slug),
                            f"manifest.{v}.toml", str(run / slug / f"{v}1" / "automatcher_log.toml")]
                           + [r["addr"] for r in rs], capture_output=True, text=True, encoding="utf-8")
        links = collections.defaultdict(list)
        for line in p.stdout.splitlines():
            m = re.match(r"(\S+) (0x[0-9a-f]+) (\S+) \((\w+), [^)]*\)?\)? \+\S+ (calls|points to) (0x[0-9a-f]+) as (\S+)( \(no loaded library defines it\))?( \(weak\))?", line)
            if m and not m[8]:
                links[int(m[6], 16)].append((m[7], bool(m[9]), m[3]))
        for r in rs:
            ls = links.get(int(r["addr"], 16), [])
            names = sorted({n for n, _, _ in ls})
            kind = "none" if not ls else "own" if r["name"] in names else "weak" if all(w for _, w, _ in ls) else "other"
            res.append(dict(slug=slug, variant=v, module=r["module"], addr=r["addr"], name=r["name"], places=r["places"],
                            kind=kind, linked_as=" ".join(names), linked_from=" ".join(sorted({c for _, _, c in ls})),
                            derived=r["derived"]))
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(res[0]), delimiter="\t")
        w.writeheader()
        w.writerows(res)
    print(collections.Counter((r["variant"], r["kind"]) for r in res))
    for r in res:
        if r["kind"] != "own":
            print(r["slug"][:30], r["variant"], r["addr"], r["name"], r["kind"], "| as", r["linked_as"], "| from", r["linked_from"], "|", r["derived"])


main()
