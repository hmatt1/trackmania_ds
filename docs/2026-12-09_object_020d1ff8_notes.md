# 0x020d1bdc..0x020d2f14: the item vector's copies and Unk_0209d25c_128 (2026-12-09)

Two objects. `windows/unit_bounds.py` cuts after every one of the 13 Thumb functions and before the two thunks; the
data decides: the string pool 0x020e519c..0x020e52cc lies before the class's VTT (0x020e52cc), and an object's pool
comes after its vtables, so the pool is an earlier object's than the class's.

## Object 0x020d1bdc..0x020d1ff8 (src/menus/front_end_menu_item_vector_copies.cpp, linked)

`.text` 0x020d1bdc..0x020d1ff8 (Thumb), `.data` 0x020e5180..0x020e52cc.

It is not the tail of src/unk_020d0da0.o: that unit (the record reader, all ARM) has no string and no vector, and
this object's pool holds the strings of a screen ("screens/%s/TrackPieceLayout", "TopFolder", "Tracks/%s/%s",
"Tracks/%s/%s_Low", "FrontEnd/Screen/GenericSixButtonBottomBG_1Bit", "Tracks/%s/textureBatch",
"FrontEnd/Screen/BlankTopBG_1Bit") followed by MSL's "basic_string: out_of_range", "basic_string: length_error",
"tree::insert length error", "vector length error" and "basic_string::reserve length_error". No code in the ROM
refers to any of them but "vector length error" (`relocs.txt`, main and overlays): the object's own functions were
dropped by the link, and the pool stayed whole because `allocate` uses one string of it. What the ROM kept is
`std::vector<Unk_020d1c4c>::push_back` (overlay 3 calls it from 67 places, nothing in the main program does) with
the copies it needs, this object being the first in link order that has them.

| Address | Function | State | Ghidra |
|---|---|---|---|
| 0x020d1bdc | `__vec_deleter<Unk_020d1c4c>::push_back` | match | decompile |
| 0x020d1c24 | `sub_push_back(const T&)` | match | decompile and disassembly |
| 0x020d1c4c | `allocator<Unk_020d1c4c>::construct` (the element's copy) | match | decompile and disassembly |
| 0x020d1ca4 | `end` | match | decompile |
| 0x020d1cb0 | `alloc` | match | (4 bytes) |
| 0x020d1cb4 | `cap` | match | (4 bytes) |
| 0x020d1cb8 | `sub_push_back(const T&, int2type<0>)` | match | decompile |
| 0x020d1cdc | `append_realloc` | match | decompile |
| 0x020d1e10 | helper's `move_construct_to_begin` | match | decompile |
| 0x020d1e88 | helper's `construct_at_end` | match | decompile |
| 0x020d1f00 | `grow_by` | match | decompile |
| 0x020d1f84 | helper's destructor (D1) | match | decompile |
| 0x020d1fac | helper's `allocate` | match | decompile |

13 of 13, in the ROM's order. `ninja check` OK, `romdiff.py` 0.

What the data shows:

- **The element** is 0x3c bytes and copied member by member: words at 0, 4, 8, a byte at 0xc, words at 0x10, 0x14,
  0x18, a byte at 0x1c, ten bytes from 0x1d in a loop, words at 0x28 to 0x38. A plain struct is copied as a block
  and takes MSL's other vector code (`sub_push_back(..., int2type<1>)`, a 0x1c0-byte `append_realloc`), so the class
  has a copy constructor or a member with one. Two 0x10-byte sub-structs are wrong (the array would start at 0x20).
  The size and the word at 0x10 fit `Unk_ov003_0211fbb0_Item` (src/overlay3/front_end_menu_item.h); overlay 3's callers were
  not read, so the unit has a type of its own.
- 0x020e5180 is the allocator's "Memory allocation failure" (`_ZZNSt9allocatorI12Unk_020d1c4cE8allocateEmPKvEs`,
  `multidef`), then the pool from 0x020e519c.

Stand-ins (`// REVISIT:` in the file):

- `func_020d1bdc_standin`: names the pool's strings in order and calls `push_back` twice. Not the original code,
  which the ROM does not have. Nothing calls it; the link drops it and the second vector's copies.
- `Unk_020d1c4c_W`, a wrapper with a copy constructor on the element's first word, for the member-wise copy.
- `Unk_020d1bdc_S<T>::reserve` and `Unk_020d1bdc_O`: put "basic_string::reserve length_error" after "vector length
  error" in the pool (see the compiler notes, "Found with the item vector's copies").

Not verified: which class the element is; what the dropped functions were (a screen of the track editor by its
strings); that the original used `std::string::reserve` and a tree where the stand-in names the messages.

## Object 0x020d1ff8..0x020d2f14: the particle system Unk_0209d25c_128 (linked 2026-12-09, src/editor/editor_grid_overlay.cpp)

`.text` 0x020d1ff8..0x020d2f14 (ARM), `.data` 0x020e52cc..0x020e5354: the VTT (0x020e52cc, four words), the vtable
(0x020e52dc: the virtual base's offset 0x30, two zero words, seven slots, the virtual base's part with the two
thunks) and the construction vtable of `Unk_02077374_Sys` with its virtual base at 0x30 (0x020e5318). No strings.

`Unk_0209d25c_128` derives from `Unk_02077374_Sys` (src/graphics/visual_particle.h). `Unk_0209d25c` (src/editor/track_editor.cpp)
creates it with itself as the argument, keeps it in `unk_128`, sets `unk_18` and writes `unk_1C`. The class is in
src/editor/editor_grid_overlay.h, which src/editor/track_editor.cpp now includes in place of its own opaque declaration.

| Address | Function | State | Ghidra |
|---|---|---|---|
| 0x020d1ff8 | `vf0` (empty) | match | decompile |
| 0x020d1ffc | `vf1` (TRUE) | match | decompile |
| 0x020d2004 | D0 | match | decompile |
| 0x020d2068 | D1 | match | decompile |
| 0x020d20c4 | `func_020d20c4` (six quads along x and six along z) | match | decompile and disassembly |
| 0x020d2288 | `func_020d2288` (a quad scaled 4,1,4, then `func_020d20c4` at four places) | match | decompile and disassembly |
| 0x020d24e0 | `func_020d24e0` (four side quads, a fifth on top when the argument is set) | match | decompile and disassembly |
| 0x020d261c | `func_020d261c` (a piece's box, alpha from `unk_28`) | match | decompile and disassembly |
| 0x020d290c | `func_020d290c` (the box for the owner's piece or for `unk_1C`) | match | decompile and disassembly |
| 0x020d2dd0 | `vf3` (steps `unk_28`, draws, clears `unk_18`) | match | decompile |
| 0x020d2e70 | C1 | match | decompile |
| 0x020d2ef4 | virtual base thunk of D0 | match | decompile |
| 0x020d2f04 | virtual base thunk of D1 | match | decompile |

13 of 13, the ROM's order being the reverse of the source's, the thunks last. `ninja check` OK, `romdiff.py` 0.

What the code shows:

- Fields: the owner at 0x14, bytes at 0x18 (draw this frame), 0x19 (draw `func_020d2288` too), 0x1a, a `VecFx32`
  at 0x1c, an fx32 at 0x28 that goes up and down by 0x4cd between 0x1000 and 0xf000 (used shifted right by 12 as a
  polygon alpha) and its direction byte at 0x2c. The virtual base is at 0x30.
- `func_020d290c` reads the owner's `unk_A8` (1 or 3 pick a piece) and the pieces at 0x104, 0x108 and 0x10c; a piece
  at 0x10c goes to `func_020d261c`. The box's size comes from `func_ov002_02126f2c(data_ov002_0212e678, piece->unk_04)`
  (bytes 8, 9, 10; 8 and 10 swap when the piece's byte 0x9c is 1 or 3), each times 16 (8 for the middle one), and
  its place from the piece's `VecFx32` at 0x28. The colour is 0x253f when `func_ov002_02125124` returns 0 or
  `func_ov002_02124f30` returns non-zero, else 0x7d29.
- **The construction vtable `_ZTV16Unk_02077374_Sys__12Unk_020065f0_at_48` is this object's** (0x020e5318,
  `multidef`), the first in link order with the virtual base at 0x30. It points to the base's destructors and their
  thunks in the object at 0x0209f470. Those four had no names, and the link took the copies of src/unk_020cf094.o
  (0xa0 bytes more from 0x020cf0d8 on) until they were named: `_ZN16Unk_02077374_SysD0Ev` 0x0209f470,
  `_ZN16Unk_02077374_SysD1Ev` 0x0209f4b4, `_ZTv0_n12_N16Unk_02077374_SysD0Ev` 0x0209f6e4,
  `_ZTv0_n12_N16Unk_02077374_SysD1Ev` 0x0209f6f4, all `multidef`.

Stand-ins (`// REVISIT:` in the file):

- `Unk_020d1ff8_Owner` and `Unk_020d1ff8_Piece`: local views of `Unk_0209d25c` and `Unk_0210a098`, read through
  casts; the real classes are inside src/editor/track_editor.cpp, not in a header. `Unk_02126f2c_Info` is declared again.
- `UNK_020D1FF8_MTX`: the matrix code as a macro expanded in both functions (as an inline function the 64-bit
  multiply's narrowing stays a call), with one `fx64` temporary reused for the three scales.
- `Unk_020d1ff8_grid()`: an inline function returning `data_ov002_0212e674`, for the register in `func_020d290c`.
- `Unk_020d1ff8_fx16()`: the fx16 conversion through an inline function returning int (`func_020d20c4`).
- `double A`, `B` locals in `func_020d2288` for the run-time `_dfix`.

Not verified: what the owner's `unk_A8` values and the three pieces mean (the comments in the header about a
cursor and a grid are from the drawing code only, not from a string or a caller); the overlay 2 functions' names
and results; that the original had a macro, a getter or double locals where the stand-ins have them.
