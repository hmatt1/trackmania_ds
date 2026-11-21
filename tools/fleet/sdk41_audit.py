#!/usr/bin/env python3
"""SDK 4.1: audit of the names a matcher run gave, and of what it left unnamed inside SDK objects. Read-only.

    python tools/fleet/sdk41_audit.py <fleet41 results folder of the run> <groups.tsv> <folder sdk41_eval.py wrote> <out folder> [variant+rep, default E1]

sdk41_gaps.py counts a function only when the matcher names it. This looks at what that misses:

  order_bad.tsv      ORDER. The linker keeps an object's functions in the object's order. Per placed object, the
                     named functions by address must follow the order of the set's object. A pair out of order
                     is a wrong name, or an object the ROM holds in another form.
  pointer_short.tsv  Names of under 32 bytes that rest on a pointer from a sure function: whether the set holds
                     the bytes under that one name or under several.
  long_unnamed.tsv   Functions of 32 bytes or more (as dsd cuts them) inside the span of a placed SDK object that
                     got no name. Each is compared with every function of the same-named object in every SDK
                     folder of NitroSDK_collection and in every recreated set, at the address, with that
                     function's length: the set's own bytes (a name was possible), another folder's bytes, or
                     no folder's.
  audit_sets.tsv     per set: ROMs, clean by sdk41_gaps.py's count, and of those the ROMs with a long unnamed
                     function that is not the set's.

Limit: "no folder holds these bytes" also comes out when dsd cuts one assembly routine into several functions.
"""
import collections
import csv
import re
import sys
import tomllib
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import sdk41_test as T  # noqa: E402
import select_mw as S  # noqa: E402

am = S.am
COLL = fleet.ROOT.parent
SETS = COLL / "NitroSDK_41_recreated"
GAMES = COLL / "fleet41"
FN = re.compile(r"^(\S+) kind:function\((\w+),size=0x([0-9a-f]+)[^)]*\) addr:0x([0-9a-f]+)")
SHORT = 32
_lay, _names, _pool, _mods = {}, {}, {}, {}


def rom_dir(root):
    return root / "lib" / "ARM9-TS" / "Rom"


def folders():
    """{label: lib/ARM9-TS/Rom} of every SDK folder held and every recreated set"""
    out = {}
    for d in sorted((COLL / "NitroSDK_collection").iterdir()):
        if rom_dir(d).is_dir():
            out[d.name.replace("NitroSDK_", "")] = rom_dir(d)
    for d in sorted(SETS.iterdir()):
        if rom_dir(d).is_dir():
            out["set " + d.name.replace("NitroSDK_4_1_", "")] = rom_dir(d)
    return out


def layout(group, arch):
    if (group, arch) not in _lay:
        p = rom_dir(SETS / group) / arch
        _lay[(group, arch)] = T.layout_file(p) if p.exists() else {}
    return _lay[(group, arch)]


def member(group, obj):
    """the functions of 'libX.a(member.o)' or 'crt0.o' in a set: [(section, offset, size, name, mode, body, ok)]"""
    arch, _, mem = obj.partition("(")
    lay = layout(group, arch)
    return [f for v in lay.values() for f in v] if arch == "crt0.o" else lay.get(mem.rstrip(")"), [])


def set_names(group):
    """{(mode, body): {names}} over the archives of a set that a retail ROM links"""
    if group not in _names:
        d = collections.defaultdict(set)
        for p in sorted(rom_dir(SETS / group).glob("lib*.a")):
            if any(t in p.name for t in ("_TS", "CALLTRACE", "FUNCTIONCOST")):
                continue
            for fs in T.layout_file(p).values():
                for _, _, _, n, m, b, _ in fs:
                    d[(m, b)].add(n)
        _names[group] = d
    return _names[group]


def pool(obj, where):
    """[(folder, name, mode, body)] of the same-named object, ARM and Thumb, in every folder"""
    arch, _, mem = obj.partition("(")
    lib, mem = ("crt0", "") if arch == "crt0.o" else (arch.replace(".thumb", "").removesuffix(".a"), mem.rstrip(")"))
    if (lib, mem) not in _pool:
        out = []
        for label, root in where.items():
            for p in ([root / "crt0.o"] if lib == "crt0" else [root / f"{lib}.a", root / f"{lib}.thumb.a"]):
                if not p.exists():
                    continue
                lay = T.layout_file(p)
                for _, _, _, n, m, b, _ in ([f for v in lay.values() for f in v] if lib == "crt0" else lay.get(mem, ())):
                    out.append((label, n, m, b))
        _pool[(lib, mem)] = out
    return _pool[(lib, mem)]


class Mod:
    def __init__(self, base, code):
        self.base, self.code = base, code


def module(slug, name):
    if (slug, name) not in _mods:
        ex = GAMES / slug / "extract"
        m = None
        if name.startswith("ov"):
            for block in re.split(r"(?m)^  - ", (ex / "arm9_overlays" / "overlays.yaml").read_text())[1:]:
                if f"ov{am.yaml_int(block, 'id'):03d}" == name:
                    m = Mod(am.yaml_int(block, "base_address"), (ex / "arm9_overlays" / re.search(r"file_name:\s*(\S+)", block)[1]).read_bytes())
        else:
            stem = "arm9" if name == "main" else name
            m = Mod(am.yaml_int((ex / "arm9" / f"{stem}.yaml").read_text(), "base_address"), (ex / "arm9" / f"{stem}.bin").read_bytes())
        _mods[(slug, name)] = m
    return _mods[(slug, name)]


def who(slug, modname, addr, obj, where):
    """{function name: [folders]} of the functions of the object whose bytes are at addr"""
    m = module(slug, modname)
    got, memo = collections.defaultdict(list), {}
    if m is None:
        return got
    for label, n, mode, b in pool(obj, where):
        k = (mode, len(b))
        if k not in memo:
            memo[k] = S.rom_body(m, addr, mode, len(b))
        if memo[k] == b:
            got[n].append(label)
    return got


def short(fs):
    sets, rel = [f for f in fs if f.startswith("set ")], [f for f in fs if not f.startswith("set ")]
    return " ".join(x for x in ((f"{rel[0]}..{rel[-1]} ({len(rel)})" if len(rel) > 2 else " ".join(rel)), (f"{len(sets)} sets" if sets else "")) if x)


def dsd_funcs(slug, modname, memo):
    if modname not in memo:
        a = GAMES / slug / "dsd-config" / "arm9"
        p = a / "symbols.txt" if modname == "main" else (a / modname / "symbols.txt" if modname in ("itcm", "dtcm") else a / "overlays" / modname / "symbols.txt")
        memo[modname] = sorted((int(m[4], 16), int(m[3], 16), m[2]) for m in map(FN.match, p.read_text(encoding="latin-1").splitlines() if p.exists() else []) if m)
    return memo[modname]


def main():
    res, groups_tsv, ev, out = (Path(a) for a in sys.argv[1:5])
    key = sys.argv[5] if len(sys.argv) > 5 else "E1"
    out.mkdir(parents=True, exist_ok=True)
    grp = {l.split("\t")[0]: l.rstrip("\n").split("\t")[3] for l in groups_tsv.read_text(encoding="utf-8").splitlines()[1:]}
    clean = {}
    with open(ev / "eval_roms.tsv", encoding="utf-8") as f:
        for r in csv.DictReader(f, delimiter="\t"):
            if r.get("sdk_functions_named"):
                clean[r["slug"]] = not int(r["derived"] or 0) and not int(r["placed_not_exact"] or 0)
    where = folders()
    order_bad, ptr_rows, long_rows = [], [], []
    pairs = 0
    for slug, group in sorted(grp.items()):
        p = res / slug / key / "automatcher_log.toml"
        if not p.exists():
            continue
        log = tomllib.load(open(p, "rb"))
        named, per_obj = set(), collections.defaultdict(list)
        for c in log["candidate"]:
            obj = c["objs"][0] if c.get("objs") else ""
            if c["band"] != "sure" or c.get("mode") == "data":
                continue
            named.add((c["module"], c["addr"] & ~1))
            if "src/vendor/NitroSDK/" in obj and c.get("why") != "known":
                per_obj[obj.rsplit("/", 1)[1]].append(c)
        own = "set " + group.replace("NitroSDK_4_1_", "")
        for obj, cs in per_obj.items():
            fs = member(group, obj)
            pos, body = {}, {}
            for g, o, _, n, m, b, _ in fs:
                pos.setdefault(n, (g, o))
                body.setdefault(n, (m, b))
            by = collections.defaultdict(list)
            for c in cs:
                if c["name"] in pos:
                    by[(c["module"], pos[c["name"]][0])].append((c["addr"] & ~1, pos[c["name"]][1], c))
            for (mod, _), xs in by.items():
                xs.sort(key=lambda x: x[0])
                for a, b in zip(xs, xs[1:]):
                    pairs += 1
                    if a[1] < b[1]:
                        continue
                    row = [slug, group, obj, mod]
                    for x in (a, b):
                        got = who(slug, mod, x[0], obj, where)
                        row += [x[2]["name"], f"0x{x[0]:08x}", x[2]["why"], x[2].get("evidence"),
                                "; ".join(f"{n} as in {short(sorted(v))}" for n, v in sorted(got.items())) or "in no folder"]
                    order_bad.append(row)
            for c in cs:
                if c["why"] == "pointer" and c["size"] < SHORT:
                    k = body.get(c["name"])
                    n = len(set_names(group)[k]) if k else 0
                    reading = "derived" if c.get("evidence") == "derived" else ("not looked up" if not k else "bytes under one name" if n == 1 else "bytes under several names")
                    ptr_rows.append([slug, group, obj, c["name"], f"0x{c['addr']:08x}", c["size"], c.get("evidence"), reading, n or ""])
        memo = {}
        for x in log.get("placement", []):
            if x.get("lib") != "NitroSDK":
                continue
            obj = x["object"].rsplit("/", 1)[1]
            for a, z, mode in dsd_funcs(slug, x["module"], memo):
                if not (x["start"] <= a < x["end"]) or (x["module"], a & ~1) in named or z < SHORT:
                    continue
                got = who(slug, x["module"], a, obj, where)
                fs = sorted({f for v in got.values() for f in v})
                reading = "no folder holds these bytes" if not got else "the set's own bytes" if own in fs else "another folder's bytes"
                long_rows.append([slug, group, "clean" if clean.get(slug) else "not clean", obj, x["exact"], x["module"], f"0x{a:08x}", z, mode, reading,
                                  " ".join(sorted(got)), short(fs)])

    def write(name, head, rows):
        with open(out / name, "w", encoding="utf-8", newline="") as f:
            w = csv.writer(f, delimiter="\t", lineterminator="\n")
            w.writerow(head)
            w.writerows(rows)

    write("order_bad.tsv", ["slug", "set", "object", "module", "first", "addr", "why", "evidence", "bytes_are", "second", "addr2", "why2", "evidence2", "bytes_are2"], order_bad)
    write("pointer_short.tsv", ["slug", "set", "object", "function", "addr", "size", "evidence", "reading", "names_with_these_bytes"], ptr_rows)
    write("long_unnamed.tsv", ["slug", "set", "rom_by_gaps", "object", "placed_exact", "module", "addr", "size", "mode", "reading", "function", "folders"], long_rows)
    not_set = {r[0] for r in long_rows if r[9] != "the set's own bytes"}
    any_long = {r[0] for r in long_rows}
    per = collections.defaultdict(list)
    for slug in clean:
        per[grp[slug]].append(slug)
    kind = lambda g: "rebuilt by a developer" if "_asm-s" in g else "Nintendo's build"
    rows = []
    for label, sl in [*sorted(per.items()), *((k, [s for s in clean if kind(grp[s]) == k]) for k in ("Nintendo's build", "rebuilt by a developer")), ("all", list(clean))]:
        c = [s for s in sl if clean[s]]
        rows.append([label, len(sl), len(c), sum(s in any_long for s in c), sum(s in not_set for s in c), len(c) - sum(s in not_set for s in c)])
    write("audit_sets.tsv", ["set", "roms", "clean_by_gaps", "of_them_with_a_long_unnamed_function", "of_them_with_one_not_the_sets", "clean_after_audit"], rows)
    print(f"order: {pairs} neighbour pairs, {len(order_bad)} out of order in {len({r[0] for r in order_bad})} ROMs")
    print("pointer-only short names:", len(ptr_rows), dict(collections.Counter(r[7] for r in ptr_rows)))
    print(f"long unnamed: {len(long_rows)} in {len(any_long)} ROMs", dict(collections.Counter((r[2], r[9]) for r in long_rows)))
    for r in rows[-3:]:
        print("  ", *r)
    print("tables in", out)


if __name__ == "__main__":
    main()
