"""The "long form" of the SDK's assembly functions, made at source level.

mwccarm 3.0 build 127 (CodeWarrior 2.0 SP1 patch 3, not held) writes every conditional instruction of a
function written in assembly (`asm void f() {...}`) that is not a plain branch (b, bl) as

        b<cond> L1
        b       L2
    L1: <the instruction, unconditional>
    L2:

Every shipped object built by 127 has this form; the builds we hold write the instruction as it is.
longform(text) rewrites the assembly functions of a C source that way, so that a build we hold gives the
bytes of 127. Whether it does is measured, not assumed: sdk41_src.py calib --longform compares the result
with the shipped 4.2 objects.
"""
import re

CONDS = "eq ne cs hs cc lo mi pl vs vc hi ls ge lt gt le".split()
BASES = sorted("and eor sub rsb add adc sbc rsc tst teq cmp cmn orr mov bic mvn mul mla umull umlal smull smlal "
               "ldr str ldm stm swp swi mrs msr mcr mrc clz cdp ldc stc bx blx".split(), key=len, reverse=True)
INSN = re.compile(r"^(\s*)(?:(@?[A-Za-z_0-9]+:)(\s*))?(" + "|".join(BASES) + r")(" + "|".join(CONDS) + r")([a-z]{0,2})(\s+.*)$", re.I)
ASM_HEAD = re.compile(r"^\s*(?:static\s+|extern\s+|SDK_WEAK_SYMBOL\s+|SDK_INLINE\s+)*asm\s+\w")


def longform(text):
    """text with every conditional non-branch instruction inside an asm function expanded; (text, count)."""
    out, n, state, depth = [], 0, 0, 0   # state: 0 outside, 1 in an asm head before '{', 2 in the body
    for line in text.split("\n"):
        code = re.sub(r"//.*$", "", line)
        code = re.sub(r"/\*.*?\*/", "", code)
        if state == 0:
            if ASM_HEAD.match(code) and ";" not in code.split("{")[0].split("(")[0]:
                state = 1
        if state == 1:
            if "{" in code:
                state, depth = 2, code.count("{") - code.count("}")
                if depth <= 0:
                    state = 0
            elif ";" in code:   # a prototype
                state = 0
            out.append(line)
            continue
        if state == 2:
            depth += code.count("{") - code.count("}")
            if depth <= 0:
                state = 0
                out.append(line)
                continue
            m = INSN.match(code.rstrip("\r"))
            if m and not code.lstrip().startswith("#"):
                ind, label, _gap, base, cond, suffix, rest = m.groups()
                n += 1
                out.append(f"{ind}{label or ''} b{cond.lower()} @lf{n}a")
                out.append(f"{ind}b @lf{n}b")
                out.append(f"{ind}@lf{n}a: {base}{suffix}{rest}")
                out.append(f"{ind}@lf{n}b:")
                continue
        out.append(line)
    return "\n".join(out), n
