#!/usr/bin/env python3
"""SDK 4.1 headers: build the include folder of a recreated set and test it against the set's libraries.

    python tools/fleet/sdk41_hdr.py build [--word 30003]
    python tools/fleet/sdk41_hdr.py check <out.tsv> [--word 30003] [--headers 41|40|42]

build  Writes <fsend>/NitroSDK_41_recreated/NitroSDK_4_1_<word>/include and HEADERS_PROVENANCE.tsv beside
       it, from the include trees of the 4.0 and 4.2 source and the decisions of sdk41_hdr_edits.py. A file
       whose code (comments and white space apart) is the same in both trees is taken from 4.2. A file
       whose code differs must be named in the decisions, or the build stops.
check  Is the header set consistent with the libraries? Every C source of the set's linked archives is
       compiled against the header set, the way sdk41_src.py compiles (same flags, nitro.h precompiled),
       and compared function by function with the object the set holds:
         object taken from the 4.0 folder    4.0 source, as it is
         object taken from a 4.2 folder      4.2 source, assembly in the long form of build 127
         object built from source            the 4.1 source of sdk41_src_edits.py, long form
       --headers 40 or 42 runs the same test with a tree's own headers in place of the set, to show what
       the test can tell apart.
       A function is the same when mode, size and masked bytes are equal. Data is not compared.
"""
import argparse
import concurrent.futures
import csv
import re
import shutil
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import sdk41_src as SRC  # noqa: E402

COLL = SRC.COLL
T40, T42 = "NitroSDK-4_0-070220a", "NitroSDK-4_2-071210"
SETS = COLL / "NitroSDK_41_recreated"

_CM = re.compile(r'//[^\n]*|/\*.*?\*/|"(?:\\.|[^"\\\n])*"|\'(?:\\.|[^\'\\\n])*\'', re.S)


def code_of(raw, rel):
    """The file without comments and white space differences (cp932: a Japanese comment must not eat code)."""
    t = raw.decode("cp932", "replace").replace("\r\n", "\n")
    if rel.endswith((".h",)):
        t = _CM.sub(lambda m: " " if m.group(0).startswith("/") else m.group(0), t)
    else:
        t = "\n".join(l for l in t.split("\n") if not l.lstrip().startswith("#"))
    return [x for x in (re.sub(r"\s+", " ", l).strip() for l in t.split("\n")) if x]


def tree_files(tname):
    root = COLL / tname / "NitroSDK" / "include"
    return {p.relative_to(root).as_posix(): p for p in root.rglob("*") if p.is_file()}


_REV = re.compile(r"^[ #]*Revision (\d+(?:\.\d+)+) ", re.M)


def apply_edits(text, edits, rel):
    for e in edits:
        if e[0] == "sub":
            if text.count(e[1]) != 1:
                sys.exit(f"{rel}: the text of an edit occurs {text.count(e[1])} times:\n{e[1][:120]}")
            text = text.replace(e[1], e[2])
        elif e[0] in ("drop", "line"):
            lines = text.split("\n")
            hit = [i for i, l in enumerate(lines) if e[1] in l]
            if len(hit) != 1:
                sys.exit(f"{rel}: {len(hit)} lines hold {e[1]!r}")
            lines[hit[0]:hit[0] + 1] = [] if e[0] == "drop" else [e[2]]
            text = "\n".join(lines)
        elif e[0] == "log":
            ms = list(_REV.finditer(text))
            keep = [m for m in ms if m.group(1) == e[1]]
            if not ms or len(keep) != 1 or ms[0].group(1) == e[1]:
                sys.exit(f"{rel}: the log has no newer entry than {e[1]} to remove")
            text = text[:ms[0].start()] + text[keep[0].start():]
        else:
            sys.exit(f"{rel}: unknown edit {e[0]}")
    return text


def version_h(text, v):
    for key, val in (("DATE", v["date"]), ("TIME", v["time"]), ("MINOR", v["minor"]), ("RELSTEP", v["relstep"]),
                     ("BUILDNUM_CW_CC", v["cc"]), ("BUILDNUM_CW_LD", v["ld"])):
        text, n = re.subn(rf"^(#define\tSDK_(?:VERSION_)?{key}\t+)\S+$", rf"\g<1>{val}", text, flags=re.M)
        text, m = re.subn(rf"^(NITRO_VERSION_{key}\t+=\t)\S+$", rf"\g<1>{val}", text, flags=re.M)
        if (n, m) != (1, 1):
            sys.exit(f"version.h: {key}: {n} defines and {m} make lines changed")
    text, n = re.subn(r"^(NITRO_VERSION_DATE_AND_TIME\t=\t).*$", rf"\g<1>{v['date'][2:]} {int(v['time']):04d}", text, flags=re.M)
    if n != 1:
        sys.exit("version.h: no NITRO_VERSION_DATE_AND_TIME")
    return text


def build(word, out=None):
    import importlib
    import sdk41_hdr_edits as E
    importlib.reload(E)
    if word not in E.VERSION:
        sys.exit(f"the headers were worked out for {sorted(E.VERSION)} only")
    set_dir = SETS / f"NitroSDK_4_1_{word}"
    out = out or set_dir / "include"
    f40, f42 = tree_files(T40), tree_files(T42)
    rows, unnamed = [], []
    plan = {}
    for rel in sorted(set(f40) | set(f42)):
        if rel in E.HEADERS:
            form, edits, rev, ev, why = E.HEADERS[rel]
            plan[rel] = (form, edits)
            rows.append((rel, {"4.0": "as 4.0", "4.2": "as 4.2", "edit": "4.2 edited"}[form], rev, ev, why))
            continue
        if rel not in f42:
            sys.exit(f"{rel}: only in 4.0 and not decided")
        if rel not in f40:
            unnamed.append(rel + " (only in 4.2)")
            continue
        r40, r42 = f40[rel].read_bytes(), f42[rel].read_bytes()
        if r40 != r42 and code_of(r40, rel) != code_of(r42, rel):
            unnamed.append(rel)
            continue
        plan[rel] = ("4.2", [])
        rows.append((rel, "as 4.2", "", "no difference",
                     "the same file in 4.0 and 4.2" if r40 == r42 else "the same code in 4.0 and 4.2 (comments differ)"))
    stale = sorted(set(E.HEADERS) - set(f40) - set(f42))
    if unnamed or stale:
        sys.exit("not decided in sdk41_hdr_edits.py:\n  " + "\n  ".join(unnamed) + ("\nnamed and in no tree:\n  " + "\n  ".join(stale) if stale else ""))
    for rel, (form, edits) in plan.items():  # a decision that changes nothing is a mistake
        if rel in E.HEADERS and rel in f40 and form != "edit" and code_of(f40[rel].read_bytes(), rel) == code_of(f42[rel].read_bytes(), rel):
            sys.exit(f"{rel}: decided, but the code is the same in both trees")
    if out.exists():
        shutil.rmtree(out)
    for rel, (form, edits) in plan.items():
        raw = (f40 if form == "4.0" else f42)[rel].read_bytes()
        if form == "edit":
            text = raw.decode("latin-1").replace("\r\n", "\n")
            text = version_h(text, E.VERSION[word]) if rel == "nitro/version.h" else apply_edits(text, edits, rel)
            raw = text.replace("\n", "\r\n").encode("latin-1") if b"\r\n" in raw else text.encode("latin-1")
        dst = out / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(raw)
    for d in (COLL / T42 / "NitroSDK" / "include").rglob("*"):  # folders that are empty in the tree
        if d.is_dir():
            (out / d.relative_to(COLL / T42 / "NitroSDK" / "include")).mkdir(parents=True, exist_ok=True)
    if out == set_dir / "include":
        with open(set_dir / "HEADERS_PROVENANCE.tsv", "w", encoding="utf-8", newline="") as f:
            f.write(f"# NitroSDK_4_1_{word}/include: recreated, not Nintendo's 4.1 headers. Built by tools/fleet/sdk41_hdr.py build\n"
                    "# from the include trees of NitroSDK-4_0-070220a and NitroSDK-4_2-071210 and tools/fleet/sdk41_hdr_edits.py.\n"
                    "# evidence: proven by libraries | proven by ROM | change log | guess | no difference (see sdk41_hdr_edits.py)\n")
            w = csv.writer(f, delimiter="\t", lineterminator="\n")
            w.writerow(["header", "form", "revision_in_4.1", "evidence", "why"])
            w.writerows(rows)
    tally = {}
    for r in rows:
        tally[(r[3], r[1])] = tally.get((r[3], r[1]), 0) + 1
    print(f"{out}: {len(rows)} files")
    for k, n in sorted(tally.items()):
        print(f"  {k[0]:<22} {k[1]:<12} {n:4d}")
    return out


# --- check ---------------------------------------------------------------------------------------------------

def set_objects(word):
    """[(archive, member, status, taken_from)] of the linked archives of the set."""
    out = []
    for l in (SETS / f"NitroSDK_4_1_{word}" / "PROVENANCE.tsv").read_text(encoding="utf-8").splitlines():
        p = l.split("\t")
        if l.startswith("#") or len(p) < 4 or p[0] == "archive":
            continue
        if re.fullmatch(r"lib[a-z0-9]+(\.thumb)?\.a", p[0]):
            out.append((p[0], p[1], p[2], p[3]))
    return out


def sources(tname):
    """{object stem: source path} of a tree's ARM9 library sources; a stem two files share is left out."""
    seen = {}
    for p in (COLL / tname / "NitroSDK" / "build/libraries").rglob("*.c"):
        if "ARM7" not in p.parts:
            seen.setdefault(p.stem, []).append(p)
    return {k: v[0] for k, v in seen.items() if len(v) == 1}


def member_funcs(archive):
    out = {}
    for obj in SRC.elf.read_objects(archive):
        lib = SRC.am.Library([])
        lib.add(obj)
        stem = obj.member.replace("\\", "/").rsplit("/", 1)[-1]
        out[stem] = {f.name: (f.mode, SRC.S.selfmask(f.mode, f.body)) for f in lib.funcs}
    return out


def check(out_tsv, word, headers, work):
    import sdk41_src_edits as E
    variant = next(v for v, ws in E.WORDS.items() if word in ws)
    inc = {"41": None, "40": COLL / T40 / "NitroSDK/include", "42": COLL / T42 / "NitroSDK/include"}[headers]
    if inc is None:
        inc = SETS / f"NitroSDK_4_1_{word}" / "include"
        if not inc.is_dir():
            sys.exit(f"{inc} is not there: run build first")
    trees = {T40: COLL / T40 / "NitroSDK", T42: COLL / T42 / "NitroSDK"}
    src_of = {t: sources(t) for t in trees}
    # one overlay per (tree, form): the header set, and the sources that are not the tree's own text
    ov = {}
    for key in ((T40, "s"), (T40, "l"), (T42, "l")):
        d = work / f"hdr{headers}_{word}_{'40' if key[0] == T40 else '42'}{key[1]}"
        if d.exists():
            shutil.rmtree(d)
        shutil.copytree(inc, d / "include")
        ov[key] = d
    edits = {**E.EDITS, **E.VARIANTS.get(variant, {})}
    built = {}  # stem -> (tree, source path in the overlay)
    for rel, (tname, ed, _why) in edits.items():
        text = (trees[tname] / rel).read_bytes().decode("latin-1").replace("\r\n", "\n")
        for old, new in ed:
            if text.count(old) != 1:
                sys.exit(f"{rel}: an edit does not apply")
            text = text.replace(old, new)
        built[Path(rel).stem] = (tname, rel, text)
    for rel, (tname, _why) in E.PLAIN.items():
        built[Path(rel).stem] = (tname, rel, (trees[tname] / rel).read_bytes().decode("latin-1").replace("\r\n", "\n"))
    import sdk41_longform

    def longform(tname, rel, text):
        text, _n = sdk41_longform.longform(text)
        dst = ov[(tname, "l")] / rel
        dst.parent.mkdir(parents=True, exist_ok=True)
        dst.write_bytes(text.replace("\n", "\r\n").encode("latin-1"))
        return dst

    jobs, rows = [], []
    done_lf = {}
    for archive, member, status, taken in set_objects(word):
        stem = member[:-2] if member.endswith(".o") else member
        thumb = archive.endswith(".thumb.a")
        if status == "built from source":
            cand = [s for s in built if s.startswith(stem)] if stem not in built else [stem]
        else:
            tname = T40 if taken == "4.0" else T42
            cand = [stem] if stem in src_of[tname] else [s for s in src_of[tname] if len(stem) >= 15 and s.startswith(stem)]
        if len(cand) != 1:
            rows.append((archive, member, status, taken, "", "no C source", "", "", "", ""))
            continue
        s = cand[0]
        if status == "built from source":
            tname, rel, text = built[s]
            key = (tname, "l")
            if (tname, rel) not in done_lf:
                done_lf[(tname, rel)] = longform(tname, rel, text)
            src = done_lf[(tname, rel)]
        elif taken == "4.0":
            tname, key = T40, (T40, "s")
            src = src_of[T40][s]
        else:
            tname, key = T42, (T42, "l")
            rel = src_of[T42][s].relative_to(trees[T42]).as_posix()
            if (tname, rel) not in done_lf:
                done_lf[(tname, rel)] = longform(tname, rel, src_of[T42][s].read_bytes().decode("latin-1").replace("\r\n", "\n"))
            src = done_lf[(tname, rel)]
        jobs.append((archive, member, status, taken, tname, key, src, thumb))

    refs = {a: member_funcs(SETS / f"NitroSDK_4_1_{word}" / "lib/ARM9-TS/Rom" / a) for a in {j[0] for j in jobs}}

    def run(j):
        archive, member, status, taken, tname, key, src, thumb = j
        o, msg = SRC.compile_one(src, trees[tname], E.SET_BUILD, thumb, SRC.TREES[tname][1],
                                 work / f"hdr{headers}_{word}_obj" / archive / (Path(member).stem + ".o"), overlay=ov[key])
        base = (archive, member, status, taken, f"{'4.0' if tname == T40 else '4.2'} source{'' if key[1] == 's' else ', long form'}")
        ref = refs[archive].get(member) or refs[archive].get(member + ".o") or next((v for k, v in refs[archive].items() if k.startswith(member)), None)
        if o is None:
            return (*base, "did not compile", "", "", "", msg[-400:].replace("\n", " | "))
        if ref is None:
            return (*base, "no member", "", "", "", "")
        same, other, only_o, only_r = SRC.compare(SRC.funcs(o), ref)
        exact = not other and not only_o and not only_r
        return (*base, "same" if exact else "differs", len(same), len(other), len(only_o) + len(only_r),
                "; ".join(other + [f"only ours {n}" for n in only_o] + [f"only the set's {n}" for n in only_r]))

    with concurrent.futures.ThreadPoolExecutor(16) as ex:
        rows += list(ex.map(run, jobs))
    rows.sort()
    out_tsv.parent.mkdir(parents=True, exist_ok=True)
    with open(out_tsv, "w", encoding="utf-8", newline="") as f:
        w = csv.writer(f, delimiter="\t", lineterminator="\n")
        w.writerow(["archive", "object", "status_in_set", "taken_from", "compiled_from", "verdict", "functions_same", "functions_other_bytes", "unpaired", "detail"])
        w.writerows(rows)
    tally = {}
    for r in rows:
        tally[r[5]] = tally.get(r[5], 0) + 1
    print(f"headers {headers}, set {word}: {len(rows)} objects: " + ", ".join(f"{k} {n}" for k, n in sorted(tally.items())))
    for r in rows:
        if r[5] in ("differs", "did not compile", "no member"):
            print(f"  {r[0]:<18} {r[1]:<22} {r[3]:<6} {r[5]}: {r[9][:230]}")
    print(f"wrote {out_tsv}")


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("command", choices=["build", "check"])
    ap.add_argument("out", type=Path, nargs="?")
    ap.add_argument("--word", default="30003")
    ap.add_argument("--headers", default="41", choices=["41", "40", "42"])
    ap.add_argument("--work", type=Path, default=COLL / "fleet41/_src41")
    a = ap.parse_args()
    if a.command == "build":
        build(a.word)
    else:
        if a.out is None:
            sys.exit("check: name the table to write")
        check(a.out, a.word, a.headers, a.work.resolve())


if __name__ == "__main__":
    main()
