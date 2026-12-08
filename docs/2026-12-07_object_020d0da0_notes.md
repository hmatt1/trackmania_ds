# 0x020d0da0, 0x020d0ec8: Unk_02042720's record reader (left out of src/unk_020d0da0.cpp)

The unit src/unk_020d0da0.cpp (Unk_02042720, all ARM) is linked as 0x020d1434..0x020d1bdc. Its first two functions
are still in the dsd gap: 0x020d0da0 (0x128 bytes, under its dsd name, called only by 0x020d0ec8) and 0x020d0ec8
(0x56c bytes, under its linked name `_ZN12Unk_0204272013func_020d0ec8EPKhP12Unk_02093828`, which the unit and
src/unk_0203ff90.cpp call).

What they do: 0x020d0ec8 sets unk_1800 (the bit position) to 0 and reads a record (Unk_02093828) from a buffer's
bits through the inline `Unk_02042720::readBits` (src/unk_02042600.h): unk_14[i] and unk_20[i] for 12 bytes (8 bits
each, then [11] cleared), unk_00 8, unk_01 1, unk_02 8, unk_04 2, unk_08 2, unk_0C 4, unk_2C 7, unk_30 4, unk_34 5,
unk_38 5, unk_3C 6, unk_40 6, then unk_10, unk_44, unk_48, unk_4C through 0x020d0da0 (four bytes, the first one
highest), unk_50, unk_51, unk_52 8 each and unk_03 7.

Draft: docs/drafts/unk_020d0da0.cpp.txt (the whole unit). 0x020d0da0 matches. 0x020d0ec8 is the same size, with 5
differing rows, all in the 1-bit read of unk_01 (the loop unrolled for n = 1): the ROM ANDs into r1 (the register
holding the 1) and ORs into r1, the draft ANDs into r8 and ORs into r7.

Tried, with `match.py variants` (rows for func_020d0ec8):
- the draft: 5
- readBits: a `bit` local, a `pos` local, `unk_1800 = unk_1800 + 1`, `v = v | ...`, `/ 8` and `% 8`, a mask local,
  `(u32)(... & (1 << s)) >> s`, n as int or u8, s32 return, `const void*` buffer, `u32 i` declared outside: 5 each
- readBits with `int i`: 298; `v +=`: 22; a `u8` local for the byte: 70
- unk_01: through a u32 or u8 local, `(s32)` or `(u8)` cast, n through a local, the field as s8: 5 each;
  `? 1 : 0`: 285
- the terminators stored in the other order: 7; the outer loop with `u32 i`: 6

Not tried yet: readBits as a free inline taking the object (or the position) by reference; the 12-byte loop as two
loops; other declaration orders of the zero locals the ROM spills to sp and sp + 4.

## Combined pass (2026-12-08)

Still 5 rows (the two functions pasted into src/unk_020d0da0.cpp before `#pragma auto_inline reset` compile and
order correctly; only 0x020d0ec8's 1-bit read differs). Tried with `match.py variants`: the name loop as two loops
(344), `u32& pos = unk_1800` in readBits (336), readBits as a friend inline taking the object (5), `i != n` (5), the
1-bit read as a separate inline `readBit` in eight shapes (`v |=` from 0, no `v`, a shift local, `v = v | ..`,
`unk_1800 = unk_1800 + 1`, a one-round loop, a byte local, `1 <<` signed: 5 each; a mask local or no `v`: 16;
`(buf[p >> 3] >> (p & 7)) & 1`: 289). In the ROM each of the three values reuses the register of the operand that
dies there in a different order (AND into the constant 1's register, the position + 1 into the position's, OR into
the AND's); that looks like virtual-register numbering, i.e. the order the front end creates temporaries.

2026-12-07 register pass: still 5 with the `&` operands swapped (`(1u << s) & buf[...]`), `v = x | v`, both, a `(u32)` cast on the byte, `*(buf + k)`; `v +=` 22. See the compiler notes, "Callee-saved registers: declaration scope and the parameter group" (the scratch registers follow the front end's temporaries).
