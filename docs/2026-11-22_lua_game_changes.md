# The game's changes to Lua 5.0.2, and how they were found

Written 2026-11-22. TrackMania DS links Lua 5.0.2 built with its own changes. `src/vendor/lua` holds that source,
each change marked `TM` and listed in `src/vendor/lua/TM_CHANGES.diff`. This note says what the changes are, what
they tell about the game, and the methods and compiler behaviour that found them, for the next file to match.

## State

| Lua source | State |
|---|---|
| `lapi`, `ldebug`, `lfunc`, `lgc`, `lmem`, `lobject`, `lstate`, `lstring`, `ltablib`, `ltm`, `lundump`, `lzio` | Code and data match the ROM (`ltablib` had its `TM` changes before) |
| `lbaselib`, `lmathlib`, `ldo`, `ltable`, `lauxlib`, `lparser`, `llex` | Matched on 2026-11-22, see below |
| `lvm` | All but `luaV_tostring`, which calls the game's own number-to-string function |
| The game's number conversion (`0x0203b6e8`, and `game_str2number` at `0x0203b758`) | Not written yet; probably one small source file of the game's, linked between `lundump.o` and `lvm.o` |

The matcher places 319 Lua functions, 318 with the ROM's bytes (the other is `luaV_tostring`). mwccarm 1.2 SP3 gives
the bytes of all 348 Lua and zlib functions it places (`windows/compiler_test.py`).

Linked from `liblua.a` (`complete` in `delinks.txt`), so that `ninja check` tests them: `lbaselib.o`, `lfunc.o`,
`lgc.o`, `llex.o`, `lmathlib.o`, `lstring.o`, `lzio.o`. The others are still copied from the ROM: the matcher's units
carry `.text` only, and an object with data needs a unit with every section (`windows/source_units.py` writes those).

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
- `lparser.c`, `llex.c`: no parser and no lexer. `luaY_parser` pushes `"parser not loaded"` and raises it; `luaX_init`
  does nothing. The stock code is kept under `#if 0`.
- `ldo.c`: `luaD_throw` does not call `exit` after the panic function.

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
- **Each function has a section of its own,** so the linker drops unreferenced ones. An object the game uses only in
  part needs a keep list naming the functions the ROM has, when it is linked from its archive.

## Next

1. The number conversion: `0x0203b6e8` (number to string: `snprintf` with `"%d."` or `"-%d."`, then the fraction
   bits) and `game_str2number`, then `luaV_tostring` in `lvm.c`.
2. Link every Lua object from `liblua.a`: `source_units.py` needs keep lists (`lapi`, `lauxlib` and `ldebug` have
   functions the ROM does not) and section ranges found from the object and the ROM instead of typed by hand. One
   command should also put every `complete` unit's object into `build/`, whoever made the unit: today only
   `apply_matches.py --write` does that for the matcher's units, so a pull that adds one needs the from-scratch
   sequence.
3. zlib the same way (5 of its objects are not linked from the archive).
4. Small: dsd splits 4 bytes off a function in `ltablib` (`0x0203afcc` is `add sp, #4; pop {r4-r7, pc}`); and
   `luaV_execute` stays cut into four (README, "Open, not blocking").
