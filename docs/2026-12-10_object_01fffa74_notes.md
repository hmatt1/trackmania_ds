# The race frame `0x01fffa74` (ITCM), 2026-12-10

`src/race/update_race.cpp`, ARM, one function: `func_01fffa74` (0x490 bytes, 0x01fffa74..0x01ffff04), the last code in
the ITCM. Linked as an ITCM-only unit: `src/unk_01fffa74.o` is listed complete in
`dsd-config/arm9/itcm/delinks.txt` and `replace unk_01fffa74.o(.text) -> unk_01fffa74.o(.itcm) in .itcm` in
`lcf_symbols.txt` moves its `.itcm` section in (the same as `basic.o`).

## Whose it is

A function of overlay 2's race object (`data_ov002_0212e598`, at least 0x24c4 bytes). Its main-code callers
(`src/network/network_race.cpp`, `src/race/quick_race.cpp`, `src/race/puzzle_test_drive.cpp`, `src/race/hot_seat_race.cpp`,
`src/race/platform_race.cpp`) pass `data_ov002_0212e598` and their own argument; overlay 2 calls it at 0x0210a31c and
0x02123aec. It calls that object's overlay 2 functions 0x021144d8 and 0x021150e4. Overlay 2 is not delinked, so
the unit has only this ITCM part; its place in the ITCM (after `func_01fff43c`, the player's vtable slot 9, whose
class's code is around 0x021118xx) is the overlay's object order.

## What it does

If `unk_2490` is set (an error), it fades out (`func_02091a18`), reports it (`func_02097604(unk_2490, 0, 5, 0)`),
switches the state machine to 0x55 and sets a flag of `data_020f35d0`. Otherwise, unless the current state is
0x2b, 0x2c, 0x2e, 0x2f or 0x58, `unk_24A4` is 2 or `unk_58` says no (`vf11`), it checks three buttons
(`data_020e54c0->vf4` with `unk_24B8`, `unk_24BC`, `unk_24C0`): the first and second let go of the five objects at
`unk_23A0` and call 0x021144d8 (the second with 1, and in modes 1, 3, 7, 8 calls the third save table's
`func_020cbd44`); the third calls overlay 2's 0x02116f0c on `data_ov002_0212e5bc`. Then the frame's calls on the
singletons (players, camera, HUD, ...).

## Found while matching (341 -> 0)

- `c == 0x81 || c == 0x80` on a `u8` local is compiled to a range check (`add #128; cmp #1; movls`); the ROM's two
  compares come from reading the entry twice in the condition (`(u8)e->unk_00 == 0x81 || (u8)e->unk_00 == 0x80`,
  loaded once). REVISIT in the source.
- `BOOL b = FALSE;` before an `if`/`else` that stores 0 elsewhere lets the store reuse b's register; declared after
  it, the store gets its own `mov #0` as in the ROM.
- A global passed as the first argument after arguments that are calls is loaded after the calls; the ROM loads it
  first: a local read before the call statement.
- The player read through an inline getter took r8 (the ROM's) instead of r9; the loop counter of the inlined
  clean-up swapped with it.
