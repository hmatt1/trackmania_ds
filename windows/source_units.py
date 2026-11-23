"""python windows/source_units.py [--write]: link the library objects built from our own sources from their
archives, so that `ninja check` tests every byte of them.

The auto matcher places functions, and apply_matches.py gives its units .text only and links no object that has data
or that the game uses only in part from its archive. The objects listed here (all of Lua, src/vendor/lua, and of zlib
and minizip, src/vendor/zlib) are worked out from the object and the ROM instead:

  - where each section lies: functions and global data where symbols.txt names them, the other sections where the
    pointers of placed sections point (strings, tables, statics); sections the ROM does not have are left out (the
    linker drops them too: functions nothing calls, their own data);
  - each placed section is compared with the ROM (relocated words masked), and the sections of one kind must follow
    one another as the linker puts them (each on 4 bytes at least); every name a placed section refers to must be in
    a symbols.txt; else nothing is written;
  - the unit gets every section, marked complete, in place of a unit of the same name (the matcher's .text-only one).
    A unit with no code (lopcodes.o: a table) goes after the unit whose data comes before it.

  (no option)  shows what --write would do
  --write      renames dsd's default names listed in NAMES (symbols.txt), writes the units (delinks.txt), then runs
               windows/link_units.py: the objects into build/ and their rows, with keep lists, into
               build/matched_link.toml

Run it after apply_matches.py --write (it is in README's from-scratch sequence), and after changing a source here.
"""
import os
import re
import struct
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "windows"))
sys.dont_write_bytecode = True
from filetypes import elf  # noqa: E402

DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$")
SYMBOLS = ROOT / "dsd-config/arm9/symbols.txt"
DELINKS = ROOT / "dsd-config/arm9/delinks.txt"
ROM = ROOT / "extract/arm9/arm9.bin"
BASE = 0x02000000

# Per library, in the game's link order, every object the ROM has something of. The units of these libraries are all
# written here: a unit of one of them that is not listed is removed.
LIBS = [
    # Lua (lparser.c is left out: the game's luaY_parser is in ldo.c)
    dict(dir="lib/Lua/liblua/", archive="src/vendor/lua/liblua.a", library="liblua",
         members=["lapi", "lauxlib", "lbaselib", "ldebug", "ldo", "llex", "lfunc", "lgc", "lmem", "lobject", "lopcodes",
                  "lstate", "lstring", "ltable", "ltablib", "ltm", "lundump", "tm_number", "lvm", "lzio", "lmathlib"]),
    # zlib 1.2.2: the game inflates only (no compress, crc32, deflate, gzio, infback, trees or uncompr)
    dict(dir="lib/zlib/libz/", archive="src/vendor/zlib/libz.a", library="libz",
         members=["adler32", "inffast", "inflate", "inftrees", "zutil"]),
    # the game's minizip
    dict(dir="lib/zlib/libminizip/", archive="src/vendor/zlib/libminizip.a", library="libminizip",
         members=["unzip"]),
]
OWNED = [lib["dir"] for lib in LIBS]
UNITS = [dict(module="main", unit=f"{lib['dir']}{m}.o", archive=lib["archive"], member=f"{m}.o", library=lib["library"])
         for lib in LIBS for m in lib["members"]]

# names the matcher does not give (it gives the others from the archive)
NAMES = {
    0x020f35c4: "deg_per_rad",       # lmathlib.c's two statics (names ours)
    0x020f35c8: "rad_per_deg",
    0x0203b6e8: "game_number2str",   # tm_number.c (names ours)
    0x0203b758: "game_str2number",
}


def read_lines(path):
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    return raw.split(nl), nl


def rename(lines):
    """Rename dsd's default names at the addresses of NAMES, in lines (symbols.txt)."""
    used = {ln.split()[0] for ln in lines if ln.strip()}
    n = 0
    for addr, name in sorted(NAMES.items()):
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
        n += 1
        print(f"  {addr:#010x} {old} -> {name}")
    return n


class Placer:
    """Where the sections of objects lie in the ROM, from symbols.txt and the code's pointers."""

    def __init__(self, lines):
        self.rom = ROM.read_bytes()
        self.syms, starts = {}, set()
        self.funcs = []  # (start, end) of dsd's functions
        for ln in lines:
            m = re.match(r"(\S+) kind:(\S+) addr:0x([0-9a-fA-F]+)", ln)
            if not m:
                continue
            a = int(m[3], 16)
            self.syms.setdefault(m[1], a)
            starts.add(a)
            f = re.match(r"function\(\w+,size=0x([0-9a-fA-F]+)", m[2])
            if f:
                self.funcs.append((a, a + int(f[1], 16)))
        self.starts = sorted(starts)

    def rd(self, a, n):
        return self.rom[a - BASE:a - BASE + n]

    def place(self, o, stem):
        """{section index: ROM address} of the sections the ROM has."""
        at = {}
        for s in o.functions() + [d for d in o.data_symbols() if d.bind != 0]:
            a = self.syms.get(s.name, self.syms.get(f"{s.name}__{stem}"))
            if a is not None:
                at.setdefault(s.shndx, a - s.value)
        grew = True
        while grew:  # sections that placed sections point into
            grew = False
            for shndx, base in list(at.items()):
                for r in o.relocs.get(shndx, []):
                    s = r.symbol
                    if r.type != 2 or not 0 < s.shndx < len(o.sections) or s.shndx in at:
                        continue
                    val = struct.unpack("<I", self.rd(base + r.offset, 4))[0]
                    if s.type == elf.STT_FUNC:
                        val &= ~1
                    at[s.shndx] = val - r.addend - s.value
                    grew = True
        return at

    def check(self, o, at):
        """Problems: a placed section whose bytes are not the ROM's (relocated words masked)."""
        bad = []
        for shndx, a in at.items():
            sec = o.sections[shndx]
            if not sec.data:  # .bss
                continue
            ours = bytearray(sec.data)
            for r in o.relocs.get(shndx, []):
                ours[r.offset:r.offset + 4] = self.rd(a + r.offset, 4)
            if bytes(ours) != self.rd(a, sec.size):
                names = [s.name for s in o.symbols if s.shndx == shndx and s.name and not s.name.startswith("$")]
                bad.append(f"{sec.name} {names[:2]} at {a:#010x}: not the ROM's bytes")
        return bad

    def ranges(self, o, at):
        """[(section name, start, end)] of the unit, and problems."""
        by, bad = {}, []
        for shndx, a in at.items():
            sec = o.sections[shndx]
            # the linker starts every section on 4 bytes at least (inflate's .rodata, align 2, says so)
            by.setdefault(sec.name, []).append((a, a + sec.size, max(sec.align, 4)))
        out = []
        for name, xs in by.items():
            xs.sort()
            for (a0, e0, _), (a1, _, al) in zip(xs, xs[1:]):
                if a1 != (e0 + al - 1) & ~(al - 1):
                    bad.append(f"{name}: a section at {a1:#010x} does not follow the one ending at {e0:#010x}")
            lo, hi = xs[0][0], xs[-1][1]
            up = (hi + 3) & ~3  # the alignment padding after the last section, unless a symbol starts in it
            if not any(hi <= s < up for s in self.starts):
                hi = up
            if name == ".text":  # no function of dsd's in the range that is not inside one of ours
                for fa, _ in self.funcs:
                    if lo <= fa < hi and not any(a <= fa < e for a, e, _ in xs):
                        bad.append(f".text: dsd's function at {fa:#010x} is not part of this object")
            out.append((name, lo, hi))
        return sorted(out, key=lambda s: s[1]), bad


def add_boundaries(lines, units):
    """dsd sizes a data symbol to the next symbol, and refuses a unit whose last data symbol runs past its end. So
    each data section of a unit gets a symbol at its start and its end, named as dsd names them, where none is."""
    have = set()
    for ln in lines:
        m = re.match(r"\S+ kind:(\S+) addr:0x([0-9a-fA-F]+)", ln)
        if m and not m[1].startswith("label"):
            have.add(int(m[2], 16))
    new = {}
    for ss in units.values():
        for name, a, e in ss:
            if name != ".text":
                for x in (a, e):
                    if x not in have:
                        new[x] = f"data_{x:08x} kind:{'bss' if name == '.bss' else 'data(any)'} addr:0x{x:08x}"
    for x, line in sorted(new.items()):
        at = next((i for i, ln in enumerate(lines)
                   if (m := re.search(r"\baddr:0x([0-9a-fA-F]+)", ln)) and int(m[1], 16) > x), len(lines))
        lines.insert(at, line)
        print(f"  {line}: a unit's data starts or ends there")
    return len(new)


def unit_block(unit, secs, nl):
    body = "".join(f"    {s:<11} start:0x{a:08x} end:0x{b:08x}{nl}" for s, a, b in secs)
    return f"{unit}:{nl}    complete{nl}{body}"


def place_units(raw, nl, units):
    """delinks.txt with each of units ({unit: sections}) in place: replacing a unit of the same name, in address
    order of .text; a unit with no .text right after the unit whose same section ends last before it."""
    head, sep, rest = raw.partition(nl + nl)
    blocks = [b.strip(nl) for b in rest.split(nl + nl) if b.strip()]
    gone = [b.split(nl)[0][:-1] for b in blocks if b.split(nl)[0][:-1] not in units and b.startswith(tuple(OWNED))]
    for g in gone:
        print(f"  {g}: removed, not an object of these libraries in the ROM")
    blocks = [b for b in blocks if b.split(nl)[0][:-1] not in units and not b.startswith(tuple(OWNED))]

    def secs(b):
        return [(m[1], int(m[2], 16), int(m[3], 16)) for m in re.finditer(r"(\S+)\s+start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", b)]
    for unit, ss in units.items():
        for b in blocks:
            for n, a, e in secs(b):
                if any(a < hi and lo < e for _, lo, hi in ss):
                    sys.exit(f"{unit}: overlaps {b.split(nl)[0]} ({n}); nothing written")
    blocks += [unit_block(u, ss, nl).strip(nl) for u, ss in units.items()]

    def key(b):
        ss = secs(b)
        text = [a for n, a, _ in ss if n == ".text"]
        if text:
            return (text[0], 0)
        n0, a0, _ = ss[0]  # no code: after the block whose same section ends last before it
        before = [kb for kb in blocks if kb is not b for n, a, e in secs(kb) if n == n0 and e <= a0]
        prev = max(before, key=lambda kb: max(e for n, _, e in secs(kb) if n == n0), default=None)
        return (key(prev)[0], 1) if prev else (a0, 0)
    blocks.sort(key=key)
    return head + sep + nl + (nl + nl).join(blocks) + nl


def main():
    write = "--write" in sys.argv
    lines, snl = read_lines(SYMBOLS)
    renamed = rename(lines)
    placer = Placer(lines)
    known = {ln.split()[0] for ln in lines if ln.strip()}  # every module's names: an object may refer to DTCM's
    for other in (ROOT / "dsd-config/arm9").rglob("symbols.txt"):
        if other != SYMBOLS:
            known |= {ln.split()[0] for ln in other.read_text(encoding="latin-1").splitlines() if ln.strip()}
    units, problems = {}, []
    archives = {}
    for u in UNITS:
        if u["archive"] not in archives:
            archives[u["archive"]] = list(elf.read_objects(ROOT / u["archive"]))
        o = next(x for x in archives[u["archive"]] if x.member == u["member"])
        at = placer.place(o, u["member"][:-2])
        bad = placer.check(o, at)
        bad += [f"refers to {n}, which no symbols.txt has" for n in sorted({r.symbol.name for sh in at
                for r in o.relocs.get(sh, []) if r.symbol.shndx == 0 and r.symbol.name} - known)]
        ss, bad2 = placer.ranges(o, at) if at else ([], ["nothing of it is in the ROM"])
        if bad or bad2:
            problems += [f"{u['unit']}: {b}" for b in bad + bad2]
            continue
        units[u["unit"]] = ss
        print(f"  {u['unit']:28s} " + "  ".join(f"{n} {a:08x}-{e:08x}" for n, a, e in ss))
    if problems:
        print("not written:\n" + "\n".join(f"    {p}" for p in problems))
        return 1
    added = add_boundaries(lines, units)
    raw, dnl = read_lines(DELINKS)
    new = place_units(dnl.join(raw), dnl, units)
    changed = new != dnl.join(raw)
    if not write:
        print(f"dry run: {renamed} names, {added} boundary symbols, delinks.txt {'would change' if changed else 'unchanged'} (--write to apply)")
        return 0
    if renamed or added:
        SYMBOLS.write_bytes(snl.join(lines).encode("latin-1"))
    if changed:
        DELINKS.write_bytes(new.encode("latin-1"))
    print(f"{renamed} names, {added} boundary symbols, delinks.txt {'written' if changed else 'unchanged'}; now build/:")
    import link_units
    return link_units.main()


if __name__ == "__main__":
    sys.exit(main())
