# usage (from the repository root): python windows/normdiff.py obj func addr [--show] [--noregs]
# Diffs ROM vs object ignoring sp/fp/pc offsets, branch targets and (with --noregs) register names;
# prints the number of differing ops.
import re, subprocess, sys, difflib
obj, fn, addr = sys.argv[1:4]
noregs = "--noregs" in sys.argv
out = subprocess.run([sys.executable, "windows/match.py", "diff", obj, fn, addr], capture_output=True, text=True).stdout.splitlines()
L, R = [], []
for ln in out[1:]:
    if "|" not in ln:
        continue
    a, b = ln[8:].split("|", 1)
    for side, t in ((L, a), (R, b)):
        t = t.strip()
        t = re.sub(r"\[(sp|pc|fp), #-?\d+\]", r"[\1]", t)
        t = re.sub(r"(add|sub) (\w+), (sp|fp), #\d+", r"\1 \2, \3", t)
        t = re.sub(r"\b(b\w*|bl|blx) 0x[0-9a-f]+.*", lambda m: "bl" if m.group(1) in ("bl", "blx") else m.group(1), t)
        if t.startswith("bl"):
            t = re.sub(r"\s+\[.*\]$", "", t)
        t = re.sub(r"sp, sp, #\d+", "sp, sp", t)
        if noregs:
            t = re.sub(r"\b(r\d+|sl|fp|ip|lr)\b", "R", t)
            t = re.sub(r"\{[^}]*\}?", "{..}", t)
        if t:
            side.append(t)
sm = difflib.SequenceMatcher(None, L, R, autojunk=False)
n = 0
show = "--show" in sys.argv
for op, i1, i2, j1, j2 in sm.get_opcodes():
    if op == "equal":
        continue
    n += max(i2 - i1, j2 - j1)
    if show:
        print(f"--- {op} rom[{i1*4:x}:{i2*4:x}] obj[{j1*4:x}:{j2*4:x}]")
        for k in range(max(i2 - i1, j2 - j1)):
            x = L[i1 + k] if i1 + k < i2 else ""
            y = R[j1 + k] if j1 + k < j2 else ""
            print(f"   {x:40s} | {y}")
print("normdiff", n)
