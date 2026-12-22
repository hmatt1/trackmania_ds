# 0x020d0da0, 0x020d0ec8: Unk_02042720's record reader

**Finished 2026-12-09.** src/io/saved_tracks.cpp is linked whole, 0x020d0da0..0x020d1bdc, every function from C; the
draft is removed. What matched 0x020d0ec8 is in "Finished (2026-12-09)" at the end; the sections before it are the
history.

Before that: the unit src/io/saved_tracks.cpp (Unk_02042720, all ARM) was linked as 0x020d1434..0x020d1bdc. Its first
two functions were still in the dsd gap: 0x020d0da0 (0x128 bytes, under its dsd name, called only by 0x020d0ec8) and
0x020d0ec8
(0x56c bytes, under its linked name `_ZN12Unk_0204272013func_020d0ec8EPKhP12Unk_02093828`, which the unit and
src/network/network_game.cpp call).

What they do: 0x020d0ec8 sets unk_1800 (the bit position) to 0 and reads a record (Unk_02093828) from a buffer's
bits through the inline `Unk_02042720::readBits` (src/io/save_tables.h): unk_14[i] and unk_20[i] for 12 bytes (8 bits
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

Still 5 rows (the two functions pasted into src/io/saved_tracks.cpp before `#pragma auto_inline reset` compile and
order correctly; only 0x020d0ec8's 1-bit read differs). Tried with `match.py variants`: the name loop as two loops
(344), `u32& pos = unk_1800` in readBits (336), readBits as a friend inline taking the object (5), `i != n` (5), the
1-bit read as a separate inline `readBit` in eight shapes (`v |=` from 0, no `v`, a shift local, `v = v | ..`,
`unk_1800 = unk_1800 + 1`, a one-round loop, a byte local, `1 <<` signed: 5 each; a mask local or no `v`: 16;
`(buf[p >> 3] >> (p & 7)) & 1`: 289). In the ROM each of the three values reuses the register of the operand that
dies there in a different order (AND into the constant 1's register, the position + 1 into the position's, OR into
the AND's); that looks like virtual-register numbering, i.e. the order the front end creates temporaries.

2026-12-07 register pass: still 5 with the `&` operands swapped (`(1u << s) & buf[...]`), `v = x | v`, both, a `(u32)` cast on the byte, `*(buf + k)`; `v +=` 22. See the compiler notes, "Callee-saved registers: declaration scope and the parameter group" (the scratch registers follow the front end's temporaries).

## Finished (2026-12-09)

**readBits calls a second inline, readBit, for each bit** (src/io/save_tables.h):

    u32 readBit(const u8* buf) {
        u32 b = (buf[unk_1800 >> 3] & (1u << (unk_1800 & 7))) >> (unk_1800 & 7);
        unk_1800++;
        return b;
    }
    u32 readBits(const u8* buf, u32 n) {
        u32 v = 0;
        for (u32 i = 0; i < n; i++) {
            v |= readBit(buf) << i;
        }
        return v;
    }

0 rows in both functions. The 8-bit loops and 0x020d0da0 come out the same as with the bit's expression written in
the loop; only the unrolled 1-bit read changes (the AND goes into the constant 1's register, the position + 1 into
the position's, the OR into the AND's). The same with `int` for readBit's return type, with a local in the loop
(`u32 b = readBit(buf); v |= b << i;`) and with `unk_1800 = unk_1800 + 1`.

How it was found, in order:
- Step 0, the matched reader `Unk_0204228c::func_0204228c` (src/io/save_tables_load.cpp) written out in readBits (`u32 s`,
  `u32 bit = buf[..] & (1 << s)`, `v |= (bit >> s) << i`): 5 rows, also with `1u`, and with `bit >>= s` in place.
  `s` alone 22 + 4 in 0x020d0da0, a `u8 bit` or `u32 p = unk_1800++` first: several hundred, other sizes.
- Cut-down: 0x020d0ec8 compiled with each statement removed in turn, printing the 1-bit read's instructions.
  Nothing after the read and nothing in the name loop moves its registers; removing the 8-bit read before it
  (unk_00) gave the ROM's AND and increment. So the read's registers depend on what the reads before it leave
  shared (the constant 1, the address of unk_1800), i.e. on how the read itself is put together, not on the
  statement `out->unk_01 = ...`.
- The nested inline, 35 variants: bodies of readBit (the expression and `unk_1800++`; `s` and `bit` locals; the
  position copied first; `(buf[p >> 3] >> (p & 7)) & 1`), return types u32, int, u8, and unk_01 read with
  `readBit(buf)` directly. Only the body above matches (return u32 or int). Calling readBit directly for unk_01
  is 16 rows: the ROM's `orr r1, r3, r1, lsr r9` with r3 = 0 is readBits' `v = 0` after all. A u8 return adds
  `and #255` per bit (size +76).

The earlier pass had tried a separate `readBit` for the 1-bit read only (eight shapes); it had not tried readBits
itself going through it.

Linking: delinks.txt's `.text` start moved to 0x020d0da0, `add_unit.py --rename-only` named 0x020d0da0
(`_ZN12Unk_0204272013func_020d0da0EPKh`); extern_names.py had nothing to rename. `ninja check` OK, romdiff 0.
