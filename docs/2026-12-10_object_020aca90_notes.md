# Object 0x020aca90..0x020af860: the sprite table Unk_020ffcac (linked 2026-12-10, src/menus/ui_sprite_table.cpp)

`.text` 0x020aca90..0x020af860 (Thumb, except `func_020ace10`, ARM), `.data` 0x020e2bb4..0x020e2dfc (the string
pool: "", the 26 cell resources' names, "config/ui", "fonts/cell/font"), `.bss` 0x020ffcac..0x020ffcb0
(`data_020ffcac`). The object also has the static initialiser 0x020d40f4..0x020d4194 (`.init`, `.ctor` 0x020db658)
and the ten `Unk_Vec2` positions at 0x020ffcb0..0x020ffd00 (`.bss`) it sets; first left to the ROM, linked later the
same day (below, "The positions' `.bss` order").

`Unk_020ffcac` (`data_020ffcac`, made by src/core/application.cpp) is an array of 162 `Unk_02091090_Entry`s (a cell
resource, a width and height, the cells of the states) that its constructor fills (`func_020ace10`) and hands to
the font set: `func_020910bc(data_020ffc08, "config/ui", "fonts/cell/font", entries, 162)`. The Thumb functions
before it are called by other units as C functions with the table as first argument (unused):

- `func_020aca90(p, language)`: a new on-screen keyboard (Unk_020aca90, src/menus/on_screen_keyboard.cpp), `vf6(language)`;
- `func_020acabc(p, s)` / `func_020acaec(p, name)`: a text (by its string / by its name in the string table) at
  `data_020ffcc8` in font 1;
- `func_020acb1c(p, s)` / `func_020acbd8(p, name)`: the same at `data_020ffcf0` in font 4, or 3, or 2, the biggest
  whose width (`func_0208a960`) fits;
- `func_020accc0`..`func_020acddc(p, kind)`: the buttons of the pad's keys (`func_02090de8` with ids 0x3e8..0x3ef
  and the keys' masks 1, 2, 0x40, 0x80, 0x100, 0x200), not selectable (`unk_50`, `unk_51` = 0); `func_020acd98`
  also gets the font set's sound name `unk_28`.

| Address | Function | State | How |
|---|---|---|---|
| 0x020aca90 | `func_020aca90` | match | Ghidra decompile |
| 0x020acabc | `func_020acabc` | match | Ghidra decompile |
| 0x020acaec | `func_020acaec` | match | Ghidra decompile |
| 0x020acb1c | `func_020acb1c` | match | Ghidra decompile; the widths as locals (the counted pointer released before the test) |
| 0x020acbd8 | `func_020acbd8` | match | the same with an inline name-to-text helper |
| 0x020accc0 | `func_020accc0` | match | Ghidra decompile |
| 0x020accf4 | `func_020accf4` | match | Ghidra decompile |
| 0x020acd28 | `func_020acd28` | match | Ghidra decompile |
| 0x020acd60 | `func_020acd60` | match | Ghidra decompile |
| 0x020acd98 | `func_020acd98` | match | Ghidra decompile |
| 0x020acddc | `func_020acddc` | match | Ghidra decompile |
| 0x020ace10 | `Unk_020ffcac::func_020ace10` | match | generated from Ghidra's decompile (162 calls of an inline `set`) |
| 0x020af82c | `Unk_020af860::~Unk_020af860` | match | out of line after the constructor |
| 0x020af838 | C1 | match | the member array (`__cxa_vec_ctor`) and `func_020ace10()` |

14 of 14.

## What it showed

- `func_020ace10`: 26 cell names are function-scope locals (`Unk_H`, constructed where first needed, released at
  the end); the two used once ("" and "fe/cell/wificonnectionframes") are temporaries in the `set` call, which is
  what puts them after the locals in the frame (sp+0x64, 0x68). The entries are set in the ROM's order, not the
  index order.
- The element type is named `Unk_020af860` after its constructor's name in symbols.txt (0x020af860, the first
  function of the next object, src/io/profile.cpp); it is `Unk_02091090_Entry` (src/menus/ui_nodes.h).

## Data and relocations

- add_unit renamed 0x020ace10 and 0x020af82c; nothing else changed in dsd-config but delinks.txt.

## Stand-ins (`// REVISIT:` in the file)

- The eight unused statics among the positions (below).
- The Thumb functions' table parameter and `extern "C"` (the callers' declarations); the element type's name; the
  destructor out of line.

## The positions' `.bss` order (linked 2026-12-10, later)

The positions are now static definitions in the initialiser's order (ce0, cd0, cd8, cb0, cf8, cb8, ce8, cc0, cf0,
cc8) with the `.init` 0x020d40f4..0x020d4194 (`__sinit_unk_020aca90.cpp` in symbols.txt), `.ctor`
0x020db658..0x020db65c and `.bss` up to 0x020ffd00 linked into the unit; the `extern`s are gone.

The `.bss` order is the compiler's size sort (an unstable heapsort, docs/2026-11-30_mwcc_compiler_behaviour.md, "The
`.bss` order is the size sort's heapsort"). The file's batch is, in creation order, `vblank_count` (4), the two
nibble tables (16), `<string>`'s two 2-byte items, `data_020ffcac` (4), the ten vectors; a simulator of the sort fitted
that to four compiles. Plain, the vectors come out cf8, cc8, cb8, cd0, ce0, cd8, ce8, cf0, cb0, cc0. No set of up to
four unused statics anywhere after the headers (sizes 1..24, exhaustive), up to six of sizes 1, 4, 8, 16, 24
(exhaustive), the three include orders of the header items (`<nitro.h>`, `<algorithm>`, `<string>`) or
`data_020ffcac` moved gives the ROM's order; random and annealing searches found nothing under eight. Eight it is,
in three places (an `int`, two `int[2]` after cb0; an `int[8]`, two `int[2]`, an `int` after cf8; an `int[2]` after
cb8; the order inside each place matters), REVISIT in the file. That many unused statics is unlikely to be what the
original had: more probably its batch was different (other headers with items of their own, or data the link
dropped); the stand-in only reproduces the sort's input.
