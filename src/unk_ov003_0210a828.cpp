// Overlay 3, 0x0210a828..0x0210abf0 (.text), 0x02121824..0x02121838 (.rodata), 0x02123ef8..0x02123fd8 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The sound menu: SoundOptionsScreen (index 9), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h). One
// choice node (unk_5C): the sound mode ("SoundModeStereo"/"SoundModeSurround"/"SoundModeHeadphones"). vf3 shows the
// player's profile (unk_28); vf7 goes back to the options (6) on 1000 (keeping the choice: unk_58) or 1001; vf5 then
// writes it to the profile (func_020af9bc) and gives the sound object (data_020f35d8) its output mode (vf23).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210a828_notes.md. Names are placeholders except where the code shows what a thing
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
void func_020af9bc(Unk_020b00a4* p, s32 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}

// REVISIT: see src/unk_020c2230.cpp.
Unk_Ptr<Unk_0208e034> func_020c4198(Unk_0208f1e8* p);

// ---- the unit ----

// EVIDENCE: SoundOptionsScreen: screen 9, the options' "OptionsSoundButton": top "FrontEnd/Screen/SoundTopBG",
//   title "AudioMenuTitle", "SoundModePrefix" ("SoundModeStereo"/"Surround"/"Headphones"). Was Unk_ov003_0210abd0.
struct SoundOptionsScreen : FrontEndScreen {
    u8 unk_58;                     // leaving with 1000: write the choice to the profile
    Unk_Ptr<Unk_0208f1e8> unk_5C;  // the sound mode

    SoundOptionsScreen();
    virtual ~SoundOptionsScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights (only the third is used)
static const fx32 s_ys[5] = {FX32_CONST(10), FX32_CONST(39), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

// The player's profile.
static inline Unk_020b00a4* Unk_ov003_0210a828_profile() {
    SaveTables* q = saveTables;
    return (Unk_020b00a4*)q->tables[q->profile * 3].table;
}

SoundOptionsScreen::SoundOptionsScreen() : FrontEndScreen(9), unk_58(0) {}

SoundOptionsScreen::~SoundOptionsScreen() {}

void SoundOptionsScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    unk_5C->func_0208ea54(Unk_ov003_0210a828_profile()->unk_28);
}

void SoundOptionsScreen::leave(int arg) {
    if (unk_58 != 0) {
        Unk_020b00a4* p = Unk_ov003_0210a828_profile();
        func_020af9bc(p, unk_5C->unk_A0);
        int mode = 1;
        switch (p->unk_28) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        data_020f35d8->vf23(mode);
    }
    FrontEndScreen::leave(arg);
}

void SoundOptionsScreen::updateScreen(int arg) {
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

void SoundOptionsScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    Unk_Ptr<Unk_0208e034> title = func_020acbd8(data_020ffcac, "AudioMenuTitle");
    a.ptr->func_0209073c(func_0208f868(title.get()));
    unk_5C = new Unk_0208f1e8(FX32_CONST(128), s_ys[2], FX32_CONST(240), 4, 2, 0, FX32_CONST(128));
    unk_5C->func_0208f024("SoundModePrefix");
    unk_5C->func_0208ef8c("SoundModeStereo");
    unk_5C->func_0208ef8c("SoundModeSurround");
    unk_5C->func_0208ef8c("SoundModeHeadphones");
    b.ptr->func_0209073c(func_020c4198(unk_5C.ptr));
    b.ptr->func_0209073c(func_020acddc(data_020ffcac, 0x17));
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
}

void SoundOptionsScreen::freeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    unk_5C = (Unk_0208f1e8*)0;
}

#include <nitro/code32.h>

inline const char* SoundOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* SoundOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/SoundTopBG";
}

#include <nitro/codereset.h>
