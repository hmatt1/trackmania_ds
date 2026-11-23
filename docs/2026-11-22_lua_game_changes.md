# The game's changes to Lua 5.0.2, and how they were found

Written 2026-11-22. TrackMania DS links Lua 5.0.2 built with its own changes. `src/vendor/lua` holds that source,
each change marked `TM` and listed in `src/vendor/lua/TM_CHANGES.diff`. This note says what the changes are, what
they tell about the game, and the methods and compiler behaviour that found them, for the next file to match.

## State

**All of Lua in the ROM is built from this source and linked from `liblua.a`.** Its 21 objects are `complete` units
in `delinks.txt`, so `ninja check` tests every byte of Lua's code, tables, strings and variables; the linker map
shows none of those bytes coming from the ROM's copy. The matcher places 321 Lua functions, all with the ROM's bytes,
and mwccarm 1.2 SP3 gives the bytes of every Lua and zlib function it places (`windows/compiler_test.py`).

| Lua source | State |
|---|---|
| `lapi`, `ldebug`, `lfunc`, `lgc`, `lmem`, `lobject`, `lopcodes`, `lstate`, `lstring`, `ltablib`, `ltm`, `lundump`, `lzio` | Stock (`ltablib`'s `TM` changes are older); `lopcodes` is data only (`luaP_opmodes`) |
| `lbaselib`, `lmathlib`, `ldo`, `ltable`, `lauxlib`, `llex`, `lvm` | The game's changes, see below |
| `tm_number` | The game's own file (name ours): the conversions between numbers and strings |
| `lparser`, `lcode`, `ldblib`, `ldump`, `loadlib`, `lstrlib` | Not in the ROM |

## The changes

**Numbers are fx32.** `tm_prefix.h` makes `lua_Number` an `int` holding NitroSDK's fx32 (12 fraction bits, `1.0 ==
0x1000`); `lvm.c`, `ltable.c` and `ltablib.c` were changed for it earlier. The `double` in `lua.h` is a fallback that
is not used.

**`lmathlib.c`: a fixed-point math library.** Seven functions: `abs`, `sin`, `cos`, `mod`, `sqrt`, `deg`, `rad`.

- `math.pi` is exactly 3.0: PI is cut to an int before it is made fx32. sin and cos repeat every 6.0, so
  `math.sin(1.0)` is about 0.866 and `math.deg(1)` about 60.2. Scripts were written against this.
- sin and cos read NitroSDK's `FX_SinCosTable_` (`0x020d438c`) with `FX_SinIdx` / `FX_CosIdx`. A negative angle gives
  a negative index and reads before the table; the source keeps that, it is the ROM's code.
- `mod` is `FX_Mod`, `sqrt` is `FX_Sqrt`, `deg` and `rad` multiply by two statics set in `luaopen_math`.
- Nothing in the ROM points at `luaopen_math`: the game seems never to open the math library.

**No files, no output, no compiler.** The game only runs precompiled chunks:

- `lbaselib.c`: `print` writes nothing (its `fputs` calls are gone); `loadfile`, `dofile` and `require` are removed.
- `lauxlib.c`: `luaL_loadfile` and `lua_dofile` are removed.
- No parser and no lexer: `lparser.c` is left out, and `llex.c` keeps only `luaX_init`, which does nothing (the stock
  code of both is kept under `#if 0`). The game's `luaY_parser` is a stub in `ldo.c` that pushes `"parser not
  loaded"` and raises it; see "How they were found" for why it is in `ldo.c`.
- `ldo.c`: `luaD_throw` does not call `exit` after the panic function.

**`tm_number.c`: the game's own number conversion.** `luaV_tostring` and `luaO_str2d` reach it through
`lua_number2str` and `lua_str2number` (set in `tm_prefix.h`), in place of `sprintf("%.14g")` and `strtod`. Its object
lies between `lundump.o` and `lvm.o` in the ROM, code and strings alike. What it means for scripts:

- `tostring` gives at least one fraction digit and at most 5, cut off, not rounded: 1 is `"1.0"`, 1/3 is `"0.33325"`.
- `tonumber` reads digits, a `.` and up to 5 fraction digits; no sign, no exponent: `tonumber("-1")` is nil.

**`ltable.c`: number keys are hashed as floats.** `hashnum` converts the key to `float`, adds `1.0f` and hashes the
float's bits (it calls `_f_itof` and `_fadd`). Stock code adds 1 to the number itself. This names `_fadd`
(`0x02028e20`): no library function has its bytes, so `windows/old_names.py` keeps the name.

## How they were found

- **Compare each function and each data section with the ROM.** Compile a file as `liblua.a` is built
  (`windows/build_vendor_libs.py`'s flags), then compare every function at the address `symbols.txt` gives its name,
  with every call and pointer resolved, and compare the object's data where the code's pointers put it. A function
  that differs points at a code change; data that differs points at strings that are missing or extra.
- **The string pool tells deleted code from unused code.** CodeWarrior keeps all of a file's strings in one section.
  When a function is in the source but nothing calls it, the linker drops its code and its strings stay in the ROM;
  when it was taken out of the source, its strings are gone too. So `require`'s helpers (`getpath`, `pushnextpath`,
  `pushcomposename`) and `lauxlib`'s `errfile` are still in the source, unused, while `luaB_require` and
  `luaL_loadfile` were deleted. The game's `base_funcs` table (22 entries, stock 25) agrees.
- **What the matcher does and does not check.** It compares functions with the pointer words masked, so it matched
  `lbaselib`'s functions while the strings were wrong; and it places a changed function by position only, not as
  exact. `ninja check` with the object linked from its archive is the test of a whole file.
- **Alignment tells which file a string is in.** The linker starts each object's string pool on 4 bytes; in the ROM
  every Lua pool does, but `"parser not loaded"` sits at an odd address (`0x020dc9d9`), straight after `ldo.c`'s last
  string. So it is one of `ldo.c`'s strings, and the stub is in `ldo.c`: a stub file of its own linked by
  `ninja check` shifted everything after it by 3 bytes (by 0x20 once `.bss` aligned to 32). A file's strings come out
  in the order its functions do (reverse source order), and `ldo.c`'s end with its first function's, then this one:
  the stub is the first function of the file, and its code comes after the rest of `ldo.c`'s.
- **A wrong match can block others.** The stock `lparser.o` and `llex.o` were each placed with one non-exact
  function, in spans that overlapped `lfunc.o`, so `lfunc.o` could not become a unit. With the stubs written, the
  matcher placed all three and `apply_matches.py` linked `llex.o` and `lfunc.o` from the archive by itself.

## Compiler behaviour (mwccarm 1.2 SP3, `-O4,p -thumb`)

- **Functions and statics come out in reverse source order.** The ROM's `luaopen_math` comes first because it is the
  last function of `lmathlib.c`; the statics `rad_per_deg` and `deg_per_rad` are declared in reverse of their ROM order.
  Keep the stock order of a file and the ROM's order follows.
- **An inline function's arguments are evaluated right to left; a direct call's left to right.** `math_mod` and
  `math_deg` / `math_rad` only matched with `FX_Mod` and `FX_MulInline` as inline functions, as in the NitroSDK
  headers: the ROM calls `luaL_checknumber(L, 2)` before `(L, 1)` and reads the static before the call.
- **How an expression is written can matter.** In `game_number2str`, `s[i++] = '0' + (n >> 12)` compiles to
  `adds r1, #48`; the ROM loads 48 into a register first, which `c = '0'; c += n >> 12;` gives. When one instruction
  differs, try the same arithmetic written in steps.
- **Order is checked by the link, not by comparing functions.** Comparing each function at its own address does not
  see the order they come out in (`tm_number.c` first had its two functions the wrong way round); `ninja check` with
  the object linked does. The matcher also uses source order, and listed the two functions only as alternatives
  until it was right.
- **Each function has a section of its own,** so the linker drops unreferenced ones, data too (`lapi`'s `lua_ident`).
  An object the game uses only in part needs a keep list naming the functions the ROM has, when it is linked from its
  archive.
- **CodeWarrior binds some globals as 14**, a processor-specific value (NitroSDK's `os_terminate_proc.o`): a tool
  that counts globals as binding 1 or 2 misses them. Not local (0) is the test.

## Linking an object from its archive

`windows/source_units.py` works each Lua unit out from the object and the ROM, so nothing is typed by hand:

- functions and global data are placed where `symbols.txt` names them; strings, tables and statics where the placed
  sections' pointers point; what the ROM does not have is left out, as the linker leaves it out;
- each placed section is compared with the ROM, and the sections of one kind must follow one another;
- **dsd needs a symbol at each end of a unit's data.** It sizes a data symbol to the next symbol and refuses a unit
  whose last data symbol runs past its end (`lapi`'s strings end where `lauxlib`'s begin, with no symbol there), so the
  script adds a `data_XXXXXXXX` symbol at each such boundary;
- **a unit with no code goes next to its neighbour in `delinks.txt`.** The link takes object order from the file:
  `lopcodes.o` (a table only) goes after `lobject.o`, whose table comes before it.

`windows/link_units.py` then puts every `complete` unit's object into `build/` and its row, with a keep list, into
`build/matched_link.toml`, from `dsd-config`, `symbols.txt` and the archives alone (the archive variant by the ROM's
bytes). Rebuilt from nothing it gives the matcher's 83 rows exactly. After a pull, it is the one step before `ninja`.


## Next

1. zlib the same way: 5 of its objects are not linked from the archive. List them in `windows/source_units.py`.
2. Small: dsd splits 4 bytes off a function in `ltablib` (`0x0203afcc` is `add sp, #4; pop {r4-r7, pc}`), and
   `luaV_execute` stays cut into four (README, "Open, not blocking"). Both lie inside units linked from the archive
   now, so neither changes the build.
