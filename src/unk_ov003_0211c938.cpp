// Overlay 3, 0x0211c938..0x0211d3f4 (.text), 0x02121b44..0x02121b5c (.init), 0x02121c40..0x02121c44 (.ctor),
// 0x021266bc..0x021268a4 (.data), 0x02126e90..0x02126e98 (.bss): one translation unit, Thumb.
//
// The name entry: NameEntryScreen (index 8), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h), the
// overlay's twin of the editor's src/unk_020caeec.cpp. nameBuf is the name (at most maxChars characters, typed typed)
// with a keyboard node (keyboard) of uiSpriteTable's; vf8 keeps the name as it was (oldName) and makes the text node
// (nameNode) that shows it; vf7 types the keys into it (0x100 a space, 0x102 deletes, 0x101 the keyboard's toggleAccents, 1000
// accepts it if checkName does, 1001 puts the old name back); checkName refuses a name of spaces, unlocks
// the cheat a name is (findCheat: tracks, blocks, skins, coppers, two messages) and refuses a name another
// profile has, through the message screen (0x96); leave trims the spaces and stores the name in the current profile.
// The functions come in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211c938_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_0208a960.h"
#include "unk_02042aa4.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"
#include "unk_02046e5c.h"
#include "unk_020f35d0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;

// The keyboard node (from makeKeyboard), as src/unk_020caeec.cpp has it.
struct OnScreenKeyboard : MenuNode {
    virtual ~OnScreenKeyboard();
    virtual void setLanguage(s32 language);
    virtual void toggleAccents();
    // REVISIT: a non-virtual wrapper, as in src/unk_020caeec.cpp (the ROM's order of the loads).
    void func_vf6(s32 lang) { setLanguage(lang); }
};

#include <nitro/codereset.h>

// REVISIT: soundEffectNames's object (0x68 bytes, src/unk_0203ddb0.cpp), only the part this unit passes on.
struct SoundEffectNames {
    u8 unk_00[0x30];
    u8 unk_30[0x38];
    SoundEffectNames();
};

// A Profile (src/unk_02042600.h; saveTables's entries 3 * profile), only its name (as src/unk_ov003_02100a00.cpp has it).
// EVIDENCE: a view of Profile (name at 0x2d). Was Unk_ov003_0211c938_Profile.
struct ProfileView {
    u8 unk_00[0x2d];
    char name[11];  // See src/unk_02042600.h (Profile). Was unk_2D.
};

extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern SoundEffectNames* soundEffectNames;

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, int kind);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
OnScreenKeyboard* makeKeyboard(UiSpriteTable* self, int language);
void keyboardSetLocked(OnScreenKeyboard* self, BOOL lock);
char keyboardGetChar(OnScreenKeyboard* self, s32 key);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
int compareStrings(const char* a, const char* b);
int findCheat(Progression* self, const char* code);
void setCheat(Progression* self, int cheat);
void profileSetName(Profile* self, const char* name);
void profileSetInUse(Profile* self, u8 inUse);

// the message screen's setters (src/unk_ov003_0211b4c4.cpp)
void messageScreenSetNext(s32 next, u8 flag);
void messageScreenShowTitle(u8 showTitle);
void messageScreenSetTitleByName(const char* name);
void messageScreenSetTitle(const char* text);
void messageScreenShowText(u8 showText);
void messageScreenSetText(const char* text);
void messageScreenShowLine1(u8 showLine1);
void messageScreenSetLine1ByName(const char* name);
void messageScreenSetLine1(const char* text);
void messageScreenShowLine2(u8 showLine2);
void messageScreenSetLine2ByName(const char* name);
void messageScreenSetLine2(const char* text);
void messageScreenSetTextAlone(u8 textAlone);
}

// REVISIT: the ARM copy of the counted pointers' conversion in src/unk_020caeec.cpp.
Unk_Ptr<MenuNode> keyboardNodePtr(OnScreenKeyboard* keyboard);

// ---- the unit ----

// EVIDENCE: NameEntryScreen: screen 8, the profile menu's "ProfileNameButton": a keyboard node and the name typed,
//   checks the cheat names ("CheatUnlockMsgTracks", "CheatUnlockMsgBlocks", ...) and stores the name in the
//   profile; the twin of the editor's name entry (src/unk_020caeec.cpp). Was Unk_ov003_0211d388.
struct NameEntryScreen : FrontEndScreen {
    Unk_Ptr<TextNode> nameNode;  // EVIDENCE: the text node showing nameBuf (setText after each key). Was unk_58.
    s32 returnState;  // EVIDENCE: the screen goTo leads to once the name is accepted (enter's arg). Was unk_5C.
    s32 savedDisplayMode;  // EVIDENCE: graphicsManager->getDisplayMode() at enter, given back to setDisplayMode in leave (-1 after). Was unk_60.
    u8 nameBuf[11];   // EVIDENCE: the name typed ('_' for the free places; nameEntryScreenSetName/GetName). Was unk_64.
    u8 oldName[11];   // EVIDENCE: nameBuf copied by makeMenus, put back on 1001. Was unk_6F.
    s32 typed;        // EVIDENCE: the characters typed (the key 0x102 takes one off). Was unk_7C.
    s32 maxChars;     // EVIDENCE: the most characters (10); the keyboard is locked at it. Was unk_80.
    // EVIDENCE: set on 1001 (back) and when checkName refuses a duplicate, cleared when a name is accepted
    //   (nameEntryScreenWasCancelled). Was unk_84.
    u8 cancelled;
    u8 storeName;  // EVIDENCE: leave stores nameBuf in the current profile if set. Was unk_85.
    Unk_Ptr<OnScreenKeyboard> keyboard;  // EVIDENCE: the OnScreenKeyboard node typed with. Was unk_88.

    NameEntryScreen();
    virtual ~NameEntryScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    BOOL checkName();
};

// The text's place.
static Unk_Vec2 s_pos(FX32_CONST(128), FX32_CONST(146));

static inline NameEntryScreen* Unk_ov003_0211c938_screen() {
    return (NameEntryScreen*)stateMachine->getState(8);
}

static inline SoundEffectNames* Unk_ov003_0211c938_getInstance() {
    if (soundEffectNames == 0) {
        soundEffectNames = new SoundEffectNames();
    }
    return soundEffectNames;
}

// The current profile's name.
static inline char* Unk_ov003_0211c938_name(SaveTables* self) {
    return ((ProfileView*)self->tables[self->profile * 3].table)->name;
}

NameEntryScreen::NameEntryScreen()
    : FrontEndScreen(8), returnState(0x98), savedDisplayMode(-1), typed(0), maxChars(10), cancelled(0), storeName(0),
      keyboard((OnScreenKeyboard*)0) {
    for (u32 i = 0; i < 11; i++) {
        nameBuf[i] = oldName[i] = 0;
    }
}

NameEntryScreen::~NameEntryScreen() {
    keyboard = (OnScreenKeyboard*)0;
}

void NameEntryScreen::enter(int prevState) {
    GraphicsManagerBase* graphicsManager_ = graphicsManager;
    savedDisplayMode = graphicsManager_->getDisplayMode();
    graphicsManager_->setDisplayMode(4);
    s32 old = prevScreen;
    FrontEndScreen::enter(prevState);
    prevScreen = prevState;
    returnState = prevState;
    if (prevState == 0x96) {
        prevScreen = old;
        returnState = old;
    }
    if (prevScreen == 0x90) {
        returnState = 0x91;
    }
}

void NameEntryScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    OnScreenKeyboard* keys;
    TextNode* text;
    UiFactory* uiFactory_ = uiFactory;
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
        Unk_Ptr<MenuNode> title(makeFittedTextByName(uiSpriteTable, "NameEntryTitle"));
        titleMenu_.ptr->addNode(toNodePtr(title.ptr));
    }
    keys = makeKeyboard(uiSpriteTable, 0);
    keyboard = keys;
    keyboard->func_vf6(textTableLanguageArg());
    itemMenu_.ptr->addNode(keyboardNodePtr(keyboard.ptr));
    text = makeText(uiFactory_, (char*)nameBuf, s_pos.x, s_pos.y, 2, 1, 0, 0xfc000);
    nameNode = text;
    if (!single) {
        titleMenu_.ptr->addNode(toNodePtr(nameNode.ptr));
    }
    if (!single) {
        itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    }
    if (returnState != 2) {
        itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    }
}

void NameEntryScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 menuResult = getItemMenu().ptr->update();
    switch (menuResult) {
    case -1:
        break;
    case 1000:
        nameBuf[typed] = 0;
        storeName = 1;
        if (checkName()) {
            goTo(returnState, 2, 0, 0, 1);
            cancelled = 0;
            if (returnState == 0x3a) {
                storeName = 0;
            }
        }
        break;
    case 1001:
        copyString((char*)nameBuf, (char*)oldName);
        goTo(prevScreen, 2, 0, 0, 1);
        cancelled = 1;
        storeName = 0;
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
                goTo(returnState, 2, 0, 0, 1);
                cancelled = 0;
            }
        }
        break;
    }
}

const char* NameEntryScreen::topScreenBackground() {
    return "FrontEnd/Screen/NameEntryTopBG";
}

const char* NameEntryScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/NameEntryBottomBG";
}

void NameEntryScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
    nameNode = (TextNode*)0;
    maxChars = 10;
    keyboard = (OnScreenKeyboard*)0;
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
        } else {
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
    if (storeName) {
        SaveTables* saveTables_ = saveTables;
        profileSetName((Profile*)saveTables_->tables[saveTables_->profile * 3].table, (char*)nameBuf);
        profileSetInUse((Profile*)saveTables_->tables[saveTables_->profile * 3].table, 1);
    }
    graphicsManager->setDisplayMode(savedDisplayMode);
    savedDisplayMode = -1;
}

extern "C" {
// REVISIT: C functions (other units call them by these names); in the editor's twin they are static members.
// EVIDENCE: the name entry's (getState(8)) name before it is entered (ProfileMenuScreen hands it the profile's name,
//   HotSeatPlayersScreen a player's), the name after (HotSeatPlayersScreen stores it in the profile) and whether it
//   was cancelled (ProfileSlotMenuScreen/ProfileSelectScreen test it on return from 8). Were func_ov003_0211cbfc,
//   func_ov003_0211cbe4, func_ov003_0211cbc8.
void nameEntryScreenSetName(const char* name) {
    copyString((char*)Unk_ov003_0211c938_screen()->nameBuf, name);
}

char* nameEntryScreenGetName() {
    return (char*)Unk_ov003_0211c938_screen()->nameBuf;
}

u8 nameEntryScreenWasCancelled() {
    return Unk_ov003_0211c938_screen()->cancelled;
}
}

// EVIDENCE: checkName (as the twin ShareNameEntryScreen::checkName): FALSE for an empty name or one of spaces, a
//   cheat name (findCheat; "CheatUnlockMsg...") or a name another profile has ("NameEntryDuplicateErrorTitle");
//   updateScreen accepts the name on 1000 only when it returns TRUE. Was func_0211c938.
//   Workbench session 20261217-130435 (Profile > new profile name entry): the four codes TR4KMAN14C, BL0CKR0K3R,
//   C4RM3K4N1C, M1LL10N41R typed and entered: called from updateScreen 4 times (f8035..9983), each time findCheat and
//   setCheat (codes 1..4), the unlock line and "CheatUnlockMsgReboot", state 0x96; no profile was made (FALSE).
BOOL NameEntryScreen::checkName() {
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
    Progression* progression_ = progression;
    int cheat = findCheat(progression_, (char*)nameBuf);
    if (cheat != 0) {
        setCheat(progression_, cheat);
        AudioManager* audio = audioManager;
        audio->playSound(Unk_ov003_0211c938_getInstance()->unk_30);
        switch (cheat) {
        case 1:
            messageScreenSetLine1ByName("CheatUnlockMsgTracks");
            break;
        case 2:
            messageScreenSetLine1ByName("CheatUnlockMsgBlocks");
            break;
        case 3:
            messageScreenSetLine1ByName("CheatUnlockMsgSkins");
            break;
        case 4:
            messageScreenSetLine1ByName("CheatUnlockMsgCoppers");
            break;
        case 5:
            messageScreenSetTitle("Hi Cheryl, Andrew, William and James!");
            messageScreenSetLine1("Thanks for all your support and testing!");
            messageScreenSetLine2("I hope you enjoy the game.  Adam");
            messageScreenShowTitle(1);
            messageScreenShowText(0);
            messageScreenShowLine1(1);
            messageScreenShowLine2(1);
            messageScreenSetNext(5, 1);
            messageScreenSetTextAlone(1);
            stateMachine->setNextState(0x96);
            return FALSE;
        case 6:
            messageScreenSetTitle("Love to Alex and Chrissie");
            messageScreenSetLine1("From Bryan");
            messageScreenSetLine2("");
            messageScreenShowTitle(1);
            messageScreenShowText(0);
            messageScreenShowLine1(1);
            messageScreenShowLine2(1);
            messageScreenSetNext(5, 1);
            messageScreenSetTextAlone(1);
            stateMachine->setNextState(0x96);
            return FALSE;
        }
        messageScreenSetTitleByName("NameEntryTitle");
        messageScreenSetText((char*)nameBuf);
        messageScreenSetLine2ByName("CheatUnlockMsgReboot");
        messageScreenShowTitle(1);
        messageScreenShowText(1);
        messageScreenShowLine1(1);
        messageScreenShowLine2(1);
        messageScreenSetNext(5, 1);
        messageScreenSetTextAlone(1);
        storeName = 0;
        stateMachine->setNextState(0x96);
        return FALSE;
    }
    SaveTables* tables = saveTables;
    u8 cur = tables->profile;
    for (u8 i = 0; i < 3; i++) {
        tables->profile = i;
        if (i != cur && compareStrings((char*)nameBuf, Unk_ov003_0211c938_name(tables)) == 0) {
            messageScreenSetTitleByName("NameEntryDuplicateErrorTitle");
            messageScreenSetLine1ByName("NameEntryDuplicateErrorMsg1");
            messageScreenSetLine2ByName("NameEntryDuplicateErrorMsg2");
            messageScreenShowTitle(1);
            messageScreenShowText(0);
            messageScreenShowLine1(1);
            messageScreenShowLine2(1);
            cancelled = 1;
            storeName = 0;
            stateMachine->setNextState(0x96);
            tables->profile = cur;
            return FALSE;
        }
    }
    tables->profile = cur;
    return TRUE;
}
