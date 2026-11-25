"""python windows/carry_names.py [--write] [--from REF]: put the committed names back into dsd-config/, and keep
the references removed from relocs.txt removed.

Not part of the daily flow: dsd-config/ is edited and committed, and nothing runs `dsd init` on it again. This is for
the one-time move to a config made again with `dsd init` (a new dsd; README, "If `dsd init` has to run again"). That
writes every symbols.txt with dsd's default names (func_..., data_...), and the auto matcher gives back only the
library names it finds. This step gives back the rest:
every name of the committed symbols.txt files (git REF, default HEAD) that is not one of dsd's defaults, matched by
module and address:

  - the symbol of the same kind (function, label, other) at that address gets the name; the new line's kind and
    size stay as dsd and the matcher made them;
  - where the address has no symbol of that kind, the committed line is added as it is (second names, labels);
  - where the matcher gave another name, the committed one wins, and the change is listed. A label is the
    exception: a label the matcher named stays, and the committed name is added beside it as a second name.

A name that another address uses already is not given, and is listed.

relocs.txt lists the places dsd takes for pointers and calls. Sometimes it takes a number for a pointer (a table of
values that happen to look like addresses); the fix is to delete that line and commit. `dsd init` writes the line
again, so this step deletes every line of a relocs.txt whose `from:` address the committed file does not have.
A pointer into a vtable is committed as `to:<vtable> add:0x8`, and dsd writes it as `to:<vtable + 8>`: where the
committed line has an `add:` and dsd's has none, the committed line is kept. A renamed symbol keeps the committed
line's scope (`multidef`, `weak`, `local`). Committed lines that dsd no longer writes are only listed.

  (no option)  shows what --write would do
  --write      writes the symbols.txt and relocs.txt files
  --from REF   take the names and references from git REF instead of HEAD

Run it after apply_matches.py --write, before source_units.py. Commit everything before running `dsd init`: names
only in the working copy are gone once it has run.
"""
import os
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
CONFIG = ROOT / "dsd-config" / "arm9"
DEFAULT = re.compile(r"^(func|data|bss)_(ov\d+_|autoload_\d+_|itcm_|dtcm_)?[0-9a-f]{8}(_unk)?$|^\.L_|^_dsd")
LINE = re.compile(r"^(\S+) kind:(\S+).*?\baddr:0x([0-9a-fA-F]+)")


def kind_class(kind):
    return "label" if kind.startswith("label") else "function" if kind.startswith("function") else "other"


def parse(lines):
    """[(index, name, class, address)] of the symbol lines."""
    out = []
    for i, ln in enumerate(lines):
        m = LINE.match(ln)
        if m:
            out.append((i, m[1], kind_class(m[2]), int(m[3], 16)))
    return out


def committed(ref, path):
    rel = path.relative_to(ROOT).as_posix()
    r = subprocess.run(["git", "show", f"{ref}:{rel}"], cwd=ROOT, capture_output=True)
    return r.stdout.decode("latin-1").replace("\r\n", "\n").split("\n") if r.returncode == 0 else None


SCOPES = ("local", "weak", "multidef")


def with_scope(line, old_line):
    """line with the scope attribute of old_line (the game's template copy of throw_length_error is `multidef`)."""
    body, sep, comment = line.partition(" //")
    have = body.split()
    for w in old_line.partition(" //")[0].split()[1:]:
        if w in SCOPES and w not in have:
            body += " " + w
    return body + sep + comment


def carry(path, old_lines):
    """The new lines of path with the names of old_lines, and the changes made and refused."""
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.split(nl)
    done, refused = [], []
    for oi, name, cls, addr in parse(old_lines):
        if DEFAULT.match(name):
            continue
        syms = parse(lines)
        here = [(i, n) for i, n, c, a in syms if a == addr and c == cls]
        if any(n == name for _, n in here):
            continue
        elsewhere = [a for _, n, _, a in syms if n == name]
        if elsewhere:
            refused.append(f"{addr:#010x} {name}: the name is at {elsewhere[0]:#010x} already")
            continue
        defaults = [(i, n) for i, n in here if DEFAULT.match(n)]
        # a label with a default name (.L_...) is renamed; a named label stays, and the name is added beside it
        if defaults or (here and cls != "label"):
            i, cur = (defaults or here)[0]
            lines[i] = with_scope(name + lines[i][len(cur):], old_lines[oi])
            done.append(f"{addr:#010x} {cur} -> {name}" + ("" if DEFAULT.match(cur) else "   (the matcher's name replaced)"))
            continue
        old_line = old_lines[oi]
        at = next((i for i, _, _, a in syms if a > addr), None)
        if at is None:  # after the last symbol line (before a trailing empty line)
            at = syms[-1][0] + 1 if syms else 0
        lines.insert(at, old_line)
        done.append(f"{addr:#010x} {name}: added ({old_line.split()[1]})")
    return nl.join(lines), done, refused


FROM = re.compile(r"^from:0x([0-9a-fA-F]+)\s")


def drop_relocs(path, old_lines):
    """The new text of path (a relocs.txt) without the lines whose from: address old_lines lacks, and with the
    committed line where it has an `add:` that dsd's line lacks (a pointer into a vtable, `to:<vtable> add:0x8`, which
    dsd writes as a pointer to the address itself); the lines dropped and replaced; the committed lines dsd did not
    write."""
    raw = path.read_bytes().decode("latin-1")
    nl = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.split(nl)
    old = {int(m[1], 16): ln for ln in old_lines if (m := FROM.match(ln))}
    have = {int(m[1], 16) for ln in lines if (m := FROM.match(ln))}
    dropped = [ln for ln in lines if (m := FROM.match(ln)) and int(m[1], 16) not in old]
    lines = [ln for ln in lines if not ((m := FROM.match(ln)) and int(m[1], 16) not in old)]
    replaced = []
    for i, ln in enumerate(lines):
        m = FROM.match(ln)
        if m and " add:" in old[int(m[1], 16)] and " add:" not in ln:
            replaced.append(f"{ln}  ->  {old[int(m[1], 16)]}")
            lines[i] = old[int(m[1], 16)]
    missing = [ln for ln in old_lines if (m := FROM.match(ln)) and int(m[1], 16) not in have]
    return nl.join(lines), dropped, replaced, missing


def main():
    write = "--write" in sys.argv
    ref = sys.argv[sys.argv.index("--from") + 1] if "--from" in sys.argv else "HEAD"
    total, refused_all = 0, 0
    for path in sorted(CONFIG.rglob("symbols.txt")):
        old = committed(ref, path)
        if old is None:
            print(f"{path.relative_to(ROOT)}: not in {ref}, left as it is")
            continue
        text, done, refused = carry(path, old)
        rel = path.relative_to(ROOT).as_posix()
        for d in done:
            print(f"  {rel}: {d}")
        for r in refused:
            print(f"  {rel}: NOT given: {r}")
        total += len(done)
        refused_all += len(refused)
        if write and done:
            path.write_bytes(text.encode("latin-1"))
    print(f"{total} names {'given back' if write else 'to give back (--write to apply)'} from {ref}"
          + (f"; {refused_all} not given" if refused_all else ""))
    removed, kept = 0, 0
    for path in sorted(CONFIG.rglob("relocs.txt")):
        old = committed(ref, path)
        if old is None:
            continue
        text, dropped, replaced, missing = drop_relocs(path, old)
        rel = path.relative_to(ROOT).as_posix()
        for ln in dropped:
            print(f"  {rel}: removed (not in {ref}): {ln}")
        for ln in replaced:
            print(f"  {rel}: {ref}'s line kept: {ln}")
        for ln in missing:
            print(f"  {rel}: in {ref} but not written by dsd: {ln}")
        removed += len(dropped)
        kept += len(replaced)
        if write and (dropped or replaced):
            path.write_bytes(text.encode("latin-1"))
    print(f"{removed} references {'removed' if write else 'to remove'} from relocs.txt, {kept} lines with an add: "
          f"{'kept' if write else 'to keep'}")
    return 1 if refused_all else 0


if __name__ == "__main__":
    sys.exit(main())
