"""python windows/source_units.py [--write]: link library objects from their archives with their data, strings and
static functions, so that `ninja check` tests every byte of them.

The auto matcher places functions, and apply_matches.py gives its units .text only and links no object that has data
or static functions from its archive. Two sets of objects are worked out from the object and the ROM instead:

  - the objects built from our own sources, listed in LIBS (all of Lua, src/vendor/lua, of zlib and minizip,
    src/vendor/zlib, and dlmalloc, src/vendor/dlmalloc). Each must pass, else nothing is written;
  - every other library object the matcher placed (the rows of build/matched_link.toml that apply_matches.py did not
    link). One that fails a check keeps the unit apply_matches.py gave it, and the reason is printed.

For each object:

  - where each section lies: functions and global data where symbols.txt names them, the other sections where the
    pointers and calls of placed sections go (strings, tables, statics, static functions); sections the ROM does not
    have are left out (the linker drops them too: functions nothing calls, their own data);
  - each placed section is compared with the ROM (relocated words masked), and the sections of one kind must follow
    one another as the linker puts them (each on 4 bytes at least); every name a placed section refers to must be in
    a symbols.txt; for the other library objects also: every reference into the object from code left delinked lands
    on a name the object defines, and the object has no section of OTHER_SECTIONS (ITCM, DTCM, exception tables);
  - the unit gets every section, marked complete, in place of a unit of the same name (the matcher's .text-only one).
    A unit with no code (lopcodes.o: a table) goes after the unit whose data comes before it.

  (no option)  shows what --write would do
  --write      writes the units (delinks.txt) and the boundary symbols they need (symbols.txt), then runs
               windows/link_units.py: the objects into build/ and their rows, with keep lists, into
               build/matched_link.toml

It finds the objects' functions and data by the names in symbols.txt. Run it after apply_matches.py --write (README,
"Matching"), after giving a name that an object needs, and after changing a source here.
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
sys.path.insert(0, str(ROOT / "tools" / "bootstrap"))
import lcf_symbols  # noqa: E402

SYMBOLS = ROOT / "dsd-config/arm9/symbols.txt"
DELINKS = ROOT / "dsd-config/arm9/delinks.txt"
LCF_SYMBOLS = ROOT / "dsd-config/arm9/lcf_symbols.txt"
ROM = ROOT / "extract/arm9/arm9.bin"
BASE = 0x02000000
WEAK = (2, 13)  # STB_WEAK, and the binding MW gives a C++ template, inline function, vtable or typeinfo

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
    # NitroSystem 2007-03-14a g3d, rebuilt with mwccarm 1.2 SP3 (-thumb -DSDK_CODE_ARM -inline on,auto).
    # anm.o, glbstate.o, maya.o and nsbca.o have data/rodata/bss in DTCM, so they stay delinked for now.
    dict(dir="lib/NitroSystem/libnnsg3d/", archive="src/vendor/nns_E/libnnsg3d.thumb.a", library="libnnsg3d",
         members=["kernel", "model", "util", "nsbma", "nsbta", "nsbtp", "nsbva",
                  "res_struct_accessor", "res_struct_accessor_anm"]),
    # dlmalloc 2.8.3 (malloc.c unchanged; the game's settings in tm_dlconf.h), the heap game_malloc and operator new use
    dict(dir="lib/dlmalloc/libdlmalloc/", archive="src/vendor/dlmalloc/libdlmalloc.a", library="libdlmalloc",
         members=["malloc"]),
]
OWNED = [lib["dir"] for lib in LIBS]
# Multi-module units whose ITCM/DTCM sections are placed via lcf_symbols.txt: kept as-is by place_units().
MULTI_MODULE = {
    "lib/NitroSystem/libnnsg3d/anm.o",
    "lib/NitroSystem/libnnsg3d/basic.o",
    "lib/NitroSystem/libnnsg3d/cgtool.o",
    "lib/NitroSystem/libnnsg3d/gecom.o",
    "lib/NitroSystem/libnnsg3d/glbstate.o",
    "lib/NitroSystem/libnnsg3d/maya.o",
    "lib/NitroSystem/libnnsg3d/nsbca.o",
    "lib/NitroSystem/libnnsg3d/sbc.o",
    "lib/NitroSystem/libnnsg3d/sbc_tm.o",
}
UNITS = [dict(module="main", unit=f"{lib['dir']}{m}.o", archive=lib["archive"], member=f"{m}.o", library=lib["library"])
         for lib in LIBS for m in lib["members"]]

def read_lines(path):
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    return raw.split(nl), nl


def branch_target(word, at, thumb):
    """Where the branch instruction (word) at address at goes."""
    if thumb:  # bl / blx: two halfwords
        hi, lo = word & 0xffff, word >> 16
        off = ((hi & 0x7ff) << 12) | ((lo & 0x7ff) << 1)
        off -= (off & 0x400000) << 1
        t = at + 4 + off
        return t & ~3 if lo >> 11 == 0b11101 else t  # blx goes to ARM code, on 4 bytes
    off = (word & 0xffffff) - ((word & 0x800000) << 1)
    t = at + 8 + (off << 2)
    return t + (((word >> 24) & 1) << 1 if word >> 28 == 0xf else 0)  # blx imm: H bit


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

    def place(self, o, stem, drop=frozenset()):
        """{section index: ROM address} of the sections the ROM has, and {section index: ROM address} of the weak
        sections whose copy in the ROM is another object's.

        A weak section (C++: a template, an inline function, a vtable, a typeinfo; MW gives them binding 13) is in
        every object that uses it, and the linker keeps the first copy in link order. Where the ROM's copy is not this
        object's bytes, it is another object's (the game's throw_length_error, built as Thumb without exceptions, at
        0x02006d48); `drop` names the ones an object earlier in the link has (library_units works that out). Neither
        kind is placed, and nothing is found from them."""
        at, other = {}, {}

        def weak(shndx):
            return any(s.shndx == shndx and s.bind in WEAK for s in o.symbols if s.name and not s.name.startswith("$"))

        def put(shndx, a):
            if shndx in drop:
                other[shndx] = a
            elif weak(shndx) and self.check(o, {shndx: a}):
                other[shndx] = a
            else:
                at[shndx] = a
        for s in o.functions() + [d for d in o.data_symbols() if d.bind != 0]:
            a = self.syms.get(s.name, self.syms.get(f"{s.name}__{stem}"))
            if a is not None and s.shndx not in at and s.shndx not in other:
                put(s.shndx, a - s.value)
        grew = True
        while grew:  # sections that placed sections point into or call (static functions, strings, tables)
            grew = False
            for shndx, base in list(at.items()):
                for r in o.relocs.get(shndx, []):
                    s = r.symbol
                    if not 0 < s.shndx < len(o.sections) or s.shndx in at or s.shndx in other:
                        continue
                    word = struct.unpack("<I", self.rd(base + r.offset, 4))[0]
                    if r.type == elf.R_ARM_ABS32:
                        put(s.shndx, (word & ~1 if s.type == elf.STT_FUNC else word) - r.addend - s.value)
                    elif r.type in elf.BRANCH_RELOCS:
                        # the addend holds the pipeline's offset (-4 Thumb, -8 ARM): target = S + A + bias
                        thumb = r.type in (elf.R_ARM_THM_CALL, elf.R_ARM_THM_XPC22)
                        put(s.shndx, branch_target(word, base + r.offset, thumb) - r.addend - (4 if thumb else 8) - s.value)
                    else:
                        continue
                    grew = True
        return at, other

    @staticmethod
    def needs(o, at, other, known):
        """Problems: names a placed section refers to that no symbols.txt has: undefined ones, and those of weak
        sections whose copy is another object's (the linker must bind them to that copy, so it needs its name)."""
        und = {r.symbol.name for sh in at for r in o.relocs.get(sh, []) if r.symbol.shndx == 0 and r.symbol.name}
        theirs = {r.symbol.name for sh in at for r in o.relocs.get(sh, []) if r.symbol.shndx in other}
        return ([f"refers to {n}, which no symbols.txt has" for n in sorted(und - known)]
                + [f"refers to {n}, another object's copy at {other[s.shndx] + s.value:#010x}, which no symbols.txt "
                   f"names so" for n in sorted(theirs - known)
                   for s in [next(x for x in o.symbols if x.name == n and x.shndx in other)]])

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


LINK = ROOT / "build/matched_link.toml"
# Sections of objects this script leaves as they are: code and data of the ITCM and DTCM modules; version strings
# (dsd's script has no line for .version). A section that lcf_symbols.txt places (`card_backup.o(.version) after
# crt0.o(.rodata)`) is not one of them: it stays out of the unit, and a complete unit's range must hold its bytes, or
# they would also be copied from the ROM. C++ exception tables (.exceptix, .exception) are not either: the ROM has
# none, and tools/bootstrap/lcf_keep.py takes them out of the linker script, so the linker drops them.
OTHER_SECTIONS = re.compile(r"^\.(itcm|dtcm)|^\.version$")
# Library objects that pass the checks below but that are left as they are (none yet)
EXCLUDE = {}


def unit_secs(text):
    return [(m[1], int(m[2], 16), int(m[3], 16))
            for m in re.finditer(r"(\S+)\s+start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", text)]


def library_units(placer, known, delinks):
    """{unit: sections} of the other library objects the matcher placed (build/matched_link.toml, written by
    apply_matches.py) that can be linked from their archive whole: data, strings and static functions too. Each is
    worked out and checked as the objects of LIBS are. One that fails a check is not an error here: its unit stays as
    apply_matches.py wrote it, and the reason is printed."""
    import tomllib
    if not LINK.exists():
        return {}
    head = delinks.partition("\n\n")[0]
    module = {n: (a, e) for n, a, e in unit_secs(head)}
    out, skipped, objects, inbound = {}, [], {}, {}
    # references into the main module: (from, the symbol's address, from the main module). dsd binds a reference to
    # the symbol at `to:`, and `add:` is the offset from it (a vtable's pointer is `to:<vtable> add:0x8`)
    refs = []
    for path in (ROOT / "dsd-config/arm9").rglob("relocs.txt"):
        mine = path.parent == SYMBOLS.parent
        for m in re.finditer(r"from:0x([0-9a-fA-F]+) kind:\S+ to:0x([0-9a-fA-F]+)(?: add:\S+)? module:main\b",
                             path.read_text()):
            refs.append((int(m[1], 16), int(m[2], 16) & ~1, mine))
    names_at = {}
    for name, a in placer.syms.items():
        names_at.setdefault(a & ~1, set()).add(name)
    # sections lcf_symbols.txt places ("card_backup.o(.version)", or replaced in .itcm/.dtcm), and the ranges of the complete units
    by_lcf = {x[1] for x in lcf_symbols.read(str(LCF_SYMBOLS)) if x[0] == "after"} | \
             {x[2] for x in lcf_symbols.read(str(LCF_SYMBOLS)) if x[0] == "replace"}
    complete = [(a, e) for b in delinks.partition("\n\n")[2].split("\n\n") if "\n    complete" in b
                for _, a, e in unit_secs(b)]
    # The rows in link order (the order of the units' code in delinks.txt). A weak section belongs to the first
    # object in that order whose copy is in the ROM there: ios.o has std::exception's destructor, and locale.o's and
    # msl_thread.o's copies of it are dropped. `claimed` holds the addresses of the weak sections taken so far.
    order = {b.split("\n")[0][:-1]: min((a for n, a, _ in unit_secs(b) if n == ".text"), default=1 << 32)
             for b in delinks.partition("\n\n")[2].split("\n\n") if b.strip()}
    rows = [r for r in tomllib.loads(LINK.read_text(encoding="utf-8")).get("object", [])
            if r["module"] == "main" and not r["unit"].startswith(tuple(OWNED))]
    rows.sort(key=lambda r: order.get(r["unit"], 1 << 32))
    claimed = {}

    def claim(unit, o, at):
        for sh, a in at.items():
            if any(s.shndx == sh and s.bind in WEAK for s in o.symbols):
                claimed.setdefault(a, unit)
    for r in rows:
        src = r.get("archive") or r.get("object")
        if src not in objects:
            objects[src] = list(elf.read_objects(ROOT / src))
        o = next((x for x in objects[src] if x.member == r["member"]), None) if r.get("archive") else objects[src][0]
        if r.get("complete"):  # linked already: its weak sections are its own
            if o is not None:
                claim(r["unit"], o, placer.place(o, r["member"][:-2])[0])
            continue
        if r["unit"] in EXCLUDE:
            skipped.append(f"{r['unit']}: {EXCLUDE[r['unit']]}")
            continue
        if o is None:
            skipped.append(f"{r['unit']}: {r['member']} is not in {src}")
            continue
        base = os.path.basename(r["unit"])
        at, theirs = placer.place(o, r["member"][:-2])
        taken = {sh for sh, a in at.items() if claimed.get(a, r["unit"]) != r["unit"]}
        if taken:
            at, theirs = placer.place(o, r["member"][:-2], drop=frozenset(taken))
        other = sorted({o.sections[sh].name for sh in at
                        if OTHER_SECTIONS.match(o.sections[sh].name) and f"{base}({o.sections[sh].name})" not in by_lcf})
        if other:
            skipped.append(f"{r['unit']}: has {', '.join(other)} (see OTHER_SECTIONS)")
            continue
        claim(r["unit"], o, at)
        bad = placer.check(o, at) + placer.needs(o, at, theirs, known)
        ss, bad2 = placer.ranges(o, at) if at else ([], ["nothing of it is in the ROM"])
        # a section the linker script gets from lcf_symbols.txt: not in the unit, but inside a complete unit's range
        lcf = [(n, a, e) for n, a, e in ss if f"{base}({n})" in by_lcf]
        ss = [x for x in ss if x not in lcf]
        bad2 += [f"{n} {a:#010x}-{e:#010x} (placed by lcf_symbols.txt) is in no complete unit's range" for n, a, e in lcf
                 if not any(lo <= a < e <= hi for lo, hi in complete)]
        bad += bad2 + [f"{n} {a:#010x}-{e:#010x} is outside the module's {n}" for n, a, e in ss
                       if n not in module or not module[n][0] <= a < e <= module[n][1]]
        if bad:
            skipped.append(f"{r['unit']}: {bad[0]}" + (f" (and {len(bad) - 1} more)" if len(bad) > 1 else ""))
            continue
        # references into the object at an address it does not name: kept for the check below
        inside = lambda x: any(a <= x < e for _, a, e in ss)  # noqa: E731
        defined = {s.name for s in o.symbols if s.bind != 0 and 0 < s.shndx < len(o.sections)}
        inbound[r["unit"]] = sorted({(f_, t_, mine) for f_, t_, mine in refs
                                     if inside(t_) and not names_at.get(t_, set()) & defined})
        out[r["unit"]] = ss
    # a unit whose sections overlap another unit (one not being replaced) is left out
    blocks = [b for b in delinks.partition("\n\n")[2].split("\n\n") if b.strip()]
    others = [(b.split("\n")[0][:-1], unit_secs(b)) for b in blocks]
    for unit in sorted(out):
        hit = next((u for u, ss in others + [(k, v) for k, v in out.items() if k != unit] if u != unit and
                    any(a < e2 and a2 < e for _, a, e in out[unit] for _, a2, e2 in ss)), None)
        if hit:
            skipped.append(f"{unit}: overlaps {hit}")
            del out[unit]
    # Code that stays delinked (copied from the ROM) and refers into an object must land on a name the object
    # defines: an inner entry (_u32_div_f.o's _u32_div_not_0_f was a .L_ label) or a static would be linked
    # elsewhere. A reference from a unit linked from its archive does not count: that code comes from its own
    # object, whose relocations name what it uses. The units written here count as linked too, so the ones with
    # such a reference are dropped until none is left.
    linked = [unit_secs(b) for b in blocks if "\n    complete" in b]
    while True:
        spans = [(a, e) for ss in linked + list(out.values()) for _, a, e in ss]
        drop = {}
        for unit in out:
            bad = [(f_, t_) for f_, t_, mine in inbound[unit] if not (mine and any(a <= f_ < e for a, e in spans))]
            if bad:
                drop[unit] = bad
        if not drop:
            break
        for unit, bad in drop.items():
            f_, t_ = bad[0]
            skipped.append(f"{unit}: code left delinked ({f_:#010x}) refers to {t_:#010x} "
                           f"({'/'.join(sorted(names_at.get(t_, ['no name'])))}), which the object does not name"
                           + (f" (and {len(bad) - 1} more)" if len(bad) > 1 else ""))
            del out[unit]
    for unit, ss in out.items():
        print(f"  {unit:46s} " + "  ".join(f"{n} {a:08x}-{e:08x}" for n, a, e in ss))
    if skipped:
        print(f"library objects left as they are ({len(skipped)}):\n" + "\n".join(f"    {s}" for s in sorted(skipped)))
    return out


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
    gone = [b.split(nl)[0][:-1] for b in blocks if b.split(nl)[0][:-1] not in units
            and b.split(nl)[0][:-1] not in MULTI_MODULE and b.startswith(tuple(OWNED))]
    for g in gone:
        print(f"  {g}: removed, not an object of these libraries in the ROM")
    blocks = [b for b in blocks if b.split(nl)[0][:-1] not in units
              and (b.split(nl)[0][:-1] in MULTI_MODULE or not b.startswith(tuple(OWNED)))]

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
    placer = Placer(lines)
    known = {ln.split()[0] for ln in lines if ln.strip()}  # every module's names: an object may refer to DTCM's
    for other in (ROOT / "dsd-config/arm9").rglob("symbols.txt"):
        if other != SYMBOLS:
            known |= {ln.split()[0] for ln in other.read_text(encoding="latin-1").splitlines() if ln.strip()}
    # and the values the linker script defines: ours (tools/bootstrap/lcf_symbols.py), and dsd's, which relocs.txt
    # names as link_time_const (__exception_table_start__, ARM9_CTOR_START)
    known |= lcf_symbols.defined(str(LCF_SYMBOLS))
    for other in (ROOT / "dsd-config/arm9").rglob("relocs.txt"):
        known |= set(re.findall(r"kind:link_time_const\(([^)]+)\)", other.read_text(encoding="latin-1")))
    units, problems = {}, []
    archives = {}
    # sections a `replace` line of lcf_symbols.txt links into .itcm/.dtcm (`unzip.o(.dtcm.bss)`, through
    # dtcm/unzip_dtcm.o in the dtcm module's delinks.txt): not part of the main module's unit
    replaced = {x[2] for x in lcf_symbols.read(str(LCF_SYMBOLS)) if x[0] == "replace"}
    for u in UNITS:
        if u["archive"] not in archives:
            archives[u["archive"]] = list(elf.read_objects(ROOT / u["archive"]))
        o = next(x for x in archives[u["archive"]] if x.member == u["member"])
        at, theirs = placer.place(o, u["member"][:-2])
        bad = placer.check(o, at) + placer.needs(o, at, theirs, known)
        ss, bad2 = placer.ranges(o, at) if at else ([], ["nothing of it is in the ROM"])
        ss = [x for x in ss if f"{u['member']}({x[0]})" not in replaced]
        if bad or bad2:
            problems += [f"{u['unit']}: {b}" for b in bad + bad2]
            continue
        units[u["unit"]] = ss
        print(f"  {u['unit']:28s} " + "  ".join(f"{n} {a:08x}-{e:08x}" for n, a, e in ss))
    if problems:
        print("not written:\n" + "\n".join(f"    {p}" for p in problems))
        return 1
    raw, dnl = read_lines(DELINKS)
    units.update(library_units(placer, known, "\n".join(raw)))
    added = add_boundaries(lines, units)
    new = place_units(dnl.join(raw), dnl, units)
    changed = new != dnl.join(raw)
    if not write:
        print(f"dry run: {added} boundary symbols, delinks.txt {'would change' if changed else 'unchanged'} (--write to apply)")
        return 0
    if added:
        SYMBOLS.write_bytes(snl.join(lines).encode("latin-1"))
    if changed:
        DELINKS.write_bytes(new.encode("latin-1"))
    print(f"{added} boundary symbols, delinks.txt {'written' if changed else 'unchanged'}; now build/:")
    import link_units
    return link_units.main()


if __name__ == "__main__":
    sys.exit(main())
