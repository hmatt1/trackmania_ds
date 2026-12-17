// 0x020cc8d8..0x020ccd10 (.text), 0x020e47cc..0x020e48f0 (.data): one translation unit, all ARM code.
//
// Unk_020cccec, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x76), derived from
// MenuScreen (src/unk_020bb914.h). Its vf19..vf22 return the names "Editor/Screen/PauseTopBG",
// "Editor/Screen/help_all", "hud/screen/pausebottomscreen" and "hud/screen/hud_palette8bit"; its vf26 adds the texts
// "CustomDataInsufficentSpace" and "CustomDataSelectAlternativeSlot" and a node from data_020ffcac to the tree. The
// copies of its inline functions come first (D1, the inline virtual functions, D0), then its functions in the reverse
// of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_ov002_0212e598;
struct Unk_020ffcac;
extern "C" {
extern Unk_ov002_0212e598* data_ov002_0212e598;
extern Unk_020ffcac* data_020ffcac;

Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, int i);
void func_01fffa74(Unk_ov002_0212e598* p, int arg);
}

// ---- the unit ----

struct Unk_020cccec : MenuScreen {
    Unk_020cccec();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~Unk_020cccec() {}
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {}
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

Unk_020cccec::Unk_020cccec() : MenuScreen(0x76) {}

void Unk_020cccec::updateScreen(int arg) {
    func_020ba594().ptr->func_020901f8();
    s32 r = func_020b9428().ptr->func_020901f8();
    // REVISIT: the ROM tests -1, 1000 and 1001 one after the other; an if with || gives a range test.
    switch (r) {
    case -1:
        break;
    case 1000:
    case 1001:
        goTo(prevScreen, 0, 0, 0, 1);
        break;
    }
    func_01fffa74(data_ov002_0212e598, arg);
    MenuScreen::updateScreen(arg);
}

void Unk_020cccec::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_020ffc08* m = data_020ffc08;
    b.ptr->func_0209073c(func_02091010(m, "CustomDataInsufficentSpace", 0xf7000, 0x23000, 1, 2, 1, 0xf2000));
    b.ptr->func_0209073c(func_02091010(m, "CustomDataSelectAlternativeSlot", 0xf7000, 0x64000, 1, 2, 1, 0xf2000));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 25));
}
