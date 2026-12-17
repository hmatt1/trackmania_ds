// Overlay 3, 0x02104d2c..0x02104fa8 (.text), 0x021234c0..0x02123588 (.data): one translation unit, Thumb code but the
// copies of vf10 and vf11 (ARM).
//
// The network error screen: NetworkErrorScreen (index 0x3c), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Its vf8 shows "NetworkErrorTitle" and, while the wireless layer's vf6 is set,
// "NetError"; otherwise "NetErrorOkWifi" (the network layer on its second backend) or "NetErrorOk" and the OK button
// (func_020acddc(.., 0x17)), on which vf7 clears three of the network game's flags and goes back to the multiplayer
// menu (0x34). Like the multiplayer menu (src/unk_ov003_02104afc.cpp) it declares no destructor: the implicit one's
// copies (D1, D0, Thumb) come first, then the copies of vf10 and vf11 (ARM, inline functions defined out of the class
// in an ARM block at the end, vf11 first), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02104d2c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0203ff90.h"
#include "unk_020416bc.h"
#include "unk_020f35ec.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_020ffc08;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_020ffc08* data_020ffc08;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208e034* func_020acddc(Unk_020ffcac* p, u32 kind);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

// EVIDENCE: NetworkErrorScreen: screen 0x3c: "NetworkErrorTitle", "NetError"/"NetErrorOk"/"NetErrorOkWifi"; the
//   network screens go to it when the connection is lost; OK goes back to 0x34. Was Unk_ov003_02104f90.
struct NetworkErrorScreen : FrontEndScreen {
    NetworkErrorScreen();
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

NetworkErrorScreen::NetworkErrorScreen() : FrontEndScreen(0x3c) {}

void NetworkErrorScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffcac* c = data_020ffcac;
    a.ptr->func_0209073c(func_020acbd8(c, "NetworkErrorTitle"));
    if (data_020f35ec->vf6()) {
        b.ptr->func_0209073c(
            func_02091010(data_020ffc08, "NetError", FX32_CONST(128), FX32_CONST(78), 1, 1, 0, FX32_CONST(252)));
    } else {
        const char* ok = data_020ffc5c->unk_00 != 0 ? "NetErrorOkWifi" : "NetErrorOk";
        b.ptr->func_0209073c(
            func_02091010(data_020ffc08, ok, FX32_CONST(128), FX32_CONST(82), 1, 1, 0, FX32_CONST(252)));
        b.ptr->func_0209073c(func_020acddc(c, 0x17));
    }
}

void NetworkErrorScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 r = func_020d06f4().ptr->func_020901f8();
    if (!data_020f35ec->vf6() && r == 1000) {
        Unk_020f3618* s = data_020f3618;
        s->unk_B3 = 0;
        s->unk_B8 = 0;
        s->unk_B7 = 0;
        goTo(0x34, 0, 0, 0, 1);
    }
}

#include <nitro/code32.h>

inline const char* NetworkErrorScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* NetworkErrorScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>
