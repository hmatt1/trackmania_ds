// Overlay 3, 0x02117794..0x02117e0c (.text), 0x02125284..0x021253fc (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The delete data screen: DeleteDataScreen (index 0xd), derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h),
// which asks twice ("DataDelete...Msg1", then "...Msg2") before deleting what deleteDataScreenSetTarget told it: a profile
// (1, 2: the profile targetProfile), the custom tracks (3) or all (4: the three profiles and the custom tracks). Its two
// items are "DeleteDataNo" (back to the screen it came from, backScreen) and "DeleteDataYes" (0xd again for the second
// question). After deleting it shows a message (saveScreenStart) and goes to 0x55.
// The object starts with the copies of the inline functions (D1, vf10, vf11, D0), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02117794_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"
#include "state_machine.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
void saveScreenStart(int a, int b, int c, int d);
void func_020af8b4(Profile* self, u8 v);
void profileSetName(Profile* self, const char* name);
}

// ---- the unit ----

// EVIDENCE: DeleteDataScreen: screen 0xd: top "FrontEnd/Screen/DeleteGameDataTopBG", title "DataMenuTitle", asks
//   "DataDeleteAllMsg1".. twice ("DeleteDataNo"/"DeleteDataYes") then deletes a profile, the custom tracks or all.
//   Was Unk_ov003_02117dd8.
struct DeleteDataScreen : FrontEndMenuScreen {
    s32 backScreen;  // EVIDENCE: the screen it came from ("DeleteDataNo" goes back to it). Was unk_E8.
    u8 askedOnce;    // EVIDENCE: "DeleteDataYes" was chosen once: "...Msg2" is asked, the next Yes deletes. Was unk_EC.
    // EVIDENCE: what to delete (deleteDataScreenSetTarget): 1 the profile targetProfile, 2 the three profiles, 3 the
    //   custom tracks, 4 all ("DataDeleteProfile/Custom/AllMsg1"). Was unk_F0.
    s32 target;
    u8 targetProfile;  // EVIDENCE: the profile target 1 clears (deleteDataScreenSetTarget's second argument). Was unk_F4.

    DeleteDataScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~DeleteDataScreen() {}
    virtual void enter(int prevState);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DeleteGameDataTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankBottom_1bit"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual BOOL onBack();
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);
};

#include <nitro/codereset.h>

// Clears the save tables' three objects of profile profile (the profile's name with them).
static inline void Unk_ov003_02117794_clear(u8 profile) {
    SaveTables* saveTables_ = saveTables;
    u8 cur = saveTables_->profile;
    saveTables_->profile = profile;
    saveTables_->tables[saveTables_->profile * 3].table->reset();
    saveTables_->tables[saveTables_->profile * 3 + 1].table->reset();
    saveTables_->tables[saveTables_->profile * 3 + 2].table->reset();
    char name[11] = {0};
    profileSetName((Profile*)saveTables_->tables[saveTables_->profile * 3].table, name);
    func_020af8b4((Profile*)saveTables_->tables[saveTables_->profile * 3].table, 1);
    saveTables_->profile = cur;
}

DeleteDataScreen::DeleteDataScreen() : FrontEndMenuScreen(0xd), backScreen(0x98), askedOnce(0), target(0), targetProfile(0xff) {}

void DeleteDataScreen::enter(int prevState) {
    if (prevState != 0xd) {
        backScreen = prevState;
    }
    FrontEndMenuScreen::enter(prevState);
}

void DeleteDataScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("DeleteDataNo", backScreen, 0, 0, 0, 0));
    if (askedOnce != 0) {
        items->push_back(FrontEndMenuItem("DeleteDataYes", backScreen, 0, 0, 0, 0));
    } else {
        items->push_back(FrontEndMenuItem("DeleteDataYes", 0xd, 0, 0, 0, 0));
    }
    layout_->itemTextX = FX32_CONST(150);
    layout_->itemTextY = FX32_CONST(11);
    layout_->backScreen = backScreen;
    layout_->hasBack = 1;
    layout_->backFade = 0;
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(106);
    layout_->itemStep = FX32_CONST(26);
    layout_->wraps = 1;
}

void DeleteDataScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "DataMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    const char* msg;
    if (askedOnce == 0) {
        switch (target) {
        case 4:
            msg = "DataDeleteAllMsg1";
            break;
        case 3:
            msg = "DataDeleteCustomMsg1";
            break;
        case 1:
        case 2:
            msg = "DataDeleteProfileMsg1";
            break;
        }
    } else {
        switch (target) {
        case 4:
            msg = "DataDeleteAllMsg2";
            break;
        case 3:
            msg = "DataDeleteCustomMsg2";
            break;
        case 1:
        case 2:
            msg = "DataDeleteProfileMsg2";
            break;
        }
    }
    itemMenu_.ptr->addNode(makeTextByName(uiFactory, msg, FX32_CONST(128), FX32_CONST(40), 1, 1, 0, FX32_CONST(252)));
}

BOOL DeleteDataScreen::onItemChosen(int itemIndex) {
    if (itemIndex == 0) {
        askedOnce = 0;
        target = 0;
        targetProfile = 0xff;
    } else if (askedOnce == 0) {
        askedOnce = 1;
    } else {
        switch (target) {
        case 1:
            Unk_ov003_02117794_clear(targetProfile);
            askedOnce = 0;
            target = 0;
            targetProfile = 0xff;
            saveScreenStart(0x90, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 2:
            for (u8 k = 0; k < 3; k++) {
                Unk_ov003_02117794_clear(k);
            }
            askedOnce = 0;
            target = 0;
            targetProfile = 0xff;
            saveScreenStart(backScreen, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 3:
            for (int k = savedTracks->savedCount() - 1; k >= 0; k--) {
                savedTracks->deleteTrack(k);
            }
            askedOnce = 0;
            target = 0;
            targetProfile = 0xff;
            saveScreenStart(backScreen, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        case 4:
            for (u8 k = 0; k < 3; k++) {
                Unk_ov003_02117794_clear(k);
            }
            for (int k = savedTracks->savedCount() - 1; k >= 0; k--) {
                savedTracks->deleteTrack(k);
            }
            askedOnce = 0;
            target = 0;
            targetProfile = 0xff;
            saveScreenStart(backScreen, 1, 0, 3);
            goTo(0x55, 2, 0, 0, 1);
            return FALSE;
        }
    }
    return TRUE;
}

BOOL DeleteDataScreen::onBack() {
    askedOnce = 0;
    target = 0;
    targetProfile = 0xff;
    return TRUE;
}

// Tells the delete data screen (0xd) what to delete (target) and which profile (targetProfile).
// EVIDENCE: deleteDataScreenSetTarget: sets getState(0xd)'s target and targetProfile (DeleteDataMenuScreen: 3 the custom
//   tracks, 4 all; OptionsMenuScreen: 3; ProfileSlotMenuScreen: 1 and its profile). Was func_ov003_021177f4.
extern "C" void deleteDataScreenSetTarget(s32 what, u8 profile) {
    DeleteDataScreen* screen = (DeleteDataScreen*)stateMachine->getState(0xd);
    screen->target = what;
    screen->targetProfile = profile;
    screen->askedOnce = 0;
}

