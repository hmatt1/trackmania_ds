#!/usr/bin/env python3
"""Apply the auto matcher's sure candidates (and the interactive matcher's picks) to dsd-config.

    python3 tools/bootstrap/apply_matches.py            dry run: print the plan, change nothing
    python3 tools/bootstrap/apply_matches.py --write    write it (a backup goes to build/apply_backup/)
    python3 tools/bootstrap/apply_matches.py --revert   put the files of the last --write back
    --partial   with either of the first two: also mark as `complete` a library object the game uses only part
                of (its other functions were removed by the game's linker). Only for a project that links
                without -nodead: the build then keeps exactly the named functions (tools/bootstrap/lcf_keep.py).

What it changes:
  symbols.txt   renames dsd's default names (func_..., data_...) at the address of each sure
                candidate; adds data symbols dsd did not have; adds, as a label, every other global
                name the library object has at a named function's address (its callers may use that
                one); puts `// alternatives: a, b` on lines
                that have plausible candidates only. Names someone chose are never changed: a
                conflict is listed instead. Lines are found by address, never by name.
  delinks.txt   one unit per sure placed object (`complete` when all of it is placed), unless it
                overlaps a unit that is already there.
  build/matched_link.toml   the matched objects, for linking against the prebuilt archives.
It refuses to run when a symbols.txt changed since the auto matcher read it (--force overrides),
writes each file atomically, and rejects duplicate names.
"""

import bisect
import collections
import datetime
import hashlib
import os
import re
import shutil
import sys
import tomllib

import extract_member
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.dont_write_bytecode = True
from filetypes import elf, manifest  # noqa: E402
from filetypes.toml import Hex, table  # noqa: E402

DEFAULT_NAME = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$")
LINE_ADDR = re.compile(r"\baddr:(0x[0-9a-fA-F]+)")
ALT_MAX = 5


def module_files(cfg):
    """{module name: (symbols path, delinks path)} from dsd-config/arm9/config.yaml."""
    text = cfg.read_text()
    out = {}
    m = re.search(r"(?ms)^main_module:.*?^\s+delinks:\s*(\S+).*?^\s+symbols:\s*(\S+)", text)
    out["main"] = (cfg.parent / m[2], cfg.parent / m[1])
    for block in re.split(r"(?m)^  - ", text)[1:]:
        name = re.search(r"(?m)^\s*name:\s*(\S+)", block)
        sym = re.search(r"(?m)^\s+symbols:\s*(\S+)", block)
        dl = re.search(r"(?m)^\s+delinks:\s*(\S+)", block)
        if name and sym and dl:
            out[name[1]] = (cfg.parent / sym[1], cfg.parent / dl[1])
    return out


SHARED_NAMES = set()  # object names that more than one library of the log has; set by main()


def shared_names(log):
    libs = collections.defaultdict(set)
    for p in log.get("placement", []):
        if p["band"] == "sure":
            member, _, nth = p["member"].partition("#")
            libs[f"{member[:-2] if member.endswith('.o') else member.removesuffix('.')}{'-' + nth if nth else ''}"].add((p.get("lib"), p["library"]))
    return {n for n, s in libs.items() if len(s) > 1}


def unit_path(p):
    """lib/<manifest library>/<archive>/<member>.o of a placement. The second member of one name in an archive
    (os_x.o#2) keeps its number (os_x-2.o; dsd strips a trailing .2 or _2 in objects.txt): it is another object.
    Members cut to 16 characters get their .o back."""
    member, _, nth = p["member"].partition("#")
    stem = member[:-2] if member.endswith(".o") else member.removesuffix(".")  # a name cut at 16 characters may end in "."
    name = f"{stem}{'-' + nth if nth else ''}"
    if name in SHARED_NAMES:  # two libraries have one: the linker and dsd want every object name once
        name = f"{p['library']}-{name}"
    return f"lib/{p.get('lib', 'NitroSDK')}/{p['library']}/{name}.o"


partial = False  # --partial: also link partly used library objects from their archives (needs a link without -nodead)


def plan(log, files, picks):
    """The changes, as {path: new text}, plus a report of what was done and what was not."""
    cands = log.get("candidate", [])
    by_addr = collections.defaultdict(list)
    for c in cands:
        by_addr[(c["module"], c["addr"])].append(c)
    chosen = {}  # (module, addr) -> candidate
    for k, group in by_addr.items():
        sure = [c for c in group if c["band"] == "sure"]
        if len(sure) == 1:
            chosen[k] = sure[0]
    for p in picks:  # the interactive matcher's decisions win
        k = (p["module"], p["addr"])
        if p["action"] == "pick":
            hit = [c for c in by_addr.get(k, []) if c["key"] == p["key"]]
            if hit:
                chosen[k] = hit[0]
        elif p["action"] == "reject":
            chosen.pop(k, None)
            by_addr[k] = [c for c in by_addr.get(k, []) if c["key"] != p.get("key", c["key"])]
    report = collections.defaultdict(list)

    # names, with static ones made unique by their object
    want = collections.defaultdict(list)
    for k, c in chosen.items():
        want[c["name"]].append((k, c))
    final = {}
    for name, lst in want.items():
        if len(lst) == 1:
            final[lst[0][0]] = name
            continue
        statics = [x for x in lst if ":" in x[1]["key"]]
        if len(statics) == len(lst):
            for k, c in lst:
                final[k] = f"{name}__{c['key'].split(':')[0].rsplit('.', 1)[0]}"
        else:
            report["duplicate name, not applied"].append(f"{name} at " + ", ".join(f"{k[0]}:0x{k[1]:08x}" for k, _ in lst))

    archives = {}

    def lib_object(archive, member, obj=""):
        """The library object a candidate or placement names (objs[0] is "<archive>(<member>)" or a plain .o)."""
        if archive not in archives:
            archives[archive] = {o.member: o for o in elf.read_objects(ROOT / archive)} if archive else {}
        return archives[archive].get(member) or (next(iter(elf.read_objects(ROOT / obj.split("(")[0])), None) if obj else None)

    def second_names(c):
        """The other global names the library gives the place of candidate c: an object can define several
        symbols at one address (FP_fastI's _d_add.o: _d_add, with the size, and _dadd, which is the name the
        callers use). The matcher knows the sized one only."""
        if not c.get("objs") or c["mode"] not in ("arm", "thumb"):
            return []
        archive, _, member = c["objs"][0].partition("(")
        o = lib_object(archive if member else "", member.rstrip(")"), c["objs"][0])
        if o is None:
            return []
        own = [s for s in o.symbols if s.name == c["name"] and s.bind in (1, 2) and 0 < s.shndx < len(o.sections)]
        if len(own) != 1:
            return []
        return sorted({s.name for s in o.symbols if s.bind in (1, 2) and s.shndx == own[0].shndx and s.value == own[0].value
                       and s.name and s.name != c["name"] and s.name[0] not in "$.@"})

    out = {}
    alias_names = set()
    for mod, (sym_path, _) in files.items():
        if not sym_path.exists():
            continue
        lines = sym_path.read_text(encoding="latin-1").splitlines()
        names_used = {ln.split()[0] for ln in lines if ln.strip()}
        at = collections.defaultdict(list)
        for i, ln in enumerate(lines):
            m = LINE_ADDR.search(ln)
            if m:
                at[int(m[1], 0)].append(i)
        changed = False
        for (m, addr), name in sorted(final.items()):
            if m != mod:
                continue
            c = chosen[(m, addr)]
            code = c["mode"] in ("arm", "thumb")
            idx = [i for i in at.get(addr, []) if ("kind:function" in lines[i]) == code]
            if not idx:
                if code:
                    report["no dsd function at the address"].append(f"{mod}:0x{addr:08x} {name}")
                    continue
                if name in names_used:
                    report["name already used"].append(f"{mod}:0x{addr:08x} {name}")
                    continue
                kind = "bss" if c["mode"] == "bss" else "data(any)"
                lines.append(f"{name} kind:{kind} addr:0x{addr:08x}")
                names_used.add(name)
                report["data added"].append(name)
                changed = True
                continue
            i = idx[0]
            old = lines[i].split()[0]
            if old == name:
                continue
            if not DEFAULT_NAME.match(old):
                report["kept a chosen name"].append(f"{mod}:0x{addr:08x} {old} (matcher: {name})")
                continue
            if name in names_used:
                report["name already used"].append(f"{mod}:0x{addr:08x} {name}")
                continue
            lines[i] = name + lines[i][len(old):]
            names_used.discard(old)
            names_used.add(name)
            report["renamed"].append(f"{old} -> {name}")
            changed = True
        for p in picks:  # names the user tagged in the interactive matcher replace any earlier comment
            if p["action"] == "alternatives" and p["module"] == mod and at.get(p["addr"]):
                i = at[p["addr"]][0]
                lines[i] = lines[i].split(" // alternatives:")[0] + " // alternatives: " + ", ".join(p["names"])
                report["alternatives noted"].append(f"{mod}:0x{p['addr']:08x}")
                changed = True
        for (m, addr), group in by_addr.items():
            if m != mod or (m, addr) in chosen:
                continue
            alts = [c["name"] for c in group if c["band"] == "plausible"][:ALT_MAX]
            idx = at.get(addr, [])
            if alts and idx and "//" not in lines[idx[0]]:
                lines[idx[0]] += " // alternatives: " + ", ".join(alts)
                report["alternatives noted"].append(f"{mod}:0x{addr:08x}")
                changed = True
        # second names: a global label at the function's address, which dsd writes into the delinked object as
        # the library has it (a symbol without type or size). Added last, from the bottom, so that the line
        # numbers above stay right.
        extra = []
        for (m, addr), c in chosen.items():
            if m != mod or c["mode"] not in ("arm", "thumb"):
                continue
            idx = [i for i in at.get(addr, []) if "kind:function" in lines[i]]
            if not idx or lines[idx[0]].split()[0] != final.get((m, addr)):
                continue  # the function does not carry the matcher's name: its second names are not known to be right
            for name in second_names(c):
                if name in names_used:
                    if not any(lines[i].split()[0] == name for i in at.get(addr, [])):
                        report["second name already used elsewhere"].append(f"{mod}:0x{addr:08x} {name}")
                    continue
                extra.append((idx[0], f"{name} kind:label({c['mode']}) addr:0x{addr:08x}"))
                names_used.add(name)
                alias_names.add(name)
                report["second names added"].append(f"{name} = {final[(m, addr)]}")
        for i, line in sorted(extra, reverse=True):
            lines.insert(i + 1, line)
            changed = True
        if changed:
            out[sym_path] = "\n".join(lines) + "\n"

    # delinks: one unit per sure placed object
    units = collections.defaultdict(lambda: collections.defaultdict(list))  # module -> unit path -> [(section, start, end)]
    member_of = {}
    for p in log.get("placement", []):
        if p["band"] != "sure":
            continue
        path = unit_path(p)
        secs = units[p["module"]][path]
        if not any(s[0] == p["section"] for s in secs):
            secs.append((p["section"], p["start"], p["end"]))
            member_of[(p["module"], path)] = p
    # an object linked from its archive needs every name it references in the build: the game's symbols after
    # these renames (an inner entry such as _d_sub.o's __dsub_start, or an unnamed variable, is not there)
    defined = {c["name"] for c in chosen.values()} | alias_names
    for sym_path, _ in files.values():
        if sym_path.exists():
            defined |= {ln.split()[0] for ln in sym_path.read_text(encoding="latin-1").splitlines() if ln.strip()}
    def missing_names(p, kept=None):
        """kept: the names of the functions the ROM has of the object, when it does not have all (the linker
        removes the others, and what only they refer to need not exist)."""
        o = lib_object(p["archive"], p["member"], p["object"])
        if o is None:
            return ["(object not readable)"]
        live = None if kept is None else {s.shndx for s in o.symbols if s.name in kept and 0 < s.shndx < len(o.sections)}
        used = {r.symbol.name for sh, rs in o.relocs.items() for r in rs if r.symbol.shndx == 0 and r.symbol.name
                and (live is None or sh in live)}
        # an inner entry (_u32_div_f.o's _u32_div_not_0_f) is only a .L_ label in the game's code: asm that calls it
        # would be linked to the wrong place once the object comes from the archive
        inner = {sm.name for sm in o.symbols if sm.bind in (1, 2) and sm.type != elf.STT_FUNC and 0 < sm.shndx < len(o.sections)
                 and o.sections[sm.shndx].flags & elf.SHF_EXECINSTR and not sm.name.startswith("$")}
        return sorted(used - defined) + sorted(f"inner entry {n}" for n in inner)

    placed_funcs = collections.Counter((c["module"], c["objs"][0].split("(")[-1].rstrip(")")) for c in chosen.values() if c["objs"])
    placed_at = collections.defaultdict(dict)  # (module, member) -> {address: name} of the functions named there
    lib_size = {}                              # (module, address) -> the size the library function has
    for (m_, a_), c in chosen.items():
        if c["objs"] and c["mode"] in ("arm", "thumb"):
            placed_at[(m_, c["objs"][0].split("(")[-1].rstrip(")"))][a_] = c["name"]
            lib_size[(m_, a_)] = c["size"] if ":" not in c["key"] else -9  # a static function: see `filled` below
    link = []
    for mod, by_path in units.items():
        if mod not in files or not files[mod][1].exists():
            continue
        dl_path = files[mod][1]
        text = dl_path.read_text()
        head, _, rest = text.partition("\n\n")
        mod_secs = {ln.split()[0]: ln for ln in head.splitlines() if ln.strip()}
        taken = [(int(a, 16), int(b, 16)) for a, b in re.findall(r"start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", rest)]
        new = []
        # The linker keeps one object order in every section: order the units by .text, and per
        # other section keep only the longest run that agrees with it (a disagreeing data
        # placement is wrong, and dsd refuses the cycle it makes). Data-only units are left out.
        coded = {p: s for p, s in by_path.items() if any(x[0] == ".text" for x in s)}
        # shortcut: units carry .text only; data ranges from the matcher overrun dsd's symbol sizes
        # (a symbol runs to the next one), which dsd delink rejects. Data names still go to symbols.txt.
        for p in coded:
            coded[p] = [x for x in coded[p] if x[0] == ".text"]
        for p in set(by_path) - set(coded):
            report["data-only unit left out"].append(f"{mod} {p}")
        order = sorted(coded, key=lambda p: next(x[1] for x in coded[p] if x[0] == ".text"))
        for sec in {x[0] for s in coded.values() for x in s} - {".text"}:
            seq = [(p, next(x[1] for x in coded[p] if x[0] == sec)) for p in order if any(x[0] == sec for x in coded[p])]
            best = []  # longest rising subsequence of start addresses, O(n^2) is fine here
            for i, (p, a) in enumerate(seq):
                prev = max((b for b in best if b[-1][1] < a), key=len, default=[])
                best.append(prev + [(p, a)])
            keep = {p for p, _ in max(best, key=len, default=[])}
            for p, _ in seq:
                if p not in keep:
                    coded[p] = [x for x in coded[p] if x[0] != sec]
                    report["data section out of order, left out"].append(f"{mod} {p} {sec}")
        by_path = coded
        bounds = {}
        for name, ln in mod_secs.items():
            m = re.search(r"start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", ln)
            if m:
                bounds[name] = (int(m[1], 16), int(m[2], 16))
        # Snap .text ranges to dsd's function boundaries: where the game's version of a function
        # is longer than the library's, a range from library sizes would cut it.
        fr = []
        sym_path = files[mod][0]
        for ln in out.get(sym_path, sym_path.read_text(encoding="latin-1")).splitlines():
            m = re.search(r"kind:function\(\w+,size=(0x[0-9a-fA-F]+)[^)]*\)\s+addr:(0x[0-9a-fA-F]+)", ln)
            if m:
                fr.append((int(m[2], 0), int(m[2], 0) + int(m[1], 0)))
        fr.sort()
        starts_fr = [a for a, _ in fr]

        def snap(a, b):
            i = bisect.bisect_right(starts_fr, a) - 1
            if i >= 0 and fr[i][0] < a < fr[i][1]:
                a = fr[i][0]
            j = bisect.bisect_right(starts_fr, b - 1) - 1
            if j >= 0 and fr[j][0] < b < fr[j][1]:
                b = fr[j][1]
            # objects are padded to 4: a Thumb function can end on 2 mod 4, and those 2 bytes are the
            # object's (left out, dsd makes a gap object for them that the linker aligns, shifting all after)
            up = (b + 3) // 4 * 4
            k = bisect.bisect_left(starts_fr, b)
            if k == len(starts_fr) or starts_fr[k] >= up:
                b = up
            return a, b
        by_path = {p: [(n, *snap(a, b)) if n == ".text" else (n, a, b) for n, a, b in secs] for p, secs in by_path.items()}
        # Relocations that point at an address with no symbol only work while both ends are in the
        # same file; a unit that would separate them is left out.
        sym_addrs = set()  # addresses with a symbol other files can see (local .L_ labels cannot)
        for ln in out.get(sym_path, sym_path.read_text(encoding="latin-1")).splitlines():
            m = LINE_ADDR.search(ln)
            if m and not re.search(r"\slocal\b", ln):
                sym_addrs.add(int(m[1], 0))
        loose = []
        rel_path = sym_path.parent / "relocs.txt"
        if rel_path.exists():
            for m in re.finditer(r"from:(0x[0-9a-fA-F]+) kind:\w+ to:(0x[0-9a-fA-F]+)(?: add:(\S+))? module:(\S+)", rel_path.read_text()):
                if m[4] not in (mod, "main" if mod == "main" else mod):
                    continue
                to = int(m[2], 0) - (int(m[3], 0) if m[3] else 0)
                if to not in sym_addrs and (to & ~1) not in sym_addrs:
                    loose.append((int(m[1], 0), to & ~1))
        for path, secs in sorted(by_path.items(), key=lambda kv: min(s[1] for s in kv[1])):
            text_r = [(a, b) for n, a, b in secs if n == ".text"]
            # a unit that touches the span between the two ends, without holding both, splits them
            if any(a <= max(f, t) and min(f, t) < b and not (a <= min(f, t) and max(f, t) < b)
                   for a, b in text_r for f, t in loose):
                report["unit would split a reference to an unnamed address, left out"].append(f"{mod} {path}")
                continue
            inside = [s for s in secs if s[0] in bounds and bounds[s[0]][0] <= s[1] < s[2] <= bounds[s[0]][1]]
            for s in secs:
                if s not in inside:
                    report["section outside dsd's section of that name, left out"].append(f"{mod} {path} {s[0]}")
            secs = inside
            if not secs or ("\n" + path + ":") in ("\n" + rest):
                continue
            if any(a < te and ta < b for _, a, b in secs for ta, te in taken):
                report["delink unit overlaps one already there"].append(f"{mod} {path}")
                continue
            taken += [(a, b) for _, a, b in secs]
            p = member_of[(mod, path)]
            # complete: every function of the object placed, and every one of its sections placed here
            text = [x for x in log.get("placement", []) if x["module"] == mod and unit_path(x) == path
                    and x["band"] == "sure" and x.get("functions_total")]
            # and every one byte for byte the library's: another build of a function (longer, shorter) must stay delinked
            complete = bool(text) and all(x["functions_placed"] == x["functions_total"] and x.get("exact") for x in text) and \
                set(p.get("object_sections", [])) <= {s[0] for s in secs}
            # partly used: the ROM has some of the object's functions only, because the game's linker removed the
            # ones nothing refers to. Linked from the archive (without -nodead, with the placed functions on the
            # keep list) the same comes out, provided nothing else lies in the unit: every dsd function in its
            # range is one the matcher named as this object's, with the library's bytes.
            here = placed_at.get((mod, p["member"]), {})
            kept = None
            if not complete and partial and bool(text) and all(x.get("exact") for x in text) and \
                    set(p.get("object_sections", [])) <= {s[0] for s in secs} and len(text_r) == 1:
                span = [(a, e) for a, e in fr if text_r[0][0] <= a < text_r[0][1]]
                inside_fr = [a for a, _ in span]
                # A static function cannot be put on the keep list (the list takes global names), and whether the
                # linker keeps it depends on a reference the project may not have: such an object stays delinked.
                # and the named functions fill the range, each as long as the library's: where dsd's function is
                # longer it holds further functions of the object that dsd did not tell apart (reached by pointers
                # only), and those would be lost with the functions the linker removes
                edges = [text_r[0][0], *[x for ae in span for x in ae], text_r[0][1]]
                filled = all(0 <= edges[i + 1] - edges[i] < 4 for i in range(0, len(edges), 2)) and \
                    all(0 <= (e - a) - lib_size.get((mod, a), -9) < 4 for a, e in span)
                if inside_fr and filled and all(a in here for a in inside_fr):
                    complete, kept = True, {here[a] for a in inside_fr}
                    report["partly used objects linked from the archive"].append(f"{mod} {path} ({len(inside_fr)} of {text[0]['functions_total']} functions)")
            if complete and (miss := missing_names(p, kept)):
                complete = False
                report["not linked from the archive: references names the build lacks"].append(f"{mod} {path} ({', '.join(miss[:3])})")
            body = "".join(f"    {s:<11} start:0x{a:08x} end:0x{b:08x}\n" for s, a, b in sorted(secs, key=lambda s: s[1]))
            new.append((min(s[1] for s in secs), f"{path}:\n" + ("    complete\n" if complete else "") + body))
            link.append(dict(module=mod, unit=path, object=os.path.relpath(p["object"], ROOT) if p["object"].startswith(str(ROOT)) else p["object"],
                             archive=os.path.relpath(p["archive"], ROOT) if p["archive"].startswith(str(ROOT)) else p["archive"],
                             member=p["member"], library=p["library"], complete=complete,
                             functions_named=placed_funcs.get((mod, p["member"]), 0),
                             # the functions the ROM has of a partly used object: the linker's keep list (lcf_keep.py)
                             **({"keep": sorted(kept)} if complete and kept is not None else {})))
            report["delink units added"].append(f"{mod} {path}")
        if new:
            blocks = [b for b in rest.split("\n\n") if b.strip()]
            starts = []
            for b in blocks:
                m = re.search(r"start:0x([0-9a-fA-F]+)", b)
                starts.append((int(m[1], 16) if m else 0, b.rstrip("\n") + "\n"))
            allb = sorted(starts + new, key=lambda x: x[0])
            out[dl_path] = head + "\n\n" + "\n".join(b for _, b in allb)
    return out, report, link


def placed_units(log, files):
    """Every unit of the delinks.txt files that a sure placement of the log stands for, as the rows of
    build/matched_link.toml: the units of this run and those of earlier runs alike (plan() only lists
    the units it adds). `complete` is what delinks.txt says, so an edit there is not undone here.
    (From Matt's TrackMania run.)"""
    sure = collections.defaultdict(list)
    for c in log.get("candidate", []):
        if c["band"] == "sure" and c["objs"]:
            sure[(c["module"], c["addr"])].append(c)
    named = collections.Counter((k[0], g[0]["objs"][0].split("(")[-1].rstrip(")")) for k, g in sure.items() if len(g) == 1)
    member_of = {}
    for p in log.get("placement", []):
        if p["band"] == "sure":
            member_of.setdefault((p["module"], unit_path(p)), p)

    def rel(path):
        return os.path.relpath(path, ROOT) if path.startswith(str(ROOT)) else path

    link = []
    for mod, (_, dl_path) in files.items():
        if not dl_path.exists():
            continue
        unit = None
        for ln in dl_path.read_text().splitlines():
            if ln and not ln[0].isspace() and ln.rstrip().endswith(":"):
                p = member_of.get((mod, ln.rstrip()[:-1]))
                unit = p and dict(module=mod, unit=ln.rstrip()[:-1], object=rel(p["object"]), archive=rel(p["archive"]),
                                  member=p["member"], library=p["library"], complete=False,
                                  functions_named=named.get((mod, p["member"]), 0))
                if unit:
                    link.append(unit)
            elif unit and ln.strip() == "complete":
                unit["complete"] = True
            elif not ln.strip():
                unit = None
    return link


def print_files(verb, paths):
    """The last lines of a run: how many files, then one per line."""
    print(f"{verb} {len(paths)} files:")
    for p in paths:
        print(f"    {p}")


def main():
    global partial
    write, revert, force = "--write" in sys.argv, "--revert" in sys.argv, "--force" in sys.argv
    partial = "--partial" in sys.argv
    data = manifest.load(ROOT / "manifest.toml")
    build = ROOT / data["build"].get("dir", "build")
    backups = build / "apply_backup"
    if revert:
        last = sorted(backups.iterdir())[-1] if backups.exists() and any(backups.iterdir()) else None
        if not last:
            sys.exit("apply: nothing to revert")
        restored = []
        for f in sorted(last.rglob("*")):
            if f.is_file():
                dest = ROOT / f.relative_to(last)
                shutil.copy2(f, dest)
                restored.append(dest.relative_to(ROOT))
        shutil.rmtree(last)
        print_files("Restored", restored)
        return
    log = tomllib.load(open(build / "automatcher_log.toml", "rb"))
    for item in log.get("hashes", "").split(", "):
        path, _, sha = item.partition("=")
        if path and (ROOT / path).exists() and hashlib.sha1((ROOT / path).read_bytes()).hexdigest() != sha and not force:
            sys.exit(f"apply: {path} changed since the auto matcher ran; run it again (or --force)")
    SHARED_NAMES.update(shared_names(log))
    picks_file = build / "interactive_matcher.toml"
    picks = tomllib.load(open(picks_file, "rb")).get("decision", []) if picks_file.exists() else []
    files = module_files(ROOT / data["dsd"]["config"])
    out, report, link = plan(log, files, picks)
    for k, v in report.items():
        print(f"{k}: {len(v)}" + (f"  e.g. {v[0]}" if v else ""))
    if not write:
        print("dry run: nothing written (--write to apply)")
        return
    stamp = backups / datetime.datetime.now().strftime("%Y%m%d-%H%M%S")
    written = []
    for path, text in out.items():
        written.append(path.relative_to(ROOT))
        b = stamp / path.relative_to(ROOT)
        b.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(path, b)
        tmp = path.with_suffix(path.suffix + ".tmp")
        tmp.write_text(text, encoding="latin-1")
        os.replace(tmp, path)
    keep = {(x["module"], x["unit"]): x["keep"] for x in link if "keep" in x}  # of the units this run added
    earlier = []
    if (build / "matched_link.toml").exists():   # and of earlier runs: a unit that is in delinks.txt already
        with open(build / "matched_link.toml", "rb") as f:
            earlier = tomllib.load(f).get("object", [])
        for x in earlier:
            if "keep" in x:
                keep.setdefault((x["module"], x["unit"]), x["keep"])
    link = placed_units(log, files)
    for x in link:
        if x["complete"] and (x["module"], x["unit"]) in keep:
            x["keep"] = keep[(x["module"], x["unit"])]
    # A complete unit the log does not place (an object built from our sources, put in by windows/source_units.py)
    # keeps its earlier row, so that it stays linked from its archive and on the keep list.
    have = {(x["module"], x["unit"]) for x in link}
    for x in earlier:
        if x.get("complete") and (x["module"], x["unit"]) not in have and x["module"] in files and files[x["module"]][1].exists() \
                and re.search(rf"(?m)^{re.escape(x['unit'])}:\r?\n\s+complete\s*$", files[x["module"]][1].read_text()):
            link.append(x)
    if (build / "matched_link.toml").exists():   # --revert brings it back with the rest
        (stamp / "build").mkdir(parents=True, exist_ok=True)
        shutil.copy2(build / "matched_link.toml", stamp / "build" / "matched_link.toml")
    written.append((build / "matched_link.toml").relative_to(ROOT))
    with open(build / "matched_link.toml", "w", encoding="utf-8") as f:
        f.write("# Objects the auto matcher placed, to link against the prebuilt archives. Written by apply_matches.py.\n")
        for x in link:
            table(f, "object", x)
    # dsd links build/<unit> for a complete unit, so put the library's own object there (no ninja step does this)
    whole = [x for x in link if x["complete"]]
    for x in whole:
        extract_member.extract(str(ROOT / x["archive"]) if x["archive"] else "", x["member"], str(build / x["unit"]),
                               str(ROOT / x["object"]) if x["object"] else "")
        written.append((build / x["unit"]).relative_to(ROOT))
    print(f"{len(link)} objects placed, {len(whole)} of them whole library objects; "
          f"the files it changed were copied to {stamp.relative_to(ROOT)} first")
    print_files("Wrote", written)


if __name__ == "__main__":
    main()
