// 0x020cac14..0x020caeec (.text), 0x020e45e0..0x020e46b4 (.data): Unk_020caecc, one of the classes 0x02042b70
// creates (src/unk_02042a10.cpp, its index 0x70), derived from SavedTrackScreen (src/unk_020c846c.h). Its items are the
// saved entries; vf9 hands the one chosen to the object at data_ov002_0212e240, vf26 adds the title
// "CustomDataLoadTrackTitle". The class's inline functions are ARM copies first (the class is defined between
// nitro/code32.h and nitro/codereset.h), then its Thumb functions in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "unk_020c846c.h"

struct Unk_020ffcac;

extern "C" {
extern Unk_020ffcac* data_020ffcac;
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
}

#include <nitro/code32.h>

struct Unk_020caecc : SavedTrackScreen {
    Unk_020caecc();
    virtual ~Unk_020caecc() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

Unk_020caecc::Unk_020caecc() : SavedTrackScreen(0x70) {
    unk_CC = 0x56;
}

void Unk_020caecc::enter(int arg) {
    data_ov002_0212e240->unk_150 = -1;
    SavedTrackScreen::enter(arg);
}

void Unk_020caecc::leave(int arg) {
    SavedTrackScreen::leave(arg);
}

BOOL Unk_020caecc::onItemChosen(u32 i) {
    SavedTrackScreen::onItemChosen(i);
    data_ov002_0212e240->unk_150 = unk_C0;
    return 1;
}

void Unk_020caecc::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    SavedTrackScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "CustomDataLoadTrackTitle"));
}

void Unk_020caecc::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    p->unk_10 = 3;
    p->unk_18 = 0x2b000;
    p->unk_1C = 0x23000;
    p->unk_04 = 0x56;
    p->unk_0C = 2;
    p->unk_08 = 1;
    s32 n = data_020ffdc8->func_020d1ad8();
    for (s32 i = 0; i < n; i++) {
        func_020c767c(items, 0, i);
    }
    // REVISIT: the items as the std::vector they are (src/unk_020bb914.h declares them as a struct).
    Unk_020c846c_Vec& v = *(Unk_020c846c_Vec*)items;
    if (unk_B8 == 0) {
        std::sort(v.begin(), v.end(), func_020c7548);
    } else if (unk_B8 == 1) {
        std::sort(v.rbegin(), v.rend(), func_020c7548);
    } else if (unk_B8 == 2) {
        std::sort(v.begin(), v.end(), func_020c7480);
    }
}
