"""python windows/mapdiff.py: where the linked layout (build/arm9.o.xMAP) first leaves the ROM's (symbols.txt).
Prints, in address order, each place where the shift between the two changes: the object there lost or gained bytes.
The main module's code and each overlay's are compared on their own (overlays 2 and 3 share their addresses), with
the overlay's symbols.txt.

The map writes C++ names demangled (std::exception::~exception()), which symbols.txt does not have; dsd's own names
(func_02026cec, func_ov002_02100a40, .L_02026d70, data_020dbccc) say their ROM address themselves, so those are
compared too, and a C++ object that grew shows at the first of them after it."""
import re


def functions(path):
    sym = {}
    for l in open(path, encoding="latin-1"):
        m = re.match(r"(\S+) kind:function\((\w+),size=(0x[0-9a-f]+).*addr:(0x[0-9a-f]+)", l)
        if m: sym[m.group(1)] = int(m.group(4), 16)
    return sym


syms = {"arm9": functions("dsd-config/arm9/symbols.txt")}
OWN = re.compile(r"^(?:func_(?:ov\d{3}_)?|\.L_)([0-9a-f]{8})$")
rows = []
module = "arm9"
for l in open("build/arm9.o.xMAP", encoding="latin-1"):
    h = re.match(r"# \.(\w+)$", l)
    if h:
        module = h.group(1)
        if module.startswith("ov") and module not in syms:
            syms[module] = functions(f"dsd-config/arm9/overlays/{module}/symbols.txt")
        continue
    m = re.match(r"\s+([0-9A-F]{8}) ([0-9A-F]{8}) (\S+)\s+(.+?)	\((.*)\)", l)
    if not m or m.group(3) != ".text":
        continue
    name = m.group(4).strip()
    own = OWN.match(name)
    rom = syms.get(module, syms["arm9"]).get(name, int(own.group(1), 16) if own else None)
    if rom is not None:
        rows.append((module, int(m.group(1), 16), rom, name, m.group(5)))
rows.sort()
n = 0
for mod in dict.fromkeys(r[0] for r in rows):
    shift = 0
    for _, a, rom, name, obj in (r for r in rows if r[0] == mod):
        d = a - rom
        if d != shift:
            print(f"  {mod:5} {name:<40} {obj:<24} ROM {rom:#010x} linked {a:#010x}  shift {shift:+#x} -> {d:+#x}  ({d - shift:+#x})")
            shift = d; n += 1
            if n >= 40: break
    if n >= 40: break
print(n, "changes of shift;", len(rows), "functions and labels compared")
