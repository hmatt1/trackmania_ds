#!/usr/bin/env python3
"""Print which release of NitroSystem and of the other middleware each DS ROM under a folder was linked with.

    python tools/fleet/rom_mw.py <folder> [--coll DIR] [--only NAME,NAME] [--min-hits N] [--detail] [--tsv]
                                          [--starts auto|on|off] [--cache DIR]

    <folder>    searched recursively for *.nds, *.srl, *.dsi and *.ids (a single ROM file works too)
    --coll      the folder holding the *_slim folders of releases (default: the one beside this project)
    --only      only these products (names as printed, e.g. NitroSystem,NitroDWC)
    --min-hits  a product without a tag is reported from this many strong hits of its own on (default 3;
                the other tests are in the text of scan)
    --detail    two more lines per library: release, build, hits, and the hits of every release
    --tsv       tab-separated, one row per ROM and product
    --starts    the start test of rom_cw.py, applied per product (default auto)

It is rom_cw.py's method with another product in the place of CodeWarrior: the functions of every archive
of every release are looked for in the ROM's ARM9 program and overlays, the fleet's rules (select_mw.py)
choose the build and the release per library, and the releases that fit are grouped into candidates. The
ROM is searched once for all products. What a verdict means is in rom_cw.md; what was measured for the
middleware is in rom_mw.md.

The products are the *_slim folders beside this project except cw_slim: NitroSystem with the fleet's own
kit (variant E), every other folder with one kit made from its files (see generic_kit); the releases of
nitromiddleware_slim are one product per library (libVCT, libVX, ...).

A ROM also names some of its middleware itself, in "[SDK+vendor:name version]" strings (fleet.py). They are
printed beside the product they belong to, with the releases that hold the same string, so that the two
ways of telling can be compared: the tag is what the library says of itself, the verdict is what its code
looks like. NitroSystem has no tag.
"""
import argparse
import collections
import hashlib
import pickle
import re
import struct
import sys
import time
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
import fleet  # noqa: E402
import rom_cw as R  # noqa: E402
import select_mw as S  # noqa: E402

MIN_HITS = 3
MIN_SHARE, LOW_SHARE = 0.05, 0.30  # see scan
# Not marked weak on a small share: nearly every game links NitroSystem, a small part of large libraries
# (share 6% to 100% over 200 ROMs), and its choice from a bare ROM was checked against the fleet's (rom_mw.md).
NEVER_WEAK = {"NitroSystem"}
# A larger least share for a product whose code is found in games that cannot hold it: the ppwlobby add-on
# was reported in 10 unrelated games of a sample of 259 at 5% to 23%, and at 100% in the one game that has it.
MIN_SHARE_OF = {"NitroDWC-addon-ppwlobby": LOW_SHARE}
DATE = re.compile(r"(?<!\d)((?:19|20)\d{6})(?!\d)")
NAMES = {"nitrowifi_slim": "NitroWiFi", "nitrodwc_slim": "NitroDWC", "nitrocrypto_slim": "NitroCrypto",
         "dsprotect_slim": "DSProtect", "twldwc_slim": "TwlDWC", "twlwifi_slim": "TwlWiFi"}
PER_LIBRARY = {"nitromiddleware_slim"}  # a folder of unrelated libraries: one product per release-name prefix
# The product a tag belongs to, by its text. Only used to print a tag beside its product; a tag no line
# claims is printed on its own. [SDK+UBIQUITOUS:CPS] and [..:SSL] are in every WiFi release of both
# generations and name neither: they are left unclaimed.
TAG_PRODUCT = [(r":DWC-DL5|:DWC5", "TwlDWC"), (r":DWC", "NitroDWC"), (r":\d[\d.]*_DWC_", "NitroDWC"), (r":WiFi3", "TwlWiFi"),
               (r":WiFi", "NitroWiFi"), (r":libVCT", "libVCT"), (r":Mobiclip", "libMobiclip"),
               (r":VX\]", "libVX"), (r":libASR", "libASR"), (r":CRYPTO", "NitroCrypto")]


class Product:
    def __init__(self, name, slim, kit, order=None, default=None):
        self.name, self.slim, self.kit, self.default = name, slim, kit, default
        self.roots = kit["roots"](slim)
        order = order or sorted(self.roots, key=lambda r: ((DATE.search(r) or [0, "0"])[1], r))
        self.order = [r for r in order if r in self.roots] + sorted(set(self.roots) - set(order))
        self.bodies = set()


def rom_archives(rel):
    """The archives of a release folder that a retail game links: those in a folder "Rom" under a folder
    named ARM9... (as fleet.py reads them; not Debug, not Release). A release without such a folder gives
    every archive outside folders named Debug or Release (BlendMagic). A file that is byte for byte in the
    release twice under one name (NitroDWC 3.1 plus6 keeps a copy under build/) is taken once."""
    rom, other = [], []
    for f in sorted(rel.rglob("*.a")):
        parts = [x.lower() for x in f.relative_to(rel).parts[:-1]]
        if len(parts) >= 2 and parts[-1] == "rom" and parts[-2].startswith("arm9"):
            rom.append(f)
        elif "debug" not in parts and "release" not in parts:
            other.append(f)
    seen, out = set(), []
    for f in sorted(rom or other, key=lambda f: (len(f.parts), f)):
        key = (f.name, hashlib.sha1(f.read_bytes()).digest())
        if key not in seen:
            seen.add(key)
            out.append(f)
    return out


def release_libraries(slim):
    """{release: {library: [(build name, path)]}} for the release folders of slim that hold archives.
    The library is the archive's file name up to its first dot; the build is named by the file, or by
    "<folder>/<file>" where the release holds the file name in several folders."""
    per = {}
    for rel in sorted(p.name for p in slim.iterdir() if p.is_dir()):
        files = rom_archives(slim / rel)
        count = collections.Counter(f.name for f in files)
        fams = collections.defaultdict(list)
        for f in files:
            fams[f.name.split(".")[0]].append((f.name if count[f.name] == 1 else f"{f.parent.parent.name}/{f.name}", f))
        if fams:
            per[rel] = dict(fams)
    return per


def components(per):
    """The releases in groups that share a library name, directly or through another release: [[release]].
    Releases in different groups are different products (NitroDWC and its ppwlobby add-on)."""
    groups = []  # [(library names, [release])]
    for rel, fams in per.items():
        names, rels = set(fams), [rel]
        for g in [g for g in groups if g[0] & names]:
            groups.remove(g)
            names |= g[0]
            rels += g[1]
        groups.append((names, sorted(rels)))
    return sorted((g[1] for g in groups), key=lambda rs: (-len(rs), rs))


def shared_name(rels):
    """What the names of a group of releases share, without a trailing version: the group's name."""
    if len(rels) == 1:
        return rels[0]
    n = next((i for i, c in enumerate(zip(*rels)) if len(set(c)) > 1), min(map(len, rels)))
    return rels[0][:n].rstrip("-_0123456789") or rels[0]


def generic_kit(slim, per):
    """A kit (select_mw.py) for the releases given (release_libraries), read from their files alone.
      library   the archive's file name up to its first dot: libdwcbase.a, libdwcbase.thumb.a and
                libdwcbase.TWL.HYB.a are builds of libdwcbase
      build     named by the file; by "<folder>/<file>" where the release holds the file name in several
                folders (libFSE keeps FSE.a in ARM9-TS.HYB, ARM9-TS.LTD, ...)
      type      thumb where ".thumb" is in that name, else arm
      plain     not a TWL (HYB, LTD) or .tcm build: those are taken only when the hits say so"""
    by_root = {slim / rel: fams for rel, fams in per.items()}
    names = {p: n for fams in per.values() for bs in fams.values() for n, p in bs}
    special = re.compile(r"\.TWL\.|\.HYB|\.LTD|\.tcm\.", re.I)
    return dict(
        families=sorted({f for fams in per.values() for f in fams}),
        archives=lambda root, fam: [p for _, p in by_root.get(root, {}).get(fam, [])],
        name=lambda root, p: names[p],
        type=lambda fam, name: "thumb" if ".thumb" in name.lower() else "arm",
        plain=lambda name: not special.search(name),
        tie=lambda name: ".thumb" in name.lower(),
        typed=lambda fam, t: f"{fam}.thumb.a" if t == "thumb" else f"{fam}.a",
        roots=lambda _slim: {rel: slim / rel for rel in per},
    )


def nns_kit():
    """The fleet's NitroSystem kit, with the folder listings kept (they are asked for again for every ROM)."""
    memo = {}

    def archives(root, fam):
        if (root, fam) not in memo:
            memo[root, fam] = S.NNS_KIT["archives"](root, fam)
        return memo[root, fam]
    roots = {}
    return dict(S.NNS_KIT, archives=archives, roots=lambda slim: roots.setdefault(slim, S.nns_roots(slim)))


def products(coll, only=None, cw=False):
    """The products to look for: [Product]. cw: CodeWarrior too, first (identify_versions.py)."""
    out = []
    if cw and (coll / "cw_slim").is_dir():
        out.append(Product("CodeWarrior", coll / "cw_slim", S.MW_KIT, S.RELEASE_ORDER, S.DEFAULT_RELEASE))
    if (coll / "nitrosystem_slim").is_dir():
        out.append(Product("NitroSystem", coll / "nitrosystem_slim", nns_kit(), S.NNS_ORDER))
    for slim in sorted(p for p in coll.iterdir() if p.is_dir() and p.name.endswith("_slim") and p.name not in ("cw_slim", "nitrosystem_slim")):
        per = release_libraries(slim)
        groups = {}
        if slim.name in PER_LIBRARY:
            for r in per:
                groups.setdefault(r.split("-")[0], []).append(r)
        else:  # the largest group has the folder's name, a smaller one what its releases' names share
            for i, rs in enumerate(components(per)):
                groups[NAMES.get(slim.name, slim.name[:-len("_slim")]) if i == 0 else shared_name(rs)] = rs
        for name, rs in sorted(groups.items()):
            out.append(Product(name, slim, generic_kit(slim, {r: per[r] for r in rs})))
    out = [p for p in out if p.roots and (not only or p.name.lower() in only or p.name == "CodeWarrior")]
    return out


def load(prods, cache):
    """Fill each product's bodies and return rom_cw's anchors over all of them: (anchors, functions,
    functions without an anchor)."""
    for p in prods:
        p.bodies = R.load_bodies(p.slim, cache, p.kit)
    return R.load_anchors(None, cache, bodies=set().union(*(p.bodies for p in prods)) if prods else set())


def tag_carriers(coll, cache):
    """{tag: [slim/release]} for every release of every *_slim folder but the compilers (fleet.py's
    middleware_releases), kept in the cache folder while no archive's size or date changes."""
    files = sorted(f for c in coll.iterdir() if c.is_dir() and c.name.endswith("_slim") and c.name != "cw_slim" for f in c.rglob("*.a"))
    sig = hashlib.sha1("\n".join(f"{f}|{f.stat().st_size}|{f.stat().st_mtime_ns}" for f in files).encode()).hexdigest()
    cp = cache / f"tags.{sig[:16]}.pickle" if cache else None
    if cp and cp.exists():
        return pickle.loads(cp.read_bytes())
    out = collections.defaultdict(list)
    for rel, tags in fleet.middleware_releases(coll).items():
        for t in tags:
            out[t].append(rel)
    out = dict(out)
    if cp:
        cache.mkdir(parents=True, exist_ok=True)
        cp.write_bytes(pickle.dumps(out))
    return out


def rom_tags(mods):
    """{tag: [module]} of a ROM, as fleet.read_rom finds them."""
    out = collections.defaultdict(list)
    for m in mods:
        for t in sorted(set(fleet.TAG.findall(m.code))):
            out[t.decode("ascii")].append(m.name)
    return dict(out)


def tag_product(tag):
    return next((name for pat, name in TAG_PRODUCT if re.search(pat, tag)), "")


def build(fam, archive):
    """A build's name without what the library's name already says: libnnsfnd.thumb.a -> thumb."""
    s = archive[:-2] if archive.endswith(".a") else archive
    i = s.find(fam)
    s = (s[:i].split("/")[0] + "/" if "/" in s[:i] else "") + s[i + len(fam):] if i >= 0 else s
    return s.strip("._/") or "arm"


def scan(path, anchors, prods, cache, carriers, start_test="auto", min_hits=MIN_HITS):
    """Everything said of one ROM: dict(code, title, tags {tag: [module]}, products {name: rom_cw.verdict's
    dict plus text, libs, share, tags, tag_releases, agrees, reported, why, weak}). Raises ValueError, OSError
    for a file that cannot be read. A product is left out when the ROM holds none of its functions.

    Whether a product is REPORTED. Finding some of a product's functions does not show the product is there:
    short functions repeat, and products hold each other's code (TwlDWC holds most of NitroDWC and the WiFi
    libraries; libMobiclip and libVX share a decoder). So:
      share     the strong hits as a part of all functions of 32 bytes or more in the builds chosen (of the
                libraries decided on strong hits)
      tagged    the ROM carries a tag of the product: reported whatever the code says
      else      reported when it has min_hits strong hits, a share of MIN_SHARE, and min_hits functions that
                no product reported before it holds. The products are taken in this order: tagged, then by
                share, largest first. `why` says which test failed.
      weak      reported without a tag on a share under LOW_SHARE: to be read as "code like it is there"
                (not NitroSystem: see NEVER_WEAK)
    CodeWarrior is always reported and takes no part in this."""
    code, title, mods = R.modules(path)
    found, memo = R.find(mods, anchors), {}
    tags = rom_tags(mods)
    have, out = set(found), {}
    own = {p.name: {k for k in have & p.bodies if len(k[1]) >= S.STRONG_SIZE} for p in prods}
    for p in prods:
        claimed = sorted(t for t in tags if tag_product(t) == p.name)
        if have.isdisjoint(p.bodies) and not claimed:
            continue
        r = R.verdict(found, mods, p.slim, cache, p.roots, p.order, start_test, p.kit, p.default, memo, brief=p.name != "CodeWarrior")
        r["libs"] = {f: ((R.short(s["archive"]) if p.name == "CodeWarrior" else build(f, s["archive"])) + ("" if s["status"] in R.DECIDED else "~"), s["hits"], s["weak_hits"])
                     for f, s in r["sel"].items() if s["archive"]}
        if not (r["libs"] or claimed):
            continue
        # the tag: the releases that carry every tag of the product that any release carries
        sets = [{c.split("/")[1] for c in carriers.get(t, []) if c.split("/")[0] == p.slim.name} for t in claimed]
        r["tags"], r["tags_unheld"] = claimed, [t for t, cs in zip(claimed, sets) if not cs]
        # the ROM names a version (a tag with a number) that no release held carries: what fits is the nearest held
        r["other_version"] = any(re.search(r"\d", t.split(":", 1)[-1]) for t in r["tags_unheld"])
        r["tag_releases"] = [rel for rel in p.order if sets and all(rel in cs for cs in sets if cs) and any(sets)]
        r["agrees"] = "" if not r["tag_releases"] or r["tags_unheld"] or not r["fit"] else ("yes" if set(r["tag_releases"]) & set(r["fit"]) else "no")
        total = 0
        for f, s in r["decided"].items():
            arch = R.archive_path(p.kit, p.roots[s["release"]], f, s["archive"])
            total += sum(len(k[1]) >= S.STRONG_SIZE for k in S.archive_table(arch, cache)) if arch else 0
        r["share"] = r["strong"] / total if total else 0.0
        n = len(r["decided"])
        r["part"] = {rel: k for rel in r["fit"] for k in [sum(bool(p.kit["archives"](p.roots[rel], f)) for f in r["decided"])] if k < n}
        r["text"] = verdict_text(r, p.order)
        r["own"], r["unshared"], r["why"], r["weak"] = len(own[p.name]), len(own[p.name]), "", False
        out[p.name] = r
    explained = set()
    for name in sorted(out, key=lambda n: (not out[n]["tags"], -out[n]["share"])):
        r = out[name]
        if name == "CodeWarrior":
            continue
        r["unshared"] = len(own[name] - explained)
        if not r["tags"]:
            r["why"] = (f"{r['strong']} strong hits, too few to say it is there" if r["strong"] < min_hits else
                        f"{r['strong']} strong hits are {100 * r['share']:.0f}% of the builds chosen, too small a part" if r["share"] < MIN_SHARE_OF.get(name, MIN_SHARE) else
                        f"all but {r['unshared']} of its {r['own']} functions found are also in a product reported" if r["unshared"] < min_hits else "")
            r["weak"] = not r["why"] and r["share"] < LOW_SHARE and name not in NEVER_WEAK
        if not r["why"]:
            explained |= own[name]
    for r in out.values():
        r["reported"] = not r["why"]
    return dict(code=code, title=title, tags=tags, products=out)


def verdict_text(r, order):
    """rom_cw's verdict line, with a release that holds only some of the libraries found marked so."""
    def one(g):
        k = max((r["part"].get(rel, len(r["decided"])) for rel in g), default=0)
        return R.label(g, order) + (f" (holds {k} of the {len(r['decided'])} libraries found)" if k < len(r["decided"]) else "")
    gs = r["groups"]
    if r["verdict"] == "none fits":  # the release most libraries were chosen from: the nearest one held
        return f"none fits (nearest: {r['chosen']})"
    if len(gs) == 0:
        return r["verdict"]
    s = one(gs[0]) if len(gs) == 1 else f"{len(gs)} candidates: " + "  |  ".join(one(g) for g in gs)
    return "nearest held, the tag names a version not held: " + s if r.get("other_version") else s


def tag_text(r, carriers):
    """The tag part of a product's lines: what the tag says and whether the code agrees."""
    if not r["tags"]:
        return ""
    s = "tag " + " ".join(r["tags"])
    if r["tags_unheld"]:  # the version is not held: nothing to compare the code with
        return s + (" (no release held carries it)" if len(r["tags"]) == 1 else f" (no release held carries {' '.join(r['tags_unheld'])})")
    return s + " (carried by " + ", ".join(r["tag_releases"]) + ("; the code agrees" if r["agrees"] == "yes" else "; THE CODE DOES NOT AGREE" if r["agrees"] == "no" else "") + ")"


def lib_text(r):
    return ", ".join(f"{f} {b} {s}" + (f"+{w}" if w and not s else "") for f, (b, s, w) in r["libs"].items())


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("folder", type=Path)
    ap.add_argument("--coll", type=Path, default=fleet.ROOT.parent)
    ap.add_argument("--cache", type=Path, default=fleet.ROOT.parent / "fleet/_shared/mw_cache", help="parsed archives (shared with the fleet)")
    ap.add_argument("--only", default="")
    ap.add_argument("--min-hits", type=int, default=MIN_HITS)
    ap.add_argument("--detail", action="store_true")
    ap.add_argument("--tsv", action="store_true")
    ap.add_argument("--starts", choices=["auto", "on", "off"], default="auto")
    a = ap.parse_args()
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    files = [a.folder] if a.folder.is_file() else sorted(p for p in a.folder.rglob("*") if p.suffix.lower() in R.EXTS and p.is_file())
    t0 = time.time()
    prods = products(a.coll, {x.strip().lower() for x in a.only.split(",") if x.strip()})
    if not prods:
        sys.exit(f"no releases of any product under {a.coll} (give --coll)")
    anchors, n_bodies, n_without = load(prods, a.cache)
    carriers = tag_carriers(a.coll, a.cache)
    print(f"# {len(prods)} products ({', '.join(f'{p.name} {len(p.roots)}' for p in prods)} releases): {n_bodies} different library "
          f"functions, {n_without} without an anchor (not looked for); {time.time() - t0:.0f} s", file=sys.stderr)
    if a.tsv:
        print("\t".join(["game_code", "title", "product", "reported", "verdict", "candidates", "candidate_groups", "releases_that_fit",
                         "chosen_release", "libraries", "strong_hits", "share_percent", "functions_found", "not_shared", "weak", "tags", "tag_releases", "tag_agrees", "ties", "path", "note"]))
    tally = collections.Counter()
    for path in files:
        try:
            rom = scan(path, anchors, prods, a.cache, carriers, a.starts, a.min_hits)
        except (ValueError, OSError, struct.error) as e:
            print("\t".join([""] * 19 + [str(path), str(e)]) if a.tsv else f"?    {path}   ({e})")
            continue
        loose = sorted(t for t in rom["tags"] if not tag_product(t))
        if not a.tsv:
            print(f"{rom['code']:<4} {rom['title']:<12} {path}")
            if loose:
                print("       other tags: " + " ".join(loose))
        for name, r in rom["products"].items():
            if not r["reported"] and not a.detail and not a.tsv:
                continue
            tally[name] += r["reported"]
            verdict = r["text"] if r["reported"] else f"not reported: {r['why']}"
            if not r["libs"]:
                verdict = "no code of it found"
            if a.tsv:
                print("\t".join([rom["code"], rom["title"], name, "yes" if r["reported"] else "no", r["text"], str(len(r["groups"])),
                                 " | ".join(" ".join(g) for g in r["groups"]), " ".join(r["fit"]), r["chosen"], lib_text(r), str(r["strong"]), f"{100 * r['share']:.0f}", str(r["own"]), str(r["unshared"]), "weak" if r["weak"] else "",
                                 " ".join(r["tags"]), " ".join(r["tag_releases"]), r["agrees"],
                                 " || ".join(f"{x} / {y}: {t}" for x, y, t, _, _ in r["ties"]), str(path), "; ".join(x for x in (r["note"], r["why"]) if x)]))
                continue
            print(f"   {name:<12} {verdict}" + (f"   ({r['note']})" if r["note"] and r["reported"] else ""))
            if r["libs"]:
                print(f"       {lib_text(r)}; {r['strong']} strong hits, {100 * r['share']:.0f}% of the builds chosen"
                      + ("; WEAK: no tag and a small part, code like it may be the game's own" if r["weak"] else ""))
            if r["tags"]:
                print("       " + tag_text(r, carriers))
            if r["reported"]:
                for x, y, t, _, _ in r["ties"]:
                    print(f"       tie {x} / {y}: {t}")
            if a.detail:
                for f, s in r["sel"].items():
                    if not s["archive"] and not s["releases"]:
                        continue
                    print(f"       {f:<11} {s['status']:<10} {s['release'] or '-':<28} {s['archive'] or '-':<32} strong {s['hits']:<3} weak {s['weak_hits']}")
                    if s["releases"]:
                        print("                   " + "  ".join(f"{x}={v[0]}+{v[1]}" for x, v in s["releases"].items()))
    if not a.tsv:
        print(f"\n{len(files)} ROMs; reported in: " + ", ".join(f"{k} {n}" for k, n in sorted(tally.items()) if n) + f"   ({time.time() - t0:.0f} s)")


if __name__ == "__main__":
    main()
