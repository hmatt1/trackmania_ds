# TrackMania DS (USA): reverse engineering project

Set up on 2026-11-20 from `nds_bootstrapper` (see its `USAGE.md` for every step). The same day the work of the
old project `C:\Users\Matt\Projects\trackmania-nds\trackmania-decomp` was brought over (see "Brought over").

![The ARM9 code as a treemap: one tile per function, its area its size in bytes, grouped by main code, overlay and library; coloured matched and named, matched with a placeholder name, or differing in objdiff](docs/progress.svg)

`docs/progress.svg` is drawn from objdiff's report by `python windows/progress_treemap.py` (see "objdiff").

| | |
|---|---|
| ROM | `rom/TrackMania DS (U).nds`, game code CTRE, SHA-1 `cb3d7bc711edd63b3a079375bbab719d8f6f1ade` |
| ARM7 BIOS | `rom/bios7.bin` |
| NitroSDK | 4.1.30003. All 100 source-available objects TrackMania DS links are recreated in `src/vendor/NitroSDK/src` (starting from NitroSDK 4.0; `SDK41_CHANGES.diff` lists the 16 files changed to 4.1.30003) and built into `src/vendor/NitroSDK/lib/ARM9-TS/Rom` by `windows/build_sdk41.py` (`mwccarm` 2.0/sp1 + `nitro.h` PCH + `sdk41_longform`). Only `libdgt` (`hash2.o`, `hmac.o`) is binary-only |
| libsyscall | The game's own (Nintendo issued one per game; the SDK's generic `libsyscall.a` has 12 of its 2048 bytes): `src/vendor/libsyscall/svc_tm.s`, assembled by `windows/build_vendor_libs.py` (`arm-none-eabi-as`) into `libsyscall.a`, unit `lib/NitroSDK/libsyscall/svc_tm.o`, `0x02000000`..`0x02000800`, linked before crt0. The 18 Thumb stubs (`swi N; bx lr`) are instructions; the rest, per-game random filler and the secure area's marker `ff de ff e7 ff de ff e7`, is transcribed from the ROM |
| SDK headers | `src/vendor/NitroSDK/include` is a copy of the recreated 4.1.30003 headers (`NitroSDK_41_recreated\NitroSDK_4_1_30003\include`, with `specfiles`). `src/vendor/NitroSDK/HEADERS_PROVENANCE.tsv` says per file whether it is proven, taken from the change log or a guess |
| CodeWarrior libraries | DS 1.2 SP3 (`src/vendor/mw_D`) |
| MSL headers | `src/vendor/ARM_EABI_Support_DS1.2/msl` (MSL C and C++ of CodeWarrior for DS 1.2, `vector` revision 1.61.2.7 of 2004-04-05), the game code's include path (`manifest.toml`). With the DS 2.0 headers (`src/vendor/CW for NINTENDO DS V2.0`) 5 of the 38 functions of `src/resources/early_template_copies.cpp` differ |
| NitroSystem | 2007-03-14a for fnd, g2d, gfd, snd (`src/vendor/nns_E`); 2007-03-14a `g3d` rebuilt from source (`src/vendor/nns_g3d`, built into `src/vendor/nns_E/libnnsg3d.thumb.a` by `windows/build_vendor_libs.py`; `TM_CHANGES.diff` lists the game's changes, each marked `TM`). Built with `mwccarm` 1.2 SP3 `-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`, matching all 68 `g3d` functions in the ROM byte-for-byte |
| Lua | `src/vendor/lua` (`liblua.a`; `TM_CHANGES.diff` lists the game's changes, each marked `TM`). All of Lua in the ROM, code and data, is built from this source and linked from `liblua.a`, so `ninja check` tests every byte of it (`windows/source_units.py` writes the units). `lua_Number` is an `int` holding fx32. The game's changes: a fixed-point math library (`lmathlib.c`; `math.pi` is 3.0); its own number conversion (`src/vendor/lua/src/tm_number.c`, names ours); `print` writes nothing; no `loadfile`, `dofile`, `require`, `luaL_loadfile` or `lua_dofile`; no parser or lexer (`luaY_parser`, in `ldo.c`, raises "parser not loaded"; `luaX_init` does nothing; `lparser.c` is left out); `luaD_throw` does not call `exit`; `hashnum` hashes a number key as a `float`. Findings: `docs/2026-11-22_lua_game_changes.md` |
| zlib 1.2.2, minizip | `src/vendor/zlib` (`libz.a`, `libminizip.a`; `minizip/unzip.c` is the game's changed version). The game inflates only: the ROM has `adler32`, `inffast`, `inflate`, `inftrees`, `zutil` and `unzip`, all linked from their archives, so `ninja check` tests every byte of them (`windows/source_units.py`). Notes: `docs/2026-11-23_zlib.md` |
| dlmalloc 2.8.3 | `src/vendor/dlmalloc` (`libdlmalloc.a`; `malloc.c` unchanged, from github.com/DenizThatMenace/dlmalloc at `09c62f36`; the game's settings in `tm_dlconf.h`). The heap of `game_malloc`, `game_free`, `game_realloc` and `operator new`/`delete`: `0x0207d01c`..`0x0207ea1c` and its `.bss` are linked from the archive (`windows/source_units.py`), so `ninja check` tests every byte of them. Built with zlib's flags but `-inline on,auto`. Notes: `src/vendor/dlmalloc/README.md` |
| Compiler profile | `mwccarm` 1.2 SP3 (`manifest.toml`). It gives the ROM's bytes for all 350 Lua, zlib and `unzip.c` functions (`python windows/compiler_test.py`; 1.2 SP4 differs in 3 functions, every other build in about 290) and all 68 `libnnsg3d` functions (`-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`). The game's own code: `-O4,p -thumb -inline on,auto -str pool` with the SDK defines `SDK_TS SDK_4M SDK_ARM9 SDK_CW SDK_FINALROM SDK_FX_DYNAMIC_TABLE` (`manifest.toml`'s `cflags`), which give all 57 functions of `src/` (`0x020052c8` to `0x02006dfc`) |

`tools` and `manifest` are copies of `..\nds_bootstrapper`'s, taken on 2026-11-20 at its commit `4324fda`
(they were links before). Left out of the copy: Ghidra (650 MB) and every compiler build but the one this
game uses, `tools/mwccarm/1.2/sp3`. `tools/dsd.exe` is the ds-decomp build with three changes ("What this build
needs"). A change made in `nds_bootstrapper` no longer arrives here by itself, and the other way round.
`windows/compiler_test.py` and `windows/build_vendor_libs.py` still take the other compiler builds and the
licence file from `..\mwccarm`.

## Commands

All run in this folder, in PowerShell or Git Bash.

**Once per machine**

```
python --version                    Python 3.11 or newer
choco install ninja                 or any other way to get ninja on the PATH
pip install textual                 only for the full-screen interactive matcher
objdiff, objdiff-cli                on the PATH, for comparing compiled functions with the ROM's (here 3.8.3,
                                    in ~/.cargo/bin; windows/tools.toml finds them by name)
```

**Once per clone.** The repository does not hold the ROM, the BIOS or the `build/` folder, so a clone cannot
build until these are done:

```
mkdir rom                                            then put in it:
                                                     rom\TrackMania DS (U).nds   SHA-1 cb3d7bc711edd63b3a079375bbab719d8f6f1ade
                                                     rom\bios7.bin               the ARM7 BIOS, 16 KiB
tools\dsd.exe rom extract -r "rom/TrackMania DS (U).nds" -o extract
python windows/link_units.py                         the library objects of the complete units into build/
python tools/configure.py
ninja
ninja check                                          must print build/trackmania_ds.nds: OK
```

`dsd-config/` comes from the repository as it is. It is not made again with `dsd init` (see "dsd-config is
edited, not made again" below).

**Every day**

```
ninja                               build build/trackmania_ds.nds (runs configure by itself when needed)
ninja check                         compare its SHA-1 with the original
ninja -t clean                      remove what ninja built, for a full rebuild
grep -rn "REVISIT:" src --include=*.cpp --include=*.h
                                    what to come back to in the game's source: stand-ins, shapes only there to
                                    match, guessed types and object boundaries (src/vendor has none)
```

After a pull that changes `dsd-config/` (a unit linked from its archive added or changed), put `build/` in step first:

```
python windows/link_units.py        the object of every complete unit into build/, with its keep list
```

**Matching**

```
python tools/bootstrap/interactive_matcher.py           decide the open addresses, full-screen
python tools/bootstrap/interactive_matcher.py --cli     the same with plain prompts
python tools/bootstrap/apply_matches.py                 dry run: what apply would change
python tools/bootstrap/apply_matches.py --revert        put back the files of the last --write
```

To bring the matcher's result (and the picks) into `dsd-config/` as it is:

```
python tools/bootstrap/auto_matcher.py                  reads dsd-config/ as it is; names already given do not change what it finds
python tools/bootstrap/apply_matches.py --write --partial
python windows/source_units.py --write
ninja
ninja check
```

On the config of 2026-11-23 this changes nothing (checked). `apply_matches.py` stops with "changed since the auto
matcher ran" when `symbols.txt` was edited after the matcher ran: run the matcher again, don't use `--force`.

**objdiff**

```
ninja objdiff.json                  objdiff's project file (not tracked), made again when dsd-config changes
objdiff                             the GUI: open this folder as the project
objdiff-cli report generate -o build\report.json
                                    the progress report
python windows/progress_treemap.py  docs/progress.svg from build/report.json: one tile per function, area =
                                    bytes, coloured matched and named / matched, placeholder name / objdiff
                                    difference
```

`windows/objdiff_json.py` writes `objdiff.json` from `dsd objdiff` (objdiff rebuilds a unit with
`ninja <base_path>`). The ITCM/DTCM placeholder units ("Multi-module ITCM / DTCM linking" under "How the link
matches the ROM") are never built: each gets as `base_path` the linked object its `replace` lines in
`lcf_symbols.txt` name (`itcm/unk_02046e5c_itcm` → `build/src/graphics/graphics_manager.o`, `itcm/gecom_itcm` →
`gecom.o`, ...), and is `complete`. objdiff pairs the functions by name, so the report counts the ITCM code of
those objects (all 16 placeholders at 100%). Bytes the linker script reserves after an object's section
(`NAME = . after unk_020d2f14.o(.data)` in `lcf_symbols.txt`: the overlay digests 0x020e5444..0x020e54c0) are
not the object's: the unit's target becomes a copy of the delinked object under `build/objdiff_target` with the
section cut at the first such name (unk_020d2f14's `.data` is judged on its 240 bytes). That copy is made from
`ninja`'s delinked object when objdiff.json is written. It leaves out the `base_path` of the units objdiff cannot use:

- an object the link does not use (not in `build/objects.txt`);
- `libdgt/sha1s-arm4cw`. In Nintendo's binary-only object, `DGTi_hash2_arm4_small` starts at `0x14` with the
  size of the whole `.text` (`0x294`), and objdiff refuses it ("Symbol data out of bounds: 0x14..0x2a8").

**Matching game code** (`src/`; `windows/match.py`, the loop the units in `src/` were matched with)

```
python windows/match.py compile src/core/state_machine.cpp           the game's flags (from build.ninja) into build/match
python windows/match.py compare build/match/unk_020052cc.o 020052cc 02006600
                                                                each ROM function there and the object's with its bytes
python windows/match.py diff build/match/unk_020052cc.o vf10 02005ab0
                                                                side by side, the ROM's | the object's
python windows/match.py variants src/core/state_machine.cpp tries.py  try source changes without editing the file
                                                                (also header edits, every order of a block of
                                                                declarations with PERMUTE, --best N)
python windows/cw_try.py docs/tests/lookat_target_reload.cpp test
                                                                a test file with the game's flags: the code of its
                                                                functions (what a source shape compiles to)
python windows/multivariant.py src/overlay2/ov002_car_audio.cpp spec.py
                                                                every combination of a draft's transforms, hundreds
                                                                of renamed copies per compile of the unit, each scored
                                                                against the ROM (sweeps of use sites and forms)
python windows/probe.py src/overlay2/ov002_car_audio.cpp spec.py      delete a draft's statements one at a time (or apply
                                                                rewrites) and print the registers / stack offsets
                                                                regexes capture: which statement decides
python windows/add_unit.py src/lua/lua_ref.cpp 02070014 02070678 [.data lo hi] [.bss lo hi]
                                                                dry run: the unit for delinks.txt and the names it
                                                                gives symbols.txt (each ROM function takes the name of
                                                                the object's function with its bytes); --write to do it
python windows/place_names.py build/src/graphics/graphics_manager.o 02046e5c 02053314 [-w]
                                                                name by place instead, simulating the link (for units
                                                                with many copies that have the same bytes)
python windows/extern_names.py build/src/graphics/graphics_manager.o [--write]
                                                                the names the object uses for other files' functions
                                                                and data, put on dsd's placeholders ("Undefined" links)
python windows/data_refs.py build/src/graphics/graphics_manager.o 020dd440 020dd8e8 ... [--write]
                                                                after a link: what other code refers to in the unit's
                                                                data ranges; references into an item become add:
python windows/rename.py Unk_02053a78 LuaRef                   dry run: every line of src/ and dsd-config a rename
                                                                changes (mangled names parsed, lengths fixed)
python windows/rename.py Unk_02053a78 LuaRef --write           apply, ninja, ninja check, renamed symbols defined in
                                                                build/src (objdiff pairs by name); all put back on failure
python windows/rename.py Class::vf3 update                     a member of one class (uses through -> / . sorted out by
                                                                compiling a copy of src/; overrides: rename them in one --batch)
python windows/rename.py --batch renames.txt --write           `old new` per line, one check at the end; --revert undoes
                                                                the last --write
python windows/sync_symbol_names.py [--write]                  function names in dsd-config's symbols.txt that are not the
                                                                linked build/arm9.o's at that address and size (func_<address>,
                                                                mangling, D1/D2), copied from it; protected names (lcf, keep,
                                                                __sinit_<addr>, library locals) are skipped; after ninja and
                                                                objdiff-cli report generate, then ninja check again
python windows/sync_data_symbols.py [--write]                  the data and bss entries of symbols.txt made the linked
                                                                build/arm9.o's objects (name, address, size, local);
                                                                dsd's entries inside one become relocs.txt to:+add:
                                                                (objdiff pairs data by name and size); after ninja, then
                                                                ninja, ninja check and the report again
python windows/names_index.py [--check]                        docs/names_index.md: the old placeholder names that
                                                                docs/*_notes.md still use (Unk_<addr>, func_<addr>,
                                                                data_<addr>, Class::vfN, Class::unk_XX) to the current ones,
                                                                from the "Was ..." comments in src/; run after renames
python windows/stale_names.py [--write]                        comments in src/ that still use a renamed name (from
                                                                docs/names_index.md), with file:line and the new name;
                                                                --write fixes only the unambiguous ones; after
                                                                names_index.py, then review the diff
python windows/shadow_check.py [--missing|--superfluous]       parameters and locals that hide a class member or file-scope
                                                                name without a trailing _, and _ names that hide nothing
python windows/unit_bounds.py 02041e00 02042c00                 where objects can begin and end (==== lines): code and
                                                                data are in the same order, so a cut needs everything
                                                                the code before it uses (privately, vtables included)
                                                                to lie below what the code after it uses
```

In overlay 2 or 3, give `--ov 2` (or `--ov 3`) to `match.py`, `multivariant.py`, `probe.py`, `add_unit.py`,
`place_names.py`, `unit_bounds.py` and `data_refs.py`: they then read the overlay's bytes (`extract/arm9_overlays/ov00N.bin`, from `0x020ffe00`) and its
`symbols.txt`/`relocs.txt` next to the main module's, and write the overlay's files. The two overlays load at the same
address, so a tool works on one of them at a time ("Overlay units" below).

```
python windows/match.py --ov 2 compare build/match/unk_ov002_021019d8.o 021019d8 02101cd0
python windows/add_unit.py --ov 2 src/overlay2/ov002_quick_race_done_screen.cpp 021019d8 02101cd0 .data 0212c870 0212c9c0
                                                                the unit goes at the end of
                                                                dsd-config/arm9/overlays/ov002/delinks.txt (or before the
                                                                overlay's first unit after it)
python windows/unit_bounds.py --ov 3 020ffe00 02101a04          the cuts in overlay 3's code
```

**When something is off**

```
python windows/romdiff.py                     where the built ROM differs from the original (each run with its module:
                                              arm9 or ov002/ov003 and the RAM address)
python windows/mapdiff.py                     the first object whose size is off in the link (main, ITCM and each
                                              overlay compared on their own)
python windows/name_evidence.py 0x02077200    what library code calls an address, and by which name
python windows/source_units.py                the Lua and zlib units, worked out from their archives and the ROM: what --write would do
python windows/workbench_names.py             the names from the workbench (workbench_names.tsv): what --write would do
```

**Workbench** (the melonDS fork; "The workbench" below has the setup and the order to run these in)

```
python -m dswb.dsd_import dsd-config -o build\dsd_import.json --apply    dsd-config into the running workbench, after a review
python -m dswb.dsd_sync dsd-config --dry-run                             names given in the workbench: what the sync would write
python -m dswb.dsd_sync dsd-config                                       write them into dsd-config, check the build, import
python -m dswb.dsd_check --dsd dsd-config --sessions $env:WB_STORE\sessions
                                                                         where the recordings disagree with dsd's functions
python -m dswb.vtables --dsd dsd-config --extract extract --sessions $env:WB_STORE\sessions -o build\vtables.json
                                                                         vtables, their slots, call sites and constructors
```

**Rarely**

```
python windows/build_vendor_libs.py --check   rebuild liblua.a, libz.a, libminizip.a, libnnsg3d.thumb.a and compare with those in place
python windows/build_vendor_libs.py           write them
python windows/build_sdk41.py --check         rebuild the 100 NitroSDK 4.1.30003 objects from src/vendor/NitroSDK/src and compare
python windows/build_sdk41.py                 write them into src/vendor/NitroSDK/lib/ARM9-TS/Rom
python windows/compiler_test.py               which compiler build gives the ROM's bytes (about 5 minutes)
```

The last three need the compilers and licence file in `..\mwccarm`, which are not in the repository.

## The workbench

The melonDS fork at `C:\Users\Matt\Projects\melonDS` (`hmatt1/melonDS-with-decomp-tools`, branch
`decomp-workbench`) records what the game does while it runs: which code ran, every call, which overlay was
loaded, what wrote each byte. `dsd-config` says what the functions are; the workbench says what they do, and
where dsd's function list is wrong.

**Who owns what.** `dsd-config` owns names, sizes and modes: the build reads it and git tracks it. The
workbench's knowledge store gets them by import and holds what dsd cannot: recordings, evidence, annotations.

### Setup, once per PowerShell window

Run in this folder. Everything below then also runs in this folder.

```
$env:PATH        = "C:\msys64\ucrt64\bin;" + $env:PATH                     # the DLLs melonDS.exe needs
$env:PYTHONPATH  = "C:\Users\Matt\Projects\melonDS\tools\workbench\python"  # the dswb tools
$env:MELONDS_DIR = "C:\Users\Matt\Projects\melonDS\build"                  # where the tools find the running workbench
$env:WB_STORE    = "$env:MELONDS_DIR\workbench\CTRE_94fc15cb8376"           # this game's knowledge store and sessions
```

### The flow

**1. Start the workbench on the game.** Leave it running; the tools below talk to it.

```
& "$env:MELONDS_DIR\melonDS.exe" --workbench-only --api --no-record --kb "$env:WB_STORE\knowledge.db" "rom\TrackMania DS (U).nds"
```

- `--workbench-only` opens the workbench window with the game screen inside it, and hides the separate game
  window (it shows for a moment at startup; closing the workbench brings it back). For this run only: the
  View menu's settings are not changed. `-w` instead opens the workbench and keeps the game window.
- `--api` lets the tools connect.
- `--no-record` starts with recording off. Without it melonDS records from boot, with write history and data
  origin on as well, which slows the game and saves a session of every run. Turn recording on when there is
  something to record: Recording menu in the workbench, or Ctrl+Shift+R.
- `--kb` names the knowledge store, so the workbench and the commands below use the same one whichever melonDS
  build is started (without it: the store for this ROM under the folder of the `melonDS.exe` that runs, which
  for `build\melonDS.exe` is the same). Sessions are saved next to it.

**2. Bring the workbench up to date with `dsd-config`.** After every change to `dsd-config` (a pull, the
matcher, a hand edit):

```
python -m dswb.dsd_import dsd-config -o build\dsd_import.json --apply
```

It first prints a review: names of yours it would replace, functions it would remove. It takes about a
second, and running it when nothing changed writes nothing.

**3. Record while you play.** Turn recording on (Ctrl+Shift+R), play, turn it off. A session is saved into
`$env:WB_STORE\sessions` when recording is turned off or the game closes. Different menus, tracks and modes cover different code; both overlays (2 and 3) should run.

**4. Check the recordings against dsd's functions.**

```
python -m dswb.dsd_check --dsd dsd-config --sessions $env:WB_STORE\sessions
```

Each finding is a place where what ran contradicts `symbols.txt`: a call into the middle of a function that
came back (a function is probably missing there), a jump from one function into the middle of another (they
are probably one), a call or code that ran in no function. It only sees code that ran, and it reports, it
does not fix: look at the code, then edit `symbols.txt` and go to step 2.

**5. Name things in the workbench, then write the names into `dsd-config`.** Name functions and data dsd has
not named (`func_...`, `data_...`) in the workbench window. Then:

```
python -m dswb.dsd_sync dsd-config --dry-run      # what it would write
python -m dswb.dsd_sync dsd-config                # write, build check, import
git diff                                          # review
git add dsd-config workbench_names.tsv
git commit
```

The sync writes the names over dsd's default names, records them in `workbench_names.tsv`, runs `ninja` and
`ninja check` (and puts every file back if that fails), then does step 2.
- A name you gave in the workbench can be changed there and synced again.
- A name dsd has from elsewhere (the matcher, or given by hand in `symbols.txt`) is not replaced. The sync lists yours as a
  conflict and step 2 puts dsd's name back in the workbench. Rename such a function in `symbols.txt`.
- Once committed, the names are in `symbols.txt` like any other. `python windows/workbench_names.py --write`
  can still apply `workbench_names.tsv` by itself.

**6. Find the classes.** With some sessions recorded:

```
python -m dswb.vtables --dsd dsd-config --extract extract --sessions $env:WB_STORE\sessions -o build\vtables.json
```

The report lists the vtables, the function in each slot, the constructors that store each table, tables that
share slots (parent and child classes), and which table each indirect call went through. Add `--labels
build\vt_labels.json` and import that file in the workbench (File, Import static analysis) to see the tables
as `vt_<address>` labels.

More: the fork's `tools/workbench/README.md` (every option), and
`docs/2026-11-20_workbench_vtable_recommendation.md` (what was planned and what was built).

## How the link matches the ROM

For how far the project is, run `objdiff-cli report generate` ("objdiff" under "Commands"); this section
keeps no numbers. Every library object placed in `dsd-config/arm9/delinks.txt` is linked from its archive
(`complete`); the rest of the ROM is copied from the original.

- **Multi-module ITCM / DTCM linking** (added 2026-11-25): an object whose sections span `ARM9` and
  `ITCM`/`DTCM` (NitroSDK's `os_irqhandler.o`, `libnnsg3d`'s `gecom.o`, minizip's `unzip.o`, ...; the `replace` lines of
  `dsd-config/arm9/lcf_symbols.txt` list them all) carves out its ITCM/DTCM ranges as placeholder delink units in
  `dsd-config/arm9/{itcm,dtcm}/delinks.txt`. `tools/bootstrap/lcf_symbols.py` rewrites those placeholder lines in
  `build/arm9.lcf` via `replace` rules in `dsd-config/arm9/lcf_symbols.txt` (to `.itcm`, `.dtcm`, `.dtcm.bss`,
  `.rodata`, `.data`, `.bss`), drops the placeholder `.o` paths from `build/objects.txt`, and exposes `NNS_G3dGlb +
  offset` aliases for internal fields referenced by delinked game code. Three more NitroSDK objects
  (`mi_dma_gxcommand.o`, `os_cache.o`, `os_reset.o`) had only dead-stripped `.itcm` sections and link directly in
  `ARM9`.
- **NitroSystem `g3d` rebuilt from source** (2026-11-24/25): `src/vendor/nns_g3d` holds NitroSystem 2007-03-14a's
  `g3d` source with the game's changes (`TM_CHANGES.diff`: `NNS_G3dScrPosToWorldLine` in `util.c` computes `InvVP`
  directly using a local `mtx_inverse44_` instead of calling `NNS_G3dGlbGetInvVP`; `anm.c` sets
  `NNS_G3dFuncAnmMatNsBtpDefault`/`NNS_G3dFuncAnmVisNsBvaDefault` to `NULL` and places `NNSi_G3dAnmBlendMat` in ITCM;
  `maya.c` exports `calcTexMtx_` and leaves `texmtxCalc_flag{RS,TR,TRS}_` in ITCM). Built into
  `src/vendor/nns_E/libnnsg3d.thumb.a` by `python windows/build_vendor_libs.py` with `mwccarm` 1.2 SP3
  `-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`, matching all 68 `g3d` functions in the ROM byte-for-byte.
- **The game's own copy of `sbc.c`** (2026-12-05): `src/vendor/nns_g3d/src/sbc_tm.c` (the name is ours; ARM,
  `-nothumb`), unit `lib/NitroSystem/libnnsg3d/sbc_tm.o`: `.text` `0x0208100c` to `0x02081fd0`, ITCM `0x01ffcc58` to
  `0x01ffd97c`, `.data` `0x020e0e3c`, DTCM data `0x027e0128` to `0x027e0284` and DTCM `.bss` `0x027e08a4`, 18 functions.
  It is linked in the game's order (after `unk_02080cf4`), not with the library, and holds the SBC functions with the
  game's changes and the game's draw function `drawRenderObj` (was `func_01ffd518`; a sphere test against the camera, then the SBC run)
  where `NNS_G3dDraw` was. Of the library's `sbc.o` the ROM has `NNS_G3dRS` and `NNS_G3dRSOnGlb` only; both objects
  define the same function names, which mwldarm refuses for objects, so `sbc.c` is built with `-DTM_SBC_GLOBALS_ONLY`.
  `docs/2026-12-05_object_0208100c_notes.md` has the map, the changes and what `#pragma section` does (a function's
  code goes to the section of its first declaration; its static data to the section open where the data is defined).
- **C++ objects share copies** (linked 2026-11-24: `ios`, `locale`, `msl_thread`, `cxxabi_rtti`, `exceptionhandler`,
  `exceptionhandler-2`, `staticinitialize`). A template, inline function, vtable or typeinfo is in every object
  that uses it (CodeWarrior binds it 13, "multidef" in the linker's map), and the linker keeps the first copy in
  link order. `ios.o` and `locale.o` give the ROM nothing but such copies (their own functions are not used).
  `source_units.py` gives each copy to the first object in link order that has it, and a copy whose bytes are not
  the ROM's belongs to someone else:
  - **the game has its own copy of `std::__vector_common<true>::throw_length_error()`** at `0x02006d48`, built as
    Thumb without exceptions (`printf("Error: %s\n", "vector length error")`, then `abort()`), and linked before
    the libraries, so `msl_thread.o`'s calls go to it. `symbols.txt` names it with `multidef`: as a global the
    linker refuses `msl_thread.o`'s copy ("Multiply-defined"), and as `weak` (binding 14) `msl_thread.o`'s copy
    wins over it;
  - **code points 8 bytes into a vtable** (past the offset and typeinfo words). Such a reference is
    `to:<vtable> add:0x8` in `relocs.txt` (59 lines; dsd binds a reference to the symbol at `to:` and adds
    `add:`), so code left delinked names the vtable the object defines;
  - `cxxabi_rtti.o`'s data names (`_ZTVN3abi17__class_type_infoE` and the like), and `__sinit__` (crt0's static
    constructor table, dsd's `ARM9_CTOR_START`) in `lcf_symbols.txt`. `0x0202ac0c` was `__FindExceptionTable`;
    the library's name, which the matcher gives, is `_Z20__FindExceptionTableP13ExceptionInfoPc`.

  `python windows/mapdiff.py` also compares dsd's own names (`func_...`, `.L_...`): the map writes C++ names
  demangled, so a C++ object that grows shows at the next of them.
- **The link runs without `-nodead`.** The linker removes unused functions of library objects, as the
  game's linker did; a keep list in the linker script (`FORCE_ACTIVE`, written by
  `tools/bootstrap/lcf_keep.py` from `build/matched_link.toml`) names the functions the ROM has. Game code
  (`src/`) is kept by what refers to it; `dsd-config/arm9/keep.txt` adds the functions of game units nothing in the
  ROM refers to (empty now: `src/collision/collision_shape.cpp`'s destructors were listed until `src/collision/collision_world.cpp`, whose
  VTTs refer to them, linked).
- **No C++ exception tables: the link runs with `-Cpp_exceptions off`** (`manifest.toml`'s linker flags, since
  2026-11-24). The ROM has none (its `.exceptix` is empty, and none of the 25 action tables of the linked library
  objects is anywhere in it), while CodeWarrior's runtime and MSL C++ objects carry them (every MSL C++ variant
  does), and Nintendo's script places them (`ARM9-TS.lcf.template`: `* (.exception)`, `EXCEPTION`). With the
  option, the linker writes no tables and does not follow their references: `locale.o`'s tables name
  `std::exception::~exception[base]()`, which the ROM does not have, and which every mwldarm build here (1.2, 2.0,
  DSi) links without the option and none with it. No function of the ROM is there only through a table.
  `lcf_keep.py` also takes `.exceptix` out of dsd's `KEEP_SECTION`, as Nintendo's (which keeps only `.sinit`): kept,
  the index entries keep functions the ROM does not have (`__init_hardware`, `std::ios_base::sync_with_stdio`).
  Nintendo's SDK makefiles give `-Cpp_exceptions off` to the compiler only; the linker has the same option (a
  CodeWarrior project's setting would give it to both). The link prints no warnings. This let `__nitro_eabi_ini`,
  `semihosted_conso`, `nmwexception` and `cxxabi_alloc` be linked from their archives, and the C++ objects below.
- **The linker script gets what Nintendo's had and dsd's lacks** (`dsd-config/arm9/lcf_symbols.txt`, put into
  `build/arm9.lcf` by `tools/bootstrap/lcf_symbols.py`; `source_units.py` counts its names as defined):
  - values that SDK objects ask for by name, each read from the ROM (10: `os_arena`, `os_thread`, `os_interrupt`,
    `crt0`). `SDK_AUTOLOAD_DTCM_START` is one of them: DTCM's `symbols.txt` names `0x027e0000` `OS_IRQTable`, the
    variable there (`os_irqtable.o`'s `.dtcm`), and `0x027e03e0` `OSi_IrqThreadQueue` (`os_irqhandler.o`'s `.dtcm.bss`);
  - second names (6). dsd's ROM step reads `AutoloadCallback`, `BuildInfo` and `OverlaySignatures` from the linked
    ELF by name, and dsd refuses two names at one address: `AutoloadCallback = _start_AutoloadDoneCallback` and
    `BuildInfo = _start_ModuleParams` (both crt0's), `OverlaySignatures = SDK_OVERLAY_DIGEST` (`fs_overlay`),
    `SDK_STATIC_BSS_START`/`_END` = dsd's `ARM9_BSS_START`/`_END` (`crt0`), `__sinit__ = ARM9_CTOR_START`
    (`staticinitialize`). They go at the end of `SECTIONS`: at the top the linker gives them 0. `source_units.py`
    also counts as defined the names of dsd's script that `relocs.txt` names (`link_time_const`);
  - `crt0.o(.rodata)` right after `crt0.o(.text)`, where Nintendo's script put the module parameters
    (`0x02000ba0`); dsd's script has no line for it. Three of the values, `SDK_AUTOLOAD_*`, are words of the module
    parameters that dsd's ROM step writes itself (wrong values there gave the same ROM); they are only for the link;
  - `card_backup.o(.version)` right after `crt0.o(.rodata)`: its version string `cardi_backup_assert`
    (`0x02000bc4`, 22 bytes), where Nintendo's script put every object's `.version`. A unit can only have the
    sections of `delinks.txt`'s header, so crt0's unit covers those bytes (and the zeros after them, below), and
    `data_02000bdc` in `symbols.txt` ends the string for dsd. `source_units.py` takes a section placed here out of
    the unit and checks that a complete unit covers it;
  - the zeros `0x02000bdc`..`0x02003000` (2026-12-10): the game was linked with NitroSDK's clone boot script,
    `ARM9-TS-cloneboot-C.lcf.template` (`src/vendor/NitroSDK/include/nitro/specfiles`, also in `2.x/`), the only
    template with this layout. It keeps the static module's first 4 KB for "Common A" (libsyscall, crt0,
    `.version`), the next 8 KB for `* (.parent)` (code under `nitro/parent_begin.h`; this game has none, so the area
    is zero) and starts `OBJECT(NitroMain,*)` 12 KB in (`.= SDK_STATIC_START + 4 * 1024;`,
    `.= SDK_STATIC_START + 12 * 1024;`). `.data` agrees: the `-C` templates (`ARM9-TS-C`, `ARM9-TS-cloneboot-C`)
    reserve the overlay table's digest (20 bytes, `data_020e5444`) and one per overlay (`OverlaySignatures`,
    `0x020e5458`..`SDK_OVERLAY_DIGEST_END` `0x020e54a8`, 4 * 20), all zero in the ROM; `ARM9-TS.lcf.template` has
    none. (Download Play itself sends `files/download*.srl`, a separate child program.) `lcf_symbols.txt` gives the
    two statements with `ARM9_TEXT_START` (dsd's name for `SDK_STATIC_START`) after the `.version` line, a line kind
    of its own (`. = <expression> after <line>`, put after that line in file order), and crt0's unit covers the zeros
    (it ends at `0x02003000`), so dsd makes no gap object for them. The digests are the template's reservation too
    (`SDK_OVERLAYTABLE_DIGEST = .; . = . + 20; ...` after `unk_020d2f14.o(.data)`, the last `.data` object, as
    `name = expr after <line>` statements in `lcf_symbols.txt`; that unit's `.data` ends at `0x020e54c0`). With
    libsyscall built from `src/vendor/libsyscall`, the link copies no gap object from the ROM in the main module.
- **Overlay units** (2026-12-10): dsd delinks and links an overlay's units as it does the main module's: a unit in
  `dsd-config/arm9/overlays/ov00N/delinks.txt` (`complete`, with the sections of the overlay's header it owns) is
  compiled from `src/` and placed by `dsd lcf` in the `.ov00N` block of `build/arm9.lcf`, in `delinks.txt`'s order,
  with gap objects (`_dsd_gap@ov002_<n>.o`) for the rest. Nothing in `tools/configure.py` or the link needed changing;
  the matching tools needed `--ov N` (above). Overlays 2 and 3 both load at `0x020ffe00`, so an address alone does
  not say which one it is: `relocs.txt` says it with `module:overlay(2)`, `symbols.txt` names carry `ov002_`, and the
  tools read one overlay's files at a time. What the first unit (`src/overlay2/ov002_quick_race_done_screen.cpp`,
  `docs/2026-12-10_object_ov002_021019d8_notes.md`) showed:
  - the unit's files were named `src/unk_ov00N_<address>.cpp` (now `src/overlay2/ov002_<name>.cpp` and
    `src/overlay3/<name>.cpp`): the linker script names objects by file name only, so a file name must be unique in `src/`;
  - a vtable the unit owns needs a symbol at its start in the overlay's `symbols.txt` (`_ZTV<n>Unk_ov002_<ctor>`,
    else dsd's placeholder before it runs into the unit's range) and code that loads vtable + 8 becomes
    `to:<vtable> add:0x8 module:overlay(2)` in `relocs.txt` (dsd says so when it is missing);
  - copies of templates and inline functions the main module already has (`std::vector` `push_back`, ...) are bound
    13 in the overlay's object too, and the link keeps the main module's: the overlay's code calls `0x020b9448` as in
    the ROM. Copies only overlay code has would be the overlay's own;
  - `ninja check` compares the overlay files too (they are in the ROM), and `romdiff.py` names the overlay.
  Overlay 2 is the race and the editor, overlay 3 the front end (`docs/2026-12-10_overlays_survey.md`).
- **SDK names for dsd's two default names:** `Entry` is `_start` and `main` is `NitroMain` in `symbols.txt` (crt0
  defines `_start` and calls `NitroMain`; dsd uses its names only in `dsd init`), and the link's entry is `-m _start`
  (`manifest.toml`).
## What this build needs

`tools/dsd.exe` must be the build of `C:\Users\Matt\Projects\ds-decomp` with the two fixes of 2026-11-20
(its commits `f6d8627` and `77f7993`; also as patch files `fsend\dsd-init-thumb-branch-fix.patch` and
`fsend\dsd-delink-thumb-pointer-fix.patch`), the `multidef` scope of 2026-11-24 (its commit `52205b2`;
`fsend\dsd-multidef-scope.patch`) and the Thumb jump table fix of 2026-11-28 (its commit `bf20d22`;
`fsend\dsd-thumb-jump-table-copy-double.patch`). The four are on ds-decomp's local `main` only. The
`tools/dsd.exe` in this repository is that build.

- **`multidef`** (new): a `symbols.txt` attribute, like `local` and `weak`, that dsd writes as ELF binding 13, the
  binding CodeWarrior gives a template copy; `weak` is 14, which loses to a library's later copy. The game's
  `throw_length_error` needs it ("How the link matches the ROM").
- **Thumb jump table with a copied, then doubled index** (new): mwccarm 1.2 builds Lua's `luaV_execute` switch as
  `mov r0, r1; add r0, r0, r0; add r0, pc; ldrh ...; add pc, r0`, and dsd knew only `add r0, r1, r1` or a `mov`
  for 8-bit items. It now finds the table's 35 targets, so it parses the whole function: `delink` marks all four
  of its literal pools as data, and `init` makes it one function of `0xc08` (with the old build: four). Of the
  ROM's delinked objects only `lvm.o` changes.

Commit `92fa0f9` alone gets two things wrong for this game:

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
- 14 names the old project had and the matcher does not give (in `symbols.txt`; until 2026-11-23 a list in
  `windows/old_names.py`).
  Checked on 2026-11-20 with `python windows/name_evidence.py`, which reads how exactly matched library code
  refers to an address:
  - **Real library names, confirmed by the code that calls them (9):** `_ZdlPv` (14 references), `_Znwm` (6),
    `_Znam` (6), `_ZdaPv` (3), `OSi_ThreadInfo` (14), `_dsub` (42), `_ll_udiv` (12), `_ddiv` (6), `_fsub` (1).
  - **Names we made up for game functions (5):** `game_malloc`, `game_free`, `game_realloc` (stubs at
    `0x02077210`, `0x02077200`, `0x02077208` into the game's allocator), `game_str2number`, `unz_last_read`.
    The role is confirmed, the name is not the developers'.
- **Two names for one address.** The floating point library and the SDK's SVC calls define two global names at
  the same place (`_dadd` and `_d_add`). The matcher gives the one that carries a size (`_d_add`), and
  `apply_matches.py` adds the other names as labels. dsd binds every reference to an address to the function
  name, and for 26 of these functions library code calls only the other one (`_dadd` 58 times, `_d_add` never;
  `_f2d` 133 times; `_ll_mul` 69), so since 2026-11-28 the called name is the function in `symbols.txt` and the
  matcher's is the label. The ROM is the same either way (the archives define both); objdiff's strict view
  (`-c functionRelocDiffs=name_address`) compares the names: with `lvm.o`'s string pool (below), 29 more
  functions match there (2026-11-28).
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

Since 2026-12-16 the whole ARM9 binary (main, ITCM, DTCM, the four overlays) is built from source: `ninja check`
gives the ROM's SHA-1 with nothing copied from it, and objdiff gives 100% of the code (7381 functions, 589 units).
objdiff's "matched data" is 98.83% (211,060 of 213,560 bytes, 2026-12-21): symbols.txt has the compiler's data objects (`windows/sync_data_symbols.py`)
and the compiler's function names (`windows/sync_symbol_names.py`; the vtables pair once their slots' names are the linked
ones). What is left is the ITCM/DTCM placeholders' data: mwcc marks `.itcm.bss`/`.dtcm`/`.dtcm.bss` executable, so objdiff takes
them for code and cannot pair them with the placeholders' `.bss`/`.data`. Functions pair honestly: objdiff.json maps ITCM
`.text` to the compiled `.itcm` and the names symbols.txt keeps on purpose (`__sinit_<addr>`, `parse_format__printf`,
`AutoloadCallback`) to the compiler's. Only 59 functions (the FP library's assembly, crt0's data in `.text`, sha1s) count
as matched because their unit is `complete`. `ninja check` compares every byte either way.

What is left is understanding the code:

1. **Names.** On 2026-12-21 214 of objdiff's 1,217,190 code bytes still have a placeholder function name (about 1% of
   the game's own code on 2026-12-17, 97% at first). In the code (comments left out) 208 distinct `unk_<offset>` field
   names are left (in 205 files), 28 `func_` and 20 `data_` names and 44 distinct `vf<slot>` names; no `Unk_` type is
   left. Most of the fields are only written, never read, or stand-ins (each with a `// NOTE:`). The rule of "Names in
   `src/`" below holds: a name says what something is only where the code or a recording shows it. Each name given
   carries an `// EVIDENCE:` comment at its definition with what shows it (strings, Lua keys, SDK calls, callers,
   workbench sessions with their frame numbers) and the placeholder it replaces ("Was ..."), so the address can
   still be found with `grep`.
   Names in `symbols.txt` do not reach the ROM, but `dsd delink` gives them to objdiff's target objects and objdiff
   pairs functions by name, so a name changes in `src/` and `symbols.txt` together: `windows/rename.py`.
2. **Duplicated structs.** A class several files use has its one definition in a header next to the file that owns
   it (RaceTrack, RecordingManager, CarAudio, TrackScene, TrackPiece, HudTimer, Timer, CameraManager, EditorUi,
   OnScreenKeyboard, HotSeatRace, ...). On 2026-12-21 263 struct names are still defined in more than one file (616
   definitions; 794 before the headers), mostly a file's view (padding, the fields it reads, a
   `See src/...` pointer). A view stays where the header changes that file's object: template copies or inline
   functions emitted there, `name_table.h`'s two -1 temporaries, a member type the file reads differently.
3. **`REVISIT:` notes** (715 in 246 files on 2026-12-21, and 55 lines "REVISIT at ..." pointing to one of them):
   stand-in shapes and guessed types (about 570), object boundaries picked by best fit (about 40), unknown purposes
   (about 40). `grep -rn "REVISIT:" src --include=*.cpp --include=*.h`.
4. **objdiff's data figure**: the ITCM/DTCM placeholders' data (above).

## Notes from the first units (2026-11-28 .. 2026-12-01)

The auto matcher's open addresses are all decided, and the names are in `symbols.txt`
(`docs/2026-11-28_matcher_open_addresses.md` has the evidence for each).

**1. Before decompiling game code:**

- **objdiff is set up** (2026-11-28; see "objdiff" under "Commands"). `objdiff` and `objdiff-cli` 3.8.3 are on
  the PATH (`~/.cargo/bin`), and `configure.py` finds both through `windows/tools.toml`. It has nothing of the
  game's own to compare until game code is compiled from `src/`.
- **The game's flags** (2026-11-30): `-O4,p -thumb -inline on,auto -str pool`, with the DS 1.2 MSL headers, as
  `manifest.toml` has them. `src/resources/early_template_copies.cpp` (`0x02006600` to `0x02006dfc`, `.data` `0x020db6f4` to
  `0x020db760`, `.bss` `0x020e54cc`) is the
  first game unit built from source, `complete` in `delinks.txt`. What it showed:
  - `-inline auto` and one translation unit: written as two files with `-inline noauto` (and the helper classes'
    functions out of their class bodies), `loadTracks`/`loadVehicles` came out `0x128` bytes, not `0xcc`, and
    `append_realloc`, `allocate` and the helper's destructor differed. `-str noreuse` swaps the order of
    `throw_length_error`'s two literals;
  - most of a game unit is copies of inline functions and `std::vector` templates (binding 13); the linker keeps
    the first in link order, so the rest of the game calls these by their names (now in `symbols.txt`). The
    unreferenced copies the object also has (C2/D2, `~Unk_02006a40`, ...) are removed by the link;
  - placement `new` (`0x02006a80`) and `Unk_02006a40_Elem::addRef` (`0x02006768`) are ARM code: the source reads
    their definitions between `nitro/code32.h` and `nitro/codereset.h`;
  - its `.data` starts with two MSL strings (`"Memory allocation failure"`, `0x020db6f4`; `"Error: %s\n"`,
    `0x020db710`, which the whole game's inlined `__msl_error` calls use), then its own pool (`0x020db71c`);
    nothing before it uses them, so its copies are the first. `multidef` in `symbols.txt`, as in the object;
  - objdiff gives the unit 100% of its code and not its string pool (`@stringBase0` against dsd's
    `data_020db71c`; as for `lvm.o`). `ninja check` compares every byte.
- **`0x020052c8` to `0x02006600` are two more objects** (2026-11-30), `complete` in `delinks.txt`:
  - `src/core/startup_stub.cpp`: one empty function (`0x020052c8`, ARM) that `NitroMain` calls first. It is an object of
    its own: the next object's functions all come after its vtable's inline copies, and nothing inline is called
    from `NitroMain`'s object;
  - `src/core/state_machine.cpp` (`.data` `0x020db6a0` to `0x020db6f4`, `.bss` `0x020e54c0` to `0x020e54cc`, the first of
    each): `Unk_02006588`, a base class (the classes with vtables at `0x020e2088`, `0x020e2e88`, ... reuse its
    functions, and their constructors call its constructor), all ARM (`nitro/code32.h` after `<nitro.h>`). Its string `"cp%d"` (`0x020db6ec`) is not
    in `src/resources/early_template_copies.cpp`'s pool, so the two are different objects (one pool per object with `-str pool`).
  What it showed: `<nitro.h>` needs the SDK defines (now in `cflags`, without `SDK_CODE_ARM`: with it
  `codereset.h` switches to ARM). The game reads `FX_SinCosTable_` as `SDK_FX_DYNAMIC_TABLE` declares it (not
  `const`), so each sine is loaded before the next call. The vtables are named at their start (`_ZTV...`,
  `to:<vtable> add:0x8` in `relocs.txt`), as the README says for C++ objects. Ghidra's decompiles (the
  `ghidra` MCP server) and the workbench's call stacks were the starting points.
- **Names in `src/`** (2026-11-30): a name says what something is only where the code shows it directly; everything
  else is a placeholder that makes no claim (`Unk_<address>` for types, `func_<address>` for functions, `vf<slot>`
  for virtual functions, `unk_<offset>` for fields). The names that say something, and what shows it:
  - `Unk_02053a78` (a Lua value in the registry): `luaL_ref`/`luaL_unref` (`0x020705dc`, `0x02070628`);
    `first` is `lua_pushnil` + `lua_next` (`0x020700d0`), `next` is `lua_next` (`0x02070060`), `toString` is
    `lua_tostring` (`0x0207059c`), `type` is set from `lua_type` (`0x02070014`, 0 for nil), `L`/`ref` are the
    `lua_State` and the reference those use; `Unk_02060598_Obj::getGlobal` is `lua_gettable` on
    `LUA_GLOBALSINDEX` (`0x02053a78`);
  - `release` (`0x02044584`, `0x02044384`): decrements an entry's count, frees it at zero, sets the id to -1;
    `addRef`/`refCount`: the count those change; `getInstance`: creates the object on the first call;
  - `loadTracks`/`loadVehicles`, `tracks`/`vehicles`: they fill the vectors from the keys of `"tracks"` in
    `"config/tracks"` and of `"carParams"` in `"config/vehicles"`;
  - the MSL (`push_back`, `append_realloc`, ...) and NitroSDK names, from their headers;
  - `RAD_TO_IDX`/`RotY`: radians (`0x6488` is 2 pi in fx32) to NitroSDK's sine table, then `MTX_RotY43_`;
  - `src/lua/lua_ref.cpp` (`0x02070014` to `0x02070678`, `Unk_02053a78`'s 21 functions, Thumb): each is named
    by the Lua calls it makes (`get`/`getBool`/`getString`/`getNumber` by key or by index, `getType`, `has`,
    `count`, `inRange`, `isNil`, `topType`); `0x020704ec` reads elements 1 to 3 into three words and keeps a
    placeholder. `topType` is not inlined (its switch names every Lua type).
- **`0x02042750` to `0x020437a0` are four objects** (2026-11-30), `complete` in `delinks.txt`:
  - `src/core/game_state.cpp` (`.data` `0x020dd310` to `0x020dd334`): `Unk_02042750`'s `vf2` and `vf6`. The class
    (`src/core/state_machine.h`, shared with `src/core/state_machine.cpp`) has its vtable here, so the object starts with copies of
    its inline destructor and `vf3` (the ROM's `0x02042760` is `vf3`'s copy, not a function of its own);
  - `src/core/boot_state.cpp` (`.data` `0x020dd334` to `0x020dd35c`): `Unk_02042858`, derived from it, and
    `data_020dd334` (`1`, read by `0x020bf2a0` and others);
  - `src/core/state_machine.cpp` (`0x0204288c` to `0x02042a10`, no data) and `src/core/state_machine_states.cpp` (`0x02042a10` to
    `0x020437a0`, `.data` `0x020dd35c` to `0x020dd388`): `Unk_02042aa4` (`src/core/state_machine.h`), a table of `0x99`
    objects derived from `Unk_02042750`, each at the index in its `unk_04`; the second file has its constructor,
    destructor and vtable and `0x02042b70`, which creates 109 of them with `new`; the
    108 constructors it calls elsewhere are named `_ZN<n>Unk_<address>C1Ev` in `symbols.txt` (an `Unk_ov003_`
    prefix for overlay 3's). `src/core/state_machine.cpp` calls its `func_020429e8` on `data_020f3634`. The classes'
    bases are from their constructors' code: the constructor a constructor calls before it stores its vtable, or
    the vtables it stores when that one is inlined (all through `Unk_02042750`; 6 through `Unk_02006588`, now in
    `src/resources/name_table.h`; 11 classes in between, named after their constructors: `0x02112a20` and
    `0x0211113c` in overlay 3 are under 66 and 41 of them, `0x020bb914` under 26). Each declares the virtual
    functions whose vtable slots differ from its base's vtable.
  What it showed about the compiler:
  - a function defined below its caller is inlined too (`-inline auto`), so `0x02042b70` and `func_020429fc`, which
    it calls 109 times, are in two files (see "Inlining" below). The constructor of `Unk_02042858` is not inlined
    because it is in another object;
  - an object's `.data` is sorted by size: its 4-byte globals, then its vtables, smallest first. So a 4-byte word
    between two vtables, as `data_020dd334` is, starts an object. Items of the same size are not in the order of
    their definitions: the order depends on every name the file declares. When `src/core/state_machine.cpp` started to
    include `src/core/state_machine.h` (and with it `<vector>`), its three `.bss` words came out in another order, and
    their definitions are now in the order that gives the ROM's;
  - the copies of a vtable's inline functions are placed D1, the inline virtual functions, D0;
  - a class whose virtual functions are all inline or pure gets its vtable only where its constructor or
    destructor is used, for example by `delete` through a pointer to it.
- **`src/io/save_tables_save_check.cpp` and `src/io/save_tables_load.cpp`** (2026-11-30; `0x02041c40` to `0x02041e40`, no data, and
  `0x02041e40` to `0x02042750`, `.data` `0x020dd2e0` to `0x020dd310`), `complete`: `Unk_02042600`
  (`src/io/save_tables.h`), which creates ten objects of classes derived from `Unk_02042710` and the one
  `Unk_02042720` (`data_020ffdc8`). Its functions write each object's data to the object behind `data_020f362c` (its
  vtable slots 2 to 4) through `Unk_02041e40`, and read it back through `Unk_0204228c`. Both shift every bit through
  a register with the polynomial `0x04c11db7` and put a 16-bit word at the start of every block. It starts where the
  object before it ends, with that object's copy of `std::allocator<...>::allocate` (`0x02041bf0`) and its
  `"Memory allocation failure"` (`0x020dd2c4`, the end of its `.data`). What it showed:
  - the link drops functions nothing calls, not only the C2/D2 copies. The ROM has the vtable of `Unk_02042710` and
    its destructors' copies (`0x020425e0`, `0x02042710`), and the compiler makes them only where an object is
    deleted through an `Unk_02042710*`. No function in the ROM does that, so the source has a destructor for
    `Unk_02042600` that deletes the ten objects and is not called. It also puts the copies where the ROM has them,
    around the constructor;
  - `0x02041d50` (in the first file) calls the writer's `0x02041f34` (in the second), which the compiler would
    inline if they were in one file (see "Inlining" below).
- **`src/resources/name_tables.cpp`** (2026-11-30; `0x02043858` to `0x02046db4` (`0x02046e5c` since "Accuracy"), `.data` `0x020dd390` to `0x020dd440`, an
  empty `.bss`), `complete`: two class templates from `src/resources/name_table.h`, explicitly instantiated for ten tag
  types. `Unk_020069f8_T<T>` is a table of named, counted entries (a singleton; find, load, free, and a name made
  lower case with `/` and `\` replaced); `Unk_020069b8_T<T>` holds an id into it. The classes `src/resources/early_template_copies.cpp`
  had (`Unk_020069f8`, `Unk_020069b8`, `Unk_02044310`, the table and its element) are now instances of these, from
  the same header, and that unit still matches. The constructor of every tag's table is byte for byte the same
  (`0x020067b0`, `0x02044860`, ...), which is what showed it is one template. The tags are named after their
  table's `s_instance` (`0x020e54cc`, `0x020f35f0` to `0x020f3610`). The element's first field is a class of its
  own (`Unk_02080fc4`, a name kept in the pool at `data_020fc3e0`): the function `symbols.txt` called
  `Unk_02006a40_Elem`'s destructor (`0x02080f9c`) is that class's. What it showed:
  - explicit instantiations come out in the reverse of their order, and a class's functions in the reverse of
    their order in the class body (not of their definitions); the source has the tables' instantiations before
    the handles', to get the ROM's order (handles first, tag 1 to 10, then the tables, tag 10 to 1);
  - the table's `free` and `load` call `vector::at`, `size` and the element's constructor and assignment, where
    `find` inlines `getInstance`. The source gets that by putting their work in inline functions of the table
    (`Unk_02006a40::func_02044d1c`, `func_02044db4`). It is not a limit on how deep the compiler inlines (a test
    file inlines a small function two levels down); likely the templates' functions are not instantiated yet when
    `free` and `load` are compiled, which come first in the object;
  - members nothing calls (some tags' constructor from a name, or `0x020444e4`) are dropped by the link;
  - the template's `s_instance` is a copy in every object that uses it (the first in link order is kept: the
    object at `0x0203efe0` has nine, `build/src/core/early_template_copies.o` one). An object that has such copies needs a `.bss` range in
    `delinks.txt` even when the link keeps none of them (here `start:0x020f3614 end:0x020f3614`);
  - copies with the same bytes (the eight table constructors, two `size()`s) can only be told apart by their
    place in the ROM: `add_unit.py` now prefers, among such copies, the first one in the object and never gives
    one name twice; the constructors' names are from the tag functions next to them.
- **`src/core/startup_globals.cpp`** (2026-11-30; `0x020437a0` to `0x02043858`, `.data` `0x020dd388` to `0x020dd390`),
  `complete`: four small functions (an fx32 added to or taken from a field, two getters that are in vtables of
  classes defined elsewhere, a setter of three DTCM globals) and two globals other objects read. It is an object of
  its own: its 4-byte globals come after the previous unit's data, and `build/src/resources/name_tables.o` sorts its 2-byte constants
  first, so they cannot be at the start of that one. It includes `<nitro/fx/fx.h>`, not `<nitro.h>`: `gx.h`'s
  `static vblank_count` would be in its `.data`.
- **`src/graphics/layer.cpp`** (2026-11-30; `0x0203df5c` to `0x0203ff90`, `.data` `0x020dd130` to `0x020dd228`,
  `.bss` `0x020f35e0` to `0x020f3618`), `complete`, all ARM code: `Unk_020f35e0`, the singleton whose vtable slot 0
  starts the game (loads overlays 1 and 3, reserves room in the ten tag tables, creates the other singletons, reads
  the region from `raw:sku.bin`) and slot 1 runs the state table once per elapsed frame; its abstract base
  `Unk_020dd174`; the loading screen's sprites; and the copies of the tables' and `std::vector`'s templates the
  object needs. `src/core/state_machine.cpp` and `src/core/state_machine_states.cpp` now call `0x0203e0a8` and `0x0203e0f4` as its members;
  `build/src/resources/name_tables.o`'s `.bss` range moved to `0x020f3618`. What it showed:
  - `vf0` calls each table's `getInstance`, `getUnk04` and `reserve` through a static inline `reserve(n)` of the
    table template (`src/resources/name_table.h`): inlined into `vf0`, its own calls stay calls (why is not understood:
    `docs/2026-11-30_mwcc_compiler_behaviour.md`), and their copies come out after `vf0` in the ROM's order. `Unk_02006a40::reserve` is ARM code
    in the ROM, so the header defines it inside a `code32.h` block;
  - the compiler inlines a function that one call uses always, one that two or more calls use only while it is
    small (about 15 statements), and statements that make no code count (`((void)0)`, an `SDK_ASSERT` in a
    FINALROM build). `0x0203e19c` calls the three sprite setters (`0x0203e434` ...), twice each, where they would be
    inlined: the file has `#pragma auto_inline off` around them (14 `SDK_ASSERT`s in each give the same bytes; what
    the original had is not known);
  - registers: of the locals that live across calls, the one given its value last gets `r4`, the next `r5`, and a
    value read through an inline function counts as given later than one read from the global. `0x0203e19c` reads
    `data_020ffc5c` through `Unk_020ffc5c_get()`;
  - the order of the deferred template copies at the object's end depends on the source's structure, not on names:
    a user constructor defined in the class body (here the resource table's, `Unk_0204c114_T<Unk_020f3614>`, which is
    declared there and defined after it) pulls its members' destructors ahead, and `<list>` included before `<vector>` puts the
    list's constructor ahead of the vectors' `allocate`. Where two copies have the same bytes (`D1`/`D2`, `C1`/`C2`)
    the name in `symbols.txt` decides which one the link keeps, so it has to be the one the ROM's place shows;
  - data order: vtables come in `.data` in the reverse of the order their inline functions' copies are emitted,
    which follows the order the classes are defined in (the base before the file class); 4-byte globals come in the
    reverse of their definitions, but the last one last; a template's static members in the reverse of the order the
    file first refers to them. The tables' `s_instance` copies are in the ROM in the order of their tags, which
    `vf0` does not give: an unused inline function refers to them in that order first.
- **`src/network/network_game.cpp`, `src/network/network_barrier.cpp` and `src/network/network_barriers.cpp`** (2026-11-30; `0x0203ff90` to
  `0x020416bc`, `0x020416bc` to `0x02041998`, `0x02041998` to `0x02041c40`; `.data` `0x020dd228` to `0x020dd29c`,
  to `0x020dd2c4`, to `0x020dd2e0`; the first also `.rodata` `0x020da114` to `0x020da12c`), `complete`, all ARM
  code: `Unk_020f3618` (`data_020f3618`, which `Unk_020f35e0::vf0` creates), the network game's state. It keeps the
  four players' last states (position, two direction vectors packed to 16 bits a component, flags): where
  `data_020ffc5c`'s `func_02095580` is true the game sends all four as message 5, elsewhere its own player's as
  message 4; their names; a table of member
  functions by message type; and (`unk_A4`) a table `Unk_02041ab0` of `Unk_020418d0`, which sends a message and
  waits until every player has answered it. Messages go through `data_020ffc5c` (`src/network/network_link.h`). A player
  who left shows `"NetErrorLeft"`. `data_027e0bb4`, the players, is a `std::vector`. `src/core/ref_counted.h` now holds
  the counted base and pointer that `src/core/state_machine.cpp`, `src/graphics/layer.cpp` and the new files each had. What it
  showed (more in `docs/2026-11-30_mwcc_compiler_behaviour.md`):
  - three files: the waiting object's and the table's functions are one or two lines and never inlined, and each
    file has a mark in `.data` (the string pool `0x020dd278`, the vtable `0x020dd29c`, the table's `allocate` string
    `0x020dd2c4`);
  - registers: in loops, the order of the locals' declarations (all at the top of the function, C style) decided
    them where no order of assignments did (`0x02040f70`, `0x020408d8`); `int type = *(u32*)msg` (a conversion)
    swaps two registers against `u32` (`0x02041170`);
  - `0x02040b5c` calls the copy of a player's state (`0x02040ed4`) four times, where the handlers inline the same
    assignment: a second `#pragma auto_inline off` (see "Inlining" below);
  - the two `{0, 8, 16}` tables in `.rodata` come out in the reverse of the order their functions are compiled, and
    the ROM has the other order: `0x0204037c` copies a `static const` (`s_shifts`) defined before `0x020404ac`. A
    guess;
  - the runtime's `__ptmf_null` (`0x020d9344`, an empty member function pointer) is now named in `symbols.txt`; the
    waiting object's vtable has a virtual base, so its references are `add:0xc` and `add:0x20`.
- **`src/graphics/graphics_manager.cpp` and `src/graphics/graphics_manager.h`** (2026-12-01; `.text` `0x02046e5c` to `0x02053314`, 466
  functions, Thumb except `vf6`/`vf7`; `.init` `0x020d37dc`; `.rodata` `0x020da12c` to `0x020da154`; `.ctor`
  `0x020db5f0`; `.data` `0x020dd440` to `0x020dd8e8`; `.bss` `0x020f56c0` to `0x020f56e8`; DTCM `.bss`
  `0x027e049c` to `0x027e0504`, the first 8 bytes since 2026-12-10), `complete`: `Unk_020dd464`, the 0xb80-byte graphics and text manager NitroMain
  creates (singleton `data_020e54c4`; 83 vtable slots, of which its abstract base `Unk_020dd5c8` declares 79 pure),
  with VRAM/BG modes, glyphs, palettes, lights and fog; ten resource tables (`Unk_0204c114_T`, one class per table,
  `getInstance` in `Unk_02050174_T`), which load models and animations from `"graphics/"` files through counted
  objects; about 210 MSL template copies. Matched by six parallel workers by address range, then merged. Shared
  headers gained the counted pointer's `T*` constructor and copy assignment (`src/core/ref_counted.h`) and four id
  members (`src/resources/name_table.h`). `0x02046db4`/`0x02046e28` (`std::operator+`, `string::replace`, copies other files
  call) stayed a gap: in `build/src/resources/name_tables.o` they came out before its last template copies, not after (now placed,
  see "Accuracy"). What it showed
  (details in `docs/2026-11-30_mwcc_compiler_behaviour.md`):
  - inlining a body is all or nothing for its calls: one call that stays a call (here `getInstance`) keeps every
    call in that body a call. The tables' `get` ends `return Handle(k, flag, e.unk_0C);` for that reason;
  - template copies come out in the order their classes are first instantiated; unused hook functions
    (`func_tables`, `func_u32`, `func_classes`) give the ROM's order, a guess at what the original source did;
  - data items are sorted by size with an unstable heapsort, which explains the shuffles of equal-size items; the
    order of the nine zero temporaries needs an unused `func_tables_standin`;
  - enum-typed local arrays stay in memory (`vf2`); `0x020498cc` needed its callee's second argument;
  - the unit's ITCM code (vtable slot 10, `0x01ff8484`, the HBlank handler, `std::sort`'s loop) was not decompiled
    then: it linked from the ROM, with `func_01ff897c_standin` making its template copies (built from source since,
    see "Accuracy"); `std::sort`'s `shuffle` at `0x020dd724` is named in `symbols.txt` so the ITCM code keeps it;
  - the root class is a class template (the destructor copies' order needs it);
  - linking: `windows/extern_names.py` names the outside things the object refers to; identical copies are named
    by their place (the object's order equals the ROM's), and data other files reach (X's vtable, an `allocate`
    string, a table's `s_instance`) is named as the object names it.
- **`src/network/network_link.cpp`** (2026-12-01; `0x02095370` to `0x020957d0`, no data), `complete`, ARM: the message layer
  `Unk_020ffc5c` (`data_020ffc5c`) that `src/network/network_game.cpp` sends and receives through, now declared in full in
  `src/network/network_link.h`. It has two backends: while `unk_00` is 0 every call goes through the vtable of the object
  behind `data_020f35ec`; while it is set, through small functions on `data_020ffadc` (`0x0208a048`..), with a bit and
  a frame counter per player kept here. The receive function's first out-parameter is the sender's player number
  (`src/network/network_game.cpp` had the two names swapped), and it writes the length as a halfword into a word. What it showed:
  the backend calls take the send call's fourth argument along (it stays in `r3`), and `func_02095484` inlines
  `func_02095370`.
- **Shared headers** (2026-12-01): the objects several files use are declared once, in a header named after the
  object (`src/graphics/graphics_manager.h`, `src/sound/audio_manager.h`, `src/network/wireless_layer.h`, `src/io/file_system.h`, `src/graphics/debug_draw.h`,
  `src/network/wifi_backend.h`, `src/menus/text_table.h`, `src/graphics/brightness_fade.h`, `src/race/player_manager.h`, `src/overlay2/ov002_race_hud.h`,
  `src/graphics/visual2d_sprite.h`) or after the unit that defines it (`src/graphics/layer_list.h`: `Unk_020f35e0`; `src/network/network_game.h`:
  `Unk_020f3618`), in place of each file's own partial copy. Merging the copies showed:
  - `Unk_020dd464_87C` (the graphics manager's objects) is `Unk_02070894`, the objects `Unk_020f35e0` shows; the
    overlay's `Unk_02120074_Obj` is the player class `Unk_027e0bb4_Elem`; `data_020f361c` is the save tables
    `Unk_02042600` (`src/core/state_machine.cpp` read it as a union of 16-byte records); `data_020e54c4` is the graphics
    manager (`Unk_020dd5c8*`; `src/core/state_machine.cpp` had a `u32`); `func_02057a08`'s argument is an `Unk_02057d90`;
  - `func_0203e19c`'s last argument is a `u8`: the graphics manager's `vf50` takes it as one, and the ROM passes it
    on without masking;
  - a header read before a unit's `nitro/code32.h` makes its inline functions (and the template copies its classes
    need) Thumb: `src/graphics/layer_list.h` puts its classes in a `code32.h` block, and `src/graphics/layer.cpp` includes
    `src/graphics/graphics_manager.h` where `Unk_02070894` was defined, after its `code32.h`;
  - `Unk_020f3614` (`src/graphics/layer.cpp`, singleton `0x0203fcac`) is an 11th resource table:
    `Unk_0204c114_T<Unk_020f3614>` (tag `Unk_020f3608`; merged later, see "Accuracy" below);
  - `ninja` did not rebuild a unit when only a header it includes changed. On Windows it does now:
    `tools/configure.py` compiles with `-MD -gccdep`, mwccarm writes the headers each unit reads to
    `build/src/<unit>.d` (the object is the same), and ninja keeps them (`ninja -t deps <object>`). Under wibo it
    stays off (the paths would be Windows ones), so there, touch the `.cpp` files after editing a header.
- **Accuracy** (2026-12-01):
  - names: `symbols.txt` now gives every address in the source units the name the link gives it (checked by
    comparing each entry with `build/arm9.o`). It had `0x020463d8`/`0x02046688` under the tag `Unk_020f3604` where
    their code is `Unk_020f3600`'s (they use its `s_instance` and constructor), `0x02046d8c` as `__vec_deleter<...,
    allocator>` where it is `allocator&`, `data_` names for nine `s_instance`s, thirteen `allocate` strings,
    `Unk_020da150_T<int>::n` and `s_shifts`, an MSL string under the old untemplated `Unk_020069b8`, and three
    entries that are a vtable + 8 (now `_ZTV12Unk_020dd464`, `_ZTV12Unk_020dd5c8`, `_ZTV14Unk_020dd714_TI...E`,
    referred to with `add:0x8`). The eleven `data_027e0...` inside `NNS_G3dGlb` are gone: `relocs.txt` refers to
    `NNS_G3dGlb` plus the offset, and `lcf_symbols.txt` no longer needs them;
  - `relocs.txt`: the overlay numbers in `unk_0203df5c`'s pools are `kind:overlay_id` (the object has
    `OVERLAY_n_ID` there), and a `bl` inside `vf2` (to `0x0204ab0a`) no longer has a relocation (the compiler
    resolves it);
  - objdiff: what is left of its differences in the source units is the compiler's own names (`@stringBase0` plus
    an offset, `@1234`) and a bug of objdiff 3.8.3 (a Thumb `bl` to the function right after the caller counts as a
    branch inside it). With the fix (`arm-branch-pc-bias` of hmatt1/objdiff, `..\objdiff-thumb-bl-repro`) every
    source unit is 100% in the report;
  - `Unk_020f3614` is the resource table `Unk_0204c114_T<Unk_020f3614>` (tag `Unk_020f3608`): its entries are
    `Unk_0204d0f4_T`, its singleton `Unk_02050174_T` (`0x0203fcac`, ARM here). The template's constructor,
    `s_instance` and `getInstance` moved to `src/graphics/graphics_manager.h`; nine names in `symbols.txt` changed with it;
  - `0x02046db4`/`0x02046e28` (`std::operator+`, `string::replace`) are `build/src/resources/name_tables.o`'s last copies. Nothing in
    the unit calls them, so the source asks for them with a stand-in: copies come out a round at a time (those a
    copy needs after those already asked for), and two chains of unused template functions, 4 and 5 deep, ask for
    `operator+` and then `replace` after the vectors' last copies. Fewer levels give another order;
  - five functions and globals declared in two files each are declared once (`src/graphics/brightness_fade.h`,
    `src/graphics/graphics_manager.h`, and two new headers, `src/core/vec2.h` and `src/race/race_state_machine.h`); `func_0208a344` returns its
    buffer;
  - `unk_02046e5c`'s ITCM code, `0x01ff842c` to `0x01ff9748`, is built from source: `vf10`, `0x01ff8484` (the camera
    setup), the frame code `0x01ff897c` (`Unk_020dd464::func_01ff897c`, which `NitroMain` calls each frame), the HBlank
    handler `0x01ff95a0` and `std::sort`'s copy `0x01ff95f4`; its function-local statics are `.itcm.bss`
    (`0x01ffff20`..`0x01ffff58`: a flag, a guard, a matrix). `#include <nitro/itcm_begin.h>` gives the object an
    `.itcm` and an `.itcm.bss`, which two `replace` lines in `lcf_symbols.txt` put over the placeholder
    `itcm/unk_02046e5c_itcm.o`. `0x01ff831c` (the VBlank handler `NitroMain` sets, with its globals at
    `0x027e0480`..) and its DMA callback `0x01ff8428` are another object's. The stand-in `func_01ff897c_standin` is
    gone. `docs/2026-12-01_func_01ff8484.md` has what each part of the source is for; in short:
    - `0x01ff8484` needs `(const VecFx32*)(u32)&target` for the look-at target (`docs/tests/` has the test that
      found it), two inline functions for degrees to a sine/cosine index, and `dy` before `dx`;
    - the frame code reads the next element through the counted pointer's `operator T*()` (`.ptr` loses a reload),
      its bit fields are declared from bit 0 up (the compiler allocates them so), and the two loops at its end are
      inline functions (in the body, `clear()`'s temporaries take other stack slots);
    - an inline function's out-of-line copy is in the section of the first function that needs it and comes after
      the last one. The ITCM block stands after `vf34` and before `func_0204ab30`, so that the copies the frame code
      shares with `.text` code stay `.text` ones where the ROM has them; `std::sort` is first instantiated there,
      so its copy is `.itcm` (Thumb: the header was read in Thumb);
    - the statics reshuffled equal-sized data: `func_tables_standin` stands before `func_0204d574` (for
      `.rodata`'s three vectors) and creates the nine temporaries in a new order, read off one compile (the sort
      compares sizes only, so the permutation of a set of equal-sized slots is fixed and can be inverted).
    From `0x01ff8484`'s and the frame code's code: `Unk_020538ec` is a camera (aspect, near, far, field of view, the
    camera matrix), `Unk_02057d90` a layer with a viewport, and the layer's elements have four types (1 models,
    2 `Unk_02070894`, 3 BG-backed objects, 4). `windows/match.py` reads ITCM functions too (`itcm.bin`,
    `itcm/symbols.txt`);
  - `__arraydtor$<n>` (`0x020532b8`) is named by the compiler with a counter that changes when the file does:
    after editing `src/graphics/graphics_manager.cpp`, take the number from `build/src/graphics/graphics_manager.o`.
- **Inlining** (2026-11-30): the game's code has no `#pragma` except the ones in `src/graphics/layer.cpp` and
  `src/network/network_game.cpp` above. The
  size rule found there was checked against the two cases below
  (`docs/2026-11-30_mwcc_compiler_behaviour.md`):
  - `0x02041f34` has one caller in its two files, and a function called once is always inlined, so that split is
    needed;
  - `func_020429fc` is called 109 times, where the limit is 8 to 12 statements. With 5 `SDK_ASSERT`s added it is not
    inlined, and one file `0x0204288c` to `0x020437a0` matches every function in the ROM's order. So for that pair a
    split and one file with code-free statements both fit; the split is kept.

  Two calls the compiler would inline with the game's
  flags (`-inline on,auto`) are calls in the ROM: `0x02042b70` to `func_020429fc` (`0x14` bytes, 109 times) and
  `0x02041d50` to `0x02041f34`. What was tried, each against the ROM's bytes:
  - the compiler's limits: a small function is inlined into a caller of any size (up to 160 calls), defined before
    or after it, directly or through another inline function, under every `-inline` setting with `auto`
    (`deferred`, `[no]bottomup`, `level=0` to `8`); the help's statement that only `deferred` inlines a function defined
    after its caller does not hold for this build;
  - other builds: of the 21 `mwccarm` builds held, 1.2 SP4 gives what SP3 gives, every other one far fewer of the
    235 functions;
  - `-inline on` (no `auto`, the compiler's default) for the game's code: the standard library's templates are then
    not inlined (`grow_by` into `append_realloc`, `0x02043668`, and copies in `build/src/core/early_template_copies.o` and
    `build/src/resources/name_tables.o`), and neither is the Lua wrapper's constructor, which the ROM has inlined into its callers
    (`build/src/lua/lua_ref.o`): those need `auto`. No header has an inlining pragma;
  - so `0x02042b70` and `func_020429fc` are in different files: the file with `0x02042b70` needs `auto` for its
    vector templates. Both cuts the data allows give every function (`0x02042a10`, used, or `0x02042aa4`, with the
    destructor and vtable in the first file);
  - for `0x02041d50` both a file of its own (cut at `0x02041e40`, used, or `0x02041f34`) and `-inline on` for the
    whole of `src/io/save_tables_save_check.cpp`'s old range give every function. The cut is used, so that all the game's code builds
    with one set of flags.

**Open, not blocking:**

- **objdiff's `diff` view shows `luaV_execute`'s five calls to `Arith` as different** (its report gives 100%, also
  with `-c functionRelocDiffs=name_address`). It is objdiff's: it takes a call whose target, symbol address plus
  addend, lies in the calling function for a branch inside it, and a Thumb `bl`'s addend is the PC's `-4`. In
  dsd's object `Arith` is right after `luaV_execute`, at `+0xc08`, so `0xc08 - 4` lands in it; `lvm.o` has
  `Arith` in a section of its own. The same shows wherever a delinked function calls the one after it.
  `luaV_execute` was cut into four functions until 2026-11-28 (see "What this build needs"); it is now one, with
  `lvm.o`'s 53 relocations in `relocs.txt`, `Arith` `local`, and `lvm.o`'s string pool (`@stringBase0`,
  `0x020dcd3c`, `0xc9` bytes) one symbol in `symbols.txt` that its loads reach with `add:`.
- 4 of the 14 old names (`_dsub`, `_fsub`, `_ddiv`, `_ll_udiv`) are real library names the matcher cannot
  give, because the library has no size for those entry points. So is `_fadd` (`0x02028e20`): no library
  function has its bytes; the game's `ltable.c` calls it, and it is kept as a name given by hand.

The folder is a git repository, pushed to the private `hmatt1/trackmania_ds` on GitHub. It holds the vendor
libraries, headers and sources (`src/vendor`), and the Ghidra project `my-ghidra-project/` (its database holds the
ROM's code; close Ghidra before committing it). Not in it: the ROM and the BIOS (`rom/`), generated folders
(`extract/`, `build/`), and Ghidra itself.

### dsd-config is edited, not made again

`dsd init` ran once (2026-11-22, with the fixed `tools/dsd.exe`). Since then the committed `dsd-config/` is
the source: names, false references and units are changed there, by hand or by the tools above, and committed.
Nothing runs `dsd init` on it again. Each edit is checked with `ninja check`, which must print
`build/trackmania_ds.nds: OK`. If it does not, `python windows/romdiff.py` shows the differing bytes and
`python windows/mapdiff.py` the first object whose size is off.

**Names.** `symbols.txt` is where names live: give or change a name there (by hand, from Ghidra, or with the
workbench's `dsd_sync`) and commit it.

**False references.** `relocs.txt` lists what dsd takes for pointers and calls. Sometimes a plain number looks like
an address and dsd takes it for a pointer; delete that line and commit. Deleted so far: `from:0x020d74dc` (a table
of numbers counting up; `0x020ef022` looked like a pointer into `ansi_files.o`); `from:0x02000ba0` and
`from:0x02000ba4` (crt0's module parameters: the autoload list, which the loaded image holds where `mb_gameinfo.o`'s
variables later are, until `.bss` is cleared; dsd's ROM step writes these words itself); `from:0x02000b74` (`init_cp15`'s `0x027e0021`, the DTCM base with its size code for
the CP15 register; crt0's own object has no relocation there).

**If `dsd init` has to run again** (a new dsd or config format), it is a
one-time move, not part of the daily flow. Commit everything first: git holds the old config, and the work is
carried across from it.

```
tools\dsd.exe init -r extract/config.yaml -o dsd-config -b build    overwrites dsd-config/ with dsd's default names
python tools/bootstrap/auto_matcher.py
python tools/bootstrap/apply_matches.py --write --partial
python windows/carry_names.py --write                               the committed names (git HEAD), and the false references deleted again
python windows/source_units.py --write
ninja
ninja check
git diff dsd-config                                                 what the new dsd changed; hand edits other than names and deleted references are not carried
```

Last checked end to end on 2026-11-22 with the dsd in `tools/`: it gave back the `dsd-config/` of then, byte for byte.

The Lua, zlib and dlmalloc archives are in the repository; `python windows/build_vendor_libs.py` builds them again.
