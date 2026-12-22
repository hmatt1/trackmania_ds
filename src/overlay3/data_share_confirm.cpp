// Overlay 3, 0x0210c258..0x0210c44c (.text), 0x02121838..0x0212189c (.rodata), 0x02124248..0x02124348 (.data): one
// translation unit, Thumb code but the copies of the inline functions (ARM).
//
// The data share confirmation: DataShareConfirmScreen (index 0x49, src/overlay3/data_share_confirm.h), derived from
// FrontEndMenuScreen. The share host menu (src/overlay3/share_host_menu.cpp) gives it the track (setTrack: the
// record number, its item's entryFlags and the name). Its vf8 shows "NetConfirmTransferMsg" formatted with the track's
// name and "PlayerNameHere" (a char[100] built from .rodata) on the bottom screen; its vf25 makes "YesButtonText" and
// "NoButtonText", both leading back to unk_10, two rows, y 80, step 36.
// The object starts with the copies of the inline functions (vf10, vf11), then its Thumb functions in the reverse of
// their order here.
// See docs/2026-12-10_object_ov003_0210c258_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "menus/text_table.h"

#include "data_share_confirm.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

DataShareConfirmScreen::DataShareConfirmScreen() : FrontEndMenuScreen(0x49) {}

DataShareConfirmScreen::~DataShareConfirmScreen() {}

void DataShareConfirmScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    FrontEndMenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* fonts = uiFactory;
    char msg[255];
    char name[100] = "PlayerNameHere";
    TextTable* textTable_ = textTable;
    formatString(msg, sizeof(msg), textTableGetText(textTable_, textTableFindId(textTable_, "NetConfirmTransferMsg")), trackName, name);
    itemMenu_.ptr->addNode(makeText(fonts, msg, FX32_CONST(246), FX32_CONST(35), 1, 2, 1, FX32_CONST(252)));
}

void DataShareConfirmScreen::makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_) {
    items->push_back(FrontEndMenuItem("YesButtonText", prevScreen, 0, 0, 0, 0));
    items->push_back(FrontEndMenuItem("NoButtonText", prevScreen, 0, 0, 0, 0));
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(80);
    layout_->itemStep = FX32_CONST(36);
}

BOOL DataShareConfirmScreen::onItemChosen(int itemIndex) {
    return TRUE;
}

// EVIDENCE: the track to send (recordIndex, entryFlags, trackName), given by the share host menu (src/overlay3/share_host_menu.cpp).
//   Ran in session 20261217-181814 f28358 when Send was chosen, though the screen itself (0x49) never showed in R4:
//   SendTrackScreen::enter followed at f28359. Was func_ov003_0210c270.
void DataShareConfirmScreen::setTrack(s32 entryIndex, s32 b, const char* name) {
    recordIndex = entryIndex;
    entryFlags = b;
    copyString(trackName, name);
}

