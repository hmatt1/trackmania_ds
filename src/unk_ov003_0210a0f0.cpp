// Overlay 3, 0x0210a0f0..0x0210a828 (.text), 0x02121814..0x02121824 (.rodata), 0x02123dc4..0x02123ef8 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The display options menu: DisplayOptionsScreen (index 11), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Four choice nodes: the camera of each environment (unk_5C stadium, unk_60 desert,
// unk_64 rally; "CameraTypeChase1"/"CameraTypeBumper"/"CameraTypeChase2") and the opponents' names (unk_68,
// "OpponentNamesOn"/"OpponentNamesOff"). vf3 shows the player's profile (unk_14[0..2], unk_20[2]); vf7 goes back to
// the options (6) on 1000 (keeping the choices: unk_58) or 1001; vf5 then writes them to the profile
// (func_020af9ec, func_020af9d4).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210a0f0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042600.h"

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
void func_020af9d4(Unk_020b00a4* p, u8 v);
void func_020af9ec(Unk_020b00a4* p, u32 i, s32 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}

// REVISIT: see src/unk_020c2230.cpp.
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: DisplayOptionsScreen: screen 11, the options' "OptionsDisplayOptionsButton": top
//   "FrontEnd/Screen/DisplayTopBG", title "DisplayOptionsMenuTitle", a camera per environment ("StadiumCamera",
//   "CameraTypeChase1"..), "OpponentNamesOn"/"Off". Was Unk_ov003_0210a800.
struct DisplayOptionsScreen : FrontEndScreen {
    u8 unk_58;                     // leaving with 1000: write the choices to the profile
    Unk_Ptr<Unk_0208f1e8> unk_5C;  // the stadium's camera
    Unk_Ptr<Unk_0208f1e8> unk_60;  // the desert's camera
    Unk_Ptr<Unk_0208f1e8> unk_64;  // the rally's camera
    Unk_Ptr<Unk_0208f1e8> unk_68;  // the opponents' names

    DisplayOptionsScreen();
    virtual ~DisplayOptionsScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights
static const fx32 s_ys[4] = {FX32_CONST(16), FX32_CONST(53), FX32_CONST(90), FX32_CONST(125)};

// The player's profile.
static inline Unk_020b00a4* Unk_ov003_0210a0f0_profile() {
    SaveTables* q = saveTables;
    return (Unk_020b00a4*)q->tables[q->profile * 3].table;
}

DisplayOptionsScreen::DisplayOptionsScreen() : FrontEndScreen(11), unk_58(0) {}

DisplayOptionsScreen::~DisplayOptionsScreen() {}

void DisplayOptionsScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    Unk_020b00a4* p = Unk_ov003_0210a0f0_profile();
    unk_5C->func_0208ea54(p->unk_14[0]);
    unk_60->func_0208ea54(p->unk_14[1]);
    unk_64->func_0208ea54(p->unk_14[2]);
    unk_68->func_0208ea54(p->unk_20[2] == 0);
}

void DisplayOptionsScreen::leave(int arg) {
    if (unk_58 != 0) {
        Unk_020b00a4* p = Unk_ov003_0210a0f0_profile();
        func_020af9ec(p, 0, unk_5C->unk_A0);
        func_020af9ec(p, 1, unk_60->unk_A0);
        func_020af9ec(p, 2, unk_64->unk_A0);
        func_020af9d4(p, unk_68->unk_A0 == 0);
    }
    FrontEndScreen::leave(arg);
}

void DisplayOptionsScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 key = func_020d06f4().ptr->func_020901f8();
    switch (key) {
    case 1000:
        unk_58 = 1;
        goTo(6, 0, 0, 0, 1);
        break;
    case 1001:
        unk_58 = 0;
        goTo(6, 0, 0, 0, 1);
        break;
    }
    func_ov003_02111908(this);
}

void DisplayOptionsScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "DisplayOptionsMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));
    unk_5C = new Unk_0208f1e8(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 3, 0, FX32_CONST(128));
    unk_5C->func_0208f024("StadiumCamera");
    unk_5C->func_0208ef8c("CameraTypeChase1");
    unk_5C->func_0208ef8c("CameraTypeBumper");
    unk_5C->func_0208ef8c("CameraTypeChase2");
    b.ptr->func_0209073c(func_020c4198(unk_5C.ptr));
    unk_60 = new Unk_0208f1e8(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 3, 0, FX32_CONST(128));
    unk_60->func_0208f024("DesertCamera");
    unk_60->func_0208ef8c("CameraTypeChase1");
    unk_60->func_0208ef8c("CameraTypeBumper");
    unk_60->func_0208ef8c("CameraTypeChase2");
    b.ptr->func_0209073c(func_020c4198(unk_60.ptr));
    unk_64 = new Unk_0208f1e8(FX32_CONST(128), s_ys[2], FX32_CONST(240), 2, 3, 0, FX32_CONST(128));
    unk_64->func_0208f024("RallyCamera");
    unk_64->func_0208ef8c("CameraTypeChase1");
    unk_64->func_0208ef8c("CameraTypeBumper");
    unk_64->func_0208ef8c("CameraTypeChase2");
    b.ptr->func_0209073c(func_020c4198(unk_64.ptr));
    unk_68 = new Unk_0208f1e8(FX32_CONST(128), s_ys[3], FX32_CONST(240), 3, 2, 0, FX32_CONST(128));
    unk_68->func_0208f024("OpponentNamesPrefix");
    unk_68->func_0208ef8c("OpponentNamesOn");
    unk_68->func_0208ef8c("OpponentNamesOff");
    b.ptr->func_0209073c(func_020c4198(unk_68.ptr));
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 0x17));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
}

void DisplayOptionsScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_5C = (Unk_0208f1e8*)0;
    unk_60 = (Unk_0208f1e8*)0;
    unk_64 = (Unk_0208f1e8*)0;
    unk_68 = (Unk_0208f1e8*)0;
}

#include <nitro/code32.h>

inline const char* DisplayOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* DisplayOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/DisplayTopBG";
}

#include <nitro/codereset.h>
