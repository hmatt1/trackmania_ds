r"""python windows/build_sdk41.py [--check]: build the 100 NitroSDK 4.1.30003 objects TrackMania DS uses from
src/vendor/NitroSDK/src/ (recreated from NitroSDK 4.0 with the 4.0 -> 4.1.30003 edits listed in
src/vendor/NitroSDK/SDK41_CHANGES.diff).

Uses mwccarm 2.0/sp1 (from ..\mwccarm), CodeWarrior DS 2.0 SP1 MSL headers (from ..\cw_slim), nitro.h
precompiled against src/vendor/NitroSDK/include, and sdk41_longform (from ..\nds_bootstrapper\tools\fleet)
for Nintendo compiler build 127's assembly long-form.

  --check  build into build/sdk41_libs only and compare every function with the archives in place.
  (no opt) rebuild and update the 100 members in src/vendor/NitroSDK/lib/ARM9-TS/Rom/ (preserving all
           other archive members, including binary-only libdgt.a).
"""
import concurrent.futures
import os
import re
import shutil
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
FSEND = ROOT.parent
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(FSEND / "nds_bootstrapper/tools/fleet"))
from filetypes import elf  # noqa: E402
import sdk41_longform  # noqa: E402

SRC = ROOT / "src/vendor/NitroSDK/src"
SDK_INC = ROOT / "src/vendor/NitroSDK/include"
LIB_DIR = ROOT / "src/vendor/NitroSDK/lib/ARM9-TS/Rom"
CC = FSEND / "mwccarm/2.0/sp1/mwccarm.exe"
CW_DIR = FSEND / "cw_slim/DS-2_0_sp1/ARM_EABI_Support"
CW_INC = [CW_DIR / d for d in (
    "msl/MSL_C/MSL_ARM/Include", "msl/MSL_C/MSL_Common/Include",
    "msl/MSL_C/MSL_Common_Embedded/Math/Include", "msl/MSL_C++/MSL_ARM/Include",
    "msl/MSL_C++/MSL_Common/Include", "msl/MSL_Extras/MSL_Common/Include",
    "Profiler/include", "msl/MSL_Extras/MSL_ARM/Include",
)]
ENV = dict(os.environ, LM_LICENSE_FILE=str(FSEND / "mwccarm/license.dat"),
           MWCIncludes=";".join(str(d) for d in CW_INC))
FLAGS_ARM = ("-lang c -proc arm946e -nothumb -nopic -nopid -interworking -O4 -inline on,noauto -opt speed -g -ipa file "
             "-msgstyle std -w off -enc SJIS -char signed -stdinc -enum int -stdkeywords off -Cpp_exceptions off "
             "-DSDK_TS -DSDK_4M -DSDK_ARM9 -DSDK_CW -DSDK_FINALROM -DSDK_CODE_ARM -DSDK_CW_FORCE_EXPORT_SUPPORT").split()
FLAGS_THUMB = [f.replace("-nothumb", "-thumb").replace("SDK_CODE_ARM", "SDK_CODE_THUMB") for f in FLAGS_ARM]


def write_ar_bytes(path, members):
    """Write SysV ar archive from [(member_name, bytes)]."""
    out = bytearray(b"!<arch>\n")
    longnames = bytearray()
    offsets = {}
    for i, (name, _) in enumerate(members):
        if len(name) + 1 > 16:
            offsets[i] = len(longnames)
            longnames += (name + "/\n").encode("latin-1")
    if longnames:
        out += f"{'//':<16}{0:<12}{0:<6}{0:<6}{'0':<8}{len(longnames):<10}`\n".encode()
        out += longnames + (b"\n" if len(longnames) & 1 else b"")
    for i, (name, body) in enumerate(members):
        hdr_name = f"/{offsets[i]}" if i in offsets else name + "/"
        out += f"{hdr_name:<16}{0:<12}{0:<6}{0:<6}{'644':<8}{len(body):<10}`\n".encode()
        out += body + (b"\n" if len(body) & 1 else b"")
    path.write_bytes(bytes(out))


def lib_incs(src):
    lib = src
    while lib.parent != SRC:
        lib = lib.parent
    dirs = [src.parent]
    for d in lib.rglob("*"):
        if d.is_dir() and d.name in ("include", "src", "inc"):
            dirs.append(d)
    return dirs


def masked_funcs(data, label):
    o = elf.parse_object(data, label)
    out = {}
    for s in o.functions():
        sec = o.sections[s.shndx]
        code = bytearray(sec.data[s.value:s.value + s.size])
        for r in o.relocs.get(s.shndx, []):
            if s.value <= r.offset < s.value + s.size:
                off = r.offset - s.value
                code[off:off + 4] = b"\x00\x00\x00\x00"
        out[s.name] = (s.thumb, bytes(code))
    return out


def main():
    check = "--check" in sys.argv
    work = ROOT / "build/sdk41_libs"
    work.mkdir(parents=True, exist_ok=True)

    # Precompile nitro.h for ARM and Thumb
    pchs = {}
    for mode, fl in (("arm", FLAGS_ARM), ("thumb", FLAGS_THUMB)):
        d = work / f"pch_{mode}"
        d.mkdir(exist_ok=True)
        shutil.copyfile(SDK_INC / "nitro.h", d / "nitro_pch.h")
        mch = d / "nitro.mch"
        if mch.exists():
            mch.unlink()
        r = subprocess.run([str(CC), *fl, "-gccinc", "-I.", f"-I{SDK_INC}", "-precompile", "nitro.mch", "nitro_pch.h"],
                           env=ENV, capture_output=True, text=True, errors="replace", cwd=d)
        if not mch.exists():
            sys.exit(f"PCH {mode} failed:\n{(r.stdout + r.stderr)[-1500:]}")
        pchs[mode] = mch

    # Index sources under src/vendor/NitroSDK/src
    srcs = {}
    for p in SRC.rglob("*"):
        if p.suffix.lower() in (".c", ".s"):
            srcs.setdefault(p.stem.lower(), []).append(p)

    # Map TrackMania DS NitroSDK units -> (archive, member, source)
    mlink = tomllib.loads((ROOT / "build/matched_link.toml").read_text(encoding="utf-8"))
    rows = {r["unit"]: r for r in mlink.get("object", []) if r.get("module") == "main"}
    dl = (ROOT / "dsd-config/arm9/delinks.txt").read_text(encoding="latin-1")
    tm_sdk = re.findall(r"^lib/NitroSDK/([^/]+)/([^:]+):", dl, re.M)

    tasks = []
    for lib, obj in tm_sdk:
        unit = f"lib/NitroSDK/{lib}/{obj}"
        stem = obj[:-2]
        if stem.startswith(lib + "-"):
            stem = stem[len(lib) + 1:]
        stem = re.sub(r"-\d+$", "", stem)
        hits = srcs.get(stem.lower(), [])
        if not hits:
            hits = [p for k, ps in srcs.items() if k.startswith(stem.lower()) for p in ps]
        lib_dir = lib[3:] if lib.startswith("lib") else lib
        if len(hits) > 1:
            narrow = [p for p in hits if lib_dir.lower() in [x.lower() for x in p.parts]]
            if narrow:
                hits = narrow
        if len(hits) != 1:
            continue  # binary-only (libdgt: hash2.o, hmac.o)
        row = rows[unit]
        arch = row.get("archive", "")
        mem = row["member"]
        thumb = ".thumb." in arch
        tasks.append((unit, arch, mem, thumb, hits[0]))

    def build_one(t):
        unit, arch, mem, thumb, src = t
        mode = "thumb" if thumb else "arm"
        lf_src = work / "lf" / src.relative_to(SRC)
        lf_src.parent.mkdir(parents=True, exist_ok=True)
        text, _ = sdk41_longform.longform(src.read_bytes().decode("latin-1").replace("\r\n", "\n"))
        lf_src.write_bytes(text.replace("\n", "\r\n").encode("latin-1"))
        out = work / "obj" / unit
        out.parent.mkdir(parents=True, exist_ok=True)
        if out.exists():
            out.unlink()
        fl = FLAGS_THUMB if thumb else FLAGS_ARM
        dirs = [*lib_incs(src), SDK_INC]
        cmd = [str(CC), *fl, "-gccinc", "-I.", *[f"-I{d}" for d in dirs], "-include", str(pchs[mode]),
               "-c", str(lf_src), "-o", str(out)]
        r = subprocess.run(cmd, env=ENV, capture_output=True, text=True, errors="replace", cwd=src.parent)
        if not out.exists():
            return (t, None, (r.stdout + r.stderr)[-1000:])
        return (t, out.read_bytes(), "")

    with concurrent.futures.ThreadPoolExecutor(max_workers=8) as ex:
        built = list(ex.map(build_one, tasks))

    fails = [(t[0], err) for t, data, err in built if data is None]
    if fails:
        for u, err in fails:
            print(f"COMPILE FAILED {u}:\n{err}")
        return 1

    # Group by archive (or plain crt0.o) and compare against existing files
    by_arch = {}
    plain = []
    for (unit, arch, mem, _, _), data, _ in built:
        if arch:
            by_arch.setdefault(ROOT / arch, {})[mem] = data
        else:
            plain.append((LIB_DIR / mem, data))

    total_diffs = 0
    for path, new_data in plain:
        old_f = masked_funcs(path.read_bytes(), path.name)
        new_f = masked_funcs(new_data, path.name)
        diff = [k for k in old_f if k not in new_f or old_f[k] != new_f[k]]
        total_diffs += len(diff)
        print(f"  {path.name:24s} 1 object, {len(diff)} differing functions")
        if not check:
            path.write_bytes(new_data)

    for arch_path, updates in sorted(by_arch.items()):
        members = list(elf.archive_members(arch_path.read_bytes()))
        new_members = []
        arch_diffs = 0
        for name, old_data in members:
            base = os.path.basename(name.replace("\\", "/"))
            if base in updates:
                old_f = masked_funcs(old_data, base)
                new_f = masked_funcs(updates[base], base)
                diff = [k for k in old_f if k not in new_f or old_f[k] != new_f[k]]
                arch_diffs += len(diff)
                new_members.append((name, updates[base]))
            else:
                new_members.append((name, old_data))
        total_diffs += arch_diffs
        print(f"  {arch_path.name:24s} {len(updates):2d} objects rebuilt, {arch_diffs} differing functions")
        if not check:
            write_ar_bytes(arch_path, new_members)

    print(f"Built {len(built)} NitroSDK 4.1.30003 objects ({total_diffs} differing functions vs archives in place).")
    print("checked only; archives unchanged" if check else "archives updated in src/vendor/NitroSDK/lib/ARM9-TS/Rom/")
    return 0 if total_diffs == 0 else 1


if __name__ == "__main__":
    sys.exit(main())
