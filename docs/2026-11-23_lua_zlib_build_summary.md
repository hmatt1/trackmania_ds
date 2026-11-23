# Lua, zlib, making the build test them, and what's still open

TrackMania DS decomp, 2026-11-22 to 2026-11-23. Commits on `main` (all pushed): `cdc9060`, `f32bdb8`, `24d23ad`,
`5c8cb23`, `34d7a0f`, `42134e7`, `a779fd1`, `e1a0e8a`, `db4623c`.

## Part 1: Matching Lua

### Starting point

- **The game's Lua.** TrackMania DS links Lua 5.0.2, kept in `src/vendor/lua` with the game's changes marked `TM` and
  listed in `TM_CHANGES.diff`.
- **fx32 numbers.** Every Lua file is compiled with `-prefix tm_prefix.h`, which makes `lua_Number` an `int` holding
  NitroSDK's fx32: 12 fraction bits, `1.0 == 0x1000`. The `double` at `lua.h:87` is a fallback that's never used.
- **Earlier work.** The old project had already adapted `lvm.c`, `ltable.c` and `ltablib.c` to fx32.
- **What wasn't proven.** The auto matcher had placed about 310 Lua functions, but nothing checked whole files, data
  included. Some changed functions it had placed by position only, not as exact matches.

### How we matched

- **Compare every function and every data section with the ROM.**
  - Compile a file exactly as `liblua.a` is built (mwccarm 1.2 SP3, `windows/build_vendor_libs.py`'s flags).
  - Compare each function at the address `symbols.txt` gives its name. Every call target and pointer word must
    resolve to the right symbol.
  - Then compare the file's data (string pool, tables) where the code's pointers put it.
- **Side-by-side disassembly** of our function and the ROM's whenever bytes differed.
- **The string pool as evidence.** CodeWarrior keeps all of a file's strings in one section. If a function is in the
  source but unused, the linker drops its code and its strings stay in the ROM. If the function was deleted from the
  source, its strings are gone too.
- **Pool alignment as evidence.** The linker starts each object's string pool on a 4-byte boundary. A string at an
  odd address right after another file's strings must belong to that file.

### File by file

**`lmathlib.c`: a fixed-point math library** (`0x0203ce30`–`0x0203cfe0`)

- **What the game has:** 7 functions (`abs`, `sin`, `cos`, `mod`, `sqrt`, `deg`, `rad`) plus `pi`.
- **`math.pi` is exactly 3.0** (`0x3000`): PI is truncated to an int before being made fx32.
  - sin and cos wrap the angle with `FX_ModS32(x, 6.0)`, turn it into an index with `(a << 16) / 6.0`, and read
    NitroSDK's `FX_SinCosTable_` (4096 fx16 `{sin, cos}` pairs).
  - So the period is 6.0, and `math.sin(1.0)` is about 0.866.
  - `deg` and `rad` multiply by two statics that `luaopen_math` computes with `FX_Div` and `FX_Inv`.
- **Names corrected.** `0x0203cf58` is `math_cos`, not `math_sin` (the registration table confirms it), and
  `0x0203ce90`/`0x0203ced0` are `rad`/`deg`.
- **Never called.** Nothing in the ROM or the overlays points at `luaopen_math`, so the game seems never to open the
  math library.
- **A ROM quirk kept as-is:** a negative angle indexes before the table. The source keeps it, with a comment so nobody
  "fixes" it.
- **What it took to match:**
  - **Inline helpers.** `FX_Mod` and `FX_MulInline` had to be inline functions, as in the NitroSDK headers: the
    compiler evaluates an inline call's arguments right to left, and the ROM shows that order.
  - **Function order.** Keeping the stock function order gave the ROM's order, because the compiler emits functions
    in reverse.
  - **Static order.** The two statics had to be declared in reverse of their ROM order. `ninja check` caught that;
    the per-function compare couldn't.

**`lbaselib.c`**

- **`print` writes nothing:** its three `fputs` calls are gone.
- **`loadfile`, `dofile` and `require` were deleted.** The game's `base_funcs` table has 22 entries (stock has 25),
  and their strings are missing from the ROM.
- **`require`'s helpers stayed in the source.** `getpath`, `pushnextpath` and `pushcomposename` are compiled but unused,
  so the linker drops their code, but their strings (`"too many marks in a path component"`, `LUA_PATH`) are in the ROM.

**`lauxlib.c`**

- **`luaL_loadfile` and `lua_dofile` were deleted.** The strings `"=stdin"`, `"@%s"`, `"r"` and `"rb"` are missing.
- **`errfile` and `getF` stayed, unused.** `errfile`'s string is still in the ROM.

**`ldo.c`**

- **`luaD_throw` doesn't call `exit`** after the panic function.
- **The game's `luaY_parser` stub is here.** It pushes `"parser not loaded"` and raises it.
  - It was first put in its own `lparser.c`. Linking showed its string sits at an odd address directly after
    `ldo.c`'s strings, so it is one of `ldo.c`'s strings.
  - String order agrees: a file's strings come out in the order its functions are emitted (reverse source order), so
    the stub is the first function in `ldo.c`.
  - **`lparser.c` is left out entirely:** the game has no Lua compiler.

**`llex.c`**

- Only `luaX_init`, which does nothing. The stock lexer is kept under `#if 0`.

**`ltable.c`**

- **`hashnum` hashes number keys as `float`:** it converts the key to float, adds `1.0f`, and hashes the float's bits.
- **This named `_fadd`** at `0x02028e20`. No library function has its bytes, so `windows/old_names.py` keeps the name.

**`tm_number.c` (new, file and function names ours)**

- **What it is:** the game's own number/string conversion, between `lundump.o` and `lvm.o`. It replaces
  `sprintf("%.14g")` and `strtod`.
- **Wiring:** `tm_prefix.h` redirects `lua_number2str` and `lua_str2number` to it, which also made `luaV_tostring`
  match.
- **`game_number2str`:** prints 1–5 fraction digits, truncated (`tostring(1)` is `"1.0"`).
- **`game_str2number`:** reads digits and up to 5 fraction digits, with no sign and no exponent (`tonumber("-1")` is
  nil).
- **One expression only matched in two steps:** `c = '0'; c += n >> 12;`.
- **The two functions had to be in reverse source order.**

**Other Lua files**

- **Stock:** `lapi`, `ldebug`, `lfunc`, `lgc`, `lmem`, `lobject`, `lstate`, `lstring`, `ltablib`, `ltm`, `lundump`
  and `lzio` already matched, code and data.
- **`lopcodes.o` is data only** (`luaP_opmodes`, read by `ldebug`).
- **Not in the ROM at all:** `lcode`, `ldblib`, `ldump`, `loadlib`, `lstrlib`, consistent with no compiler and no
  string library.

### Result

- **Every Lua function is exact.** The matcher places 321 Lua functions, all byte-exact, and mwccarm 1.2 SP3
  reproduces all of them (`compiler_test.py`: 350 Lua and zlib functions).
- **The game runs precompiled `.luac` chunks only.** It has no file loading, no output, no parser and no lexer.
- **Findings doc:** `docs/2026-11-22_lua_game_changes.md`.

## Part 2: Matching zlib (done by a subagent)

- **No game changes.** Everything zlib and minizip have in the ROM was already built from our source.
- **What the ROM holds:**
  - `adler32`, `inffast` and `inflate`. `inflate` keeps only 4 of its 9 functions, plus its fixed Huffman tables.
  - `inftrees`, without `inflate_copyright`.
  - `zutil`: only `zcalloc` and `zcfree`.
  - The game's changed `unzip.c` (minizip), with `unz_last_read`.
- **Not in the ROM:** `compress`, `crc32`, `deflate`, `gzio`, `infback`, `trees`, `uncompr`. The game only
  decompresses and checks no CRC.
- **What it learned:**
  - **The linker starts every section on 4 bytes**, even ones that declare 2.
  - **Unused objects can match by name.** `infback.o`'s statics share `inflate`'s names, so a placement by name lands
    on top of `inflate`. That's why `source_units.py` works from an explicit list of objects.
  - **`unzip.o` uses five DTCM variables**, which another module defines. `source_units.py` now checks every module's
    names before writing a unit.
- **Notes:** `docs/2026-11-23_zlib.md`.

## Part 3: Making the build test it all

### How the build links library code

- **`complete` units.** A unit marked `complete` in `delinks.txt` is linked from its library object instead of the
  ROM's bytes. dsd links `build/<unit>`.
- **Dead-stripping and the keep list.** The link runs without `-nodead`, so the linker drops unreferenced functions,
  as the original link did. `tools/bootstrap/lcf_keep.py` writes a `FORCE_ACTIVE` keep list from
  `build/matched_link.toml`, naming the functions the ROM has.
- **What the matcher can't do.** Its units carry `.text` only. It never links an object with data, and it only links
  partly used objects through its log.

### What was built

| Piece | What it does |
|---|---|
| `windows/source_units.py` | Works out each listed object's unit from the object and the ROM: functions and global data where `symbols.txt` names them, strings, tables and statics where the placed code points. Compares every section with the ROM and checks sections follow on as the linker places them. Adds a data symbol at each unit boundary, places data-only units (`lopcodes`) next to their neighbour, and adds the few names the matcher can't give. Covers all of Lua, zlib and minizip, then runs `link_units.py`. |
| `windows/link_units.py` | Puts every `complete` unit's object into `build/` and its row and keep list into `build/matched_link.toml`, from `dsd-config` and the archives alone. It picks the right archive variant (ARM/Thumb/`_TS`) by comparing bytes with the ROM. It's the one step needed after a pull. |
| `tools/bootstrap/apply_matches.py` | A complete unit that the matcher's log doesn't list keeps its earlier link row. |
| `windows/build_vendor_libs.py` | Builds `tm_number.c` into `liblua.a`. |
| `.gitattributes` | `dsd-config/** text eol=lf`. dsd writes LF and Python on Windows writes CRLF; Git now stores LF either way. |

### Problems solved on the way

- **Compiler order.** Reverse emission order for functions and statics, including `.bss` order.
- **dsd's data symbols.** dsd refused units whose last data symbol ran past the unit's end, so boundary symbols are
  added.
- **File order matters.** A data-only unit must sit next to its neighbour in `delinks.txt`, because the link takes
  object order from the file.
- **Binding 14.** CodeWarrior marks some globals with binding 14, so "global" means "not local".
- **Survives a from-scratch run.** `dsd init` rewrites `dsd-config`, so `source_units.py` runs after apply in the
  README sequence.

### How it was verified (each step)

- **`ninja check`:** the ROM is byte-identical to the original.
- **The linker map:** every byte of Lua's and zlib's code, tables, strings and variables comes from our objects, none
  from dsd's gap objects.
- **The from-scratch sequence** reproduces `dsd-config` byte for byte.
- **Rebuilding from nothing:** with `build/lib` and `build/matched_link.toml` deleted, `link_units.py` rebuilt all 88
  rows identically and `ninja check` passed.
- **`compiler_test.py`:** 350/350 functions with 1.2 SP3.

### Result

- **88 objects are linked from archives**, up from 65 at the start (44 used whole, 44 in part).
- **All of Lua, zlib and minizip are tested by the build.**
- **After a pull (Linux):**

  ```sh
  git pull
  python3 windows/link_units.py
  ninja
  ninja check
  ```

  The script was checked for Windows assumptions but hasn't been run on Linux.

## Still open

### From this work

- **Not run on Linux.** `link_units.py` hasn't been run on Linux.
- **The compare script lives only in the scratchpad.** It shows which function or section differs; `ninja check` only
  says the ROM is wrong. It's worth keeping in `windows/` for future matching.
- **`apply_matches.py` has diverged from `nds_bootstrapper`.** The change to keep complete units should go back there
  too.
- **`lcf_keep.py`'s binding filter is narrower than it should be.** It counts only bindings 1 and 2 as global.
  Harmless today, because our rows always carry explicit keep lists.
- **Two dsd oddities.** `luaV_execute` is cut into four pieces, and there's a fake 4-byte function at `0x0203afcc` in
  `ltablib`. Both sit inside complete units now, so the build isn't affected, but `symbols.txt` is still wrong there;
  the real fix is in dsd's function parser.
- **Unconfirmed at runtime.** Whether the scripts ever pass negative angles to `math.sin`/`math.cos`, or call
  `luaopen_math` at all. A workbench recording would tell.

### The 18 library objects that refer to names the build lacks

These are placed by the matcher but can't be linked from their archive, because they refer to a name `symbols.txt`
doesn't define at the time `apply_matches.py` decides. Up to three missing names are shown per object, as
`apply_matches.py` reports them. "Inner entry" means an entry point in the middle of an assembler routine that dsd has
only as a local `.L_` label, so code linked from the archive would be bound to the wrong place.

**Names `old_names.py` adds after `apply_matches.py` has decided (avoidable)**

1. `lib/NitroSDK/libos/os_mutex.o`: `OSi_ThreadInfo`
2. `lib/MW/MSL_C_NITRO_Ai_LE/strtoul.o`: `_ll_udiv`

**A name the build has nowhere**

3. `lib/NitroSDK/libos/os_system.o`: `SVC_WaitByLoop`

**CodeWarrior floating-point runtime (`FP_fastI_v5t_LE`): inner entry points**

4. `_d_add.o`: `__dsub_start`; inner entries `__dadd_start`, `_dadd`
5. `_d_dtof.o`: inner entries `__f_result_zero`, `__f_underflow`, `__f_very_tiny_result`
6. `_d_dtoi.o`: inner entry `_dfix`
7. `_d_dtou.o`: inner entry `_dfixu`
8. `_d_dtoull.o`: inner entry `_ll_ufrom_d`
9. `_d_itod.o`: inner entries `__d_itod_common`, `__d_utod_common`, `_d_itod`
10. `_d_mul.o`: inner entry `_dmul`
11. `_f_cmp.o`: inner entries `_d_cmp`, `_d_cmpe`, `_d_feq`
12. `_f_ftod.o`: inner entries `_f2d`, `_f_ftod`
13. `_f_ftoi.o`: inner entry `_ffix`
14. `_f_itof.o`: inner entries `__f_itof_common`, `__f_utof_common`, `_f_itof`
15. `_f_mul.o`: inner entries `__f_result_INF`, `__f_result_invalid`, `__f_result_x_NaN`
16. `_ll_mul.o`: inner entry `_ll_mul`
17. `_u32_div_f.o`: inner entry `_u32_div_not_0_f`
18. `ieee_status.o`: inner entries `__fp_status`, `__ieee_status`

### Wider project

- **Other libraries with data or static functions** (NitroSDK, NitroSystem, MSL) still aren't linked from their
  archives. `source_units.py` now handles any listed library, so the same approach should extend to them.
- **24 open matcher addresses** are waiting for decisions in the interactive matcher.
- **NitroSystem g3d** may be from the wrong release: only 26 of 149 functions match.
- **Game code isn't decompiled yet.** It needs objdiff set up and the game's compiler flags determined.
- **The workbench recommendation's open items:** getting indirect call targets into Ghidra, vtable annotations,
  overlay runtime numbers, and the deferred class tables.
