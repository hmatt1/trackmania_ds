#!/usr/bin/env python3
"""SDK 4.1 from source: compile SDK library sources with the mwccarm builds we hold and compare the functions.

    python tools/fleet/sdk41_src.py calib <out.tsv> [--files a.c,b.c | all] [--builds 2.0/sp1,2.0/sp1p2] [--longform] [--trees t]
    python tools/fleet/sdk41_src.py rom   <out.tsv> [--files ...] [--builds ...] [--only slug,...] [--groups groups.tsv]
    python tools/fleet/sdk41_src.py diff  - --at slug,module,address,source.c,function [--variant v] [--form s|l] [--thumb]
    python tools/fleet/sdk41_src.py compilers <out.tsv>

calib  Is the way we compile the way Nintendo did? Per source tree in TREES, each named source file is
       compiled (ARM and Thumb) with each build and compared, function by function, with the object of the
       same name in the SDK folder of the collections that the tree is the source of. --longform: with the
       assembly functions rewritten as build 127 writes them (sdk41_longform.py).
rom    The 4.1 sources (sdk41_src_edits.py: EDITS, VARIANTS, PLAIN) are compiled per group of ROMs, in the
       group's patch level and assembly form, and their functions looked for in the group's ROMs.
       <out>_objects.tsv: per ROM and object, whether our object fits (see object_fit).
diff   The ROM function at an address against our compiled function, as instructions.
built_objects(group) hands the compiled objects to sdk41.py build --built.
compilers  WHICH COMPILER BUILT A ROM'S SDK. Every library source of both trees is compiled, unchanged, with
       every mwccarm 2.0 build of CC_BUILDS. Builds whose output is equal for every function form one CLASS,
       named after its first build ("" for the first class, that of 2.0/sp1). Written to
       <work>/compilers.pickle: the MARKERS (function bodies of 32 bytes or more that only some classes
       write; sdk41.cc_class reads a ROM's class from them) and, per class, the files whose output is not
       the REFERENCE compile's. The reference is the compile that should give the SDK folder's own object:
       2.0/sp1 for the 4.0 tree, and for the 4.2 tree 2.0/sp1 with the assembly functions in the long form
       (4.2 was built by build 127). So for the first class the files listed are those of the 4.2 tree
       with assembly functions: a short-form set must hold them in the short form. The table lists, per
       class, the files and functions. The objects stay in <work>/cc_obj.
       A ROM with the assembly routines in the short form is one whose SDK libraries were not built by
       compiler build 127; its class says which compiler did. cc_objects(group) hands sdk41.py build --built
       the files of a group's class, compiled with that class's compiler.

The compile is the SDK's own: the flags of build/buildtools/commondefs.cctype.CW for an ARM9, TS, FINALROM
("Rom") library, with nitro.h as a precompiled header as modulerules.cctype.CW makes it (-precompile, then
-include of the .mch; one per tree, build, mode and overlay, under <work>/pch). Without it five functions
come out differently from Nintendo's (SND_FlushCommand, SND_CommandInit, MBi_CommParentRecvDataPerChild,
WM_SetGameInfo, WmInitCore: the objects until 2026-11-19 were compiled without).
A function is THE SAME when mode, size and bytes are equal after the auto matcher's masking (select_mw.py's
selfmask: call targets and addresses are masked), as everywhere in the fleet.
"""
import argparse
import csv
import os
import shutil
import subprocess
import sys
import threading
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import sdk41  # noqa: E402

S, am, elf = sdk41.S, sdk41.am, sdk41.elf
COLL = sdk41.ROOT.parent
# source tree -> (SDK folder of the collections built from it, CodeWarrior release whose headers are used)
TREES = {
    "NitroSDK-4_0-070220a": ("NitroSDK_4_0", "DS-2_0_sp1"),
    "NitroSDK-4_2-071210": ("NitroSDK_4_2", "DS-2_0_sp1_patch2-20061122"),
}
BUILDS = ["2.0/sp1", "2.0/sp1p2", "2.0/sp1p5"]
FILES = ["card_spi.c", "mb_wm_base.c", "wbt_context.c", "wm_mp.c"]
CC_BUILDS = ["base", "sp1", "sp1p2", "sp1p5", "sp1p6", "sp1p7", "sp2", "sp2p2", "sp2p3", "sp2p4"]  # mwccarm/2.0/<name>, in order of release
CC_REF = {"NitroSDK-4_0-070220a": "sp1", "NitroSDK-4_2-071210": "sp1_lf"}  # the compile that gives the SDK folder's own objects (cc_obj folder)
CC_FIRST = ("sp1", "sp1p2", "sp1p5")  # one class by decision: sp1p5 differs from sp1 in three printf functions only
CW_INC = ["msl/MSL_C/MSL_ARM/Include", "msl/MSL_C/MSL_Common/Include", "msl/MSL_C/MSL_Common_Embedded/Math/Include",
          "msl/MSL_C++/MSL_ARM/Include", "msl/MSL_C++/MSL_Common/Include", "msl/MSL_Extras/MSL_Common/Include",
          "Profiler/include", "msl/MSL_Extras/MSL_ARM/Include"]
FLAGS = ("-lang c -proc arm946e {iset} -nopic -nopid -interworking -O4 -inline on,noauto -opt speed -g -ipa file "
         "-msgstyle std -w all -enc SJIS -char signed -stdinc -enum int -stdkeywords off -Cpp_exceptions off "
         "-DSDK_TS -DSDK_4M -DSDK_ARM9 -DSDK_CW -DSDK_FINALROM -DSDK_CODE_{code} -DSDK_CW_FORCE_EXPORT_SUPPORT")


def find_src(tree, name):
    hits = [p for p in (tree / "build/libraries").rglob(name) if "ARM7" not in p.parts]
    if len(hits) != 1:
        sys.exit(f"{tree.name}: {name}: {len(hits)} files")
    return hits[0]


def lib_incs(src):
    """The library's own include folders: the Makefile's INCDIR and SRCDIR, as commondefs adds them."""
    lib = src
    while lib.parent.name != "libraries":
        lib = lib.parent
    dirs = [src.parent]
    for d in lib.rglob("*"):
        if d.is_dir() and d.name in ("include", "src", "inc") and "ARM7" not in d.parts:
            dirs.append(d)
    return dirs


def materialize(overlay, variant="base"):
    """Writes every file of sdk41_src_edits.EDITS (with the variant's entries in place of them) under
    overlay/; returns {relative path: base tree name}."""
    import importlib
    import sdk41_src_edits as E
    importlib.reload(E)
    done = {}
    for rel, (tname, edits, _why) in {**E.EDITS, **E.VARIANTS.get(variant, {})}.items():
        raw = (COLL / tname / "NitroSDK" / rel).read_bytes()
        text = raw.decode("latin-1").replace("\r\n", "\n")
        for old, new in edits:
            if text.count(old) != 1:
                sys.exit(f"{rel}: an edit's old text occurs {text.count(old)} times in {tname}:\n{old[:200]}")
            text = text.replace(old, new)
        dst = overlay / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(text.replace("\n", "\r\n").encode("latin-1"))
        done[rel] = tname
    return done


_pch_lock, _pch = threading.Lock(), {}


def pch_of(tree, build, thumb, cw, overlay, env):
    """nitro.h precompiled for a tree, build, mode and overlay; None when it does not precompile."""
    key = (tree, build, thumb, overlay)
    with _pch_lock:
        if key not in _pch:
            d = COLL / "fleet41/_src41/pch" / tree.parent.name / build.replace("/", "_") / ("thumb" if thumb else "arm") / (overlay.name if overlay else "-")
            d.mkdir(parents=True, exist_ok=True)
            incs = [x for x in ([overlay / "include"] if overlay else []) + [tree / "include"] if x.is_dir()]
            shutil.copyfile(next(x / "nitro.h" for x in incs if (x / "nitro.h").exists()), d / "nitro_pch.h")
            (d / "nitro.mch").unlink(missing_ok=True)
            cmd = [str(COLL / "mwccarm" / build / "mwccarm.exe"), *FLAGS.format(iset="-thumb" if thumb else "-nothumb", code="THUMB" if thumb else "ARM").split(),
                   "-gccinc", "-I.", *[f"-I{x}" for x in incs], "-precompile", "nitro.mch", "nitro_pch.h"]
            subprocess.run(cmd, env=env, capture_output=True, text=True, errors="replace", cwd=d)
            _pch[key] = d / "nitro.mch" if (d / "nitro.mch").exists() else None
            if _pch[key] is None:
                print(f"  nitro.h did not precompile: {tree.parent.name} {build} {'thumb' if thumb else 'arm'}", flush=True)
        return _pch[key]


def compile_one(src, tree, build, thumb, cw, out, extra=(), overlay=None):
    """Compiles src (a file of tree, or of overlay at the same relative path); returns (object path or None,
    compiler output). With overlay, its folders are searched before the tree's."""
    out.parent.mkdir(parents=True, exist_ok=True)
    cc = COLL / "mwccarm" / build / "mwccarm.exe"
    env = dict(os.environ, LM_LICENSE_FILE=str(COLL / "mwccarm/license.dat"),
               MWCIncludes=";".join(str(COLL / "cw_slim" / cw / "ARM_EABI_Support" / d) for d in CW_INC))
    cmd = [str(cc), *FLAGS.format(iset="-thumb" if thumb else "-nothumb", code="THUMB" if thumb else "ARM").split(), *extra,
           "-gccinc", "-I."]
    base_src = tree / src.relative_to(overlay) if overlay and overlay in src.parents else src
    dirs = [*lib_incs(base_src), tree / "include"]
    if overlay:
        dirs = [overlay / d.relative_to(tree) for d in dirs if (overlay / d.relative_to(tree)).is_dir()] + dirs
    mch = pch_of(tree, build, thumb, cw, overlay, env)
    cmd += [*[f"-I{d}" for d in dirs], *(["-include", str(mch)] if mch else []), "-c", str(src), "-o", str(out)]
    if out.exists():
        out.unlink()
    r = subprocess.run(cmd, env=env, capture_output=True, text=True, errors="replace", cwd=src.parent)
    return (out if out.exists() else None), (r.stdout + r.stderr).strip()


def funcs(path):
    """{name: (mode, masked body)} of an object file."""
    out = {}
    for obj in elf.read_objects(path):
        lib = am.Library([])
        lib.add(obj)
        for f in lib.funcs:
            out[f.name] = (f.mode, S.selfmask(f.mode, f.body))
    return out


def ref_funcs(folder, archive, member):
    if not (COLL / "NitroSDK_collection" / folder / "lib/ARM9-TS/Rom" / archive).exists():
        return None
    for obj in elf.read_objects(COLL / "NitroSDK_collection" / folder / "lib/ARM9-TS/Rom" / archive):
        stem = obj.member.replace("\\", "/").rsplit("/", 1)[-1]
        if stem == member or stem + ".o" == member:  # a long member name can come without its ".o"
            lib = am.Library([])
            lib.add(obj)
            return {f.name: (f.mode, S.selfmask(f.mode, f.body)) for f in lib.funcs}
    return None


def archive_of(src):
    lib = src
    while lib.parent.name != "libraries":
        lib = lib.parent
    return "lib" + lib.name


def compare(ours, ref):
    """(same, [names with other bytes], [names only ours], [names only ref])."""
    same = [n for n in ours if n in ref and ours[n] == ref[n]]
    other = [f"{n} ours 0x{len(ours[n][1]):x} theirs 0x{len(ref[n][1]):x}" for n in ours if n in ref and ours[n] != ref[n]]
    return same, other, sorted(set(ours) - set(ref)), sorted(set(ref) - set(ours))


def write_longform(src, tree, overlay):
    """Writes src with its assembly functions in the long form (sdk41_longform) under overlay; returns
    (path, instructions rewritten)."""
    import sdk41_longform
    text, n = sdk41_longform.longform(src.read_bytes().decode("latin-1").replace("\r\n", "\n"))
    dst = overlay / src.relative_to(tree)
    dst.parent.mkdir(parents=True, exist_ok=True)
    dst.write_bytes(text.replace("\n", "\r\n").encode("latin-1"))
    return dst, n


def calib(out_tsv, files, builds, work, longform=False, trees=None):
    """longform: the sources are compiled with their assembly functions rewritten (see sdk41_longform)."""
    rows = []
    tally = {}
    for tname, (folder, cw) in TREES.items():
        if trees and tname not in trees:
            continue
        tree = COLL / tname / "NitroSDK"
        names = files
        if files == ["all"]:
            names = sorted({p.name for p in (tree / "build/libraries").rglob("*.c") if "ARM7" not in p.parts})
        for name in names:
            hits = [p for p in (tree / "build/libraries").rglob(name) if "ARM7" not in p.parts]
            if len(hits) != 1:
                print(f"  {tname}: {name}: {len(hits)} files, skipped")
                continue
            src0 = src = hits[0]
            overlay, n_lf = None, ""
            if longform:
                overlay = work / f"lf_{tname}"
                src, n_lf = write_longform(src0, tree, overlay)
            for thumb in (False, True):
                arch = archive_of(src0) + (".thumb.a" if thumb else ".a")
                ref = ref_funcs(folder, arch, name[:-2] + ".o")
                if ref is None and files == ["all"]:
                    continue
                for b in builds:
                    o, msg = compile_one(src, tree, b, thumb, cw, work / (tname + ("_lf" if longform else "")) / b.replace("/", "_") / ("thumb" if thumb else "arm") / (name[:-2] + ".o"), overlay=overlay)
                    key = (tname, "thumb" if thumb else "arm", b)
                    ta = tally.setdefault(key, [0, 0, 0])
                    if o is None or ref is None:
                        rows.append((tname, name, "thumb" if thumb else "arm", b, n_lf, "", "", "", "no object" if o is None else "no reference", msg[-300:]))
                        ta[2] += 1
                        if files == ["all"]:
                            print(f"  {tname:<22} {name:<18} {key[1]:<5} {b:<10} {'DID NOT COMPILE' if o is None else 'no reference'}", flush=True)
                        continue
                    same, other, only_o, only_r = compare(funcs(o), ref)
                    exact = not other and not only_o and not only_r
                    ta[0 if exact else 1] += 1
                    rows.append((tname, name, "thumb" if thumb else "arm", b, n_lf, len(same), len(other), len(only_o) + len(only_r),
                                 "exact" if exact else "differs", "; ".join(other + [f"only ours {n}" for n in only_o] + [f"only theirs {n}" for n in only_r])))
                    if files != ["all"] or not exact:
                        print(f"  {tname:<22} {name:<18} {key[1]:<5} {b:<10} same {len(same):3d}  other {len(other):3d}  unpaired {len(only_o) + len(only_r)}", flush=True)
    with open(out_tsv, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t")
        w.writerow(["tree", "source", "mode", "mwccarm", "asm_instructions_rewritten", "functions_same", "functions_other_bytes", "unpaired", "verdict", "detail"])
        w.writerows(rows)
    for k, ta in sorted(tally.items()):
        print(f"  {k[0]:<22} {k[1]:<5} {k[2]:<10} objects exact {ta[0]:3d}  differ {ta[1]:3d}  not compared {ta[2]:3d}")
    print(f"wrote {out_tsv}")


# --- the ROMs -------------------------------------------------------------------------------------------

def rom_funcs(slug):
    """[(module, addr, mode, size, masked body)] of a ROM's functions of WEAK_SIZE bytes or more (cached)."""
    import pickle
    cp = COLL / "fleet41/_cache" / f"{slug}.romfuncs.pickle"
    if cp.exists():
        return pickle.loads(cp.read_bytes())
    game = COLL / "fleet41" / slug
    am.ROOT = game
    out = []
    for m in am.load_modules(sdk41.manifest.load(game / "manifest.A.toml")):
        for addr, _, mode, size in m.funcs:
            if size >= S.WEAK_SIZE and m.contains(addr):
                b = S.rom_body(m, addr, mode, size)
                if b is not None:
                    out.append((m.name, addr, mode, size, b))
    cp.parent.mkdir(parents=True, exist_ok=True)
    cp.write_bytes(pickle.dumps(out))
    return out


def build_41(builds, work, files=None, variant="base", form="s"):
    """Compiles every .c of the edits and of PLAIN (and the named ones, taken from the tree given as
    name@tree) in ARM and Thumb with each build. form 'l': the assembly functions in the long form of
    build 127 (sdk41_longform). Returns {(source name, 'arm'|'thumb', build): {function: (mode, masked body)}};
    the objects are in work/obj41_<variant>_<form>/<build>/<arm|thumb>/."""
    import sdk41_longform
    import sdk41_src_edits as E
    overlay = work / f"tree41_{variant}_{form}"
    done = materialize(overlay, variant)
    todo = [(rel, t) for rel, t in done.items() if rel.endswith(".c")]
    todo += [(rel, tname) for rel, (tname, _why) in E.PLAIN.items() if rel not in done]
    for f in files or ():
        name, _, tname = f.partition("@")
        if not any(rel.endswith("/" + name) for rel, _ in todo):
            tname = tname or sdk41_tree_default()
            todo.append((find_src(COLL / tname / "NitroSDK", name).relative_to(COLL / tname / "NitroSDK").as_posix(), tname))
    res = {}
    RELS.update({rel.rsplit("/", 1)[-1]: rel for rel, _ in todo})
    for rel, tname in todo:
        tree = COLL / tname / "NitroSDK"
        src = overlay / rel if (overlay / rel).exists() else tree / rel
        if form == "l":
            text, _n = sdk41_longform.longform(src.read_bytes().decode("latin-1").replace("\r\n", "\n"))
            src = overlay / rel
            src.parent.mkdir(parents=True, exist_ok=True)
            src.write_bytes(text.replace("\n", "\r\n").encode("latin-1"))
        name = rel.rsplit("/", 1)[-1]
        for thumb in (False, True):
            for b in builds:
                o, msg = compile_one(src, tree, b, thumb, TREES[tname][1], obj_path(work, variant, form, b, thumb, name), overlay=overlay)
                if o is None:
                    print(f"  {name} {'thumb' if thumb else 'arm'} {b}: DID NOT COMPILE\n{msg[-1500:]}", flush=True)
                    continue
                res[(name, "thumb" if thumb else "arm", b)] = funcs(o)
    return res


def cc_obj(work, tname, build, thumb, name):
    return work / "cc_obj" / tname / build / ("thumb" if thumb else "arm") / (name[:-2] + ".o")


def compilers(out_tsv, work):
    import collections
    import concurrent.futures
    import pickle
    jobs = []
    for tname, (_folder, cw) in TREES.items():
        tree = COLL / tname / "NitroSDK"
        seen = collections.defaultdict(list)
        for p in sorted((tree / "build/libraries").rglob("*.c")):
            if "ARM7" not in p.parts:
                seen[p.name].append(p)
        jobs += [(tname, name, thumb, b, ps[0], tree, cw) for name, ps in seen.items() if len(ps) == 1 for thumb in (False, True) for b in CC_BUILDS]

    def run(j):
        tname, name, thumb, b, src, tree, cw = j
        o, _msg = compile_one(src, tree, "2.0/" + b, thumb, cw, cc_obj(work, tname, b, thumb, name))
        return (tname, name, thumb, b), (funcs(o) if o else None)

    def run_lf(j):  # the 4.2 tree as build 127 wrote it: the reference for 4.2's objects
        tname, name, thumb, _b, src, tree, cw = j
        o, _msg = compile_one(lf[src], tree, "2.0/" + CC_FIRST[0], thumb, cw, cc_obj(work, tname, CC_REF[tname], thumb, name), overlay=work / f"lf_{tname}")
        return (tname, name, thumb), (funcs(o) if o else None)

    with concurrent.futures.ThreadPoolExecutor(20) as ex:
        comp = dict(ex.map(run, jobs))
        lf_jobs = [j for j in jobs if j[3] == CC_FIRST[0] and CC_REF[j[0]] != CC_FIRST[0]]
        lf = {src: write_longform(src, tree, work / f"lf_{tname}")[0] for tname, _n, thumb, _b, src, tree, _cw in lf_jobs if not thumb}
        ref = dict(ex.map(run_lf, lf_jobs))
    failed = sorted({k[:3] for k, v in comp.items() if v is None})
    files = sorted({k[:3] for k in comp} - set(failed))
    out_of = lambda b: tuple(sorted((k, n, v) for k in files for n, v in comp[(*k, b)].items()))
    classes = [list(CC_FIRST)]  # the first class leads the list whatever its place in time; builds before it follow the later ones
    for b in [x for x in CC_BUILDS if CC_BUILDS.index(x) > CC_BUILDS.index(CC_FIRST[-1])] + [x for x in CC_BUILDS if CC_BUILDS.index(x) < CC_BUILDS.index(CC_FIRST[0])]:
        if out_of(b) == out_of(classes[-1][0]):
            classes[-1].append(b)
        else:
            classes.append([b])
    label = {b: ("" if c[0] == CC_FIRST[0] else c[0]) for c in classes for b in c}
    by = collections.defaultdict(lambda: collections.defaultdict(set))  # (file, function, mode) -> body -> classes
    for (tname, name, thumb, b), fs in comp.items():
        for n, (m, body) in (fs or {}).items():
            if len(body) >= S.STRONG_SIZE:
                by[(name, n, m)][body].add(label[b])
    markers, times = {}, collections.Counter()
    for (name, n, m), d in by.items():
        for body, ls in d.items():
            if len(ls) < len(classes):
                times[(m, body)] += 1
                markers[(m, body)] = frozenset(ls)
    markers = {k: v for k, v in markers.items() if times[k] == 1}  # a body two functions share says nothing
    changed, rows = {}, []
    for c in classes:
        ch = set()
        for k in files:
            a, b = (ref[k] if k in ref else comp[(*k, CC_FIRST[0])]), comp[(*k, c[0])]
            if a is None:
                continue
            names = sorted(n for n in a.keys() | b.keys() if a.get(n) != b.get(n))
            if names:
                ch.add(k)
                rows.append((label[c[0]] or "(first)", " ".join(c), k[0], k[1], "thumb" if k[2] else "arm", len(names), " ".join(names)))
        changed[label[c[0]]] = ch
    (work / "compilers.pickle").write_bytes(pickle.dumps(dict(classes=classes, markers=markers, changed=changed)))
    with open(out_tsv, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["class", "builds_of_the_class", "tree", "source", "mode", "functions_not_as_the_reference", "functions"])
        w.writerows(rows)
    print(f"{len(jobs)} compiles, {len(failed)} files did not compile; classes: {classes}; {len(markers)} marker bodies; "
          + ", ".join(f"{k or '(first)'}: {len(v)} files" for k, v in changed.items()))


def group_cc(group):
    """NitroSDK_4_1_30003_asm-s_cw-sp1p6 -> 'sp1p6'; '' without a class."""
    return group.split("_cw-")[1] if "_cw-" in group else ""


def cc_objects(group, work=None):
    """For sdk41.py build, short-form groups: {(archive, member): {tree name: (object of the group's class, the
    reference object)}} of the unchanged sources that the compiler of the group's class writes differently
    from the reference compile (see compilers)."""
    import pickle
    work = work or COLL / "fleet41/_src41"
    cc = group_cc(group)
    if "_asm-s" not in group or not (work / "compilers.pickle").exists():
        return {}
    out = {}
    for tname, name, thumb in pickle.loads((work / "compilers.pickle").read_bytes())["changed"].get(cc, ()):
        src = find_src(COLL / tname / "NitroSDK", name)
        arch = archive_of(src) + (".thumb.a" if thumb else ".a")
        out.setdefault((arch, name[:-2] + ".o"), {})[tname] = (cc_obj(work, tname, cc or CC_FIRST[0], thumb, name), cc_obj(work, tname, CC_REF[tname], thumb, name))
    return out


def obj_path(work, variant, form, build, thumb, name):
    return work / f"obj41_{variant}_{form}" / build.replace("/", "_") / ("thumb" if thumb else "arm") / (name[:-2] + ".o")


def group_key(group):
    """NitroSDK_4_1_30003_asm-s -> (variant of the edits, 's' or 'l')."""
    import sdk41_src_edits as E
    word = group.split("_")[3]
    return next(v for v, ws in E.WORDS.items() if word in ws), ("s" if "_asm-s" in group else "l")


def built_objects(group, build=None, work=None):
    """For sdk41.py build: {(archive, member): (object path, why)} of the objects compiled from source for a
    group of ROMs, e.g. ("libcard.thumb.a", "card_spi.o")."""
    import sdk41_src_edits as E
    build = build or ("2.0/" + group_cc(group) if group_cc(group) else E.SET_BUILD)  # a group with a compiler class: that compiler
    work = work or COLL / "fleet41/_src41"
    variant, form = group_key(group)
    res = build_41([build], work, None, variant, form)
    why = {rel.rsplit("/", 1)[-1]: w for rel, (_t, _e, w) in {**E.EDITS, **E.VARIANTS.get(variant, {})}.items()}
    why.update({rel.rsplit("/", 1)[-1]: w for rel, (_t, w) in E.PLAIN.items()})
    out = {}
    for (name, mode, b) in res:
        arch = "lib" + RELS[name].split("/libraries/")[1].split("/")[0] + (".thumb.a" if mode == "thumb" else ".a")
        out[(arch, name[:-2] + ".o")] = (obj_path(work, variant, form, b, mode == "thumb", name),
                                         f"{why[name]}; mwccarm {b}{', assembly in the long form of build 127' if form == 'l' else ''}")
    return out


RELS = {}  # source name -> path in the tree, of everything build_41 compiled


def sdk41_tree_default():
    return "NitroSDK-4_2-071210"


def object_fit(res, slugs, idx):
    """Per ROM and compiled object: of the functions the ROM shows of it (strong functions found with 4.0's,
    4.2's or our bytes), which does our object hold with other bytes? An object FITS a ROM when there is none."""
    rows = []
    for (name, mode, b), fs in sorted(res.items()):
        arch = "lib" + RELS[name].split("/libraries/")[1].split("/")[0] + (".thumb.a" if mode == "thumb" else ".a")
        cols = {c: ref_funcs(f, arch, name[:-2] + ".o") or {} for c, f in (("4.0", "NitroSDK_4_0"), ("4.2", "NitroSDK_4_2"))}
        for s in slugs:
            shown = {}
            for label, d in (("ours", fs), *cols.items()):
                for n, mb in d.items():
                    if len(mb[1]) >= S.STRONG_SIZE and mb in idx[s]:
                        shown.setdefault(n, []).append(label)
            if not shown:
                continue
            miss = sorted(n for n, ls in shown.items() if "ours" not in ls)
            fit = {c: all(c in ls for ls in shown.values()) for c in cols}
            rows.append((s, name[:-2] + ".o", mode, b, len(shown), len(shown) - len(miss), len(miss), "fits" if not miss else "does not fit",
                         "yes" if fit["4.0"] else "no", "yes" if fit["4.2"] else "no", " ".join(f"{n}({'/'.join(shown[n])})" for n in miss)))
    return rows


def rom(out_tsv, builds, work, files, only, watch, groups_tsv):
    groups = {}
    for l in groups_tsv.read_text(encoding="utf-8").splitlines()[1:]:
        slug, _sdk, _form, g = l.split("\t")
        if not only or slug in only:
            groups.setdefault(g, []).append(slug)
    all_rows, all_orows = [], []
    for g, slugs in sorted(groups.items()):
        variant, form = group_key(g)
        print(f"{g}: edits '{variant}', assembly form '{form}', {len(slugs)} ROMs", flush=True)
        rows, orows = rom_variant(build_41(builds, work, files, variant, form), slugs, watch)
        all_rows += [(g, *r) for r in rows]
        all_orows += [(g, *r) for r in orows]
    with open(out_tsv, "w", encoding="utf-8", newline="") as f:
        wr = csv.writer(f, delimiter="\t")
        wr.writerow(["group", "source", "mode", "mwccarm", "function", "size", "roms_found", "roms"])
        wr.writerows(all_rows)
    with open(out_tsv.with_name(out_tsv.stem + "_objects.tsv"), "w", encoding="utf-8", newline="") as f:
        wr = csv.writer(f, delimiter="\t")
        wr.writerow(["group", "slug", "object", "mode", "mwccarm", "functions_shown", "ours_found", "ours_other_bytes", "our_object", "4.0_fits",
                     "4.2_fits", "functions_ours_lacks (found with)"])
        wr.writerows(all_orows)
    tally = {}
    for r in all_orows:
        t = tally.setdefault((r[2], r[3], r[4]), [0, 0, 0, 0])
        t[0] += 1
        t[1] += r[8] == "fits"
        t[2] += r[9] == "yes"
        t[3] += r[10] == "yes"
    print("over all groups:")
    for k, t in sorted(tally.items()):
        print(f"  {k[0]:<20} {k[1]:<5} {k[2]:<10} ROMs showing it {t[0]:2d}   ours fits {t[1]:2d}   4.0's fits {t[2]:2d}   4.2's fits {t[3]:2d}")
    print(f"wrote {out_tsv} and {out_tsv.stem}_objects.tsv")


def rom_variant(res, slugs, watch):
    idx = {}
    for s in slugs:
        d = {}
        for mn, addr, mode, size, b in rom_funcs(s):
            d.setdefault((mode, b), []).append((mn, addr))
        idx[s] = d
    rows = []
    for (name, mode, b), fs in sorted(res.items()):
        # the ROMs that link this build of the object: those where some strong function of it is found
        per_rom = {}
        for s in slugs:
            hit = {n: idx[s][mb] for n, mb in fs.items() if len(mb[1]) >= S.WEAK_SIZE and mb in idx[s]}
            per_rom[s] = hit
        strong = [n for n, mb in fs.items() if len(mb[1]) >= S.STRONG_SIZE]
        linking = [s for s in slugs if sum(1 for n in per_rom[s] if n in strong) >= 1]
        for n in sorted(fs):
            if len(fs[n][1]) < S.WEAK_SIZE:
                continue
            found = [s for s in slugs if n in per_rom[s]]
            rows.append((name, mode, b, n, f"0x{len(fs[n][1]):x}", len(found), " ".join(s[:16] for s in found)))
        w = [n for n in watch if n in fs]
        tot = sum(len(per_rom[s]) for s in slugs)
        if tot:
            print(f"  {name:<18} {mode:<5} {b:<10} functions {len(fs):3d}  hits over the ROMs {tot:4d}  ROMs with a strong hit {len(linking):2d}"
                  + "".join(f"  {n}: {sum(1 for s in slugs if n in per_rom[s])} ROMs" for n in w), flush=True)
    return rows, object_fit(res, slugs, idx)


def show_diff(slug, module, addr, name, func, build, thumb, work, variant="base", form="s"):
    """Side by side: the ROM function at addr and our compiled function, masked, as instructions."""
    import capstone
    import difflib
    res = build_41([build], work, [name], variant, form)
    ours = res[(name.partition("@")[0], "thumb" if thumb else "arm", build)][func]
    theirs = [r for r in rom_funcs(slug) if r[0] == module and r[1] == addr]
    if not theirs:
        sys.exit("no ROM function there")
    _, _, mode, size, body = theirs[0]
    print(f"ROM {slug} {module} {addr:#x} {mode} 0x{size:x}   ours {func} {ours[0]} 0x{len(ours[1]):x}   equal: {(mode, body) == ours}")

    def dis(code, mode):
        md = capstone.Cs(capstone.CS_ARCH_ARM, capstone.CS_MODE_THUMB if mode == "thumb" else capstone.CS_MODE_ARM)
        md.skipdata = True
        return [f"{i.mnemonic} {i.op_str}" for i in md.disasm(bytes(code), 0)]
    a, b = dis(body, mode), dis(ours[1], ours[0])
    for l in difflib.unified_diff(a, b, "ROM", "ours", n=2, lineterm=""):
        print("   ", l)


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["calib", "rom", "diff", "compilers"])
    ap.add_argument("out", type=Path, help="calib, rom: the table to write. diff: ignored (give -)")
    ap.add_argument("--only", default="")
    ap.add_argument("--watch", default="CARDi_IdentifyBackupCore,MBi_ParentCallback,WBT_CancelCommand,WBT_CallPacketRecvHook,WM_SetMPDataToPortEx")
    ap.add_argument("--at", help="diff: slug,module,address,source.c,function")
    ap.add_argument("--thumb", action="store_true")
    ap.add_argument("--longform", action="store_true", help="calib: rewrite the assembly functions as build 127 does")
    ap.add_argument("--trees", default="", help="calib: only these source trees")
    ap.add_argument("--variant", default="base", help="diff: the variant of the edits to compile")
    ap.add_argument("--form", default="s", choices=["s", "l"], help="diff: the form of the assembly functions")
    ap.add_argument("--groups", type=Path, default=sdk41.ROOT / "results/sdk41-20261116/step3/groups.tsv", help="rom: groups.tsv of sdk41.py build")
    ap.add_argument("--files", default=",".join(FILES))
    ap.add_argument("--builds", default=",".join(BUILDS))
    ap.add_argument("--work", type=Path, default=COLL / "fleet41/_src41")
    a = ap.parse_args()
    a.work = a.work.resolve()
    if a.command == "diff":
        slug, module, addr, name, func = a.at.split(",")
        show_diff(slug, module, int(addr, 16), name, func, a.builds.split(",")[0], a.thumb, a.work, a.variant, a.form)
        return
    a.out.parent.mkdir(parents=True, exist_ok=True)
    if a.command == "compilers":
        compilers(a.out, a.work)
    elif a.command == "calib":
        calib(a.out, a.files.split(","), a.builds.split(","), a.work, a.longform, [x for x in a.trees.split(",") if x])
    else:
        rom(a.out, a.builds.split(","), a.work, [f for f in a.files.split(",") if f] if a.files != ",".join(FILES) else [],
            {s for s in a.only.split(",") if s}, a.watch.split(","), a.groups)


if __name__ == "__main__":
    main()
