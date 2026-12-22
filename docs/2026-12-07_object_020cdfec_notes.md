# 0x020cdfec: Unk_020ce7e4::func_020cdfec (matched 2026-12-09)

The unit src/hud/split_time_display.cpp is linked as 0x020cdfec..0x020ce8c4 (.data 0x020e4cf4..0x020e4d30), every function
from C. Its first function, 0x020cdfec (ARM, 0x25c bytes), was left out until 2026-12-09 (a draft with 109 differing
rows out of 151, registers and scheduling); it is now the last function of the file.

What it does: clamps unk_2C (fx32 seconds) to 0..0x176ffd7, splits it into minutes, seconds and hundredths
(`FX_Mul(frac, FX32_CONST(100))` for the hundredths, the tens of minutes clamped to 9) and sets the nine sprites'
frames (`unk_46`, clearing bit 6 of `unk_4E`): [0] unk_3C, [3] and [6] unk_38, the digits unk_34 + d. Then
`unk_4D = unk_4C` for each sprite, and `unk_00[0]->unk_10 = unk_40 && unk_3C != 37`.

## What matched it (2026-12-09)

Two changes, neither a register lever:

- **The split written as the time text's function writes it** (`Unk_020c56ec::func_020c4fac` in
  src/menus/ghost_select_screen.cpp, the same clamp and split, matched earlier): the clamped time's own variable loses its whole
  part (`s32 seconds = time >> FX32_SHIFT; time -= seconds << FX32_SHIFT;`), the seconds lose the minutes
  (`seconds -= minutes * 60;`), the hundredths come last, and every digit is computed in its sprite's call
  (`unk_34 + seconds / 10`), with no local per digit. 109 rows to 33.
- **The tens of minutes clamped in a conditional expression** in the call:
  `unk_34 + (minutes / 10 >= 10 ? 9 : minutes / 10)`. 33 rows to 0. The same with a local
  (`s32 d1 = minutes / 10 >= 10 ? 9 : minutes / 10;`) matches too; `MATH_MIN(minutes / 10, 9)` leaves 2 rows;
  `s32 d1 = minutes / 10; if (d1 >= 10) d1 = 9;` leaves 33 after the first sprite's call and 112 before it.

Rows for other forms on the way (harness: the whole function replaced, compiled eight at a time):
- the `if` clamp before the first sprite's call: 112; after it, with `> 9`, with the sum in a local, or with
  `d1 += unk_34`: 33 each; clamping on `minutes >= 100`: 36
- the hundredths computed before the minutes: 41; `hundredths = FX_Mul(..); hundredths >>= FX32_SHIFT;`: 122;
  computed just before their sprites: 147 (4 bytes short)

## Tried on the first draft (2026-12-07, superseded)

With separate `whole`, `mins`, `secs` and a local per digit (`match.py variants`): the draft 109 to 115,
`whole % 60` 153, the fraction in its own local with the minutes first 114, every order of the per-digit locals
(120 orders) 109 each, the clamp of the time as a conditional expression 115.
