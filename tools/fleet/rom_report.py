#!/usr/bin/env python3
"""Per ROM: which SDK, CodeWarrior release, NitroSystem release and middleware the files say it links.

  python tools/fleet/rom_report.py <fleet.toml> <run results folder in results/> <out.md>

Reads fleet.toml (SDK version and middleware, from stamps in the ROM), the run's mw_selection.csv
(CodeWarrior libraries: variant D; NitroSystem: variant E; both chosen by counting matching functions)
and summary.csv (functions the auto matcher named in run E1). Writes a Markdown report: what the pieces
are, a table with a row per ROM, the evidence per ROM, and the ROMs that were not run. Adds nothing that
is not in those files; the "compiler build to try" is the mwccarm build with the name of the release the
runtime library was chosen from, where one exists (a pairing by name, not a measurement).
"""
import collections, csv, sys, tomllib
from pathlib import Path

CW_FAMILIES = ["MSL_C", "MSL_CPP", "MSL_Extras", "Runtime", "FP"]
NNS_FAMILIES = ["fnd", "g2d", "g3d", "gfd", "mcs", "snd"]
COMPILER = {  # cw_slim release -> mwccarm build of the same name
    "DS-1_2": "1.2/base", "DS-1_2_sp2": "1.2/sp2", "DS-1_2_sp3": "1.2/sp3", "DS-1_2_sp4": "1.2/sp4",
    "DS-2_0-20060410": "2.0/base", "DS-2_0_sp1": "2.0/sp1", "DS-2_0_sp1_patch2-20061122": "2.0/sp1p2",
    "DS-2_0_sp1_patch5-20070420": "2.0/sp1p5", "DS-2_0_sp1_patch6-20070713": "2.0/sp1p6",
    "DS-2_0_sp1_patch7-20070807": "2.0/sp1p7", "DS-2_0-sp2-20071025": "2.0/sp2",
    "DS-2_0-sp2-patch3-20080610": "2.0/sp2p3", "DS-2_0-sp2-patch4-20090603": "2.0/sp2p4",
    "DSi-1_1-patch1-20090525": "dsi/1.1p1", "DSi-1_3-patch1-20100615": "dsi/1.3p1",
}
DEFAULT_RELEASE = "DS-2_0_sp1_patch5-20070420"

INTRO = """\
# What each ROM links: SDK, CodeWarrior, NitroSystem, middleware

Run `{run}`, {n} ROMs. Written by `tools/fleet/rom_report.py`; every value comes from `fleet.toml` and the
run's `mw_selection.csv` and `summary.csv`.

## How the pieces fit together

A DS game's ARM9 program is the game's own code plus libraries, joined by the linker into one file. To
rebuild a ROM byte for byte ("to match"), every piece must be the one the developer had.

| Piece | What it is | Who made it | How we know the version |
|---|---|---|---|
| **Compiler** (`mwccarm`) | Turns the game's C/C++ source into machine code. Part of CodeWarrior for DS. | Metrowerks / Freescale | **Not known from the ROM.** Nothing in the ROM names it. See "Compiler" below. |
| **CodeWarrior libraries** | The C and C++ standard library (`MSL_C`, `MSL_CPP`, `MSL_Extras`), the compiler's runtime helpers (`Runtime`) and software floating point (`FP`). They ship with the compiler, as prebuilt archives. | Metrowerks / Freescale | No stamp. Chosen by counting library functions whose bytes are found in the ROM. |
| **SDK** (NitroSDK for DS, TwlSDK for DSi-era titles) | The system libraries: graphics, sound, file system, wireless, card access (`libos.a`, `libgx.a`, ...). Every game links it. | Nintendo | **Stamped.** The ROM holds the SDK version number; it is the same number as in the SDK folder's `crt0.o`. |
| **NitroSystem** | Optional higher-level libraries on top of the SDK: 2D and 3D graphics, sound, memory (`libnnsg2d.a`, `libnnsg3d.a`, `libnnssnd.a`, `libnnsfnd.a`, ...). Many games link some of them. | Nintendo | No stamp. Chosen like the CodeWarrior libraries. |
| **Middleware** | Optional extras: Wi-Fi Connection (`DWC`), the Wi-Fi stack (`WiFi`, with `CPS` and `SSL`), voice chat (`VCT`), video (`Mobiclip`, `VX`), crypto. | Nintendo and others | **Stamped.** Each leaves a tag string in the ROM, usually with its version and build date. |

How they depend on each other:

- The SDK, NitroSystem and the middleware are **prebuilt**: the developer linked the archives as shipped.
  Their functions are in the ROM byte for byte, so the right release is the one whose bytes are there. The
  compiler does not matter for them.
- The **game's own code** is what the compiler produced. To match it you need the source (written again
  by decompiling) and the same compiler build with the same options.
- The **CodeWarrior libraries** come in the box with the compiler, so the release they are from is the
  best hint to the compiler build the developer used.
- Each library exists in several **builds** of one release: ARM or Thumb code (two instruction sets of the
  CPU), and for CodeWarrior also "interworking" (`Ai`) and other variants. A game links one build of each
  CodeWarrior library; of a NitroSystem library it can link both.

## How to read the tables

**Stamped values** (SDK, middleware) are read, not estimated. A middleware tag can still name a version
that is not in the collections; those are listed as "not in the collections".

**Counted values** (CodeWarrior, NitroSystem) are the release with the most functions found in the ROM. A
function counts as a strong hit when a ROM function of the same size (32 bytes or more) has the same
bytes with call targets and addresses masked; 16 to 31 bytes is a weak hit. The status says how firm the
choice of build is:

| Status | Meaning |
|---|---|
| clear | One build has hits the others lack. |
| same-code | Another build has exactly the same hits; the code found is the same in both, so the choice cannot change a match. |
| ambiguous | Another build has hits of its own that the chosen one lacks. Flagged. |
| weak | Only weak hits. The build is taken from the game's other libraries. |
| none | No hit: the library is taken as not linked. |

Limits that apply to every counted value:

- Neighbouring releases often hold the same code. Then several releases have the same hits; the report
  names the one chosen and lists the others under "same hits in". Any of them is equally supported.
- When nothing decides, CodeWarrior falls back to `{default}` (the release the stock manifest names). A
  CodeWarrior release with few hits may be that fallback and no finding.
- A release that is not in the collections cannot be chosen. A game built with one gets its nearest
  neighbour here.
- The counts say which library *bytes* are in the ROM. They do not prove the game was built with that
  release's compiler.

## Compiler

The ROM does not record the compiler. The column "compiler build to try" names the `mwccarm` build that
has the same name as the CodeWarrior release in the table (for example release `DS-2_0-sp2-20071025`,
build `2.0/sp2`). This is a pairing by name: the libraries ship with the compiler, so it is the first build
to try. It has not been tested by compiling anything. Where other releases have the same hits (see "Open
points"), their builds are as likely. Where the release has no build of the same name in `mwccarm`, or
no release was found, the column is empty.

"""


def short(rel):
    return rel.split("/")[-1]


def main():
    fleet, run, out = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    t = tomllib.load(open(fleet, "rb"))
    sel = collections.defaultdict(dict)
    for r in csv.DictReader(open(run / "mw_selection.csv", encoding="utf-8")):
        sel[(r["slug"], r["variant"])][r["family"]] = r
    named = {r["slug"]: r for r in csv.DictReader(open(run / "summary.csv", encoding="utf-8"))
             if r["variant"] == "E" and r["run"] == "1" and r["result"] == "ok"}
    nnsfit = collections.defaultdict(list)  # slug -> rows of nns_mix.py's summary, when it was run
    fp = run / "analysis" / "nns_mix.summary.tsv"
    if fp.exists():
        for x in csv.DictReader(open(fp, encoding="utf-8"), delimiter="\t"):
            nnsfit[x["slug"]].append(x)

    cwties = {}  # slug -> row of cw_ties.py, when it was run
    fp = run / "analysis" / "cw_ties.tsv"
    if fp.exists():
        cwties = {x["slug"]: x for x in csv.DictReader(open(fp, encoding="utf-8"), delimiter="\t")}

    def nofit(slug):
        return [x["library"] for x in nnsfit[slug] if x["fits_columns"] == "none"]

    roms = sorted(t["rom"], key=lambda r: r["slug"])
    ran = [r for r in roms if r["slug"] in named]
    L = [INTRO.format(run=run.name, n=len(ran), default=DEFAULT_RELEASE)]

    def firm(s):
        return s and s["status"] in ("clear", "same-code", "ambiguous") and s["release"]

    def releases_of(s):  # release -> strong hits, for every release that holds the library
        out = {}
        for x in s["all_releases"].split():
            n, h = x.rsplit("=", 1)
            out[n] = int(h.split("+")[0])
        return out

    def cw_parts(slug):
        """(the release picked, [(family, release, kind, text)]) for the libraries chosen elsewhere.
        The release picked is the runtime's (the C library's when the runtime was not found). kind:
          inherited  the picked release's folder has no archive of that library
          tie        the picked release has the same hits; a tie rule named the other
          differs    the other release has more hits"""
        d = sel.get((slug, "D"), {})
        fams = {f: d[f] for f in CW_FAMILIES if firm(d.get(f))}
        lead = max((f for f in ("Runtime", "MSL_C") if f in fams), key=lambda f: int(fams[f]["strong_hits"]), default=None)
        main = fams[lead]["release"] if lead else None
        other = []
        for f, s in fams.items():
            if main is None or s["release"] == main:
                continue
            here = releases_of(s)
            if main not in here:
                other.append((f, s["release"], "inherited", f"{f} inherited: not in this folder, taken from {s['release']}"))
            elif here[main] == int(s["strong_hits"]):
                other.append((f, s["release"], "tie", f"{f}: {s['release']} named by a tie rule, same hits here"))
            else:
                other.append((f, s["release"], "differs", f"{f}: {s['release']} has {s['strong_hits']} hits, this release {here[main]}"))
        return main, fams, other, lead

    def cw_cell(slug):
        main, fams, other, _ = cw_parts(slug)
        if not fams:
            return "not found"
        if main is None:
            return "<br>".join(f"{s['release']} ({f})" for f, s in fams.items())
        return "<br>".join([main] + [t for _, _, _, t in other])

    def fit(r):
        """Short notes on how well the pieces of one ROM fit together."""
        slug, notes = r["slug"], []
        main, fams, other, lead = cw_parts(slug)
        d = sel.get((slug, "D"), {})
        if main is None:
            notes.append(("CodeWarrior release not found", ""))
        else:
            s = fams[lead]
            n = 1 + len(s["release_tied"].split())
            ct = cwties.get(slug)
            if ct and ct["kind"] in ("same files", "same linked code"):
                notes.append(("CodeWarrior: several releases fit and give the same library code; the compiler build is not decided", f" ({ct['fitting']} releases)"))
            elif ct and ct["kind"] == "differ in linked code":
                notes.append(("CodeWarrior: several releases fit and differ by one weak hit", f" ({ct['fitting']} releases)"))
            elif ct and ct["kind"] == "none fits":
                notes.append(("CodeWarrior: no release has the most hits for every library", ""))
            elif not ct and n > 1:
                notes.append(("CodeWarrior release: other releases have the same hits", f" ({n} releases, {lead})"))
            if int(s["strong_hits"]) < 5:
                notes.append(("CodeWarrior release rests on fewer than 5 hits", f" ({s['strong_hits']}, {lead})"))
        for f, _, kind, _ in other:
            if kind == "inherited":
                notes.append(("a CodeWarrior library is inherited from an older release", f" ({f})"))
            elif kind == "differs":
                notes.append(("a CodeWarrior library points to another release", f" ({f})"))
        e = sel.get((slug, "E"), {})
        nrel = {e[f]["release"] for f in NNS_FAMILIES if firm(e.get(f))}
        if nofit(slug):
            notes.append(("a NitroSystem library is from a release not in the collections", f" ({', '.join(nofit(slug))})"))
        elif len(nrel) > 1:
            notes.append(("NitroSystem libraries from more than one release", f" ({len(nrel)})"))
        st = collections.Counter(m[2] for m in r.get("middleware", []))
        if st["none"]:
            notes.append(("a middleware version is not in the collections", f" ({st['none']} tags)"))
        if st["ambiguous"] or st["conflict"]:
            notes.append(("a middleware tag does not decide its release", ""))
        if any(s["status"] == "ambiguous" for s in list(d.values()) + list(e.values())):
            notes.append(("a library's build is ambiguous", ""))
        return list(dict.fromkeys(notes))

    def compiler_cell(slug):
        ct = cwties.get(slug)
        if ct and ct["fitting_releases"]:  # every release that fits all libraries; the one picked first
            main = cw_parts(slug)[0]
            rels = sorted(ct["fitting_releases"].split(), key=lambda x: x != main)
            builds = [COMPILER[x] for x in rels if x in COMPILER]
            return "<br>".join(builds) + ("<br>(no build of the name: " + ", ".join(x for x in rels if x not in COMPILER) + ")" if len(builds) < len(rels) else "")
        return COMPILER.get(cw_parts(slug)[0], "")

    def nns_cell(slug):
        e = sel.get((slug, "E"), {})
        rels = collections.defaultdict(list)
        for fam in NNS_FAMILIES:
            if firm(e.get(fam)):
                rels[e[fam]["release"].replace("NNS_Library-", "")].append(fam)
        cell = "<br>".join(f"{rel} ({', '.join(fs)})" for rel, fs in rels.items()) or "none found"
        if nofit(slug):
            cell += f"<br>not held: {', '.join(nofit(slug))} (the release named is the nearest)"
        return cell

    def mw_cell(r):
        used = [short(x) for x in r.get("releases", [])]
        missing = sorted({m[0].split(":", 1)[-1].rstrip("]") for m in r.get("middleware", []) if m[2] == "none"})
        amb = sorted({m[0].split(":", 1)[-1].rstrip("]") for m in r.get("middleware", []) if m[2] == "ambiguous"})
        parts = used + [f"{x} (not in the collections)" for x in missing] + [f"{x} (release not decided)" for x in amb]
        return "<br>".join(parts) or "none"

    L.append("## Every ROM at a glance\n")
    L.append("**CodeWarrior release** is the release the runtime or the C library was chosen from (whichever has more hits); a library chosen from another "
             "release is listed under it with the reason (\"inherited\" = the picked release's folder holds no archive "
             "of that library, so the one named is used). NitroSystem lists only libraries chosen on strong hits, in "
             "brackets. **Open points** says what is not settled for that ROM; the evidence is in the sections below.\n")
    fits = {r["slug"]: fit(r) for r in ran}
    tally = collections.Counter(c for v in fits.values() for c, _ in (v or [("nothing open", "")]))
    L.append("| Open point | ROMs |")
    L.append("|---|---|")
    for n, c in sorted(tally.items(), key=lambda kv: -kv[1]):
        L.append(f"| {n} | {c} |")
    L.append("")
    L.append("| ROM | SDK (stamped) | CodeWarrior release (counted) | Compiler build to try | NitroSystem release (counted) | Middleware (stamped) | Open points |")
    L.append("|---|---|---|---|---|---|---|")
    for r in ran:
        name = Path(r["file"]).stem
        L.append(f"| {name} | {r['sdk']} | {cw_cell(r['slug'])} | {compiler_cell(r['slug'])} | {nns_cell(r['slug'])} | {mw_cell(r)} | {'<br>'.join(c + t for c, t in fits[r['slug']]) or 'nothing open'} |")

    # --- ROMs whose CodeWarrior libraries were chosen from more than one release
    def per_release(s):
        out = {}
        for x in s["all_releases"].split():
            n, h = x.rsplit("=", 1)
            out[n] = int(h.split("+")[0])
        return out

    if cwties:
        kinds = collections.Counter(cwties[r["slug"]]["kind"] for r in ran if r["slug"] in cwties)
        L.append("\n## CodeWarrior: the releases that fit a ROM\n")
        L.append("Test (`tools/fleet/cw_ties.py`, 2026-11-16; `analysis/cw_ties.txt`): a release **fits** a ROM when it has the "
                 "most strong hits for every library the ROM links (a library its folder does not hold is not counted "
                 "against it). Where several fit, their archives are compared by what the ROM has of them (all hits of "
                 "16 bytes or more).\n")
        L.append("| Result | ROMs | Meaning |")
        L.append("|---|---|---|")
        for k, m in (("one release", "Only one release fits. Settled for the libraries"),
                     ("same files", "Several fit; the archives are the same files"),
                     ("same linked code", "Several fit; the archives differ, but not in any function found in the ROM. For matching the libraries the choice does not matter"),
                     ("differ in linked code", "Several fit and differ in one weak hit (Dr. Reiner Knizia's Brain Benders: `longjmp`, only in `DS-2_0_sp1` and `sp1_patch2`; Drawn to Life SpongeBob: `__call_static_initializers`, not in the two DSi folders)"),
                     ("none fits", "Final Fantasy III: one hit puts `MSL_CPP` on `DS-1_2`; every other library has most hits in `DS-1_2_sp4`")):
            L.append(f"| {k} | {kinds[k]} | {m} |")
        L.append("\nSo the library question is closed as far as the bytes go: where releases tie, they hold the same code for "
                 "that ROM. What stays open is the **compiler build**: every `mwccarm` build in the collection is a different "
                 "file (SHA-1 and build number differ), the ROM does not record the build, and the libraries cannot tell "
                 "builds apart. \"Compiler build to try\" in the table above lists the builds of all releases that fit, the "
                 "picked release first. Deciding between them needs source code of functions the game's developer "
                 "compiled; none is in the collections (`nitro/src` is SDK code, which Nintendo compiled).\n")
        groups = collections.Counter(cwties[r["slug"]]["fitting_releases"] for r in ran
                                     if r["slug"] in cwties and int(cwties[r["slug"]]["fitting"]) > 1)
        L.append("| Releases that fit | ROMs |")
        L.append("|---|---|")
        for g, c in groups.most_common():
            L.append(f"| {', '.join(g.split())} | {c} |")

    L.append("\n## CodeWarrior libraries from more than one release\n")
    L.append("No ROM here is evidence that a game mixed releases. Two causes explain every case "
             "(looked into 2026-11-15, `tools/fleet/release_diff.py`):\n")
    L.append("- **The release's folder has no FP archive.** The five newest folders of `cw_slim` (`DS-2_0-sp2-patch3`, "
             "`DS-2_0-sp2-patch4` and the three `DSi` ones) hold no `Mathlib` folder. They are not whole releases: "
             "`DSi-1_3-patch1` is 2 files, `DSi-1_6-patch1` is 24 archives without headers, the other three lack "
             "`Mathlib` and `Profiler`. So FP can only be chosen from an older folder, where six releases "
             "(`DS-2_0_sp1` to `DS-2_0-sp2`) have the same FP hits, and the fallback release is named. The FP archive "
             "is the same file (equal SHA-1, checked for `FP_fastI_v5t_LE.a`) in `DS-2_0_sp1_patch5`, `patch6`, "
             "`patch7` and `DS-2_0-sp2`. A game built with one of the five must have had its FP archive from "
             "an earlier install, so the FP entry is most likely no second release but the same toolchain. "
             "**Not confirmed:** that these patches install over the release before them (the collections hold no "
             "readme or installer that says so; the older patch folders, `DS-2_0_patch2` to `DS-2_0_sp1_patch7`, do "
             "hold FP archives), and what FP archive the full DSi releases ship (they are not in the collections). "
             "What the ROMs show: in all 12, every FP function the matcher named has the older archive's bytes, "
             "and in 10 of them no unnamed ROM function lies inside the placed FP objects (GoldenEye 007 has 1, "
             "Drawn to Life Collection 5).")
    L.append("- **One function decides.** A library with a single strong hit can land on another release than the "
             "rest. That is noise, not a finding.\n")
    L.append("| ROM | Release of the runtime | Library elsewhere | Why |")
    L.append("|---|---|---|---|")
    for r in ran:
        d = sel.get((r["slug"], "D"), {})
        fams = {f: d[f] for f in CW_FAMILIES if firm(d.get(f))}
        if len({s["release"] for s in fams.values()}) < 2 or "Runtime" not in fams:
            continue
        main_rel = fams["Runtime"]["release"]
        for f, s in fams.items():
            if s["release"] == main_rel:
                continue
            here = per_release(s)
            if main_rel not in here:
                why = f"the `{main_rel}` folder has no {f} archive; {s['strong_hits']} hits, the same in {len([1 for v in here.values() if v == max(here.values())])} releases"
            elif here[main_rel] == int(s["strong_hits"]):
                why = f"`{main_rel}` has the same {s['strong_hits']} hits; the choice between them is a tie rule"
            else:
                why = f"{s['strong_hits']} hits against {here[main_rel]} in `{main_rel}`"
            L.append(f"| {Path(r['file']).stem} | {main_rel} | {f}: {s['release']} | {why} |")

    if nnsfit:
        L.append("\n## NitroSystem libraries from a release not in the collections\n")
        L.append("Test per function (`tools/fleet/nns_mix.py`, 2026-11-16; details in `analysis/nns_mix.txt`): which releases "
                 "hold the bytes the ROM has. The nine folders with libraries hold seven different sets of archives, "
                 "the columns below. A column **fits** a library when no function is found in the ROM with another "
                 "column's bytes while this column holds other bytes for that name. A library that no column fits has "
                 "functions in an older form and functions in a newer form in one archive, so it was linked from an "
                 "archive that is in none of the folders. The collection has nothing dated between 2006-03-27 and "
                 "2007-03-14 and nothing after 2008-04-08.\n")
        L.append("| Column | Folders (same archive files) |")
        L.append("|---|---|")
        for i, c in enumerate(("20050901, 2_2-20051115", "patch-NitroSDK3_0-2-20050901, 3_0_Plus2-20060327", "20070314a", "20071126",
                               "patch1-20071126", "forTWL-20080408-jp", "forTWL-SDK5_0FCplus5-patch-20080408-jp")):
            L.append(f"| {i + 1} | {c} |")
        tested = [r for r in ran if nnsfit[r["slug"]]]
        bad = [r for r in tested if nofit(r["slug"])]
        L.append(f"\nOf {len(tested)} ROMs with a NitroSystem library, one column fits every library in {len(tested) - len(bad)}; "
                 f"{len(bad)} have a library that no column fits. \"Misses\" counts, per column 1 to 7, the functions found "
                 "with other bytes than that column's. Not looked at one by one: Elite Beat Agents, Ouendan 2, Scurge Hive, "
                 "Ivy the Kiwi, Ni no Kuni, Picross 3D, Sonic Colors.\n")
        L.append("| ROM | SDK | Library | Nearest release (the one named above) | Misses in columns 1 to 7 | The ROM's other libraries fit column |")
        L.append("|---|---|---|---|---|---|")
        for r in bad:
            rows = nnsfit[r["slug"]]
            ok = [set(x["fits_columns"].split(",")) for x in rows if x["fits_columns"] != "none"]
            common = ", ".join(sorted(set.intersection(*ok))) if ok else ""
            for x in rows:
                if x["fits_columns"] == "none":
                    L.append(f"| {Path(r['file']).stem} | {r['sdk']} | {x['library']} (`{x['archive']}`) | {x['chosen']} | {x['misses_per_column']} | {common or ('none in common' if ok else 'no other library')} |")
        L.append("\nReading (see `CHANGES.md`, \"NitroSystem libraries chosen from more than one release\"): the ROMs with SDK 3.0 to 3.2 "
                 "point to a release of 2006 or early 2007; Blue Dragon Plus, Final Fantasy The 4 Heroes of Light and Phantasy "
                 "Star Zero to a patch of `20071126` later than patch1; GoldenEye 007 most likely to a release after 2008-04; "
                 "TrackMania Turbo holds two generations (ARM `fnd`, `g2d`, `gfd` of 2007 and Thumb `g3d`, `snd` of about 2006) at two "
                 "places of its main module. That such releases exist under these names is not confirmed by any file.")

    L.append("\n## The evidence per ROM\n")
    L.append("Per library: release, archive (the build), status, strong + weak hits. \"Same hits in\" lists the other "
             "releases with the same count. Libraries with status none are left out.\n")
    for r in ran:
        slug = r["slug"]
        L.append(f"### {Path(r['file']).stem}\n")
        L.append(f"- File `{r['file']}`, game code {r['game_code']}, {r['overlays']} overlays. "
                 f"The auto matcher named {named[slug]['functions']} functions (run E1).")
        if r.get("notes"):
            L.append(f"- Notes on the dump: {'; '.join(r['notes'])}.")
        L.append(f"- **SDK** {r['sdk']}, folder `{r['sdk_folder']}`.")
        for title, variant, fams in (("CodeWarrior", "D", CW_FAMILIES), ("NitroSystem", "E", NNS_FAMILIES)):
            rows = [(f, sel.get((slug, variant), {}).get(f)) for f in fams]
            rows = [(f, s) for f, s in rows if s and s["status"] != "none"]
            if not rows:
                L.append(f"- **{title}**: no library found.")
                continue
            L.append(f"- **{title}**:")
            for f, s in rows:
                tied = f"; same hits in {s['release_tied'].replace(' ', ', ')}" if s["release_tied"] else ""
                L.append(f"  - {f}: {s['release'] or '(release not chosen)'}, `{s['archive']}`: {s['status']}, "
                         f"{s['strong_hits']} + {s['weak_hits']} hits{tied}")
        tags = [m for m in r.get("middleware", []) if m[2] != "sdk"]
        if tags:
            L.append("- **Middleware tags**:")
            for tag, _, status, rel, note in tags:
                what = {"used": f"release {short(rel)}", "covered": f"part of {short(rel)}",
                        "none": "no release in the collections has this tag",
                        "ambiguous": "several releases carry it; none chosen",
                        "conflict": f"only {short(rel)} carries it, with tags the ROM lacks; not loaded"}[status]
                L.append(f"  - `{tag}`: {what}{'. ' + note if note and status != 'conflict' else ''}")
        else:
            L.append("- **Middleware**: no tag in the ROM.")
        L.append("")

    rest = [r for r in roms if r["slug"] not in named]
    L.append("## ROMs in the inventory that were not run\n")
    L.append("| ROM | SDK (stamped) | Why |")
    L.append("|---|---|---|")
    for r in rest:
        why = "no SDK folder of this version in the collections" if r["status"] != "ready" else "`dsd init` fails on it"
        L.append(f"| {Path(r['file']).stem} | {r['sdk']} | {why} |")
    out.write_text("\n".join(L) + "\n", encoding="utf-8", newline="\n")
    print(f"wrote {out}: {len(ran)} ROMs, {len(rest)} not run")


main()
