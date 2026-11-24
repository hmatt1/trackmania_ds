#!/usr/bin/env python3
"""Run the next step (lcf_keep.py, which runs `dsd lcf`), then define the names of lcf_symbols.txt in the linker
script. Called by build.ninja's `lcf` rule.

    python tools/bootstrap/lcf_symbols.py <lcf file> <lcf_symbols.txt> -- <next step and its arguments>

Why: Nintendo's linker script defined values that some SDK objects ask for by name (os_arena.o and os_thread.o:
SDK_IRQ_STACKSIZE, SDK_MAIN_ARENA_LO, ...). dsd's script does not, so such an object cannot be linked from its
archive. lcf_symbols.txt gives each name its value, as the ROM has it, one per line:

    SDK_IRQ_STACKSIZE 0x400                            # anything after a # is a note
    _start_AutoloadDoneCallback = AutoloadCallback     # a second name for a symbol of symbols.txt

A number is a fixed value read from the ROM, not worked out from the layout the way Nintendo's script did: it is
right while the ROM's layout is the original's. `= name` gives a symbol a second name, for where dsd needs the first
one: it looks up AutoloadCallback and OverlaySignatures by name, and refuses two names at one address. Without the
file, the script is left as the next step wrote it.
windows/source_units.py reads the same file, so that it counts these names as defined.
"""
import os
import re
import subprocess
import sys

NAME = r"[A-Za-z_.$][\w.$]*"
LINE = re.compile(rf"^({NAME})\s+(?:(0x[0-9a-fA-F]+|\d+)|=\s*({NAME}))$")


def read(path):
    """[(name, value)] of lcf_symbols.txt, the value a number or (`= name`) another name; [] when there is none.
    A line that is neither `name value` nor `name = name` is an error."""
    if not os.path.isfile(path):
        return []
    out = []
    with open(path, encoding="latin-1") as f:
        for i, ln in enumerate(f, 1):
            ln = ln.split("#", 1)[0].strip()
            if not ln:
                continue
            m = LINE.match(ln)
            if not m:
                sys.exit(f"{path}:{i}: not `name value` or `name = name`: {ln}")
            if any(n == m[1] for n, _ in out):
                sys.exit(f"{path}:{i}: {m[1]} is given twice")
            out.append((m[1], int(m[2], 0) if m[2] else m[3]))
    return out


def main():
    lcf, defs = sys.argv[1], sys.argv[2]
    cmd = sys.argv[sys.argv.index("--") + 1:]
    r = subprocess.run(cmd)
    if r.returncode:
        return r.returncode
    names = read(defs)
    if not names:
        return 0
    text = open(lcf, encoding="latin-1").read()
    at = text.find("SECTIONS {")
    if at < 0:
        sys.exit(f"{lcf}: no SECTIONS block to put the names in")
    for n, _ in names:
        if re.search(rf"(?m)^\s*{re.escape(n)}\s*=", text):
            sys.exit(f"{lcf}: defines {n} already")
    at += len("SECTIONS {")
    # the block's closing brace: second names go there, after every section, because the linker takes a name's
    # value where the line stands (at the top, a name not placed yet gives 0)
    depth, end = 1, None
    for m in re.finditer(r"[{}]", text[at:]):
        depth += 1 if m[0] == "{" else -1
        if not depth:
            end = at + m.start()
            break
    if end is None:
        sys.exit(f"{lcf}: the SECTIONS block does not end")
    note = "    # " + os.path.basename(defs) + ": {}\n"
    numbers = [(n, v) for n, v in names if not isinstance(v, str)]
    seconds = [(n, v) for n, v in names if isinstance(v, str)]
    top = ("\n" + note.format("values Nintendo's linker script defined") +
           "".join(f"    {n} = {v:#x};\n" for n, v in numbers)) if numbers else ""
    bottom = ("\n" + note.format("second names") + "".join(f"    {n} = {v};\n" for n, v in seconds)) if seconds else ""
    with open(lcf, "w", encoding="latin-1", newline="") as f:
        f.write(text[:at] + top + text[at:end] + bottom + text[end:])
    print(f"[INFO ] {len(names)} names of {os.path.basename(defs)} defined")
    return 0


if __name__ == "__main__":
    sys.exit(main())
