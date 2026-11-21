#!/usr/bin/env python3
"""Shared ROM and library readers for the auto matcher (and later the interactive matcher).

ROM side: the ARM9 modules dsd init describes (main, itcm, dtcm, overlays), with their functions from
symbols.txt. Library side: every function of the prebuilt .a/.o files, with its relocations and literal
pool. normalize() zeroes what the linker fills in, so a ROM function and a library function can be
compared byte for byte.
"""

import bisect
import collections
import os
import re
import struct
import sys
from dataclasses import dataclass, field, replace
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[2]  # the project root (tools/bootstrap/..)
sys.path.insert(0, str(ROOT / "tools"))
sys.dont_write_bytecode = True
from filetypes import elf  # noqa: E402

BX_LR, THUMB_BX_LR = struct.pack("<I", 0xE12FFF1E), struct.pack("<H", 0x4770)
FN_RE = re.compile(r"^(\S+)\s+kind:function\((arm|thumb)(?:,size=(0x[0-9a-fA-F]+|\d+))?[^)]*\)\s+addr:(0x[0-9a-fA-F]+)")
RELOC_RE = re.compile(r"(?m)^from:(0x[0-9a-fA-F]+) kind:(\w+) to:(0x[0-9a-fA-F]+)(?: add:\S+)? module:(\S+)")
DATA_RE = re.compile(r"^(\S+)\s+kind:(data|bss)\S*\s+addr:(0x[0-9a-fA-F]+)")


# --- the ROM side ---------------------------------------------------------------------------

@dataclass
class Module:
    name: str
    kind: str            # main, itcm, dtcm, overlay
    base: int
    code: bytes
    bss: int
    symbols_path: Path
    funcs: list = field(default_factory=list)  # sorted (addr, name, mode, size)
    data: dict = field(default_factory=dict)   # addr -> (name, kind)
    relocs: dict = field(default_factory=dict) # from addr -> (kind, to, target module or None), dsd's relocs.txt

    @property
    def end(self):
        return self.base + len(self.code)

    def contains(self, addr, with_bss=False):
        return self.base <= addr < self.end + (self.bss if with_bss else 0)

    def func_at(self, addr):
        i = bisect.bisect_left(self.funcs, (addr,))
        return self.funcs[i] if i < len(self.funcs) and self.funcs[i][0] == addr else None


def yaml_int(text, key):
    m = re.search(rf"(?m)^\s*{key}:\s*(\w+)", text)
    return int(m[1], 0) if m else 0


def dsd_config_entries(path):
    """[(name, kind, symbols path)] from dsd-config/arm9/config.yaml, main first."""
    text = path.read_text()
    out = []
    m = re.search(r"(?ms)^main_module:.*?^\s+symbols:\s*(\S+)", text)
    out.append(("main", "main", m[1]))
    for block in re.split(r"(?m)^  - ", text)[1:]:
        sym = re.search(r"(?m)^\s+symbols:\s*(\S+)", block)
        name = re.search(r"(?m)^\s*name:\s*(\S+)", block)
        if not sym or not name:
            continue
        k = "overlay" if block.startswith("id:") else name[1].lower()
        out.append((name[1], k, sym[1]))
    return out


def load_modules(data):
    cfg = ROOT / data["dsd"]["config"]
    extract = ROOT / data["build"].get("extract_dir", "extract")
    ov_yaml = (extract / "arm9_overlays/overlays.yaml")
    ovs = {}
    if ov_yaml.exists():
        for block in re.split(r"(?m)^  - ", ov_yaml.read_text())[1:]:
            ovs[f"ov{yaml_int(block, 'id'):03d}"] = (yaml_int(block, "base_address"), yaml_int(block, "bss_size"),
                                                     re.search(r"file_name:\s*(\S+)", block)[1])
    mods = []
    for name, kind, sym in dsd_config_entries(cfg):
        if kind == "overlay":
            if name not in ovs:
                continue
            base, bss, fname = ovs[name]
            code = (extract / "arm9_overlays" / fname).read_bytes()
        else:
            stem = {"main": "arm9"}.get(kind, kind)
            if kind.startswith("autoload_"):  # an autoload dsd does not know: extract names it unk_autoload_N
                stem = "unk_" + kind
            y = (extract / f"arm9/{stem}.yaml").read_text()
            base, bss = yaml_int(y, "base_address"), yaml_int(y, "bss_size")
            code = (extract / f"arm9/{stem}.bin").read_bytes()
            if kind == "main":  # arm9.yaml gives .bss as start and end, not a size
                bss = max(yaml_int(y, "bss_end") - (base + len(code)), 0)
        m = Module(name, kind, base, code, bss, cfg.parent / sym)
        for line in m.symbols_path.read_text(encoding="latin-1").splitlines():
            f = FN_RE.match(line)
            if f and f[3]:
                m.funcs.append((int(f[4], 0), f[1], f[2], int(f[3], 0)))
                continue
            d = DATA_RE.match(line)
            if d:
                m.data[int(d[3], 0)] = (d[1], d[2])
        m.funcs.sort()
        rel = m.symbols_path.parent / "relocs.txt"
        if rel.exists():
            for r in RELOC_RE.finditer(rel.read_text(encoding="latin-1")):
                tgt = r[4]
                ov = re.fullmatch(r"overlay\((\d+)\)", tgt)
                tgt = f"ov{int(ov[1]):03d}" if ov else (tgt if tgt in ("main", "itcm", "dtcm") else None)
                m.relocs[int(r[1], 0)] = (r[2], int(r[3], 0), tgt)  # none, overlays(a,b): dsd could not tell
        mods.append(m)
    return mods


# --- normalizing (both sides, the same rules) -----------------------------------------------

def arm_pool_refs(code):
    refs = set()
    for i in range(0, len(code) - 3, 4):
        w = struct.unpack_from("<I", code, i)[0]
        if (w & 0x0E1F0000) == 0x041F0000:  # ldr rX, [pc, #+-imm12]
            refs.add(i + 8 + (w & 0xFFF) if w & 0x00800000 else i + 8 - (w & 0xFFF))
    return sorted(o for o in refs if 0 <= o and o + 4 <= len(code))


def thumb_pool_refs(code, phase):
    refs = set()
    for i in range(0, len(code) - 1, 2):
        hw = struct.unpack_from("<H", code, i)[0]
        if (hw & 0xF800) == 0x4800:  # ldr rX, [pc, #imm8*4]; pc aligned down to 4
            off = ((phase + i + 4) & ~3) + (hw & 0xFF) * 4 - phase
            if 0 <= off and off + 4 <= len(code):
                refs.add(off)
    return sorted(refs)


def thumb_bl(code, i):
    """(target offset, is blx) of a Thumb bl/blx pair at i, or None."""
    if i < 0 or i + 4 > len(code):
        return None
    hi, lo = struct.unpack_from("<HH", code, i)
    if (hi & 0xF800) != 0xF000 or (lo & 0xE800) != 0xE800:
        return None
    t = i + 4 + (((((hi & 0x7FF) << 11 | (lo & 0x7FF)) << 1) ^ 0x400000) - 0x400000)
    return t, not lo & 0x1000


ARM_CALLS = (0xEB, 0xFA, 0xFB)  # top byte of bl, and of blx (H bit 0 or 1): the linker turns bl into blx for Thumb targets


def normalize(mode, code, relocs, pool):
    """Code with what the linker fills in masked: call and branch targets, pool words, pc-relative load
    offsets. A call is written as bl whether it is bl or blx, since the linker rewrites bl into blx when the
    target turns out to be in the other mode."""
    buf = bytearray(code)
    if mode == "thumb":
        i = 0
        while i < len(buf) - 1:
            t = thumb_bl(buf, i)
            if t is not None:
                if not 0 <= t[0] < len(buf):
                    hi, lo = struct.unpack_from("<HH", buf, i)
                    buf[i:i + 4] = struct.pack("<HH", hi & 0xF800, 0xF800)  # blx -> bl
                i += 4
                continue
            if (struct.unpack_from("<H", buf, i)[0] & 0xF800) == 0x4800:
                buf[i] = 0
            i += 2
        for o in relocs:
            if 0 <= o and o + 4 <= len(buf):
                if thumb_bl(buf, o) is not None:
                    hi, lo = struct.unpack_from("<HH", buf, o)
                    buf[o:o + 4] = struct.pack("<HH", hi & 0xF800, 0xF800)  # blx -> bl
                else:
                    buf[o:o + 4] = bytes(4)
    else:
        for i in range(0, len(buf) - 3, 4):
            w = struct.unpack_from("<I", buf, i)[0]
            if (w & 0x0E000000) == 0x0A000000:  # b/bl/blx leaving the function
                if not 0 <= i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4) < len(buf):
                    buf[i:i + 3] = b"\0\0\0"
                    if buf[i + 3] in ARM_CALLS:
                        buf[i + 3] = 0xEB  # blx -> bl"
            elif (w & 0x0E1F0000) == 0x041F0000:  # pc-relative ldr offset
                buf[i] = 0
                buf[i + 1] &= 0xF0
        for o in relocs:
            if 0 <= o and o + 4 <= len(buf):
                w = struct.unpack_from("<I", buf, o)[0]
                n = 3 if (w & 0x0E000000) == 0x0A000000 else 4
                buf[o:o + n] = bytes(n)
                if n == 3 and buf[o + 3] in ARM_CALLS:
                    buf[o + 3] = 0xEB  # blx -> bl
    for o in pool:
        buf[o:o + 4] = bytes(4)
    return bytes(buf)


def branch_target(module, addr, mode):
    """Absolute target of the bl/blx (or b) at addr in a module, with the condition and H bits."""
    off = addr - module.base
    if mode == "thumb":
        t = thumb_bl(module.code, off)
        if t is None:
            return None
        target = module.base + t[0]
        return target & ~3 if t[1] else target
    if off < 0 or off + 4 > len(module.code):
        return None
    w = struct.unpack_from("<I", module.code, off)[0]
    if (w & 0x0E000000) != 0x0A000000:
        return None
    target = addr + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4)
    if w >> 28 == 0xF:  # blx: the H bit adds a halfword
        target += (w >> 23) & 2
    return target


def rom_word(module, addr):
    off = addr - module.base
    return struct.unpack_from("<I", module.code, off)[0] if 0 <= off and off + 4 <= len(module.code) else None


# --- the library side -----------------------------------------------------------------------

@dataclass(eq=False)
class OFunc:
    key: str
    name: str
    obj: elf.Obj
    sym: elf.Symbol
    group: str          # the section name it is laid out in: .text, .itcm, ...
    obj_off: int        # offset in the object's layout of that group
    mode: str
    code: bytes
    relocs: list        # [(offset in function, Reloc)]
    pool: list          # [(offset, word, relocated)]
    body: bytes         # normalized


def sym_key(obj, sym):
    return f"{obj.member}:{sym.name}" if sym.local else sym.name


def layout(obj, want):
    """{section index: (group, offset)} and {group: size} for the sections `want` accepts,
    laid out per section name in file order, each aligned."""
    offs, size = {}, {}
    for s in obj.sections:
        if not want(s):
            continue
        a = max(s.align, 1)
        cur = (size.get(s.name, 0) + a - 1) // a * a
        offs[s.index] = (s.name, cur)
        size[s.name] = cur + s.size
    return offs, size


def is_code(s):
    return bool(s.flags & elf.SHF_ALLOC and s.flags & elf.SHF_EXECINSTR)


def is_data(s):
    return bool(s.flags & elf.SHF_ALLOC and not s.flags & elf.SHF_EXECINSTR and s.size)


def leaves(w):
    """The ARM word is an unconditional transfer of control: nothing falls through it."""
    if w >> 28 != 0xE:
        return False
    return ((w & 0x0FFFFFF0) == 0x012FFF10 or (w & 0x0F000000) == 0x0A000000         # bx; b
            or (w & 0x0E108000) == 0x08108000 or (w & 0x0C10F000) == 0x0410F000      # ldm with pc; ldr pc
            or ((w & 0x0C00F000) == 0x0000F000 and (w & 0x01900000) != 0x01100000))  # data processing into pc


def entries(obj):
    """obj.functions(), with a section that is one function symbol over several functions read as those.

    The FP archives of CodeWarrior 1.2 are assembled so: _d_itod.o is one .text of 0x7c bytes, the function
    symbol _d_utod covers all of it, and _d_itod is a global label without type or size at 0x3c. CodeWarrior
    2.0 has the same code as two function symbols. dsd sees two functions in the ROM, so the 0x7c bytes
    match nothing by size. A global label in such a section starts a function when
      - the word before it is an unconditional transfer of control (nothing falls into it), and
      - no branch without link in the section goes to it (that is a shared tail, not an entry).
    Of several labels at one offset the first in the symbol table names the function; the others stay
    labels, as in 2.0. Measured on the eight FP archives of 1.2 against 2.0 sp1 patch 5: 136 sections are
    split, 128 into exactly the functions 2.0 has; the other 8 are _ll_div.o, where 1.2 has two entries
    more than 2.0 has function symbols. ARM code only; a section with a Thumb symbol is left as it is."""
    fns = obj.functions()
    # Only an object whose code is one section. CodeWarrior 2.0's _ll_div.o has two, each one function symbol
    # with a second entry a few words in (_ll_div in _ll_mod, _ull_mod in _ull_div); dsd keeps such a pair as
    # one function in about half the games, and there the whole symbol is what matches (measured: splitting
    # these loses 77 seeds over the fleet and gains 136 names, 74 of them at addresses inside a function).
    if sum(1 for s in obj.sections if is_code(s)) != 1:
        return fns
    per_sec = collections.Counter(s.shndx for s in fns)
    out = []
    for sym in fns:
        sec = obj.sections[sym.shndx]
        labels = [s for s in obj.symbols if s.shndx == sym.shndx and s.name and s.type == 0 and s.bind == 1
                  and 0 < s.value < sec.size and s.value % 4 == 0 and not s.thumb]
        if (per_sec[sym.shndx] != 1 or sym.value or sym.size != sec.size or sym.thumb or sec.size % 4
                or len(sec.data) != sec.size or not labels):
            out.append(sym)
            continue
        words = struct.unpack_from(f"<{sec.size // 4}I", sec.data)
        tails = {i * 4 + 8 + (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4
                 for i, w in enumerate(words) if (w & 0x0F000000) == 0x0A000000}
        starts = {0: sym}
        for s in sorted(labels, key=lambda s: s.index):
            if s.value not in starts and s.value not in tails and leaves(words[s.value // 4 - 1]):
                starts[s.value] = s
        offs = sorted(starts) + [sec.size]
        out += [replace(starts[o], value=o, size=n - o, type=sym.type) for o, n in zip(offs, offs[1:])]
    return out


class Library:
    def __init__(self, dirs):
        self.objs, self.funcs = [], []
        self.obj = {}                                     # label -> Obj
        self.by_key = collections.defaultdict(list)       # key -> [OFunc]
        self.by_label_key = {}                            # (label, key) -> OFunc
        self.by_group = collections.defaultdict(list)     # (label, group) -> [OFunc] by obj_off
        self.group_size = {}                              # (label, group) -> size
        self.data_offs = {}                               # label -> {section index: (group, off)}
        self.data_size = {}                               # (label, group) -> size
        self.data_keys = collections.defaultdict(list)    # global data name -> [(label, Symbol)]
        for d in dirs:
            for p in sorted(d.iterdir()):
                if p.suffix in (".a", ".o"):
                    for obj in elf.read_objects(p):
                        self.add(obj)

    def add(self, obj):
        self.objs.append(obj)
        self.obj[obj.label] = obj
        offs, size = layout(obj, is_code)
        doffs, dsize = layout(obj, is_data)
        self.data_offs[obj.label] = doffs
        for g, n in size.items():
            self.group_size[(obj.label, g)] = n
        for g, n in dsize.items():
            self.data_size[(obj.label, g)] = n
        for sym in entries(obj):
            if sym.shndx not in offs:
                continue
            sec = obj.sections[sym.shndx]
            code = sec.data[sym.value:sym.value + sym.size]
            if len(code) != sym.size:
                continue
            mode = "thumb" if sym.thumb else "arm"
            rel = [(r.offset - sym.value, r) for r in obj.relocs.get(sym.shndx, ())
                   if sym.value <= r.offset < sym.value + sym.size]
            refs = thumb_pool_refs(code, sym.value & 3) if mode == "thumb" else arm_pool_refs(code)
            sites = {o for o, _ in rel}
            pool = [(o, struct.unpack_from("<I", code, o)[0], o in sites) for o in refs]
            group, off = offs[sym.shndx]
            f = OFunc(sym_key(obj, sym), sym.name, obj, sym, group, off + sym.value, mode, code, rel, pool,
                      normalize(mode, code, [o for o, _ in rel], refs))
            self.funcs.append(f)
            self.by_key[f.key].append(f)
            self.by_label_key[(obj.label, f.key)] = f
            self.by_group[(obj.label, group)].append(f)
            self.by_group[(obj.label, group)].sort(key=lambda f: f.obj_off)
        for sym in obj.data_symbols():
            if sym.shndx in doffs and not sym.local and sym.name:
                self.data_keys[sym.name].append((obj.label, sym))


def named(sym):
    return bool(sym.name) and sym.name[0] not in "@$."


class Modules:
    """Address lookups across the modules."""
    def __init__(self, modules):
        self.mods = modules
        self.mod = {m.name: m for m in modules}
        self.disagree = collections.Counter()  # dsd's relocs.txt against the bytes: kind -> count

    def module_of(self, addr, prefer, data=False, site=None):
        """The module holding addr. site = (module, address) of the call or pointer that reaches addr: dsd's
        relocs.txt then names the module, which also resolves calls between overlays sharing an address range."""
        r = self.mod[site[0]].relocs.get(site[1]) if site and site[0] in self.mod else None
        if r:
            if r[0] != "load" and (r[1] & ~1) != (addr & ~1) and (r[1] & ~3) != (addr & ~3):  # a load's to: has the addend
                self.disagree["target address"] += 1  # the bytes win: dsd's analysis has its own errors
            elif r[2] in self.mod and self.mod[r[2]].contains(addr, data):
                return r[2]
            elif r[2] and not (r[2] in self.mod and self.mod[r[2]].contains(addr, True)):
                self.disagree["module"] += 1  # (a pointer into the module's .bss is no disagreement)
        if prefer in self.mod and self.mod[prefer].contains(addr, data):
            return prefer
        for m in self.mods:
            if m.kind in ("main", "itcm", "dtcm") and m.contains(addr, data):
                return m.name
        return None

    @staticmethod
    def is_bl(m, addr, mode):
        """True for bl (same mode), False for blx (switches mode)."""
        off = addr - m.base
        if mode == "thumb":
            return bool(struct.unpack_from("<H", m.code, off + 2)[0] & 0x1000)
        return struct.unpack_from("<I", m.code, off)[0] >> 28 != 0xF
