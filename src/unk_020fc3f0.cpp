// 0x020d3e08..0x020d3e54 (.init), 0x020db634 (.ctor), 0x020e0e2c..0x020e0e3c (.data), 0x020fc3e4..0x020fc41c (.bss):
// one translation unit, Thumb, with no function left in .text.
//
// The pool "elPooledString" (0x200 blocks), made by the static initializer. Nothing in the ROM refers to it: the
// class it was for is not in the game, or the link removed all its functions.
// REVISIT: its place in the link is from its data only (after src/unk_02080cf4.cpp's .bss, before the game's
// sbc.c's .data); what else the original file held is not known.
#include <nitro/types.h>

#include "unk_020578d4.h"

Unk_020fbef4 data_020fc3f0(0x200, "elPooledString");
