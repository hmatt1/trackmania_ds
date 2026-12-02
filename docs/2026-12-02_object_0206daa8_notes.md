# The object at `0x0206daa8`: the shape of type 2 (not linked yet)

Draft: `docs/drafts/unk_0206daa8.cpp.txt` (copy it to `src/unk_0206daa8.cpp` to work on it). It needs the shared header
`src/unk_020df9c0.h` (the `.hzc` collision mesh's types, moved there from the `.hzc` draft, which includes it now) and
the declarations already committed in `src/unk_0205e334.h` (`Unk_0206e6c4`'s fields, its pool `operator delete`),
`src/unk_0205d438.h` (`Unk_020dea38(type, mask)`) and `src/unk_020f5728.h` (the colour's four-value constructor).

## Extent

One ARM object (its header-defined copies Thumb):

| Section | Range | What |
|---|---|---|
| `.text` | `0x0206daa8`..`0x0206fe2c` | 51 functions (below) |
| `.init` | `0x020d38bc`..`0x020d3a9c` | `__sinit_020d38bc` (ARM): `data_020fbdec = 0x64000`, the four pools, `data_020fbe2c` |
| `.data` | `0x020dfbdc`..`0x020dfd5c` | `0x020dfbdc` (4 zero bytes, used by the table copy `0x0206eb98`), the VTT `0x020dfbe0` (6 words), construction vtables `0x020dfbf8`.., the vtable `0x020dfc88` (after its offset/typeinfo words), the virtual base's `0x020dfcbc`, then the strings: `"Memory allocation failure"` `0x020dfcc4`, `"vector::at index out of range"`, `"vector length error"` `0x020dfcfe`, the pools' names `"dsSpherePrimitive"` `0x020dfd12`, `"dsBox3dPrimitive"` `0x020dfd24`, `"dsPlane3dPrimitive"` `0x020dfd35`, `"dsTrimeshPrimitive"` `0x020dfd48`. `0x020dfd5c` is the next object's (`0x020706c8`.. use it) |
| `.bss` | `0x020fbdec`..`0x020fbee8` | `data_020fbdec` (vf8's limit), the five destructor-chain blocks (`0x020fbdf0`, `0x020fbdfc`, `0x020fbe08`, `0x020fbe14`, `0x020fbe20`), `data_020fbe2c` (`vector<u32>`), the pools `data_020fbe38` (sphere, 8), `data_020fbe64` (box, 8), `data_020fbe90` (plane, 2), `data_020fbebc` (trimesh, 4) |
| ITCM | `0x01ff9d5c`..`0x01ffa7c0` | `Unk_0206e6c4::vf9` (`0x01ff9d5c`, ARM, `0x6c8`: calls `0x01ff99c0`, `0x01ffa424`, the `vector<Hit>` copies `0x0206f194`/`0x0206f110`) and `func_01ffa424` (ARM, `0x39c`: the segment against one triangle, which vf0 calls too; a cross product, then the hardware divider at `0x04000280` with the numerator `1 << 56` and the result read after waiting on `DIVCNT`, as the sphere test in `src/unk_0205d438.cpp` does). `0x01ff99c0` (Thumb) is not this object's: the `.hzc` object's box query (`0x0206b7c8`) calls it, so it is that object's ITCM part. `0x01ffa7c0` is the frame code's (`0x01ffa9b4` calls it). Linking needs an ITCM placeholder `itcm/unk_0206daa8_itcm.o` and a `replace` line, as `unk_02046e5c` has |

`0x0206fe2c` (Thumb, `0x1e8`: a plane from three points, called only by the PVS object) is after this object's
virtual-base thunks; it is probably an object of its own up to `0x02070014`.

The pools' names are evidence for class names: `Unk_0206e6c4` is the pool `dsTrimeshPrimitive`'s class, and the
sphere/box/plane shapes of `src/unk_0205d438.h` are `dsSpherePrimitive`, `dsBox3dPrimitive`, `dsPlane3dPrimitive`'s.
Not renamed yet (it ripples into `src/unk_0205e334.cpp`'s symbols).

## The class

`Unk_0206e6c4 : Unk_020dea38` (`0x2a0` bytes; virtual base `Unk_020065f0` at `+0x298`): `unk_50` the mesh's name
(`Unk_020069b8_T<Unk_020f35f0>`), `unk_54` the mesh (`Unk_0204cc20_T<Unk_020f57b8>`, the 12th table's handle), `unk_58`
twelve 0x30-byte entries (a word, a hit, a word: `Unk_0206e6c4_58`; its implicit constructor and destructor are the
copies `0x0206ee74`, `0x0206e378`). Slots: vf0 `0x0206dda8` (segment against the triangles near it), vf1/vf2 the
base's, vf3 `0x0206dd28` (mesh `0x0206ad28`), vf4 `0x0206dce8` (mesh `0x0206b10c`), vf5 `0x0206dca8` (mesh
`0x0206b07c`), D1 `0x0206e554`, D0 `0x0206e3cc`, vf8 `0x0206dab8` (draws the triangles near a point), vf9 `0x01ff9d5c`
(ITCM). `0x0206dd68` (mesh `0x0206abc0`) is a non-virtual member overlay 2 calls (`0x02108bfc`); `0x0206daa8` is
`func_0206daa8` (src/unk_0205e334.cpp's vf6 calls it: mesh `0x0206b3dc`).

## State of the draft (46 of 51 functions match)

Matching: `func_0206daa8`, vf3, vf4, vf5, `func_0206dd68`, D0, D1, the entry's constructor and destructor, and all the
table and vector copies from `0x0206ea50` to `0x0206fe1c` except two (below), and the thunks.

| Function | Rows | State |
|---|---|---|
| constructor `0x0206e6c4` | 4 | Only r7/r8 swapped in the materials loop: the ROM has the material's address in r8 and its pointer in r7. Tried (first run): a pointer instead of a reference, the pointer in a local first or after, index forms, the helper's argument orders, a reference to the id, the helper taking the material: all 4 or 7 rows. Second run (with the Thumb wrappers): `mats[i]` twice (7), a `Mat*` (4), no `p` local (4), the helper's body written out in the loop (220: the wrappers are then inlined), the helper taking the material (4), `p` first (4), the element through `at()` twice (22), the id by value (73), `p` declared before the material in the loop (4) or at the top in either order (8) |
| vf8 `0x0206dab8` | 11 | Only where the limit is loaded: the ROM loads `data_020fbdec` after copying `cols[0]` and before the `n == 0` branch (in the guard block); ours loads it after the branch. Needed so far: the colours as a `Unk_020f5728_Col` array built by a four-value constructor, `int k = 0; d->unk_00 = cols[k++];` (the ROM makes `k` from `i`'s zero), the three vertex references before the test, the limit in a local (the ROM keeps it in r4 and spills the zero). Second run: the limit's local declared or assigned after the copy, before or after `i`, `for (lim = ..., i = 0; ...)`, a `while` loop: 11 or 18 rows; the global read directly in the test: 63; a local inside the loop: 113 |
| vf0 `0x0206dda8` | 299 | The frame is the ROM's (`0xa4`), the call to `0x01ffa424` at the ROM's place. Found: locals declared at the top (`ph`, `best_i`, the mesh, `n`, normals, triangles), `n = data_020fbe2c.size()` assigned *first* (spilled scalars get their slots in the order they are first assigned, not declared: `n` at `sp+20` before the normals and triangles), the `if (ph != 0) {...} else return TRUE;` shape, and `d` as three scalars `dz`, `dy`, `dx` (in that order: `sp+32..40`) copied into the vector just before the call, which puts `t * 6` (the triangle's and the normals' common offset) in r4 as in the ROM. Left: the ROM keeps `e1`/`e2`'s components in registers and stores them just before the call (as scalars `e1x`... copied in: 324 rows, the frame changes); `seg` and `hit` are in r8/r7 in the ROM (r7/r6 here); its tail (the hit's point as `dir * dist + start`, the counted pointer to `this`, the material index) is not compared yet |
| `0x0206e96c`, `0x0206e9b8`, `0x0206e9c0`, `0x0206ea4c` | 0 | Solved (second run): the four Thumb copies are non-template inline wrappers defined before `code32.h` (`Unk_020de838_size`, `_resize`, `_at`, `_set`), called from the helper. Every template copy takes the mode at the end of the file, so they cannot be the vector's own copies |
| `0x0206f110`, `0x0206f234` | - | Not made by the draft: copies for `vector<Unk_0205d438_Hit>` (`0x0206f194` calls `__vec_deleter<Unk_0205d438_Hit>`), which other objects call (`0x020a13b0`..). Probably vf9's (ITCM) |

## `func_01ffa424` (ITCM, the segment against one triangle): a draft, 213 differing rows

In the draft's ITCM block. What is known from the ROM:
- `VEC_CrossProduct(e1, e2, &n)`, then `det = dir . n` as `(fx64)dir.x * n.x + (fx64)dir.y * n.y + (fx64)dir.z * n.z`:
  the ROM's products have `dir` as the first operand and come out y, x, z (mwcc emits `(A + B) + C` as B, A, C). The
  same for `w = d . n`.
- the test is an `if (det < -16) ndet = -det; else return FALSE;` (the ROM's `return FALSE` block sits between the
  test and the rest; `if (det >= -16) return FALSE;` puts it at the end): 227 to 209 rows.
- the divider is started right after (`CP_SetDiv64_64((u64)1 << 56, ndet)`) and read at the end after `CP_WaitDiv()`:
  the distance is `(w * quotient) >> 44`.
- `q = d x e2` (z, x, y), `u = -(dir . q)`; `r = e1 x d` (z, x, y), `v = -(dir . r)`, the hit when `u >= 0`, `v >= 0`,
  `u + v <= ndet` and `|w| <= ndet * seg->unk_18 >> 12`.
- the ROM's frame is 24 bytes bigger than a plain draft's: `dir`'s three components are 64-bit locals (`fx64 sx =
  seg->unk_0C.x;`...), spilled with their sign words and multiplied as full 64-bit values in `v` (Ghidra shows
  `umull` with sign terms there). With them: 217 rows; without `d`'s locals: 213.
- Left: the order of the loads of `d` and `e2` (the ROM: `d.x`, `e2.y`, `e2.z`, `e2.x`, `d.z`, and `d.y` only after
  `dir`'s spills), `v`'s grouping, the frame (`0x54` against `0x4c`).

## What is needed to link it

1. vf9 (ITCM `0x01ff9d5c`) from source, or a stand-in that makes the `vector<Unk_0205d438_Hit>` copies; ITCM placeholder
   `itcm/unk_0206daa8_itcm.o` and `replace` lines (`.itcm`), as for `unk_02046e5c`.
2. ~~The Thumb copies' mode.~~ Solved: non-template wrappers read in Thumb (above).
3. `.init`/`.ctor`/`.data`/`.bss` in `delinks.txt`; the pools as globals (their constructor is inline: `Unk_020fbef4(n,
   name)`), `data_020fbe2c` defined last (static constructors run in definition order); the limit's initializer
   through an inline function (a constant goes to `.data`).
