# Object 0x020aacb0..0x020abbc8: the camera Unk_020abae4, "Chase1" (linked 2026-12-10 without vf7)

`.text` 0x020aacb0..0x020abbc8 (ARM), `.data` 0x020e29c0..0x020e2aac (the vtable, 12 slots, then the string pool:
"config/cameras", "cameras", the nine "Chase1..." keys). Linked as two files split around vf7 (0x020aaf88), which
does not match yet and stays the ROM's code, the same way as the "Chase2" camera after it
(docs/2026-12-10_object_020abbc8_notes.md):

- `src/race/chase1_camera.cpp`: `.text` 0x020aacb0..0x020aaf88 and all the `.data` (vf11, vf3, the settings, vf6);
- `src/unk_020aba9c.cpp`: `.text` 0x020aba9c..0x020abbc8 (D0, D1, the constructor);
- the class in `src/unk_020aacb0.h`; vf7's draft (the whole object as one file) in
  `docs/drafts/unk_020aacb0_vf7.cpp.txt`.

`Unk_020abae4` is the camera of kind 1 (derived from `Unk_020e1afc`, src/race/camera_controller.h), made by overlay 2's
`Unk_027e0bac`. Settings, from "config/cameras" as for Chase2: Chase1Height, Chase1Distance, Chase1FOV (`unk_2C`),
Chase1DirectionDamp, Chase1DirectionDampInAir, Chase1UpDamp, Chase1RollDamp, Chase1DistanceMultiplier and
Chase1LookAtOffset. vf7 (from the disassembly) is Chase2's with an up row: unk_80 follows the target's up row (halved
x and z, renormalized) by 1/UpDamp, or the world's up when the target's up row's y is below -0x132 in the air (then
unk_B4, an extra distance, grows by 0xa4 a frame up to 3.0; else it shrinks by 0xf6); RollDamp pulls unk_80 toward
(0, 1, 0) with plain 32-bit products; the distance grows with |vel| * 0xcd; the eye is moved back by unk_8C + unk_B4
and up along unk_80 by the height; the swing (unk_90) and the view are about unk_80, which is also the up given to
`func_01ff9748`; unk_B8 raises the eye after 15 frames in the air (+0x15c, -0x11f a frame); the eye is moved for
the ground and for unk_B8 (Chase2 computes the second move and drops it).

| Address | Function | State | How |
|---|---|---|---|
| 0x020aacb0 | `vf11` (returns 1) | match | Ghidra decompile; inline in the class, a vtable copy |
| 0x020aacb8 | `vf3` (returns 1) | match | Ghidra decompile; inline in the class, a vtable copy |
| 0x020aacc0 | `func_020aacc0` (reads the settings) | match | Ghidra decompile, as Chase2's |
| 0x020aaf2c | `vf6` | match | Ghidra decompile |
| 0x020aaf88 | `vf7` | draft, 186 instructions off (same size) | Ghidra decompile and disassembly, from Chase2's draft |
| 0x020aba9c | D0 | match | out-of-line destructor |
| 0x020abac8 | D1 | match | out-of-line destructor |
| 0x020abae4 | C1 | match | Ghidra decompile, with the base's inline constructor |

7 of 8.

## What it showed

- Same split as Chase2; nothing new beyond it. In vf7, a local `const VecFx32* axis = &unk_80;` before the sine and
  cosine gives the ROM's early `add r8, r7, #128`.

## Data and relocations

- `_ZTV12Unk_020abae4` at 0x020e29c0 (dsd had `data_020e29c0` and `data_020e29c8`); its three references (0x020abac0,
  0x020abadc, 0x020abbbc) are `to:0x020e29c0 add:0x8`.
- 0x020aaf88 is named `_ZN12Unk_020abae43vf7EPK19Unk_020e1afc_TargetPK7VecFx32i` in symbols.txt (the vtable needs it).

## Stand-ins (`// REVISIT:` in the files)

- The split itself, and vf6 declared first to make it the key function.
