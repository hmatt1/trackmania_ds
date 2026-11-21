#!/usr/bin/env python3
"""extract_member.py ARCHIVE MEMBER OUT: copy one member of an ar archive (or a plain .o, ARCHIVE "")
to OUT, for linking a library object the auto matcher placed (build/matched_link.toml).
Called by apply_matches.py; never from build.ninja.

    MEMBER is the name as the matcher wrote it: os_init.o, or os_init.o#2 for the second member of
    that name in one archive.
"""
import os
import shutil
import sys
from pathlib import Path

sys.path.insert(0, str(Path(os.path.abspath(__file__)).parents[1]))
from filetypes import elf  # noqa: E402


def extract(archive, member, out, obj=""):
    """Write one member of an archive (or the plain .o at obj, when archive is empty) to out."""
    os.makedirs(os.path.dirname(out) or ".", exist_ok=True)
    if not archive:
        shutil.copyfile(obj, out)
        return
    name, _, nth = member.partition("#")
    seen = 0
    for mname, body in elf.archive_members(open(archive, "rb").read()):
        if os.path.basename(mname.replace("\\", "/")) == name:
            seen += 1
            if seen == int(nth or 1):
                open(out, "wb").write(body)
                return
    sys.exit(f"extract_member: {member} not in {archive}")


def main():
    archive, member, out, *src = sys.argv[1:]
    extract(archive, member, out, *src)


if __name__ == "__main__":
    main()
