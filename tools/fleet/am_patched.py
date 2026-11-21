#!/usr/bin/env python3
"""PROPOSED changes to tools/bootstrap/auto_matcher.py, as text replacements, so each can be read as a diff
and tried without changing the file. Nothing here is applied to the repository. When a step is applied to
the file, its entry is removed from STEPS (the earlier proposal, the eliminate fix, is commit e0ba6ef).

  python tools/fleet/am_patched.py diff <steps> <out.patch>   write the steps as a unified diff
  cd <game folder>; set AM_STEPS=<steps>; python <repo>/tools/fleet/am_patched.py run [auto_matcher arguments]
                                                              run the matcher with the steps, in memory

<steps> is a comma list of the keys of STEPS, e.g. "3" or "3,3b" (CHANGES.md, "Known gaps in the auto
matcher"):
  (1, evidence levels, 2, the bytes decide a conflict, and 4, archives in reverse file order, are
   applied: results/gaps-20261115/)
  3  tu_check(): among the longest chains those with most functions that have the library's bytes decide;
     the functions of the other longest chains become hints (G3)
"""
import difflib, os, sys
from pathlib import Path

REPO = Path(__file__).resolve().parents[2]

STEPS = {
    "3": [
        ('    changed = False\n'
         '    for (mn, label, group), items in groups.items():\n'
         '        if home[(label, group)] != (mn, label, group) or M[mn].kind in ("itcm", "dtcm"):\n'
         '            continue\n',
         '    changed = False\n'
         '    has_bytes = {place: trusted(place, fct) for place, fct in facts.items()}\n'
         '    plus = lambda p, q: (p[0] + q[0], p[1] + q[1])\n'
         '    for (mn, label, group), items in groups.items():\n'
         '        if home[(label, group)] != (mn, label, group) or M[mn].kind in ("itcm", "dtcm"):\n'
         '            continue\n'),
        ('            # longest chains rising in index within the window: L ends at x, R starts at x\n'
         '            L, R = [], [0] * len(win)\n'
         '            for n, x in enumerate(win):\n'
         '                L.append(1 + max((L[j] for j in range(n) if win[j][1] < x[1]), default=0))\n'
         '            for n in reversed(range(len(win))):\n'
         '                R[n] = 1 + max((R[j] for j in range(n + 1, len(win)) if win[j][1] > win[n][1]), default=0)\n'
         '            top = max(L)\n'
         '            on = [n for n in range(len(win)) if L[n] + R[n] - 1 == top]\n'
         '            # in every longest chain: the only one on a longest chain at its step\n'
         '            kept = {win[n][2] for n in on if sum(L[q] == L[n] for q in on) == 1}\n'
         '            tied = {win[n][2] for n in on} - kept\n',
         '            # longest chains rising in index within the window: L ends at x, R starts at x. A chain is worth\n'
         '            # (its length, how many of its functions have the library\'s bytes): among the longest chains\n'
         '            # those with most such functions are the best. A name given by a call or pointer alone may\n'
         '            # belong to another version of the object, with another order; it does not outweigh a seed.\n'
         '            w = [(1, int(has_bytes[x[2]])) for x in win]\n'
         '            L, R = [], [(0, 0)] * len(win)\n'
         '            for n, x in enumerate(win):\n'
         '                L.append(plus(w[n], max((L[j] for j in range(n) if win[j][1] < x[1]), default=(0, 0))))\n'
         '            for n in reversed(range(len(win))):\n'
         '                R[n] = plus(w[n], max((R[j] for j in range(n + 1, len(win)) if win[j][1] > win[n][1]), default=(0, 0)))\n'
         '            top = max(L)\n'
         '            on = [n for n in range(len(win)) if (L[n][0] + R[n][0] - 1, L[n][1] + R[n][1] - w[n][1]) == top]\n'
         '            longest = [n for n in range(len(win)) if L[n][0] + R[n][0] - 1 == top[0]]\n'
         '            # in every best chain: the only one on a best chain at its step. On a longest chain but not in\n'
         '            # every best one: undecided\n'
         '            kept = {win[n][2] for n in on if sum(L[q][0] == L[n][0] for q in on) == 1}\n'
         '            tied = {win[n][2] for n in longest} - kept\n'),
    ],
    # 3b: a measurement, made after step 3 turned out not to reach the known cases. Functions undecided in
    # their order only, inside one window of the object's length, stay sure when their bytes are the library's.
    "3b": [
        ('        keep = set() if tie else best[1]\n'
         '        hint = {x[2] for x in items} if tie else best[2]\n',
         '        keep = set() if tie else best[1]\n'
         '        hint = {x[2] for x in items} if tie else best[2]\n'
         '        if not tie:\n'
         '            keep = keep | {p for p in hint if p in facts and trusted(p, facts[p])}\n'),
    ],
}


def proposed(src, steps):
    for s in steps:
        for old, new in STEPS[s]:
            assert src.count(old) == 1, f"auto_matcher.py changed: step {s}: not found exactly once:\n{old}"
            src = src.replace(old, new)
    return src


def main():
    if sys.argv[1] == "diff":
        path = REPO / "tools" / "bootstrap" / "auto_matcher.py"
        a = path.read_text(encoding="utf-8")
        d = difflib.unified_diff(a.splitlines(True), proposed(a, sys.argv[2].split(",")).splitlines(True),
                                 "a/tools/bootstrap/auto_matcher.py", "b/tools/bootstrap/auto_matcher.py")
        Path(sys.argv[3]).write_text("".join(d), encoding="utf-8", newline="\n")
        print(f"wrote {sys.argv[3]}")
    elif sys.argv[1] == "run":
        path = os.path.join(os.getcwd(), "tools", "bootstrap", "auto_matcher.py")
        steps = [s for s in os.environ.get("AM_STEPS", "").split(",") if s]
        src = proposed(open(path, encoding="utf-8").read(), steps)
        sys.argv = [path] + sys.argv[2:]
        exec(compile(src, path, "exec"), {"__name__": "__main__", "__file__": path})


main()
