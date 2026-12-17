"""python windows/sync_symbol_names.py [--write] [--units unk_02069814,unk_ov002_021267d4,...]: give the functions
in dsd-config/**/symbols.txt that still have a placeholder name (`func_<addr>`) the name the source gives them.

objdiff takes the names of the target's functions from symbols.txt, the build's from the source. A function named in
src/ by hand (not through windows/rename.py) keeps its `func_<addr>` line in symbols.txt: the ROM is still the same
(the linker places by address), but the report lists the function under the old name. This step reads the linked
build/arm9.o (`arm-none-eabi-objdump -t`, run here) and, for each `func_` function of a game unit in build/report.json
(units under src/, itcm/, dtcm/), takes the function symbol the ELF has at the same module (ARM9, ITCM, DTCM, OVnnn)
and address with the same size. The line's name is changed; kind, address, size and flags stay.

Then the same for every other function line of every symbols.txt (`stale` below): a name that is none of the ELF's
names at its address takes the one function symbol the ELF has there with the line's size. These are names given in
symbols.txt by hand or by an older rename that the compiler does not give: a template argument's substitution
(`SaIS0_` where mwcc writes `SaIS1_`), a parameter type (`Eit` for `Eil`), the destructor or constructor variant the
link did not keep (the compiled object has D1 and D2, C1 and C2, the link keeps the one referred to: a vtable's slot
names it, and objdiff pairs the vtable only when its relocation names the same), a static function's name unmangled,
a name copied to the wrong address. A name objdiff pairs by is the compiler's, so it is the compiler's here too.

Not changed, and listed as `skip`:
  ambig      the old name is in more than one symbols.txt line (or none);
  cands      no function symbol, or more than one, of that size at that address;
  exists     the new name is already a symbol in some symbols.txt (a second definition would clash);
  protected  (stale only) a name something looks up or that is ours on purpose: the names lcf_symbols.txt defines or
             uses (`AutoloadCallback` and the others dsd looks up by name; not `name = object + offset`), keep.txt's
             FORCE_ACTIVE names, the static initializers `__sinit_<addr>` (unless --sinit), and the names in
             PROTECTED below with their reasons;
  twice      (stale only) the ELF defines the new name as a function at more than one address (a library's local,
             `parse_format` in printf.o and scanf.o): symbols.txt's name says which one (`parse_format__printf`).
A function whose old name is still one of the ELF's names at that address is left as it is.

  (no option)      shows every change and skip (a dry run)
  --write          writes the symbols.txt files and the list of changes (build/sync_symbol_names.txt, `old new`)
  --units A,B,...  only these units (the last part of the report's unit name, `_itcm`/`_dtcm` dropped); no stale pass
  --sinit          also give the static initializers `__sinit_<addr>` their compiled names (`__sinit_unk_<x>.cpp`)

Run it after `ninja` and `objdiff-cli report generate -o build\\report.json` (both must be fresh); after --write run
`ninja`, `ninja check` and the report again: the ROM is the same and matched code stays 100%.
objdump: $OBJDUMP, arm-none-eabi-objdump on the PATH, or the GNU Arm Embedded Toolchain 10 2021.10 install.
"""
import argparse
import collections
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
CFG = ROOT / "dsd-config"
ELF = ROOT / "build" / "arm9.o"
REPORT = ROOT / "build" / "report.json"
OUT = ROOT / "build" / "sync_symbol_names.txt"
LCF_SYMBOLS = CFG / "arm9" / "lcf_symbols.txt"
KEEP = CFG / "arm9" / "keep.txt"
BY_NAME = {"BuildInfo", "AutoloadCallback", "OverlaySignatures"}   # dsd looks these up by name

# Names symbols.txt keeps although the ELF has another at the address (the stale pass): name -> reason.
PROTECTED = {
    "AutoloadCallback": "dsd looks it up by name (lcf_symbols.txt: AutoloadCallback = _start_AutoloadDoneCallback)",
}


def objdump():
    for c in (os.environ.get("OBJDUMP"), shutil.which("arm-none-eabi-objdump"),
              r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-objdump.exe"):
        if c and Path(c).exists():
            return c
    sys.exit("arm-none-eabi-objdump not found; set OBJDUMP")


def module(path):
    """The ELF section (module) a symbols.txt belongs to."""
    p = path.as_posix()
    m = re.search(r"overlays/(ov\d+)/", p)
    if m:
        return m.group(1).upper()
    if "/itcm/" in p:
        return "ITCM"
    if "/dtcm/" in p:
        return "DTCM"
    return "ARM9"


def elf_functions():
    """(module, address) -> [(name, size)] of the linked ELF's function symbols."""
    out = subprocess.run([objdump(), "-t", str(ELF)], capture_output=True, text=True, check=True).stdout
    funcs = collections.defaultdict(list)
    for line in out.splitlines():
        m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)$", line)
        if m and "F" in m.group(2):
            funcs[(m.group(3), int(m.group(1), 16))].append((m.group(5), int(m.group(4), 16)))
    return funcs


def elf_names():
    """((module, address) -> every ELF symbol name there, function name -> how many addresses define it)."""
    out = subprocess.run([objdump(), "-t", str(ELF)], capture_output=True, text=True, check=True).stdout
    names, count = collections.defaultdict(set), collections.Counter()
    for line in out.splitlines():
        m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)$", line)
        if m:
            names[(m.group(3), int(m.group(1), 16))].add(m.group(5))
            if "F" in m.group(2):
                count[m.group(5)] += 1
    return names, count


def protected_names():
    """name -> reason, for the stale pass."""
    out = dict(PROTECTED)
    for n in BY_NAME:
        out.setdefault(n, "dsd looks it up by name")
    for line in LCF_SYMBOLS.read_text().splitlines():
        line = line.split("#", 1)[0]
        if re.match(r"\s*\w+\s*=\s*\w+\s*\+", line):   # a field the linker script names: not a function
            continue
        for n in re.findall(r"[A-Za-z_@$][\w@$]*", line):
            out.setdefault(n, "named in lcf_symbols.txt")
    for line in KEEP.read_text().splitlines():
        line = line.split("#", 1)[0].strip()
        if line:
            out.setdefault(line, "keep.txt (FORCE_ACTIVE)")
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--units")
    ap.add_argument("--sinit", action="store_true")
    a = ap.parse_args()
    units = set(a.units.split(",")) if a.units else None

    report = json.loads(REPORT.read_text())
    lines, names = {}, collections.defaultdict(list)
    for f in sorted(CFG.glob("**/symbols.txt")):
        L = f.read_bytes().decode().split("\n")   # keep the file's line endings
        lines[f] = L
        for i, l in enumerate(L):
            m = re.match(r"(\S+) kind:(\S+).*addr:0x([0-9a-f]+)", l)
            if m:
                sz = re.search(r"size=0x([0-9a-f]+)", l)
                names[m.group(1)].append((f, i, int(m.group(3), 16), int(sz.group(1), 16) if sz else None))
    funcs = elf_functions()

    changes, skips = [], []
    for u in report["units"]:
        if not u["name"].startswith(("src/", "itcm/", "dtcm/")):
            continue
        n = u["name"].split("/")[-1].replace("_itcm", "").replace("_dtcm", "")
        if units is not None and n not in units:
            continue
        for fn in u.get("functions", []):
            old = fn["name"]
            if not old.startswith("func_"):
                continue
            where = names.get(old)
            if not where or len(where) != 1:
                skips.append(("ambig", old, [(str(w[0].relative_to(ROOT)), hex(w[2])) for w in where or []]))
                continue
            f, i, addr, size = where[0]
            c = funcs[(module(f), addr)]
            if any(x[0] == old for x in c):
                continue
            c = [x for x in c if x[1] == size]
            if len(c) != 1:
                skips.append(("cands", old, c))
                continue
            new = c[0][0]
            if new in names:
                skips.append(("exists", old, new))
                continue
            changes.append((f, i, old, new, int(fn["size"]), u["name"]))

    # the stale pass: every other function line whose name the ELF does not have at its address
    if units is None:
        at, defined = elf_names()
        protect = protected_names()
        done = {(c[0], c[1]) for c in changes}
        for f, L in lines.items():
            for i, l in enumerate(L):
                m = re.match(r"(\S+) kind:function\(([^)]*)\) addr:0x([0-9a-f]+)", l)
                if not m or (f, i) in done:
                    continue
                old, addr = m.group(1), int(m.group(3), 16)
                sz = re.search(r"size=0x([0-9a-f]+)", m.group(2))
                size = int(sz.group(1), 16) if sz else None
                if old in at.get((module(f), addr), ()):
                    continue
                c = [x for x in funcs.get((module(f), addr), []) if x[1] == size]
                if len(c) != 1:
                    skips.append(("cands", old, hex(addr), c))
                    continue
                new = c[0][0]
                if old in protect:
                    skips.append(("protected", old, new, protect[old]))
                    continue
                if old.startswith("__sinit_") and new.startswith("__sinit_") and not a.sinit:
                    skips.append(("protected", old, new, "static initializer (--sinit renames them)"))
                    continue
                if defined[new] > 1:
                    skips.append(("twice", old, new))
                    continue
                if new in names:
                    skips.append(("exists", old, new))
                    continue
                changes.append((f, i, old, new, size, f"stale {module(f)} 0x{addr:08x}"))

    dupes = [k for k, v in collections.Counter(c[3] for c in changes).items() if v > 1]
    if dupes:   # two lines would get one name: leave both
        skips += [("dupe", c[2], c[3]) for c in changes if c[3] in dupes]
        changes = [c for c in changes if c[3] not in dupes]
    for c in changes:
        print(f"{c[2]} -> {c[3]}  ({c[5]}, {c[4]} bytes)")
    for s in skips:
        print("skip", *s)
    print(f"{len(changes)} changes, {sum(c[4] for c in changes)} bytes, {len(skips)} skipped")
    if a.write and changes:
        touched = set()
        for f, i, old, new, _, _ in changes:
            L = lines[f]
            assert L[i].startswith(old + " "), (f, i)
            L[i] = new + L[i][len(old):]
            touched.add(f)
        for f in touched:
            f.write_bytes("\n".join(lines[f]).encode())
        OUT.write_text("".join(f"{c[2]} {c[3]}\n" for c in changes))
        print(f"written: {len(touched)} symbols.txt, list in {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
