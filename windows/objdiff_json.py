"""objdiff_json.py - write objdiff.json: dsd's objdiff config, with base objects objdiff cannot use left out.

    python windows/objdiff_json.py <dsd> <objects.txt> <out>

ninja runs it (`ninja objdiff.json`, the rule objdiff_json in manifest.toml). It runs
`dsd objdiff --stdout --custom-make ninja` and takes `base_path` out of a unit (objdiff then shows the
unit's target only) when:

- the link does not use the object: build/objects.txt, written by the lcf step, does not list it. These are
  the placeholder units of the objects that span ARM9 and ITCM/DTCM (`itcm/maya_itcm` and the like; README,
  "Multi-module ITCM / DTCM linking"); no such file is ever built, and objdiff stops at the first missing one;
- objdiff cannot read the pair (BAD_BASE below).
"""
import json
import os
import subprocess
import sys

CONFIG = "dsd-config/arm9/config.yaml"

# Nintendo's binary-only libdgt object: DGTi_hash2_arm4_small starts at 0x14 with size 0x294, the size of the
# whole .text, so it ends 0x14 past it, and objdiff refuses the unit ("Symbol data out of bounds: 0x14..0x2a8").
# There is no source to compare it with.
BAD_BASE = {"lib/NitroSDK/libdgt/sha1s-arm4cw"}


def norm(path: str) -> str:
    return os.path.normpath(path).lower()


def main() -> int:
    dsd, objects_txt, out = sys.argv[1:4]
    text = subprocess.run([dsd, "objdiff", "--config-path", CONFIG, "--stdout", "--custom-make", "ninja"],
                          check=True, capture_output=True, text=True).stdout
    config = json.loads(text)
    with open(objects_txt, encoding="utf-8") as f:
        linked = {norm(line.strip().strip('"')) for line in f if line.strip()}
    dropped = 0
    for unit in config["units"]:
        base = unit.get("base_path")
        if base and (norm(base) not in linked or unit["name"] in BAD_BASE):
            del unit["base_path"]
            dropped += 1
    tmp = out + ".tmp"
    with open(tmp, "w", encoding="utf-8", newline="\n") as f:
        json.dump(config, f, indent=2)
        f.write("\n")
    os.replace(tmp, out)
    print(f"{out}: {len(config['units'])} units, base_path left out of {dropped}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
