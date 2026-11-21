#!/usr/bin/env python3
"""In which order does each release hold the functions of one object? (For objects the ROM has reversed.)

  python tools/fleet/tu_releases.py <folder> <archive name> <member> [function ...]

Walks <folder> for archives of that name, reads the member and prints, per distinct order, the function
names in file order (only the functions given, when given), their section indices, and the archives that
have it so. Read-only.
"""
import collections, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, elf = S.am, S.elf


def main():
    root, arch, mem, want = Path(sys.argv[1]), sys.argv[2], sys.argv[3], set(sys.argv[4:])
    seen = collections.defaultdict(list)
    for p in sorted(root.rglob(arch)):
        for obj in elf.read_objects(p):
            if obj.member != mem:
                continue
            lib = am.Library([])
            lib.add(obj)
            fs = sorted(lib.funcs, key=lambda f: (f.group, f.obj_off))
            key = tuple((f.name, f.sym.shndx, len(f.code), f.mode) for f in fs if not want or f.name in want)
            seen[key].append(p.relative_to(root).as_posix())
    for key, paths in seen.items():
        print(f"{len(paths)} archives, e.g. {paths[0]}" + (f" ... {paths[-1]}" if len(paths) > 1 else ""))
        for name, sh, n, mode in key:
            print(f"    section {sh:<3} {n:#6x} {mode:<5} {name}")
    if not seen:
        print("no such member found")


main()
