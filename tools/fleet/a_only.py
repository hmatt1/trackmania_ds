"""What the B run has at the addresses only the A run names (sure band), grouped by archive and rule.
Analysis only; not part of the fleet run.
usage: python tools/fleet/a_only.py <fleet results dir of a run>"""
import sys, tomllib, collections, pathlib, re

res = pathlib.Path(sys.argv[1])
def arch(c):
    o = (c.get('objs') or [''])[0]
    return re.sub(r'\(.*', '', o).split('/')[-1] if o else '-'
def load(p):
    d = tomllib.load(open(p, 'rb'))
    return {(c['module'], c['addr']): c for c in d.get('candidate', [])}, d
tot = collections.Counter(); ex = collections.defaultdict(list)
hints = collections.Counter()
for g in sorted(res.iterdir()):
    a, b = g / 'A1' / 'automatcher_log.toml', g / 'B1' / 'automatcher_log.toml'
    if not (a.exists() and b.exists()): continue
    A, _ = load(a); B, _ = load(b)
    for k, c in A.items():
        if c['band'] != 'sure': continue
        cb = B.get(k)
        st = 'B: nothing' if cb is None else f"B: {cb['band']} {'same' if cb['name'] == c['name'] else 'other'}"
        if cb is not None and cb['band'] == 'sure': continue
        key = (arch(c), c['why'], st); tot[key] += 1
        if len(ex[key]) < 3: ex[key].append((g.name[:30], c['name'], cb['name'] if cb else ''))
for k, n in tot.most_common(25):
    print(f'{n:>5} {k}  e.g. {ex[k][:2]}')
print('total', sum(tot.values()))
