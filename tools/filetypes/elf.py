"""Read ar archives and ARM ELF relocatable objects (what mwcc and the NitroSDK ship), in memory.

One reader for every tool. An object becomes an Obj with its sections, symbols, functions and
relocations; addends are signed (RELA) or read from the patched word (REL).
"""

import os
import struct
from dataclasses import dataclass, field

SHT_SYMTAB, SHT_RELA, SHT_NOBITS, SHT_REL = 2, 4, 8, 9
STT_OBJECT, STT_FUNC, STT_SECTION = 1, 2, 3
STB_LOCAL = 0
SHF_ALLOC, SHF_EXECINSTR = 2, 4

# ARM relocation types that matter here
R_ARM_PC24, R_ARM_ABS32, R_ARM_THM_CALL, R_ARM_XPC25, R_ARM_THM_XPC22, R_ARM_CALL, R_ARM_JUMP24 = 1, 2, 10, 15, 16, 28, 29
BRANCH_RELOCS = {R_ARM_PC24, R_ARM_THM_CALL, R_ARM_XPC25, R_ARM_THM_XPC22, R_ARM_CALL, R_ARM_JUMP24}


@dataclass
class Section:
    index: int
    name: str
    type: int
    flags: int
    size: int
    align: int
    data: bytes  # empty for .bss


@dataclass
class Symbol:
    index: int
    name: str
    value: int     # offset in its section (Thumb bit cleared)
    size: int
    type: int
    bind: int
    shndx: int
    thumb: bool = False

    @property
    def local(self):
        return self.bind == STB_LOCAL


@dataclass
class Reloc:
    offset: int    # in the section it patches
    type: int
    symbol: Symbol
    addend: int    # signed


@dataclass
class Obj:
    label: str         # "src/vendor/.../libos.a(os_init.o)" or a plain .o path
    archive: str       # archive path ("" for a plain .o)
    member: str        # "os_init.o"
    sections: list[Section] = field(default_factory=list)
    symbols: list[Symbol] = field(default_factory=list)
    relocs: dict[int, list[Reloc]] = field(default_factory=dict)  # section index -> relocations

    @property
    def library(self):
        """libos.thumb.a, libos_TS100.a -> libos (variants of one library)."""
        base = os.path.basename(self.archive or self.member).split(".")[0]
        return base.split("_TS")[0]

    def functions(self):
        return [s for s in self.symbols if s.type == STT_FUNC and s.size and 0 < s.shndx < len(self.sections)]

    def data_symbols(self):
        return [s for s in self.symbols if s.type == STT_OBJECT and 0 < s.shndx < len(self.sections)]


def archive_members(data):
    """Yield (name, bytes) for each member of an ar archive (SysV long names and BSD #1/N)."""
    if not data.startswith(b"!<arch>\n"):
        raise ValueError("not an ar archive")
    pos, longnames = 8, b""
    while pos + 60 <= len(data):
        name = data[pos:pos + 16].decode("latin-1").rstrip()
        size = int(data[pos + 48:pos + 58].decode("latin-1").strip() or 0)
        body = data[pos + 60:pos + 60 + size]
        pos += 60 + size + (size & 1)
        if name == "//":
            longnames = body
        elif name in ("/", "/SYM64/", "__.SYMDEF", "__.SYMDEF SORTED"):
            continue
        elif name.startswith("#1/"):
            n = int(name[3:])
            yield body[:n].decode("latin-1").rstrip("\0"), body[n:]
        elif name.startswith("/") and name[1:].isdigit():
            off = int(name[1:])
            yield longnames[off:longnames.index(b"/\n", off)].decode("latin-1"), body
        else:
            yield name.rstrip("/"), body


def parse_object(data, label, archive="", member=""):
    """An Obj from the bytes of an ELF32 little-endian relocatable object."""
    if data[:4] != b"\x7fELF":
        raise ValueError(f"{label}: not an ELF object")
    shoff = struct.unpack_from("<I", data, 0x20)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2E)
    raw = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    names = raw[shstrndx] if shstrndx < shnum else None

    def cstr(table_off, off):
        end = data.index(b"\0", table_off + off)
        return data[table_off + off:end].decode("latin-1")

    obj = Obj(label, archive, member or os.path.basename(label))
    for i, s in enumerate(raw):
        name = cstr(names[4], s[0]) if names else ""
        body = b"" if s[1] == SHT_NOBITS else data[s[4]:s[4] + s[5]]
        obj.sections.append(Section(i, name, s[1], s[2], s[5], s[8], body))
    symtab = next((s for s in raw if s[1] == SHT_SYMTAB), None)
    if symtab is None:
        return obj
    strtab = raw[symtab[6]]
    marks = {}  # section -> [(offset, "$a"/"$t"/"$d")]: what code follows (ARM mapping symbols)
    for j in range(symtab[5] // 16):
        st_name, value, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, symtab[4] + j * 16)
        sym = Symbol(j, cstr(strtab[4], st_name), value & ~1, size, info & 0xF, info >> 4, shndx, bool(value & 1))
        obj.symbols.append(sym)
        if sym.name in ("$a", "$t", "$d") or sym.name[:3] in ("$a.", "$t.", "$d."):
            marks.setdefault(shndx, []).append((sym.value, sym.name[:2]))
    # Assembler-written routines (MW runtime: _s32_div_f, _ll_udiv) are GLOBAL NOTYPE with size 0. dsd keeps each
    # such section whole (inner entry points are labels), so an entry at the section's start becomes one function
    # of the section's size; aliases and later entries stay plain symbols (their names are not functions).
    first = {}
    for sym in obj.symbols:
        sec = obj.sections[sym.shndx] if 0 < sym.shndx < len(obj.sections) else None
        if sym.type == 0 and sym.bind in (1, 2) and not sym.size and sym.value == 0 and not sym.name.startswith("$") \
                and sec and sec.flags & (SHF_ALLOC | SHF_EXECINSTR) == (SHF_ALLOC | SHF_EXECINSTR) \
                and sec.size and len(sec.data) == sec.size and sym.shndx not in first \
                and {mk[1] for mk in marks.get(sym.shndx, ())} - {"$d"} in ({"$a"}, {"$t"}) \
                and min(marks[sym.shndx])[1] != "$d":  # one mode only, and code (not data) at the start
            first[sym.shndx] = sym
    for shndx, sym in first.items():
        if not any(s.type == STT_FUNC and s.size and s.shndx == shndx for s in obj.symbols):
            sym.type, sym.size = STT_FUNC, obj.sections[shndx].size
    for sym in obj.symbols:
        if sym.type == STT_FUNC and not sym.thumb:
            before = [m for m in marks.get(sym.shndx, ()) if m[0] <= sym.value]
            sym.thumb = bool(before and max(before)[1] == "$t")
    for s in raw:
        if s[1] not in (SHT_RELA, SHT_REL):
            continue
        entsize = 12 if s[1] == SHT_RELA else 8
        target = obj.sections[s[7]] if s[7] < len(obj.sections) else None
        out = obj.relocs.setdefault(s[7], [])
        for j in range(s[5] // entsize):
            off, info = struct.unpack_from("<II", data, s[4] + j * entsize)
            if s[1] == SHT_RELA:
                addend = struct.unpack_from("<i", data, s[4] + j * entsize + 8)[0]
            else:  # REL: the addend is in the patched word (only ABS32 is read that way here)
                addend = struct.unpack_from("<i", target.data, off)[0] if target and off + 4 <= len(target.data) and (info & 0xFF) == R_ARM_ABS32 else 0
            sym_index = info >> 8
            if sym_index < len(obj.symbols):
                out.append(Reloc(off, info & 0xFF, obj.symbols[sym_index], addend))
    return obj


def read_objects(path):
    """Yield an Obj for a .o file, or for every member of an .a archive (labels "<archive>(<member>)")."""
    path = str(path)
    data = open(path, "rb").read()
    if path.endswith(".o"):
        yield parse_object(data, path)
        return
    seen = {}
    for name, body in archive_members(data):
        name = os.path.basename(name.replace("\\", "/"))
        seen[name] = seen.get(name, 0) + 1
        tag = name if seen[name] == 1 else f"{name}#{seen[name]}"  # the same name twice in one archive
        if body[:4] == b"\x7fELF":
            yield parse_object(body, f"{path}({tag})", path, tag)


if __name__ == "__main__":  # self-check on the vendor SDK, if present
    import glob, sys
    files = sorted(glob.glob(sys.argv[1] + "/*.a")) if len(sys.argv) > 1 else []
    n = f = r = 0
    for p in files:
        for o in read_objects(p):
            n += 1
            f += len(o.functions())
            r += sum(map(len, o.relocs.values()))
            assert all(0 <= s.shndx < 0x10000 for s in o.symbols)
    print(f"{len(files)} archives, {n} objects, {f} functions, {r} relocations")
