# Block 2 after `0x0207acdc`: scouting notes (not decompiled yet)

What lies between the owner settings (`src/core/owner_info.cpp`, ends `0x0207acdc`) and `0x0207d01c`, as
`windows/unit_bounds.py`, `relocs.txt` and Ghidra show it.

## `0x0207acdc`..`0x0207b6e0`: two large functions, no data

- `0x0207acdc` (Thumb, `0x1f4`) and `0x0207aed0` (Thumb, `0x810`): called only by the geometry object at
  `0x02079064` (`docs/2026-12-02_object_02079064_notes.md`), `0x0207acdc` six times (`0x020790e4`..`0x02079196`),
  `0x0207aed0` once (`0x02079306`). Fixed-point helpers of its pair tests; possibly an object of their own. Not
  started.

## `0x0207b6e0`..`0x0207bdbc`: `Unk_020e0d14`, a trimesh shape (`.data` `0x020e0cf4`..`0x020e0d54`)

- A shape of the collision family in `src/collision/collision_shape.h` (virtual base, VTT `_ZTT12Unk_020e0d14` at `0x020e0cf4`,
  vtable `0x020e0d14` with the virtual base's part at `0x020e0d40`, offset `-0x8c`); its slots 1..5 are the shapes'
  base functions (`0x0205dc70`, `0x0205dc04`, `0x0205d7a0`, `0x0205d7b4`, `0x0205d7c8`).
- `0x0207b6e0` D0 (frees `0x94` bytes to a pool), `0x0207b774` D1: both release the counted pointer at `+0x40` and
  call `func_0205e100(this + 0x44)`.
- `0x0207b7f8` (vf0): the segment test through `0x0207b86c` (`0x444`, the triangle walk; it calls `0x0207bcb0`
  six times), then keeps the hit shape in the hit entry (`+0x24`, counted) and its triangle index (`+0x20`).
- `0x0207bd74`/`0x0207bd98`: D1/D0 of a small class with vtable `0x020e0d4c` (header `0x020e0d44`).
- The `.hzc` mesh it walks is the parked `0x02069814` object's (`src/collision/collision_mesh.h` has the types).

## `0x0207c090`..`0x0207cce0`: the sphere-box pair test (no data; not started)

`data_020f5734[0][1]` of the shapes' manager (`src/collision/collision_world.cpp`): `func_0207c090(sphere a, box b, hit, swap)`,
the classes of `src/collision/collision_shape.h` (sphere `Unk_020de8f8`: centre `unk_50`, radius `unk_5C`; box `Unk_020de978`:
centre `unk_50`, half sizes `unk_5C`, axes `unk_68[3]`).

- `0x0207c090` (`0x568`): `d = a.unk_50 - b.unk_50`, then the sphere's centre in the box's frame, three dot products
  with the axes as 64-bit sums `+ 0x800 >> 12` by `_ll_mul` (products in the order z, x, y), and the radius after it
  (a `{VecFx32, fx32}` on the stack). A `Unk_0205d438_Hit` on the stack (`-1`, `-1`, 0: its constructor) when `hit`
  is given; `0x0207c5f8(&b->unk_50, &local, hit ? &tmp : 0, &depth)`; on a hit the point and the normal go back to
  world space (the axes transposed, `+ b.unk_50`; with `swap` the normal negated and the point moved by the depth),
  the counted shape (`b` or `a` by `swap`) into `tmp.unk_24`, `unk_20 = shape.unk_48 - 1`, then `push_back` into
  `hit` (`0x0205ea80`). The hit temporary is released on both returns (its destructor).
- `0x0207c5f8` (`0x10e`): a context of 12 words on the stack: box part, sphere, hit, two axis indices, the centre
  negated (3), its `labs` (3), the depth. Counts the axes where `|c| > half` (with the indices of those axes) and
  calls `0x0207cc00` (inside, 0), `0x0207cb60` (a face, 1), `0x0207c944` (an edge, 2) or `0x0207c708` (a corner, 3).
- `0x0207c944`/`0x0207c708`: squared distance to the edge/corner as 64-bit sums, compared with the radius squared;
  the distance through the hardware square root (`REG_SQRTCNT`/`REG_SQRT_RESULT` waited on directly, as in
  `src/collision/collision_shape.cpp`), the normal by `FX_InvFx64c(dist)`; a zero distance takes the face's normal instead.
  `0x0207cc00` picks the axis of least penetration (`(0x020100 >> (i * 8)) & 0xff` gives the other two axes).

## `0x0207cce0`..`0x0207d01c`: `Unk_020fc1b4` (linked: `src/graphics/video_player.cpp`)

## After `0x0207d01c`

- `0x0207d01c`..`0x0207ea1c` (Thumb, about 6.6 KB, `.bss` `0x020fc1c4`..`0x020fc360`+): Doug Lea's malloc 2.8.x
  (small bins, tree bins, `CORRUPTION_ERROR_ACTION` = `abort()` 54 times, `pad_request` `(n + 0xb) & ~7`, `MAX_REQUEST`
  `0xffffffc0`), locked by `OS_DisableInterrupts` into a global. `0x0207d550` dlmalloc, `0x0207d080` dlfree,
  `0x0207d058` dlrealloc (`game_malloc`/`game_free`/`game_realloc` of `src/core/game_allocator.cpp` call them), `0x0207d8ac`
  tmalloc_small, `0x0207dab0` tmalloc_large, `0x0207dfc8` sys_alloc, `0x0207e610` prepend_alloc, `0x0207e930`
  mallinfo (ten fields). Needs the dlmalloc source of the right version (not on this machine); a run of its own.
- `0x0207ea1c`..`0x0207eacc`: the `.hzc` grid's setup, linked (`src/collision/collision_grid.cpp`).
- `0x0207eacc`..`0x02080cf4` (ARM, about 8.7 KB): `Unk_02080778` (`.data` `0x020e0dd0`.., vtable `0x020e0dd8`), the
  type-3 elements' 2D map context (pool `"dsVisual2dTileMapContext"`); not started.
- `0x02080cf4`..`0x0208100c`: the names' pool of `Unk_02080fc4`, linked (`src/resources/pooled_string_pool.cpp`).
- `0x0208100c`.. (ARM): code on NitroSystem's geometry buffer (`0x01ffe6a0`, `NNS_G3dGetCurrentMtx`,
  `G3X_GetClipMtx`, `NNS_G3dGlb`); not looked at further.
