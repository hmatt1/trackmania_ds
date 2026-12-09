"""Give the outside things a complete unit refers to the names its object uses.

    python windows/extern_names.py <obj.o>            dry run: the renames symbols.txt needs
    python windows/extern_names.py <obj.o> --write

A unit's object calls other files' functions and reads their data by its own names (C++ names, a class's static
member, ...), while symbols.txt still has dsd's placeholders (func_<addr>, data_<addr>) for them, so the link fails
with "Undefined". For each object function whose name symbols.txt already has (add_unit.py gave the unit's own
functions their names), each relocation in it is matched with the ROM's relocation at the same place in relocs.txt
(main, ITCM, DTCM or an overlay); the target's placeholder in that module's symbols.txt takes the object's name. A
name that would go to two different addresses, or a target that already has another real name, is reported, not
renamed.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = match.ROOT
CFG = ROOT / "dsd-config/arm9"
PLACEHOLDER = re.compile(r"^(func|data)_(ov\d+_)?[0-9a-f]{8}$")


def sym_files():
    yield "main", CFG / "symbols.txt"
    for sub in ("itcm", "dtcm"):
        yield sub, CFG / sub / "symbols.txt"
    for d in sorted((CFG / "overlays").glob("ov*")):
        yield d.name, d / "symbols.txt"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    write = "--write" in sys.argv
    obj = args[0]
    by_name, names_at = {}, defaultdict(dict)
    for mod, f in sym_files():
        for ln in f.read_text(encoding="latin-1").splitlines():
            m = re.match(r"(\S+) kind:\S+ addr:0x([0-9a-f]+)", ln)
            if m:
                a = int(m.group(2), 16)
                by_name.setdefault(m.group(1), (mod, a))
                names_at[mod].setdefault(a, m.group(1))
    relocs = {}
    for mod, f in sym_files():
        rf = f.parent / "relocs.txt"
        if rf.exists():
            for ln in rf.read_text(encoding="latin-1").splitlines():
                m = re.match(r"from:0x([0-9a-f]+) kind:\S+ to:0x([0-9a-f]+)(?: add:(\S+))? module:(\w+)(?:\((\d+)\))?", ln)
                if m:
                    # module:overlay(2) is the symbols of overlays/ov002
                    tmod = f"ov{int(m.group(5)):03d}" if m.group(5) else m.group(4)
                    relocs[(mod, int(m.group(1), 16))] = (tmod, int(m.group(2), 16), m.group(3))
    defined = {f["name"] for f in match.obj_functions(obj)}
    undefined = match.obj_undefined(obj)
    want = defaultdict(set)
    for f in match.obj_functions(obj):
        if f["name"] not in by_name:
            continue
        mod, addr = by_name[f["name"]]
        for off, sym in f.get("rel", {}).items():
            if sym not in undefined or sym in by_name and not PLACEHOLDER.match(sym):
                continue
            r = relocs.get((mod, addr + off))
            if r and not r[2]:
                want[sym].add((r[0], r[1] & ~1 if r[0] in ("main", "itcm") or r[0].startswith("ov") else r[1]))
    renames = []
    for sym, targets in sorted(want.items()):
        if sym in by_name:
            continue
        if len(targets) != 1:
            print(f"  ?? {sym}: several targets {sorted(targets)}")
            continue
        mod, a = next(iter(targets))
        cur = names_at[mod].get(a)
        if cur is None:
            print(f"  ?? {sym}: no symbol at {mod} 0x{a:08x}")
        elif not PLACEHOLDER.match(cur):
            print(f"  ?? {sym}: {mod} 0x{a:08x} is already {cur}")
        else:
            renames.append((mod, a, cur, sym))
            print(f"  {mod} 0x{a:08x} {cur} -> {sym}")
    if write and renames:
        files = dict(sym_files())
        for mod in {r[0] for r in renames}:
            p = files[mod]
            t = p.read_text(encoding="latin-1")
            for m2, a, cur, sym in renames:
                if m2 == mod:
                    t = re.sub(rf"^{re.escape(cur)} (kind:\S+ addr:0x{a:08x})", lambda mm: f"{sym} {mm.group(1)}", t, flags=re.M)
            p.write_text(t, encoding="latin-1", newline="\n")
        print("written")
    elif not write:
        print("dry run; --write to change dsd-config")


main()
