#!/usr/bin/env python3
"""Run the auto matcher several times on one game and variant, each with a fixed PYTHONHASHSEED, and
group the runs by result. Read-only over the matcher; writes only under the game folder's build/ (as
every AM run does) and the output folder.

  python tools/fleet/am_repeat.py <game folder> <variant> <out folder> [seeds, default 0-11] [KEY=VALUE ...]

Seeds are "0-11" or "3,7,random" ("random" leaves PYTHONHASHSEED unset, as the fleet driver does).
KEY=VALUE pairs are added to the AM's environment. Per seed the out folder gets am.<seed>.json,
log.<seed>.toml and stdout.<seed>.txt; groups.txt lists which seeds gave which result (the result is
the set of sure names plus the set of hints) and what differs between the groups.
"""
import json, os, shutil, subprocess, sys
from pathlib import Path


def main():
    game, variant, out = Path(sys.argv[1]), sys.argv[2], Path(sys.argv[3])
    rest = sys.argv[4:]
    extra = dict(a.split("=", 1) for a in rest if "=" in a)
    spec = next((a for a in rest if "=" not in a), "0-11")
    seeds = []
    for part in spec.split(","):
        if "-" in part:
            lo, hi = part.split("-")
            seeds += [str(n) for n in range(int(lo), int(hi) + 1)]
        else:
            seeds.append(part)
    out.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(game / f"manifest.{variant}.toml", game / "manifest.toml")
    results = {}
    for n, seed in enumerate(seeds):
        env = dict(os.environ, PYTHONUTF8="1", **extra)
        env.pop("PYTHONHASHSEED", None)
        tag = seed
        if seed == "random":
            tag = f"random{n}"
        else:
            env["PYTHONHASHSEED"] = seed
        with open(out / f"stdout.{tag}.txt", "w", encoding="utf-8") as f:
            code = subprocess.run([sys.executable, "tools/bootstrap/auto_matcher.py", "--json", "build/am.json"],
                                  cwd=game, stdout=f, stderr=subprocess.STDOUT, env=env).returncode
        if code:
            print(f"seed {tag}: AM failed with code {code}")
            continue
        shutil.copyfile(game / "build/am.json", out / f"am.{tag}.json")
        shutil.copyfile(game / "build/automatcher_log.toml", out / f"log.{tag}.toml")
        j = json.load(open(out / f"am.{tag}.json"))
        sure = frozenset((s[0], s[1], s[2], s[3]) for s in j["sure"])
        hints = frozenset((h[0], h[1], k) for h in j["hints"] for k in h[2])
        results.setdefault((sure, hints), []).append(tag)
    groups = sorted(results.items(), key=lambda kv: -len(kv[1]))
    lines = [f"{game.name} variant {variant}: {len(seeds)} runs, {len(groups)} distinct results"]
    base_sure, base_hints = groups[0][0]
    for i, ((sure, hints), tags) in enumerate(groups):
        lines.append(f"group {i}: {len(tags)} runs, {len(sure)} sure, {len(hints)} hints; seeds {' '.join(tags)}")
        if i:
            for label, a, b in (("sure", base_sure, sure), ("hint", base_hints, hints)):
                for x in sorted(a - b):
                    lines.append(f"    group 0 only, {label}: {x[0]} {x[1]:#010x} {' '.join(x[2:])}")
                for x in sorted(b - a):
                    lines.append(f"    group {i} only, {label}: {x[0]} {x[1]:#010x} {' '.join(x[2:])}")
    (out / "groups.txt").write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))


main()
