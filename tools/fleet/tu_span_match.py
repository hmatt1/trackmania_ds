#!/usr/bin/env python3
"""Which releases' build of an object has its code at a ROM address, whatever dsd's function bounds are?

  python tools/fleet/tu_span_match.py <game folder> <manifest name> <module> <address> <releases folder> <archive name> <member>

For every archive of that name under the releases folder: each function symbol of the member is laid at the
address (and, for objects with several functions, at the address its offset from the object's first
function gives) and its masked bytes are compared with the ROM's, as the matcher compares them. Prints per
release: functions equal / functions, and the symbols with their sizes. Read-only.
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, elf, manifest = S.am, S.elf, S.manifest


def main():
    game, man, mn, addr, root, arch, mem = sys.argv[1:8]
    game, addr, root = Path(game), int(addr, 16), Path(root)
    am.ROOT = game
    m = {x.name: x for x in am.load_modules(manifest.load(game / man))}[mn]
    for p in sorted(root.rglob(arch)):
        for obj in elf.read_objects(p):
            if obj.member != mem:
                continue
            lib = am.Library([])
            lib.add(obj)
            fs = sorted(lib.funcs, key=lambda f: (f.group, f.obj_off))
            if not fs:
                print(f"{p.relative_to(root).parts[0]:<32} no function symbols")
                continue
            base = fs[0].obj_off
            eq = [S.rom_body(m, addr + f.obj_off - base, f.mode, len(f.code)) == S.selfmask(f.mode, f.body) for f in fs]
            print(f"{p.relative_to(root).parts[0]:<32} {sum(eq)}/{len(fs)} equal   "
                  + " ".join(f"{f.name}({len(f.code):#x}){'=' if e else '!'}" for f, e in zip(fs, eq)))


main()
