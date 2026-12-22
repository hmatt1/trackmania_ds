// Overlay 3, 0x0210c0b0..0x0210c258 (.text), 0x02124170..0x02124248 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The share host menu ("NetShareHostTitle" as its title): ShareHostScreen (index 0x48), derived from
// FrontEndSavedTrackScreen (src/overlay3/front_end_menu_item.h), the list of tracks to send. Entered from screen 0x46 it remembers so
// (fromSendTrack), and its itemScreen then gives 0x46, else 0x49. Leaving for 0x49 or 0x46 it hands the current item's record
// number, its unk_14 and its text to screen 0x49 (the data share confirmation, src/overlay3/data_share_confirm.cpp) and keeps
// the record number in trackToSendRecord. Its vf3 always sets 0x38 (the share menu) as the screen to go back to.
// The object starts with the copies of the inline functions (vf10, vf11), then its Thumb functions in the reverse of
// their order here. (0x0210c084, before them, belongs to the object before: only 0x0210b60a calls it.)
// See docs/2026-12-10_object_ov003_0210c0b0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "state_machine.h"

#include "data_share_confirm.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);

// the record number of the track being sent (the send track screen's object, 0x0210844c, reads it)
extern s32 trackToSendRecord;
}

// ---- the unit ----

// EVIDENCE: ShareHostScreen: screen 0x48: title "NetShareHostTitle", top "FrontEnd/Screen/NetworkTopBG", the saved
//   tracks (FrontEndSavedTrackScreen) to send; hands the chosen one to 0x49 (DataShareConfirmScreen) and keeps it
//   for SendTrackScreen. Was Unk_ov003_0210c230.
struct ShareHostScreen : FrontEndSavedTrackScreen {
    // EVIDENCE: enter's argument is 0x46 (SendTrackScreen); itemScreen (the items' target screen) then gives 0x46, else
    //   0x49 (the back screen is always 0x38). Was unk_3DC.
    u8 fromSendTrack;

    ShareHostScreen();
    virtual ~ShareHostScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/NetworkTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/ShopFourButtonBottomBG"; }
    virtual int itemScreen();
};

#include <nitro/codereset.h>

// Inherited from FrontEndSavedTrackScreen's original header (same 5 positions as src/overlay3/saved_tracks_list.cpp, unused here);
// produces __sinit_ov003_021219fc (0x021219fc..0x02121a54) and .bss 0x02126e10..0x02126e38.
static FxVec2 data_ov003_02126e28(FX32_CONST(88), FX32_CONST(163));
static FxVec2 data_ov003_02126e20(FX32_CONST(115), FX32_CONST(163));
// REVISIT: unused statics (dropped by the link) steer the size sort's heapsort to the ROM's .bss order.
static int linkerPadding0[2];
static FxVec2 data_ov003_02126e18(FX32_CONST(138), FX32_CONST(163));
static FxVec2 data_ov003_02126e30(FX32_CONST(128), FX32_CONST(163));
static FxVec2 data_ov003_02126e10(FX32_CONST(152), FX32_CONST(163));
static int linkerPadding1[4];

ShareHostScreen::ShareHostScreen() : FrontEndSavedTrackScreen(0x48), fromSendTrack(0) {
    validatedOnly = 0;
}

ShareHostScreen::~ShareHostScreen() {}

void ShareHostScreen::enter(int prevState) {
    fromSendTrack = prevState == 0x46;
    FrontEndSavedTrackScreen::enter(prevState);
    prevScreen = 0x38;
    layout.backScreen = prevScreen;
}

void ShareHostScreen::leave(int nextState) {
    if (nextState == 0x49 || nextState == 0x46) {
        FrontEndMenuItem* it = &menuItems[selected];
        // REVISIT: the item's text word read as the name.
        ((DataShareConfirmScreen*)stateMachine->getState(0x49))
            ->setTrack(it->entryIndex, it->unk_14, (const char*)it->text);
        trackToSendRecord = it->entryIndex;
    }
    FrontEndSavedTrackScreen::leave(nextState);
}

void ShareHostScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndSavedTrackScreen::makeMenus(titleMenu_, itemMenu_);
    titleMenu_.ptr->addNode(makeFittedTextByName(uiSpriteTable, "NetShareHostTitle"));
}

int ShareHostScreen::itemScreen() {
    return fromSendTrack ? 0x46 : 0x49;
}

