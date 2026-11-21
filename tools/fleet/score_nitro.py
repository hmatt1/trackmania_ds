"""Score GTA CW (E) AM logs (A and B) against nitro's config/gtactw_eu symbols, restricted to
functions whose nitro name is a function defined in one of the libraries the B manifest reads.
A name `x_<8 hex digits>` in nitro counts as `x` (nitro's way of telling apart static functions).
Any two logs can be given; the output calls the first "A" and the second "B" whatever they are.
Analysis only; not part of the fleet run. Outputs gta_missed_lib.tsv and gta_not_same.tsv.
The library function names come from manifest.B.toml, or from the manifest named last (manifest.E.toml adds NitroSystem).
usage: python tools/fleet/score_nitro.py <bootstrapper> <game folder> <nitro arm9 cfg> <log A> <log B> <out dir> [manifest]"""
import re, sys, tomllib, collections, pathlib, os

boot, game, cfg = map(pathlib.Path, sys.argv[1:4])
logA, logB, out = sys.argv[4], sys.argv[5], pathlib.Path(sys.argv[6])
sys.path.insert(0, str(boot / 'tools'))
from filetypes import elf

AUTO = re.compile(r'^(func|data)_(ov\d+_)?[0-9a-fA-F]{8}$')
SUFFIX = re.compile(r'_[0-9a-f]{8}$')
LINE = re.compile(r'^(\S+) kind:(\w+)(?:\(([^)]*)\))? addr:0x([0-9a-fA-F]+)')

def module_of(p):
    rel = p.relative_to(cfg).parts
    return 'main' if len(rel) == 1 else rel[1] if rel[0] == 'overlays' else rel[0]

gt = {}
for p in cfg.rglob('symbols.txt'):
    for line in p.read_text().splitlines():
        x = LINE.match(line)
        if x and x.group(2) == 'function':
            gt[(module_of(p), int(x.group(4), 16) & ~1)] = (x.group(1), x.group(3) or '')

# library function names: name -> {lib: set(archive basenames)}
man = tomllib.load(open(game / (sys.argv[7] if len(sys.argv) > 7 else 'manifest.B.toml'), 'rb'))
libfn = collections.defaultdict(lambda: collections.defaultdict(set))
for lib, ent in man['lib'].items():
    for d in ent.get('prebuilt', []):
        for f in sorted((game / d).iterdir()):
            if f.suffix in ('.a', '.o'):
                for obj in elf.read_objects(f):
                    for s in obj.functions():
                        libfn[s.name][lib].add(os.path.basename(obj.archive or obj.member))

def norm(n): return SUFFIX.sub('', n)

gt_lib = {k: v for k, v in gt.items() if not AUTO.match(v[0]) and norm(v[0]) in libfn}
print(f'nitro functions: {len(gt)}; named as a library function: {len(gt_lib)}')

def load(log):
    d = tomllib.load(open(log, 'rb'))
    return {(c['module'], c['addr'] & ~1): c for c in d.get('candidate', [])}
A, B = load(logA), load(logB)

def libs_of(name): return '+'.join(sorted(libfn[norm(name)])) or '-'

# Recall, per library, over gt_lib
tab = collections.defaultdict(collections.Counter)
miss_rows = []
for k, (name, attrs) in sorted(gt_lib.items()):
    lib = libs_of(name)
    for tag, C in (('A', A), ('B', B)):
        c = C.get(k)
        if c is None: st = 'missing'
        elif norm(c['name']) == norm(name): st = f"ok_{c['band']}"
        else: st = f"wrong_{c['band']}"
        tab[(lib, tag)][st] += 1
    a = A.get(k, {}).get('name', ''); b = B.get(k, {}).get('name', '')
    if norm(a) != norm(name) or norm(b) != norm(name):
        arch = ';'.join(sorted(x for s in libfn[norm(name)].values() for x in s))
        miss_rows.append((k[0], hex(k[1]), name, attrs, lib, arch, a, b))

print('\nrecall of nitro library-named functions (per library, A / B):')
for lib in sorted({l for l, _ in tab}):
    for tag in 'AB':
        t = tab[(lib, tag)]; n = sum(t.values())
        print(f'  {lib:<28} {tag}  n={n:<6} ' + '  '.join(f'{s}={t[s]}' for s in sorted(t)))

# Precision: every AM candidate against nitro
def prec(tag, C):
    r = collections.Counter(); rows = []
    for k, c in sorted(C.items()):
        g = gt.get(k)
        if g is None: st = 'nitro_no_function'
        elif AUTO.match(g[0]): st = 'nitro_unnamed'
        elif norm(g[0]) == norm(c['name']): st = 'same'
        else: st = 'different'
        r[(c['band'], st)] += 1
        if st != 'same':
            rows.append((tag, st, c['band'], k[0], hex(k[1]), c['name'], g[0] if g else '', c['why'],
                         ';'.join(c.get('objs') or [])))
    print(f'\nprecision {tag}: ' + ', '.join(f'{b}/{s}={n}' for (b, s), n in sorted(r.items())))
    return rows
rows = prec('A', A) + prec('B', B)

# A vs B
both = set(A) & set(B)
diff = [k for k in both if A[k]['name'] != B[k]['name']]
print(f'\nA only: {len(set(A) - set(B))}, B only: {len(set(B) - set(A))}, both: {len(both)}, different name: {len(diff)}')
for k in diff:
    print('  ', k[0], hex(k[1]), 'A=', A[k]['name'], A[k]['band'], A[k]['objs'], '| B=', B[k]['name'], B[k]['band'], B[k]['objs'], '| nitro=', gt.get(k))

# B-only: where from (archive) and is nitro agreeing
bo = collections.Counter(); ao = collections.Counter()
for k in set(B) - set(A):
    c = B[k]; g = gt.get(k, ('',))[0]
    arch = re.sub(r'\(.*', '', (c.get('objs') or [''])[0]).split('/')[-1]
    bo[(arch, 'same' if g and norm(g) == norm(c['name']) else 'nitro_unnamed' if AUTO.match(g or 'x') else 'other')] += 1
for k in set(A) - set(B):
    c = A[k]; g = gt.get(k, ('',))[0]
    arch = re.sub(r'\(.*', '', (c.get('objs') or [''])[0]).split('/')[-1]
    ao[(arch, 'same' if g and norm(g) == norm(c['name']) else 'nitro_unnamed' if AUTO.match(g or 'x') else 'other')] += 1
print('\nB-only names by archive and nitro verdict:'); [print('  ', n, k) for k, n in bo.most_common()]
print('A-only names by archive and nitro verdict:'); [print('  ', n, k) for k, n in ao.most_common()]

out.mkdir(parents=True, exist_ok=True)
with open(out / 'gta_missed_lib.tsv', 'w') as f:
    f.write('module\taddr\tnitro_name\tattrs\tlib\tarchives\tA\tB\n')
    for r in miss_rows: f.write('\t'.join(r) + '\n')
with open(out / 'gta_not_same.tsv', 'w') as f:
    f.write('variant\tstatus\tband\tmodule\taddr\tam_name\tnitro_name\twhy\tobjs\n')
    for r in rows: f.write('\t'.join(r) + '\n')
