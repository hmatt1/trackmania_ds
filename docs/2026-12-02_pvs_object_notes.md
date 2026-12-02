# The object at `0x02058474`: notes for decompiling it

Not decompiled yet. `0x02058474`..`0x0205ae14` (.text, 72 functions, 16 of them ARM), `.data` `0x020de268`..
`0x020de4f0`. It loads `graphics/<name>.pvs` (`Unk_020f56cc::create`, `0x020598f8`, is its loader) and is the first
user of the XML tree (`src/unk_020de370.h`), so the tree's copies are in it.

## What is known

- The class: derives from `Unk_020ddadc_T<Unk_020f35f0>` (`src/unk_02054d08.cpp`'s model base) plus a virtual base,
  0x78 bytes. Fields: six vectors (one `std::vector<bool>`), a `std::string` at `+0x5c`, a flag at `+0x6c`.
- `vf7` (`0x020589f0`, Thumb, `0x760`) reads the file:
  - the reader is a singleton at `.bss` `0x020f572c`: `if (!s) s = new Unk_0205ca80;` (`0x400` bytes, constructor
    `0x0205ca80`), `root = s->func_0205ca20(text, len)`, `delete[]` of the text, and at the end
    `delete root; s->~Unk_0205ca80(); delete s; s = 0;` (`0x02058ff0`..`0x02059008`);
  - values by name through `Unk_020de370::func_0205be40` (five calls: `0x02058b96`, `0x02058bf0`, `0x02058e66`,
    `0x02058ef4`, `0x02058fae`); the element and attribute names are the strings in its pool from `0x020de3d4`
    (`sets`, `Set`, `viewVolume`, `VisibleSet`, `TextureBatch`, ...).
- Large functions: ARM `0x02058484` (`0x56c`), Thumb `0x02059520` (`0x3d8`), `0x020593fc` (`0x124`), `0x02059ca8`
  (`0x12c`), ARM `0x0205a06c` (`0x14c`), `0x0205a558`, `0x0205a7bc` (`0x130` each), `0x0205ab74` (`0x160`). The ARM
  ones (`0x02059150`..`0x020593b8`, `0x0205a06c`, `0x0205a214`) are a block of the source read in ARM
  (`nitro/code32.h`), probably the visibility test; `0x020593c0` (the tree node's deleting destructor) is ARM too, so
  the tree's copies are first needed inside that block.
- Already named in `symbols.txt` (copies the XML objects share, multidef): `_ZTV12Unk_020de370` (`0x020de370`),
  `Unk_020de370`'s D0 (`0x020593c0`, ARM) and D1 (`0x02059b80`), `std::string::assign(const char*)` (`0x02059bf4`),
  the pairs' `erase_at_end` (`0x0205aa2c`).
- Its own vtable is at `0x020de360` (`data_020de368` is the +8 address point; referenced from `0x02059a14`,
  `0x02059aac`, `0x02059b78` and from `.data` `0x020de27c`, a VTT or the virtual base's table).
- `.data` order: tables up to `0x020de370`, the tree's vtable, then `0x020de380` "Memory allocation failure"
  statics (`allocator<T>::allocate`'s, one per vector element type: `0x020de380`, `0x020de39c`, `0x020de3b8`), then
  the string pool from `0x020de3d4`.

## How to start

1. Read `vf7`'s decompile; the element views are in `src/unk_020de370.h` (walk the children with `unk_04`/`unk_08`).
2. Find which class the ARM block belongs to (its callers) and the vector element types from the three `allocate`
   statics (sizes from the `allocate` copies' `lsls`).
3. Expect the same tricks as the XML objects: copies in the order of first use, `REVISIT` stand-ins for copies whose
   users the link removed.
