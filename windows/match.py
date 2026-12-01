"""Matching game code against the ROM, a function at a time.

    python windows/match.py compile <src.cpp> [out dir] [extra flags...]
        compile with the game's flags (the mwcc lines of build.ninja); default out dir build/match
    python windows/match.py compare <obj.o> <lo> <hi>
        each ROM function in lo..hi (symbols.txt) and the object's function with the same bytes, by content
        (relocated words not compared, so names do not matter); then the object's functions that match nothing
    python windows/match.py diff <obj.o> <symbol or part of it> <rom addr>
        side by side: the ROM's instructions | the object's ("!!" where they differ)
    python windows/match.py variants <src.cpp> <variants.py>
        compile source variants without touching the file and count each function's differing rows; variants.py
        defines VARIANTS = {"name": [(old, new), ...]} and FUNCS = [(symbol, "0xaddr"), ...]

objdump: $OBJDUMP, arm-none-eabi-objdump on the PATH, or the GNU Arm Embedded Toolchain 10 2021.10 install.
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


def rom():
    return (ROOT / "extract/arm9/arm9.bin").read_bytes()


def rom_functions(lo=0, hi=1 << 32):
    out = []
    for ln in (ROOT / "dsd-config/arm9/symbols.txt").read_text(encoding="latin-1").splitlines():
        m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", ln)
        if m and lo <= int(m.group(4), 16) < hi:
            out.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
    return sorted(out)


def symbol_names():
    out = {}
    for ln in (ROOT / "dsd-config/arm9/symbols.txt").read_text(encoding="latin-1").splitlines():
        m = re.match(r"(\S+) kind:.* addr:0x([0-9a-f]+)", ln)
        if m:
            out.setdefault(int(m.group(2), 16), m.group(1))
    return out


def rom_relocs(addr, size, _cache={}):
    """{offset in the function: target name} from relocs.txt (a call's or a load's target)."""
    if not _cache:
        names = symbol_names()
        files = [ROOT / "dsd-config/arm9/relocs.txt"] + sorted((ROOT / "dsd-config/arm9/overlays").glob("*/relocs.txt"))
        for f in files:
            for ln in f.read_text(encoding="latin-1").splitlines():
                m = re.match(r"from:0x([0-9a-f]+) kind:\w+ to:0x([0-9a-f]+)", ln)
                if m:
                    to = int(m.group(2), 16)
                    _cache[int(m.group(1), 16)] = names.get(to, names.get(to & ~1, hex(to)))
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
        masked = any(k <= off < k + 4 or off <= k < off + 4 for k in f["rel"])
        same = ra[0] == rb_[0] or masked
        bad += not same
        note = f"  [{f['rel'][off][:30]}]" if off in f["rel"] else ""
        lines.append(f"{'  ' if same else '!!'} {off:4x}  {ra[1]:38} | {rb_[1]:38}{note}")
    lines.append(f"{bad} differing rows")
    if not quiet:
        print("\n".join(lines))
    return bad


def cmd_variants(src, spec_path):
    spec = runpy.run_path(spec_path)
    base = Path(src).read_text()
    work = ROOT / "build/match/variants"
    for name, reps in spec["VARIANTS"].items():
        text = base
        missing = [old for old, _ in reps if old not in text]
        if missing:
            print(f"{name:30} not applied: '{missing[0][:40]}' not found")
            continue
        for old, new in reps:
            text = text.replace(old, new)
        d = work / re.sub(r"\W", "_", name)
        d.mkdir(parents=True, exist_ok=True)
        s = d / Path(src).name
        s.write_text(text)
        obj, _ = compile_(s, d, ["-i", str(Path(src).parent)])
        res = [f"{sym}={cmd_diff(obj, sym, addr, quiet=True)}" for sym, addr in spec["FUNCS"]]
        print(f"{name:30} " + "  ".join(res))


def main():
    if len(sys.argv) < 2 or sys.argv[1] not in ("compile", "compare", "diff", "variants"):
        sys.exit(__doc__)
    cmd, args = sys.argv[1], sys.argv[2:]
    if cmd == "compile":
        out = args[1] if len(args) > 1 and not args[1].startswith("-") else ROOT / "build/match"
        extra = [a for a in args[1:] if a.startswith("-")]
        obj, msg = compile_(args[0], out, extra)
        print(msg or obj)
    elif cmd == "compare":
        cmd_compare(*args)
    elif cmd == "diff":
        cmd_diff(args[0], args[1], args[2])
    else:
        cmd_variants(args[0], args[1])


if __name__ == "__main__":
    main()
