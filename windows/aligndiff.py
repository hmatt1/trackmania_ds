# Aligned diff of one function: python windows/aligndiff.py <obj> <symbol or part> <rom addr> [-q]
# match.py diff compares rows at equal offsets; this aligns the two listings (difflib, pc-relative offsets and branch
# targets blanked) and counts the instructions that differ, for drafts a few bytes short or long.
import sys, re, difflib
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parent))
import match
obj, sub, addr = sys.argv[1:4]; addr = int(addr, 16)
size, mode = [(s, m) for a, s, _, m in match.rom_functions() if a == addr][0]
fs = match.obj_functions(obj); f = ([x for x in fs if x["name"] == sub] or [x for x in fs if sub in x["name"]])[0]
rb = match.rom()[addr - match.ROM_BASE: addr - match.ROM_BASE + size]
def norm(t):
    t = re.sub(r'\[pc, #\d+\]', '[pc]', t)
    t = re.sub(r'^(bl?x?|b\w\w(\.n)?|b\.n)\s+0x[0-9a-f]+', r'\1 T', t)
    return t.strip()
A = [norm(v[1]) for k, v in sorted(match.disassemble(rb, mode).items())]
B = [norm(v[1]) for k, v in sorted(match.disassemble(f["data"], mode).items())]
sm = difflib.SequenceMatcher(None, A, B, autojunk=False); n = 0; out = []
for tag, i1, i2, j1, j2 in sm.get_opcodes():
    if tag == 'equal': continue
    n += max(i2 - i1, j2 - j1)
    out.append(f"@{i1}: ROM {A[i1:i2]}\n      OBJ {B[j1:j2]}")
print(f"{obj}: sizes {size:#x}/{f['size']:#x}, {n} instructions off")
if '-q' not in sys.argv: print("\n".join(out))
