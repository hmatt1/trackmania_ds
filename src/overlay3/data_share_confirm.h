// DataShareConfirmScreen: overlay 3's data share confirmation (0x1f0 bytes), one of the classes 0x02042b70 creates
// (src/core/state_machine_states.cpp, its index 0x49), derived from FrontEndMenuScreen (src/overlay3/front_end_menu_item.h). Its object is
// 0x0210c258..0x0210c44c (src/overlay3/data_share_confirm.cpp); the share host menu (src/overlay3/share_host_menu.cpp) calls
// setTrack to give it the track to send. The class is read in ARM mode (its inline functions are ARM
// copies).
// Names are placeholders except where the code shows what a thing is.
#ifndef DATA_SHARE_CONFIRM_H
#define DATA_SHARE_CONFIRM_H

#include <nitro/types.h>

#include "menus/ui_nodes.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// EVIDENCE: DataShareConfirmScreen: screen 0x49: top "FrontEnd/Screen/DataShareTopBG", "NetConfirmTransferMsg" with
//   the track's name, "YesButtonText"/"NoButtonText"; ShareHostScreen hands it the track to send. Was
//   Unk_ov003_0210c434.
struct DataShareConfirmScreen : FrontEndMenuScreen {
    s32 recordIndex;  // EVIDENCE: the record number of the track (its item's entryIndex); setTrack's first param, passed from ShareHostScreen's it->entryIndex. Was unk_E8.
    s32 entryFlags;  // EVIDENCE: ShareHostScreen's item's unk_14: kind (bits 0..1) | 1<<environment (bits 2..4), as MenuItem::entryFlags; setTrack's second param, passed from ShareHostScreen's it->unk_14. Was unk_EC. NOTE: 5 for the saved STADIUM1 in session 20261217-181814 f28358; nothing reads it.
    char trackName[0x100];  // EVIDENCE: setTrack copies the name in, makeMenus formats it into "NetConfirmTransferMsg"; session 20261217-181814 f28358: "STADIUM1" (the shared track). Was unk_F0.

    DataShareConfirmScreen();
    virtual ~DataShareConfirmScreen();
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DataShareTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankTopBG"; }
    virtual BOOL onItemChosen(int itemIndex);
    virtual void makeItems(FrontEndMenuItems* items, FrontEndMenuItemLayout* layout_);

    void setTrack(s32 entryIndex, s32 b, const char* name);
};

#include <nitro/codereset.h>

#endif

