"""Per game: which CodeWarrior archives the B run's sure names come from, and the A/B difference.
Analysis only; not part of the fleet run.
usage: python tools/fleet/mw_archives.py <fleet results dir of a run> <out tsv>"""
import sys, tomllib, collections, pathlib, re

res = pathlib.Path(sys.argv[1])
NL = ['MSL_C_NITRO_Ai_LE.a', 'MSL_CPP_NITRO_Ai_LE.a', 'MSL_Extras_NITRO_Ai_LE.a', 'NITRO_Runtime_Ai_LE.a', 'FP_fastI_v5t_LE.a']

def arch(c):
    o = (c.get('objs') or [''])[0]
    return re.sub(r'\(.*', '', o).split('/')[-1] if 'CW for NINTENDO' in o else None

def load(p):
    d = tomllib.load(open(p, 'rb'))
    return {(c['module'], c['addr']): c for c in d.get('candidate', []) if c['band'] == 'sure'}

rows = []
allarch = collections.Counter()
for g in sorted(res.iterdir()):
    a, b = g / 'A1' / 'automatcher_log.toml', g / 'B1' / 'automatcher_log.toml'
    if not (a.exists() and b.exists()): continue
    A, B = load(a), load(b)
    mwA = sum(1 for c in A.values() if arch(c)); mwB = collections.Counter(arch(c) for c in B.values() if arch(c))
    bonly = collections.Counter(arch(B[k]) or 'non-MW' for k in set(B) - set(A))
    aonly = collections.Counter(arch(A[k]) or 'non-MW' for k in set(A) - set(B))
    allarch.update(mwB)
    rows.append((g.name, mwA, sum(mwB.values()), sum(bonly.values()), sum(aonly.values()),
                 ', '.join(f'{(k or "").replace("_LE.a","")}={n}' for k, n in mwB.most_common()),
                 ', '.join(f'{(k or "").replace("_LE.a","")}={n}' for k, n in bonly.most_common()),
                 ', '.join(f'{(k or "").replace("_LE.a","")}={n}' for k, n in aonly.most_common())))

with open(sys.argv[2], 'w') as f:
    f.write('game\tmw_sure_A\tmw_sure_B\tB_only\tA_only\tB_mw_by_archive\tB_only_by_archive\tA_only_by_archive\n')
    for r in rows: f.write('\t'.join(map(str, r)) + '\n')

print('B sure names per CW archive over the fleet:')
for k, n in allarch.most_common(): print(f'  {n:>6} {k}{"   (in NITRO_link)" if k in NL else ""}')
print()
for r in sorted(rows, key=lambda r: -(r[3])) [:12]:
    print(f'{r[0][:40]:<40} mwA={r[1]:<4} mwB={r[2]:<4} Bonly={r[3]:<4} Aonly={r[4]:<4} | Bonly: {r[6]}')
