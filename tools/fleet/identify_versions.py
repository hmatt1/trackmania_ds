#!/usr/bin/env python3
"""Print, for each DS ROM under a folder, every version that can be read from the ROM: one table per ROM.

    python tools/fleet/identify_versions.py <folder> [--coll DIR] [--detail] [--tsv] [--starts auto|on|off] [--cache DIR]

    <folder>    searched recursively for *.nds, *.srl, *.dsi and *.ids (a single ROM file works too)
    --coll      the folder holding cw_slim and the other *_slim folders (default: the one beside this project)
    --detail    the libraries of each product with their builds and hits, and the tie lines
    --tsv       tab-separated, one row per ROM

    SDK           the version word of the SDK's startup code (rom_sdk.py). Exact.
    CodeWarrior   the releases whose libraries fit the code in the ROM (rom_cw.py). The libraries' release,
                  not the compiler build.
    NitroSystem   the same for NitroSystem, and one line for every other product of the *_slim folders the
    and others    ROM holds code of (rom_mw.py). A product the ROM names in a tag has the tag beside it.
    other tags    the "[SDK+...]" strings of the ROM that belong to no product held

The ROM is unpacked and searched once for all of them. How to read a verdict ("2 candidates", "none fits",
"holds 3 of the 5 libraries found") is in rom_cw.md and rom_mw.md. Needs this project and the *_slim
folders; nothing is set up per ROM.
"""
import argparse
import collections
import struct
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import rom_cw as R  # noqa: E402
import rom_mw as M  # noqa: E402
import rom_sdk  # noqa: E402


def line(r):
    """One product in one line: the verdict, then the tag if the ROM has one."""
    s = r["text"] + (f"   ({r['note']})" if r["note"] else "") + ("   (WEAK: no tag, a small part of the library)" if r["weak"] else "")
    if r["tags"]:
        s += "   [" + M.tag_text(r, None) + "]"
    return s


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("folder", type=Path)
    ap.add_argument("--coll", type=Path, default=fleet.ROOT.parent)
    ap.add_argument("--cache", type=Path, default=fleet.ROOT.parent / "fleet/_shared/mw_cache", help="parsed archives (shared with the fleet)")
    ap.add_argument("--min-hits", type=int, default=M.MIN_HITS)
    ap.add_argument("--detail", action="store_true")
    ap.add_argument("--tsv", action="store_true")
    ap.add_argument("--starts", choices=["auto", "on", "off"], default="auto")
    a = ap.parse_args()
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    files = [a.folder] if a.folder.is_file() else sorted(p for p in a.folder.rglob("*") if p.suffix.lower() in R.EXTS and p.is_file())
    t0 = time.time()
    prods = M.products(a.coll, cw=True)
    if not prods:
        sys.exit(f"no releases of any product under {a.coll} (give --coll)")
    anchors, n_bodies, n_without = M.load(prods, a.cache)
    carriers = M.tag_carriers(a.coll, a.cache)
    print(f"# {len(prods)} products, {sum(len(p.roots) for p in prods)} releases under {a.coll}: {n_bodies} different library functions, "
          f"{n_without} without an anchor (not looked for); {time.time() - t0:.0f} s", file=sys.stderr)
    if a.tsv:
        print("\t".join(["game_code", "title", "sdk", "codewarrior", "nitrosystem", "middleware", "other_tags", "path", "note"]))
    tally = collections.Counter()
    for path in files:
        try:
            sdk = rom_sdk.read(path)[0] or "?"
            rom = M.scan(path, anchors, prods, a.cache, carriers, a.starts, a.min_hits)
        except (ValueError, OSError, struct.error) as e:
            print("\t".join([""] * 7 + [str(path), str(e)]) if a.tsv else f"?    {path}   ({e})")
            continue
        shown = {n: r for n, r in rom["products"].items() if r["reported"] and (r["libs"] or r["tags"])}
        loose = sorted(t for t in rom["tags"] if not M.tag_product(t) or M.tag_product(t) not in rom["products"])
        for n in shown:
            tally[n] += 1
        if a.tsv:
            cw, nns = shown.get("CodeWarrior"), shown.get("NitroSystem")
            print("\t".join([rom["code"], rom["title"], sdk, line(cw) if cw else "", line(nns) if nns else "",
                             " ;; ".join(f"{n}: {line(r)}" for n, r in shown.items() if n not in ("CodeWarrior", "NitroSystem")),
                             " ".join(loose), str(path), ""]))
            continue
        print(f"{rom['code']:<4} {rom['title']:<12} {path}")
        print(f"   {'SDK':<13} {sdk}")
        for n, r in shown.items():
            print(f"   {n:<13} {line(r)}")
            if a.detail:
                if r["libs"]:
                    print(f"{'':17}{M.lib_text(r)}; {r['strong']} strong hits")
                for x, y, t, _, _ in r["ties"]:
                    print(f"{'':17}tie {x} / {y}: {t}")
        if loose:
            print(f"   {'other tags':<13} {' '.join(loose)}")
    if not a.tsv:
        print(f"\n{len(files)} ROMs; found in: " + ", ".join(f"{k} {n}" for k, n in tally.items()) + f"   ({time.time() - t0:.0f} s)")


if __name__ == "__main__":
    main()
