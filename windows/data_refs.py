"""Check what the rest of the ROM refers to in a complete unit's data, after a link (build/arm9.o.xMAP).

    python windows/data_refs.py <unit.o name> <lo> <hi> [<lo> <hi> ...]       report
    python windows/data_refs.py ... --write                                    also fix relocs.txt / symbols.txt
    python windows/data_refs.py --ov 2 <unit.o name> <lo> <hi> ...            a unit of overlay 2 (references
                                                                               written module:overlay(2))

Code outside the unit (gap objects, ITCM, overlays) reaches the unit's data by the names in symbols.txt. The link
drops data nothing refers to, so an item only outside code uses disappears unless symbols.txt names it as the
object does; and a reference into the middle of an item (a vtable + 8, + 0xc with a virtual base) must be written
`to:<item start> add:<offset>` with the item's name at its start. For each relocation from outside lo..hi (the
unit's data ranges, given as pairs) to an address in them, this prints the linked item there (from the map,
demangled) and whether the reference is at its start. --write rewrites references into the middle of an item as
`add:` (and drops the placeholder symbol there); names are left to you (extern_names.py does code), except that a
placeholder at the start of a plain class's vtable ("virtual table for Unk_x") becomes _ZTV<n>Unk_x.
"""
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "windows"))
import match  # noqa: E402
match.take_overlay_arg()
CFG = match.cfg_dir()   # dsd-config/arm9, or the overlay's folder with --ov
MODULE = "main" if match.OVERLAY is None else rf"overlay\({match.OVERLAY}\)"


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    write = "--write" in sys.argv
    unit = args[0]
    ranges = [(int(args[i], 16), int(args[i + 1], 16)) for i in range(1, len(args), 2)]
    inside = lambda a: any(lo <= a < hi for lo, hi in ranges)  # noqa: E731
    items = []
    for ln in (ROOT / "build/arm9.o.xMAP").read_text(encoding="latin-1").splitlines():
        m = re.match(r"\s+([0-9A-F]{8}) ([0-9A-F]{8}) \.(?:data|rodata|bss|sdata|sbss)\s+(.*?)\t\((\S+?)\s*\)", ln)
        if m and m.group(4) == unit and int(m.group(2), 16):
            items.append((int(m.group(1), 16), int(m.group(2), 16), m.group(3)))
    items.sort()

    def item_at(a):
        for s, n, name in items:
            if s <= a < s + n:
                return s, n, name
        return None

    names = {}
    sym = CFG / "symbols.txt"
    stext = sym.read_text(encoding="latin-1")
    for m in re.finditer(r"^(\S+) kind:\S+ addr:0x([0-9a-f]+)", stext, re.M):
        names.setdefault(int(m.group(2), 16), m.group(1))
    text_lo = None
    for m in re.finditer(r"^(\S+\.o):\n((?:    .*\n)+)", (CFG / "delinks.txt").read_text(encoding="latin-1"), re.M):
        if Path(m.group(1)).name == unit:
            t = re.search(r"\.text\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", m.group(2))
            text_lo = (int(t.group(1), 16), int(t.group(2), 16)) if t else None
    fixes = []
    arm9 = ROOT / "dsd-config/arm9"
    # with --ov: the main module's, ITCM's and DTCM's relocations and the overlay's own (overlays share addresses)
    files = [arm9 / "relocs.txt"] + sorted(arm9.glob("*/relocs.txt")) + (
        sorted((arm9 / "overlays").glob("*/relocs.txt")) if match.OVERLAY is None else [CFG / "relocs.txt"])
    for f in files:
        main_mod = f.parent == CFG
        for ln in f.read_text(encoding="latin-1").splitlines():
            m = re.match(r"from:0x([0-9a-f]+) kind:\S+ to:0x([0-9a-f]+)(?: add:0x([0-9a-f]+))? module:" + MODULE + "$", ln)
            if not m:
                continue
            fr, to = int(m.group(1), 16), int(m.group(2), 16)
            if main_mod and text_lo and text_lo[0] <= fr < text_lo[1] or not inside(to) or m.group(3):
                continue
            it = item_at(to)
            where = f"{f.parent.name}:{fr:08x}"
            if it is None:
                print(f"  {where} -> {to:08x} {names.get(to, '?')}: no item of {unit} there (dropped?)")
            elif it[0] == to:
                print(f"  {where} -> {to:08x} {names.get(to, '?')}: start of '{it[2]}'")
            else:
                print(f"  {where} -> {to:08x} {names.get(to, '?')}: '{it[2]}' + 0x{to - it[0]:x}")
                fixes.append((f, ln, it[0], to - it[0], it[2]))
    if write and fixes:
        by_file = {}
        for f, ln, s, off, name in fixes:
            by_file.setdefault(f, []).append((ln, s, off))
            mm = re.match(r"virtual table for (Unk_\w+)$", name)
            if mm and re.match(r"^(data|func)_", names.get(s, "data_")):
                new = f"_ZTV{len(mm.group(1))}{mm.group(1)}"
                stext = re.sub(rf"^\S+ (kind:\S+ addr:0x{s:08x})", lambda x: f"{new} {x.group(1)}", stext, flags=re.M)
                if not re.search(rf"addr:0x{s:08x}", stext):
                    print(f"  (no symbol at {s:08x}: add one named {new})")
            stext = re.sub(rf"^data_{s + off:08x} kind:\S+ addr:0x{s + off:08x}\n", "", stext, flags=re.M)
        for f, lst in by_file.items():
            t = f.read_text(encoding="latin-1")
            for ln, s, off in lst:
                t = t.replace(ln, re.sub(r"to:0x[0-9a-f]+", f"to:0x{s:08x} add:0x{off:x}", ln, count=1))
            f.write_text(t, encoding="latin-1", newline="\n")
        sym.write_text(stext, encoding="latin-1", newline="\n")
        print("written")


main()
