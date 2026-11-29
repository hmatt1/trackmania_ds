# TrackMania DS (USA): reverse engineering project

Set up on 2026-11-20 from `nds_bootstrapper` (see its `USAGE.md` for every step). The same day the work of the
old project `C:\Users\Matt\Projects\trackmania-nds\trackmania-decomp` was brought over (see "Brought over").

| | |
|---|---|
| ROM | `rom/TrackMania DS (U).nds`, game code CTRE, SHA-1 `cb3d7bc711edd63b3a079375bbab719d8f6f1ade` |
| ARM7 BIOS | `rom/bios7.bin` |
| NitroSDK | 4.1.30003. All 100 source-available objects TrackMania DS links are recreated in `src/vendor/NitroSDK/src` (starting from NitroSDK 4.0; `SDK41_CHANGES.diff` lists the 16 files changed to 4.1.30003) and built into `src/vendor/NitroSDK/lib/ARM9-TS/Rom` by `windows/build_sdk41.py` (`mwccarm` 2.0/sp1 + `nitro.h` PCH + `sdk41_longform`). Only `libdgt` (`hash2.o`, `hmac.o`) is binary-only |
| SDK headers | `src/vendor/NitroSDK/include` is a copy of the recreated 4.1.30003 headers (`NitroSDK_41_recreated\NitroSDK_4_1_30003\include`, with `specfiles`). `src/vendor/NitroSDK/HEADERS_PROVENANCE.tsv` says per file whether it is proven, taken from the change log or a guess |
| CodeWarrior libraries | DS 1.2 SP3 (`src/vendor/mw_D`) |
| NitroSystem | 2007-03-14a for fnd, g2d, gfd, snd (`src/vendor/nns_E`); 2007-03-14a `g3d` rebuilt from source (`src/vendor/nns_g3d`, built into `src/vendor/nns_E/libnnsg3d.thumb.a` by `windows/build_vendor_libs.py`; `TM_CHANGES.diff` lists the game's changes, each marked `TM`). Built with `mwccarm` 1.2 SP3 `-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`, matching all 68 `g3d` functions in the ROM byte-for-byte |
| Lua | `src/vendor/lua` (`liblua.a`; `TM_CHANGES.diff` lists the game's changes, each marked `TM`). All of Lua in the ROM, code and data, is built from this source and linked from `liblua.a`, so `ninja check` tests every byte of it (`windows/source_units.py` writes the units). `lua_Number` is an `int` holding fx32. The game's changes: a fixed-point math library (`lmathlib.c`; `math.pi` is 3.0); its own number conversion (`src/tm_number.c`, names ours); `print` writes nothing; no `loadfile`, `dofile`, `require`, `luaL_loadfile` or `lua_dofile`; no parser or lexer (`luaY_parser`, in `ldo.c`, raises "parser not loaded"; `luaX_init` does nothing; `lparser.c` is left out); `luaD_throw` does not call `exit`; `hashnum` hashes a number key as a `float`. Findings: `docs/2026-11-22_lua_game_changes.md` |
| zlib 1.2.2, minizip | `src/vendor/zlib` (`libz.a`, `libminizip.a`; `minizip/unzip.c` is the game's changed version). The game inflates only: the ROM has `adler32`, `inffast`, `inflate`, `inftrees`, `zutil` and `unzip`, all linked from their archives, so `ninja check` tests every byte of them (`windows/source_units.py`). Notes: `docs/2026-11-23_zlib.md` |
| Compiler profile | `mwccarm` 1.2 SP3 (`manifest.toml`). It gives the ROM's bytes for all 350 Lua, zlib and `unzip.c` functions (`python windows/compiler_test.py`; 1.2 SP4 differs in 3 functions, every other build in about 290) and all 68 `libnnsg3d` functions (`-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`). The flags of the game's own code are not verified yet |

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
```

`windows/objdiff_json.py` writes `objdiff.json` from `dsd objdiff` (287 units on 2026-11-28; objdiff rebuilds
a unit with `ninja <base_path>`). It leaves out the `base_path` of 15 units objdiff cannot use:

- the 14 ITCM/DTCM placeholder units ("Multi-module ITCM / DTCM linking" under "State"). The link does not use
  them and they are never built;
- `libdgt/sha1s-arm4cw`. In Nintendo's binary-only object, `DGTi_hash2_arm4_small` starts at `0x14` with the
  size of the whole `.text` (`0x294`), and objdiff refuses it ("Symbol data out of bounds: 0x14..0x2a8").

The report on 2026-11-28: 248 / 287 units complete, 1,747 / 7,395 functions matched (23.6%), 19.4% of the code.

**When something is off**

```
python windows/romdiff.py                     where the built ROM differs from the original
python windows/mapdiff.py                     the first object whose size is off in the link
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
does not fix: look at the code, then edit `symbols.txt` and go to step 2. The one known finding is
`luaV_execute` (see "Open, not blocking"); it stays.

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

### State of the store

Started fresh on 2026-11-20: dsd's data (author `dsd`) and 504 vtable labels (author `vtables`), no sessions.
The earlier store and its 21 sessions are beside it as `knowledge.db.bak-20261120` and
`sessions.bak-20261120`; delete them when they are no longer wanted.

More: the fork's `tools/workbench/README.md` (every option), and
`docs/2026-11-20_workbench_vtable_recommendation.md` (what was planned and what was built).

## State

- **The ROM rebuilds byte for byte:** `ninja`, then `ninja check` prints `build/trackmania_ds.nds: OK`.
- `dsd-config/`: 7,393 functions across main (5,740), ITCM (85), overlay 2 (742) and overlay 3 (826); **1,825 named
  (24.7%)** (main 1,791, ITCM 12, overlay 2 8, overlay 3 14), and **231 library objects** as units in
  `dsd-config/arm9/delinks.txt`.
- **All 231 of 231 placed library objects are linked from their archives** (`complete` in
  `dsd-config/arm9/delinks.txt`; 0 skipped by `windows/source_units.py`), with their data, strings, static
  functions, and ITCM/DTCM sections. That covers **1,750 / 7,393 functions (23.7%)** and **234.3 KB of the main
  module's 845.9 KB of `.text` (27.7%)**, plus **23.9%** of `.rodata`, **13.2%** of `.data`, and **52.5%** of `.bss`.
  The rest of the ROM is copied from the original: the game's own code, remaining ITCM/DTCM, and both overlays.
- **Multi-module ITCM / DTCM linking** (added 2026-11-25): the 7 objects whose sections span `ARM9` and
  `ITCM`/`DTCM` — NitroSDK's `os_irqhandler.o`, `os_irqtable.o`, `mi_dma.o` and `libnnsg3d`'s `anm.o`, `glbstate.o`,
  `maya.o`, `nsbca.o` — carve out their ITCM/DTCM ranges as placeholder delink units in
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
  `tools/bootstrap/lcf_keep.py` from `build/matched_link.toml`) names the functions the ROM has.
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
    `BuildInfo = _start_ModuleParams` (both crt0's), `SDK_OVERLAY_DIGEST = OverlaySignatures` (`fs_overlay`),
    `SDK_STATIC_BSS_START`/`_END` = dsd's `ARM9_BSS_START`/`_END` (`crt0`), `__sinit__ = ARM9_CTOR_START`
    (`staticinitialize`). They go at the end of `SECTIONS`: at the top the linker gives them 0. `source_units.py`
    also counts as defined the names of dsd's script that `relocs.txt` names (`link_time_const`);
  - `crt0.o(.rodata)` right after `crt0.o(.text)`, where Nintendo's script put the module parameters
    (`0x02000ba0`); dsd's script has no line for it. Three of the values, `SDK_AUTOLOAD_*`, are words of the module
    parameters that dsd's ROM step writes itself (wrong values there gave the same ROM); they are only for the link;
  - `card_backup.o(.version)` right after `crt0.o(.rodata)`: its version string `cardi_backup_assert`
    (`0x02000bc4`, 22 bytes), where Nintendo's script put every object's `.version`. A unit can only have the
    sections of `delinks.txt`'s header, so crt0's unit covers those bytes (it ends at `0x02000bdc`, not
    `0x02000bc4`), and `data_02000bdc` in `symbols.txt` ends the string for dsd. `source_units.py` takes a section
    placed here out of the unit and checks that a complete unit covers it.
- **SDK names for dsd's two default names:** `Entry` is `_start` and `main` is `NitroMain` in `symbols.txt` (crt0
  defines `_start` and calls `NitroMain`; dsd uses its names only in `dsd init`), and the link's entry is `-m _start`
  (`manifest.toml`).
- No game code is decompiled.

## What this build needs

`tools/dsd.exe` must be the build of `C:\Users\Matt\Projects\ds-decomp` with the two fixes of 2026-11-20
(its commits `f6d8627` and `77f7993`; also as patch files `fsend\dsd-init-thumb-branch-fix.patch` and
`fsend\dsd-delink-thumb-pointer-fix.patch`) and the `multidef` scope of 2026-11-24 (its commit `52205b2`;
`fsend\dsd-multidef-scope.patch`). The three are on ds-decomp's local `main` only. The `tools/dsd.exe` in this
repository is that build.

- **`multidef`** (new): a `symbols.txt` attribute, like `local` and `weak`, that dsd writes as ELF binding 13, the
  binding CodeWarrior gives a template copy; `weak` is 14, which loses to a library's later copy. The game's
  `throw_length_error` needs it ("State").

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

**1. Decide the remaining 14 open matcher addresses** (full-screen tool):

```
python tools/bootstrap/interactive_matcher.py          # full-screen (needs `pip install textual`, installed here)
python tools/bootstrap/interactive_matcher.py --cli    # plain prompts
```

It has no `--help`: any other argument starts it too. It writes only `build/interactive_matcher.toml`, and
running it again continues where you stopped.

**2. Apply the picks** with the sequence under "Matching" in "Commands". `apply_matches.py` reads
`build/interactive_matcher.toml` by itself: a pick names its address, and an object that gets its first sure
placement gets a unit. A unit already in `delinks.txt` is not changed by `apply_matches.py`.

**3. Before decompiling game code:**

- **objdiff is set up** (2026-11-28; see "objdiff" under "Commands"). `objdiff` and `objdiff-cli` 3.8.3 are on
  the PATH (`~/.cargo/bin`), and `configure.py` finds both through `windows/tools.toml`. It has nothing of the
  game's own to compare until game code is compiled from `src/`.
- **The flags of the game's own code are not verified yet.** The compiler build is confirmed (1.2 SP3), and we now
  have two strong clues:
  - `libnnsg3d` (rebuilt by the developers from NitroSystem 2007-03-14a) matches all 68 functions with
    `-O4,p -thumb -inline on,auto -DSDK_CODE_ARM`;
  - the game's copy of `std::__vector_common<true>::throw_length_error()` (`0x02006d48`) is Thumb and built without
    exceptions (`-thumb -Cpp_exceptions off`, with `-str pool` and *without* `-str noreuse`, which is still in
    `manifest.toml`'s `cflags` and changes load order).
- A first place to start: the 57 game functions at `0x020052c8` to `0x02006dfc`, which lie among the
  libraries (`docs/2026-11-12_findings_old_project.md`).

**Open, not blocking:**

- `gecom.o` in ITCM (`0x01ffe6a0`, non-complete) and a few `maya.o` ITCM helpers (`0x01ffe8a4`–`0x01ffea64`) are
  still delinked in ITCM.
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
  - The real fix is in dsd's function parser.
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

**If `dsd init` has to run again** (a dsd whose parser fixes `luaV_execute`, or a new config format), it is a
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

The Lua and zlib archives are in the repository; `python windows/build_vendor_libs.py` builds them again.
