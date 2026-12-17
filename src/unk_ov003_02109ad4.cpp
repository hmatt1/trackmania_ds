// Overlay 3, 0x02109ad4..0x0210a0f0 (.text), 0x0212180c..0x02121814 (.rodata), 0x02123cc4..0x02123dc4 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The control options menu: ControlOptionsScreen (index 10), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Two choice nodes: the hand (unk_64, "ControlRight"/"ControlLeft") and the rumble
// (unk_68, "RumbleOn"/"RumbleOff", or only "RumbleNotFound" without a Rumble Pak). vf3 shows the player's profile
// (unk_0C, unk_0F); vf7 rumbles once when the rumble is turned on, and goes back to the options (6) on 1000 (keeping
// the choices: unk_59) or 1001; vf5 then writes them to the profile (func_020afa20, func_020afa08).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02109ad4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"
#include "unk_02091cd0.h"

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
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);
void func_020afa08(Unk_020b00a4* p, u8 v);
void func_020afa20(Unk_020b00a4* p, u8 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}

// REVISIT: see src/unk_020c2230.cpp.
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: ControlOptionsScreen: screen 10, the options' "OptionsControlOptionsButton": top
//   "FrontEnd/Screen/ControlsTopBG", title "ControlOptionsMenuTitle", "ControlHandedPrefix"
//   ("ControlRight"/"ControlLeft"), rumble "RumbleOn"/"RumbleOff"/"RumbleNotFound". Was Unk_ov003_0210a0b8.
struct ControlOptionsScreen : FrontEndScreen {
    u8 unk_58;
    u8 unk_59;                     // leaving with 1000: write the choices to the profile
    s32 unk_5C;                    // the node the pad is on
    u32 unk_60;                    // the rumble was on (the choice shown 0)
    Unk_Ptr<Unk_0208f1e8> unk_64;  // the hand
    Unk_Ptr<Unk_0208f1e8> unk_68;  // the rumble
    s32 unk_6C[2];

    ControlOptionsScreen();
    virtual ~ControlOptionsScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights
static const fx32 s_ys[2] = {FX32_CONST(50), FX32_CONST(90)};

// The player's profile.
static inline Unk_020b00a4* Unk_ov003_02109ad4_profile() {
    SaveTables* q = saveTables;
    return (Unk_020b00a4*)q->tables[q->profile * 3].table;
}

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_02109ad4_id(Unk_02090a08* tree) {
    Unk_020ba574_Ptr<Unk_0208e034> n = tree->func_020ba574();
    return n.ptr != 0 ? n->unk_08 : -1;
}

ControlOptionsScreen::ControlOptionsScreen() : FrontEndScreen(10), unk_58(0), unk_59(0), unk_5C(0) {
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

ControlOptionsScreen::~ControlOptionsScreen() {}

void ControlOptionsScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    Unk_020b00a4* p = Unk_ov003_02109ad4_profile();
    unk_64->func_0208ea54(p->unk_0C == 0);
    if (Unk_02091cd0_get()->vf4()) {
        unk_68->func_0208ea54(p->unk_0F == 0);
    }
    unk_60 = p->unk_0F == 0;
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

void ControlOptionsScreen::leave(int arg) {
    if (unk_59 != 0) {
        Unk_020b00a4* p = Unk_ov003_02109ad4_profile();
        func_020afa20(p, unk_64->unk_A0 == 0);
        if (Unk_02091cd0_get()->vf4()) {
            func_020afa08(p, unk_68->unk_A0 == 0);
        }
    }
    Unk_02091cd0_get()->vf3();
    FrontEndScreen::leave(arg);
}

void ControlOptionsScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    switch (key) {
    case 1000:
        unk_59 = 1;
        goTo(6, 0, 0, 0, 1);
        break;
    case 1001:
        unk_59 = 0;
        goTo(6, 0, 0, 0, 1);
        break;
    case -1: {
        s32 id = Unk_ov003_02109ad4_id(func_020d06f4().ptr);
        if (unk_5C != id) {
            unk_5C = id;
        }
        break;
    }
    }
    if (unk_68.ptr != 0) {
        if (unk_60 == 1 && unk_68->unk_A0 == 0) {
            Unk_02091cd0_Pulses p;
            p.unk_00 = 2;
            p.unk_34 = 1;
            p.unk_04[0].unk_00 = p.unk_04[0].unk_04 = 1500;
            // REVISIT: as the ROM stores them; unk_04[1].unk_04 is left unset.
            p.unk_04[1].unk_00 = p.unk_04[0].unk_04 = 1500;
            p.unk_38 = 50000;
            Unk_02091cd0_get()->vf2(&p);
        }
        unk_60 = unk_68->unk_A0;
    }
    func_ov003_02111908(this);
}

void ControlOptionsScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "ControlOptionsMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));
    unk_64 = new Unk_0208f1e8(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    unk_64->func_0208f024("ControlHandedPrefix");
    unk_64->func_0208ef8c("ControlRight");
    unk_64->func_0208ef8c("ControlLeft");
    unk_64->unk_52 = 0;
    b.ptr->func_0209073c(func_020c4198(unk_64.ptr));
    unk_68 = new Unk_0208f1e8(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 2, 0, FX32_CONST(128));
    unk_68->func_0208f024("RumblePrefix");
    if (Unk_02091cd0_get()->vf4()) {
        unk_68->func_0208ef8c("RumbleOn");
        unk_68->func_0208ef8c("RumbleOff");
    } else {
        unk_68->func_0208ef8c("RumbleNotFound");
    }
    b.ptr->func_0209073c(func_020c4198(unk_68.ptr));
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 0x17));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
}

void ControlOptionsScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_64 = (Unk_0208f1e8*)0;
    unk_68 = (Unk_0208f1e8*)0;
}

#include <nitro/code32.h>

inline const char* ControlOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* ControlOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/ControlsTopBG";
}

#include <nitro/codereset.h>
