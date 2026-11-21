#!/usr/bin/env python3
"""Why a game's NitroSystem libraries are on more than one release in variant E. Read-only over
mw_selection.csv (variant E rows).

  python tools/fleet/nns_releases.py <results/run>/mw_selection.csv <out.tsv>

select_mw.py chooses, per library, among the releases with the most strong hits the one with the most
weight (the game's main release when it is among them). So a library is off the main release only when
the main release has fewer strong hits for it, or (a library with weak hits only) is never off it. Per
game with more than one release, and per library:
  main          the game's main release (most weight), recomputed here with select_release's formula
  at_main       strong hits of that library in the main release
  margin        chosen strong hits minus at_main (0 for a library on the main release)
  kind          on-main | off-main by N hits | weak-only
A game is "by rule only" if every library off the main release has margin 0 (cannot happen by the rule,
listed to check it), else it has hit evidence; the smallest and largest margins say how much.
"""
import collections, csv, sys

ORDER = ["NNS_Library-20050901", "NNS_Library-patch-NitroSDK3_0-2-20050901", "NNS_Library-2_2-20051115",
         "NNS_Library-3_0_Plus2-20060327", "NNS_Library-20070314a", "NNS_Library-20071126", "NNS_Library-patch1-20071126",
         "NNS_Library-forTWL-patch1-20080207-20071126", "NNS_Library-forTWL-20080408-jp",
         "NNS_Library-forTWL-SDK5_0FCplus5-patch-20080408-jp"]


def main():
    rows = [r for r in csv.DictReader(open(sys.argv[1], encoding="utf-8")) if r["variant"] == "E"]
    games = collections.defaultdict(list)
    for r in rows:
        games[r["slug"]].append(r)
    out, summary = [], collections.Counter()
    for slug, rs in sorted(games.items()):
        rels = {r["release"] for r in rs if r["release"]}
        if len(rels) < 2:
            continue
        per = {}
        weight = collections.Counter()
        for r in rs:
            sc = {}
            for item in r["all_releases"].split():
                name, v = item.rsplit("=", 1)
                sc[name] = tuple(int(x) for x in v.split("+"))
            per[r["family"]] = sc
            strong = max((s for s, _ in sc.values()), default=0)
            if strong:
                for name, (s, _) in sc.items():
                    if s == strong:
                        weight[name] += strong
        if not weight:  # no library has a strong hit: there is no main release, each takes its best weak one
            summary["weak hits only"] += 1
            print(f"{slug:<44} no strong hit in any library: releases by weak hits only -> weak hits only")
            for r in rs:
                if r["release"]:
                    out.append(dict(slug=slug, family=r["family"], release=r["release"], archive=r["archive"],
                                    status=r["status"], strong=0, main="", at_main=0, margin=0, kind="weak-only",
                                    tied_with=r["release_tied"]))
            continue
        main_rel = sorted(weight, key=lambda x: (-weight[x], ORDER.index(x)))[0]
        margins = []
        for r in rs:
            if not r["release"]:
                continue
            sc = per[r["family"]]
            at_main = sc.get(main_rel, (0, 0))[0]
            chosen = int(r["strong_hits"])
            if chosen == 0:
                kind = "weak-only"
            elif r["release"] == main_rel:
                kind = "on-main"
            else:
                kind = f"off-main by {chosen - at_main} hits"
                margins.append(chosen - at_main)
            out.append(dict(slug=slug, family=r["family"], release=r["release"], archive=r["archive"], status=r["status"],
                            strong=chosen, main=main_rel, at_main=at_main, margin=chosen - at_main if kind.startswith("off") else 0,
                            kind=kind, tied_with=r["release_tied"]))
        cls = "by rule only" if not margins or max(margins) == 0 else \
            ("evidence: 1-2 hits" if max(margins) <= 2 else "evidence: 3-9 hits" if max(margins) <= 9 else "evidence: 10+ hits")
        summary[cls] += 1
        print(f"{slug:<44} main {main_rel:<44} off-main margins {margins}  -> {cls}")
    with open(sys.argv[2], "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(out[0]), delimiter="\t")
        w.writeheader()
        w.writerows(out)
    print(dict(summary))


main()
