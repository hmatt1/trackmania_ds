# 0x020caeec..0x020cb8b8: Unk_020cb834 (linked 2026-12-08, src/menus/file_name_entry_screen.cpp)

Linked: vf26's call order came from the keyboard wrapper `func_vf6` plus the loop getter `Unk_020ffbe0_getUnk00()`
(docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object"). 0x020cb6e4 is now a plain ARM function
`func_020cb6e4(Unk_020aca90*)` defined between vf3 and vf26 (the explicit template instantiation came out at the
end of the object). What follows is the history.

Draft: docs/drafts/unk_020caeec.cpp.txt, a full source for src/menus/file_name_entry_screen.cpp (.data 0x020e46b4..0x020e47ac: the
vtable at 0x020e46b4, the four screen names, "FileNameEntryTitle"). Of the 18 functions, 17 match with
`match.py compare`. The exception is vf26 (0x020cb3ec, 0x2f8 bytes): same size, 6 differing rows.

The draft has these REVISITs:
- the keyboard node type `Unk_020aca90`;
- the ARM template copy at 0x020cb6e4, explicitly instantiated inside the code32 block;
- switches for the `unk_10 == 6 || == 7` tests;
- the `keys`/`text` locals declared before `m` in vf26. They exist only to get the ROM's stack slots (0x14, 0x18, 0x1c).

The 6 rows in vf26 are the call `unk_E4->vf6(data_020ffbe0->unk_00)` at +0xee. The ROM loads the argument first
(`ldr r0, =data_020ffbe0; ldr r0, [r0]; ldr r1, [r0]`) and then unk_E4's pointer (`adds r0, r5, #0; adds r0, #228;
ldr r0, [r0]`). The draft loads the pointer first.

Forms tried, all with the pointer still loaded first:
- a local for the argument
- `unk_E4.ptr->`, `(*unk_E4.ptr).`, and a local copy of the pointer
- an inline getter for the language
- an inline wrapper on the keyboard (with and without the argument)
- calling on the assignment's result, `(unk_E4 = keys)->vf6(...)`
- a `const s32&` argument

Not tried yet:
- vf6 declared with another parameter type (u32, an enum);
- the keyboard as `Unk_Ptr<Unk_0208e034>` with a cast at the call;
- the vf6 call in an inline function of Unk_020cb834.

Notes for the next attempt:
- Plain `char` is signed with these flags (`ldrsb`), so the name buffers are `u8`.
- vf9 needs the save-list check inside `if (!unk_E1 || strcmp != 0)`, so that the ROM's single `return TRUE` is kept.
- vf5 needs `u32 i` declared before `s32 n`, for the registers.
