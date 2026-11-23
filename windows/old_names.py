"""python windows/old_names.py [--write] [--compare]: the 15 names the matcher does not give.

14 come from the old project (trackmania-nds\\trackmania-decomp) and were checked on 2026-11-20 with
windows/name_evidence.py (see README.md, "Brought over from the old project"). The list is in this file, so the
old project is not needed. One is named here from the game's code: _fadd, which the game's ltable.c calls.

  (no option)  shows what --write would do
  --write      renames, in dsd-config/arm9/symbols.txt, dsd's default name at each address of NAMES
  --compare    compares the old project's symbols.txt with this one by address and writes build/old_names.tsv
               (needs the old project at OLD)
"""
import glob
import os
import re
import sys

OLD = r"C:\Users\Matt\Projects\trackmania-nds\trackmania-decomp\dsd-config\arm9"
NEW = os.path.join("dsd-config", "arm9")
DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$|^\.L_|^_dsd")

# address (main module) -> name
NAMES = {
    # real library names, confirmed by the library code that calls them
    0x02028a6c: "_dsub",
    0x02028e20: "_fadd",            # not from the old project: the game's ltable.c (hashnum) calls it (2026-11-22)
    0x02029d0c: "_fsub",
    0x02029f84: "_ll_udiv",
    0x0202a5b4: "_ddiv",
    0x02077270: "_ZdaPv",           # operator delete[]
    0x02077278: "_Znam",            # operator new[]
    0x02077280: "_ZdlPv",           # operator delete
    0x02077288: "_Znwm",            # operator new
    0x020e55b4: "OSi_ThreadInfo",
    # names made up here for game functions and data (the role is confirmed, the name is not the developers')
    0x02077200: "game_free",        # stubs into the game's allocator; Lua, zlib and unzip.c call them
    0x02077208: "game_realloc",     # `realloc` in the old project
    0x02077210: "game_malloc",
    0x0203b758: "game_str2number",  # called by Lua where stock Lua parses a number
    0x020f35c0: "unz_last_read",    # a variable of the game's unzip.c
}


def apply(write):
    path = os.path.join(NEW, "symbols.txt")
    raw = open(path, "rb").read().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.split(nl)
    used = {ln.split()[0] for ln in lines if ln.strip()}
    done = 0
    for addr, name in sorted(NAMES.items()):
        hits = [i for i, ln in enumerate(lines) if re.search(rf"\baddr:0x{addr:08x}\b", ln)]
        cur = [lines[i].split()[0] for i in hits]
        if name in cur:
            print(f"  {addr:#010x} {name}: already there")
            continue
        target = [i for i in hits if DEFAULT.match(lines[i].split()[0]) and "kind:label" not in lines[i]]
        if len(target) != 1:
            print(f"  {addr:#010x} {name}: NOT applied, the address has {cur or 'no symbol'}")
            continue
        if name in used:
            print(f"  {addr:#010x} {name}: NOT applied, the name is used at another address")
            continue
        old = lines[target[0]].split()[0]
        lines[target[0]] = name + lines[target[0]][len(old):]
        used.add(name)
        done += 1
        print(f"  {addr:#010x} {old} -> {name}")
    if write:
        open(path, "wb").write(nl.join(lines).encode("latin-1"))
    print(f"renamed {done} in {path}" if write else f"would rename {done} (--write to apply)")


def read(root):
    out = {}
    for p in glob.glob(os.path.join(root, "**", "symbols.txt"), recursive=True):
        mod = os.path.relpath(os.path.dirname(p), root)
        for ln in open(p, encoding="latin-1").read().splitlines():
            m = re.match(r"(\S+) kind:(\S+).*?\baddr:(0x[0-9a-f]+)", ln)
            if m and "kind:label" not in ln:
                out.setdefault((mod, int(m.group(3), 16)), (m.group(1), m.group(2)))
    return out


def compare():
    if not os.path.isdir(OLD):
        sys.exit(f"--compare needs the old project at {OLD}")
    old, new = read(OLD), read(NEW)
    rows = []
    for k, (name, kind) in sorted(old.items()):
        if DEFAULT.match(name):
            continue
        n = new.get(k)
        if n is None:
            rows.append((k, name, kind, "", "no symbol at the address"))
        elif n[0] != name:
            rows.append((k, name, kind, n[0], "new project has a default name" if DEFAULT.match(n[0]) else "other name"))
    os.makedirs("build", exist_ok=True)
    with open("build/old_names.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("module\taddress\told_name\tkind\tnew_name\tstate\n")
        for (mod, a), name, kind, nn, st in rows:
            f.write(f"{mod}\t{a:#010x}\t{name}\t{kind}\t{nn}\t{st}\n")
    print(f"{len(rows)} addresses where the old project's name is not this one's: build/old_names.tsv")


if __name__ == "__main__":
    if "--compare" in sys.argv:
        compare()
    else:
        apply("--write" in sys.argv)
