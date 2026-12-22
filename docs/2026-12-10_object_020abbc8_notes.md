# Object 0x020abbc8..0x020ac838: the camera Unk_020ac75c, "Chase2" (linked 2026-12-10 without vf7)

`.text` 0x020abbc8..0x020ac838 (ARM), `.data` 0x020e2aac..0x020e2b7c (the vtable, 12 slots, then the string pool:
"config/cameras", "cameras", the seven "Chase2..." keys). Linked as two files split around vf7 (0x020abe68), which
does not match yet and stays the ROM's code:

- `src/race/chase2_camera.cpp`: `.text` 0x020abbc8..0x020abe68 and all the `.data` (vf11, vf3, the settings, vf6);
- `src/unk_020ac714.cpp`: `.text` 0x020ac714..0x020ac838 (D0, D1, the constructor);
- the class in `src/unk_020abbc8.h`; vf7's draft (the whole object as one file) in
  `docs/drafts/unk_020abbc8_vf7.cpp.txt`.

`Unk_020ac75c` is the camera of kind 2 (derived from `Unk_020e1afc`, src/race/camera_controller.h), made by overlay 2's
`Unk_027e0bac`. Its constructor sets defaults and reads the script "config/cameras": in the table "cameras", the
entry whose key equals `func_02094c00(data_020ffc58)` gives Chase2Height, Chase2Distance, Chase2FOV (the base's
`unk_2C`), Chase2DirectionDamp, Chase2DirectionDampInAir, Chase2DistanceMultiplier and Chase2LookAtOffset; the fields
are named after them. vf7 (from the disassembly): turns unk_74 toward the target's forward row by 1/damp a frame
(DirectionDampInAir when the flag is set), flips to the side row if it ends up behind; the distance unk_80 eases
toward Distance + |vel| * 0x19a (at most Distance * DistanceMultiplier); after 60 frames driving backward
(vel along the forward row below -0x28cc) unk_84 swings the camera round the up axis by 0x98 a frame up to pi
(0x3244); the eye is the target's position minus unk_74 * unk_80 (rotated) plus the height, the point looked at is
LookAtOffset ahead, both kept above the ground (0x59a, 0xd9a); unk_A0 raises the camera after 45 frames in the air,
then `func_01ff9748(&unk_38, &eye, &at, &(0, 1, 0))`.

| Address | Function | State | How |
|---|---|---|---|
| 0x020abbc8 | `vf11` (returns 1) | match | Ghidra decompile; inline in the class, a vtable copy |
| 0x020abbd0 | `vf3` (returns 1) | match | Ghidra decompile; inline in the class, a vtable copy |
| 0x020abbd8 | `func_020abbd8` (reads the settings) | match | Ghidra decompile, modelled on src/car/vehicle_config.cpp's func_020a8828 |
| 0x020abe1c | `vf6` | match | Ghidra decompile |
| 0x020abe68 | `vf7` | draft, 80 instructions off (4 bytes longer) | Ghidra decompile and disassembly |
| 0x020ac714 | D0 | match | out-of-line destructor |
| 0x020ac740 | D1 | match | out-of-line destructor |
| 0x020ac75c | C1 | match | Ghidra decompile, with the base's constructor (now inline in src/race/camera_controller.h) |

7 of 8.

## What it showed

- The base's constructor stores its fields in the order 04, 08, 0C, 10, then 14..1C, 20..34, then MTX_Identity43:
  the first four in the initializer list, the rest assigned in the body. With `unk_14()` (or all of them) in the
  initializer list, the zeros of 20..34 came before 14..1C.
- Split around an unmatched function: the vtable goes with the first file (the ROM has it in the object's `.data`,
  before the strings the first file's code uses), so `vf6` is declared before the destructor in the class to make it
  the key function; the second file, which defines the destructor, then writes no vtable and no copies of vf11/vf3.
  The class's inline functions are ARM only if the header is included after `<nitro/code32.h>`, and
  src/race/camera_controller.h (and `<nitro.h>`) must be included before it, as some SDK header resets the mode.
- vf7: see the draft's header for what is left and what moved it.

## Data and relocations

- `_ZTV12Unk_020ac75c` at 0x020e2aac (dsd had `data_020e2ab4`, the first slot); its three references (0x020ac738,
  0x020ac754, 0x020ac82c) are `to:0x020e2aac add:0x8`.
- 0x020abe68 is named `_ZN12Unk_020ac75c3vf7EPK19Unk_020e1afc_TargetPK7VecFx32i` in symbols.txt (the vtable needs it).
- `Unk_020e1afc::vf7`'s parameters are now `(const Unk_020e1afc_Target*, const VecFx32* vel, int flag)` (were two
  ints); the three linked vf7s (0x02097f50, 0x0209809c, 0x020ac954) were renamed in symbols.txt to match, and the
  target is four VecFx32 rows.

## Stand-ins (`// REVISIT:` in the files)

- The split itself, and vf6 declared first to make it the key function.
