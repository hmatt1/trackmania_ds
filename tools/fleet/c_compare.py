"""Variant C (or the one named last) against the others over a fleet run: totals, and every sure name it lacks.
Analysis only; not part of the fleet run.
usage: python tools/fleet/c_compare.py <fleet results dir of a run> <out tsv> [variants, the last is compared: ABC or ABCD]"""
import sys, tomllib, collections, pathlib, re

res = pathlib.Path(sys.argv[1])
VS = sys.argv[3] if len(sys.argv) > 3 else 'ABC'
T, OTHERS = VS[-1], VS[:-1]

def load(p):
    d = tomllib.load(open(p, 'rb'))
    return {(c['module'], c['addr']): c for c in d.get('candidate', [])}

def arch(c):
    o = (c.get('objs') or [''])[0]
    return re.sub(r'\(.*', '', o).split('/')[-1] or '-'

def is_fn(c): return c['band'] == 'sure' and c['mode'] != 'data' and c['why'] != 'known'

tot = collections.Counter(); lost = collections.Counter(); gained = collections.Counter(); rows = []
games = 0
for g in sorted(res.iterdir()):
    logs = {v: g / f'{v}1' / 'automatcher_log.toml' for v in VS}
    if not all(p.exists() for p in logs.values()): continue
    games += 1
    L = {v: load(p) for v, p in logs.items()}
    S = {v: {k: c for k, c in L[v].items() if is_fn(c)} for v in VS}
    for v in VS:
        tot[v] += len(S[v]); tot[v + '_hint_addr'] += len({k for k, c in L[v].items() if c['band'] == 'plausible'})
    for other in OTHERS:
        for k, c in S[other].items():
            cc = L[T].get(k)
            if k in S[T] and S[T][k]['name'] == c['name']: continue
            what = T + ' nothing' if cc is None else f"{T} {cc['band']} {'same name' if cc['name'] == c['name'] else 'other name: ' + cc['name']}"
            lost[(other, arch(c), c['why'], what.split(':')[0])] += 1
            rows.append((g.name, other, k[0], hex(k[1]), c['name'], c['why'], arch(c), what))
        for k, c in S[T].items():
            if k not in S[other] or S[other][k]['name'] != c['name']:
                gained[(other, arch(c), c['why'])] += 1
print(f'{games} games with all of {VS}; compared: {T}')
for v in VS: print(f"  {v}: sure function names {tot[v]}, hint addresses {tot[v + '_hint_addr']}")
for other in OTHERS:
    print(f'\nsure names of {other} that {T} lacks: {sum(n for k, n in lost.items() if k[0] == other)}')
    for k, n in lost.most_common():
        if k[0] == other: print(f'  {n:>5}  {k[1]:<28} {k[2]:<10} {k[3]}')
    print(f'sure names of {T} that {other} lacks: {sum(n for k, n in gained.items() if k[0] == other)}')
    for k, n in gained.most_common(8):
        if k[0] == other: print(f'  {n:>5}  {k[1]:<28} {k[2]}')
with open(sys.argv[2], 'w') as f:
    f.write('game\tvariant\tmodule\taddr\tname\twhy\tarchive\tin_compared\n')
    for r in rows: f.write('\t'.join(r) + '\n')
