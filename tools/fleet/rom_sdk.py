#!/usr/bin/env python3
"""Print the Nitro/Twl SDK version each DS ROM under a folder was built with.

    python tools/fleet/rom_sdk.py <folder> [--sdk 4.1] [--tsv]

    <folder>    searched recursively for *.nds, *.srl, *.dsi and *.ids (a single ROM file works too)
    --sdk 4.1   only the ROMs whose version starts with this (4.1 matches 4.1.30000 to 4.1.30003)
    --tsv       tab-separated: version, word, game code, title, path

The version is the word the SDK's startup code (crt0) leaves in the ARM9 program, 4 bytes before the
marker 21 06 C0 DE DE C0 06 21: major, minor and patch level, e.g. 04017533 = 4.1.30003. That part of the
program is never compressed, so the ROM is not unpacked; only its header and the first 32 KB of the ARM9
are read. Stands alone: no other file of this project is needed.
"""
import argparse
import struct
import sys
from pathlib import Path

MAGIC = bytes.fromhex("2106c0dedec00621")
EXTS = {".nds", ".srl", ".dsi", ".ids"}


def read(path):
    """(version text or None, word or None, game code, title, note)."""
    with open(path, "rb") as f:
        head = f.read(0x200)
        if len(head) < 0x200:
            return None, None, "", "", "too short for a DS ROM"
        title = head[0:12].split(b"\0")[0].decode("ascii", "replace")
        code = head[0xC:0x10].decode("ascii", "replace")
        off, _entry, _ram, size = struct.unpack_from("<4I", head, 0x20)
        if off < 0x200 or size == 0:
            return None, None, code, title, "no ARM9 program in the header"
        f.seek(off)
        arm9 = f.read(min(size, 0x8000))
    i = arm9.find(MAGIC)
    if i < 4:
        return None, None, code, title, "no SDK marker (encrypted, homebrew, or not a DS ROM)"
    word = struct.unpack_from("<I", arm9, i - 4)[0]
    return f"{word >> 24}.{(word >> 16) & 255}.{word & 0xffff}", word, code, title, ""


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("folder", type=Path)
    ap.add_argument("--sdk", default="", help="only versions starting with this, e.g. 4.1")
    ap.add_argument("--tsv", action="store_true")
    a = ap.parse_args()
    if hasattr(sys.stdout, "reconfigure"):
        sys.stdout.reconfigure(encoding="utf-8", errors="replace")
    if a.folder.is_file():
        files = [a.folder]
    else:
        files = sorted(p for p in a.folder.rglob("*") if p.suffix.lower() in EXTS and p.is_file())
    want = a.sdk.rstrip(".")
    shown, counts = 0, {}
    for p in files:
        try:
            v, word, code, title, note = read(p)
        except OSError as e:
            v, word, code, title, note = None, None, "", "", f"cannot read: {e}"
        if want and not (v and (v == want or v.startswith(want + "."))):
            continue
        shown += 1
        key = ".".join(v.split(".")[:2]) if v else "unknown"
        counts[key] = counts.get(key, 0) + 1
        if a.tsv:
            print("\t".join([v or "", f"{word:08x}" if word is not None else "", code, title, str(p), note]))
        else:
            print(f"{v or '?':<11} {code:<4} {title:<12} {p}" + (f"   ({note})" if note else ""))
    if not a.tsv:
        print(f"\n{shown} of {len(files)} ROMs listed" + (f" (SDK {want})" if want else "") + ": "
              + ", ".join(f"{k}: {n}" for k, n in sorted(counts.items())))


if __name__ == "__main__":
    main()
