#!/usr/bin/env python3
"""Where in the ROM the strong hits of two builds of one NitroSystem library lie, and in which object
files. Read-only. Answers whether a game links both builds of a library.

  python tools/fleet/nns_where.py <game folder> <archive 1> <archive 2>

Prints every ROM function (32 bytes or more) whose masked bytes equal a function of either archive, in
address order: address, mode, size, and per archive the object member and name (a body an archive holds
under several names is skipped, as in select_mw.py).
"""
import collections, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, elf, manifest = S.am, S.elf, S.manifest


def table(path):
    lib = am.Library([])
    for obj in elf.read_objects(path):
        lib.add(obj)
    names = collections.defaultdict(set)
    for f in lib.funcs:
        if len(f.code) >= S.STRONG_SIZE:
            names[(f.mode, S.selfmask(f.mode, f.body))].add((f.obj.member, f.name))
    return {k: next(iter(v)) for k, v in names.items() if len({n for _, n in v}) == 1}


def main():
    game, a1, a2 = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    t1, t2 = table(a1), table(a2)
    am.ROOT = game
    data = manifest.load(game / "manifest.A.toml")
    n = collections.Counter()
    print(f"{'module':<7} {'addr':<10} {'mode':<5} {'size':>5}  {a1.name:<44} {a2.name}")
    for m in am.load_modules(data):
        for addr, _, mode, size in m.funcs:
            if size < S.STRONG_SIZE or not m.contains(addr):
                continue
            b = S.rom_body(m, addr, mode, size)
            h1, h2 = t1.get((mode, b)), t2.get((mode, b))
            if h1 or h2:
                n["both" if h1 and h2 else "only 1" if h1 else "only 2"] += 1
                print(f"{m.name:<7} {addr:#010x} {mode:<5} {size:#5x}  {('%s %s' % h1 if h1 else '-'):<44} {'%s %s' % h2 if h2 else '-'}")
    print(dict(n))


main()
