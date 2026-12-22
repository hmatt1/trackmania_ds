# Unk_027e0ba8 (0x020aa35c..0x020aac48)

`src/car/player_car_list.cpp`, linked. `.text` 0x020aa35c..0x020aac48, `.data` 0x020e2990..0x020e29c0 (the MSL strings
"Memory allocation failure" and "vector length error"). The object at `data_027e0ba8` is created and deleted by
`src/core/in_game_mode.cpp` (which keeps its own opaque 0x10-byte declaration).

It holds a `std::vector` of pairs: an object of overlay 2's class `Unk_0210d6a4` (0x2e4 bytes, made with `new` by
func_020aa4fc, its constructor at ov002 0x0210d6a4, renamed `_ZN12Unk_0210d6a4C1Eiii`) and a word set to -0xfff.

| Address | Function | State | Ghidra |
|---|---|---|---|
| 0x020aa35c | `Unk_027e0ba8::func_020aa35c` | match | no (Ghidra down; written from disassembly) |
| 0x020aa418 | `Unk_027e0ba8::func_020aa418` | match | yes: decompile_function confirmed the `i == a \|\| i == b` loop |
| 0x020aa4fc | `Unk_027e0ba8::func_020aa4fc` | match | no |
| 0x020aa5d4 | `Unk_027e0ba8` D1 | match | no |
| 0x020aa654 | `Unk_027e0ba8` C1 | match | no |
| 0x020aa68c..0x020aac48 | nine `std::vector<Unk_027e0ba8_Elem>` template copies | match | compiler-generated |

## Findings

- A declared (empty) constructor on the vector's element type makes `reallocate_copy` and `append_realloc` copy
  the pair field by field (ldr/str interleaved) as the ROM does. Without it the copy loads both words first. Marked
  `// REVISIT:`.
- `new T(a, b, c)` needs a real constructor declaration and the class's true size (0x2e4) to emit `_Znwm(0x2e4)`,
  the null check and the constructor call.
- Registers in func_020aa35c/func_020aa418: the two compared indices (`unk_34`, `unk_23C` of `data_027e0bb4`) are
  `u32`, not `s32` (the type change alone halved the diff), and the declaration order `g, m, a, b, n, i` gives the
  ROM's allocation. Both functions use C-style declarations at the top.
- `Unk_027e0bb4` gains `unk_23C` (s32 in the header; read here as an index).
- 0x020e29c0..0x020e29c8 is the zero header of the next unit's vtable (`data_020e29c8`); `data_020e29c0` was added as
  the boundary symbol.
