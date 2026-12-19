// Main module's menu screen classes (vtable 0x020e3124 and 0x020e42b0).
// These are separate from overlay 3's FrontEndScreen hierarchy.
// This header declares only the virtual functions that differ from the base's vtable,
// matching the original state_machine_states.cpp declarations.
// Full class definitions with data members are in menu_screen.cpp.

#ifndef MENU_SCREEN_H
#define MENU_SCREEN_H

#include <nitro/types.h>

#include "game_state.h"

// constructor 0x020bb914; vtable 0x020e3124
// EVIDENCE: MenuScreen: the base of the main module's menu screens (title, pause, etc.):
//   two menus (titleMenu, itemMenu) made in makeMenus, filled by makeItemNodes; the
//   cross-fader (backgroundFader), the palette cycle (menuCyclePalette), the A/B buttons.
//   Slots (was vf2..vf6): load vf2, enter vf3, update vf4, leave vf5, unload vf6.
//   Was Unk_020bb914.
struct MenuScreen : GameState {
    virtual void load(u32 flags);
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void unload(u32 flags);
};

// constructor 0x020c846c; vtable 0x020e42b0
// EVIDENCE: SavedTrackScreen: the main module's saved track screens (load/save/ghost select):
//   adds a file-name entry field (nameEntry), a scroll offset (scrollOffset) and the track list
//   (trackEntries). Was Unk_020c846c.
struct SavedTrackScreen : MenuScreen {
    virtual void enter(int prevState);
    virtual void leave(int nextState);
};

#endif // MENU_SCREEN_H