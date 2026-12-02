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
| ITCM | at least `0x01ff9d5c` | `Unk_0206e6c4::vf9` (vtable slot 9); probably also `0x01ffa424` (the segment-triangle test vf0 calls). Linking needs an ITCM placeholder and `replace` lines, as `unk_02046e5c` has |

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

## State of the draft (41 of 51 functions match)

Matching: `func_0206daa8`, vf3, vf4, vf5, `func_0206dd68`, D0, D1, the entry's constructor and destructor, and all the
table and vector copies from `0x0206ea50` to `0x0206fe1c` except two (below), and the thunks.

| Function | Rows | State |
|---|---|---|
| constructor `0x0206e6c4` | 4 | Only r7/r8 swapped in the materials loop: the ROM has the material's address in r8 and its pointer in r7. Tried: a pointer instead of a reference, the pointer in a local first or after, index forms, the helper's argument orders, a reference to the id, the helper taking the material: all 4 or 7 rows |
| vf8 `0x0206dab8` | 11 | Only where the limit is loaded: the ROM loads `data_020fbdec` after the loop's `n == 0` test (in the preheader); every form tried loads it before (`for (i = 0, lim = ...)` is the closest). Needed so far: the colours as a `Unk_020f5728_Col` array built by a four-value constructor, `int k = 0; d->unk_00 = cols[k++];` (the ROM makes `k` from `i`'s zero), the three vertex references before the test, the limit in a local (the ROM keeps it in r4 and spills the zero) |
| vf0 `0x0206dda8` | 322 | The frame is the ROM's (`0xa4`), the call to `0x01ffa424` is at the ROM's place. Found: locals declared at the top in the ROM's slot order (`ph`, `best_i`, the mesh, `n`, normals, triangles), the `if (ph != 0) {...} else return TRUE;` shape. Left: the ROM keeps `hit` in r7 (ours spills it), computes `d.z`, `d.y`, `d.x` into scalars spilled at `sp+32..40` and stores all three vectors just before the call; its tail (the hit's point as `dir * dist + start`, the counted pointer to `this`, the material index) is not compared yet |
| `0x0206e96c`, `0x0206e9b8`, `0x0206e9c0`, `0x0206ea4c` | - | In the ROM these four (the counted pointer's `operator=(T*)`, `vector<Unk_020de838_E>`'s `operator[]`, `resize`, `size`) are **Thumb** copies the ARM constructor calls; the draft makes them ARM (inlined or called). The vectors' other copies (`append`, `grow_by`, ...) are ARM in the ROM too. Tried: the loop in a Thumb `static inline` helper (the calls stay calls, the copies ARM), a non-inline Thumb user with `#pragma dont_inline`, taking their addresses in a Thumb function: the copies always come out ARM. The rule for which mode a template copy gets is not known; see below |
| `0x0206f110`, `0x0206f234` | - | Not made by the draft: copies for `vector<Unk_0205d438_Hit>` (`0x0206f194` calls `__vec_deleter<Unk_0205d438_Hit>`), which other objects call (`0x020a13b0`..). Probably vf9's (ITCM) |

## What is needed to link it

1. vf9 (ITCM `0x01ff9d5c`) from source, or a stand-in that makes the `vector<Unk_0205d438_Hit>` copies; ITCM placeholder
   `itcm/unk_0206daa8_itcm.o` and `replace` lines (`.itcm`), as for `unk_02046e5c`.
2. The Thumb copies' mode. Ideas not tried: the original's file may end in Thumb (`#include <nitro/codereset.h>` after
   the ARM part, or the ITCM part last), with the deferred copies made in the mode at the end of the file; the ARM
   copies would then be the ones first needed inside an ARM function's own instantiation (the table's). Test with
   `windows/cw_try.py` on a small file: a class template with an in-class inline member, used from an ARM function,
   with the file ending in Thumb vs ARM.
3. `.init`/`.ctor`/`.data`/`.bss` in `delinks.txt`; the pools as globals (their constructor is inline: `Unk_020fbef4(n,
   name)`), `data_020fbe2c` defined last (static constructors run in definition order); the limit's initializer
   through an inline function (a constant goes to `.data`).
