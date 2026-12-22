// Overlay 3, 0x0211e1fc..0x0211e68c (.text), 0x02121b5c..0x02121b74 (.init), 0x021269f8..0x02126b0c (.data),
// 0x02126e98..0x02126ea0 (.bss): one translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The profile menu: ProfileSlotMenuScreen (index 0x91), derived from FrontEndMenuScreen (src/overlay3/front_end_menu_item.h), which
// 0x02042b70 creates (src/core/state_machine_states.cpp). The profile select (0x0211ec74's object) gives it the profile
// (setSlot, slot). Its vf25 makes three items: "ProfilePlayButton" (screen 5), "ProfileBackupButton" (0x90,
// or 0x98 when no profile is free) and "ProfileEraseButton" (0xd), back to 0x90; vf8 shows the profile's name, its
// coins ("[%uc]") and its medal counts (drawMedalCounts at profileMedalCountsPos); vf23 on play makes the profile
// the current one (with its language), on backup copies it to the first free profile (SaveTables::copyProfile), on erase tells
// the delete data screen which profile (deleteDataScreenSetTarget). enter, entered from the name entry (8) marks the profile
// as named and gives it the texts' language.
// The object starts with the copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0211e1fc_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "state_machine.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void saveScreenStart(int a, int b, int c, int d);

// the profile record's (the save tables' first object of a profile, src/io/profile.cpp)
void profileSetInUse(Profile* self, u8 inUse);
void profileSetLanguage(Profile* self, s32 language);

// REVISIT: overlay 3 (Thumb, the delete data screen's object 0x02117794): stores a and b in screen 0xd.
void deleteDataScreenSetTarget(s32 a, u8 b);

// the name entry's (src/overlay3/name_entry.cpp)
u8 nameEntryScreenWasCancelled();

// NOTE: draws the three medal counts at pos; see the REVISIT at drawMedalCounts in src/overlay3/front_end_screen.cpp.
void drawMedalCounts(FrontEndScreen* self, Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, FxVec2* pos);
}

// ---- the unit ----

// EVIDENCE: ProfileSlotMenuScreen: screen 0x91, the profile select's item for a profile in use: top
//   "FrontEnd/Screen/ProfileTopBG", the profile's name, coins ("[%uc]") and medals, items "ProfilePlayButton" (5),
//   "ProfileBackupButton" (0x90), "ProfileEraseButton" (0xd). Was Unk_ov003_0211e66c.
//   Workbench session 20261123-000950: ProfileSelectScreen::leave called setSlot (f1915); entered twice (f2001, f2126)
//   its makeMenus read ProfileProgress::getMedalCount and getCoppers and drew drawMedalCounts; onItemChosen (f2211)
//   called setNextState, and FrontEndEntryState (state 1) was entered from 0x91 the next frame.
struct ProfileSlotMenuScreen : FrontEndMenuScreen {
    u8 slot;  // EVIDENCE: the profile shown: setSlot from the profile select's choice; play makes it current, backup copies it, erase deletes it. Was unk_E8.

    ProfileSlotMenuScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ProfileSlotMenuScreen() {}
    virtual void enter(int prevState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/ProfileTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);

    static void setSlot(u8 profile);
};

#include <nitro/codereset.h>

// The place of the medal counts (set by __sinit_ov003_02121b5c).
// EVIDENCE: ProfileSlotMenuScreen's drawMedalCounts place. Was data_ov003_02126e98.
static FxVec2 profileMedalCountsPos(FX32_CONST(140), FX32_CONST(70));

// The save tables' object i of the current profile.
#define UNK_OV003_0211E1FC_REC(q, i) ((q)->tables[(q)->profile * 3 + (i)].table)

// The first profile not in use (its Profile's inUse clear), or -1.
static inline s32 findFreeProfile(SaveTables* self) {  // Was Unk_ov003_0211e1fc_free.
    // REVISIT: found declared first and set after cur, for the ROM's registers and order.
    s32 found;
    u8 i;
    u8 cur = self->profile;
    found = -1;
    for (i = 0; i < 3; i++) {
        self->profile = i;
        if (!((Profile*)UNK_OV003_0211E1FC_REC(self, 0))->inUse) {
            found = i;
            break;
        }
    }
    self->profile = cur;
    return found;
}

ProfileSlotMenuScreen::ProfileSlotMenuScreen() : FrontEndMenuScreen(0x91), slot(0) {}

void ProfileSlotMenuScreen::enter(int prevState) {
    FrontEndMenuScreen::enter(prevState);
    if (prevState == 8 && saveTables->isDirty() && !nameEntryScreenWasCancelled()) {
        TextTable* textTable_ = textTable;
        profileSetInUse((Profile*)UNK_OV003_0211E1FC_REC(saveTables, 0), 1);
        profileSetLanguage((Profile*)UNK_OV003_0211E1FC_REC(saveTables, 0), textTable_->language);
        saveScreenStart(0x91, 1, 1, 3);
    }
}

void ProfileSlotMenuScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    s32 free = findFreeProfile(saveTables);
    items->push_back(FrontEndMenuItem("ProfilePlayButton", 5, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileBackupButton", free != -1 ? 0x90 : 0x98, 2, 0, 0, 0));
    items->push_back(FrontEndMenuItem("ProfileEraseButton", 0xd, 0, 0, 0, 0));
    layout_->backScreen = 0x90;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->itemRightX = FX32_CONST(247);
    layout_->shownCount = 3;
    layout_->firstY = FX32_CONST(7);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

BOOL ProfileSlotMenuScreen::onItemChosen(int itemIndex) {
    SaveTables* saveTables_ = saveTables;
    switch (itemIndex) {
    case 0: {
        saveTables_->profile = slot;
        Profile* rec = (Profile*)UNK_OV003_0211E1FC_REC(saveTables_, 0);
        s32 lang = rec->language;
        if (lang == -1) {
            lang = textTable->language;
            profileSetLanguage(rec, lang);
        }
        textTableSetLanguage(textTable, lang);
        stateMachine->setNextState(1);
        return FALSE;
    }
    case 1: {
        s32 free = findFreeProfile(saveTables_);
        if (free != -1) {
            saveTables_->copyProfile((u8)free, slot);
            saveScreenStart(0x90, 1, 1, 3);
            return FALSE;
        }
        break;
    }
    case 2:
        deleteDataScreenSetTarget(1, slot);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

void ProfileSlotMenuScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    SaveTables* saveTables_ = saveTables;
    u8 cur = saveTables_->profile;
    saveTables_->profile = slot;
    char name[12];
    copyString(name, ((Profile*)UNK_OV003_0211E1FC_REC(saveTables_, 0))->name);
    titleMenu_.ptr->addNode(makeText(uiFactory, name, FX32_CONST(247), FX32_CONST(35), 1, 2, 0, FX32_CONST(252)));
    char coins[10];
    formatString(coins, 10, "[%uc]", ((ProfileProgress*)UNK_OV003_0211E1FC_REC(saveTables_, 2))->getCoppers(3));
    titleMenu_.ptr->addNode(makeText(uiFactory, coins, FX32_CONST(3), FX32_CONST(70), 1, 0, 0, FX32_CONST(252)));
    ProfileProgress* rec = (ProfileProgress*)UNK_OV003_0211E1FC_REC(saveTables, 2);
    drawMedalCounts(this, titleMenu_, rec->getMedalCount(2, 9), rec->getMedalCount(1, 9), rec->getMedalCount(0, 9),
                        &FxVec2(profileMedalCountsPos));
    saveTables_->profile = cur;
}

// EVIDENCE: setSlot: gives screen 0x91 the profile to show (slot); ProfileSelectScreen::leave with its selected item.
//   Was func_0211e25c.
void ProfileSlotMenuScreen::setSlot(u8 profile) {
    ((ProfileSlotMenuScreen*)stateMachine->getState(0x91))->slot = profile;
}

