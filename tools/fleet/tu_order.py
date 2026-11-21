#!/usr/bin/env python3
"""Show the objects whose functions tu_check dropped as a tie: the ROM's layout against the library's.

  python tools/fleet/tu_order.py <game folder> <manifest name> <am.json> [member ...]

For each object named in a "tie in the window/order of <member>" drop of the run (or the members given):
  ROM      the dsd functions from the first to the last address the run had named for that object, with
           the name the run had given (dropped ones marked "tie"/"outside", sure ones "sure") and, for
           every function, the functions of the object whose masked bytes equal the ROM's there
  library  each loaded build of the object that holds one of the names: its functions in file order
Read-only; does not run the matcher.
"""
import collections, json, re, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, manifest = S.am, S.manifest


def main():
    game, man, js, want = Path(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4:]
    am.ROOT = game
    data = manifest.load(game / man)
    mods = {m.name: m for m in am.load_modules(data)}
    lib = am.Library([d for ds in manifest.prebuilt_dirs(data, game).values() for d in ds])
    j = json.load(open(js))
    state = {}  # (module, addr) -> (name, state)
    for s in j["sure"]:
        state[(s[0], s[1])] = (s[2], "sure " + s[3])
    members = collections.defaultdict(set)  # member -> {(module, addr, key)}
    for mn, a, k, why, r in j["dropped"]:
        x = re.search(r"(tie in|outside) the window/order of (\S+)", r)
        if x:
            state.setdefault((mn, a), (k, f"{x.group(1).split()[0]} {why}"))
            if x.group(1) == "tie in":
                members[x.group(2)].add((mn, a, k))
    for mem in sorted(members):
        if want and mem not in want:
            continue
        keys = {k for _, _, k in members[mem]}
        labels = sorted({f.obj.label for k in keys for f in lib.by_key.get(k, ()) if f.obj.member == mem})
        okeys = {f.key for lab in labels for f in lib.funcs if f.obj.label == lab}
        print(f"\n=== {mem}")
        for mn in sorted({m for m, _, _ in members[mem]}):
            m = mods[mn]
            addrs = [a for (m2, a), (k, _) in state.items() if m2 == mn and k in okeys]
            lo, hi = min(addrs), max(addrs)
            print(f"  ROM {mn} {lo:#010x}-{hi:#010x}")
            for addr, _, mode, size in m.funcs:
                if not lo <= addr <= hi:
                    continue
                code = m.code[addr - m.base:addr - m.base + size]
                eq = set()
                for lab in labels:
                    for f in lib.funcs:
                        if f.obj.label == lab and f.mode == mode and len(f.code) == size:
                            if S.rom_body(m, addr, mode, size) == S.selfmask(mode, f.body):
                                eq.add(f.key)
                k, st = state.get((mn, addr), ("", ""))
                print(f"    {addr:#010x} {size:#6x} {mode:<5} {st:<15} {k:<40} bytes of: {' '.join(sorted(eq)) or '-'}")
            del code
        for lab in labels:
            groups = sorted({g for (l2, g) in lib.by_group if l2 == lab})
            for g in groups:
                print(f"  library {lab.replace(chr(92), '/').split('/vendor/')[-1]} {g} size {lib.group_size[(lab, g)]:#x}")
                for f in lib.by_group[(lab, g)]:
                    print(f"    +{f.obj_off:#06x} {len(f.code):#6x} {f.mode:<5} {f.key}{'   <- tie' if f.key in keys else ''}")


main()
