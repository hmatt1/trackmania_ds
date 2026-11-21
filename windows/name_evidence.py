"""python windows/name_evidence.py [0xADDR ...]: what the libraries say about an address.

For each address (default: the 14 names taken from the old project) it prints
  bytes    the library functions whose code is byte for byte (masked, as the matcher compares) the ROM
           function at the address
  callers  how library code refers to the address: every function the matcher placed with the library's exact
           bytes has relocations that NAME what it calls or points to. Where such a relocation lands on the
           address, the symbol name is a vote. This is the matcher's own `call`/`pointer` evidence, also for
           names no library defines (which the matcher cannot give).
  stub     when the code is `ldr r3, [pc]; bx r3; .word T` (a jump stub), the same for T.
  dsd      who calls the address according to relocs.txt, split into named and unnamed callers.
"""
import collections
import os
import re
import struct
import sys
import tomllib
from pathlib import Path

HERE = Path(os.path.abspath(__file__)).parent
ROOT = HERE.parent
sys.path.insert(0, os.path.join(str(ROOT), "tools", "bootstrap"))  # through the link: ds_lib takes ROOT from its path
import ds_lib as am  # noqa: E402
from filetypes import elf, manifest  # noqa: E402

DEFAULT = [0x02028a6c, 0x02029d0c, 0x02029f84, 0x0202a5b4, 0x0203b758, 0x02077200, 0x02077208, 0x02077210,
           0x02077270, 0x02077278, 0x02077280, 0x02077288, 0x020e55b4, 0x020f35c0]
DEFNAME = re.compile(r"^(func|data|bss)_")

data = manifest.load(am.ROOT / "manifest.toml")
mods = am.load_modules(data)
lib = am.Library([d for ds in manifest.prebuilt_dirs(data, am.ROOT).values() for d in ds])
M = {m.name: m for m in mods}
main = M["main"]


def selfmask(mode, body):  # as auto_matcher.selfmask
    buf = bytearray(body)
    if mode == "thumb":
        for i in range(0, len(buf) - 3, 2):
            t = am.thumb_bl(buf, i)
            if t and t[0] == 0:
                hi, lo = struct.unpack_from("<HH", buf, i)
                buf[i:i + 4] = struct.pack("<HH", hi & 0xF800, 0xF800)
    else:
        for i in range(0, len(buf) - 3, 4):
            w = struct.unpack_from("<I", buf, i)[0]
            if (w & 0x0F000000) == 0x0B000000 or (w >> 25) == 0x7D:
                t = i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4) + ((w >> 23) & 2 if (w >> 25) == 0x7D else 0)
                if t == 0:
                    buf[i:i + 3] = b"\0\0\0"
                    if buf[i + 3] in am.ARM_CALLS:
                        buf[i + 3] = 0xEB
    return bytes(buf)


def rom_body(m, addr, mode, size):
    code = m.code[addr - m.base:addr - m.base + size]
    if len(code) != size:
        return None
    refs = am.thumb_pool_refs(code, addr & 3) if mode == "thumb" else am.arm_pool_refs(code)
    return selfmask(mode, am.normalize(mode, code, (), refs))


def thunk_target(m, a):  # the linker's 12-byte interworking thunks, as auto_matcher.thunk_target
    off = a - m.base
    if off < 0 or off + 12 > len(m.code) or a & 3:
        return None
    w0, w1, w2 = struct.unpack_from("<III", m.code, off)
    if w0 == 0x46C04778 and w1 == 0xE51FF004:
        return w2 & ~3
    if w0 == 0xE59FC000 and w1 == 0xE12FFF1C:
        return w2 & ~1
    return None


def stub_target(m, a):
    """T of the 8-byte Thumb stub `ldr r3, [pc, #0]; bx r3; .word T`."""
    off = a - m.base
    if 0 <= off and off + 8 <= len(m.code) and m.code[off:off + 4] == bytes.fromhex("004b1847"):
        return struct.unpack_from("<I", m.code, off + 4)[0]
    return None


# every function the matcher placed whose ROM bytes are exactly the library's
log = tomllib.loads((am.ROOT / "build/automatcher_log.toml").read_text(encoding="utf-8"))
votes = collections.defaultdict(lambda: collections.defaultdict(list))  # address -> symbol -> [voter]
used = 0
for c in log["candidate"]:
    if c["band"] != "sure" or c["mode"] == "data" or not c.get("objs"):
        continue
    m = M.get(c["module"])
    want = c["objs"][0].replace("\\", "/")
    fs = [f for f in lib.by_key.get(c["key"], ()) if f.obj.label.replace("\\", "/").endswith(want.split("/")[-1])]
    f = next((f for f in fs if rom_body(m, c["addr"], f.mode, len(f.code)) == selfmask(f.mode, f.body)), None)
    if f is None:
        continue
    used += 1
    for off, r in f.relocs:
        name = am.sym_key(f.obj, r.symbol)
        if r.type in elf.BRANCH_RELOCS:
            t = am.branch_target(m, c["addr"] + off, f.mode)
            if t is None:
                continue
            votes[t][name].append(c["name"])
            via = thunk_target(m, t) if m.contains(t) else None
            if via is not None:
                votes[via][name + " (through a linker thunk)"].append(c["name"])
        elif r.type == elf.R_ARM_ABS32 and am.named(r.symbol):
            w = am.rom_word(m, c["addr"] + off)
            if w is not None:
                votes[((w - r.addend) & 0xFFFFFFFF) & ~1][name + " (pointer)"].append(c["name"])

lib_index = collections.defaultdict(set)
for f in lib.funcs:
    lib_index[(f.mode, len(f.code), selfmask(f.mode, f.body))].add((f.key, os.path.basename(f.obj.label)))

names = {}
for m in mods:
    for a, n, mode, size in m.funcs:
        names[(m.name, a)] = (n, mode, size)
    for a, (n, k) in m.data.items():
        names.setdefault((m.name, a), (n, k, 0))
callers = collections.defaultdict(list)
for m in mods:
    for frm, (kind, to, tm) in m.relocs.items():
        callers[to & ~1].append((m, frm, kind))


def owner(m, addr):
    import bisect
    i = bisect.bisect_right(m.funcs, (addr, "￿")) - 1
    return m.funcs[i][1] if i >= 0 and m.funcs[i][0] <= addr < m.funcs[i][0] + m.funcs[i][3] else "?"


def show_votes(a, indent="    "):
    v = votes.get(a)
    if not v:
        print(f"{indent}callers  no exactly matched library function refers to it")
        return
    for sym, who in sorted(v.items(), key=lambda kv: -len(kv[1])):
        ex = ", ".join(sorted(set(who))[:5])
        print(f"{indent}callers  {len(who):3d} reference(s) name it {sym!r}: from {len(set(who))} function(s), e.g. {ex}")


def report(a):
    n = names.get(("main", a))
    print(f"\n{a:#010x}  now {n[0] if n else '(no symbol)'}  {n[1] if n else ''}{f', size {n[2]:#x}' if n and n[2] else ''}")
    if n and n[1] in ("arm", "thumb"):
        hits = lib_index.get((n[1], n[2], rom_body(main, a, n[1], n[2])), ())
        print("    bytes    " + ("; ".join(f"{k} in {o}" for k, o in sorted(hits)) if hits else "no library function has these bytes"))
    show_votes(a)
    t = stub_target(main, a)
    if t is not None:
        tn = names.get(("main", t & ~1))
        print(f"    stub     jumps to {t:#010x}: {tn[0] if tn else '(no symbol)'}")
        show_votes(t & ~1, "             ")
    cs = callers.get(a, [])
    named = collections.Counter(owner(m, frm) for m, frm, kind in cs)
    lib_c = {k: v for k, v in named.items() if not DEFNAME.match(k) and k != "?"}
    print(f"    dsd      {len(cs)} reference(s) in relocs.txt, {sum(lib_c.values())} from named functions"
          + (": " + ", ".join(f"{k} x{v}" for k, v in sorted(lib_c.items(), key=lambda kv: -kv[1])[:8]) if lib_c else ""))


print(f"{used} matched library functions with the library's exact bytes were read for their relocations")
for a in ([int(x, 16) for x in sys.argv[1:]] or DEFAULT):
    report(a)
