"""Add a complete game unit to dsd-config and give its functions the object's names.

    python windows/add_unit.py <src.cpp> <text lo> <text hi> [.data lo hi] [.bss lo hi]   dry run: what would change
    python windows/add_unit.py ... --write
    python windows/add_unit.py ... --rename-only [--write]   a unit already in delinks.txt: only the names
    python windows/add_unit.py --ov 2 src/unk_ov002_0210xxxx.cpp ...   a unit of overlay 2: its delinks.txt and symbols.txt

The object is compiled with windows/match.py; each ROM function in lo..hi takes the name of the object's function
with the same bytes (relocated words aside). When several have them: the name symbols.txt already has, else the one
whose relocations name the ROM's targets (relocs.txt). A ROM function no object function matches stops it. The unit goes into delinks.txt before the first unit that starts after it (at the end when there is none, as in an
overlay's delinks.txt with no units yet).
"""
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = match.ROOT
match.take_overlay_arg()
CFG = match.cfg_dir()


def main():
    args = [a for a in sys.argv[1:] if a not in ("--write", "--rename-only")]
    write = "--write" in sys.argv
    rename_only = "--rename-only" in sys.argv
    src, lo, hi = args[0], int(args[1], 16), int(args[2], 16)
    sections = [(".text", lo, hi)]
    rest = args[3:]
    while rest:
        sections.append((rest[0], int(rest[1], 16), int(rest[2], 16)))
        rest = rest[3:]

    obj, _ = match.compile_(ROOT / src, ROOT / "build/match")
    rom_bytes, funcs = match.rom(), match.obj_functions(obj)
    # names the object's own code and data refer to (a vtable's D1, a called C1): of identical copies such as D1 and
    # D2, the linker keeps the referenced one
    used = match.obj_referenced(obj)
    renames = {}
    # twice: the second time the ROM's call targets already carry the names the first pass gave them, so a copy
    # that calls the renamed function wins over one with the same bytes that calls another
    for _ in range(2):
        cache = match.rom_relocs.__defaults__[0]
        if renames and cache:
            by_old = {old: new for old, new in renames.values()}
            for k, v in list(cache.items()):
                cache[k] = by_old.get(v, v)
        taken = set()  # a name goes to one address: of copies with the same bytes, the next takes another
        for a, size, name, _ in match.rom_functions(lo, hi):
            hits = [f for f in funcs if f["size"] == size and not match.bad_bytes(rom_bytes, f, a, size)]
            if not hits:
                sys.exit(f"{a:#010x} {name}: no function of the object has its bytes")
            hits = [f for f in hits if f["name"] in used] or hits
            hits = [f for f in hits if f["name"] not in taken] or hits
            new = match.best_hit(hits, a, size, name)["name"]
            taken.add(new)
            if new != name:
                renames[a] = (name, new)
    for a, (old, new) in sorted(renames.items()):
        print(f"  {a:#010x} {old} -> {new}")

    if rename_only:
        if write:
            rename_symbols(renames)
            print("written")
        else:
            print("dry run; --write to change dsd-config")
        return

    unit = "src/" + Path(src).stem + ".o"
    block = [f"{unit}:", "    complete"] + [f"    {s:<11} start:{l:#010x} end:{h:#010x}" for s, l, h in sections]
    d = CFG / "delinks.txt"
    text = d.read_text(encoding="latin-1")
    nl = "\r\n" if "\r\n" in text else "\n"
    if f"{unit}:" in text:
        sys.exit(f"{unit} is already in delinks.txt")
    lines = text.split(nl)
    # the first unit header whose first .text starts after hi
    at = None
    for i, ln in enumerate(lines):
        if ln and not ln[0].isspace() and ln.endswith(":"):
            for nxt in lines[i + 1:i + 8]:
                m = re.match(r"\s+\.text\s+start:0x([0-9a-f]+)", nxt)
                if m:
                    if int(m.group(1), 16) >= hi and at is None and i > 0:
                        at = i
                    break
    if at is None:
        # no unit after it: at the end, after the last line that is not empty
        at = len(lines)
        while at and not lines[at - 1].strip():
            at -= 1
        block = [""] + block
        tail = []
        print(f"  {CFG.relative_to(ROOT) / 'delinks.txt'}: {unit} at the end")
    else:
        tail = [""]
        print(f"  {CFG.relative_to(ROOT) / 'delinks.txt'}: {unit} before line {at + 1}: {lines[at]}")
    if not write:
        print("dry run; --write to change dsd-config")
        return
    lines[at:at] = block + tail
    d.write_text(nl.join(lines), encoding="latin-1", newline="")
    rename_symbols(renames)
    print("written")


def rename_symbols(renames):
    p = CFG / "symbols.txt"
    sym = p.read_text(encoding="latin-1").splitlines(keepends=True)
    for i, ln in enumerate(sym):
        m = re.match(r"(\S+)( kind:.* addr:0x([0-9a-f]+).*)", ln)
        if m and int(m.group(3), 16) in renames and m.group(1) == renames[int(m.group(3), 16)][0]:
            sym[i] = renames[int(m.group(3), 16)][1] + ln[len(m.group(1)):]
    p.write_text("".join(sym), encoding="latin-1", newline="")


if __name__ == "__main__":
    main()
