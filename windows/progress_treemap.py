"""progress_treemap.py - draw objdiff's progress report as a byte-weighted treemap (SVG) for the README.

    python windows/progress_treemap.py [report.json] [out.svg]

Defaults: build/report.json (`objdiff-cli report generate -o build\\report.json`) and docs/progress.svg.

One tile per function, its area its size in bytes, inside a tile per unit, inside a tile per group (the game's
main code, each overlay, ITCM, each library). The colour is the function's state:

- matched, named        objdiff finds the function byte-identical and its name is not a placeholder;
- matched, placeholder  byte-identical, but the name (or its class) still carries an address: func_02005a3c,
                        Unk_02006588::vf7, unk_..., FUN_..., sub_...;
- objdiff difference    objdiff's fuzzy match is below 100% (the ROM still builds byte-identical: `ninja check`).

Only code is drawn: objdiff counts no functions in data, and the DTCM units have none. The SVG has no background,
and a prefers-color-scheme rule picks the borders and text for GitHub's light or dark theme. Every tile big enough
to point at has a <title>, so the SVG opened on its own in a browser names the function under the pointer
(GitHub shows it as an <img>, which has no tooltips).
Standard library only.
"""

import html
import json
import re
import sys
from pathlib import Path

WIDTH = 1000.0
MAP_TOP = 58.0
MAP_HEIGHT = 560.0
LEGEND_HEIGHT = 30.0
GROUP_LABEL = 15.0
GROUP_GAP = 2.0
MIN_TIP = 3.0  # a function tile narrower or lower than this (px) gets no <title>

PLACEHOLDER = re.compile(r"(?i)(?:func|unk|fun|sub)_(?:ov\d+_)?[0-9a-f]{7,8}")
GROUP_NAMES = {
    "lib/NitroSDK": "NitroSDK",
    "lib/NitroSystem": "NitroSystem",
    "lib/MW": "CodeWarrior runtime",
    "lib/Lua": "Lua",
    "lib/zlib": "zlib",
    "lib/dlmalloc": "dlmalloc",
}
STATES = (
    ("named", "matched, named"),
    ("placeholder", "matched, placeholder name"),
    ("diff", "objdiff difference"),
)


def group_of(unit_name):
    parts = unit_name.split("/")
    if parts[0] == "src":
        m = re.match(r"unk_ov(\d+)_", parts[1])
        return f"Game code: overlay {int(m.group(1))}" if m else "Game code: main"
    if parts[0] == "itcm":
        return "ITCM"
    if parts[0] == "dtcm":
        return "DTCM"
    key = "/".join(parts[:2])
    return GROUP_NAMES.get(key, parts[1] if len(parts) > 1 else parts[0])


def state_of(func):
    if float(func.get("fuzzy_match_percent", 0.0)) < 100.0:
        return "diff"
    return "placeholder" if PLACEHOLDER.search(func["name"]) else "named"


def squarify(sizes, x, y, w, h):
    """Rectangles for sizes (descending, summing to w*h), Bruls/Huizing/van Wijk's squarified layout."""
    rects = []
    i = 0
    while i < len(sizes):
        short = min(w, h)
        if short <= 0:
            rects.extend((x, y, 0.0, 0.0) for _ in sizes[i:])
            break

        def worst(total, largest, smallest):
            return max(short * short * largest / (total * total), total * total / (short * short * smallest))

        j = i + 1
        total = sizes[i]
        while j < len(sizes):
            grown = total + sizes[j]
            if worst(grown, sizes[i], sizes[j]) > worst(total, sizes[i], sizes[j - 1]):
                break
            total = grown
            j += 1
        if w >= h:
            col = total / h
            yy = y
            for s in sizes[i:j]:
                rects.append((x, yy, col, s / col))
                yy += s / col
            x += col
            w -= col
        else:
            row = total / w
            xx = x
            for s in sizes[i:j]:
                rects.append((xx, y, s / row, row))
                xx += s / row
            y += row
            h -= row
        i = j
    return rects


def layout(items, x, y, w, h):
    """items: [(size, payload)]; returns [(payload, rect)] sorted largest first."""
    items = sorted((it for it in items if it[0] > 0), key=lambda it: -it[0])
    total = sum(s for s, _ in items)
    if not items or w <= 0 or h <= 0:
        return []
    scale = w * h / total
    rects = squarify([s * scale for s, _ in items], x, y, w, h)
    return [(p, r) for (_, p), r in zip(items, rects)]


def fmt_bytes(n):
    return f"{n / 1024:,.1f} KiB" if n >= 1024 else f"{n} B"


def main():
    report_path = Path(sys.argv[1] if len(sys.argv) > 1 else "build/report.json")
    out_path = Path(sys.argv[2] if len(sys.argv) > 2 else "docs/progress.svg")
    report = json.loads(report_path.read_text(encoding="utf-8"))

    groups = {}
    for unit in report["units"]:
        funcs = [f for f in unit.get("functions", []) if int(f["size"]) > 0]
        if funcs:
            groups.setdefault(group_of(unit["name"]), []).append((unit["name"], funcs))

    totals = {k: 0 for k, _ in STATES}
    game_total = game_named = 0
    for gname, units in groups.items():
        for _, funcs in units:
            for f in funcs:
                st, size = state_of(f), int(f["size"])
                totals[st] += size
                if gname.startswith("Game code"):
                    game_total += size
                    game_named += size if st == "named" else 0
    code_total = sum(totals.values())
    nfuncs = sum(len(fs) for units in groups.values() for _, fs in units)
    measures = report.get("measures", {})
    matched_pct = float(measures.get("matched_code_percent", 0.0))

    out = []
    a = out.append
    height = MAP_TOP + MAP_HEIGHT + LEGEND_HEIGHT
    a(f'<svg xmlns="http://www.w3.org/2000/svg" width="{WIDTH:.0f}" height="{height:.0f}" '
      f'viewBox="0 0 {WIDTH:.0f} {height:.0f}" font-family="-apple-system,BlinkMacSystemFont,Segoe UI,'
      f'Helvetica,Arial,sans-serif">')
    a("<style>"
      "rect{stroke:#ffffff;stroke-width:.35}"
      ".named{fill:#2da44e}.placeholder{fill:#9fd2ad}.diff{fill:#d4a72c}"
      ".unit{fill:none;stroke:#ffffff;stroke-width:.9}"
      ".group{fill:none;stroke:#57606a;stroke-width:1}"
      "text{fill:#1f2328}.dim{fill:#57606a}"
      "@media (prefers-color-scheme:dark){"
      "rect,.unit{stroke:#0d1117}.placeholder{fill:#2b5a3a}.named{fill:#3fb950}"
      ".group{stroke:#8b949e}text{fill:#e6edf3}.dim{fill:#8b949e}}"
      "</style>")
    a(f'<text x="0" y="20" font-size="17" font-weight="600">TrackMania DS: ARM9 code, one tile per function, '
      f'area = bytes</text>')
    a(f'<text x="0" y="42" font-size="13" class="dim">{code_total:,} bytes in {nfuncs:,} functions. '
      f'{matched_pct:.2f}% of code bytes match in objdiff; the ROM rebuilds byte-identical. '
      f'Game code named: {100.0 * game_named / game_total if game_total else 0.0:.1f}% of its bytes.</text>')

    group_items = [(sum(int(f["size"]) for _, fs in units for f in fs), g) for g, units in groups.items()]
    for gname, (gx, gy, gw, gh) in layout(group_items, 0.0, MAP_TOP, WIDTH, MAP_HEIGHT):
        units = groups[gname]
        gsize = sum(int(f["size"]) for _, fs in units for f in fs)
        gnamed = sum(int(f["size"]) for _, fs in units for f in fs if state_of(f) == "named")
        ix, iy = gx + GROUP_GAP / 2, gy + GROUP_GAP / 2
        iw, ih = gw - GROUP_GAP, gh - GROUP_GAP
        label = gh >= 3 * GROUP_LABEL and gw >= 60
        top = iy + (GROUP_LABEL if label else 0.0)
        unit_items = [(sum(int(f["size"]) for f in fs), (uname, fs)) for uname, fs in units]
        for (uname, fs), (ux, uy, uw, uh) in layout(unit_items, ix, top, iw, iy + ih - top):
            for f, (fx, fy, fw, fh) in layout([(int(f["size"]), f) for f in fs], ux, uy, uw, uh):
                st = state_of(f)
                rect = f'<rect x="{fx:.1f}" y="{fy:.1f}" width="{fw:.1f}" height="{fh:.1f}" class="{st}"'
                if fw < MIN_TIP or fh < MIN_TIP:  # too small to point at: no tooltip, half the file
                    a(rect + "/>")
                    continue
                diff = f', objdiff {float(f.get("fuzzy_match_percent", 0)):.2f}%' if st == "diff" else ""
                tip = html.escape(f'{f["name"]} ({uname}, {int(f["size"])} B{diff})')
                a(f"{rect}><title>{tip}</title></rect>")
            if uw * uh >= 40:
                a(f'<rect x="{ux:.1f}" y="{uy:.1f}" width="{uw:.1f}" height="{uh:.1f}" class="unit">'
                  f'<title>{html.escape(uname)}</title></rect>')
        a(f'<rect x="{ix:.1f}" y="{iy:.1f}" width="{iw:.1f}" height="{ih:.1f}" class="group"/>')
        if label:
            text = ""
            for t in (f"{gname} · {fmt_bytes(gsize)} · {100.0 * gnamed / gsize:.0f}% named",
                      f"{gname} · {100.0 * gnamed / gsize:.0f}% named", gname):
                if len(t) * 5.8 <= iw:
                    text = t
                    break
            if text:
                a(f'<text x="{ix + 3:.1f}" y="{iy + 11.5:.1f}" font-size="11" font-weight="600">'
                  f'{html.escape(text)}</text>')

    ly = MAP_TOP + MAP_HEIGHT + 20
    lx = 0.0
    for key, label in STATES:
        text = f"{label}: {fmt_bytes(totals[key])} ({100.0 * totals[key] / code_total:.1f}%)"
        a(f'<rect x="{lx:.1f}" y="{ly - 10:.1f}" width="12" height="12" class="{key}"/>')
        a(f'<text x="{lx + 17:.1f}" y="{ly:.1f}" font-size="12">{html.escape(text)}</text>')
        lx += 17 + len(text) * 6.6 + 22
    a("</svg>")

    out_path.parent.mkdir(parents=True, exist_ok=True)
    out_path.write_text("\n".join(out) + "\n", encoding="utf-8")
    print(f"{out_path}: {code_total:,} bytes, {nfuncs:,} functions, {out_path.stat().st_size:,} bytes of SVG")
    for key, label in STATES:
        print(f"  {label:28s} {totals[key]:>9,} bytes")


if __name__ == "__main__":
    main()
