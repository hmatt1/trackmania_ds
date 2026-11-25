"""python windows/mapdiff.py: where the linked layout (build/arm9.o.xMAP) first leaves the ROM's (symbols.txt).
Prints, in address order, each place where the shift between the two changes: the object there lost or gained bytes.

The map writes C++ names demangled (std::exception::~exception()), which symbols.txt does not have; dsd's own names
(func_02026cec, .L_02026d70, data_020dbccc) say their ROM address themselves, so those are compared too, and a C++
object that grew shows at the first of them after it."""
import re
sym = {}
for l in open("dsd-config/arm9/symbols.txt", encoding="latin-1"):
    m = re.match(r"(\S+) kind:function\((\w+),size=(0x[0-9a-f]+).*addr:(0x[0-9a-f]+)", l)
    if m: sym[m.group(1)] = int(m.group(4), 16)
OWN = re.compile(r"^(?:func_|\.L_)([0-9a-f]{8})$")
rows = []
for l in open("build/arm9.o.xMAP", encoding="latin-1"):
    m = re.match(r"\s+([0-9A-F]{8}) ([0-9A-F]{8}) (\S+)\s+(.+?)\t\((.*)\)", l)
    if not m or m.group(3) != ".text":
        continue
    name = m.group(4).strip()
    own = OWN.match(name)
    rom = sym.get(name, int(own.group(1), 16) if own else None)
    if rom is not None:
        rows.append((int(m.group(1), 16), rom, name, m.group(5)))
rows.sort()
shift, n = 0, 0
for a, rom, name, obj in rows:
    d = a - rom
    if d != shift:
        print(f"  {name:<40} {obj:<24} ROM {rom:#010x} linked {a:#010x}  shift {shift:+#x} -> {d:+#x}  ({d - shift:+#x})")
        shift = d; n += 1
        if n >= 40: break
print(n, "changes of shift;", len(rows), "functions and labels compared")
