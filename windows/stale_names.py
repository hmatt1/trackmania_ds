"""python windows/stale_names.py [--write] [--all] [files...]: comments in src/ that still use a renamed name.

Every rename left its old name in a `Was` comment, and docs/names_index.md (windows/names_index.py) maps each old name
to the current one. Other comments written before a rename may still cite the old name as if it were current
("the race's unk_24AC", "the collision world's vf5"). This reads the comments of src/ (not src/vendor; or the files
given), leaves out their history (`Was ...` / `Were ...` / `was ...` up to the end of the sentence, `;` or `)`, `X, now
p`, `X, then Y`), and reports:

  addr     an address placeholder (`func_<addr>`, `data_<addr>`, `bss_<addr>`, `Unk_<addr>[_X]`) that the index renames
           and that no code of src/ still uses;
  member   an `unk_XX` / `vfN` / `bN` whose class can be read and has an index row for it (that class's own code no
           longer declares it). The class is read, in this order, from
             qual    `Class::unk_XX` (current or old class name),
             object  `p->unk_XX`, `p.unk_XX`, `p's unk_XX`, `f(...)->unk_XX`: the declared type of p (the nearest
                     declaration in the file before the line, else the file, else a global of src/) or f's return
                     type; `FooView` also tries `Foo`;
             owner   `Class's unk_XX`, `the collision world's (vf5)` (words joined: CollisionWorld);
             line    a class (or such a phrase) the same comment line names, if one only has a row for the name;
             scope   the class whose body or method the comment is in (or the definition right after the comment).

Each finding: `file:line: <token> -> <new> [how]`; several new names are listed with `|` (ambiguous). Counts at the end.
--all       also list member tokens whose class could not be read (as `unresolved`, not counted as findings).
--write     replace the unambiguous findings in the comment text: one new name, read as addr / qual / object /
            owner (not line / scope, which are reported only). The token is replaced by the new name (for a member
            only the member part). Rerun windows/names_index.py after it; review the diff.
"""
import collections
import os
import re
import sys
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parent.parent
sys.path.insert(0, str(ROOT / "windows"))
import names_index as NI  # noqa: E402

INDEX = ROOT / "docs" / "names_index.md"
IDENT = r"[A-Za-z_]\w*"
ADDR_TOK = re.compile(r"\b(?:(?:func|data|bss)_(?:ov\d+_)?[0-9a-f]{8}|Unk_(?:ov\d+_)?[0-9a-f]{8}(?:_\w+)?)\b")
MEMBER_TOK = r"(?:unk_[0-9A-Fa-f]+|vf\d+|b\d+)"
HIST_START = re.compile(r"\b(?:Was|Were|was|were)\b")
STOPWORDS = set("the a an its it this that of to in on by and or as with for from each one".split())
NOT_OBJECTS = set("base derived parent class object other one this that".split())


def read_index():
    """rows: [(old, new, [via names])] from the table of docs/names_index.md."""
    rows = []
    for line in INDEX.read_text(encoding="utf-8").splitlines():
        m = re.match(r"^\| `([^`]+)` \| `([^`]+)`[^|]*\| \w+ \| (?:`([^`]*)`)? ?\|", line)
        if m:
            via = [v.strip() for v in (m.group(3) or "").split(",") if v.strip()]
            rows.append((m.group(1), m.group(2), via))
    return rows


def clause_end(text, i):
    """Where a history clause starting at i ends: a `.` before a space or the end, or `;`, outside parentheses
    opened in the clause, or the `)` closing one opened before it. None: it goes on past the text."""
    depth = 0
    for k in range(i, len(text)):
        c = text[k]
        if c == "(":
            depth += 1
        elif c == ")":
            depth -= 1
            if depth < 0:
                return k
        elif depth == 0 and (c == ";" or (c == "." and (k + 1 == len(text) or text[k + 1].isspace()))):
            return k + 1
    return None


def history_mask(text, in_hist):
    """Per character of a comment's text: True where it is history (a Was clause and the like). Returns (mask,
    still_in_history_at_end)."""
    n = len(text)
    mask = [False] * n
    i = 0
    if in_hist:
        end = clause_end(text, 0)
        for k in range(0, end if end is not None else n):
            mask[k] = True
        if end is None:
            return mask, True
        i = end
    for m in HIST_START.finditer(text, i):
        if mask[m.start()]:
            continue
        end = clause_end(text, m.end())
        for k in range(m.start(), end if end is not None else n):
            mask[k] = True
        if end is None:
            return mask, True
    for m in re.finditer(r"\b(" + IDENT + r"),? (?:now|renamed) ", text):  # `X, now p`
        for k in range(m.start(1), m.end(1)):
            mask[k] = True
    return mask, False


class Src:
    def __init__(self, path):
        self.path = path
        self.rel = path.relative_to(ROOT).as_posix()
        self.text = path.read_text(encoding="utf-8", errors="replace")
        self.lines, self.code, self.coms = NI.split_lines(self.text)
        self.stack_at, self.scopes = NI.scan_scopes(self.code)
        self.code_text = "\n".join(self.code)


def pascal(words):
    return "".join(w[:1].upper() + w[1:] for w in words)


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    write = "--write" in sys.argv
    show_all = "--all" in sys.argv

    rows = read_index()
    addr_new = collections.defaultdict(set)      # old address name -> new names
    member_new = collections.defaultdict(set)    # (class, old member) -> new member names; class current or old
    classes_with_rows = set()
    old_class_to_new = collections.defaultdict(set)
    later = collections.defaultdict(set)         # old name -> its new names, its chain's names and the other old
    olds_of = collections.defaultdict(set)       # names of the same definition
    for old, new, via in rows:
        later[old.split("::")[-1]].update([new.split("::")[-1], new] + via)
        olds_of[new].add(old.split("::")[-1])
    for old, new, via in rows:
        later[old.split("::")[-1]].update(olds_of[new])
        if "::" in old and "::" in new:
            ocls, omem = old.rsplit("::", 1)
            ncls, nmem = new.rsplit("::", 1)
            if re.fullmatch(MEMBER_TOK, omem):
                for c in {ocls.split("::")[-1], ncls.split("::")[-1]}:
                    member_new[(c, omem)].add(nmem)
                    classes_with_rows.add(c)
                old_class_to_new[ocls.split("::")[-1]].add(ncls.split("::")[-1])
        elif ADDR_TOK.fullmatch(old):
            addr_new[old].add(new)

    files = [Src(p) for p in NI.src_files()]
    code_idents = set()
    for f in files:
        code_idents.update(re.findall(IDENT, f.code_text))
    # members each class's own code still declares (any body of a struct/class of that name)
    declared = collections.defaultdict(set)
    class_names = set()
    bases = collections.defaultdict(set)         # class -> its bases (`struct X : Base`, `class X : public Base`)
    for f in files:
        for m in re.finditer(r"\b(?:struct|class) (" + IDENT + r")(?:<[^{;]*?>)?\s*:\s*((?:(?:public|private|protected|virtual)\s+)?"
                             + IDENT + r"(?:<[^{;]*?>)?(?:\s*,\s*(?:(?:public|private|protected|virtual)\s+)?" + IDENT
                             + r"(?:<[^{;]*?>)?)*)\s*\{", f.code_text):
            for b in re.findall(r"(?:(?:public|private|protected|virtual)\s+)?(" + IDENT + r")", m.group(2)):
                if b not in ("public", "private", "protected", "virtual"):
                    bases[m.group(1)].add(b)
        for sc in f.scopes:
            if sc.kind == "class" and sc.name:
                class_names.add(sc.name)
                if sc.end is not None:
                    body = "\n".join(f.code[sc.start:sc.end + 1])
                    declared[sc.name].update(re.findall(r"\b" + MEMBER_TOK + r"\b", body))
    # global declarations of names: name -> types (from every file's code)
    # `T* x`, `T x`, `RefPtr<T> x` (a wrapper's single type argument counts as the type too)
    decl_re = re.compile(r"\b([A-Z]\w*)(?:<\s*(?:const\s+)?([A-Z]\w*)\s*\*?\s*>|<[^;(){}]*?>)?\s*(?:\*+|&)?\s*(?:const\s+)?\b("
                         + IDENT + r")\s*(?=[;,=)\[])")
    ret_re = re.compile(r"\b([A-Z]\w*)(?:<\s*(?:const\s+)?([A-Z]\w*)\s*\*?\s*>)?\s*[*&]?\s*(?:" + IDENT + r"::)*("
                        + IDENT + r")\s*\(")

    def decl_types(m):
        return [t for t in (m.group(2), m.group(1)) if t]

    global_types = collections.defaultdict(set)   # names declared at file scope (globals, singletons)
    field_types = collections.defaultdict(set)    # names declared in a class body (fields)
    func_ret = collections.defaultdict(set)
    for f in files:
        for i, c in enumerate(f.code):
            st = f.stack_at[i]
            if any(sc.kind == "function" for sc in st):
                continue
            to = field_types if any(sc.kind == "class" for sc in st) else global_types
            for m in decl_re.finditer(c):
                to[m.group(3)].update(decl_types(m))
        for m in ret_re.finditer(f.code_text):
            if m.group(2) or re.search(r"[*&]\s*(?:" + IDENT + r"::)*" + re.escape(m.group(3)) + r"\s*\($", m.group(0)):
                func_ret[m.group(3)].update(decl_types(m))

    targets = files
    if args:
        want = {Path(a).resolve() for a in args}
        targets = [f for f in files if f.path.resolve() in want]

    findings = []   # (file, line, col_start, col_end, token, news, how, member_only)
    unresolved = []

    def annotated(ctext, m, tok):
        """`newName (tok)`, `newName, tok`, `tok (newName)`: the token given next to a name it became (or a later
        name of its chain): a cross-reference, not a stale use."""
        names = later.get(tok, set())
        if not names:
            return False
        pre = re.sub(r"[\s(,]+$", "", ctext[:m.start()])
        post = re.match(r"^\s*\(?\s*(" + IDENT + r"(?:::" + IDENT + r")*)", ctext[m.end():])
        if any(re.search(r"(?:^|[^\w])" + re.escape(n) + r"$", pre) for n in names):
            return True
        return bool(post and (post.group(1) in names or post.group(1).split("::")[-1] in names))

    def class_cands(t):
        out = [t]
        if t.endswith("View") and t[:-4]:
            out.append(t[:-4])
        return out

    def with_bases(c, seen=None):
        seen = seen if seen is not None else set()
        if c in seen:
            return []
        seen.add(c)
        out = [c]
        for b in sorted(bases.get(c, ())):
            out += with_bases(b, seen)
        return out

    def news_for(classes, tok):
        """{new names} for the token in the first of the classes (or their bases) that has a row and does not declare
        it."""
        for c0 in classes:
            for c in with_bases(c0):
                if tok in declared.get(c, set()):
                    break  # the class (or a base) still has a member by that name
                if (c, tok) in member_new:
                    return member_new[(c, tok)], c
        return None, None

    for f in targets:
        local_decls = []  # (line, name, type)
        for i, c in enumerate(f.code):
            for m in decl_re.finditer(c):
                for t in decl_types(m):
                    local_decls.append((i, m.group(3), t))

        def var_types(name, line, fields=True):
            before = [t for (ln, n, t) in local_decls if n == name and ln <= line]
            if before:
                ln_max = max(ln for (ln, n, t) in local_decls if n == name and ln <= line)
                return [t for (ln, n, t) in local_decls if n == name and ln == ln_max]
            anyf = sorted({t for (ln, n, t) in local_decls if n == name})
            if anyf:
                return anyf
            out = set(global_types.get(name, ()))
            if fields:
                out |= field_types.get(name, set())
            return sorted(out)

        def scope_class(i):
            # the class whose body or method holds line i; for a comment-only line, the definition after it
            j = i
            if not f.code[i].strip():
                while j < len(f.code) and not f.code[j].strip():
                    j += 1
                if j >= len(f.code):
                    return None
                m = re.search(r"\b(" + IDENT + r")::~?" + IDENT + r"\s*\(", f.code[j])
                if m and m.group(1) in class_names:
                    return m.group(1)
            for sc in reversed(f.stack_at[j] + []):
                if sc.kind == "class" and sc.name:
                    return sc.name
                if sc.kind == "function" and sc.name:
                    m = re.search(r"\b(" + IDENT + r")::~?" + IDENT + r"\s*\(", sc.name)
                    if m and m.group(1) in class_names:
                        return m.group(1)
            return None

        in_hist = False
        for i, coms in enumerate(f.coms):
            if not coms:
                in_hist = False
                continue
            line = f.lines[i]
            # the comment's text as it stands in the line (for columns): from the first // or /* outside code
            for ctext, kind in coms:
                start = line.find(ctext) if ctext else -1
                if start < 0:
                    continue
                cont = kind == "line" and not f.code[i].strip() and re.match(r"^ {2,}\S", ctext)
                mask, in_hist2 = history_mask(ctext, in_hist and bool(cont))
                in_hist = in_hist2
                # addresses
                for m in ADDR_TOK.finditer(ctext):
                    if mask[m.start()]:
                        continue
                    tok = m.group(0)
                    if tok in addr_new and tok not in code_idents and not annotated(ctext, m, tok):
                        findings.append((f, i, start + m.start(), start + m.end(), tok, addr_new[tok], "addr", False))
                # members
                for m in re.finditer(r"\b" + MEMBER_TOK + r"\b", ctext):
                    if mask[m.start()]:
                        continue
                    tok = m.group(0)
                    pre = ctext[:m.start()]
                    news, how, span = None, None, (m.start(), m.end())
                    if annotated(ctext, m, tok):
                        continue
                    # an owner written next to it (Class::, p->, p., p's): then only that owner counts
                    explicit = bool(re.search(r"(?:::|->\s*|\.|'s \(?)$", pre))
                    # qual: Class::tok
                    q = re.search(r"\b(" + IDENT + r")::$", pre)
                    if q:
                        cls = q.group(1)
                        cands = [cls] + sorted(old_class_to_new.get(cls, ()))
                        news, _ = news_for(cands, tok)
                        how = "qual" if news else None
                    if not news:
                        # object: p->tok, p.tok, f(...)->tok, p's tok
                        o = re.search(r"\b(" + IDENT + r")\s*(?:\([^()]*\))?(?:\[[^\]]*\])?(?:\s*->\s*|\.)$", pre)
                        poss = None
                        if not o:
                            o = poss = re.search(r"(->|\.)?\b(" + IDENT + r")'s \(?$", pre)
                        if o and poss and o.group(2).lower() in NOT_OBJECTS:
                            o = None  # "the base's vf11": the base class, not a variable named so
                        if o:
                            name = o.group(2) if poss else o.group(1)
                            called = bool(re.search(re.escape(name) + r"\s*\([^()]*\)(?:\s*->\s*|\.)$", pre))
                            # `p's`: a variable of this file or a global (`q->p's`: a field too)
                            fields = not poss or bool(poss.group(1))
                            types = sorted(func_ret.get(name, ())) if called else var_types(name, i, fields)
                            if name in class_names:
                                types = [name] + types
                            cands = [c for t in types for c in class_cands(t)]
                            found = {}
                            for c in cands:
                                nw, cc = news_for([c], tok)
                                if nw:
                                    found[cc] = nw
                            allnew = set().union(*found.values()) if found else set()
                            if allnew:
                                news, how = allnew, "object"
                    if not news:
                        # owner phrase: "the collision world's (vf5)" / "the collision world's vf5"
                        o = re.search(r"((?:[A-Za-z]+ ){0,2}[A-Za-z]+)'s \(?$", pre)
                        if o:
                            words = [w for w in o.group(1).split() if w.lower() not in STOPWORDS]
                            for k in range(len(words)):
                                c = pascal(words[k:])
                                nw, cc = news_for([c] + class_cands(c)[1:], tok)
                                if nw:
                                    news, how = nw, "owner"
                                    break
                    if not news and not explicit:
                        # line: a class the line names (a word, or words joined)
                        # the class the line names nearest before the token (a class name, or two or three lowercase
                        # words joined: "collision world")
                        wl = [(w.start(), w.group(0)) for w in re.finditer(r"[A-Za-z_]\w*", ctext[:m.start()])]
                        known = class_names | classes_with_rows
                        best = None
                        for pos, w in wl:
                            if w in known:
                                best = (pos, w)
                        for a in range(len(wl)):
                            for b in (a + 2, a + 3):
                                if b <= len(wl) and all(w.islower() for _, w in wl[a:b]):
                                    c = pascal([w for _, w in wl[a:b]])
                                    if c in known and (best is None or wl[a][0] > best[0]):
                                        best = (wl[a][0], c)
                        if best:
                            nw, cc = news_for([best[1]], tok)
                            if nw:
                                news, how = nw, "line"
                    if not news and not explicit and "'s " not in pre:
                        sc = scope_class(i)
                        if sc:
                            nw, cc = news_for([sc], tok)
                            if nw:
                                news, how = nw, "scope"
                    if news:
                        findings.append((f, i, start + span[0], start + span[1], tok, news, how, True))
                    elif show_all and any((c, tok) in member_new for c in classes_with_rows):
                        unresolved.append((f, i, tok))

    counts = collections.Counter()
    for f, i, a, b, tok, news, how, _ in findings:
        counts[how] += 1
        flag = "" if len(news) == 1 else " (ambiguous)"
        print(f"{f.rel}:{i + 1}: {tok} -> {' | '.join(sorted(news))} [{how}]{flag}")
    if show_all:
        for f, i, tok in unresolved:
            print(f"{f.rel}:{i + 1}: {tok} -> ? [unresolved]")
    total = sum(counts.values())
    print(f"{total} findings: " + ", ".join(f"{k} {v}" for k, v in counts.most_common())
          + (f"; {len(unresolved)} unresolved" if show_all else ""))

    if write:
        by_file = collections.defaultdict(list)
        for fd in findings:
            f, i, a, b, tok, news, how, member = fd
            if len(news) == 1 and how in ("addr", "qual", "object", "owner"):
                by_file[f].append(fd)
        n = 0
        for f, fds in by_file.items():
            lines = list(f.lines)
            for f_, i, a, b, tok, news, how, member in sorted(fds, key=lambda x: (x[1], -x[2])):
                new = next(iter(news))
                if member:
                    new = new.split("::")[-1]
                lines[i] = lines[i][:a] + new + lines[i][b:]
                n += 1
            raw = f.path.read_bytes().decode("utf-8")
            nl = "\r\n" if "\r\n" in raw else "\n"
            f.path.write_bytes(nl.join(l.rstrip("\r") for l in lines).encode("utf-8"))
        print(f"wrote {n} replacements in {len(by_file)} files")


if __name__ == "__main__":
    main()
