// Overlay 3, 0x02109098..0x02109380 (.text), 0x02121800..0x02121808 (.rodata), 0x02123984..0x02123a30 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The single card play's waiting screen: HostSettingsWaitScreen (index 0x3b), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). It shows "MultiCardTitle", the host's name and "NetWaitFor" until the wireless layer
// (data_020f35ec) brings the host's settings (message 2): they go to data_020f3618's unk_8DC, the challenge mode and
// the chosen challenges to the menu state (data_027e0c00), and it goes on to 0x5b. When the network layer loses the
// connection it goes to the network error screen (0x3c).
// The object starts with the implicit destructor's copies and those of vf10 and vf11 (ARM), then its other functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_02109098_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <string.h>

#include "unk_0203ff90.h"
#include "unk_0208a960.h"
#include "unk_020416bc.h"
#include "unk_020f35ec.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);

// data_027e0c00's functions (src/unk_ov003_0211bc88.cpp)
void func_ov003_0211bd38(Unk_027e0c00* o, s32 v);
void func_ov003_0211bd28(Unk_027e0c00* o, s32 v);
void func_ov003_0211bca8(Unk_027e0c00* o, int i, s32 v);
void func_ov003_0211bcc0(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

// EVIDENCE: HostSettingsWaitScreen: screen 0x3b: title "MultiCardTitle", the host's name and "NetWaitFor" until the
//   wireless layer brings the host's settings (message 2), then 0x5b; the lobby (0x35) goes to it. Was
//   Unk_ov003_02109368.
struct HostSettingsWaitScreen : FrontEndScreen {
    HostSettingsWaitScreen();
    // (no destructor declared: the implicit one puts its copies D1, D0 ahead of vf10's and vf11's, as in the ROM)
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();

    void func_021090e0();
};

// the texts' heights
static const fx32 s_ys[2] = {FX32_CONST(50), FX32_CONST(86)};

HostSettingsWaitScreen::HostSettingsWaitScreen() : FrontEndScreen(0x3b) {}

void HostSettingsWaitScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_020ffc08* m = data_020ffc08;
    unk_31 = 1;
    unk_32 = 1;
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "MultiCardTitle"));
    b.ptr->func_0209073c(func_02090fa4(m, data_020f3618->func_02041104(0)->unk_00, FX32_CONST(128), s_ys[1], 1, 1, 0,
                                       FX32_CONST(252)));
    b.ptr->func_0209073c(func_02091010(m, "NetWaitFor", FX32_CONST(128), s_ys[0], 0, 1, 0, FX32_CONST(252)));
}

void HostSettingsWaitScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    func_020d06f4().ptr->func_020901f8();
    if (!data_020ffc5c->func_02095484()) {
        data_020ffc5c->func_020953c0(0);
        goTo(0x3c, 2, 0, 0, 1);
        return;
    }
    func_021090e0();
}

void HostSettingsWaitScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {}

// Takes the host's settings (message 2) from the wireless layer, at most one a frame.
void HostSettingsWaitScreen::func_021090e0() {
    BOOL done = FALSE;
    u32 from;
    s32* msg = (s32*)data_020f35ec->vf20(&from);
    while (msg != 0) {
        if (*msg == 2) {
            Unk_020f3618_8DC* d = &data_020f3618->unk_8DC;
            memcpy(d, msg, sizeof(*d));
            done = TRUE;
            Unk_027e0c00* st = data_027e0c00;
            func_ov003_0211bd38(st, 3);
            func_ov003_0211bd28(st, 2);
            int n = 0;
            for (int i = 0; i < 5; i++) {
                if (d->unk_06[i] != -1) {
                    func_ov003_0211bca8(st, n, d->unk_06[i]);
                    n++;
                }
            }
            func_ov003_0211bcc0(st, n);
            goTo(0x5b, 2, 0, 0, 1);
        }
        data_020f35ec->vf21();
        if (done) {
            break;
        }
        msg = (s32*)data_020f35ec->vf20(&from);
    }
}

#include <nitro/code32.h>

inline const char* HostSettingsWaitScreen::bottomScreenBackground() {
    return "Frontend/Screen/GenericBlankButtonBG";
}

inline const char* HostSettingsWaitScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>
