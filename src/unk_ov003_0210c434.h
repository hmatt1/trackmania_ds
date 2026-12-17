// DataShareConfirmScreen: overlay 3's data share confirmation (0x1f0 bytes), one of the classes 0x02042b70 creates
// (src/unk_02042a10.cpp, its index 0x49), derived from FrontEndMenuScreen (src/unk_ov003_0211fbb0.h). Its object is
// 0x0210c258..0x0210c44c (src/unk_ov003_0210c258.cpp); the share host menu (src/unk_ov003_0210c0b0.cpp) calls
// func_ov003_0210c270 to give it the track to send. The class is read in ARM mode (its inline functions are ARM
// copies).
// Names are placeholders except where the code shows what a thing is.
#ifndef UNK_OV003_0210C434_H
#define UNK_OV003_0210C434_H

#include <nitro/types.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// EVIDENCE: DataShareConfirmScreen: screen 0x49: top "FrontEnd/Screen/DataShareTopBG", "NetConfirmTransferMsg" with
//   the track's name, "YesButtonText"/"NoButtonText"; ShareHostScreen hands it the track to send. Was
//   Unk_ov003_0210c434.
struct DataShareConfirmScreen : FrontEndMenuScreen {
    s32 unk_E8;        // the record number of the track (its item's unk_10)
    s32 unk_EC;        // its item's unk_14
    char unk_F0[0x100];  // the track's name

    DataShareConfirmScreen();
    virtual ~DataShareConfirmScreen();
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/DataShareTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankTopBG"; }
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);

    void func_ov003_0210c270(s32 a, s32 b, const char* name);
};

#include <nitro/codereset.h>

#endif
