# Findings, 2026-11-12

What was learned about TrackMania DS's libraries on 2026-11-12, and the state the project was left in.

## State of the project

- The ROM rebuilds byte-identical: `build/trackmania.nds: OK`, SHA-1
  `cb3d7bc711edd63b3a079375bbab719d8f6f1ade`.
- The auto matcher is sure of 1,586 library functions.
- 27 library objects are linked from their real object files (`complete` in
  `dsd-config/arm9/delinks.txt`). The rest of the ROM is still copied from the original.
- Nothing under `tools/` was changed.

## Which libraries the game uses

| Library | Version | Where it comes from |
|---|---|---|
| NitroSDK | 4.1, build 30003 (`sdk_version` 0x04017533) | re-created, see below |
| NITRO-System | as in the project's libraries | prebuilt |
| CodeWarrior runtime (MSL C, MSL C++, NITRO runtime) | CodeWarrior 1.2/sp3 | prebuilt |
| CodeWarrior floating point library | `FP_fastI_v5t_LE.a` | prebuilt, but the matcher cannot read it |
| zlib | 1.2.2 | compiled from source in `src/vendor/zlib` |
| minizip `unzip.c` | 0.15, changed by the game's developers | `src/vendor/zlib/minizip` |
| Lua | as in `trackmania_lua/liblua.a` | prebuilt |

No other unidentified library was found. What the matcher leaves unclaimed in the library area is:

- 57 functions at `0x020052c8`-`0x02006dfc`: game code that the linker placed among the libraries (it
  refers to `config/tracks`, `config/vehicles`, `carParams`).
- 56 functions at `0x02027f9c`-`0x0202ab0c`: the floating point library. 23 are named by hand.
- A few dozen small ones between or inside known objects (C++ runtime helpers, Lua extras, and so on).
  `docs/library_objects_report.md` lists them by range. That report was written before the 4.1 work,
  so its counts for the eleven rebuilt SDK objects are slightly out of date.

Still open: `gx_vramcnt.o` has 5 functions the matcher finds ambiguous, and some C++ and Lua extras are
unmatched.

## minizip: the game's `unzip.c`

The 18 functions at `0x020351b8`-`0x02035d28` did not match stock minizip. Stock 0.15 (from zlib 1.1.3's
`contrib/minizip`) was downloaded and compared: the version is right, but the developers changed the
file. `src/vendor/zlib/minizip/unzip.c` and `unzip.h` now hold the game's version, and all 18 functions
match. It is linked into the ROM (`lib/NitroSDK/libminizip/unzip.o`, complete), so it is proven
byte-exact, code and data.

What the developers changed:

- It reads through the SDK's file system: an `FSFile` sits inside the `unz_s` state (136 bytes).
- A 1,024-byte read cache was added (`unz_seek`, `unz_read`), with its variables in DTCM
  (`0x027e03e8`-`0x027e0480`).
- New functions: `unzOpenCopy`, `unzCloseCopy`, `unzGetCurrentFileInfoMy`, `unzLocateFileMy`,
  `unzGetOffsetCentralDir`.
- `unz_file_info` was cut down to five fields.
- The CRC check was removed.
- A second end-of-archive signature, "SM", is accepted.
- Memory comes from the game's own allocator: `game_malloc` (`0x02077210`) and `game_free`
  (`0x02077200`).

Two things had to be worked around to link it:

- dsd does not allow one file name in two modules, so the DTCM variables are declared `extern` when
  `UNZ_DTCM_EXTERN` is defined (set in `src/vendor/zlib/build.py`).
- The thunks could not be called `malloc` and `free`: MSL already has those names.

## NitroSDK 4.1, re-created

No 4.1 package is at hand, only 4.0 (070220a) and 4.2 (071210). 4.1 came out on 2007-07-10, between them.

- Of the 789 SDK functions the matcher placed, 735 are the same in 4.0 and 4.2, 34 are the 4.2 code, 18
  are the 4.0 code, and 2 are neither.
- Those 20, plus three functions the matcher had not placed (`PM_GoSleepMode`, `RTC_GetDateAsync`,
  `MB_ReadSegment`), are in eleven source files.
- `src/vendor/NitroSDK-4.1/build.py` makes a 4.1 version of each file: the 4.2 file with the changes made
  after 4.1 taken out again. It compiles them with the SDK's own flags (mwccarm 2.0/sp1p2) and puts the
  objects into a copy of the 4.2 libraries. `manifest.toml` points `[lib.NitroSDK] prebuilt` at that copy.
- The eleven objects: `pm.o`, `external.o`, `card_spi.o`, `card_backup.o`, `wm_standard.o`, `wm_mp.o`,
  `wm_ds.o`, `mb_parent.o`, `mb_gameinfo.o`, `mb_wm_base.o`, `mb_fileinfo.o`.

`src/vendor/NitroSDK-4.1/README.md` has the details per file: which revisions were taken out, the address
ranges, and what linking each object needs.

### What is proven

- All 163 functions of these objects that the game has match the ROM: same code, same call targets.
- The data matches: every address word in those functions points where the object says (103 to own data,
  38 to own functions, 28 to other objects), and every `.data` and `.rodata` section the ROM has is
  byte-identical.
- `wm_ds.o` is linked in the normal build.
- The other ten were linked together in a trial, with stripping on and a keep list, and every output file
  was identical to the good build's.

### What is not proven

- Functions in these objects that the game does not use. The ROM has no copy, so the choice of changes to
  take out is unchecked for them.
- Seven tiny sections (40 bytes in all) that belong to such functions.
- Everything else in the SDK: it is the 4.2 version. Thumb libraries and the ARM7 side are untouched.
- Build 30003 may be "4.1 plus a patch": the game has `mb_wm_base.c` 1.17, dated twenty days after 4.1,
  but not `mb_fileinfo.c` 1.35 or `mb_parent.c` 1.58 of the same day.
- The 32Mb flash case in `card_spi.c` is reconstructed, not read from a 4.1 file. It does match the ROM.

So the folder is good for matching and rebuilding this game. It is not a faithful 4.1 for another game.

## Dead-stripping and `-nodead`

- The SDK puts every function in its own section, so a linker can remove single unused functions. The
  game's linker did.
- The project links with `-nodead`, which keeps everything. So a library object can only be linked whole
  if the game used all of it. With `-nodead`, linking `wm_standard.o` and `wm_mp.o` whole makes the ROM
  1,312 bytes too big.
- Without `-nodead` and with no keep list, exactly one function goes missing: `OS_DisableProtectionUnit`.
  It is in the ROM, but nothing in the project's records refers to it.
- With a keep list in the linker script the ROM is identical again:

  ```
  FORCE_ACTIVE {
      OS_DisableProtectionUnit
  }
  ```

- The linker's command-line form, `-force_active`, crashes this version (mwldarm 1.2/sp3). The list has to
  be in the linker script.
- dsd writes the linker script and has no option for a keep list. Making this permanent means a step in
  `tools/configure.py` that inserts the block, and removing `-nodead` from `manifest.toml`. Not done; it
  is waiting for a decision.

## What linking the ten objects also needs

Found in the trial of all ten. None is a fault in an object.

- **Padding after `external.o`.** The gap after its variables comes from the next object's alignment. The
  delinked piece that follows has none, so the script needs `. = ALIGN(32);` there.
- **The version string of `card_backup.o`.** `[SDK+NINTENDO:BACKUP]` at `0x02000bc4` is in a `.version`
  section, and the generated linker script has no line for it. Giving it one leaves `BuildInfo` in a
  piece nothing refers to, so `BuildInfo` joins the keep list.
- **Two false records in `relocs.txt`.** `from:0x02000ba0 to:0x020ed7c0` and `from:0x02000ba4
  to:0x020ed7d8` are the autoload list's place in the ROM file, not pointers to variables. The addresses
  fall inside `mb_gameinfo.o`'s variables, and dsd writes zeros there once that object is complete.
- **One function with two names.** `mb_fileinfo.o` calls `_start_AutoloadDoneCallback` (`0x02000aac`).
  dsd requires the name `AutoloadCallback` for that address, so the linker has to be given both.
- **The four `libmb` objects go together.** Each one's data sits right after the last one's.
- **Stripping is required.** With `-nodead` the four `libmb` objects do not link at all: they refer to
  functions the game does not have.

## Things about the tools worth remembering

- `python tools\bootstrap\auto_matcher.py --help` does not print help; it runs a full match. It only
  rewrites `build/automatcher_log.toml`.
- `apply_matches.py` takes `complete` from `delinks.txt` and writes `build/matched_link.toml`.
- A data range in `delinks.txt` has to end where the next symbol starts, or dsd refuses it.
- dsd looks up `BuildInfo` and `AutoloadCallback` by name. Renaming either breaks the ROM packing step
  with "BuildInfo symbol not found".
- After restoring `delinks.txt` or `matched_link.toml` from a backup, ninja may not notice (old file
  dates). Touch the files and run `python tools\configure.py` again.
- Paths in the linker script's memory lines are relative to the folder of the linker's `-o` file.

## Names added to `dsd-config/arm9/symbols.txt`

- The 18 `unzip.c` functions, `game_malloc`, `game_free`, `unz_last_read`.
- `PM_GoSleepMode` (`0x0201141c`), `RTC_GetDateAsync` (`0x02011910`), `RTC_GetDate` (`0x02011980`),
  `MB_ReadSegment` (`0x02017098`).
- `OSi_ThreadInfo` (`0x020e55b4`).

## Backups in the project root

`backup-before-cw12-20261111`, `backup-before-nns-20261112`, `backup-before-unzip-20261112`,
`backup-before-sdk41-20261112`.

## Open decisions and next steps

- Decide on replacing `-nodead` with a keep list. It is what lets the ten 4.1 objects, and any other
  partly-used object, join the normal build.
- The floating point library: 33 of its 56 functions are still unnamed.
- The 57 game functions among the libraries are decompilation work, not library matching.
