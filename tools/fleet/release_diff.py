#!/usr/bin/env python3
"""Which functions make one release of a library beat another for a game? (select_mw.py's own hit test.)

  python tools/fleet/release_diff.py <game folder> <releases folder> <archive name> <release> <release> [...]

For each named release (a folder of cw_slim or nitrosystem_slim): the archive of that name anywhere under
it, its strong hits in the game's ROM (functions of 32 bytes or more whose masked bytes a ROM function of
the same size has). Prints the count per release and, per pair of neighbours in the list, the names hit in
one and not the other. A function whose bytes changed between the releases shows on both sides. Read-only.
"""
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S


def main():
    game, root, arch, rels = Path(sys.argv[1]), Path(sys.argv[2]), sys.argv[3], sys.argv[4:]
    idx = S.rom_index(game)
    hits = {}
    for rel in rels:
        ps = sorted((root / rel).rglob(arch))
        if not ps:
            print(f"{rel}: no {arch}")
            continue
        strong, _ = S.archive_hits(ps[0], idx)
        hits[rel] = {(n, len(b)) for n, _, b in strong}
        print(f"{rel}: {len(strong)} strong hits   ({ps[0].relative_to(root).as_posix()})")
    names = list(hits)
    for a, b in zip(names, names[1:]):
        print(f"only {a}: {sorted(n for n, _ in hits[a] - hits[b])}")
        print(f"only {b}: {sorted(n for n, _ in hits[b] - hits[a])}")


main()
