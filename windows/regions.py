"""Source variants of a unit, compiled several at a time, with the differing rows counted by region of a function.

    python windows/regions.py [--ov N] <src.cpp> <spec.py> [--jobs 8] [--best N] [--only substr]

A change that fixes one loop of a long function can leave the total almost unchanged; the count per region shows it.
spec.py defines:
    FUNCS = [(symbol part, "0xaddr", {"region": (lo, hi), ...}), ...]   offsets in the function; {} for the total only
    VARIANTS = {"name": [(old, new), ...]}                              textual replacements in the source
    PERMUTE = {"name": "lines"}                                         every order of those lines (at most LIMIT)
    BASE = [(old, new), ...]                                            applied to every variant first (optional)
The variant "base" (BASE alone) is always run first. Rows are 4 bytes (ARM) or 2 (Thumb) at equal offsets, relocated
bytes not compared; a size other than the ROM's is shown as "size+N".
"""
import itertools
import re
import runpy
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402

ROOT = match.ROOT
LIMIT = 5040


def count(f, rb, step, regions):
    """Differing rows of object function f against the ROM bytes rb: (total, {region: n})."""
    out = dict.fromkeys(regions, 0)
    total = 0
    n = max(len(f["data"]), len(rb))
    for off in range(0, n, step):
        same = all(i in f["mask"] or (i < len(f["data"]) and i < len(rb) and f["data"][i] == rb[i])
                   for i in range(off, off + step))
        if not same:
            total += 1
            for name, (lo, hi) in regions.items():
                if lo <= off < hi:
                    out[name] += 1
    return total, out


def run_one(name, text, src, funcs, rom_bytes):
    d = ROOT / "build/match/regions" / re.sub(r"\W", "_", name)
    d.mkdir(parents=True, exist_ok=True)
    s = d / Path(src).name
    s.write_text(text)
    try:
        obj, _ = match.compile_(s, d, ["-i", str(Path(src).parent), "-i", "src"])
    except SystemExit as e:
        return name, None, f"compile error: {str(e)[:300]}"
    ofuncs = match.obj_functions(obj)
    total, parts = 0, []
    for (sym, addr, regions), (rb, step) in zip(funcs, rom_bytes):
        cands = [f for f in ofuncs if f["name"] == sym] or [f for f in ofuncs if sym in f["name"]]
        if not cands:
            return name, None, f"no function like {sym}"
        f = cands[0]
        t, reg = count(f, rb, step, regions)
        total += t
        size = "" if len(f["data"]) == len(rb) else f" size{len(f['data']) - len(rb):+d}"
        parts.append(f"{sym[-8:]}={t}{size}" + ("" if not regions else " (" + " ".join(f"{k}:{v}" for k, v in reg.items()) + ")"))
    return name, total, "  ".join(parts)


def main():
    match.take_overlay_arg()
    args = sys.argv[1:]
    opts = {"--jobs": "8", "--best": None, "--only": None}
    for o in list(opts):
        if o in args:
            i = args.index(o)
            opts[o] = args[i + 1]
            del args[i:i + 2]
    if len(args) != 2:
        sys.exit(__doc__)
    src, spec_path = args
    spec = runpy.run_path(spec_path)
    base = Path(src).read_text()
    for old, new in spec.get("BASE", []):
        if old not in base:
            sys.exit(f"BASE: '{old[:50]}' not found")
        base = base.replace(old, new)
    funcs = [(f[0], f[1], f[2] if len(f) > 2 else {}) for f in spec["FUNCS"]]
    rom, known = match.rom(), {a: (size, mode) for a, size, _, mode in match.rom_functions()}
    rom_bytes = []
    for _, addr, _ in funcs:
        a = int(addr, 16)
        size, mode = known[a]
        rom_bytes.append((rom[a - match.ROM_BASE: a - match.ROM_BASE + size], 2 if mode == "thumb" else 4))
    variants = {"base": []}
    variants.update(spec.get("VARIANTS", {}))
    for pname, block in spec.get("PERMUTE", {}).items():
        block = block.strip("\n")
        for k, perm in enumerate(itertools.permutations(block.split("\n"))):
            if k >= LIMIT:
                break
            variants[f"{pname}{k}"] = [(block, "\n".join(perm))]
    jobs = []
    for name, reps in variants.items():
        if opts["--only"] and name != "base" and opts["--only"] not in name:
            continue
        text, missing = base, None
        for old, new in reps:
            if old not in text:
                missing = old
                break
            text = text.replace(old, new)
        if missing is not None:
            print(f"{name:30} not applied: '{missing[:50]}' not found")
            continue
        jobs.append((name, text))
    results = []
    with ThreadPoolExecutor(int(opts["--jobs"])) as ex:
        for name, total, line in ex.map(lambda j: run_one(j[0], j[1], src, funcs, rom_bytes), jobs):
            if opts["--best"] is None:
                print(f"{name:30} {'' if total is None else total:>5}  {line}", flush=True)
            results.append((10**6 if total is None else total, name, line))
    if opts["--best"] is not None:
        for total, name, line in sorted(results)[:int(opts["--best"])]:
            print(f"{name:30} {total:>5}  {line}")


if __name__ == "__main__":
    main()
