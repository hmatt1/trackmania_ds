"""Matching game code against the ROM, a function at a time.

    python windows/match.py compile <src.cpp> [out dir] [extra flags...]
        compile with the game's flags (the mwcc lines of build.ninja); default out dir build/match
    python windows/match.py compare <obj.o> <lo> <hi>
        each ROM function in lo..hi (symbols.txt) and the object's function with the same bytes, by content
        (relocated words not compared, so names do not matter); then the object's functions that match nothing
    python windows/match.py diff <obj.o> <symbol or part of it> <rom addr>
        side by side: the ROM's instructions | the object's ("!!" where they differ)
    python windows/match.py variants <src.cpp> <variants.py> [--best N]
        compile source variants without touching the file and count each function's differing rows; variants.py
        defines VARIANTS = {"name": [(old, new) or (header, old, new), ...]}, PERMUTE = {"name": "lines"} (every
        order of those lines, e.g. declarations) and FUNCS = [(symbol, "0xaddr"), ...]; see cmd_variants

objdump: $OBJDUMP, arm-none-eabi-objdump on the PATH, or the GNU Arm Embedded Toolchain 10 2021.10 install.

--ov N (any command, and the tools that import this one: add_unit.py, place_names.py, unit_bounds.py, data_refs.py)
works on overlay N: its bytes (extract/arm9_overlays/ovNNN.bin from 0x020ffe00), its symbols.txt and relocs.txt next
to the main module's. Overlays 2 and 3 share their addresses, so one of them is chosen, never both.
"""
import os
import re
import runpy
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "tools"))
from filetypes import elf  # noqa: E402

ROM_BASE = 0x02000000


def objdump():
    for c in (os.environ.get("OBJDUMP"), shutil.which("arm-none-eabi-objdump"),
              r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-objdump.exe"):
        if c and Path(c).exists():
            return c
    sys.exit("arm-none-eabi-objdump not found; set OBJDUMP")


ITCM_BASE = 0x01ff8000
OV_BASE = 0x020ffe00   # where overlays 2 and 3 load (0 and 1 are empty)
OVERLAY = None         # the overlay the tools work on (--ov N); None: the main module


def take_overlay_arg(argv=None):
    """Remove `--ov N` from argv (sys.argv by default) and work on overlay N from then on."""
    global OVERLAY
    argv = sys.argv if argv is None else argv
    if "--ov" in argv:
        i = argv.index("--ov")
        OVERLAY = int(argv[i + 1], 0)
        del argv[i:i + 2]
    return OVERLAY


def cfg_dir():
    """The dsd-config folder of the module worked on: dsd-config/arm9, or dsd-config/arm9/overlays/ovNNN."""
    base = ROOT / "dsd-config/arm9"
    return base if OVERLAY is None else base / f"overlays/ov{OVERLAY:03d}"


class _Rom:
    """arm9.bin, indexed as `addr - ROM_BASE`; a slice below 0 (ITCM, 0x01ff8000..) reads itcm.bin, one from
    OV_BASE up the overlay chosen with --ov."""
    def __init__(self):
        self.main = (ROOT / "extract/arm9/arm9.bin").read_bytes()
        self.itcm = (ROOT / "extract/arm9/itcm.bin").read_bytes()
        self.ov = (ROOT / f"extract/arm9_overlays/ov{OVERLAY:03d}.bin").read_bytes() if OVERLAY is not None else b""

    def __getitem__(self, k):
        if isinstance(k, slice) and k.start is not None and k.start < 0:
            off = ROM_BASE - ITCM_BASE
            return self.itcm[k.start + off: k.stop + off]
        if OVERLAY is not None and isinstance(k, slice) and k.start is not None and k.start >= OV_BASE - ROM_BASE:
            off = OV_BASE - ROM_BASE
            return self.ov[k.start - off: k.stop - off]
        return self.main[k]


def rom():
    return _Rom()


SYMBOL_FILES = ("dsd-config/arm9/symbols.txt", "dsd-config/arm9/itcm/symbols.txt")


def symbol_files():
    """The main module's and the ITCM's symbols.txt, and the chosen overlay's."""
    return [ROOT / f for f in SYMBOL_FILES] + ([cfg_dir() / "symbols.txt"] if OVERLAY is not None else [])


def relocs_files():
    """relocs.txt of the main module and the ITCM, and of every overlay, or only the chosen one (their addresses
    overlap)."""
    ov = sorted((ROOT / "dsd-config/arm9/overlays").glob("*/relocs.txt")) if OVERLAY is None else [cfg_dir() / "relocs.txt"]
    return [ROOT / "dsd-config/arm9/relocs.txt", ROOT / "dsd-config/arm9/itcm/relocs.txt"] + ov


def _symbol_lines():
    return [ln for f in symbol_files() for ln in f.read_text(encoding="latin-1").splitlines()]


def rom_functions(lo=0, hi=1 << 32):
    out = []
    for ln in _symbol_lines():
        m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", ln)
        if m and lo <= int(m.group(4), 16) < hi:
            out.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
    return sorted(out)


def symbol_names():
    out = {}
    for ln in _symbol_lines():
        m = re.match(r"(\S+) kind:.* addr:0x([0-9a-f]+)", ln)
        if m:
            out.setdefault(int(m.group(2), 16), m.group(1))
    return out


def rom_relocs(addr, size, _cache={}):
    """{offset in the function: target name} from relocs.txt (a call's or a load's target)."""
    if not _cache:
        names = symbol_names()
        # a target in DTCM or an overlay is named from that module's symbols (overlays share addresses)
        module_names = {}

        def names_of(module):
            if module in ("main", "itcm", "overlays"):
                return names
            if module not in module_names:
                m = re.match(r"overlay\((\d+)\)", module)
                f = ROOT / ("dsd-config/arm9/overlays/ov%03d/symbols.txt" % int(m.group(1)) if m
                            else f"dsd-config/arm9/{module}/symbols.txt")
                d = {}
                if f.exists():
                    for ln in f.read_text(encoding="latin-1").splitlines():
                        mm = re.match(r"(\S+) kind:.* addr:0x([0-9a-f]+)", ln)
                        if mm:
                            d.setdefault(int(mm.group(2), 16), mm.group(1))
                module_names[module] = d
            return module_names[module]
        for f in relocs_files():
            for ln in f.read_text(encoding="latin-1").splitlines():
                m = re.match(r"from:0x([0-9a-f]+) kind:\w+ to:0x([0-9a-f]+)(?: module:(\S+))?", ln)
                if m:
                    to = int(m.group(2), 16)
                    nm = names_of(m.group(3) or "main")
                    _cache[int(m.group(1), 16)] = nm.get(to, nm.get(to & ~1, hex(to)))
    return {fr - addr: n for fr, n in _cache.items() if addr <= fr < addr + size}


def best_hit(hits, addr, size, current):
    """Of the object's functions with the ROM function's bytes: the one already named so, else the one whose
    relocations name the same targets at the same places most often."""
    for f in hits:
        if f["name"] == current:
            return f
    rel = rom_relocs(addr, size)
    # then the name most like the current one (a class renamed: the same member of the same template)
    import difflib
    # (a placeholder name like func_02044ae4 says nothing: then the earliest copy in the object, whose functions
    # are in the ROM's order)
    placeholder = re.match(r"(func|data)_", current) is not None
    return max(hits, key=lambda f: (sum(1 for off, n in f["rel"].items() if rel.get(off) == n),
                                    0 if placeholder else difflib.SequenceMatcher(None, f["name"], current).ratio(),
                                    -f["shndx"]))


def obj_functions(path):
    o = next(elf.read_objects(str(path)))
    out = []
    for s in sorted(o.functions(), key=lambda s: s.shndx):
        data = o.sections[s.shndx].data[s.value:s.value + s.size]
        mask = {r.offset - s.value + k for r in o.relocs.get(s.shndx, []) if s.value <= r.offset < s.value + s.size
                for k in range(4)}
        rel = {r.offset - s.value: r.symbol.name for r in o.relocs.get(s.shndx, [])
               if s.value <= r.offset < s.value + s.size}
        out.append(dict(shndx=s.shndx, name=s.name, size=s.size, data=data, mask=mask, rel=rel,
                        mode="thumb" if s.thumb else "arm"))
    return out


def obj_referenced(path):
    """Names of the symbols the object's code and data refer to (relocations outside the debug sections)."""
    o = next(elf.read_objects(str(path)))
    return {r.symbol.name for i, rs in o.relocs.items() if not o.sections[i].name.startswith(".debug") for r in rs}


def obj_undefined(path):
    """Names the object refers to and does not define (its undefined symbols)."""
    o = next(elf.read_objects(str(path)))
    return {s.name for s in o.symbols if s.name and s.shndx == 0}


def game_flags():
    """cc, flags and includes of the game's mwcc lines in build.ninja."""
    text = (ROOT / "build.ninja").read_text(encoding="latin-1")
    m = re.search(r"build build\\src\\\S+\.o: mwcc src\\\S+\n((?:  .*\n)+)", text)
    if not m:
        sys.exit("no mwcc line for src/ in build.ninja: run ninja once")
    v = dict(re.findall(r"  (\w+) = (.*)", m.group(1)))
    return v["cc"], v["cflags"].split(), v["includes"].split()


def compile_(src, out_dir, extra=()):
    cc, cflags, includes = game_flags()
    out_dir = Path(out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    r = subprocess.run([str(ROOT / cc)] + cflags + list(extra) + includes + ["-c", str(src), "-o", str(out_dir) + os.sep],
                       cwd=ROOT, capture_output=True, text=True)
    msg = (r.stdout + r.stderr).strip()
    if r.returncode:
        sys.exit(msg)
    return out_dir / (Path(src).stem + ".o"), msg


def bad_bytes(rom_bytes, f, addr, size):
    rb = rom_bytes[addr - ROM_BASE: addr - ROM_BASE + size]
    return [i for i in range(min(len(f["data"]), len(rb))) if i not in f["mask"] and f["data"][i] != rb[i]]


def cmd_compare(obj, lo, hi):
    lo, hi = int(lo, 16), int(hi, 16)
    rb, funcs = rom(), obj_functions(obj)
    matched = set()
    print("ROM function                                       size  object function")
    for a, size, name, mode in rom_functions(lo, hi):
        hits = [i for i, f in enumerate(funcs) if f["size"] == size and not bad_bytes(rb, f, a, size)]
        matched.update(hits)
        extra = f" (+{len(hits) - 1})" if len(hits) > 1 else ""
        print(f"{a:08x} {name[:42]:42} {size:#5x} {mode[0]}  {'OK  ' + funcs[hits[0]]['name'] + extra if hits else '--'}")
    print("\nobject functions matching nothing (section order):")
    for i, f in enumerate(funcs):
        if i not in matched:
            best = min(((len(bad_bytes(rb, f, a, size)) + abs(size - f["size"]), a, size) for a, size, _, _ in
                        rom_functions(lo, hi)), default=None)
            print(f"  [{f['shndx']:3}] {f['name'][:80]:80} {f['size']:#5x} {f['mode'][0]}"
                  + (f"  closest {best[1]:08x} ({best[2]:#x}) diff {best[0]}" if best else ""))


def disassemble(b, mode):
    with tempfile.NamedTemporaryFile(suffix=".bin", delete=False) as f:
        f.write(b)
    try:
        args = [objdump(), "-D", "-b", "binary", "-m", "arm"] + (["-M", "force-thumb"] if mode == "thumb" else []) + [f.name]
        out = subprocess.run(args, capture_output=True, text=True).stdout
    finally:
        os.unlink(f.name)
    rows = {}
    for ln in out.splitlines():
        m = re.match(r"\s*([0-9a-f]+):\s+((?:[0-9a-f]{2,8} ?)+)\s+(.*)", ln)
        if m:
            rows[int(m.group(1), 16)] = (m.group(2).strip(), re.sub(r"\s+", " ", m.group(3)).split(";")[0][:38])
    return rows


def cmd_diff(obj, sub, addr, quiet=False):
    addr = int(addr, 16)
    found = [(size, mode) for a, size, _, mode in rom_functions() if a == addr]
    if not found:
        sys.exit(f"no function at {addr:#x} in symbols.txt")
    size, mode = found[0]
    funcs = obj_functions(obj)
    cands = [f for f in funcs if f["name"] == sub] or [f for f in funcs if sub in f["name"]]
    if not cands:
        sys.exit(f"no function like {sub} in {obj}")
    f = cands[0]
    rb = rom()[addr - ROM_BASE: addr - ROM_BASE + size]
    a, b = disassemble(rb, mode), disassemble(f["data"], mode)
    bad = 0
    lines = [f"{f['name']}  object {f['size']:#x}  ROM {size:#x} ({mode})"]
    for off in sorted(set(a) | set(b)):
        ra, rb_ = a.get(off, ("", "")), b.get(off, ("", ""))
        # the row's own bytes, relocated ones not compared (a Thumb movs right before a bl is a row of its own)
        n = max(len(ra[0].replace(" ", "")), len(rb_[0].replace(" ", ""))) // 2 or 2
        same = ra[0] == rb_[0] or all(i in f["mask"] or i >= len(f["data"]) or i >= len(rb) or f["data"][i] == rb[i]
                                      for i in range(off, off + n))
        bad += not same
        note = f"  [{f['rel'][off][:30]}]" if off in f["rel"] else ""
        lines.append(f"{'  ' if same else '!!'} {off:4x}  {ra[1]:38} | {rb_[1]:38}{note}")
    lines.append(f"{bad} differing rows")
    if not quiet:
        print("\n".join(lines))
    return bad


def cmd_variants(src, spec_path, best=None):
    """VARIANTS = {"name": [(old, new), ...]}: textual replacements in src; a 3-tuple (header, old, new) edits a copy
    of that header (a path relative to the repo, e.g. "src/unk_020069b8.h"), put next to the variant, which the
    compiler finds first. PERMUTE = {"name": "one line per declaration"}: one variant per order of those lines (the
    block must occur in src once; at most 5040 orders). FUNCS = [(symbol part, "0xaddr"), ...]. With --best N only
    the N variants with the fewest differing rows (summed over FUNCS) are printed, best first."""
    import itertools
    spec = runpy.run_path(spec_path)
    base = Path(src).read_text()
    work = ROOT / "build/match/variants"
    variants = dict(spec.get("VARIANTS", {}))
    for pname, block in spec.get("PERMUTE", {}).items():
        block = block.strip("\n")
        lines = block.split("\n")
        for k, perm in enumerate(itertools.permutations(lines)):
            if k >= 5040:
                break
            variants[f"{pname}{k}"] = [(block, "\n".join(perm))]
    results = []
    for name, reps in variants.items():
        text, headers, missing = base, {}, None
        for r in reps:
            if len(r) == 3:
                h, old, new = r
                ht = headers.get(h) or (ROOT / h).read_text()
                if old not in ht:
                    missing = old
                    break
                headers[h] = ht.replace(old, new)
            else:
                old, new = r
                if old not in text:
                    missing = old
                    break
                text = text.replace(old, new)
        if missing is not None:
            print(f"{name:30} not applied: '{missing[:40]}' not found")
            continue
        d = work / re.sub(r"\W", "_", name)
        d.mkdir(parents=True, exist_ok=True)
        for h, ht in headers.items():
            # A header that includes the edited one finds its own directory's copy first, so its siblings come too.
            for sib in (ROOT / h).parent.glob("*.h"):
                if sib.name not in {Path(x).name for x in headers}:
                    shutil.copyfile(sib, d / sib.name)
            (d / Path(h).name).write_text(ht)
        s = d / Path(src).name
        s.write_text(text)
        try:
            obj, _ = compile_(s, d, ["-i", str(d), "-i", str(Path(src).parent), "-i", "src"])
        except SystemExit as e:
            print(f"{name:30} compile error: {str(e)[:80]}")
            continue
        rows = [cmd_diff(obj, sym, addr, quiet=True) for sym, addr in spec["FUNCS"]]
        line = f"{name:30} " + "  ".join(f"{sym}={n}" for (sym, _), n in zip(spec["FUNCS"], rows))
        if best is None:
            print(line, flush=True)
        results.append((sum(n if isinstance(n, int) else 10**6 for n in rows), line))
    if best is not None:
        for _, line in sorted(results)[:best]:
            print(line)


def main():
    take_overlay_arg()
    if len(sys.argv) < 2 or sys.argv[1] not in ("compile", "compare", "diff", "variants"):
        sys.exit(__doc__)
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == "compile":
        out = args[1] if len(args) > 1 and not args[1].startswith("-") else ROOT / "build/match"
        extra, rest = [], args[1:]
        while rest:
            a = rest.pop(0)
            if a.startswith("-"):
                extra.append(a)
                # an option's value (-i <dir>, -D <name>) follows it as the next argument
                if a in ("-i", "-I", "-D", "-U", "-ir") and rest:
                    extra.append(rest.pop(0))
        obj, msg = compile_(args[0], out, extra)
        print(msg or obj)
    elif cmd == "compare":
        cmd_compare(*args)
    elif cmd == "diff":
        cmd_diff(args[0], args[1], args[2])
    else:
        best = int(args[args.index("--best") + 1]) if "--best" in args else None
        cmd_variants(args[0], args[1], best)


if __name__ == "__main__":
    main()
