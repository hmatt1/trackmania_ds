#!/usr/bin/env python3
"""Deduction-only matcher: no points, no scores. Run in a game dir.

Facts are "library symbol K is at module M, address A". Rules:
  seed      a ROM function whose normalized code equals one library function and nothing else, and that
            library function's code occurs at no other ROM function (identical-code groups are no seeds)
  call      a sure function's call relocation names what the linker put at the call's target
  pointer   a sure function's pool word with a relocation names the function or data at that address
  tu        an object is linked in one piece, in file order: its sure functions must lie in a window no
            longer than its code, in index order (the longest run is kept; names in only some of the longest
            runs are dropped and become hints)
  gap_zip   between two sure functions of one object, its functions in between follow in order, each there or
            stripped, matching exactly in bytes, closing at the second; decided where every way agrees, the rest
            are hints
  lone seed a seed is held back until something confirms the place: a partner of its object at a distance the
            layout allows, its archive's run around it, or a sure function calling or pointing to it
  archive   an archive's pulled members lie together in member order: a place between two sure functions of
            one archive (members lo..hi, gap no larger than their code) is code of those members
  eliminate for an undecided ROM function, the library functions whose code matches exactly there are struck
            when placed elsewhere in the module, when outside the span their object's sure functions leave
            (one-sided bounds may strike, never place), when another object's sure functions enclose the
            place, or (provisional) when relocations/constants disagree; one left, and the place proven
            library code (enclosed by one object's sure functions, or linked to by a sure function): it is it
  conflict  one address with two names, or one name at two addresses: where the bytes at the place are those of
            one of the two names only, that name stays or wins. Otherwise the new claim is refused and the old
            fact dropped unless it is a seed; both claims become hints. A held-back seed whose place or name
            another claim holds stays held back (in the JSON's held_back) instead of being thrown away
Every sure name carries an evidence level (confirmed, bytes, derived: see evidence()); no rule reads it.
Prints a summary; writes build/automatcher_log.toml for apply_matches.py (and later the interactive matcher):
  [[candidate]]  band "sure": a fact (or known code); band "plausible": a hint, one per name an undecided
                 address could have (gap_zip ways, conflicts, ties). why = the rule.
  [[placement]]  per object and module: the address range of its sure functions (for delinks.txt).
--json OUT also dumps everything (sure, dropped, held back, known, hints, data conflicts) for debugging."""
import bisect, collections, hashlib, json, os, struct, sys, time, zlib
from pathlib import Path
T_START = time.time()

# Slack and limits. Each is an assumption, not a proof; measured on the fleet (2026-11-14): halving SLACK or
# SECTION_SLACK loses names, doubling changes a few either way; ZIP_MAX_GAP and KNOWN_MAX_SPAN barely matter.
SLACK = 4               # per function: alignment in the ROM may differ slightly from the object's layout
SECTION_SLACK = 64      # bytes between sections/objects: alignment and padding the linker may insert
ZIP_MAX_GAP = 0x4000    # gap_zip skips two anchors further apart than this (a cost cap)
KNOWN_MIN_HITS, KNOWN_MAX_SPAN = 4, 0x2000  # a known-code group: this many hits within this span
KNOWN_LIB_MIN = 30      # functions of the library copy matching in the group's span (46-48 seen; edited copy 13-19)
ROUND_CAP = 30          # deduction rounds; the fleet needs at most 7
sys.setrecursionlimit(20000)
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import ds_lib as am
from filetypes import elf, manifest  # noqa: E402
from filetypes.toml import Hex, table  # noqa: E402

data = manifest.load(am.ROOT / "manifest.toml")
mods = am.load_modules(data)
lib = am.Library([d for ds in manifest.prebuilt_dirs(data, am.ROOT).values() for d in ds])
M = {m.name: m for m in mods}
mt = am.Modules(mods)  # module_of and is_bl

# Known code: functions games compile from SDK demo source, so no SDK library holds them. Each is
# (name, size, masked word offsets, SHA-1 of the bytes with those words zeroed). Listed in source order,
# which is also their ROM order; equal hashes (only the masked call targets differ) are named by it.
# WH, the wireless helper (build/demos/wireless_shared/wh/wh.c): from SDK 3.1 wh.c, mwcc 2.0 sp1p5
# (src/vendor/WH-NitroSDK-3_1-20060511-atc). Same bytes in every NitroSDK 2.0-4.2 build and in DWC's
# copy; found in 50 of 182 retail ROMs (SDK 3.1-5.5). WH_StateInEndChild differs in TwlSDK 5.x.
# Trust a group only with KNOWN_MIN_HITS distinct addresses in one module within KNOWN_MAX_SPAN bytes.
KNOWN_CODE = {"WH": [
    ("WH_StateOutSetParentWEPKey", 0x38, (0x10, 0x18, 0x20, 0x30), "50776b97577c13c7d5617b7dcbf51b96ca6967d2"),
    ("WH_StateInEndParentMP", 0x30, (0x8, 0x10, 0x20, 0x2c), "216da7b58f1494883a67b77ab304fce2dff5bfa1"),
    ("WH_StateInEndChildMP", 0x30, (0x8, 0x10, 0x20, 0x2c), "216da7b58f1494883a67b77ab304fce2dff5bfa1"),
    ("WH_StateOutEndChildMP", 0x34, (0x10, 0x14, 0x1c, 0x2c), "4b68d2e9ea3bf8332677bba948615b91b4e7ad4a"),
    ("WH_StateInEndChild", 0x38, (0x8, 0x14, 0x24, 0x28, 0x34), "5d684ac2d8d16a96a8ed847871d85377e264c570"),
    ("WH_StateInReset", 0x30, (0x8, 0x10, 0x20, 0x2c), "216da7b58f1494883a67b77ab304fce2dff5bfa1"),
]}


def thunk_target(m, a):
    """(target, mode) when a linker thunk starts at a, else None. Both forms are 12 bytes:
      Thumb->ARM: 4778 46c0 (bx pc; nop), e51ff004 (ldr pc, [pc, #-4]), .word target
      ARM->Thumb: e59fc000 (ldr ip, [pc]), e12fff1c (bx ip), .word target|1"""
    off = a - m.base
    if off < 0 or off + 12 > len(m.code) or a & 3:
        return None
    w0, w1, w2 = struct.unpack_from("<III", m.code, off)
    if w0 == 0x46C04778 and w1 == 0xE51FF004:
        return w2 & ~3, "arm"
    if w0 == 0xE59FC000 and w1 == 0xE12FFF1C:
        return w2 & ~1, "thumb" if w2 & 1 else "arm"
    return None


def thunk(m, a):
    return thunk_target(m, a) is not None


def exact_at(mn, a, key):
    """The bytes at a are key's own code: a call there names it, even when it looks like a thunk (ARM PXI_Init is
    ldr ip, [pc]; bx ip; .word PXI_InitFifo: a tail call, byte for byte a thunk)."""
    m = M[mn]
    return any(rom_body(m, a, f.mode, len(f.code)) == selfmask(f.mode, f.body) for f in lib.by_key.get(key, ()))


def resolve(tm, t, key):
    """(module, address, mode or None) a call or pointer naming key that lands on t really reaches: through a thunk
    to its target, unless the target is not key's code and t itself is (a tail-call function shaped like a thunk)."""
    vt = thunk_target(M[tm], t)
    if not vt:
        return tm, t, None
    tm2 = mt.module_of(vt[0], tm)
    if tm2 and exact_at(tm2, vt[0], key):
        return tm2, vt[0], vt[1]
    if exact_at(tm, t, key):
        return tm, t, None
    return (tm2, vt[0], vt[1]) if tm2 else (None, None, None)


def selfmask(mode, body):
    """Mask a call to the function's own start (recursion): the library has a relocation there, the ROM a
    resolved offset that points inside the function, which normalize() keeps. Applied to both sides."""
    buf = bytearray(body)
    if mode == "thumb":
        for i in range(0, len(buf) - 3, 2):
            t = am.thumb_bl(buf, i)
            if t and t[0] == 0:
                hi, lo = struct.unpack_from("<HH", buf, i)
                buf[i:i + 4] = struct.pack("<HH", hi & 0xF800, 0xF800)
    else:
        for i in range(0, len(buf) - 3, 4):
            w = struct.unpack_from("<I", buf, i)[0]
            if (w & 0x0F000000) == 0x0B000000 or (w >> 25) == 0x7D:  # bl (any condition), blx
                t = i + 8 + ((((w & 0xFFFFFF) ^ 0x800000) - 0x800000) * 4) + ((w >> 23) & 2 if (w >> 25) == 0x7D else 0)
                if t == 0:
                    buf[i:i + 3] = b"\0\0\0"
                    if buf[i + 3] in am.ARM_CALLS:
                        buf[i + 3] = 0xEB
    return bytes(buf)


def rom_body(m, addr, mode, size):
    code = m.code[addr - m.base:addr - m.base + size]
    if len(code) != size:
        return None
    refs = am.thumb_pool_refs(code, addr & 3) if mode == "thumb" else am.arm_pool_refs(code)
    return selfmask(mode, am.normalize(mode, code, (), refs))


# --- archives: a game links an archive's pulled members together, in member order ---------------
def arch_base(label):
    """libos.thumb.a(os_thread.o), libos_TS100.a(...) -> libos; crt0.o -> crt0.o (its own span)"""
    a = os.path.basename(label.split("(")[0])
    for s in (".thumb", ".CALLTRACE", ".FUNCTIONCOST"):
        a = a.replace(s, "")
    if "_TS" in a:
        a = a[:a.index("_TS")] + ".a"
    return a


member_idx, member_size = {}, {}  # (base, member) -> index; (base, member, group) -> largest code size
_by_file = collections.defaultdict(list)
for o in lib.objs:
    f = o.label.split("(")[0]
    if o.member not in _by_file[f]:
        _by_file[f].append(o.member)
for f, members in sorted(_by_file.items(), key=lambda kv: -len(kv[1])):  # the build with most members numbers them
    for i, mem in enumerate(members):
        member_idx.setdefault((arch_base(f), mem), i)
for (lab, grp), n in lib.group_size.items():
    k = (arch_base(lab), lib.obj[lab].member, grp)
    member_size[k] = max(member_size.get(k, 0), n)


def arch_of(label):
    return arch_base(label), member_idx.get((arch_base(label), lib.obj[label].member), 0)


LIB_DIRS = [(name, os.path.abspath(d)) for name, ds in manifest.prebuilt_dirs(data, am.ROOT).items() for d in ds]


def lib_key(label):
    """The manifest's [lib.<name>] whose prebuilt folder holds the object (or archive) of label."""
    path = os.path.abspath(label.split("(")[0])
    return next((name for name, d in LIB_DIRS if os.path.dirname(path) == d), "?")


def rel(path):
    """A path as the log stores it: relative to the project root when inside it, with / on every system."""
    if not path:
        return path
    p, paren, member = path.partition("(")
    r = os.path.relpath(p, am.ROOT)
    return Path(p if r.startswith("..") else r).as_posix() + paren + member


# --- seeds -------------------------------------------------------------------------------------
log = collections.Counter()
rom_index = collections.defaultdict(list)  # (mode, size, body) -> [(module, addr)]
for m in mods:
    if m.kind == "dtcm":
        continue
    for addr, name, mode, size in m.funcs:
        code = m.code[addr - m.base:addr - m.base + size]
        if len(code) != size or code in (am.BX_LR, am.THUMB_BX_LR):
            continue
        rom_index[(mode, size, rom_body(m, addr, mode, size))].append((m.name, addr))
lib_index = collections.defaultdict(set)  # (mode, size, body) -> {key}
lib_by = collections.defaultdict(list)
for f in lib.funcs:
    k = (f.mode, len(f.code), selfmask(f.mode, f.body))
    lib_index[k].add(f.key)
    lib_by[(k, f.key)].append(f)

# --- known code (KNOWN_CODE): find each group; a game's own copy is named here and kept out of every rule ---
KNOWN_OBJ = {"WH": "dwc_mov_wh.o"}  # the library object that holds a copy of the group
known = {}  # (module, addr) -> name: known code of a game's own copy
banned = []  # (module, lo, hi, keys): a game's copy of the object that holds keys; no rule names them there


def is_banned(place, key):
    return any(place[0] == mn and lo <= place[1] <= hi and key in ks for mn, lo, hi, ks in banned)

for group, entries in KNOWN_CODE.items():
    obj_keys = {f.key for f in lib.funcs if f.obj.member == KNOWN_OBJ[group]}
    for m in mods:
        hits = []
        for addr, _, mode, size in m.funcs:
            for name, n, masks, sha in entries:
                if size != n:
                    continue
                code = bytearray(m.code[addr - m.base:addr - m.base + n])
                for o in masks:
                    code[o:o + 4] = b"\0\0\0\0"
                if hashlib.sha1(code).hexdigest() == sha:
                    hits.append((addr, name))
        addrs = sorted({a for a, _ in hits})
        if len(addrs) < KNOWN_MIN_HITS or addrs[-1] - addrs[0] > KNOWN_MAX_SPAN:
            continue
        lo, hi = addrs[0] - KNOWN_MAX_SPAN, addrs[-1] + KNOWN_MAX_SPAN
        lib_hits = {key for k, keys in lib_index.items() for key in keys & obj_keys
                    for mn, a in rom_index.get(k, ()) if mn == m.name and lo <= a <= hi}
        if len(lib_hits) >= KNOWN_LIB_MIN:
            log[f"known {group}: library copy in {m.name} ({len(lib_hits)} functions match)"] += 1
            continue
        # equal hashes: named by source order, which is also ROM order
        order = {name: i for i, (name, *_ ) in enumerate(entries)}
        seen = set()
        for a, name in sorted(hits, key=lambda h: (h[0], order[h[1]])):
            if a not in seen and name not in known.values():
                known[(m.name, a)] = name
                seen.add(a)
        banned.append((m.name, lo, hi, obj_keys))
        log[f"known {group}: game copy in {m.name} ({len(lib_hits)} library functions match; kept out)"] += 1
for k in list(rom_index):  # the copy's own functions are no seeds or candidates for the object's names
    rom_index[k] = [p for p in rom_index[k] if not any(is_banned(p, key) for key in lib_index.get(k, ()))]

cands = collections.defaultdict(set)  # (key, mode) -> {(module, addr)}: exact code matches that are no seed
facts = {}  # (module, addr) -> dict(key, mode, size, why, src, label)
facts_by_key = collections.defaultdict(set)
data_facts = collections.defaultdict(set)  # data key -> {(module, addr, source)}
seed_n = 0
for k, keys in lib_index.items():
    allp = rom_index.get(k, [])
    for key in keys:
        g0 = lib_by[(k, key)][0].group
        for mn, a in allp:
            if (g0 == ".itcm") == (M[mn].kind == "itcm"):
                cands[(key, k[0])].add((mn, a))
    if len(keys) != 1:
        log["identical-code groups (no seed)"] += 1
        continue
    places = rom_index.get(k, [])
    key = next(iter(keys))
    fs = [f for f in lib_by[(k, key)]]
    places = [(mn, a) for mn, a in places if (fs[0].group == ".itcm") == (M[mn].kind == "itcm")]
    if len(places) != 1:
        if len(places) > 1:
            log["code at several ROM places (no seed)"] += 1
        continue
    mn, a = places[0]
    if (mn, a) in facts:  # two library keys claim one ROM function: cannot happen with unique bodies
        continue
    facts[(mn, a)] = dict(key=key, mode=k[0], size=k[1], why="seed", src=(), label=fs[0].obj.label)
    facts_by_key[key].add((mn, a))
    seed_n += 1

dropped = collections.Counter()
for key, places in list(facts_by_key.items()):  # one name as a seed at two places: neither can be trusted
    if len(places) > 1:
        for pl in list(places):
            facts.pop(pl)
            log["seeds dropped: the same name at two places"] += 1
        facts_by_key[key].clear()
# (place, key) once dropped: never deduced again. The value records the grounds, to measure whether refusals
# outlive them (nothing is lifted): (kind, pairs, why, reason); "while": stands while every (place, key) pair
# is a fact; "until": stands until one is (a fallen source); pairs None: no grounds recorded.
refused = {}
dropped_list = []
blocked = collections.Counter()  # (place, key) -> claims add() turned away because the pair was refused


def pairs(places):
    """The (place, key) of each place that is a fact, or None."""
    ps = frozenset((p, facts[p]["key"]) for p in places if p in facts)
    return ps or None


def drop(place, reason, grounds=("while", None)):
    f = facts.pop(place, None)
    if f:
        if grounds[0] != "until":  # a fallen source is no contradiction: another rule may derive it again
            refused[(place, f["key"])] = (*grounds, f["why"], reason, f)
        facts_by_key[f["key"]].discard(place)
        dropped[(f["why"], reason)] += 1
        dropped_list.append((place, f["key"], f["why"], reason))
        # everything derived from it falls too
        for p, g in list(facts.items()):
            if place in g["src"]:
                drop(p, "its source fell", ("until", frozenset({(place, f["key"])})))


def variant(key, mode, near=None):
    """A build of key: the one in near's archive when there is one (libos.a vs libos.thumb.a), else the first."""
    fs = [f for f in lib.by_key.get(key, ()) if f.mode == mode]
    if near:
        fs = [f for f in fs if f.obj.label.split("(")[0] == near.split("(")[0]] or fs
    return fs[0] if fs else None


def build(fct):
    """The build whose bytes a fact matched."""
    return lib.by_label_key.get((fct["label"], fct["key"])) or variant(fct["key"], fct["mode"])


def add(place, key, mode, why, src, f=None, near=None):
    """A derived fact. A conflict refuses the new claim and drops the old fact unless it is a seed: neither side
    wins by running later. True when anything changed."""
    if (place, key) in refused:
        blocked[(place, key)] += 1
        return False
    if key not in lib.by_key or place in known or is_banned(place, key) \
            or (special(key) and not exact_at(place[0], place[1], key)):
        return False
    f = f or variant(key, mode, near)
    if f is None:
        return False
    old = facts.get(place)
    if old and old["key"] == key:
        return False
    # Where the bytes support one of two conflicting names only, they decide (a seed stands as before).
    if old and old["why"] != "seed":
        eo, en = exact_at(place[0], place[1], old["key"]), exact_at(place[0], place[1], key)
        if eo and not en:  # the bytes here are the old name's: the fact stays
            refused[(place, key)] = ("while", frozenset({(place, old["key"])}), why,
                                     "the bytes at the address are another name's", None)
            dropped[(why, "refused: the address has another name and that name's bytes")] += 1
            return True
        if en and not eo:  # the bytes here are the new name's: the old fact goes
            drop(place, "the bytes at the address are " + key + "'s", ("while", pairs(src)))
            if not all(s in facts for s in src):
                return True
            old = None
    other = None if old else next(iter(facts_by_key[key]), None)
    if other is not None and facts[other]["why"] != "seed":
        eo, en = exact_at(other[0], other[1], key), exact_at(place[0], place[1], key)
        if eo and not en:  # the name's bytes are at the other address: the fact stays
            refused[(place, key)] = ("while", frozenset({(other, key)}), why,
                                     "the name's bytes are at another address", None)
            dropped[(why, "refused: the name is at another address, with its bytes")] += 1
            return True
        if en and not eo:  # the name's bytes are here: the other fact goes
            drop(other, "the name's bytes are at another address", ("while", pairs(src)))
            if not all(s in facts for s in src):
                return True
            other = next(iter(facts_by_key[key]), None)
    if old is None and other is None:
        facts[place] = dict(key=key, mode=mode, size=len(f.code), why=why, src=tuple(src), label=f.obj.label)
        facts_by_key[key].add(place)
        return True
    if old:
        g = frozenset({(place, old["key"])}) if old["why"] == "seed" else pairs(old["src"])
    else:
        g = frozenset({(other, key)}) if facts[other]["why"] == "seed" else pairs(facts[other]["src"])
    refused[(place, key)] = ("while", g, why, "conflict at " + ("address" if old else "name"), None)
    zip_hints.setdefault(place, set()).add(key)  # neither claim is proven wrong: both are left to the user
    if old and old["why"] != "seed":
        zip_hints[place].add(old["key"])
    elif other and facts[other]["why"] != "seed":
        zip_hints.setdefault(other, set()).add(key)
    if old:
        dropped[(why, "address already has " + ("a seed" if old["why"] == "seed" else "another derived name"))] += 1
        if old["why"] != "seed":
            drop(place, "another rule names this address " + key, ("while", pairs(src)))
    else:
        dropped[(why, "name already at another address")] += 1
        if facts[other]["why"] != "seed":
            drop(other, "another rule puts it elsewhere", ("while", pairs(src)))
    return True


_trusted = {}


def trusted(place, fct):
    """A fact's relocations may be read off the ROM only where its bytes are the library's: a name derived for
    another build or version of the function (the game's own, an older patch) is kept, but its calls and pool
    words sit at other offsets."""
    k = (place, fct["key"])
    if k not in _trusted:
        _trusted[k] = fct["why"] in ("seed", "zip") or exact_at(place[0], place[1], fct["key"])
    return _trusted[k]


call_conflicts = {}  # (place, key) -> [(call site, library target, name of the fact the ROM's call lands on)]


def calls_agree(place, fct):
    """Byte-identical is not exact: code is compared with call targets masked, so two builds that differ only in
    whom they call look the same (wm_ds.o: SDK 4.0 calls WMi_GetMPReadyAIDs, 4.2 WM_GetConnectedAIDs). Every call
    must land on a fact of the name the library calls, or on no fact."""
    k = (place, fct["key"])
    if k not in call_conflicts:
        mn, a = place
        m, f, bad_ = M[mn], build(fct), []
        for off, r in (f.relocs if f else ()):
            if r.type not in elf.BRANCH_RELOCS:
                continue
            tkey = am.sym_key(f.obj, r.symbol)
            if tkey not in lib.by_key:
                continue  # no library defines it (DWC's MD5Update): the game's link decides what it is
            t = am.branch_target(m, a + off, f.mode)
            tm = t is not None and mt.module_of(t, mn, site=(mn, a + off))
            if not tm:
                continue
            tm, t, _ = resolve(tm, t, tkey)
            there = facts.get((tm, t)) if tm else None
            if there and there["key"] != tkey:
                bad_.append((a + off, tkey, there["key"]))
        call_conflicts[k] = bad_
    return not call_conflicts[k]


def exact(place, fct):
    """The object's own build is here: its bytes are the library's and so are its calls."""
    return trusted(place, fct) and calls_agree(place, fct)


_exact_at = {}


def evidence(place, fct):
    """How the ROM's bytes support a sure name. Written with the name; no rule reads it.
      confirmed  the bytes are the library's (calls and pool words masked), at least one of its calls lands
                 on the callee's library bytes, and none lands on a sure function of another name
      bytes      the bytes are the library's, and no call confirms them: it makes none to a library
                 function, no target has the callee's bytes, or one lands on another name
      derived    the bytes are not the library's: the name stands on a call or pointer to the place alone
                 (another build or version of the function, or a wrong name)"""
    def at(mn, a, key):
        if (mn, a, key) not in _exact_at:
            _exact_at[(mn, a, key)] = exact_at(mn, a, key)
        return _exact_at[(mn, a, key)]
    mn, a = place
    m = M[mn]
    if not at(mn, a, fct["key"]):
        return "derived"
    here = [f for f in lib.by_key.get(fct["key"], ())
            if rom_body(m, a, f.mode, len(f.code)) == selfmask(f.mode, f.body)]
    own = build(fct)
    f = own if any(own is x for x in here) else here[0]
    ok = False
    for off, r in f.relocs:
        if r.type not in elf.BRANCH_RELOCS:
            continue
        tkey = am.sym_key(f.obj, r.symbol)
        if tkey not in lib.by_key or tkey == fct["key"]:
            continue
        t = am.branch_target(m, a + off, f.mode)
        tm = t is not None and mt.module_of(t, mn, site=(mn, a + off))
        if not tm:
            continue
        tm, t, _ = resolve(tm, t, tkey)
        if not tm:
            continue
        there = facts.get((tm, t))
        if there and there["key"] != tkey:
            return "bytes"
        ok = ok or at(tm, t, tkey)
    return "confirmed" if ok else "bytes"


def same_call(m, a, f, off):
    """The ROM has a call where the library has one: bl (or blx) in ARM, a bl/blx pair in Thumb."""
    if f.mode == "thumb":
        return am.thumb_bl(m.code, a - m.base) is not None
    w = am.rom_word(m, a)
    lw = struct.unpack_from("<I", f.code, off)[0]
    return w is not None and (w >> 24 == lw >> 24 or (lw >> 24 == 0xEB and w >> 25 == 0x7D))


def propagate():
    changed = False
    for place, fct in list(facts.items()):
        if place not in facts:
            continue
        mn, a = place
        f = build(fct)
        if f is None:
            continue
        sure = trusted(place, fct)  # else: another build of the function; only what the ROM itself shows is read
        m = M[mn]
        for off, r in f.relocs:
            tkey = am.sym_key(f.obj, r.symbol)
            if r.type in elf.BRANCH_RELOCS:
                if not sure and not same_call(m, a + off, f, off):
                    continue
                t = am.branch_target(m, a + off, f.mode)
                if t is None:
                    continue
                tm = mt.module_of(t, mn, site=(mn, a + off))
                if tm is None:
                    continue
                tmode = f.mode if mt.is_bl(m, a + off, f.mode) else ("arm" if f.mode == "thumb" else "thumb")
                tm, t, vmode = resolve(tm, t, tkey)
                if tm is None:
                    continue
                tmode = vmode or tmode
                changed |= add((tm, t), tkey, tmode, "call", (place,), near=f.obj.label)
            elif r.type == elf.R_ARM_ABS32:
                w = am.rom_word(m, a + off)
                if w is None:
                    continue
                t = (w - r.addend) & 0xFFFFFFFF
                if tkey in lib.by_key:
                    tm = mt.module_of(t & ~1, mn, site=(mn, a + off))
                    if tm and (sure or M[tm].func_at(t & ~1)):
                        changed |= add((tm, t & ~1), tkey, "thumb" if t & 1 else "arm", "pointer", (place,), near=f.obj.label)
                elif am.named(r.symbol) and sure:
                    data_facts[tkey].add((mn, t, place))
    return changed


def special(key):
    """A weak library function (ELF STB_WEAK = 2; mwcc writes 14: crt0's NitroStartUp, NitroMain hooks, ...) is named only where its bytes are
    the library's: the game may define its own, and a call to it then lands on the game's function."""
    return any(f.sym.bind in (2, 14) for f in lib.by_key.get(key, ()))


tu_reversed = set()  # (module, archive family) checked against the reverse file order


def tu_check():
    """Members of one object (per module) in a window no longer than its code, in index order."""
    # by archive family and member, not variant: libgx.a and libgx.thumb.a hold the same gx_vramcnt.o, while
    # libmath.a and MSL_C's math.o are different objects
    # index by name in one reference build (the one listing most of them): builds number functions differently
    members = collections.defaultdict(list)
    width_of = {}
    for place, fct in facts.items():
        f = lib.by_label_key.get((fct["label"], fct["key"]))
        if f:
            k = (place[0], (arch_base(f.obj.label), f.obj.member), f.group)
            members[k].append((place, fct["key"]))
            width_of[k] = max(width_of.get(k, 0), lib.group_size[(f.obj.label, f.group)])
    groups = collections.defaultdict(list)
    for k, ms in members.items():
        builds = {lab for (lab, grp) in lib.by_group if grp == k[2] and (arch_base(lab), lib.obj[lab].member) == k[1]}
        ref = max(builds, key=lambda lab: sum(any(x.key == key for x in lib.by_group[(lab, k[2])]) for _, key in ms))
        pos = {x.key: n for n, x in enumerate(lib.by_group[(ref, k[2])])}
        for place, key in ms:
            if key in pos:
                groups[k].append((place[1], pos[key], place))
    # An archive of another release can hold every object's functions in the opposite order: the same code,
    # built by a compiler that writes an object's functions the other way round (libnnsfnd of 2005 against
    # 2007; the FP libraries of CodeWarrior 1.2 against 2.0). Where, in a module, the neighbouring functions
    # of an archive's objects fall in index more than twice as often as they rise, its objects are checked
    # against the reverse order.
    turn = collections.Counter()
    for k, items in groups.items():
        xs = sorted(items)
        for p, q in zip(xs, xs[1:]):
            if q[0] - p[0] <= width_of[k] + SECTION_SLACK:
                turn[(k[0], k[1][0], p[1] < q[1])] += 1
    for k in groups:
        if turn[(k[0], k[1][0], False)] > 2 * turn[(k[0], k[1][0], True)]:
            groups[k] = [(a, -pos_, place) for a, pos_, place in groups[k]]
            tu_reversed.add((k[0], k[1][0]))
    # whole objects are linked in file order only in the module holding most of an object's names; elsewhere (ITCM,
    # DTCM: a game's linker spec picks single functions) their order is the spec's, so it is not checked there
    home = {}
    for (mn, mem, grp), items in groups.items():
        if len(items) > len(groups.get(home.get((mem, grp)), ())):
            home[(mem, grp)] = (mn, mem, grp)
    changed = False
    for (mn, label, group), items in groups.items():
        if home[(label, group)] != (mn, label, group) or M[mn].kind in ("itcm", "dtcm"):
            continue
        width = width_of[(mn, label, group)] + SECTION_SLACK
        items.sort()
        best, tie = None, False  # best: (length, kept, tied) of the best window
        for i in range(len(items)):
            win = [x for x in items if items[i][0] <= x[0] < items[i][0] + width]
            # longest chains rising in index within the window: L ends at x, R starts at x
            L, R = [], [0] * len(win)
            for n, x in enumerate(win):
                L.append(1 + max((L[j] for j in range(n) if win[j][1] < x[1]), default=0))
            for n in reversed(range(len(win))):
                R[n] = 1 + max((R[j] for j in range(n + 1, len(win)) if win[j][1] > win[n][1]), default=0)
            top = max(L)
            on = [n for n in range(len(win)) if L[n] + R[n] - 1 == top]
            # in every longest chain: the only one on a longest chain at its step
            kept = {win[n][2] for n in on if sum(L[q] == L[n] for q in on) == 1}
            tied = {win[n][2] for n in on} - kept
            if best is None or top > best[0]:
                best, tie = (top, kept, tied), False
            elif top == best[0] and (kept, tied) != best[1:]:
                tie = True
        keep = set() if tie else best[1]
        hint = {x[2] for x in items} if tie else best[2]
        out = [x for x in items if x[2] not in keep and x[2] in facts]
        g = ("group", ((mn, label, group), frozenset((q, k) for q, k in members[(mn, label, group)]
                                                   if q in facts and q not in {x[2] for x in out})))
        for x in out:
            if x[2] in facts:
                if x[2] in hint:  # equally good: undecided, left to the user
                    zip_hints.setdefault(x[2], set()).add(facts[x[2]]["key"])
                    drop(x[2], f"tie in the window/order of {label[1]}", g)
                else:
                    drop(x[2], f"outside the window/order of {label[1]}", g)
                changed = True
    return changed


def data_check():
    """A data symbol read at two addresses: the reading facts that disagree with the others cannot all be
    right; when one address has every reader but one group, nothing is decided here (reported only)."""
    bad = {}
    for key, uses in data_facts.items():
        addrs = collections.Counter(a for _, a, _ in uses)
        if len(addrs) > 1:
            bad[key] = addrs
    return bad


def consistent(key, mode, place):
    """PROVISIONAL (correction 2, under discussion): False when the candidate is ruled out at place by its
    relocations or constants: a pool word without relocation must equal the library's constant; a call or
    pointer must not land on a known function of another name, nor miss a known function it names."""
    mn, a = place
    m = M[mn]
    return any(fits(f, m, mn, a) for f in lib.by_key.get(key, ()) if f.mode == mode)


def fits(f, m, mn, a):
    """consistent() for one build f."""
    for o, w, rel in f.pool:
        if not rel and am.rom_word(m, a + o) != w:
            return False
    for off, r in f.relocs:
        tk = am.sym_key(f.obj, r.symbol)
        if tk not in lib.by_key:
            continue
        if r.type in elf.BRANCH_RELOCS:
            t = am.branch_target(m, a + off, f.mode)
        elif r.type == elf.R_ARM_ABS32:
            w = am.rom_word(m, a + off)
            t = None if w is None else (w - r.addend) & ~1
        else:
            continue
        if t is None:
            continue
        tm = mt.module_of(t, mn, site=(mn, a + off))
        if tm:
            tm, t, _ = resolve(tm, t, tk)
        there = facts.get((tm, t)) if tm else None
        if there and there["key"] != tk:
            return False
        if facts_by_key[tk] and (tm, t) not in facts_by_key[tk] and not (tm and thunk(M[tm], t)):
            return False
    return True


def tu_anchors():
    """(module, (archive family, member), group) -> {key: (addr, size)} of the sure functions of each object, per
    module. Keyed by name: the builds of an object (libos.a, libos.thumb.a) number their functions differently.
    The archive family is part of the key: MSL_C's math.o and libmath.a's math.o are different objects."""
    placed = collections.defaultdict(dict)
    for place, fct in facts.items():
        f = lib.by_label_key.get((fct["label"], fct["key"]))
        if f:
            placed[(place[0], (arch_base(f.obj.label), f.obj.member), f.group)][fct["key"]] = (place[1], fct["size"])
    return placed


def positioned(anc_by_key, fs):
    """The anchors as {index in fs: (addr, size)}, for those fs (one build) has."""
    pos = {x.key: n for n, x in enumerate(fs)}
    return {pos[k]: v for k, v in anc_by_key.items() if k in pos}


def linked_to():
    """place -> the library names a sure function calls or points to it by. The place is proven library code
    for those names only: a weak name (crt0's NitroStartUp, operator delete[]) may be the game's own function."""
    out = collections.defaultdict(set)
    for place, fct in facts.items():
        f = build(fct)
        if f is None or not trusted(place, fct):
            continue
        m = M[place[0]]
        for off, r in f.relocs:
            tk = am.sym_key(f.obj, r.symbol)
            if tk not in lib.by_key:
                continue
            if r.type in elf.BRANCH_RELOCS:
                t = am.branch_target(m, place[1] + off, f.mode)
            elif r.type == elf.R_ARM_ABS32:
                w = am.rom_word(m, place[1] + off)
                t = None if w is None else (w - r.addend) & ~1
            else:
                continue
            if t is not None and (tm := mt.module_of(t, place[0], site=(place[0], place[1] + off))):
                tm, t, _ = resolve(tm, t, tk)
                if tm:
                    out[(tm, t)].add(tk)
    return out


def thunk_bytes(m, start, end):
    """Bytes of linker thunks between start and end: the linker puts them after the calling function, inside its
    object, so an object in the ROM can be longer than in the library by exactly these.
      Thumb->ARM: 4778 46c0 (bx pc; nop), e51ff004 (ldr pc, [pc, #-4]), .word target   12 bytes
      ARM->Thumb: e59fc000 (ldr ip, [pc]), e12fff1c (bx ip), .word target              12 bytes"""
    xs = thunk_starts(m)
    lo, hi = bisect.bisect_left(xs, max(start, m.base)), bisect.bisect_right(xs, min(end, m.base + len(m.code)) - 12)
    return 12 * max(hi - lo, 0)


_thunk_starts = {}


def thunk_starts(m):
    """Sorted addresses of every thunk in module m, found once (excluded() asks for ranges very often)."""
    if m.name not in _thunk_starts:
        xs, a, end = [], m.base, m.base + len(m.code)
        while a + 12 <= end:
            o = a - m.base
            h0, h1 = struct.unpack_from("<HH", m.code, o)
            if ((h0, h1) == (0x4778, 0x46C0) and struct.unpack_from("<I", m.code, o + 4)[0] == 0xE51FF004) or \
                    (not a & 3 and struct.unpack_from("<II", m.code, o) == (0xE59FC000, 0xE12FFF1C)):
                xs.append(a); a += 12
                continue
            a += 2
        _thunk_starts[m.name] = xs
    return _thunk_starts[m.name]




def excluded(key, mode, place, anchors):
    """True when the span key's object leaves it in place's module rules place out (every build of key)."""
    mn, a = place
    fs_all = [x for x in lib.by_key[key] if x.mode == mode]
    for f in fs_all:
        fs = lib.by_group[(f.obj.label, f.group)]
        i = fs.index(f)
        anc = positioned(anchors.get((mn, (arch_base(f.obj.label), f.obj.member), f.group), {}), fs)
        if not anc:
            return False  # no sure function of its object here: nothing rules it out
        lo = max((k for k in anc if k < i), default=None)
        hi = min((k for k in anc if k > i), default=None)
        # The object's own layout bounds the distance (stripping only shrinks it); it also counts what lies in the
        # section between two functions without a function symbol of its own.
        ok = True
        m = M[mn]
        if lo is not None:
            start = anc[lo][0] + anc[lo][1]
            ok &= start <= a <= anc[lo][0] + (f.obj_off - fs[lo].obj_off) + SLACK * (i - lo) + thunk_bytes(m, start, a)
        if hi is not None:
            end = a + len(f.code)
            ok &= end <= anc[hi][0] and anc[hi][0] - (fs[hi].obj_off - f.obj_off) - SLACK * (hi - i) - thunk_bytes(m, end, anc[hi][0]) <= a
        if ok:
            return False  # this build of it can be here
    return True


def inside_tu(place, anchors):
    """The objects that have sure functions on both sides of place in its module, no further apart than the
    object is long (an object is linked in one piece; thunks add their bytes): place is their code."""
    mn, a = place
    out = set()
    for (m, mem, grp), anc in anchors.items():
        if m != mn or not any(x[0] < a for x in anc.values()) or not any(x[0] > a for x in anc.values()):
            continue
        lo, hi = min(x[0] for x in anc.values()), max(x[0] + x[1] for x in anc.values())
        if hi - lo <= member_size.get((mem[0], mem[1], grp), 0) + SECTION_SLACK + thunk_bytes(M[mn], lo, hi):
            out.add((mem, grp))
    return out


def eliminate():
    """For each undecided ROM function, strike the library functions that cannot be it; when one is left and the
    place is proven library code, it is that one. A name is placed once in the whole game: main and its overlays
    are one link, so a library member exists once."""
    anchors, linked, order = tu_anchors(), linked_to(), fact_order()
    C = collections.defaultdict(set)
    for (key, mode), places in cands.items():
        for p in places:
            if p not in facts:
                C[p].add((key, mode))
    changed = False
    claims = collections.defaultdict(list)  # (key, mode) -> [(place, around)], decided after the loop
    for p, cs in sorted(C.items()):
        tus = inside_tu(p, anchors)
        enc = enclosure(p, order)
        left = set()
        for key, mode in cs:
            if facts_by_key[key]:
                continue  # 1: placed elsewhere
            if tus and not any(((arch_base(f.obj.label), f.obj.member), f.group) in tus
                               for f in lib.by_key[key] if f.mode == mode):
                continue  # inside another object's span: only that object's functions can be here
            if enc and not any(in_range(f.obj.label, enc) for f in lib.by_key[key] if f.mode == mode):
                continue  # inside an archive's run: only its members between the two around it can be here
            if excluded(key, mode, p, anchors):
                continue  # 2: outside the span its own object leaves it
            if not consistent(key, mode, p):
                continue  # 3 (provisional): relocations or constants disagree
            left.add((key, mode))
        if len(left) == 1:
            key, mode = next(iter(left))
            if not (tus or enc or key in linked.get(p, ())) or (p, key) in refused:
                continue
            xs = order.get(p[0], [])
            i = bisect.bisect_left(xs, (p[1],))
            around = [xs[j][1] for j in (i - 1, i) if 0 <= j < len(xs)]
            claims[(key, mode)].append((p, around))
    # Facts are made only now, so the order of visiting cannot decide. A name that is the single candidate
    # left at several places is proven at none of them: it is left to the user at each.
    for (key, mode), ps in sorted(claims.items()):
        if len(ps) == 1:
            changed |= add(ps[0][0], key, mode, "eliminate", ps[0][1])
        else:
            for p, _ in ps:
                zip_hints.setdefault(p, set()).add(key)
    return changed


# --- library spans: archive runs -------------------------------------------------------------------
members_of = collections.defaultdict(list)  # base -> member names by index
for (base, mem), i in sorted(member_idx.items(), key=lambda kv: kv[1]):
    members_of[base].append(mem)


def fact_order():
    """module -> sorted [(addr, place)] of the sure functions"""
    out = collections.defaultdict(list)
    for p in facts:
        out[p[0]].append((p[1], p))
    for v in out.values():
        v.sort()
    return out


def enclosure(place, order):
    """(base, lo, hi) when the nearest sure functions before and after place are of one archive, members lo <= hi,
    and the gap between them is no larger than members lo..hi's code: place is code of those members."""
    mn, a = place
    xs = order.get(mn, [])
    i = bisect.bisect_left(xs, (a,))
    if i < len(xs) and xs[i][0] == a:
        return None  # a sure function itself
    if i == 0 or i == len(xs):
        return None
    pp, np_ = xs[i - 1][1], xs[i][1]
    fp, fn = facts[pp], facts[np_]
    bp, ip = arch_of(fp["label"])
    bn, in_ = arch_of(fn["label"])
    if bp != bn or ip > in_:
        return None
    grp = lib.by_label_key[(fp["label"], fp["key"])].group
    room = sum(member_size.get((bp, members_of[bp][k], grp), 0) for k in range(ip, in_ + 1) if k < len(members_of[bp]))
    start = pp[1] + fp["size"]
    if np_[1] - start > room + SECTION_SLACK + thunk_bytes(M[mn], start, np_[1]):
        return None
    return bp, ip, in_


def archive_neighbour(place, fct, order):
    """A held-back seed at the edge of its archive's run: the nearest sure function on one side is of the same
    archive, in member order, and the gap to it is no larger than the members in between. Confirms a byte match;
    it never places anything by itself."""
    mn, a = place
    xs = order.get(mn, [])
    i = bisect.bisect_left(xs, (a,))
    b, k = arch_of(fct["label"])
    grp = lib.by_label_key[(fct["label"], fct["key"])].group
    room = lambda lo, hi: sum(member_size.get((b, members_of[b][x], grp), 0) for x in range(lo, hi + 1) if x < len(members_of[b]))
    m = M[mn]
    if i > 0:
        q = xs[i - 1][1]; bq, kq = arch_of(facts[q]["label"])
        start = q[1] + facts[q]["size"]
        if bq == b and kq <= k and a - start <= room(kq, k) + SECTION_SLACK + thunk_bytes(m, start, a):
            return True
    if i < len(xs):
        q = xs[i][1]; bq, kq = arch_of(facts[q]["label"])
        end = a + fct["size"]
        if bq == b and kq >= k and q[1] - end <= room(k, kq) + SECTION_SLACK + thunk_bytes(m, end, q[1]):
            return True
    return False


def in_range(label, enc):
    b, i = arch_of(label)
    return b == enc[0] and enc[1] <= i <= enc[2]


# --- lone seeds: a byte match counts only when something confirms the place is that object's code ---
def layout_ok(m, fa, aa, kb, ab):
    """fa at aa and kb at ab, functions of one object, can both be there: linked in one piece, in order; stripping
    only shrinks the distance, thunks add exactly their bytes."""
    fs = lib.by_group[(fa.obj.label, fa.group)]
    fb = lib.by_label_key.get((fa.obj.label, kb))
    if fb is None or fb.group != fa.group or fb is fa:
        return False
    i, j = fs.index(fa), fs.index(fb)
    (lo, alo, ilo), (hi, ahi, ihi) = sorted([(fa, aa, i), (fb, ab, j)], key=lambda x: x[2])
    if alo >= ahi:
        return False
    start = alo + len(lo.code)
    return start <= ahi and ahi - alo <= (hi.obj_off - lo.obj_off) + SLACK * (ihi - ilo) + thunk_bytes(m, start, ahi)


def has_partner(place, fct, pool):
    """Another function of the same object in pool (place -> fact) at a distance the object's layout allows."""
    f = lib.by_label_key[(fct["label"], fct["key"])]
    m = M[place[0]]
    for q, g in pool.items():
        if q[0] == place[0] and q != place:
            fg = lib.by_label_key.get((g["label"], g["key"]))
            if fg and fg.obj.member == f.obj.member and fg.group == f.group and layout_ok(m, f, place[1], g["key"], q[1]):
                return True
    return False


pending = {}  # place -> seed fact not yet confirmed
for place, fct in list(facts.items()):
    if not has_partner(place, fct, facts):
        pending[place] = fct
for place, fct in pending.items():
    facts.pop(place)
    facts_by_key[fct["key"]].discard(place)
log["seeds held back (no partner)"] = len(pending)


def sandwiched(place):
    """The dsd functions right before and after place are both named: the seed fills a gap nothing else can."""
    mn, a = place
    fl = M[mn].funcs
    i = bisect.bisect_left(fl, (a,))
    if i == 0 or i + 1 >= len(fl) or fl[i][0] != a:
        return False
    return all((mn, fl[j][0]) in facts or (mn, fl[j][0]) in known for j in (i - 1, i + 1))


def promote():
    """Confirm held-back seeds: linked to by a sure function, inside their own archive's run, or with a partner."""
    changed, linked, order = False, linked_to(), fact_order()
    for place, fct in list(pending.items()):
        if (place, fct["key"]) in refused:
            pending.pop(place)
            log["held-back seeds contradicted"] += 1
            continue
        if facts.get(place, {}).get("key") == fct["key"]:  # a rule agrees with the bytes: it is the seed
            facts[place] = pending.pop(place)
            log["held-back seeds confirmed"] += 1
            changed = True
            continue
        if place in facts or facts_by_key[fct["key"]]:
            continue  # another claim for now: stays held back, and goes to the user if that claim stays
        enc = enclosure(place, order)
        if place in linked or (enc and in_range(fct["label"], enc)) or has_partner(place, fct, facts) \
                or archive_neighbour(place, fct, order) or sandwiched(place):
            facts[place] = pending.pop(place)
            facts_by_key[fct["key"]].add(place)
            log["held-back seeds confirmed"] += 1
            changed = True
    return changed


# --- gap_zip: fill the gap between two sure functions of one object -----------------------------------
zip_hints = {}  # place -> sorted keys some complete walk puts there (not decided)


def zip_walk(m, seq, x0, ab, fb):
    """Ways to fill [x0, ab) with seq's functions in order, each there or stripped, with alignment and linker
    thunks between, closing where fb (the function at ab) can start. (number of complete walks,
    {(addr, index in seq): walks through that placement})."""
    body = [selfmask(f.mode, f.body) for f in seq]
    al = [max(f.obj.sections[f.sym.shndx].align, 1) for f in seq]

    def starts(x, mode, a):
        """where a function can start when the previous code ends at x"""
        return sorted({x if x % (2 if mode == "thumb" else 4) == 0 else -1, (x + a - 1) // a * a} - {-1})

    edges = collections.defaultdict(list)  # state (x, j) -> [(next state, placement or None)]
    seen, todo = set(), [(x0, -1)]
    while todo:
        st = todo.pop()
        if st in seen:
            continue
        seen.add(st)
        x, j = st
        if x > ab:
            continue
        for k in range(j + 1, len(seq)):
            for y in starts(x, seq[k].mode, al[k]):
                n = len(seq[k].code)
                if y + n <= ab and rom_body(m, y, seq[k].mode, n) == body[k]:
                    edges[st].append(((y + n, k), (y, k)))
                    todo.append((y + n, k))
        xv = (x + 3) & ~3
        if thunk_target(m, xv) and xv + 12 <= ab:
            edges[st].append(((xv + 12, j), None))
            todo.append((xv + 12, j))
    alb = max(fb.obj.sections[fb.sym.shndx].align, 1)
    closes = lambda st: st[0] == ab or ab in starts(st[0], fb.mode, alb)
    ways = {}

    def count(st):  # complete walks from st to ab
        if st not in ways:
            ways[st] = (1 if closes(st) else 0) + sum(count(n) for n, _ in edges.get(st, ()))
        return ways[st]

    total = count((x0, -1))
    into = collections.Counter({(x0, -1): 1})  # walks from x0 reaching each state
    for st in sorted(seen):
        for n, _ in edges.get(st, ()):
            into[n] += into[st]
    through = collections.Counter()
    for st in seen:
        for n, pl in edges.get(st, ()):
            if pl and into[st] and ways.get(n):
                through[pl] += into[st] * ways[n]
    return total, through


def zip_decide(mn, seq, total, through, src):
    """A placement every complete walk makes is a fact; the others are hints."""
    changed = False
    if total == 0:
        return False
    for (y, k), c in through.items():
        if c == total:
            zip_hints.pop((mn, y), None)
            changed |= add((mn, y), seq[k].key, seq[k].mode, "zip", src, f=seq[k])
        elif (mn, y) not in facts:
            zip_hints.setdefault((mn, y), set()).add(seq[k].key)
    return changed


def gap_zip():
    """Between two sure functions a < b of one object, the functions a+1..b-1 follow in order, each there or
    stripped, with alignment and linker thunks between; the walk must close exactly at b. Every way to fill the
    gap is counted; a function is decided where all ways put it at the same address. Matching is on bytes
    (normalized), so identical-code functions stay undecided when order alone does not settle them."""
    changed = False
    order = fact_order()
    for (mn, mem, grp), anc_by_key in tu_anchors().items():
        m = M[mn]
        some = next(iter(anc_by_key))
        f0 = lib.by_label_key[(facts[(mn, anc_by_key[some][0])]["label"], some)]
        fs = lib.by_group[(f0.obj.label, f0.group)]
        anc = sorted(positioned(anc_by_key, fs).items())
        for (ka, (aa, sa)), (kb, (ab, sb)) in zip(anc, anc[1:]):
            if kb == ka + 1 or ab <= aa or ab - (aa + sa) > ZIP_MAX_GAP:
                continue
            xs = order[mn]
            if bisect.bisect_left(xs, (ab,)) - bisect.bisect_right(xs, (aa, (mn, aa))) > 0:
                continue  # another sure function inside: the two do not enclose a gap of this object
            seq = [fs[k] for k in range(ka + 1, kb) if not facts_by_key[fs[k].key]]
            total, through = zip_walk(m, seq, aa + sa, ab, fs[kb])
            changed |= zip_decide(mn, seq, total, through, ((mn, aa), (mn, ab)))
    return changed


def edge_zip():
    """Between the last sure function a of one object and the next sure function b of the ROM, when b belongs
    to another object: the gap holds the rest of a's object, then the start of b's object, each function there or
    stripped, in order (objects are linked whole and in file order). Decided as in gap_zip; a gap holding code of
    a third object has no complete walk, so nothing is decided there."""
    changed = False
    order = fact_order()
    for (mn, mem, grp), anc_by_key in tu_anchors().items():
        if M[mn].kind in ("itcm", "dtcm"):
            continue  # single functions placed by the linker spec: no object order to rely on
        m = M[mn]
        some = next(iter(anc_by_key))
        f0 = lib.by_label_key[(facts[(mn, anc_by_key[some][0])]["label"], some)]
        fs = lib.by_group[(f0.obj.label, f0.group)]
        anc = sorted(positioned(anc_by_key, fs).items())
        if not anc:
            continue
        ka, (aa, sa) = anc[-1]
        xs = order[mn]
        i = bisect.bisect_right(xs, (aa, (mn, aa)))
        if i >= len(xs):
            continue
        ab, pb = xs[i]
        fb = build(facts[pb])
        if fb is None or (arch_base(fb.obj.label), fb.obj.member) == mem or ab - (aa + sa) > ZIP_MAX_GAP or ab <= aa + sa:
            continue
        fsb = lib.by_group[(fb.obj.label, fb.group)]
        kb = next((n for n, x in enumerate(fsb) if x.key == fb.key), None)
        if kb is None or any(facts_by_key[x.key] for x in fsb[:kb]):
            continue  # b is not its object's first placed function
        seq = [fs[k] for k in range(ka + 1, len(fs)) if not facts_by_key[fs[k].key]] + \
              [fsb[k] for k in range(kb) if not facts_by_key[fsb[k].key]]
        if not seq:
            continue
        total, through = zip_walk(m, seq, aa + sa, ab, fb)
        changed |= zip_decide(mn, seq, total, through, ((mn, aa), pb))
    return changed


def tu_group(mn, a, fct):
    f = lib.by_label_key.get((fct["label"], fct["key"]))
    return f and (mn, (arch_base(f.obj.label), f.obj.member), f.group)


def outlived(kind, ps):
    """The refusal's grounds no longer hold: a lift would let the claim back."""
    if ps is None:
        return False
    if kind == "group":  # tu_check: the object's facts are no longer those it decided on
        k, snap = ps
        return snap != {(p, f["key"]) for p, f in facts.items() if tu_group(*p, f) == k}
    there = [facts.get(p, {}).get("key") == k for p, k in ps]
    return not all(there) if kind == "while" else any(there)


lifted = set()  # EXPERIMENT (AM_LIFT=1): each stale refusal lifted once; seeds put back


def lift():
    changed = False
    if os.environ.get("AM_LIFT") != "1":
        return False
    for pk, r in list(refused.items()):
        if pk in lifted or not outlived(r[0], r[1]):
            continue
        lifted.add(pk)
        del refused[pk]
        place, key = pk
        f = r[4]
        if f and f["why"] == "seed" and place not in facts and not facts_by_key[key]:
            facts[place] = f
            facts_by_key[key].add(place)
        changed = True
    return changed


step_time = collections.Counter()
print(f"  setup (load, index, seeds): {time.time() - T_START:.0f} s", flush=True)
rounds = 0
while True:
    rounds += 1
    data_facts.clear()
    ch = False
    for step in (propagate, tu_check, gap_zip, edge_zip, promote, eliminate, tu_check, lift):
        t0 = time.time(); c = step(); ch |= c; step_time[step.__name__] += time.time() - t0
        print(f"  round {rounds} {step.__name__}: {time.time() - t0:.1f} s, {len(facts)} sure", flush=True)
    if not ch:
        break
    if rounds >= ROUND_CAP:
        print(f"  WARNING: round cap hit after {rounds} rounds: deduction not settled, the log is a partial state")
        break
bad = data_check()
for p in list(zip_hints):
    if p in facts:
        zip_hints.pop(p)

print(f"deduce: {seed_n} seeds, {len(facts)} sure after {rounds} rounds")
print("  seconds per step:", {k: round(v) for k, v in step_time.most_common()})
print("  by rule:", dict(collections.Counter(f["why"] for f in facts.values())))
print("  archives in reverse file order:", sorted(f"{mn} {os.path.basename(a)}" for mn, a in tu_reversed))
print("  by rule and evidence:", dict(sorted(collections.Counter(
    f"{f['why']} {evidence(p, f)}" for p, f in facts.items() if M[p[0]].kind != "dtcm").items())))
for (why, reason), n in sorted(dropped.items(), key=lambda kv: -kv[1]):
    print(f"  dropped/refused {n:4}  {why:<9} {reason}")
for k, v in log.items():
    print(f"  {k}: {v}")


stale = [(pk, r) for pk, r in refused.items() if outlived(r[0], r[1])]
print(f"  refusals whose grounds no longer hold: {len(stale)}",
      dict(collections.Counter(f"{r[2]}: {r[3].split(' of ')[0]}" for _, r in stale)))
print(f"  refusals lifted (AM_LIFT): {len(lifted)}")
print(f"  refused claims turned away again: {sum(blocked.values())} times, {len(blocked)} pairs")
lib_exact_drops = [(p, k, w, r) for p, k, w, r in dropped_list if exact_at(p[0], p[1], k)]
print(f"  dropped facts whose bytes are the library's: {len(lib_exact_drops)}",
      dict(collections.Counter(r.split(" of ")[0] for _, _, _, r in lib_exact_drops)))
print(f"  known code named: {len(known)}", sorted(set(known.values())))
print(f"  data symbols read at more than one address: {len(bad)}", list(bad)[:5])
main = M["main"]
sure_main = sorted((a, f["size"]) for (mn, a), f in facts.items()  # crt0/syscall sit before the game code
             if mn == "main" and "crt0" not in f["label"] and "syscall" not in f["label"])
if sure_main:
    lo, hi = sure_main[0][0], max(a + n for a, n in sure_main)
    fun_in = [(a, n) for a, _, _, n in main.funcs if lo <= a < hi]
    open_ = [(a, n) for a, n in fun_in if ("main", a) not in facts]
    print(f"  library span main {lo:#x}-{hi:#x}: {(hi - lo) // 4} words, {len(fun_in)} functions; "
          f"unclaimed {len(open_)} functions, {sum(n for _, n in open_) // 4} words")
print("  matches by library:", dict(collections.Counter(
    lib_key(f["label"]) for (mn, _), f in facts.items() if M[mn].kind != "dtcm")))
print("  dsd relocs.txt against the bytes, disagreeing:", dict(mt.disagree))
print(f"  matches: {sum(1 for (mn, _) in facts if M[mn].kind != 'dtcm')}")


def in_function(m, a):
    """a lies in one of dsd's functions of m."""
    i = bisect.bisect_right(m.funcs, (a, "\uffff")) - 1
    return i >= 0 and m.funcs[i][0] <= a < m.funcs[i][0] + m.funcs[i][3]


written = []  # files this run wrote, printed as the last lines


def write_log():
    """build/automatcher_log.toml, as apply_matches.py reads it."""
    path = am.ROOT / data["build"].get("dir", "build") / "automatcher_log.toml"
    path.parent.mkdir(parents=True, exist_ok=True)
    hashes = ", ".join(f"{m.symbols_path.relative_to(am.ROOT).as_posix()}={hashlib.sha1(m.symbols_path.read_bytes()).hexdigest()}"
                       for m in mods)
    span = collections.defaultdict(list)  # (module, label, group) -> [(addr, size)]
    with open(path, "w", encoding="utf-8") as f:
        f.write("# auto matcher log: [[candidate]] (band sure = decided, plausible = left to the user), [[placement]].\n")
        f.write(f"hashes = {json.dumps(hashes)}\n")
        for (mn, a), fct in sorted(facts.items(), key=lambda kv: (kv[0][0] != "main", kv[0])):
            if M[mn].kind == "dtcm":
                continue
            lf = build(fct)
            table(f, "candidate", dict(module=mn, addr=Hex(a), name=lf.name if lf else fct["key"], key=fct["key"],
                                       mode=fct["mode"], size=Hex(fct["size"]), band="sure", why=fct["why"],
                                       evidence=evidence((mn, a), fct), objs=[rel(fct["label"])]))
            if lf:
                span[(mn, fct["label"], lf.group)].append((a, fct["size"], exact((mn, a), fct)))
        for k, uses in sorted(data_facts.items()):  # data every sure reader agrees on (globals: others link to them)
            addrs = {(mn, t) for mn, t, _ in uses}
            if k in bad or ":" in k or len(addrs) != 1:
                continue
            mn, t = next(iter(addrs))
            tm = mt.module_of(t, mn, data=True)
            if tm is None or in_function(M[tm], t):
                continue  # a pointer to code (crt0's NitroMain): that is a function, not data
            table(f, "candidate", dict(module=tm, addr=Hex(t), name=k, key=k, mode="data", size=Hex(0),
                                       band="sure", why="data", objs=[]))
        for (mn, a), name in sorted(known.items()):
            d = M[mn].func_at(a)
            table(f, "candidate", dict(module=mn, addr=Hex(a), name=name, key=name, mode=d[2] if d else "arm",
                                       size=Hex(d[3] if d else 0), band="sure", why="known", objs=[]))
        for p, fct in pending.items():  # held-back seeds nothing confirmed: the user decides
            if p not in facts:
                zip_hints.setdefault(p, set()).add(fct["key"])
        for (mn, a), keys in sorted(zip_hints.items()):
            for k in sorted(keys):
                lf = next(iter(lib.by_key.get(k, ())), None)
                if lf is None:
                    continue
                table(f, "candidate", dict(module=mn, addr=Hex(a), name=lf.name, key=k, mode=lf.mode,
                                           size=Hex(len(lf.code)), band="plausible", why="hint",
                                           objs=[rel(lf.obj.label)]))
        for ((mn, a), key), cs in sorted(call_conflicts.items()):
            for site, want, got in cs:
                print(f"  not exact: {key} at {mn} {a:#010x} calls {want} at {site:#010x}, the ROM calls {got}")
        for (mn, label, group), xs in sorted(span.items()):
            o = lib.obj[label]
            total = len(lib.by_group[(label, group)])
            table(f, "placement", dict(object=rel(label), archive=rel(o.archive), member=o.member, library=o.library,
                                       lib=lib_key(label), section=group,
                                       module=mn, start=Hex(min(x[0] for x in xs)), end=Hex(max(x[0] + x[1] for x in xs)),
                                       exact=all(x[2] for x in xs),  # every function's bytes are the library's
                                       band="sure", functions_placed=len(xs), functions_total=total,
                                       object_sections=sorted({g for (lab, g) in list(lib.group_size) + list(lib.data_size)
                                                               if lab == label})))
    written.append(str(path.relative_to(am.ROOT)))


def print_objects():
    """Per archive, then per object and module: library functions, named, exact; and in the object's ROM span
    (its first to last named function) the dsd functions still unnamed, and how many of those have hints."""
    rows = collections.defaultdict(list)  # (module, label) -> [(addr, size, exact)]
    for (mn, a), fct in facts.items():
        if M[mn].kind != "dtcm":
            rows[(mn, fct["label"])].append((a, fct["size"], exact((mn, a), fct)))
    by_arch = collections.defaultdict(list)
    for (mn, label), xs in rows.items():
        o = lib.obj[label]
        lo, hi = min(x[0] for x in xs), max(x[0] + x[1] for x in xs)
        open_ = [a for a, _, _, _ in M[mn].funcs if lo <= a < hi and (mn, a) not in facts and (mn, a) not in known]
        total = sum(len(v) for (lab, _), v in lib.by_group.items() if lab == label)
        arch = os.path.basename(o.archive) if o.archive else "(plain .o)"
        by_arch[arch].append((lo, mn, o.member, total, len(xs), sum(x[2] for x in xs), len(open_),
                              sum(1 for a in open_ if (mn, a) in zip_hints), hi))
    hdr = f"  {'archive / object':<34} {'module':<7} {'span':<21} {'lib':>4} {'named':>5} {'exact':>5} {'open':>4} {'hint':>4}"
    print("\n  matches per archive and object (open = unnamed dsd functions in the span; hint = open ones with suggestions)")
    print(hdr)
    for arch, objs in sorted(by_arch.items(), key=lambda kv: min(o[0] for o in kv[1])):
        s = [sum(o[i] for o in objs) for i in (3, 4, 5, 6, 7)]
        print(f"  {arch:<34} {'':<7} {'':<21} {s[0]:>4} {s[1]:>5} {s[2]:>5} {s[3]:>4} {s[4]:>4}")
        for lo, mn, mem, total, n, ex, op, hn, hi in sorted(objs, key=lambda o: (o[1] != "main", o[1], o[0])):
            print(f"    {mem:<32} {mn:<7} {lo:#010x}-{hi:#010x} {total:>4} {n:>5} {ex:>5} {op:>4} {hn:>4}")


write_log()
print_objects()
if "--json" in sys.argv:
    out = sys.argv[sys.argv.index("--json") + 1]
    json.dump({"sure": [[mn, a, f["key"], f["why"], evidence((mn, a), f)]
                        for (mn, a), f in facts.items() if M[mn].kind != "dtcm"],
               "dropped": [[p[0], p[1], k, w, r] for p, k, w, r in dropped_list],
               "stale_refusals": [[p[0], p[1], k, r[2], r[3], sorted([q[0], q[1], qk] for q, qk in (r[1][1] if r[0] == "group" else r[1]))]
                                  for (p, k), r in stale],
               "lib_exact_drops": [[p[0], p[1], k, w, r] for p, k, w, r in lib_exact_drops],
               "held_back": [[p[0], p[1], f["key"]] for p, f in pending.items()],
               "known": [[p[0], p[1], n] for p, n in known.items()],
               "hints": [[p[0], p[1], sorted(ks)] for p, ks in zip_hints.items()],
               "data_conflicts": {k: {hex(a): n for a, n in v.items()} for k, v in bad.items()}}, open(out, "w"))
    written.append(out)
for w in written:
    print(f"wrote {w}")
