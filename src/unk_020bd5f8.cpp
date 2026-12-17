// 0x020bd5f8..0x020bdbf0 (.text), 0x020e33f0..0x020e3500 (.data): one translation unit, all ARM code.
//
// Unk_020bdba4, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x51), derived from
// MenuScreen (src/unk_020bb914.h): two texts and two items ("YesButtonText", "NoButtonText") that other code sets
// through the instance 0x02042aa4 holds (the plain functions here). The functions come in the reverse of their order
// here, after the destructor's copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_02042aa4.h"
#include "unk_0208a344.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
}

// ---- the unit ----

struct Unk_020bdba4 : MenuScreen {
    u8 unk_B4;
    char unk_B5[0x100];
    u8 unk_1B5;
    char unk_1B6[0x100];
    u8 unk_2B6;
    u8 unk_2B7;
    u8 unk_2B8;
    s32 unk_2BC;
    s32 unk_2C0;
    u8 unk_2C4;

    Unk_020bdba4();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp.
    virtual ~Unk_020bdba4() {}
    virtual void enter(int arg);
    virtual BOOL onItemChosen(u32 i);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual const char* bottomScreenBackground();
    virtual const char* bottomScreenPalette();
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

static inline Unk_020bdba4* Unk_020bdba4_get() {
    return (Unk_020bdba4*)stateMachine->getState(0x51);
}

extern "C" {
void func_020bd640(u8 a);
void func_020bd664(u8 a, u8 b);
u8 func_020bd698();
void func_020bd6c0(const char* s);
void func_020bd6f4(u8 a);
void func_020bd718(const char* s);
void func_020bd744(u8 a);
void func_020bd768(s32 a, s32 b);
}

Unk_020bdba4::Unk_020bdba4() : MenuScreen(0x51) {
    unk_B4 = 0;
    unk_1B5 = 0;
    unk_2B6 = 0;
    unk_2B7 = 0;
    unk_2B8 = 0;
    unk_2BC = 152;
    unk_2C0 = 152;
    unk_2C4 = 0;
}

void Unk_020bdba4::enter(int arg) {
    if (topScreenBackground() != 0) {
        unk_7C = 1;
    } else {
        unk_7C = 0;
    }
    MenuScreen::enter(arg);
    unk_2B6 = 0;
    selected = 1;
    func_020b9428().ptr->func_020900a8(selected);
}

void Unk_020bdba4::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_020ffc08* m = data_020ffc08;
    if (unk_B4 != 0) {
        a.ptr->func_0209073c(func_020acbd8(data_020ffcac, unk_B5));
    }
    if (unk_1B5 != 0) {
        b.ptr->func_0209073c(func_02091010(m, unk_1B6, 0xf7000, 0x23000, 1, 2, 1, 0xf2000));
    }
}

void Unk_020bdba4::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    s32 yes = unk_2BC;
    if (yes == 152) {
        yes = prevScreen;
    }
    s32 no = unk_2C0;
    if (no == 152) {
        no = prevScreen;
    }
    items->push_back(Unk_020bb9d0("YesButtonText", yes, unk_2B7 != 0 ? 2 : 0, 0));
    items->push_back(Unk_020bb9d0("NoButtonText", no, unk_2B8 != 0 ? 2 : 0, 0));
    p->unk_04 = no;
    p->unk_0C = unk_2B8 != 0 ? 2 : 0;
    p->unk_08 = 1;
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(85);
    p->unk_1C = FX32_CONST(26);
}

BOOL Unk_020bdba4::onItemChosen(u32 i) {
    if (i == 0) {
        unk_2B6 = 1;
    } else {
        unk_2B6 = 0;
    }
    unk_2BC = 152;
    unk_2C0 = 152;
    return TRUE;
}

const char* Unk_020bdba4::topScreenBackground() {
    return unk_2C4 != 0 ? "Editor/Screen/PauseTopBG" : 0;
}

const char* Unk_020bdba4::topScreenPalette() {
    return unk_2C4 != 0 ? "Editor/Screen/help_all" : 0;
}

const char* Unk_020bdba4::bottomScreenBackground() {
    return "hud/screen/pausebottomscreen";
}

const char* Unk_020bdba4::bottomScreenPalette() {
    return "hud/screen/hud_palette8bit";
}

void func_020bd768(s32 a, s32 b) {
    Unk_020bdba4* p = Unk_020bdba4_get();
    p->unk_2BC = a;
    p->unk_2C0 = b;
}

void func_020bd744(u8 a) {
    Unk_020bdba4_get()->unk_B4 = a;
}

void func_020bd718(const char* s) {
    func_0208a388(Unk_020bdba4_get()->unk_B5, s);
}

void func_020bd6f4(u8 a) {
    Unk_020bdba4_get()->unk_1B5 = a;
}

void func_020bd6c0(const char* s) {
    func_0208a388(Unk_020bdba4_get()->unk_1B6, s);
}

u8 func_020bd698() {
    return Unk_020bdba4_get()->unk_2B6;
}

void func_020bd664(u8 a, u8 b) {
    Unk_020bdba4* p = Unk_020bdba4_get();
    p->unk_2B7 = a;
    p->unk_2B8 = b;
}

void func_020bd640(u8 a) {
    Unk_020bdba4_get()->unk_2C4 = a;
}
