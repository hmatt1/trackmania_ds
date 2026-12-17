"""Many variants of one draft function in one compile of its unit, each scored against the ROM.

    python windows/multivariant.py [--ov N] <src.cpp> <spec.py> [--chunk 150] [--jobs 6] [--show 20] [--sample N] [--seed S]

Every variant is the draft with the spec's transforms applied, renamed `<name>_mvN` and written after the draft in a
copy of the unit; the copy is compiled once per chunk of variants and each copy's bytes are compared with the ROM
function (rows of 4 bytes, relocated bytes not compared; a size other than the ROM's adds 1000). A chunk that does not
compile is split in halves until the variants that fail are left out. Hundreds of variants take a few minutes, against
one compile per variant for match.py variants / regions.py, so every combination of several independent forms (use
sites, declarations, getters, one-field structs) can be swept at once.

spec.py defines:
    BASE = [(old, new), ...]      applied to the unit first, e.g. ("#ifndef NONMATCHING\\n#pragma defer_codegen off\\n#endif",
                                  "#define NONMATCHING 1\\n") so the C draft is compiled instead of the asm stand-in
    START = "<the draft's first line, with its opening brace>"   (the draft runs to the matching brace)
    ROMADDR = "0x..."             the ROM function
    DIMS = {dim: {choice: fn(text) -> text}}   transforms of the draft's text, applied in DIMS order; every
                                  combination of choices is one variant (a transform that raises skips the variant)
    FILTER = fn(combo) -> bool    optional
    DECL = "<the member's declaration line in the class body, with newline>"   for a member declared in the unit
    HDECL = ("src/<header>.h", "<declaration line>")                            for a member declared in a header
                                  (a copy of the header with the variants' declarations is put first on the path)
Build files go to build/match/multi/. Example (src/unk_ov002_02116a2c.cpp, 0x02117790, matched this way): DIMS over
how the car is read (local, getter, struct), each of its use sites (local or `self->unk_28`), the rpm and q forms.
"""
import itertools
import random
import re
import runpy
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402


def main():
    match.take_overlay_arg()
    args = sys.argv[1:]
    opts = {"--chunk": "150", "--show": "20", "--sample": "0", "--seed": "1", "--jobs": "6"}
    for o in list(opts):
        if o in args:
            i = args.index(o)
            opts[o] = args[i + 1]
            del args[i:i + 2]
    if len(args) != 2:
        sys.exit(__doc__)
    src, spec_path = args
    spec = runpy.run_path(spec_path)
    text = Path(src).read_text()
    for old, new in spec.get("BASE", []):
        if old not in text:
            sys.exit(f"BASE: '{old[:50]}' not found")
        text = text.replace(old, new)
    start = text.index(spec["START"])
    depth, k = 0, start
    while True:
        c = text[k]
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
            if depth == 0:
                break
        k += 1
    draft = text[start:k + 1]
    fname = re.search(r"(\w+)\s*\(", spec["START"]).group(1)

    dims = spec["DIMS"]
    keys = list(dims)
    combos = [dict(zip(keys, v)) for v in itertools.product(*(dims[d] for d in keys))]
    if "FILTER" in spec:
        combos = [c for c in combos if spec["FILTER"](c)]
    if int(opts["--sample"]) and len(combos) > int(opts["--sample"]):
        random.seed(int(opts["--seed"]))
        combos = random.sample(combos, int(opts["--sample"]))

    rom = match.rom()
    a = int(spec["ROMADDR"], 16)
    size = {x: s for x, s, _, _ in match.rom_functions()}[a]
    rb = rom[a - match.ROM_BASE:a - match.ROM_BASE + size]

    def rows(f):
        bad = 0
        for off in range(0, max(len(f["data"]), len(rb)), 4):
            if not all(i in f["mask"] or (i < len(f["data"]) and i < len(rb) and f["data"][i] == rb[i])
                       for i in range(off, off + 4)):
                bad += 1
        return bad + (0 if len(f["data"]) == len(rb) else 1000)

    def run_chunk(ci, chunk):
        parts = []
        for j, c in chunk:
            t = draft
            try:
                for d in keys:
                    t = dims[d][c[d]](t)
            except Exception:  # noqa: BLE001 - a transform that does not apply skips the variant
                continue
            parts.append(t.replace(fname + "(", f"{fname}_mv{j}(", 1))
        full = text[:k + 1] + "\n" + "\n".join(parts) + text[k + 1:]
        if "DECL" in spec:
            dl = spec["DECL"]
            full = full.replace(dl, dl + "".join(dl.replace(fname + "(", f"{fname}_mv{j}(", 1) for j, _ in chunk), 1)
        d = match.ROOT / "build/match/multi" / f"c{ci}"
        d.mkdir(parents=True, exist_ok=True)
        s = d / Path(src).name
        s.write_text(full)
        if "HDECL" in spec:
            hp, dl = spec["HDECL"]
            ht = (match.ROOT / hp).read_text()
            decls = "".join(dl.replace(fname + "(", f"{fname}_mv{j}(", 1) for j, _ in chunk)
            (d / Path(hp).name).write_text(ht.replace(dl, dl + decls, 1))
        try:
            obj, _ = match.compile_(s, d, ["-i", str(d), "-i", str(Path(src).parent), "-i", "src"])
        except SystemExit:
            if len(chunk) == 1:
                return []
            h = len(chunk) // 2
            return run_chunk(f"{ci}a", chunk[:h]) + run_chunk(f"{ci}b", chunk[h:])
        out = []
        for f in match.obj_functions(obj):
            m = re.search(rf"{fname}_mv(\d+)", f["name"])
            if m:
                out.append((rows(f), int(m.group(1))))
        return out

    indexed = list(enumerate(combos))
    ch = int(opts["--chunk"])
    chunks = [indexed[i:i + ch] for i in range(0, len(indexed), ch)]
    results = []
    with ThreadPoolExecutor(int(opts["--jobs"])) as ex:
        for res in ex.map(lambda x: run_chunk(*x), enumerate(chunks)):
            results += res
    results.sort()
    print(len(results), "of", len(combos), "variants scored")
    for r, j in results[:int(opts["--show"])]:
        print(r, combos[j])


if __name__ == "__main__":
    main()
