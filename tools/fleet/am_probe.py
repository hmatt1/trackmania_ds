#!/usr/bin/env python3
"""Run the auto matcher in memory with its `eliminate` rule traced, without touching auto_matcher.py.

  cd <game folder>   (manifest.toml already the variant wanted)
  python <repo>/tools/fleet/am_probe.py <out.json> [name ...]
  environment: AM_WATCH="main:0x02097844,ov003:0x..."  places to explain in every eliminate pass

The matcher's source is read from the game's tools/bootstrap/auto_matcher.py; the copy that is executed
has three insertions, none of which changes what the matcher decides:
  - helper functions (below, PROBE_SRC) before `def eliminate():`
  - a call of SHADOW() at the start of every eliminate pass: it evaluates every undecided place against
    the facts as they are at that moment, adding nothing. A name that is the only candidate left at two
    or more proven places in the same pass is a "rival" set: the real loop gives the name to whichever
    place it visits first, and the visiting order comes from iterating sets (the hash seed).
  - the `add(p, key, mode, "eliminate", around)` call also records what proved the place library code.
The AM's log is written to build/ as usual. out.json gets:
  placed     every eliminate claim in the order made, with its proof: enc (archive run), linked (a sure
             function calls or points to it), tus (objects with sure functions on both sides); per tu the
             archives of its sure functions, their extent in the ROM and the object's size in the library
  rivals     per pass: names with several qualifying places
  watch      per pass and watched place: every candidate and why it was struck or left
  final      at the end: every fact made by eliminate, and the facts derived from it
  cands      for each name on the command line: every ROM place whose bytes match it
"""
import json, os, sys

PROBE_SRC = r'''
def TUINFO(p, tus, anchors):
    out = []
    for mem, grp in sorted(tus):
        anc = anchors[(p[0], mem, grp)]
        mem = mem[1] if isinstance(mem, tuple) else mem  # AM_FIX 1 keys by (archive family, member)
        labs = sorted({facts[(p[0], a)]["label"] for a, _ in anc.values() if (p[0], a) in facts})
        size = max((n for (lab, g), n in lib.group_size.items() if g == grp and lib.obj[lab].member == mem
                    and lab in labs), default=0)
        lo, hi = min(a for a, _ in anc.values()), max(a + n for a, n in anc.values())
        out.append(dict(member=mem, group=grp, archives=sorted({arch_base(l) for l in labs}),
                        anchors=len(anc), lo=lo, hi=hi, extent=hi - lo, object_size=size))
    return out


def SHADOW(anchors, linked, order):
    C = collections.defaultdict(set)
    for (key, mode), places in cands.items():
        for p in places:
            if p not in facts:
                C[p].add((key, mode))
    claims = collections.defaultdict(list)
    for p, cs in C.items():
        tus = inside_tu(p, anchors)
        enc = enclosure(p, order)
        left, why = set(), {}
        for key, mode in cs:
            if facts_by_key[key]:
                why[key] = "struck: placed elsewhere"
            elif tus and not any((f.obj.member, f.group) in tus for f in lib.by_key[key] if f.mode == mode):
                why[key] = "struck: inside another object's span"
            elif enc and not any(in_range(f.obj.label, enc) for f in lib.by_key[key] if f.mode == mode):
                why[key] = "struck: inside an archive run it is not in"
            elif excluded(key, mode, p, anchors):
                why[key] = "struck: outside the span its own object leaves"
            elif not consistent(key, mode, p):
                why[key] = "struck: relocations or constants disagree"
            else:
                why[key] = "left"
                left.add((key, mode))
        proven = bool(tus or enc or p in linked)
        if p in WATCH:
            WATCHLOG.append(dict(round=rounds, module=p[0], addr=p[1], candidates=why, proven=proven,
                                 refused=sorted(k for k, _ in cs if (p, k) in refused),
                                 tus=TUINFO(p, tus, anchors), enc=list(enc) if enc else None, linked=p in linked))
        if len(left) == 1 and proven:
            key, mode = next(iter(left))
            if (p, key) not in refused:
                claims[(key, mode)].append(p)
    for (key, mode), ps in claims.items():
        if len(ps) > 1:
            RIVALS.append(dict(round=rounds, key=key, mode=mode, places=sorted([q[0], q[1]] for q in ps)))


'''

out_path, names = sys.argv[1], sys.argv[2:]
src_path = os.path.join(os.getcwd(), "tools", "bootstrap", "auto_matcher.py")
src = open(src_path, encoding="utf-8").read()


def patch(old, new):
    global src
    assert src.count(old) == 1, f"auto_matcher.py changed: not found exactly once: {old!r}"
    src = src.replace(old, new)


patch('def eliminate():\n', PROBE_SRC + 'def eliminate():\n')
patch('    anchors, linked, order = tu_anchors(), linked_to(), fact_order()\n    C = collections.defaultdict(set)\n',
      '    anchors, linked, order = tu_anchors(), linked_to(), fact_order()\n    SHADOW(anchors, linked, order)\n'
      '    C = collections.defaultdict(set)\n')
patch('            changed |= add(p, key, mode, "eliminate", around)\n',
      '            _n = len(facts)\n'
      '            _c = add(p, key, mode, "eliminate", around)\n'
      '            TRACE.append(dict(round=rounds, n=len(TRACE), module=p[0], addr=p[1], key=key, mode=mode,\n'
      '                              tus=TUINFO(p, tus, anchors), enc=list(enc) if enc else None, linked=p in linked,\n'
      '                              started_with=len(cs), placed=len(facts) > _n, changed=_c))\n'
      '            changed |= _c\n')
# --- AM_FIX: candidate fixes, applied to the in-memory copy only (auto_matcher.py is not changed) ---
#   1  tu_anchors keys an object by (archive family, member) as tu_check already does, not by member name
#      alone: MSL's math.o and libmath.a's math.o, MSL's mem.o and libnnsg3d's mem.o are different objects
#   2  inside_tu: "between sure functions of one object" proves a place only when those functions lie no
#      further apart than the object is long (+ SECTION_SLACK + thunks). Needs 1
#   3  eliminate decides against the facts as they are when the pass starts and in address order: a name
#      that is the single candidate left at several places is a hint at each, never a fact
#   4  (a measurement, not a fix) eliminate never makes a fact: every name it would give becomes a hint
#   5  eliminate: "a sure function calls or points to the place" proves it only when that call or pointer
#      carries the name eliminate is about to give. (Today any library name counts, also a weak one the
#      game has replaced: crt0's call to NitroStartUp, the runtime's call to operator delete[].)
fixes = set(os.environ.get("AM_FIX", "").replace(",", " ").split())
# instrumentation, always on: LINKED_AS[place] = the names sure functions call or point to the place by
patch('    """Places a sure function calls or points to as a library function: proven library code."""\n    out = set()\n',
      '    """Places a sure function calls or points to as a library function: proven library code."""\n    out = set()\n'
      '    LINKED_AS.clear()\n')
patch('                if tm:\n                    out.add((tm, t))\n',
      '                if tm:\n                    out.add((tm, t))\n                    LINKED_AS.setdefault((tm, t), set()).add(tk)\n')
patch("tus=TUINFO(p, tus, anchors), enc=list(enc) if enc else None, linked=p in linked,\n"
      "                              started_with=len(cs)",
      "tus=TUINFO(p, tus, anchors), enc=list(enc) if enc else None, linked=p in linked,\n"
      "                              linked_as=sorted(LINKED_AS.get(p, ())), started_with=len(cs)")
if "5" in fixes:
    patch('        if len(left) == 1 and (tus or enc or p in linked):\n',
          '        if len(left) == 1 and (tus or enc or next(iter(left))[0] in LINKED_AS.get(p, ())):\n')
if "1" in fixes:
    patch('            placed[(place[0], f.obj.member, f.group)][fct["key"]] = (place[1], fct["size"])\n',
          '            placed[(place[0], (arch_base(f.obj.label), f.obj.member), f.group)][fct["key"]] = (place[1], fct["size"])\n')
    patch('        anc = positioned(anchors.get((mn, f.obj.member, f.group), {}), fs)\n',
          '        anc = positioned(anchors.get((mn, (arch_base(f.obj.label), f.obj.member), f.group), {}), fs)\n')
    assert src.count('(f.obj.member, f.group) in tus') == 2  # eliminate and SHADOW
    src = src.replace('(f.obj.member, f.group) in tus', '((arch_base(f.obj.label), f.obj.member), f.group) in tus')
    patch('        if fb is None or fb.obj.member == mem or', '        if fb is None or (arch_base(fb.obj.label), fb.obj.member) == mem or')
if "2" in fixes:
    assert "1" in fixes
    patch('    return {(mem, grp) for (m, mem, grp), anc in anchors.items()\n'
          '            if m == mn and any(x[0] < a for x in anc.values()) and any(x[0] > a for x in anc.values())}\n',
          '    return {(mem, grp) for (m, mem, grp), anc in anchors.items()\n'
          '            if m == mn and any(x[0] < a for x in anc.values()) and any(x[0] > a for x in anc.values())\n'
          '            and max(x[0] + x[1] for x in anc.values()) - min(x[0] for x in anc.values())\n'
          '            <= member_size.get((mem[0], mem[1], grp), 0) + SECTION_SLACK\n'
          '            + thunk_bytes(M[mn], min(x[0] for x in anc.values()), max(x[0] + x[1] for x in anc.values()))}\n')
if "3" in fixes or "4" in fixes:
    patch('    changed = False\n    for p, cs in C.items():\n        tus = inside_tu(p, anchors)\n        enc = enclosure(p, order)\n        left = set()\n',
          '    changed = False\n    CLAIMS = {}\n    for p, cs in sorted(C.items()):\n        tus = inside_tu(p, anchors)\n        enc = enclosure(p, order)\n        left = set()\n')
    patch('            _n = len(facts)\n            _c = add(p, key, mode, "eliminate", around)\n',
          '            _n = len(facts)\n            _c = False\n'
          '            if (p, key) not in refused:\n'
          '                CLAIMS.setdefault((key, mode), []).append((p, around))\n')
    only_hints = "4" in fixes
    patch('            changed |= _c\n    return changed\n',
          '            changed |= _c\n'
          '    for (key, mode), ps in sorted(CLAIMS.items()):\n'
          '        if len(ps) == 1 and not ' + repr(only_hints) + ':\n'
          '            _n = len(facts)\n'
          '            changed |= add(ps[0][0], key, mode, "eliminate", ps[0][1])\n'
          '            if len(facts) > _n:\n'
          '                PLACED.add((ps[0][0], key))\n'
          '        else:\n'
          '            for p, _ in ps:\n'
          '                if p not in facts:\n'
          '                    zip_hints.setdefault(p, set()).add(key)\n'
          '    return changed\n')
watch = set()
for w in os.environ.get("AM_WATCH", "").split(","):
    if ":" in w:
        mn, a = w.split(":")
        watch.add((mn, int(a, 0)))
sys.argv = [src_path, "--json", "build/am.json"]
g = {"__name__": "__main__", "__file__": src_path, "TRACE": [], "RIVALS": [], "WATCHLOG": [], "WATCH": watch,
     "PLACED": set(), "LINKED_AS": {}}
exec(compile(src, src_path, "exec"), g)

facts, cands, lib, M = g["facts"], g["cands"], g["lib"], g["M"]


def place_info(p):
    f = facts.get(p)
    d = M[p[0]].func_at(p[1])
    return dict(module=p[0], addr=p[1], size=d[3] if d else None,
                fact=f and dict(key=f["key"], why=f["why"], label=os.path.basename(f["label"])),
                hints=sorted(g["zip_hints"].get(p, ())), held=g["pending"].get(p, {}).get("key"))


def derived(place):
    """Facts whose source chain leads to place."""
    out, todo = [], [place]
    while todo:
        q = todo.pop()
        for p, f in facts.items():
            if q in f["src"] and f["why"] not in ("eliminate", "zip") and p not in [x[0] for x in out]:
                out.append((p, f))
                todo.append(p)
    return [dict(module=p[0], addr=p[1], key=f["key"], why=f["why"]) for p, f in out]


last = {}
for t in g["TRACE"]:  # the last claim for a place and name (with AM_FIX 3 the fact is made after the loop)
    last[(t["module"], t["addr"], t["key"])] = t
final = []
for p, f in facts.items():
    if f["why"] == "eliminate":
        t = last.get((p[0], p[1], f["key"]), {})
        final.append(dict(module=p[0], addr=p[1], key=f["key"], label=os.path.basename(f["label"]),
                          exact=g["exact_at"](p[0], p[1], f["key"]),
                          places=len(cands.get((f["key"], f["mode"]), ())),
                          tus=t.get("tus"), enc=t.get("enc"), linked=t.get("linked"), round=t.get("round"),
                          linked_as=t.get("linked_as"),
                          derived=derived(p)))
res = dict(seed=os.environ.get("PYTHONHASHSEED"), fixes=sorted(fixes), placed=g["TRACE"], rivals=g["RIVALS"], watch=g["WATCHLOG"],
           final=final, cands={})
for name in names:
    for (key, mode), places in cands.items():
        if key == name:
            res["cands"][f"{key} {mode}"] = [place_info(p) for p in sorted(places)]
json.dump(res, open(out_path, "w"), indent=1)
print(f"probe: {len(g['TRACE'])} eliminate claims, {len(final)} eliminate facts at the end, "
      f"{len(g['RIVALS'])} rival sets, {len(g['WATCHLOG'])} watch records")
