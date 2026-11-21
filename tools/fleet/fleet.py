#!/usr/bin/env python3
"""The test fleet driver: every ROM against the SDK and middleware it was built with.

    python tools/fleet/fleet.py inventory
    python tools/fleet/fleet.py setup   [--only slug,slug]
    python tools/fleet/fleet.py run     [--only slug,slug] [--run-id ID] [--reps 2] [--jobs 3]
    python tools/fleet/fleet.py collect --run-id ID

inventory   Reads every ROM and every library release and writes fleet.toml (in the project root): which
            SDK folder and which middleware releases each ROM gets, and why. Nothing is extracted, linked
            or run; the ROMs and libraries are only read.
setup       For each "ready" ROM of fleet.toml, makes <collections>/fleet/<slug>/ as TEST_FLEET.md describes:
            tools/ and manifest/ are junctions to this project, src/vendor/ holds junctions to the SDK,
            CodeWarrior and middleware folders. Writes manifest.A.toml and manifest.B.toml, the stock
            manifest.toml with [rom] and the [lib.*] tables replaced. The two differ only in [lib.MW]:
            A reads NITRO_link, B the CodeWarrior release's own Lib folders. The ROM is not copied:
            [rom] base points at it in the collections. The collections are never written to.
run         Per game: dsd rom extract (once; extract/files is deleted), a fresh dsd init, then the auto
            matcher --reps times for A and for B. Each run's automatcher_log.toml, am.json and output go to
            <collections>/fleet/_results/<run id>/<slug>/<A1|A2|B1|B2>/. No matcher code is involved in
            choosing the variant: manifest.<variant>.toml is copied to manifest.toml before the run.
            Variants C, D and E are made here, after dsd init, by tools/fleet/select_mw.py: C and D choose
            the CodeWarrior build (D: and release) per game, E is D plus NitroSystem chosen the same way.
collect     Reads a run's results and writes summary.csv (one row per game, variant and run) and
            differences.csv (per game: run 1 against run 2 of each variant, and A1 against B1), to the
            results folder and to results/<run id>/ in this project.

Nothing here is taken from a folder or file name. Every pairing comes from bytes in the files:

  SDK         The ROM's ARM9 holds its SDK version word just before the "nitrocode" magic
              (21 06 C0 DE DE C0 06 21). Each SDK folder's lib/ARM9-TS/Rom/crt0.o holds the same word.
              A ROM gets the SDK folder whose word is equal. None equal: "no library".
  middleware  A library that wants to be identified links a "[SDK+vendor:name version]" string into the
              game. The same strings are in the library's archives. A ROM's tag is looked up in every
              release's ARM9 "Rom" archives:
                used        exactly one release carries the tag, and every tag that release carries is
                            in the ROM too
                sdk         the ROM's own SDK folder carries the tag (nothing to add)
                covered     several releases carry it, and one of them is already used for another tag
                ambiguous   several releases carry it and none is used: the tag cannot tell them apart
                conflict    the one release carrying it also carries tags the ROM does not have
                            (it bundles another library in a version the game did not link)
                none        no release carries the tag
              Only "used" releases go into a game's manifest. A library without a tag (NitroSystem, the
              CodeWarrior runtime) cannot be paired this way and is not decided here.

The ROM's code is searched decompressed: the ARM9 and every ARM9 overlay (both are LZ-compressed in most
retail ROMs).
"""
import argparse
import collections
import hashlib
import json
import os
import re
import shutil
import struct
import subprocess
import sys
import time
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
MAGIC = bytes.fromhex("2106c0dedec00621")
TAG = re.compile(rb"\[SDK\+[ -Z\\^-~]{3,60}\]")
SDK_COLLECTIONS = ("NitroSDK_collection", "TwlSDK_collection")


def ver(word):
    return f"{word >> 24}.{(word >> 16) & 255}.{word & 0xffff}"


def unblz(data, end):
    """Undo the backwards LZ of an ARM9 or overlay: data[:end] is the compressed image, its last 8 bytes the
    footer. Returns the image as it is in memory."""
    if end < 8 or end > len(data):
        return bytes(data)
    enc, extra = struct.unpack_from("<II", data, end - 8)
    hdr, enc_len = enc >> 24, enc & 0xffffff
    if not (8 <= hdr <= 11) or enc_len > end:
        return bytes(data)  # no footer here: not compressed
    out = bytearray(data[:end]) + bytearray(extra)
    src, dst, stop = end - hdr, end + extra, end - enc_len
    while src > stop:
        src -= 1
        flags = out[src]
        for _ in range(8):
            if src <= stop:
                break
            if flags & 0x80:
                src -= 2
                b1, b2 = out[src + 1], out[src]
                disp = (((b1 & 0xf) << 8) | b2) + 3
                for _ in range((b1 >> 4) + 3):
                    dst -= 1
                    out[dst] = out[dst + disp]
            else:
                src -= 1
                dst -= 1
                out[dst] = out[src]
            flags <<= 1
    return bytes(out)


def read_rom(path):
    """What the ROM itself says: game code, SDK version word, the tags and where each was found."""
    h = hashlib.sha1()
    with open(path, "rb") as f:
        rom = f.read()
    h.update(rom)
    code = rom[0xC:0x10].decode("ascii", "replace")
    off, _, ram, size = struct.unpack_from("<4I", rom, 0x20)
    arm9 = rom[off:off + size]
    i = arm9.find(MAGIC, 0, 0x8000)
    word = packed_end = None
    if i >= 8:
        packed_end, word = struct.unpack_from("<II", arm9, i - 8)
    packed = bool(packed_end)
    if packed:
        arm9 = unblz(arm9, packed_end - ram)
    tags = collections.defaultdict(list)
    for t in sorted(set(TAG.findall(arm9))):
        tags[t.decode("ascii")].append("arm9")
    fat_off = struct.unpack_from("<I", rom, 0x48)[0]
    ovt_off, ovt_size = struct.unpack_from("<II", rom, 0x50)
    n_ov = ovt_size // 32
    for k in range(n_ov):
        oid, _, _, _, _, _, fid, flags = struct.unpack_from("<8I", rom, ovt_off + 32 * k)
        a, b = struct.unpack_from("<II", rom, fat_off + 8 * fid)
        body = rom[a:b]
        if flags >> 24 & 1:
            body = unblz(body, len(body))
        for t in sorted(set(TAG.findall(body))):
            tags[t.decode("ascii")].append(f"ov{oid:03d}")
    return dict(sha1=h.hexdigest(), code=code, size=len(rom), word=word, packed=packed, overlays=n_ov, tags=dict(tags))


def sdk_folders(coll):
    """{version word: [folder]} from each SDK folder's own crt0.o."""
    out = collections.defaultdict(list)
    for c in SDK_COLLECTIONS:
        for d in sorted(p for p in (coll / c).iterdir() if p.is_dir()):
            crt0 = d / "lib/ARM9-TS/Rom/crt0.o"
            if not crt0.is_file():
                continue
            b = crt0.read_bytes()
            i = b.find(MAGIC)
            if i >= 4:
                out[struct.unpack_from("<I", b, i - 4)[0]].append(d)
    return out


def archive_tags(folder):
    """Every tag in the ARM9 Rom archives under folder."""
    tags = set()
    for f in folder.rglob("*.a"):
        parts = [x.lower() for x in f.relative_to(folder).parts]
        if "rom" in parts and any(x.startswith("arm9") for x in parts):
            tags |= {t.decode("ascii") for t in TAG.findall(f.read_bytes())}
    return tags


def middleware_releases(coll):
    """{release (collection/name): its tags}, for every *_slim collection but the compilers."""
    out = {}
    for c in sorted(p for p in coll.iterdir() if p.is_dir() and p.name.endswith("_slim") and p.name != "cw_slim"):
        for rel in sorted(p for p in c.iterdir() if p.is_dir()):
            out[f"{c.name}/{rel.name}"] = archive_tags(rel)
    return out


def stock_releases():
    """The middleware release folders the stock manifest.toml names, by [lib.X] table."""
    data = tomllib.loads((ROOT / "manifest.toml").read_text(encoding="utf-8"))
    out = {}
    for lib, table in data.get("lib", {}).items():
        m = re.match(r"src/vendor/([^/]+)/", table.get("prebuilt", [""])[0])
        if m and lib not in ("NitroSDK", "MW"):
            out[lib] = m[1]
    return out


def pair(rom_tags, sdk_tags, releases):
    """[(tag, status, release or '', note)] for a ROM's tags, by the rules in the module text."""
    carriers = {t: sorted(r for r, ts in releases.items() if t in ts) for t in rom_tags}
    used, rows = set(), {}
    for t in rom_tags:
        cs = carriers[t]
        if t in sdk_tags:
            rows[t] = ("sdk", "", "")
        elif not cs:
            rows[t] = ("none", "", "")
        elif len(cs) == 1:
            extra = sorted(releases[cs[0]] - set(rom_tags))
            if extra:
                rows[t] = ("conflict", cs[0], "also carries " + ", ".join(extra))
            else:
                rows[t] = ("used", cs[0], "")
                used.add(cs[0])
    for t in rom_tags:
        if t not in rows:
            hit = [r for r in carriers[t] if r in used]
            if hit:
                rows[t] = ("covered", hit[0], "")
            else:
                rows[t] = ("ambiguous", "", "carried by " + ", ".join(r.split("/")[1] for r in carriers[t]))
    return [(t, *rows[t]) for t in sorted(rom_tags)], sorted(used)


def slug(name):
    return re.sub(r"[^a-z0-9]+", "_", Path(name).stem.lower()).strip("_")


def q(s):
    return '"' + str(s).replace("\\", "\\\\").replace('"', '\\"') + '"'


def inventory(coll):
    sdks = sdk_folders(coll)
    sdk_tags = {d: archive_tags(d / "lib") for ds in sdks.values() for d in ds}
    releases = middleware_releases(coll)
    stock = stock_releases()
    roms = []
    for path in sorted(coll.glob("roms_*/*.nds")):
        print(f"  reading {path.name}", file=sys.stderr)
        roms.append((path, read_rom(path)))
    by_code = collections.Counter(r["code"] for _, r in roms)
    out = ROOT / "fleet.toml"
    counts = collections.Counter()
    with open(out, "w", encoding="utf-8", newline="\n") as f:
        f.write("# The fleet inventory, written by `python tools/fleet/fleet.py inventory`. Do not edit: run it again.\n")
        f.write("# How each pairing is made is in the text at the top of tools/fleet/fleet.py.\n")
        f.write("# Paths are relative to the collections folder (the one holding roms_*, *_collection, *_slim).\n#\n")
        f.write("# status       ready = its SDK folder exists; no library = no SDK folder has its version\n")
        f.write("# notes        facts about the dump that may mean it is not an untouched retail ROM\n")
        f.write("# middleware   one row per tag in the ROM: tag, where found, status, release, note\n")
        f.write("# stock_kept / stock_dropped / added   against the middleware the stock manifest.toml lists for every game\n\n")
        f.write("[sdk_folders]   # version read from each folder's lib/ARM9-TS/Rom/crt0.o\n")
        for w, ds in sorted(sdks.items()):
            f.write(f"{q(ver(w))} = [{', '.join(q(d.relative_to(coll).as_posix()) for d in ds)}]\n")
        f.write("\n[stock_middleware]   # the release folder each [lib.X] of the stock manifest.toml reads\n")
        for lib, rel in stock.items():
            f.write(f"{lib} = {q(rel)}\n")
        for path, r in roms:
            folders = sdks.get(r["word"], [])
            status = "ready" if len(folders) == 1 else ("no library" if not folders else "several SDK folders")
            counts[status] += 1
            notes = []
            if r["size"] & (r["size"] - 1):
                notes.append(f"file size {r['size']} is not a power of two")
            if by_code[r["code"]] > 1:
                notes.append(f"game code {r['code']} is shared by {by_code[r['code']]} ROMs here")
            if not r["code"].isalnum() or not r["code"].isupper():
                notes.append("game code is not four upper-case letters or digits")
            for word in ("patched", "translation", "clean rom", "hack"):
                if word in path.name.lower():
                    notes.append(f"file name contains '{word}'")
            rows, used = pair(r["tags"], sdk_tags[folders[0]] if len(folders) == 1 else set(), releases)
            used_names = {u.split("/")[1] for u in used}
            f.write("\n[[rom]]\n")
            f.write(f"slug = {q(slug(path.name))}\n")
            f.write(f"file = {q(path.relative_to(coll).as_posix())}\n")
            f.write(f"sha1 = {q(r['sha1'])}\n")
            f.write(f"game_code = {q(r['code'])}\n")
            f.write(f"sdk = {q(ver(r['word']) if r['word'] else 'not found')}\n")
            f.write(f"sdk_folder = {q(folders[0].relative_to(coll).as_posix() if len(folders) == 1 else '')}\n")
            f.write(f"status = {q(status)}\n")
            f.write(f"arm9_compressed = {str(r['packed']).lower()}\n")
            f.write(f"overlays = {r['overlays']}\n")
            f.write(f"notes = [{', '.join(q(n) for n in notes)}]\n")
            f.write(f"releases = [{', '.join(q(u) for u in used)}]\n")
            f.write(f"stock_kept = [{', '.join(q(v) for v in stock.values() if v in used_names)}]\n")
            f.write(f"stock_dropped = [{', '.join(q(v) for v in stock.values() if v not in used_names)}]\n")
            f.write(f"added = [{', '.join(q(u) for u in sorted(used_names - set(stock.values())))}]\n")
            f.write("middleware = [\n")
            for t, st, rel, note in rows:
                f.write(f"    [{q(t)}, {q(' '.join(r['tags'][t]))}, {q(st)}, {q(rel)}, {q(note)}],\n")
                counts["tag " + st] += 1
            f.write("]\n")
    print(f"wrote {out.relative_to(ROOT)}: {len(roms)} ROMs")
    for k, n in sorted(counts.items()):
        print(f"  {n:>4}  {k}")


# --- setup: one folder per game ---------------------------------------------------------------------

# The CodeWarrior release every game gets: the one of the stock manifest's compiler (2.0/sp1p5). The
# runtime has no tag, so it cannot be paired per game (CHANGES.md, "To revisit").
CW_RELEASE = "cw_slim/DS-2_0_sp1_patch5-20070420"
CW_VENDOR = "src/vendor/CW for NINTENDO DS V2.0/ARM_EABI_Support"
# Variant A: the NITRO_link folder, the builds cw_slim/<release>/manifest.toml says the tested games link.
NITRO_LINK = ("msl/MSL_C/MSL_ARM/Lib/MSL_C_NITRO_Ai_LE.a", "msl/MSL_C++/MSL_ARM/Lib/MSL_CPP_NITRO_Ai_LE.a",
              "msl/MSL_Extras/MSL_ARM/Lib/MSL_Extras_NITRO_Ai_LE.a",
              "Runtime/Runtime_ARM/Runtime_NITRO/Lib/NITRO_Runtime_Ai_LE.a", "Mathlib/lib/FP_fastI_v5t_LE.a")
# Variant B: the release's own Lib folders, every build.
CW_LIB_DIRS = ("msl/MSL_C/MSL_ARM/Lib", "msl/MSL_C++/MSL_ARM/Lib", "msl/MSL_Extras/MSL_ARM/Lib",
               "Runtime/Runtime_ARM/Runtime_NITRO/Lib", "Mathlib/lib")
# A middleware release's folders for the matcher: the ones the stock manifest reads, by shape.
MW_DIR = re.compile(r"(^|/)lib/(gamespy/)?ARM9-TS/Rom$")


def junction(link, target):
    """A directory junction link -> target (no admin rights needed). An existing link is kept."""
    import _winapi
    if os.path.lexists(link):
        return
    if not target.is_dir():
        raise FileNotFoundError(target)
    link.parent.mkdir(parents=True, exist_ok=True)
    _winapi.CreateJunction(str(target), str(link))


def fmt(v):
    if isinstance(v, bool):
        return str(v).lower()
    if isinstance(v, (int, float)):
        return str(v)
    if isinstance(v, list):
        return "[" + ", ".join(fmt(x) for x in v) + "]"
    return q(v)


def dump(d, f, name=""):
    """Write a dict as TOML: its plain values, then its tables."""
    plain = {k: v for k, v in d.items() if not isinstance(v, dict)}
    if name and plain:
        f.write(f"\n[{name}]\n")
    for k, v in plain.items():
        f.write(f"{k} = {fmt(v)}\n")
    for k, v in d.items():
        if isinstance(v, dict):
            dump(v, f, f"{name}.{k}" if name else k)


def release_dirs(rel_dir):
    """The matcher folders of a middleware release, relative to it, and the include folder beside each lib."""
    pre, inc = [], []
    for d in sorted(p for p in rel_dir.rglob("Rom") if p.is_dir()):
        r = d.relative_to(rel_dir).as_posix()
        if MW_DIR.search(r) and "build" not in r.split("/") and any(d.glob("*.a")):
            pre.append(r)
            i = rel_dir / r.split("lib/")[0] / "include"
            if i.is_dir() and i.relative_to(rel_dir).as_posix() not in inc:
                inc.append(i.relative_to(rel_dir).as_posix())
    return pre, inc


def setup_game(r, coll, fleet, stock):
    g = fleet / r["slug"]
    vendor = g / "src/vendor"
    vendor.mkdir(parents=True, exist_ok=True)
    junction(g / "tools", ROOT / "tools")
    junction(g / "manifest", ROOT / "manifest")
    junction(vendor / "NitroSDK", coll / r["sdk_folder"])
    cw = coll / CW_RELEASE / "ARM_EABI_Support"
    for d in ("msl", "Mathlib", "Runtime"):
        junction(g / CW_VENDOR / d, cw / d)
    junction(g / CW_VENDOR / "NITRO_link", fleet / "_shared/NITRO_link")
    libs = {"NitroSDK": stock["lib"]["NitroSDK"]}
    stock_name = {re.match(r"src/vendor/([^/]+)/", t["prebuilt"][0])[1]: k for k, t in stock["lib"].items()}
    for rel in r["releases"]:
        name = rel.split("/")[1]
        junction(vendor / name, coll / rel)
        pre, inc = release_dirs(coll / rel)
        libs[stock_name.get(name) or re.sub(r"\W", "_", name)] = dict(
            prebuilt=[f"src/vendor/{name}/{p}" for p in pre], include=[f"src/vendor/{name}/{i}" for i in inc])
    for variant, prebuilt in (("A", [f"{CW_VENDOR}/NITRO_link"]), ("B", [f"{CW_VENDOR}/{d}" for d in CW_LIB_DIRS])):
        data = {k: v for k, v in stock.items() if k not in ("rom", "lib")}
        data["rom"] = dict(name=r["slug"], long_name=Path(r["file"]).stem,
                           base=os.path.relpath(coll / r["file"], g).replace("\\", "/"), sha1=r["sha1"])
        data["lib"] = dict(libs, MW=dict(stock["lib"]["MW"], prebuilt=prebuilt))
        with open(g / f"manifest.{variant}.toml", "w", encoding="utf-8", newline="\n") as f:
            f.write(f"# Written by tools/fleet/fleet.py setup from the stock manifest.toml and fleet.toml. Variant {variant}:\n")
            f.write("# [lib.MW] reads " + ("NITRO_link (one build per library)" if variant == "A" else "the release's Lib folders (every build)") + ".\n")
            f.write(f"# SDK {r['sdk']}; middleware by the ROM's tags; [rom] base is the ROM in the collections.\n")
            dump(data, f)


def setup(coll, fleet, only):
    stock = tomllib.loads((ROOT / "manifest.toml").read_text(encoding="utf-8"))
    dsd = ROOT / "tools/dsd.exe"
    if not dsd.exists():
        shutil.copy2(coll / "ds-decomp/target/release/dsd.exe", dsd)
    shared = fleet / "_shared/NITRO_link"
    shared.mkdir(parents=True, exist_ok=True)
    for a in NITRO_LINK:
        if not (shared / Path(a).name).exists():
            shutil.copy2(coll / CW_RELEASE / "ARM_EABI_Support" / a, shared / Path(a).name)
    n = 0
    for r in ready_roms(only):
        setup_game(r, coll, fleet, stock)
        n += 1
    print(f"set up {n} game folders under {fleet}")


def ready_roms(only):
    roms = tomllib.load(open(ROOT / "fleet.toml", "rb"))["rom"]
    return [r for r in roms if r["status"] == "ready" and (not only or r["slug"] in only)]


# --- run: extract, dsd init, the auto matcher for each variant ----------------------------------------

def call(cmd, cwd, log, timeout):
    """Run cmd, write its output to log. (exit code or 'timeout', seconds)."""
    t = time.time()
    env = dict(os.environ, PYTHONUTF8="1")
    with open(log, "w", encoding="utf-8", errors="replace") as f:
        try:
            code = subprocess.run(cmd, cwd=cwd, stdout=f, stderr=subprocess.STDOUT, timeout=timeout, env=env).returncode
        except subprocess.TimeoutExpired:
            code = "timeout"
    return code, round(time.time() - t, 1)


SELECT_DIRS = {"MSL_C": "msl/MSL_C/MSL_ARM/Lib", "MSL_CPP": "msl/MSL_C++/MSL_ARM/Lib", "MSL_Extras": "msl/MSL_Extras/MSL_ARM/Lib",
               "Runtime": "Runtime/Runtime_ARM/Runtime_NITRO/Lib", "FP": "Mathlib/lib"}  # as FAMILIES in select_mw.py


def run_game(r, coll, fleet, res, reps, timeout, variants="ABCDE"):
    g, out = fleet / r["slug"], res / r["slug"]
    out.mkdir(parents=True, exist_ok=True)
    st = dict(slug=r["slug"], sdk=r["sdk"], steps={}, runs={})
    dsd = str(g / "tools/dsd.exe")

    def done(fail=None):
        st["failed"] = fail
        (out / "status.json").write_text(json.dumps(st, indent=1))
        print(f"  {'FAIL ' + fail if fail else 'ok':<14} {r['slug']}", flush=True)
        return st

    if not (g / "extract/config.yaml").exists():
        shutil.rmtree(g / "extract", ignore_errors=True)
        st["steps"]["extract"] = call([dsd, "rom", "extract", "-r", str(coll / r["file"]), "-o", "extract"], g, out / "extract.txt", timeout)
        if st["steps"]["extract"][0] != 0:
            return done("extract")
        shutil.rmtree(g / "extract/files", ignore_errors=True)  # the matcher does not use the game's data files
    shutil.rmtree(g / "dsd-config", ignore_errors=True)
    st["steps"]["init"] = call([dsd, "init", "-r", "extract/config.yaml", "-o", "dsd-config", "-b", "build"], g, out / "init.txt", timeout)
    if st["steps"]["init"][0] != 0:
        return done("init")
    st["init_warnings"] = (out / "init.txt").read_text(encoding="utf-8", errors="replace").count("[WARN")
    (g / "build").mkdir(exist_ok=True)
    failed = []
    # variants C and D: the CodeWarrior builds this ROM links, chosen by select_mw.py (D: the release too)
    # (E is D plus NitroSystem, so E needs D's choice too)
    for v in (v for v in "CD" if v in variants or (v == "D" and "E" in variants)):
        js = out / ("mw_selection.json" if v == "C" else "mw_selection_D.json")
        cmd = [sys.executable, "tools/fleet/select_mw.py", ".", "--json", str(js), "--cache", str(fleet / "_shared/mw_cache")]
        if v == "D":
            cmd += ["--releases", str(coll / "cw_slim")]
        st["steps"]["select_mw_" + v] = call(cmd, g, out / f"select_mw_{v}.txt", timeout)
        if st["steps"]["select_mw_" + v][0] != 0:
            return done("select_mw_" + v)
        sel = json.loads(js.read_text())
        mw = g / f"src/vendor/mw_{v}"
        shutil.rmtree(mw, ignore_errors=True)
        mw.mkdir(parents=True)  # stays empty when no library shows in the ROM
        for fam, s in sel.items():
            if s["archive"]:
                src = g / CW_VENDOR / SELECT_DIRS[fam] if v == "C" else coll / "cw_slim" / s["release"] / "ARM_EABI_Support" / SELECT_DIRS[fam]
                if not src.is_dir() and fam == "Runtime":
                    src = src.parents[2] / "Lib"  # CodeWarrior 1.2: Runtime/Lib
                shutil.copy2(src / s["archive"], mw / s["archive"])
        text = (g / "manifest.A.toml").read_text(encoding="utf-8")
        a_line = fmt([f"{CW_VENDOR}/NITRO_link"])
        if a_line not in text:
            return done("manifest." + v)
        text = text.replace(a_line, fmt([f"src/vendor/mw_{v}"])).replace(
            "Variant A:\n# [lib.MW] reads NITRO_link (one build per library).",
            f"Variant {v}:\n# [lib.MW] reads src/vendor/mw_{v}: the builds select_mw.py chose for this ROM ("
            + ", ".join((s.get("release", "") + "/" if v == "D" else "") + s["archive"] for s in sel.values() if s["archive"]) + ").")
        (g / f"manifest.{v}.toml").write_text(text, encoding="utf-8", newline="\n")
    # variant E: D, plus the NitroSystem builds this ROM links, chosen by the same rules (select_mw.py --nns)
    if "E" in variants:
        js = out / "nns_selection_E.json"
        cmd = [sys.executable, "tools/fleet/select_mw.py", ".", "--json", str(js), "--cache", str(fleet / "_shared/mw_cache"),
               "--nns", str(coll / "nitrosystem_slim")]
        st["steps"]["select_nns_E"] = call(cmd, g, out / "select_nns_E.txt", timeout)
        if st["steps"]["select_nns_E"][0] != 0:
            return done("select_nns_E")
        sel = json.loads(js.read_text())
        nns = g / "src/vendor/nns_E"
        shutil.rmtree(nns, ignore_errors=True)
        nns.mkdir(parents=True)  # stays empty when no NitroSystem library shows in the ROM
        # Both builds (ARM and Thumb) of each chosen library are loaded, from the chosen release: a game can link
        # both inside one library (Zelda Spirit Tracks, g2d), and the AM takes libX.a and libX.thumb.a for one
        # archive family, as in the NitroSDK folder. The selection still records which build had the most hits.
        loaded = []
        for fam, s in sel.items():
            if s["archive"]:
                arm = s["archive"].replace(".thumb.a", ".a")
                for name in (arm, arm[:-2] + ".thumb.a"):
                    src = coll / "nitrosystem_slim" / s["dir"] / name
                    if src.exists():
                        shutil.copy2(src, nns / name)
                        loaded.append(s["release"] + "/" + name)
        text = (g / "manifest.D.toml").read_text(encoding="utf-8")
        if "Variant D:" not in text:
            return done("manifest.E")
        text = text.replace("Variant D:", "Variant E:").rstrip("\n") + (
            "\n\n# Variant E adds NitroSystem, which the stock manifest does not have: both builds of each library, from the release\n# select_mw.py --nns chose for this ROM ("
            + (", ".join(loaded) or "none") + ").\n"
            "[lib.NitroSystem]\nprebuilt = " + fmt(["src/vendor/nns_E"]) + "\n")
        (g / "manifest.E.toml").write_text(text, encoding="utf-8", newline="\n")
    for variant in variants:
        for rep in range(1, reps + 1):
            key = f"{variant}{rep}"
            d = out / key
            d.mkdir(exist_ok=True)
            shutil.copyfile(g / f"manifest.{variant}.toml", g / "manifest.toml")
            for name in ("automatcher_log.toml", "am.json"):
                (g / "build" / name).unlink(missing_ok=True)
            st["runs"][key] = call([sys.executable, "tools/bootstrap/auto_matcher.py", "--json", "build/am.json"], g, d / "stdout.txt", timeout)
            for name in ("automatcher_log.toml", "am.json"):
                if (g / "build" / name).exists():
                    shutil.move(g / "build" / name, d / name)
            if st["runs"][key][0] != 0 or not (d / "automatcher_log.toml").exists():
                failed.append(key)
    return done("AM " + " ".join(failed) if failed else None)


def run(coll, fleet, only, run_id, reps, jobs, timeout, variants):
    import concurrent.futures
    res = fleet / "_results" / run_id
    roms = ready_roms(only)
    print(f"run {run_id}: {len(roms)} games, variants {variants}, {reps} runs each, {jobs} at a time", flush=True)
    with concurrent.futures.ThreadPoolExecutor(jobs) as ex:
        sts = list(ex.map(lambda r: run_game(r, coll, fleet, res, reps, timeout, variants), roms))
    print(f"finished: {sum(not s['failed'] for s in sts)} ok, {sum(bool(s['failed']) for s in sts)} failed; results in {res}")


# --- collect: one table per run ----------------------------------------------------------------------------

def read_log(path):
    """What a run decided: {(module, addr): (name, object)} of the sure candidates, the hints, the placements."""
    log = tomllib.load(open(path, "rb"))
    cands = log.get("candidate", [])
    sure = {(c["module"], c["addr"]): (c["name"], c["objs"][0] if c["objs"] else "", c["why"], c["mode"])
            for c in cands if c["band"] == "sure"}
    hints = collections.defaultdict(set)
    for c in cands:
        if c["band"] == "plausible":
            hints[(c["module"], c["addr"])].add(c["name"])
    return sure, hints, log.get("placement", []), log.get("hashes", "")


def lib_of(obj):
    if obj.startswith("src/vendor/NitroSDK/"):
        return "NitroSDK"
    if obj.startswith("src/vendor/nns_E/"):
        return "NitroSystem"
    return "MW" if obj.startswith(("src/vendor/CW for", "src/vendor/mw_C/", "src/vendor/mw_D/")) else ("middleware" if obj else "")


WHY = ("seed", "call", "pointer", "zip", "eliminate")
COLS = ["slug", "sdk", "variant", "run", "result", "seconds", "init_warnings", "functions", *WHY, "other_rule",
        "NitroSDK", "MW", "middleware", "NitroSystem", "data", "known", "hint_names", "hint_addresses", "placements",
        "placements_exact", "unclaimed_in_span", "input_hash"]
DIFF_COLS = ["slug", "sdk", "left", "right", "names_only_left", "names_only_right", "same_address_other_name",
             "same_name_other_object", "hint_addresses_only_left", "hint_addresses_only_right"]


def collect(fleet, run_id):
    import csv
    res = fleet / "_results" / run_id
    rows, diffs, fails = [], [], []
    for sj in sorted(res.glob("*/status.json")):
        st = json.loads(sj.read_text())
        logs = {}
        if st["failed"]:
            fails.append((st["slug"], st["failed"]))
        for key, (code, secs) in st["runs"].items() or {"-": ("not run", 0)}.items():
            row = dict.fromkeys(COLS, "")
            row.update(slug=st["slug"], sdk=st["sdk"], variant=key[0], run=key[1:], seconds=secs,
                       init_warnings=st.get("init_warnings", ""),
                       result="ok" if code == 0 else (st["failed"] if key == "-" else f"exit {code}"))
            p = sj.parent / key / "automatcher_log.toml"
            if code == 0 and p.exists():
                sure, hints, places, hashes = logs[key] = read_log(p)
                fn = [v for v in sure.values() if v[3] != "data" and v[2] != "known"]
                why = collections.Counter(v[2] for v in fn)
                libs = collections.Counter(lib_of(v[1]) for v in fn)
                out = (sj.parent / key / "stdout.txt").read_text(encoding="utf-8", errors="replace")
                row.update(functions=len(fn), **{w: why[w] for w in WHY}, other_rule=sum(n for w, n in why.items() if w not in WHY),
                           NitroSDK=libs["NitroSDK"], MW=libs["MW"], middleware=libs["middleware"], NitroSystem=libs["NitroSystem"],
                           data=sum(v[3] == "data" for v in sure.values()), known=sum(v[2] == "known" for v in sure.values()),
                           hint_names=sum(len(v) for v in hints.values()), hint_addresses=len(hints),
                           placements=len(places), placements_exact=sum(p["exact"] for p in places),
                           unclaimed_in_span=sum(int(n) for n in re.findall(r"unclaimed (\d+) functions", out)),
                           input_hash=hashlib.sha1(hashes.encode()).hexdigest()[:10])
            rows.append(row)
        keys = sorted(logs)
        pairs_ = [(a, b) for a in keys for b in keys if a < b and (a[0] == b[0] or a[1:] == b[1:] == "1")]
        for a, b in pairs_:
            (sa, ha, _, _), (sb, hb, _, _) = logs[a], logs[b]
            na, nb = {(k, v[0]) for k, v in sa.items()}, {(k, v[0]) for k, v in sb.items()}
            other = sum(1 for k in sa.keys() & sb.keys() if sa[k][0] != sb[k][0])
            diffs.append(dict(slug=st["slug"], sdk=st["sdk"], left=a, right=b,
                              names_only_left=len(na - nb) - other, names_only_right=len(nb - na) - other,
                              same_address_other_name=other,
                              same_name_other_object=sum(1 for k in sa.keys() & sb.keys() if sa[k][0] == sb[k][0] and sa[k][1] != sb[k][1]),
                              hint_addresses_only_left=len(ha.keys() - hb.keys()), hint_addresses_only_right=len(hb.keys() - ha.keys())))
    sel_cols = ["slug", "variant", "family", "release", "archive", "status", "strong_hits", "weak_hits", "runner_up", "only_winner",
                "only_runner_up", "same_code_as", "all_builds", "release_tied", "default_release_hits", "all_releases"]
    sels = []
    for sj in sorted([*res.glob("*/mw_selection*.json"), *res.glob("*/nns_selection_E.json")]):
        for fam, s in json.loads(sj.read_text()).items():
            sels.append(dict(slug=sj.parent.name, family=fam, variant=sj.stem[-1] if sj.stem[-2] == "_" else "C", release=s.get("release", ""),
                             release_tied=" ".join(s.get("release_tied", [])), default_release_hits="+".join(map(str, s.get("default_hits", []))),
                             all_releases=" ".join(f"{n}={a}+{b}" for n, (a, b, _) in s.get("releases", {}).items()), archive=s["archive"], status=s["status"], strong_hits=s["hits"],
                             weak_hits=s["weak_hits"], runner_up=s["runner_up"], only_winner=s["only_winner"],
                             only_runner_up=s["only_runner_up"], same_code_as=" ".join(s["same_code_as"]),
                             all_builds=" ".join(f"{n}={a}+{b}" for n, (a, b) in s["builds"].items())))
    dest = ROOT / "results" / run_id
    dest.mkdir(parents=True, exist_ok=True)
    tables = [("summary.csv", COLS, rows), ("differences.csv", DIFF_COLS, diffs)] + ([("mw_selection.csv", sel_cols, sels)] if sels else [])
    for name, cols, data in tables:
        for folder in (res, dest):
            with open(folder / name, "w", encoding="utf-8", newline="") as f:
                w = csv.DictWriter(f, cols)
                w.writeheader()
                w.writerows(data)
    print(f"wrote results/{run_id}/summary.csv ({len(rows)} rows) and differences.csv ({len(diffs)} rows)")
    for slug_, why in fails:
        print(f"  failed: {slug_}: {why}")


def main():
    ap = argparse.ArgumentParser(description="The test fleet driver.")
    ap.add_argument("command", choices=["inventory", "setup", "run", "collect"])
    ap.add_argument("--collections", type=Path, default=ROOT.parent,
                    help="the folder holding roms_*, NitroSDK_collection, *_slim (default: the project's parent)")
    ap.add_argument("--fleet", type=Path, help="where the game folders go (default: <collections>/fleet)")
    ap.add_argument("--only", default="", help="comma-separated slugs: just these games")
    ap.add_argument("--run-id", help="names the results folder (default for run: the time now)")
    ap.add_argument("--reps", type=int, default=2, help="auto matcher runs per variant (default 2)")
    ap.add_argument("--variants", default="ABCDE", help="variants to run. [lib.MW]: A NITRO_link, B every build, C build chosen per game, D build and release chosen per game. E: D plus NitroSystem, build and release chosen per game (default ABCDE)")
    ap.add_argument("--jobs", type=int, default=3, help="games at a time (default 3)")
    ap.add_argument("--timeout", type=int, default=3600, help="seconds allowed per step (default 3600)")
    args = ap.parse_args()
    coll = args.collections.resolve()
    fleet = (args.fleet or coll / "fleet").resolve()
    only = {s for s in args.only.split(",") if s}
    if args.command == "inventory":
        inventory(coll)
    elif args.command == "setup":
        setup(coll, fleet, only)
    elif args.command == "run":
        run(coll, fleet, only, args.run_id or time.strftime("%Y%m%d-%H%M%S"), args.reps, args.jobs, args.timeout,
            "".join(v for v in "ABCDE" if v in args.variants.upper()))
    elif args.command == "collect":
        if not args.run_id:
            sys.exit("collect needs --run-id")
        collect(fleet, args.run_id)


if __name__ == "__main__":
    main()
