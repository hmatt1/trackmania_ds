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

## State of the draft (52 of 53 functions match, counting vf9 and func_01ffa424 in ITCM)

Note: `windows/match.py diff` shows the ROM in the left column. The first two runs read it the other way round, so
their remarks on which side does what (vf8's limit, the constructor's r7/r8) were swapped; the row counts hold.

Matching: everything in `.text` but the constructor, and vf9 in ITCM. What the third run found:
- **The edges and the start are passed by value.** `func_01ffa424` takes `Unk_02069814_Vtx e1, e2, d` by value
  (the vertex type has a user copy constructor, so the caller builds a temporary and passes its address). vf0 and
  vf9 compute them in registers or locals and copy them into the argument temporaries (`e1` at the lowest address,
  then `e2`, then `d`) just before the call; with pointers to locals the frame and the slots are wrong.
- **vf9** (`0x01ff9d5c`): written from Ghidra. It needed: the first loop through references (`Seg& s = (*segs)[i];
  Entry& e = unk_58[i];`) and `e.unk_2C = (u32)(s.unk_1C != 0 ? &h : 0)`; per triangle the references `a`, `b`
  then `e1` (x, y, z), then `c` and `e2`; in the inner loop `d` as a local copy of the start minus
  `v[tri->unk_00]` (`Unk_0206daa8_sub`, x, z, y); the hit list through `s.unk_1C->` each time (no local pointer);
  the distance in a local before the three products; and each loop with its own counter (`for (u32 i...)`, `j`,
  `l`): with one counter shared by the first and the last loop, its stack slot comes after the edges'.
- **vf0**: the same shape: `Vtx& a`, `Vtx d` (z, y, x), `Vtx& b`, `e1` (z, y, x), `Vtx& c`, `e2` (z, x, y), the call
  with them by value; the distance in a local (`fx32 dist = best.unk_00;`) before the products.
- **vf8**: the limit is loaded after the `n == 0` test (the ROM's preheader) and kept in r4: `u32 i = 0; if (i < n)
  { fx32 lim = data_020fbdec; do { ... i++; t++; } while (i < n); }`. A `for` loads it before the test (11 rows).

| Function | Rows | State |
|---|---|---|
| constructor `0x0206e6c4` | 4 | The ROM has the material's address in r8 and its pointer in r7; ours the other way round. Third run, all 4 rows unless noted: a `while` loop, a reference for the id, a local copy of `p` in the helper, `this` cast, the helper's parameters in every order, a `Mat*` with and without a `p` local, the counter, the material and `p` declared outside the loop in every order; `int i`/`u16 i` (70), a pointer walking the materials (90), `p` declared before the loop with `for (u32 i...)` (8: `p` goes to r9, `i` to r8). |
| `func_01ffa424` (ITCM) | 203 | See below. |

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

Third run (ROM on the left of `match.py diff`): the edges and the start are now by-value parameters (above); the
body reads them through `const VecFx32*` aliases. The difference is register allocation from the first instruction:

| Value | ROM | draft |
|---|---|---|
| `d` | r4 | r7 |
| `seg` | r5 | r4 |
| `e2` | r7 | r5 |
| `e1` | `[sp]` | `[sp]` |
| `ndet` low, high | sl, `[sp, #4]` | `[sp, #4]`, `[sp, #8]` |
| the constant 0 | r9 | sl |
| `sz` low | `[sp, #24]` | r9 |
| `sy`, `sx`, `sz` | `[sp, #8]`, `[sp, #16]`, `[sp, #24]` (each with its sign word) | `sy`, `sx` spilled, `sz` low in r9 |

Tried (rows): `sy, sz, sx` declared in that order (203, kept); `sy, sx, sz` (213); every order of the `q` and `r`
statements (212 at best); the `dir` locals after `q` (207 to 217) or declared at the top and assigned later (217);
`v` with `dir` as the first operand of each product (224); `d`'s components cached in locals (213); `w` before
`lim` (213); `lim` as `len * ndet` (227); the aliases as references, as `Vtx*`, declared `d` first (213); a pointer to
`dir` (216); the parameters read directly instead of through the aliases: only `d` matters (direct: 250, `seg`
spilled to the stack). The next idea: what gives `ndet`'s low word a register and spills `sz` (a use of `ndet` the
draft lacks, or `sz` with fewer uses), and why `d` comes before `seg`.

## What is needed to link it

1. ~~vf9 from source.~~ Done (the `vector<Unk_0205d438_Hit>` copies come with it). The ITCM placeholder
   `itcm/unk_0206daa8_itcm.o` and `replace` lines (`.itcm`), as for `unk_02046e5c`.
2. ~~The Thumb copies' mode.~~ Solved: non-template wrappers read in Thumb (above).
3. `.init`/`.ctor`/`.data`/`.bss` in `delinks.txt`; the pools as globals (their constructor is inline: `Unk_020fbef4(n,
   name)`), `data_020fbe2c` defined last (static constructors run in definition order); the limit's initializer
   through an inline function (a constant goes to `.data`).

## Register pass (2026-12-02, worktree `regalloc`): 52 of 53

- **The constructor matches.** The material's counted pointer is passed straight to the add helper, whose parameter
  is `Unk_020dfa24*` (the material's table type), so the conversion is the counted pointer's `operator T*()` at the
  call: `Unk_020de838_add(this, mat.unk_00, mat.unk_04);`. With the pointer read into a local first (`p =
  mat.unk_04.ptr`), or the parameter a shape pointer, the material's address and the pointer swap r7/r8 (about 25
  shapes in the earlier runs, all 4 rows; found by a variant sweep, `ctor2.py` in the run's scratchpad).
- **`func_01ffa424`: 203 -> 199 rows, closer in structure** (the row count went down to 153 on the way, then up
  when `d` got the ROM's register; the 199 version is kept because its first 40 rows and the `w` part follow the
  ROM):
  - one wait on the divider: `CP_GetDivResult64()` waits itself; with `CP_WaitDiv()` before it there were two wait
    loops (the ROM has one);
  - the 64-bit products' operand order is readable from the ROM's `umull lo, hi, x, y; mla x*y_hi; mla x_hi*y`
    (`x` first): `lim = ((fx64)seg->unk_18 * ndet) >> 12`, `v = -(sz * rz + (sx * rx + ry * sy))`;
  - `w` reads `d` through the parameter (`d_.x`), the crosses through the alias `d`: the ROM loads `d`'s
    components again for `w` through `d`'s register (r4) instead of keeping them; with the same expression they are
    reused. With this, `d` r4 and `seg` r5 are the ROM's, the frame is `0x54` and `ndet`'s low word is in sl;
  - left: `e2` is in fp, the ROM's r7. In the ROM all three of `e2`'s components are loaded right after `d.x`, so
    `e2` dies and `d.z` takes its register (r7); ours loads `e2.x`/`e2.z` later, so `e2` lives on. Tried without
    effect (199 or worse): every order of the `q`, `r` and dir statements (216 combinations), the cross helper's
    parameter order (24), statement-level temporaries in the helper, the crosses as an inline writing a vector
    (12), components read into locals first (42), `e1`/`e2` through the parameters or references (17), the forms
    of the `u`/`v`/`ndet` tests (16), `ndet` as `det` negated in place, `w`/`lim` written earlier (sunk) (40), dot
    products through inline helpers (18).

## Register pass, round 2 (2026-12-02, worktree `regalloc`): still 52 of 53, `func_01ffa424` 199 rows

- The ROM's start loads `d.x, e2.y, e2.z, e2.x, d.z` and only then the direction; ours loads `e2.x`/`e2.z` late, so
  `e2` lives on and takes fp. Component locals declared before the direction in every order of the five (48
  variants, `ra2/sg1.py`) give 200: the load order does not follow the source.
- The cross product's expression forms (8: the `+ 0x800` placed first or last, the casts on either operand, two
  statements, `(fx64)(FX32_ONE >> 1)`) times the 6 orders of `qz`/`qx`/`qy`: 199 at best (`sg2.py`).
- Optimizer pragmas at the function or file top (`sg3.py`, `sg3b.py`): `scheduling off/on/<cpu>`, `peephole off`,
  `opt_lifetimes`/`opt_propagation`/`opt_strength_reduction`/`opt_loop_invariants`/`opt_dead_assignments off`:
  no change (199); `optimization_level 1`, `optimize_for_size`, `opt_common_subs off`, `global_optimizer off`: worse.
- Next idea: the ROM's `e2` dying early means its three loads are one statement or one inline's argument list in
  the original (a cross product helper taking the two vectors' components as `(a, b)` references, or
  `VEC_CrossProduct`-like with `e2` copied into a local `VecFx32` first and that copy's members used).
