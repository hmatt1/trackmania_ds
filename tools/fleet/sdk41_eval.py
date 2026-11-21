#!/usr/bin/env python3
"""SDK 4.1: what a run of the 15 ROMs against the recreated library sets says of the sets.

    python tools/fleet/sdk41_eval.py <fleet41 results folder of the run> <groups.tsv> <plan folder> <out folder> [variant+rep, default E1]

Reads each ROM's automatcher_log.toml. Per ROM (eval_roms.tsv): the NitroSDK functions named, by evidence
level (confirmed: the library's bytes and a call that lands on the callee's library bytes; bytes: the
library's bytes; derived: named by a call or pointer, the bytes are NOT the library's), the object
placements (exact or not) and the hints. Per named function whose bytes are not the set's (size_in_set is the set's size, not the ROM's)
(eval_not_matching.tsv): the functions the set does not hold in the ROM's form. Per group and object
(eval_objects.tsv): the plan's status beside what the ROMs say: ROMs where the object is placed, where the
placement is exact, and the functions named in it by evidence.
"""
import collections
import csv
import sys
import tomllib
from pathlib import Path


def main():
    res, groups_tsv, plan_dir, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3]), Path(sys.argv[4])
    key = sys.argv[5] if len(sys.argv) > 5 else "E1"
    out.mkdir(parents=True, exist_ok=True)
    grp = {l.split("\t")[0]: l.rstrip("\n").split("\t") for l in groups_tsv.read_text(encoding="utf-8").splitlines()[1:]}
    rom_rows, bad_rows = [], []
    per_obj = collections.defaultdict(lambda: dict(placed=0, exact=0, inexact=[], ev=collections.Counter(), roms=set()))
    for slug, (_, sdk, asm, group) in sorted(grp.items()):
        p = res / slug / key / "automatcher_log.toml"
        if not p.exists():
            rom_rows.append((slug, sdk, group, "no result"))
            continue
        log = tomllib.load(open(p, "rb"))
        ev, lib = collections.Counter(), collections.Counter()
        hints = set()
        for c in log.get("candidate", []):
            obj = c["objs"][0] if c.get("objs") else ""
            if c["band"] == "plausible":
                if "src/vendor/NitroSDK/" in obj:
                    hints.add((c["module"], c["addr"]))
                continue
            if c["band"] != "sure" or c.get("mode") == "data" or c.get("why") == "known":
                continue
            which = "NitroSDK" if obj.startswith("src/vendor/NitroSDK/") else "other"
            lib[which] += 1
            if which != "NitroSDK":
                continue
            ev[c.get("evidence", "?")] += 1
            file, _, mem = obj.rsplit("/", 1)[1].partition("(")
            k = (group, file or obj.rsplit("/", 1)[1], mem.rstrip(")") or "crt0.o")
            per_obj[k]["ev"][c.get("evidence", "?")] += 1
            per_obj[k]["roms"].add(slug)
            if c.get("evidence") == "derived":
                bad_rows.append((slug, sdk, group, k[1], k[2], c["name"], c["module"], f"0x{c['addr']:08x}", c["mode"], f"0x{c['size']:x}", c["why"]))
        pl = [x for x in log.get("placement", []) if x.get("lib") == "NitroSDK"]
        for x in pl:
            k = (group, (x["archive"] or x["object"]).rsplit("/", 1)[-1], x["member"])
            per_obj[k]["placed"] += 1
            per_obj[k]["exact"] += bool(x["exact"])
            if not x["exact"]:
                per_obj[k]["inexact"].append(slug)
        rom_rows.append((slug, sdk, group, lib["NitroSDK"], ev["confirmed"], ev["bytes"], ev["derived"], len(hints),
                         len(pl), sum(bool(x["exact"]) for x in pl), sum(not x["exact"] for x in pl), lib["other"]))
    plan = {}
    for p in plan_dir.glob("plan_NitroSDK_*.tsv"):
        g = p.stem[5:]
        for r in csv.DictReader((l for l in open(p, encoding="utf-8") if not l.startswith("#")), delimiter="\t"):
            plan[(g, r["archive"], r["object"])] = r
    obj_rows = []
    for k, v in sorted(per_obj.items()):
        r = plan.get(k, {})
        obj_rows.append((*k, r.get("status", "?"), r.get("taken_from", "?"), r.get("equally_fitting", ""), len(v["roms"]), v["placed"], v["exact"],
                         v["ev"]["confirmed"], v["ev"]["bytes"], v["ev"]["derived"], " ".join(sorted(set(v["inexact"])))))
    for name, head, rows in (
            ("eval_roms.tsv", ["slug", "sdk", "group", "sdk_functions_named", "confirmed", "bytes", "derived", "sdk_hint_addresses",
                               "sdk_objects_placed", "placed_exact", "placed_not_exact", "other_functions_named"], rom_rows),
            ("eval_not_matching.tsv", ["slug", "sdk", "group", "archive", "object", "function", "module", "addr", "mode", "size_in_set", "rule"], bad_rows),
            ("eval_objects.tsv", ["group", "archive", "object", "plan_status", "taken_from", "equally_fitting", "roms_naming", "placements",
                                  "placements_exact", "names_confirmed", "names_bytes", "names_derived", "roms_not_exact"], obj_rows)):
        with open(out / name, "w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t")
            w.writerow(head)
            w.writerows(rows)
        print(f"wrote {name} ({len(rows)} rows)")
    for r in rom_rows:
        print("  " + "  ".join(str(x) for x in r))


if __name__ == "__main__":
    main()
