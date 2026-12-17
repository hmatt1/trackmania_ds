// FrontEndMenuItem: the item of overlay 3's menu screens (0x3c bytes), what FrontEndMenuScreen::makeItems pushes into the
// screen's item vector (unk_64). std::vector<FrontEndMenuItem>::push_back and its copies are in the main module
// (src/unk_020d1bdc.cpp, 0x020d1bdc..; overlay 3 calls them from 67 places); its constructor is overlay 3's
// 0x021111e0. The type is named after the allocator's construct (0x020d1c4c), the copy.
// No instruction-mode pragmas: the including file chooses.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1C4C_H
#define UNK_020D1C4C_H

#include <nitro/types.h>
#include <vector>

#include "unk_vec2.h"

// What an item leads to (the constructor's second value: the main menu's 0x5c, 0x67, ...). An enumeration, as the
// main module's twin MenuItemTarget (src/unk_020bb914.h): overlay 3's std::swap of two items (0x02120548,
// src/unk_ov003_0211ec74.cpp) keeps only word 0 of its temporary in a register, which a non-integer member at 0x04
// gives. REVISIT: no enumerator's name is known.
// EVIDENCE: FrontEndMenuItemTarget: the state an item leads to. Was Unk_020d1c4c_04.
enum FrontEndMenuItemTarget { Unk_020d1c4c_04_0 };

// The copy is member by member (three words, a byte, three words, a byte, ten bytes in a loop, five words), so a
// member has a user copy constructor: as in the main module's twin MenuItem, the positions are the game's vector
// class, which has one. REVISIT: that both positions are Unk_Vec2 is not shown by the code (one is enough). The other
// members' types are from the copy's widths and the constructor's stores only.
// EVIDENCE: FrontEndMenuItem: an item of FrontEndMenuScreen's list, overlay 3's twin of MenuItem (the menus'
//   makeItems push_back it: "QuickRaceButton" leading to 0x5b, ...). Was Unk_020d1c4c.
struct FrontEndMenuItem {
    u32 unk_00;  // the text (0x021111e0: the name's text through textTable)
    FrontEndMenuItemTarget unk_04;  // what the item leads to
    u32 unk_08;
    u8 unk_0C;
    s32 unk_10;  // an index into savedTracks's records (src/unk_020c5d20.cpp)
    s32 unk_14;
    u32 unk_18;
    u8 unk_1C;
    u8 unk_1D[10];
    Unk_Vec2 unk_28;  // the item's text's place (src/unk_ov003_02117fd0.cpp)
    u32 unk_30;       // a sprite's number (src/unk_ov003_02100c3c.cpp)
    Unk_Vec2 unk_34;  // and its place

    // 0x021111e0 (overlay 3, Thumb): unk_14, unk_1C and unk_28..unk_38 are set to 0.
    FrontEndMenuItem(const char* name, u32 a, u32 b, u32 c, u8 d, s32 e);
    // 0x021111b4 (overlay 3, Thumb): as above with name stored as it is (the profile select's profile names).
    // REVISIT: the overload's parameter type (char*) is a stand-in.
    FrontEndMenuItem(char* name, u32 a, u32 b, u32 c, u8 d, s32 e);
};

#endif
