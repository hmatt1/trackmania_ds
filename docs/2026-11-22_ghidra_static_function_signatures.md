# Proposal: signatures for static library functions in Ghidra

Status: idea, not built. Written 2026-11-22.

## The problem

Analysis > Parse ATC Headers (`tools/bootstrap/ghidra_scripts/ParseAtcHeaders.java`) gives Ghidra the
types and function signatures of NitroSDK, Lua and zlib. It reads the headers named by the `types`
keys of the `[lib.*]` tables in `manifest.toml`, and applies each prototype to the function in the
program that has the same name.

Headers only declare a library's public functions. Its private (`static`) functions are written
only in the `.c` file that uses them, so the script never sees them, and they get no signature.
They are still real functions in the ROM.

Example: the function at `0x0203cfc4`. Ghidra shows

```c
undefined4 func_0203cfc4(lua_State *param_1)
{
  int n;

  n = luaL_checknumber(param_1,1);
  if (n < 0) {
    n = -n;
  }
  lua_pushnumber(param_1,n);
  return 1;
}
```

- `luaL_checknumber` and `lua_pushnumber` have full signatures: both are declared in headers.
- `lua_State *param_1` is Ghidra's own guess from how the parameter is used. An applied prototype
  would have named it `L`.
- `undefined4` means "4 bytes, type unknown": nothing told Ghidra the return type.

By its body this is `math_abs` in `src/vendor/lua/src/lib/lmathlib.c`. (The source was stock Lua's,
with `fabs`, when this was written; the game's fixed-point version below has since been written and
matches the ROM.)

```c
static int math_abs (lua_State *L) {
  lua_Number n = luaL_checknumber(L, 1);  /* TM */
  if (n < 0) n = -n;
  lua_pushnumber(L, n);
  return 1;
}
```

Every function Lua offers to scripts is written this way (`math_*`, the string functions, the base
library), all with the shape `int name(lua_State *L)`. How many of them are in the ROM has not
been counted.

## Why not fix it by hand in Ghidra

Ghidra is a view of the repository, not a place to keep decisions:

| What | Where the truth is | How it reaches Ghidra |
|---|---|---|
| Function and data names | `dsd-config/arm9/**/symbols.txt` | Analysis > Sync DSD |
| Types and signatures | The headers under `types` in `manifest.toml` | Analysis > Parse ATC Headers |

Both go one way, from the repository into Ghidra. A rename or a signature typed into Ghidra stays
in one person's project: nobody else gets it, it is lost when the project is rebuilt, and it can
come to disagree with the repository. Hand edits are fine for scratch work; anything worth keeping
goes into `symbols.txt` or the sources.

## The idea

The first line of every function definition is already a full signature. Read prototypes from the
library `.c` files as well as from the headers.

Manifest: one more key, next to `types`.

```toml
[lib.Lua]
types         = ["lua.h", "lauxlib.h", ...]                         # as now
types_sources = ["src/lib/lmathlib.c", "src/lib/lstrlib.c", ...]   # new
```

Script:

1. Preprocess each listed `.c` file with mwccarm, with the library's `types_prefix`,
   `types_defines` and include folders, so `lua_Number` is still an `int`.
2. Give the result to Ghidra's parser, which records `int math_abs(lua_State *L)` as a prototype
   in `atc-headers.gdt`.
3. Apply prototypes by name, as now. This step does not change.

The signature is then written once, in the library source the repository already has.

## Not known yet

Whether Ghidra's C parser accepts function bodies. It is made for declarations: it may skip a
body, or fail on a statement in it. If it fails, the script cuts each body out and leaves
`int math_abs(lua_State *L);`, a form it already reads. Test this first.

## Limits

- **Names come first.** `func_0203cfc4` has to be `math_abs` in `symbols.txt` before a prototype
  can match it. This gives signatures, not names.
- **Static names are not unique.** Two `.c` files can each have a private function of the same
  name with different signatures. The script matches on the name alone, so it has to find such
  clashes and skip them, not pick one.
- **Each `.c` file is its own unit.** Files of one library can define the same macro or static
  name differently, so they cannot all go into one preprocessed file the way the headers do.
- **Some static functions are not in the ROM.** The compiler inlines small ones into their
  callers. They have no address, so nothing matches them; that is harmless.

## Steps to build it

1. Preprocess `lmathlib.c` by hand and run Ghidra's parser on it, to settle the question above.
2. Add `types_sources` to `LIB_KEYS` in `tools/filetypes/parse_manifest_and_toolchain.py` and to
   `ParseAtcHeaders.java`, one unit per source file.
3. Report name clashes in the console and skip them.
4. List the Lua and zlib sources in `manifest.toml`.
5. Check: name `0x0203cfc4` `math_abs` in `symbols.txt`, run Sync DSD and Parse ATC Headers, and
   the decompiler shows `int math_abs(lua_State *L)`.
