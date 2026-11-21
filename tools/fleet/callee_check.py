#!/usr/bin/env python3
"""An independent byte check of the AM's sure names: does a named function call what the library function
calls? Read-only; does not run the matcher.

  python tools/fleet/callee_check.py <game folder> <manifest name> <automatcher_log.toml> <out.tsv> [nitro arm9 cfg]

The matcher compares code with call targets masked, so "push; bl; bl; pop" matches any function that makes
two calls. This check looks at where the calls go. For every sure function name in the log whose library
function has call relocations to functions some loaded library defines, each ROM call target (through a
linker thunk) is classed:
  exact     the bytes at the target are the callee's library code (any build), by the matcher's masking
  named     not its bytes, but the log names the target as the callee (sure). Not independent evidence:
            the `call` rule gives the target that name because of this very caller
  other     the log names the target as something else (sure)
  unnamed   neither
A row per named function: rule, callees, counts per class, verdict = "all exact" | "some exact" |
"none exact" ; with a nitro config the nitro name and whether it agrees.
"""
import collections, csv, os, re, struct, sys, tomllib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S
am, elf, manifest = S.am, S.elf, S.manifest


def thunk_target(m, a):  # auto_matcher.py thunk_target
    off = a - m.base
    if off < 0 or off + 12 > len(m.code) or a & 3:
        return None
    w0, w1, w2 = struct.unpack_from("<III", m.code, off)
    if w0 == 0x46C04778 and w1 == 0xE51FF004:
        return w2 & ~3
    if w0 == 0xE59FC000 and w1 == 0xE12FFF1C:
        return w2 & ~1
    return None


def nitro_names(cfg):
    line = re.compile(r'^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-fA-F]+)')
    gt = {}
    for p in cfg.rglob("symbols.txt"):
        rel = p.relative_to(cfg).parts
        mod = "main" if len(rel) == 1 else rel[1] if rel[0] == "overlays" else rel[0]
        for ln in p.read_text().splitlines():
            x = line.match(ln)
            if x and x.group(2) == "function":
                if not re.match(r"^(func|data)_(ov\d+_)?[0-9a-fA-F]{8}$", x.group(1)):  # nitro has not named it
                    gt[(mod, int(x.group(4), 16) & ~1)] = re.sub(r"_[0-9a-f]{8}$", "", x.group(1))
    return gt


def main():
    game, man, log_path, out = Path(sys.argv[1]), sys.argv[2], sys.argv[3], sys.argv[4]
    gt = nitro_names(Path(sys.argv[5])) if len(sys.argv) > 5 else None
    am.ROOT = game
    data = manifest.load(game / man)
    mods = {m.name: m for m in am.load_modules(data)}
    lib = am.Library([d for ds in manifest.prebuilt_dirs(data, game).values() for d in ds])
    log = tomllib.load(open(log_path, "rb"))
    sure = {(c["module"], c["addr"]): c for c in log.get("candidate", []) if c["band"] == "sure" and c["mode"] != "data"}
    by_label = {}
    for f in lib.funcs:
        by_label[(Path(f.obj.label.split("(")[0]).name + "(" + f.obj.label.partition("(")[2], f.key)] = f

    def body_at(m, a, f):
        n = len(f.code)
        code = m.code[a - m.base:a - m.base + n]
        if len(code) != n:
            return False
        refs = am.thumb_pool_refs(code, a & 3) if f.mode == "thumb" else am.arm_pool_refs(code)
        return S.selfmask(f.mode, am.normalize(f.mode, code, (), refs)) == S.selfmask(f.mode, f.body)

    def module_of(t, prefer):
        if mods[prefer].contains(t):
            return prefer
        return next((m.name for m in mods.values() if m.kind in ("main", "itcm") and m.contains(t)), None)

    rows = []
    for (mn, a), c in sorted(sure.items()):
        if not c["objs"] or c["why"] == "known":
            continue
        lab = c["objs"][0]
        f = by_label.get((Path(lab.split("(")[0]).name + "(" + lab.partition("(")[2], c["key"]))
        if f is None or mn not in mods:
            continue
        m = mods[mn]
        own = body_at(m, a, f)
        cls = collections.Counter()
        detail = []
        for off, r in f.relocs:
            if r.type not in elf.BRANCH_RELOCS:
                continue
            tk = am.sym_key(f.obj, r.symbol)
            if tk not in lib.by_key or tk == c["key"]:
                continue
            t = am.branch_target(m, a + off, f.mode)
            if t is None:
                continue
            if f.mode == "thumb" or (am.rom_word(m, a + off) or 0) >> 28 == 0xF:
                pass
            tm = module_of(t & ~1, mn)
            if tm is None:
                continue  # another overlay: not resolved here
            t &= ~1
            v = thunk_target(mods[tm], t)
            if v is not None and module_of(v, tm):
                tm2 = module_of(v, tm)
                if not any(body_at(mods[tm], t, x) for x in lib.by_key[tk]):
                    tm, t = tm2, v
            there = sure.get((tm, t))
            if any(body_at(mods[tm], t, x) for x in lib.by_key[tk]):
                k = "exact"
            elif there and there["key"] == tk:
                k = "named"
            elif there:
                k = "other"
            else:
                k = "unnamed"
            cls[k] += 1
            if k != "exact":
                detail.append(f"{tk}@{t:#x}:{k}" + (f"({there['key']})" if k == "other" else ""))
        n = sum(cls.values())
        verdict = "no callee" if not n else "all exact" if cls["exact"] == n else "some exact" if cls["exact"] else "none exact"
        row = dict(module=mn, addr=f"{a:#010x}", name=c["key"], why=c["why"], size=f"{c['size']:#x}", object=os.path.basename(lab),
                   own_bytes=own, callees=n, exact=cls["exact"], named=cls["named"], other=cls["other"],
                   unnamed=cls["unnamed"], verdict=verdict, not_exact=" ".join(detail))
        if gt is not None:
            g = gt.get((mn, a))
            mine = c["key"].split(":")[-1]
            row["nitro"] = g or ""
            row["agrees"] = "" if g is None or re.match(r"^func_", g) else str(g == mine or g == c["name"])
        rows.append(row)
    with open(out, "w", encoding="utf-8", newline="") as f:
        w = csv.DictWriter(f, fieldnames=list(rows[0]), delimiter="\t")
        w.writeheader()
        w.writerows(rows)
    tab = collections.Counter((r["why"], r["verdict"]) for r in rows)
    for why in sorted({r["why"] for r in rows}):
        print(f"  {why:<9} " + "  ".join(f"{v}: {tab[(why, v)]}" for v in ("no callee", "all exact", "some exact", "none exact")))


main()
