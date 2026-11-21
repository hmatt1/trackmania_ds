#!/usr/bin/env python3
"""build.py - compile zlib 1.2.2 and minizip (unzip 0.15) the way TrackMania DS has them, into
libz.a and libminizip.a next to this file, for the auto matcher ([lib.zlib] prebuilt in manifest.toml).

    python src/vendor/zlib/build.py            # build what is out of date
    python src/vendor/zlib/build.py --clean    # remove build/ and the archives

Compiler and flags are those that match the game's Lua (trackmania_lua/Makefile): the game's zlib
sits right before Lua in the ROM and is Thumb code too.

Sources: zlib 1.2.2 as released (the ROM holds the string "1.2.2"). minizip/unzip.c is the game's own
version of unzip 0.15 beta (the ROM holds "unzip 0.15 Copyright 1998 Gilles Vollant"): the original
of zlib 1.1.3's contrib/minizip with the game developers' changes, which read the zipfile through the
NitroSDK file system. All 18 of its functions match the ROM (0x020351b8-0x02035d28); the file says
what was changed. It needs the NitroSDK headers, found through [lib.NitroSDK] include in manifest.toml.
A file that does not compile is reported and left out.
"""
import os
import shutil
import subprocess
import sys
import tomllib

HERE = os.path.dirname(os.path.abspath(__file__))
PROJECT = os.path.abspath(os.path.join(HERE, "..", "..", ".."))
MSL = os.path.join(PROJECT, "ARM_EABI_Support", "msl", "MSL_C")

COMPILER = "1.2/sp3"
CFLAGS = ["-c", "-O4,p", "-thumb", "-proc", "arm946e", "-interworking", "-fp", "soft",
          "-enum", "int", "-char", "signed", "-gccext,on", "-inline", "noauto",
          "-w", "off", "-gccinc", "-msgstyle", "gcc", "-lang", "c",
          "-str", "pool",   # strings in one object per file: inflateInit2_ reads ZLIB_VERSION through its base
          "-Cpp_exceptions", "off",   # no .exceptix/.exception sections: the ROM's exception table is empty
          "-DNO_GZIP",   # the game's inflate() has no gzip decoding (and the ROM no crc table)
          "-i", os.path.join(MSL, "MSL_Common", "Include"), "-i", os.path.join(MSL, "MSL_ARM", "Include"),
          "-i", HERE, "-i", os.path.join(HERE, "minizip")]
# Flags a source needs on top of CFLAGS. unzip.c includes <nitro/fs.h>: the SDK's ARM9 defines, and
# the SDK include directory, which main() appends.
# UNZ_DTCM_EXTERN: its DTCM variables stay in dsd's DTCM object (see unzip.c).
EXTRA = {"minizip/unzip.c": ["-DSDK_ARM9", "-DSDK_TS", "-DSDK_CW", "-DSDK_FINALROM", "-DUNZ_DTCM_EXTERN"]}

LIBS = {
    "libz.a": ["adler32.c", "compress.c", "crc32.c", "deflate.c", "gzio.c", "infback.c", "inffast.c",
               "inflate.c", "inftrees.c", "trees.c", "uncompr.c", "zutil.c"],
    "libminizip.a": ["minizip/unzip.c"],
}


def main() -> int:
    build = os.path.join(HERE, "build")
    if "--clean" in sys.argv:
        shutil.rmtree(build, ignore_errors=True)
        for lib in LIBS:
            if os.path.isfile(os.path.join(HERE, lib)):
                os.remove(os.path.join(HERE, lib))
        return 0
    with open(os.path.join(PROJECT, "tools", "tools.toml"), "rb") as f:
        root = tomllib.load(f)["mwcc"]["root"]
    with open(os.path.join(PROJECT, "manifest.toml"), "rb") as f:
        sdk_include = tomllib.load(f).get("lib", {}).get("NitroSDK", {}).get("include", [])
    for flags in EXTRA.values():
        for inc in sdk_include:
            flags += ["-i", inc if os.path.isabs(inc) else os.path.join(PROJECT, inc)]
    mwcc = os.path.join(root if os.path.isabs(root) else os.path.join(PROJECT, root), *COMPILER.split("/"), "mwccarm.exe")
    ar = shutil.which("arm-none-eabi-ar")
    if not os.path.isfile(mwcc) or not ar:
        sys.exit(f"build.py: need {mwcc} and arm-none-eabi-ar on PATH")
    os.makedirs(build, exist_ok=True)
    failed = []
    for lib, sources in LIBS.items():
        objects = []
        for src in sources:
            path = os.path.join(HERE, src)
            obj = os.path.join(build, os.path.splitext(os.path.basename(src))[0] + ".o")
            if not os.path.isfile(obj) or os.path.getmtime(obj) < max(os.path.getmtime(path), os.path.getmtime(__file__)):
                r = subprocess.run([mwcc, *CFLAGS, *EXTRA.get(src, []), "-prefix", "ansi_prefix.ARM.h", path, "-o", obj], capture_output=True, text=True, errors="replace")
                if r.returncode != 0 or not os.path.isfile(obj):
                    lines = (r.stdout + r.stderr).strip().splitlines()
                    print(f"FAILED {src}: " + (" | ".join(lines[:4]) if lines else "no output"))
                    failed.append(src)
                    continue
                print(f"MWCC   {src}")
            objects.append(obj)
        out = os.path.join(HERE, lib)
        if os.path.isfile(out):
            os.remove(out)
        if objects:
            subprocess.run([ar, "rcs", out, *objects], check=True)
            print(f"AR     {lib}: {len(objects)} object(s)")
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
