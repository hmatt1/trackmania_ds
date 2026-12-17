"""Rename one identifier of the game's code everywhere it has to change, so the ROM stays byte-for-byte the same.

    python windows/rename.py <old> <new>                  dry run: every file and line that would change
    python windows/rename.py <old> <new> --write          apply, then `ninja` and `ninja check`; every file is put
                                                          back if either fails or a renamed function is no longer
                                                          defined under its new name (objdiff pairs by name)
    python windows/rename.py <Class>::<old> <new> [...]   a member (virtual vfN, method, field) of one class only
    python windows/rename.py --batch renames.txt [--write]
                                                          several renames (`old new` per line, # comments), applied
                                                          in order, one build check at the end
    python windows/rename.py ... --write --no-check       apply without building (check later, or --revert)
    python windows/rename.py --revert                     put back the files of the last --write

What it renames:
  - src/**/*.{c,cpp,h} outside src/vendor: the whole identifier (case-sensitive, `Unk_020dd464` is not
    `Unk_020dd464_87C`), in code and comments. Not touched: `#include` lines (file names), text after `Was ` (the
    old placeholder an `// EVIDENCE:` comment keeps). A string literal holding the name stops it (ROM bytes).
  - every symbols.txt (main, ITCM, DTCM, overlays), keep.txt and lcf_symbols.txt: a plain name equal to <old>, and
    in C++ mangled names (`_ZN12Unk_020dd4643vf3Ev`) every <source-name> that is <old>, found by parsing the name
    (nested names, template arguments, substitutions, vtables `_ZTV`, thunks `_ZThn`/`_ZTv`, guard variables `_ZGV`,
    local names `_ZZ`), the length prefix rewritten (`_ZN11GraphicsMgr3vf3Ev`).
  - workbench_names.tsv (if there is one): the name column.
  Not renamed: file names (`unk_02006588.h`, `__sinit_unk_0205e334.cpp`), src/vendor, docs/ (docs/tests included).

A global name (type, free function, `func_<addr>`, `data_<addr>`, C++ global) is given as it is. A name several
classes have (`vf3`, `unk_04`, `update`) must be given as `Class::name`: then only symbols whose <source-name> sits
right after Class (its template arguments aside) change, and in src/: `Class::name`, the name in Class's body and in
the bodies of `Class::f(...)`. Uses through `p->name` / `x.name` elsewhere cannot be told apart without types, so
each is tried with the compiler (a copy of src/ in build/rename_tmp): a use the compiler refuses under the new name is
put back, an old use it refuses (`undefined identifier 'vf3'`) is renamed, until every unit that can see Class
compiles. Overrides are separate members: rename Base::vf3 and Derived::vf3 together (a batch), else the vtables
change and `ninja check` fails.

Refused: an <old> found nowhere; a <new> that exists already (anywhere for a global name, in Class for a member);
an <old> that is a member of several classes but given without Class; an <old> in a name that cannot be parsed, in a
string literal, in delinks.txt (a file name) or in a typeinfo name (`_ZTS`: RTTI strings are ROM bytes; the game is
built with -RTTI off and has none). When arm-none-eabi-c++filt is on the PATH (or in the GNU Arm toolchain folder),
each changed mangled name is also demangled before and after, and the two may differ only by <old> -> <new>.

The evidence comment (`// EVIDENCE: ... Was Unk_02xxxxxx.`, .opencode naming plan) is written by hand after the
rename; this tool never changes the old name after `Was `.
"""
import argparse
import json
import os
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[1]
sys.path.insert(0, str(ROOT / "tools"))
sys.dont_write_bytecode = True

SRC = ROOT / "src"
CFG = ROOT / "dsd-config"
TSV = ROOT / "workbench_names.tsv"
BACKUP = ROOT / "build" / "rename_backup.json"
TMP = ROOT / "build" / "rename_tmp"
SRC_EXTS = (".c", ".cpp", ".h")
IDENT = re.compile(r"[A-Za-z_][A-Za-z0-9_]*\Z")
CXXFILT = (shutil.which("arm-none-eabi-c++filt")
           or next((p for p in [r"C:\Program Files (x86)\GNU Arm Embedded Toolchain\10 2021.10\bin\arm-none-eabi-c++filt.exe"]
                    if os.path.exists(p)), None))


# ---------------------------------------------------------------------------------------------------------------
# Itanium C++ ABI names (the part CodeWarrior writes)

class BadName(Exception):
    pass


class Mangled:
    """Parse a mangled name and record every <source-name>: (digits start, end, identifier, owner), where owner is
    the identifier of the class or namespace the name is nested in (template arguments aside), None at top level.
    Substitutions (S_, S0_, St, Sa, ...) resolve to what they stand for, so an owner reached through one is known."""

    BUILTIN = set("vwbcahstijlmxynofdegz")
    STD_SUBS = {"t": "std", "a": "allocator", "b": "basic_string", "s": "basic_string", "i": "basic_istream",
                "o": "basic_ostream", "d": "basic_iostream"}

    def __init__(self, s):
        self.s, self.i, self.names, self.subs = s, 0, [], []
        if not s.startswith("_Z"):
            raise BadName("not mangled")
        self.i = 2
        self.encoding(top=True)
        if self.i != len(s):
            raise BadName(f"trailing text at {self.i}")

    # helpers
    def peek(self, n=1):
        return self.s[self.i:self.i + n]

    def eat(self, t):
        if self.s.startswith(t, self.i):
            self.i += len(t)
            return True
        return False

    def need(self, t):
        if not self.eat(t):
            raise BadName(f"expected {t!r} at {self.i}")

    def number(self):
        self.eat("n")
        j = self.i
        while self.i < len(self.s) and self.s[self.i].isdigit():
            self.i += 1
        if j == self.i:
            raise BadName(f"expected a number at {j}")
        return int(self.s[j:self.i])

    def at_end(self, stop):
        return self.i >= len(self.s) or (stop and self.peek() == "E")

    # grammar
    def encoding(self, top=False, stop=False):
        if self.peek() == "T" and self.peek(2) in ("TV", "TT", "TI", "TS"):
            self.i += 2
            last = self.type()
            if self.eat("__"):  # CodeWarrior's vtable of a virtual base: _ZTV<class>__<base>_at_<offset>
                self.type()
                self.need("_at_")
                self.number()
            return last
        if self.eat("Th"):
            self.number(); self.need("_")
            return self.encoding(top, stop)
        if self.eat("Tv"):
            self.number(); self.need("_"); self.number(); self.need("_")
            return self.encoding(top, stop)
        if self.eat("Tc"):
            for _ in range(2):
                if self.eat("h"):
                    self.number(); self.need("_")
                else:
                    self.need("v"); self.number(); self.need("_"); self.number(); self.need("_")
            return self.encoding(top, stop)
        if self.eat("GV"):
            return self.name()
        last = self.name()
        while not self.at_end(stop or not top):  # the parameter types of a function
            self.type()
        return last

    def name(self):
        """<name>; returns its last identifier. Adds the substitution candidates a name adds (not the whole name)."""
        c = self.peek()
        if c == "N":
            return self.nested()
        if c == "Z":
            return self.local()
        if self.peek(2) == "St":
            self.i += 2
            last = self.unqualified("std")
            if self.peek() == "I":
                self.subs.append(last)
                self.template_args()
            return last
        if c == "S":
            last = self.substitution()
            if self.peek() == "I":
                self.template_args()
            return last
        last = self.unqualified(None)
        if self.peek() == "I":
            self.subs.append(last)
            self.template_args()
        return last

    def nested(self):
        self.need("N")
        while self.peek() in ("r", "V", "K"):
            self.i += 1
        if self.peek() in ("R", "O"):
            self.i += 1
        last, pending = None, None  # pending: the prefix so far, added when another component follows
        sure = True                 # False once the prefix went through a substitution or a template parameter
        while not self.eat("E"):
            if self.i >= len(self.s):
                raise BadName("unterminated nested name")
            if pending is not None:
                self.subs.append(pending)
                pending = None
            c = self.peek()
            if c == "I":
                self.template_args()
                pending = last
            elif self.peek(2) == "St":
                self.i += 2
                last = "std"
            elif c == "S":
                last, sure = self.substitution(), False
            elif c == "T":
                self.template_param()
                last, pending, sure = None, None, False
                continue
            elif c == "N":  # CodeWarrior's `typename A::B::type`: a nested name as the first component
                last = self.nested()
                pending, sure = None, False
                continue
            else:
                k = len(self.names)
                last = pending = self.unqualified(last, sure)
                if len(self.names) > k:  # a <source-name>: the owner of what follows, known for sure
                    sure = True
        return last

    def local(self):
        self.need("Z")
        self.encoding(stop=True)
        self.need("E")
        if self.eat("s"):
            last = None
        else:
            last = self.name()
        if self.eat("__"):
            self.number(); self.need("_")
        elif self.peek() == "_" and self.peek(2)[1:].isdigit():
            self.i += 2
        return last

    def unqualified(self, owner, sure=True):
        c = self.peek()
        if c.isdigit():
            return self.source_name(owner, sure)
        if c == "C" and self.peek(2)[1:] in ("1", "2", "3"):
            self.i += 2
            return owner
        if c == "D" and self.peek(2)[1:] in ("0", "1", "2"):
            self.i += 2
            return owner
        if self.eat("cv"):
            self.type()
            return owner
        if self.eat("li"):
            return self.source_name(None)
        if c == "v" and self.peek(2)[1:].isdigit():
            self.i += 2
            return self.source_name(None)
        if len(self.peek(2)) == 2 and self.peek(2).isalpha() and self.peek(2)[0].islower():
            self.i += 2  # an operator name (pl, aS, nw, ...)
            return owner
        raise BadName(f"unknown name at {self.i}")

    def source_name(self, owner, sure=True):
        j = self.i
        n = self.number()
        if self.s[j] == "n":
            raise BadName("negative length")
        ident = self.s[self.i:self.i + n]
        if len(ident) != n:
            raise BadName("source name runs past the end")
        self.i += n
        self.names.append((j, self.i, ident, owner if sure else "?"))  # "?": the owner went through a substitution
        return ident

    def substitution(self):
        self.need("S")
        c = self.peek()
        if c in self.STD_SUBS:
            self.i += 1
            return self.STD_SUBS[c]
        j = self.i
        while self.peek() and self.peek() != "_":
            if not (self.peek().isdigit() or self.peek().isupper()):
                raise BadName(f"bad substitution at {j}")
            self.i += 1
        seq = self.s[j:self.i]
        self.need("_")
        idx = 0 if not seq else int(seq, 36) + 1
        # CodeWarrior numbers the candidates of deep MSL templates differently from the ABI (c++filt misreads those
        # too): what a substitution stands for is only a guess, so an owner reached through one is marked unsure
        return self.subs[idx] if idx < len(self.subs) else None

    def template_param(self):
        self.need("T")
        if not self.eat("_"):
            self.number(); self.need("_")

    def template_args(self):
        self.need("I")
        while not self.eat("E"):
            if self.i >= len(self.s):
                raise BadName("unterminated template arguments")
            self.template_arg()

    def template_arg(self):
        if self.eat("L"):
            if self.eat("_Z"):
                self.encoding(stop=True)
                self.need("E")
                return
            self.type()
            while self.peek() and self.peek() != "E":
                self.i += 1
            self.need("E")
        elif self.eat("J"):
            while not self.eat("E"):
                self.template_arg()
        elif self.eat("X"):
            # only the forms MSL uses: X T0_ E, and X sr <type> <source-name> E (`Xsr...5valueE`)
            if self.peek() == "T":
                self.template_param()
                self.need("E")
                return
            if not self.eat("sr"):
                raise BadName("expression template argument")
            self.type()
            while self.peek().isdigit():
                self.source_name(None, False)
                if self.peek() == "I":
                    self.template_args()
            self.need("E")
        else:
            self.type()

    def type(self):
        c = self.peek()
        if c in self.BUILTIN:
            self.i += 1
            return None
        if c == "u":
            self.i += 1
            last = self.source_name(None)
            self.subs.append(last)
            return last
        if c == "D":
            d = self.peek(2)[1:]
            if d in tuple("dfehisn"):
                self.i += 2
                return None
            if d == "p":
                self.i += 2
                last = self.type()
                self.subs.append(last)
                return last
            raise BadName(f"unknown D type at {self.i}")
        if c in ("r", "V", "K"):
            while self.peek() in ("r", "V", "K"):
                self.i += 1
            last = self.type()
            self.subs.append(last)
            return last
        if c in ("P", "R", "O", "C", "G"):
            self.i += 1
            last = self.type()
            self.subs.append(last)
            return last
        if c == "F":
            self.i += 1
            self.eat("Y")
            while not self.eat("E"):
                if self.i >= len(self.s):
                    raise BadName("unterminated function type")
                self.type()
            self.subs.append(None)
            return None
        if c == "A":
            self.i += 1
            if self.peek().isdigit():
                self.number()
            self.need("_")
            self.type()
            self.subs.append(None)
            return None
        if c == "M":
            self.i += 1
            self.type()
            self.type()
            self.subs.append(None)
            return None
        if c == "T":
            self.template_param()
            self.subs.append(None)
            if self.peek() == "I":
                self.template_args()
                self.subs.append(None)
            return None
        if c == "S" and self.peek(2) != "St":
            last = self.substitution()
            if self.peek() == "I":
                self.template_args()
                self.subs.append(last)
            return last
        if c == "N" or c == "Z" or c.isdigit() or self.peek(2) == "St":
            last = self.name()
            self.subs.append(last)
            return last
        raise BadName(f"unknown type at {self.i}")


def rename_symbol(sym, old, new, owner):
    """(new symbol name, count) for one symbol name. owner None: every <source-name> `old` (and a plain name equal to
    `old`); owner set: only those nested right in `owner`. Raises BadName when `old` occurs in a name that does not
    parse."""
    if sym == old and owner is None:
        return new, 1
    if old not in sym:
        return sym, 0
    if not sym.startswith("_Z"):
        return sym, 0  # a plain C name that only contains old (`__sinit_unk_...cpp`, `func_x_y`): another name
    m = Mangled(sym)
    hits = []
    for a, b, ident, own in m.names:
        if ident != old:
            continue
        if owner is None or own == owner:
            hits.append((a, b))
        elif own == "?" and any(n[2] == owner for n in m.names):
            # (a substitution only stands for a part of the same name: without owner in it, not owner's member)
            raise BadName(f"{old} is nested in a class reached through a substitution, which is not known for sure")
    if not hits:
        return sym, 0
    out, at = [], 0
    for a, b in hits:
        out.append(sym[at:a])
        out.append(f"{len(new)}{new}")
        at = b
    out.append(sym[at:])
    return "".join(out), len(hits)


def owners_of(sym, old):
    """The owners of every <source-name> `old` in a mangled name (None: not nested)."""
    if old not in sym or not sym.startswith("_Z"):
        return {None} if sym == old else set()
    return {own for _, _, ident, own in Mangled(sym).names if ident == old}


# ---------------------------------------------------------------------------------------------------------------
# Files

class Files:
    """The text of every file touched so far (latin-1, so bytes and line ends come back as they were)."""

    def __init__(self):
        self.text, self.orig = {}, {}

    def get(self, path):
        path = Path(path)
        if path not in self.text:
            self.orig[path] = path.read_bytes().decode("latin-1") if path.exists() else None
            self.text[path] = self.orig[path]
        return self.text[path]

    def set(self, path, text):
        self.get(path)
        self.text[Path(path)] = text

    def changed(self):
        return [p for p in self.text if self.text[p] != self.orig[p]]

    def write(self):
        for p in self.changed():
            p.write_bytes(self.text[p].encode("latin-1"))

    def restore(self):
        for p in self.changed():
            p.write_bytes(self.orig[p].encode("latin-1"))


def src_files():
    return sorted(p for p in SRC.rglob("*") if p.suffix in SRC_EXTS and p.is_file()
                  and "vendor" not in p.relative_to(SRC).parts)


def symbol_files():
    return sorted(CFG.rglob("symbols.txt"))


def rel(p):
    return os.path.relpath(p, ROOT).replace("\\", "/")


# ---------------------------------------------------------------------------------------------------------------
# C/C++ source: where code, comments and strings are

def lex(text):
    """(masked, regions): masked is text with comments and string/char literals blanked (same length, newlines kept);
    regions is [(start, end, 'comment'|'string')]."""
    out, regions, i, n = list(text), [], 0, len(text)
    while i < n:
        c = text[i]
        if text.startswith("//", i):
            j = text.find("\n", i)
            j = n if j < 0 else j
            regions.append((i, j, "comment"))
        elif text.startswith("/*", i):
            j = text.find("*/", i + 2)
            j = n if j < 0 else j + 2
            regions.append((i, j, "comment"))
        elif c in "\"'":
            j = i + 1
            while j < n and text[j] != c and text[j] != "\n":
                j += 2 if text[j] == "\\" else 1
            j = min(j + 1, n)
            regions.append((i, j, "string"))
        else:
            i += 1
            continue
        for k in range(i, j):
            if out[k] != "\n":
                out[k] = " "
        i = j
    return "".join(out), regions


def region_at(regions, pos):
    import bisect
    k = bisect.bisect_right([r[0] for r in regions], pos) - 1
    if k >= 0 and regions[k][0] <= pos < regions[k][1]:
        return regions[k][2]
    return "code"


def match_brace(masked, at, open_="{", close="}"):
    depth = 0
    for k in range(at, len(masked)):
        if masked[k] == open_:
            depth += 1
        elif masked[k] == close:
            depth -= 1
            if depth == 0:
                return k + 1
    return len(masked)


def class_bodies(masked, cls):
    """[(start, end)] of the bodies of `class/struct/union cls ... { ... }` (definitions, not declarations)."""
    out = []
    for m in re.finditer(r"\b(?:class|struct|union)\s+" + re.escape(cls) + r"\b", masked):
        k = m.end()
        while k < len(masked) and masked[k] not in "{;()":
            k += 1
        if k < len(masked) and masked[k] == "{":
            out.append((k, match_brace(masked, k)))
    return out


def all_class_bodies(masked):
    """{class name: [(start, end)]} for every class/struct/union definition."""
    out = {}
    for m in re.finditer(r"\b(?:class|struct|union)\s+([A-Za-z_]\w*)\b", masked):
        k = m.end()
        while k < len(masked) and masked[k] not in "{;()":
            k += 1
        if k < len(masked) and masked[k] == "{":
            out.setdefault(m[1], []).append((k, match_brace(masked, k)))
    return out


def member_def_bodies(masked, cls):
    """[(start, end)] of out-of-class member function definitions `cls[<...>]::f(...) [: init] { ... }`, from the
    parameter list to the closing brace."""
    out = []
    for m in re.finditer(r"\b" + re.escape(cls) + r"\s*(?:<[^;{}()]*>)?\s*::\s*~?\w+\s*\(", masked):
        k = m.end() - 1
        k = match_brace(masked, k, "(", ")")
        j = k
        while j < len(masked) and masked[j] not in "{;":
            if masked[j] == "(":
                j = match_brace(masked, j, "(", ")")
                continue
            j += 1
        if j < len(masked) and masked[j] == "{":
            out.append((m.start(), match_brace(masked, j)))
    return out


def qualifier_before(masked, pos):
    """The class name in `Name::` or `Name<...>::` right before pos, '' for a bare `::`, None for no qualifier."""
    k = pos
    while k > 0 and masked[k - 1] in " \t":
        k -= 1
    if masked[k - 2:k] != "::":
        return None
    k -= 2
    while k > 0 and masked[k - 1] in " \t":
        k -= 1
    if k > 0 and masked[k - 1] == ">":
        depth = 0
        while k > 0:
            k -= 1
            if masked[k] == ">":
                depth += 1
            elif masked[k] == "<":
                depth -= 1
                if depth == 0:
                    break
        while k > 0 and masked[k - 1] in " \t":
            k -= 1
    m = re.search(r"([A-Za-z_]\w*)$", masked[:k])
    return m[1] if m else ""


def accessor_before(masked, pos):
    k = pos
    while k > 0 and masked[k - 1] in " \t\n":
        k -= 1
    return masked[k - 2:k] == "->" or (masked[k - 1:k] == "." and not masked[k - 2:k - 1].isdigit())


def word_re(name):
    return re.compile(r"(?<![A-Za-z0-9_$])" + re.escape(name) + r"(?![A-Za-z0-9_$])")


def line_of(text, pos):
    return text.count("\n", 0, pos) + 1


def line_text(text, pos):
    a = text.rfind("\n", 0, pos) + 1
    b = text.find("\n", pos)
    return text[a:b if b >= 0 else len(text)].rstrip("\r")


def in_include_or_was(text, pos):
    lt = line_text(text, pos)
    if re.match(r"\s*#\s*include\b", lt):
        return True
    return text[max(0, pos - 4):pos] == "Was "


class Site:
    __slots__ = ("path", "pos", "kind", "on")

    def __init__(self, path, pos, kind, on):
        self.path, self.pos, self.kind, self.on = path, pos, kind, on  # kind: definite / tentative; on: renamed now


# ---------------------------------------------------------------------------------------------------------------
# One rename

class Refused(Exception):
    pass


class Rename:
    def __init__(self, files, old, new, quiet=False):
        self.files, self.quiet = files, quiet
        self.owner, self.old = (old.rsplit("::", 1) if "::" in old else (None, old))
        self.new = new
        if not IDENT.match(self.old) or not IDENT.match(self.new) or (self.owner and not IDENT.match(self.owner)):
            raise Refused(f"not identifiers: {old} {new}")
        if self.old == self.new:
            raise Refused("old and new are the same")
        self.label = f"{old} -> {new}"
        self.report = []        # (file, line, before, after)
        self.sym_changes = []   # (file, old symbol, new symbol)

    # ---- config files
    def symbols_pass(self):
        old, new, owner = self.old, self.new, self.owner
        new_owners, old_owners, changes = set(), set(), []
        for path in symbol_files():
            text = self.files.get(path)
            lines = text.split("\n")
            for i, ln in enumerate(lines):
                tok = ln.split(" ", 1)[0].rstrip("\r")
                if not tok:
                    continue
                for nm, bag in ((old, old_owners), (new, new_owners)):
                    if nm in tok:
                        try:
                            bag |= owners_of(tok, nm)
                        except BadName as e:
                            if nm == old:
                                raise Refused(f"{rel(path)}:{i + 1}: {tok} holds {old} and cannot be parsed ({e})")
                if old in tok and (tok.startswith("_ZTS") or tok.startswith("_ZTI")):
                    try:
                        if owners_of(tok, old) and (owner is None or owner in owners_of(tok, old)):
                            raise Refused(f"{rel(path)}:{i + 1}: {tok} is typeinfo: its name string is ROM bytes")
                    except BadName:
                        pass
                try:
                    nt, cnt = rename_symbol(tok, old, new, owner)
                except BadName as e:
                    raise Refused(f"{rel(path)}:{i + 1}: {tok} holds {old} and cannot be parsed ({e})")
                if cnt:
                    lines[i] = nt + ln[len(tok):]
                    changes.append((path, i + 1, tok, nt))
            if changes and any(c[0] == path for c in changes):
                self.files.set(path, "\n".join(lines))
        if owner is None and len(old_owners - {"?"}) > 1:
            raise Refused(f"{old} is a member of several classes in symbols.txt ({', '.join(sorted(str(o) for o in old_owners))}): "
                          f"give it as Class::{old}")
        if owner is None and new_owners:
            raise Refused(f"{new} exists in symbols.txt already")
        if owner is not None and owner in new_owners:
            raise Refused(f"{owner}::{new} exists in symbols.txt already")
        self.sym_changes += [(p, a, b) for p, _, a, b in changes]
        for p, ln, a, b in changes:
            self.report.append((p, ln, a, b))
        return len(changes)

    def other_config_pass(self):
        """keep.txt, lcf_symbols.txt (name tokens outside comments), workbench_names.tsv (name column); delinks.txt
        and relocs.txt are checked only (file names, addresses)."""
        old, new, owner = self.old, self.new, self.owner
        n = 0
        targets = [p for p in CFG.rglob("keep.txt")] + [p for p in CFG.rglob("lcf_symbols.txt")]
        for path in targets:
            text = self.files.get(path)
            lines = text.split("\n")
            hit = False
            for i, ln in enumerate(lines):
                code, sep, comment = ln.partition("#")
                if old not in code and new not in code:
                    continue
                if code.lstrip().startswith("replace"):
                    continue

                def sub(m):
                    tok = m.group(0)
                    if code[m.end():m.end() + 2] == ".o":  # an object file name
                        return tok
                    if owner is None and (tok == new or (tok.startswith("_Z") and new in tok and owners_of(tok, new))):
                        raise Refused(f"{rel(path)}:{i + 1}: {new} exists already")
                    try:
                        return rename_symbol(tok, old, new, owner)[0]
                    except BadName as e:
                        raise Refused(f"{rel(path)}:{i + 1}: {tok} holds {old} and cannot be parsed ({e})")
                nc = re.sub(r"[A-Za-z_@$][\w@$]*", sub, code)
                if nc != code:
                    self.report.append((path, i + 1, ln.rstrip("\r"), (nc + sep + comment).rstrip("\r")))
                    lines[i] = nc + sep + comment
                    hit = True
                    n += 1
            if hit:
                self.files.set(path, "\n".join(lines))
        for path in list(CFG.rglob("delinks.txt")):
            text = path.read_text(encoding="latin-1")
            if word_re(old).search(text):
                raise Refused(f"{rel(path)} has {old}: a unit's file name (renaming files is not done here)")
        if TSV.exists():
            text = self.files.get(TSV)
            lines = text.split("\n")
            hit = False
            for i, ln in enumerate(lines):
                cols = ln.split("\t")
                if len(cols) >= 4 and not ln.startswith("#"):
                    nm = cols[3].rstrip("\r")
                    try:
                        nn = rename_symbol(nm, old, new, owner)[0]
                    except BadName:
                        nn = nm
                    if nn != nm:
                        cols[3] = cols[3].replace(nm, nn)
                        self.report.append((TSV, i + 1, ln.rstrip("\r"), "\t".join(cols).rstrip("\r")))
                        lines[i] = "\t".join(cols)
                        hit = True
                        n += 1
            if hit:
                self.files.set(TSV, "\n".join(lines))
        return n

    # ---- source
    def source_sites(self):
        """Every place in src/ the old name should change (definite) or might (tentative, member renames only)."""
        old, owner = self.old, self.owner
        sites, wr = [], word_re(old)
        for path in src_files():
            text = self.files.get(path)
            if old not in text:
                continue
            masked, regions = lex(text)
            if owner is not None:
                own_regions = class_bodies(masked, owner) + member_def_bodies(masked, owner)
                other_bodies = [r for cls, rs in all_class_bodies(masked).items() if cls != owner for r in rs]
            for m in wr.finditer(text):
                pos = m.start()
                where = region_at(regions, pos)
                if in_include_or_was(text, pos):
                    continue
                if where == "string":
                    raise Refused(f"{rel(path)}:{line_of(text, pos)}: {old} in a string literal (ROM bytes): "
                                  f"{line_text(text, pos).strip()}")
                if owner is None:
                    sites.append(Site(path, pos, "definite", True))
                    continue
                if where == "comment":
                    # only the qualified form in comments: `Class::old`
                    if re.search(re.escape(owner) + r"(?:<[^>]*>)?::$", text[max(0, pos - 200):pos]):
                        sites.append(Site(path, pos, "definite", True))
                    continue
                q = qualifier_before(masked, pos)
                if q is not None:
                    if q == owner:
                        sites.append(Site(path, pos, "definite", True))
                    continue
                if accessor_before(masked, pos):
                    sites.append(Site(path, pos, "tentative", True))
                    continue
                if any(a <= pos < b for a, b in own_regions):
                    # inner class bodies inside the owner's region belong to them
                    inner = [r for r in other_bodies if r[0] <= pos < r[1] and any(a <= r[0] < b for a, b in own_regions)]
                    sites.append(Site(path, pos, "tentative" if inner else "definite", True))
                    continue
                if any(a <= pos < b for a, b in other_bodies):
                    sites.append(Site(path, pos, "tentative", False))  # another class's own: tried only on an error
                    continue
                sites.append(Site(path, pos, "tentative", True))
        return sites

    def new_exists_in_source(self):
        new, owner = self.new, self.owner
        wr = word_re(new)
        for path in src_files():
            text = self.files.get(path)
            if new not in text:
                continue
            masked, _ = lex(text)
            if owner is None:
                m = wr.search(masked)
                if m:
                    return f"{rel(path)}:{line_of(text, m.start())}"
                continue
            for a, b in class_bodies(masked, owner):
                m = wr.search(masked, a, b)
                if m:
                    return f"{rel(path)}:{line_of(text, m.start())}"
            m = re.search(re.escape(owner) + r"\s*(?:<[^;{}()]*>)?\s*::\s*" + re.escape(new) + r"\b", masked)
            if m:
                return f"{rel(path)}:{line_of(text, m.start())}"
        return None

    def apply_sites(self, sites):
        """The texts of the files with the sites that are on renamed (from the original text of this rename)."""
        by = {}
        for s in sites:
            by.setdefault(s.path, []).append(s)
        out = {}
        for path, ss in by.items():
            text = self.base_text[path]
            parts, at = [], 0
            for s in sorted(ss, key=lambda s: s.pos):
                if s.on:
                    parts += [text[at:s.pos], self.new]
                    at = s.pos + len(self.old)
            parts.append(text[at:])
            out[path] = "".join(parts)
        return out

    def run(self):
        """Edit self.files; returns a summary. Raises Refused."""
        where = self.new_exists_in_source()
        if where:
            raise Refused(f"{(self.owner + '::') if self.owner else ''}{self.new} exists already ({where})")
        nsym = self.symbols_pass()
        ncfg = self.other_config_pass()
        sites = self.source_sites()
        self.base_text = {s.path: self.files.get(s.path) for s in sites}
        if self.owner is not None and any(s.kind == "tentative" for s in sites):
            self.resolve(sites)
        texts = self.apply_sites(sites)
        for path, t in texts.items():
            self.files.set(path, t)
        on = [s for s in sites if s.on]
        if not nsym and not ncfg and not on:
            raise Refused(f"{self.old} not found{' in ' + self.owner if self.owner else ''}")
        shown = set()
        for s in sorted(on, key=lambda s: (str(s.path), s.pos)):
            base = self.base_text[s.path]
            ln = line_of(base, s.pos)
            if (s.path, ln) in shown:
                continue
            shown.add((s.path, ln))
            after = texts[s.path].split("\n")[ln - 1].rstrip("\r")
            self.report.append((s.path, ln, line_text(base, s.pos).strip(), after.strip()))
        self.cxxfilt_check()
        return nsym, ncfg, len(on), len({s.path for s in on})

    # ---- member uses through the compiler
    def resolve(self, sites):
        """Try the tentative sites with the compiler until every unit that can see the owner class compiles."""
        owner = self.owner
        tus = relevant_units(self.files, owner)  # {unit: the files it reads}
        seen = set().union(*tus.values()) if tus else set()
        for s in sites:
            if s.kind == "tentative" and s.path not in seen:
                s.on = False  # no unit that reads this file can see the class
        tentative = [s for s in sites if s.kind == "tentative" and s.path in seen]
        if not tentative:
            return
        if not self.quiet:
            print(f"  {self.label}: {len(tentative)} uses through ->/. or unqualified; "
                  f"compiling the {len(tus)} units that see {owner} to sort them out")
        flipped = set()
        todo = list(tus)
        for _round in range(40):
            texts = self.apply_sites(sites)
            errors = compile_units(self.files, texts, todo)
            if not errors:
                return
            touched = set()
            progress = False
            for path, line, msg, _unit in errors:
                names = re.findall(r"'([A-Za-z_]\w*)'", msg)
                cand = [s for s in sites if s.path == path and line_of(self.base_text[s.path], s.pos) == line
                        and s.kind == "tentative"]
                if self.new in names:
                    flip = [s for s in cand if s.on]
                elif self.old in names:
                    flip = [s for s in cand if not s.on]
                else:
                    flip = []
                flip = [s for s in flip if (s.path, s.pos) not in flipped]
                for s in flip:
                    s.on = not s.on
                    flipped.add((s.path, s.pos))
                    touched.add(s.path)
                    progress = True
                if not flip:
                    raise Refused(f"the compiler refuses {rel(path)}:{line} and no use there can be changed: {msg}")
            if not progress:
                break
            # again: the units that failed and those reading a file changed since
            failed = {e[3] for e in errors}
            todo = [t for t in tus if t in failed or tus[t] & touched]
        raise Refused("the uses of the member could not be sorted out with the compiler")

    def cxxfilt_check(self):
        if not CXXFILT or not self.sym_changes:
            return
        pairs = [(a, b) for _, a, b in self.sym_changes if a.startswith("_Z")]
        if not pairs:
            return
        names = [a for a, _ in pairs] + [b for _, b in pairs]
        r = subprocess.run([CXXFILT], input="\n".join(names) + "\n", capture_output=True, text=True)
        out = r.stdout.splitlines()
        if r.returncode or len(out) != len(names):
            print("  (c++filt check skipped: it did not answer one line per name)")
            return
        k = len(pairs)
        tok = re.compile(r"[A-Za-z_0-9$@]+|.")
        for (a, b), da, db in zip(pairs, out[:k], out[k:]):
            if da == a and db == b:
                continue  # a name c++filt cannot read (CodeWarrior's @unnamed@...@)
            ta, tb = tok.findall(da), tok.findall(db)
            ok = da != a and len(ta) == len(tb) and all(x == y or (x == self.old and y == self.new) for x, y in zip(ta, tb)) \
                and ta != tb
            if not ok:
                raise Refused(f"c++filt disagrees: {a} = {da}, but {b} = {db}")


# ---------------------------------------------------------------------------------------------------------------
# Compiling a copy of src/ (member renames)

_INCLUDE = re.compile(r'^\s*#\s*include\s*"([^"]+)"', re.M)


def relevant_units(files, cls):
    """{.cpp file of src/: the files it reads (itself and its local includes, followed)} for the units that mention
    cls in one of them."""
    wr = word_re(cls)
    srcs = src_files()
    text = {p: files.get(p) if p in files.text else p.read_bytes().decode("latin-1") for p in srcs}
    mentions = {p for p, t in text.items() if wr.search(t)}
    out = {}
    for p in srcs:
        if p.suffix != ".cpp":
            continue
        seen, todo = set(), [p]
        while todo:
            q = todo.pop()
            if q in seen or q not in text:
                continue
            seen.add(q)
            for inc in _INCLUDE.findall(text[q]):
                todo.append(Path(os.path.normpath(q.parent / inc)))
        if seen & mentions:
            out[p] = seen
    return out


def compile_units(files, texts, tus):
    """[(path, line, message, unit)] of the compiler's errors for the units tus, with src/ as files holds it and texts
    over it. Built in build/rename_tmp (a mirror of src/ outside src/vendor)."""
    sys.path.insert(0, str(ROOT / "windows"))
    import match
    cc, cflags, includes = match.game_flags()
    mirror = TMP / "src"
    for p in src_files():
        t = texts.get(p)
        if t is None:
            t = files.text.get(p) if p in files.text else None
        dst = mirror / p.relative_to(SRC)
        dst.parent.mkdir(parents=True, exist_ok=True)
        data = t.encode("latin-1") if t is not None else p.read_bytes()
        if not dst.exists() or dst.read_bytes() != data:
            dst.write_bytes(data)
    errors = []
    objdir = TMP / "obj"
    objdir.mkdir(parents=True, exist_ok=True)
    for p in tus:
        src = mirror / p.relative_to(SRC)
        # -gccinc finds "x.h" next to the including file (the mirror) first; src/ last, for "vendor/lua/..." includes
        r = subprocess.run([str(ROOT / cc)] + cflags + includes + ["-i", "src", "-c", str(src), "-o", str(objdir) + os.sep],
                           cwd=ROOT, capture_output=True, text=True, encoding="latin-1")
        if r.returncode == 0:
            continue
        found = len(errors)
        for ln in (r.stdout + r.stderr).splitlines():
            m = re.match(r"(.+?):(\d+): (.*)", ln.strip())
            if not m:
                continue
            f = Path(os.path.abspath(ROOT / m[1]))
            try:
                orig = SRC / f.relative_to(mirror.resolve())
            except ValueError:
                try:
                    orig = SRC / f.relative_to(mirror)
                except ValueError:
                    errors.append((f, int(m[2]), m[3], p))
                    continue
            errors.append((orig, int(m[2]), m[3], p))
        if len(errors) == found:
            errors.append((p, 0, (r.stdout + r.stderr).strip()[-300:], p))
    return sorted(set(errors), key=lambda e: (str(e[0]), e[1]))


# ---------------------------------------------------------------------------------------------------------------
# Build check and pairing check

def defined_names():
    """Every symbol name the game's objects (build/src) define."""
    from filetypes import elf
    out = set()
    for p in (ROOT / "build" / "src").rglob("*.o"):
        for o in elf.read_objects(str(p)):
            out |= {s.name for s in o.symbols if s.name and s.shndx != 0}
    return out


def run(cmd):
    print(f"  > {cmd}")
    r = subprocess.run(cmd, cwd=ROOT, shell=True, capture_output=True, text=True, encoding="latin-1")
    out = (r.stdout + r.stderr).strip().splitlines()
    for ln in out[-6:]:
        print(f"    {ln}")
    return r.returncode == 0, out


def check_build():
    ok, out = run("ninja")
    if not ok:
        return False
    ok, out = run("ninja check")
    return ok


# ---------------------------------------------------------------------------------------------------------------

def show(ren):
    print(f"{ren.label}")
    for path, ln, a, b in ren.report:
        if b is None:
            print(f"  {rel(path)}:{ln}: {a}")
        else:
            print(f"  {rel(path)}:{ln}: {a}")
            print(f"  {' ' * len(rel(path))} {' ' * len(str(ln))}-> {b}")


def other_mentions(old):
    """file:line of the old name (Class::name for a member) in README.md, docs/ and the tools, which are not renamed."""
    pat = re.compile(re.escape(old) + r"(?![A-Za-z0-9_$])" if "::" in old else word_re(old).pattern)
    paths = [ROOT / "README.md", ROOT / "manifest.toml"] + sorted((ROOT / "docs").rglob("*")) \
        + sorted((ROOT / "windows").glob("*.py")) + sorted((ROOT / "tools").rglob("*.py"))
    out = []
    for p in paths:
        if not p.is_file() or p.suffix not in (".md", ".py", ".toml", ".cpp", ".c", ".h", ".txt") or p.name == "rename.py":
            continue
        text = p.read_bytes().decode("latin-1")
        if old.split("::")[-1] not in text:
            continue
        out += [f"{rel(p)}:{line_of(text, m.start())}" for m in pat.finditer(text)]
    return out


def read_batch(path):
    out = []
    for i, ln in enumerate(Path(path).read_text(encoding="utf-8").splitlines()):
        ln = ln.split("#", 1)[0].strip()
        if not ln:
            continue
        parts = ln.split()
        if len(parts) != 2:
            sys.exit(f"{path}:{i + 1}: expected `old new`")
        out.append(tuple(parts))
    return out


def revert():
    if not BACKUP.exists():
        sys.exit(f"{rel(BACKUP)}: nothing to put back")
    data = json.loads(BACKUP.read_text(encoding="utf-8"))
    for p, t in data["files"].items():
        (ROOT / p).write_bytes(t.encode("latin-1"))
        print(f"  {p}: put back")
    BACKUP.unlink()
    print(f"{len(data['files'])} files put back ({', '.join(data['renames'])})")
    return 0


def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("old", nargs="?")
    ap.add_argument("new", nargs="?")
    ap.add_argument("--batch", help="a file of `old new` lines")
    ap.add_argument("--write", action="store_true", help="apply (dry run without it)")
    ap.add_argument("--no-check", action="store_true", help="with --write: do not run ninja / ninja check")
    ap.add_argument("--revert", action="store_true", help="put back the files of the last --write")
    a = ap.parse_args()
    if a.revert:
        return revert()
    if a.batch:
        renames = read_batch(a.batch)
    elif a.old and a.new:
        renames = [(a.old, a.new)]
    else:
        ap.print_usage()
        return 2

    files = Files()
    done = []
    before = None
    if a.write and not a.no_check:
        print("build before renaming:")
        if not check_build():
            print("the build is not OK before renaming: nothing done")
            return 1
        before = defined_names()
    for old, new in renames:
        ren = Rename(files, old, new)
        try:
            nsym, ncfg, nsrc, nfiles = ren.run()
        except Refused as e:
            print(f"{old} -> {new}: REFUSED: {e}")
            return 1
        show(ren)
        print(f"  = {nsym} symbols, {ncfg} other config lines, {nsrc} places in {nfiles} source files")
        mentions = other_mentions(old)
        if mentions:
            print(f"  not changed (README, docs, tools; edit by hand if they should follow): {', '.join(mentions)}")
        done.append(ren)

    changed = files.changed()
    if not a.write:
        print(f"dry run: {len(changed)} files would change (--write to apply)")
        return 0

    BACKUP.parent.mkdir(exist_ok=True)
    BACKUP.write_text(json.dumps({"renames": [f"{o} {n}" for o, n in renames],
                                  "files": {rel(p): files.orig[p] for p in changed}}), encoding="utf-8")
    files.write()
    print(f"{len(changed)} files written (python windows/rename.py --revert puts them back)")
    if a.no_check:
        print("not checked (--no-check): run ninja and ninja check")
        return 0
    ok = check_build()
    if ok:
        after = defined_names()
        lost = [(o, n) for ren in done for _, o, n in ren.sym_changes if o in before and n not in after]
        if lost:
            ok = False
            print("renamed in symbols.txt but not defined under the new name by any object of build/src "
                  "(objdiff would not pair them):")
            for o, n in lost[:20]:
                print(f"    {o} -> {n}")
    if not ok:
        files.restore()
        BACKUP.unlink()
        print("FAILED: every file put back; building them again:")
        check_build()
        return 1
    print("OK: ninja check passed and every renamed symbol is defined under its new name")
    return 0


if __name__ == "__main__":
    sys.exit(main())
