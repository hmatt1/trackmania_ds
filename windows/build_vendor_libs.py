"""python windows/build_vendor_libs.py [--check]: build liblua.a, libz.a, libminizip.a, libnnsg3d.thumb.a,
libdlmalloc.a and libsyscall.a (the game's own, assembled from src/vendor/libsyscall/svc_tm.s) from their sources.

Replaces src/vendor/lua/Makefile and src/vendor/zlib/build.py of the old project, which need Linux tools and
arm-none-eabi-ar. Compiler and flags are theirs: mwccarm 1.2 SP3, Thumb (python windows/compiler_test.py shows
that this build gives the ROM's bytes for all 339 functions the game holds).

The allocator names. In the ROM, Lua's and zlib's calls to the allocator go to three stubs of the game
(0x02077210, 0x02077200, 0x02077208), not to MSL's malloc and free, which are in the ROM too (0x0201dc94,
0x0201dc74). So the developers built these files with the calls bound to other names. Here:
  Lua    l_realloc and l_free (the macros lmem.c provides for this) call game_realloc and game_free
  zlib   zutil.c is compiled with malloc and free defined as game_malloc and game_free
The names game_* are ours; the code is the same byte for byte, only the name on the call differs.

--check  build into build/vendor_libs only and compare every function with the archives in place.
The archives are written by this script (plain `ar` format, members in the old archives' order, no symbol
index: the matcher and extract_member.py read members, and the linker gets single objects).
"""
import os
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
FSEND = ROOT.parent
sys.path.insert(0, os.path.join(str(ROOT), "tools"))
from filetypes import elf  # noqa: E402

MWCC = FSEND / "mwccarm/1.2/sp3/mwccarm.exe"
ENV = dict(os.environ, LM_LICENSE_FILE=str(FSEND / "mwccarm/license.dat"))
LUA, ZLIB, NNS_G3D = ROOT / "src/vendor/lua", ROOT / "src/vendor/zlib", ROOT / "src/vendor/nns_g3d"
DLMALLOC = ROOT / "src/vendor/dlmalloc"
SDK_INC = ROOT / "src/vendor/NitroSDK/include"
BASE = "-c -O4,p -thumb -proc arm946e -interworking -fp soft -enum int -char signed -gccext,on -inline noauto " \
       "-w off -gccinc -msgstyle gcc -str pool -Cpp_exceptions off".split()
MSL = ["-i", str(LUA / "msl/common"), "-i", str(LUA / "msl/arm")]
LUA_FLAGS = BASE + MSL + ["-i", str(LUA), "-prefix", "tm_prefix.h", "-i", str(LUA / "include"), "-i", str(LUA / "src")]
Z_FLAGS = BASE + ["-lang", "c", "-DNO_GZIP"] + MSL + ["-i", str(ZLIB), "-i", str(ZLIB / "minizip"), "-prefix", "ansi_prefix.ARM.h"]
# NitroSystem 2007-03-14a g3d rebuilt with mwccarm 1.2 SP3 (-thumb + -DSDK_CODE_ARM + -inline on,auto).
G3D_FLAGS = [f for f in BASE if f not in ("-inline", "noauto")] + [
    "-inline", "on,auto",
    "-DSDK_ARM9", "-DSDK_TS", "-DSDK_CW", "-DSDK_FINALROM", "-DSDK_CODE_ARM", "-DNNS_FINALROM",
    "-i", str(NNS_G3D / "include"), "-i", str(SDK_INC),
] + MSL
# dlmalloc 2.8.3 (malloc.c unchanged, the game's settings in tm_dlconf.h): the zlib flags, but -inline on,auto, which
# inlines the small static helpers (init_mparams, init_top, ...) as the ROM has them.
DL_FLAGS = [f for f in BASE if f not in ("-inline", "noauto")] + ["-inline", "on,auto", "-lang", "c"] + MSL + [
    "-i", str(DLMALLOC), "-prefix", "tm_prefix.h"]
EXTRA = {
    "zutil.c": ["-Dmalloc=game_malloc", "-Dfree=game_free"],
    "unzip.c": ["-DSDK_ARM9", "-DSDK_TS", "-DSDK_CW", "-DSDK_FINALROM", "-i", str(SDK_INC)],
    # the game's copy of sbc.c (ARM code; linked in the game's order, not with the library's objects)
    "sbc_tm.c": ["-nothumb"],
    # of the library's sbc.o the ROM has NNS_G3dRS and NNS_G3dRSOnGlb only (see the TM note in sbc.c)
    "sbc.c": ["-DTM_SBC_GLOBALS_ONLY"],
}
LUA_SRC = ["lapi", "lib/lauxlib", "lib/lbaselib", "lcode", "lib/ldblib", "ldebug", "ldo", "ldump", "lfunc", "lgc", "llex",
           "lib/lmathlib", "lmem", "lib/loadlib", "lobject", "lopcodes", "lparser", "lstate", "lstring", "lib/lstrlib",
           "ltable", "lib/ltablib", "ltests", "ltm", "lundump", "tm_number", "lvm", "lzio"]
G3D_SRC = ["kernel", "glbstate", "anm", "cgtool", "sbc", "sbc_tm", "1mat1shp", "gecom", "util", "mem", "model",
           "binres/res_print", "binres/res_print_nsbca", "binres/res_print_nsbma", "binres/res_print_nsbta",
           "binres/res_print_nsbtp", "binres/res_print_nsbva", "binres/res_struct",
           "binres/res_struct_accessor", "binres/res_struct_accessor_anm",
           "anm/nsbca", "anm/nsbma", "anm/nsbta", "anm/nsbtp", "anm/nsbva",
           "cgtool/basic", "cgtool/maya", "cgtool/si3d", "cgtool/3dsmax", "cgtool/xsi"]
# The game's own libsyscall (Thumb system call stubs and per-game filler, transcribed; see svc_tm.s), assembled with
# GNU as: a .s source is assembled, not compiled.
LIBSYSCALL = ROOT / "src/vendor/libsyscall"
AS = shutil.which("arm-none-eabi-as") or "arm-none-eabi-as"
AS_FLAGS = ["-mcpu=arm946e-s"]
LIBS = {
    LIBSYSCALL / "libsyscall.a": [(LIBSYSCALL / "svc_tm.s", AS_FLAGS)],
    LUA / "liblua.a": [(LUA / "src" / f"{s}.c", LUA_FLAGS) for s in LUA_SRC],
    ZLIB / "libz.a": [(ZLIB / f"{s}.c", Z_FLAGS) for s in ("adler32", "compress", "crc32", "deflate", "gzio", "infback", "inffast",
                                                              "inflate", "inftrees", "trees", "uncompr", "zutil")],
    ZLIB / "libminizip.a": [(ZLIB / "minizip/unzip.c", Z_FLAGS)],
    ROOT / "src/vendor/nns_E/libnnsg3d.thumb.a": [(NNS_G3D / "src" / f"{s}.c", G3D_FLAGS) for s in G3D_SRC],
    DLMALLOC / "libdlmalloc.a": [(DLMALLOC / "malloc.c", DL_FLAGS)],
}


def write_ar(path, objects):
    out = bytearray(b"!<arch>\n")
    longnames = bytearray()
    offsets = {}
    for o in objects:
        if len(o.name) + 1 > 16:
            offsets[o] = len(longnames)
            longnames += (o.name + "/\n").encode()
    if longnames:
        out += f"{'//':<16}{0:<12}{0:<6}{0:<6}{'0':<8}{len(longnames):<10}`\n".encode()
        out += longnames + (b"\n" if len(longnames) & 1 else b"")
    for o in objects:
        body = o.read_bytes()
        name = f"/{offsets[o]}" if o in offsets else o.name + "/"
        out += f"{name:<16}{0:<12}{0:<6}{0:<6}{'644':<8}{len(body):<10}`\n".encode()
        out += body + (b"\n" if len(body) & 1 else b"")
    path.write_bytes(bytes(out))


def funcs(path):
    """{(member, symbol): (code bytes, [(offset, type, target name)])} of the functions of an archive."""
    res = {}
    for o in elf.read_objects(path):
        for s in o.functions():
            code = o.sections[s.shndx].data[s.value:s.value + s.size]
            rel = sorted((r.offset - s.value, r.type, r.symbol.name) for r in o.relocs.get(s.shndx, ()) if s.value <= r.offset < s.value + s.size)
            res[(o.member, s.name)] = (bytes(code), rel)
    return res


def sections(path):
    """{(member, section): bytes} of the allocated sections of an archive."""
    return {(o.member, s.name): s.data for o in elf.read_objects(path) for s in o.sections if s.flags & 2}


def main():
    check = "--check" in sys.argv
    work = ROOT / "build/vendor_libs"
    built = {}
    for lib, sources in LIBS.items():
        objs = []
        for src, flags in sources:
            out = work / lib.stem / (src.stem + ".o")
            out.parent.mkdir(parents=True, exist_ok=True)
            if out.exists():
                out.unlink()
            tool = [AS] if src.suffix == ".s" else [str(MWCC)]
            r = subprocess.run([*tool, *flags, *EXTRA.get(src.name, []), str(src), "-o", str(out)], env=ENV,
                               capture_output=True, text=True, errors="replace", cwd=src.parent)
            if not out.exists():
                sys.exit(f"{src.name} did not compile:\n{(r.stdout + r.stderr)[-1500:]}")
            objs.append(out)
        new = work / lib.name
        write_ar(new, objs)
        built[lib] = new
    for lib, new in built.items():
        a, b = funcs(lib) if lib.exists() else {}, funcs(new)
        code = [k for k in a if k in b and a[k][0] != b[k][0]]
        names = [(k, [(x, y) for x, y in zip(a[k][1], b[k][1]) if x != y]) for k in a if k in b and a[k][0] == b[k][0] and a[k][1] != b[k][1]]
        print(f"{lib.name}: {len(b)} functions; against the archive in place: {len(set(a) ^ set(b))} not in both, "
              f"{len(code)} with other code, {len(names)} with another name on a call")
        for k in code:
            print(f"    other code: {k[0]} {k[1]}")
        if lib.parent == LIBSYSCALL:  # most of it is no function (the filler): compare the whole sections
            sa, sb = sections(lib) if lib.exists() else {}, sections(new)
            other = sorted(k for k in set(sa) | set(sb) if sa.get(k) != sb.get(k))
            print(f"    sections against the archive in place: {len(sb)}, {len(other)} other" +
                  "".join(f"\n    other bytes: {m} {s}" for m, s in other))
        for k, d in names:
            print(f"    {k[0]} {k[1]}: " + ", ".join(f"{x[2]} -> {y[2]}" for x, y in d))
        if not check:
            backup = ROOT / "build/vendor_backup"
            backup.mkdir(parents=True, exist_ok=True)
            if lib.exists() and not (backup / lib.name).exists():
                (backup / lib.name).write_bytes(lib.read_bytes())
            lib.write_bytes(new.read_bytes())
    print("checked only; the archives in place are unchanged" if check else "archives written (the first ones are kept in build/vendor_backup)")


if __name__ == "__main__":
    main()
