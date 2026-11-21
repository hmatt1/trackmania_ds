#!/usr/bin/env python3
"""SDK 4.1: the gaps a matcher run over many ROMs shows in the recreated library sets.

    python tools/fleet/sdk41_gaps.py <folder sdk41_eval.py wrote> <out folder>

Reads eval_roms.tsv, eval_not_matching.tsv and eval_objects.tsv of sdk41_eval.py and fleet.toml (for the game
codes). A GAP is something a ROM has that its set does not:
  - a function NOT MATCHING: the matcher names it (by a call or a pointer from a function that is sure) and
    the ROM's bytes are not the set's ("derived");
  - an object PLACED NOT EXACT: its functions are found, but not all of them where the object's layout puts
    them.
A game is one game code without its last letter (the region).

Tables in <out folder>:
  gaps_sets.tsv       per set: ROMs, games, clean ROMs, functions named and not matching, objects placed and
                      not exact
  gaps_objects.tsv    per set and object with a gap: ROMs that place it, ROMs and games with the gap, the
                      functions not matching, the object's status in the set
  gaps_functions.tsv  per function not matching, over all sets: sets, ROMs, games
  gaps_roms.tsv       every ROM that is not clean, with its gaps
"""
import collections
import csv
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402


def rows(p):
    with open(p, encoding="utf-8") as f:
        return list(csv.DictReader(f, delimiter="\t"))


def kind(group):
    return "rebuilt by a developer" if "_asm-s" in group else "Nintendo's build"


def main():
    src, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    code = {r["slug"]: r["game_code"] for r in tomllib.load(open(fleet.ROOT / "fleet.toml", "rb"))["rom"]}
    game = lambda slug: code.get(slug, slug)[:3]
    roms = [r for r in rows(src / "eval_roms.tsv") if r.get("sdk_functions_named") not in (None, "")]
    none = [r["slug"] for r in rows(src / "eval_roms.tsv") if r.get("sdk_functions_named") in (None, "")]
    bad = rows(src / "eval_not_matching.tsv")
    objs = rows(src / "eval_objects.tsv")
    n = lambda r, k: int(r[k] or 0)
    clean = lambda r: not n(r, "derived") and not n(r, "placed_not_exact")

    def write(name, head, data):
        with open(out / name, "w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t", lineterminator="\n")
            w.writerow(head)
            w.writerows(data)

    per = collections.defaultdict(list)
    for r in roms:
        per[r["group"]].append(r)
    data = []
    for label, sel in [*((g, rs) for g, rs in sorted(per.items())), *((k, [r for r in roms if kind(r["group"]) == k]) for k in ("Nintendo's build", "rebuilt by a developer")),
                       ("all", roms)]:
        data.append([label, kind(label) if label.startswith("Nitro") else "", len(sel), len({game(r["slug"]) for r in sel}), sum(clean(r) for r in sel),
                     len({game(r["slug"]) for r in sel}) - len({game(r["slug"]) for r in sel if not clean(r)}),
                     sum(n(r, "sdk_functions_named") for r in sel), sum(n(r, "derived") for r in sel), sum(n(r, "sdk_objects_placed") for r in sel),
                     sum(n(r, "placed_not_exact") for r in sel)])
    write("gaps_sets.tsv", ["set", "kind", "roms", "games", "roms_clean", "games_clean", "sdk_functions_named", "functions_not_matching", "objects_placed", "placed_not_exact"], data)

    fn = collections.defaultdict(lambda: collections.defaultdict(set))  # (group, archive, object) -> function -> slugs
    for r in bad:
        fn[(r["group"], r["archive"], r["object"])][r["function"]].add(r["slug"])
    data = []
    for o in objs:
        key = (o["group"], o["archive"], o["object"])
        inexact = set(o["roms_not_exact"].split()) if o["roms_not_exact"] else set()
        gap = inexact | {s for ss in fn.get(key, {}).values() for s in ss}
        if not gap:
            continue
        data.append([o["group"], kind(o["group"]), o["archive"], o["object"], o["plan_status"], o["taken_from"], o["roms_naming"], len(gap), len({game(s) for s in gap}),
                     len(inexact), sum(len(ss) for ss in fn.get(key, {}).values()),
                     " ".join(f"{f}({len(ss)})" for f, ss in sorted(fn.get(key, {}).items(), key=lambda x: -len(x[1]))), " ".join(sorted(gap)[:4])])
    data.sort(key=lambda d: (d[1], -d[8], -d[7], d[0], d[2], d[3]))
    write("gaps_objects.tsv", ["set", "kind", "archive", "object", "set_status", "set_taken_from", "roms_with_the_object", "roms_with_a_gap", "games_with_a_gap",
                               "roms_placed_not_exact", "function_finds_not_matching", "functions_not_matching (ROMs)", "example_roms"], data)

    allf = collections.defaultdict(lambda: dict(sets=set(), roms=set()))
    for r in bad:
        a = allf[(kind(r["group"]), r["archive"].replace(".thumb", ""), "thumb" if ".thumb" in r["archive"] else "arm", r["object"], r["function"])]
        a["sets"].add(r["group"])
        a["roms"].add(r["slug"])
    data = [[*k, len(a["roms"]), len({game(s) for s in a["roms"]}), len(a["sets"]), " ".join(sorted(x[13:] for x in a["sets"])), " ".join(sorted(a["roms"])[:3])]
            for k, a in allf.items()]
    data.sort(key=lambda d: (d[0], -d[6], -d[5], d[1], d[3], d[4]))
    write("gaps_functions.tsv", ["kind", "library", "mode", "object", "function", "roms", "games", "sets", "sets_named", "example_roms"], data)

    by_rom = collections.defaultdict(list)
    for r in bad:
        by_rom[r["slug"]].append(f"{r['object']}:{r['function']}")
    inex = collections.defaultdict(list)
    for o in objs:
        for s in (o["roms_not_exact"].split() if o["roms_not_exact"] else ()):
            inex[s].append(f"{o['archive']}:{o['object']}")
    data = [[r["slug"], code.get(r["slug"], ""), r["sdk"], r["group"], kind(r["group"]), r["sdk_functions_named"], r["derived"], r["sdk_objects_placed"], r["placed_not_exact"],
             " ".join(sorted(by_rom[r["slug"]])), " ".join(sorted(inex[r["slug"]]))] for r in roms if not clean(r)]
    data.sort(key=lambda d: (d[4], d[3], -int(d[6]), d[0]))
    write("gaps_roms.tsv", ["slug", "game_code", "sdk", "set", "kind", "sdk_functions_named", "functions_not_matching", "objects_placed", "placed_not_exact",
                            "functions_not_matching_named", "objects_placed_not_exact"], data)
    print(f"{len(roms)} ROMs with a result ({len(none)} without); clean {sum(clean(r) for r in roms)}; functions not matching {len(bad)}; tables in {out}")


if __name__ == "__main__":
    main()
