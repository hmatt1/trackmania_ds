// Overlay 3, 0x02109380..0x0210965c (.text), 0x02121808..0x0212180c (.rodata), 0x02123a30..0x02123a94 (.data): one
// translation unit, Thumb code but the copy of the base's vf11 (ARM).
//
// The network warning screen: NetworkWarningScreen (index 0x41), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). "NetworkWarningTitle", "NetWarning". vf3 keeps the screen it was entered for (unk_58)
// and the players the network layer has (unk_5C); vf7 leaves for the network error screen (0x3c) when they change,
// goes on to unk_58 on 1001 and back to 0x34 (leaving the network game) on 1000.
// The object starts with the implicit destructor's copies (D1, D0) and the base's vf11 copy (ARM; its vf10 copy is
// dropped by the link, the one at 0x02101954 comes first), then its functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02109380_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203ff90.h"
#include "unk_0208a960.h"
#include "unk_020416bc.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: NetworkWarningScreen: screen 0x41: "NetworkWarningTitle", "NetWarning"; confirm goes on to the screen
//   it was entered for, back leaves the network game (0x34). Was Unk_ov003_0210963c.
struct NetworkWarningScreen : FrontEndScreen {
    s32 unk_58;  // the screen to go on to (vf3's argument)
    u32 unk_5C;  // the network layer's players when it came (func_02095428)

    NetworkWarningScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
};

// the text's height
static const fx32 s_ys[1] = {FX32_CONST(82)};

NetworkWarningScreen::NetworkWarningScreen() : FrontEndScreen(0x41), unk_58(0x41), unk_5C(0) {}

void NetworkWarningScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffcac* t = data_020ffcac;
    a.ptr->func_0209073c(func_020acbd8(t, "NetworkWarningTitle"));
    b.ptr->func_0209073c(func_020acd98(t, 0x19));
    b.ptr->func_0209073c(func_020acddc(t, 0x17));
    b.ptr->func_0209073c(func_02091010(data_020ffc08, "NetWarning", FX32_CONST(128), s_ys[0], 1, 1, 0,
                                       FX32_CONST(252)));
}

void NetworkWarningScreen::enter(int arg) {
    if (arg == 0x43) {
        unk_24.x = FX32_CONST(120);
        unk_24.y = FX32_CONST(148);
    } else {
        unk_24.x = FX32_CONST(120);
        unk_24.y = FX32_CONST(171);
    }
    FrontEndScreen::enter(arg);
    unk_5C = data_020ffc5c->func_02095428();
    unk_58 = arg;
}

void NetworkWarningScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
}

void NetworkWarningScreen::updateScreen(int arg) {
    if (!data_020ffc5c->func_02095484() || unk_5C != data_020ffc5c->func_02095428()) {
        data_020ffc5c->func_020953c0(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    if (key == 1001) {
        goTo(unk_58, 2, 0, 0, 1);
        return;
    }
    if (key == 1000) {
        Unk_020f3618* s = data_020f3618;
        s->unk_B3 = 0;
        s->unk_B8 = 0;
        s->unk_B7 = 0;
        data_020ffc5c->func_020953c0(0);
        goTo(0x34, 2, 0, 0, 1);
    }
}
