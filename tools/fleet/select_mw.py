#!/usr/bin/env python3
"""Choose, for one game, which build of each CodeWarrior library the ROM links (fleet variant C).

A CodeWarrior release holds several builds of each library (ARM, interworking ARM, Thumb, each also
position-independent; 16 soft-float builds). Nothing in a ROM names the build, so it is read from the
code: a library function HITS when a ROM function of the same mode and size has the same normalized
bytes. That is the auto matcher's own seed test (ds_lib.normalize, and rom_body/selfmask copied from
tools/bootstrap/auto_matcher.py, which is a script and cannot be imported).

Not every hit is evidence. Measured on the fleet (2026-11-15): 16 to 20 byte functions (sinf, cosf, ...
are one wrapper; isgreater) also match unrelated game code, which made 14 games look as if they linked
two builds. So:
  - a body the archive holds under several names is left out;
  - STRONG hits are functions of at least STRONG_SIZE bytes; WEAK hits those of WEAK_SIZE up to that.

Per family (MSL_C, MSL_CPP, MSL_Extras, Runtime, FP) and build, H = the set of strong (name, mode, body)
hits. The build with the most wins; then against every other build r:
    only_w = |H_w - H_r|, only_r = |H_r - H_w|
  clear      every other build has only_r <= AMBIGUOUS * only_w
  same-code  another build has exactly the winner's hits: the code found is the same in both. Among
             those the plain build (no _PIC_PID, no _sz) of the type (A, Ai, T) the game's other
             families chose is taken; failing that, the one cw_slim's manifest names (Ai, v5t)
  ambiguous  some other build has only_r > AMBIGUOUS * only_w: the winner is used, the game is flagged
  weak       no strong hit in any build, but weak hits. Weak hits cannot tell the type (measured: they
             contradict the game's other families), so the plain build of the type the other families
             chose is taken if it has weak hits, else the library is not loaded. With no other family
             to go by, the build with most weak hits is taken
  none       no hit at all: the library is not loaded for this game

Needs the game folder after `dsd rom extract` and `dsd init`.
With --releases <cw_slim> the release is chosen too (variant D, see select_release). With --nns
<nitrosystem_slim> the same rules choose NitroSystem's build and release instead (variant E, see NNS_KIT).
usage: python tools/fleet/select_mw.py <game folder> [--json out.json] [--releases DIR | --nns DIR] [--cache DIR]
"""
import argparse
import collections
import hashlib
import json
import os
import pickle
import struct
import sys
from pathlib import Path

BOOT = Path(__file__).resolve().parents[2]
sys.path.insert(0, str(BOOT / "tools" / "bootstrap"))
sys.path.insert(0, str(BOOT / "tools"))
sys.dont_write_bytecode = True
import ds_lib as am  # noqa: E402
from filetypes import elf, manifest  # noqa: E402

STRONG_SIZE, WEAK_SIZE = 32, 16
AMBIGUOUS = 0.25
CW = "src/vendor/CW for NINTENDO DS V2.0/ARM_EABI_Support"
FAMILIES = {  # family -> (Lib folder under CW, archive name prefix)
    "MSL_C": ("msl/MSL_C/MSL_ARM/Lib", "MSL_C_NITRO_"),
    "MSL_CPP": ("msl/MSL_C++/MSL_ARM/Lib", "MSL_CPP_NITRO_"),
    "MSL_Extras": ("msl/MSL_Extras/MSL_ARM/Lib", "MSL_Extras_NITRO_"),
    "Runtime": ("Runtime/Runtime_ARM/Runtime_NITRO/Lib", "NITRO_Runtime_"),
    "FP": ("Mathlib/lib", "FP_"),
}


def selfmask(mode, body):  # auto_matcher.py selfmask
    buf = bytearray(body)
    if mode == "thumb":
        for i in range(0, len(buf) - 3, 2):
            t = am.thumb_bl(buf, i)
            if t and t[0] == 0:
                hi = struct.unpack_from("<H", buf, i)[0]
                buf[i:i + 4] = struct.pack("<HH", hi & 0xF800, 0xF800)
    else:
        for i in range(0, len(buf) - 3, 4):
            w = struct.unpack_from("<I", buf, i)[0]
            if (w & 0x0F000000) == 0x0B000000 or (w >> 25) == 0x7D:
                t = i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4) + ((w >> 23) & 2 if (w >> 25) == 0x7D else 0)
                if t == 0:
                    buf[i:i + 3] = b"\0\0\0"
                    if buf[i + 3] in am.ARM_CALLS:
                        buf[i + 3] = 0xEB
    return bytes(buf)


def rom_body(m, addr, mode, size):  # auto_matcher.py rom_body
    code = m.code[addr - m.base:addr - m.base + size]
    if len(code) != size:
        return None
    refs = am.thumb_pool_refs(code, addr & 3) if mode == "thumb" else am.arm_pool_refs(code)
    return selfmask(mode, am.normalize(mode, code, (), refs))


def rom_index(game):
    """{(mode, normalized body)} of every ROM function of at least WEAK_SIZE bytes."""
    am.ROOT = game  # load_modules resolves the manifest's paths against it
    data = manifest.load(game / "manifest.A.toml")
    idx = set()
    for m in am.load_modules(data):
        for addr, _, mode, size in m.funcs:
            if size >= WEAK_SIZE and m.contains(addr):
                b = rom_body(m, addr, mode, size)
                if b is not None:
                    idx.add((mode, b))
    return idx


def archive_table(path, cache):
    """{(mode, body): name} of the archive's functions of at least WEAK_SIZE bytes. A body the archive holds
    under several names says nothing about the build and is left out. Cached by the file's SHA-1 (the 18
    releases repeat many archives byte for byte). Within one process a path is read and hashed once
    (rom_cw.py and rom_mw.py ask for the same archives again for every ROM)."""
    if path in _by_path:
        return _by_path[path]
    key = hashlib.sha1(path.read_bytes()).hexdigest()
    if key in _tables:
        _by_path[path] = _tables[key]
        return _tables[key]
    # ".e2": the table depends on how ds_lib reads functions (entries(), 2026-11-15); older files are stale
    cp = cache / f"{key}.e2.pickle" if cache else None
    if cp and cp.exists():
        tab = pickle.loads(cp.read_bytes())
    else:
        lib = am.Library([])
        for obj in elf.read_objects(path):
            lib.add(obj)
        names = collections.defaultdict(set)
        for f in lib.funcs:
            if len(f.code) >= WEAK_SIZE:
                names[(f.mode, selfmask(f.mode, f.body))].add(f.name)
        tab = {k: next(iter(ns)) for k, ns in names.items() if len(ns) == 1}
        if cp:
            cache.mkdir(parents=True, exist_ok=True)
            tmp = cp.with_suffix(f".{os.getpid()}.tmp")
            tmp.write_bytes(pickle.dumps(tab))
            try:
                os.replace(tmp, cp)
            except PermissionError:  # Windows: another game's process has just written and is reading the same table
                tmp.unlink(missing_ok=True)
    _tables[key] = _by_path[path] = tab
    return tab


_tables, _by_path = {}, {}


def archive_hits(path, idx, cache=None):
    """(strong, weak): sets of (name, mode, body) of the archive's functions found in the ROM."""
    hits = {(name, mode, body) for (mode, body), name in archive_table(path, cache).items() if (mode, body) in idx}
    return {h for h in hits if len(h[2]) >= STRONG_SIZE}, {h for h in hits if len(h[2]) < STRONG_SIZE}


def DEFAULT_TIE(name):
    """Last resort between builds holding the same found code, when the game's other families do not
    say: the builds cw_slim's manifest.toml names for the ARM9 (interworking `Ai`; FP `v5t`). The
    choice cannot change a match, since the code is the same; it only fixes which file is credited."""
    return not ("_Ai_" in name or "_v5t_" in name)


def build_type(family, name):
    """A, Ai or T for the MSL and runtime archives; "" for FP."""
    return "" if family == "FP" else name[len(FAMILIES[family][1]):].split("_")[0]


def plain(name):
    return "_PIC_PID" not in name and "_strb" not in name and not name.endswith("_sz.a")


def family_dir(cw, fam):
    """The family's Lib folder under an ARM_EABI_Support folder (CodeWarrior 1.2 keeps the runtime in Runtime/Lib)."""
    d = cw / FAMILIES[fam][0]
    return d if d.is_dir() or fam != "Runtime" else cw / "Runtime/Lib"


# A KIT is what the rules need to know about one product. The rules themselves are the same for both.
#   families   the libraries, each decided on its own
#   archives   (root, family) -> the candidate builds of that library in one release
#   type       (family, archive name) -> the build type the game's libraries vote on ("" = takes no part)
#   plain      archive name -> False for the special builds, taken only when the hits say so
#   tie        archive name -> False for the build taken when nothing else decides
#   typed      (family, type) -> the plain archive of that type
#   roots      slim folder -> {release: root}, the releases that hold archives
#   order      the releases, oldest first; default: the release used when all else is equal (or None)
#   name       optional: (root, archive path) -> the name the build goes by (default: the file name). For a
#              product that keeps builds of one file name in several folders (rom_mw.py)
MW_KIT = dict(
    families=list(FAMILIES),
    archives=lambda root, fam: sorted(family_dir(root, fam).glob(FAMILIES[fam][1] + "*.a")),
    type=build_type, plain=plain, tie=DEFAULT_TIE,
    typed=lambda fam, t: FAMILIES[fam][1] + t + "_LE.a",
    roots=lambda slim: {d.name: d / "ARM_EABI_Support" for d in slim.iterdir() if (d / "ARM_EABI_Support").is_dir()},
)

# NitroSystem (variant E). Six libraries; every release holds each as an ARM build (libnnsX.a) and a
# Thumb build (libnnsX.thumb.a); the forTWL releases add .TWL.HYB and .TWL.LTD builds of both. Only the
# lib/ARM9-TS/Rom folder is read, as the fleet does for the SDK and the middleware. No release is the
# default: NitroSystem is not in the stock manifest. When nothing else decides, the ARM build is taken.
NNS_FAMILIES = ["fnd", "g2d", "g3d", "gfd", "mcs", "snd"]
NNS_ORDER = [  # nitrosystem_slim, oldest first by the dates in the folder names
    "NNS_Library-20050901", "NNS_Library-patch-NitroSDK3_0-2-20050901", "NNS_Library-2_2-20051115",
    "NNS_Library-3_0_Plus2-20060327", "NNS_Library-20070314a", "NNS_Library-20071126", "NNS_Library-patch1-20071126",
    "NNS_Library-forTWL-patch1-20080207-20071126", "NNS_Library-forTWL-20080408-jp",
    "NNS_Library-forTWL-SDK5_0FCplus5-patch-20080408-jp"]


def nns_roots(slim):
    out = {}
    for d in sorted(p for p in slim.iterdir() if p.is_dir()):
        roms = [r for r in d.rglob("lib/ARM9-TS/Rom") if any(r.glob("libnns*.a"))]
        if len(roms) == 1:
            out[d.name] = roms[0]
    return out


NNS_KIT = dict(
    families=NNS_FAMILIES,
    archives=lambda root, fam: sorted(root.glob(f"libnns{fam}*.a")),
    type=lambda fam, name: "thumb" if ".thumb." in name else "arm",
    plain=lambda name: ".TWL." not in name,
    tie=lambda name: ".thumb." in name,
    typed=lambda fam, t: f"libnns{fam}.thumb.a" if t == "thumb" else f"libnns{fam}.a",
    roots=nns_roots,
)


def select_in(idx, cw, cache=None, kit=None):
    """The choice within one release (variant C's rules). cw is its ARM_EABI_Support folder.
    {family: {archive, status, hits, weak_hits, runner_up, only_winner, only_runner_up, same_code_as,
    builds: {name: [strong, weak]}}}, and {family: the chosen archive's (strong, weak) hit sets}."""
    kit = kit or MW_KIT
    plain, build_type = kit["plain"], kit["type"]
    name = kit.get("name") or (lambda root, p: p.name)
    out, tied, weak, both_of = {}, {}, {}, {}
    for fam in kit["families"]:
        both = both_of[fam] = {name(cw, p): archive_hits(p, idx, cache) for p in kit["archives"](cw, fam)}
        r = {"archive": "", "status": "none", "hits": 0, "weak_hits": 0, "runner_up": "", "only_winner": 0,
             "only_runner_up": 0, "same_code_as": [],
             "builds": {n: [len(s), len(w)] for n, (s, w) in both.items() if s or w}}
        out[fam] = r
        strong = any(s for s, _ in both.values())
        hs = {n: (s if strong else w) for n, (s, w) in both.items()}
        order = sorted(hs, key=lambda n: (-len(hs[n]), not plain(n), n))
        if not order or not hs[order[0]]:
            continue
        w = order[0]
        r.update(archive=w, status="clear" if strong else "weak", hits=len(both[w][0]), weak_hits=len(both[w][1]))
        rivals = [n for n in order if hs[n] != hs[w]]
        if rivals:  # the rival with most hits of its own
            x = max(rivals, key=lambda n: (len(hs[n] - hs[w]), len(hs[n])))
            r.update(runner_up=x, only_winner=len(hs[w] - hs[x]), only_runner_up=len(hs[x] - hs[w]))
            if strong and r["only_runner_up"] > AMBIGUOUS * r["only_winner"]:
                r["status"] = "ambiguous"
        if not strong and build_type(fam, w):
            weak[fam] = hs
            continue
        equal = [n for n in order if hs[n] == hs[w]]
        if len(equal) > 1:
            tied[fam] = equal
            if r["status"] == "clear":
                r["status"] = "same-code"
    # the build type (A, Ai, T) of the families decided by strong hits without a tie
    types = collections.Counter(build_type(f, r["archive"]) for f, r in out.items()
                                if r["archive"] and f not in tied and f not in weak and build_type(f, r["archive"]))
    want = types.most_common(1)[0][0] if types else ""
    for fam, equal in tied.items():  # ties: the plain build of that type
        pick = sorted(equal, key=lambda n: (not plain(n), build_type(fam, n) != want, kit["tie"](n), n))[0]
        out[fam]["archive"] = pick
        out[fam]["same_code_as"] = [n for n in equal if n != pick]
    for fam, hs in weak.items():  # weak: the plain build of that type if it has weak hits, else nothing
        r = out[fam]
        if want:
            pick = kit["typed"](fam, want)
            if hs.get(pick):
                r.update(archive=pick, weak_hits=len(hs[pick]), runner_up="", only_winner=0, only_runner_up=0)
            else:
                r.update(archive="", status="none", weak_hits=0, runner_up="", only_winner=0, only_runner_up=0)
    sets = {fam: both_of[fam].get(r["archive"], (set(), set())) for fam, r in out.items()}
    return out, sets


def select(game, cache=None):
    """Variant C: the builds within the release the game folder's src/vendor junctions point at."""
    game = Path(game)
    return select_in(rom_index(game), game / CW, cache)[0]


def select_release(game, cw_slim, default, cache=None, kit=None, order=None, idx=None):
    """Variant D: per family, the release as well as the build.

    Each release is first decided on its own with variant C's rules. Then, per family, the BEST releases
    are those whose chosen archive has the most strong hits (weak hits count only when no release has a
    strong one: measured, a single weak hit otherwise sent MSL Extras to a 2006 release in a 2009 game).
    Releases are decided per family because the patch releases hold only some libraries (no Mathlib),
    as a patched installation does. Among a family's best releases, to keep a game's libraries on one
    release where the evidence allows: the release with the most WEIGHT (the sum, over the families it
    is among the best for, of their strong hits); then the default release (the one variant C uses);
    then the earliest (RELEASE_ORDER). A family with weak hits only takes the game's main release (the
    one with most weight) if that release has weak hits for it, else it is not loaded. Best releases with exactly the same hits are listed in release_tied.
    Each family's entry is the chosen release's entry plus: release, release_tied, default_hits
    [strong, weak] (what C's release gives), releases {release: [strong, weak, archive]}."""
    game, cw_slim = Path(game), Path(cw_slim)
    kit, order = kit or MW_KIT, order or RELEASE_ORDER
    FAMILIES = kit["families"]
    idx = idx if idx is not None else rom_index(game)
    roots = kit["roots"](cw_slim)
    rels = sorted(roots, key=lambda n: (order.index(n) if n in order else len(order), n))
    res = {rel: select_in(idx, roots[rel], cache, kit) for rel in rels}
    none = {"archive": "", "status": "none", "hits": 0, "weak_hits": 0, "runner_up": "", "only_winner": 0,
            "only_runner_up": 0, "same_code_as": [], "builds": {}}
    out, best, score, weak_only = {}, {}, {}, set()
    weight = collections.Counter()  # release -> strong hits of the families it is among the best for
    for fam in FAMILIES:
        sc = score[fam] = {rel: (res[rel][0][fam]["hits"], res[rel][0][fam]["weak_hits"]) for rel in rels if res[rel][0][fam]["archive"]}
        if not sc:
            continue
        strong = max(s for s, _ in sc.values())
        top = max(w for s, w in sc.values()) if not strong else strong
        best[fam] = [rel for rel in rels if rel in sc and sc[rel][0 if strong else 1] == top]
        if not strong:
            weak_only.add(fam)
        for rel in best[fam]:
            weight[rel] += strong
    main = sorted(weight, key=lambda x: (-weight[x], x != default, rels.index(x)))[0] if any(weight.values()) else ""
    for fam in FAMILIES:
        d = res[default][0][fam] if default else none
        if fam not in best:
            out[fam] = dict(d, release="", release_tied=[], default_hits=[0, 0], releases={})
            continue
        if fam in weak_only and main:  # weak hits do not choose a release: the game's main one, or nothing
            if main not in score[fam]:
                out[fam] = dict(d, archive="", status="none", hits=0, weak_hits=0, runner_up="", only_winner=0, only_runner_up=0,
                                same_code_as=[], release="", release_tied=[], default_hits=[d["hits"], d["weak_hits"]],
                                releases={x: [*score[fam][x], res[x][0][fam]["archive"]] for x in rels if x in score[fam]})
                continue
            best[fam] = [main]
        rel = sorted(best[fam], key=lambda x: (-weight[x], x != default, rels.index(x)))[0]
        same = [x for x in best[fam] if x != rel and res[x][1][fam] == res[rel][1][fam]]
        out[fam] = dict(res[rel][0][fam], release=rel, release_tied=same, default_hits=[d["hits"], d["weak_hits"]],
                        releases={x: [*score[fam][x], res[x][0][fam]["archive"]] for x in rels if x in score[fam]},
                        dir=roots[rel].relative_to(cw_slim).as_posix())
    return out


RELEASE_ORDER = [  # cw_slim, oldest first (by the dates in the folder names and the version numbers)
    "DS-1_2", "DS-1_2_sp2", "DS-1_2_sp3", "DS-1_2_sp4", "DS-2_0-20060410", "DS-2_0_patch2-20060602",
    "DS-2_0_patch4-20060705", "DS-2_0_sp1", "DS-2_0_sp1_patch2-20061122", "DS-2_0_sp1_patch5-20070420",
    "DS-2_0_sp1_patch6-20070713", "DS-2_0_sp1_patch7-20070807", "DS-2_0-sp2-20071025", "DS-2_0-sp2-patch3-20080610",
    "DS-2_0-sp2-patch4-20090603", "DSi-1_1-patch1-20090525", "DSi-1_3-patch1-20100615", "DSi-1_6-patch1-20110721"]
DEFAULT_RELEASE = "DS-2_0_sp1_patch5-20070420"


def main():
    ap = argparse.ArgumentParser(description="Choose the CodeWarrior build (and with --releases the release) of each library for one game.")
    ap.add_argument("game")
    ap.add_argument("--json")
    ap.add_argument("--releases", help="the cw_slim folder: also choose the release per library (variant D)")
    ap.add_argument("--nns", help="the nitrosystem_slim folder: choose the NitroSystem build and release per library instead (variant E)")
    ap.add_argument("--cache", help="folder for parsed archives (speeds up --releases)")
    a = ap.parse_args()
    cache = Path(a.cache) if a.cache else None
    if a.nns:
        sel = select_release(a.game, a.nns, None, cache, NNS_KIT, NNS_ORDER)
    else:
        sel = select_release(a.game, a.releases, DEFAULT_RELEASE, cache) if a.releases else select(a.game, cache)
    for fam, r in sel.items():
        print(f"{fam:<11} {r['status']:<10} {r['archive'] or '-':<30} strong {r['hits']:<4} weak {r['weak_hits']:<3} "
              f"runner-up {r['runner_up'] or '-':<30} only winner {r['only_winner']:<4} only runner-up {r['only_runner_up']}")
        if a.releases or a.nns:
            print(f"            release {r['release'] or '-'} (default gives {r['default_hits'][0]}+{r['default_hits'][1]}; same hits: {len(r['release_tied'])})")
            print("            " + ", ".join(f"{x}={v[0]}+{v[1]}" for x, v in r["releases"].items()))
        else:
            print("            " + ", ".join(f"{n.replace('_LE', '').replace('.a', '')}={s}+{w}" for n, (s, w) in r["builds"].items()))
    if a.json:
        Path(a.json).write_text(json.dumps(sel, indent=1))


if __name__ == "__main__":
    main()
