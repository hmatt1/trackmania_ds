// Overlay 2, 0x021019d8..0x02101cd0 (.text), 0x0212c870..0x0212c9c0 (.data): one translation unit, Thumb code but
// the destructor's copies (ARM). The first unit of an overlay built from source (docs/2026-12-10_overlays_survey.md).
//
// Unk_ov002_02101cb0, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x52), derived from
// MenuScreen (src/unk_020bb914.h): two items ("YesButtonText" leading to 0x59, "NoButtonText" to 5) and the texts
// "QuickRaceDoneTitle" and "QuickRaceDoneMsg"; with unk_1B4 set it shows the front end's backgrounds instead of the
// pause screen's. The functions come in the reverse of their order here, after the destructor's copies.
// See docs/2026-12-10_object_ov002_021019d8_notes.md. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's singleton data_ov002_0212e5bc (0x318 bytes, constructor 0x02119484), as src/unk_020bdbf0.cpp has it.
struct Unk_ov002_02119484 {
    u8 unk_00[0x318];
    Unk_ov002_02119484();
};

// Overlay 2's race object data_ov002_0212e598: only the object at 0x58, as src/unk_020bdbf0.cpp has it.
struct Unk_ov002_0212e598_58 {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(int arg);
};
struct Unk_ov002_0212e598 {
    u8 unk_0000[0x58];
    Unk_ov002_0212e598_58* unk_0058;
};

extern "C" {
extern Unk_ov002_02119484* data_ov002_0212e5bc;
extern Unk_ov002_0212e598* data_ov002_0212e598;
void func_02093c44(Unk_020ffc58* p);
void func_ov002_02118028(Unk_ov002_02119484* p);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

#include <nitro/code32.h>

struct Unk_ov002_02101cb0 : MenuScreen {
    // REVISIT: 0xb4..0x1b4 is not touched by this file's code; src/unk_020bd5f8.cpp's class has a 0x100-byte text
    // there, which may be the same thing in another class.
    u8 unk_B4[0x1b4 - 0xb4];
    u8 unk_1B4;  // the front end's backgrounds (vf19..vf22) instead of the pause screen's

    Unk_ov002_02101cb0();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_020ced8c.cpp;
    // the class stands in a code32.h block for their ARM code, as in src/unk_020bdbf0.cpp.
    virtual ~Unk_ov002_02101cb0() {}
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual const char* bottomScreenBackground();
    virtual const char* bottomScreenPalette();
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

#include <nitro/codereset.h>

Unk_ov002_02101cb0::Unk_ov002_02101cb0() : MenuScreen(0x52) {
    unk_1B4 = 0;
}

void Unk_ov002_02101cb0::enter(int arg) {
    MenuScreen::enter(arg);
    selected = 1;
    func_020b9428().ptr->func_020900a8(selected);
}

void Unk_ov002_02101cb0::updateScreen(int arg) {
    data_ov002_0212e598->unk_0058->vf4(arg);
    MenuScreen::updateScreen(arg);
}

void Unk_ov002_02101cb0::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_020ffc08* m = data_020ffc08;
    b.ptr->func_0209073c(func_02091010(m, "QuickRaceDoneTitle", 0x80000, 0x1e000, 1, 1, 1, 0xdc000));
    b.ptr->func_0209073c(func_02091010(m, "QuickRaceDoneMsg", 0x80000, 0x3e000, 1, 1, 1, 0xdc000));
}

void Unk_ov002_02101cb0::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    items->push_back(Unk_020bb9d0("YesButtonText", 0x59, 2, 1));
    items->push_back(Unk_020bb9d0("NoButtonText", 5, 2, 1));
    p->unk_10 = 2;
    p->unk_18 = FX32_CONST(85);
    p->unk_1C = FX32_CONST(26);
}

void Unk_ov002_02101cb0::leave(int arg) {
    func_02093c44(data_020ffc58);
    if (data_ov002_0212e5bc == 0) {
        data_ov002_0212e5bc = new Unk_ov002_02119484();
    }
    func_ov002_02118028(data_ov002_0212e5bc);
    MenuScreen::leave(arg);
}

const char* Unk_ov002_02101cb0::topScreenBackground() {
    return unk_1B4 != 0 ? "FrontEnd/Screen/GenericBlankTopBG" : 0;
}

const char* Unk_ov002_02101cb0::topScreenPalette() {
    return unk_1B4 != 0 ? "FrontEnd/Screen/GenericBlankTopBG" : 0;
}

const char* Unk_ov002_02101cb0::bottomScreenBackground() {
    return unk_1B4 != 0 ? "Frontend/Screen/GenericSixButtonBottomBG" : "hud/screen/pausebottomscreen";
}

const char* Unk_ov002_02101cb0::bottomScreenPalette() {
    return unk_1B4 != 0 ? "Frontend/Screen/GenericSixButtonBottomBG" : "hud/screen/hud_palette8bit";
}
