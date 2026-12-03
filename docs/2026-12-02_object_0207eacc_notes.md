# The 2D map context at 0x0207eacc (`Unk_02080778`, "dsVisual2dTileMapContext")

Not linked yet: 17 of its 19 functions match. The draft is `docs/drafts/unk_0207eacc.cpp.txt` with its header
`docs/drafts/unk_02080778.h.txt` (copy them to `src/unk_0207eacc.cpp` and `src/unk_02080778.h` to work on it).

## Extent

- `.text` `0x0207eacc`..`0x02080cf4`, all ARM (the file ends in ARM: no `codereset.h`; the two template copies at the
  end, `func_02048584` of tables `Unk_020f56e4` and `Unk_020f56d8`, are ARM too).
- `.init` `0x020d3d98`..`0x020d3e08` (`__sinit_020d3d98`, ARM: the pool `data_020fc3b4(4, "dsVisual2dTileMapContext")`),
  `.ctor` `0x020db630`..`0x020db634`.
- `.data` `0x020e0dd0`..`0x020e0e2c`: the vtable header (two zero words), the vtable at `0x020e0dd8` (D1
  `0x02080550`, D0 `0x02080310`), then the string pool ("vector::at index out of range", "vector length error",
  "dsVisual2dTileMapContext"). `"elPooledString"` at `0x020e0e2c` is the next object's (`__sinit_020d3e08`).
- `.bss` `0x020fc3a8`..`0x020fc3e0`: the pool's destructor-chain entry (`data_020fc3a8`) and the pool
  (`data_020fc3b4`; `data_020fc3bc` and `data_020fc3c8` are its two vectors, to be folded into `data_020fc3b4` with
  `add:` relocs as for `dsVisual3dContext`'s pool).
- The class is 0xe0 bytes; the pool's blocks are 0xe0 and D0 frees to it, so it can be named
  `dsVisual2dTileMapContext` when it links.

## What each function needed (all in the draft)

- `0x0207eacc`, `0x0207f6f8`: the wide-screen branch (`unk_14->unk_18.unk_0C != 0`) first; in `f6f8` the character
  number `v & 0x3ff` computed into a `u16` before the `0xffff` test.
- `0x0207ebf8`: the element's offset (`+0x2c`) and position (`+0x14`) read through a pointer to them
  (`Unk_02080778_P* q = (Unk_02080778_P*)&e->unk_14`: the ROM loads the first word from `e + 0x14` and the second
  through `add rX, e, #0x14`); the extended-palette branch first and `(int)e->unk_34 <= 3`; the VCOUNT test as
  `int v = GX_GetVCount(); if (v > 0 && v < 192)` inside `if (gm->unk_90E)`; the four lengths computed before
  `func_0207f8c4` (`dx`, `dy`, `w`, `h`) and the `func_0207f6f8` branch first; the rectangles' address as
  `(Unk_02080778_R*)((u8*)p + 0x68)` inside the loop (with `p->unk_68` it is computed before the loop's guard); the
  copy loops with `dst` declared first and `*dst++ = *src`.
- `0x0207f000`: the moved test as `if (x != ...) moved = TRUE; else if (y != ...) moved = TRUE; else moved = FALSE;`
  on a copy of the position (`Unk_02080778_P pos(*q)`), `p->unk_64++`, the overlap test with the view rectangle's
  fields on the left, the BG offset's two `& 7` values in locals before the stores.
- `0x0207f8c4`: the lengths (`x1 - x0`, `y1 - y0`) declared before `w`, `h` (found by permuting the four lines).
- `0x0207faa8`: the position copied through a pointer local and the view rectangle as `&r[1]`.
- `0x0207fba0`: a pointer to the view rectangle, the compares with its fields on the left, `int m`, `n += 2`, the
  corner's fields stored to `r[4]` (only the flags through `q`).
- `0x0207fe4c`: `memcpy` branch first. `0x0207fec0`: `e->unk_6D_5 != 1`. `0x0207ff9c`: the graphics manager pointer
  read into a local after the early returns. `0x020800b4`: `bg <= 3`.
- The constructor: `if (unk_08.p.ptr != 0) unk_14 = (T*)unk_08.p.ptr; else unk_14 = 0;` (a `static_cast` or a
  `?:` is folded away; the ROM keeps the null test).

## What is left

- `func_0207fd98` (0xb4 bytes, 22..27 rows): only the scratch registers differ (ROM: count in r1, x in ip, y in r3,
  the wrap mode in r2; the draft: count in ip, x in r3, y in r2). Tried: the count as `int`/`u32`/`u8`/`char`/`BOOL`,
  `n++` against `n = n + 1`, x/y read directly, through a pointer, as a struct copy, declaration orders, the store
  through a second pointer (that one is needed: 45 -> 22).
- `func_0207f288` (0x470 bytes, ~270 rows): the screen-copy loop. The ROM's frame is 52 bytes (the draft's 44); it
  keeps `dy` in fp (a register copy of the stack argument) and spills `cur`, `k` and `k + 1`; the draft keeps `dy` in
  its argument slot. The ROM's shape, from its code: `sw`/`sh` and the source base read first; `src += sx` on the
  wide test without a normalized flag; per tile, narrow: the flip branch first (`k = x <= 31 && dy <= 23 ? (31 - x) +
  row : 0x340`), `t = *src++` after `cur`, `ti = t & 0x3ff` as a `u16`, the found-character branch (`unk_04[c]++`)
  first, the attribute as `c | (t & 0xc00 ^ flip | n << 12)`; wide: `k` (u16, `* 2`) and `k + 1` (int) both kept,
  `a & 0xf` computed before the palette test, `(a & 0xc00 | n << 12) | (u16)(c & 0x3ff)`; the wrap test reloads
  `scr->unk_1C` each time and compares `(src - base)` as a signed `/ 2` against `sw * sh`. The draft has all of this
  but not the register/spill assignment.

## Linking (once both match)

- `src/unk_02046e5c.h` keeps a view of `Unk_02080778`: the real class (its three table handles as members) defined
  there, or included at the end of that header, makes `unk_02046e5c.cpp`'s table vector copies (the `at()` copies
  `0x0204f2dc`..`0x0204f918`) come out in another order. The draft renames the view with a `#define`, as
  `src/unk_02071d9c.cpp` does for `dsVisual3dContext`.
- `delinks.txt`: `.text`, `.init`, `.ctor`, `.data`, `.bss` above; the vtable named at its start (`_ZTV12Unk_02080778`,
  references `to:... add:0x8`), `__sinit_unk_0207eacc.cpp`, the pool's inner words folded.
