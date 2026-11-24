#!/usr/bin/env python3
"""Run the next step (lcf_keep.py, which runs `dsd lcf`), then define the names of lcf_symbols.txt in the linker
script. Called by build.ninja's `lcf` rule.

    python tools/bootstrap/lcf_symbols.py <lcf file> <lcf_symbols.txt> -- <next step and its arguments>

Why: Nintendo's linker script defined values that some SDK objects ask for by name (os_arena.o and os_thread.o:
SDK_IRQ_STACKSIZE, SDK_MAIN_ARENA_LO, ...). dsd's script does not, so such an object cannot be linked from its
archive. lcf_symbols.txt gives each name its value, as the ROM has it, one per line:

    SDK_IRQ_STACKSIZE 0x400    # anything after a # is a note

The values are fixed numbers read from the ROM, not worked out from the layout the way Nintendo's script did: they
are right while the ROM's layout is the original's. Without the file, the script is left as the next step wrote it.
windows/source_units.py reads the same file, so that it counts these names as defined.
"""
import os
import re
import subprocess
import sys

LINE = re.compile(r"^([A-Za-z_.$][\w.$]*)\s+(0x[0-9a-fA-F]+|\d+)$")


def read(path):
    """[(name, value)] of lcf_symbols.txt; [] when there is none. A line that is not `name value` is an error."""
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
                sys.exit(f"{path}:{i}: not `name value`: {ln}")
            if any(n == m[1] for n, _ in out):
                sys.exit(f"{path}:{i}: {m[1]} is given twice")
            out.append((m[1], int(m[2], 0)))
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
    block = "\n    # " + os.path.basename(defs) + ": values Nintendo's linker script defined\n" + \
        "".join(f"    {n} = {v:#x};\n" for n, v in names)
    with open(lcf, "w", encoding="latin-1", newline="") as f:
        f.write(text[:at] + block + text[at:])
    print(f"[INFO ] {len(names)} names of {os.path.basename(defs)} defined")
    return 0


if __name__ == "__main__":
    sys.exit(main())
