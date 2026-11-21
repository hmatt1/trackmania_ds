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

## State

- **The ROM rebuilds byte for byte:** `ninja`, then `ninja check` prints `build/trackmania_ds.nds: OK`.
- `dsd-config/`: from `dsd init`, with the auto matcher's result applied (`apply_matches.py --write`):
  1,720 names, 223 library objects as units in `delinks.txt`. 7,393 functions: main 5,740, ITCM 85,
  overlay 2 742, overlay 3 826.
- `build/automatcher_log.toml`: 1,668 functions named: NitroSDK 794, NitroSystem 313, Lua 310,
  CodeWarrior 222, zlib and minizip 29. 70 data symbols. 24 addresses have suggestions and no sure answer.
- **65 library objects are linked from their archives** (`complete` in `dsd-config/arm9/delinks.txt`): 28
  that the game uses whole and 37 it uses part of. The rest of the ROM is copied from the original.
  Not linked although placed: objects with data sections, objects with static functions, and 18 that
  refer to a name the build lacks (an entry point inside another function, or a variable without a
  name).
- **The link runs without `-nodead`.** The linker removes unused functions of library objects, as the
  game's linker did; a keep list in the linker script (`FORCE_ACTIVE`, written by the bootstrapper's
  `lcf_keep.py` from `build/matched_link.toml`) names the functions the ROM has.
- No game code is decompiled.

## What this build needs

`tools/dsd.exe` must be the build of `C:\Users\Matt\Projects\ds-decomp` with the two fixes of 2026-11-20
(not committed there; patch files `fsend\dsd-delink-thumb-pointer-fix.patch` and
`fsend\dsd-init-thumb-branch-fix.patch`). Commit `92fa0f9` alone gets two things wrong for this game:

- **`delink` adds 1 to every pointer to a Thumb function in another unit**, and the linker adds the Thumb
  bit again: the ROM has those pointers one too high (1,680 bytes with the matcher's units applied).
- **`init` records a Thumb `b` that leaves its function as `arm_branch`.** Lua's `luaV_execute` is cut into
  four functions, and `relocs.txt` got `from:0x0203bc9c` and `from:0x0203bfc8`, both `kind:arm_branch
  to:0x0203b822`; the linker then writes a 4-byte ARM branch over the 2-byte Thumb one. A `dsd init` with the fixed build no longer writes them
  (checked: `dsd-config/` was made again from scratch with it).

`windows/tools.toml` only sets this machine's paths.

`python windows/romdiff.py` shows where a built ROM differs from the original.

## Brought over from the old project

- `rom/bios7.bin`, `src/vendor/lua`, `src/vendor/zlib`, and their tables in `manifest.toml`.
- 14 names the old project had and the matcher does not give (`python windows/old_names.py --write`).
  Checked on 2026-11-20 with `python windows/name_evidence.py`, which reads how exactly matched library code
  refers to an address:
  - **Real library names, confirmed by the code that calls them (9):** `_ZdlPv` (14 references), `_Znwm` (6),
    `_Znam` (6), `_ZdaPv` (3), `OSi_ThreadInfo` (14), `_dsub` (42), `_ll_udiv` (12), `_ddiv` (6), `_fsub` (1).
  - **Names we made up for game functions (5):** `game_malloc`, `game_free`, `realloc` (stubs at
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

```
python tools/bootstrap/interactive_matcher.py          # decide the 24 open addresses
python tools/bootstrap/apply_matches.py --write --partial   # apply the picks
ninja
ninja check
```

Open: the flags of the game's own code (ARM or Thumb per file, C or C++); library objects with data sections
or static functions, which are not linked from their archives yet.

The folder is a git repository, pushed to the private `hmatt1/trackmania_ds` on GitHub. It holds the vendor
libraries, headers and sources (`src/vendor`). Not in it: the ROM and the BIOS (`rom/`), generated folders
(`extract/`, `build/`), and Ghidra.

To start again from scratch:

```
tools/dsd init -r extract/config.yaml -o dsd-config -b build
python tools/bootstrap/auto_matcher.py
python tools/bootstrap/apply_matches.py --write --partial
python windows/old_names.py --write
python tools/configure.py
ninja
ninja check
```
