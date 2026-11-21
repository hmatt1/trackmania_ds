#!/usr/bin/env python3
"""Run am_probe.py over the fleet's game folders.

  python tools/fleet/am_probe_fleet.py <fleet folder> <out folder> <variants, e.g. DE> [--jobs 3] [--seed 0] [slug ...]

Per game and variant: manifest.<variant>.toml is copied to manifest.toml (as fleet.py run does) and the
probe is run with PYTHONHASHSEED=<seed>; output <out>/<slug>.<variant>.json and .txt (the AM's stdout).
Games run in parallel, a game's variants one after the other. Game folders without the manifest are skipped.
"""
import os, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

PROBE = Path(__file__).with_name("am_probe.py")


def one(game, out, variants, seed):
    msgs = []
    for v in variants:
        man = game / f"manifest.{v}.toml"
        if not man.exists() or not (game / "dsd-config").exists():
            msgs.append(f"{game.name} {v}: skipped (no manifest or no dsd-config)")
            continue
        shutil.copyfile(man, game / "manifest.toml")
        env = dict(os.environ, PYTHONUTF8="1", PYTHONHASHSEED=seed)
        with open(out / f"{game.name}.{v}.txt", "w", encoding="utf-8") as f:
            code = subprocess.run([sys.executable, str(PROBE), str((out / f"{game.name}.{v}.json").resolve())],
                                  cwd=game, stdout=f, stderr=subprocess.STDOUT, env=env).returncode
        if code == 0:  # keep the AM's own outputs of this run next to the probe's
            shutil.copyfile(game / "build/am.json", out / f"{game.name}.{v}.am.json")
            shutil.copyfile(game / "build/automatcher_log.toml", out / f"{game.name}.{v}.log.toml")
        msgs.append(f"{game.name} {v}: {'ok' if code == 0 else f'FAILED {code}'}")
    return msgs


def main():
    a = sys.argv[1:]
    jobs = int(a.pop(a.index("--jobs") + 1)) if "--jobs" in a else 3
    seed = a.pop(a.index("--seed") + 1) if "--seed" in a else "0"
    a = [x for x in a if x not in ("--jobs", "--seed")]
    fleet, out, variants, slugs = Path(a[0]), Path(a[1]), a[2], a[3:]
    out.mkdir(parents=True, exist_ok=True)
    games = [d for d in sorted(fleet.iterdir()) if d.is_dir() and not d.name.startswith("_")
             and (not slugs or d.name in slugs)]
    with ThreadPoolExecutor(jobs) as ex:
        for msgs in ex.map(lambda gm: one(gm, out, variants, seed), games):
            for m in msgs:
                print(m, flush=True)


main()
