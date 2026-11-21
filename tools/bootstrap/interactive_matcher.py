#!/usr/bin/env python3
"""Interactive matcher: decide what the auto matcher could not.

    python3 tools/bootstrap/interactive_matcher.py               full-screen review (Textual)
    python3 tools/bootstrap/interactive_matcher.py --cli         the same review as plain prompts, for simple terminals
    python3 tools/bootstrap/interactive_matcher.py --select-dirs pick the folders the auto matcher searches

Review (--cli): for each address where no candidate is sure, the plausible ones are shown with the rule
that suggested them, in address order. Type a number to pick that name, r to reject them all, s to skip,
u to undo the last decision, q to save and quit. Decisions go to build/interactive_matcher.toml
(nothing else is changed); apply_matches.py applies them together with the sure candidates.

--select-dirs: lists the manifest's prebuilt folders and every folder under src/vendor holding .a
files; toggle them by number, Enter to save. The choice goes to build/am_dirs.toml, which the
auto matcher uses instead of the manifest's list (delete the file to go back).
"""

import os
import sys
import tomllib
from pathlib import Path

ROOT = Path(os.path.abspath(__file__)).parents[2]
sys.path.insert(0, str(ROOT / "tools"))
sys.path.insert(0, str(Path(__file__).parent))
sys.dont_write_bytecode = True
from filetypes import manifest  # noqa: E402
from filetypes.toml import Hex, q, table  # noqa: E402


def ask(prompt):
    try:
        return input(prompt).strip()
    except EOFError:
        return "q"


def select_dirs(data, build):
    current = [ROOT / d for ds in manifest.prebuilt_dirs(data, ROOT).values() for d in ds]
    out = build / "am_dirs.toml"
    if out.exists():
        current = [ROOT / d for d in tomllib.load(open(out, "rb"))["dirs"]]
    found = sorted({p.parent for p in (ROOT / "src/vendor").rglob("*.a")} | set(current)) if (ROOT / "src/vendor").exists() else sorted(set(current))
    chosen = {d for d in found if d in current}
    while True:
        for i, d in enumerate(found, 1):
            n = len(list(d.glob("*.a")))
            print(f"  [{'x' if d in chosen else ' '}] {i:3}  {d.relative_to(ROOT)}  ({n} archives)")
        a = ask("toggle numbers (e.g. 1 3), Enter to save, q to quit without saving: ")
        if a == "q":
            return
        if not a:
            break
        for t in a.replace(",", " ").split():
            if t.isdigit() and 1 <= int(t) <= len(found):
                chosen ^= {found[int(t) - 1]}
    with open(out, "w", encoding="utf-8") as f:
        f.write("# Folders the auto matcher reads objects from (interactive_matcher.py --select-dirs).\n")
        f.write("dirs = [" + ", ".join(q(str(d.relative_to(ROOT))) for d in sorted(chosen)) + "]\n")
    print(f"wrote {out.relative_to(ROOT)} with {len(chosen)} folders")


def review(build):
    log = tomllib.load(open(build / "automatcher_log.toml", "rb"))
    path = build / "interactive_matcher.toml"
    decisions = tomllib.load(open(path, "rb")).get("decision", []) if path.exists() else []
    done = {(d["module"], d["addr"]) for d in decisions if d["action"] != "alternatives"}
    groups = {}
    for c in log.get("candidate", []):
        groups.setdefault((c["module"], c["addr"]), []).append(c)
    todo = []
    for k, g in groups.items():
        if k in done or any(c["band"] == "sure" for c in g):
            continue
        plaus = [c for c in g if c["band"] == "plausible"]
        if plaus:
            todo.append((k, plaus))
    print(f"{len(todo)} addresses to decide ({len(decisions)} decided before)")
    i = 0
    while i < len(todo):
        (mod, addr), plaus = todo[i]
        print(f"\n[{i + 1}/{len(todo)}] {mod}:0x{addr:08x}  now {plaus[0].get('rom') or '(no dsd symbol)'}  {plaus[0]['mode']}")
        for n, c in enumerate(plaus[:9], 1):
            obj = os.path.basename(c["objs"][0]) if c["objs"] else ""
            print(f"  {n}. {c['name']:<34} {obj}  ({c['why']})")
        a = ask("pick 1-9, r reject all, s skip, u undo, q quit: ")
        if a == "q":
            break
        if a == "u" and decisions:
            decisions.pop()
            i = max(i - 1, 0)
            continue
        if a == "s":
            i += 1
            continue
        if a == "r":
            decisions.append(dict(module=mod, addr=addr, action="reject"))
        elif a.isdigit() and 1 <= int(a) <= min(9, len(plaus)):
            c = plaus[int(a) - 1]
            decisions.append(dict(module=mod, addr=addr, key=c["key"], name=c["name"], action="pick"))
        else:
            print("  ?")
            continue
        i += 1
    with open(path, "w", encoding="utf-8") as f:
        f.write("# The interactive matcher's decisions; apply_matches.py applies them. Only the user's choices.\n")
        for d in decisions:
            table(f, "decision", {k: Hex(v) if k == "addr" else v for k, v in d.items()})
    print(f"saved {len(decisions)} decisions to {path.relative_to(ROOT)}")


def main():
    data = manifest.load(ROOT / "manifest.toml")
    build = ROOT / data["build"].get("dir", "build")
    build.mkdir(exist_ok=True)
    if "--select-dirs" in sys.argv:
        select_dirs(data, build)
    elif "--cli" in sys.argv:
        review(build)
    else:
        from interactive_matcher_tui import Matcher
        log = tomllib.load(open(build / "automatcher_log.toml", "rb"))
        path = build / "interactive_matcher.toml"
        decisions = tomllib.load(open(path, "rb")).get("decision", []) if path.exists() else []
        print(Matcher(ROOT, data, build, log, decisions).run() or "")


if __name__ == "__main__":
    main()
