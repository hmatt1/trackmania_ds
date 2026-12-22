# Object 0x0209f8cc..0x020a0350: the text particle system Unk_020a0210 (linked 2026-12-10, src/graphics/player_name_text.cpp)

`.text` 0x0209f8cc..0x020a0350 (ARM), `.data` 0x020e1dd0..0x020e1e68: the VTT, the vtable (0x020e1de0), the
construction vtable `_ZTV16Unk_02077374_Sys__12Unk_020065f0_at_40` (0x020e1e1c, the link's copy: src/hud/player_name_backing.cpp
and src/editor/editor_grid_overlay.cpp have the same one) and "network/font". No ITCM part.

`Unk_020a0210` is the twin of `Unk_020cf6a8` (src/hud/player_name_backing.cpp, docs/2026-12-09_object_020cf094_notes.md): the
same members (text of up to 11 characters at 0x14, size at 0x20, polygon id, alpha, length), and every function
but vf3 compiled from that file's source with the names changed.

| Address | Function | State | Ghidra |
|---|---|---|---|
| 0x0209f8cc | vf4 (`unk_25 == 0`) | match | (the twin's source) |
| 0x0209f8e0 | vf1 (returns 1) | match | (the twin's source) |
| 0x0209f8e8 | vf3 (draws the text) | match | decompile and disassembly |
| 0x020a0000 | vf0 (empty) | match | |
| 0x020a0004 | `func_020a0004(VecFx32*)` | match | (the twin's source) |
| 0x020a0150 | D0 | match | |
| 0x020a01b4 | D1 | match | |
| 0x020a0210 | C1 (`const u8*`, `u8`) | match | (the twin's source) |
| 0x020a0330, 0x020a0340 | destructor thunks (D0, D1) | match | |

10 of 10. `ninja check` OK, `romdiff.py` 0. Overlay 2 constructs it at 0x0210e1b8 and calls `func_020a0004` at
0x0210cabc (from `relocs.txt`; the overlay's code was not read).

## What vf3 shows

- Nothing when the alpha is 0. Polygon attribute as the twin's (id `unk_24`, alpha `unk_25`), white.
- r = right * 0x400 * `unk_20`, u = up * 0x400 * `unk_20` (each `FX_MUL`). Corner a = u/2 - r/2, b = a + r,
  c = b - u, d = a - u, each with 0xc00 added to y.
- The step g = r * 0x8cd (0.55). The corners move by g `unk_26 / 2` times (a loop of additions, not a multiply)
  and by half of g once more, then for each character one quad is sent and the corners move back by g: the text
  runs from +right to -right and is centred.
- A character's texture cell: column `c % 16`, row `c >> 4`, each 16 texels; both go through a double
  (`(fx32)(0.5 + (s8)n * FX32_ONE)`, the rounding of a float-to-fx32 macro applied to an integer).

## Stand-ins (`// REVISIT:`)

- `Unk_020f3630` (the settings object's slots) and `Unk_020a0210_mul` (FX_MUL through an inline function), as
  in the twin.
- vf3's locals are declared at the top in an order found by search (`i` first, the steps before the corners,
  `p` and `s0` before the corners): the order decides the registers and stack slots. Declared at first use the
  function is 12 bytes shorter and almost every row differs.
- `0x8cdu`: unsigned, for the ROM's 64-by-64-bit multiply.

## Not verified

- Whether the original shared code between the two twins (a common base or a macro); the two objects' bytes only
  show that the source of the shared functions was the same.
- The types of `c` (`int` here; the ROM keeps the byte in a stack word and takes a signed `% 16`).
