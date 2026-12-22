// Draft of src/menus/file_name_entry_screen.cpp (0x020caeec..0x020cb8b8, .data 0x020e46b4..0x020e47ac): FileNameEntryScreen. All 18
// functions match except vf26 (0x020cb3ec), 6 differing rows; see docs/2026-12-07_object_020caeec_notes.md.

// 0x020caeec..0x020cb8b8 (.text), 0x020e46b4..0x020e47ac (.data), 0x020ffd98..0x020ffda0 (.bss), __sinit 0x020d4304:
// one translation unit, Thumb code except for the
// class's inline functions (ARM: the class is defined between nitro/code32.h and nitro/codereset.h) and a copy of the
// counted pointers' conversion (0x020cb6e4, also ARM).
//
// FileNameEntryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x74), derived from
// MenuScreen (src/menus/menu_screen.h): the entry of a name (nameBuf, at most maxChars characters; typed the number typed)
// with a keyboard node (keyboard) of uiSpriteTable's. vf26 keeps the name as it was (oldName) and makes the text node
// (nameNode) that shows it, vf25 types the keyboard's keys into it (0x100 a space, 0x102 deletes, 1000 accepts it if
// vf9 does, 1001 puts the old name back), vf9 refuses a name of spaces only or one a saved entry (savedTracks's)
// already has, and vf5 trims the spaces. Unlike the other classes, its destructors are not inline (Thumb, after its
// other functions). The copies of its inline functions come first (vf15, vf19..vf22), then its functions in the
// reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "menus/menu_screen.h"
#include "state_machine.h"
#include "save_tables.h"
#include "race_setup.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;

// The keyboard node (from makeKeyboard): keyboardGetChar gives a key's character, keyboardSetLocked locks it (when the
// name is full); vf6 is given the language.
struct OnScreenKeyboard : MenuNode {
    virtual ~OnScreenKeyboard();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
    // REVISIT: a non-virtual wrapper; with textTableLanguageArg() it gives the ROM's order of vf26's loads.
    void func_vf6(s32 lang) { setLanguage(lang); }
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
OnScreenKeyboard* makeKeyboard(UiSpriteTable* self, int language);
void keyboardSetLocked(OnScreenKeyboard* self, BOOL lock);
char keyboardGetChar(OnScreenKeyboard* self, s32 key);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
int compareStrings(const char* a, const char* b);
}

// ---- the unit ----

// The place of the name being entered (vf26), built by the file's __sinit (0x020d4304).
// EVIDENCE: FileNameEntryScreen's name text (the name typed). Was data_020ffd98.
static FxVec2 fileNameEntryTextPos(0x80000, 0x92000);

#include <nitro/code32.h>


// EVIDENCE: the name entry of a saved track (state 0x74, "FileNameEntryTitle", "Editor/screen/NameEntryBottomBG"): an
//   OnScreenKeyboard types up to 10 characters; the save screen (src/menus/save_track_screen.cpp) sets the old name with setName
//   and hands getName to editorUiSetTrackName. Was Unk_020cb834.
struct FileNameEntryScreen : MenuScreen {
    Ptr<TextNode> nameNode;  // EVIDENCE: the text node showing nameBuf (setText after each key). Was unk_B4.
    s32 unk_B8;
    s32 unk_BC;
    u8 nameBuf[11];  // EVIDENCE: the name typed ('_' for the free places; setName/getName). Was unk_C0.
    u8 oldName[11];  // EVIDENCE: nameBuf copied when the screen opens, put back on cancel. Was unk_CB.
    s32 typed;       // EVIDENCE: the characters typed (the key 0x102 takes one off). Was unk_D8.
    s32 maxChars;       // EVIDENCE: the most characters (10); the keyboard is locked at it. Was unk_DC.
    u8 cancelled;  // EVIDENCE: set when the entry is left with key 1001 (the old name put back), clear on accept. Was unk_E0.
    u8 allowOldName;  // EVIDENCE: while set, the old name is accepted though a saved track has it (onItemChosen). Was unk_E1.
    Ptr<OnScreenKeyboard> keyboard;  // EVIDENCE: the OnScreenKeyboard node typed with. Was unk_E4.

    FileNameEntryScreen();
    virtual ~FileNameEntryScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual BOOL onItemChosen(u32 itemIndex);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_) {}
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "Editor/screen/NameEntryBottomBG"; }
    virtual const char* bottomScreenPalette() { return "Editor/screen/Help_All"; }
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);

    static u8 wasNameCancelled();
    static char* getName();
    static void setAllowOldName(u8 allowOldName_);
    static void setName(const char* name);
};

#include <nitro/codereset.h>

Ptr<MenuNode> keyboardNodePtr(OnScreenKeyboard* keyboard);

// Was func_020cb834_get: FileNameEntryScreen::FileNameEntryScreen's accessor — the state-0x74 screen cast to FileNameEntryScreen.
inline FileNameEntryScreen* FileNameEntryScreen_get() {
    return (FileNameEntryScreen*)stateMachine->getState(0x74);
}

FileNameEntryScreen::FileNameEntryScreen()
    : MenuScreen(0x74), unk_B8(0x98), unk_BC(-1), typed(0), maxChars(10), cancelled(0), allowOldName(0),
      keyboard((OnScreenKeyboard*)0) {
    for (u32 i = 0; i < 11; i++) {
        nameBuf[i] = oldName[i] = 0;
    }
    fadeInAllPlanes = 1;
}

FileNameEntryScreen::~FileNameEntryScreen() {
    keyboard = (OnScreenKeyboard*)0;
}

void FileNameEntryScreen::enter(int prevState) {
    MenuScreen::enter(prevState);
}

#include <nitro/code32.h>
// REVISIT: 0x020cb6e4, the counted pointer to a node from the keyboard's: the ARM copy of what 0x0208f868 is in
// Thumb (PtrFrom in src/menus/ui_nodes.h). Its real form and owner are not known; src/menus/share_name_entry_screen.cpp calls it.
// EVIDENCE: Ptr<MenuNode>(keyboard) for the OnScreenKeyboard, as toNodePtr; the name entry screens add it with it.
//   Was func_020cb6e4.
Ptr<MenuNode> keyboardNodePtr(OnScreenKeyboard* keyboard) {
    return Ptr<MenuNode>(keyboard);
}
#include <nitro/codereset.h>

void FileNameEntryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    OnScreenKeyboard* keys;
    TextNode* text;
    UiFactory* uiFactory_ = uiFactory;
    UiSpriteTable* uiSpriteTable_ = uiSpriteTable;
    copyString((char*)oldName, (char*)nameBuf);
    u32 len = stringLength((char*)nameBuf);
    for (u32 i = len; i < maxChars; i++) {
        nameBuf[i] = '_';
    }
    nameBuf[maxChars] = 0;
    typed = len;
    BOOL single = FALSE;
    if (maxChars == 1) {
        single = TRUE;
    }
    if (!single) {
        titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "FileNameEntryTitle"));
    }
    keys = makeKeyboard(uiSpriteTable, 0);
    keyboard = keys;
    keyboard->func_vf6(textTableLanguageArg());
    itemMenu_.ptr->addNode(keyboardNodePtr(keyboard.ptr));
    text = makeText(uiFactory_, (char*)nameBuf, fileNameEntryTextPos.x, fileNameEntryTextPos.y, 2, 1, 0, 0xfc000);
    nameNode = text;
    if (!single) {
        titleMenu_.ptr->addNode(toNodePtr(nameNode.ptr));
    }
    if (!single) {
        // REVISIT: a switch for the ROM's two tests (an if with || gives a range test).
        switch (raceSetup->mode) {
        case 6:
        case 7:
            itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 23));
            break;
        default:
            itemMenu_.ptr->addNode(makeAButton(uiSpriteTable_, 140));
            break;
        }
    }
    switch (raceSetup->mode) {
    case 6:
    case 7:
        itemMenu_.ptr->addNode(makeBButton(uiSpriteTable_, 25));
        break;
    default:
        itemMenu_.ptr->addNode(makeBButton(uiSpriteTable_, 141));
        break;
    }
}

void FileNameEntryScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 menuResult = getItemMenu().ptr->update();
    switch (menuResult) {
    case -1:
        break;
    case 1000:
        nameBuf[typed] = 0;
        if (onItemChosen(0)) {
            goTo(prevScreen, 2, 0, 0, 1);
            cancelled = 0;
        }
        break;
    case 1001:
        copyString((char*)nameBuf, (char*)oldName);
        goTo(prevScreen, 2, 0, 0, 1);
        cancelled = 1;
        break;
    case 0x101:
        keyboard->toggleAccents();
        break;
    case 0x102:
        if (typed == maxChars) {
            keyboardSetLocked(keyboard.ptr, FALSE);
            typed--;
            nameBuf[typed] = '_';
        } else if (typed > 0) {
            typed--;
            nameBuf[typed] = '_';
        }
        nameNode->setText((char*)nameBuf);
        break;
    case 0x100:
        if (typed < maxChars) {
            nameBuf[typed] = ' ';
            nameNode->setText((char*)nameBuf);
            typed++;
            if (typed == maxChars) {
                keyboardSetLocked(keyboard.ptr, TRUE);
            }
        }
        break;
    default:
        if (keyboardGetChar(keyboard.ptr, menuResult) != ' ' && typed < maxChars) {
            nameBuf[typed] = keyboardGetChar(keyboard.ptr, menuResult);
            typed++;
            nameNode->setText((char*)nameBuf);
            if (typed == maxChars) {
                keyboardSetLocked(keyboard.ptr, TRUE);
            }
            if (maxChars == 1) {
                nameBuf[typed] = 0;
                goTo(prevScreen, 2, 0, 0, 1);
                cancelled = 0;
            }
        }
        break;
    }
}

void FileNameEntryScreen::leave(int nextState) {
    MenuScreen::leave(nextState);
    unk_B8 = 0x98;
    nameNode = (TextNode*)0;
    maxChars = 10;
    keyboard = (OnScreenKeyboard*)0;
    allowOldName = 0;
    if (cancelled == 0) {
        u32 i;
        s32 n = typed;
        for (i = 0; i < n; i++) {
            if (nameBuf[i] != ' ') {
                break;
            }
        }
        if (i == n) {
            for (u32 j = 0; j < 11; j++) {
                nameBuf[j] = 0;
            }
            return;
        }
        memmove(nameBuf, nameBuf + i, 11 - i);
        int k;
        for (k = n - 1; k >= 0; k--) {
            if (nameBuf[k] != ' ') {
                break;
            }
        }
        for (u32 j = k + 1; j < 11; j++) {
            nameBuf[j] = 0;
        }
    }
}

BOOL FileNameEntryScreen::onItemChosen(u32 itemIndex) {
    if (stringLength((char*)nameBuf) == 0) {
        return FALSE;
    }
    BOOL found = FALSE;
    for (u32 j = 0; j < stringLength((char*)nameBuf); j++) {
        if (nameBuf[j] != ' ') {
            found = TRUE;
            break;
        }
    }
    if (!found) {
        return FALSE;
    }
    if (!allowOldName || compareStrings((char*)nameBuf, (char*)oldName) != 0) {
        TrackInfo info;
        SavedTracks* savedTracks_ = savedTracks;
        for (int k = 0; k < savedTracks_->savedCount(); k++) {
            savedTracks_->getInfo(k, &info);
            if (compareStrings((char*)nameBuf, info.trackName) == 0) {
                goTo(0x75, 2, 0, 0, 1);
                return FALSE;
            }
        }
    }
    return TRUE;
}

// EVIDENCE: copies a name into nameBuf of the state 0x74 object; the save screen passes the track's. Was func_020caf6c.
void FileNameEntryScreen::setName(const char* name) {
    copyString((char*)FileNameEntryScreen_get()->nameBuf, name);
}

// EVIDENCE: sets allowOldName of the state 0x74 object; SaveTrackScreen sets it (with that entry's name as the old
//   one) when the query 0x51 answers 1 for a saved entry. Was func_020caf54.
void FileNameEntryScreen::setAllowOldName(u8 allowOldName_) {
    FileNameEntryScreen_get()->allowOldName = allowOldName_;
}

// EVIDENCE: nameBuf of the state 0x74 object, the name typed; the save screen gives it to editorUiSetTrackName. Was
//   func_020caf3c.
char* FileNameEntryScreen::getName() {
    return (char*)FileNameEntryScreen_get()->nameBuf;
}

// EVIDENCE: cancelled of the state 0x74 object; SaveTrackScreen saves only when it is clear. Was func_020caf20.
u8 FileNameEntryScreen::wasNameCancelled() {
    return FileNameEntryScreen_get()->cancelled;
}

