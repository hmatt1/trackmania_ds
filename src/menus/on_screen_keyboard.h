// OnScreenKeyboard (0x150 bytes, a MenuNode): the name entry screens' keyboard. src/menus/on_screen_keyboard.cpp has its
// functions and says what it is; uiSpriteTable's makeKeyboard (src/menus/ui_sprite_table.cpp) makes it.
#ifndef ON_SCREEN_KEYBOARD_H
#define ON_SCREEN_KEYBOARD_H

#include <nitro/types.h>

#include "menus/ui_nodes.h"

// EVIDENCE: 41 keys laid out from "0123456789QWERTYUIOP..." or "...AZERTYUIOP..." by language (keyLayoutsByLanguage), a
//   third layout of accented letters; makeKeyboard makes it (callers: the name entry screens src/menus/file_name_entry_screen.cpp,
//   src/menus/share_name_entry_screen.cpp, src/overlay3/name_entry.cpp). Was Unk_020aca90.
struct OnScreenKeyboard : MenuNode {
    Ptr<TextNode> keyTexts[41];  // EVIDENCE: each key's character text (set from layout). Was unk_94.
    Ptr<TextNode> accentKeyText;  // EVIDENCE: the text on key 0x101: "A 1" on the accented layout, else an accented one. Was unk_138.
    Ptr<MenuNode> spaceKey;  // EVIDENCE: the button of id 0x100 (the name screens type a space for it); keyboardSetLocked gives it the error sound. Was unk_13C.
    Ptr<MenuNode> pressMarker;  // EVIDENCE: the entry node KeyboardKey::activate moves onto the key pressed and shows. Was unk_140.
    const u8* layout;  // EVIDENCE: the 41 characters of the keys (by language, or the accented ones). Was unk_144.
    u8 built;  // EVIDENCE: set at the end of buildKeys; setLanguage sets the keys' texts only then. Was unk_148.
    s32 markerFrames;  // EVIDENCE: frames left before update hides pressMarker (10 from activate). Was unk_14C.

    OnScreenKeyboard();
    virtual ~OnScreenKeyboard();
    virtual s32 update();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
    void buildKeys(s32 language);
    // REVISIT: a stand-in of the name entry screens (src/menus/file_name_entry_screen.cpp, src/menus/share_name_entry_screen.cpp,
    //   src/overlay3/name_entry.cpp): their setLanguage calls go through it (with textTableLanguageArg, src/menus/text_table.h);
    //   called directly the code differs. Its real form is not known.
    void func_vf6(s32 language) { setLanguage(language); }
};

// The keyboard's C functions (the name entry screens', the lobby's and the track receiving screen's).
extern "C" {
u8 keyboardGetChar(OnScreenKeyboard* self, s32 key);
void keyboardFilterText(char* text);
void keyboardSetLocked(OnScreenKeyboard* self, int keyboardLocked_);
}

#endif
