#!/usr/bin/env python3
"""Test the DATA of the recreated SDK 4.1 library sets on the ROMs sdk41_test.py read.

    python tools/fleet/sdk41_data.py <folder of a sdk41_test.py run> --out <folder> [--jobs 16] [--sets <folder>]

sdk41_test.py compares functions only. An object also holds data (tables, constants, start values), and an
object can fit a ROM in every function and still hold other data. This reads the same ROMs (results.pickle of
the run: the ROM, its set, and the objects its code shows) and looks for the data of those objects.

  - A DATA ITEM is one symbol of 16 bytes or more in a section that is loaded, holds bytes (not .bss) and is
    not code: the symbol's own size, or for a symbol without a size (the binary files the SDK links in)
    the bytes up to the next symbol or the end of the section. Every word a relocation patches is left
    out of the compare (an address the linker fills in). The number the compiler adds to the name of a
    static ("table$7805") changes from build to build and is replaced by the item's place among the
    statics of that name ("table$#0"), so the versions of one item pair up.
  - It can be LOOKED FOR when 16 or more bytes are left, they hold 6 or more different values (a table of
    zeros is found anywhere), the archive holds these bytes under one name only, and an 8-byte piece
    without a relocated byte lies at a multiple of 4 from its start.
  - It is FOUND in a ROM when the unpacked ARM9 program or an overlay holds the bytes at a multiple of 4.
  - Per ROM, object the code shows, and item name, over the versions of the item (the set's object and the
    object of each SDK folder sdk41.py reads):
        set     the set's bytes are found
        other   they are not, and the bytes of some SDK folder's object are: the set holds the wrong data
        MISSING no version's bytes are found, and the ROM must hold the item: a function of the set's
                object that is found in the ROM (evidence.pickle of the run) refers to it by a relocation.
                The ROM holds this data in bytes we do not have
        none    no version's bytes are found and no function found refers to the item. The linker drops
                data nothing refers to, so this says nothing
    An item whose name the compiler made up ("@123") has no name to pair versions by; it is only asked
    whether the set's bytes are found.

Tables in --out: data_roms.tsv (per ROM), data_objects.tsv (per set and object), data_other.tsv (every
"other": ROM, object, item, the folders whose bytes are found), data_items.tsv (per set, object and item:
how many ROMs have which bytes, and whether its versions differ).

One word is left out by hand: the sixth of _start_ModuleParams in crt0.o, which the tool that packs the ARM9
program fills in after linking.

Limits: data the linker placed at an address that is not a multiple of 4 is not found; an item under 16
bytes, or all of relocated words, is not tested; .bss has nothing to test.
"""
import argparse
import collections
import concurrent.futures
import csv
import hashlib
import os
import pickle
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import rom_cw as R  # noqa: E402
import sdk41 as K  # noqa: E402
import sdk41_test as T  # noqa: E402
from filetypes import elf  # noqa: E402

COLL = fleet.ROOT.parent
SETS = Path(os.environ.get("SDK41_SETS") or COLL / K.OUT_NAME)
CACHE = COLL / "fleet41/_cache"
MIN, VALUES, ANCHOR = 16, 6, 8
N = len(K.COLUMNS)
SHF_ALLOC, SHF_EXEC, SHT_NOBITS = 2, 4, 8
_state = {}


def items_of(path):
    """{member: {name: (bytes, relocated offsets, can be looked for, names of the functions that refer to it)}}
    of an archive (or crt0.o)."""
    cp = CACHE / (hashlib.sha1(path.read_bytes()).hexdigest() + ".s41data5.pickle")
    if cp.exists():
        return pickle.loads(cp.read_bytes())
    out, names = {}, collections.defaultdict(set)
    for obj in elf.read_objects(path):
        mem = obj.member.replace("\\", "/").rsplit("/", 1)[-1] or path.name
        d, nth, spans, refs = {}, collections.Counter(), [], collections.defaultdict(set)
        syms = sorted((y.shndx, y.value, y.index, y) for y in obj.symbols if y.type != elf.STT_SECTION and y.name and 0 < y.shndx < len(obj.sections))
        for i, (shndx, value, _, y) in enumerate(syms):
            s = obj.sections[shndx]
            if not s.flags & SHF_ALLOC or s.flags & SHF_EXEC or s.type == SHT_NOBITS:
                continue
            nxt = next((v for sh, v, _, _ in syms[i + 1:] if sh == shndx and v > value), len(s.data))
            size = y.size or nxt - value
            if size < MIN or value + size > len(s.data):
                continue
            name = y.name
            if "$" in name and name.rsplit("$", 1)[1].isdigit():
                base = name.rsplit("$", 1)[0]
                name = f"{base}$#{nth[base]}"
                nth[base] += 1
            body = s.data[value:value + size]
            masked = sorted({o for r in obj.relocs.get(s.index, ()) for o in range(r.offset - value, r.offset - value + 4) if 0 <= o < size}
                            | (set(range(20, 24)) if name == "_start_ModuleParams" else set()))  # the end of the packed program: written by the tool that packs the ROM
            d[name] = (body, tuple(masked))
            spans.append((shndx, value, value + size, name))
            names[key_of(body, masked)].add((mem, name))
        funcs = [(y.shndx, y.value, y.value + y.size, y.name) for y in obj.symbols if y.type == elf.STT_FUNC and y.size and 0 < y.shndx < len(obj.sections)]
        for sec, rels in obj.relocs.items():
            for r in rels:
                t = r.symbol
                if not 0 < t.shndx < len(obj.sections):
                    continue
                at = t.value + (r.addend if t.type == elf.STT_SECTION else 0)
                for sh, lo, hi, name in spans:
                    if sh == t.shndx and lo <= at < hi:
                        refs[name].update(fn for fs, flo, fhi, fn in funcs if fs == sec and flo <= r.offset < fhi)
        d = {name: (*v, frozenset(refs[name])) for name, v in d.items()}
        if d:
            out[mem] = d
    for mem, d in out.items():
        for name, (body, masked, rf) in d.items():
            d[name] = (body, masked, len(names[key_of(body, masked)]) == 1 and anchor_of(body, masked) is not None, rf)
    cp.write_bytes(pickle.dumps(out))
    return out


def key_of(body, masked):
    b = bytearray(body)
    for o in masked:
        b[o] = 0
    return bytes(b), tuple(masked)


def anchor_of(body, masked):
    """(offset, 8 bytes) of the piece to look for, or None when the item cannot be looked for."""
    m = set(masked)
    known = [b for i, b in enumerate(body) if i not in m]
    if len(known) < MIN or len(set(known)) < VALUES:
        return None
    best = None
    for o in range(0, len(body) - ANCHOR + 1, 4):
        if not m.intersection(range(o, o + ANCHOR)):
            piece = body[o:o + ANCHOR]
            if len(set(piece)) >= 3 and (best is None or len(set(piece)) > len(set(best[1]))):
                best = (o, piece)
    return best


def files_of(d):
    return sorted([*d.glob("*.a"), *d.glob("crt0.o")])


def state():
    if not _state:
        cols = [{p.name: items_of(p) for p in files_of(K.rom_dir(COLL, ci))} for ci in range(N)]
        sets = {d.name: {p.name: items_of(p) for p in files_of(d / "lib/ARM9-TS/Rom")} for d in sorted(SETS.iterdir()) if (d / "lib/ARM9-TS/Rom").is_dir()}
        anchors = collections.defaultdict(list)
        seen = set()
        for table in [*cols, *sets.values()]:
            for mems in table.values():
                for d in mems.values():
                    for body, masked, ok, _rf in d.values():
                        k = key_of(body, masked)
                        if ok and k not in seen:
                            seen.add(k)
                            o, piece = anchor_of(body, masked)
                            anchors[piece].append((o, k))
        code = {name: T.load_set(name) for name in sets}
        _state.update(cols=cols, sets=sets, anchors=anchors, n=len(seen), code=code)
    return _state


def find(mods, anchors):
    """{key of an item} found in the modules."""
    found = set()
    for m in mods:
        code = m.code
        for off in range(0, len(code) - ANCHOR + 1, 4):
            cands = anchors.get(code[off:off + ANCHOR])
            if not cands:
                continue
            for o, k in cands:
                if k in found or off < o:
                    continue
                body, masked = k
                piece = bytearray(code[off - o:off - o + len(body)])
                if len(piece) != len(body):
                    continue
                for x in masked:
                    piece[x] = 0
                if bytes(piece) == body:
                    found.add(k)
    return found


def one(job):
    path, name, objects, hidx = job
    st = state()
    try:
        _code, _title, mods = R.modules(Path(path))
    except (ValueError, OSError) as e:
        return dict(path=path, error=str(e))
    found = find(mods, st["anchors"])
    rows = []
    for file, mem in objects:
        mine = st["sets"][name].get(file, {}).get(mem, {})
        here = {n for n, m, b, _ok in st["code"][name].get(file, {}).get(mem, ("", ()))[1] if K.digest(m, b) in hidx}  # the set's functions found in the ROM
        vers = [c.get(file, {}).get(mem, {}) for c in st["cols"]]
        for item in sorted(set(mine).union(*vers)):
            anon = item.startswith("@")
            if anon and item not in mine:
                continue
            hit = lambda d: item in d and d[item][2] and key_of(*d[item][:2]) in found
            can = lambda d: item in d and d[item][2]
            in_set = hit(mine)
            keys = {key_of(*v[:2]) for v in mine.values()}
            others = [] if anon else [ci for ci, d in enumerate(vers) if hit(d) and key_of(*d[item][:2]) not in keys]
            if not can(mine) and not others:
                continue  # nothing of it can be looked for
            status = "set" if in_set else ("other" if others else ("MISSING" if item in mine and mine[item][3] & here else "none"))
            differs = not anon and len({key_of(*d[item][:2]) for d in [mine, *vers] if item in d}) > 1
            rows.append((file, mem, item, status, others, differs, len(mine[item][0]) if item in mine else 0))
    return dict(path=path, set=name, rows=rows)


def main():
    global SETS
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("run", type=Path, help="folder of a sdk41_test.py run (results.pickle)")
    ap.add_argument("--out", type=Path, required=True)
    ap.add_argument("--jobs", type=int, default=8)
    ap.add_argument("--sets", type=Path)
    a = ap.parse_args()
    if a.sets:
        SETS = a.sets.resolve()
        os.environ["SDK41_SETS"] = str(SETS)
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    t0 = time.time()
    res = [r for r in pickle.loads((a.run / "results.pickle").read_bytes()) if "rows" in r]
    info = {r["path"]: r for r in res}
    st = state()
    print(f"{len(res)} ROMs; {st['n']} different data items looked for; sets: {', '.join(st['sets'])}", flush=True)
    hidx = {r["path"]: r["hidx"] for r in pickle.loads((a.run / "evidence.pickle").read_bytes())}
    jobs = [(r["path"], r["set"], sorted({(x[0], x[1]) for x in r["rows"]}), hidx[r["path"]]) for r in res]
    with concurrent.futures.ProcessPoolExecutor(a.jobs) as ex:
        out = list(ex.map(one, jobs, chunksize=4))
    a.out.mkdir(parents=True, exist_ok=True)
    cols = [K.SHORT[c] for c in K.COLUMNS]
    prov = {}
    for name in st["sets"]:
        with open(SETS / name / "PROVENANCE.tsv", encoding="utf-8") as f:
            prov[name] = {(r[0], r[1]): (r[2], r[3]) for r in csv.reader((x for x in f if not x.startswith("#")), delimiter="\t") if r and r[0] != "archive"}
    obj = collections.defaultdict(lambda: dict(roms=set(), c=collections.Counter(), other=collections.Counter(), missing=collections.Counter()))
    item = collections.defaultdict(lambda: dict(c=collections.Counter(), alt=collections.Counter(), size=0))
    tot = collections.Counter()
    with open(a.out / "data_roms.tsv", "w", encoding="utf-8", newline="") as fr, open(a.out / "data_other.tsv", "w", encoding="utf-8", newline="") as fo:
        wr, wo = csv.writer(fr, delimiter="\t", lineterminator="\n"), csv.writer(fo, delimiter="\t", lineterminator="\n")
        wr.writerow(["game_code", "title", "sdk", "set", "objects_shown_by_code", "objects_with_data_items", "items_set_bytes_found", "items_other_bytes_found",
                     "items_missing", "items_not_found_not_needed", "items_whose_versions_differ_found_as_set", "path"])
        wo.writerow(["game_code", "title", "sdk", "set", "archive", "object", "set_status", "set_taken_from", "item", "bytes", "folders_whose_bytes_are_found", "path"])
        for o in out:
            r = info[o["path"]]
            if "rows" not in o:
                continue
            c = collections.Counter(x[3] for x in o["rows"])
            wr.writerow([r["code"], r["title"], r["sdk"], o["set"], len(r["rows"]), len({x[:2] for x in o["rows"]}), c["set"], c["other"], c["MISSING"], c["none"],
                         sum(x[3] == "set" and x[5] for x in o["rows"]), o["path"]])
            tot.update(c)
            tot["roms"] += 1
            tot["roms_other"] += bool(c["other"])
            tot["roms_missing"] += bool(c["MISSING"])
            for file, mem, it, status, others, differs, size in o["rows"]:
                g = obj[(o["set"], file, mem)]
                g["roms"].add(o["path"])
                g["c"][status] += 1
                if status == "MISSING":
                    g["missing"][it] += 1
                if status == "other":
                    alt = " ".join(cols[ci] for ci in others)
                    g["other"][it] += 1
                    wo.writerow([r["code"], r["title"], r["sdk"], o["set"], file, mem, *prov[o["set"]].get((file, mem), ("", "")), it, size, alt, o["path"]])
                h = item[(o["set"], file, mem, it)]
                h["c"][status] += 1
                h["size"], h["differs"] = size, differs
                if others:
                    h["alt"][" ".join(cols[ci] for ci in others)] += 1
    with open(a.out / "data_objects.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["set", "archive", "object", "set_status", "set_taken_from", "roms_showing_the_object", "item_finds_set_bytes", "item_finds_other_bytes", "item_finds_missing", "items_not_found_not_needed",
                    "items_in_other_bytes (ROMs)", "items_missing (ROMs)"])
        for (name, file, mem), g in sorted(obj.items()):
            w.writerow([name, file, mem, *prov[name].get((file, mem), ("", "")), len(g["roms"]), g["c"]["set"], g["c"]["other"], g["c"]["MISSING"], g["c"]["none"],
                        " ".join(f"{k}({v})" for k, v in g["other"].most_common()), " ".join(f"{k}({v})" for k, v in g["missing"].most_common())])
    with open(a.out / "data_items.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["set", "archive", "object", "set_status", "set_taken_from", "item", "bytes", "versions_differ", "roms_with_set_bytes", "roms_with_other_bytes", "roms_missing", "roms_not_found_not_needed", "other_bytes_of (ROMs)"])
        for (name, file, mem, it), h in sorted(item.items()):
            w.writerow([name, file, mem, *prov[name].get((file, mem), ("", "")), it, h["size"], "yes" if h["differs"] else "", h["c"]["set"], h["c"]["other"], h["c"]["MISSING"], h["c"]["none"],
                        "; ".join(f"{k} ({v})" for k, v in h["alt"].most_common())])
    print(f"{tot['roms']} ROMs; item finds: the set's bytes {tot['set']}, another folder's {tot['other']} (in {tot['roms_other']} ROMs), "
          f"MISSING {tot['MISSING']} (in {tot['roms_missing']} ROMs), not found and not needed {tot['none']}; "
          f"{time.time() - t0:.0f} s; tables in {a.out}")


if __name__ == "__main__":
    main()
