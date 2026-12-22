# Object 0x020aac48..0x020aacb0: Unk_020aac9c (linked 2026-12-10, src/collision/checkpoint_trigger_part.cpp)

`.text` 0x020aac48..0x020aacb0 (ARM), no data. The first of the five objects of the camera range
0x020aac48..0x020af860 (the others: the two "Chase" cameras at 0x020aacb0 and 0x020abbc8, the camera at 0x020ac838,
the sprite table `Unk_020ffcac` at 0x020aca90).

`Unk_020aac9c` is a part (at 0xf4) of an overlay 2 class derived from `Unk_020a6154` (made at ov002 0x02113b40, with an
`Unk_020a6a88` at 0x80): the same arrangement as gaTrigger and its `Unk_020a6b1c` (src/collision/camera_trigger_part.cpp). Each of
its functions is called once, from that class's slots (ov002 0x021167a4..0x02116940), with what the slot was given,
and 0x020aac5c's address is a tail call's literal there; none is inlined, so they are another file's.

| Address | Function | State | How |
|---|---|---|---|
| 0x020aac48 | `func_020aac48(const MtxFx43*)` (empty) | match | Ghidra decompile, overlay callers for the parameters |
| 0x020aac4c | `func_020aac4c(const VecFx32*)` (empty) | match | same |
| 0x020aac50 | `func_020aac50(const MtxFx43*)` (`unk_04 = 1`) | match | same |
| 0x020aac5c | `func_020aac5c()` (empty) | match | same |
| 0x020aac60 | `func_020aac60(int)` (empty) | match | same |
| 0x020aac64 | `func_020aac64(int)` (empty) | match | same |
| 0x020aac68 | `func_020aac68(int)` (hands `unk_00` to `func_ov002_02115b54` while `unk_04` is set, clears it) | match | same |
| 0x020aac9c | C1 (`unk_00 = -1`, `unk_04 = 1`) | match | same |

8 of 8, first try; the ROM's order is the reverse of the source's.

## Stand-ins (`// REVISIT:` in the file)

- The constructor's parameters are what ov002 0x02113b88 passes (the owner, `r8`, `r9`, as for `Unk_020a6b1c`); none
  is used.
- `Unk_ov002_0212e598` and `func_ov002_02115b54` are declared with only the name and the signature
  src/race/race_state.cpp has.
