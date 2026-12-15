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


def disassemble(b):
    """{offset: (hex, instruction)}, like match.disassemble but not cut short (register lists are long)."""
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(b)
    try:
        out = subprocess.run([M.objdump(), "-D", "-b", "binary", "-m", "arm", f.name],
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
    if mode != "arm":
        sys.exit(f"{addr:#x} is {mode}: only ARM functions")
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
