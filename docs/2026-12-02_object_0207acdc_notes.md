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

## `0x0207c090`..`0x0207d01c`: `Unk_020fc1b4`, the 2D objects (`.data` `0x020e0d68`..`0x020e0df4`?)

- The graphics manager calls `func_0207cd60` (`BOOL`) and `func_0207cd10` on `getUnk_020fc1b4()`
  (`src/unk_02046e5c.cpp`); the constructor is `0x0207cef8` (`_ZN12Unk_020fc1b4C1Ev`, `.bss` `0x020fc1b8`..).
- Large Thumb functions first: `0x0207c090` (`0x568`, no caller: a virtual function), `0x0207c5f8` (`0x10e`),
  `0x0207c708` (`0x23c`), `0x0207c944` (`0x21c`), `0x0207cb60`, `0x0207cc00`; then small virtual functions and
  destructors with vtables `0x020e0d70`, `0x020e0d9c`, `0x020e0dc8` (three levels, as the singleton bases of
  `src/unk_0207a998.cpp` and `src/unk_0205cc9c.cpp`).
- About 3.9 KB: a run of its own.

## After `0x0207d01c`

`0x0207d01c`..`0x0207e398`: functions using `.bss` `0x020fc1c4`, `0x020fc1c8`, `0x020fc1e0`, `0x020fc204`,
`0x020fc30c`, `0x020fc360`, with several `0x200`..`0x4d0`-byte functions. Not looked at.
