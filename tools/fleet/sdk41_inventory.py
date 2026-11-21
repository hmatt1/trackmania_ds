#!/usr/bin/env python3
"""SDK 4.1, step 1: what the collections hold to work from. Read-only.

    python tools/fleet/sdk41_inventory.py <collections> <out folder>

Writes three tables:

  roms_41_words.tsv   per ROM of roms_41: game code, the SDK version word before "nitrocode" (read with
                      fleet.py's read_rom), and the "[SDK+...]" tags
  sdk_builds.tsv      per SDK folder of NitroSDK_collection: version.h's date and version, the kinds of
                      files it holds, and what its lib/ARM9-TS/Rom archives say of their own build: the
                      compiler (.comment), the CodeWarrior install path and the source path (debug info)
  header_logs.tsv     the "Revision ..." entries of the CVS logs in the headers (include/ and
                      build/libraries/) that NitroSDK_4_2 has and NitroSDK_4_0 lacks: the only dated
                      record of changes between the two in the collections

Nothing is taken from a folder name except the folder's own identity.
"""
import collections
import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
import fleet  # noqa: E402

REV = re.compile(r"^\s*Revision\s+([\d.]+)\s+(\d{4})/(\d\d)/(\d\d)\s+[\d:]+\s+(\S+)")


def logs(folder):
    """{header: [(revision, date, author, text)]} for the library headers of an SDK folder."""
    out = {}
    for f in sorted(folder.rglob("*.h")):
        rel = f.relative_to(folder).as_posix()
        if rel.startswith(("build/demos", "build/tools")):
            continue
        txt = f.read_bytes().decode("shift_jis", "replace").splitlines()
        ents, i = [], 0
        while i < len(txt):
            m = REV.match(txt[i])
            if not m:
                i += 1
                continue
            j, msg = i + 1, []
            while j < len(txt) and txt[j].strip() and not REV.match(txt[j]) and "$NoKeywords" not in txt[j] and "*/" not in txt[j]:
                msg.append(txt[j].strip())
                j += 1
            ents.append((m[1], f"{m[2]}-{m[3]}-{m[4]}", m[5], " / ".join(msg)))
            i = j
        out[rel] = ents
    return out


def main():
    coll, out = Path(sys.argv[1]), Path(sys.argv[2])
    out.mkdir(parents=True, exist_ok=True)

    with open(out / "roms_41_words.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("rom\tgame_code\tword\tsdk\tarm9_compressed\toverlays\ttags\n")
        for p in sorted((coll / "roms_41").glob("*.nds")):
            r = fleet.read_rom(p)
            f.write(f"{p.stem}\t{r['code']}\t{r['word']:08x}\t{fleet.ver(r['word'])}\t{r['packed']}\t{r['overlays']}\t{' '.join(sorted(r['tags']))}\n")

    with open(out / "sdk_builds.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("folder\tversion_h\tdate\tfile_kinds\tcompiler (.comment, objects)\tCodeWarrior path (mentions)\tsource path\n")
        for d in sorted(p for p in (coll / "NitroSDK_collection").iterdir() if p.is_dir()):
            vh = d / "include/nitro/version.h"
            v = dict(re.findall(r"#define\s+SDK_VERSION_(\w+)\s+(\d+)", vh.read_text("latin-1"))) if vh.is_file() else {}
            kinds = collections.Counter(x.suffix for x in d.rglob("*") if x.is_file())
            comp, cw, src = collections.Counter(), collections.Counter(), collections.Counter()
            for a in sorted((d / "lib/ARM9-TS/Rom").glob("*.a")):
                b = a.read_bytes()
                comp.update(m.decode()[25:] for m in re.findall(rb"Metrowerks C/C\+\+ for ARM [\d.]+", b))
                cw.update(m.decode() for m in re.findall(rb"Program Files\\[^\\]+\\(CW[^\\]+)\\", b))
                src.update(m.decode() for m in re.findall(rb"([A-Z]:\\[ -~]{0,80}?\\NitroSDK)\\build\\libraries\\", b))
            j = lambda c: ", ".join(f"{k} ({n})" for k, n in sorted(c.items()))
            f.write(f"{d.name}\t{v.get('MAJOR', '?')}.{v.get('MINOR', '?')}.{v.get('RELSTEP', '?')}\t{v.get('DATE', '')}\t"
                    f"{j(kinds)}\t{j(comp)}\t{j(cw)}\t{j(src)}\n")

    a, b = logs(coll / "NitroSDK_collection/NitroSDK_4_0"), logs(coll / "NitroSDK_collection/NitroSDK_4_2")
    rows = []
    for rel in sorted(b):
        old = set(a.get(rel, []))
        for e in b[rel]:
            if e not in old and (rel not in a or e[1] >= "2007-01-01"):
                rows.append((e[1], rel, e[0], e[2], "new file" if rel not in a else "", e[3]))
    with open(out / "header_logs.tsv", "w", encoding="utf-8", newline="\n") as f:
        f.write("date\theader\trevision\tauthor\tnote\ttext\n")
        for r in sorted(rows):
            f.write("\t".join(r) + "\n")
    print(f"{len(rows)} log entries in NitroSDK_4_2's headers that NitroSDK_4_0 lacks")


if __name__ == "__main__":
    main()
