"""python windows/compiler_test.py: which mwccarm build compiled the code this game's developers built?

Lua (src/vendor/lua, with the game's changes) and the game's unzip.c and zlib (src/vendor/zlib) are source we
hold for code the developers compiled themselves. Each source is compiled with every mwccarm build held, with
the flags of src/vendor/lua/Makefile, and each function is compared with the one in liblua.a, libz.a or libminizip.a (the archives the matcher
found in the ROM). Only functions the auto matcher placed in the ROM are counted. Writes build/compiler_test.tsv.
"""
import concurrent.futures
import os
import subprocess
import sys
import tomllib
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
FSEND = ROOT.parent
sys.path.insert(0, str(FSEND / "nds_bootstrapper/tools/fleet"))
os.chdir(FSEND / "nds_bootstrapper")
import sdk41_src as SRC  # noqa: E402

MW = FSEND / "mwccarm"
ENV = dict(os.environ, LM_LICENSE_FILE=str(MW / "license.dat"))
LUA, ZLIB = ROOT / "src/vendor/lua", ROOT / "src/vendor/zlib"
SDK_INC = ROOT / "src/vendor/NitroSDK/include"
BASE = "-c -O4,p -thumb -proc arm946e -interworking -fp soft -enum int -char signed -gccext,on -inline noauto " \
       "-w off -gccinc -msgstyle gcc -str pool -Cpp_exceptions off".split()
LUA_FLAGS = BASE + ["-i", str(LUA / "msl/common"), "-i", str(LUA / "msl/arm"), "-i", str(LUA), "-prefix", "tm_prefix.h",
                    "-i", str(LUA / "include"), "-i", str(LUA / "src")]
Z_FLAGS = BASE + ["-lang", "c", "-DNO_GZIP", "-i", str(LUA / "msl/common"), "-i", str(LUA / "msl/arm"),
                  "-i", str(ZLIB), "-i", str(ZLIB / "minizip")]
UNZ = ["-DSDK_ARM9", "-DSDK_TS", "-DSDK_CW", "-DSDK_FINALROM", "-DUNZ_DTCM_EXTERN", "-i", str(SDK_INC)]


def rom_reference():
    """{(member, function): (mode, masked body)} of the Lua and zlib functions the matcher placed in the ROM
    with the library's bytes, taken from liblua.a, libz.a and libminizip.a (the matcher compared those with the
    ROM, masking what the linker fills in)."""
    log = tomllib.loads((ROOT / "build/automatcher_log.toml").read_text(encoding="utf-8"))
    import sdk41_hdr
    arch = {}
    out = {}
    for c in log["candidate"]:
        obj = (c["objs"][0] if c.get("objs") else "").replace("\\", "/")
        if c["band"] != "sure" or c["mode"] == "data" or not ("vendor/lua" in obj or "vendor/zlib" in obj):
            continue
        path, member = obj[:obj.index("(")], obj[obj.index("(") + 1:-1]
        if path not in arch:
            arch[path] = sdk41_hdr.member_funcs(ROOT / path)
        f = arch[path].get(member, {}).get(c["name"])
        if f is not None:
            out[(member, c["name"])] = (f[0], bytes(f[1]))
    return out


def sources():
    s = [(p, LUA_FLAGS) for p in sorted((LUA / "src").glob("*.c")) + sorted((LUA / "src/lib").glob("*.c")) if p.name not in ("liolib.c", "ltests.c")]
    s += [(p, Z_FLAGS) for p in sorted(ZLIB.glob("*.c"))]
    s += [(ZLIB / "minizip/unzip.c", Z_FLAGS + UNZ)]
    return s


def main():
    ref = rom_reference()
    builds = sorted(f"{v}/{b.name}" for v in ("1.2", "2.0") for b in (MW / v).iterdir() if (b / "mwccarm.exe").exists())
    work = ROOT / "build/compiler_test"
    jobs = [(b, src, flags) for b in builds for src, flags in sources()]

    def run(j):
        b, src, flags = j
        out = work / b.replace("/", "_") / (src.stem + ".o")
        out.parent.mkdir(parents=True, exist_ok=True)
        if out.exists():
            out.unlink()
        prefix = [] if "-prefix" in flags else ["-prefix", "ansi_prefix.ARM.h"]
        r = subprocess.run([str(MW / b / "mwccarm.exe"), *flags, *prefix, str(src), "-o", str(out)], env=ENV,
                           capture_output=True, text=True, errors="replace", cwd=src.parent)
        if not out.exists():
            return b, src.stem, None, (r.stdout + r.stderr).strip()[-200:]
        return b, src.stem, {n: (m, bytes(body)) for n, (m, body) in SRC.funcs(out).items()}, ""

    with concurrent.futures.ThreadPoolExecutor(12) as ex:
        res = list(ex.map(run, jobs))
    rows, tally = [], {}
    for b, stem, fs, msg in res:
        t = tally.setdefault(b, [0, 0, 0, set()])
        if fs is None:
            t[2] += 1
            rows.append((b, stem, "", "did not compile", msg.replace("\n", " | ")))
            continue
        for (member, name), want in ref.items():
            if member.split(".")[0] != stem or name not in fs:
                continue
            same = fs[name] == want
            t[0 if same else 1] += 1
            if not same:
                t[3].add(name)
            rows.append((b, stem, name, "same" if same else "differs", f"ours 0x{len(fs[name][1]):x} rom 0x{len(want[1]):x}"))
    with open(ROOT / "build/compiler_test.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("mwccarm\tsource\tfunction\tverdict\tdetail\n")
        for r in sorted(rows):
            f.write("\t".join(r) + "\n")
    print(f"{len(ref)} Lua and zlib functions placed in the ROM")
    for b in builds:
        t = tally[b]
        print(f"  {b:<10} same {t[0]:4d}  differ {t[1]:4d}  files not compiled {t[2]:2d}   {' '.join(sorted(t[3])[:6])}")


if __name__ == "__main__":
    main()
