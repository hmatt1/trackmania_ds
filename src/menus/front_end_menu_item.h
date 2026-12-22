// FrontEndMenuItem: the item of overlay 3's menu screens (0x3c bytes), what FrontEndMenuScreen::makeItems pushes into the
// screen's item vector (unk_64). std::vector<FrontEndMenuItem>::push_back and its copies are in the main module
// (src/menus/front_end_menu_item_vector_copies.cpp, 0x020d1bdc..; overlay 3 calls them from 67 places); its constructor is overlay 3's
// 0x021111e0. The type is named after the allocator's construct (0x020d1c4c), the copy.
// No instruction-mode pragmas: the including file chooses.
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_020D1C4C_H
#define UNK_020D1C4C_H

#include <nitro/types.h>
#include <vector>

#include "vec2.h"

// What an item leads to (the constructor's second value: the main menu's 0x5c, 0x67, ...). An enumeration, as the
// main module's twin MenuItemTarget (src/menus/menu_screen.h): overlay 3's std::swap of two items (0x02120548,
// src/overlay3/saved_tracks_list.cpp) keeps only word 0 of its temporary in a register, which a non-integer member at 0x04
// gives. REVISIT: no enumerator's name is known.
// EVIDENCE: FrontEndMenuItemTarget: the state an item leads to. Was Unk_020d1c4c_04.
enum FrontEndMenuItemTarget { FrontEndMenuItemTarget_None = 0 };

// The copy is member by member (three words, a byte, three words, a byte, ten bytes in a loop, five words), so a
// member has a user copy constructor: as in the main module's twin MenuItem, the positions are the game's vector
// class, which has one. REVISIT: that both positions are FxVec2 is not shown by the code (one is enough). The other
// members' types are from the copy's widths and the constructor's stores only.
// EVIDENCE: FrontEndMenuItem: an item of FrontEndMenuScreen's list, overlay 3's twin of MenuItem (the menus'
//   makeItems push_back it: "QuickRaceButton" leading to 0x5b, ...). Was Unk_020d1c4c.
struct FrontEndMenuItem {
    u32 text;  // EVIDENCE: the name's text (0x021111e0, through textTable), makeItemNode's text. Was unk_00.
    FrontEndMenuItemTarget target;  // EVIDENCE: the state goTo goes to on confirm (152, 149: none). Was unk_04.
    u32 fade;  // EVIDENCE: goTo's fade on confirm (2 to white, 1 to black), as MenuItem::fade. Was unk_08.
    u8 changesMode;  // EVIDENCE: goTo's how is 1 (switchMode) when set, as MenuItem::changesMode. Was unk_0C.
    // EVIDENCE: the index of what the item stands for: a savedTracks record (src/menus/load_challenge_screen.cpp, src/overlay3/saved_tracks_list.cpp),
    //   a shop entry (src/overlay3/shop_lists_base.cpp: item i), the constructor's e; as MenuItem::entryIndex. Was unk_10.
    s32 entryIndex;
    // NOTE: per screen: the saved-track lists' kind (bits 0..1) and 1 << environment (bits 2..4); the shop's id
    //   (setItem's second argument); cf7e8 reads it >> 3.
    s32 unk_14;
    u32 sprite2;  // EVIDENCE: a sprite entry addItemSprites adds at frontEndItemSprite2Pos (0: none). Was unk_18.
    u8 hasExtraText;  // EVIDENCE: addItemSprites adds extraText when set, as MenuItem's. Was unk_1C.
    u8 extraText[10];  // EVIDENCE: that text. Was unk_1D.
    FxVec2 extraTextPos;  // EVIDENCE: where addItemSprites puts extraText. Was unk_28.
    u32 sprite;       // EVIDENCE: a sprite entry addItemSprites adds (0: none). Was unk_30.
    FxVec2 spritePos;  // EVIDENCE: and its place. Was unk_34.

    // 0x021111e0 (overlay 3, Thumb): unk_14, hasExtraText and extraTextPos..spritePos are set to 0.
    FrontEndMenuItem(const char* name, u32 target_, u32 fade_, u32 sprite2_, u8 changesMode_, s32 entryIndex_);
    // 0x021111b4 (overlay 3, Thumb): as above with name stored as it is (the profile select's profile names).
    // REVISIT: the overload's parameter type (char*) is a stand-in.
    FrontEndMenuItem(char* name, u32 target_, u32 fade_, u32 sprite2_, u8 changesMode_, s32 entryIndex_);
};

#endif
