"""python windows/old_names.py [--write]: names the old project (trackmania-nds\trackmania-decomp) had and this one lacks.
Compares the symbols.txt files by address. Writes build/old_names.tsv. --write renames, in this project's
symbols.txt, the default names at the addresses listed in HAND (names the old project made by hand)."""
import re, sys, glob, os
OLD = r"C:\Users\Matt\Projects\trackmania-nds\trackmania-decomp\dsd-config\arm9"
NEW = r"dsd-config\arm9"
# A name the old project had that is written otherwise here. The stub at 0x02077208 jumps into the game's own
# allocator like game_malloc and game_free beside it; it is not MSL's realloc (windows/name_evidence.py).
RENAME = {"realloc": "game_realloc"}
DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$|^\.L_|^_dsd")
def read(root):
    out = {}
    for p in glob.glob(os.path.join(root, "**", "symbols.txt"), recursive=True):
        mod = os.path.relpath(os.path.dirname(p), root)
        for i, l in enumerate(open(p, encoding="latin-1").read().splitlines()):
            m = re.match(r"(\S+) kind:(\S+).*?\baddr:(0x[0-9a-f]+)", l)
            if m: out[(mod, int(m.group(3), 16))] = (m.group(1), m.group(2), p, i)
    return out
old, new = read(OLD), read(NEW)
rows = []
for k, (name, kind, _, _) in sorted(old.items()):
    if DEFAULT.match(name): continue
    name = RENAME.get(name, name)
    n = new.get(k)
    if n is None: rows.append((k, name, kind, "", "no symbol at the address"))
    elif n[0] == name: continue
    elif DEFAULT.match(n[0]): rows.append((k, name, kind, n[0], "new project has a default name"))
    else: rows.append((k, name, kind, n[0], "other name"))
os.makedirs("build", exist_ok=True)
with open("build/old_names.tsv", "w", encoding="utf-8", newline="\n") as f:
    f.write("module\taddress\told_name\tkind\tnew_name\tstate\n")
    for (mod, a), name, kind, nn, st in rows: f.write(f"{mod}\t{a:#010x}\t{name}\t{kind}\t{nn}\t{st}\n")
from collections import Counter
print(Counter(r[4] for r in rows))
for r in rows:
    if r[4] != "new project has a default name": print("  ", r[0][0], hex(r[0][1]), r[1], "|", r[3], "|", r[4])
if "--write" in sys.argv:
    todo = [r for r in rows if r[4] == "new project has a default name"]
    names = {v[0] for v in new.values()}
    by_file = {}
    for (k, name, kind, nn, st) in todo:
        if name in names: print("   skipped, name already used:", name); continue
        by_file.setdefault(new[k][2], []).append((new[k][3], nn, name))
    for p, edits in by_file.items():
        raw = open(p, "rb").read().decode("latin-1"); nl = "\r\n" if "\r\n" in raw else "\n"
        lines = raw.split(nl)
        for i, nn, name in edits:
            assert lines[i].startswith(nn + " "), lines[i]
            lines[i] = name + lines[i][len(nn):]
        open(p, "wb").write(nl.join(lines).encode("latin-1"))
        print("renamed", len(edits), "in", p)
