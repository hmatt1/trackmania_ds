"""python windows/names_index.py [--check]: docs/names_index.md, the old placeholder names -> the current ones.

Every rename in src/ left its old name in a comment (`// EVIDENCE: ... Was unk_10C.`, `Was func_02042568, then
saveRead.`, `Were Unk_020ffd2c_Block, Unk_020ffd2c_Track.`, `reset/load/save were vf2/vf3/vf4`); docs/*_notes.md
still use those old names. This reads only src/ (not src/vendor), so the index is the same for the same sources:

  - comments: a trailing comment (`u32 x;  // ... Was unk_0C.`, also `/* ... */` in macro bodies) and its `//   `
    continuation lines belong to that line; a comment block (`// X...` + `//   ...` lines) belongs to the next line
    of code (other comments, blank lines, include guards, `#include`, `extern "C" {` skipped). A file's header
    comment above its include guard belongs to the first type of the file the comments name.
  - that code line says what is defined: a type (struct/class/union/enum/typedef/using), a function or method
    (`Class::f(` out of line), a field or global (each declarator of `T a, b[3] = ...;`), an enumerator, a macro.
    Braces are followed (outside #define bodies), so members are qualified by their enclosing class(es); the
    fields of a `#define X_FIELDS \\ ...` body by the class whose body says `X_FIELDS`.
  - old names: `Was A.` (one), `Was A, B.` / `Was A / B.` (merged, all -> the one), `Was A, then B.` (a chain,
    both -> the current name), `Were A, B, C.` paired in order with the names before the comment's first `:`, the
    declarators on the line, or the next definitions of the same sort (types/functions in the order the comment
    names them, else as defined, checked against `func_X (Hint)` hints; up to the next comment with a `Was`);
    `Were vf8, vf9` on a class: `name (8)` / `name 8` in the comment, else the class's virtuals in order;
    `Were A (X), B (Y)`; `vf2..vf6`, `func_0211bd38, bd30` (short addresses); and in the same comment `p/q were
    X/Y`, `p was X` (p a name of this file's code), `p was X, q Y` and `X, now p`, X a placeholder. An old name
    of the wrong sort for the definition (func_ on a type, data_ on a function, Unk_<addr> on a variable) moves
    to the next definitions, else is reported. A comment over several definitions yields to a definition's own.
  - an old name holding an address (`func_02042568`, `Unk_020a58ac_Vec`, `data_ov002_0212...`) is global; any other
    (`unk_10C`, `vf3`, `b0`, `init`) is a member and is keyed by its class's OLD name (the first name the class's
    own comment gives): `Unk_020a58ac::unk_10C -> CarPhysics::collisionPushX`.

Output: docs/names_index.md (header, counts, the table sorted by old name, ambiguities, comments not placed).
--check: print the counts only, write nothing.
"""
import collections
import os
import re
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parent.parent
SRC = ROOT / "src"
OUT = ROOT / "docs" / "names_index.md"

IDENT = r"[A-Za-z_]\w*"
ADDR = re.compile(r"[0-9a-fA-F]{8}")
PLACEHOLDER = re.compile(r"^(?:func_|data_|bss_|Unk_|unk_|vf\d+$|getUnk|setUnk|b\d+$)")
KEYWORDS = set("""alignas alignof asm auto bool break case catch char class const constexpr const_cast continue decltype
default delete do double dynamic_cast else enum explicit export extern false float for friend goto if inline int long
mutable namespace new noexcept nullptr operator private protected public register reinterpret_cast return short signed
sizeof static static_assert static_cast struct switch template this throw true try typedef typeid typename union
unsigned using virtual void volatile wchar_t while override final __attribute__ asm __asm""".split())
ENGLISH = set("""it its this that the a an which what one each there here who they he she when then now also and or
not but so if as is was were it's""".split())


# ---------------------------------------------------------------- lexing

def split_lines(text):
    """Per line: the code (comments and string contents removed) and its comments [(text, kind)].
    kind: 'line' (//), 'block' (/* */). A comment's text is what follows // or sits between /* */."""
    lines = text.split("\n")
    code_out, com_out = [], []
    in_block = False
    block_buf = None
    for line in lines:
        code = []
        coms = []
        i, n = 0, len(line)
        while i < n:
            if in_block:
                j = line.find("*/", i)
                if j < 0:
                    block_buf.append(line[i:])
                    i = n
                else:
                    block_buf.append(line[i:j])
                    coms.append((" ".join(block_buf), "block"))
                    in_block = False
                    i = j + 2
                continue
            c = line[i]
            if line.startswith("//", i):
                coms.append((line[i + 2:], "line"))
                break
            if line.startswith("/*", i):
                in_block = True
                block_buf = []
                i += 2
                continue
            if c == '"' or c == "'":
                q = c
                code.append(q)
                i += 1
                while i < n and line[i] != q:
                    i += 2 if line[i] == "\\" else 1
                code.append(q)
                i += 1
                continue
            code.append(c)
            i += 1
        code_out.append("".join(code).rstrip())
        com_out.append(coms)
    return lines, code_out, com_out


# ---------------------------------------------------------------- scopes

class Scope:
    __slots__ = ("kind", "name", "start", "end")

    def __init__(self, kind, name, start):
        self.kind, self.name, self.start, self.end = kind, name, start, None


def scope_header(h):
    """What a `{` opens, from the code since the last ; { }."""
    h = re.sub(r"\s+", " ", h).strip()
    h = re.sub(r"^(?:public|private|protected) ?:", "", h).strip()
    if not h:
        return ("block", None)
    if re.match(r"^namespace\b", h):
        m = re.match(r"^namespace (" + IDENT + ")", h)
        return ("namespace", m.group(1) if m else None)
    if re.match(r'^extern "', h):
        return ("extern", None)
    h2 = re.sub(r"^template ?<.*?> ?(?=(?:struct|class|union)\b)", "", h)
    m = re.match(r"^(?:typedef )?(struct|class|union)(?: __attribute__\(\(.*?\)\))? (" + IDENT + r")(?:<[^{]*>)?(?: final)? ?(?::[^(]*)?$", h2)
    if m:
        return ("class", m.group(2))
    if re.match(r"^(?:typedef )?(struct|class|union) ?$", h2):
        return ("class", None)  # anonymous
    m = re.match(r"^(?:typedef )?enum(?: class)?(?: (" + IDENT + r"))?(?: ?: ?[\w ]+)?$", h2)
    if m:
        return ("enum", m.group(1))
    if "=" in h and "(" not in h.split("=", 1)[0][-3:]:
        if not re.search(r"\boperator\s*=", h):
            return ("init", None)
    if "(" in h:
        return ("function", h)
    return ("block", None)


def scan_scopes(code):
    """stack_at[i]: the scopes open at the start of line i. Lines of #define bodies are skipped."""
    stack = []
    stack_at = []
    scopes = []
    header = []
    in_define = False
    for i, line in enumerate(code):
        stack_at.append(list(stack))
        s = line.strip()
        if in_define or s.startswith("#"):
            in_define = s.endswith("\\")
            header = []
            continue
        if re.fullmatch(r"[A-Z][A-Z0-9_]+\(.*\)", s):  # a macro use without `;` (UNK_..._TABLE(...))
            header = []
            continue
        for c in line:
            if c == "{":
                kind, name = scope_header("".join(header))
                sc = Scope(kind, name, i)
                scopes.append(sc)
                stack.append(sc)
                header = []
            elif c == "}":
                if stack:
                    stack.pop().end = i
                header = []
            elif c == ";":
                header = []
            else:
                header.append(c)
        header.append(" ")
    return stack_at, scopes


def class_path(stack):
    names = [sc.name for sc in stack if sc.kind == "class" and sc.name]
    return "::".join(names)


def in_function(stack):
    return any(sc.kind == "function" for sc in stack)


def in_enum(stack):
    return bool(stack) and stack[-1].kind == "enum"


# ---------------------------------------------------------------- declarations

def top_split(s, sep):
    out, depth, cur = [], 0, []
    for c in s:
        if c in "(<[{":
            depth += 1
        elif c in ")>]}":
            depth -= 1
        if c == sep and depth == 0:
            out.append("".join(cur))
            cur = []
        else:
            cur.append(c)
    out.append("".join(cur))
    return out


def parse_decl(text, stack):
    """[(name, kind)] the code `text` (one statement's start) defines."""
    t = re.sub(r"\s+", " ", text).strip().rstrip("\\").strip()
    t = re.sub(r"^(?:public|private|protected) ?: ?", "", t)
    t = re.sub(r"__attribute__ ?\(\(.*?\)\)\)?", "", t)
    # attribute macros after a declarator (`T x[128] ATTRIBUTE_ALIGN(32);`): not a function named by the macro
    t = re.sub(r"(?<=[\w\]]) (?:ATTRIBUTE_\w+|[A-Z][A-Z0-9]*_(?:ALIGN|ATTR|SECTION)\w*) ?\([^()]*\)(?= ?[;=,{])", "", t)
    t = re.sub(r"\[[^\[\]]*\]", "[]", t)  # array sizes (may hold parentheses)
    if not t:
        return []
    m = re.match(r"^# ?define (" + IDENT + ")", t)
    if m:
        return [(m.group(1), "macro")]
    if t.startswith("#"):
        return []
    m = re.match(r"^[A-Z][A-Z0-9_]+ ?\( ?([A-Z]\w*) ?[,)]", t)
    if m:  # a macro that defines a type named by its first argument (UNK_0204C114_TABLE(SpriteCharTable, ...))
        return [(m.group(1), "type")]
    t = re.sub(r"^template ?<[^;{]*?> ?(?=\w)", "", t)
    if in_enum(stack):
        return [(n, "enumerator") for n in re.findall(r"(?:^|,) ?(" + IDENT + r") ?(?==|,|$)", t)]
    m = re.match(r"^(?:typedef )?(?:struct|class|union|enum(?: class)?)(?: __attribute__\(\(.*?\)\))? (" + IDENT + r")\b(?!\s*[*&])(?! " + IDENT + r" ?[;=\[,(])", t)
    if m:
        return [(m.group(1), "type")]
    m = re.match(r"^using (" + IDENT + r") ?=", t)
    if m:
        return [(m.group(1), "type")]
    if t.startswith("typedef "):
        m = re.search(r"\( ?(?:" + IDENT + r" ?:: ?)*\* ?(" + IDENT + r") ?\)", t)
        if m:
            return [(m.group(1), "type")]
        body = t.split(";")[0]
        names = re.findall(r"(" + IDENT + r") ?(?:\[[^\]]*\] ?)*$", body.split("{")[-1].split("}")[-1])
        return [(names[0], "type")] if names else []
    t = re.sub(r"^(?:static|extern|inline|virtual|explicit|const|volatile|constexpr|friend|mutable|register|"
               r"extern \"C\"|__declspec\(\w+\)) ", "", t)
    t = re.sub(r"^(?:static|extern|inline|virtual|explicit|const|volatile|constexpr) ", "", t)
    # function pointer variable / field
    m = re.match(r"^[^=(]*\( ?\*+ ?(?:const )?(" + IDENT + r") ?(?:\[[^\]]*\])* ?\) ?\(", t)
    if m:
        return [(m.group(1), "var")]
    stmt = re.split(r"[;{]", t)[0]
    head = stmt.split("=")[0] if not re.search(r"\boperator\b", stmt) else stmt
    if "(" in head:
        before = head[:head.index("(")].rstrip()
        m = re.search(r"((?:" + IDENT + r"(?:<[^()]*?>)? ?:: ?)*~?(?:operator ?\S+|" + IDENT + r"))$", before)
        if m:
            name = re.sub(r"\s+", "", m.group(1))
            name = re.sub(r"<[^:]*?>(?=::)", "", name)
            last = name.split("::")[-1]
            if last in KEYWORDS or last in ("if", "while", "for", "switch", "return", "sizeof"):
                return []
            # `T x(args);`: a function, unless the arguments are values (`static Vec v(-0x199, 0, 1);`)
            args = head[head.index("(") + 1:].split(")")[0].strip()
            if before.split()[:-1] and "::" not in name and re.match(r"^(?:-?\d|[A-Z][A-Z0-9_]+\b(?!\s*[*&]*\s*[A-Za-z_])|\"|'|&|-)", args):
                return [(name, "var")]
            return [(name, "function")]
        return []
    out = []
    for d in top_split(stmt, ","):
        d = d.split("=")[0]
        d = re.sub(r"\[[^\]]*\]", "", d)
        d = re.sub(r" ?: ?\d+ ?$", "", d)  # bitfield
        m = re.search(r"(" + IDENT + r")\s*$", d.strip())
        if m and m.group(1) not in KEYWORDS:
            out.append((m.group(1), "var"))
    # `Type name` needs a type: a lone identifier is not a declaration (e.g. a macro use)
    if len(out) == 1 and re.fullmatch(r"\s*" + IDENT + r"\s*", stmt):
        return [(stmt.strip(), "use")]
    return out


# ---------------------------------------------------------------- old names

def strip_parens(s):
    out, depth = [], 0
    for c in s:
        if c == "(":
            depth += 1
        elif c == ")":
            depth = max(0, depth - 1)
        elif depth == 0:
            out.append(c)
    return "".join(out)


def is_addr_name(n):
    return bool(ADDR.search(n))


def compatible(old, kind):
    """Whether an old placeholder can name a definition of this kind (func_ a function, data_ a variable, Unk_<addr>
    a type)."""
    if old.startswith("func_"):
        return kind in ("function", "method")
    if old.startswith(("data_", "bss_")):
        return kind in ("global", "field", "local")
    if re.match(r"^Unk_(?:ov\d+_)?[0-9a-f]{8}(?:_[A-Z0-9]\w*)?$", old):
        return kind == "type"
    return True


WAS_RE = re.compile(r"\b(Was|Were) ")


def expand_ranges(text):
    """`vf2..vf6` / `Shape0..57` -> the list; `func_ov003_0211bd38 (X), bd30, bd28` -> the short addresses in full."""
    def rng(m):
        a, b = int(m.group(2)), int(m.group(4))
        if not (0 <= b - a <= 64):
            return m.group(0)
        return ", ".join(f"{m.group(1)}{k}" for k in range(a, b + 1))
    text = re.sub(r"\b(" + r"[A-Za-z_]\w*?" + r")(\d+)\.\.(\1)?(\d+)\b", rng, text)

    hexs = r"(?=[0-9a-f]*\d)[0-9a-f]{3,7}\b"

    def short(m):
        full = m.group(1)
        return full + re.sub(r"(,\s*(?:and\s+)?)(" + hexs + ")",
                             lambda t: t.group(1) + full[:len(full) - len(t.group(2))] + t.group(2), m.group(2))
    return re.sub(r"\b((?:func|data|Unk)_(?:ov\d+_)?[0-9a-f]{8})((?:(?:\s*\([^()]*\))?,\s*(?:and\s+)?" + hexs + ")+)",
                  short, text)


def parse_was(text):
    """[(olds_in_chain_order...)] groups, each a list of chains: Was A, then B -> [[A, B]]; Was A, B -> [[A], [B]]."""
    out = []
    for m in WAS_RE.finditer(text):
        rest = text[m.end():]
        clause = strip_parens(rest)
        # up to the end of the sentence: '.' followed by space/end, or ';'
        cm = re.match(r"^(.*?)(?:\.(?=\s|$)|;|$)", clause)
        clause = cm.group(1)
        # `Was X, now Y` belongs to the secondary forms
        clause = re.split(r",? now ", clause)[0]
        chains = []
        for alt in re.split(r",(?! ?then\b) ?| / | and ", clause):
            parts = [p.strip() for p in re.split(r",? then ", alt)]
            chain = []
            for p in parts:
                im = re.match(r"^(" + IDENT + r"(?:::" + IDENT + r")*(?:\[\d+\])*)(?: (?:here|there|too|also)\b.*)?$", p)
                if not im:
                    chain = None
                    break
                chain.append(im.group(1))
            if chain:
                chains.append(chain)
            elif chains or not alt.strip():
                break
            else:
                chains = None
                break
        if chains:
            out.append((m.group(1), chains, m.start()))
        else:
            out.append((m.group(1), None, m.start()))
    return out


WERE_PAIRS = re.compile(r"\bWere ((?:" + IDENT + r" \(" + IDENT + r"\)(?:, (?:and )?| and ))+" + IDENT + r" \(" + IDENT + r"\))")


def were_pairs(text):
    """`Were A (X), B (Y), C (Z).`: [(old, new)]."""
    out = []
    for m in WERE_PAIRS.finditer(text):
        out += [(o, nw) for o, nw in re.findall(r"(" + IDENT + r") \((" + IDENT + r")\)", m.group(1))]
    return out


SEC_LIST = re.compile(r"\b(" + IDENT + r") was (" + IDENT + r")((?:, (?:and )?" + IDENT + r" " + IDENT + r"\b)+)")
SEC_WERE = re.compile(r"\b(" + IDENT + r"(?:/" + IDENT + r")+) were (" + IDENT + r"(?:/" + IDENT + r")+)")
SEC_WAS = re.compile(r"\b(" + IDENT + r") was (" + IDENT + r")\b")
SEC_NOW = re.compile(r"\b(" + IDENT + r"),? now (" + IDENT + r")\b")


def secondaries(text, file_idents):
    out = []
    for m in SEC_WERE.finditer(text):
        a, b = m.group(1).split("/"), m.group(2).split("/")
        if len(a) == len(b):
            out += [(new, old) for new, old in zip(a, b) if PLACEHOLDER.match(old)]
    for m in SEC_WAS.finditer(text):
        new, old = m.group(1), m.group(2)
        if PLACEHOLDER.match(old) and new not in ENGLISH and new in file_idents:
            out.append((new, old))
    for m in SEC_LIST.finditer(text):  # `the global p was X, q Y, r Z`
        for new, old in re.findall(r", (?:and )?(" + IDENT + r") (" + IDENT + r")\b", m.group(3)):
            if PLACEHOLDER.match(old) and new not in ENGLISH and new in file_idents:
                out.append((new, old))
    for m in SEC_NOW.finditer(text):
        old, new = m.group(1), m.group(2)
        if PLACEHOLDER.match(old) and new not in ENGLISH and new in file_idents:
            out.append((new, old))
    return out


# ---------------------------------------------------------------- comment units

def comment_units(code, coms):
    """[(text, subject_line or None, first_line)]: trailing comments with their continuations, comment blocks with
    the code line after them."""
    units = []
    n = len(code)
    i = 0

    def is_code(j):
        s = code[j].strip().rstrip("\\").strip()
        return bool(s)

    def cont(j):  # a `//   ` continuation line (pure comment, 2+ spaces after //)
        return (not is_code(j) and len(coms[j]) == 1 and coms[j][0][1] == "line"
                and re.match(r"^ {2,}\S", coms[j][0][0]) is not None)

    while i < n:
        if not coms[i]:
            i += 1
            continue
        if is_code(i):
            text = " ".join(c for c, _ in coms[i])
            j = i + 1
            while j < n and cont(j):
                text += " " + coms[j][0][0].strip()
                j += 1
            units.append((text, i, i))
            i = j
            continue
        # a pure comment line starting a block
        text = " ".join(c.strip() for c, _ in coms[i])
        j = i + 1
        while j < n and cont(j):
            text += " " + coms[j][0][0].strip()
            j += 1
        # the subject: the next code line, skipping other comment-only and blank lines
        k = j
        while k < n and not is_code(k):
            k += 1
        subj = k if k < n else None
        units.append((text, subj, i))
        i = j
    return units


def region_text(code, coms, first):
    """The contiguous comment-only lines around line `first` (a file's header comment)."""
    a = first
    while a > 0 and not code[a - 1].strip() and coms[a - 1]:
        a -= 1
    b = first
    while b < len(code) and not code[b].strip() and coms[b]:
        b += 1
    return " ".join(c for j in range(a, b) for c, _ in coms[j])


def find_subject(code, k):
    """From code line k, skip preprocessor lines (but not a #define with a body), `extern "C" {` and blank lines.
    Returns (line, guarded): guarded when an include guard or #include was skipped (a file header comment)."""
    guarded = False
    n = len(code)
    while k < n:
        s = code[k].strip()
        if not s:
            k += 1
            continue
        if s.startswith("#"):
            m = re.match(r"^# ?define \w+(?:\(.*?\))? ?(.*)$", s)
            if m and m.group(1).strip():
                return k, guarded
            if re.match(r"^# ?(?:ifndef|ifdef|if|define|include)\b", s) and not s.startswith(("#pragma", "#if 0")):
                guarded = guarded or bool(re.match(r"^# ?(?:ifndef|define) \w+_H\b", s))
            k += 1
            continue
        if re.fullmatch(r'extern "[^"]*" ?\{', s):
            k += 1
            continue
        if guarded and re.fullmatch(r"(?:struct|class|union) \w+;", s):
            k += 1
            continue
        return k, guarded
    return None, guarded


def statement_at(code, i):
    """The statement starting at line i, joined over up to 6 lines until ; { or }."""
    parts = []
    for j in range(i, min(i + 6, len(code))):
        s = code[j].rstrip("\\")
        if j > i and s.strip().startswith("#"):
            continue
        parts.append(s)
        if re.search(r"[;{}]", s):
            break
    return " ".join(parts)


# ---------------------------------------------------------------- main

def src_files():
    for p in sorted(SRC.rglob("*")):
        if p.is_file() and p.suffix in (".c", ".cpp", ".h", ".hpp", ".inc") and "vendor" not in p.relative_to(SRC).parts:
            yield p


def main():
    check = "--check" in sys.argv[1:]
    raw = []          # dicts: old chain, new (qualified with current classes), kind, loc, class_path (current), member?
    unplaced = []     # (loc, text excerpt, why)
    macro_users = {}  # macro name -> class path that uses it as a statement
    files = []
    for p in src_files():
        text = p.read_text(encoding="utf-8", errors="replace")
        lines, code, coms = split_lines(text)
        stack_at, scopes = scan_scopes(code)
        files.append((p, lines, code, coms, stack_at, scopes))
        for i, c in enumerate(code):
            s = c.strip().rstrip(";").strip()
            if re.fullmatch(r"[A-Z][A-Z0-9_]+(?:\(.*\))?", s) and class_path(stack_at[i]):
                macro_users.setdefault(re.match(r"\w+", s).group(0), set()).add(class_path(stack_at[i]))

    for p, lines, code, coms, stack_at, scopes in files:
        rel = p.relative_to(ROOT).as_posix()
        code_text = "\n".join(code)
        file_idents = set(re.findall(IDENT, code_text))
        # #define bodies: line -> macro name
        define_of = {}
        cur = None
        for i, c in enumerate(code):
            s = c.strip()
            if cur is None:
                m = re.match(r"^# ?define (" + IDENT + ")", s)
                if m and s.endswith("\\"):
                    cur = m.group(1)
            else:
                define_of[i] = cur
                if not s.endswith("\\"):
                    cur = None
        for text, subj, first in comment_units(code, coms):
            if not WAS_RE.search(text) and not SEC_WERE.search(text):
                continue
            text = expand_ranges(text)
            guarded = False
            if subj is not None:
                subj, guarded = find_subject(code, subj)
            loc = f"{rel}:{(subj if subj is not None else first) + 1}"
            was = parse_was(text)
            if guarded and subj is not None:
                # a file's header comment: the type it describes is the first type defined in this file that the
                # comments above the guard name (before any `Was`)
                region = WAS_RE.split(region_text(code, coms, first))[0]
                defined = set(re.findall(r"(?:struct|class|union) (" + IDENT + r")\b[^;{]*\{", "\n".join(code)))
                named = [w for w in re.findall(IDENT, region) if w in defined]
                if named:
                    for k2 in range(subj, len(code)):
                        if re.search(r"(?:struct|class|union) " + named[0] + r"\b[^;]*$", code[k2]):
                            subj = k2
                            break
                    loc = f"{rel}:{subj + 1}"
                else:
                    unplaced.append((f"{rel}:{first + 1}", text, "a file header comment naming no type of the file"))
                    continue
            if subj is None:
                for _, chains, _ in was:
                    unplaced.append((f"{rel}:{first + 1}", text, "no code line after the comment"))
                    break
                continue
            stack = stack_at[subj]
            cls = class_path(stack)
            if subj in define_of:
                users = macro_users.get(define_of[subj], set())
                cls = sorted(users)[0] if len(users) == 1 else ("#" + define_of[subj])
            stmt = statement_at(code, subj)
            decls = parse_decl(stmt, stack)
            local = in_function(stack)
            decls = [(n, k) for n, k in decls if k != "use"]

            def qualify(name, kind):
                if "::" in name:
                    return name, "method"
                if kind == "macro":
                    return name, "macro"
                if kind == "type":
                    return (f"{cls}::{name}" if cls and not local else name), "type"
                if kind == "enumerator":
                    return name, "enumerator"
                if kind == "function":
                    return (f"{cls}::{name}", "method") if cls and not local else (name, "function")
                if kind == "var":
                    if local:
                        return name, "local"
                    return (f"{cls}::{name}", "field") if cls else (name, "global")
                return name, kind

            subjects = [qualify(n, k) for n, k in decls]

            def following(start, max_lines, want=None):
                """The definitions of the statements from line `start` at its depth (over up to max_lines lines)."""
                depth = len(stack_at[start])
                found = []
                for k2 in range(start, min(len(code), start + max_lines)):
                    s2 = code[k2].strip()
                    if not s2 or len(stack_at[k2]) != depth or s2.startswith("#"):
                        continue
                    prev = next((code[q].strip() for q in range(k2 - 1, -1, -1) if code[q].strip()
                                 and not code[q].strip().startswith("#")), ";")
                    if k2 == start or prev[-1:] in ";{}" or prev.endswith(")"):
                        found += [qualify(nm, kd) for nm, kd in parse_decl(statement_at(code, k2), stack_at[k2])
                                  if kd != "use"]
                    if want and len(found) >= want:
                        break
                return found
            # names a block comment gives before its first ':' (EVIDENCE: A, B, C: ...)
            hm = re.match(r"^\s*(?:EVIDENCE|NOTE)?:?\s*((?:" + IDENT + r"(?:, | and |/))*" + IDENT + r"):", text)
            head = re.split(r", | and |/", hm.group(1)) if hm else []
            # the class the comment speaks of: the one the subject opens, else the one around it
            subj_cls = subjects[0][0] if subjects and subjects[0][1] == "type" else None
            body = None
            if subj_cls:
                last = subj_cls.split("::")[-1]
                body = next((sc for sc in scopes if sc.kind == "class" and sc.name == last
                             and subj <= sc.start <= subj + 8), None)
            elif cls and not local and stack and stack[-1].kind == "class":
                body = stack[-1]
            owner = subj_cls or (cls if not local else None)
            body_idents = set()
            virtuals = []
            if body and body.end is not None:
                body_idents = set(re.findall(IDENT, "\n".join(code[body.start:body.end + 1])))
                for k2 in range(body.start, body.end + 1):
                    if stack_at[k2] and stack_at[k2][-1] is body and re.search(r"\bvirtual\b", code[k2]):
                        vm = re.search(r"(~?" + IDENT + r") ?\(", code[k2])
                        if vm and not vm.group(1).startswith("~"):
                            virtuals.append((k2, vm.group(1)))

            wp = were_pairs(text)
            if wp and all(new in file_idents for _, new in wp):
                for old, new in wp:
                    if old.startswith("Unk_") and new[:1].islower():
                        # an `Unk_<addr>_get`-style placeholder of a function or a variable
                        k0 = "function" if re.search(r"\b" + re.escape(new) + r"\s*\(", code_text) else "global"
                        q = new
                    elif old.startswith("Unk_"):
                        k0 = "type"
                        q = f"{cls}::{new}" if cls and not local else new
                    elif old.startswith(("data_", "bss_")):
                        k0, q = "global", new
                    elif old.startswith("func_"):
                        k0 = "function"
                        q = f"{owner}::{new}" if owner and new in body_idents else new
                    elif not is_addr_name(old) and owner:
                        k0 = "method" if old.startswith("vf") else "member"
                        q = f"{owner}::{new}"
                    else:
                        k0, q = "other", new
                    raw.append(dict(old=old, via=[], new=q, kind=k0, loc=loc))
                was = [w for w in was if not (w[0] == "Were" and WERE_PAIRS.match(text, w[2]))]
            for word, chains, pos in was:
                grouped = False
                if chains is None:
                    unplaced.append((loc, text[pos:pos + 120], "could not read the old name"))
                    continue
                if not subjects:
                    unplaced.append((loc, text[pos:pos + 120], f"no definition on `{stmt.strip()[:80]}`"))
                    continue
                vfs = [ch[0] for ch in chains if len(ch) == 1 and re.fullmatch(r"vf\d+", ch[0])]
                if len(vfs) == len(chains) and owner and (subj_cls or len(vfs) > 1
                                                          or subjects[0][1] not in ("method", "function")):
                    # slots of a class: `name (N)` / `name N` in the comment, else the class's own virtuals in order
                    names = {}
                    region = region_text(code, coms, first)  # the comment lines around it, not only this block
                    for vf in vfs:
                        n_ = vf[2:]
                        sm = (re.search(r"\b(" + IDENT + r")(?: ?\([^()]*\))? \((?:slot )?(?:vf)?" + n_ + r"\)", region)
                              or re.search(r"\b(" + IDENT + r") " + n_ + r"\b(?=[,);])", region))
                        if sm and sm.group(1) in body_idents and sm.group(1) not in ENGLISH:
                            names[vf] = sm.group(1)
                    if len(names) != len(vfs):
                        # the class's virtuals in order: all of them for a comment on the class, those from the
                        # subject on for a comment inside it
                        vlist = [nm for ln, nm in virtuals if subj_cls or ln >= subj]
                        if len(vlist) >= len(vfs) and len(vfs) > 1:
                            names = dict(zip(vfs, vlist))
                        else:
                            unplaced.append((loc, text[pos:pos + 120], f"slots of {owner}: names not found"))
                            continue
                    for vf in vfs:
                        raw.append(dict(old=vf, via=[], new=f"{owner}::{names[vf]}", kind="method", loc=loc))
                    continue
                olds = [ch[0] for ch in chains]
                if len(subjects) == 1 and not any(compatible(o, subjects[0][1]) for o in olds):
                    # e.g. a comment over a forward declaration or a helper, the thing itself defined just after
                    nxt = [d for d in following(subj, 4) if any(compatible(o, d[1]) for o in olds)]
                    if nxt:
                        subjects = [nxt[0]]
                    else:
                        unplaced.append((loc, text[pos:pos + 120],
                                         f"{olds[0]} is not a {subjects[0][1]} (`{stmt.strip()[:60]}`)"))
                        continue
                if (len(chains) > 1 and word == "Was" and len(subjects) == 1 and all(len(ch) == 1 for ch in chains)
                        and len(set(olds)) == len(olds)):
                    # `Was A, B, C` over as many definitions of one sort, each named in the comment
                    # (`maxChildrenBySize ..., parentSizeBySize ..., childSizeBySize (Was data_X, data_Y, data_Z)`):
                    # paired in order; else they are merged into the one definition
                    kind0 = subjects[0][1]
                    stop = subj + (60 if kind0 not in ("type", "function", "method") else 250)
                    for k2 in range(subj + 1, min(stop, len(code))):
                        if not code[k2].strip() and any(WAS_RE.search(c) for c, _ in coms[k2]):
                            stop = k2
                            break
                    nxt = []
                    for d in following(subj, stop - subj):
                        if d[1] == kind0 and d[0] not in [x[0] for x in nxt]:
                            nxt.append(d)
                        if len(nxt) == len(chains):
                            break
                    if (len(nxt) == len(chains)
                            and all(re.search(r"\b" + re.escape(d[0].split("::")[-1]) + r"\b", text) for d in nxt)
                            and all(compatible(o, d[1]) for o, d in zip(olds, nxt))):
                        subjects = nxt
                        grouped = True
                if len(chains) > 1 and word == "Were" and len(subjects) == 1 and len(head) != len(chains):
                    # one definition per old name: the next declarations at the same depth
                    kind0 = subjects[0][1]
                    # up to the next comment block with its own `Was` (it speaks of what follows it)
                    stop = subj + (60 if kind0 not in ("type", "function", "method") else 250)
                    for k2 in range(subj + 1, min(stop, len(code))):
                        if not code[k2].strip() and any(WAS_RE.search(c) for c, _ in coms[k2]):
                            stop = k2
                            break
                    same = []
                    for d in following(subj, stop - subj):
                        if ((kind0 == "type") == (d[1] == "type")
                                and d[0].split("::")[-1] not in [x[0].split("::")[-1] for x in same]
                                and (d[1] in ("function", "method")) == (kind0 in ("function", "method"))):
                            same.append(d)
                    found = same[:len(chains)]
                    # `Were func_X (SetTitle), ...`: the hints must agree with definition order
                    hints = dict(re.findall(r"\b(" + IDENT + r") \((" + IDENT + r")\)", text[pos:]))
                    if any(h.lower() not in nd[0].lower() for nd, ch in zip(found, chains)
                           for h in [hints.get(ch[0])] if h):
                        found = []
                    if kind0 in ("type", "function", "method"):
                        # types/functions the comment names in another order than they are defined: the comment's
                        region = region_text(code, coms, first)
                        named = []
                        for d in same:
                            pm = re.search(r"\b" + re.escape(d[0].split("::")[-1]) + r"\b", region)
                            if pm and d not in [x for _, x in named]:
                                named.append((pm.start(), d))
                        if len(named) == len(chains):
                            found = [d for _, d in sorted(named)]
                        elif named and any(d not in [x for _, x in named] for d in found):
                            found = []  # it names some of them, not those defined first: unsure
                    if len(found) == len(chains):
                        subjects = found
                        grouped = True
                    elif kind0 in ("type", "function", "method"):
                        unplaced.append((loc, text[pos:pos + 120], f"{len(chains)} old names; the {kind0}s after the "
                                         f"comment that it names: {len(found) if found else 'not as many'}"))
                        continue
                if len(chains) > 1 and len(subjects) == len(chains):
                    pairs = list(zip(subjects, chains))
                elif len(chains) > 1 and word == "Were" and len(head) == len(chains):
                    # the head's names: the first is the subject; the others are defined further on
                    grouped = True
                    pairs = []
                    for h, ch in zip(head, chains):
                        if h == subjects[0][0].split("::")[-1]:
                            pairs.append((subjects[0], ch))
                        else:
                            q = f"{cls}::{h}" if cls and not local else h
                            pairs.append(((q, subjects[0][1]), ch))
                elif len(subjects) == 1:
                    if word == "Were" and not all(compatible(o, subjects[0][1]) for o in olds):
                        unplaced.append((loc, text[pos:pos + 120], f"{len(chains)} old names for one {subjects[0][1]}"))
                        continue
                    pairs = [(subjects[0], ch) for ch in chains]
                else:
                    unplaced.append((loc, text[pos:pos + 120], f"{len(chains)} old names for {len(subjects)} definitions"))
                    continue
                for (new, kind), chain in pairs:
                    for k, old in enumerate(chain):
                        raw.append(dict(old=old, via=chain[k + 1:], new=new, kind=kind, loc=loc, group=grouped))
            # secondary forms: `p/q were X/Y`, `p was X`, `X, now p`
            for new, old in secondaries(text, file_idents):
                if any(r["old"] == old and r["loc"] == loc for r in raw):
                    continue
                if old.startswith(("data_", "bss_")):
                    q, kind = new, "global"
                elif old.startswith("func_"):
                    in_cls = owner and new in body_idents
                    q, kind = (f"{owner}::{new}", "method") if in_cls else (new, "function")
                elif old.startswith("Unk_") and new[:1].islower():
                    q = new
                    kind = "function" if re.search(r"\b" + re.escape(new) + r"\s*\(", code_text) else "global"
                elif old.startswith("Unk_"):
                    q, kind = new, "type"
                elif owner:
                    q = f"{owner}::{new}"
                    kind = "method" if old.startswith("vf") else "member"
                else:
                    q, kind = new, "other"
                raw.append(dict(old=old, via=[], new=q, kind=kind, loc=loc, secondary=True))

    # class renames: current class path -> its first (oldest) name
    # (several files have their own view of one class, each with its old name: a member is keyed by the old name its
    # own file gives the class, else by the oldest any file gives)
    type_old = {}
    rank = {}
    for r in raw:
        if r["kind"] == "type" and not r.get("secondary"):
            # the oldest: the start of the longest chain, an address name first, then by name (deterministic)
            k = (len(r["via"]), is_addr_name(r["old"]), r["old"])
            f = r["loc"].rsplit(":", 1)[0]
            for key in ((None, r["new"]), (f, r["new"])):
                if key not in rank or k > rank[key]:
                    rank[key] = k
                    type_old[key] = r["old"]

    def old_class(path, f):
        if not path:
            return path
        parts = path.split("::")
        out = []
        for k in range(len(parts)):
            full = "::".join(parts[:k + 1])
            o = type_old.get((f, full)) or type_old.get((None, full))
            out.append(o.split("::")[-1] if o and not is_addr_name(o) else (o if o else parts[k]))
        # an address name is global: drop the outer classes before it
        for k in range(len(out) - 1, -1, -1):
            if is_addr_name(out[k]):
                return "::".join(out[k:])
        return "::".join(out)

    for r in raw:
        old, new = r["old"], r["new"]
        if "::" not in old and not is_addr_name(old) and "::" in new:
            r["key"] = f"{old_class(new.rsplit('::', 1)[0], r['loc'].rsplit(':', 1)[0])}::{old}"
        else:
            r["key"] = old
    # a comment over several definitions (`Were a, b, c` paired with the next declarations, `p was X` in passing)
    # yields to a definition's own comment for the same old name
    direct = collections.defaultdict(set)
    for r in raw:
        if not r.get("group") and not r.get("secondary"):
            direct[r["key"]].add(r["new"])
    entries = {}
    for r in raw:
        key, new = r["key"], r["new"]
        if (r.get("group") or r.get("secondary")) and direct[key] and new not in direct[key]:
            continue
        if key == new:
            continue
        e = entries.setdefault((key, new), dict(old=key, new=new, kinds=set(), locs=[], via=set()))
        e["kinds"].add(r["kind"])
        e["locs"].append(r["loc"])
        e["via"].update(r["via"])

    by_old = collections.defaultdict(list)
    for e in entries.values():
        by_old[e["old"]].append(e)
    ambiguous = {k: v for k, v in by_old.items() if len(v) > 1}

    counts = collections.Counter()
    for e in entries.values():
        k = sorted(e["kinds"])[0] if len(e["kinds"]) == 1 else ("method" if "method" in e["kinds"] else sorted(e["kinds"])[0])
        e["kind"] = k
        counts[k] += 1

    print(f"{len(entries)} entries ({len(by_old)} old names): " + ", ".join(f"{k} {v}" for k, v in counts.most_common()))
    print(f"{len(ambiguous)} old names with several new names; {len(unplaced)} comments not placed")
    if check:
        return

    def natkey(s):  # unk_10 < unk_10C < unk_110, vf2 < vf10
        s = re.sub(r"\bunk_([0-9A-Fa-f]+)\b", lambda m: "unk_" + m.group(1).lower().rjust(8, "0"), s)
        s = re.sub(r"\bvf(\d+)\b", lambda m: "vf" + m.group(1).rjust(4, "0"), s)
        return s.lower()

    md = []
    md.append("# Names index: old placeholder names -> current names")
    md.append("")
    md.append("Generated by `python windows/names_index.py` from src/ alone (not src/vendor): every rename left its old name in")
    md.append("the definition's comment (`// EVIDENCE: ... Was unk_10C.`, `Was X, then Y.`, `Were A, B.`, `p/q were vf2/vf3`).")
    md.append("Do not edit by hand; run the tool again after renames.")
    md.append("")
    md.append("The notes in docs/*_notes.md were written before the renames and still use the old names (`Unk_<addr>`,")
    md.append("`func_<addr>`, `data_<addr>`, `vfN`, `unk_XX`). Look a name up here to find what it is called now.")
    md.append("")
    md.append("- An old name holding an address (`func_02042568`, `Unk_020a58ac_Vec`, `data_ov002_...`) is global and listed")
    md.append("  as is. Members (`unk_10C`, `vf3`, ...) are listed under their class's OLD name, `Unk_020a58ac::unk_10C`, and")
    md.append("  the new column gives the current class: `CarPhysics::collisionPushX`. A class not renamed keeps its name.")
    md.append("- `via`: the intermediate names of a chain (`Was A, then B.`); each of them is listed too.")
    md.append("- Several rows for one old name: see Ambiguities (merged fields and split types are expected there).")
    md.append("- `where`: the definition whose comment gives the old name (the first, if several do).")
    md.append("")
    md.append("Counts: " + f"{len(entries)} rows, {len(by_old)} old names; " +
              ", ".join(f"{k} {v}" for k, v in counts.most_common()) + ".")
    md.append("")
    news = collections.defaultdict(list)
    for e in entries.values():
        news[e["new"]].append(e)

    def reused_note(e):
        """An old name that is a current name too (a class renamed, its old name given to another): say which is
        which, so a note that uses the old name is read for the right class."""
        old = e["old"]
        if "::" in old or is_addr_name(old) or old not in news:
            return ""
        others = [x for x in news[old] if x is not e]
        if not others:
            return ""
        befores = ", ".join(f"`{x['old']}`" for x in sorted(others, key=lambda x: natkey(x["old"])))
        return (f" (the name `{old}` was this one's, then passed to {befores}: `{old}` in src now names that one; "
                f"see Old names that are also current names)")

    md.append("| old | new | kind | via | where |")
    md.append("|---|---|---|---|---|")
    for e in sorted(entries.values(), key=lambda e: (natkey(e["old"]), natkey(e["new"]))):
        locs = sorted(set(e["locs"]))
        where = locs[0] + (f" (+{len(locs) - 1})" if len(locs) > 1 else "")
        via = ", ".join(sorted(e["via"]))
        md.append(f"| `{e['old']}` | `{e['new']}`{reused_note(e)} | {e['kind']} | {('`' + via + '`') if via else ''} | {where} |")
    md.append("")
    md.append("## Ambiguities: one old name, several new names")
    md.append("")
    md.append("Usually a placeholder that covered several things (a merged pair of fields, a type split in two, a")
    md.append("member listed without its class because its class could not be read). Check the `where` of each.")
    md.append("")
    for old in sorted(ambiguous, key=natkey):
        md.append(f"- `{old}`: " + "; ".join(f"`{e['new']}` ({sorted(set(e['locs']))[0]})" for e in
                                             sorted(ambiguous[old], key=lambda e: e["new"])))
    md.append("")
    both = sorted((k for k in by_old if k in news), key=natkey)
    md.append("## Old names that are also current names")
    md.append("")
    md.append("Renamed in one place, still the name of a definition in another (a view of the class in another unit, a")
    md.append("chain's middle name kept somewhere, or a name passed on to another class: then a note older than the")
    md.append("rename means the first class by it, src the second):")
    md.append("")
    for k in both:
        olds_of = sorted(set(e["old"] for e in news[k] if e["old"] != k), key=natkey)
        firsts = sorted(set(v for e in by_old[k] for v in [e["new"]]), key=natkey)
        kinds_k = set(e["kind"] for e in by_old[k])
        firsts_from = sorted(set(o for e in entries.values() for o in [e["old"]]
                                 if e["new"] in firsts and o != k and is_addr_name(o) and e["kind"] in kinds_k),
                             key=natkey)
        if olds_of and not is_addr_name(k):
            md.append(f"- `{k}`: first the name of " + ", ".join(f"`{o}`" for o in firsts_from or ["?"])
                      + ", now " + ", ".join(f"`{v}`" for v in firsts) + "; since then the name of "
                      + ", ".join(f"`{o}`" for o in olds_of) + " (" + ", ".join(
                          sorted(set(loc for e in news[k] for loc in e["locs"]))) + ")")
        else:
            md.append(f"- `{k}`: now " + ", ".join(f"`{e['new']}`" for e in by_old[k]) + "; still the name at "
                      + ", ".join(sorted(set(loc for e in news[k] for loc in e["locs"]))))
    md.append("")
    md.append("## Comments not placed")
    md.append("")
    md.append("A `Was` the tool could not pair with a definition (read these by hand):")
    md.append("")
    for loc, text, why in unplaced:
        t = re.sub(r"\s+", " ", text).strip().replace("|", "\\|")
        md.append(f"- {loc}: {why}: \"{t[:140]}\"")
    md.append("")
    OUT.write_text("\n".join(md), encoding="utf-8", newline="\n")
    print(f"wrote {OUT.relative_to(ROOT).as_posix()}")


if __name__ == "__main__":
    main()
