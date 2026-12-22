# How mwccarm 1.2 SP3 lays out what it compiles

Written 2026-11-30, from matching the game's code units (`src/unk_*.cpp`) against the ROM. The compiler is
`tools/mwccarm/1.2/sp3`, with the game's flags (`build.ninja`): `-O4,p -thumb -inline on,auto -str pool
-Cpp_exceptions off -RTTI off -interworking -enum int -char signed`, ARM code via `#include <nitro/code32.h>`.

Each point says how it is known:

- **tested**: a test file built for it shows the behavior; most of these are small files compiled by scratch
  scripts, checked on the game's units where it says so;
- **seen**: the ROM and a matching unit agree with it, but no test isolated it;
- **guess**: what fits the evidence so far, not proven.

The way most of these were found is the useful part: when a unit would not match, a small test file with the same
shape was compiled in many variants, and its object compared (function order, section order, registers), until the
one change that flips the result was found. Then the change was carried back into the unit.

## Order of functions in an object

- **Functions come out in the reverse of their order in the file.** Tested. A function defined first is
  emitted last.
- **A class's member functions come out in the reverse of their order in the class body**, not of their
  definitions. Seen (`unk_02043858.o`).
- **Explicit instantiations come out in the reverse of their order**, at the place where they stand, like
  definitions. Tested.
- **Copies of inline functions** that are not inlined everywhere, or that a vtable needs, are emitted right after the
  function that first needs them. When a function needs several, they come in the reverse of the order it needs them.
  Seen many times: the tables' `getInstance` groups after `Unk_020f35e0::vf0` in `unk_0203df5c.o`, and the copies
  after `loadTracks` in `unk_02006600.o`.
- **Out-of-class template members** (most of MSL's vector code, `reallocate_copy`, `allocate`, `~__vec_deleter`) are
  instantiated late and emitted after all the regular functions, in an order of their own. Tested:
  - The order depends on the source's structure, not on names. Renaming the types left it the same.
  - A class with a **user-declared constructor** that holds vectors makes the compiler instantiate its members'
    destructors when that constructor is first needed. The destructors' copies then come ahead of `reallocate_copy`.
    A class without one (whose fields with constructors still get them) does not.
  - **Include order counts:** `<list>` included before `<vector>` puts the list's constructor ahead of the vectors'
    `allocate` copies; `<vector>` first puts it after them.
- **Template copies come out in the order their classes are instantiated:** a class's members in declaration
  order, then further rounds for what those need. Seen in `0x02046e5c` (2026-12-01), tested in small files. Moving
  a class's first use (an unused function that only names it, or `sizeof`) moves all its copies; that is how the
  tables' `getInstance` copies and vector groups got the ROM's order (`func_tables`, `func_u32`, `func_classes`).
- **A template member that calls an inline function of its own (an in-class accessor, or a free inline template)
  goes to a later round**, after the class's other members and the copies they need, and a member that is
  generated later can inline the members already generated. The world sounds' list sort (`0x02064440`, 2026-12-02)
  is first of the pool's members in the ROM and calls `func_02062bc8` out of line; with its compare's arguments
  through an accessor it came after `func_02062bc8` and inlined it, and an explicit instantiation (which makes it an
  ordinary function among the file's own) gave the code but not the place. With the byte offsets written out in
  the call it is in round one, first, and the call stays. Seen; tested on the object.
- **The root, base and X destructor copies** of `0x02046e5c` come out base D1, base D0, root D0, X D1, root D1 only
  when the root is a class template and the base declares no destructor. Seen; no non-template arrangement did it.
- **A vtable's copies come out in the order the class body declares the functions**, not in slot order. An
  overrider's slot comes from the base, so declaring overriders in another order moves their copies and leaves the
  vtable alone. In `0x0206472c` the 16 small overriders, `D1`, the new vf44..vf49 and `D0` come out vf2, vf3, vf4,
  vf13, ..., vf9, `D1`, vf44..vf49, `D0` once all of them are inline (the 16 defined `inline` after the class, in
  the class-body order of their declarations; the destructor at its declaration; `D0` last). For a class without a
  base, declaration order is slot order, so its copies always come in slot order. Tested on the object (2026-12-02).
  More precisely, the order is that of each **name's first declaration** in the class body: a non-virtual overload
  declared before the virtual functions (never defined; `const Msg* vf2() const;` before `vf0`) puts that name's
  virtual function first without changing the slots. That gave the wireless layer's iterator its ROM order vf2,
  vf0, vf1 (vtable `0x020df420`, slots vf0, vf1, vf2), which no base, template or stand-in did (2026-12-02).
- **Destructor copies of several classes** come out in the order of the classes' definitions when each class
  declares its destructor inline in the class body: in `0x0205e334` the base template's D0, the interface's D1, D0
  (its destructor declared `virtual ~X() {}`, not left implicit), then the sphere's and the plane's (defined in that
  order, destructors inline), then the base's D1. With the derived destructors defined out of class, or the
  interface's implicit, they came in other orders. Tested on the object (2026-12-02).
- **Copies of a vtable's inline functions** come out D1, the inline virtual functions, then D0, and a class whose
  virtual functions are all inline or pure gets its vtable only where its constructor or destructor is used (for
  example a `delete` through a pointer to it). Seen.
- **D0/D1 copies of a virtual destructor with no constructor anywhere in the object** belong to the class of the
  objects the code stores and deletes (its destructor declared inline in its class), not to their base class: in
  block 2's resource objects the copies come with the stored class's vtable, which only its `delete` asks for. Seen
  (2026-12-02, `0x02070678`..`0x02071d9c`).
- **A vtable's copies follow the class's key function (its first virtual function not defined in the class) when
  that function is written at once**: an `asm` function, or any function defined under `#pragma defer_codegen off`.
  When the key function is deferred, as in a file that is all C, they come first in the last write, at the end of
  the file, so they lead the object. Tested on `unk_020b2570` (2026-12-08): with vf3 as an `asm` stand-in, D1, vf11
  and D0 came right after it (with or without the pragma around it); with vf3 in C but defined before an earlier
  `defer_codegen off`, they still came first in the last write, after that flush. So an object whose ROM starts with
  its vtable's copies (`unk_020b2570`, `unk_020986dc`) cannot have an `asm` stand-in anywhere after them: every
  stand-in after the first function needs a flush before it, and the copies then land behind the key function or
  behind that flush. Such an object links only when its functions all match (`unk_020b2570` did, 2026-12-09).
  Also tested, no way round it:
  - A C function whose body is one `asm {}` block is deferred like any C function, but the compiler wraps the block
    in its own prologue and epilogue (registers saved from what the block uses, no `r11` frame).
    Used as a stand-in (2026-12-14, `src/overlay2/ov002_track_editor.cpp`): the ROM function without its `stmfd`/`sub sp`
    and `add sp`/`ldmfd` (one exit at the end), and the compiler's wrapper is byte-identical. The wrapper's
    `sub sp` is only the alignment pad (#4 there) unless the block names a local: with `u32 frame[22];` declared
    and one store written `str r9, [sp, #frame+40]` (the local's offset is 0), the frame became the ROM's #92.
    Unused or `volatile` locals the block does not name are dropped. `str r9, frame[10]`, `frame+40` and bare
    `frame` are "illegal operand". Unlike an `asm` function this needs no `defer_codegen off` flush, so the file's
    data stays in one batch: with the flush, a function written early instantiated two template statics early
    and moved them in `.bss`.
  - Copies an unused function asks for come right after it, but a direct call (`p->X::vf11()`, `p->X::~X()`) is
    inlined even under `dont_inline on`, `inline_depth(0)`, `never_inline on` or `optimization_level 0` around
    the caller; only `delete p` brought out a copy (D0).
  - The destructor declared out of class and defined first under `defer_codegen off` comes out as D2, D0, D1, and
    vf11 still follows vf3.
- **`#pragma scheduling` is not accepted** ("illegal #pragma"); `#pragma debuglisting on` is accepted and does
  nothing, since the release compiler's listing function is an empty stub (`0x004e8c50` in 1.2/sp3).
- **The linker keeps object order and drops** functions nothing calls, and, of copies with the same name (ELF binding
  13, "multidef"), every one after the first in link order. Seen.
- **Which of two identical copies the link keeps** is decided by name. Seen. D1 and D2 have the same bytes, and so do
  C1 and C2. The ROM keeps the one that something calls.
  - In `unk_0203df5c.o`, `reallocate_copy` calls `~__vec_deleter` D1, while `~vector` and `~__vec_constructor` call
    its D2.
  - A temporary built from `T(const char*)` calls C1.
  - A name in `symbols.txt` that points at the other copy makes the linker keep both, with extra bytes in the ROM.
  - Copies of different classes can have the same bytes too (`~__vec_deleter` D2 of `vector<u16>` and of a vector
    of structs: both only free the buffer). The ROM's names for such copies are a guess; in `0x0205e334` the object
    has the copies in another order than the names said, and the ROM still matched: an earlier object's `vector<u16>`
    D2 is kept and this object's slot holds its own Seg vector's D2. `symbols.txt` takes the names the link gives.
    Seen (2026-12-02).

## Inlining (`-inline on,auto`)

- **A function called from one place is always inlined.** Tested up to 30 statements, defined before or after the
  caller.
- **A function called from two or more places is inlined only while it is small.** Tested, with one caller holding
  all the calls. The limit looks like a cap per function plus a budget for the caller of roughly 1000 statements in
  all:

  | Calls | Inlined up to (simple statements) |
  |---|---|
  | 2 to 64 | 14 |
  | 109 | 8 |
  | 200 | 4 |

  So more callers in the original (a function the link later dropped, say) would not have kept the two-line sprite
  setters out of line.
  - Statements that make no code count toward the size: `((void)0)` (NitroSDK's `SDK_ASSERT` in a FINALROM build),
    `(void)(expr)`, `if (0) {...}`. 20 `((void)0)` or 8 `if (0)` blocks stop a two-statement function from being
    inlined at two calls.
  - Statements count, not their size: an assertion with a long condition counts as one with a short one.
  - What folds away before the check does not count. A setter that calls an inline function switching on a
    constant (folding to one bit operation) is still inlined, and so is one with a dead `if (0)` block of calls.
  - So a function the ROM calls although it is tiny probably had more source than code:
    - The sprite setters at `0x0203e434`, `0x0203e450` and `0x0203e46c` (two calls each) need 14 `SDK_ASSERT`s
      each.
    - `func_020429fc` (109 calls) needs 5. With them, `unk_0204288c.cpp` and `unk_02042a10.cpp` as one file match
      the ROM too.
    - It cannot be the case for `0x02041f34`, which has one caller in its files: a function called once is always
      inlined, so that file split is needed.
- **Not limits:** the caller's size (tested up to 400 statements), the number of calls of a small function (160),
  and a budget for the whole file (400 functions, each called once).
- **Defined before or after the caller makes no difference.** Tested, also with `-inline noauto`. The help's claim
  that only `deferred` inlines a function defined after its caller does not hold.
- **Out-of-class template members** (defined outside the class body, not declared `inline`) are not inlined into
  the function that first uses them; they are instantiated later. Tested on `unk_0203df5c.cpp`. Explicitly
  instantiating them makes small ones (`getUnk04`) available for inlining but not `getInstance`.
- **Inlining a function's body is all or nothing for the calls in it.** Seen many times in the unit at
  `0x02046e5c` (2026-12-01): when a function is inlined and any one call in its body stays a call (`getInstance`,
  an extern function, a template member not yet generated), none of the calls in that body are inlined, including
  the ones before it. A body whose calls can all be inlined is inlined completely. This is what made the tables'
  `get` (9 copies) match: its last steps sit in one inline handle constructor together with `getInstance()`, so the
  pointer's constructor, `load` and the pointer's `operator=` stay calls, as in the ROM. It explains the rule below
  too.
- **Inside an inlined function, a call that fails to inline also stops the calls made on its result.** Tested
  once, on `unk_0203df5c.cpp`; a case of the rule above.
  - `vf0` calls the static helper `Unk_020069f8_T<T>::reserve(n)`, which does
    `getInstance()->getUnk04()->reserve(n)`. The helper is inlined; `getInstance` is not, and `getUnk04` and
    `reserve` stay calls too.
  - With `s_instance->getUnk04()->reserve(n)` both are inlined.
  - Getting the same effect in small test files failed: plain templates inline everything there.
- **`Unk_02006a40_Elem::addRef`** (defined inside a `code32.h` block in `src/resources/name_table.h`) is never inlined, in
  ARM or Thumb callers. Seen. Why is not known.
- **`-inline auto` also leaves some explicitly inline functions alone.** Seen. In `move_construct_to_end`, the
  implicit copy constructor of a 16-byte element and placement `new` stay calls. With `noauto` they are inlined,
  and the ROM has them as calls. So the size check applies to them too.
- **Pragmas and flags tried that do not reproduce the ROM where it calls instead of inlining:**
  - `-inline noauto`, `smart`, `level=1` to `8`, `nobottomup`, `deferred`;
  - `#pragma auto_inline off` around the caller (it only affects functions not declared `inline`);
  - all 24 `mwccarm` builds held. 1.2 SP3 and SP4 give the same results, and every other build matches far fewer
    functions.
- **The same again in `unk_0203ff90.cpp`:** `0x02040b5c` calls the copy of a player's state (`0x02040ed4`, one
  struct assignment) four times, and the ROM keeps the calls; the three handlers that make the same assignment
  inline it. The file has `#pragma auto_inline off` around the helper, as for the sprite setters. Seen.
- **`memset` with a small constant size is inlined** as byte stores: `memset(name, 0, 10)` gives ten `strb` in
  `0x02041114`; a loop does not. Seen.
- **An inline helper's parameter types matter:** `setBit(u16* v, int i, u32 b)` gives `0x0204071c`'s code, the same
  helper with `u16&` does not. Seen.
- **Calls between files are what one-line functions that are never inlined mean.** `0x020416bc` to `0x02041c40`
  are two classes whose members are one or two lines and are called, never inlined, from `0x0203ff90` to
  `0x020416bc` and from each other; as three files every function matches, and each has a mark in `.data` (the
  string pool, a vtable, an `allocate` string). Seen.
- **Things that do not stop inlining:**
  - the caller and callee being in different ARM/Thumb regions: a Thumb-region function inlines into ARM code;
  - a virtual base in the class;
  - member templates;
  - a class template with a static helper;
  - an argument that is a temporary with a destructor;
  - the `register` keyword.
- **Writing code as an inline member brings the all-or-nothing rule with it.** The wireless layer's message list
  push, written out in `0x02068274`, inlined placement `new` and the message's assignment; as an inline
  `push_back` whose body also calls the list's find-free function (which stays a call), placement `new`, the
  assignment (`0x0206864c`) and find-free all stay calls, as in the ROM. A user-declared memberwise `operator=`
  gives the ROM's out-of-line copy `0x0206864c`; the implicit copy constructor stays a two-word copy.

## ARM and Thumb

- **A non-template function is compiled in the mode where its definition stands.** Seen. An in-class function
  defined after `#include <nitro/codereset.h>` (Thumb) is emitted as Thumb even when the caller is ARM.
- **Every template copy is compiled in the mode in effect at the end of the file.** Tested (2026-12-02, small files
  with `windows/cw_try.py`): `std::vector` members inline or not, a class template's in-class and out-of-class
  members, used or address-taken from ARM or Thumb functions, with the headers read in Thumb: the copies are all ARM
  when the file ends inside `code32.h`, all Thumb when it ends after `codereset.h`. An ITCM block in between changes
  nothing. So one object cannot have Thumb and ARM copies of the same template. Where the ROM has both, the Thumb
  ones are non-template functions read in Thumb whose bodies are the template code inlined. In the object at
  `0x0206daa8` (ARM, its vectors' `append`/`grow_by` ARM), `resize`, `operator[]` and `size` of a vector and a
  counted pointer's `operator=(T*)` are Thumb: four non-template inline wrappers defined before `code32.h`
  (`Unk_020de838_resize(v, n) { v.resize(n); }`, ...) give exactly the ROM's four Thumb copies.
- **A template's functions are compiled in the mode of the place they are instantiated from.** Seen. The tables'
  `getInstance` copies are ARM in `unk_0203df5c.o` and Thumb in `unk_02006600.o`, from the same header.
- `codereset.h` does `#pragma thumb on` in this build (`SDK_CODE_THUMB`), not a return to the mode before.
  Including a header with a `code32.h`/`codereset.h` pair after `#include <nitro/code32.h>` switches the rest of
  the file back to Thumb. So a file's own `code32.h` goes after its includes.

## Registers

- **Locals live across calls get `r4` upwards in the reverse of the order they are given their values.** Tested.
  The local given its value last gets `r4`. In straight code neither the declaration order nor the number of uses
  matters (but see loops below), and the `register` keyword is ignored.
- What counts as "given":
  - **A `new` expression's result** counts as given late (its temporary), so a pointer from `new` tends to get
    `r4`.
  - **A value read through an inline function** (`T* c = get();` where `get()` returns a global) counts as given
    later than one read straight from the global. In `0x0203e19c` that is what puts `data_020ffc5c` in `r4` and the
    first sprite in `r5`.
  - Tested in small files: with the pointer loaded straight from a global, adding the flag check
    (`if (flag && c->f())`) changes the order; with the pointer from a call or an inline getter, it does not.
- Parameters live across the whole function get registers from the top (`r9`, `r8`, `r7` for `this`, `a`, `b`).
  Seen.
- **Locals assigned inside loops can follow the order of their declarations instead.** Seen in `unk_0203ff90.cpp`:
  - in `0x02040f70` both loops' locals had the ROM's registers only with every local declared at the top of the
    function, C style, in one order (the last declared gets the lowest register); no order of assignments did it;
  - in `0x020408d8` the same for `bit` and a vector pointer.
  - A small test with straight code (two call results, no loop) follows the assignment order whatever the
    declarations' order (tested). So try both when registers are swapped.
- **A conversion counts as a later assignment.** Seen: in `0x02041170` the message pointer and its type swap
  registers between `u32 type = *(u32*)msg;` and `int type = *(u32*)msg;` (the ROM's); no loop shape or
  declaration order changed them.
- **Splitting an expression into statements changes the scratch registers.** Seen: `0x020408d8` needs
  `v = (v >> 4) & 0x7f; flags |= v << 8;`; the one-statement form swaps `r1` and `r2`.
- **Local arrays of `int`, `u32` or `u16` that are indexed only by constants are split into scalars;** arrays of an
  enum type are not. Seen in `vf2` of `0x02046e5c`, whose `GXBGScrSizeText scrSize[2][4]` and `GXBGScrBase
  scrBase[2][4]` stay in memory as in the ROM; nothing else (dead pointers, `(void)&a`, structs) kept int arrays
  whole.
- **The compiler reuses a register that already holds 0** instead of loading 0 again, so a redundant `x = 0;`
  changes later allocation (seen, `vf2`).
- **A missing call argument shows as a register puzzle.** `0x020498cc` was one register off until the callee was
  declared with its second argument: the value then goes straight to `r1`. Check the callee's use of `r1`..`r3`
  before trying source shapes.
- **A pointer to a member struct** (`Unk_020f3618_8DC* s = &unk_8DC;`) makes the compiler load the member's offset
  into a register and address fields from it (`ldr r2, =0x8dc; add ip, r0, r2`), where `unk_8DC.f` uses immediate
  offsets. Seen in `0x0203ff90`.

- **Spilled locals get stack slots in the order of their declarations, the first declared at the lowest
  address; a value an inline helper returns (`int f = helper(x);`) takes its slot after all of them.** Seen in the
  sound object (`0x02060e30`, 2026-12-02): `vf12` and `func_02062520` matched only with every spilled local declared
  at the top, C style, in the ROM's slot order, and with the helper's call written out (`FX_Whole(FX_MulInline(..))`)
  where its value had to sit between others. Scoping blocks and the order of assignments did not move them.
  **This holds for scalars only: structs (and arrays, even of one element) get their slots after every scalar.**
  In the debug drawing (`0x02068b48`, `func_02069074`) the ROM has `i`, three words, `step`, six words, `t` in
  declaration order; with the points as `VecFx32`-like structs no declaration order gives it (scalars `step`, `t`
  first), with `fx32 p0x, p0y, p0z; fx32 step; ...` it is exact, and making `step` an array of one moved it after
  the structs.
  **But the assignment order moved one in `0x0206daa8`'s vf0** (2026-12-02, draft): with `ph`, `best_i`, the mesh,
  `n`, the normals, the triangles declared at the top in that order and `n` assigned after the two pointers, `n`
  took the slot after them (`sp+28`); assigning `n` first gave the ROM's `sp+20` (322 to 295 rows). All six are
  assigned inside the same `if` block, after a call; the sound object's locals were not. Which of the two decides
  in general is open.
  **An inline function's parameters and locals are slotted after the calling function's own declared locals**
  (they are made when the call is expanded), in parameter order. In `0x0205e334`'s vf17 temporaries that the ROM
  slots before `n` (`u32 n = unk_04.size();`, declared first) had to be declared at the top of the function
  (`fx32 y0, z0, y2, z2;` before `n`) and assigned where they are computed; as a helper's parameters they came
  after `n`.
- **Which of two pointers a load goes through changes the register assignment.** In `0x0205e334`'s vf17 the shape
  and `c = &shape->unk_50` were in r5/r4 against the ROM's r4/r5 until one field was read through `c` (`c->x`)
  instead of the shape (`p->unk_50.x`): the allocator colours by uses, so moving one use moves the assignment.
  Try this before reordering declarations, which did not change it.
- **A function that returns a class by value returns nothing in `r0`** (the caller passes the buffer), where a
  constructor returns `this`. Two ROM functions that copy-construct a name and store a word, without `adds r0, r4`
  at the end, were `E make(const N&, V) { return E(n, v); }` (plain functions, not templates: a function template's
  copies go with the other template copies at the end); the entry's constructor is inlined in them and the name's
  copy constructor stays a call. Seen in the sound object.
- **Seen in the wireless layer's draft (`0x0206472c`, 2026-12-02), each fixed a function there:**
  - **A loop's end written as one past the array (`p < pool.unk_00[N]`) and as the next member
    (`p < &pool.unk_mask`) give different code** although the address is the same: with the member, the compiler
    reuses the end register for the mask store in the loop; with `unk_00[N]` it loads the literal again, as the ROM
    does. Expressions are CSE'd by form, not by value.
  - **A field read in a loop's test is not hoisted when the loop stores to memory** (even on the path that breaks
    out): the ROM's hoisted `cb->data` needed `u32* d = (u32*)cb->data;` before the loop.
  - **`1 << i` written in each test, not through a `u32 bit = 1 << i;` local, changed the register order** of a
    two-mask counting loop.
  - **Switch: a jump table needs enough cases in the range.** A `switch` on 3, 4, 6, 11, 14, 19, 20 gave a compare
    tree; the ROM's jump table (0..20) came with `case 0: case 1: case 2: break;` added. **The case blocks are
    emitted in source order**, so the ROM's block order is the source's case order (also in `0x02066230`, where
    `case 8` had to follow `case 10`).
  - **`if (a == 2 || a == 3)` becomes a range test** (`subs; cmp #1; bhi`); the ROM's two compares came from
    `switch (a) { case 2: case 3: ... }` (or a `goto`).
  - **A narrow argument is passed without truncation only when the compiler knows its range:** a ternary of two
    constants passed to a `u16` parameter is truncated (`lsls/lsrs`) unless the constants are `(u16)` casts; a `u16`
    local passed to a `u32` parameter is not. The ROM's untruncated `unk_10` calls needed the function pointer's
    parameter as `u32` and the `u16` callback cast to it.
  - **A byte-compare chain materializes a `BOOL` only when the source does** (`BOOL same; if (...) same = TRUE; else
    same = FALSE; if (same) ...`), and indexing the row through a pointer local (`u8* m = arr[i];`) gives
    `base + i * 6` with small offsets where `arr[i][k]` gives `this + i * 6` with a literal per offset.
  - **A dead load before a store** (`ldr r0, [r4, #44]; movs r0, #13; str r0, [r4, #44]`) is a volatile read:
    `volatile s32 unk_2C;` plus `(void)unk_2C;` before the store. A volatile member alone reloads on every read but
    stores without reading.
  - **Empty cases change a switch's whole shape, not only its jump table** (the wireless layer, third run,
    2026-12-02). `0x02065680`'s jump table starts at 0 in the ROM (`cmp #14`), ours at the lowest case
    (`subs #10; cmp #4`) until an empty `case 0: break;` was added. `0x02067a7c`'s inner switch on cases 1, 3, 8,
    15, 16 came out as a jump table for 1..8 under a pivot of 15; with an empty `case 0:` the compiler chose a
    binary search with pivot 8 and no table, as in the ROM. Where the ROM's tree or table looks wrong for the
    cases, try one empty case at each value near the lowest.
  - **A `switch` on a `u16` compares signed** (`bgt`/`blt`: the value is promoted to `int`), while an `if` chain on
    the same `u16` compares unsigned (`bhi`/`bcs`). The multiboot error code in `0x02064c38` is a switch.
  - **NitroSDK's small inlines are worth trying wherever the ROM's shape is odd.** `WM_CopyBssid` (six byte copies
    that reload the source) and `MB_GetMultiBootDownloadParameter()` (whose pointer is the literal `0x027ffbe0`,
    not `HW_WM_BOOT_BUF + 2`) each solved a function that no hand-written form had matched.
  - **A local used once is folded into its use; one assigned twice is computed where it is assigned.** The
    connect callbacks' allocation size: `u32 r = (recv + 0x3f) & ~0x3f;` and then `s + r + 0x20` evaluates the
    rounding together with the call's other arguments, `u32 r = recv; r = (r + 0x3f) & ~0x3f;` computes it first,
    as the ROM does.
  - **A register loaded right before a call and not touched again until the call is an argument.** In
    `0x0205e334`'s vf12 the ROM loads the pair table's flag into r3 just before calling through the table; the
    source's call had three arguments, so the compiler put the flag elsewhere and every register after it moved (40
    rows that no shape of the body changed). Passing the flag as a fourth argument matched it at once. When a
    function's registers will not move, check the calls' argument counts against the ROM first (r0..r3 set before a
    `bl`/`blx`, even when the value looks like it was only loaded for a test).
  - **Callee-saved registers go by use count: the most used value gets the lowest register** (r5 after `this` in
    r4). In `0x02064c38` (the wireless layer, fourth run) the ROM has `bit` r5, `arg` r6, `aid` r7; declaration
    order, parameter types, copies and `static` changed nothing, while adding two dummy uses of `arg` moved it a
    register down and removing one use of `aid` moved `aid` up. The fix was to take uses off `aid`: the slot lookup
    `(aid & 0xff) == 0x7f ? 0x7f : unk_E54[aid & 0xff]` as an inline member `slotOf(u8 a)` (its parameter is a
    value of its own). When registers rotate and nothing else differs, count each value's uses in the ROM's code and
    look for a helper that would hold some of them.
  - **`new T[n]` calls `__cxa_vec_new` when `T` has a user `operator=`** (even with no constructor or destructor); the
    ROM's plain `operator new[](n * sizeof(T))` call came from raw storage (`(T*)new u8[n * sizeof(T)]`), as a
    container that constructs in place would allocate.
  - **An inline member that returns a class by value keeps that class's constructor a call** under the all-or-nothing
    rule: the wireless layer's list `erase` returning `Iterator(next, &arr)` gave the ROM's out-of-line iterator
    constructor call; written in the caller, the constructor was inlined.
  - **Static initialisers run in definition order**, and a global with a constructor makes the object's `__sinit`
    (the pools' `unk_count = 0; unk_mask = 0;`). In the size sort, two equal-size globals came out in definition
    order wherever they were defined, so a ROM that constructs one first but places it second has them in different
    sizes (or something else not yet found).
  - **`.bss` ordered by size can show two names are one object**: `data_020f5a80` (4) and `data_020f5a84` (0xc0) sat
    between two 0xc0 items in the ROM, which a size sort only gives for one 0xc4 item.

### Found with the `.hzc` object (`0x02069814`)

- **`match.py diff`'s left column is the ROM, the right one the object.** (The earlier notes for this object had the
  finds' reload the wrong way round: the ROM hoists `v.size()` and the draft reloaded it.)
- **mwcc factors a common multiplier out of one expression**: `c0 + c1 * nx + c2 * (nx * ny)` comes out as
  `c0 + nx * (c1 + ny * c2)` in every one-expression form, an inline index function included. Splitting it into
  statements (`c = c0; i = c1 * nx; i += c2 * (nx * ny); c += i;`) keeps the ROM's products. A pointer moved by the
  index in its own statement (`cells += c; e = *cells;`) is read where it is written, not at the use.
- **A size read into a local before a loop** (`u32 n = v.size(); for (i < n)`) is what gives the ROM's hoisted
  load; `i < v.size()` in the condition reloads it here.
- **`int i` stops strength reduction** of `v[i]` / `begin()[base + i]` loops (the ROM's per-round multiply and
  `begin` reload); `u32 i` gave a walking pointer and a spilled counter.
- **A class with a user copy constructor changes `std::vector`'s copies**: its `append`/`reallocate_copy` take the
  non-trivial path (an element at a time, the size bumped each round) and `push_back` null-checks the placement
  `new`. Locals of that class copied from vector elements are member-by-member copies, which is what the ROM's
  normals code (`Vtx a = unk_14[t.unk_00]; Vtx ab = b - a;`) needed.
- **`std::string::replace(0, n, s, n)` then `resize(n)`** is the ROM's inline "copy n chars" (`do_replace` and
  `resize` calls).
- **mwcc has C99 variable-length arrays under `#pragma c99 on`**, also in C++: `char buf[len + 1];` gives the ROM's
  `sp` adjustment with an 8-byte header (`__alloca` does not).
- **A bool field stored from a `bool` local** is normalised again unless the field is a `u8`.
- **A copy onto itself through a reference keeps every load and store** (third run, `0x0206b83c`): `const T& r = e;
  e.x = r.x; e.y = r.y; e.z = r.z;` (or `e = e` with a member-wise `operator=`) gives `ldr/str` x, y, z on `e`'s own
  slot, because the reference might alias. `e = T(e)` makes a temporary and loads all three first; placement `new`
  with the copy constructor does neither.
- **A small loop over an array is not unrolled** (`for (k < 3) c[k][0] = t[k].x >> 12; ...`): its counter is one more
  spilled scalar, which moves every later scalar slot by 4. Written out as nine statements, the values are also
  forwarded from the loads that filled `t` (the ROM's register copies), as in `0x02069ca8`.
- **A loop's test twice in a row** (`cmp; bhi; b end; cmp; bhi; b end`, with the counter stored first) is
  `u32 t = 0; if (t < nt) for (; t < nt; t++)`. `if (nt != 0)` before the `for` stores the counter after the first
  test.
- **A struct local whose address is never taken lives in registers through a loop**: the ROM's bounds loop keeps
  `max` in r2/r5/r6, which `Vtx size = max - min;` (a copy, then `-=`) then stores; `max` itself passed by address
  stays on the stack.
- **`const T& s = src[i]; T& p = dst[i]; p = s;`** loads `dst.begin()` once per round and indexes both with the
  same offset register, as the ROM's grid-space loop; `dst[i] = src[i]` reloads `begin` for each member.
- **A static function called directly is inlined** even when it is also a callback elsewhere; the ROM's call to
  `0x02069be4` needed `#pragma auto_inline off` around its definition (a function-pointer local called once gives
  the same code).
- **Small aggregates are scalarized unless their address reaches a real call** (fourth run, test files): a
  `VecFx32`, a `fx32[3]` or a `fx64[3]` local whose members are only read and written becomes separate scalars, even
  with whole-struct copies (`a = lo`), with pointers to it passed to an inline function, with inline member functions
  (`lo.add(o)`), with references to it in inline operators, or with many aggregates in one function. Aggregates whose
  address goes to a call (`use(&a, &b)`) stay in memory, after every scalar, in **declaration order** (not the order
  they are touched or their addresses taken). Locals of a class with a user copy constructor
  (`Unk_02069814_Vtx`) were kept in memory in `0x0206b42c`, but in the order the code first touches them, mixed with
  spills.
- **Struct slots in `0x0206b42c`** (solved 2026-12-03 — see the `.hzc` resolution at the end of this file): the ROM's
  `sz` (`sp+64`) and `o` (`sp+88`) were not addressed locals or a `struct { ... } f;` — they were CSE-spilled
  temporaries from reading `unk_5C.unk_3C[0..2]` and `unk_5C.unk_0C.x/.y/.z` directly.
- **A 64-bit rounding add can lose its low half** (`0x0206b42c`'s first z product: `bl _ll_mul; movs r0, #0; adcs
  r1, r0`): the constant's zero high word was put in the low result's register after the add, and the add was then
  removed as dead (Thumb `movs` sets flags, so the compiler counts the `adds`' flags as overwritten). Every source
  form tried for the expression (`+ 0x80000000LL`, `(1LL << 31)`, `(u32)`, used at once, through a helper, an
  aggregate) keeps the add in a test file, so it depends on the registers free at that point, not on the expression.
- **Register swaps by use count, calibrated** (solved 2026-12-03, `0x0206a1c4`): copying the parameter `const char* str`
  into a local `const char* s = str;` flipped `r6`/`r7` to the ROM's assignment (32 → 0 rows). Earlier probes had shown
  the tie was within ~1–2 uses of the zero constant.

### Found with the object at `0x0206daa8`

- **A class with a user copy constructor passed by value** is passed as the address of a temporary the caller makes.
  The caller builds the value (in registers or a local) and copies it into the temporary just before the call; the
  temporaries of one call sit in argument order (the first lowest). When the ROM stores a vector's three words
  right before a call and passes their address, and a pointer to a local gives another frame, try the parameter by
  value (`func_01ffa424`'s edges and start, called from vf0 and vf9).
- **Each loop its own counter.** One counter shared by two loops is one variable: its stack slot is ordered by its
  first definition, so it comes before (or after) values defined between the loops. Separate `for (u32 i...)`
  counters give each loop's counter its own place (vf9's last loop).
- **A value read once into a local** (`fx32 dist = e.unk_00;`) before a run of statements that store through other
  pointers keeps it in one register; read each time, it is loaded again after every store (the hit's three products).
- **A loop-invariant load the ROM places after the loop's guard** (in the preheader, kept in a register through the
  loop) comes from `if (i < n) { T x = ...; do { ... } while (i < n); }`; a `for` loop with the load in its init or
  before it loads it before the test (vf8's limit).
- **Declaring a variable outside a loop moves its register**: an earlier-declared value gets a higher callee-saved
  register than the loop's own values (the constructor: `p` before the loop goes from r8 to r9). Inside the loop the
  declaration order did not matter.

### Found in the register pass (2026-12-02, `0x0206daa8` and `0x02069814`)

- **A conversion at the call is not the same as a local read first.** The constructor's r7/r8 swap went away with
  the counted pointer passed straight to a plain-pointer parameter (`operator T*()` at the call) instead of
  `T* p = ptr.ptr;` before it.
- **`CP_GetDivResult64()` waits on the divider itself**; a `CP_WaitDiv()` before it gives a second wait loop.
- **A 64-bit multiply shows its operand order:** `x * y` is `umull lo, hi, x_lo, y_lo; mla hi, x_lo, y_hi, hi;
  mla hi, x_hi, y_lo, hi`, so the ROM's code says which operand was written first (`(fx64)len * ndet`, `sz * rz`).
- **Reading the same memory through two expressions** (an alias pointer `d = &d_` and the parameter `d_`) makes
  the second set load again instead of reusing the first set's registers: the ROM's reload of `d` for the last
  dot product, with `d` then in r4. Casts to other pointer types of the same expression do not do this.
- **Normalised away (no effect at all on these functions):** the order of independent statements, the order of an
  inline helper's parameters, alias declarations, component locals (`fx32 ex = e2->x;`), `!x` against `x == 0`,
  `ndet = -det` against negating `det` in place, statement-level temporaries inside an inline helper.
- **Aggregates in memory get their slots in the order of first use; the members of one local object keep their
  declaration order.** (Note: in the `.hzc` debug drawing `0x0206b42c`, the real cause of `lo, hi, sz, o, a, b` was
  CSE spills of `unk_5C.unk_3C` / `unk_5C.unk_0C` rather than one local struct — see below.)
- **A store to the stack followed at once by a load of the same word** can be a CSE-spilled 64-bit load (e.g.
  `unk_5C.unk_3C[i]` before `_ll_mul`) or a whole-struct copy (`a = lo; b = hi;`), not only a `volatile` read.
- **The dropped low rounding add after `_ll_mul`** (`movs r0, #0; adcs r1, r0` with no `adds` before it) came from
  the zero landing in r0, the dead low word's register. In the debug drawing that happened once the three
  `>> 12` were computed before the three `- 3` (`x0 = g >> 12; ...; x0 -= 3;`).

### Found in the register pass, round 2 (2026-12-02)

- **Which value gets the lower callee-saved register is decided by weighted use counts, and the margin can be one
  use.** In the `.hzc` parser (`0x0206a1c4`) the zero constant takes r6 and the lengths/pointer/indices r7; the ROM
  has them the other way. Removing any one *unconditional* use of the zero (a `replace` position, a `resize` fill, the
  `if (*s)` test) flips both to the ROM's; adding one use of `v` (the value pointer) or of the float branch's index
  flips them too. Uses inside the `if`/`else` branches (the bool's `false` store, the double constants' zero low
  words) do not flip it: conditional uses weigh less than the loop body's. (Probe method: change a use, look only at
  which register `movs rN, #0` gets.)
- **Variable identity does not matter, live ranges do:** one `int n` for all three lengths and the three indices
  gives the same code as separate variables (mwcc splits a variable into its webs). Zero written as `0`, `0u`,
  `'\0'`, `char()`, `(u32)0`, `size_type()` is the same web.
- **A spill reload is placed right before the instruction that uses it, after the statement's memory reads.** With
  `px` spilled across calls and `f.o` in memory, `f.lo.x = px + f.o.x` and `f.o.x + px` both load `f.o.x` first;
  an inline helper taking the two (either parameter order, by value or by reference) is coalesced and changes
  nothing. Two *spilled* operands reload in operand order: with the origin as a separate `VecFx32 o` (scalarized,
  its components spilled) `px + o.x` reloads `px` then `o.x`, the ROM's order. But such an aggregate's home slot is
  the first in the frame (sp+40), before the memory aggregates, whatever the declaration order.
- **`#pragma scheduling off/on/<cpu>`, `peephole off`, `opt_lifetimes`, `opt_propagation`, `opt_strength_reduction`,
  `opt_loop_invariants`, `opt_dead_assignments off` change nothing in the ARM segment test** (`func_01ffa424`), at the
  function or the top of the file; `optimization_level 1`, `optimize_for_size`, `opt_common_subs off` and
  `global_optimizer off` change a lot. The ARM load order (`d.x, e2.y, e2.z, e2.x, d.z`) does not follow the source:
  component locals declared in any order before the products give the same code.

## Order of data

Each global, vtable and string is a section of its own in the object (all at offset 0). The linker places them in
the order of their sections, so their order in the object is their order in the ROM.

- **Data items are sorted by size, smallest first, with an unstable heapsort.** Tested (2026-12-01, small files and
  the unit at `0x02046e5c`):
  - The compiler collects one batch of data objects made while the file is compiled: globals, statics,
    temporaries (a constant passed by `const&`), local-array initializers and vtables, of every section. The list is
    newest first and is sorted by size alone with MSL's `qsort`, a heapsort. The deferred template phase makes
    later batches (class template statics, `allocate` strings).
  - Items of equal size come out in a permutation that depends on every item in the batch. With only equal sizes
    it is `n-2, ..., 1, 0, n-1` in creation order: "the reverse of their order of definition, except that the last
    one stays last".
  - Adding or moving any item reshuffles them. That was the "fixed shuffle" of `unk_0203df5c.cpp`'s four globals:
    with that file's other items in the batch (two `0xffff` halfwords, two 16-byte tables, a vtable), a simulator of
    the sort predicts all 24 definition orders. When an order does not fit, try the definition orders, or change
    when the items are created.
  - In `0x02046e5c` the nine zero temporaries of the tables' list inserts are created in the order the functions
    that first need them are compiled; the ROM's order needed an unused function that uses the tables in a fixed
    order first (`func_tables_standin`, a guess at an unknown cause).
  - With virtual bases (`src/collision/collision_shape.cpp`, 2026-12-02): each class whose vtable the file makes adds, in this
    order, its vtable, the construction vtables of its bases, then its VTT; the classes come in the reverse of
    their order of definition, and a base without virtual functions of its own after them. A simulator of the sort
    fitted all 24 orders of four such classes, and inverting it gave the class order the ROM needed (and showed
    that the ROM's batch had fewer header items than ours: see `UNK_020069B8_NO_FUNC_02044DB4`).
- **A class template's static members** (`s_instance`): the reverse of the order in which the file first refers to
  them. Tested. An unused inline function that refers to them is enough; it makes no code.
- **A global that has to come after a bigger one** (smallest first) cannot be in the same batch: in `0x0205e334`
  the ROM has the 0x80-byte pair table, then the object's 4-byte pointer, then a template's `s_instance`. The pointer
  as the base class template's static member (`Unk_020dec44_T<T>::s_instance`) puts it in the template batch after
  the table. Tested on the object (2026-12-02).
- **Vtables:** the reverse of the order in which their inline functions' copies are emitted, which follows the
  order the classes are defined in. Tested on `unk_0203df5c.cpp`: defining the base class before the file class
  put the file class's vtable first, as in the ROM.
  - The README's earlier rule "sorted by size" was a coincidence of the units then.
- **Strings:** with `-str pool`, one pool per object (`@stringBase0`), after the vtables, so a pool marks an object
  and its end. Strings used inside `allocator<T>::allocate` are static locals of their own, one per instance.
- **Explicitly instantiated static members** become ordinary definitions, mixed in with the globals and no longer
  multidef. Tested. Do not use explicit instantiation to order them.
- **A local array's initial values** (`u32 shifts[3] = {0, 8, 16};`) are an anonymous `.rodata` item, copied to the
  stack with `ldm`/`stm`. Two of them come out in the reverse of the order their functions are compiled. Seen in
  `unk_0203ff90.cpp`, where the ROM has the other order: a `static const` struct defined just before the
  earlier-compiled function, and copied by the later one, comes after it. Defined at the top of the file it changed
  the order of the file's `.data` items. A guess at what the original had.
- **Constants for pointers to member functions** (`&Unk_020f3618::func_020407dc`) are 8-byte `.data` items (function,
  adjustment), and an empty one is the runtime's `__ptmf_null` (`cxxabi_ptmf.o`, `0x020d9344`). Seen.
- **Loops over a vector:** with a `u32` index and a call in the body, the compiler adds a second register for
  `i * 4`; with an `int` index it does not (`0x02040b5c`). In `0x020407dc` a `u32 bit = 1 << i;` local did the same,
  and writing `(1 << i)` twice did not. Seen.
- **A struct copy shows the struct's layout:** fields copied one by one are scalars; three words copied with
  `ldm`/`stm` are a nested struct. `Unk_020f3618_14` is three `fx32`s, a struct of three words, a word and a `u16`
  (`ldrh`, unsigned). Seen.
- **A message struct with a constructor** (`Msg() : type(5) {}`) stores the type before its members' constructors
  run, which is the ROM's order in `0x02040b5c`; assigning the type after does not give it. Seen.
- **`new T()`, where `T` has no user-declared constructor**, does not zero `T`'s scalar fields with this compiler.
  Seen (`0x0203fcac`).
  - `Unk_020f3614` (now the resource table `Unk_0204c114_T<Unk_020f3614>`) zeroes its `u32` at `+0x18` (a count, from how `0x0206073c` uses it) in a constructor declared
    in the class body and defined `inline` after it.
  - Defined in the class body, the constructor changes the order of the template copies (above). Defined after the
    class, it does not.

- **When the creation order can't be read off, search the definition orders.** In the allocation object
  (`src/core/game_allocator.cpp`, 2026-12-02) six 4-byte `.bss` globals came out in orders that are not one fixed
  permutation of their definition order, even counting the unused `vblank_count$N` a `nitro.h` inline adds to the
  batch (the link drops it). With six items there are only 720 orders: compiling all of them (scratchpad
  `alloc_search.py`, about 30 s with 8 compiles at a time) found the one that gives the ROM's.

## Linking details

- **`FS_LOAD_OVERLAY`-style overlay numbers** are addresses of symbols, so they are loaded from the literal pool,
  not by `mov`. dsd's linker script defines `OVERLAY_n_ID = n`; a declaration `extern u32 OVERLAY_1_ID[];` and the
  address as the number reproduce `ldr r1, =1`.
- **A reference into a vtable** (`vtable + 8`, where the first function's pointer is) needs `add:0x8` on the
  vtable's start in `relocs.txt`, and no symbol at the `+8` address.
- **An object that holds multidef `.bss` copies needs a `.bss` range in `delinks.txt`**, even an empty one, at the
  place its copies would go.
- **A class with a virtual base** has a vtable with one more word at its start (the base's offset), so its
  constructor stores `vtable + 0xc`, and the base's part of the vtable `+ 0x20` (`Unk_020418d0`, `0x020dd29c`):
  `add:0xc` and `add:0x20` in `relocs.txt`. The delinker wants a symbol at the vtable's start, or the string pool
  before it seems to run into it.

- **The link drops data nothing refers to** (the map lists them as "Unreferenced symbols"), like functions. A data
  item only the ITCM or another object refers to survives only if `symbols.txt` names it as the object does; a
  function-local static of a template (`std::sort`'s `shuffle`, `allocate`'s string) is multidef (binding 13) and
  can be named so.
- **Gap objects' sections have byte alignment,** so a unit's `.data` range must end where its object's last item
  ends (padded to 4); padding before the next object's data belongs to the gap.
- **DTCM `.bss`, `.init` and `.ctor` of a game unit:** a static object in DTCM (`dtcm_begin.h`) gives a
  `.dtcm.bss` section (placeholder unit in `dtcm/delinks.txt` plus a `replace` line in `lcf_symbols.txt`), and its
  constructor a `__sinit_<file>` in `.init` with a pointer in `.ctor`; both are ranges of the unit in
  `delinks.txt`.

- **A pure virtual function's vtable slot holds 0** (no `__cxa_pure_virtual`). A vtable that seems to end in a stray
  zero word is a class with one more, pure, slot: the registry's kept class (`0x020e03c8`) has a third slot, and
  without it its `.data` came out 4 bytes short and the whole link moved. Seen (2026-12-02, `0x02074d0c`).
- **A copy of a template member that an unlinked object holds under a placeholder name** (`func_0206c464`, the
  `.hzc` object's `string::compare(pos, n, s, n)`) is not recognised as the same function: the link keeps the new
  object's copy too and the ROM grows. Name the placeholder with the copy's mangled name and `multidef`. Seen
  (2026-12-02).

## Constants

- **A NitroSystem block kind is compared as the word its four bytes make**, little-endian: the screen loader's
  `"SCRN"` test is `0x4e524353` (`'N' 'R' 'C' 'S'` from the top), not the multi-character constant `'SCRN'`, which
  mwcc packs the other way round. Written as the hexadecimal word (or a macro building it from the bytes), the
  compare's literal is the ROM's. Seen (2026-12-02, `0x0207139c`).

## The game's vector class decides the order (2026-12-09, `0x0209809c`)

- **Use the game's vector class (`Unk_020738a0_Vec`, with its user copy constructor) for vector arithmetic.**
  With free operators on `VecFx32`, explicit scalar statements or `fx64` locals, mwcc folds single-use values into
  the stores and picks its own order (y, z, x in one try); nothing tried changed that (normdiff 150..190 of 182
  instructions). With the class, the members as that type and a copy (`V damping(unk_68);`) at the top, the ROM's
  early loads, 64-bit spill pairs and frame came out at once.
- **`(a - b) * k` in one statement, both operators returning a constructor call,** gives all the subtractions
  (z, y, x) before the multiplies (x, y, z). `V d = a - b; d *= k;` interleaves each subtraction with its multiply.
- **A vector built with the constructor** (`V up(0, FX32_ONE, 0)`) is three stores; an aggregate initialiser
  (`VecFx32 up = {...}`) is an `ldm`/`stm` copy from `.rodata`.
- **Not everywhere:** in `0x020a0a74`'s draft, `u *= k` and `w *= q` in place of the three field-by-field multiplies
  took normdiff (`--noregs`) from 30 to 50..143; that function was written field by field. In `0x020986dc`'s unit,
  `v.lenSq()` and `(far - near) * t` then `+= near` matched two more functions (see its notes).
- **A zero word just before a unit's vtable** can be the previous unit's: a pure virtual last slot of the base class
  (see "A pure virtual function's vtable slot holds 0" above), here Unk_020e1afc's vf11 at 0x020e1b30.

## Found finishing `0x020986dc`'s unit (2026-12-09)

- **An object with a constructor declared inside a loop body makes mwcc hoist the loop's constants and spill
  them.** Seen, `0x02098704`: with `Unk_02093828 rec;` inside the `do` loop the 0 and 1 of `j = 0`,
  `used = TRUE/FALSE`, `done = TRUE` are stored to four stack slots before the loop and loaded where they are
  used; with `rec` declared before the loop they are `movs` in place. Where the ROM calls the constructor says
  which.
- **A constant or a value in an argument register for no visible reason: read the next callee first.** Three
  functions of this unit were register puzzles for two sessions and were each one missing argument: a shared 0
  in r1 was the second argument of the next call (`0x0209c274`), a value "kept in r1" with an id pushed to r2 was
  the second argument of a call in the other branch (`0x02098820`). Store shapes, declaration orders and
  wrappers all compiled to the same bytes meanwhile. (The six-temporaries behaviour found on the way is real in
  a small file but was not the cause: a constant shared by six or more stores through address temporaries is
  coloured before them, with five or fewer after them.)
- **Single-use values are computed where they are used; values changed in place are computed where they are
  written.** Tested in the unit (about 700 variants of `0x020994c8`'s lerp). `d = a - b` built by the
  constructor loads `b`'s members in argument order (z, y, x) but subtracts at the first use of each member; a
  copy changed in place (`r -= b`, `a.z -= b.z`) subtracts at once, in statement order. A helper taking the
  vectors by value and changing its copy is the way to get a chosen order. The same holds for a scalar:
  `p.y -= c; f(p.y)` loads p.y where p is initialised, `f(p.y - c)` loads it at the call.
- **A scalar local that has to sit after the vectors on the stack** can be the field of a local struct or an
  array of one (`0x02099d98`, the table pointer at sp+40 after two spilled vectors); as a plain local it took
  the slot after the first scalar whatever the declaration order.
- **`match.py diff` and `variants` count rows at equal offsets**, so a draft a few bytes short or long reads as
  ~200 rows however close it is. Check the size on the first line, and align the listings to count.
- **A local whose address is taken keeps its stores for one round of dead-code removal, and common
  subexpressions are found in between.** Seen, `0x020994c8`: four `p = c + d * t` on a vector, the x and y results
  dead in the last two. With `d` a plain local both have one product, `(fx64)d.z * t`, converting `d.z` then `t`
  (`asrs r1, r0, #31; asrs r3, r2, #31`). With `d` bound to a reference (`const V& d = diff(p, c);`), or a dead
  pointer, reference or whole-struct copy made of it, the dead stores into the last `d` live one round longer and
  keep the previous lerp's x and y products; that lerp's conversion of `t` is then shared by three products and
  stays a value of its own, computed first (`asrs r3, r2, #31; asrs r1, r0, #31`), after the dead ones are
  removed. The effect is per variable and does not depend on where in the function the address is taken: the
  same on `p` changes every lerp. So when two copies of the same source differ only in the order of two
  independent instructions, look for dead work that one of them still had during CSE, and take the address of the
  variable that carries it.

## Found linking the track check screen (`0x020c4640`, 2026-12-09)

- **A pointer local that has to sit above the parameters' registers can be the field of a local struct.** Seen,
  `0x020c4750` (vf26): a global's pointer loaded once and passed to a call in each of five `if` blocks. As a plain
  local it takes r5, below `this`/`a`/`b` (r8, r7, r6), as the 2026-12-07 rule says for three or more blocks. As
  `struct { T* m; } s = {global};` (or `T* m[1]`) it takes r8 and the parameters r7, r6, r5: the ROM's. The code is
  otherwise the same; a wrapper class with a constructor does not do it. The same trick moved a scalar's stack slot
  in `0x02099d98`.
- **Where inline functions and template instances land in an object** (link order; the object's sections are in
  that order). The class's in-class functions come first, in declaration order with D0 last (D1, vf15, vf23, D0),
  then the out-of-line functions in the reverse of the file's order. Around them:
  - the copies of the members' destructors and constructors (a counted pointer's, also the one a member array's
    cleanup takes the address of): right after the class's destructor and right after its constructor. After the
    constructor that makes them the **last** functions of the object, and when only an overlay refers to one, it
    looks like the next object's first function: `0x0209d370` (`Unk_0203fb84_T<Unk_0209d25c_128>`'s destructor,
    the puzzle editor's, overlay 2 uses it) and `0x020c45f8` (`Unk_Ptr<Unk_0208f1e8>`'s, the editor's settings',
    overlay 3 uses it) were both taken for the start of the unit after;
  - a plain inline function: right after the function that first refers to it (after D1 when that is the in-class
    destructor), or after D0 when its body comes later in the file than the reference;
  - a template instance first used in an out-of-line function: right before that function; first used in an
    in-class body, or by the destructor of a template base or member: at the end of the object (it is made when the
    class is completed).
- **An override with other parameters is a new virtual function**, and nothing in `match.py compare` shows it:
  the code is the same, the vtable is one slot longer and the data after it moves. Compare the object's vtable
  size (`objdump -t`, `_ZTV...`) with the ROM's before linking.
- **`compare` pairs by bytes, so a copy of an inline function can be "OK" under a name that belongs elsewhere.**
  The ROM's `0x020c45f8` has the bytes of four counted-pointer destructors the next object emits, and
  `add_unit.py` gave it the first of them. The link tells which names are wrong: by name it keeps the first copy
  of a multidef function in link order and drops the rest, also one that nothing referred to until then, so a
  name an earlier unit emits makes a copy appear there and the ROM move. A function at a unit's edge that only
  overlays refer to: look for it in the section order of the objects on both sides (`match.obj_functions`).

## Found finishing the save/load screens' base (`0x020c70c0`, 2026-12-09)

- **A template copy three times the draft's size with a huge frame: check for parameters by value.** `std::sort`
  with a comparator was 0xa10 bytes with a 1268-byte frame in the ROM against 0x294 in the draft. The comparator
  takes its two items by value; the item has a non-trivial copy constructor, so each call copies both to
  temporaries and passes their addresses. The comparator's own code reads through pointers either way, so it
  matches as `const T&` too and says nothing. Tiny iterator functions the ROM keeps out of line (`operator=`,
  `++`, `!=`) are a second sign (probably the copies make the helpers too big to inline them).
- **A generated copy constructor is recognisable**: member by member in declaration order, a `char[12]` inside a
  struct member as a pointer loop that counts down from 12 (`ldrb; adds; strb; adds; subs; cmp #0; bne`). A loop
  written in a copy constructor indexes upward (`ldrsb [base, i]; cmp i, #12; blt`). It is generated member by
  member (and the class passed by address) when any member has a user copy constructor; it can stay out of line.
- **Member-by-member copies into a local: the scalar members before the first aggregate member are kept in
  registers or spill slots, the rest are stored in the local.** In `std::swap`'s `T tmp(a); a = b; b = tmp;` the
  ROM keeps word 0 in a register and stores the other 15 members (frame = the item plus 4). With the first
  aggregate (a 12-char struct) at 0x19 seven scalars were spilled; with a one-word struct at 0x04 only word 0
  is. A member with a user copy constructor does not count as that aggregate: placed before it, every member is
  stored. Same family as "A struct copy into a local drops the scalar members before the first aggregate member"
  (race result screens). When a copy keeps the first few words in registers, the member after them is a struct.
- **An enum member counts as that "first aggregate"; an integer, a pointer or `fx32` does not** (2026-12-09,
  later). With `enum E unk_04` after the pointer at 0 the swap keeps word 0 alone in a register, as the ROM does;
  `s32`, `u32`, `int`, `void*` and `fx32` there do not give it. A union, a 32-bit bit-field struct, `s32[1]` and a struct
  with only an `operator=` behave like the enum; a one-word struct with a constructor does not. So where a copy
  keeps the first words in registers and the next member is read as a number, try an enum before a wrapper
  struct. The same holds for the record copy of the race result screens (0x020c06c4): `Unk_02093828::unk_04` as an enum
  replaced the stand-in record that wrapped it in a struct.
- **`std::vector<T>::push_back` with its helpers left as calls is a T that is not trivially copyable.** The base
  screen's push_back (0x020b9448) calls `capacity`, `end`, `construct` and `sub_push_back`; with a trivially
  copyable element mwcc inlines them all. `construct` then holds the generated member-by-member copy behind the
  placement new's null check (0x020b94b8), and `construct_at_end` has it in its loop (0x020bbedc). Check the
  element's members for a class with a user copy constructor before reaching for `#pragma inline_depth`.
- **Variants of a header: every header on the include path between the source and it must be copied too.** A
  quoted include is looked up beside the including file first, so a modified header beside the variant's source is
  not seen when another header in src/ includes it; the run then reports the unchanged result for every variant.
- **A const inline accessor is a different form from a non-const one** (method 1 of the hot seat race again):
  `nameOf(i) const` gave a second `base + i * 12` from the kept product where `unk_FC[i]`, a reference, a pointer
  local and a non-const accessor all shared the first address, and it moved `this` and a parameter to the ROM's
  registers on the way (`0x020c767c`).
- **`memcpy` of a constant size reuses a multiplier as its count**: `memcpy(a[i].name, src, 12)` with 12-byte
  elements is `movs r2, #12; muls r1, r2; ...; subs r2, #1` in the ROM.

## Found with the recording `Unk_0209f3d8` (`0x0209e1e4`, 2026-12-10)

- **A flag byte kept in a `u8` local takes a late register; in a `u32` it takes `r0`.** Seen in `0x0209e470` and
  `0x0209e9b8`: `u8 flags = buf[pos];` put the flags in `ip` or `r5` and moved every value of the function one
  register down; `u32 flags` gave the ROM's `r0` (and `orrgt r5, r5, #1` without the `and #255` after it).
- **`x = a[i]; i++;` and `x = a[i++];` are different code** when `a` and `i` are fields: the first loads `a`, adds,
  loads the byte and stores `i`; the second stores `i + 1` before it loads `a`. The same for a pointer
  (`u8* head = &buf[pos]; pos++;`): with `pos++` inside, `buf` is loaded after the store and reused by the next
  statement, where the ROM loads it again.
- **`const u8* p = buf + pos;` then `p[0] | (p[1] << 8)`** loads `buf` before `pos` and keeps `p` in a register of
  its own; `buf[pos] | (buf[pos + 1] << 8)` loads `pos` first and shares a register. All of `buf[pos + i]`,
  `(buf + pos)[i]`, `*(buf + pos + i)` and `(&buf[pos])[i]` give the second form.
- **A cast of a member's address** (`(*(Mtx*)&unk_1C).row1.x += x`) costs an `add rN, this, #offset` and accesses
  through it; indexing the member itself (`unk_1C.m[1][0] += x`) does not.
- **`abs` as a macro and as an inline function differ** when the value is used again later: after
  `ABS(d.x) < K && ...` failed, a second `ABS(d.x)` reuses the register the first loaded; with an inline function
  the second test loads `d.x` again (the ROM, `0x0209ee00`).
- **A local for a pointer read from another object** (`Car* c = e->unk_4C;`) against the expression repeated
  (`e->unk_4C->...`, which is loaded once anyway) permutes three scratch registers of the block.
- **The place of a statement decides which instruction fills a load's delay slot.** `a = c->x >> 6; b = c->y >> 3;
  if (unk != a) ...` loads both fields first; `a = c->x >> 6; if (unk != a) ...; b = c->y >> 3;` gives the ROM's
  order, with the constant of the loop that follows (`mov r7, #255`) moved up between the first load and its shift.
- **The game's vector class is not everywhere** (see "The game's vector class decides the order"): the cross
  product in `0x0209e470` has the ROM's load order only as NitroSDK's `VEC_CrossProduct` body in an inline function
  taking pointers (x, y, z computed into locals, then stored); the class's `cross`, a free function taking
  references and explicit statements all load in another order. The differences of two rows in `0x0209e9b8` do
  come from the class (`V d = t->row1 - m->row1;`, z, y, x loaded first).
- **`delete f;` tests for null itself**; an `if (f != 0)` around it is a second test in the code.

## Found with the particle system `Unk_0209f5b8` (`0x0209f470`, 2026-12-10)

- **`x -= K;` subtracts a literal, `x - K` in an expression adds its negative.** In `0x01ffeb58`,
  `h = (y - 0x2666) >> 2` (and every form of it: an inline function, a `const` local, unsigned, `+ -0x2666`) gives
  `ldr r0, =0xffffd99a; add r0, r4, r0`. The ROM's `ldr r0, =0x2666; sub r0, r4, r0; movs r4, r0, asr #2` comes
  from `h -= 0x2666; h >>= 2;`, and `h` has to be the variable that already held `y` (a second variable takes
  another register and moves the six that follow).
- **Four words copied as "load all, then store all"** (`0x0209f5b8`) come from an inline function returning the
  struct by value (`unk_14 = p->get();`). Assigning the member, a reference to it, a copy constructor, a local copy
  or a `set(r, g, b, a)` all give load/store pairs.

## Found with the particle system `Unk_0209f7ec` (`0x0209f724`, 2026-12-10)

- **`VecFx32 v = {0, 0, 0};` is not a copy from `.rodata`**: an all-zero aggregate is `add r0, sp, #N; mov r1, #0;
  str r1, [r0]; str r1, [r0, #4]; str r1, [r0, #8]`, and `r0` is then the argument of the call that follows.
  Member assignments, `VEC_Set`, an inline function and a constructor give `str r0, [sp, #N]` three times and
  `add r0, sp, #N` after. An aggregate with a non-zero value is copied from `.rodata` (`ldmia`/`stmia`), and the
  `.rodata` items are in the order of the declarations except that here `up` (declared before `target`) came
  after it.

## Found with the text particle system `Unk_020a0210` (`0x0209f8cc`, 2026-12-10)

- **The order of the declarations of locals decides registers and stack slots**, also for variables that are
  only assigned much later. `0x0209f8e8` (0x718 bytes, 31 locals) had the ROM's operations with the locals declared
  at first use, but 417 of 454 rows differed and it was 12 bytes short. Declaring them at the top and moving
  them: the loop counter `i` first gave the ROM's size and all but 79 rows (seen here, not tested further: the
  corners, declared last, have `r4` to `r7` and the steps declared before them `r8` to `r10`); the pointer and the first value of the last loop
  before the 12 corner variables gave them the first two stack slots. A search that moves one declaration at a
  time and counts differing rows finds this in a few hundred compiles (a throwaway script; `match.py variants`
  with `PERMUTE` does the same for a small block).
- **A fixed-point multiply by an unsigned constant is a 64-by-64-bit multiply**: `FX_MUL(x, 0x8cdu)` gives
  `umull` and two `mla` (one with the constant's high word, 0, taken from whatever register holds 0, here the
  loop counter), and the literal is loaded again for each use. A signed constant gives `smull`.
- **Three statements in the order z, y, x** are needed where the ROM computes them so (`hz`, `hy`, `hx`): the
  compiler keeps the order of independent multiplies.
- **`(fx32)(0.5 + n * FX32_ONE)` with an integer `n`** calls `_dflt`, `_dadd` (the constant first: its low word 0
  is kept in a stack slot) and `_dfix`.

## Found with NitroMain (`0x02003000`, 2026-12-10)

- **`#include <algorithm>` gives an object MSL's two nibble tables** (`.rodata`, 16 bytes each, multidef:
  `count_leading_zero_nibble`, `count_trailing_zero_nibble`, function-local statics of inline functions), used or
  not; `<vector>`, `<list>` and `<string>` include it, and so do the game headers that use them. The link keeps the
  first object's copy, so the first game object in link order that includes `<algorithm>` supplies 0x020d8490.
  The two tables' order is decided by the object's whole data (the size sort; equal sizes): `<nitro.h>` +
  `<algorithm>` alone gives leading, trailing, with `int x = 1; int y;` added trailing, leading. In NitroMain's
  object no include order or data order gave the ROM's trailing, leading; the object did not include them.
- **The size sort's permutation includes every data item of the object** (`.data`, `.bss`, `.dtcm`, `.dtcm.bss`
  together, and header items such as `GX_SetVCount`'s `static vu32 vblank_count` and two 2-byte `.data` items of
  the SDK headers). Dropping headers changed the `.dtcm.bss` order of the same definitions; inverting the
  permutation from one compile (as above) gave the ROM's order again in one step.
- **Calling an inline virtual function by name through a derived pointer emits a copy** of the inline definition
  (`_ZN12Unk_020f35e03vf3Ev`, 8 bytes, ARM) in the calling object; the call itself is still virtual. Calling it
  through the base class pointer did not.
- **A global read twice in one expression context is loaded once**, also across `MI_DmaCopy16Async`'s argument
  setup; the ROM loads `data_027e0494` again for the address after the `!= 0` test. `volatile` gives the reload.
- **A read-modify-write of a halfword register** (`*(vu16*)(HW_OAM + 4)`, keep 0x0fff, or in `level << 12`) as one
  expression put the two values in r1/r2 swapped against the ROM; three statements through a `u32` local
  (`v = reg; v &= 0x0fff; v |= x << 12; reg = (u16)v;`) gave the ROM's registers.

## Found with the template copies at `0x020958a4` (2026-12-10)

- **An object can survive as template copies alone.** 0x020958a4..0x02095904 is three copies
  (`Unk_Ptr<?>`'s destructor, `Unk_Ptr<Unk_0208e034>`'s constructor, `std::string::swap`) and nothing else: the
  first copies of those names in link order, kept because later objects and overlays call them, while the
  object's own functions and data were dropped. Reproduced with steering code: a function calling
  `std::string::swap` first in the file, then a class with an `Unk_Ptr<X>` and an array of `Unk_Ptr<Y>` whose
  constructor (out of line) is followed by the copies of `Unk_Ptr<X>`'s destructor and `Unk_Ptr<Y>`'s constructor;
  the class's functions, the function and the copies with earlier names are dropped by the link
  (`docs/2026-12-10_object_020958a4_notes.md`).
- **`std::string::swap` is out of line** (MSL `basic_string::swap`, a template member): `a.swap(b)` makes a copy
  (0x32 bytes Thumb, `if (this != &str)` then the 12-byte rep swapped as a struct) after the class's copies, and
  the call stays a call.

## Found with the layers' ITCM sort round (`0x01ff9950`, 2026-12-10)

- **`v[i]` and `v[i + 1]` in a loop over `i` become `i * 4` and `+ 4` offsets; a separate `u32 j = i + 1;` gives a
  shift of its own** (`adds r0, r4, #1; lsls r1, r0, #2`), and the address `&v[j]` is formed once and reused.
  Seen (Thumb). Where `j` is assigned decides the loop's first two instructions: `j` before anything of `v[i]` is
  read gives `adds` (j) before `ldr` (begin); reading `v[i]`'s key into a local (or taking a reference to `v[i]`)
  first gives the `ldr` first. Assigning `j` inside the condition (`v[j = i + 1]`) does not move it.

## Found with the wheels' ITCM methods (`0x01fff258`, 2026-12-10)

- **Returning a named local by value writes the caller's slot directly** (named return value): `Vec v(unk_1C);
  MTX_MultVec43(&v, &m, &v); return v;` built v in the return slot and tail-called `MTX_MultVec43` (0x2c bytes).
  The ROM's `func_01fff308`/`func_01fff384` make v in a 16-byte frame and copy it out after the call; copying into
  a second local first (`Vec r(v); return r;`) gives that.
- **Three fields loaded before a two-step clamp:** the ROM's `func_01fff35c` loads all three fields first and builds
  the result in the first one's register. Plain `if` chains on the fields load the upper bound only when it is
  needed; locals `lo`, `v`, `hi` (in the ROM's load order) and the `if`/`else if`/`else` assigning a fourth local
  give the ROM's code (a nested `?:` on the same locals puts the inner result in v's register, 2 rows).

## Found with the race frame (`0x01fffa74`, 2026-12-10)

- **`c == K || c == K - 1` on a small local becomes a range check** (`add`, `cmp #1`, `movls`). The ROM's two
  compares came from reading the value twice in the condition (`(u8)e->f == 0x81 || (u8)e->f == 0x80`; the load is
  still done once). A switch with the two cases compares the lower value first.
- **A constant already in a register is reused for a store**: `BOOL b = FALSE;` declared before an `if`/`else`
  whose `else` stores 0 made that store use b's register; declared after the `if`/`else` the store had its own
  `mov #0` (the ROM's), and b's `mov #0` is still scheduled before the branch.
- **A global argument after call arguments is loaded after the calls** (`f(g, h(x), k())` loads g last); the ROM
  loading it first came from a local read before the statement.
- **An inline getter changed which callee-saved register a value got** (`pl = get(players, i)` against
  `players->unk_00[i]`, r8 against r9, the inlined loop's counter taking the other).
- **`&s->field` of a by-reference vector**: reading `a.x - b.x` etc. through a `const Vec&` whose referent is a
  field keeps `add rN, base, #off` and indexed loads only when the reference comes from an inline getter's return
  (`0x01fff43c` draft); passing `p->unk_88` directly folds the offsets into the loads.
- **A random number masked as an argument** (`f(o, rng() & 3, ...)`) had its `and` scheduled after the following
  argument loads; in a local `r` before the call the `and` follows the call at once, as in the ROM (`0x01fff43c`).

## Found with the rest of DTCM (2026-12-10)

- **DTCM holds every object's `.dtcm`/`.dtcm.bss` in link order, the overlays' objects included.** The lsf's
  `Object * (.dtcm)` matches overlay objects too, so an overlay object's DTCM globals land in the static module's
  DTCM at that object's place in the link (overlay 3's `__sinit_ov003_02121970` constructs eight `Unk_Vec2`s at
  `0x027e0bbc..0x027e0bfc`). The game's link order mixes overlay objects in with the static module's.
- **A singleton pointer is defined in its class's file**, not in the file that creates it: NitroMain's four DTCM
  pointers and the eight `unk_02091efc.cpp`/`unk_02092e38.cpp` create stand in DTCM in the order of their classes'
  constructors across the static module and overlays 2 and 3 (`docs/2026-12-10_dtcm_notes.md`). Seen, not shown.
- **Inverting the size sort's permutation again works in one step**: two DTCM items (1 and 4 bytes) added to
  `unk_02046e5c.cpp` moved its nine 4-byte `.data` temporaries; the slot map read from `romdiff.py`'s nine
  differing pool words, applied to `func_tables_standin`'s call order, gave the ROM's order at the first build.

## Still open

- ~~Why a call inside an inlined template helper stays a call (the `getInstance` case above).~~ Answered: inlining
  a body is all or nothing for its calls (see "Inlining").
- Why `addRef` is never inlined.
- What the source of the sprite setters had in place of `#pragma auto_inline off` in `unk_0203df5c.cpp`. Something
  made them bigger than their code: about 14 code-free statements each, which is a lot for a two-line setter.
- Whether `unk_0204288c.cpp` and `unk_02042a10.cpp` are one file with 5 code-free statements in `func_020429fc`, or
  two files. Both match.
- What the original referred to the tables with, before `vf0`, in the order of their `s_instance` copies
  (`func_tables` in `unk_0203df5c.cpp` stands for it). No accessor or other function in the ROM shows it.
- In `unk_0203ff90.cpp`: what kept `0x02040ed4` out of line (the pragma stands for it), and whether `0x0204037c`'s
  shift table was a constant of its own (`s_shifts`) or something else that comes after `0x020404ac`'s.
- When the declaration order and when the assignment order decides the registers (see "Registers").

**Volatile reads stay at their statements (2026-12-02, `0x0205e334` vf7).** A plain read into a local used once is
sunk into its use, so the register pressure at that point is lower than the source suggests. When the ROM loads two
values before a constant address it then combines them with (`ldr ta; ldr tb; ldr =table`), and the allocation only
fits with both live at once, reading them volatile reproduces it: the loads stay where they are written, and the
extra live values change which arguments are moved to callee-saved registers at entry. Dummy assignments (`x = x | 0`)
do not do this: they are removed first.

## Found in dsVisual3dContext (`0x02071d9c`)

- **Indexed loops over vectors: the element type decides strength reduction.** `vector<T*>` and `vector<s32>` are
  walked by a byte offset that steps by 4 (`ldr rX, [base, off]`, `add off, off, #4`); `vector<u32>` is indexed with a
  scaled register (`ldr rX, [base, i, lsl #2]`). An `int` counter keeps the scaled form even for pointers.
- **`movs rA, r0; moveq rA, rZero` after an allocation** is an inline helper that returns 0 early on a null result
  (`if (p == 0) return 0; ...; return p;`). Placement `new`, a ternary, a class `operator new` and a plain `if (p)`
  give `movs; beq` only. When the zero is spilled it is `ldreq rA, [sp, #n]`.
- **`continue` duplicates the scope's destructors**: a loop body with `continue` before a local with a destructor
  goes out of scope gets one copy of the destructor at the `continue` and one at the end.
- **Reading fields through a pointer local** (`const VecFx32* p = (const VecFx32*)&obj->x; ... p->y, p->z`) keeps the
  base in a register and reads the later fields off it; reading `obj->y` directly folds the offsets.
- **Where later-round template copies go**: with the file ending inside an ITCM section (`itcm_begin.h` with no
  `itcm_end.h`), the copies instantiated at the end of the file are `.itcm`; with `itcm_end.h` they are `.text`. The
  ROM's dsVisual3dContext has only some of them in ITCM, so the rule is finer than this.
- **The copies a function needs are written at the next declaration after it, in the section in effect there.**
  In dsVisual3dContext the vector push_back group `0x02071e04` needs is `.itcm` (after `0x01ffa9b4`) when nothing
  but `itcm_begin.h` stands between `0x02071e04` and `0x01ffa9b4`, and `.text` (right after `0x02071e04`) when a struct
  definition or the ITCM arrays stand between them. So an ITCM function's neighbours in the source decide which
  `.text` function's copies land in ITCM. Tested on the object (2026-12-02, third run).

- **A parameter moved at entry to the register an argument uses (`mov r3, r0`) is that argument.** dsVisual3dContext's
  shape callback keeps `rs` in r3 up to a `blx`: the virtual call takes `rs` as its third argument. No shape of a
  two-argument call reproduces the move (2026-12-02, fourth run).
- **A zero stored in a branch and also left in r0 is the return value.** The material callback's null branch stores
  one `moveq r0, #0` three times and returns it: the function returns 0 there (and 1 on the other path), so the
  shared zero is the return register. Stored as `l` (known 0) or as literal zeros without the return, the zero takes
  another register.
- **`vector::at`'s copy comes out first of the end-of-file template instances whenever a plain function of the file
  calls it**, whatever calls it elsewhere; through a non-inline function template it comes out much later. Tested
  on dsVisual3dContext (fourth run).
- **A static member function of a class template comes out with the copies made late, a plain template member
  with the first.** In dsVisual3dContext `vector<T*>::at`'s copy (`__vec_deleter<u32>::at`) always came out first of
  the end-of-file copies, but a static member function of a class template declared in the file (like the tables'
  `getInstance`) comes out after Entry's `move_construct_to_end`, where the ROM has the animation list's at
  (`0x0207421c`). Whatever order the callers have in the source, the position stays. Its body has to be the at code
  itself (`if (i >= v.size()) __msl_error(...); return v[i];`): calling `v.at(i)` makes it a 12-byte stub with
  `at`'s copy after it.
- **An inline cast to a reference keeps the element's load late.** `vector<T*>::at` is `reference(base::at(n))`: the
  caller keeps the returned address and loads the element after the next call (`mov r5, r0` ... `ldr r2, [r5]`). A
  function returning `T*&` (or a C cast at the call) gives an immediate `ldr r5, [r0]`; an inline wrapper with the
  same functional cast (`typename V::reference(at(v, i))` over a function returning `u32&`) gives the ROM's code
  (dsVisual3dContext, fifth run, 2026-12-02).

## Found in the texture manager and the palette slots (2026-12-02)

- **Compare slot vectors as pointers.** `(T*)v[i] == p` gives the ROM's `cmp` operand order; the same compare done
  as `u32` swaps the operands.
- **A `BOOL` helper materializes 0/1.** Four-word name compares written as a condition (a macro, `a[0] == b[0] && ...`)
  branch straight on each compare; through a function returning `BOOL` the result is built as 0/1 first.
- **An inline accessor's locals take the last stack slots** (NitroSystem's `NNS_G3dGetResNameByIdx` and
  `NNS_G3dGetResDataByIdx`: their header pointer is the inline's local).
- **The ROM's add of zero** (`movs rX, #0` reloaded from the stack, then `adds`) came from accumulating onto a spilled
  constant: `sz += s; sz += s >> 1;`.
- **`clear()` and `resize(0)` differ.** `resize(0)` tests the size first; `clear()` does not.
- **A value computed before a stack argument is stored is a variable assigned twice.** In `func_02078394` the ROM
  computes the palette address (`q->unk_18->unk_0C + i * 16`) before it stores the fifth argument: written
  `src = q->unk_18->unk_0C; src += i * 16;` it is computed at its statement; assigned once, it is folded into the
  call and computed after the store.
- **Where an increment goes decides a register.** In `func_0207847c` `idx = ...; dict = ...; idx++;` keeps the
  dictionary in a scratch register and gives the entry header the dead `tex`'s callee-saved one; `idx = ... + 1`
  before `dict` does the reverse.
- **A name-pointer local and the count read in the loop test** (`for (j = 0; j < tex->dict.numEntry; j++) { const
  u32* v = NNS_G3dGetResNameByIdx(&tex->dict, j)->val; ... }`) give `func_02078664` the ROM's spilled count and
  register-held header; with the count in a local, or the accessor inside the compare, the two swap. Each change
  alone did nothing (40 or 44 rows): only the pair matches.

## Found in the 2D map context (2026-12-02)

- **A field pair read through a pointer local.** When the ROM loads the first word of a two-word field from
  `base + off` and the second through `add rX, base, #off` / `ldr [rX, #4]`, the source read both through a pointer
  to them (`P* q = (P*)&e->unk_14; x = q->unk_00; y = q->unk_04;`); a struct copy or direct field reads give two
  `base + off` loads. A store back the same way needs a second pointer local, not the first one kept live.
- **A null-checked pointer copy.** `if (h.p.ptr != 0) x = (T*)h.p.ptr; else x = 0;` keeps the ROM's
  `cmp; strne; moveq; streq`; a `static_cast` or `?:` with a zero offset is folded to a plain store.
- **An array base computed after a loop's guard** came from a byte-offset address written inside the loop
  (`(T*)((u8*)p + off)`); `p->arr` or `&p->arr[0]` (inside or outside the loop) is computed before the guard or
  folded into the element addresses.
- **A branch order:** `if (x != 0) {A} else {B}` puts A first (`beq` to B); several of this object's functions test
  the wide screen and the extended palette this way.

## Found in the OBJ VRAM allocator and the particles' drawing (2026-12-02)

- **An address shared with a load is computed where the load is.** `v = map[i]; if (v < 0xfff) {...} else { u16* q
  = &map[i]; ...}`: the compiler shares `map + i * 2` between the load and `q` and computes `q` before the
  `v < 0xfff` test (spilling it there). Writing `q` through another expression that has the same value
  (`&p->unk_00[i]`, where `map` is a copy of `p->unk_00`) keeps them apart, and `q` is computed in the `else`, as in
  the ROM's `0x0207a4f8`. All the usual same-expression spellings (`map + i`, `(u16*)((u8*)map + i * 2)`,
  `(u32)map + ...`, `q = map; q += i;`) are normalised to one and shared.
- **`r++, j++` against `j++, r++`** in a `for` increment is not normalised away when the two are in different
  registers: it orders the two `adds`.
- **A `vector<u32>` read as `vector<T*>`** (`*(std::vector<T*>*)v`) gives the byte-offset loop (`ldr r1, [r2, r1]`,
  the offset spilled) the ROM's `func_01ffb7c0` has; the `u32` vector indexes with `lsl #2`. Same rule as
  `dsVisual3dContext`'s.
- **Spill slots are not always in declaration order.** In `func_01ffb7c0` (a large ARM function with most values
  spilled), moving declarations to the top of the loop body in any order, or splitting declaration from assignment,
  gives the same code: the slots follow the values' first definitions in the code, not the declarations, there.
  (In the smaller functions of this file and others, declaration order did decide.)

## Found finishing `.hzc` (`0x02069814`) and `0x0207eacc` (2026-12-03)

- **CSE-spilled member reads look like stack-copied structs (`0x0206b42c`).** When the ROM stores a struct's fields
  from `this` to the stack as they are first used (`ldr r2, [r5, #104]; str r2, [sp, #88]; subs r2, r3, r2`), or
  copies an `fx64` member word-by-word to the stack and immediately reloads it before `_ll_mul`, do not reach for an
  anonymous local struct or `volatile` reads: `mwccarm` CSEs repeated non-aliased member reads
  (`unk_5C.unk_0C.x/.y/.z`, `unk_5C.unk_3C[0..2]`) into spilled temporaries automatically. Those CSE temporaries land
  after unaddressed local structs (`lo`, `hi`) and before addressed locals (`a`, `b`), and because they are spilled
  virtual registers (not explicit `LOAD` nodes), `ADD` with another spilled operand reloads operand 1 before operand 2
  (`ldr r2, [sp, #12]; ldr r0, [sp, #88]; adds r0, r2, r0`).
- **`lo.x = mul; lo.y = mul; lo.z = mul; lo.x += o.x; ...` prevents folding `+=` into the first `_ll_mul`.** Writing
  `lo.x = mul + o.x` or `px = mul; lo.x = px + o.x` lets `mwccarm` sink `px` into `lo.x` before `py` and `pz`.
  Splitting into three assignments followed by three `+=` keeps all three multiplies before all three adds and
  reproduces the 64-bit `px`/`qx` spills.
- **Whole-struct assignment (`a = lo; b = hi;`) copies word-by-word from memory without reusing registers.** No
  `volatile` reads are needed when the ROM reloads `hi` from the stack right after storing it.
- **Copying a pointer parameter into a local (`const char* s = str;`) can break a callee-saved register tie.** In
  `func_0206a1c4` (32 → 0 rows) this flipped `r6`/`r7` between the zero constant and the length/index group.
- **2D tile-map context (`0x0207eacc`):** declaring `int n = 0;` before `Unk_02047bfc* e = p->unk_DC;` fixed
  `func_0207fd98` (27 → 0 rows); declaring `u16` locals (`c, k, t, cur`) before `row`/`n`, sharing `k` across
  narrow/wide branches, and reading `scr->unk_1C` via `*(u16* volatile*)` to prevent hoisting matched `func_0207f288`
  (275 → 0 rows).
- **Linking gotchas with newly linked C++ TUs (`0x02069814`):**
  - Explicit template instantiations in earlier TUs (`src/resources/name_tables.cpp`) emit both `C1` and `C2`; if `symbols.txt`
    named an uncalled constructor `C2` (`0x020446e4`), linking the first C++ caller of `C1` causes `mwld` to keep both
    and shifts `.text` (`+0x74`). Rename the `symbols.txt` entry to `C1`.
  - An unrenamed template symbol in a newly linked TU that an overlay calls (`func_0206c058` from `ov002`) can emit an
    8-byte veneer at the end of the overlay's `.text`, shifting the overlay's `.rodata`/`.data`/`.bss` (`+0x20`).

## Found finishing `0x0206daa8` and `0x020774f0` (`dsParticleContext`) (2026-12-05)

- **Member vs. non-member vector operators + struct locals (`func_01ffb7c0`):** A `VecFx32`-derived class (`PVec`) with
  **member** `operator*`, `operator+`, and `operator-` returning `PVec(x, y, z)` evaluates the left operand before the
  right operand and each constructor's arguments right-to-left (`z, y, x`). Declaring `PVec A, B;` (instead of 6
  separate `fx32` locals) lets `mwccarm` match the exact 2D billboard rotation schedule (`U.z, U.y, U.x` before
  `FX_CosIdx`, interleaved `R*cs`/`R*sn`, `A` in `x, y, z`, `U.z*cs`/`U.y*cs`/`U.x*cs` before `B.x, B.y, B.z`) with
  exact frame `0x134` and 0 diffs across all 934 instructions.
- **Struct locals vs. scalars affect spill-slot ordering (`func_01ffb7c0`):** Changing `fx32 x0..z1` to `VecFx32 v0, v1;`
  moved `s` from `sp+80` to `sp+68` (before `v0.z, v1.y, v1.z` at `sp+72..80`) even though `v0, v1` are fully
  scalarized.
- **Preventing CSE on identical `FX_MUL` calls while keeping operand order (`func_01ffb7c0`):** Using the `s16` field
  directly (`FX_MUL(B.x, p->stretch)`) in one set and a `fx32` local (`FX_MUL(B.x, st)`) in the other prevents CSE
  without swapping the `smull` operands.
- **Hoisting first 64-bit products and letting `mwccarm` CSE member reads (`func_01ffa424`):** Computing `p1 = d.x * e2.y;
  p2 = d.z * e2.y;` and `r1 = e1.x * d.y; ...` before subtracting, and reading `(fx64)seg->unk_0C.*` directly instead of
  caching in locals, matched `func_01ffa424` cleanly with zero `volatile`.

## Argument before the object (2026-12-08)

For a virtual call `p->vf(arg)`, mwcc 1.2 SP3 (Thumb) loads the object pointer `p` first and the argument second,
whatever the argument's form. Ruled out in test files (`windows/cw_try.py`) and in the two functions that need the
other order (Unk_020cb834::vf26 at 0x020cb3ec+0xee, the name entry screen's vf8 at 0x020d33bc+0x104): a local for the
argument (anywhere: top, before or after the assignment, in a block), a local for the object, `p.ptr->`,
`(*p).`/`operator*`, `operator->`/`get()` on a counted pointer, a reference to the global, a `const s32&` parameter,
an enum parameter or cast, `u16`/`(s32)(u32)` casts, `+ 0`, a comma, `*&`, array/`(*g).`/`*(s32*)g` forms, a field at
another offset or in a base or nested struct, a global object instead of a pointer, static member and static inline
getters, inline getters with a local or `(void)0`, getters defined below their use (with and without `inline`), a
default argument, a pointer to member function, an inline helper taking the arguments in either order, a
`volatile` pointer, chaining the call to the assignment.

Two things put the argument first:
- **a call in the argument** (the call result is made first, as in the `create` functions of the tag tables);
- **control flow in the argument, even if the optimiser removes it later.** `g ? g->x : 0` and an inline
  `for (int i = 0; i < 1; i++) { return g->x; }` both load the argument before the object. A one-statement
  `do { } while (0)` does not (folded before the order is fixed). A struct passed by value also goes first, but
  through a stack copy.
  Which control flow counts (`0x020986dc`, 2026-12-09): only a loop. `while (1) { x = g->x; break; }` and an inline
  that loops to a bound passed as 1 work like the `for`; `for (;;) { ...; break; }`, `switch (0) { default: }`,
  `if (1)`, `1 ? g->x : 0`, a `goto` to the next line and an inline `i < 1 ? a[i] : 0` with a constant index do not
  (folded before the order is fixed).

In both keyboard calls the ROM's order came only from the two together: a non-virtual inline wrapper on the keyboard
(`func_vf6(s32 l) { vf6(l); }`) called with the loop getter `Unk_020ffbe0_getUnk00()` (src/menus/text_table.h). Either one
alone leaves 6 rows. Both are REVISIT stand-ins; the original probably had an inline getter of the language with a
real test in it (for instance one that maps a missing language to a default) that the optimiser could fold here.

The loop stand-in works for plain loads too: wrapping the load the ROM does first in `for (int i = 0; i < 1;
i++) { v = ...; }` and passing `v` matched four functions of the puzzle editor (draft `unk_020986dc`): a call's
second argument loaded before its first (0x02098b48), and an array index loaded before the array's base
(0x02099054, vf3). Put the loop around the value that comes first, not the other one (around the other: 4 rows
instead of 0 in 0x02099b7c).

## Copies: memcpy against the implicit copy (2026-12-08)

An inlined `memcpy` of a constant size computes the destination address first; the implicit member-by-member copy
(`*this = other`, or the default copy assignment) computes the source first. For a char array member that the ROM
copies with the destination in the first register, write `memcpy(a, other.a, sizeof(a))` (0x02093718, linked).

## A local index assigned twice (2026-12-08)

`c[j + off]` in a loop lets mwcc hoist `c + off` out of the loop (an extra register). `u32 k = j; k += off; c[k]`
keeps the ROM's `add ip, j, off; ldrb [c, ip]` on every pass (0x02088bc4's first loop); `u32 k = j + off` does not.

## Stack slots: where a value goes (2026-12-08)

Worked out on the network race texts (`0x020c6010`'s `func_020c6694`), the choice node's constructor and touch
handler (`0x0208f1e8`, `0x0208ebf4`) and the puzzle editor's `0x0209a834` and `vf4` (draft
`src/editor/track_editor.cpp`). Thumb, `-O4,p`. Lowest address first, spilled values are slotted in groups:

1. **Declared scalar locals**, in declaration order (function scope first, then inner blocks in source order).
2. **Temporaries the parser makes**, in creation order: a `new` expression's flags, a by-value result of a call
   (`f()->g` where `f` returns a counted pointer).
3. **Struct locals and their fields**, even when the struct is scalarized: named locals of the function body in
   source order, then the struct locals of inline functions in the order they are expanded.
4. **The value an inline helper returns** (`int v = helper();`): last.

What moves a value from one group to another:

- **A scalar into group 3: make it a field of a local struct.** `Unk_Vec2 namePos; namePos.y = ...` instead of
  `fx32 y` put the HUD's names' y after the temporaries (sp+40); `struct { void* p; } grid;` put 0x0209a834's grid
  after the inner blocks' scalars (sp+36). Code is otherwise the same.
- **A scalar into group 4: read it through an inline getter.** `fonts = Unk_020c6010_fonts();` (returning a global)
  took the HUD's last slot (sp+44); `fx32 lineHeight = Unk_0208f1e8_height(font);` took the choice constructor's
  last slot before the font. A constant routed through a getter is folded and does not move.
- **An inline helper's struct local into the body's group: write the helper out at its call site.** 0x0209a834's
  `moveNewPiece` vector (sp+168, after the three `pickPiece` vectors) went to sp+132 when the helper's two lines were
  written in a block at the call site. Declared at function scope it went first (sp+108), too early.
- **A temporary into group 3: name it in an inner block.** In 0x0209bf40 two by-value results of
  `func_0203dc64(0)` were slotted in creation order (sp+0, sp+4); the ROM has them the other way. Naming the second
  (`{ Unk_0203fb84_T<..> c = data_020f35e0->func_0203dc64(0); m = &c->unk_28->unk_28; }`) gave the ROM's order.
- **One variable used in two branches is one slot.** Giving the choice constructor's else branch its own `arrowB`
  in its block kept it early (sp+28) while the getter moved the line height last; with one `arrow` the getter
  pushed it after the temporaries.

Ruled out (no change to the slots): declaration order of struct locals against scalars, the order of assignments
(in these functions), binding the temporary to a `const&` (`const Vec& v = a - b;`), passing it by value to a
helper, scoping `grid` or the input in an inner block, a `volatile` copy of a parameter (gets a slot, but at its
own place and stored after the other arguments; for 0x0208a9fc's font, homed at entry at sp+132 in the ROM, still
open).

Also found linking these:

- **String literals of an in-class member function get their own pools.** `updatePoints` defined in the class body
  gave two `.data` pools (0x10, 0x11 bytes plus alignment); the ROM has one 0x97-byte `@stringBase0`. Defined out of
  the class body (still auto-inlined at its calls) its strings join the unit's pool and the link drops the unused
  out-of-line copy. A wrong pool size moves `ARM9_BSS_START` (ALIGN(32)) and every overlay with it: diff the linker
  maps for the first moved `.data` symbol.
- **Template copies in unlinked gap code must be `multidef`** in `symbols.txt` when a new object emits the same weak
  copy (`Unk_Ptr<Unk_0208fd8c>`'s constructor and destructor), or mwld reports "Multiply-defined".
- **`delete p` on a class with an inline virtual destructor emits the class's D1/D0 and vtable in that unit.** The
  choice node's object releases `Unk_Ptr<Unk_0208fd8c>` and, linked before the text node's object, its copies were
  kept. Deleting through the base (`delete static_cast<Unk_020065f0*>(p)`, same code as the destructor is virtual)
  stops it. An out-of-line destructor instead emits D0 before D1 (the ROM has D1, D0).
- **Two counted-pointer shapes release differently.** `Unk_Ptr`'s release (`p->refCount--; if (p->refCount == 0)`)
  can reload the pointer from the local's slot after the store; `Unk_0203fb84_T`'s (`Unk_020065f0& p = *ptr`) never
  does. Which `Unk_Ptr` does was worked out on 2026-12-08 (test files, `cw_try.py`), and it is not the type:
  - a **named local** whose pointer is read at least once through an **inline member function** (`t->f()`,
    `t.get()`, a conversion `operator T*()`) is released without the reload;
  - a named local read only through the field (`t.ptr->f()`, `t.ptr != x`, `use(t.ptr)`) or not read at all reloads;
  - a **temporary** (`f().ptr->g()`, `f()->g()`) always reloads;
  - a local copy-constructed from a member (`Unk_Ptr<T> t = h->a; t.ptr->g()`) does not reload.
  So one `Unk_Ptr` gives both patterns: write `t->` / `t.get()` where the ROM keeps the pointer, `.ptr` or a temporary
  where it reloads. This replaced the per-file aliases returning `Unk_0203fb84_T` (`func_0208c1d4` in the choice
  node, `func_020b9428` in `unk_020ce8c4.cpp`) and the `Unk_0203fb84_T` titles of four screens.
  **A third pattern (solved 2026-12-09)**, at ten sites of the ROM (list in
  `docs/2026-12-09_object_020c2230_notes.md`): a named local read just before its release, with no call in between,
  is tested and counted through the first load and decremented through a second. It comes from a decrement that
  reads the pointer's slot through a cast pointer while the test and the delete use the value:
  `Unk_release(ptr, (Unk_020065f0**)&ptr)` with `(*slot)->refCount--; if (p->refCount == 0) delete p;`.
  The same shape leaves the two patterns above as they were, but it is not `Unk_Ptr`'s destructor: there it adds a
  load where a temporary is released after a call (`f(a, b).ptr->x / 2`: the ROM tests, decrements and re-reads
  through one load, this shape loads the slot once more for the decrement). About 670 destructor shapes with a cast
  read gave either the two reads at a named local or the one read at such a temporary, never both. The release is
  the destructor of a type of its own (`Unk_020ba574_Ptr`, `src/menus/ui_nodes.h`), returned by the one function two
  of the ten sites call; what tells the ten sites from the rest in the original is not known.
- **Reads of one slot are merged whatever the source calls them, unless one goes through a cast pointer.** `ptr`,
  `get()`, `operator->`, `T*& r = ptr`, a local copy, a helper's parameter: 5,400 destructor shapes built from these
  gave ten load patterns, and within a pattern the form of the decrement changed nothing. A read as
  `*(Base**)&ptr`, `(Base*&)ptr` or `*(Base**)this` is a load of its own and is not replaced by a value already in a
  register; a union member of the other type or a `static_cast` of the value is merged like the rest. Where the ROM
  loads a slot again that it still holds in a register, with no store or call in between, look for a cast of the
  slot's address (a base class's view of a member, a helper taking the slot as another type).
- **Where the cast read is written matters.** Directly in the destructor (`T* p = ptr; (*(Base**)&ptr)->refCount--;
  if (p->refCount == 0) delete p;`) `p` is a variable everywhere and the locals that are not read lose their reload
  after the store; as a parameter of an inline release function (`rel(ptr, (Base**)&ptr)`) the value is still
  re-read where the ROM re-reads it. In `operator=` the slot's address then becomes a value of its own for a member
  (`m->unk_04[i] = new ...` in `0x020910bc`: 12 bytes more), so only a destructor can have it.

## Found finishing the race result screens (`0x020bdbf0`) (2026-12-07)

- **A store after an `if` that only increments stays a separate store.** `if (i == 0) { n++; } g->f = n;` gives the
  ROM's `bne` over one `adds` and an unconditional store that reloads the field offset (register-offset `ldr`/`str`).
  Writing the store inside the `if` makes the compiler form the field address once (0x020bef98).
- **`!b` stored to a field can read like `b ? i : 1`.** Materialising `!idle` the compiler stores the register that
  holds a known 0 (here the loop counter `r5`, which is 0 on entry) in the true case, so the ROM looks like it stores
  `i`. Writing `idle ? i : 1` gives a register select and a smaller frame; `!idle` gives the spilled temporary
  (0x020be3cc, `sp+28`).
- **Two locals that are always set together can be one struct.** Two `fx32` row positions assigned in the same
  statements took other slots than the ROM; one `Unk_Vec2` (REVISIT stand-in) put them in the struct group.
- **A comparison's load order follows the statement split.** `me = f()->unk_50; if (v[0].x == me)` loads `unk_50`
  first; the ROM (`v[0]` first) is `p = f(); w = v[0].x; if (w == p->unk_50)`.
- **Copying a struct into a local**: `R r = src;` is optimised down to the members read; `R r; r = src;` keeps the
  member-by-member copy on the stack (with the default constructor's stores first, and bytes the ROM may skip).
  A copy returned from an inline calls the out-of-line copy constructor.
- **A struct copy into a local drops the scalar members before the first aggregate member** when they are not read
  from the copy (the medal function 0x020c06c4: bytes 0..3 dropped, words 4..0x10 kept because the ROM's record
  starts an aggregate at 4). A class with a declared constructor is copied member by member; a POD of the same
  layout is a block copy (`ldmia`/`stmia`).
- **An unsigned `x > 0` against a literal becomes `x != 0` (`beq`).** The ROM's `cmp #0; bls` needs the 0 in a
  local (`s32 k = 0; if (x > k)`).
- **Declaration order picks callee-saved registers; statement order picks load order.** `s32 b; T* p = ...; b = K;`
  gave the ROM's `p` in r4 and `b` in r5 with `p` loaded first.
- **std::string's copies have two mangled names, and the ROM's calls pick one.** mwcc names `reserve` and
  `do_replace` either `_ZNSs...` or in the long form `_ZNSt12basic_stringIcSt11char_traitsIcESaIcEE...`, and the
  ROM has a copy of each under each name (`_ZNSs7reserveEm` 0x020273a0 / long 0x02059ca8, `do_replace` 0x02027744 /
  long 0x02055164). Small files (2026-12-09): a default-constructed local (`std::string u;`) anywhere in the file
  makes both long; `s = "x"` / `s += "x"` / `insert(0, "x")` make `do_replace` long only; `std::string w(p)` and the
  copy constructor alone give the short names. The vehicle settings (`0x020a863c`) needed an unused
  `{ std::string u; }` stand-in for its tree's `insert_node_at` to call the long copies.
- **Two units with `std::map<K, int>` and `std::map<K, T*>` share template copies** (both are stored as
  `pair<const K, unsigned long>`), and the link keeps only the first unit's. An enum mapped type keeps its own
  names; the vehicle settings' surface map is `std::map<std::string, enum>` for that (`unk_02074d0c.o` has the
  pointer map).
- **An inline accessor returning `bool` can read a field twice in a loop guard** where one returning `BOOL` or the
  test written out reads it once (`Unk_02053a78::isNilType`, the vehicle settings' surface loop).
- **`<vector>` included before `<map>`** put the vector class's template copies before the maps' destructors
  (0x020a863c); with `<map>` first the maps' `__tree_deleter` destructors came first.

## Callee-saved registers: declaration scope and the parameter group (2026-12-07)

A focused pass on the parked register swaps (the hot seat panel 0x020b536c, the validate screen's vf26 0x020c4750,
the editor's vf4 0x020c41c0, the record reader 0x020d0ec8, the sprite's 0x02081ff4). Small files with
`windows/cw_try.py` (ARM: `#include <nitro/code32.h>`) and `match.py variants` on the drafts.

Found:

- **A long-lived local declared at the top of the function without an initializer (C style) takes a higher
  callee-saved register than the same local declared where it is assigned.** The hot seat panel's
  `func_020b536c` had row r9, `this + row * 4` r7 and `13 - hi` r8 where the ROM has r7, r8, r9 (all 720 orders of
  the mid-function declarations had been tried). Declaring `fx32 y;` (the old y, assigned near the end) at the top
  gave 13 rows; adding `Unk_Vec2* q;` (assigned near the end) at the top too gave 0. Orders y-q-w, q-y-w and w-q-y
  of the three top declarations match; the other three leave 3 rows. So when a value that is assigned late has to
  sit above values assigned earlier, declare it (or a short-lived local in the same chain) at the top. The two
  values that moved are the ones with few uses: the top declaration does not move a heavily used local.
- **The parameters form a group whose inner order stays fixed (first parameter highest), and each local goes above
  or below that group as a whole.** Tests (`D::f(P a, P b)`, a local `G* m = gm` passed to calls in `k == n` blocks,
  a `u8 i` index):
  - `m` used in two blocks: `m` r8 above `this` r7, `a` r6, `b` r5, `i` r4 (the validate screen's ROM pattern);
  - `m` used in three or more blocks: `this` r8, `a` r7, `b` r6, `m` r5, `i` r4 (what the draft gives);
  - a third block that uses only `m` puts `m` at r4 and `i` (two blocks) at r8; one that uses only `b` or calls
    something else does not move anything.
  - More uses of `m` inside the blocks (two calls per block), fewer uses of `b`, the order of `a` and `b` at the
    base call, or more blocks change nothing once `m` is below.
  So the switch is the number of blocks (statements under separate conditions) that use the local, not its use
  count; with only two locals and no `i`, `m` stays below the parameters even in two blocks.

Ruled out (no change in the small files or the drafts):

- For moving a local above the parameters: declaring it at the top without an initializer and assigning it at
  several later points, `register`, `const` (`G* const m`), a reference to the global, a copy of `this`, a copy of
  the local per block or for the later blocks (`G* m2 = m`), a block scope around the uses, the global's store
  before/after the local's load, `int`/`u32` index, the index declared first, the global as `G* const` (the load is
  then repeated in each block, not kept).
- For the scratch registers r0..r3 (the editor's vf4: a counted pointer's value in r0 against r1; the record reader's
  1-bit read: which dying operand's register each result takes): operand order of `&` and `|`, `v = x | v`, `(u32)`
  casts, `*(buf + k)`, nested blocks for the two counted pointers, `(*p).f`, `!p ? -1 : ...`, `?:` on `.ptr`,
  `get()` in the test, an `(s32)` cast on the field. These come from the order the front end numbers its temporaries
  (and, for vf4, which load of the pointer the release reuses), not from the colouring of named values.
  (2026-12-09: the record reader's was a second inline function; see "Found finishing the record reader".)

## Found in the long ARM run's small objects (`0x020a6050`..`0x020a759c`, 2026-12-07)

- **A guarded `__sinit` is a class template's static member.** gaTrigger's pool (`src/collision/camera_trigger_handler.cpp`,
  `0x020d4054`) is initialised under a guard word (`data_020ffca0`), and overlay 2's `__sinit` repeats the same guarded
  initialisation: a template static (`Unk_020a6b5c_Pool<T>::s_pool`) gives both the guard and the multidef pool. Its
  string goes in the unit's pool only when written in the initializer itself; from an inline function it becomes a
  data item of its own (`_ZZ...Es`).
- **`.bss` order chain, pool, byte, guard.** The 1-byte static that the ROM has after the 0x2c-byte pool came first
  as a plain static member (the size sort); as another class template's static member it comes after the pool and
  before the guard. Seen.
- **A halfword read and masked before a store** (`ldrh; and ~0xffff; orr 0xffff; strh` in `0x020a6154`) is not a
  16-bit bit field (mwcc stores those whole) but the mask written out on a `u16`: `x = (x & ~0xffff) | 0xffff`.
- **A `u8` bit-field setter that takes a `u8`** gives `and r1, #1` only; with a `u32` parameter mwcc adds
  `and r1, #255` first (`0x020a60ec`).

## Found finishing the affine 2D map context (`0x02088bc4`, 2026-12-09)

All four are register swaps in one ARM function (`func_02088bc4`) that no declaration or statement order moved.

- **A second counter the ROM steps beside the loop's own can be the compiler's.** `for (m = 0; m < 64; m += 2)` with
  `src[m / 2]` gives a counter for `m / 2` (strength reduction) in the ROM's register; the same counter written in
  the source (`j++`) is coloured as a variable of the source and swapped registers with the loop's temporaries.
  Where the ROM has two counters with a fixed ratio, try writing one as an expression of the other.
- **A copy of an inline function's pointer parameter, declared after the function's other local,** takes the lower
  callee-saved register (`bool empty = true; const u8* c = c_;`: c r4, empty r6; without the copy, or with it
  declared first, the other way round).
- **Arguments written in an inline function's call against locals of the caller.** `setTile(p, x_expr, y_expr, v)`
  and `int yy = y_expr; int xx = x_expr; if (...)` give the same instructions with other registers for the values
  around them (a strength-reduced pointer and the loop-invariant parts of the two expressions).
- **A guarded `do`/`while` stand-in can cost elsewhere.** It removed a doubled loop test (third pass of this
  object) but kept a table's address in a register from the top of the outer loop; once the body's store went
  through the inline function, the plain `for` had a single test and the ROM's registers. When a stand-in fixes
  the size but leaves registers, go back to the plain form after each other change.
- **Count differing rows by region of a long function** when running variants: a change that fixes one loop
  completely can leave the total almost unchanged, and reads as "no effect" in a single number.
- **A word of a data table can be taken for a pointer by dsd** (`relocs.txt`: a sine table entry `0x020e0fde`
  pointing into a string pool). It links right while the target is in a gap object and comes out 0 once the
  target is in a linked unit; remove the relocation and its symbol.

## Found finishing the 2D sprite context (`0x02081fd0`, 2026-12-09)

Register swaps in two long ARM functions with the same bounds loop and tail (`0x020824a4`, ITCM `0x01ffdab4`); found
with `windows/regions.py` (rows differing per region, variants in parallel, hill-climbing on one region's count).

- **A variable assigned twice is coloured differently from the same value written as one expression.**
  `p = array; p += index;` against `p = &array[index]`, and `u32 k = i; k = (u16)k; t = &array[k];` against
  `&array[(u16)i]`: the same instructions with the two registers swapped. Try it where a base and an index are
  mirrored.
- **Declaration order of a pair of locals at function top decides which gets the higher register, but only for some
  pairs.** y declared before x fixed the x / y (and maxX / maxY) mirror; the order of the two attribute halfwords
  (a0, a1) changed nothing in any position. Their mirror went with the statement order instead: both masks first
  (`y = a0 & 0xff; x = a1 & 0x1ff;`), then both sign extensions.
- **Locals of an inner block against the function's top block.** Moving the loop's locals to the top block (and
  leaving the four spilled minima and maxima in the inner block) changed the loop's registers; the same names in
  the same relative order inside the block did not.
- **The order of independent setup statements before a loop** decides the registers of the loop's invariants. It is
  worth a hill-climb (swap two statements, keep if the region's count does not rise); the total row count hid it.
- **A local for a member pointer (`o = unk_4C`) against reading the member each time**: 24 rows in a block of flag
  tests. The ROM's had no local there, and had one in the tail (`o3 = unk_4C; scale = &o3->unk_24; rot = o3->unk_34`).
- **Storing a call's result before the next call** (`s = FX_SinIdx(r); m._01 = s; c = FX_CosIdx(r); m._00 = c;`)
  against both reads and then the stores: other registers for the two values.
- **Normalised away, no effect on registers** (several hundred variants each): operand order of `+` and `|`,
  the form of a condition (`!= 0`, `? :` swapped with the condition inverted), casts and integer types of
  temporaries, the field order and parameter order of an inline helper that fills a struct, a one-pass loop around
  a value.
- **`#pragma defer_codegen off` changes the order of same-sized data items** as well as of functions: the flush
  writes the data defined so far. After adding asm stand-ins, compare the object's section order for `.dtcm`,
  `.dtcm.bss`, `.data` and `.bss` again (`readelf -S` and `-s`); the order of equal-sized items follows neither the
  source nor its reverse, so search the definitions' order.
- **Other units' calls to a newly linked unit's members.** Units linked earlier call them as C functions under the
  placeholder names (`func_<addr>(obj, ...)`); once `add_unit.py` gives the functions their mangled names those
  calls are undefined. Declare the members in the callers' view of the class and call them as members (same code).

### The DMA destination of `0x020824a4` (2026-12-09, later)

- **An inline function that updates its parameter in place is not the same to the allocator as one that returns the
  sum.** `static inline void* f(u8 sub, u32 offset) { offset += sub != 0 ? A : B; return (void*)offset; }` called
  as `f(unk_48, unk_38)` gives the ROM's `movne r0, #A; ldr r1, [unk_38]; moveq r0, #B; add r0, r1, r0`: the
  selected constant in the register the sum ends in. `return (void*)(offset + (sub != 0 ? A : B));` in the same
  helper has the two registers swapped (4 rows), the expression written in the call has the constant in a
  callee-saved register (5 rows), and the in-place update of a local for the constant (`d += offset`) leaves the
  `add`'s operands swapped (1 row). Which of the two values is the one updated decides the operand order of the
  `add`: the updated one comes first. The same statements on a local of the caller are something else again (13
  rows). Where a select and a loaded value are added and the registers are mirrored, try a helper whose parameter
  is updated in place, both ways round, before varying the expression.
- **Removing one of two `asm` stand-ins did not change the data order here**: with the second
  `#pragma defer_codegen off` flush gone and the two C functions moved to the end of the `.text` part, the
  same-sized `.dtcm` and `.dtcm.bss` items came out as before. Compare anyway; the first flush is the one that
  moved them.

## Found finishing the hot seat race (`0x020b2570`, 2026-12-09)

- **A loop index declared at function top (`int i;` first, then `for (i = 0; ...)`) against the loop's own `int i`
  moves the registers of other values**, here a parameter and a pointer loaded near the loop (r4 and r5 swapped, 19
  rows in vf3 at `0x020b31e4`), with the loop's own code unchanged. Only the one loop whose bound is read through
  that pointer and whose body has a call needed it; the declaration has to come before the pointer's. Try it per
  loop: sharing the index with the first loop as well undid it, with two others it cost rows, with two it changed
  nothing.
- **Finding which statement decides a register: cut the function down.** Compile the function with one block or
  statement removed at a time and print the register of the value in question (the first `mov rN, r1` for a
  parameter). The removals that flip it name the values involved; here they were a loop's bound and a `resize`
  count, neither of them one of the two swapped values. Several hundred rewrites of the swapped values themselves
  (copies, casts, declaration places, helpers) had changed nothing.
- **Reads of one record through different inline accessors are not merged.** Three reads of `v[j]` written the same
  way share the address and fold a repeated load. Through two inline member functions of the enclosing class
  (`ghostOf(j)`, `bestOf(j)`, each `return v[j].field;`), each accessor's reads share with each other only: the
  ROM's `ldr [base, off]`, `add base, off`, `ldr [.., #4]`, `ldr [base, off]` (`0x020b273c`). One accessor and one
  read written out folds the load again; three different forms swap the base and offset registers. Where the ROM
  reloads a field it could have kept, or forms an address it already has, look for a small accessor on the class.


## Found finishing the split time sprites (`0x020cdfec`, 2026-12-09)

One ARM function, 109 rows off in registers and scheduling with the same size; no register lever was needed.

- **Look for a matched function that does the same computation and copy its statements before trying levers.** The
  time text's function (`0x020c4fac`, src/menus/ghost_select_screen.cpp) clamps and splits a time the same way; its statements
  (`seconds = time >> 12; time -= seconds << 12; minutes = seconds / 60; seconds -= minutes * 60;` then the
  hundredths) took the draft from 109 rows to 33. The draft had a variable for each part (`whole`, `mins`, `secs`,
  the fraction inside the `FX_Mul`) and a local for each digit: a variable that is updated in place
  (`time -= ...`, `seconds -= ...`) is not the same to the allocator and the ARM scheduler as a new one holding
  the same value, and 120 orders of the digit locals had not shown it.
- **A clamp in a conditional expression against an `if` on a local:** `a + (m / 10 >= 10 ? 9 : m / 10)` gives the
  ROM's code; `d = m / 10; if (d >= 10) d = 9;` leaves 33 rows (same size), and `MATH_MIN(m / 10, 9)` 2 rows.
- **Where a statement stands against an inline call's stores decides more than its form in ARM code**: the `if`
  clamp before the first sprite's setter was 112 rows, after it 33; the hundredths as two statements
  (`h = FX_Mul(..); h >>= 12;`) 122.

## Found linking the editor's settings (`0x020c2230`, 2026-12-09)

- **The string pool is filled in the order the functions are compiled (the file's last first), and an inline
  function's strings when it is first expanded**, not where it is defined. Two helpers used by the file's last
  function, the first one's strings after the second one's in the ROM: swapping their definitions before the user
  changed nothing (`static inline` or `static`), swapping the uses changed the code. Defined after the user (plain
  `static`, declared before it, still inlined) their strings are pooled when they are compiled themselves, the last
  one's first.
- **`match.py compare` passed a call to the wrong function** (`func_0208a344` for `snprintf`, same arguments): only
  the ROM compare shows a call target.

## Found linking the base screen (`0x020b8b00`, 2026-12-09)

- **mwld drops an unreferenced function but keeps the template copies it instantiated.** The base screen's object
  holds `std::vector<T>::push_back` and its helpers between two of its functions with no caller in the object. An
  unused plain function calling `push_back` at that place in the source reproduces the copies where the ROM has
  them and is itself dropped by the link (the unit is `complete` and the ROM matches). `inline`, `static inline` or
  an explicit instantiation make no copies; `static` is emitted like the plain function.
- **Three per-row assignments, not one.** `v[i].a = 0; v[i].b = 0; v[i].c = 0;` on counted-pointer members (each
  `operator=(T*)`, the element looked up again each time) is what the ROM has in `0x020b92c4`; a reference to the
  element or one assignment of an empty row gives other code.
- **An `int` counter stops the strength reduction** of `(j + 1) * step` in a descending loop (`0x020b9c4c`); `u32`
  and `s32` (long) counters are reduced.
- **Two functions with the same bytes need the right names, or the link is short.** `add_unit.py` names a ROM
  function after an object function with its bytes; for two template destructors with the same code
  (`Unk_0203fb84_T<A>`, `Unk_0203fb84_T<B>`) it took the name another address already had, and the link kept one
  copy for both. The object's section order tells which is which. The same for C1/C2: a constructor called for
  temporaries is C1, and with C2 in symbols.txt the link keeps both copies.
- **`match.py compare` does not check the order of functions**: four functions in the wrong order in the source
  all matched; the ROM compare showed it.

## Found in the texts' tree (`0x0208a960`, 2026-12-09)

- **One variable set twice gets two stack slots, the second one late.** Two searches in a row, each with its best
  distance (`bd = MAX; loop; if (...) { bd = MAX; loop; }`): written with one variable, the compiler splits it and
  gives the second range a slot after the locals whose slots come last (here the loops' iterators); written with two
  variables, the second one's slot follows the first one's. Where the ROM has a scalar's slot past the memory locals,
  look for a variable that is reused.
- **The cast read works in an assignment too, in a type of its own.** `best = this` on a local counted pointer
  (compare, test for null, decrement, test the count): with the decrement through the slot read again as a base
  pointer the first read stays in r0 and the second goes to r2, as the ROM has it; with the pointer's own type the
  two registers come out the other way round. In the shared pointer class the same assignment breaks another
  function, as the destructor did (`Unk_020ba574_Ptr`).
- **A `bool` parameter on the stack is read as a byte; a `BOOL` as a word.** `ldrb` of a stack argument in the
  callee with no truncation in the caller: `bool` all the way (the caller's local and the function it comes from).
- **An `int` parameter stored to two byte fields is truncated once at the top**; a `u8` parameter is not truncated
  in the callee at all. A caller passing `x ? 4 : 0` to a `u8` parameter truncates; `x ? (u8)4 : (u8)0` does not.
- **An unused function is a way to instantiate a template copy that nothing calls** (`reserve()` for
  `reallocate_copy` and `allocate`), with no effect on how the other copies are inlined; an explicit instantiation
  changes them. See also the base screen's push_back.

## Found finishing the record reader (`0x020d0da0`, 2026-12-09)

One ARM function (`0x020d0ec8`), 5 rows off in the scratch registers of one inlined 1-bit read; about 60 rewrites of
the expression, its operands and its locals over three passes had left it at 5.

- **An inline function that calls a second inline function is not the same to the allocator as the same expression
  written in it.** `readBits` with `v |= readBit(buf) << i;` in its loop, and `readBit` holding the bit's expression
  and the position's increment, gives the ROM's scratch registers where the loop is unrolled for one bit; with the
  expression in the loop the results take each other's registers. The loops that are not unrolled (8 bits) are the
  same either way, so 20 of the 21 reads said nothing about it. Where an inlined helper matches everywhere but in
  one folded or unrolled use, try splitting it into two inline functions at the natural seam (one item / n items)
  before varying the expression.
- **Calling the inner function directly is something else again** (`readBit(buf)` for the one bit: 16 rows). The
  ROM's `orr r1, r3, r1, lsr r9` with r3 = 0 shows the outer function's `v = 0`: an OR with a zero in a register
  is the trace of an unrolled accumulating loop.
- **The cut-down method also tells when the statement is not the place to look.** With each statement of the
  function removed in turn, only the removal of the read before it changed the 1-bit read's registers: nothing
  about `out->unk_01 = ...` or what follows it decides them, so the variants had to be on the helper.

## Found with the particle system `Unk_020cf6a8` (`0x020cf094`, 2026-12-09)

- **A construction vtable is named after the base, the virtual base and the offset, not the derived class**
  (`_ZTV16Unk_02077374_Sys__12Unk_020065f0_at_40`), and is a shared copy (binding 13). Two classes that have the
  same base with the virtual base at the same offset use one copy, the first in link order; a VTT that points into
  another object's data is that, not a sign of one translation unit.
- **Every vtable of a class with a virtual base brings the VTT and the construction vtables, and those the copies of
  the base's inline destructor and of its members' destructors.** A stand-in that makes such a vtable to get copies
  of inline virtual functions also defines those destructors, and as the first in link order they are the ones a
  later object's calls bind to. To get copies of inline functions and nothing else, call them with the class's name
  (`p->Class::vf()`) under `#pragma dont_inline on`; the pragma has to be on where the functions are defined (before
  the header's `#include`). The copies come out in the reverse of the order of their first use.
- **Defining a virtual function out of line puts the vtable where the first such function (in the class body's
  order) is defined**, with the inline destructor's copies. A class whose first declared non-inline virtual
  function is not defined in the file gets no vtable there.
- **Copies of inline virtual functions come out per vtable**: those only a base's construction vtable uses first
  (in the class body's order), those the derived class's own vtable still uses after them.
- **A virtual call through a pointer to the class that defines the inline virtual function also emits its copy**
  (2026-12-10), right after the calling function, several in the reverse of the order of their first use; the call
  itself stays virtual (`ldr; ldr; blx`). Tested in Thumb: `p->vf1()` with `p` a `Unk_02077374_Sys*`, a call on a
  local object of a derived class and a call right after `new` each gave the copy and no vtable or destructor. So
  copies of inline virtual functions with no vtable next to them (0x02077364) can be the trace of virtual calls in a
  function the link dropped, and every later object that calls them makes copies the link drops again (the ITCM
  drawing's, ARM, in src/graphics/particle_context.cpp). Compare the note above on `Unk_020f35e0::vf3` (a copy through a derived
  pointer, none through the base pointer): there the function is declared in the base and the inline definition is
  the derived class's.
- **`FX_MUL(FX_MUL(a, k), w)` written with the macro multiplies as `smull lo, hi, w, t` into `t`'s register; through
  an inline function (or with the inner product in a named local) it is `smull new, hi, t, w`.** The order of the
  macro's two arguments makes no difference. A named local for each inner product changes the registers of the
  whole function; the inline function does not.
- **A `u8` shifted right by one is `asr` (it is an `int` by then); divided by 2 it is `lsr`**, and still converted
  to double as signed (`_dflt`).
- **Loads through a pointer stay before a later store to a register address, pure arithmetic does not.** Where the
  ROM reads three fields, then writes an I/O register, then multiplies, the reads are before the write in the
  source; where a sum appears late in the ROM although an early statement could have made it, declaring all the
  values (`b = a + r; d = a - u; c = b - u`, x, y, z each) before the first statement that uses any of them gave the
  ROM's order and registers, and declaring them after it did not.

## Found with the item vector's copies (`0x020d1bdc`, 2026-12-09)

- **An object can be in the ROM as nothing but template copies and its string pool.** `0x020d1bdc`..`0x020d1ff8` is
  `vector<T>::push_back` with its copies, kept because overlay 3 calls them and this object is the first in link
  order with them; its own functions are gone, and their strings are still there because the pool is one symbol and
  `allocate` uses "vector length error" from it. Strings nothing refers to, between an `allocate` string and MSL's
  messages, are such an object's.
- **Where a template function's string lands in the pool.** A string in an in-class (inline) member gets a symbol
  of its own; in an out-of-class member it joins the pool when that member is compiled. A member the file's own
  functions use is compiled right after the inline copies those functions need, before the vector's out-of-class
  members (`sub_push_back(.., int2type<0>)`, `append_realloc`, ..., `throw_length_error`), and a chain of such
  members through several class templates is followed at once (depth first), so nesting does not delay it. A member
  first needed by a late copy (here an element's inline destructor, first expanded in the helper's destructor) is
  compiled after `throw_length_error`, and its string comes after "vector length error". An explicit
  specialization's member is an ordinary function and is compiled with the file's own.
- **A single call of `push_back` is inlined** into its caller; two calls leave the copy out of line.
- **A struct with a member that has a copy constructor is copied member by member** (arrays in a byte loop) and
  takes MSL's `int2type<0>` vector code; a plain struct is copied as a block and takes the `int2type<1>` code.

## Found with the box particle system (`0x020d1ff8`, 2026-12-09)

- **A constant store floats up to an earlier statement unless something pins the statement before it.** In a row of
  a matrix written as `t = conversion; m._20 = 0; m._21 = 0; m._22 = (t * k + 0x800) >> 12`, a single-use `t` made
  from a register is moved down to its use, the zero stores then follow the previous row directly and share its
  `mov r0, #0`. They stay in place (a new `mov r2, #0` after the first two instructions of the 64-bit shift) when
  the conversion reads memory, or when `t` is **one variable assigned again for each row** (`fx64 t = ..; ..; t =
  ..; ..; t = ..`), which is what matched. A separate temporary per row, `fx32` temporaries, an inline row setter
  and all orders of the three statements were tried and do not give it. Zeros written after the store of the
  value come after the whole shift, with `mov r0, #0`.
- **A global read through an inline function takes the lowest callee-saved register** where the same read into a
  plain local takes the highest (`void* g = getter();` against `void* g = global;`, with the load in the same
  place). All orders of the top declarations, `const`, a copy before the use and an integer type did not move it.
- **`(fx16)` of a double made from a loop counter**: the ROM's `lsl #16; asr #16; lsl #16; lsr #16` needs the
  conversion in an inline function returning `int`; written in place, the second pair folds. Each `for` needs its
  own `s16 i` for the registers.
- **A `double` local keeps `_dfix` at run time**; a literal, a `const double` or `FX32_CONST` of a literal folds.
- **`GXRgb c = ok ? a : b;` adds `lsl #16; lsr #16`**; `if (ok) c = a; else c = b;` gives `ldrne`/`ldreq` and no
  narrowing.
- **A construction vtable's object needs the base's destructors named.** When a unit is the first in link order
  with `_ZTV<base>__<vbase>_at_<n>`, its copy is kept and refers to the base's D0, D1 and their thunks; if the
  ROM's copies of those are in an object not yet from source, give them their names with `multidef`, or the link
  takes the first source object's copies and everything after it moves.

## Found with the cameras and the sprite table (`0x020aac48`..`0x020af860`, 2026-12-10)

- **Temporaries get their stack slots after all named locals**, whatever their place in the code. In
  `0x020ace10` a cell name used for one entry only sits after the 26 function-scope names in the frame (sp+0x64,
  where the names are at sp+4..0x60): written as a temporary (`set(e[0], Unk_H(""), ...)`, destroyed at the end of
  the statement) it gets the ROM's slot; as a named local in a `{ }` block it takes the first slot. Likewise in
  `0x020abe68` the axis and up vectors only fit the frame as temporaries (`&V(0, FX32_ONE, 0)`, which mwcc
  accepts), after a negated vector the code makes before them.
- **Inline constructor of a base class: initializer list first, then the body.** `Unk_020e1afc(s32 kind)`'s ROM
  order (04, 08, 0C, 10, 14..1C, 20..34, then `MTX_Identity43`) needs only the first four in the initializer list
  and the rest assigned in the body; with `unk_14()` or all of them in the list, the zeros of 20..34 came before
  14..1C.
- **A unit can be linked around one unmatched function in its middle**: two files, the first with the `.data`
  (vtable and strings). The vtable goes with the class's key function, so declare a function the first file defines
  (here `vf6`) before the destructor in the class, and define the destructor in the second file; the second file
  then writes no vtable and no copies of the inline virtuals. A header holding the class must be included after
  `<nitro/code32.h>` for ARM inline functions, with `<nitro.h>` and the base's header included before
  `code32.h` (an SDK header resets the mode).
- **The `.bss` order of ten 8-byte statics with constructors** (`Unk_Vec2`, src/menus/ui_sprite_table.cpp) did not follow
  their definition order or its reverse, and stayed the same when they were renamed, declared first in another
  order (`extern`), or each defined before the function using it. Adding one unused static before them (any size:
  `u8`, `u16` and `u32` gave the same order; an `Unk_Vec2` another) reordered them all. The initialiser keeps the
  definition order, so a ROM's `.init` fixes that order and its `.bss` order then depends on something else in the
  file not yet found. Left to the ROM there.
- **A destructor copy placed before the constructor** (`0x020af82c`, then the constructor `0x020af838`): an inline
  destructor first needed by the constructor's `__cxa_vec_ctor` comes out after it; defined out of line right after
  the constructor, it comes before it.

## Found linking the fonts and the text node (`0x0208a960`, 2026-12-10)

- **A one-line inline function and the same expression as a macro give other register allocation.** The layout
  (`0x0208a9fc`) converts each character's width with `(s32)(0.5 + (double)(w << 12))`. As a `static inline`
  function the font pointer stays in r6 for the whole function; as a `#define` it is spilled to the frame's last
  slot and reloaded at each of about 17 uses, the ROM's code and 180-byte frame. Seen; nothing else moved it
  (volatile, a local copy, a wrapper struct, reads through a cast pointer).
- **Where a scalar is declared moves its slot, even with no code between.** `BOOL place;` before `u32 len = ...`
  rather than inside the loop, and `u32 k;` declared before `s32 vshift = 0;`, each put the slot where the ROM has
  it. Seen in `0x0208a9fc`.
- **Templates are generated at the end of the file, under the pragma state there.** `#pragma auto_inline off` as
  the file's last line changed only the template copies (`~__vec_deleter` then called `erase_at_end`). Tested.
- **Whether `allocator<T>::deallocate` is inlined into `~__vec_deleter_helper<T, allocator&>` depends on what else
  the file instantiates:** inlined when the file also instantiates `deallocate<T>` or `~__vec_deleter<T, allocator>`
  in any other way (`reserve`, `~vector`, `delete`, an explicit call; in any order), a call when `resize` is the
  only user. Tested in small files (`0x0208b768`). A function the ROM keeps as a call while the draft inlines it, in a
  template copy, can mean the code that instantiates it more is in another object.
- **A member made `const` can be the source of a byte-identical group of copies.** `0x0208c558` walks the children
  with a `const_iterator` of a const vector; the const `begin`/`end`/`__pointer2iterator` and the const-const
  `==`/`!=` are copies of their own, after it. With the non-const walk `compare` passed (the bytes are the
  non-const copies'), and the link dropped the group. Tested.
- **A class named by `sizeof` before another class's members name it instantiates first.** The node class has the
  children vector before the glyph vector; the ROM's template batch has the glyph vector's members first. An
  `enum { x = sizeof(std::vector<Glyph>) };` right after the glyph's struct puts them first. Tested
  (src/menus/ui_nodes.h).
- **`.bss` order of four 8-byte statics with constructors is a rotation of a ring.** In `src/menus/menu_node.cpp`
  (`data_020ffbe8`..`data_020ffc00`), adding unused `u8`/`u32` statics after them rotated the four by one per static
  (definition order with one, then rotated); two before gave another order; static or global made no difference.
  The ROM's order was not among them with the initialiser's definition order, so they were left to the ROM, as in
  `src/menus/ui_sprite_table.cpp`.

## Found with the sprite context's last stand-in (`0x02081ff4`, 2026-12-10)

Scratch registers of a base pointer and an element pointer made from it (`arr` and `&arr[i]`, both live while the
element's fields are read), with a sum of two loaded values after them. Tested in a stand-alone file with ~1,900
shapes (`docs/2026-12-05_object_02081fd0_notes.md`, "Sixth run"):

- **A named pointer assigned once to the element** (`const T* t = &arr[i];`, or the result of an inline returning
  it) gets its register after the base's: the base takes the register of the value it was loaded from, the element
  the next one, whatever the rest of the function looks like.
- **Without such a name** (the fields read as `arr[i].f` and `arr[i].g`, or the pointer assigned twice:
  `t = arr; t += i;`) the order of the two follows the operand order of the later `add` of two other values:
  `add rD, rX, rY` with X the value coloured second. Swapping that sum's operands swaps both pairs at once.
- The first operand of an emitted `add` of two loaded values is the one coloured second (`offset + data` gives
  data the lower register). Pointer arithmetic is put pointer first before this (`int + ptr` comes out as
  `ptr + int`).
- No shape gave the element first together with the sum's first operand coloured second, which is what the ROM's
  `0x02081ff4` has; that function is still an `asm` stand-in.

## Found with overlay 2's pause screen (`0x020ffe00`, 2026-12-10)

- **`a == 7 || a == 6` becomes a range test, `a != 7 && a != 6` does not.** For two adjacent constants the `||` of
  equalities compiled to `sub r0, r0, #6; cmp r0, #1; bhi`, while the ROM's `cmp #7; beq; cmp #6; beq` came from
  the negated `&&` form with the branches swapped (`docs/2026-12-10_object_ov002_020ffe00_notes.md`, vf26).
- **An `if` with a call on one side and a flag store on the other keeps source order of the blocks**, so the ROM's
  order tells which sense the condition was written in: `if (x || !y) call(); else ok = FALSE;` and its negation
  give the same tests but swap the blocks (the pause screen's network wait, and `if (g) {...} else check = TRUE;`
  in its vf25).

## Found with overlay 2's players' base class (`0x021108dc`, 2026-12-10)

- **A vector built by a constructor with three arguments evaluates them last to first when they are calls.**
  `return V(FX_Mul(a.x, k), FX_Mul(a.y, k), FX_Mul(a.z, k));` computed z first; `V r; r.x = ...; r.y = ...;
  r.z = ...; return r;` gave the ROM's x, y, z. With plain subtractions (`V(a.x - b.x, ...)`) the constructor form
  is the one that matched (loads x, z, y, all before the stores).
- **A cast view of a member read through an inline function returning a reference is not folded as a macro is**:
  `*(const V*)m.m[3]` in a macro gives `ldr rX, [rM, #0x24]`; the same in `inline const V& Pos(const MtxFx43& m)`
  adds `add rY, rM, #0x24` and loads from it.
- **A small member function taking a pointer, inlined where it is called with `&member`, does not fold that pointer
  as the code written with the member does**; the ROM's three copies were written out.
- **`a[n - 1]` folds the `- 1` into the load's offset** (`ldr [rA, rN, lsl #2]` with the offset 4 less);
  `s32 i = n - 1; a[i]` keeps `sub rN, rN, #1` (as `a[(u32)(n - 1)]` does).
- **A destructor defined out of the class, in an all-C file, comes out as D2, D0, D1** where it is defined (as under
  `defer_codegen off`, above); the D2 copy is kept when other objects call it.

## Found with overlay 2's ghost player (`0x02110e78`, 2026-12-10)

- **A member read through a const inline accessor is not merged with an earlier plain read across calls.**
  `if (unk_D0 != -1 && ...) { ...calls...; f(s, unk_D0); }` keeps `unk_D0` in a callee-saved register from the
  test; `f(s, getD0())` with `s32 getD0() const { return unk_D0; }` loads it again after the calls, as the ROM does.
- **`MTX_Copy43` is `MI_Copy48B` in our SDK headers**; the ROM's matrix copies in overlay 2 are
  `MIi_CpuCopyFast(src, dst, 0x30)`, i.e. `MI_CpuCopyFast(&a, &b, sizeof(MtxFx43))`.
- **`Unk_Ptr = other.unk_14` keeps the source slot's address; `= other.unk_14.ptr` (`operator=(T*)`) loads the
  value once** and stores that register.
- **Members in a constructor's initialiser list are stored in declaration order, around a member's own constructor;
  written in the body they come after every member constructor** (an `Unk_Ptr` member's 0 then comes first).
- **A field written through a cast view (`(*(VecFx32*)m.m[3]).y += k`) is loaded again; through the matrix's own
  field (`m.m[3][1] += k`) the value just stored is used.**

## Found with overlay 2's driving player (`0x02111758`, 2026-12-10)

- **An `int` argument passed on to a `u8` parameter is masked (`and r1, r4, #255`); a `u8` parameter passed on is
  not.** Where the ROM passes a virtual's argument unmasked to a `u8` parameter, the virtual itself takes `u8`
  (overlay 2's players' vf4).
- **A local struct zeroed with `= {0, ...}` is stored through a pointer register (`add r2, sp, #0` then
  `str r1, [r2, #n]`); four assignments store at `[sp, #n]` directly.**
- **Two reads written in one order can come out with swapped registers**: `s32 last = unk_D0; s32 now = g->x;` and
  the reverse give the same instructions with r2/r3 exchanged. The ROM's assignment follows the order written.

## Found with overlay 2's network player (`0x02111d04`, 2026-12-10)

- **A bit test passed as a `BOOL` argument needs `!= 0` to come out as `movne r1, #1; moveq r1, #0`**;
  `(f >> 27) & 1` as the argument is passed as the masked value.
- **A field read once into a local and tested twice is loaded once** (`u32 f = s->unk_18;`); written twice as
  `s->unk_18` it is loaded for each use. A `u16` read written before it is loaded first.
- **A struct-valued vector expression (`Vec t = o + (d - o) * k`) loads `o`'s fields in its own order (y before x
  here); three scalar locals `fx32 ox = o.x; fx32 oy = o.y; fx32 oz = o.z;` load x, y, z as written.** Writing
  the current position as a whole struct copy brings in `ldm`/`stm`; reading it through a `const VecFx32&` into
  scalars gives three `ldr`s.
- **Three independent easing lines (`p = c + (o + (((x - c) - o) * k >> 12))`) are scheduled by the compiler,
  not by their order in the source:** every order of the three lines, of the stores and of the loads gave the same
  or worse code in overlay 2's `func_ov002_02111f44`, where the ROM finishes y's line before x's. Not solved.

## Found with overlay 2's trigger kinds (`0x0211e7ac`, 2026-12-10)

- **A class template's members come out after all of the unit's own functions, and its D0 is deferred further:**
  in overlay 2's triggers each class's D1..vf11 come together after the unit's functions and the two D0s come
  last, in reverse (the second class's first). In the D0 `std::string`'s destructor is inlined; in the D1 (and in
  a plain class's D0, which comes right after its vf11) it is called. Written as a class template with a dummy
  parameter the ROM's order and code come out.
- **Templates' static data members with dynamic initialisers are emitted per template, in the reverse of the
  order the templates are defined in**; for each, the destructor-chain entry, then the variable, then the
  template's other static members used, and the guards after all of them. Within one template the instances
  follow the order of the functions that use them. Main's pool used by an overlay still gets its chain entry
  (local) in the overlay; the pool and its guard are main's.
- **The strings of an inline function with external linkage are separate data items, one per string per
  instance**; in a `static inline` function they are pooled in `@stringBase0` and one literal serves both
  uses of the same string. Four separate copies of one string in the ROM's `.data` came from a function template
  used with two types.
- **Nine stores from four argument pointers into a local matrix are scheduled by the order written**: the ROM's
  order (position, then rows 0, 2, 1) came only from writing them in that order.
- **An unused parameter in the callee is not a reason to leave it out**: a call that keeps `r1` (`ldr r2,
  [r0, #128]!` for a virtual) means the caller passes an argument; main's declarations gained the parameters.

## Found with overlay 2's fixed camera (`0x0211f2e4`, 2026-12-10)

- **A temporary's destructor runs after a copy made in the same expression**: `*(T*)&field = v.get("k").conv();`
  copies the result, then destroys the `get` temporary; `T r = v.get("k").conv(); field.x = r.x; ...` destroys it
  first.
- **Stack slots follow declaration order, outer scope first, then inner scopes, then temporaries**; to get the ROM's
  slots in overlay 2's camera vf7 the locals were declared at the top in slot order.
- **A struct copy through a user constructor (`dst = Vec(src)`) loads all three fields before storing**; a plain
  `dst = src` or three assignments interleave loads and stores.
- **An inline virtual comes between D1 and D0; defined out of the class (last in the file) it comes after D0.**

## Found with overlay 3's hot seat challenge screen (`0x020ffe00`, 2026-12-10)

- **`-1` stored into an `s8` in a loop is made once before the loop (`mvn rX, rZero`) and kept in a stack slot**;
  the same store into a `u8` is a `movs r0, #255` at each store. A spilled `mvn` of a register holding 0 before a
  loop is the sign of a signed byte (overlay 3's `0x0210037c`, `Unk_020f3618_8DC::unk_06`).
- **An array of class members with a constructor gets `__cxa_vec_ctor` with a copy of the element's default
  constructor**, emitted with the template copies after the file's own functions (after the class's constructor):
  `Unk_Ptr<T>::Unk_Ptr()` at `0x021004a4`, 6 bytes of Thumb.
- **Two keys tested in an `if`/`else if` and in a `switch` give different code**; the ROM's `cmp`, `beq`, `cmp`,
  `beq`, `b` (cases in order, then the shared tail) is the `switch` with `break`s.

## Found with overlay 3's main menu (`0x021004ac`, 2026-12-10)

- **A base's inline virtual function gets its copy in the first overlay object whose vtable needs it and that the
  main module has no copy of**: `Unk_ov003_0211113c::vf22` (empty) is `0x021004c4` in the main menu's object, after
  its own vf10/vf11 copies; the base's other inline copies (vf16..vf20, vf24, vf9, vf12) are emitted there too and
  dropped for the main module's.
- **A destructor declared in the class and defined empty out of it (all-C file) comes out D0, D1 (D2 dropped)
  where it is defined**, Thumb, between the functions defined around it; with the inline destructor the screens
  usually have, D1/D0 are ARM copies at the object's start.

## Found with overlay 3's statistics menu (`0x0210c654`, 2026-12-10)

- **Copies of a declared inline destructor come D1, the inline virtual functions, D0; an implicit destructor's
  come D1, D0, then the inline virtual functions.** Where the inline functions are defined does not change it. So
  `D1 D0 vf10 vf11` at an object's start means the class declares no destructor.
- **`#include <nitro/code32.h>` inside a class body does not make its in-class inline functions ARM**: they follow
  the mode the class is read in. For Thumb D1/D0 with ARM vf10/vf11, the class is read in Thumb mode and vf10/vf11
  are `inline` functions defined out of the class in an ARM block.
- **The strings of out-of-class inline functions come in the reverse of their definition order** (each its own
  4-aligned item): define vf11 before vf10 to get vf10's string first.

## Found with overlay 3's options menu (`0x021097d4`, 2026-12-10)

- **The vtable and the copies of the inline functions are emitted with the key function** (the first non-inline
  virtual function declared in the class). A file without it emits neither. To split an object around a virtual
  function that does not match, declare another of the file's virtual functions first; the vtable's layout follows
  the base's slots, not the declaration order.
- **`a != b` (two word loads): MWCC loads `a` first and emits `cmp a, b`**, whatever the operands' shapes (a member at
  `this + 0xe8`, a global's field, an inline getter's result, which is evaluated after a plain load). So `cmp r0, r1`
  with `r1` loaded first has not been reproduced (overlay 3's `0x02109a40`).
- **A field of a derived class lands where the base's declared fields end**: an incomplete base (here
  `Unk_ov003_0211113c`, `0x58` of `0xe8` bytes) needs the derived class to pad.

## Found with overlay 3's environment menu (`0x02100c3c`, 2026-12-10)

- **Classes with no key function (every virtual inline) get their copies after all of the file's functions, class
  by class in definition order, and per class D1, D0 first; their out-of-class inline functions defined in an ARM
  block come after every class's D1/D0** (four classes derived from one base: four Thumb D1/D0 pairs, then the
  four classes' ARM vf27/vf28). Their vtables come after the base's, in the reverse order (the last class's first).
- **A file `static` of a class with a user constructor (`static Unk_Vec2 v(FX32_CONST(6), FX32_CONST(19));`) is
  built by the file's `__sinit`** (`.init`, a `.ctor` word, `.bss`), two stores of the constants.
- **`&T(...)` (the address of a temporary) is accepted** and gives a stack temporary built before the call's other
  arguments' calls (overlay 3's `func_ov003_02111978(..., &Unk_Vec2(...))`).

## Found with overlay 3's game mode difficulty menu (`0x021037c0`, 2026-12-10)

- **The string pool's order: the strings of the inline functions compiled out of line (virtual ones, for the
  vtables), the last defined first, then those of the other functions, the last defined first** (the same order as
  their code). The derived classes' vf10s (defined last, out of the classes) open the pool, the base's in-class vf11
  follows, then vf29's (the last ordinary function). A `static inline` helper's strings are pooled where its first
  expansion is compiled; a `static` (not inline) helper defined after every function, which both callers still
  inline, has its strings first among the ordinary functions', and its unreferenced copy is dropped by the link.
  An inline member function (external linkage) gives each string its own 4-aligned item instead.

## Found with overlay 3's language select (`0x0210435c`, 2026-12-10)

- **Stack places: the named locals first, in the order of their declarations (blocks included), then the
  temporaries in the order they appear, then the locals and temporaries of the inline functions, in the order of
  their calls.** Seen in vf7 (`0x021044ec`): `b` (named) 8, a temporary 12, a node named in an inline helper 16, the
  temporaries of a second inline helper 20, 24, 28. Named in a block of vf7 the node took 12.
- **A `Unk_020ba574_Ptr` temporary is released with its pointer read again from the slot**, even when the
  expression just read it; a named local's release reuses the register (the ROM's form at `0x02104548`). A helper
  taking it by `const&` or a member function on the temporary gives the reloads too; one taking it by value is not
  inlined.
- **Two file-static arrays in DTCM (`#pragma section DTCM`) are two `.dtcm.bss` sections, in the reverse of their
  definitions**; the `__sinit` constructs them in the order of their definitions.
- **A function called once is not always inlined**: a non-static member with a `switch` called from vf7 stayed a
  call; a similar one (also a `switch`) called from the 3-statement vf3 was inlined, static or not. `#pragma
  dont_inline on` around its definition keeps it out.
- **`switch` with `case 1:` before `case 0:`** compares in ascending order but lays out the bodies in source order
  (`0x021046c0`); an `if`/`else if` chain on the same values lays them out the other way.

## Found with overlay 3's single card play menu (`0x02104fa8`, 2026-12-10)

- **ARM functions come out in the reverse of their order in the file too**, like Thumb ones (a file in `code32`
  to its end: constructor, vf25, vf23 in the source give vf23, vf25, constructor).
- **The implicit destructor is made at the end of the file, in the mode there**: a `codereset` at the end of an
  ARM file makes its copies Thumb.
- **A loop over a vector by `u32` index is strength-reduced (`i * 60` becomes a running offset); by `int` it is
  not** (the ROM's `0x021050e4` multiplies in every pass).

## Found with overlay 3's share menu (`0x0210c44c`, 2026-12-10)

- **The copies of a class's in-class inline virtual functions come out in the order of their declarations in the
  class**, not in slot order: a new virtual function declared first (its slot is still after the base's) puts its
  copy ahead of the overriding vf10's and vf11's (`0x0210c44c`). Defining vf10 and vf11 out of the class at the end
  did not move them behind it.
- **Thumb overrides that only call the base's (`X::vf3(arg) { Base::vf3(arg); }`) are tail calls through a
  register** (`ldr r3, =Base::vf3+1; bx r3`, 8 bytes).

## Found with overlay 3's data share confirmation (`0x0210c258`, 2026-12-10)

- **Two local arrays, one initialised (`char name[100] = "PlayerNameHere";`) and one not (`char msg[255];`), got
  their stack places in the reverse of their declarations**: the ROM's `name` at `sp + 28`, `msg` at `sp + 128` came
  from declaring `msg` first. Seen once; whether the initialiser is what puts it first is not known.

## Found with overlay 3's shop lists' base (`0x02117fd0`, 2026-12-10)

- **A value computed long before its use and kept in a stack slot is a named local computed there.** The ROM made
  `env << 3 | kind` right after reading a record (stored once after the shift and again after the `orr`) and used
  it only after a constructor call much later; written at the use it was computed there, as `u32 id = ...;` before
  the next statements it matched.
- **A call result compared with a local: the operand order follows the source** (`price > f()` gave `cmp r0, r4;
  bcs`, `f() < price` gave `cmp r4, r0; bls`).
- **A global passed with a virtual call's result** (`g(data_x, vf27())`) is loaded after the call; assigned to a
  local first (`m = data_x;`) it is loaded before it, as in the ROM.

## Found with overlay 3's shop environment menu (`0x02119374`, 2026-12-10)

- **`sub rX, #lo; cmp rX, #n; bhi` on an `int` is `(u32)(x - lo) <= n` in the source**: `x >= lo && x <= hi` gave
  two signed compares (`blt`, `bgt`), a `switch` of the nine values a jump table.

## Found with overlay 3's send track (`0x02106f30`, 2026-12-10)

- **A string that the pool has ahead of the strings of the file's later functions comes from a function defined
  after them and inlined.** The ROM pool starts with `"NetShareClientWait"` (used only by vf7 and vf8), then `""` and
  `"%s - %s"` from helpers that come before vf7 in the code (so after it in the file). vf7's block that uses it,
  moved to a `static` function defined at the end of the file (declared before vf7, inlined into it), put it first
  with no change to the code; the out-of-line copy is dropped by the link.
- **Two byte-copy loops of a struct assignment and of `memcpy` differ in the registers**: `a = *(T*)buf` loads the
  source into r3 and the destination into r2; `memcpy(&a, buf, sizeof a)` the other way round (r3 the destination),
  as vf7's ROM has. Same loop otherwise.
- **An array element written at each use (`unk_10C[i]`) rather than through a pointer (`u32* p = &unk_10C[i]`)**
  computes `i << 2` before the literal load of the member's offset, as the ROM does; the pointer form computed it
  after and cost 2 bytes.

## Found with overlay 3's send track, sending side (`0x0210844c`, 2026-12-10)

- **The late inlined helper for the pool order, seen again**: `"NetShareComplete"` (one use, in vf7's state 5) is
  pooled ahead of vf7's other string `"NetShareActive"` (state 4, earlier in the code). A `static` function at the
  end of the file holding state 5's block, inlined into vf7, gave it with the same code.
- **Two inline virtual functions defined out of the class at the end (ARM), in the reverse of the ROM's order**
  (vf11 then vf10) gave vf10's copy first and its string first; defined vf10 then vf11 the copies were still vf10's
  first but the strings vf11's first.

## Found with overlay 3's single card play wait screen (`0x02109098`, 2026-12-10)

- **The destructor's copies before the inline ARM copies (D1, D0, vf10, vf11) come from an implicit destructor**
  (none declared; the base's is virtual). An in-class `virtual ~X() {}` gives D1, vf10, vf11, D0 (the time of day
  menu's order); an out-of-line one D0 before D1 (and a D2 the link drops).

## Found with overlay 3's sound menu (`0x0210a828`, 2026-12-10)

- **A value mapped by a `switch` whose cases assign a local (`int m = 1; switch (v) { case 1: m = 2; break; case 2:
  m = 3; break; }`) compiles to the tests first, then the bodies** (`cmp #1; beq; cmp #2; beq; b`, as the hot seat
  screen's `switch`); `if (v == 1) m = 2; else if (v == 2) m = 3;` on the same local gave each body after its test
  (`cmp #1; bne; movs #2; b; cmp #2; bne; movs #3`). Overlay 3's `0x0210aae0` has the first.
- (`match.py diff` shows the ROM on the left and the object on the right; the header line names the object's size
  first.)

## Found with overlay 3's credits (`0x0210abf0`, 2026-12-10)

- **`v->reserve(n)` with a constant inlines to one test (`cap < n`, then `reallocate_copy`)**; a test written before
  it as well (`if (v->capacity() < n) v->reserve(n);`) is not folded: it gives two tests of the same field.
- **`continue` out of a loop body with a named local destroys it on that path** (its destructor's call is repeated
  there, then a branch to the loop's step); an `if`/`else` over the rest of the body shares the destructor's call
  at the end of the body.
- **The same `*s != 0` test compiled `ldrsb` at one place and `ldrb` at another in the ROM** (`0x0210ac6c`); the
  second came from a `const u8*` read.
- **A named counted pointer whose destructor releases through `Unk_release(ptr, (Unk_020065f0**)&ptr)` and that is
  read through `operator->` gives the ROM's mixed release** (test with the register holding the value read for the
  last use, the count decremented through the slot read again, the count tested through the first register). With
  `Unk_Ptr` (one-argument release) one register serves all; read through `.ptr`, no reload at all; as a temporary
  bound in a helper's argument, every use reloads.
- **A class's destructor that inlines its base's inline destructor calls the members' destructors** (Thumb, copies
  by name), where the base's own ARM copy inlines them: the derived class's D0/D1 (`0x0210aee0`, `0x0210af3c`) store
  the two vtables and then call seven member destructors.

## Found with overlay 3's credits' base class (`0x0210afb4`, 2026-12-10)

- **Two values read in a loop, the node's field minus a member, came out with the registers swapped while the node
  was a named local first**: `Unk_0208e034* t = v[i].ptr; now = t->y - unk_5C;` loaded the node, then `unk_5C`;
  `now = v[i]->y - unk_5C; before = v[i]->y - old; t = v[i].ptr;` loaded `unk_5C` first, as the ROM (`0x0210ba24`).
- **Two fields stored from two double conversions (`_dflt`, `_dadd`, `_dfix`) through one register**: with
  `n->unk_30 = Unk_Size(w, h)` (or a named struct) the compiler kept a pointer to the field and an extra stack slot;
  `fx32 h;` declared before the counted pointer, `h = ...; T* p = n.ptr; p->x = w; p->y = h;` gave the ROM's
  (`h` in the stack slot below the pointer's, the pointer loaded once after the first conversion).

## Found with overlay 3's statistics pages (`0x0210c80c`, 2026-12-10)

- **A constant index kept as a run-time `movs rX, #4; lsls rX, rX, #2` (and the product spilled for a second array
  read) came from an enum-typed local**: `E i = E4; a[i] ... b[i]`. An `int`/`u32` local, `const`, `static const`,
  an enumerator used directly, a mapping inline function, `(int)4.0`, a 64-bit local and a two-assignment local are
  all folded into the loads' offsets (`ldr [rec, #24]`). An `if` assigning the same constant on both paths also
  keeps the shift, but leaves a dead compare. A literal bound to a `const int&` parameter loads the value from a
  pool constant instead (`0x0210c8b8`).
- **A `switch` with a far case that shares the default's body** (`case 0xffff: default:`) gives the ROM's
  `cmp r0, #2; bhi` range test, then the case compares, then `ldr r1, =0xffff; cmp r0, r1; b default` (a compare
  whose result nothing reads).
- **Strings pool in the order the functions are generated, the last defined first; an inline function's strings
  where it is expanded.** A static (not `inline`) function defined after its callers (declared before them) is
  generated before them, auto-inlined into them (`-inline auto`) and then dropped, but its strings stay first in the
  pool: two `switch`es of names written as such functions at the end of the file put their strings at the start of
  the pool, as in the ROM. A static function defined before its caller is generated after it and stays a call.
- **Locals of an inline helper come after the caller's temporaries on the stack**: three out-parameters (`u32`,
  `u32`, `u8`) declared in the function body took the slots below the temporaries in every order; moved, with the
  call that fills them, into an inline function, they took the ROM's places (the byte below the temporaries, the
  two words above them; `0x0210ce54`).
- **`if (r != -1) { switch (r) { ... } } else { ... }`** gives the ROM's test of -1 first with its block placed
  last and a linear chain of compares for the three cases; a `switch` with `case -1` among them gives a binary
  search, an `if`/`else if` chain puts the -1 block first (`0x0210dba8`).
- **A local's place in the source moves its constant load**: `fx32 y = FX32_CONST(60);` declared before two
  pointer locals was loaded after them; declared after them, first (as the ROM, whose pool has it third).

## Found with overlay 3's car viewer (`0x0210de84`, 2026-12-10)

- **A class's out-of-class destructor and constructor give D2, D0, D1 and C1, C2 copies with the same bytes; which
  name `symbols.txt` gives decides which copy the link keeps.** The derived class's constructor and destructor (the
  next object) call the base-object copies, so the ROM's constructor `0x0210e594` is C2 and the first destructor
  `0x0210e43c` D2 (`0x0210e524`, in the vtable, is D1). add_unit names both destructors D1 and the constructor C1;
  renamed by hand. The xMAP shows `[base]` for both.
- **The string pool keeps the `basic_string` error strings of the inline `std::string` functions** (`do_replace`,
  pulled in by `std::string::operator=(const char*)`), though the link drops those weak functions: the ROM's
  `.data` has them after the unit's own strings (`0x021249c2`).
- **Two more temporaries put after the caller's own by inline helpers** (as in `0x0210ce54`): a clear colour passed
  to the graphics manager's vf9 and a light colour to its vf10, written in the function, took the slots below
  `vf48`'s three colours; in inline functions (as `src/menus/shop_block_list_screen.cpp`'s `Unk_setClear`, `Unk_setLight`) they
  took the ROM's (`0x0210e260`).

## Found with overlay 3's race starter (`0x02112aa8`, 2026-12-10)

- **Stack slots of spilled locals follow their declarations**: three `s32` results the ROM keeps below three
  pointers (`sp+8..` before `sp+20..`) took the slots after them while declared after them; declared first
  (uninitialised, assigned after the pointers' loads, one of them used only in an inner block), they took the ROM's
  slots, and the code is unchanged (`0x02112af4`).
- **A `switch`'s bodies follow the source order, not the case values'**: the jump table is the same either way; the
  ROM's bodies in the order 1, 7, 8, 3, and in a second switch (cases 2, 4, 5) the 4/5 body before the 2 one (the
  compare chain `cmp #2; beq` to the end; `cmp #4; beq; cmp #5; bne`). `if (m == 2) ... else if (m == 4 || m == 5)`
  puts the 2 body first.

## Found with overlay 3's vehicle select (`0x0210e5d0`, 2026-12-10)

- **The `.bss` order of a file's statics is not their definition order and does not follow their names or uses**:
  four `static Unk_Vec2` built by the `__sinit` in definition order A, B, C, D came out C, A, B, D in `.bss` (and in
  the DWARF) for every order of the four, every pair of names and with no uses. Adding another data object (an
  unused `static int`, the position of an initialised pointer among them, the order of the includes) changes it
  unpredictably, extern declarations and `static const int`s do not. The ROM's order came from two unused `static
  int`s between them (the link drops unreferenced statics, as it drops `gx.h`'s `vblank_count`). Found by search
  (`build/match/perm`); probably a hash of the objects in the compiler.
- **A `switch` with `case -1: break;` gives `cmp r0, #-1; bgt` then `cmp r0, #-1; b <end>` before the jump table's
  range test** (`0x0210e8bc`); without it the range test comes first.
- **`std::vector<T> none; none.swap(v);` loads `v`'s three words and stores the zeros into `v` word by word** (the
  ROM's order); `v.swap(none)` swaps the order of the loads and stores.
- **A vector copied onto itself (`ldr [sp, #8]; str [sp, #8]` for each word) after `MTX_MultVec43(&v, &m, &v)`** came
  from `v = v;`; what the original wrote is not known.

## Found with overlay 3's hot seat game setup (`0x02115fec`, 2026-12-10)

- **A value and its remainder in one register come from one variable**: `s32 r = rand() & 0x7fff; ... r %= n;`
  kept both in `r6`, as the ROM; `s32 k = r % n;` gave `k` its own register and moved the others round
  (`0x02116574`).
- **A flag used only in an inner loop took the slot below an outer pointer only when declared first in the
  function** (`BOOL found;` at the top, assigned in the loop); declared in the loop's block it took the slot above.
  The same in the difficulty helper (`0x021162f4`): `BOOL found;` before the pointer and count, assigned after.

## Found with overlay 3's hot seat player count (`0x02117010`, 2026-12-10)

- **An array index converted to `u32` keeps the address out of strength reduction**: in a loop over `int i`,
  `p->a[i]` (`char a[8][11]`) became a running pointer (`+= 11`) while the ROM multiplies in every pass
  (`ldr i; movs #11; muls; adds base`); `p->a[(u32)i]`, or an inline accessor taking `u32`, gives the ROM's code.
  The same loop's `this->b[i]` (`Unk_Ptr b[8]`) is reduced in the ROM (`this` += 4). `u8`, `s8`, `s16` casts,
  `volatile` and computing `p` in the loop did not give it.

## Found with overlay 3's delete data screen (`0x02117794`, 2026-12-10)

- **Each expansion of an inline function gets its own stack places for its locals**: a `static inline` helper with
  `char name[11] = {0};` expanded three times in one function (once on its own, twice in loops) gave three 11-byte
  buffers and the ROM's 60-byte frame; the same code written out in the function shared fewer places (44 bytes). A
  frame bigger than the function's own locals explain is a sign of inlined helpers.

## Found with overlay 3's shop purchase confirmation (`0x021196dc`, 2026-12-10)

- **ARM `switch` over a few close values becomes a jump table** (`sub; cmp; addls pc, pc, r0, lsl #2`) even with
  six cases; the ROM's chain of `cmp`/`bne` in source order is an if/else-if chain. With three cases on `0..2` the
  `switch` became a compare tree, again not the ROM's chain.
- **A local declared first can take a saved register it does not need**: `u32 kind = x & 7;` (not live across a
  call) declared before three pointers that are kept a saved register and pushed one more; declared after them it
  stayed in a scratch register.

## The `.bss` order is the size sort's heapsort (the text node `0x0208b8a4`, 2026-12-10)

- **The "hash-like" order of equal-sized statics is the size sort of "Order of data", nothing else.** The file's
  data items (`.data`, `.bss`, `.rodata` together) are collected in creation order, put in a list newest first and
  sorted by size with MSL's `qsort`, a heapsort that is not stable; the object's sections come out in the sorted
  order. Every item in the batch moves the equal-sized ones, which is why the order changed with any data object
  added and with the include order, and not with names, uses or `extern` declarations (they make no item). The
  "rotating ring" of `src/menus/menu_node.cpp`, the "C, A, B, D" of the vehicle select and the ten vectors of
  `src/menus/ui_sprite_table.cpp` are all this. A simulator of the sort predicted every compile tried (the vehicle select as committed, and
  eight variants of the other two files with unused statics of several sizes at several places), section for
  section.
- **What is in the batch**, from those fits: the header items in include order (`<nitro.h>`'s `vblank_count$N`, 4;
  `<algorithm>`'s two nibble tables, 16 each, `count_leading_zero_nibble` first; `<string>`'s two 2-byte `.data`
  items `@N`), then the file's own data in definition order (an `extern` declaration or an in-class declaration of a
  static member makes nothing; the definition makes the item), and the vtable of a class whose key function the
  file defines, made where that function is. Vtables of classes with only inline virtuals, template statics and
  `allocate`'s strings come in later batches; the string pool is not an item. Unused statics are items too (the
  link drops them afterwards), so they are the tool for steering.
- **Method.** (1) Compile the file and list its data sections in section-index order with their sizes (`readelf -S
  -s`). (2) Write down the creation order (headers, then the definitions); if unsure, fit it: try the candidates in a
  simulator and keep those that reproduce the compile, then compile two or three variants with unused statics of
  odd sizes at known places (`static char p[12];`) and keep the candidate that predicts them all. (3) Search unused
  statics (sizes 1, 2, 3, 4, 6, 8, 12, 16, 24, 32 stand for every relation to the sizes present; places between the
  items whose order matters) for the ROM's order; exhaustive for up to three or four, random beyond. The simulator is
  MSL's `qsort` on the list newest first, comparing sizes only:

  ```
  r = n; l = n/2 + 1;                       /* 1-based */
  for (;;) {
      if (l > 1) l--; else { swap(t[l], t[r]); if (--r == 1) return; }
      j = l;
      while (2*j <= r) {
          i = j; j *= 2;
          if (j < r && size(t[j]) < size(t[j+1])) j++;
          if (size(t[i]) < size(t[j])) swap(t[i], t[j]); else break;
      }
  }
  ```

  With only equal sizes it gives `n-2, ..., 1, 0, n-1` in creation order, the rule above.
- **The text node's four vectors** (`src/menus/menu_node.cpp`): batch `vblank_count`, the two nibble tables, the two
  `<string>` items, bf8, bf0, c00, be8, `data_020ffbe4`, the node's vtable (0x20). Two unused 4-byte statics right
  after the first vector give the ROM's be8, bf0, bf8, c00; the search found that any two items there do it. Linked
  with the `.init` and `.ctor` (REVISIT on the two ints).
- **The sprite table's ten vectors** (`src/menus/ui_sprite_table.cpp`): batch `vblank_count`, the nibble tables, the
  `<string>` items, `data_020ffcac`, the ten vectors. Small searches found nothing (exhaustive up to four unused
  statics after the headers, up to six with five sizes, the three header orders, `data_020ffcac` moved); annealing
  over the number, sizes and places of unused statics found eight the fewest: an `int`, two `int[2]` after the
  fourth vector, an `int[8]`, two `int[2]`, an `int` after the fifth, an `int[2]` after the sixth. Linked with those
  (REVISIT). Ten equal items need far more steering than four: the more equal-sized items, the fewer of their orders
  a few extra items reach.

## Found with overlay 3's splash screens and name entry (`0x0211bf74`, `0x0211c938`, 2026-12-10)

- **`push_back(T(...))` of a struct with a constructor builds the temporary in place**; a `static inline` helper
  that returns the struct (members assigned one by one) built it elsewhere on the stack and copied it (the splash
  screens' constructor, 0x35c against 0x3e0). A constructor does not make the struct non-trivially copyable: the
  vector still takes the `int2type<1>` code and inlines the fast path.
- **A vector's out-of-class members follow the file's last regular function** even in a Thumb file whose functions
  are in reverse order: the splash screens' `sub_push_back`/`append_realloc`/`grow_by`/`allocate` copies sit after
  the constructor (the first function of the file), so an object can end well past its last class function.
- **The static type of a pointer can decide two spilled locals' stack slots.** In `func_0211bf74` the graphics
  manager's pointer (spilled, used three times) and the video player's (spilled, two calls) came out with their
  slots swapped whatever the declaration order, block scope, inline helpers or references; calling the second call
  (vf4) through the header's `Unk_020f363c*` instead of a view struct cast once (the first call, vf2, needs the
  view for its extra arguments) gave the ROM's slots. Seen once, not tested further.
- **A size read before an increment**: `u32 size = v.size(); if (++i >= size)` gives the ROM's `ldr size` before
  `ldr/add/str i` and `cmp i, size`; `if (v.size() <= ++i)` reads in the same order but compares the other way
  round (`cmp size, i; bhi`).

## Found with overlay 3's shop skin lists (`0x0211d3f4`, 2026-12-10)

- **An inline helper's argument is evaluated before the helper's body**: a look-at helper taking the target's height
  as an argument loaded it before the `up` vector's stores; reading it inside the helper (`data[self->unk_E8].y`)
  put the load after them, as in the ROM (`0x0211d634`).
- **Both forms of emptying a vector by swap occur in the ROM**: here `unk_108.swap(local)` (zero stored into the
  member before the member's word goes to the local) where the vehicle select needed `local.swap(unk_40)`.

## Found with overlay 3's profile menu (`0x0211e1fc`, 2026-12-10)

- **A constant argument can share its register with the same constant elsewhere in the call**: in
  `rec(q->unk_02 * 3 + 2)->func_020cc2a4(3)` the `3` is loaded into `r1` once, for the multiply and as the
  argument, so the call seems to have no argument (Ghidra drops it). When a call's argument register is not loaded
  before the call, look for a value an earlier instruction already put there.
- **An initialiser and a declaration order are separate levers**: in a small loop helper the registers followed the
  declaration order (`found`, `i`, `cur`) and the instruction order the statements (`cur = ...` before
  `found = -1`); `s32 found; u8 i; u8 cur = q->unk_02; found = -1;` gave both.

## Found with overlay 3's profile select (`0x0211e68c`, 2026-12-10)

- **The `(u32)` index cast needs the `int` counter too**: `for (int i...)` with `v[(u32)i]` (12-byte elements)
  multiplies in every pass as the ROM; `int i` with `v[i]`, or `u32 i`, gave a running offset.
- **A subexpression written twice is computed once, where it is first needed**: `(profile + 1) * 52` in two
  conversions came after the call's argument copies, as in the ROM; a variable assigned before put the multiply
  first.

## Found with overlay 3's saved tracks' list (`0x0211ec74`, 2026-12-10)

- **`std::swap`'s register rule holds with the copy constructor's member late**: a user copy constructor on word 0
  (a one-word wrapper) stored word 0 to the temporary too (`push {r4, r5}`, `sub sp, #64`); a plain word at `0x00`,
  an enum at `0x04` and the member with the copy constructor (`Unk_Vec2`) at `0x28` kept word 0 in a register as the
  ROM (`push {r4-r6}`, `sub sp, #60`), as with the main module's twin item. The out-of-line copy constructor and the
  inlined push_back copies are the same either way, so only `std::swap` tells.
- **A template copy's object goes with the file that uses it**: functions that look like a separate object with no
  vtable or strings (here two `std::sort` copies and their helpers after the destructors and constructor) are the
  template phase of the object before; its `.data` holds their `shuffle` statics.
- **dsd and the last `.bss` symbol**: with no symbol after it, dsd gives the last symbol the room up to the
  section's end, so the last object's `.bss` range has to end there (`0x02126f00`), not at the symbol's own end.

## Found with overlay 3's screens' base (`0x02111904`, 2026-12-10)

- **`a + c1 - b - c2` folds the two constants**: `px + FX32_CONST(43) - w - FX32_CONST(2)` loaded one literal
  (`px + 41`); the ROM adds `0x2b000`, subtracts `w`, then subtracts `0x2000`. A cast round the first part,
  `(fx32)(px + c1 - w) - c2`, keeps them apart (so does `- 0x2000u`).
- **A `switch` on two values gives test, body, test, body**: `switch (v) { case 0: ...; break; case 1: ...; break; }`
  gave the ROM's `cmp #0; bne; body 0; b end; cmp #1; bne end; body 1`; `if (v == 0) ... else if (v == 1)` (nested
  or not) put both tests first. (With three or more cases see the earlier notes.)
- **A counted pointer declared empty and assigned later keeps the null store**: `Unk_Ptr<T> t; ... t = f();` stores
  0 first and does the whole assignment (compare, release, add); the ROM's plain store and add come from
  `Unk_Ptr<T> t = f();` at the first assignment.

## Found with overlay 3's list screens' base (`0x0210f570`, 2026-12-10)

- **A 0/1 compared with 1**: the ROM's `cmp #0; bne; movs #1; b; movs #0; cmp r1, #1; bne` (the arrows'
  `func_ov003_02110324`) came only from `a == 0 || (b == 0 ? 1 : 0) == 1`; `!b`, `b != 0`, a `BOOL` local and the
  ternary without the `== 1` all tested `b` directly.
- **A 0/1 argument made with branches**: the ROM's `ldrb; cmp #0; beq; movs r0, #1; b; movs r0, #0; str` came from
  `s32 mode = 0; if (x != 0) mode = 1;` passed on; `x != 0` as the argument preloads 0 and sets 1 conditionally.
- **Stack slots follow the order of declaration**: two locals that live across calls (a loop counter and a cached
  global) took each other's slots (`sp+24`/`sp+28`) until the counter was declared first, at the top of the
  function, and used by both loops (`u32 i;` then `for (i = 0; ...)`). Declaring it in the block or after the
  others did not do it.
- **`if (x != a && x != b) { ...; return; } else { other(); }`** gave the ROM's order (the test of `a` jumping to
  the `else` at the end); `if (x == a || x == b) other(); else if (...)` put `other()` first.

## Found with overlay 3's records screens (`0x021013f8`, 2026-12-10)

- **The ARM copies of a class's inline virtual functions come out in the class's declaration order**, whatever the
  order of the out-of-class `inline` definitions: the ROM's vf28 before vf11 (base) and vf27 before vf10 (two derived
  classes) needed those declarations swapped in the class bodies. The vtable is unchanged (the slots are the base's).
- **The same address written alike is computed once; written two ways, only the shared part is.** Three uses of a
  member row `unk_E8[i]` (`char[5][30]`) gave one value kept in a register; the ROM forms `this + 0xe8` at each use
  and shares only `i * 30` (with `this` kept, a global spilled instead). Writing the first use as
  `(char*)unk_E8 + i * 30` and the others as `unk_E8[i]` gave it; a local, a const accessor, a wrapper struct with an
  accessor, `int` or `u16` indexes, other declaration orders all kept the one value.
- **A global passed with a call to a member function of the same class is loaded after the call**
  (`f(data_x, func_y())`, as for a virtual call's result): the ROM's load before the call, kept on the stack, came
  from `T* c = data_x; f(c, func_y());` (the table read again for each title, two locals).
- **A pointer read from a global into a struct of one** (`struct { T* p; } m; m.p = data_x;`) took the stack slot
  after the temporaries of eight `Unk_Ptr` assignments (`p` of the inline `operator=(T*)`), as in the ROM; as a plain
  local, `const`, declared after `x`/`y` or through a reference, it stayed before them.
- **`(u8)i` passed to an `int` parameter narrows at each call**; with a `u8` parameter the narrowed value was made
  once and spilled, which moved every later slot by 4 (three calls of the ghosts' time reader).
- **Stack slots by declaration order, again**: `vf30`'s three spilled values (`o`, a `const char*` chosen by a
  `switch` and `g`) matched only with the six locals declared C style at the top in one of the orders a search of
  the 720 found (the `switch`'s pointer before `g`).
- **The `.bss` order of three `Unk_Vec2` statics** (`.init` order df8, df0, de8; ROM de8, df0, df8): two unused
  `static int[4]` after the first gave it, as the size-sort simulator predicted for every header order that
  reproduced the plain compile (de8, df8, df0); the simulator found no single unused static that does.

## Found with overlay 3's multiplayer records screen (`0x02105194`, 2026-12-10)

- **A field stored and then tested is loaded again, and the dead branch stays**: `unk_68 = 0; unk_64 = -1; if (unk_68
  > 0) {...} else {...}` stores 0, stores -1, loads `unk_68` and compiles both branches (`0x02105f9c`, a `0xed4`
  function of which only the `else` runs). The same reload after `unk_64 = i;` in `0x0210597c`. Seen.
- **A Thumb branch too far for `b` is a `bl`**: vf8's `else` block, placed after the function's return, is reached
  by `bl` from `0x02106032` (dsd's `.L_02106dba`; Ghidra decompiles it as a call). Seen.
- **`"vector length error"` at the end of a pool needs a vector function that can grow**: here nothing in the ROM
  fills the vector, and an unused function with a `push_back` (dropped by the link with its template copies and
  `allocate`'s strings) gave the pool's last string. Seen.
- **A counted pointer copy-initialised from a call (`Unk_Ptr<T> t = f();`) or direct-initialised (`Unk_Ptr<T>
  t(f());`) can differ in its release**: in a block of its own, used once through `.ptr`, the copy-initialised one
  read the pointer again from its slot for the second test; the direct form (also `.get()` or `operator->` with the
  copy form) kept it in the register, as the ROM. The function's other `t`, assigned many times, matches
  copy-initialised. Seen once.

## Found with overlay 2's car visual (`0x0210bdfc`, 2026-12-14)

- **An enum loop index keeps the loop's entry test.** For `for (i = 0; i < 4;) { n = i + 1; ...; i = n; }` with an
  `int` index the compiler knows 0 < 4 and drops the `cmp i, #4; bge` before the loop; the ROM has it. With the index
  of an enum type (`enum CarLod { CAR_LOD_0, ..., CAR_LOD_COUNT }`, `for (CarLod i = CAR_LOD_0; i < CAR_LOD_COUNT;)`,
  `CarLod n = (CarLod)(i + 1)`) the test stays. Of about 150 shapes (other integer types, inline start or count
  functions, a `do`/`while` with a pre-check, gotos, taking `i`'s address, local structs, a dozen `opt_*` pragmas)
  only this kept it; the pragmas only act as set at the end of the file. (`func_ov002_0210bdfc` and the constructor
  `0x0210d6a4`.)
- **A value read through a `static inline` getter is read again** after a call where a plain field read was kept in a
  register (`playerId(p)` for `p->unk_50`), and a local set from an inline getter (`g = gfx()`) took the ROM's stack
  slot. Both in the same constructor.

## Found with overlay 2's grid piece (`0x02106a20`, 2026-12-14)

- **Fourteen equal items took 19 unused statics.** The 14 `s_off_*` arrays (0x30 each, constructed by the `__sinit`
  in definition order, so that order is fixed) needed the ROM's scrambled `.bss` order. Exhaustive search up to three
  unused statics and random search up to eight found nothing; simulated annealing over places (between the items) and
  sizes 1..128, up to 24 items, found 19 `static u8 s_pad_NN[n]` (src/overlay2/ov002_track_editor_pieces.cpp). The relative order of
  pads at the same place matters (don't sort a solution before applying it). The fit also showed a 4-byte `.data`
  item `@N` created by a function between the arrays and `s_str_order`.
- **The simulator was wrong once:** with the pads it predicted the two 16-byte `.rodata` tables in the order the
  compile gave reversed; defining them in the other order fixed it without moving the arrays. Always confirm with a
  compile (readelf section order) after applying a solution.

## Found turning the stand-ins back into C (2026-12-16)

Register swaps that hundreds of declaration orders, helpers and loop stand-ins had not moved. What moved them was
how a value enters the function: through an inline getter, a one-field struct, a reference, or another loop form.

**Playbook for a register swap** (what worked on all ten stand-ins of 2026-12-16; details below and in the next
section):
1. Find what decides it before rewriting anything: `windows/probe.py` deletes or rewrites one statement at a time and
   prints the registers you ask for. Often nothing near the two swapped values matters.
2. Check forwarding. A local read once in the same block, with the same type, nothing volatile and nothing it depends
   on changed in between, is moved into its use: naming it, its declaration order or a copy then changes nothing.
   That is why thousands of variants can give one code. To keep a load as a statement of its own (numbered where it
   stands), give the local another type than its value: a local `enum` with a 32-bit range adds no instruction
   (`Offset o = (Offset)r[k].srcDataOffset;`). This matched the last two stand-ins.
3. Think in numbers: parameters and named locals are numbered first, then temporaries as code is generated (result,
   then left operand, then right; a load's address first; 64-bit constants last). The highest number is coloured
   first and takes the lowest free register. With mwccarm's allocator dumped (next section), search the numbering
   that gives the ROM's registers in a simulator, then write source that numbers the values that way.
4. Levers that change which object a value is, and so its number: a one-field struct (`struct { T v; } x;`), an
   inline getter, a use site read from the member instead of the local, a reference to an array, a type-changing
   local, `do`/`while` for `for`, `VEC_Set` for separate stores. Try them on a third value, not only the two that swap.
5. Sweep combinations with `windows/multivariant.py` (hundreds of variants per unit compile). decomp-permuter
   (random mode, a plain-C or `PERM_IGNORE`d C++ reproduction) found nothing on these two in 141,000 and 35,000
   iterations: its edits do not produce type-changing locals or the numbering the ROM needs.

- **A getter for one value and a one-field struct for the other.** `func_ov002_02115c74`: `bac`
  (`data_027e0bac`) and the player (`players->unk_00[i]`) came out r6/r7 against the ROM's r7/r6 in every
  declaration and statement order, with use counts changed both ways, `const` globals and inline wrappers. The
  probe (below) showed nothing outside the two values' own statements mattered. `bac = Unk_ov002_0212e598_bac()`
  (an inline returning the global) plus `struct { Player* p; } pl; pl.p = ...` matched. Either one alone did not,
  and the struct with the player assigned before `bac` did not either.
- **The same one-field struct around a matrix pointer** (`Unk_0210a098_MtxBox`) matched `func_ov002_02109394` once
  all three rotations used it. **An inline getter for a global** (`Unk_0210a098_gfx()` for `data_020e54c4`) matched
  `func_ov002_0210859c`, where `gfx` and three other values were rotated through r4..r7.
- **A `for` loop written as `int i = 0; do { ... } while (++i < 2);`** gave `func_ov002_02116ffc` the ROM's
  registers for three values that live across the loop (the sound manager, `speed`, `k`).
- **A reference to an array keeps its address in a register.** `func_ov002_02113ed8` clears `seen[9]` before a
  loop (the initializer: `add r7, sp, #80; strb r6, [r7, #k]`) and again at the top of each pass. Written as
  `seen[k] = 0`, the per-pass clear is stored at `[sp, #80 + k]`. So is every pointer copy, `*s++`, inline clear
  function, `clear()` member, `memset`, one-field struct of the pointer and placement `new`. Through
  `u8 (&clear)[9] = seen;` (declared after `cat`, before `b` and `a`), the compiler keeps the initializer's `r7` and
  uses it for the clear, the call argument and the reads, as in the ROM.
- **mwcc never shares a stack slot between locals.** Two arrays in sibling blocks, a dead array before a loop, or
  the same name shadowed in the loop: each array gets a slot of its own (small files). So when the ROM initializes
  one slot twice, it is one variable.
- **Box a third value, not the two that swap.** `func_ov003_02115b94` had `o`/`n` and `layer`/the new element in
  r5/r4 where the ROM has r4/r5. About 400 rewrites of `o`, `layer` and the element changed nothing. A small file
  (`cw_try.py`) reproduced both states: with the counted-pointer local `l` (`Unk_0203fb84_T`, on the stack) the
  draft's, without it the ROM's. A generator that writes several hundred variant functions into one test file
  (one compile, registers read per function) then showed that `n` alone in a one-field struct
  (`struct { u32 v; } n; n.v = ...`) gives the ROM's registers. It matched in the unit at once.
- **A use site read straight from the member instead of the local.** `func_ov002_02117790`: the car `e`
  (`self->unk_28`) and the range pointer (the compiler's induction variable for `s->g[gear].r[i]`) were r8/r7
  against the ROM's r7/r8 in every form of `e`, the range and the voice. A plain `e` goes below the parameters, a
  getter or a `const` local above or below everything. Writing the first `if`/`else` on `self->unk_28` rather than
  `e` (same code: the load is shared) matched. It was found by sweeping each use site of `e` between the local and
  the member, with the other forms, in one compile.
- **Many variants in one compile of the unit.** Writing each variant as a renamed copy of the draft into the
  unit (member functions need a copy of their declaration in the class), compiling once and scoring every copy
  against the ROM bytes runs 500 or more variants in a few minutes. That made the two sweeps above cheap enough to
  cover every combination of 4 to 6 independent use-site and declaration forms.
- **How mwcc colours registers (from the decompiled GameCube compiler, github.com/rayanht/mwcc,
  `src/backend/Coloring.c` and `InterferenceGraph.c`; a sibling of mwccarm, assumed to share the back end).**
  - Virtual registers: the function's declared locals get them first (in declaration order), then the
    compiler-made objects and expression temporaries in the order they are created.
  - Copies are coalesced into the *lower* number (`SpillCode_CoalesceCopies`).
  - Simplify scans virtual registers in ascending order and pushes every node of degree < K, repeating until none
    is left (then it spills the cheapest by cost / degree). Select pops the stack: the node pushed last, usually the
    highest-numbered, is coloured first and takes the lowest free register (`Coloring_SelectColors`).
  - So "the value given last gets r4" is "the highest virtual register is coloured first". A one-field struct, an
    inline getter or a use site changes which object a value belongs to, and so its number. Spill slots are given
    in virtual-register order too, which is why declared scalars come first and CSE temporaries last.
  - mwccarm's own values (13 registers, numbering from 16, the order of operands, the order of free registers in
    select) were later measured in the compiler itself: see the next section.
- **More from the decompiled compiler (worker run, 2026-12-16; PPC source plus tests here, ARM back end inferred):**
  - Copies are coalesced only between compiler / expression temporaries (or with a physical register); named locals
    and arguments never merge with each other (`InterferenceGraph.c` `SpillCode_CoalesceCopies`).
  - Colouring order depends on degree as much as on numbering: simplify pushes nodes with fewer neighbours than
    registers; when none is left it pushes the lowest spill cost / degree (cost 2 per use, 1 per definition, times
    the block weight, `SpillCode.c`). (An earlier note here said J's registers in `func_020a0a74` depend on the whole
    function's spilling. They do not: the numbering inside J decides them, see the next section.)
  - A spilled constant is stored to the stack and reloaded, not rematerialised (`mov r5, #0; str r5, [fp, #80]` ...
    `ldrpl r0, [fp, #80]`).
  - Value numbering removes a repeated `mov #imm` within a block and its single-predecessor successors (a join starts
    fresh); that is how an inlined `normalize()`'s zero stores reuse a 0 from an earlier block (`ValueNumbering.c`).
  - CSE never shares constants or variable references; it shares memory loads and widening casts (`IroSubable.c`).
    Forwarding replaces a local assigned and used once in the same block (`IroPropagate.c`): in J, `px` is forwarded
    and named or not makes no difference, while `py`/`pz` stay variables (a field store between blocks it).
  - **Optimisation pragmas apply at code generation.** A deferred function (any C function, compiled at the end of
    the file) uses the `#pragma opt_*` settings in force at the end of the file; pragmas around the function itself
    do nothing, the same pragmas at the end of the file change it. Not in every unit: in `src/graphics/visual2d_sprite_context_fast.cpp`
    (DTCM/ITCM sections, `#include <nitro/itcm_end.h>` at its end) pragmas at the end of the file did nothing and the
    same pragmas just before `func_02081ff4`'s draft applied. A sweep of every `opt_*`, `peephole`,
    `optimize_for_size`, `global_optimizer` and `optimization_level` setting at the place that acts matched neither
    remaining stand-in (2026-12-16: `func_020a0a74` 23 rows at best, `func_02081ff4` 5). Both matched later the same
    day without pragmas, through the numbering (next section).
- **Spill slots follow the order values become objects** (`func_020a0a74`, worker run): named locals first; then
  struct parts scalarized in the optimizer's first pass; then its CSE temporaries; then struct parts scalarized only
  in the second pass (a struct whose address is held in a pointer local, `T* pd = &d; pd->x = ...`); then later CSE
  temporaries. The slots of a struct's parts follow their first stores, so dead stores in the wanted order fix it.
  That gave the ROM's slots in the draft; J's registers matched later the same day (next section).
- **Probe: cut the function down and print registers, not rows.** Delete one line range of the draft at a time
  (or apply replacement variants), compile in parallel, and print regex captures from the disassembly (the
  register of `add r2, rX, #148`, ...) instead of row counts. It answers "which statement decides" quickly. In `func_ov002_02117790` it
  showed that the car's only use that pushes it above the range pointer's induction variable is the placement
  loop's `q(e->unk_10.x + v->pos.x, ...)`. With it removed, the range pointer gets r8 as in the ROM. (It matched
  later the same day through another use of the car; see above.)

## Reading the allocator's state (2026-12-16)

`func_02081ff4` and `func_020a0a74`, the last two `asm` stand-ins, matched after mwccarm 1.2/sp3 was run under a small
debugger that dumps its register allocator. The steps: dump the graph, give the ROM's register for each virtual
register, search the numbering for one that gives those registers, then write source with that numbering.

**Where to stop in the compiler** (the exe loads at 0x400000, no relocation): build the graph 0x4ebc50; simplify
0x4f03a0, called from the driver 0x4f0a30 and returning the stack's head (pushed at 0x4f0b2e); select 0x4f0780 (result
at 0x4f0b34); commit 0x4f0930. Nodes: array pointer 0x5ed4e4, count 0x5ed894; in a node +4 the object, +0xc the cost,
+0x28 the virtual register, +0x2a the physical one, +0x2c flags (1 spilled, 2 removed, 4 coalesced), +0x2e the degree,
+0x32 the neighbours. Instructions: blocks from 0x5ed230, first instruction at block+0x14, next at +0, opcode at
+0x2c, operand count at +0x30, operands of 0xe bytes from +0x36.

**The ARM back end's rules** (a simulator with these gives every register of `func_020a0a74`'s 868 nodes):
- 13 registers; virtual ones start at 16. Simplify scans them in ascending order, again and again, removing each with
  fewer than 13 neighbours left. If none goes, the lowest cost / degree is spilled, a tie going to the highest number.
- Select goes backwards. A value takes the lowest free of r0-r3, r12, r14, or else of the r4..r10 already in use, or
  else the next new one from r4.
- Numbers: parameters and named locals, then temporaries as code is generated. For an operation the result is numbered
  first, then the left operand, then the right. For a load the address comes first. 64-bit constants (the 0x800 of a
  rounding) are numbered last, when they are expanded.

**What moves a number from the source.** A local read once is put into its use when the read is in the same block, the
types agree, nothing is volatile and nothing it depends on changes in between. Naming it or reordering the declarations
then changes nothing, which is why thousands of variants of both functions gave the same code. **A local of another
type than its value is not moved**: it stays a statement and is numbered there. A local `enum` with a 32-bit range does
this without adding an instruction (`Offset o = (Offset)r[k].srcDataOffset;`). `u32` for an `fx32` does not.

- `func_02081ff4` (5 rows): the offset read into an enum local, and `r[k]` written out for each field.
- `func_020a0a74` (23 rows, J's registers): of 72,510 orders of J's loads, products and roundings tried in the
  simulator, the ones that give the ROM's registers all have x's load and product numbered first, then n.z's load, then
  y's product, then z's. The positions of the 0x800 and of the zero do not matter. Source: n.z and n.x read into enum
  locals, `n.y + FX32_ONE` into an `s64`, then J.x, J.y, J.z. Enum locals for n.x and n.z in the first sweep went from 23
  rows to 4; the statement orders around that gave 0 (`windows/multivariant.py`, 60,000 variants in 2 minutes).

Inline helpers that take the vector or its fields by value, and a copied vector with `y += FX32_ONE`, stay at 25 rows
or more, so what the original wrote is not known.
