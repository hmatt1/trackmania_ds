#!/usr/bin/env python3
"""Which sure functions of a log call or point to a ROM address, and under what library name. Read-only.

  python tools/fleet/who_links.py <game folder> <manifest name> <automatcher_log.toml> <addr> [addr ...]

The eliminate rule takes a place as "proven library code" when a sure function's relocation lands on it
(linked_to in auto_matcher.py), whatever name that relocation carries. This lists those relocations.
"""
import sys, tomllib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, elf, manifest = S.am, S.elf, S.manifest


def main():
    game, man, log_path = Path(sys.argv[1]), sys.argv[2], sys.argv[3]
    want = {int(a, 0) for a in sys.argv[4:]}
    am.ROOT = game
    data = manifest.load(game / man)
    mods = {m.name: m for m in am.load_modules(data)}
    lib = am.Library([d for ds in manifest.prebuilt_dirs(data, game).values() for d in ds])
    by = {}
    for f in lib.funcs:
        by[(Path(f.obj.label.split("(")[0]).name + "(" + f.obj.label.partition("(")[2], f.key)] = f
    log = tomllib.load(open(log_path, "rb"))
    for c in log["candidate"]:
        if c["band"] != "sure" or not c["objs"] or c["module"] not in mods:
            continue
        lab = c["objs"][0]
        f = by.get((Path(lab.split("(")[0]).name + "(" + lab.partition("(")[2], c["key"]))
        if f is None:
            continue
        m = mods[c["module"]]
        for off, r in f.relocs:
            tk = am.sym_key(f.obj, r.symbol)
            if r.type in elf.BRANCH_RELOCS:
                t, kind = am.branch_target(m, c["addr"] + off, f.mode), "calls"
            elif r.type == elf.R_ARM_ABS32:
                w = am.rom_word(m, c["addr"] + off)
                t, kind = (None if w is None else (w - r.addend) & ~1), "points to"
            else:
                continue
            if t is not None and (t & ~1) in want:
                weak = any(x.sym.bind in (2, 14) for x in lib.by_key.get(tk, ()))
                print(f"{c['module']} {c['addr']:#010x} {c['key']} ({c['why']}, {Path(lab).name}) +{off:#x} {kind} "
                      f"{t:#010x} as {tk}{'' if tk in lib.by_key else ' (no loaded library defines it)'}{' (weak)' if weak else ''}")


main()
