"""python windows/workbench_names.py [--write]: puts the names of workbench_names.tsv back into dsd-config.

The names were given in the melonDS workbench and written into dsd-config by its `python -m dswb.dsd_sync`,
which also records them in workbench_names.tsv. A dsd-config made again with `dsd init` (README, "If `dsd init`
has to run again") has dsd's default names there; this puts the recorded names back without the workbench.

  (no option)  shows what --write would do
  --write      renames, in every module's symbols.txt, dsd's default name at each address of the file

A name is applied only where the symbol still has dsd's default name, and only when no other symbol uses it.
"""
import os
import re
import sys

NAMES = "workbench_names.tsv"
ROOT = os.path.join("dsd-config", "arm9")
DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$|^\.L_|^_dsd")
LINE = re.compile(r"^(\S+)\s+kind:(\w+)(?:\([^)]*\))?\s+addr:0x([0-9a-fA-F]+)")


def module_path(module):
    if module == "main":
        return os.path.join(ROOT, "symbols.txt")
    if module in ("itcm", "dtcm"):
        return os.path.join(ROOT, module, "symbols.txt")
    return os.path.join(ROOT, "overlays", module, "symbols.txt")


def read_names():
    out = []
    if not os.path.exists(NAMES):
        return out
    for ln in open(NAMES, encoding="utf-8").read().splitlines():
        if ln.strip() and not ln.startswith("#"):
            module, addr, kind, name = ln.split("\t")[:4]
            out.append((module, int(addr, 16), kind, name))
    return out


def apply(write):
    names = read_names()
    if not names:
        print(f"{NAMES}: no names")
        return
    files = {}
    for module, _, _, _ in names:
        path = module_path(module)
        if module not in files and os.path.exists(path):
            raw = open(path, "rb").read().decode("latin-1")
            nl = "\r\n" if "\r\n" in raw else "\n"
            files[module] = [path, nl, raw.split(nl), False]
    used = {m.group(1) for f in files.values() for m in (LINE.match(ln) for ln in f[2]) if m}
    done = 0
    for module, addr, kind, name in names:
        if module not in files:
            print(f"  {module} {addr:#010x} {name}: NOT applied, there is no {module_path(module)}")
            continue
        lines = files[module][2]
        hits = []
        for i, ln in enumerate(lines):
            m = LINE.match(ln)
            if m and int(m.group(3), 16) == addr and (m.group(2) == "function" if kind == "function" else m.group(2) in ("data", "bss")):
                hits.append((i, m.group(1)))
        if any(n == name for _, n in hits):
            print(f"  {module} {addr:#010x} {name}: already there")
            continue
        target = [(i, n) for i, n in hits if DEFAULT.match(n)]
        if len(target) != 1:
            print(f"  {module} {addr:#010x} {name}: NOT applied, the address has {[n for _, n in hits] or 'no ' + kind + ' symbol'}")
            continue
        if name in used:
            print(f"  {module} {addr:#010x} {name}: NOT applied, the name is used at another address")
            continue
        i, old = target[0]
        lines[i] = name + lines[i][len(old):]
        files[module][3] = True
        used.add(name)
        done += 1
        print(f"  {module} {addr:#010x} {old} -> {name}")
    if write:
        for path, nl, lines, changed in files.values():
            if changed:
                open(path, "wb").write(nl.join(lines).encode("latin-1"))
    print(f"renamed {done}" if write else f"would rename {done} (--write to apply)")


if __name__ == "__main__":
    if any(a not in ("--write",) for a in sys.argv[1:]):
        print(__doc__)
        sys.exit(1)
    apply("--write" in sys.argv[1:])
