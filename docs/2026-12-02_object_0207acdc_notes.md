# Block 2 after `0x0207acdc`: scouting notes (not decompiled yet)

What lies between the owner settings (`src/unk_0207a998.cpp`, ends `0x0207acdc`) and `0x0207d01c`, as
`windows/unit_bounds.py`, `relocs.txt` and Ghidra show it.

## `0x0207acdc`..`0x0207b6e0`: two large functions, no data

- `0x0207acdc` (Thumb, `0x1f4`) and `0x0207aed0` (Thumb, `0x810`): called only by the geometry object at
  `0x02079064` (`docs/2026-12-02_object_02079064_notes.md`), `0x0207acdc` six times (`0x020790e4`..`0x02079196`),
  `0x0207aed0` once (`0x02079306`). Fixed-point helpers of its pair tests; possibly an object of their own. Not
  started.

## `0x0207b6e0`..`0x0207bdbc`: `Unk_020e0d14`, a trimesh shape (`.data` `0x020e0cf4`..`0x020e0d54`)

- A shape of the collision family in `src/unk_0205d438.h` (virtual base, VTT `_ZTT12Unk_020e0d14` at `0x020e0cf4`,
  vtable `0x020e0d14` with the virtual base's part at `0x020e0d40`, offset `-0x8c`); its slots 1..5 are the shapes'
  base functions (`0x0205dc70`, `0x0205dc04`, `0x0205d7a0`, `0x0205d7b4`, `0x0205d7c8`).
- `0x0207b6e0` D0 (frees `0x94` bytes to a pool), `0x0207b774` D1: both release the counted pointer at `+0x40` and
  call `func_0205e100(this + 0x44)`.
- `0x0207b7f8` (vf0): the segment test through `0x0207b86c` (`0x444`, the triangle walk; it calls `0x0207bcb0`
  six times), then keeps the hit shape in the hit entry (`+0x24`, counted) and its triangle index (`+0x20`).
- `0x0207bd74`/`0x0207bd98`: D1/D0 of a small class with vtable `0x020e0d4c` (header `0x020e0d44`).
- The `.hzc` mesh it walks is the parked `0x02069814` object's (`src/unk_020df9c0.h` has the types).

## `0x0207c090`..`0x0207cce0`: a pair test of the collision shapes (no data)

- `0x0207c090` (`0x568`) is in the shapes' manager's pair-test table (`src/unk_0205e334.cpp`,
  `data_020f5734[0][1]`): it transforms the first shape's position into the second's frame (three 3x3 products by
  `_ll_mul`), tests through `0x0207c5f8`, and fills a `Unk_0205d438_Hit` (point, normal, counted shape at `+0x24`,
  index at `+0x20`), pushed with `0x0205ea80`. `0x0207c5f8`..`0x0207cc00` are its helpers (called only from it).
  Not started.

## `0x0207cce0`..`0x0207d01c`: `Unk_020fc1b4` (linked: `src/unk_0207cce0.cpp`)

## After `0x0207d01c`

`0x0207d01c`..`0x0207e398`: functions using `.bss` `0x020fc1c4`, `0x020fc1c8`, `0x020fc1e0`, `0x020fc204`,
`0x020fc30c`, `0x020fc360`, with several `0x200`..`0x4d0`-byte functions. Not looked at.
