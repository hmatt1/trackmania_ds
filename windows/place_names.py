"""Name a complete unit's functions by their place, as the link will put them.

    python windows/place_names.py <obj.o> <lo> <hi>           report
    python windows/place_names.py <obj.o> <lo> <hi> -w        also rename in dsd-config/arm9/symbols.txt
    python windows/place_names.py --ov 2 <obj.o> <lo> <hi>    a unit of overlay 2 (its symbols.txt and relocs.txt)
    (-d also prints the data each relocation reaches)

add_unit.py names each ROM function after an object function with the same bytes; where several functions have the
same bytes (a template's copies for several types, tiny getters), the name can land on the wrong copy, the copy the
ROM needs is then unreferenced and the link drops it. This simulates the link instead: the object's functions are
assigned to the ROM's in order (the longest in-order chain of byte matches whose relocations to named outside
symbols agree, keeping what the object or the rest of the ROM refers to), then reports ROM functions left without a
function (MISSING), referenced object functions left out (EXTRA live) and relocations that would land elsewhere.
With -w each ROM function in lo..hi takes its assigned function's name (string-pool offsets are reported but not
resolved: compare the pool's bytes).
"""
import sys, re, bisect
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import match
match.take_overlay_arg()
CFG = match.cfg_dir()
args = [a for a in sys.argv[1:] if not a.startswith("-")]
obj = args[0]
lo = int(args[1], 16) if len(args) > 1 else 0x02046e5c
hi = int(args[2], 16) if len(args) > 2 else 0x02053314
rb = match.rom()
funcs = match.obj_functions(obj)
roms = match.rom_functions(lo, hi)
names = match.symbol_names()
addr_of = {}
for ln in (match.ROOT / "dsd-config/arm9/symbols.txt").read_text(encoding="latin-1").splitlines() + (
        (CFG / "symbols.txt").read_text(encoding="latin-1").splitlines() if match.OVERLAY is not None else []):
    m = re.match(r"(\S+) kind:.* addr:0x([0-9a-f]+)", ln)
    if m: addr_of.setdefault(m.group(1), int(m.group(2), 16))
relraw = {}
relkind_load = set()
extsrc = []
# the module's own relocations, and the others' (ITCM, DTCM, the overlays, or with --ov the main module's and that
# overlay's: overlays share their addresses)
ovs = list((match.ROOT / "dsd-config/arm9/overlays").glob("*/relocs.txt")) if match.OVERLAY is None else [CFG / "relocs.txt"]
for fp in [match.ROOT / "dsd-config/arm9/relocs.txt"] + list((match.ROOT / "dsd-config/arm9").glob("*/relocs.txt")) + ovs:
    main = fp.parent == CFG
    for ln in fp.read_text(encoding="latin-1").splitlines():
        m = re.match(r"from:0x([0-9a-f]+) kind:(\w+) to:0x([0-9a-f]+)(?: add:0x([0-9a-f]+))?", ln)
        if not m: continue
        mo = re.search(r"module:overlay\((\d+)\)", ln)
        if not main and mo and int(mo.group(1)) != match.OVERLAY: continue   # into another overlay: not this module's
        if main:
            relraw[int(m.group(1), 16)] = int(m.group(3), 16)
            if m.group(2) == "load": relkind_load.add(int(m.group(1), 16))
        else: extsrc.append(int(m.group(3), 16))
objnames = {f["name"]: k for k, f in enumerate(funcs)}
def ext_ok(f, a):
    # relocations to outside named symbols must agree
    for off, s in f["rel"].items():
        if s in objnames: continue
        t = relraw.get(a + off)
        if s in addr_of and t is not None and (t & ~1) != addr_of[s]:
            return False
    return True
# liveness first: global functions (other objects may call them) except stand-ins, data references, closure
from filetypes import elf
o = next(elf.read_objects(obj))
binds = {sy.name: sy.bind for sy in o.functions()}
live = {f["name"] for f in funcs if binds.get(f["name"]) != 13 and "standin" not in f["name"] and not f["name"].endswith(("C2Ev", "D2Ev")) and "__sinit" not in f["name"]}
for i, rs in o.relocs.items():
    sn = o.sections[i].name
    if sn.startswith(".debug") or sn.startswith(".text"): continue
    for r in rs: live.add(r.symbol.name)
for _pass in range(3):
    work = list(live)
    while work:
        n = work.pop()
        if n in objnames:
            for t in funcs[objnames[n]]["rel"].values():
                if t not in live:
                    live.add(t); work.append(t)
    extref = {t & ~1 for fr, t in relraw.items() if not (lo <= fr < hi)} | {t & ~1 for t in extsrc}
    cand = []
    for f in funcs:
        c = [i for i, (a, size, _, _) in enumerate(roms) if f["size"] == size and not match.bad_bytes(rb, f, a, size) and ext_ok(f, a)
             and (f["name"] in live or a in extref)]
        cand.append(c)
    tails, tails_idx, prev = [], [], {}
    for k in range(len(funcs)):
        for i in sorted(cand[k], reverse=True):
            p = bisect.bisect_left(tails, i)
            node = (k, i)
            prev[node] = tails_idx[p - 1] if p > 0 else None
            if p == len(tails): tails.append(i); tails_idx.append(node)
            else: tails[p] = i; tails_idx[p] = node
    chain = []
    node = tails_idx[-1] if tails_idx else None
    while node is not None:
        chain.append(node); node = prev[node]
    o2r = {k: i for k, i in chain}
    live |= {funcs[k]['name'] for k in o2r}
o2r = {k: i for k, i in chain}
r2o = {i: k for k, i in chain}
# referenced object functions
refd = set()
for k, f in enumerate(funcs):
    for s in f["rel"].values(): refd.add(s)
# object symbol -> ROM address from assigned functions
assigned_addr = {funcs[k]["name"]: roms[i][0] for k, i in o2r.items()}
datamap, out = {}, []
nbad = 0
for k, i in sorted(o2r.items()):
    f = funcs[k]; a = roms[i][0]
    for off, s in sorted(f["rel"].items()):
        t = relraw.get(a + off)
        if t is None: continue
        t &= ~1
        if s in objnames:
            if s in assigned_addr:
                if assigned_addr[s] != t:
                    nbad += 1; out.append(f"  RELOC {a:08x}+{off:#x} {f['name'][:50]} -> {s[:60]} at {assigned_addr[s]:08x}, ROM {t:08x} {names.get(t,'')}")
            elif s in addr_of and addr_of[s] == t:
                pass  # multidef copy resolved elsewhere
            else:
                nbad += 1; out.append(f"  RELOC {a:08x}+{off:#x} {f['name'][:50]} -> {s[:60]} (not placed), ROM {t:08x} {names.get(t,'')}")
        elif s in addr_of:
            pass
        else:
            if (a + off) in relkind_load:
                t = int.from_bytes(rb[a + off - 0x02000000:a + off - 0x02000000 + 4], "little") - int.from_bytes(f["data"][off:off + 4], "little")
            if s in datamap and datamap[s] != t:
                nbad += 1; out.append(f"  DATA  {a:08x}+{off:#x} {s[:60]} {datamap[s]:08x} vs {t:08x}")
            datamap.setdefault(s, t)
print("\n".join(out))
for i, r in enumerate(roms):
    if i not in r2o: print(f"MISSING {r[0]:08x} {r[1]:#x} {r[2]}")
for k, f in enumerate(funcs):
    if k not in o2r and f["name"] in live and not (f["name"] in addr_of and not (lo <= addr_of[f['name']] < hi)):
        print(f"EXTRA live: [{k}] {f['name'][:100]} ({f['size']:#x})")
print(f"placed {len(o2r)} of {len(roms)}, reloc problems {nbad}")
if "-d" in sys.argv:
    for kk, v in sorted(datamap.items(), key=lambda x: x[1]): print(f"  {v:08x} {kk}")
if "-w" in sys.argv:
    p = CFG / "symbols.txt"
    t = p.read_text(encoding="latin-1")
    want = {roms[i][0]: funcs[k]["name"] for k, i in o2r.items()}
    # names that will move: free them first
    lines = t.split("\n")
    out_l, changed = [], 0
    newnames = set(want.values())
    for ln in lines:
        m = re.match(r"(\S+) (kind:function\S* addr:0x([0-9a-f]+))(.*)", ln)
        if m:
            a = int(m.group(3), 16)
            if a in want and m.group(1) != want[a]:
                ln = f"{want[a]} {m.group(2)}{m.group(4)}"; changed += 1
            elif a not in want and m.group(1) in newnames and lo <= a < hi:
                ln = f"func_{a:08x} {m.group(2)}{m.group(4)}"; changed += 1
        out_l.append(ln)
    p.write_text("\n".join(out_l), encoding="latin-1", newline="\n")
    print("renamed", changed)
