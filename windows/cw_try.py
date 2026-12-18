"""python windows/cw_try.py <file.cpp> [function substring]: compile one test file with the game's flags (those
build.ninja gives src/graphics/graphics_manager.cpp; add -i src) and print the disassembly, with relocations, of the functions whose
name has the substring. For finding which source shape gives a ROM pattern (docs/tests/). Needs arm-none-eabi-objdump."""
import os, re, shutil, subprocess, sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OBJDUMP = (os.environ.get("OBJDUMP") or shutil.which("arm-none-eabi-objdump")
           or r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-objdump.exe")

def flags():
    text = (ROOT / "build.ninja").read_text()
    blk = text[text.index("build build\\src\\graphics\\graphics_manager.o"):]
    get = lambda k: re.search(rf"^  {k} = (.*)$", blk, re.M).group(1)  # type: ignore[union-attr]
    return get("cc"), get("cflags").split(), get("includes").split()

src = Path(sys.argv[1]).resolve()
pat = sys.argv[2] if len(sys.argv) > 2 else ""
cc, cf, inc = flags()
out = ROOT / "build" / (src.stem + ".try.o")
r = subprocess.run([str(ROOT / cc)] + cf + inc + ["-i", str(ROOT / "src"), "-c", str(src), "-o", str(out)],
                   cwd=ROOT, capture_output=True, text=True)
if r.returncode:
    print(r.stdout[-3000:], r.stderr[-2000:]); sys.exit(1)
d = subprocess.run([OBJDUMP, "-d", "-r", "--no-show-raw-insn", str(out)], capture_output=True, text=True).stdout
show = False
for ln in d.splitlines():
    m = re.match(r"^[0-9a-f]+ <(.*)>:", ln)
    if m:
        show = pat in m.group(1)
        if show:
            print(ln)
        continue
    if show and ln.strip():
        print(ln)
