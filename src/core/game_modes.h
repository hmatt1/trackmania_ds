// GameMode: the interface of GameModes's objects (src/core/game_modes.cpp holds one per mode: 0 FrontEndMode,
// src/core/front_end_mode.cpp; 1 InGameMode, src/core/in_game_mode.cpp; 2 EditorMode, src/core/game_mode_2.cpp). Its vtable
// 0x020e13dc and destructor copies are src/core/in_game_mode.cpp's object's, the first in link order. No
// instruction-mode pragmas: include it inside a code32 block (the destructor's copies are ARM code).
#ifndef UNK_02091D48_H
#define UNK_02091D48_H

#include <nitro/types.h>

// EVIDENCE: what GameModes holds: one per mode, by number (0 FrontEndMode, 1 InGameMode, 2 EditorMode);
//   ModeSwitchState enters one and leaves another. Was Unk_02091eb0_Elem.
// EVIDENCE (slots): enter is what enterMode calls (each mode loads its overlay, singletons and sounds there), leave
//   what leaveMode calls (each deletes them). Were vf0, vf1.
struct GameMode {
    // EVIDENCE: the mode's number in GameModes::modes, which picks it by that number (FrontEndMode 0, InGameMode 1,
    //   EditorMode's 2; each constructor passes its own). Nothing reads it. Was unk_04.
    u32 index;

    GameMode(u32 index_) : index(index_) {}
    virtual void enter() = 0;
    virtual void leave() = 0;
    virtual ~GameMode() {}
};

#endif
