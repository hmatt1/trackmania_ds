#!/usr/bin/env python3
"""Test the recreated SDK 4.1 library sets (fsend/NitroSDK_41_recreated) on every ROM with an SDK 4.1 word.

    python tools/fleet/sdk41_test.py <folder or ROM> [<folder> ...] --out <folder> [--jobs 16] [--sets <folder>]

Every ROM under the folders whose SDK word is 4.1.x is read. No game folder and no dsd: the SDK's functions
are found in the unpacked ROM as rom_cw.py finds CodeWarrior's (an 8-byte anchor, then the whole function
compared after masking; MATCHING.md, sections 2, 5 and 6). The rest is sdk41.py's own measure (gap):

  - the unit is the object (one member of one archive of lib/ARM9-TS/Rom);
  - a ROM is read against one build of each library, the one with the most functions found;
  - a ROM SHOWS a function of an object when the bytes some version of the object has for it are found
    (functions of 32 bytes or more whose body the archive holds under one name);
  - a version FITS the ROM when every function the ROM shows is found with that version's bytes.

The versions compared are those of the five SDK folders sdk41.py reads (4.0, 4.2 and three 4.2 patches) and
the object of the recreated set for the ROM: the set of its SDK word, in the assembly form the ROM has
(sdk41.asm_form) and, in the short form, of the compiler class the ROM's SDK was built with (sdk41.cc_class).
Where the form cannot be read, or the word has no such set, the set of the word with the fewest functions in
other bytes is taken and the row says so.

Per ROM and object shown, the set's object is
    fits         every function shown has the set's bytes
    other fits   it does not, and the version of some SDK folder does (the set took the wrong version)
    none fits    no version has all the functions shown (a form we do not hold, or a mix)

Two things are added to that measure:

  - A function the set's object holds under two names, or under 32 bytes, cannot be looked for. Where a ROM
    shows such a function in another version's bytes, that is not counted against the set (os_printf.o:
    4.0's OS_VSNPrintf has the bytes of another function, which every ROM holds).
  - IN PLACE, OTHER BYTES. The measure above only sees a function in bytes some folder holds. A function 4.1
    had in a form of its own is found by where it must be: the linker keeps the functions of one object in
    the object's order. Take two functions A and C of the set's object, each found at one address in one
    module. If C is exactly as far behind A in the ROM as in the object, everything between them is there
    at its size, so a function between them that could be looked for and was not found is in the ROM with
    other bytes. If the distance is one that no choice of left-out functions between them gives, the ROM
    has something of another size there ("layout differs"): a revision of another size, or a function the
    set's object lacks. Not compared: a pair closer than A's size or more than 64 bytes further apart than
    in the object (one of the two is elsewhere), and a place inside another function of the object.

What differs from the runs of sdk41.py: function starts and sizes are not known here, so a function can be
"found" inside a longer one. The 15 ROMs of roms_41 are among those read; their rows show how the two ways
compare (see the report).

Tables in --out: roms.tsv (one row per ROM), objects.tsv (per set and object, over the ROMs), misses.tsv
(per ROM, object and function in other bytes), inplace.tsv (per ROM and object: functions in place with other
bytes, and stretches whose layout differs), evidence.pickle (per ROM the functions found, as digests: what
sdk41.py build --bare reads. A set built with it is no longer tested by these ROMs on the objects they decided).
"""
import argparse
import collections
import concurrent.futures
import csv
import hashlib
import os
import pickle
import struct
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import rom_cw as R  # noqa: E402
import rom_sdk  # noqa: E402
import sdk41 as K  # noqa: E402
import select_mw as S  # noqa: E402

FAR = 64  # in_place: two functions further apart than in the object by more than this are not compared
COLL = fleet.ROOT.parent
SETS = Path(os.environ.get("SDK41_SETS") or COLL / K.OUT_NAME)  # --sets (handed to the worker processes by the environment)
CACHE = COLL / "fleet41/_cache"
N = len(K.COLUMNS)  # the set is column N
_state = {}


def set_names():
    return sorted(d.name for d in SETS.iterdir() if (d / "lib/ARM9-TS/Rom").is_dir())


def load_set(name):
    """{file: {member: (signature, funcs)}} of one recreated set, read as sdk41.load_columns reads a column."""
    out = {}
    d = SETS / name / "lib/ARM9-TS/Rom"
    for p in sorted([*d.glob("*.a"), *d.glob("crt0.o")]):
        cp = CACHE / (hashlib.sha1(p.read_bytes()).hexdigest() + ".s41b.pickle")
        if cp.exists():
            rows = pickle.loads(cp.read_bytes())
        else:
            rows = K.read_file(p)
            cp.write_bytes(pickle.dumps(rows))
        out[p.name] = {mem: (sig, fs) for mem, sig, fs in rows}
    return out


def layout_file(path):
    """{member: [(group, offset in the object, size, name, mode, masked body, can be looked for)]} of an archive,
    in the order of the object. Can be looked for: 32 bytes or more, one name in the file, has an anchor."""
    cp = CACHE / (hashlib.sha1(path.read_bytes()).hexdigest() + ".s41lay.pickle")
    if cp.exists():
        return pickle.loads(cp.read_bytes())
    names, objs = collections.defaultdict(set), {}
    for obj in K.elf.read_objects(path):
        lib = K.am.Library([])
        lib.add(obj)
        fs = [(f.group, f.obj_off, len(f.code), f.name, f.mode, S.selfmask(f.mode, f.body)) for f in lib.funcs]
        for _, _, _, n, m, b in fs:
            names[(m, b)].add(n)
        objs[obj.member] = sorted(fs)
    out = {mem: [(g, o, z, n, m, b, z >= S.STRONG_SIZE and len(names[(m, b)]) == 1 and R.anchor_of(m, b) is not None) for g, o, z, n, m, b in fs]
           for mem, fs in objs.items()}
    cp.write_bytes(pickle.dumps(out))
    return out


def in_place(found, mods, lay):
    """(functions in place with other bytes, stretches whose layout differs) for one object of the set.
    found: rom_cw.find's {(mode, body): [address]}; lay: the object's functions (layout_file)."""
    def module(a):
        return next((i for i, m in enumerate(mods) if m.base <= a < m.base + len(m.code)), -1)
    other, differs = [], []
    by_group = collections.defaultdict(list)
    for f in lay:
        by_group[f[0]].append(f)
    for fs in by_group.values():
        # a place inside another function of the object that was found is not a function (an assembly routine
        # often ends in the bytes of a shorter one: MTX_Copy44To33_ in MTX_Copy44To43_)
        spans = [(a, a + z, i) for i, (_, _, z, _, m, b, _) in enumerate(fs) for a in found.get((m, b), ())]
        at = {}  # index -> address, for functions found once
        for i, (_, _, z, _, m, b, ok) in enumerate(fs):
            addrs = [a for a in found.get((m, b), ()) if not any(k != i and lo <= a and a + z <= hi for lo, hi, k in spans)] if ok else ()
            if len(addrs) == 1:
                at[i] = addrs[0]
        ks = sorted(at)
        for i, j in zip(ks, ks[1:]):
            if module(at[i]) != module(at[j]):
                continue
            d, e = at[j] - at[i], fs[j][1] - fs[i][1]
            mid = range(i + 1, j)
            if d < fs[i][2] or d > e + FAR:  # not one stretch of the object: one of the two is elsewhere
                continue
            if d == e:
                other += [fs[k][3] for k in mid if fs[k][6] and not found.get((fs[k][4], fs[k][5]))]
                continue
            sizes = [fs[k + 1][1] - fs[k][1] for k in mid]
            can = {e}
            for z in sizes:
                can |= {c - z for c in can}
            if not any(abs(d - c) <= 4 for c in can):  # 4: padding the linker may add or drop
                differs.append(f"{fs[i][3]}..{fs[j][3]} ({d - e:+d} bytes)")
    return other, differs


def provenance(name):
    """{(archive, object): (status, taken from)} of a set."""
    out = {}
    with open(SETS / name / "PROVENANCE.tsv", encoding="utf-8") as f:
        for row in csv.reader((x for x in f if not x.startswith("#")), delimiter="\t"):
            if row and row[0] != "archive":
                out[(row[0], row[1])] = (row[2], row[3])
    return out


def state():
    """Columns, sets and anchors, once per process."""
    if not _state:
        table, order = K.load_columns(COLL, CACHE)
        sets = {n: load_set(n) for n in set_names()}
        ext = {}
        for n, files in sets.items():
            ext[n] = {file: list(cols) + [files.get(file)] for file, cols in table.items()}
            for file, mems in files.items():
                if file not in ext[n]:
                    ext[n][file] = [None] * N + [mems]
                for mem in mems:
                    if mem not in order[file]:
                        order[file].append(mem)
        bodies = {(m, b) for t in ext.values() for cols in t.values() for c in cols if c for _, fs in c.values() for _, m, b, ok in fs if ok}
        bodies |= set(K.cc_markers())  # the functions that tell the compiler's class (sdk41.cc_class)
        anchors, n_bodies, n_without = R.load_anchors(None, None, bodies=bodies)
        lay = {n: {p.name: layout_file(p) for p in sorted([*(SETS / n / "lib/ARM9-TS/Rom").glob("*.a"), *(SETS / n / "lib/ARM9-TS/Rom").glob("crt0.o")])}
               for n in sets}
        _state.update(table=table, order=order, ext=ext, anchors=anchors, n_bodies=n_bodies, n_without=n_without, lay=lay)
    return _state


def judge(found, mods, st, name):
    """What one set says of a ROM's index: (rows per object shown, functions shown, functions in other bytes,
    {column: functions in other bytes if that SDK folder were the set}, {file: functions found})."""
    idx = set(found)
    ev, n_found = K.evidence(idx, st["ext"][name], st["order"])
    rows, shown_n, miss_n = [], 0, 0
    col_miss = collections.Counter()
    for (file, mem), (shown, sc) in sorted(ev.items()):
        vs = K.versions(st["ext"][name][file], mem)
        mine = next(((sig, cs) for sig, cs, _ in vs if N in cs), None)
        for sig, cs, _ in vs:
            for c in cs:
                if c < N:
                    col_miss[c] += len(sc[sig][1])
        for c in range(N):  # a folder without the object: every function shown is missing
            if not any(c in cs for _, cs, _ in vs):
                col_miss[c] += len(shown)
        fits = sorted(c for sig, cs, _ in vs if not sc[sig][1] for c in cs if c < N)
        unchecked, other, differs = [], [], []
        if mine is None:
            status, misses = "not in the set", sorted(shown)
        else:
            fs = next(fs for sig, _, fs in vs if sig == mine[0])
            blind = {n for n, m, b, ok in fs if not ok or len(b) < S.STRONG_SIZE}  # the set's object cannot show these
            unchecked = [n for n in sc[mine[0]][1] if n in blind]
            misses = [n for n in sc[mine[0]][1] if n not in blind]
            status = "fits" if not misses else ("other fits" if fits else "none fits")
            other, differs = in_place(found, mods, st["lay"][name].get(file, {}).get(mem, ()))
            other = [n for n in other if n not in misses]
        shown_n += len(shown)
        miss_n += len(misses)
        rows.append((file, mem, status, len(shown), misses, " ".join(K.SHORT[K.COLUMNS[c]] for c in fits), len(vs), unchecked, other, differs))
    return rows, shown_n, miss_n, dict(col_miss), n_found


def one(path):
    st = state()
    path = Path(path)
    try:
        sdk = rom_sdk.read(path)[0]
        code, title, mods = R.modules(path)
    except (ValueError, OSError, struct.error) as e:
        return dict(path=str(path), error=str(e))
    found = R.find(mods, st["anchors"])
    idx = set(found)
    asm = K.asm_form(idx, st["table"])
    patch = sdk.split(".")[2]
    cc = K.cc_class(idx=idx)
    have = [n for n in st["ext"] if n.startswith("NitroSDK_4_1_" + patch)]
    want = K.group_of(dict(sdk=sdk, asm=asm, cc=cc))
    note = ""
    if not have:
        return dict(path=str(path), code=code, title=title, sdk=sdk, asm=asm, cc=cc, error="no set for this SDK word")
    if want in have:
        name, res = want, judge(found, mods, st, want)
    else:
        name, res = min(((n, judge(found, mods, st, n)) for n in have), key=lambda x: (x[1][2], x[0]))
        note = (f"assembly form '{asm}' not read as one form" if asm in ("?", "sl") else f"no set {want}") + "; the set of the word with the fewest misses"
    rows, shown, miss, col_miss, found = res
    return dict(path=str(path), code=code, title=title, sdk=sdk, asm=asm, cc=cc, set=name, note=note, rows=rows, shown=shown, miss=miss,
                col_miss=col_miss, found=found, hidx=frozenset(K.digest(m, b) for m, b in idx))


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("folders", nargs="+", type=Path)
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--sets", type=Path, help="folder of library sets to test in place of fsend/NitroSDK_41_recreated")
    a = ap.parse_args()
    if a.sets:
        global SETS
        SETS = a.sets.resolve()
        os.environ["SDK41_SETS"] = str(SETS)
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    t0 = time.time()
    files = []
    for d in a.folders:
        for p in ([d] if d.is_file() else sorted(q for q in d.rglob("*") if q.suffix.lower() in R.EXTS and q.is_file())):
            try:
                v = rom_sdk.read(p)[0]
            except OSError:
                v = None
            if v and v.startswith("4.1."):
                files.append(p)
    st = state()
    print(f"{len(files)} ROMs with an SDK 4.1 word; {st['n_bodies']} different SDK functions looked for, {st['n_without']} without an anchor; "
          f"sets: {', '.join(st['ext'])}", flush=True)
    with concurrent.futures.ProcessPoolExecutor(a.jobs) as ex:
        res = list(ex.map(one, map(str, files), chunksize=4))
    a.out.mkdir(parents=True, exist_ok=True)
    (a.out / "evidence.pickle").write_bytes(pickle.dumps([dict(path=r["path"], code=r["code"], title=r["title"], sdk=r["sdk"], asm=r["asm"], hidx=r.pop("hidx"))
                                                          for r in res if "hidx" in r]))
    (a.out / "results.pickle").write_bytes(pickle.dumps(res))
    prov = {n: provenance(n) for n in st["ext"]}
    cols = [K.SHORT[c] for c in K.COLUMNS]
    with open(a.out / "roms.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["game_code", "title", "sdk", "asm_form", "set", "libraries", "functions_found", "functions_shown", "in_other_bytes",
                    "objects_shown", "objects_fit", "objects_other_fits", "objects_none_fits", "in_place_other_bytes", "objects_layout_differs", "not_checkable", *("other_bytes_if_" + c for c in cols), "path", "note", "compiler_class"])
        for r in res:
            if "rows" not in r:
                w.writerow([r.get("code", ""), r.get("title", ""), r.get("sdk", ""), r.get("asm", ""), "", "", "", "", "", "", "", "", "", "", "", "", *[""] * N, r["path"], r["error"], r.get("cc", "")])
                continue
            c = collections.Counter(x[2] for x in r["rows"])
            w.writerow([r["code"], r["title"], r["sdk"], r["asm"], r["set"], len(r["found"]), sum(r["found"].values()), r["shown"], r["miss"],
                        len(r["rows"]), c["fits"], c["other fits"], c["none fits"] + c["not in the set"], sum(len(x[8]) for x in r["rows"]), sum(bool(x[9]) for x in r["rows"]),
                        sum(len(x[7]) for x in r["rows"]), *(r["col_miss"].get(i, 0) for i in range(N)), r["path"], r["note"], r["cc"]])
    agg = collections.defaultdict(lambda: dict(n=0, fits=0, other=0, none=0, names=collections.Counter(), alt=collections.Counter(), roms=[],
                                               inplace=collections.Counter(), n_inplace=0, differs=collections.Counter(), n_differs=0))
    with open(a.out / "inplace.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["game_code", "title", "sdk", "set", "archive", "object", "set_status", "set_taken_from", "in_place_other_bytes", "layout_differs", "path"])
        for r in res:
            for file, mem, status, shown, misses, fits, nvs, unchecked, other, differs in r.get("rows", ()):
                if other or differs:
                    w.writerow([r["code"], r["title"], r["sdk"], r["set"], file, mem, *prov[r["set"]].get((file, mem), ("", "")), " ".join(other), "; ".join(differs), r["path"]])
    with open(a.out / "misses.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["game_code", "title", "sdk", "set", "archive", "object", "status", "set_status", "set_taken_from", "functions_shown", "functions_in_other_bytes",
                    "versions_that_fit", "path"])
        for r in res:
            for file, mem, status, shown, misses, fits, nvs, unchecked, other, differs in r.get("rows", ()):
                g = agg[(r["set"], file, mem)]
                g["n"] += 1
                g["nvs"] = nvs
                g["inplace"].update(other)
                g["n_inplace"] += bool(other)
                g["differs"].update(differs)
                g["n_differs"] += bool(differs)
                g["fits" if status == "fits" else "other" if status == "other fits" else "none"] += 1
                if status != "fits":
                    g["names"].update(misses)
                    g["alt"][fits or "none"] += 1
                    g["roms"].append(r["title"])
                    ps = prov[r["set"]].get((file, mem), ("", ""))
                    w.writerow([r["code"], r["title"], r["sdk"], r["set"], file, mem, status, *ps, shown, " ".join(misses), fits or "none", r["path"]])
    with open(a.out / "objects.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["set", "archive", "object", "set_status", "set_taken_from", "versions", "roms_showing", "fits", "other_fits", "none_fits",
                    "functions_in_other_bytes (ROMs)", "versions_that_fit_instead (ROMs)", "example_roms",
                    "roms_in_place_other_bytes", "in_place_other_bytes (ROMs)", "roms_layout_differs", "layout_differs (ROMs)"])
        for (name, file, mem), g in sorted(agg.items()):
            ps = prov[name].get((file, mem), ("", ""))
            w.writerow([name, file, mem, *ps, g["nvs"], g["n"], g["fits"], g["other"], g["none"],
                        " ".join(f"{k}({v})" for k, v in g["names"].most_common()), "; ".join(f"{k} ({v})" for k, v in g["alt"].most_common()),
                        "; ".join(sorted(set(g["roms"]))[:6]), g["n_inplace"], " ".join(f"{k}({v})" for k, v in g["inplace"].most_common()),
                        g["n_differs"], "; ".join(f"{k} ({v})" for k, v in g["differs"].most_common(8))])
    ok = [r for r in res if "rows" in r]
    print(f"{len(ok)} ROMs tested, {len(res) - len(ok)} not; {sum(not r['miss'] for r in ok)} with nothing in other bytes; {time.time() - t0:.0f} s; tables in {a.out}")


if __name__ == "__main__":
    main()
