#!/usr/bin/env python3
"""Run `dsd lcf`, then add a FORCE_ACTIVE keep list to the linker script and take .exceptix out of its KEEP_SECTION
(see unkeep_exception_tables). Called by build.ninja's `lcf` rule.

    python tools/bootstrap/lcf_keep.py <lcf file> <matched_link.toml> -- <dsd> lcf --config-path <config.yaml>

Why: a library object puts every function in a section of its own, and the game's linker removed the functions
nothing refers to. The project's records (relocs.txt) do not hold every reference the original link saw, so a
link without -nodead also removes functions the ROM has (OS_DisableProtectionUnit in TrackMania DS). With
-nodead nothing is removed, and then only an object the game uses all of can be linked from its archive.
The keep list names what the ROM is known to hold of the objects that are linked from their archives: every
global (not local) function of each unit marked `complete` in build/matched_link.toml (written by apply_matches.py), or,
for a unit with a `keep` list (an object the game uses part of, apply_matches.py --partial), the names listed.
The linker's command line form, -force_active, crashes mwldarm 1.2 SP3, so the list goes into the script.
Without matched_link.toml, or with no complete unit, the script gets no keep list.
"""
import os
import re
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.dont_write_bytecode = True
from filetypes import elf  # noqa: E402


def keep_names(link_path):
    if not os.path.isfile(link_path):
        return []
    with open(link_path, "rb") as f:
        objects = tomllib.load(f).get("object", [])
    names, cache = [], {}
    for o in objects:
        if not o.get("complete"):
            continue
        if "keep" in o:  # a partly used object: only what the ROM has of it
            names += [n for n in o["keep"] if n not in names]
            continue
        src = o.get("archive") or o.get("object", "").split("(")[0]
        if src not in cache:
            cache[src] = list(elf.read_objects(ROOT / src))
        for ob in cache[src]:
            if o.get("archive") and ob.member != o["member"]:
                continue
            for s in ob.symbols:
                # global: any binding but local (CodeWarrior marks some, crt0's _start among them, with binding 14)
                if s.bind != elf.STB_LOCAL and s.type == elf.STT_FUNC and 0 < s.shndx < len(ob.sections) \
                        and ob.sections[s.shndx].flags & elf.SHF_EXECINSTR and s.name and s.name not in names:
                    names.append(s.name)
    return names


def game_keep_names(cmd):
    """The names of keep.txt next to dsd's config.yaml: functions of the game's own units (src/) that nothing in the
    ROM refers to but the ROM has, such as the destructors of classes no code constructs (their vtables are kept
    with them). One name per line; # starts a comment."""
    cfg = cmd[cmd.index("--config-path") + 1] if "--config-path" in cmd else None
    if cfg is None:
        return []
    path = os.path.join(os.path.dirname(cfg), "keep.txt")
    if not os.path.isfile(path):
        return []
    names = []
    for line in open(path, encoding="utf-8"):
        line = line.split("#", 1)[0].strip()
        if line:
            names.append(line)
    return names


def main():
    lcf, link_path = sys.argv[1], sys.argv[2]
    cmd = sys.argv[sys.argv.index("--") + 1:]
    r = subprocess.run(cmd)
    if r.returncode:
        return r.returncode
    text = open(lcf, encoding="latin-1").read()
    text = unkeep_exception_tables(lcf, text)
    names = keep_names(link_path)
    names += [n for n in game_keep_names(cmd) if n not in names]
    if names:
        if "FORCE_ACTIVE" in text:
            sys.exit(f"{lcf}: has a FORCE_ACTIVE block already")
        at = text.find("SECTIONS {")
        if at < 0:
            sys.exit(f"{lcf}: no SECTIONS block to put the keep list before")
        block = "FORCE_ACTIVE {\n" + ",\n".join(f"    {n}" for n in names) + "\n}\n\n"
        text = text[:at] + block + text[at:]
    with open(lcf, "w", encoding="latin-1", newline="") as f:
        f.write(text)
    if names:
        print(f"[INFO ] keep list: {len(names)} functions of the units linked from their archives")
    return 0


def unkeep_exception_tables(lcf, text):
    """dsd's script without .exceptix in KEEP_SECTION, as Nintendo's (ARM9-TS.lcf.template keeps only .sinit).
    Kept, every object's exception index entries keep their functions, which the ROM does not have
    (__init_hardware, std::ios_base::sync_with_stdio). The ROM has no exception tables at all: the link runs with
    -Cpp_exceptions off (manifest.toml), so the linker writes none at EXCEPTION and does not follow their references
    (locale.o's tables name std::exception's base destructor, which the ROM does not have)."""
    text, n = re.subn(r"(KEEP_SECTION\s*\{[^}]*?),\s*\.exceptix\b", r"\1", text, count=1)
    if not n:
        sys.exit(f"{lcf}: no .exceptix in KEEP_SECTION (has dsd's script changed?)")
    return text


if __name__ == "__main__":
    sys.exit(main())
