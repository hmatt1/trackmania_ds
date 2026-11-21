#!/usr/bin/env python3
#WARN: Clanker code
"""get_mwcc_wibo.py - download the Metrowerks ARM compilers and wibo.

A run-once bootstrap step; ninja never runs it:

    python3 tools/bootstrap/get_mwcc_wibo.py

- mwccarm: the zip is checked against its SHA-1 and unpacked to tools/mwccarm/
  (tools/mwccarm/<dsversion>/<sp>/mwccarm.exe, mwasmarm.exe, mwldarm.exe).
- wibo: runs those Windows tools on Linux. Saved as tools/wibo after its SHA-256 check.

Each tool is skipped when it is already there; --force downloads it again.
"""

from __future__ import annotations

import argparse
import hashlib
import io
import os
import shutil
import sys
import urllib.request
import zipfile

sys.dont_write_bytecode = True   # no __pycache__ in tools/
TOOLS_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

MWCC_URL = "http://decomp.aetias.com/files/mwccarm.zip"
MWCC_SHA1 = "129c228aa2bb89dc1b123d86f75db84b15926a9a"
MWCC_DIR = os.path.join(TOOLS_DIR, "mwccarm")
MWCC_CHECK = os.path.join(MWCC_DIR, "2.0", "sp1p5", "mwccarm.exe")   # one file that must exist

# Release 1.2.0, whose tag points at c1a7d472 on decompals/wibo.
WIBO_URL = "https://github.com/decompals/wibo/releases/download/1.2.0/wibo-i686"
WIBO_SHA256 = "2575d3b0a2f408b2c2b0850db56f1af5d005a138394a6774eba77b6708ecc304"
WIBO_PATH = os.path.join(TOOLS_DIR, "wibo")


def fetch(url: str, algo: str, expected: str) -> bytes:
    print(f"downloading {url}", file=sys.stderr)
    with urllib.request.urlopen(url) as r:
        data = r.read()
    got = hashlib.new(algo, data).hexdigest()
    if got != expected:
        sys.exit(f"{url}: {algo} is {got}, expected {expected}")
    return data


def get_mwcc() -> None:
    data = fetch(MWCC_URL, "sha1", MWCC_SHA1)
    with zipfile.ZipFile(io.BytesIO(data)) as z:
        # The zip holds one top-level folder, mwccarm/; unpack its contents into MWCC_DIR.
        for info in z.infolist():
            parts = info.filename.split("/", 1)
            if len(parts) < 2 or not parts[1] or info.is_dir():
                continue
            dest = os.path.join(MWCC_DIR, parts[1])
            os.makedirs(os.path.dirname(dest), exist_ok=True)
            with z.open(info) as src, open(dest, "wb") as dst:
                shutil.copyfileobj(src, dst)
    if not os.path.exists(MWCC_CHECK):
        sys.exit(f"unpacked mwccarm, but {MWCC_CHECK} is missing")


def get_wibo() -> None:
    data = fetch(WIBO_URL, "sha256", WIBO_SHA256)
    tmp = WIBO_PATH + ".part"
    with open(tmp, "wb") as f:
        f.write(data)
    os.chmod(tmp, 0o755)
    os.replace(tmp, WIBO_PATH)


def main() -> int:
    ap = argparse.ArgumentParser(description="Download mwccarm and wibo into tools/.")
    ap.add_argument("--force", action="store_true", help="download even if already present")
    args = ap.parse_args()

    for name, check, get in (("mwccarm", MWCC_CHECK, get_mwcc), ("wibo", WIBO_PATH, get_wibo)):
        if os.path.exists(check) and not args.force:
            print(f"{name}: {os.path.relpath(check, TOOLS_DIR)} exists", file=sys.stderr)
            continue
        get()
        print(f"{name}: done", file=sys.stderr)
    return 0


if __name__ == "__main__":
    sys.exit(main())
