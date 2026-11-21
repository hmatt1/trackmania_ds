#!/usr/bin/env python3
"""Print which CodeWarrior release's libraries each DS ROM under a folder was linked with.

    python tools/fleet/rom_cw.py <folder> [--cw <cw_slim>] [--detail] [--tsv] [--starts auto|on|off] [--cache DIR]

    <folder>    searched recursively for *.nds, *.srl, *.dsi and *.ids (a single ROM file works too)
    --cw        the folder of CodeWarrior releases to compare with (default: cw_slim beside this project)
    --detail    two more lines per library: release, build, hits, and the hits of every release
    --tsv       tab-separated, one row per ROM
    --starts    the start test: a library function counts only where the ROM calls or points to its first
                byte. off: never, a function counts wherever its bytes are. on: always. auto (default):
                only for a ROM where, without it, no release fits

Nothing in a ROM names the CodeWarrior release, so it is read from the code: the functions of the
release's libraries (MSL C, MSL C++, MSL Extras, the runtime, the floating-point library) are looked for in
the ROM's ARM9 program and overlays. The test and the rules are the fleet's own (select_mw.py, variant D:
normalized bytes, strong hits of 32 bytes or more, the build and the release chosen per library), and a
release FITS as in cw_ties.py: it has the most strong hits for every library decided on strong hits, or
its folder holds no archive of that library.

The answer is given in CANDIDATES. The releases that fit are grouped: two releases are one candidate when
the builds this ROM links hold the same function code in both (functions of 16 bytes or more), so nothing
in the ROM's code could tell them apart. Where several candidates remain, a "tie" line says which
functions differ between two neighbours and what the ROM has of them.

What differs from the fleet: the fleet asks `dsd` where the ROM's functions start and end; this script
does not need a game folder. It finds a library function by an 8-byte piece of it (an "anchor" with no
call, branch or address in it) at any aligned place of the program and compares the whole function there.
So it can take bytes in the middle of a longer function for a function; where that leaves no release
fitting, the start test is applied (see --starts). Measured against the fleet: see rom_cw.md.

It is the release of the libraries, not the compiler build.
Needs this project (tools/bootstrap/ds_lib.py, tools/filetypes, select_mw.py, fleet.py) and cw_slim.
"""
import argparse
import collections
import struct
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import select_mw as S  # noqa: E402

try:
    import numpy as np
except ImportError:  # the script works without it, slower
    np = None

EXTS = {".nds", ".srl", ".dsi", ".ids"}
ANCHOR = 8
DECIDED = ("clear", "same-code", "ambiguous")
NAMES_SHOWN = 6


class Mod:  # what select_mw.rom_body reads of a module
    def __init__(self, name, base, code):
        self.name, self.base, self.code = name, base, code


def modules(path):
    """(game code, title, [Mod]) of a ROM: the ARM9 program and the overlays, unpacked."""
    rom = Path(path).read_bytes()
    if len(rom) < 0x200:
        raise ValueError("too short for a DS ROM")
    title = rom[0:12].split(b"\0")[0].decode("ascii", "replace")
    code = rom[0xC:0x10].decode("ascii", "replace")
    off, _entry, ram, size = struct.unpack_from("<4I", rom, 0x20)
    arm9 = rom[off:off + size]
    i = arm9.find(fleet.MAGIC, 0, 0x8000)
    if off < 0x200 or not size or i < 8:
        raise ValueError("no SDK marker (encrypted, homebrew, or not a DS ROM)")
    packed_end, _word = struct.unpack_from("<II", arm9, i - 8)
    if packed_end:
        arm9 = fleet.unblz(arm9, packed_end - ram)
    mods = [Mod("arm9", ram, arm9)]
    fat_off = struct.unpack_from("<I", rom, 0x48)[0]
    ovt_off, ovt_size = struct.unpack_from("<II", rom, 0x50)
    for k in range(ovt_size // 32):
        oid, base, _, _, _, _, fid, flags = struct.unpack_from("<8I", rom, ovt_off + 32 * k)
        a, b = struct.unpack_from("<II", rom, fat_off + 8 * fid)
        body = rom[a:b]
        if flags >> 24 & 1:
            body = fleet.unblz(body, len(body))
        mods.append(Mod(f"ov{oid:03d}", base, body))
    return code, title, mods


# --- the library side -----------------------------------------------------------------------------------

def anchor_of(mode, body):
    """(offset, 8 bytes) of the piece of a normalized library function to look for: aligned, holding no
    call, branch, pc-relative load or zero word (a masked address), and of those the one with the most
    different bytes. None when the function has no such piece."""
    best = None
    if mode == "arm":
        ok = []
        for i in range(0, len(body) - 3, 4):
            w = struct.unpack_from("<I", body, i)[0]
            ok.append(w != 0 and (w & 0x0E000000) != 0x0A000000 and (w & 0x0E1F0000) != 0x041F0000)
        for j in range(len(ok) - 1):
            if ok[j] and ok[j + 1]:
                piece = body[4 * j:4 * j + ANCHOR]
                if best is None or len(set(piece)) > len(set(best[1])):
                    best = (4 * j, piece)
    else:
        ok = []
        for i in range(0, len(body) - 1, 2):
            hw = struct.unpack_from("<H", body, i)[0]
            ok.append(hw != 0 and (hw & 0xF800) not in (0x4800, 0xF000, 0xF800, 0xE800))
        for j in range(len(ok) - 3):
            if all(ok[j:j + 4]):
                piece = body[2 * j:2 * j + ANCHOR]
                if best is None or len(set(piece)) > len(set(best[1])):
                    best = (2 * j, piece)
    return best


def load_bodies(slim, cache, kit=None):
    """{(mode, body)} of every function of every archive of every release of one product (bodies as
    select_mw.archive_table holds them: 16 bytes or more, one name in the archive)."""
    kit, bodies = kit or S.MW_KIT, set()
    for root in kit["roots"](slim).values():
        for fam in kit["families"]:
            for p in kit["archives"](root, fam):
                bodies.update(S.archive_table(p, cache))
    return bodies


def load_anchors(cw_slim, cache, kit=None, bodies=None):
    """{8 bytes: [(offset in the function, mode, body)]} over the bodies given, or those of one product."""
    bodies = load_bodies(cw_slim, cache, kit) if bodies is None else bodies
    anchors, without = collections.defaultdict(list), 0
    for mode, body in bodies:
        a = anchor_of(mode, body)
        if a is None:
            without += 1
        else:
            anchors[a[1]].append((a[0], mode, body))
    return anchors, len(bodies), without


# --- the ROM side ---------------------------------------------------------------------------------------

def find(mods, anchors):
    """{(mode, normalized body): [address]}: every place a library function's bytes are in the modules."""
    found = {}
    for m in mods:
        code = m.code
        for off in range(0, len(code) - ANCHOR + 1, 2):
            cands = anchors.get(code[off:off + ANCHOR])
            if not cands:
                continue
            for k, mode, body in cands:
                addr = m.base + off - k
                if off < k or (mode == "arm" and addr & 3) or addr & 1 or addr in found.get((mode, body), ()):
                    continue
                if S.rom_body(m, addr, mode, len(body)) == body:
                    found.setdefault((mode, body), []).append(addr)
    return found


def starts(mods):
    """The addresses something in the ROM treats as the start of code: the target of every bl/blx (ARM and
    Thumb reading of every aligned place, so data adds false ones), and every word that is an address
    inside a module (a function pointer; bit 0 set for Thumb is dropped). A set of even addresses."""
    spans = [(m.base, m.base + len(m.code)) for m in mods]
    out = set()
    for m in mods:
        code, base = m.code, m.base
        if np is not None:
            w = np.frombuffer(code[:len(code) & ~3], "<u4").astype(np.int64)
            at = base + 4 * np.arange(len(w), dtype=np.int64)
            off = ((w & 0xFFFFFF) ^ 0x800000) - 0x800000
            bl = (w & 0x0F000000) == 0x0B000000
            blx = (w >> 25) == 0x7D
            out.update((at[bl] + 8 + 4 * off[bl]).tolist())
            out.update((at[blx] + 8 + 4 * off[blx] + ((w[blx] >> 23) & 2)).tolist())
            ptr = np.zeros(len(w), dtype=bool)
            for a, e in spans:
                ptr |= (w >= a) & (w < e)
            out.update((w[ptr] & ~1).tolist())
            h = np.frombuffer(code[:len(code) & ~1], "<u2").astype(np.int64)
            hi, lo = h[:-1], h[1:]
            pair = ((hi & 0xF800) == 0xF000) & ((lo & 0xE800) == 0xE800)
            i = np.nonzero(pair)[0]
            t = base + 2 * i + 4 + (((((hi[i] & 0x7FF) << 11 | (lo[i] & 0x7FF)) << 1) ^ 0x400000) - 0x400000)
            t = np.where(lo[i] & 0x1000, t, t & ~3)
            out.update(t.tolist())
        else:
            for i in range(0, len(code) - 3, 4):
                w = struct.unpack_from("<I", code, i)[0]
                if (w & 0x0F000000) == 0x0B000000 or (w >> 25) == 0x7D:
                    out.add(base + i + 8 + 4 * (((w & 0xFFFFFF) ^ 0x800000) - 0x800000) + ((w >> 23) & 2 if (w >> 25) == 0x7D else 0))
                if any(a <= w < e for a, e in spans):
                    out.add(w & ~1)
            for i in range(0, len(code) - 3, 2):
                t = S.am.thumb_bl(code, i)
                if t is not None:
                    out.add((base + t[0]) & ~3 if t[1] else base + t[0])
    return out


def started(found, mods, memo=None):
    """The functions of found that the ROM calls or points to at some place they were found. memo: a dict
    that keeps the ROM's starts between calls (rom_mw.py asks once per product)."""
    memo = {} if memo is None else memo
    if "starts" not in memo:
        memo["starts"] = starts(mods)
    st = memo["starts"]
    return {k for k, addrs in found.items() if any(a in st for a in addrs)}


# --- the verdict ----------------------------------------------------------------------------------------

def judge(idx, cw_slim, cache, order, kit=None, default=S.DEFAULT_RELEASE):
    """(selection per library as select_mw.select_release gives it, the releases that fit)."""
    kit = kit or S.MW_KIT
    sel = S.select_release(".", cw_slim, default, cache, kit, order, idx=idx)
    hits = {f: {rel: v[0] for rel, v in r["releases"].items()} for f, r in sel.items() if r["release"] and r["status"] in DECIDED}
    roots = kit["roots"](Path(cw_slim))
    # a release without a hit for a library is excused only if its folder holds no archive of that library
    fit = [rel for rel in order if hits and all(h[rel] == max(h.values()) if rel in h else not kit["archives"](roots[rel], f)
                                                for f, h in hits.items())
           and any(rel in h for h in hits.values())]
    return sel, fit


def archive_path(kit, root, fam, arch):
    """The file of the build that goes by the name arch in a release, or None."""
    name = kit.get("name") or (lambda root, p: p.name)
    return next((p for p in kit["archives"](root, fam) if name(root, p) == arch), None)


def tables(sel, fit, roots, cache, kit=None):
    """{release: {library: {(mode, body): name} or None}} for the fitting releases: the function code of
    the build of each library the ROM links (the build the rules chose in that release). None: the
    release's folder has no archive of the library. Libraries the ROM shows nothing of are left out."""
    out = {}
    for rel in fit:
        out[rel] = {}
        for fam, r in sel.items():
            if not r["archive"]:
                continue
            arch = r["releases"].get(rel, (0, 0, ""))[2]
            p = archive_path(kit or S.MW_KIT, roots[rel], fam, arch) if arch else None
            out[rel][fam] = S.archive_table(p, cache) if p else None
    return out


def candidates(fit, tabs):
    """The fitting releases in groups of the same function code, in the order of fit. A library a release
    does not hold is not compared: the release joins the first group it agrees with in all it holds."""
    groups = []  # [(key per library, [release])]
    for rel in fit:
        key = {f: (None if t is None else frozenset(t)) for f, t in tabs[rel].items()}
        for k, g in groups:
            if all(k[f] is None or key[f] is None or k[f] == key[f] for f in key):
                g.append(rel)
                for f in key:  # what the group knows grows with a release that holds more
                    if k[f] is None:
                        k[f] = key[f]
                break
        else:
            groups.append((key, [rel]))
    return [g for _, g in groups]


def explain(ga, gb, tabs, idx, brief=False):
    """Why two candidates differ and what the ROM says: (text, functions differing, ROM pieces of evidence).
    brief: at most three libraries and three pieces of evidence are spelled out (rom_mw.py: a product of
    thirty libraries)."""
    parts, total, seen = [], 0, []
    for fam in tabs[ga[0]]:
        ta = next((tabs[r][fam] for r in ga if tabs[r][fam] is not None), None)
        tb = next((tabs[r][fam] for r in gb if tabs[r][fam] is not None), None)
        if ta is None or tb is None:
            continue
        da, db = set(ta) - set(tb), set(tb) - set(ta)
        names = sorted({ta[k] for k in da} | {tb[k] for k in db})
        if not names:
            continue
        total += len(names)
        parts.append(f"{fam} {len(names)}: " + ", ".join(names[:NAMES_SHOWN]) + (", ..." if len(names) > NAMES_SHOWN else ""))
        for side, d, t in (("first", da, ta), ("second", db, tb)):
            for k in d:
                if k in idx:
                    seen.append(f"{t[k]} ({len(k[1])} bytes) in the {side}'s form")
    if not total:
        return "no function of 16 bytes or more differs in the libraries both hold", 0, 0
    seen = sorted(seen)
    if brief and len(parts) > 3:
        parts = sorted(parts, key=lambda s: -int(s.split(":")[0].split()[-1]))
        parts = parts[:3] + [f"{len(parts) - 3} more libraries"]
    shown = seen[:3] + [f"{len(seen) - 3} more"] if brief and len(seen) > 3 else seen
    rom = "the ROM has none of them" if not seen else "the ROM has " + "; ".join(shown)
    return f"{total} functions differ ({'; '.join(parts)}); {rom}", total, len(seen)


def label(g, order):
    if len(g) == 1:
        return g[0]
    i = order.index(g[0])
    return f"{g[0]} .. {g[-1]}" if g == order[i:i + len(g)] else ", ".join(g)


def short(archive):
    return archive.replace("_LE", "").replace(".a", "").replace("MSL_C_NITRO_", "").replace("MSL_CPP_NITRO_", "") \
        .replace("MSL_Extras_NITRO_", "").replace("NITRO_Runtime_", "")


def identify(path, anchors, cw, cache, roots, order, start_test="auto"):
    """Everything the script says of one ROM, as a dict (raises ValueError, OSError for a file it cannot read).
    start_test: "off", "on", or "auto" = only when no release fits without it (and one does with it)."""
    code, title, mods = modules(path)
    r = verdict(find(mods, anchors), mods, cw, cache, roots, order, start_test)
    r.update(code=code, title=title,
             libs={f: (short(s["archive"]) + ("" if s["status"] in DECIDED else "~") if s["archive"] else "-") for f, s in r["sel"].items()})
    return r


def verdict(found, mods, cw, cache, roots, order, start_test="auto", kit=None, default=S.DEFAULT_RELEASE, memo=None, brief=False):
    """What the functions found in a ROM (find) say of one product: the CodeWarrior libraries, or the
    product a kit describes (select_mw.py; rom_mw.py). found may hold other products' functions too."""
    kit = kit or S.MW_KIT
    idx, used = set(found), False
    if start_test == "on":
        idx, used = started(found, mods, memo), True
    sel, fit = judge(idx, cw, cache, order, kit, default)
    if start_test == "auto" and not fit and any(r["release"] and r["status"] in DECIDED for r in sel.values()):
        idx2 = started(found, mods, memo)
        sel2, fit2 = judge(idx2, cw, cache, order, kit, default)
        if fit2:
            idx, sel, fit, used = idx2, sel2, fit2, True
    n_dropped = len(found) - len(idx)
    decided = {f: r for f, r in sel.items() if r["release"] and r["status"] in DECIDED}
    tabs = tables(sel, fit, roots, cache, kit)
    groups = candidates(fit, tabs)
    ties = [(label(a, order), label(b, order), *explain(a, b, tabs, idx, brief)) for a, b in zip(groups, groups[1:])]
    if not decided:
        verdict, note = "none", "no library decided on strong hits"
    elif not fit:
        verdict, note = "none fits", "the libraries point to different releases: see --detail"
    elif len(groups) == 1:
        g = groups[0]
        verdict, note = label(g, order), (f"{len(g)} releases with the same code in the builds linked" if len(g) > 1 else "")
    else:
        verdict, note = f"{len(groups)} candidates: " + "  |  ".join(label(g, order) for g in groups), ""
    if used and start_test == "auto":
        note = (note + "; " if note else "") + f"with the start test, without it no release fits; {n_dropped} functions not counted"
    return dict(sel=sel, fit=fit, groups=groups, ties=ties, verdict=verdict, note=note, start_test=used,
                strong=sum(r["hits"] for r in decided.values()), dropped=n_dropped, decided=decided,
                chosen=collections.Counter(r["release"] for r in decided.values()).most_common(1)[0][0] if decided else "")


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("folder", type=Path)
    ap.add_argument("--cw", type=Path, default=fleet.ROOT.parent / "cw_slim")
    ap.add_argument("--cache", type=Path, default=fleet.ROOT.parent / "fleet/_shared/mw_cache", help="parsed archives (shared with the fleet)")
    ap.add_argument("--detail", action="store_true")
    ap.add_argument("--tsv", action="store_true")
    ap.add_argument("--starts", choices=["auto", "on", "off"], default="auto")
    a = ap.parse_args()
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    if not a.cw.is_dir():
        sys.exit(f"no folder of CodeWarrior releases at {a.cw} (give --cw)")
    files = [a.folder] if a.folder.is_file() else sorted(p for p in a.folder.rglob("*") if p.suffix.lower() in EXTS and p.is_file())
    roots = S.MW_KIT["roots"](a.cw)
    order = [r for r in S.RELEASE_ORDER if r in roots] + sorted(set(roots) - set(S.RELEASE_ORDER))
    t0 = time.time()
    anchors, n_bodies, n_without = load_anchors(a.cw, a.cache)
    print(f"# {len(roots)} releases in {a.cw}: {n_bodies} different library functions, {n_without} without an anchor (not looked for); "
          f"{time.time() - t0:.0f} s", file=sys.stderr)
    if a.tsv:
        print("\t".join(["game_code", "title", "candidates", "candidate_groups", "releases_that_fit", "fitting", "chosen_release", "msl_c",
                         "msl_cpp", "msl_extras", "runtime", "fp", "strong_hits", "ties", "path", "note"]))
    tally = collections.Counter()
    for p in files:
        try:
            r = identify(p, anchors, a.cw, a.cache, roots, order, a.starts)
        except (ValueError, OSError, struct.error) as e:
            print("\t".join([""] * 14 + [str(p), str(e)]) if a.tsv else f"?    {p}   ({e})")
            continue
        n = len(r["groups"])
        tally["one candidate" if n == 1 else f"{n} candidates" if n else r["verdict"]] += 1
        libs = r["libs"]
        if a.tsv:
            print("\t".join([r["code"], r["title"], str(n), " | ".join(" ".join(g) for g in r["groups"]), " ".join(r["fit"]), str(len(r["fit"])),
                             r["chosen"], libs["MSL_C"], libs["MSL_CPP"], libs["MSL_Extras"], libs["Runtime"], libs["FP"], str(r["strong"]),
                             " || ".join(f"{x} / {y}: {t}" for x, y, t, _, _ in r["ties"]), str(p), r["note"]]))
            continue
        print(f"{r['code']:<4} {r['title']:<12} {r['verdict']}" + (f"   ({r['note']})" if r["note"] else ""))
        print(f"       C {libs['MSL_C']}, C++ {libs['MSL_CPP']}, extras {libs['MSL_Extras']}, runtime {libs['Runtime']}, FP {libs['FP']}; "
              f"{r['strong']} strong hits; {p}")
        for x, y, t, _, _ in r["ties"]:
            print(f"       tie {x} / {y}: {t}")
        if a.detail:
            for f, s in r["sel"].items():
                print(f"       {f:<11} {s['status']:<10} {s['release'] or '-':<28} {s['archive'] or '-':<32} strong {s['hits']:<3} weak {s['weak_hits']}")
                if s["releases"]:
                    print("                   " + "  ".join(f"{x}={v[0]}+{v[1]}" for x, v in s["releases"].items()))
    if not a.tsv:
        print(f"\n{sum(tally.values())} ROMs: " + ", ".join(f"{k}: {n}" for k, n in sorted(tally.items())) + f"   ({time.time() - t0:.0f} s)")


if __name__ == "__main__":
    main()
