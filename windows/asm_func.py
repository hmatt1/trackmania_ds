"""A ROM function as the body of an mwcc `asm` function, for a unit linked from source while a function of it does
not match yet.

    python windows/asm_func.py [--ov N] <addr> [--member Class] [-o out.inc]

Prints (or writes) the instructions, one per line, for `asm <type> f(...) { #include "..." }`: branches inside the
function become labels (@L<offset>), calls and literal-pool words name their relocation targets (relocs.txt and
symbols.txt), and loads from the pool become `ldr rX, =<value>` (mwcc puts the pool after the function, in the order
of first use; the script stops when the ROM's pool is in another order). With --member, a call to another member of
that class is written by its short name (mwcc looks it up in the class); every other named target is written by its
symbol name, and the C declarations those need (`extern "C"`) are printed on stderr, or with -o, written as a comment
at the top of the file.

The syntax is GNU objdump's (match.disassemble) turned into the older one mwcc's assembler reads: push/pop as
stmfd/ldmfd, sl and fp as r10 and r11, lsl/lsr/asr/ror as mov with a shift, ldm/stm with ia, condition codes before the size letters (ldreqb).

A Thumb function is for a unit compiled as Thumb (the game's -thumb, or after nitro/code16.h). There mwcc reads the
pre-UAL syntax: no `s` on adds/movs/lsls/..., `mov rd, rm` of two low registers assembles as `add rd, rm, #0` (so
objdump's `movs rd, rm`, 0x00xx, is written `lsl rd, rm, #0`), lsr/asr #32 as #0, swi for svc, ldmia always with
`!`, `bl` to a Thumb target and `blx` to an ARM one (R_ARM_THM_XPC22), `bl @label` inside the function (mwcc's long
branch), `add rX, pc, #n` and `ldr rX, [pc, #n]` as written (no adr, no `ldr rX, label`), sp immediates only
positive. Data: only `dcd <value or symbol>`, not aligned by itself (no .word/.short/dcw/.align); a halfword of data
is written as the instruction with its bits (`nop` is 0x46c0, mwcc's padding). `ldr rX, =v` makes one pool after
the function (values shared, a nop first to align it). So the script follows the code from the entry (branches,
mwcc's `add pc, rX` switch with its halfword table after it) and treats the rest as data: when the data is just
that one pool at the end, in the order of first use, the loads are `ldr rX, =value`; otherwise (pools in the middle
of a long function, switch tables, adr) the ROM's layout is written as it is, loads from pc as `ldr rX, [pc, #n]`
and the words as dcd. Symbols with `$` or without a name (a bare address) cannot be written: the script stops.
"""
import os
import re
import struct
import subprocess
import sys
import tempfile
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match as M  # noqa: E402

CONDS = ("eq", "ne", "cs", "hs", "cc", "lo", "mi", "pl", "vs", "vc", "hi", "ls", "ge", "lt", "gt", "le", "al")
SHIFTS = ("lsl", "lsr", "asr", "ror")
# names the SDK's headers declare already
C_NAMES = re.compile(r"^(FX_|VEC_|MTX_|MI_|OS_|G3_|GX_)")


def disassemble(b, thumb=False, base=0):
    """{offset: (hex, instruction)}, like match.disassemble but not cut short (register lists are long)."""
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(b)
    try:
        extra = ["-M", "force-thumb", f"--adjust-vma={base:#x}"] if thumb else []
        out = subprocess.run([M.objdump(), "-D", "-b", "binary", "-m", "arm"] + extra + [f.name],
                             capture_output=True, text=True).stdout
    finally:
        os.unlink(f.name)
    rows = {}
    for ln in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2,8} ?)+)\s+(.*)", ln)
        if m:
            rows[int(m.group(1), 16)] = (m.group(2).strip(), re.sub(r"\s+", " ", m.group(3)).split(";")[0].strip())
    return rows


def split_mnemonic(m):
    """'lslsne' -> ('lsl', 's', 'ne'); 'ldrsheq' -> ('ldr', 'sh', 'eq'); 'popgt' -> ('pop', '', 'gt')."""
    if m[:1] == "b" and m[1:] in CONDS:   # blt, bls: b with a condition, not bl
        return "b", "", m[1:]
    for base in sorted(("push", "pop", "ldm", "stm", "ldr", "str", "mov", "mvn", "add", "adc", "sub", "sbc", "rsb",
                        "rsc", "and", "orr", "eor", "bic", "cmp", "cmn", "tst", "teq", "mul", "mla", "umull",
                        "umlal", "smull", "smlal", "clz", "blx", "bl", "bx", "b", "swi", "svc") + SHIFTS,
                       key=len, reverse=True):
        if m.startswith(base):
            rest = m[len(base):]
            for c in CONDS:
                if rest.endswith(c) and rest[:-len(c)] in ("", "s", "b", "h", "sh", "sb", "d", "ia", "ib", "da",
                                                              "db", "fd", "ed", "fa", "ea", "bt", "t"):
                    return base, rest[:-len(c)], c
            if rest in ("", "s", "b", "h", "sh", "sb", "d", "ia", "ib", "da", "db", "fd", "ed", "fa", "ea", "bt", "t"):
                return base, rest, ""
    return None


def convert(addr, member=None):
    funcs = {a: (s, n, m) for a, s, n, m in M.rom_functions()}
    size, name, mode = funcs[addr]
    if mode == "thumb":
        return convert_thumb(addr, size, name, member)
    if mode != "arm":
        sys.exit(f"{addr:#x} is {mode}: only ARM and Thumb functions")
    b = M.rom()[addr - M.ROM_BASE: addr - M.ROM_BASE + size]
    rows = disassemble(b)
    rel = M.rom_relocs(addr, size)
    # the pool: words loaded pc-relative
    pool = {}
    for off, (_, ins) in rows.items():
        m = re.match(r"ldr\w* (\w+), \[pc, #(-?\d+)\]", ins)
        if m:
            pool[off + 8 + int(m.group(2))] = None
    pool_start = min(pool) if pool else size
    if any(o < pool_start for o in rows if o >= pool_start) or (pool and max(pool) + 4 != size):
        sys.exit("the pool is not one block at the end")
    for o in range(pool_start, size, 4):
        if o not in pool:
            sys.exit(f"pool word at {o:#x} is not loaded")
    labels = set()
    for off, (_, ins) in rows.items():
        m = re.match(r"(b|bl|blx)(\w*) 0x([0-9a-f]+)$", ins)
        if m and off < pool_start and off not in rel:
            labels.add(int(m.group(3), 16))
    decls = {}

    def target(off):
        t = rel[off]
        mm = re.match(r"_ZNK?(\d+)(\w+?)(\d+)(func_[0-9a-f]{8})", t)
        if member and mm and mm.group(2)[:int(mm.group(1))] == member:
            return mm.group(4)
        if not C_NAMES.match(t):
            decls[t] = None
        return t

    out = []
    order = []
    for off in sorted(rows):
        if off >= pool_start:
            break
        _, ins = rows[off]
        if off in labels:
            out.append(f"@L{off:x}:")
        mn, _, ops = ins.partition(" ")
        # mwcc's assembler knows r10 and r11 only by number
        ops = re.sub(r"\bsl\b", "r10", re.sub(r"\bfp\b", "r11", ops.strip()))
        sp = split_mnemonic(mn)
        if sp is None:
            sys.exit(f"{off:#x}: cannot read {ins!r}")
        base, size_s, cond = sp
        m = re.match(r"(\w+), \[pc, #(-?\d+)\]$", ops)
        if base == "ldr" and m:
            w = off + 8 + int(m.group(2))
            val = rel[w] if w in rel else f"{struct.unpack('<I', b[w:w + 4])[0]:#x}"
            if w in rel:
                val = target(w)
            if w not in order:
                order.append(w)
            out.append(f"    ldr{cond} {m.group(1)}, ={val}")
            continue
        if base in ("b", "bl", "blx") and re.match(r"0x[0-9a-f]+$", ops):
            dest = target(off) if off in rel else f"@L{int(ops, 16):x}"
            out.append(f"    {base}{cond} {dest}")
            continue
        if base == "push":
            out.append(f"    stm{cond}fd sp!, {ops}")
            continue
        if base == "pop":
            out.append(f"    ldm{cond}fd sp!, {ops}")
            continue
        if base in ("ldm", "stm"):
            out.append(f"    {base}{cond}{size_s or 'ia'} {ops}")
            continue
        if base in SHIFTS:
            rd, rm, amt = [x.strip() for x in ops.split(",", 2)]
            out.append(f"    mov{cond}{size_s} {rd}, {rm}, {base} {amt}")
            continue
        out.append(f"    {base}{cond}{size_s} {ops}")
    if order != sorted(order):
        sys.exit(f"the pool is not in the order of first use: {[hex(o) for o in order]}")
    return name, out, list(decls)


def _sext(v, bits):
    return v - (1 << bits) if v & (1 << (bits - 1)) else v


def thumb_flow(b, size):
    """The Thumb instructions reached from the entry ({offset: length}) and the targets of the branches; every other
    halfword is data (literal pools, their alignment, the halfword tables of a switch)."""
    h = lambda o: struct.unpack_from("<H", b, o)[0]  # noqa: E731
    code, todo, labels = {}, [0], set()
    while todo:
        o = todo.pop()
        while 0 <= o < size and o not in code:
            w = h(o)
            if (w & 0xf800) == 0xf000 and o + 4 <= size and (h(o + 2) & 0xe800) == 0xe800:   # bl/blx pair
                code[o] = 4
                t = o + 4 + _sext(((w & 0x7ff) << 12) | ((h(o + 2) & 0x7ff) << 1), 23)
                if 0 < t < size and h(o + 2) & 0x1000:   # a bl inside the function: mwcc's long branch
                    labels.add(t)
                    todo.append(t)
                    break
                o += 4
                continue
            code[o] = 2
            if (w & 0xf000) == 0xd000 and (w >> 8) & 0xf < 0xe:          # b<cond>
                t = o + 4 + 2 * _sext(w & 0xff, 8)
                labels.add(t)
                todo.append(t)
            elif (w & 0xf800) == 0xe000:                                   # b
                t = o + 4 + 2 * _sext(w & 0x7ff, 11)
                labels.add(t)
                todo.append(t)
                break
            elif (w & 0xff00) == 0xbd00 or (w & 0xff87) == 0x4700:         # pop {.., pc}, bx
                break
            elif (w & 0xfc00) == 0x4400 and (w >> 8) & 3 in (0, 2) and (w & 7) | ((w >> 4) & 8) == 15:
                if (w >> 8) & 3 == 2:                                      # mov pc, rX
                    break
                # add pc, rX: mwcc's switch, a table of halfword offsets from pc right after it, as many as the
                # `cmp rX, #n` before it allows (else up to the first case)
                end, t = size, o + 2
                cmp = next((h(p) & 0xff for p in range(o - 2, max(o - 20, -2), -2) if (h(p) & 0xf800) == 0x2800),
                           None)
                if cmp is not None:
                    end = min(end, t + 2 * (cmp + 1))
                while t < end:
                    c = o + 4 + _sext(h(t), 16)
                    if not (o + 2 < c < size) or c % 2:
                        sys.exit(f"{o:#x}: cannot read the switch table at {t:#x}")
                    end = min(end, c)
                    todo.append(c)
                    t += 2
                break
            o += 2
    return code, labels


def thumb_ins(mn, ops, hexs):
    """objdump's (UAL) Thumb instruction in the older syntax mwcc reads, or None."""
    mn = mn[:-2] if mn.endswith(".n") else mn
    regs = re.findall(r"\b(r\d+|sl|fp|ip|sp|lr|pc)\b", ops)
    ops = re.sub(r"\bip\b", "r12", re.sub(r"\bsl\b", "r10", re.sub(r"\bfp\b", "r11", ops)))
    enc = int(hexs.replace(" ", "")[:4], 16) if hexs else 0
    if (enc & 0xfc00) == 0x4400 and (enc >> 8) & 3 != 3 and (enc & 0x80) == 0 and (enc & 0x40) == 0:
        return None   # a hi-register add/cmp/mov of two low registers: mwcc writes the low-register form
    if mn == "movs" and re.match(r"r[0-7], r[0-7]$", ops):
        return f"lsl {ops}, #0"
    if mn in ("lsrs", "asrs") and ops.endswith("#32"):
        ops = ops[:-3] + "#0"
    if mn in ("adds", "subs", "movs", "lsls", "lsrs", "asrs", "rors", "ands", "orrs", "eors", "bics", "mvns",
              "negs", "muls", "adcs", "sbcs"):
        mn = mn[:-1]
        if mn == "mul":
            p = [x.strip() for x in ops.split(",")]
            if len(p) == 3 and p[0] == p[2]:
                ops = f"{p[0]}, {p[1]}"
    elif mn == "svc":
        mn = "swi"
    elif mn == "ldmia" and "!" not in ops:
        ops = ops.replace(",", "!,", 1)
    elif mn not in ("add", "sub", "mov", "cmp", "cmn", "tst", "ldr", "ldrb", "ldrh", "ldrsb", "ldrsh", "str",
                    "strb", "strh", "push", "pop", "stmia", "ldmia", "bx", "blx", "nop", "bkpt"):
        return None
    if mn == "mov" and len(regs) == 2 and all(re.match(r"r[0-7]$", r) for r in regs):
        return None
    return f"{mn} {ops}".strip()


def convert_thumb(addr, size, name, member=None):
    b = M.rom()[addr - M.ROM_BASE: addr - M.ROM_BASE + size]
    rel = M.rom_relocs(addr, size)
    code, labels = thumb_flow(b, size)
    rows = {}
    o = 0
    while o < size:   # the code in runs, each disassembled on its own (data between would shift objdump off)
        if o not in code:
            o += 2
            continue
        e = o
        while e in code:
            e += code[e]
        rows.update(disassemble(b[o:e], thumb=True, base=o))
        o = e
    decls = {}

    def target(off):
        t = rel[off]
        mm = re.match(r"_ZNK?(\d+)(\w+?)(\d+)(func_[0-9a-f]{8})", t)
        if member and mm and mm.group(2)[:int(mm.group(1))] == member:
            return mm.group(4)
        if not re.match(r"[A-Za-z_]\w*$", t):
            sys.exit(f"{off:#x}: the target {t} has no name mwcc's assembler can write (symbols.txt)")
        if not C_NAMES.match(t):
            decls[t] = None
        return t

    def word(w):
        if w in rel and not rel[w].startswith("0x"):
            return target(w)
        return f"{struct.unpack_from('<I', b, w)[0]:#x}"

    # the loads from pc, and whether the data is only the pool at the end, in the order of first use: then
    # `ldr rX, =value` and mwcc makes the pool (with a nop before it to align it), else the ROM's layout as it is
    loads = {}
    for off in sorted(rows):
        m = re.match(r"ldr (\w+), \[pc, #(\d+)\]$", rows[off][1])
        if m:
            loads[off] = ((off + 4) & ~3) + int(m.group(2))
    covered = {c + k for c, n in code.items() for k in range(0, n, 2)}
    data = [o for o in range(0, size, 2) if o not in covered]
    end = max(c + n for c, n in code.items())
    pool_start = end + end % 4
    order = []
    for off in sorted(loads):
        if loads[off] not in order:
            order.append(loads[off])
    vals = [word(w) for w in order]
    pooled = (all(o >= end for o in data) and order == list(range(pool_start, size, 4))
              and (end % 4 == 0 or b[end:end + 2] == b"\xc0\x46") and len(set(vals)) == len(vals)
              and not any(re.match(r"add \w+, pc, #", ins) for _, ins in rows.values()))
    # calls and branches inside the function go to labels
    for off, (_, ins) in rows.items():
        m = re.match(r"b\w*? 0x([0-9a-f]+)$", ins.replace(".n ", " "))
        if m and (off not in rel or 0 < int(m.group(1), 16) < size):
            if int(m.group(1), 16) not in code:
                sys.exit(f"{off:#x}: {ins!r} goes out of the function to no symbol")
            labels.add(int(m.group(1), 16))
    out = []
    o = 0
    while o < size:
        if o in labels:
            out.append(f"@L{o:x}:")
        if o in code:
            hexs, ins = rows[o]
            mn, _, ops = ins.partition(" ")
            m = re.match(r"(b\w*?)(?:\.n)? 0x([0-9a-f]+)$", ins)
            if o in loads and pooled:
                out.append(f"    ldr {ops.split(',')[0]}, ={word(loads[o])}")
            elif m:
                t = int(m.group(2), 16)
                dest = f"@L{t:x}" if (0 < t < size or o not in rel) else target(o)
                out.append(f"    {m.group(1)} {dest}")
            else:
                t = thumb_ins(mn, ops.strip(), hexs)
                if t is None:
                    sys.exit(f"{o:#x}: cannot write {ins!r} ({hexs}) for mwcc")
                out.append(f"    {t}" + (f"  // ={word(loads[o])}" if o in loads else ""))
            o += code[o]
        elif pooled and o >= end:
            break
        elif o % 4 == 0 and o + 2 in data and o + 4 <= size:
            out.append(f"    dcd {word(o)}")
            o += 4
        else:
            # a halfword of data (a pool's alignment, a switch's table) as the instruction with its bits
            hw = b[o:o + 2]
            ins = "nop" if hw == b"\xc0\x46" else disassemble(hw, thumb=True).get(0, ("", ""))[1]
            mn, _, ops = ins.partition(" ")
            t = thumb_ins(mn, ops.strip(), hw[::-1].hex())
            if t is None:
                sys.exit(f"{o:#x}: cannot write the halfword {hw[::-1].hex()} ({ins!r}) for mwcc")
            out.append(f"    {t}")
            o += 2
    return name, out, list(decls)


def main():
    M.take_overlay_arg()
    args = sys.argv[1:]
    member = None
    out_path = None
    if "--member" in args:
        i = args.index("--member")
        member = args[i + 1]
        del args[i:i + 2]
    if "-o" in args:
        i = args.index("-o")
        out_path = args[i + 1]
        del args[i:i + 2]
    name, lines, decls = convert(int(args[0], 16), member)
    head = [f"// {args[0]} ({name}) from the ROM by windows/asm_func.py."]
    if decls:
        head.append("// Needs: " + ", ".join(decls))
    text = "\n".join(head + lines) + "\n"
    if out_path:
        Path(out_path).write_text(text, encoding="utf-8")
    else:
        sys.stdout.write(text)
    for d in decls:
        print(f"needs {d}", file=sys.stderr)


if __name__ == "__main__":
    main()
