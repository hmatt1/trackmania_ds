# 0x020d1bdc..0x020d2f14: the item vector's copies and Unk_0209d25c_128 (2026-12-09)

Two objects. `windows/unit_bounds.py` cuts after every one of the 13 Thumb functions and before the two thunks; the
data decides: the string pool 0x020e519c..0x020e52cc lies before the class's VTT (0x020e52cc), and an object's pool
comes after its vtables, so the pool is an earlier object's than the class's.

## Object 0x020d1bdc..0x020d1ff8 (src/unk_020d1bdc.cpp, linked)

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
  The size and the word at 0x10 fit `Unk_ov003_0211fbb0_Item` (src/unk_ov003_0211fbb0.h); overlay 3's callers were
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
