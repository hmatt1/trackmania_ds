"""python windows/source_units.py [--write]: the library objects built from our own sources that the matcher does not
place, linked from their archives so that `ninja check` tests them.

Such an object (Lua's lmathlib.c, rewritten from the game's code on 2026-11-22) has data and static functions. The
auto matcher finds its functions in the rebuilt archive, but apply_matches.py gives every unit .text only and links no
object with data from its archive. So each one is listed here, with every section it has in the ROM and the names of
its symbols the matcher does not give, and this puts it in place. A unit dsd-config has under the same name (the
matcher's .text-only one) is replaced.

  (no option)  shows what --write would do
  --write      in dsd-config/arm9: renames dsd's default names at the listed addresses (symbols.txt) and writes the
               unit, marked complete (delinks.txt); in build/: adds the object to matched_link.toml (the linker's keep
               list, tools/bootstrap/lcf_keep.py) and copies it out of its archive to build/<unit>, where dsd links it

Run it after apply_matches.py --write (it is in README's from-scratch sequence). apply_matches.py keeps the
matched_link.toml rows of complete units its log does not place, so a later apply on the config as it is keeps them.
Check what an object should be with the match script of its source, then `ninja` and `ninja check`.
"""
import os
import re
import sys
import tomllib
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
sys.path.insert(0, str(ROOT / "tools" / "bootstrap"))
sys.dont_write_bytecode = True
import extract_member  # noqa: E402

DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$")

UNITS = [
    dict(
        module="main",
        unit="lib/Lua/liblua/tm_number.o",
        archive="src/vendor/lua/liblua.a",
        member="tm_number.o",
        library="liblua",
        # the game's own file (src/vendor/lua/src/tm_number.c); .data: "-%d." and "%d." (to lvm.o's strings)
        sections=[(".text", 0x0203b6e8, 0x0203b7d8), (".data", 0x020dcd30, 0x020dcd3c)],
        names={
            0x0203b6e8: "game_number2str",   # names ours; the matcher only lists them as alternatives
            0x0203b758: "game_str2number",
        },
    ),
    dict(
        module="main",
        unit="lib/Lua/liblua/lbaselib.o",
        archive="src/vendor/lua/liblua.a",
        member="lbaselib.o",
        library="liblua",
        # .rodata: co_funcs and base_funcs; .data: the string pool (to the next symbol)
        sections=[(".text", 0x02036f3c, 0x02037aec), (".rodata", 0x020d9e18, 0x020d9f00),
                  (".data", 0x020dc450, 0x020dc7e8)],
        names={
            0x02037a6c: "luaB_print",        # the game's print writes nothing (lbaselib.c, TM)
        },
    ),
    dict(
        module="main",
        unit="lib/Lua/liblua/lmathlib.o",
        archive="src/vendor/lua/liblua.a",
        member="lmathlib.o",
        library="liblua",
        # the object's sections in the ROM (each ends where the next symbol starts)
        sections=[(".text", 0x0203ce30, 0x0203cfe0), (".rodata", 0x020da0d4, 0x020da114),
                  (".data", 0x020dce08, 0x020dce30), (".bss", 0x020f35c4, 0x020f35cc)],
        names={
            0x0203ce30: "luaopen_math",
            0x0203ce90: "math_rad",
            0x0203ced0: "math_deg",
            0x0203cf10: "math_sqrt",
            0x0203cf2c: "math_mod",
            0x0203cf58: "math_cos",
            0x0203cf90: "math_sin",
            0x0203cfc4: "math_abs",
            0x020d438c: "FX_SinCosTable_",   # NitroSDK's sine and cosine table (fx_sincos), which the object reads
            0x020f35c4: "deg_per_rad",       # the object's two statics (names ours)
            0x020f35c8: "rad_per_deg",
        },
    ),
]

SYMBOLS = {"main": ROOT / "dsd-config/arm9/symbols.txt"}
DELINKS = {"main": ROOT / "dsd-config/arm9/delinks.txt"}
LINK = ROOT / "build/matched_link.toml"


def read_lines(path):
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    return raw.split(nl), nl


def rename(u, write):
    path = SYMBOLS[u["module"]]
    lines, nl = read_lines(path)
    used = {ln.split()[0] for ln in lines if ln.strip()}
    changed = 0
    for addr, name in sorted(u["names"].items()):
        hits = [i for i, ln in enumerate(lines) if re.search(rf"\baddr:0x{addr:08x}\b", ln) and "kind:label" not in ln]
        cur = [lines[i].split()[0] for i in hits]
        if name in cur:
            continue
        target = [i for i in hits if DEFAULT.match(lines[i].split()[0])]
        if len(target) != 1 or name in used:
            print(f"  {addr:#010x} {name}: NOT applied, " + ("the name is used elsewhere" if name in used else f"the address has {cur or 'no symbol'}"))
            continue
        old = lines[target[0]].split()[0]
        lines[target[0]] = name + lines[target[0]][len(old):]
        used.add(name)
        changed += 1
        print(f"  {addr:#010x} {old} -> {name}")
    if write and changed:
        path.write_bytes(nl.join(lines).encode("latin-1"))
    return changed


def unit_block(u, nl):
    body = "".join(f"    {s:<11} start:0x{a:08x} end:0x{b:08x}{nl}" for s, a, b in u["sections"])
    return f"{u['unit']}:{nl}    complete{nl}{body}"


def place_unit(u, write):
    """Put the unit into delinks.txt, in address order among the units; a block of the same name is replaced."""
    path = DELINKS[u["module"]]
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    head, sep, rest = raw.partition(nl + nl)
    blocks = [b for b in rest.split(nl + nl) if b.strip()]
    new = unit_block(u, nl).rstrip(nl)
    old = [b for b in blocks if b.split(nl)[0] == u["unit"] + ":"]
    if old and old[0].rstrip(nl) == new:
        print(f"  {u['unit']}: already in {path.name}")
        return False
    blocks = [b for b in blocks if b.split(nl)[0] != u["unit"] + ":"]
    for b in blocks:  # another unit must not lie in any of this one's ranges
        for a, e in re.findall(r"start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", b):
            if any(int(a, 16) < hi and lo < int(e, 16) for _, lo, hi in u["sections"]):
                sys.exit(f"{u['unit']}: overlaps {b.split(nl)[0]} in {path}; nothing written")

    def start(b):
        m = re.search(r"start:0x([0-9a-fA-F]+)", b)
        return int(m[1], 16) if m else 0
    blocks.append(new)
    blocks.sort(key=start)
    print(f"  {u['unit']}: {'replaced' if old else 'added'} in {path.name}")
    if write:
        path.write_bytes((head + sep + (nl + nl).join(b.rstrip(nl) for b in blocks) + nl).encode("latin-1"))
    return True


def link_row(u):
    return (f'[[object]]\nmodule = "{u["module"]}"\nunit = "{u["unit"]}"\nobject = "{u["archive"]}({u["member"]})"\n'
            f'archive = "{u["archive"]}"\nmember = "{u["member"]}"\nlibrary = "{u["library"]}"\ncomplete = true\n'
            f'functions_named = {sum(1 for a in u["names"] if any(s == ".text" and lo <= a < hi for s, lo, hi in u["sections"]))}\n')


def place_link(u, write):
    """Add the unit to build/matched_link.toml (replacing its row) and put the archive's object at build/<unit>."""
    text = LINK.read_text(encoding="utf-8") if LINK.exists() else ""
    rows = tomllib.loads(text).get("object", []) if text else []
    if any(r.get("unit") == u["unit"] and r.get("module") == u["module"] and r.get("complete")
           and r.get("archive") == u["archive"] and r.get("member") == u["member"] for r in rows):
        print(f"  {u['unit']}: already in {LINK.name}")
    else:
        parts = [p for p in re.split(r"(?m)^(?=\[\[object\]\])", text)]
        parts = [p for p in parts if not re.search(rf'(?m)^unit = "{re.escape(u["unit"])}"$', p)]
        parts.append(link_row(u) + "\n")
        print(f"  {u['unit']}: added to {LINK.name}")
        if write:
            LINK.parent.mkdir(parents=True, exist_ok=True)
            LINK.write_text("".join(parts), encoding="utf-8", newline="\n")
    out = ROOT / "build" / u["unit"]
    print(f"  {u['unit']}: copied from {u['archive']} to {out.relative_to(ROOT)}" if write else f"  {u['unit']}: would copy from {u['archive']}")
    if write:
        out.parent.mkdir(parents=True, exist_ok=True)
        extract_member.extract(str(ROOT / u["archive"]), u["member"], str(out))


def main():
    write = "--write" in sys.argv
    for u in UNITS:
        print(u["unit"])
        rename(u, write)
        place_unit(u, write)
        place_link(u, write)
    print("written; now ninja and ninja check" if write else "dry run: nothing written (--write to apply)")


if __name__ == "__main__":
    main()
