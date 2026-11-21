#!/usr/bin/env python3
"""Tables from the am_probe.py outputs of a fleet (am_probe_fleet.py).

  python tools/fleet/am_probe_report.py <probe folder> <out folder>

Writes:
  eliminate_facts.tsv  every sure name the eliminate rule made (end of run), with what proved the place:
        proof = linked   a sure function calls or points to the place as a library function
                enc      the place lies in an archive's run (nearest sure functions before and after)
                tu       the place lies between sure functions of one object whose extent in the ROM is no
                         larger than the object (+64 bytes) and that come from one archive
                tu-bad   only "between sure functions of an object", and those functions come from
                         different archives that share a member name, or lie further apart than the
                         object is long: no proof at all
        places = ROM functions with exactly its bytes; exact = the bytes there equal the library's
  rivals.tsv           names that were the single candidate left at several proven places in one pass
                       (the visiting order decides which gets it), with where the name ended up
  summary.txt          counts per variant
"""
import collections, csv, json, sys
from pathlib import Path

SLACK = 64


def proof(f):
    kinds = []
    if f.get("linked"):
        kinds.append("linked")
    if f.get("enc"):
        kinds.append("enc")
    tus = f.get("tus") or []
    if any(len(t["archives"]) == 1 and t["extent"] <= t["object_size"] + SLACK for t in tus):
        kinds.append("tu")
    elif tus:
        kinds.append("tu-bad")
    return kinds


def main():
    src, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)
    facts, rivals = [], []
    summary = collections.defaultdict(collections.Counter)
    for p in sorted(src.glob("*.json")):
        if p.name.endswith(".am.json"):  # the AM's own --json output, kept next to the probe's
            continue
        slug, variant = p.name[:-5].rsplit(".", 1)
        j = json.loads(p.read_text())
        summary[variant]["games"] += 1
        final = {f["key"]: f for f in j["final"]}
        for f in j["final"]:
            kinds = proof(f)
            real = [k for k in kinds if k != "tu-bad"]
            cls = "+".join(real) if real else ("tu-bad" if kinds else "?")
            summary[variant]["eliminate facts"] += 1
            summary[variant][f"proof {cls}"] += 1
            if not real:
                summary[variant]["names derived from tu-bad facts"] += len(f["derived"])
            bad = [t for t in (f.get("tus") or []) if len(t["archives"]) > 1 or t["extent"] > t["object_size"] + SLACK]
            facts.append(dict(slug=slug, variant=variant, module=f["module"], addr=f"{f['addr']:#010x}", name=f["key"],
                              object=f["label"], proof=cls, places=f["places"], exact=f["exact"], round=f["round"],
                              bad_tu="; ".join(f"{t['member']} of {'/'.join(t['archives'])} extent {t['extent']:#x} object {t['object_size']:#x}" for t in bad),
                              derived=" ".join(f"{d['key']}@{d['addr']:#x}" for d in f["derived"])))
        seen = set()
        for r in j["rivals"]:
            k = (r["key"], tuple(map(tuple, r["places"])))
            if k in seen:
                continue
            seen.add(k)
            fin = final.get(r["key"])
            summary[variant]["rival sets"] += 1
            summary[variant]["rival sets whose name ended as an eliminate fact"] += bool(fin)
            rivals.append(dict(slug=slug, variant=variant, round=r["round"], name=r["key"], n_places=len(r["places"]),
                               places=" ".join(f"{m}:{a:#010x}" for m, a in r["places"]),
                               ended_at=f"{fin['module']}:{fin['addr']:#010x}" if fin else "",
                               derived=" ".join(f"{d['key']}@{d['addr']:#x}" for d in fin["derived"]) if fin else ""))
        if j["rivals"]:
            summary[variant]["games with rival sets"] += 1
    for name, rows in (("eliminate_facts.tsv", facts), ("rivals.tsv", rivals)):
        with open(out / name, "w", encoding="utf-8", newline="") as f:
            if rows:
                w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
                w.writeheader()
                w.writerows(rows)
    lines = []
    for v, c in sorted(summary.items()):
        lines.append(f"variant {v}")
        lines += [f"  {k}: {n}" for k, n in sorted(c.items())]
    (out / "summary.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))


main()
