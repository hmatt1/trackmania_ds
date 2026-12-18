"""objdiff_json.py - write objdiff.json: dsd's objdiff config, with base objects objdiff cannot use left out.

    python windows/objdiff_json.py <dsd> <objects.txt> <out>

ninja runs it (`ninja objdiff.json`, the rule objdiff_json in manifest.toml). It runs
`dsd objdiff --stdout --custom-make ninja` and takes `base_path` out of a unit (objdiff then shows the
unit's target only) when:

- the link does not use the object: build/objects.txt, written by the lcf step, does not list it. These are
  the placeholder units of the objects that span ARM9 and ITCM/DTCM (`itcm/maya_itcm` and the like; README,
  "Multi-module ITCM / DTCM linking"); no such file is ever built, and objdiff stops at the first missing one;
- objdiff cannot read the pair (BAD_BASE below).

A placeholder unit (`itcm/unk_02046e5c_itcm`, `dtcm/anm_dtcm`, ...) gets as `base_path` the linked object that its
`replace` lines in lcf_symbols.txt name (`replace unk_02046e5c_itcm.o(.text) -> unk_02046e5c.o(.itcm) in .itcm`):
that object's .itcm/.dtcm sections are what the link puts over the placeholder's bytes, so objdiff compares its
functions with the ROM's and the report counts them. objdiff pairs the functions by name; the object's other
sections have no counterpart in the placeholder and are not counted there. Such a unit is `complete`.

dsd delinks ITCM code as `.text`; the compiled object has it in `.itcm` (the placeholders above, and the units that
lie in ITCM whole, src/car/local_player_update.cpp). objdiff pairs a function by name only within sections of one name, so without
more each of these functions would be unpaired and count as matched only because the unit is `complete`. A unit whose
base object has an `.itcm` section gets `symbol_mappings` (`name: name`) for the functions of the target's `.text`
that the base defines in `.itcm`: objdiff pairs mapped symbols by section kind (code with code), so they are compared
instruction by instruction. (Renaming the target's section instead fails: its other sections then do not line up.)
objdiff's report warns "Failed to find right side symbol for paired left side symbol" for each: that is its order
check (by section name) only. The same mappings pair the functions whose name symbols.txt keeps on purpose although
the compiler's differs (windows/sync_symbol_names.py's `protected` and `twice`): AutoloadCallback (lcf_symbols.txt's
second name of crt0's _start_AutoloadDoneCallback), parse_format__printf and the other library locals told apart by
their object, and the `__sinit_<addr>` static initializers (symbol_mappings below has the rules; each pair has one
size). The objects are read when objdiff.json is made: made before `ninja`, the mappings of a missing object are left
out (and it says so).

Bytes the linker script reserves after an object's section (lcf_symbols.txt's `NAME = . after obj.o(.sect)` and
`. = . + N after ...` lines: the overlay digests 0x020e5444..0x020e54c0 after unk_020d2f14.o's .data) are in the
delinked object only so dsd makes no gap object; its compiled object cannot have them. The unit's `target_path`
becomes a copy of the delinked object (under build/objdiff_target) whose section ends at the first such name and
lacks the symbols from there on. The delinked object comes from `ninja`; made before it, objdiff.json keeps the
uncut one (and says so). The link does not read the copy.
"""
import re
import json
import os
import subprocess
import sys

CONFIG = "dsd-config/arm9/config.yaml"
LCF_SYMBOLS = "dsd-config/arm9/lcf_symbols.txt"

# Nintendo's binary-only libdgt object: DGTi_hash2_arm4_small starts at 0x14 with size 0x294, the size of the
# whole .text, so it ends 0x14 past it, and objdiff refuses the unit ("Symbol data out of bounds: 0x14..0x2a8").
# There is no source to compare it with.
BAD_BASE = {"lib/NitroSDK/libdgt/sha1s-arm4cw"}

# Where a target object goes with the linker script's reserved tail cut off (reservations, cut_reserved).
TRIMMED_DIR = "build/objdiff_target"


def norm(path: str) -> str:
    return os.path.normpath(path).lower()


def replaced_by(linked_paths: list[str]) -> dict[str, str]:
    """{placeholder name (unk_02046e5c_itcm): linked object path} from lcf_symbols.txt's replace lines; a name whose
    object is not linked, or is linked from two places, is left out."""
    by_base = {}
    for path in linked_paths:
        by_base.setdefault(os.path.basename(path).lower(), []).append(path)
    out = {}
    with open(LCF_SYMBOLS, encoding="utf-8") as f:
        for line in f:
            m = re.match(r"replace\s+(\S+)\.o\(\S+\)\s*->\s*(\S+\.o)\(", line)
            if m and len(by_base.get(m[2].lower(), [])) == 1:
                out[m[1].lower()] = by_base[m[2].lower()][0]
    return out


def reservations() -> dict[tuple[str, str], set[str]]:
    """{(object file name, section): names}: the names lcf_symbols.txt defines at a point the linker script reserves
    after an object's section (`SDK_OVERLAYTABLE_DIGEST = . after unk_020d2f14.o(.data)`), plus their second names
    (`OverlaySignatures = SDK_OVERLAY_DIGEST`)."""
    at: dict[str, tuple[str, str]] = {}
    second: list[tuple[str, str]] = []
    with open(LCF_SYMBOLS, encoding="utf-8") as f:
        for line in f:
            line = line.split("#", 1)[0].strip()
            m = re.fullmatch(r"(\w+)\s*=\s*\.\s+after\s+(\S+\.o)\((\S+)\)", line)
            if m:
                at[m[1]] = (m[2].lower(), m[3])
                continue
            m = re.fullmatch(r"(\w+)\s*=\s*(\w+)", line)
            if m:
                second.append((m[1], m[2]))
    for name, target in second:
        if target in at:
            at[name] = at[target]
    out: dict[tuple[str, str], set[str]] = {}
    for name, key in at.items():
        out.setdefault(key, set()).add(name)
    return out


def cut_reserved(src: str, dst: str, section: str, names: set[str]) -> int | None:
    """Write src to dst with `section` ending at the first of `names` it defines there, and the symbols at or past
    that point left out. The bytes past it are the linker script's (they are in the delinked object only so dsd makes
    no gap object). Returns the new size, or None when src defines none of the names there."""
    import struct
    data = bytearray(open(src, "rb").read())
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        return None
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2e)
    shdrs = [list(struct.unpack_from("<10I", data, shoff + i * shentsize)) for i in range(shnum)]
    strs_off = shdrs[shstrndx][4]

    def cstr(off: int) -> str:
        return data[off:data.index(0, off)].decode("latin-1")

    try:
        sec = next(i for i, h in enumerate(shdrs) if cstr(strs_off + h[0]) == section)
        symtab = next(i for i, h in enumerate(shdrs) if h[1] == 2)  # SHT_SYMTAB
    except StopIteration:
        return None
    sym_off, sym_size, sym_link, sym_info = shdrs[symtab][4], shdrs[symtab][5], shdrs[symtab][6], shdrs[symtab][7]
    syms = [struct.unpack_from("<IIIBBH", data, sym_off + i * 16) for i in range(sym_size // 16)]
    str_off = shdrs[sym_link][4]
    cut = min((s[1] for s in syms if s[5] == sec and cstr(str_off + s[0]) in names), default=None)
    if cut is None or cut > shdrs[sec][5]:
        return None
    keep = [i for i, s in enumerate(syms) if not (s[5] == sec and s[1] >= cut)]
    new_index = {old: new for new, old in enumerate(keep)}
    for new, old in enumerate(keep):
        struct.pack_into("<IIIBBH", data, sym_off + new * 16, *syms[old])
    data[sym_off + len(keep) * 16:sym_off + sym_size] = bytes(sym_size - len(keep) * 16)
    shdrs[symtab][5] = len(keep) * 16
    shdrs[symtab][7] = sum(1 for old in keep if old < sym_info)  # first non-local symbol
    for h in shdrs:
        if h[1] not in (9, 4) or h[6] != symtab:  # SHT_REL, SHT_RELA
            continue
        size = 8 if h[1] == 9 else 12
        entries = [bytes(data[h[4] + j:h[4] + j + size]) for j in range(0, h[5], size)]
        kept = []
        for e in entries:
            offset, info = struct.unpack_from("<II", e)
            if h[7] == sec and offset >= cut:
                continue
            if info >> 8 not in new_index:
                raise SystemExit(f"{src}: a relocation refers to a symbol in the reserved part of {section}")
            kept.append(struct.pack("<II", offset, (new_index[info >> 8] << 8) | (info & 0xff)) + e[8:])
        blob = b"".join(kept)
        data[h[4]:h[4] + h[5]] = blob + bytes(h[5] - len(blob))
        h[5] = len(blob)
    shdrs[sec][5] = cut
    for i, h in enumerate(shdrs):
        struct.pack_into("<10I", data, shoff + i * shentsize, *h)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    with open(dst, "wb") as f:
        f.write(data)
    return cut


def section_functions(path: str) -> dict[str, dict[str, int]]:
    """{section name: {function symbol name: size}} of an ELF object."""
    import struct
    data = open(path, "rb").read()
    if data[:4] != b"\x7fELF" or data[4] != 1 or data[5] != 1:
        return {}
    shoff, = struct.unpack_from("<I", data, 0x20)
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", data, 0x2e)
    shdrs = [struct.unpack_from("<10I", data, shoff + i * shentsize) for i in range(shnum)]
    strs_off = shdrs[shstrndx][4]

    def cstr(off: int) -> str:
        return data[off:data.index(0, off)].decode("latin-1")

    out: dict[str, dict[str, int]] = {}
    for h in shdrs:
        if h[1] != 2:  # SHT_SYMTAB
            continue
        str_off = shdrs[h[6]][4]
        for i in range(h[5] // 16):
            name, _, size, info, _, shndx = struct.unpack_from("<IIIBBH", data, h[4] + i * 16)
            if info & 0xf == 2 and 0 < shndx < len(shdrs):  # STT_FUNC
                out.setdefault(cstr(strs_off + shdrs[shndx][0]), {})[cstr(str_off + name)] = size
    return out


def second_names() -> dict[str, str]:
    """{second name: name} from lcf_symbols.txt's `A = B` lines (AutoloadCallback = _start_AutoloadDoneCallback)."""
    out = {}
    with open(LCF_SYMBOLS, encoding="utf-8") as f:
        for line in f:
            m = re.fullmatch(r"(\w+)\s*=\s*(\w+)", line.split("#", 1)[0].strip())
            if m:
                out[m[1]] = m[2]
    return out


def symbol_mappings(unit: dict, seconds: dict[str, str]) -> dict[str, str] | None:
    """`symbol_mappings` (target name: base name) for functions objdiff would not pair by name; None when an object
    is missing. Each pair has one size:
      - the target's `.text` functions that the base defines in `.itcm` (same name);
      - a name symbols.txt keeps on purpose for a function the compiler names otherwise (windows/sync_symbol_names.py
        lists them as `protected` or `twice`): lcf_symbols.txt's second name (AutoloadCallback for crt0's
        _start_AutoloadDoneCallback), a library local told apart by its object (parse_format__printf: parse_format),
        the unit's one static initializer (__sinit_020d37b0: __sinit_unk_020437a0.cpp)."""
    target, base = unit.get("target_path"), unit.get("base_path")
    if not target or not base:
        return {}
    if not os.path.exists(base) or not os.path.exists(target):
        return None
    t, b = section_functions(target), section_functions(base)
    out = {}
    for n, size in t.get(".text", {}).items():
        if b.get(".itcm", {}).get(n) == size:
            out[n] = n
    t_all = {n: s for sec in t.values() for n, s in sec.items()}
    b_all = {n: s for sec in b.values() for n, s in sec.items()}
    t_left = {n: s for n, s in t_all.items() if n not in b_all and n not in out}
    b_left = {n: s for n, s in b_all.items() if n not in t_all}
    sinits = [n for n in b_left if n.startswith("__sinit_")]
    for n, size in t_left.items():
        head = n.rsplit("__", 1)[0] if "__" in n.lstrip("_") else ""
        if seconds.get(n) in b_left:
            m = seconds[n]
        elif head and not head.endswith("_") and head in b_left:
            m = head
        elif n.startswith("__sinit_") and len(sinits) == 1:
            m = sinits[0]
        else:
            continue
        if b_left[m] == size and m not in out.values():
            out[n] = m
    return out


def main() -> int:
    dsd, objects_txt, out = sys.argv[1:4]
    text = subprocess.run([dsd, "objdiff", "--config-path", CONFIG, "--stdout", "--custom-make", "ninja"],
                          check=True, capture_output=True, text=True).stdout
    config = json.loads(text)
    with open(objects_txt, encoding="utf-8") as f:
        paths = [line.strip().strip('"').replace("\\", "/") for line in f if line.strip()]
    linked = {norm(p) for p in paths}
    placeholders = replaced_by(paths)
    reserved = reservations()
    dropped = mapped = map_units = map_itcm = map_names = 0
    seconds = second_names()
    cuts = []
    for unit in config["units"]:
        target = unit.get("target_path")
        for (obj, section), names in reserved.items() if target else ():
            if os.path.basename(target).lower() != obj:
                continue
            if not os.path.exists(target):
                print(f"{target}: not built yet (run `ninja`), so its {section} still has the reserved bytes")
                continue
            dst = os.path.join(TRIMMED_DIR, os.path.relpath(target, config.get("base_dir", "build/delinks")))
            dst = dst.replace("\\", "/")
            size = cut_reserved(target, dst, section, names)
            if size is not None:
                unit["target_path"] = dst
                cuts.append(f"{unit['name']} {section} 0x{size:x}")
                target = dst
        base = unit.get("base_path")
        if base and (norm(base) not in linked or unit["name"] in BAD_BASE):
            del unit["base_path"]
            dropped += 1
        stem = unit["name"].split("/")[-1].lower()
        if unit["name"].startswith(("itcm/", "dtcm/")) and stem in placeholders and "base_path" not in unit:
            unit["base_path"] = placeholders[stem]
            unit.setdefault("metadata", {})["complete"] = True
            mapped += 1
        m = symbol_mappings(unit, seconds)
        if m is None:
            print(f"{unit['name']}: an object is not built yet (run `ninja`), so its functions are not mapped")
        elif m:
            unit["symbol_mappings"] = m
            map_units += 1
            map_itcm += sum(1 for k, v in m.items() if k == v)
            map_names += sum(1 for k, v in m.items() if k != v)
    tmp = out + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        json.dump(config, f, indent=2)
        f.write("\n")
    os.replace(tmp, out)
    print(f"{out}: {len(config['units'])} units, base_path left out of {dropped}, "
          f"{mapped} placeholders given their linked object, functions mapped in {map_units} units ({map_itcm} .itcm, "
          f"{map_names} by another name), "
          f"reserved tail cut from {', '.join(cuts) or 'none'}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
