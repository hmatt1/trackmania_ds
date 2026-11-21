"""python windows/mapdiff.py: where the linked layout (build/arm9.o.xMAP) first leaves the ROM's (symbols.txt).
Prints, in address order, each place where the shift between the two changes: the object there lost or gained bytes."""
import re
sym = {}
for l in open("dsd-config/arm9/symbols.txt", encoding="latin-1"):
    m = re.match(r"(\S+) kind:function\((\w+),size=(0x[0-9a-f]+).*addr:(0x[0-9a-f]+)", l)
    if m: sym[m.group(1)] = (int(m.group(4), 16), int(m.group(3), 16))
rows = []
for l in open("build/arm9.o.xMAP", encoding="latin-1"):
    m = re.match(r"\s+([0-9A-F]{8}) ([0-9A-F]{8}) (\S+)\s+(\S+)\t\((.*)\)", l)
    if m and m.group(4) in sym and m.group(3) == ".text":
        rows.append((int(m.group(1), 16), int(m.group(2), 16), m.group(4), m.group(5)))
rows.sort()
shift, n = 0, 0
for a, size, name, obj in rows:
    d = a - sym[name][0]
    if d != shift:
        print(f"  {name:<40} {obj:<24} ROM {sym[name][0]:#010x} linked {a:#010x}  shift {shift:+#x} -> {d:+#x}  ({d - shift:+#x})")
        shift = d; n += 1
        if n >= 40: break
print(n, "changes of shift;", len(rows), "functions compared")
