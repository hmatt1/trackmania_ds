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


def main() -> int:
    dsd, objects_txt, out = sys.argv[1:4]
    text = subprocess.run([dsd, "objdiff", "--config-path", CONFIG, "--stdout", "--custom-make", "ninja"],
                          check=True, capture_output=True, text=True).stdout
    config = json.loads(text)
    with open(objects_txt, encoding="utf-8") as f:
        paths = [line.strip().strip('"').replace("\\", "/") for line in f if line.strip()]
    linked = {norm(p) for p in paths}
    placeholders = replaced_by(paths)
    dropped = mapped = 0
    for unit in config["units"]:
        base = unit.get("base_path")
        if base and (norm(base) not in linked or unit["name"] in BAD_BASE):
            del unit["base_path"]
            dropped += 1
        stem = unit["name"].split("/")[-1].lower()
        if unit["name"].startswith(("itcm/", "dtcm/")) and stem in placeholders and "base_path" not in unit:
            unit["base_path"] = placeholders[stem]
            unit.setdefault("metadata", {})["complete"] = True
            mapped += 1
    tmp = out + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        json.dump(config, f, indent=2)
        f.write("\n")
    os.replace(tmp, out)
    print(f"{out}: {len(config['units'])} units, base_path left out of {dropped}, "
          f"{mapped} placeholders given their linked object")
    return 0


if __name__ == "__main__":
    sys.exit(main())
