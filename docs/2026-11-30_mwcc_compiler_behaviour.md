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
- **Copies of a vtable's inline functions** come out D1, the inline virtual functions, then D0, and a class whose
  virtual functions are all inline or pure gets its vtable only where its constructor or destructor is used (for
  example a `delete` through a pointer to it). Seen.
- **The linker keeps object order and drops** functions nothing calls, and, of copies with the same name (ELF binding
  13, "multidef"), every one after the first in link order. Seen.
- **Which of two identical copies the link keeps** is decided by name. Seen. D1 and D2 have the same bytes, and so do
  C1 and C2. The ROM keeps the one that something calls.
  - In `unk_0203df5c.o`, `reallocate_copy` calls `~__vec_deleter` D1, while `~vector` and `~__vec_constructor` call
    its D2.
  - A temporary built from `T(const char*)` calls C1.
  - A name in `symbols.txt` that points at the other copy makes the linker keep both, with extra bytes in the ROM.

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
- **Inside an inlined function, a call that fails to inline also stops the calls made on its result.** Tested
  once, on `unk_0203df5c.cpp`; the rule is not understood.
  - `vf0` calls the static helper `Unk_020069f8_T<T>::reserve(n)`, which does
    `getInstance()->getUnk04()->reserve(n)`. The helper is inlined; `getInstance` is not, and `getUnk04` and
    `reserve` stay calls too.
  - With `s_instance->getUnk04()->reserve(n)` both are inlined.
  - Getting the same effect in small test files failed: plain templates inline everything there.
- **`Unk_02006a40_Elem::addRef`** (defined inside a `code32.h` block in `src/unk_020069b8.h`) is never inlined, in
  ARM or Thumb callers. Seen. Why is not known.
- **`-inline auto` also leaves some explicitly inline functions alone.** Seen. In `move_construct_to_end`, the
  implicit copy constructor of a 16-byte element and placement `new` stay calls. With `noauto` they are inlined,
  and the ROM has them as calls. So the size check applies to them too.
- **Pragmas and flags tried that do not reproduce the ROM where it calls instead of inlining:**
  - `-inline noauto`, `smart`, `level=1` to `8`, `nobottomup`, `deferred`;
  - `#pragma auto_inline off` around the caller (it only affects functions not declared `inline`);
  - all 24 `mwccarm` builds held. 1.2 SP3 and SP4 give the same results, and every other build matches far fewer
    functions.
- **Things that do not stop inlining:**
  - the caller and callee being in different ARM/Thumb regions: a Thumb-region function inlines into ARM code;
  - a virtual base in the class;
  - member templates;
  - a class template with a static helper;
  - an argument that is a temporary with a destructor;
  - the `register` keyword.

## ARM and Thumb

- **A non-template function is compiled in the mode where its definition stands.** Seen. An in-class function
  defined after `#include <nitro/codereset.h>` (Thumb) is emitted as Thumb even when the caller is ARM.
- **A template's functions are compiled in the mode of the place they are instantiated from.** Seen. The tables'
  `getInstance` copies are ARM in `unk_0203df5c.o` and Thumb in `unk_02006600.o`, from the same header.
- `codereset.h` does `#pragma thumb on` in this build (`SDK_CODE_THUMB`), not a return to the mode before.
  Including a header with a `code32.h`/`codereset.h` pair after `#include <nitro/code32.h>` switches the rest of
  the file back to Thumb. So a file's own `code32.h` goes after its includes.

## Registers

- **Locals live across calls get `r4` upwards in the reverse of the order they are given their values.** Tested.
  The local given its value last gets `r4`. Neither the declaration order nor the number of uses matters, and the
  `register` keyword is ignored.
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

## Order of data

Each global, vtable and string is a section of its own in the object (all at offset 0). The linker places them in
the order of their sections, so their order in the object is their order in the ROM.

- **4-byte globals defined in a file:** the reverse of their order of definition, except that the last one stays
  last. Tested for 4, 5, 8, 10 and 11 globals. With the headers of `unk_0203df5c.cpp` four definitions come out in a
  different fixed shuffle (defining `e4 ec e0 e8` gives `e0 e4 e8 ec`), so try every order when it does not fit
  (`unk_020052cc.cpp` needed the same).
- **A class template's static members** (`s_instance`): the reverse of the order in which the file first refers to
  them. Tested. An unused inline function that refers to them is enough; it makes no code.
- **Vtables:** the reverse of the order in which their inline functions' copies are emitted, which follows the
  order the classes are defined in. Tested on `unk_0203df5c.cpp`: defining the base class before the file class
  put the file class's vtable first, as in the ROM.
  - The README's earlier rule "sorted by size" was a coincidence of the units then.
- **Strings:** with `-str pool`, one pool per object (`@stringBase0`), after the vtables, so a pool marks an object
  and its end. Strings used inside `allocator<T>::allocate` are static locals of their own, one per instance.
- **Explicitly instantiated static members** become ordinary definitions, mixed in with the globals and no longer
  multidef. Tested. Do not use explicit instantiation to order them.
- **`new T()`, where `T` has no user-declared constructor**, does not zero `T`'s scalar fields with this compiler.
  Seen (`0x0203fcac`).
  - `Unk_020f3614` zeroes its `u32` at `+0x18` (a count, from how `0x0206073c` uses it) in a constructor declared
    in the class body and defined `inline` after it.
  - Defined in the class body, the constructor changes the order of the template copies (above). Defined after the
    class, it does not.

## Linking details

- **`FS_LOAD_OVERLAY`-style overlay numbers** are addresses of symbols, so they are loaded from the literal pool,
  not by `mov`. dsd's linker script defines `OVERLAY_n_ID = n`; a declaration `extern u32 OVERLAY_1_ID[];` and the
  address as the number reproduce `ldr r1, =1`.
- **A reference into a vtable** (`vtable + 8`, where the first function's pointer is) needs `add:0x8` on the
  vtable's start in `relocs.txt`, and no symbol at the `+8` address.
- **An object that holds multidef `.bss` copies needs a `.bss` range in `delinks.txt`**, even an empty one, at the
  place its copies would go.

## Still open

- Why a call inside an inlined template helper stays a call (the `getInstance` case above). Small test files have
  not reproduced it.
- Why `addRef` is never inlined.
- What the source of the sprite setters had in place of `#pragma auto_inline off` in `unk_0203df5c.cpp`. Something
  made them bigger than their code: about 14 code-free statements each, which is a lot for a two-line setter.
- Whether `unk_0204288c.cpp` and `unk_02042a10.cpp` are one file with 5 code-free statements in `func_020429fc`, or
  two files. Both match.
- What the original referred to the tables with, before `vf0`, in the order of their `s_instance` copies
  (`func_tables` in `unk_0203df5c.cpp` stands for it). No accessor or other function in the ROM shows it.
