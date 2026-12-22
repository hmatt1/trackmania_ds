// DRAFT (13 of 14 functions match; see docs/2026-12-07_object_020d2f14_notes.md). 0x020d2f14..0x020d37b0 (.text), 0x020e5354..0x020e5444 (.data),
// 0x020ffdcc..0x020ffdd4 (.bss; its range in delinks.txt runs on to the section's end 0x020ffde0, the linker script's
// ALIGN(32), which dsd wants inside the last unit), __sinit 0x020d4374: one translation unit, Thumb code.
//
// ShareNameEntryScreen, the name entry screen: one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x4a),
// derived from overlay 3's FrontEndScreen (src/overlay3/front_end_menu_item.h). It keeps the name typed (nameBuf, at most
// maxChars characters, the cursor typed; the rest shows '_') and a copy of it from before (oldName); its vf8 adds the
// title "NetShareEntryTitle", the keyboard (keyboard, from uiSpriteTable) and the name's text (nameNode); its vf7 handles
// a key: 0x100 a space, 0x101 the keyboard's toggleAccents, 0x102 back, 1000 enter (checkName: the name is not empty, not
// only spaces and no record of savedTracks has it, else it shows "NameEntryDuplicateErrorTitle"), others a character
// from the keyboard. vf5 trims the spaces of the name. The static functions read the screen's flag (rejected) and name
// and set the name. The functions are in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "ref_counted.h"
#include "save_tables.h"
#include "state_machine.h"
#include "graphics_manager.h"
#include "menus/text_table.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the keyboard node uiSpriteTable's makeKeyboard makes; only the two virtual functions called here are known.
struct OnScreenKeyboard : MenuNode {
    virtual ~OnScreenKeyboard();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
    // REVISIT: a non-virtual wrapper; with textTableLanguageArg() it gives the ROM's order of vf8's loads.
    void func_vf6(s32 language) { setLanguage(language); }
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

int compareStrings(const char* a, const char* b);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
OnScreenKeyboard* makeKeyboard(UiSpriteTable* self, int language);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(MenuNode* text);
// REVISIT: the keyboard's functions (0x020b06f4, 0x020b07c0; 0x020cb6e4 makes its node, ARM)
void keyboardSetLocked(OnScreenKeyboard* self, int keyboardLocked_);
char keyboardGetChar(OnScreenKeyboard* self, s32 key);

// the message box (overlay 3, Thumb)
void messageScreenSetLine2ByName(const char* name);
void messageScreenShowLine2(int showLine2);
void messageScreenSetLine1ByName(const char* name);
void messageScreenShowLine1(int showLine1);
void messageScreenShowText(int showText);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowTitle(int showTitle);
}
// 0x020cb6e4 (ARM, src/menus/file_name_entry_screen.cpp) makes the keyboard's node.
Ptr<MenuNode> keyboardNodePtr(OnScreenKeyboard* keyboard);

// ---- the unit ----

// The place of the name being entered (vf8), built by the file's __sinit (0x020d4374).
// EVIDENCE: ShareNameEntryScreen's nameNode (the name typed). Was data_020ffdcc.
static FxVec2 shareNameEntryTextPos(0x80000, 0x92000);

#include <nitro/code32.h>
#include "overlay3/front_end_menu_item.h"

// EVIDENCE: the name entry of a received track (state 0x4a, "NetShareEntryTitle", "FrontEnd/Screen/NameEntryTopBG"):
//   ReceiveTrackScreen sets the track's name (setEnteredName) and comes here when a saved track already has it;
//   enter is refused while a saved track has the name typed ("NameEntryDuplicateErrorTitle"). Was Unk_020d3744.
struct ShareNameEntryScreen : FrontEndScreen {
    Ptr<TextNode> nameNode;  // EVIDENCE: the text node showing nameBuf (setText after each key). Was unk_58.
    s32 returnState;  // EVIDENCE: the state the screen came from (enter's arg), gone back to when the name is accepted. Was unk_5C.
    s32 savedDisplayMode;  // EVIDENCE: graphicsManager_->getDisplayMode() at enter, given back to setDisplayMode in leave (-1 after). Was unk_60.
    u8 nameBuf[11];  // EVIDENCE: the name typed ('_' for the free places; setEnteredName/getEnteredName). Was unk_64.
    u8 oldName[11];  // EVIDENCE: nameBuf copied when the menus are made. Was unk_6F.
    s32 typed;  // EVIDENCE: the characters typed (the key 0x102 takes one off). Was unk_7C.
    s32 maxChars;  // EVIDENCE: the most characters (10); the keyboard is locked at it. Was unk_80.
    u8 rejected;  // EVIDENCE: set when checkName refuses a duplicate name, cleared when one is accepted. Was unk_84.
    u8 storeName;  // EVIDENCE: set to 1 when the typed name is accepted, cleared to 0 on a duplicate name. Was unk_85.
    Ptr<OnScreenKeyboard> keyboard;  // EVIDENCE: the OnScreenKeyboard node typed with. Was unk_88.

    ShareNameEntryScreen();
    virtual ~ShareNameEntryScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL checkName();
    static BOOL isNameFree(const char* name);
    static u8 wasNameRejected();
    static char* getEnteredName();
    static void setEnteredName(const char* name);
};

#include <nitro/codereset.h>

ShareNameEntryScreen::ShareNameEntryScreen()
    : FrontEndScreen(0x4a), returnState(152), savedDisplayMode(-1), typed(0), maxChars(10), rejected(0), storeName(0),
      keyboard((OnScreenKeyboard*)0) {
    for (u32 i = 0; i < 11; i++) {
        nameBuf[i] = oldName[i] = 0;
    }
}

ShareNameEntryScreen::~ShareNameEntryScreen() {
    keyboard = (OnScreenKeyboard*)0;
}

void ShareNameEntryScreen::enter(int prevState) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    graphicsManager_->setDisplayMode(4);
    s32 old = prevScreen;
    FrontEndScreen::enter(prevState);
    returnState = prevState;
    if (prevState == 150) {
        prevScreen = old;
        returnState = old;
    }
}

void ShareNameEntryScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    UiFactory* uiFactory_ = uiFactory;
    copyString((char*)oldName, (char*)nameBuf);
    u32 len = stringLength((char*)nameBuf);
    for (u32 i = len; i < maxChars; i++) {
        nameBuf[i] = '_';
    }
    nameBuf[maxChars] = 0;
    typed = len;
    BOOL one = FALSE;
    if (maxChars == 1) {
        one = TRUE;
    }
    if (!one) {
        Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "NetShareEntryTitle");
        titleMenu_.ptr->addNode(toNodePtr(title.get()));
    }
    keyboard = makeKeyboard(uiSpriteTable, 0);
    keyboard->func_vf6(textTableLanguageArg());
    itemMenu_.ptr->addNode(keyboardNodePtr(keyboard.ptr));
    nameNode = makeText(uiFactory_, (char*)nameBuf, shareNameEntryTextPos.x, shareNameEntryTextPos.y, 2, 1, 0, 0xfc000);
    if (!one) {
        titleMenu_.ptr->addNode(toNodePtr(nameNode.ptr));
    }
    if (!one) {
        itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 23));
    }
}

void ShareNameEntryScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1000:
        nameBuf[typed] = 0;
        if (checkName()) {
            goTo(returnState, 2, 0, 0, 1);
            rejected = 0;
            storeName = 1;
        }
        return;
    case -1:
        return;
    case 0x101:
        keyboard.ptr->toggleAccents();
        return;
    case 0x102:
        if (typed == maxChars) {
            keyboardSetLocked(keyboard.ptr, 0);
            typed--;
            nameBuf[typed] = '_';
        } else if (typed > 0) {
            typed--;
            nameBuf[typed] = '_';
        }
        nameNode.ptr->setText((char*)nameBuf);
        return;
    case 0x100:
        if (typed < maxChars) {
            nameBuf[typed] = ' ';
            nameNode.ptr->setText((char*)nameBuf);
            typed++;
            if (typed == maxChars) {
                keyboardSetLocked(keyboard.ptr, 1);
            }
        }
        return;
    default:
        if (keyboardGetChar(keyboard.ptr, key) != ' ' && typed < maxChars) {
            nameBuf[typed] = keyboardGetChar(keyboard.ptr, key);
            typed++;
            nameNode.ptr->setText((char*)nameBuf);
            if (typed == maxChars) {
                keyboardSetLocked(keyboard.ptr, 1);
            }
            if (maxChars == 1) {
                nameBuf[typed] = 0;
                goTo(returnState, 2, 0, 0, 1);
                rejected = 0;
            }
        }
        return;
    }
}

const char* ShareNameEntryScreen::topScreenBackground() {
    return "FrontEnd/Screen/NameEntryTopBG";
}

const char* ShareNameEntryScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/NameEntryBottomBG";
}

void ShareNameEntryScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    nameNode = (TextNode*)0;
    maxChars = 10;
    keyboard = (OnScreenKeyboard*)0;
    if (rejected == 0) {
        u32 i;
        u32 n = typed;
        for (i = 0; i < n; i++) {
            if (nameBuf[i] != ' ') {
                break;
            }
        }
        if (i == n) {
            for (i = 0; i < 11; i++) {
                nameBuf[i] = 0;
            }
        } else {
            memmove(nameBuf, nameBuf + i, 11 - i);
            int j;
            for (j = n - 1; j >= 0; j--) {
                if (nameBuf[j] != ' ') {
                    break;
                }
            }
            for (i = j + 1; i < 11; i++) {
                nameBuf[i] = 0;
            }
        }
    }
    graphicsManager->setDisplayMode(savedDisplayMode);
    savedDisplayMode = -1;
}

// EVIDENCE: copies a name into nameBuf of the state 0x4a object; ReceiveTrackScreen passes the received track's.
//   Was func_020d3090.
void ShareNameEntryScreen::setEnteredName(const char* name) {
    copyString((char*)((ShareNameEntryScreen*)stateMachine->getState(0x4a))->nameBuf, name);
}

// EVIDENCE: nameBuf of the state 0x4a object; ReceiveTrackScreen writes it into the track (setPackedTrackName). Was
//   func_020d3078.
char* ShareNameEntryScreen::getEnteredName() {
    return (char*)((ShareNameEntryScreen*)stateMachine->getState(0x4a))->nameBuf;
}

// EVIDENCE: rejected of the state 0x4a object; ReceiveTrackScreen saves the track only when it is clear. Was
//   func_020d305c.
u8 ShareNameEntryScreen::wasNameRejected() {
    return ((ShareNameEntryScreen*)stateMachine->getState(0x4a))->rejected;
}

// EVIDENCE: TRUE when no saved track (SavedTracks::getInfo) has the name. Was func_020d300c.
BOOL ShareNameEntryScreen::isNameFree(const char* name) {
    TrackInfo rec;
    SavedTracks* savedTracks_ = savedTracks;
    for (int i = 0; i < savedTracks_->savedCount(); i++) {
        savedTracks_->getInfo(i, &rec);
        if (compareStrings(name, rec.trackName) == 0) {
            return FALSE;
        }
    }
    return TRUE;
}

// EVIDENCE: the name typed is accepted when not empty, not only spaces and free (isNameFree), else the duplicate
//   message ("NameEntryDuplicateErrorTitle") and rejected. Was func_020d2f14.
BOOL ShareNameEntryScreen::checkName() {
    if (stringLength((char*)nameBuf) == 0) {
        return FALSE;
    }
    BOOL any = FALSE;
    for (u32 i = 0; i < stringLength((char*)nameBuf); i++) {
        if (nameBuf[i] != ' ') {
            any = TRUE;
            break;
        }
    }
    if (!any) {
        return FALSE;
    }
    if (!isNameFree((char*)nameBuf)) {
        messageScreenSetTitleByName("NameEntryDuplicateErrorTitle");
        messageScreenSetLine1ByName("NameEntryDuplicateErrorMsg1");
        messageScreenSetLine2ByName("NameEntryDuplicateErrorMsg2");
        messageScreenShowTitle(1);
        messageScreenShowText(0);
        messageScreenShowLine1(1);
        messageScreenShowLine2(1);
        rejected = 1;
        storeName = 0;
        stateMachine->setNextState(150);
        return FALSE;
    }
    return TRUE;
}

