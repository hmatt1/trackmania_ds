// HudMessages (src/hud/hud_messages.cpp; the race HUD's part at raceHud + 0x3c) on its own, with only what its
// layout needs: src/network/network_game.cpp shows a message with it, and src/hud/hud_parts.h's includes
// (application.h, ui_nodes.h) would change that object's data. No instruction-mode pragmas: the including file chooses.
#ifndef HUD_MESSAGES_H
#define HUD_MESSAGES_H

#include <nitro/types.h>

#include "menus/ui_ptr.h"

struct TextNode;
struct Menu;
struct RaceHud;

// Three texts (race + 0x3c); showMessage shows a text for framesLeft frames.
// EVIDENCE: showMessage(text, flag, frames) sets the first text and clears the others; update counts the frames down
//   and clears all three at 0; src/network/network_game.cpp shows "NetErrorLeft" with it for 0xb4 frames. Was Unk_020b2228.
struct HudMessages {
    u8 shown;           // EVIDENCE: set by setShown. Was unk_00.
    u8 created;         // EVIDENCE: set at the end of create. Was unk_01.
    s32 framesLeft;     // EVIDENCE: showMessage's frames; update clears the texts when it reaches 0. Was unk_04.
    u8 unk_08;          // NOTE: showMessage's flag; nothing here reads it.
    Ptr<TextNode> mainText;  // EVIDENCE: the text showMessage sets. Was unk_0C.
    // NOTE: two more texts in font 3, the second 2 pixels right and down at depth 1 (a shadow?); only cleared here.
    Ptr<TextNode> unk_10;
    Ptr<TextNode> unk_14;

    HudMessages();
    ~HudMessages();
    void showMessage(const char* text, u8 flag, s32 frames);  // EVIDENCE: see the class. Was func_020b1e1c.
    void setShown(u8 show);     // Was func_020b1e8c.
    void update(s32 frames);    // Was func_020b1eb0. NOTE: raceHudUpdate passes its frame count (r1); not read.
    void reset();               // empty. Was func_020b1efc.
    void destroy();             // empty. Was func_020b1f00.
    void create(int mode);      // Was func_020b1f04.
};

// The race object's two layers (unk_6F4, unk_6F8); defined in src/hud/hud_messages.cpp.
// EVIDENCE: they return RaceHud's topTree (0x6f4) and bottomTree (0x6f8); the parts' create(mode) adds their texts
//   to the bottom one for mode 1. Were func_020b218c, func_020b21ac.
extern "C" {
Ptr<Menu> raceHudGetTopTree(RaceHud* race);
Ptr<Menu> raceHudGetBottomTree(RaceHud* race);
}

#endif
