#!/usr/bin/env python3
"""Show ROM code and library code side by side. Read-only; does not run the matcher.

  cd <game folder>   (manifest.toml already the variant wanted)
  python <repo>/tools/fleet/peek.py rom <module> <addr> [size]     disassemble a ROM function (dsd's size)
  python <repo>/tools/fleet/peek.py lib <key> [archive substring]  disassemble every build of a library function
  python <repo>/tools/fleet/peek.py cmp <module> <addr> <key> [archive substring]
        for each build of key: same size? same bytes after the matcher's masking? and for every call
        relocation, where the ROM's call at that offset goes

Uses the game's own tools/bootstrap/ds_lib.py (the matcher's readers and masking) and capstone.
"""
import os, struct, sys
sys.path.insert(0, os.path.join(os.getcwd(), "tools", "bootstrap"))
import ds_lib as am
from filetypes import elf, manifest
import capstone

data = manifest.load(am.ROOT / os.environ.get("PEEK_MANIFEST", "manifest.toml"))  # e.g. PEEK_MANIFEST=manifest.E.toml
mods = {m.name: m for m in am.load_modules(data)}
_lib = None


def lib():
    global _lib
    if _lib is None:
        _lib = am.Library([d for ds in manifest.prebuilt_dirs(data, am.ROOT).values() for d in ds])
    return _lib


def dis(code, addr, mode, marks=None):
    md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if mode == "thumb" else capstone.CS_MODE_ARM)
    md.skipdata = True
    for i in md.disasm(code, addr):
        note = (marks or {}).get(i.address - addr, "")
        print(f"    {i.address:08x}  {i.bytes[::-1].hex() if len(i.bytes) == 4 and mode != 'thumb' else i.bytes.hex():<8}  {i.mnemonic:<7} {i.op_str:<28} {note}")


def rom_func(mn, addr):
    m = mods[mn]
    d = m.func_at(addr)
    return m, d


def selfbody(m, addr, mode, size):
    code = m.code[addr - m.base:addr - m.base + size]
    refs = am.thumb_pool_refs(code, addr & 3) if mode == "thumb" else am.arm_pool_refs(code)
    return am.normalize(mode, code, (), refs)


def cmd_rom(mn, addr, size=None):
    m, d = rom_func(mn, addr)
    mode = d[2] if d else "arm"
    size = size or (d[3] if d else 0x40)
    print(f"ROM {mn} {addr:#010x} dsd: {d[1] if d else '(no function starts here)'} {mode} size {size:#x}")
    code = m.code[addr - m.base:addr - m.base + size]
    marks = {}
    for o in range(0, size - 3, 2 if mode == "thumb" else 4):
        t = am.branch_target(m, addr + o, mode)
        if t is not None and not addr <= t < addr + size:
            marks[o] = f"-> {t:#010x}"
    dis(code, addr, mode, marks)


def builds(key, sub=None):
    return [f for f in lib().by_key.get(key, ()) if not sub or sub in f.obj.label]


def cmd_lib(key, sub=None):
    for f in builds(key, sub):
        print(f"LIB {key} in {os.path.basename(f.obj.label)} {f.mode} size {len(f.code):#x} group {f.group} off {f.obj_off:#x}")
        marks = {o: f"reloc {r.type} {am.sym_key(f.obj, r.symbol)}" for o, r in f.relocs}
        dis(f.code, 0, f.mode, marks)


def cmd_cmp(mn, addr, key, sub=None):
    m, d = rom_func(mn, addr)
    print(f"ROM {mn} {addr:#010x} dsd: {d and d[1]} {d and d[2]} size {d and hex(d[3])}")
    for f in builds(key, sub):
        n = len(f.code)
        same = selfbody(m, addr, f.mode, n) == f.body
        raw = m.code[addr - m.base:addr - m.base + n] == f.code
        print(f"  {os.path.basename(f.obj.label)} {f.mode} size {n:#x}: dsd size {'equal' if d and d[3] == n else 'differs'}; "
              f"masked bytes {'equal' if same else 'DIFFER'}; raw bytes {'equal' if raw else 'differ'}")
        for o, r in f.relocs:
            tk = am.sym_key(f.obj, r.symbol)
            if r.type in elf.BRANCH_RELOCS:
                t = am.branch_target(m, addr + o, f.mode)
                print(f"      +{o:#x} library calls {tk}; ROM goes to {t if t is None else hex(t)}")
            elif r.type == elf.R_ARM_ABS32:
                w = am.rom_word(m, addr + o)
                print(f"      +{o:#x} library points to {tk}+{r.addend:#x}; ROM word {w if w is None else hex(w)}")


a = sys.argv[1:]
if a[0] == "rom":
    cmd_rom(a[1], int(a[2], 0), int(a[3], 0) if len(a) > 3 else None)
elif a[0] == "lib":
    cmd_lib(a[1], a[2] if len(a) > 2 else None)
elif a[0] == "cmp":
    cmd_cmp(a[1], int(a[2], 0), a[3], a[4] if len(a) > 4 else None)
