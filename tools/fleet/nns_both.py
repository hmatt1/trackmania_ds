#!/usr/bin/env python3
"""Experiment "Eb": variant E with BOTH builds (ARM and Thumb) of each chosen NitroSystem library.

  python tools/fleet/nns_both.py <game folder> <nitrosystem_slim> <run results folder>

Reads <run results>/<slug>/nns_selection_E.json. For each library E loads, copies libnnsX.a and
libnnsX.thumb.a of the chosen release to <game>/src/vendor/nns_Eb/ and writes manifest.Eb.toml (manifest.E.toml
reading that folder). The release stays E's choice; only the build is no longer chosen. Not part of the
fleet driver. The AM treats libX.a and libX.thumb.a as one archive family (as it does for the NitroSDK,
whose folder holds both), so the same function in both builds is one name, not two candidates.
"""
import json, shutil, sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).parent))
import select_mw as S


def main():
    game, slim, run = Path(sys.argv[1]), Path(sys.argv[2]), Path(sys.argv[3])
    sel = json.loads((run / game.name / "nns_selection_E.json").read_text())
    roots = S.NNS_KIT["roots"](slim)
    dst = game / "src" / "vendor" / "nns_Eb"
    dst.mkdir(parents=True, exist_ok=True)
    for old in dst.glob("*.a"):
        old.unlink()
    got = []
    for fam, s in sel.items():
        if not s.get("archive"):
            continue
        for name in (f"libnns{fam}.a", f"libnns{fam}.thumb.a"):
            shutil.copy2(roots[s["release"]] / name, dst / name)
            got.append(f"{s['release']}/{name}")
    text = (game / "manifest.E.toml").read_text(encoding="utf-8")
    assert text.count('"src/vendor/nns_E"') == 1
    text = text.replace('"src/vendor/nns_E"', '"src/vendor/nns_Eb"')
    text = "# Experiment Eb (tools/fleet/nns_both.py): variant E with both builds of each NitroSystem library.\n" + text
    (game / "manifest.Eb.toml").write_text(text, encoding="utf-8", newline="\n")
    print(f"{game.name}: {len(got)} archives in src/vendor/nns_Eb; manifest.Eb.toml written")


main()
