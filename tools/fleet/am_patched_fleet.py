#!/usr/bin/env python3
"""Run am_patched.py (the matcher with proposed steps, in memory) over the fleet's game folders.

  python tools/fleet/am_patched_fleet.py <fleet folder> <out folder> <variants, e.g. DE> <steps, e.g. 1,2 or -> [--jobs 3] [slug ...]

Per game and variant: manifest.<variant>.toml is copied to manifest.toml (as fleet.py run does) and the
matcher is run; outputs <out>/<slug>.<variant>.am.json, .log.toml and .txt (stdout), the layout
fix_compare.py reads. Steps "-" runs the matcher as the file has it. The hash seed is left random.
Games run in parallel, a game's variants one after the other. Game folders without the manifest are skipped.
"""
import os, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PATCHED = Path(__file__).with_name("am_patched.py")


def one(game, out, variants, steps):
    msgs = []
    for v in variants:
        man = game / f"manifest.{v}.toml"
        if not man.exists() or not (game / "dsd-config").exists():
            msgs.append(f"{game.name} {v}: skipped (no manifest or no dsd-config)")
            continue
        shutil.copyfile(man, game / "manifest.toml")
        env = dict(os.environ, PYTHONUTF8="1", AM_STEPS="" if steps == "-" else steps)
        with open(out / f"{game.name}.{v}.txt", "w", encoding="utf-8") as f:
            code = subprocess.run([sys.executable, str(PATCHED), "run", "--json", "build/am.json"],
                                  cwd=game, stdout=f, stderr=subprocess.STDOUT, env=env).returncode
        if code == 0:
            shutil.copyfile(game / "build/am.json", out / f"{game.name}.{v}.am.json")
            shutil.copyfile(game / "build/automatcher_log.toml", out / f"{game.name}.{v}.log.toml")
        msgs.append(f"{game.name} {v}: {'ok' if code == 0 else f'FAILED {code}'}")
    return msgs


def main():
    a = sys.argv[1:]
    jobs = int(a.pop(a.index("--jobs") + 1)) if "--jobs" in a else 3
    a = [x for x in a if x != "--jobs"]
    fleet, out, variants, steps, slugs = Path(a[0]), Path(a[1]), a[2], a[3], a[4:]
    out.mkdir(parents=True, exist_ok=True)
    games = [d for d in sorted(fleet.iterdir()) if d.is_dir() and not d.name.startswith("_")
             and (not slugs or d.name in slugs)]
    with ThreadPoolExecutor(jobs) as ex:
        for msgs in ex.map(lambda gm: one(gm, out, variants, steps), games):
            for m in msgs:
                print(m, flush=True)


main()
