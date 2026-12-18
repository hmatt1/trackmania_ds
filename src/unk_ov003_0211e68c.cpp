// Overlay 3, 0x0211e68c..0x0211ec74 (.text), 0x02126b0c..0x02126c74 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The profile select: ProfileSelectScreen (index 0x90), derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h),
// which 0x02042b70 creates (src/unk_02042a10.cpp). Its vf25 makes an item per profile (addProfileItem): a profile in
// use leads to the profile menu (0x91) with its name, its medal counts and its coins on the bottom screen; a free one
// leads to the name entry (8) with "ProfileSelectNewSlot" / "ProfileSelectBlankSlot". vf8 adds the title and places
// each item's three nodes. vf24 refuses to leave on a free profile (a message, screen 0x96). leave gives the profile
// menu the profile chosen and, for the name entry, makes it current and gives the name entry the console owner's
// nickname. vf3 keeps the screen it was entered from (enteredFrom, but for 8, 0x90 and 0x91) and, back from the name
// entry with a new name, marks the profile as named and gives it the texts' language.
// The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211e68c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// The console's owner settings (src/unk_0207a998.cpp).
struct OwnerInfoBase {
    virtual void vf0();
    virtual void vf1();
    virtual u32 getLanguage() = 0;
    virtual void setLanguage(u32 language) = 0;
    virtual u16* getNickname() = 0;
    virtual u8* getNicknameChars() = 0;
};

// The profile menu (src/unk_ov003_0211e1fc.cpp): only the function this unit calls (gives it the profile).
// REVISIT: a one-member stand-in of the class.
struct ProfileSlotMenuScreen {
    static void setSlot(u8 profile);
};

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;
extern OwnerInfoBase* ownerInfo;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void saveScreenStart(int a, int b, int c, int d);
void keyboardFilterText(char* text);

// the profile record's (the save tables' first object of a profile, src/unk_020af860.cpp)
void profileSetInUse(Profile* self, u8 inUse);
void profileSetLanguage(Profile* self, s32 language);

// the name entry's (src/unk_ov003_0211c938.cpp)
u8 nameEntryScreenWasCancelled();
void nameEntryScreenSetName(const char* name);

// the message screen's setters (src/unk_ov003_0211b4c4.cpp)
void messageScreenShowTitle(u8 showTitle);
void messageScreenSetTitleByName(const char* name);
void messageScreenShowText(u8 showText);
void messageScreenShowLine1(u8 showLine1);
void messageScreenSetLine1ByName(const char* name);
void messageScreenShowLine2(u8 showLine2);
void messageScreenSetLine2ByName(const char* name);

// NOTE: draws the three medal counts at pos; see the REVISIT at drawMedalCounts in src/unk_ov003_02111904.cpp.
void drawMedalCounts(FrontEndScreen* self, Unk_Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, Unk_Vec2* pos);
}

// ---- the unit ----

// EVIDENCE: ProfileSelectScreen: screen 0x90, the profile menu's "ProfileSwitchButton": title
//   "ProfileSelectMenuTitle", an item per profile (in use: to 0x91; free:
//   "ProfileSelectNewSlot"/"ProfileSelectBlankSlot" to the name entry 8). Was Unk_ov003_0211ec54.
struct ProfileSelectScreen : FrontEndMenuScreen {
    // REVISIT: not used by this object's code.
    u8 unk_E8[0x3e8 - 0xe8];
    s32 enteredFrom;  // EVIDENCE: the screen it was entered from (enter keeps its argument but for 8, 0x90, 0x91). Was unk_3E8.

    ProfileSelectScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ProfileSelectScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericThreeButtonBottomBG"; }
    virtual BOOL onBack();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);

    void addProfileItem(u8 profile, FrontEndMenuItems* items, Unk_Ptr<Menu> itemMenu_);
};

#include <nitro/codereset.h>

// The save tables' object i of the current profile.
#define UNK_OV003_0211E68C_REC(q, i) ((q)->tables[(q)->profile * 3 + (i)].table)

// n as fx32, through a double.
#define UNK_OV003_0211E68C_FX(n) ((fx32)(0.5 + (double)((n) << FX32_SHIFT)))

ProfileSelectScreen::ProfileSelectScreen() : FrontEndMenuScreen(0x90), enteredFrom(0x98) {}

void ProfileSelectScreen::enter(int prevState) {
    saveTables->unk_01 = 1;
    if (prevState == 8 && saveTables->isDirty() && !nameEntryScreenWasCancelled()) {
        TextTable* textTable_ = textTable;
        profileSetInUse((Profile*)UNK_OV003_0211E68C_REC(saveTables, 0), 1);
        profileSetLanguage((Profile*)UNK_OV003_0211E68C_REC(saveTables, 0), textTable_->language);
        saveScreenStart(0x90, 1, 1, 3);
        return;
    }
    if (prevState != 8 && prevState != 0x91 && prevState != 0x90) {
        enteredFrom = prevState;
    }
    FrontEndMenuScreen::enter(prevState);
}

void ProfileSelectScreen::leave(int nextState) {
    if (nextState == 8) {
        saveTables->profile = selected;
        char name[68];
        copyString(name, (char*)ownerInfo->getNicknameChars());
        keyboardFilterText(name);
        nameEntryScreenSetName(name);
    }
    ProfileSlotMenuScreen::setSlot(selected);
    FrontEndMenuScreen::leave(nextState);
}

void ProfileSelectScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    for (u8 i = 0; i < 3; i++) {
        addProfileItem(i, items, getItemMenu());
    }
    layout_->hasBack = 0;
    layout_->backFade = 0;
    layout_->itemRightX = FX32_CONST(247);
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(52);
    layout_->wraps = 1;
}

void ProfileSelectScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "ProfileSelectMenuTitle"));
    for (int i = 0; i < itemRows.size(); i++) {
        MenuNode* rowNode = itemRows[(u32)i].node.ptr;
        rowNode->size.x = FX32_CONST(256);
        rowNode->size.y = FX32_CONST(50);
        itemRows[(u32)i].node->setPos(0, UNK_OV003_0211E68C_FX(i * 52 + 4));
        fx32 w = itemRows[(u32)i].text->size.x;
        fx32 y = itemRows[(u32)i].text->size.y;
        itemRows[(u32)i].text->setPos(FX32_CONST(247) - w, y + UNK_OV003_0211E68C_FX(i * 52));
        itemRows[(u32)i].unk_08->setPos(FX32_CONST(219) - w, UNK_OV003_0211E68C_FX(i * 52) + FX32_CONST(9));
    }
}

BOOL ProfileSelectScreen::onBack() {
    if (((Profile*)UNK_OV003_0211E68C_REC(saveTables, 0))->inUse) {
        return TRUE;
    }
    messageScreenSetTitleByName("ProfileMissingErrorTitle");
    messageScreenSetLine1ByName("ProfileMissingErrorMsg1");
    messageScreenSetLine2ByName("ProfileMissingErrorMsg2");
    messageScreenShowTitle(1);
    messageScreenShowText(0);
    messageScreenShowLine1(1);
    messageScreenShowLine2(1);
    stateMachine->setNextState(0x96);
    return FALSE;
}

// EVIDENCE: addProfileItem: one profile's item: "ProfileSelectNewSlot"/"ProfileSelectBlankSlot" when not inUse, else its
//   name (to 0x91), medal counts and coppers. Was func_0211e6ec.
void ProfileSelectScreen::addProfileItem(u8 profile, FrontEndMenuItems* items, Unk_Ptr<Menu> itemMenu_) {
    SaveTables* saveTables_ = saveTables;
    UiFactory* uiFactory_ = uiFactory;
    u8 cur = saveTables_->profile;
    saveTables_->profile = profile;
    Profile* rec = (Profile*)UNK_OV003_0211E68C_REC(saveTables_, 0);
    if (!rec->inUse) {
        items->push_back(FrontEndMenuItem("ProfileSelectNewSlot", 8, 0, 0, 0, 0));
        itemMenu_.ptr->addNode(makeTextByName(uiFactory, "ProfileSelectBlankSlot", FX32_CONST(247),
                                           UNK_OV003_0211E68C_FX((profile + 1) * 52 - 5), 1, 2, 0, FX32_CONST(252)));
    } else {
        items->push_back(FrontEndMenuItem(rec->name, 0x91, 0, 0, 0, 0));
        ProfileProgress* progress = (ProfileProgress*)UNK_OV003_0211E68C_REC(saveTables, 2);
        drawMedalCounts(this, itemMenu_, progress->getMedalCount(2, 9), progress->getMedalCount(1, 9), progress->getMedalCount(0, 9),
                            &Unk_Vec2(FX32_CONST(141), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 2)));
        char coins[12];
        formatString(coins, 10, "[%uc]", ((ProfileProgress*)UNK_OV003_0211E68C_REC(saveTables_, 2))->getCoppers(3));
        itemMenu_.ptr->addNode(makeText(uiFactory_, coins, FX32_CONST(3), UNK_OV003_0211E68C_FX((profile + 1) * 52 - 7), 1, 0, 0,
                                           FX32_CONST(252)));
    }
    saveTables_->profile = cur;
}
