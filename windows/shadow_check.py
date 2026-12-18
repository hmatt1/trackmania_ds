"""python windows/shadow_check.py [--missing | --superfluous] [--quiet] [files...]: the trailing `_` of parameter and
local names in src/ (not src/vendor; or the files given).

The sources' convention: a parameter or local whose name would hide another name keeps that name with a trailing
`_` (`RaceState(u32 index_)` for the member `index`, `RaceTrack* raceTrack_ = raceTrack;` for the global); a name
that hides nothing has no `_`. For every function DEFINITION in the files (out of line `Class::f(...) {...}`, free
functions, methods defined in a class body) this reads the parameters and the locals its body declares and reports:

  missing      a parameter or local named N where N is also
                 member     a field, method or enumerator of the enclosing class or one of its bases (the class
                            bodies of src/: those this file sees through its `#include "..."`s, else every body
                            of that class name in src/ and src/vendor; the fields of a `#define X_FIELDS \\` macro
                            whose name the class body gives count as the class's, as for MenuScreen's full layout);
                 global     a variable declared at file scope in this file or a src/ header it includes;
                 function   a function declared at file scope there (`static inline const char* text(...)`);
                 enumerator an enumerator of a file-scope enum there;
               so the parameter or local hides it: name it `N_`.
  superfluous  a parameter or local named `N_` where N is none of the above, nor another parameter or local of the
               same function, a macro, a type, a keyword, or a name declared at file scope in a src/vendor header:
               nothing is hidden, so it can be `N`. `superfluous-self` marks the case where N is a member of the
               class of the function's `self` parameter (free helpers that act on a class: nothing is hidden, but
               the name may have been kept like the methods' for the reader).

Each finding: `file:line: <name> (param|local) in <function>: missing (member of Class | global | function |
enumerator)` or `superfluous[-self]`. Counts at the end. --missing / --superfluous print one sort only; --quiet
prints the counts only.

Limits (it reads the text, it does not compile it): locals are found as `<type> [*&const]* name` followed by
`=`, `;`, `,`, `[` or `(`, where <type> is a builtin, a typedef or a struct/class/union/enum name of src/ (vendor
headers included), a `Foo::Bar` or a template's `>`; the second declarator of `T a, b;` is not read. Declarations
are not checked (a renamed definition parameter must still be renamed in its declarations). Names declared in a
nested scope are treated as the function's own. Operators' bodies are not read.

For scripts: `analyse(files)` returns the findings (with each one's text position and function) and the parsed
units.
"""
import collections
import glob
import os
import re
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SRC = os.path.join(ROOT, "src")

BUILTIN = {"int", "long", "char", "short", "unsigned", "signed", "float", "double", "bool", "void", "wchar_t"}
QUALS = {"const", "volatile", "struct", "class", "enum", "union", "typename", "static", "register", "mutable"}
KEYW = {"if", "while", "for", "switch", "return", "sizeof", "else", "do", "case", "new", "delete", "operator",
        "defined", "catch", "throw", "asm", "__asm", "static_cast", "reinterpret_cast", "const_cast", "typedef",
        "goto", "break", "continue", "default", "this", "true", "false", "public", "private", "protected",
        "friend", "virtual", "inline", "explicit", "template", "namespace", "using", "extern", "try",
        "dynamic_cast", "and", "or", "not"} | BUILTIN | QUALS
SIG = re.compile(r"(?<![\w.>])((?:\w+\s*(?:<[^<>(){};]*>)?\s*::\s*)*)(~?\w+)\s*\(")
HEAD = re.compile(r"\b(struct|class|union)\s+(?:ATTRIBUTE_\w+\s*(?:\([^)]*\))?\s*)?(\w+)?\s*(?:<[^{};()]*>\s*)?"
                  r"(?:final\s*)?(:[^{;()]*)?\{")
ENUM = re.compile(r"\benum\s+(\w+)?\s*(?::\s*\w+\s*)?\{([^}]*)\}")
INCLUDE = re.compile(r'^\s*#\s*include\s+"([^"]+)"', re.M)


def blank(s):
    """s with comments, string/char contents and preprocessor lines turned into spaces (newlines kept)."""
    out = list(s)
    i, n = 0, len(s)

    def wipe(a, b):
        for k in range(a, b):
            if out[k] not in "\r\n":
                out[k] = " "
    while i < n:
        c = s[i]
        if s.startswith("//", i):
            j = s.find("\n", i)
            j = n if j < 0 else j
            wipe(i, j)
            i = j
        elif s.startswith("/*", i):
            j = s.find("*/", i + 2)
            j = n if j < 0 else j + 2
            wipe(i, j)
            i = j
        elif c in "\"'":
            j = i + 1
            while j < n and s[j] != c:
                j += 2 if s[j] == "\\" else 1
            wipe(i + 1, min(j, n))
            i = j + 1
        elif c == "#" and s[s.rfind("\n", 0, i) + 1:i].strip() == "":
            j = i
            while True:
                e = s.find("\n", j)
                if e < 0:
                    e = n
                    break
                if s[e - 1] == "\\" or (s[e - 1] == "\r" and s[e - 2] == "\\"):
                    j = e + 1
                    continue
                break
            wipe(i, e)
            i = e
        else:
            i += 1
    return "".join(out)


def find_match(b, i, o="(", c=")"):
    d = 0
    for j in range(i, len(b)):
        if b[j] == o:
            d += 1
        elif b[j] == c:
            d -= 1
            if d == 0:
                return j
    return -1


def split_top(s):
    parts, depth, start = [], 0, 0
    for i, c in enumerate(s):
        if c in "([<":
            depth += 1
        elif c in ")]>" and depth > 0 and not (c == ">" and s[i - 1:i] == "-"):
            depth -= 1
        elif c == "," and depth == 0:
            parts.append((start, s[start:i]))
            start = i + 1
    parts.append((start, s[start:]))
    return parts


def param_names(b, lp):
    """[(name, pos)] of the parameter list opening at b[lp] ('('), None if it is not one (a function pointer)."""
    rp = find_match(b, lp)
    if rp < 0:
        return None, rp
    out = []
    for off, txt in split_top(b[lp + 1:rp]):
        t = txt.split("=")[0]
        if "(" in t:
            return None, rp
        t = re.sub(r"(\[[^\]]*\]\s*)+$", "", t.rstrip())
        m = re.search(r"(\w+)\s*$", t)
        if not m or t.strip() in ("", "void", "..."):
            continue
        before = t[:m.start()]
        toks = re.findall(r"\w+|[*&>]", before)
        if not toks or m.group(1) in BUILTIN or all(x in QUALS for x in toks) or before.rstrip().endswith("::"):
            continue
        out.append((m.group(1), lp + 1 + off + m.start(1)))
    return out, rp


class Fn:
    def __init__(self, f, cls, name, params, body):
        self.f, self.cls, self.name, self.params, self.body = f, cls, name, params, body


class Unit:
    """One file: its text, blanked text, function definitions, class bodies' members, file-scope names."""

    def __init__(self, path, vendor=False):
        self.path = path
        self.text = open(path, "rb").read().decode("utf-8", "surrogateescape")
        self.b = blank(self.text)
        self.vendor = vendor
        self.includes = INCLUDE.findall(self.text)
        self.macros = set(re.findall(r"^\s*#\s*define\s+(\w+)", self.text, re.M))
        self.types = set()
        self.fns = []
        self.members = collections.defaultdict(set)   # class -> names declared in its body (here)
        self.bases = collections.defaultdict(set)
        self.globals = {}                              # name -> 'global' | 'function' | 'enumerator'
        self.macro_fields = {}    # `#define X_FIELDS \\ ...` -> the names its declarations declare
        for m in re.finditer(r"^[ \t]*#[ \t]*define[ \t]+(\w+)[ \t]*\\\r?\n((?:.*\\\r?\n)*.*)", self.text, re.M):
            body = blank(re.sub(r"\\\r?\n", "\n", m.group(2)))
            names = set()
            for st in body.split(";")[:-1]:
                st = st.strip()
                if st and not re.search(r"\(", st):
                    mm = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", st)
                    if mm and len(re.findall(r"\w+", st)) > 1:
                        names.add(mm.group(1))
            if names:
                self.macro_fields[m.group(1)] = names
        self.scan()

    def lineno(self, pos):
        return self.text.count("\n", 0, pos) + 1

    def scan(self):
        b = self.b
        heads = {}
        for m in HEAD.finditer(b):
            heads[m.end() - 1] = m.group(2) or ""
            if not m.group(2):
                continue
            self.types.add(m.group(2))
            if m.group(3):
                for bn in re.findall(r"(\w+)\s*(?:<[^{]*?>)?\s*(?:,|$)", m.group(3)):
                    if bn not in ("public", "private", "protected", "virtual"):
                        self.bases[m.group(2)].add(bn)
        enum_at = {}
        for m in ENUM.finditer(b):
            if m.group(1):
                self.types.add(m.group(1))
            enum_at[b.find("{", m.start())] = re.findall(r"(?:^|,)\s*(\w+)", m.group(2))
        for m in re.finditer(r"\btypedef\b", b):
            semi = b.find(";", m.end())
            brace = b.find("{", m.end())
            if semi < 0:
                continue
            if 0 <= brace < semi:
                close = find_match(b, brace, "{", "}")
                semi = b.find(";", close)
                if close < 0 or semi < 0:
                    continue
                self.types.update(re.findall(r"(\w+)\s*(?:\[[^\]]*\]\s*)?(?:,|$)", b[close + 1:semi].strip()))
                continue
            seg = b[m.end():semi]
            fp = re.search(r"\(\s*\*\s*(\w+)\s*\)", seg)
            if fp:
                self.types.add(fp.group(1))
                continue
            mm = re.search(r"(\w+)\s*(?:\[[^\]]*\]\s*)*$", seg)
            if mm:
                self.types.add(mm.group(1))
        for m in re.finditer(r"\btemplate\s*<([^>]*)>", b):
            self.types.update(re.findall(r"\b(?:class|typename)\s+(\w+)", m.group(1)))
        scope = []   # ('class', name, typedef?) | ('ns', None, False) | ('block', None, False)
        stmt = 0
        i, n = 0, len(b)
        skip_decl = [False]   # the `} Name;` after `typedef struct {...}` names a type

        def in_class():
            """the class whose member a declaration here is (anonymous structs/unions give theirs to the
            enclosing class); '<anon>' for an anonymous one at file scope; None outside classes."""
            for k, nm, _ in reversed(scope):
                if k != "class":
                    return None
                if nm:
                    return nm
            return None

        def at_file():
            return all(k == "ns" for k, _, _ in scope)

        def sig_in(seg, base, end_ok):
            for mm in SIG.finditer(seg):
                if mm.group(2) in KEYW:
                    continue
                lp = base + mm.end() - 1
                ps, rp = param_names(b, lp)
                if ps is None or rp < 0 or rp >= base + len(seg):
                    continue
                if end_ok(b[rp + 1:base + len(seg)]):
                    return mm, ps
            return None
        while i < n:
            c = b[i]
            if c == "{":
                seg = b[stmt:i]
                if i in enum_at:
                    names = enum_at[i]
                    cl = in_class()
                    for e in names:
                        if cl:
                            self.members[cl].add(e)
                        elif at_file():
                            self.globals.setdefault(e, "enumerator")
                    i = find_match(b, i, "{", "}") + 1
                    stmt = i
                    continue
                if i in heads:
                    td = bool(re.search(r"\btypedef\b", seg))
                    nm = heads[i] or (f"<anon@{i}>" if td or not in_class() else "")
                    scope.append(("class", nm, td))
                    stmt = i + 1
                    i += 1
                    continue
                if re.search(r"\b(namespace)\b[^;]*$", seg) or re.search(r"\bextern\s*\"\s*\"\s*$", seg):
                    scope.append(("ns", None, False))
                    stmt = i + 1
                    i += 1
                    continue
                if re.search(r"=\s*$", seg):   # an initializer: skip it
                    i = find_match(b, i, "{", "}") + 1
                    continue
                r = None if re.search(r"\boperator\b", seg) else sig_in(
                    seg, stmt, lambda t: re.match(r"\s*(const\s*)?(:[^{;]*)?$", t, re.S))
                bc = find_match(b, i, "{", "}")
                if r and bc > 0:
                    mm, ps = r
                    qual = None
                    if mm.group(1):
                        qual = re.sub(r"<[^<>]*>|\s", "", mm.group(1)).rstrip(":").split("::")[-1]
                    cl = qual or in_class()
                    if not self.vendor:
                        self.fns.append(Fn(self.path, cl, mm.group(2), ps, (i, bc)))
                        self.fns[-1].lp = stmt + mm.end() - 1
                    if in_class() and not mm.group(1):
                        self.members[in_class()].add(mm.group(2))
                    elif at_file() and not mm.group(1):
                        self.globals.setdefault(mm.group(2), "function")
                    i = bc + 1
                    stmt = i
                    continue
                if bc > 0 and re.search(r"\)\s*(const\s*)?(:[^{;]*)?$", seg, re.S):
                    i = bc + 1    # an operator's (or an unread signature's) body: not checked
                    stmt = i
                    continue
                scope.append(("block", None, False))   # a block of unknown sort (a macro's): its names unread
                stmt = i + 1
            elif c == "}":
                if scope:
                    k, nm, td = scope.pop()
                    skip_decl[0] = nm if k == "class" and td else False
                stmt = i + 1
            elif c == ";":
                seg = b[stmt:i]
                cl = in_class()
                if cl:    # a macro that adds fields (`X_FIELDS`) is named in the body: keep it as a member
                    self.members[cl].update(re.findall(r"\b[A-Z][A-Z0-9]*_[A-Z0-9_]+\b", seg))
                if skip_decl[0]:
                    for t in re.findall(r"(\w+)\s*(?:\[[^\]]*\]\s*)?(?:,|$)", seg.strip()):
                        self.types.add(t)
                        self.members[t] |= self.members.get(skip_decl[0], set())
                        if skip_decl[0] in self.bases:
                            self.bases[t] |= self.bases[skip_decl[0]]
                    skip_decl[0] = False
                elif cl or at_file():
                    self.declare(seg, stmt, cl, sig_in)
                stmt = i + 1
            elif c == ":" and b[i + 1:i + 2] != ":" and b[i - 1:i] != ":":
                if re.search(r"\b(public|private|protected)\s*$", b[stmt:i]):
                    stmt = i + 1
            i += 1

    def declare(self, seg, base, cl, sig_in):
        if not seg.strip() or re.search(r"\b(using|friend|template)\b", seg):
            return
        if re.search(r"\btypedef\b", seg):
            return
        r = None if re.search(r"\boperator\b", seg) else sig_in(
            seg, base, lambda t: re.match(r"\s*(const\s*)?(=\s*0\s*)?(ATTRIBUTE_\w+\s*(\([^)]*\))?\s*)?$", t))
        if r:
            mm, _ = r
            if mm.group(1):
                return
            if cl:
                self.members[cl].add(mm.group(2))
            else:
                self.globals.setdefault(mm.group(2), "function")
            return
        body = seg
        while True:
            t = re.sub(r"<[^<>]*>", "", body)    # drop template arguments
            if t == body:
                break
            body = t
        body = re.sub(r"=[^,]*", "", body)    # drop initializers
        if "(" in body:    # a declaration not read as one (a function pointer parameter, ...): no names
            return
        for mm in re.finditer(r"(\w+)\s*(?:\[[^\]]*\]\s*)*(?::\s*\d+\s*)?(?:ATTRIBUTE_\w+\s*)?(?:,|$)", body.strip()):
            nm = mm.group(1)
            if nm in KEYW or nm.isdigit():
                continue
            if cl:
                self.members[cl].add(nm)
            else:
                self.globals.setdefault(nm, "global")


def resolve_include(unit_path, inc):
    for d in (os.path.dirname(unit_path), SRC):
        p = os.path.normpath(os.path.join(d, inc))
        if os.path.isfile(p):
            return p
    for p in sorted(glob.glob(os.path.join(SRC, "**", inc), recursive=True)):
        if os.path.isfile(p) and "vendor" not in os.path.relpath(p, SRC).replace("\\", "/").split("/"):
            return os.path.normpath(p)
    return None


def analyse(files=()):
    """(findings, ctx): findings are (path, line, name, param|local, function, sort, what, pos, Fn); ctx a dict of
    the units and the helpers (for scripts that apply the fixes)."""
    allsrc = sorted(f for f in glob.glob(os.path.join(SRC, "**", "*"), recursive=True)
                    if os.path.isfile(f) and re.search(r"\.(c|cpp|h|hpp|inc)$", f)
                    and "vendor" not in os.path.relpath(f, SRC).replace("\\", "/").split("/"))
    vendor_h = [f for f in glob.glob(os.path.join(SRC, "vendor", "**", "*.h"), recursive=True)]
    units = {os.path.normpath(f): Unit(f) for f in allsrc}
    vendor_names, types, macros = set(), set(BUILTIN), set()
    vendor_units = []
    for f in vendor_h:
        try:
            u = Unit(f, vendor=True)
        except RecursionError:
            continue
        vendor_units.append(u)
        vendor_names |= set(u.globals)
        types |= u.types
        macros |= u.macros
    for u in units.values():
        types |= u.types
        macros |= u.macros
    types |= {"s8", "u8", "s16", "u16", "s32", "u32", "s64", "u64", "fx16", "fx32", "fx64", "fx64c", "BOOL",
              "size_t", "vu32", "vu16", "vu8", "f32"}
    all_members = collections.defaultdict(set)
    all_bases = collections.defaultdict(set)
    macro_fields = {}
    for u in list(units.values()) + vendor_units:
        macro_fields.update(u.macro_fields)
    for u in vendor_units:
        for c, ms in u.members.items():
            all_members[c] |= ms
        for c, bs in u.bases.items():
            all_bases[c] |= bs
    for u in units.values():
        for c, ms in u.members.items():
            all_members[c] |= ms
        for c, bs in u.bases.items():
            all_bases[c] |= bs

    closure_cache = {}

    def closure(path):
        if path in closure_cache:
            return closure_cache[path]
        seen, todo = [], [path]
        while todo:
            p = todo.pop()
            if p in seen or p not in units:
                continue
            seen.append(p)
            for inc in units[p].includes:
                q = resolve_include(p, inc)
                if q:
                    todo.append(os.path.normpath(q))
        closure_cache[path] = seen
        return seen

    def tu_view(path):
        mem = collections.defaultdict(set)
        bases = collections.defaultdict(set)
        glob_ = {}
        for p in closure(path):
            u = units[p]
            for c, ms in u.members.items():
                mem[c] |= ms
            for c, bs in u.bases.items():
                bases[c] |= bs
            for k, v in u.globals.items():
                glob_.setdefault(k, v)
        return mem, bases, glob_

    def class_members(cls, mem, bases):
        """[(name, owner)] of cls and its ancestors; this TU's bodies first, else all of src/."""
        out = {}
        seen, todo = set(), [cls]
        while todo:
            c = todo.pop()
            if c in seen:
                continue
            seen.add(c)
            ms = mem.get(c) or all_members.get(c, set())
            for m in ms:
                out.setdefault(m, c)
                for fm in macro_fields.get(m, ()):    # the fields of a `X_FIELDS` macro the body names
                    out.setdefault(fm, c)
            for m in all_members.get(c, ()):
                for fm in macro_fields.get(m, ()):
                    out.setdefault(fm, c)
            todo.extend(bases.get(c) or all_bases.get(c, set()))
        return out

    def is_type_tok(b, j):
        """does the declaration's type end at b[:j] (after skipping * & const)?"""
        k = j
        while True:
            while k > 0 and b[k - 1] in " \t\r\n":
                k -= 1
            if k > 0 and b[k - 1] in "*&":
                k -= 1
                continue
            m = re.search(r"(\w+)$", b[max(0, k - 64):k])
            if m and m.group(1) in ("const", "volatile"):
                k -= len(m.group(1))
                continue
            break
        if k > 0 and b[k - 1] == ">":
            o = k - 1
            depth = 0
            while o > 0:
                if b[o] == ">":
                    depth += 1
                elif b[o] == "<":
                    depth -= 1
                    if depth == 0:
                        break
                elif b[o] in ";{}":
                    return False
                o -= 1
            m = re.search(r"(\w+)\s*$", b[max(0, o - 64):o])
            return bool(m and (m.group(1) in types or m.group(1)[0].isupper() or m.group(1) == "vector"))
        m = re.search(r"((?:\w+\s*::\s*)*)(\w+)$", b[max(0, k - 128):k])
        if not m:
            return False
        t = m.group(2)
        if t in KEYW - BUILTIN - {"struct", "class", "union", "enum"}:
            return False
        if t in types or t in BUILTIN:
            return True
        return bool(m.group(1))   # Foo::Bar

    def locals_of(u, fn):
        b = u.b
        lo, hi = fn.body
        out = []
        for m in re.finditer(r"(?<![\w.])(?<!->)(?<!::)\b([a-z_]\w*)\b", b[lo:hi]):
            nm = m.group(1)
            if nm in KEYW or nm in types:
                continue
            pos = lo + m.start(1)
            after = b[pos + len(nm):pos + len(nm) + 2].lstrip()[:1]
            if after not in ("=", ";", ",", "[", "("):
                continue
            if after == "=" and b[pos + len(nm):].lstrip().startswith("=="):
                continue
            if pos > 0 and not b[pos - 1] in " \t\r\n*&":
                continue
            if not is_type_tok(b, pos):
                continue
            out.append((nm, pos))
        return out

    targets = [os.path.normpath(os.path.abspath(f)) for f in files] if files else list(units)
    findings = []
    for path in targets:
        u = units.get(path)
        if u is None:
            print("not a src/ file:", path, file=sys.stderr)
            continue
        if not u.fns:
            continue
        mem, bases, glob_ = tu_view(path)
        for fn in u.fns:
            cm = class_members(fn.cls, mem, bases) if fn.cls else {}
            loc = locals_of(u, fn)
            names = [(n, p, "param") for n, p in fn.params] + [(n, p, "local") for n, p in loc]
            own = {n for n, _, _ in names}
            selfcls = None
            for n, p in fn.params:
                if n == "self":
                    m = re.search(r"(\w+)\s*\*\s*$", u.b[max(0, p - 80):p])
                    selfcls = m.group(1) if m else None
            sm = class_members(selfcls, mem, bases) if selfcls else {}
            seen = set()
            where = f"{fn.cls + '::' if fn.cls else ''}{fn.name}"
            for n, p, kind in names:
                if (n, kind) in seen:
                    continue
                seen.add((n, kind))
                if n in cm:
                    findings.append((path, u.lineno(p), n, kind, where, "missing", f"member of {cm[n]}", p, fn))
                elif n in glob_ and n != fn.name:
                    findings.append((path, u.lineno(p), n, kind, where, "missing", glob_[n], p, fn))
                elif n.endswith("_") and not n.endswith("__") and len(n) > 1:
                    base = n[:-1]
                    if (base in cm or base in glob_ or base in own or base in macros or base in types
                            or base in KEYW or base in vendor_names or base == fn.name):
                        continue
                    tag = "superfluous-self" if base in sm else "superfluous"
                    findings.append((path, u.lineno(p), n, kind, where, tag, "", p, fn))
    ctx = dict(units=units, tu_view=tu_view, class_members=class_members, locals_of=locals_of, types=types,
               macros=macros, vendor_names=vendor_names)
    return findings, ctx


def main(argv):
    only = None
    if "--missing" in argv:
        only = "missing"
    if "--superfluous" in argv:
        only = "superfluous"
    quiet = "--quiet" in argv
    files = [a for a in argv if not a.startswith("--")]
    findings, _ = analyse(files)
    cnt = collections.Counter()
    for f in findings:
        sort = f[5]
        cnt[sort if sort != "missing" else "missing " + f[6].split()[0]] += 1
        if quiet or (only and not sort.startswith(only)):
            continue
        rel = os.path.relpath(f[0], ROOT).replace("\\", "/")
        extra = f" ({f[6]})" if f[6] else ""
        print(f"{rel}:{f[1]}: {f[2]} ({f[3]}) in {f[4]}: {f[5]}{extra}")
    tot = sum(cnt.values())
    print(f"{tot} findings" + (": " if cnt else "") + ", ".join(f"{k} {v}" for k, v in sorted(cnt.items())))


if __name__ == "__main__":
    sys.setrecursionlimit(10000)
    main(sys.argv[1:])
