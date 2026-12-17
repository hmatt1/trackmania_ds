// 0x020c5d20..0x020c6010 (.text), 0x020e4104..0x020e4218 (.data): one translation unit, ARM code then Thumb code.
//
// Unk_020c5ff8, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp), derived from overlay 3's
// FrontEndSavedTrackScreen (src/unk_ov003_0211fbb0.h) with the index 0x68. Its vf10 and vf11 return the names
// "FrontEnd/Screen/SaveLoadChallengeTopBG" and "FrontEnd/Screen/ShopFourButtonBottomBG"; its vf8 adds a node made
// from "LoadChallengeButton"; its vf23 reads record i of data_020ffdc8 (its items' unk_10) into data_027e0c00; its vf3
// looks for a record whose func_020936dc is true and shows "LoadChallengeNoTracksTitle" and
// "LoadChallengeNoTracksMsg" when there is none. The object starts with the copies of its inline functions (D1, vf10,
// vf11, D0) and of its bases' (vf16..vf20, vf24, vf9, vf12), then its Thumb functions in the reverse of their order
// here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_02042aa4.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bc90(Unk_027e0c00* o, s32 v);
void func_ov003_0211bcf8(Unk_027e0c00* o, s32 v);
void func_ov003_0211bd08(Unk_027e0c00* o, int v);
void func_ov003_0211bd18(Unk_027e0c00* o, s32 v);
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v);
BOOL func_ov003_0211bd30(Unk_027e0c00* o);
void func_ov003_0211bd38(Unk_027e0c00* o, int v);

// the message box (overlay 3, Thumb)
void func_ov003_0211b594(int v);
void func_ov003_0211b5d4(const char* s);
void func_ov003_0211b610(int v);
void func_ov003_0211b68c(int v);
void func_ov003_0211b6c4(const char* s);
void func_ov003_0211b6fc(int v);
void func_ov003_0211b714(int a, int b);
}

// ---- the unit ----

struct Unk_020c5ff8 : FrontEndSavedTrackScreen {
    Unk_020c5ff8();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020c5ff8() {}
    virtual void enter(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/SaveLoadChallengeTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/ShopFourButtonBottomBG"; }
    virtual BOOL onItemChosen(int i);
    virtual int vf27();
};

#include <nitro/codereset.h>

Unk_020c5ff8::Unk_020c5ff8() : FrontEndSavedTrackScreen(0x68) {}

void Unk_020c5ff8::enter(int arg) {
    if (arg == 92) {
        unk_E8 = 1;
    } else {
        unk_E8 = 0;
    }
    Unk_027e0c00* o = data_027e0c00;
    Unk_020ffc58* t = data_020ffc58;
    if (!func_ov003_0211bd30(o)) {
        func_ov003_0211bd38(o, 1);
        func_ov003_0211bd28(o, t->unk_10);
        func_ov003_0211bd18(o, t->unk_20);
        func_ov003_0211bd08(o, 6);
        unk_E8 = 1;
    }
    int i;
    Unk_02042720* s = data_020ffdc8;
    BOOL found = FALSE;
    if (unk_E8 != 0) {
        for (i = 0; i < s->func_020d1ad8(); i++) {
            Unk_02093828 rec;
            s->func_020d199c(i, &rec);
            if (rec.func_020936dc()) {
                found = TRUE;
                break;
            }
        }
    } else if (s->func_020d1ad8() != 0) {
        found = TRUE;
    } else {
        found = FALSE;
    }
    if (unk_E8 != 0 && found == FALSE) {
        func_ov003_0211b714(arg, 0);
        func_ov003_0211b6c4("LoadChallengeNoTracksTitle");
        func_ov003_0211b5d4("LoadChallengeNoTracksMsg");
        func_ov003_0211b6fc(1);
        func_ov003_0211b68c(0);
        func_ov003_0211b610(1);
        func_ov003_0211b594(0);
        stateMachine->setNextState(150);
        return;
    }
    FrontEndSavedTrackScreen::enter(arg);
    if ((arg != 103 && arg != 92) || arg == 104) {
        prevScreen = 92;
        unk_7C.unk_04 = prevScreen;
    }
}

void Unk_020c5ff8::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndSavedTrackScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "LoadChallengeButton"));
}

BOOL Unk_020c5ff8::onItemChosen(int i) {
    Unk_020d1c4c* it = &unk_64[i];
    data_020ffc58->unk_2C = it->unk_10;
    Unk_02093828 rec;
    data_020ffdc8->func_020d199c(it->unk_10, &rec);
    Unk_027e0c00* o = data_027e0c00;
    func_ov003_0211bd08(o, 6);
    func_ov003_0211bd18(o, rec.unk_04);
    func_ov003_0211bc90(o, rec.unk_08);
    func_ov003_0211bcf8(o, it->unk_10);
    return TRUE;
}

int Unk_020c5ff8::vf27() {
    return 0x5b;
}
