#!/usr/bin/env python3
"""In which modules of a ROM do an archive's strong hits lie? (select_mw.py's own hit test.)

  python tools/fleet/hits_where.py <game folder> <archive> [<archive> ...]

Per archive: the ROM functions of 32 bytes or more whose masked bytes the archive holds under one name,
counted per module (main, ITCM, overlay n) and mode, with the lowest and highest address. Read-only.
"""
import collections
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S


def main():
    game = Path(sys.argv[1])
    S.am.ROOT = game
    mods = S.am.load_modules(S.manifest.load(game / "manifest.A.toml"))
    for a in sys.argv[2:]:
        tab = S.archive_table(Path(a), game.parent / "_shared" / "mw_cache")
        per = collections.defaultdict(list)
        for m in mods:
            for addr, _, mode, size in m.funcs:
                if size >= S.STRONG_SIZE and m.contains(addr):
                    b = S.rom_body(m, addr, mode, size)
                    if b is not None and (mode, b) in tab:
                        per[(m.name, mode)].append(addr)
        print(a)
        for (name, mode), ads in sorted(per.items()):
            print(f"  {name:14s} {mode:5s} {len(ads):4d} functions   {min(ads):#010x} .. {max(ads):#010x}")


main()
