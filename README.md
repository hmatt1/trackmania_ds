# TrackMania DS (USA): reverse engineering project

Set up on 2026-11-20 from `nds_bootstrapper` (see its `USAGE.md` for every step). The same day the work of the
old project `C:\Users\Matt\Projects\trackmania-nds\trackmania-decomp` was brought over (see "Brought over").

| | |
|---|---|
| ROM | `rom/TrackMania DS (U).nds`, game code CTRE, SHA-1 `cb3d7bc711edd63b3a079375bbab719d8f6f1ade` |
| ARM7 BIOS | `rom/bios7.bin` |
| NitroSDK | 4.1.30003, Nintendo's build. `src/vendor/NitroSDK/lib` is a copy of the recreated set `NitroSDK_41_recreated\NitroSDK_4_1_30003` (not Nintendo's files) |
| SDK headers | `src/vendor/NitroSDK/include` is a copy of the recreated 4.1.30003 headers (`NitroSDK_41_recreated\NitroSDK_4_1_30003\include`, with `specfiles`). `src/vendor/NitroSDK/HEADERS_PROVENANCE.tsv` says per file whether it is proven, taken from the change log or a guess |
| CodeWarrior libraries | DS 1.2 SP3 (`src/vendor/mw_D`) |
| NitroSystem | 2007-03-14a for fnd, g2d, gfd, snd; 2005-09-01 for g3d (`src/vendor/nns_E`) |
| Lua | `src/vendor/lua` (`liblua.a`; `TM_CHANGES.diff` lists the game's changes) |
| zlib 1.2.2, minizip | `src/vendor/zlib` (`libz.a`, `libminizip.a`; `minizip/unzip.c` is the game's changed version) |
| Compiler profile | `mwccarm` 1.2 SP3 (`manifest.toml`). It gives the ROM's bytes for all 339 Lua, zlib and `unzip.c` functions the game holds (`python windows/compiler_test.py`; 1.2 SP4 differs in 3 functions, every other build in about 290). Those are Thumb code built with `-thumb`; the flags of the game's own code are not checked yet |

`tools` and `manifest` are copies of `..\nds_bootstrapper`'s, taken on 2026-11-20 at its commit `4324fda`
(they were links before). Left out of the copy: Ghidra (650 MB) and every compiler build but the one this
game uses, `tools/mwccarm/1.2/sp3`. `tools/dsd.exe` is the ds-decomp build with the two fixes. A change made
in `nds_bootstrapper` no longer arrives here by itself, and the other way round.
`windows/compiler_test.py` and `windows/build_vendor_libs.py` still take the other compiler builds and the
licence file from `..\mwccarm`.

## Commands

All run in this folder, in PowerShell or Git Bash.

**Once per machine**

```
python --version                    Python 3.11 or newer
choco install ninja                 or any other way to get ninja on the PATH
pip install textual                 only for the full-screen interactive matcher
```

**Once per clone.** The repository does not hold the ROM, the BIOS or the `build/` folder, so a clone cannot
build until these are done:

```
mkdir rom                                            then put in it:
                                                     rom\TrackMania DS (U).nds   SHA-1 cb3d7bc711edd63b3a079375bbab719d8f6f1ade
                                                     rom\bios7.bin               the ARM7 BIOS, 16 KiB
tools\dsd.exe rom extract -r "rom/TrackMania DS (U).nds" -o extract
tools\dsd.exe init -r extract/config.yaml -o dsd-config -b build
python tools/bootstrap/auto_matcher.py
python tools/bootstrap/apply_matches.py --write --partial
python windows/old_names.py --write
python windows/workbench_names.py --write
python tools/configure.py
ninja
ninja check                                          must print build/trackmania_ds.nds: OK
```

This is the from-scratch sequence. It writes `dsd-config/` again; `git status` should then show no change
there. It is needed after a clone because the apply step also puts the library objects into `build/`.

**Every day**

```
ninja                               build build/trackmania_ds.nds (runs configure by itself when needed)
ninja check                         compare its SHA-1 with the original
ninja -t clean                      remove what ninja built, for a full rebuild
```

**Matching**

```
python tools/bootstrap/interactive_matcher.py           decide the open addresses, full-screen
python tools/bootstrap/interactive_matcher.py --cli     the same with plain prompts
python tools/bootstrap/apply_matches.py                 dry run: what apply would change (add --force on an applied config)
python tools/bootstrap/apply_matches.py --revert        put back the files of the last --write
```

See "Next" for how to apply picks.

**When something is off**

```
python windows/romdiff.py                     where the built ROM differs from the original
python windows/mapdiff.py                     the first object whose size is off in the link
python windows/name_evidence.py 0x02077200    what library code calls an address, and by which name
python windows/old_names.py                   the 14 names kept by hand: what --write would do
python windows/workbench_names.py             the names from the workbench (workbench_names.tsv): what --write would do
python windows/old_names.py --compare         compare names with the old project (needs it on this machine)
```

**Workbench** (the melonDS fork, see "The workbench"; run in its folder with `tools/workbench/python` on
`PYTHONPATH`, and `<tm>` this folder)

```
python -m dswb.dsd_sync <tm>/dsd-config                            names given in the workbench into dsd-config, build check, import
python -m dswb.dsd_sync <tm>/dsd-config --dry-run                  only show what it would write
python -m dswb.dsd_import <tm>/dsd-config -o dsd.json --apply      dsd-config into the running workbench, after a review
python -m dswb.dsd_check --dsd <tm>/dsd-config --sessions <store>/sessions
                                                                   where the recordings disagree with dsd's functions
python -m dswb.vtables --dsd <tm>/dsd-config --extract <tm>/extract --sessions <store>/sessions -o vtables.json
                                                                   vtables, their slots, call sites and constructors
```

**Rarely**

```
python windows/build_vendor_libs.py --check   rebuild liblua.a, libz.a, libminizip.a and compare with those in place
python windows/build_vendor_libs.py           write them
python windows/compiler_test.py               which compiler build gives the ROM's bytes (about 5 minutes)
```

The last three need the compilers and licence file in `..\mwccarm`, which are not in the repository.

## The workbench

The melonDS fork at `C:\Users\Matt\Projects\melonDS` (`hmatt1/melonDS-with-decomp-tools`, branch
`decomp-workbench`) records what the game does while it runs. Start it on the ROM with the API on
(`melonDS.exe --api`, or the API option in Workbench settings). Its knowledge store for this game is
`build\workbench\CTRE_94fc15cb8376\` there (`<store>` above): `knowledge.db` and `sessions\`.

- **dsd-config owns names, sizes and modes.** The store gets them by import and is refreshed after every
  change to `dsd-config`. The store holds what dsd cannot: recordings, evidence, annotations.
- **The loop:** change `dsd-config`, `dsd_import --apply` (read its review), record while playing,
  `dsd_check` on the sessions, fix what it finds in `dsd-config`.
- **Naming in the window:** name functions and data dsd has not named in the workbench, then run
  `dsd_sync`. It writes the names into `symbols.txt` over dsd's default names, records them in
  `workbench_names.tsv`, runs `ninja` and `ninja check` (and puts every file back if that fails), and
  imports dsd-config again. Review with `git diff` and commit `dsd-config` and `workbench_names.tsv`.
  A name from the workbench can be changed in the workbench and synced again. Rename a function dsd
  named another way (the matcher, `old_names.py`) in `symbols.txt`, not in the workbench: the sync lists
  it as a conflict and the import puts dsd's name back.
- **The store was started fresh on 2026-11-20:** dsd's data (author `dsd`) and 504 vtable labels (author
  `vtables`), no sessions. The earlier store and its 21 sessions are beside it as
  `knowledge.db.bak-20261120` and `sessions.bak-20261120`.
- `docs/2026-11-20_workbench_vtable_recommendation.md`: what was planned and what was built.

## State

- **The ROM rebuilds byte for byte:** `ninja`, then `ninja check` prints `build/trackmania_ds.nds: OK`.
- `dsd-config/`: from `dsd init`, with the auto matcher's result applied (`apply_matches.py --write --partial`):
  1,720 names from the matcher, 29 second names, 14 names from the old project, and 223 library objects as
  units in `delinks.txt`. 7,393 functions: main 5,740, ITCM 85,
  overlay 2 742, overlay 3 826.
- `build/automatcher_log.toml`: 1,668 functions named: NitroSDK 794, NitroSystem 313, Lua 310,
  CodeWarrior 222, zlib and minizip 29. 70 data symbols. 24 addresses have suggestions and no sure answer.
- **65 library objects are linked from their archives** (`complete` in `dsd-config/arm9/delinks.txt`): 28
  that the game uses whole and 37 it uses part of. The rest of the ROM is copied from the original.
  Not linked although placed: objects with data sections, objects with static functions, and 18 that
  refer to a name the build lacks (an entry point inside another function, or a variable without a
  name).
- **The link runs without `-nodead`.** The linker removes unused functions of library objects, as the
  game's linker did; a keep list in the linker script (`FORCE_ACTIVE`, written by
  `tools/bootstrap/lcf_keep.py` from `build/matched_link.toml`) names the functions the ROM has.
- No game code is decompiled.

## What this build needs

`tools/dsd.exe` must be the build of `C:\Users\Matt\Projects\ds-decomp` with the two fixes of 2026-11-20
(its commits `f6d8627` and `77f7993`; also as patch files `fsend\dsd-init-thumb-branch-fix.patch` and
`fsend\dsd-delink-thumb-pointer-fix.patch`). The `tools/dsd.exe` in this repository is that build. Commit `92fa0f9` alone gets two things wrong for this game:

- **`delink` adds 1 to every pointer to a Thumb function in another unit**, and the linker adds the Thumb
  bit again: the ROM has those pointers one too high (1,680 bytes with the matcher's units applied).
- **`init` records a Thumb `b` that leaves its function as `arm_branch`.** Lua's `luaV_execute` is cut into
  four functions, and `relocs.txt` got `from:0x0203bc9c` and `from:0x0203bfc8`, both `kind:arm_branch
  to:0x0203b822`; the linker then writes a 4-byte ARM branch over the 2-byte Thumb one. A `dsd init`
  with the fixed build no longer writes them (checked: `dsd-config/` was made again from scratch with it).

`windows/tools.toml` only sets this machine's paths.

`python windows/romdiff.py` shows where a built ROM differs from the original.

## Brought over from the old project

- `rom/bios7.bin`, `src/vendor/lua`, `src/vendor/zlib`, and their tables in `manifest.toml`.
- 14 names the old project had and the matcher does not give (`python windows/old_names.py --write`).
  Checked on 2026-11-20 with `python windows/name_evidence.py`, which reads how exactly matched library code
  refers to an address:
  - **Real library names, confirmed by the code that calls them (9):** `_ZdlPv` (14 references), `_Znwm` (6),
    `_Znam` (6), `_ZdaPv` (3), `OSi_ThreadInfo` (14), `_dsub` (42), `_ll_udiv` (12), `_ddiv` (6), `_fsub` (1).
  - **Names we made up for game functions (5):** `game_malloc`, `game_free`, `game_realloc` (stubs at
    `0x02077210`, `0x02077200`, `0x02077208` into the game's allocator), `game_str2number`, `unz_last_read`.
    The role is confirmed, the name is not the developers'.
- **Two names for one address.** The floating point library defines two global names at the same place
  (`_dadd` and `_d_add`). The matcher gives the one that carries a size (`_d_add`); library code calls the
  other (`_dadd`, 32 references). `apply_matches.py` now adds the other names as labels (29 here), so both
  are in `symbols.txt`.
- **Was wrong in `liblua.a` and `libz.a`, fixed 2026-11-20:** their code calls `free`, `malloc` and `realloc`, and in the
  ROM those calls go to the game's stubs, not to MSL's `free` (`0x0201dc74`) and `malloc` (`0x0201dc94`),
  which are also in the ROM. The developers built Lua and zlib with other names there. The archives are
  now built by `python windows/build_vendor_libs.py` with those calls bound to `game_free`,
  `game_malloc` and `game_realloc` (names ours): every function has the same code as before, only the
  name on the call differs. The old project's archives are in `build/vendor_backup`. The stub at
  `0x02077208`, `realloc` in the old project, is `game_realloc` here.
- `docs/2026-11-12_findings_old_project.md`: the old findings, with the linker notes (`-nodead`,
  `FORCE_ACTIVE`, the `.version` string).
- Not brought over: the old project's 11 rebuilt SDK objects (the recreated set replaces them), its
  CodeWarrior 1.2 SP4 libraries, its tools.

## Next

**1. Decide the 24 open addresses** (yours to do; it is a full-screen tool):

```
python tools/bootstrap/interactive_matcher.py          # full-screen (needs `pip install textual`, installed here)
python tools/bootstrap/interactive_matcher.py --cli    # plain prompts
```

It has no `--help`: any other argument starts it too. It writes only `build/interactive_matcher.toml`, and
running it again continues where you stopped.

**2. Apply the picks.** Two ways:

- **From scratch (the reliable way):** run the sequence under "To start again from scratch" below. The apply
  step reads `build/interactive_matcher.toml` by itself, and a pick can then also make its object linkable
  from the archive. The sequence is checked without picks; with picks it has not been run yet.
- **On the config as it is:** `python tools/bootstrap/apply_matches.py --write --partial --force`, then
  `ninja` and `ninja check`. `--force` is needed because `symbols.txt` no longer is what the matcher read
  (without it the step stops with "changed since the auto matcher ran"). Checked without picks: it changes
  nothing in `dsd-config/` and the ROM still matches. A pick renames its address this way, but units that
  are in `delinks.txt` already are not looked at again.

**3. Before decompiling game code:**

- **objdiff is not set up** (`configure.py` reports `objdiff` and `objdiff_cli` as not found). It is what
  compares a compiled function with the ROM's.
- **The flags of the game's own code are not known.** The compiler build is (1.2 SP3); whether a file is ARM
  or Thumb, C or C++, is not. The `cflags` in `manifest.toml` are the old project's, and no game file has
  been compiled with them.
- A first place to start: the 57 game functions at `0x020052c8` to `0x02006dfc`, which lie among the
  libraries (`docs/2026-11-12_findings_old_project.md`).

**Open, not blocking:**

- Library objects with data sections or static functions are not linked from their archives yet, and 18 more
  refer to a name the build lacks. One of those is avoidable: `os_mutex.o` needs `OSi_ThreadInfo`, which
  `old_names.py` adds only after the apply step has decided.
- NitroSystem g3d: 26 of 149 functions matched, from the 2005-09-01 release while the other NitroSystem
  libraries are 2007-03-14a. Possibly the wrong version.
- dsd cuts Lua's `luaV_execute` into four functions. It is one function from `0x0203b7d8` to `0x0203c3e0`
  (size `0xc08`): `func_0203bc58`, `func_0203bfaa` and `func_0203c33e` have no prologue, are never called,
  and the last ends with `luaV_execute`'s `add sp, #92; pop {r4-r7, pc}`. The workbench's `dsd_check` finds
  it from a race recording (a `bl` jump from `func_0203bfaa` into `luaV_execute+0x4a`). `liblua.a`'s
  `lvm.o` confirms the size (3,080 bytes), and the matcher's log has it; only the name reaches `symbols.txt`.
  Left as it is, on purpose (tried on a copy of the project, 2026-11-21):
  - **It is the only such split in the ROM.** `dsd init` warns 78 times about a `bl` into the middle of a
    function. Every Thumb case but this one stays inside its own function (the compiler's long jump); the
    others are inner entries of the ARM floating point library.
  - **Why dsd splits it:** its parser ends the function at a pool word nothing loads (`0x0203bc50`). Two of
    the three pieces then start inside literal pools: code resumes at `0x0203bfac` and `0x0203c344`, not at
    `0x0203bfaa` and `0x0203c33e` (`lvm.o`'s own code and data markers say so).
  - **`symbols.txt` cannot describe the merged function.** Size `0xc08` alone breaks the ROM by 2 bytes (a
    `blx` at `0x0203bc7a` becomes `bl`, because dsd takes everything after the first pool for data). With
    Thumb labels at `0x0203bc58`, `0x0203bfac` and `0x0203c344` the ROM matches again, but three of the four
    pools are no longer marked as data, and `kind:data` symbols there do not mark them either.
  - **`ninja check` cannot tell a right boundary from a wrong one:** labels at the wrong two addresses also
    gave a matching ROM.
  - A change here would also be lost in the from-scratch sequence, which runs `dsd init` again. The real fix
    is in dsd's function parser.
- 4 of the 14 old names (`_dsub`, `_fsub`, `_ddiv`, `_ll_udiv`) are real library names the matcher cannot
  give, because the library has no size for those entry points.

The folder is a git repository, pushed to the private `hmatt1/trackmania_ds` on GitHub. It holds the vendor
libraries, headers and sources (`src/vendor`). Not in it: the ROM and the BIOS (`rom/`), generated folders
(`extract/`, `build/`), and Ghidra.

To start again from scratch (run in this folder; checked end to end on 2026-11-20, the result is the
`dsd-config/` in the repository):

```
tools\dsd.exe rom extract -r "rom/TrackMania DS (U).nds" -o extract    (only when extract/ is missing, as after a clone)
tools\dsd.exe init -r extract/config.yaml -o dsd-config -b build        (overwrites dsd-config/)
python tools/bootstrap/auto_matcher.py
python tools/bootstrap/apply_matches.py --write --partial
python windows/old_names.py --write
python windows/workbench_names.py --write
python tools/configure.py
ninja
ninja check
```

`ninja check` must print `build/trackmania_ds.nds: OK`. If it does not, `python windows/romdiff.py` shows the
differing bytes and `python windows/mapdiff.py` the first object whose size is off.

`old_names.py` carries its 14 names itself; the old project is not needed (only `--compare` reads it).
`workbench_names.py` puts back the names in `workbench_names.tsv` (written by the workbench's `dsd_sync`). The
Lua and zlib archives are in the repository; `python windows/build_vendor_libs.py` builds them again.
