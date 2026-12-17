"""Which statement of a draft decides a register or a stack slot: compile cut-down or rewritten copies and print
what regular expressions capture from each copy's disassembly (and optionally its differing rows).

    python windows/probe.py [--ov N] <src.cpp> <spec.py>

spec.py defines:
    FUNC = "<symbol or part of it>"      the function in the object
    START = "<the draft's first line>"   (unique; the draft runs to the matching brace)
    PROBES = {name: regex}               the first group of each is printed, e.g. {"pl": r"add r2, (r\\d+), #148"}
    BASE = [(old, new), ...]             optional, applied to the unit first (e.g. #define NONMATCHING)
    ROWS = "<rom address>"               optional: also print the differing rows against the ROM
and either
    RANGES = [(lo, hi), ...]             line ranges of the draft (offsets from START's line) deleted one at a time;
                                         without RANGES and V every single line is deleted in turn
or
    V = {name: [(old, new), ...]}        replacement variants of the draft's text; ("@FN@", fn) applies fn(text)
The unchanged draft is always run first ("full"). The disassembly is objdump's (comments start with "@"), one
instruction per line, so a regex can span lines with "\\n". Build files go to build/match/probe/.
Found with it (docs/2026-11-30_mwcc_compiler_behaviour.md, 2026-12-16): that nothing outside two values' own
statements moved them (0x02115c74), and that one use of a car pointer decided its register (0x02117790).
"""
import re
import runpy
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import match  # noqa: E402


def main():
    match.take_overlay_arg()
    if len(sys.argv) != 3:
        sys.exit(__doc__)
    src, spec_path = sys.argv[1:3]
    spec = runpy.run_path(spec_path)
    text = Path(src).read_text()
    for old, new in spec.get("BASE", []):
        if old not in text:
            sys.exit(f"BASE: '{old[:50]}' not found")
        text = text.replace(old, new)
    lines = text.split("\n")
    start = next(i for i, l in enumerate(lines) if spec["START"] in l)
    end, depth = start, 0
    for j in range(start, len(lines)):
        depth += lines[j].count("{") - lines[j].count("}")
        if depth == 0 and j > start:
            end = j
            break
    ranges = spec.get("RANGES") or [(k, k + 1) for k in range(1, end - start)]

    def run(job):
        name, (lo, hi) = job
        if name in spec.get("V", {}):
            reps = spec["V"][name]
            reps = [reps] if isinstance(reps, tuple) else reps
            body = "\n".join(lines[start:end + 1])
            for old, new in reps:
                if old == "@FN@":
                    body = new(body)
                    continue
                if old not in body:
                    return name, "not applied", old[:40]
                body = body.replace(old, new, 1)
            t = lines[:start] + body.split("\n") + lines[end + 1:]
            lo, hi = 0, 0
        else:
            t = lines[:start + lo] + lines[start + hi:] if name != "full" else lines
        d = match.ROOT / "build/match/probe" / re.sub(r"\W", "_", name)
        d.mkdir(parents=True, exist_ok=True)
        s = d / Path(src).name
        s.write_text("\n".join(t))
        try:
            obj, _ = match.compile_(s, d, ["-i", str(Path(src).parent), "-i", "src"])
        except SystemExit:
            return name, "compile error", ""
        f = next((f for f in match.obj_functions(obj) if spec["FUNC"] in f["name"]), None)
        if f is None:
            return name, "function not found", ""
        asm = "\n".join(r[1] for _, r in sorted(match.disassemble(f["data"], f["mode"]).items()))
        caps = []
        for pn, rx in spec["PROBES"].items():
            m = re.search(rx, asm, re.M)
            caps.append(f"{pn}={m.group(1) if m else '?'}")
        note = " | ".join(x.strip() for x in lines[start + lo:start + hi])[:70] if hi > lo else ""
        if spec.get("ROWS"):
            note = f"rows={match.cmd_diff(obj, spec['FUNC'], spec['ROWS'], quiet=True)} " + note
        return name, " ".join(caps), note

    names = list(spec["V"]) if "V" in spec else [f"cut{lo}_{hi}" for lo, hi in ranges]
    jobs = [("full", (0, 0))] + ([(n, (0, 0)) for n in names] if "V" in spec else list(zip(names, ranges)))
    with ThreadPoolExecutor(8) as ex:
        for name, caps, note in ex.map(run, jobs):
            print(f"{name:14} {caps:40} {note}", flush=True)


if __name__ == "__main__":
    main()
