"""python windows/link_units.py [--check]: make build/ agree with the complete units of dsd-config.

A unit marked `complete` in a delinks.txt is linked from its library object instead of the ROM's bytes. dsd links
build/<unit>, and the linker's keep list (tools/bootstrap/lcf_keep.py) reads build/matched_link.toml. Neither is in
git, so after a pull or a change to dsd-config this puts them in step, whoever made the unit (apply_matches.py,
windows/source_units.py, a hand edit):

  - every complete unit gets its object at build/<unit>, copied out of its archive (again when the archive changed);
  - every complete unit has a row in build/matched_link.toml. A missing row is made: the archive and member come
    from windows/source_units.py or are found in the manifest's library folders, and the keep list names the
    object's global functions that symbols.txt has (the ROM has only those);
  - a row whose unit is no longer complete is marked so.

  --check  only says what it would do

Run it after a clone or a pull, then ninja. A unit whose object cannot be found is listed: run the matching sequence
(README, "Matching") then, which writes its row. A unit with a source file in src/ (the game's own code) is left to
ninja, which compiles it to build/<unit>.
"""
import os
import re
import sys
import tomllib
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(ROOT / "tools" / "bootstrap"))
sys.dont_write_bytecode = True
from filetypes import elf, manifest  # noqa: E402
from filetypes.toml import table  # noqa: E402
import extract_member  # noqa: E402

LINK = ROOT / "build" / "matched_link.toml"
HEADER = "# Objects the auto matcher placed, to link against the prebuilt archives. Written by apply_matches.py.\n"


def module_files():
    """{module: (symbols.txt, delinks.txt)} from dsd-config's config.yaml (as apply_matches.py reads it)."""
    cfg = ROOT / manifest.load(ROOT / "manifest.toml")["dsd"]["config"]
    text = cfg.read_text()
    out = {}
    m = re.search(r"(?ms)^main_module:.*?^\s+delinks:\s*(\S+).*?^\s+symbols:\s*(\S+)", text)
    out["main"] = (cfg.parent / m[2], cfg.parent / m[1])
    for block in re.split(r"(?m)^  - ", text)[1:]:
        name = re.search(r"(?m)^\s*name:\s*(\S+)", block)
        sym = re.search(r"(?m)^\s+symbols:\s*(\S+)", block)
        dl = re.search(r"(?m)^\s+delinks:\s*(\S+)", block)
        if name and sym and dl:
            out[name[1]] = (cfg.parent / sym[1], cfg.parent / dl[1])
    return out


def complete_units(delinks):
    """{unit: [(section, start, end)]} of the units marked complete."""
    out, unit, done = {}, None, False
    for ln in delinks.read_text().splitlines():
        if ln and not ln[0].isspace() and ln.rstrip().endswith(":"):
            unit, done = ln.rstrip()[:-1], False
        elif unit and ln.strip() == "complete":
            out[unit] = []
            done = True
        elif unit and done and "start:" in ln:
            m = re.search(r"(\S+)\s+start:0x([0-9a-fA-F]+) end:0x([0-9a-fA-F]+)", ln)
            out[unit].append((m[1], int(m[2], 16), int(m[3], 16)))
        elif not ln.strip():
            unit = None
    return out


def symbol_names(symbols):
    return {ln.split()[0] for ln in symbols.read_text(encoding="latin-1").splitlines() if ln.strip()}


SOURCE_EXTS = (".c", ".cpp", ".cp", ".s")


def built_from_source(unit):
    """True for a unit that ninja compiles from src/ (src/unk_02006600.o from src/unk_02006600.cpp): it needs no
    library object and no row; its object is build/<unit>, written by ninja."""
    if not unit.startswith("src/") or unit.startswith("src/lib/"):
        return False
    stem = ROOT / unit[:-2]
    return any(stem.with_suffix(e).exists() for e in SOURCE_EXTS)


def library_name(path):
    """libos.thumb.a, libos_TS100.a -> libos (as elf.Obj.library)."""
    return os.path.basename(path).split(".")[0].split("_TS")[0]


def find_object(unit):
    """(archive, member) for lib/<manifest lib>/<library>/<name>.o, from windows/source_units.py or the manifest's
    library folders; ("", path) for a plain object file there (crt0.o: lib/NitroSDK/crt0/crt0.o); None when no
    object fits."""
    try:
        import source_units
        for u in source_units.UNITS:
            if u["unit"] == unit:
                return u["archive"], u["member"]
        for lib in source_units.LIBS:
            if unit in source_units.MULTI_MODULE and unit.startswith(lib["dir"]):
                return lib["archive"], os.path.basename(unit)
    except ImportError:
        pass
    parts = unit.split("/")
    if len(parts) != 4 or parts[0] != "lib":
        return None
    lib, library, name = parts[1], parts[2], parts[3][:-2]
    data = manifest.load(ROOT / "manifest.toml")
    dirs = (data.get("lib", {}).get(lib) or {}).get("prebuilt", [])
    nth = 1
    m = re.match(r"(.*)-(\d+)$", name)  # the second member of one name in an archive: os_x-2.o is os_x.o#2
    names = [(name, 1)] + ([(m[1], int(m[2]))] if m else [])
    if name.startswith(library + "-"):  # a name two libraries share: <library>-<name>
        names.append((name[len(library) + 1:], 1))
    hits, plain = [], []
    for d in dirs:
        for dirpath, _, files in os.walk(ROOT / d):
            for f in files:
                if f == name + ".o" and library_name(f) == library:  # an object file of its own, not in an archive
                    plain.append(os.path.relpath(Path(dirpath) / f, ROOT).replace("\\", "/"))
                if not f.endswith(".a") or library_name(f) != library:
                    continue
                path = Path(dirpath) / f
                members = [os.path.basename(n.replace("\\", "/")) for n, _ in elf.archive_members(path.read_bytes())]
                for stem, nth in names:
                    # a member cut to 16 characters may have lost its .o
                    cands = [x for x in (stem + ".o", stem + ".", stem) if members.count(x) >= nth]
                    if cands:
                        member = cands[0] + (f"#{nth}" if nth > 1 else "")
                        hits.append((os.path.relpath(path, ROOT).replace("\\", "/"), member))
                        break
    hits = sorted(set(hits))
    if len(hits) > 1:  # variants of one library (ARM or Thumb, _TS...): the one with the ROM's bytes
        hits = [h for h in hits if same_bytes(*h)]
    # variants with the same bytes link the same: take the plain archive (libos.a, not libos_TS100.a)
    hits.sort(key=lambda h: (len(os.path.basename(h[0])), h[0]))
    if hits:
        return hits[0]
    return ("", sorted(plain)[0]) if len(plain) == 1 else None


_rom = {}


def same_bytes(archive, member):
    """True when every function of the object that symbols.txt places in the main module has the ROM's bytes
    there (relocated words masked), and at least one is placed. An object with no code (fx_sincos.o: a table) is
    judged by its global data instead."""
    if "main" not in _rom:
        syms = {}
        for ln in module_files()["main"][0].read_text(encoding="latin-1").splitlines():
            m = re.match(r"(\S+) kind:(?:function|data)\S* addr:0x([0-9a-fA-F]+)", ln)
            if m:
                syms.setdefault(m[1], int(m[2], 16))
        _rom["main"] = ((ROOT / "extract/arm9/arm9.bin").read_bytes(), syms)
    image, syms = _rom["main"]
    o = next((x for x in elf.read_objects(ROOT / archive) if x.member == member), None)
    if o is None:
        return False
    placed = 0
    funcs = list(o.functions())
    if not funcs:
        funcs = [s for s in o.symbols if s.bind != 0 and s.type == 0 and s.size > 0
                 and 0 < s.shndx < len(o.sections) and o.sections[s.shndx].name == ".text"]
    if not funcs:  # no code at all: the global data objects (STT_OBJECT)
        funcs = [s for s in o.symbols if s.bind != 0 and s.type == 1 and s.size > 0
                 and 0 < s.shndx < len(o.sections) and o.sections[s.shndx].data]
    for f in funcs:
        a = syms.get(f.name)
        if a is None:
            continue
        sec = o.sections[f.shndx]
        sz = min(f.size, len(sec.data) - f.value)
        code = bytearray(sec.data[f.value:f.value + sz])
        rom = image[a - 0x02000000:a - 0x02000000 + sz]
        for r in o.relocs.get(f.shndx, []):
            if f.value <= r.offset < f.value + sz:
                off = r.offset - f.value
                code[off:off + 4] = rom[off:off + 4]
        if bytes(code) != rom:
            return False
        placed += 1
    return placed > 0


_objects = {}


def keep_list(archive, member, names):
    """The object's global functions that symbols.txt has: those the ROM holds."""
    if archive not in _objects:
        _objects[archive] = list(elf.read_objects(ROOT / archive))
    for o in _objects[archive]:
        if o.member == member:
            # not local (CodeWarrior also binds 14, a processor-specific value, as global)
            return [s.name for s in o.functions() if s.bind != 0 and s.name in names]
    return None


def main():
    check = "--check" in sys.argv
    rows = tomllib.loads(LINK.read_text(encoding="utf-8")).get("object", []) if LINK.exists() else []
    by_unit = {(r["module"], r["unit"]): r for r in rows}
    complete, missing, changed = set(), [], False
    all_names = set()
    mods = module_files()
    for _, (sym_path, _) in mods.items():
        if sym_path.exists():
            all_names |= symbol_names(sym_path)
    for module, (symbols, delinks) in mods.items():
        if not delinks.exists():
            continue
        names = all_names
        for unit in complete_units(delinks):
            complete.add((module, unit))
            if built_from_source(unit):
                continue
            row = by_unit.get((module, unit))
            if row is None:
                found = find_object(unit)
                if found is None:
                    missing.append(f"{module} {unit}")
                    continue
                names = names or symbol_names(symbols)
                archive, member = found
                if not archive:  # a plain object file: every global function is kept (lcf_keep.py), as apply_matches.py writes it
                    path = member
                    row = dict(module=module, unit=unit, object=path, archive="", member=os.path.basename(path),
                               library=library_name(path), complete=True, functions_named=0)
                    print(f"  {module} {unit}: row added ({path})")
                else:
                    keep = keep_list(archive, member, names)
                    row = dict(module=module, unit=unit, object=f"{archive}({member})", archive=archive, member=member,
                               library=library_name(archive), complete=True, functions_named=len(keep or []))
                    if keep is not None:
                        row["keep"] = keep
                    print(f"  {module} {unit}: row added ({member} of {archive}, {len(keep or [])} functions kept)")
                rows.append(row)
                by_unit[(module, unit)] = row
                changed = True
            elif not row.get("complete"):
                row["complete"] = True
                changed = True
                print(f"  {module} {unit}: row marked complete")
            if "keep" not in row and row.get("archive"):
                # without a list lcf_keep.py keeps every global (not local) function of the object: give the list
                # when the ROM has fewer
                names = names or symbol_names(symbols)
                keep = keep_list(row["archive"], row["member"], names)
                o = next(x for x in _objects[row["archive"]] if x.member == row["member"])
                if keep is not None and sorted(keep) != sorted(s.name for s in o.functions() if s.bind != 0):
                    row["keep"] = keep
                    changed = True
                    print(f"  {module} {unit}: keep list of {len(keep)} functions")
    for r in rows:
        if r.get("complete") and (r["module"], r["unit"]) not in complete:
            r["complete"] = False
            changed = True
            print(f"  {r['module']} {r['unit']}: no longer complete in delinks.txt")
    copied = 0
    for r in rows:
        if not r.get("complete"):
            continue
        out = ROOT / "build" / r["unit"]
        tmp = out.with_suffix(".tmp")
        extract_member.extract(str(ROOT / r["archive"]) if r.get("archive") else "", r["member"], str(tmp),
                               str(ROOT / r["object"]) if r.get("object") and not r.get("archive") else "")
        if not out.exists() or out.read_bytes() != tmp.read_bytes():
            copied += 1
            if not check:
                os.replace(tmp, out)
                continue
            print(f"  {r['unit']}: object would be copied")
        tmp.unlink()
    if changed and not check:
        with open(LINK, "w", encoding="utf-8", newline="\n") as f:
            f.write(HEADER)
            for r in rows:
                table(f, "object", r)
    print(f"{len(complete)} complete units; {copied} objects {'to copy' if check else 'copied'}; "
          f"matched_link.toml {'unchanged' if not changed else ('would change' if check else 'written')}")
    if missing:
        print("no object found for (run the matching sequence, README \"Matching\"):\n" + "\n".join(f"    {m}" for m in missing))
        return 1
    return 0


if __name__ == "__main__":
    sys.exit(main())
