"""Where the objects in a stretch of ARM9 code can begin and end.

    python windows/unit_bounds.py <text lo> <text hi> [--window 0x4000]
    python windows/unit_bounds.py --ov 2 <text lo> <text hi>       in overlay 2 (its sections, bytes and symbols)

The linker places the objects' code and their data in the same order, so between two objects every data address
the first one's code uses lies below every address the second one's uses. Only "private" data counts: an address
(.rodata, .data, .bss) whose users (relocs.txt) all lie within --window bytes of code of each other; globals used all
over say nothing. A data word pointing at a function (a vtable slot) counts too, when most of the code pointers around it (its
vtable) point near the function (a derived class's vtable in another object points mostly at that object's code). A cut between two functions is possible only if the private data of the functions before it (in
this stretch) lies below that of the functions after it. Prints each function with its private data and marks the
possible cuts with ====; a real object boundary is always one of them (they are a necessary condition, not proof).
Strings shown are the data's first bytes when they look like text.
"""
import re
import sys
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT / "windows"))
import match  # noqa: E402
match.take_overlay_arg()
CFG = match.cfg_dir()   # dsd-config/arm9, or the overlay's folder with --ov


def module_sections():
    out = {}
    for ln in (CFG / "delinks.txt").read_text(encoding="latin-1").splitlines():
        if not ln.strip():
            break
        m = re.match(r"\s+(\.\w+)\s+start:0x([0-9a-f]+) end:0x([0-9a-f]+)", ln)
        if m:
            out[m.group(1)] = (int(m.group(2), 16), int(m.group(3), 16))
    return out


def main():
    args = [a for a in sys.argv[1:]]
    window = 0x4000
    if "--window" in args:
        i = args.index("--window")
        window = int(args[i + 1], 16)
        del args[i:i + 2]
    lo, hi = int(args[0], 16), int(args[1], 16)
    secs = module_sections()
    data_ranges = [secs[s] for s in (".rodata", ".data", ".bss") if s in secs]
    rom = match.rom()

    funcs = []
    for ln in (CFG / "symbols.txt").read_text(encoding="latin-1").splitlines():
        m = re.match(r"(\S+) kind:function\((\w+),size=0x([0-9a-f]+)\) addr:0x([0-9a-f]+)", ln)
        if m:
            funcs.append((int(m.group(4), 16), int(m.group(3), 16), m.group(1), m.group(2)))
    funcs.sort()
    starts = [f[0] for f in funcs]

    def owner(a):
        import bisect
        i = bisect.bisect_right(starts, a) - 1
        return funcs[i][0] if i >= 0 and a < funcs[i][0] + funcs[i][1] else None

    code_ranges = [secs[".text"]] if ".text" in secs else []
    pointers = {}                # data word -> code address it points at (whole module)
    users = defaultdict(set)     # data address -> code addresses using it (any module)
    refs = defaultdict(set)      # function in lo..hi -> data addresses
    slots = defaultdict(set)     # function in lo..hi -> data words pointing at it
    # with --ov: the main module's relocations into the overlay and the overlay's own (overlays share addresses)
    files = [ROOT / "dsd-config/arm9/relocs.txt"] + (sorted((CFG / "overlays").glob("*/relocs.txt"))
                                                      if match.OVERLAY is None else [CFG / "relocs.txt"])
    for f in files:
        for ln in f.read_text(encoding="latin-1").splitlines():
            m = re.match(r"from:0x([0-9a-f]+) kind:\w+ to:0x([0-9a-f]+)(?: add:0x([0-9a-f]+))?", ln)
            if not m:
                continue
            mo = re.search(r"module:(\w+)(?:\((\d+)\))?", ln)
            into_ov = bool(mo and mo.group(2) is not None and int(mo.group(2)) == match.OVERLAY)
            if match.OVERLAY is not None and f.parent != CFG and not into_ov:
                continue   # the main module's relocations count only where they point into this overlay
            fr, to = int(m.group(1), 16), int(m.group(2), 16) + int(m.group(3) or "0", 16)
            if any(a <= fr < b for a, b in data_ranges) and any(a <= (to & ~1) < b for a, b in code_ranges):
                pointers[fr] = to & ~1
            if lo <= (to & ~1) < hi and any(a <= fr < b for a, b in data_ranges):
                # a data word pointing at code here (a vtable slot, a table of functions): the word goes with it
                o = owner(to & ~1)
                if o is not None:
                    slots[o].add(fr)
                continue
            if any(a <= to < b for a, b in data_ranges):
                users[to].add(fr)
                if lo <= fr < hi:
                    o = owner(fr)
                    if o is not None:
                        refs[o].add(to)
    private = {d for d, us in users.items() if max(us) - min(us) <= window}

    rows = [f for f in funcs if lo <= f[0] < hi]
    # a function's own data: the private data its code uses, and the lowest data word pointing at it (later objects'
    # vtables point at the virtual functions they inherit; its own object's data comes first)
    def own_slot(f):
        """The data word pointing at f whose neighbouring code pointers (the rest of its vtable or table) mostly
        point near f; a derived class's vtable elsewhere points mostly at its own object's code."""
        best = None
        for s in sorted(slots[f]):
            run, w = [], s
            while w in pointers:
                run.append(pointers[w]); w -= 4
            w = s + 4
            while w in pointers:
                run.append(pointers[w]); w += 4
            near = sum(1 for c in run if abs(c - f) <= window)
            if near * 2 > len(run) and best is None:
                best = s
        return best

    pdata = []
    for f in rows:
        own = own_slot(f[0])
        pdata.append(sorted({d for d in refs[f[0]] if d in private} | ({own} if own is not None else set())))
    n = len(rows)
    pre = [None] * n
    cur = -1
    for i in range(n):
        if pdata[i]:
            cur = max(cur, pdata[i][-1])
        pre[i] = cur
    suf = [None] * n
    cur = 1 << 40
    for i in range(n - 1, -1, -1):
        if pdata[i]:
            cur = min(cur, pdata[i][0])
        suf[i] = cur

    def text_at(d):
        b = rom[d - 0x02000000: d - 0x02000000 + 24]
        s = b.split(b"\0")[0]
        return f' "{s.decode("latin-1")}"' if len(s) >= 3 and all(32 <= c < 127 for c in s) else ""

    for i, (a, size, name, mode) in enumerate(rows):
        if i > 0 and pre[i - 1] < suf[i]:
            print("=" * 100)
        shown = ", ".join(f"{d:#010x}{text_at(d)}" for d in pdata[i][:4]) + (" ..." if len(pdata[i]) > 4 else "")
        print(f"{a:08x} {mode[0]} {size:#6x} {name[:36]:36} {shown}")


if __name__ == "__main__":
    main()
