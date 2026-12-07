# 0x020cdfec: Unk_020ce7e4::func_020cdfec (left out of src/unk_020cdfec.cpp)

The unit src/unk_020cdfec.cpp is linked as 0x020ce248..0x020ce8c4 (.data 0x020e4cf4..0x020e4d30). Its first
function, 0x020cdfec (ARM, 0x25c bytes), is still in the dsd gap under its linked name
`_ZN12Unk_020ce7e413func_020cdfecEv`, and the unit's functions call it there.

What it does: clamps unk_2C (fx32 seconds) to 0..0x176ffd7, splits it into minutes, seconds and hundredths
(`FX_Mul(frac, FX32_CONST(100))` for the hundredths, the tens of minutes clamped to 9) and sets the nine sprites'
frames (`unk_46`, clearing bit 6 of `unk_4E`): [0] unk_3C, [3] and [6] unk_38, the digits unk_34 + d. Then
`unk_4D = unk_4C` for each sprite, and `unk_00[0]->unk_10 = unk_40 && unk_3C != 37`.

Draft: docs/drafts/unk_020cdfec.cpp.txt. It is the same size as the ROM's (0x25c), with 109 differing rows out of
151. The control flow, the constants and the order of the nine stores are right; registers and scheduling differ.
The ROM keeps t in ip and the fraction in lr, and loads unk_00[0] (`ldr r4, [r0]`) before the first division. The
draft has t in lr.

Tried, with `match.py variants` (rows for func_020cdfec):
- the draft as is: 115
- `secs %= 60` / `whole % 60` instead of `whole - mins * 60`: 153
- the fraction in its own local, minutes before hundredths: 114
- separate `whole` and `secs` locals, or a local per digit (the draft): 109
- every order of the per-digit locals (120 orders): 109 each
- the clamp as a conditional expression: 115

Not tried yet: the split done by an inline helper (out parameters, or a small struct); unsigned or u16 digits;
reading unk_00[i] through a local array pointer; a different form of the clamp (MATH_CLAMP, or comparisons on the
field).
