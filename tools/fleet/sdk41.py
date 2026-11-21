#!/usr/bin/env python3
"""SDK 4.1: recreate its libraries from the SDK folders we hold, and test them on the 15 ROMs of roms_41.

    python tools/fleet/sdk41.py prep  [--only slug,slug] [--jobs 3]
    python tools/fleet/sdk41.py gap   <out folder>
    python tools/fleet/sdk41.py build <out folder> [--bare <evidence.pickle of sdk41_test.py>]
    python tools/fleet/sdk41.py run   --run-id ID [--only slug,slug] [--jobs 3] [--variants E] [--reps 1]
    python tools/fleet/sdk41.py groups <out folder>

Every command reads the ROMs of the folders named by --roms (default roms_41; "roms_41,roms_41b" adds the
ROMs picked on 2026-11-20 for a wider matcher run). build decides the sets from the ROMs of --roms, so give
it roms_41 alone to keep the sets as they are and test the other ROMs against them:
groups  writes groups.tsv (the set each ROM of --roms belongs to) without building anything; run reads it.

prep   Per ROM of roms_41 (whatever fleet.toml says of it): a game folder under <collections>/fleet41/<slug>
       (tools/ and manifest/ are junctions to this project), then dsd rom extract and dsd init.
       manifest.A.toml is the stock manifest with [rom] replaced and no [lib.*] table. The main fleet
       (<collections>/fleet) and fleet.toml are not touched.

gap    Measures. The SDK folders named in COLUMNS are the candidates ("columns"). The unit is the object:
       one member of one archive of lib/ARM9-TS/Rom (crt0.o is taken as an archive of one member).
         - Two columns hold the SAME VERSION of an object when everything the linker reads is equal: the
           bytes, sizes and flags of every allocated section, every relocation (place, type, symbol name,
           addend), and every symbol that is not local and is defined in an allocated section (or is common or
           absolute). Debug information, and the symbols the compiler puts into it, are not compared.
         - A function is FOUND in a ROM with select_mw.py's hit test: a ROM function of the same mode and
           size has the same bytes after the auto matcher's masking. Only functions of STRONG_SIZE bytes
           or more whose body the archive holds under one name count.
         - A ROM SHOWS a function of an object when some column's version of it is found. A version FITS
           the ROM when every function the ROM shows is found with that version's bytes.
         - A ROM is read against one build of each library (libos.a or libos.thumb.a, ...): the one with
           the most functions found.
       Tables: gap_functions.tsv (per ROM and function, one character per column: X found, o the column
       has other bytes, . the column lacks it; rows where the columns differ), gap_objects.tsv (per ROM
       and object shown: which versions fit), gap_libraries.tsv (per ROM and archive: totals).

build  Decides, per GROUP of ROMs, where each object of a 4.1 library set comes from, and writes the set to
       <collections>/NitroSDK_41_recreated/<group>/lib/ARM9-TS/Rom with PROVENANCE.tsv beside it. A group
       is one SDK version word, split by the form of the SDK's assembly routines the ROM has (see
       asm_form) and, in the short form, by the class of the compiler that built the ROM's SDK (cc_class;
       "_cw-<first build of the class>", nothing for the class of 2.0/sp1). Every object is a whole object
       copied from one column: nothing is edited but the version word in crt0.o. Per object the status is
           one version     all columns that have the object hold the same version: nothing to decide
           confirmed       the versions differ, and exactly the chosen one fits every ROM of the group
                           that shows the object
           confirmed (tie) as confirmed, but several versions fit: they differ in something no ROM of
                           the group shows. The first column in PREFER order is taken
           no version fits some ROM of the group shows functions in a form no single version has (4.1
                           held this object in a form between the columns), or the ROMs of the group
                           disagree. The version with the fewest misses is taken; the misses are listed
           not seen        the versions differ and no ROM of the group shows a function of the object:
                           NOT CONFIRMED. The version is taken from the same object of the library's
                           other build (ARM or Thumb) if confirmed there, else from FALLBACK
           built from source  (--built) the object is compiled by sdk41_src.py from the 4.1 source written
                           in sdk41_src_edits.py, in the group's patch level and assembly form; libX.a and
                           libX.thumb.a only. No column's object is used. In a group with a compiler
                           class, and in every short-form group, also every object whose unchanged
                           source the group's compiler writes differently from the reference compile
                           (sdk41_src.py compilers: another compiler, or assembly functions the 4.2 folder
                           holds in the long form), compiled with it from the 4.0 tree where the rule took
                           4.0 and the 4.2 tree where it took 4.2. Not where more bare ROMs are against
                           it than against the column's; and where our reference compile does not give
                           the column's object function for function, only where fewer are
       --bare: ROMS READ BARE. sdk41_test.py reads every ROM with an SDK 4.1 word without a game folder and
       writes what it found (evidence.pickle). Such a ROM shows less than a ROM of roms_41 (a function is
       only seen in bytes some folder or set holds), so it is second to them: it never changes what the
       ROMs of roms_41 decide. The ROMs of roms_41 themselves are left out of the bare ROMs. It is used
         - where the group's ROMs show nothing of an object ("not seen"):
             confirmed by bare ROMs        one version fits every bare ROM of the group that shows the object
             confirmed by bare ROMs (tie)  several do; the one confirmed for the library's other build (ARM or
                                           Thumb) if it is among them, else the first in PREFER order
             bare ROMs disagree            none fits them all; the version the fewest bare ROMs are against
                                           is taken, and the note gives the count per version
         - on a tie of the group's ROMs: if some of the tied versions fit every bare ROM that shows the
           object and others do not, only those stay
         - for a group no ROM of roms_41 is in (a word and assembly form only bare ROMs have): the whole
           set is decided by the bare ROMs
         - on an object built from source: it is not taken where more bare ROMs of the group are against
           it than against the version the rule chose (the note says so)
       Where the group's ROMs decided and bare ROMs are against the choice, the note counts them.
       Tables in <out folder>: plan_<group>.tsv (the same as PROVENANCE.tsv), plan_summary.tsv.

run    Sets each ROM's game folder up against its group's library set (fleet.py's own setup_game and
       run_game, so the CodeWarrior and NitroSystem choices are the fleet's), runs the auto matcher and
       collects into results/<run id>/ as fleet.py collect does.

Read-only over the collections and the matcher.
"""
import argparse
import collections
import concurrent.futures
import csv
import hashlib
import os
import pickle
import shutil
import struct
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import select_mw as S  # noqa: E402
from filetypes import elf, manifest  # noqa: E402  (select_mw put tools/ on the path)

am = S.am
ROOT = fleet.ROOT
COLUMNS = ["NitroSDK_4_0", "NitroSDK_4_2", "NitroSDK_4_2_30001", "NitroSDK_4_2_30003", "NitroSDK_4_2_30009"]
SHORT = {"NitroSDK_4_0": "4.0", "NitroSDK_4_2": "4.2", "NitroSDK_4_2_30001": "4.2p1", "NitroSDK_4_2_30003": "4.2p3",
         "NitroSDK_4_2_30009": "4.2p9"}
PREFER = [1, 0, 2, 4, 3]   # among versions that fit equally: 4.2, 4.0, then the 4.2 patches (30003 last: half of it is a rebuild)
FALLBACK = 1               # "not seen": NitroSDK_4_2
OUT_NAME = "NitroSDK_41_recreated"
OVERRIDE = {}              # (group, file, member) -> (column, reason): build --override
BUILT = False              # build --built: objects compiled from source (sdk41_src.py) replace the columns' where there is one
BARE = None                # build --bare: path of the evidence.pickle sdk41_test.py wrote
ROM_DIRS = ["roms_41"]     # --roms: the folders under <collections> whose ROMs have a game folder in fleet41


def digest(mode, body):
    """A function body as 8 bytes: how sdk41_test.py hands a ROM's found functions to build --bare."""
    return hashlib.blake2b(repr(mode).encode() + body, digest_size=8).digest()


def roms(coll, only=()):
    out = []
    for d in ROM_DIRS:
        for p in sorted((coll / d).glob("*.nds")):
            s = fleet.slug(p.name)
            if not only or s in only:
                out.append((s, p))
    return out


# --- prep -----------------------------------------------------------------------------------------------

def prep_game(slug, path, coll, f41):
    g = f41 / slug
    g.mkdir(parents=True, exist_ok=True)
    fleet.junction(g / "tools", ROOT / "tools")
    fleet.junction(g / "manifest", ROOT / "manifest")
    r = fleet.read_rom(path)
    if not (g / "manifest.A.toml").exists():
        stock = tomllib.loads((ROOT / "manifest.toml").read_text(encoding="utf-8"))
        data = {k: v for k, v in stock.items() if k not in ("rom", "lib")}
        data["rom"] = dict(name=slug, long_name=path.stem, base="../../" + path.relative_to(coll).as_posix(), sha1=r["sha1"])
        with open(g / "manifest.A.toml", "w", encoding="utf-8", newline="\n") as f:
            f.write("# Written by tools/fleet/sdk41.py prep from the stock manifest.toml. No [lib.*]: the collections hold no\n")
            f.write(f"# SDK folder of this ROM's version ({fleet.ver(r['word'])}).\n")
            fleet.dump(data, f)
        shutil.copyfile(g / "manifest.A.toml", g / "manifest.toml")
    logs = g / "_prep"
    logs.mkdir(exist_ok=True)
    dsd = str(g / "tools/dsd.exe")
    if not (g / "extract/config.yaml").exists():
        shutil.rmtree(g / "extract", ignore_errors=True)
        code, _ = fleet.call([dsd, "rom", "extract", "-r", str(path), "-o", "extract"], g, logs / "extract.txt", 3600)
        if code != 0:
            return slug, "extract failed"
        shutil.rmtree(g / "extract/files", ignore_errors=True)
    if not (g / "dsd-config/arm9/config.yaml").exists():
        shutil.rmtree(g / "dsd-config", ignore_errors=True)
        code, _ = fleet.call([dsd, "init", "-r", "extract/config.yaml", "-o", "dsd-config", "-b", "build"], g, logs / "init.txt", 3600)
        if code != 0:
            return slug, "init failed"
    (g / "build").mkdir(exist_ok=True)
    warn = (logs / "init.txt").read_text(encoding="utf-8", errors="replace").count("[WARN") if (logs / "init.txt").exists() else "?"
    return slug, f"ok ({fleet.ver(r['word'])}, init warnings {warn})"


def prep(coll, f41, only, jobs):
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        for slug, res in ex.map(lambda sp: prep_game(*sp, coll, f41), roms(coll, only)):
            print(f"  {slug:<55} {res}", flush=True)


# --- the columns ----------------------------------------------------------------------------------------

def signature(obj):
    """What the linker reads of an object, as a hash (see the module text)."""
    h = hashlib.sha1()
    for s in obj.sections:
        if s.flags & elf.SHF_ALLOC:
            h.update(repr((s.name, s.type, s.flags, s.size, s.align)).encode() + s.data)
            rel = sorted((r.offset, r.type, r.symbol.name, r.addend) for r in obj.relocs.get(s.index, ()))
            h.update(repr(rel).encode())
    syms = sorted((y.name, obj.sections[y.shndx].name if 0 < y.shndx < len(obj.sections) else y.shndx, y.value, y.size, y.type, y.thumb)
                  for y in obj.symbols if y.bind != elf.STB_LOCAL and y.name
                  and (y.shndx >= len(obj.sections) or (y.shndx and obj.sections[y.shndx].flags & elf.SHF_ALLOC)))
    h.update(repr(syms).encode())
    return h.hexdigest()


def read_file(path):
    """[(member, signature, [(name, mode, masked body, testable)])] of an archive (or crt0.o), in file order.
    testable: WEAK_SIZE bytes or more, and the file holds the body under one name only."""
    objs = []
    names = collections.defaultdict(set)
    for obj in elf.read_objects(path):
        lib = am.Library([])
        lib.add(obj)
        fs = [(f.name, f.mode, S.selfmask(f.mode, f.body)) for f in lib.funcs]
        for n, m, b in fs:
            names[(m, b)].add(n)
        objs.append((obj.member, signature(obj), fs))
    return [(mem, sig, [(n, m, b, len(b) >= S.WEAK_SIZE and len(names[(m, b)]) == 1) for n, m, b in fs]) for mem, sig, fs in objs]


def rom_dir(coll, ci):
    return coll / "NitroSDK_collection" / COLUMNS[ci] / "lib/ARM9-TS/Rom"


def load_columns(coll, cache):
    """{file name: [per column: {member: (signature, funcs)} or None], member order}."""
    cache.mkdir(parents=True, exist_ok=True)
    table, order = collections.defaultdict(lambda: [None] * len(COLUMNS)), collections.defaultdict(list)
    for ci in PREFER:  # member order: the first column in PREFER order that has the file, others appended
        for p in sorted([*rom_dir(coll, ci).glob("*.a"), *rom_dir(coll, ci).glob("crt0.o")]):
            cp = cache / (hashlib.sha1(p.read_bytes()).hexdigest() + ".s41b.pickle")
            if cp.exists():
                rows = pickle.loads(cp.read_bytes())
            else:
                rows = read_file(p)
                cp.write_bytes(pickle.dumps(rows))
            table[p.name][ci] = {mem: (sig, fs) for mem, sig, fs in rows}
            for mem, _, _ in rows:
                if mem not in order[p.name]:
                    order[p.name].append(mem)
    return table, order


def versions(cols, member):
    """[(signature, [columns], funcs)] of a member over the columns, in column order."""
    out = {}
    for ci, c in enumerate(cols):
        if c and member in c:
            sig, fs = c[member]
            out.setdefault(sig, ([], fs))[0].append(ci)
    return [(sig, cs, fs) for sig, (cs, fs) in out.items()]


def family(arch):
    """libos.thumb.a, libos_TS0.a, libos.CALLTRACE.a -> libos: one library in several builds."""
    return arch.split(".")[0].split("_TS")[0]


# --- the ROMs -------------------------------------------------------------------------------------------

def rom_index(game):
    am.ROOT = game
    idx = set()
    for m in am.load_modules(manifest.load(game / "manifest.A.toml")):
        for addr, _, mode, size in m.funcs:
            if size >= S.WEAK_SIZE and m.contains(addr):
                b = S.rom_body(m, addr, mode, size)
                if b is not None:
                    idx.add((mode, b))
    return idx


def evidence(idx, table, order):
    """Per file read for this ROM and member the ROM shows: {(file, member): (shown names, {signature: (hits, misses)})}.
    Also {file: strong functions found}."""
    found = {}
    for file, cols in table.items():
        n = set()
        for c in cols:
            for mem, (_, fs) in (c or {}).items():
                n |= {(mem, name) for name, mode, b, ok in fs if ok and len(b) >= S.STRONG_SIZE and (mode, b) in idx}
        found[file] = n
    best = {}
    for file, n in found.items():
        if n and len(n) > len(found.get(best.get(family(file), ""), ())):
            best[family(file)] = file
    ev = {}
    for file in sorted(best.values()):
        cols = table[file]
        for mem in order[file]:
            vs = versions(cols, mem)
            hit = {sig: {name for name, mode, b, ok in fs if ok and len(b) >= S.STRONG_SIZE and (mode, b) in idx} for sig, _, fs in vs}
            shown = set().union(*hit.values()) if hit else set()
            if shown:
                ev[(file, mem)] = (shown, {sig: (len(h), sorted(shown - h)) for sig, h in hit.items()})
    return ev, {f: len(found[f]) for f in best.values()}


CC_ORDER = ["", "sp1p6", "sp2p2", "sp2p3", "base"]  # classes of mwccarm 2.0 builds, by their first build (sdk41_src.py compilers); a tie goes to the earlier in this list
_cc = {}


def cc_markers():
    """{(mode, body): classes that write it} from <collections>/fleet41/_src41/compilers.pickle; {} without the file."""
    if "m" not in _cc:
        p = ROOT.parent / "fleet41/_src41/compilers.pickle"
        _cc["m"] = pickle.loads(p.read_bytes())["markers"] if p.exists() else {}
        _cc["d"] = [(digest(m, b), ls) for (m, b), ls in _cc["m"].items()]
    return _cc["m"]


def cc_class(idx=None, hidx=None):
    """The class of the compiler that built the SDK functions of a ROM: of the marker functions found (idx: the
    ROM's {(mode, body)}; hidx: their digests), each names the classes that write it; the class most of
    them name, the earliest on a tie. '' is the class of 2.0/sp1, and the answer when no marker is found."""
    cc_markers()
    found = [ls for k, ls in _cc["m"].items() if k in idx] if idx is not None else [ls for d, ls in _cc["d"] if d in hidx]
    return max(CC_ORDER, key=lambda c: (sum(c in ls for ls in found), -CC_ORDER.index(c))) if found else ""


def asm_form(idx, table):
    """'s' when the ROM has the assembly routines of libos (os_irqhandler.o, os_spinlock.o, os_context.o) in
    the form of column 4.0, 'l' in the form of 4.2, 'sl' both, '?' neither. Only functions whose bytes
    differ between the two columns are asked. The two forms differ only in how the assembler wrote
    conditional instructions: 4.0 as they are (short), 4.2 as a branch around each (long)."""
    seen = set()
    for file in ("libos.a", "libos.thumb.a"):
        a, b = table[file][0] or {}, table[file][1] or {}
        for mem in ("os_irqhandler.o", "os_spinlock.o", "os_context.o"):
            fa = {n: (m, body) for n, m, body, _ in a.get(mem, ("", ()))[1]}
            fb = {n: (m, body) for n, m, body, _ in b.get(mem, ("", ()))[1]}
            for n in fa.keys() & fb.keys():
                if fa[n] != fb[n] and len(fa[n][1]) >= S.STRONG_SIZE:
                    seen |= ({"s"} if fa[n] in idx else set()) | ({"l"} if fb[n] in idx else set())
    return "".join(sorted(seen, reverse=True)) or "?"


def measure(coll, f41, only=()):
    table, order = load_columns(coll, f41 / "_cache")
    res = {}
    for slug, path in roms(coll, only):
        if not (f41 / slug / "dsd-config/arm9/config.yaml").exists():
            print(f"  {slug:<52} SKIPPED: no dsd-config (prep failed)", flush=True)
            continue
        idx = rom_index(f41 / slug)
        ev, found = evidence(idx, table, order)
        res[slug] = dict(sdk=fleet.ver(fleet.read_rom(path)["word"]), ev=ev, found=found, asm=asm_form(idx, table), idx=idx, cc=cc_class(idx=idx))
        print(f"  {slug:<52} {res[slug]['sdk']}  asm form {res[slug]['asm']}  compiler class '{res[slug]['cc']}'  libraries {len(found):2d}  functions found {sum(found.values())}", flush=True)
    return table, order, res


def write_gap(coll, f41, out):
    out.mkdir(parents=True, exist_ok=True)
    table, order, res = measure(coll, f41)
    cols = [SHORT[c] for c in COLUMNS]
    fn_rows, obj_rows, lib_rows = [], [], []
    for slug, r in res.items():
        per_file = collections.defaultdict(lambda: [0, 0, 0, 0])  # objects shown, one version, exactly/some version fits, none fits
        for (file, mem), (shown, sc) in sorted(r["ev"].items()):
            vs = versions(table[file], mem)
            fits = [cs for sig, cs, _ in vs if not sc[sig][1]]
            fit_cols = sorted(c for cs in fits for c in cs)
            pf = per_file[file]
            pf[0] += 1
            pf[1 if len(vs) == 1 else (2 if fits else 3)] += 1
            obj_rows.append((slug, r["sdk"], r["asm"], file, mem, len(shown), len(vs),
                             " ".join(cols[c] for c in fit_cols) or "none",
                             "; ".join(f"{'='.join(cols[c] for c in cs)}: {sc[sig][0]} found, {len(sc[sig][1])} other" for sig, cs, _ in vs)))
            if len(vs) > 1:
                for name in sorted(shown):
                    pat = ["."] * len(COLUMNS)
                    size = 0
                    for sig, cs, fs in vs:
                        bodies = [(m, b) for n, m, b, ok in fs if n == name]
                        for c in cs:
                            pat[c] = "X" if any(mb in r["idx"] for mb in bodies) else ("o" if bodies else ".")
                        size = max([size, *[len(b) for _, b in bodies if (_, b) in r["idx"]]])
                    if len(set(pat)) > 1:
                        fn_rows.append((slug, r["sdk"], r["asm"], file, mem, name, size, "".join(pat)))
        for file, pf in sorted(per_file.items()):
            lib_rows.append((slug, r["sdk"], r["asm"], file, r["found"][file], *pf))
    for name, head, rows in (
            ("gap_functions.tsv", ["slug", "sdk", "asm_form", "archive", "object", "function", "size", "pattern_" + "_".join(cols)], fn_rows),
            ("gap_objects.tsv", ["slug", "sdk", "asm_form", "archive", "object", "functions_shown", "versions", "versions_that_fit", "per_version"], obj_rows),
            ("gap_libraries.tsv", ["slug", "sdk", "asm_form", "archive", "functions_found", "objects_shown", "one_version", "a_version_fits", "no_version_fits"], lib_rows)):
        with open(out / name, "w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t")
            w.writerow(head)
            w.writerows(rows)
        print(f"wrote {name} ({len(rows)} rows)")


# --- build ----------------------------------------------------------------------------------------------

def group_of(r):
    return ("NitroSDK_4_1_" + r["sdk"].split(".")[2] + ("" if r["asm"] == "l" else "_asm-" + r["asm"])
            + ("_cw-" + r["cc"] if r["asm"] == "s" and r.get("cc") else ""))


def plan_group(table, order, members, bare=None):
    """[(file, member, status, column or None, tied columns, roms showing, note, versions, bare roms showing)] for
    one group; members: {slug: res} of the ROMs of roms_41, bare: the same of the ROMs read bare."""
    rows, decided = [], {}
    bare = bare or {}
    short = lambda cs: "=".join(SHORT[COLUMNS[c]] for c in cs)
    for file in sorted(table):
        cols = table[file]
        for mem in order[file]:
            vs = versions(cols, mem)
            sigs = {sig: cs for sig, cs, _ in vs}
            evs = {slug: r["ev"][(file, mem)] for slug, r in members.items() if (file, mem) in r["ev"]}
            evb = [r["ev"][(file, mem)] for r in bare.values() if (file, mem) in r["ev"]]
            against = {sig: sum(bool(sc[sig][1]) for _, sc in evb) for sig in sigs}  # bare ROMs against each version
            pick = lambda cs: min(cs, key=PREFER.index)
            best = None
            if len(vs) == 1:
                row = ("one version", pick(vs[0][1]), vs[0][1], "")
            elif not evs and not evb:
                row = None
            elif not evs:
                fit = [sig for sig in sigs if not against[sig]]
                if fit:
                    b = min(fit, key=lambda s: PREFER.index(pick(sigs[s])))
                    row = ("confirmed by bare ROMs" + (" (tie)" if len(fit) > 1 else ""), pick(sigs[b]), sorted(c for s in fit for c in sigs[s]), "")
                else:
                    b = min(sigs, key=lambda s: (against[s], PREFER.index(pick(sigs[s]))))
                    row = ("bare ROMs disagree", pick(sigs[b]), sigs[b],
                           f"NOT CONFIRMED: of {len(evb)} bare ROMs showing it, against " + ", ".join(f"{short(cs)}: {against[sig]}" for sig, cs in sigs.items()))
            else:
                fit = [sig for sig in sigs if all(not sc[sig][1] for _, sc in evs.values())]
                if fit:
                    note = ""
                    narrow = [sig for sig in fit if not against[sig]]
                    if evb and narrow and len(narrow) < len(fit):
                        note = f"tie of {' '.join(short(sigs[s]) for s in fit)} narrowed: only these fit all {len(evb)} bare ROMs showing it"
                        fit = narrow
                    best = min(fit, key=lambda s: PREFER.index(pick(sigs[s])))
                    tied = sorted(c for s in fit for c in sigs[s])
                    row = ("confirmed" if len(fit) == 1 else "confirmed (tie)", pick(sigs[best]), tied, note)
                else:
                    miss = {sig: sorted({(slug, n) for slug, (_, sc) in evs.items() for n in sc[sig][1]}) for sig in sigs}
                    best = min(sigs, key=lambda s: (len({n for _, n in miss[s]}), PREFER.index(pick(sigs[s]))))
                    names = sorted({n for _, n in miss[best]})
                    per_rom = "; ".join(f"{slug}: fits {' '.join(SHORT[COLUMNS[c]] for s in sigs if not sc[s][1] for c in sigs[s]) or 'none'}"
                                        for slug, (_, sc) in sorted(evs.items()))
                    row = ("no version fits", pick(sigs[best]), sigs[best], f"other bytes in the ROMs: {' '.join(names)} [{per_rom}]")
                if evb and against[best]:
                    row = (*row[:3], (row[3] + " " if row[3] else "") + f"BARE ROMS AGAINST: {against[best]} of {len(evb)} showing it ("
                           + ", ".join(f"{short(cs)}: {against[sig]}" for sig, cs in sigs.items()) + ")")
            decided[(file, mem)] = row
            rows.append([file, mem, row, len(evs), [ (sig, cs) for sig, cs, _ in vs], len(evb)])
    out = []
    for file, mem, row, n, vs, nb in rows:
        sib = file.replace(".thumb.a", ".a") if ".thumb." in file else file[:-2] + ".thumb.a"
        srow = decided.get((sib, mem))
        if row and row[0] == "confirmed by bare ROMs (tie)" and srow and srow[0] in ("confirmed", "confirmed by bare ROMs") and srow[1] in row[2] and srow[1] != row[1]:
            row = (row[0], srow[1], row[2], f"of the tied versions, the column of {sib}, where it is {srow[0]}")
        if row is None:  # not seen: the other build of the library, else FALLBACK
            have = sorted(c for _, cs in vs for c in cs)
            if srow and srow[0].startswith("confirmed") and srow[1] in have:
                row = ("not seen", srow[1], [srow[1]], f"NOT CONFIRMED: column of {sib}, where it is {srow[0]}")
            else:
                c = FALLBACK if FALLBACK in have else min(have, key=PREFER.index)
                row = ("not seen", c, [c], "NOT CONFIRMED: fallback column")
        out.append((file, mem, row[0], row[1], row[2], n, row[3], vs, nb))
    return out


def load_bare(path, table, order, coll):
    """{group: {ROM path: dict(sdk, asm, ev, found, hidx)}} of the ROMs sdk41_test.py read bare, without those
    of roms_41 and those whose assembly form is not read as one form."""
    known = {}
    for cols in table.values():
        for c in cols:
            for _, fs in (c or {}).values():
                for _, m, b, _ in fs:
                    known[digest(m, b)] = (m, b)
    own = {(coll / d).resolve() for d in ROM_DIRS}
    groups = collections.defaultdict(dict)
    for r in pickle.loads(Path(path).read_bytes()):
        if r["asm"] not in ("s", "l") or own & set(Path(r["path"]).resolve().parents):
            continue
        idx = {known[d] for d in r["hidx"] if d in known}
        ev, found = evidence(idx, table, order)
        r = dict(sdk=r["sdk"], asm=r["asm"], ev=ev, found=found, hidx=r["hidx"], title=r["title"], path=r["path"], cc=cc_class(hidx=r["hidx"]))
        groups[group_of(r)][r["path"]] = r
    return groups


def built_against(fs, file, mem, sig, bare):
    """(bare ROMs showing the object, of them against the object built from source, against the version sig).
    fs: the built object's functions (read_file)."""
    test = [(n, digest(m, b)) for n, m, b, ok in fs if ok and len(b) >= S.STRONG_SIZE]
    names = {n for n, _ in test}
    n_show = n_built = n_col = 0
    for r in bare.values():
        if file not in r["found"]:
            continue
        hits = {n for n, d in test if d in r["hidx"]}
        shown, sc = r["ev"].get((file, mem), (set(), {}))
        if not shown and not hits:
            continue
        n_show += 1
        n_built += bool((shown & names) - hits)
        col_hits = shown - set(sc[sig][1]) if sig in sc else set()
        n_col += bool((shown | hits) - col_hits)
    return n_show, n_built, n_col


def write_archive(path, members):
    """A SysV ar archive: symbol index, long names, the members (name, bytes) in order."""
    longnames, heads = b"", []
    for name, _ in members:
        if len(name) > 15:
            heads.append(f"/{len(longnames)}")
            longnames += name.encode() + b"/\n"
        else:
            heads.append(name + "/")
    syms = []  # (member index, symbol name)
    for i, (name, body) in enumerate(members):
        obj = elf.parse_object(body, name)
        syms += [(i, y.name) for y in obj.symbols if y.bind != elf.STB_LOCAL and y.shndx and y.name and not y.name.startswith("$")]
    strs = b"".join(n.encode("latin-1") + b"\0" for _, n in syms)
    idx_size = 4 + 4 * len(syms) + len(strs)

    def entry(name, size):
        return f"{name:<16}{0:<12}{0:<6}{0:<6}{'100644':<8}{size:<10}`\n".encode()

    pad = lambda n: n + (n & 1)
    pos = 8 + 60 + pad(idx_size) + (60 + pad(len(longnames)) if longnames else 0)
    offs = []
    for _, body in members:
        offs.append(pos)
        pos += 60 + pad(len(body))
    blob = b"!<arch>\n" + entry("/", idx_size) + struct.pack(">I", len(syms)) + b"".join(struct.pack(">I", offs[i]) for i, _ in syms) + strs
    blob += b"\n" * (len(blob) & 1)
    if longnames:
        blob += entry("//", len(longnames)) + longnames + b"\n" * (len(longnames) & 1)
    for h, (_, body) in zip(heads, members):
        blob += entry(h, len(body)) + body + b"\n" * (len(body) & 1)
    path.write_bytes(blob)


def raw_members(path):
    if path.suffix == ".o":
        return {path.name: path.read_bytes()}
    out, seen = {}, {}
    for name, body in elf.archive_members(path.read_bytes()):
        name = name.replace("\\", "/").rsplit("/", 1)[-1]
        seen[name] = seen.get(name, 0) + 1
        if body[:4] == b"\x7fELF":
            out[name if seen[name] == 1 else f"{name}#{seen[name]}"] = body
    return out


def build(coll, f41, out):
    out.mkdir(parents=True, exist_ok=True)
    table, order, res = measure(coll, f41)
    groups = collections.defaultdict(dict)
    for slug, r in res.items():
        groups[group_of(r)][slug] = r
    bare_groups = load_bare(BARE, table, order, coll) if BARE else {}
    for g in sorted(bare_groups):
        print(f"  {g:<28} {len(bare_groups[g]):3d} ROMs read bare" + ("" if g in groups else "  (no ROM of roms_41: decided by these)"), flush=True)
    cols = [SHORT[c] for c in COLUMNS]
    summary = []
    raw = {}
    for g in sorted({*groups, *bare_groups}):
        members, bare = groups.get(g, {}), bare_groups.get(g, {})
        plan = plan_group(table, order, members, bare)
        dest = coll / OUT_NAME / g / "lib/ARM9-TS/Rom"
        if dest.exists():
            shutil.rmtree(dest)
        dest.mkdir(parents=True)
        word = 0x04010000 | int(g.split("_")[3])
        by_file = collections.defaultdict(list)
        built, cc_objs = {}, {}
        if BUILT:
            import sdk41_src
            built = sdk41_src.built_objects(g)
            cc_objs = sdk41_src.cc_objects(g)
        for file, mem, status, c, tied, n, note, vs, nb in plan:
            okey = (g, file, mem) if (g, file, mem) in OVERRIDE else (g.split("_cw-")[0], file, mem)  # a row for a word and form holds for its compiler classes
            if okey in OVERRIDE:
                c2, why = OVERRIDE[okey]
                if c2 not in [x for _, cs in vs for x in cs]:
                    sys.exit(f"override {g} {file} {mem}: the column lacks the object")
                note = (note + " " if note else "") + f"SET BY RUN EVIDENCE (the rule gave {status}, {SHORT[COLUMNS[c]]}): {why}"
                status, c = "set by run", c2
            key = (c, file)
            if key not in raw:
                raw[key] = raw_members(rom_dir(coll, c) / file)
            body = raw[key][mem]
            bk = (file, mem) if (file, mem) in built else (file, mem + ".o")
            if bk in built:  # compiled from the 4.1 source: no column holds this object
                path, why = built[bk]
                n_show, n_built, n_col = built_against(read_file(path)[0][2], file, mem, next(sig for sig, cs in vs if c in cs), bare) if bare else (0, 0, 0)
                if n_built > n_col:
                    note = (note + " " if note else "") + (f"THE OBJECT BUILT FROM SOURCE IS NOT TAKEN: of {n_show} bare ROMs showing the object {n_built} are against it "
                                                         f"and {n_col} against {SHORT[COLUMNS[c]]} ({why})")
                else:
                    body = path.read_bytes()
                    note = f"BUILT FROM SOURCE: {why}. The rule gave {status}, {SHORT[COLUMNS[c]]}" + (f" ({note})" if note else "")
                    if n_show:
                        note += f" Bare ROMs: {n_show} show the object, {n_built} against the built one, {n_col} against {SHORT[COLUMNS[c]]}"
                    status = "built from source"
            ck = (file, mem) if (file, mem) in cc_objs else (file, mem + ".o")
            if ck not in cc_objs and len(mem) == 16:  # the archive cut the member's name short
                ck = next((k for k in cc_objs if k[0] == file and k[1].startswith(mem)), ck)
            tree = {0: "NitroSDK-4_0-070220a", 1: "NitroSDK-4_2-071210"}.get(c)
            if bk not in built and tree in cc_objs.get(ck, {}):  # unchanged source, compiled with the compiler of the group's class
                path, path_sp1 = cc_objs[ck][tree]
                sig = next(sig for sig, cs in vs if c in cs)
                col = {n_: (m_, b_) for n_, m_, b_, _ in table[file][c][mem][1]}
                cname = sdk41_src.group_cc(g) or "sp1"
                ours = sdk41_src.funcs(path_sp1) if path.exists() and path_sp1.exists() else None
                uncal = sorted(n_ for n_ in (ours or {}).keys() | col.keys() if (ours or {}).get(n_) != col.get(n_))  # our reference compile is not the column's here
                if ours is None:
                    note = (note + " " if note else "") + "the object compiled with the group's compiler is missing (sdk41_src.py compilers)"
                else:
                    n_show, n_built, n_col = built_against(read_file(path)[0][2], file, mem, sig, bare) if bare else (0, 0, 0)
                    if uncal and n_built >= n_col:
                        note = (note + " " if note else "") + (f"mwccarm 2.0/{cname} writes this source differently; NOT COMPILED: our reference compile of the "
                                                             f"{SHORT[COLUMNS[c]]} source does not give the {SHORT[COLUMNS[c]]} object in {' '.join(uncal)}, "
                                                             f"and the bare ROMs do not favour the compiled one ({n_show} show it, {n_built} against it, {n_col} against {SHORT[COLUMNS[c]]})")
                    elif n_built > n_col:
                        note = (note + " " if note else "") + (f"THE OBJECT COMPILED WITH 2.0/{cname} IS NOT TAKEN: of {n_show} bare ROMs showing the object "
                                                             f"{n_built} are against it and {n_col} against {SHORT[COLUMNS[c]]}")
                    else:
                        body = path.read_bytes()
                        note = (f"BUILT FROM SOURCE: the {SHORT[COLUMNS[c]]} source unchanged, compiled with the compiler of the group's class, mwccarm 2.0/{cname}, "
                                f"assembly in the short form. " + (f"NOT CALIBRATED in {' '.join(uncal)}. " if uncal else f"The reference compile gives the {SHORT[COLUMNS[c]]} object. ")
                                + f"The rule gave {status}, {SHORT[COLUMNS[c]]}" + (f" ({note})" if note else ""))
                        if n_show:
                            note += f" Bare ROMs: {n_show} show the object, {n_built} against the built one, {n_col} against {SHORT[COLUMNS[c]]}"
                        status = "built from source"
            if file == "crt0.o":  # the version word before "nitrocode": the group's own
                i = body.find(fleet.MAGIC)
                old = struct.unpack_from("<I", body, i - 4)[0]
                assert i >= 4 and old >> 16 in (0x0400, 0x0402), hex(old)
                body = body[:i - 4] + struct.pack("<I", word) + body[i:]
                note = (note + " " if note else "") + f"version word {old:08x} replaced by {word:08x}"
            by_file[file].append((mem.split("#")[0], body, mem, status, c, tied, n, note, vs, nb))
        for file, ms in by_file.items():
            if file == "crt0.o":
                (dest / file).write_bytes(ms[0][1])
            else:
                write_archive(dest / file, [(m[0], m[1]) for m in ms])
        head = ["archive", "object", "status", "taken_from", "equally_fitting", "roms_showing", "versions (columns holding each)", "note", "bare_roms_showing"]
        rows = [(file, m[2], m[3], cols[m[4]], " ".join(cols[c] for c in m[5]), m[6],
                 " | ".join("=".join(cols[c] for c in cs) for _, cs in m[8]), m[7], m[9]) for file, ms in sorted(by_file.items()) for m in ms]
        for p in (coll / OUT_NAME / g / "PROVENANCE.tsv", out / f"plan_{g}.tsv"):
            with open(p, "w", encoding="utf-8", newline="") as f:
                f.write(f"# {g}: every object is copied whole from the SDK folder named; see tools/fleet/sdk41.py (build).\n")
                f.write(f"# ROMs of the group: {', '.join(sorted(members)) or 'none of roms_41'}\n")
                if bare:
                    f.write(f"# ROMs read bare (sdk41_test.py), second to those: {len(bare)}\n")
                w = csv.writer(f, delimiter="\t")
                w.writerow(head)
                w.writerows(rows)
        linked = {f for r in [*members.values(), *bare.values()] for f in r["found"]}
        for scope, sel in (("all archives", rows), ("archives the group's ROMs link", [r for r in rows if r[0] in linked or r[0] == "crt0.o"])):
            st = collections.Counter(r[2] for r in sel)
            src = collections.Counter(r[3] for r in sel if r[2] != "one version")
            summary.append((g, len(members), " ".join(sorted(s[:14] for s in members)), scope, len(sel), st["one version"], st["confirmed"],
                            st["confirmed (tie)"], st["no version fits"], st["not seen"], st["built from source"], st["set by run"],
                            " ".join(f"{k}:{v}" for k, v in sorted(src.items())), len(bare),
                            st["confirmed by bare ROMs"], st["confirmed by bare ROMs (tie)"], st["bare ROMs disagree"]))
        print(f"  {g:<28} {len(members):2d} ROMs  objects {len(rows)}  " + "  ".join(f"{k} {v}" for k, v in sorted(collections.Counter(r[2] for r in rows).items())))
    with open(out / "plan_summary.tsv", "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["group", "roms", "rom_slugs", "scope", "objects", "one_version", "confirmed", "confirmed_tie", "no_version_fits", "not_seen",
                    "built_from_source", "set_by_run", "taken_from (objects whose versions differ)", "bare_roms",
                    "confirmed_by_bare", "confirmed_by_bare_tie", "bare_disagree"])
        w.writerows(summary)
    (out / "groups.tsv").write_text("slug\tsdk\tasm_form\tgroup\n" + "".join(f"{s}\t{r['sdk']}\t{r['asm']}\t{group_of(r)}\n" for s, r in sorted(res.items())),
                                    encoding="utf-8")
    stale = sorted(d.name for d in (coll / OUT_NAME).iterdir() if (d / "PROVENANCE.tsv").exists() and d.name not in {*groups, *bare_groups})
    if stale:
        print(f"NOT WRITTEN BY THIS BUILD (no ROM is of the group; delete or keep by hand): {', '.join(stale)}")
    print(f"library sets under {coll / OUT_NAME}")


# --- run ------------------------------------------------------------------------------------------------

def run(coll, f41, only, run_id, jobs, variants, reps, groups_tsv):
    grp = {l.split("\t")[0]: l.rstrip("\n").split("\t")[3] for l in groups_tsv.read_text(encoding="utf-8").splitlines()[1:]}
    stock = tomllib.loads((ROOT / "manifest.toml").read_text(encoding="utf-8"))
    shared = f41 / "_shared/NITRO_link"
    shared.mkdir(parents=True, exist_ok=True)
    for a in fleet.NITRO_LINK:
        if not (shared / Path(a).name).exists():
            shutil.copy2(coll / fleet.CW_RELEASE / "ARM_EABI_Support" / a, shared / Path(a).name)
    todo = []
    for r in tomllib.load(open(ROOT / "fleet.toml", "rb"))["rom"]:
        if r["file"].split("/")[0] in ROM_DIRS and r["slug"] in grp and (not only or r["slug"] in only):
            r = dict(r, sdk_folder=f"{OUT_NAME}/{grp[r['slug']]}")
            link = f41 / r["slug"] / "src/vendor/NitroSDK"
            if os.path.lexists(link) and (not link.is_dir() or link.resolve() != (coll / r["sdk_folder"]).resolve()):
                link.rmdir()  # a junction to another group's set, or to a set that is gone
            fleet.setup_game(r, coll, f41, stock)
            todo.append(r)
    res = f41 / "_results" / run_id
    print(f"run {run_id}: {len(todo)} games, variants {variants}, {reps} run(s) each", flush=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        list(ex.map(lambda r: fleet.run_game(r, coll, f41, res, reps, 3600, variants), todo))
    fleet.collect(f41, run_id)


def main():
    global OUT_NAME, PREFER, FALLBACK, BUILT, BARE, ROM_DIRS
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["prep", "gap", "build", "run", "groups"])
    ap.add_argument("--roms", default="roms_41", help="folders under <collections> whose ROMs are read, comma separated")
    ap.add_argument("out", nargs="?")
    ap.add_argument("--collections", type=Path, default=ROOT.parent)
    ap.add_argument("--only", default="")
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--run-id")
    ap.add_argument("--variants", default="E")
    ap.add_argument("--reps", type=int, default=1)
    ap.add_argument("--groups", type=Path, help="groups.tsv written by build (run)")
    ap.add_argument("--root", default=OUT_NAME, help="folder under <collections> the library sets are written to and read from")
    ap.add_argument("--prefer", default="4.2", choices=["4.2", "4.0"], help="build: the column taken on a tie and for objects not seen")
    ap.add_argument("--override", type=Path, help="build: tsv (group, archive, object, column, reason) of objects whose column is set by hand, from a run's evidence")
    ap.add_argument("--built", action="store_true", help="build: take the objects sdk41_src.py compiles from the 4.1 source (sdk41_src_edits.py) in place of the columns'")
    ap.add_argument("--bare", type=Path, help="build: evidence.pickle written by sdk41_test.py; the ROMs read bare decide what the ROMs of roms_41 leave open")
    a = ap.parse_args()
    BARE = a.bare
    ROM_DIRS = [d for d in a.roms.split(",") if d]
    OUT_NAME = a.root
    BUILT = a.built
    if a.prefer == "4.0":
        PREFER, FALLBACK = [0, 1, 2, 4, 3], 0
    if a.override:
        for l in a.override.read_text(encoding="utf-8").splitlines()[1:]:
            g, file, mem, col, why = l.split("\t")
            OVERRIDE[(g, file, mem)] = ([SHORT[c] for c in COLUMNS].index(col), why)
    coll = a.collections.resolve()
    f41 = coll / "fleet41"
    only = {s for s in a.only.split(",") if s}
    if a.command == "prep":
        prep(coll, f41, only, a.jobs)
    elif a.command == "gap":
        write_gap(coll, f41, Path(a.out))
    elif a.command == "build":
        build(coll, f41, Path(a.out))
    elif a.command == "groups":
        _table, _order, res = measure(coll, f41)
        Path(a.out).mkdir(parents=True, exist_ok=True)
        (Path(a.out) / "groups.tsv").write_text("slug\tsdk\tasm_form\tgroup\n" + "".join(f"{s}\t{r['sdk']}\t{r['asm']}\t{group_of(r)}\n" for s, r in sorted(res.items())),
                                               encoding="utf-8")
    else:
        run(coll, f41, only, a.run_id, a.jobs, a.variants, a.reps, a.groups)


if __name__ == "__main__":
    main()
