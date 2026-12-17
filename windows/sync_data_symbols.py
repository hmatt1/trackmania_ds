"""python windows/sync_data_symbols.py [--write]: make the data and bss entries of dsd-config/**/symbols.txt the
objects the build defines: the name, address and size of each data object of the linked build/arm9.o.

objdiff pairs a unit's data by symbol: the target's (dsd's delinked object, named and sized from symbols.txt) with the
base's (the compiled object) of the same name, and counts a section as matched when every target symbol there has its
pair with the same bytes (or, for bss, the same size). The compiled objects give their sections in pieces that the link
does not keep in file order (unreferenced pieces are removed), so the section as a whole is not compared byte for byte;
the names and sizes must be the compiler's: `@stringBase0` (a file's string pool), `@1234` (a literal), `name$1234` (a
function's static), the globals and statics by their names, each with its own size. dsd's entries were made from
references instead: one per address something refers to (several inside one string pool or struct, `data_<addr>`),
and each runs to the next entry (padding and the next object's bytes included).

For each data range of each module (delinks.txt's .data, .rodata and .bss; not .ctor), this step reads the linked ELF's
data objects (`arm-none-eabi-objdump -t`, run here; section ARM9/ITCM/DTCM/OVnnn is the module) and:
  - an entry at an object's address takes the object's name (`local` when the ELF's is, unless a relocation from
    another unit refers to it: dsd refuses that) and, when the size dsd would
    infer (to the next entry or the unit's section end) is not the object's, the size: `data(byte[N])` / `bss(size=N)`;
  - an entry inside an object is removed, and the relocations in relocs.txt that refer to it (`to:<addr>`) refer to the
    object instead with the offset added (`to:<object> add:<offset>`, as README describes for vtables);
  - an object without an entry gets one.
Entries outside every object (padding, the linker script's reserved bytes, code placed in DTCM's .data) are left as
they are, and so are entries named in lcf_symbols.txt (other than its `name = object + offset` lines) or looked up by
name by dsd (BuildInfo, AutoloadCallback, OverlaySignatures), entries that a relocation other than a single-module
`load` refers to, and objects that overlap other objects. Each is listed as `keep`.

Names in symbols.txt do not reach the ROM (the link uses the compiled objects only); dsd's delinked objects are what
objdiff compares, so `ninja` rebuilds them. Run after `ninja`; after --write run `ninja`, `ninja check`,
`ninja objdiff.json` and `objdiff-cli report generate -o build\\report.json`. A second run makes no change.

  (no option)   shows the counts and every `keep` (a dry run)
  --write       writes symbols.txt and relocs.txt
  --verbose     also every change
objdump: $OBJDUMP, arm-none-eabi-objdump on the PATH, or the GNU Arm Embedded Toolchain 10 2021.10 install.
"""
import argparse
import bisect
import collections
import os
import re
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(os.path.abspath(__file__)).parent))
from sync_symbol_names import objdump  # noqa: E402

ROOT = Path(os.path.abspath(__file__)).parents[1]
CFG = ROOT / "dsd-config" / "arm9"
ELF = ROOT / "build" / "arm9.o"
LCF_SYMBOLS = CFG / "lcf_symbols.txt"
BY_NAME = {"BuildInfo", "AutoloadCallback", "OverlaySignatures"}   # dsd looks these up by name
SKIP_SECTIONS = {".ctor", ".exceptix"}

# module key: (dir under dsd-config/arm9, ELF section, relocs.txt module: value)
MODULES = [("", "ARM9", "main"), ("itcm", "ITCM", "itcm"), ("dtcm", "DTCM", "dtcm")] + \
          [(f"overlays/ov{n:03d}", f"OV{n:03d}", f"overlay({n})") for n in range(4)]


def elf_objects():
    """ELF section -> sorted [(address, size, name, local)] of the linked ELF's data objects."""
    out = subprocess.run([objdump(), "-t", str(ELF)], capture_output=True, text=True, check=True).stdout
    objs = collections.defaultdict(list)
    for line in out.splitlines():
        m = re.match(r"^([0-9a-f]{8}) (.{7}) (\S+)\s+([0-9a-f]{8}) (\S+)$", line)
        if m and m.group(2)[6] == "O" and int(m.group(4), 16) > 0:
            objs[m.group(3)].append((int(m.group(1), 16), int(m.group(4), 16), m.group(5), m.group(2)[0] == "l"))
    for v in objs.values():
        v.sort()
    return objs


def delinks(path):
    """([(name, start, end)] module data ranges, [(start, end, unit)] every unit's sections)."""
    ranges, unit_secs, unit = [], [], None
    for line in path.read_text().splitlines():
        if line and not line[0].isspace():
            unit = line.rstrip(":")
            continue
        m = re.match(r"\s+(\S+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)(.*)", line)
        if not m:
            continue
        s, e = int(m.group(2), 16), int(m.group(3), 16)
        if unit:
            unit_secs.append((s, e, unit))
        elif "kind:code" not in m.group(4) and m.group(1) not in SKIP_SECTIONS and e > s:
            ranges.append((m.group(1), s, e))
    return ranges, sorted(unit_secs)


def unit_at(unit_secs, addr):
    k = bisect.bisect_right(unit_secs, (addr, 1 << 33)) - 1
    return unit_secs[k] if k >= 0 and unit_secs[k][0] <= addr < unit_secs[k][1] else None


SYM_RE = re.compile(r"^(\S+) kind:(\S+) addr:0x([0-9a-f]+)(.*)$")


class SymFile:
    def __init__(self, path):
        self.path = path
        self.lines = path.read_bytes().decode().split("\n")
        self.entries = []   # [index, name, kind, addr, rest]
        for i, l in enumerate(self.lines):
            m = SYM_RE.match(l.rstrip("\r"))
            if m:
                self.entries.append([i, m.group(1), m.group(2), int(m.group(3), 16), m.group(4)])


def main():
    ap = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    ap.add_argument("--write", action="store_true")
    ap.add_argument("--verbose", action="store_true")
    a = ap.parse_args()

    # names the link or dsd look up; not `name = object + offset` (a field the linker script names, free to merge)
    protected = set(BY_NAME)
    for line in LCF_SYMBOLS.read_text().splitlines():
        line = line.split("#", 1)[0]
        if not re.match(r"\s*\w+\s*=\s*\w+\s*\+", line):
            protected.update(re.findall(r"[A-Za-z_@$][\w@$]*", line))
    objs = elf_objects()

    # relocations: (module value, address) -> [(file, line index)]; addresses only a load from one module may move
    relocs, pinned = {}, set()
    reloc_refs = collections.defaultdict(list)
    reloc_from = []        # (from module dir, from address, target module value, to address)
    for d, _, _ in MODULES:
        p = CFG / d / "relocs.txt"
        if not p.exists():
            continue
        L = p.read_bytes().decode().split("\n")
        relocs[p] = L
        for i, l in enumerate(L):
            m = re.search(r"from:0x([0-9a-f]+) kind:(\S+) to:0x([0-9a-f]+)(?: add:0x[0-9a-f]+)? module:(\S+)", l)
            if not m:
                continue
            key = (m.group(4), int(m.group(3), 16))
            if m.group(2) == "load" and not m.group(4).startswith("overlays"):
                reloc_refs[key].append((p, i))
                reloc_from.append((d, int(m.group(1), 16)) + key)
            else:
                for mod in re.findall(r"\d+", m.group(4)) if m.group(4).startswith("overlays") else [None]:
                    pinned.add((f"overlay({mod})" if mod else m.group(4), int(m.group(3), 16)))

    stats = collections.Counter()
    keeps, changes = [], []
    redirect = {}          # (module value, addr) -> (new to, delta)
    symfiles, plans, units = {}, [], {}
    for d, sec, modval in MODULES:
        sp = CFG / d / "symbols.txt"
        if not sp.exists() or not (CFG / d / "delinks.txt").exists():
            continue
        sf = symfiles[sp] = SymFile(sp)
        ranges, unit_secs = delinks(CFG / d / "delinks.txt")
        units[d] = units[modval] = unit_secs
        mobjs = objs.get(sec, [])
        starts = [o[0] for o in mobjs]
        removed, added, edits = set(), [], {}
        for rname, rs, re_ in ranges:
            kind = "bss" if rname == ".bss" else "data"
            # the objects in the range, without those inside (or overlapping) another
            inr = mobjs[bisect.bisect_left(starts, rs):bisect.bisect_left(starts, re_)]
            by_addr = collections.defaultdict(list)
            for o in inr:
                by_addr[o[0]].append(o)
            ents = sorted((e for e in sf.entries if rs <= e[3] < re_ and e[2].split("(")[0] in ("data", "bss")),
                          key=lambda e: e[3])
            ent_at = collections.defaultdict(list)
            for e in ents:
                ent_at[e[3]].append(e)
            chosen, end = [], rs
            for addr in sorted(by_addr):
                group = by_addr[addr]
                if addr < end or len({o[1] for o in group}) > 1:
                    keeps.append(("overlap", sec, hex(addr), [o[2] for o in group]))
                    stats["keep: overlapping objects"] += 1
                    end = max(end, addr + max(o[1] for o in group))
                    if chosen and chosen[-1][0] + chosen[-1][1] > addr:
                        chosen.pop()   # the object it overlaps is not used either
                    continue
                existing = {e[1] for e in ent_at.get(addr, [])}
                pick = next((o for o in group if o[2] in existing), None) or \
                    next((o for o in group if not o[3]), None) or sorted(group)[0]
                chosen.append(pick)
                end = addr + pick[1]
            cstarts = [o[0] for o in chosen]
            for e in ents:
                k = bisect.bisect_right(cstarts, e[3]) - 1
                o = chosen[k] if k >= 0 and e[3] < chosen[k][0] + chosen[k][1] else None
                if o is None:
                    stats["keep: entry outside every object"] += 1
                    keeps.append(("outside", sec, hex(e[3]), e[1]))
                elif o[0] == e[3]:
                    if len(ent_at[e[3]]) > 1 and e is not ent_at[e[3]][0]:
                        stats["keep: second entry at an address"] += 1
                        keeps.append(("second", sec, hex(e[3]), e[1]))
                        continue
                    edits[e[0]] = (e, o, kind)
                elif e[1] in protected or (modval, e[3]) in pinned:
                    stats["keep: entry inside an object (protected or pinned)"] += 1
                    keeps.append(("inside, kept", sec, hex(e[3]), e[1], o[2]))
                else:
                    removed.add(e[0])
                    redirect[(modval, e[3])] = (o[0], e[3] - o[0])
                    stats["entries merged into the object containing them"] += 1
                    changes.append(f"merge {sec} {e[1]} -> {o[2]}+0x{e[3] - o[0]:x}")
            have = {e[3] for e in ents if e[0] not in removed}
            for o in chosen:
                if o[0] not in have:
                    added.append((o, kind))
        plans.append((d, sec, modval, sf, unit_secs, removed, added, edits))

    # dsd refuses a local symbol that another unit refers to (a unit boundary that is not the object's, as os_thread's
    # reference to 0x020e580c in os_arena's .bss): such an object stays global
    shared = set()
    for d, frm, modval, to in reloc_from:
        to = redirect.get((modval, to), (to, 0))[0]
        if modval in units and unit_at(units[d], frm) != unit_at(units[modval], to):
            shared.add((modval, to))

    for d, sec, modval, sf, unit_secs, removed, added, edits in plans:
        # new lines and the edited lines, then sizes (against the entries as they will be)
        final = [(e[3], e[0]) for e in sf.entries if e[0] not in removed] + \
                [(o[0], None) for o, _ in added]
        final_addrs = sorted({x[0] for x in final})

        def inferred(addr):
            k = bisect.bisect_right(final_addrs, addr)
            nxt = final_addrs[k] if k < len(final_addrs) else 1 << 32
            u = unit_at(unit_secs, addr)
            return min(nxt, u[1] if u else 1 << 32) - addr

        def kind_text(kind, old, o):
            if inferred(o[0]) == o[1]:
                if kind == "bss":
                    return "bss"
                return old if old in ("data(any)",) or (old == "data(word)" and o[1] == 4) else "data(any)"
            if kind == "bss":
                return f"bss(size=0x{o[1]:x})"
            if old.startswith("data(word") and o[1] % 4 == 0:
                return "data(word)" if o[1] == 4 else f"data(word[{o[1] // 4}])"
            return f"data(byte[{o[1]}])"

        def attrs(rest, local):
            words = [w for w in rest.split() if w != "local"]
            if local and not any(w in ("local", "multidef", "weak") for w in words):
                words.insert(0, "local")
            return "".join(" " + w for w in words)

        def local(o):
            if o[3] and (modval, o[0]) in shared:
                stats["(local in the ELF, global here: another unit refers to them)"] += 1
            return o[3] and (modval, o[0]) not in shared

        for i, (e, o, kind) in edits.items():
            name = e[1] if e[1] in protected else o[2]
            new = f"{name} kind:{kind_text(kind, e[2], o)} addr:0x{e[3]:08x}{attrs(e[4], local(o) and name == o[2])}"
            old = sf.lines[i]
            cr = "\r" if old.endswith("\r") else ""
            if new != old.rstrip("\r"):
                sf.lines[i] = new + cr
                stats["entries renamed or sized"] += 1
                changes.append(f"edit {sec} {old.rstrip()} => {new}")
        new_lines = {}
        sorted_ents = sorted((e[3], e[0]) for e in sf.entries if e[2].split("(")[0] in ("data", "bss"))
        for o, kind in added:
            line = f"{o[2]} kind:{kind_text(kind, 'data(any)', o)} addr:0x{o[0]:08x}{' local' if local(o) else ''}"
            k = bisect.bisect_left(sorted_ents, (o[0], -1)) - 1
            after = sorted_ents[k][1] if k >= 0 else len(sf.lines) - 2
            new_lines.setdefault(after, []).append((o[0], line))
            stats["entries added"] += 1
            changes.append(f"add {sec} {line}")
        out = []
        for i, l in enumerate(sf.lines):
            if i not in removed:
                out.append(l)
            for _, nl in sorted(new_lines.get(i, [])):
                out.append(nl)
        sf.out = out

    # relocations into merged entries
    touched_relocs = set()
    for key, (to, delta) in redirect.items():
        for p, i in reloc_refs.get(key, []):
            l = relocs[p][i]
            cr = "\r" if l.endswith("\r") else ""
            m = re.search(r"to:0x([0-9a-f]+)(?: add:0x([0-9a-f]+))?", l)
            add = delta + (int(m.group(2), 16) if m.group(2) else 0)
            relocs[p][i] = l[:m.start()] + f"to:0x{to:08x} add:0x{add:x}" + l.rstrip("\r")[m.end():] + cr
            touched_relocs.add(p)
            stats["relocations moved to the containing object"] += 1

    if a.verbose:
        for c in changes:
            print(c)
    for k in keeps:
        print("keep", *k)
    for k, v in sorted(stats.items()):
        print(f"{v:6d}  {k}")
    if a.write:
        for p, sf in symfiles.items():
            data = "\n".join(sf.out).encode()
            if data != p.read_bytes():
                p.write_bytes(data)
        for p in touched_relocs:
            p.write_bytes("\n".join(relocs[p]).encode())
        print("written")


if __name__ == "__main__":
    main()
