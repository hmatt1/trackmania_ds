#!/usr/bin/env python3
"""Run the next step (lcf_keep.py, which runs `dsd lcf`), then add to the linker script what lcf_symbols.txt lists:
what Nintendo's linker script had and dsd's lacks. Called by build.ninja's `lcf` rule.

    python tools/bootstrap/lcf_symbols.py <lcf file> <lcf_symbols.txt> -- <next step and its arguments>

Why: some SDK objects ask for values that Nintendo's linker script defined (os_arena.o and os_thread.o:
SDK_IRQ_STACKSIZE, SDK_MAIN_ARENA_LO, ...), or need a section where Nintendo's script put it (crt0.o). Without them
such an object cannot be linked from its archive. lcf_symbols.txt has one item per line:

    SDK_IRQ_STACKSIZE 0x400                     a value; anything after a # is a note
    AutoloadCallback = _start_AutoloadDoneCallback
                                                a second name for a symbol
    crt0.o(.rodata) after crt0.o(.text)         a section placed right after a line of dsd's script
    . = ARM9_TEXT_START + 12 * 1024 after card_backup.o(.version)
                                                a location counter statement right after a line of dsd's
                                                script, and after the statements before it there
    SDK_OVERLAY_DIGEST = . after unk_020d2f14.o(.data)
                                                the same, setting a name (the linker gives it the address where
                                                the line stands)

A number is a fixed value read from the ROM, not worked out from the layout the way Nintendo's script did: it is
right while the ROM's layout is the original's. `= name` gives a symbol a second name, for where dsd needs one name
and an object another: dsd looks up AutoloadCallback, BuildInfo and OverlaySignatures by name, and refuses two names
at one address. Values go at the top of SECTIONS; second names at its end, because the linker takes a name's value
where the line stands (at the top, a name not placed yet gives 0). Without the file, the script is left as the next
step wrote it. windows/source_units.py reads the same file, so that it counts these names as defined.
"""
import os
import re
import subprocess
import sys

NAME = r"[A-Za-z_.$][\w.$]*"
SECTION = r"[\w.$-]+\(\.[\w.]+\)"
BLOCK = r"\.[\w.]+"
LINES = [
    ("location", re.compile(rf"^((?:\.|{NAME})\s*=\s*\S.*?)\s+after\s+({SECTION})$")),
    ("value", re.compile(rf"^({NAME})\s+(0x[0-9a-fA-F]+|\d+)$")),
    ("second", re.compile(rf"^({NAME})\s*=\s*({NAME}(?:\s*\+\s*0x[0-9a-fA-F]+)?)$")),
    ("after", re.compile(rf"^({SECTION})\s+after\s+({SECTION})$")),
    ("replace", re.compile(rf"^replace\s+({SECTION})\s*->\s*({SECTION})\s+in\s+({BLOCK})$")),
]


def read(path):
    """[(kind, ...)] of lcf_symbols.txt, in file order: ("value", name, number), ("second", name, other name),
    ("after", section line, the line it follows), ("replace", old, new, block), ("location", "<. or name> = expression",
    the line it follows). [] when there is no file. A line of
    none of these forms, or a name defined twice, is an error."""
    if not os.path.isfile(path):
        return []
    out = []
    with open(path, encoding="latin-1") as f:
        for i, ln in enumerate(f, 1):
            ln = ln.split("#", 1)[0].strip()
            if not ln:
                continue
            kind, m = next(((k, r.match(ln)) for k, r in LINES if r.match(ln)), (None, None))
            if not m:
                sys.exit(f"{path}:{i}: not one of `name value`, `name = name`, `a(.s) after b(.s)`, `replace a(.s) -> b(.s) in .blk`, `. = expr after b(.s)`, `name = expr after b(.s)`: {ln}")
            if kind == "replace":
                item = (kind, m[1], m[2], m[3])
            elif kind == "location":
                item = (kind, re.sub(r"\s*=\s*", " = ", m[1], count=1), m[2])
            else:
                item = (kind, m[1], int(m[2], 0) if kind == "value" else m[2])
            new = defined_in([item])
            if new & defined_in(out):
                sys.exit(f"{path}:{i}: {', '.join(sorted(new))} is given twice")
            out.append(item)
    return out


def defined_in(items):
    """Values, second names, and the names location statements set (`SDK_OVERLAY_DIGEST = . after ...`)."""
    return {x[1] for x in items if x[0] in ("value", "second")} | \
           {x[1].split(" = ", 1)[0] for x in items if x[0] == "location" and not x[1].startswith(". ")}


def defined(path):
    """The names lcf_symbols.txt defines (values and second names)."""
    return defined_in(read(path))


def _filter_objects(lcf, drop_basenames):
    """Deduplicate objects.txt and drop placeholder delinked .o files whose sections were replaced by another object."""
    objs = os.path.join(os.path.dirname(lcf), "objects.txt")
    if not os.path.isfile(objs):
        return 0
    raw = open(objs, encoding="latin-1").read()
    lines = raw.splitlines(keepends=True)
    seen, kept = set(), []
    for ln in lines:
        key = ln.strip().strip('"').replace("\\", "/").lower()
        base = os.path.basename(key)
        if key and (key in seen or base in drop_basenames):
            continue
        if key:
            seen.add(key)
        kept.append(ln)
    dropped = len(lines) - len(kept)
    if dropped:
        with open(objs, "w", encoding="latin-1", newline="") as f:
            f.writelines(kept)
    return dropped


def _find_block(text, block_name):
    m = re.search(rf"(?m)^[ \t]*{re.escape(block_name)}\s*:\s*\{{", text)
    if not m:
        return None
    depth = 1
    for bm in re.finditer(r"[{}]", text[m.end():]):
        depth += 1 if bm[0] == "{" else -1
        if not depth:
            return m.end(), m.end() + bm.start()
    return None


def main():
    lcf, defs = sys.argv[1], sys.argv[2]
    cmd = sys.argv[sys.argv.index("--") + 1:]
    r = subprocess.run(cmd)
    if r.returncode:
        return r.returncode
    items = read(defs)
    if not items:
        return 0
    replaces = [x for x in items if x[0] == "replace"]
    drop_objs = {old.split("(")[0].lower() for _, old, new, _ in replaces
                 if old.split("(")[0].lower() != new.split("(")[0].lower()}
    dropped = _filter_objects(lcf, drop_objs)
    text = open(lcf, encoding="latin-1").read()
    for n in defined_in(items):
        if re.search(rf"(?m)^\s*{re.escape(n)}\s*=", text):
            sys.exit(f"{lcf}: defines {n} already")
    note = "    # " + os.path.basename(defs) + ": {}\n"

    # section replacements inside a named output section block (.itcm, .dtcm, ...)
    for _, old, new, block in replaces:
        span = _find_block(text, block)
        if span is None:
            sys.exit(f"{lcf}: no {block} block for replace {old} -> {new}")
        lo, hi = span
        sub = text[lo:hi]
        hits = list(re.finditer(rf"(?m)^([ \t]*){re.escape(old)}[ \t]*$", sub))
        if len(hits) != 1:
            sys.exit(f"{lcf}: {old} is in {block} {len(hits)} times, not once")
        hm = hits[0]
        sub = sub[:hm.start()] + f"{hm[1]}{new}" + sub[hm.end():]
        text = text[:lo] + sub + text[hi:]

    # sections, each after its line of dsd's script, with that line's indent
    for _, sec, anchor in [x for x in items if x[0] == "after"]:
        hits = list(re.finditer(rf"(?m)^([ \t]*){re.escape(anchor)}[ \t]*\n", text))
        if len(hits) != 1:
            sys.exit(f"{lcf}: {anchor} is there {len(hits)} times, not once")
        m = hits[0]
        text = text[:m.end()] + f"{m[1]}{sec}\n" + text[m.end():]

    # location counter statements, each after its line of dsd's script (and after the statements put there before it)
    placed = {}
    for _, stmt, anchor in [x for x in items if x[0] == "location"]:
        hits = list(re.finditer(rf"(?m)^([ \t]*){re.escape(anchor)}[ \t]*\n", text))
        if len(hits) != 1:
            sys.exit(f"{lcf}: {anchor} is there {len(hits)} times, not once")
        m = hits[0]
        at = m.end() + placed.get(anchor, 0)
        line = f"{m[1]}{stmt};\n"
        text = text[:at] + line + text[at:]
        placed[anchor] = placed.get(anchor, 0) + len(line)

    # values at the top of SECTIONS, second names at its end
    at = text.find("SECTIONS {")
    if at < 0:
        sys.exit(f"{lcf}: no SECTIONS block to put the names in")
    at += len("SECTIONS {")
    depth, end = 1, None
    for m in re.finditer(r"[{}]", text[at:]):
        depth += 1 if m[0] == "{" else -1
        if not depth:
            end = at + m.start()
            break
    if end is None:
        sys.exit(f"{lcf}: the SECTIONS block does not end")
    numbers = [(x[1], x[2]) for x in items if x[0] == "value"]
    seconds = [(x[1], x[2]) for x in items if x[0] == "second"]
    top = ("\n" + note.format("values Nintendo's linker script defined") +
           "".join(f"    {n} = {v:#x};\n" for n, v in numbers)) if numbers else ""
    bottom = ("\n" + note.format("second names") + "".join(f"    {n} = {v};\n" for n, v in seconds)) if seconds else ""
    with open(lcf, "w", encoding="latin-1", newline="") as f:
        f.write(text[:at] + top + text[at:end] + bottom + text[end:])
    extra = f", {len(replaces)} replaced" if replaces else ""
    extra += f", {dropped} duplicate objects dropped" if dropped else ""
    print(f"[INFO ] {os.path.basename(defs)}: {len(numbers)} values, {len(seconds)} second names, "
          f"{sum(x[0] == 'after' for x in items)} sections placed, "
          f"{sum(x[0] == 'location' for x in items)} location statements{extra}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
