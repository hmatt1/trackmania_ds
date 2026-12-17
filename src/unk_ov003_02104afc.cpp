// Overlay 3, 0x02104afc..0x02104d2c (.text), 0x02123394..0x021234c0 (.data): one translation unit, Thumb code but the
// copies of vf10 and vf11 (ARM).
//
// MultiplayerMenuScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x34), derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h): the multiplayer menu. Its vf25 makes four items ("ButtonHotseat"
// leading to 0x39, "ButtonMultiCardPlay" 0x36, "ButtonSingleCardPlay" 0x35, "ButtonShare" 0x38; the third with its
// unk_30..unk_38 set), four shown, the first at y 7, step 26, back to screen 5 (the main menu); its vf23 writes 3 to
// the menu state, and for the third item 3 to screen 0x35's unk_5C; its vf8 adds the title "MultiplayerTitle". Like
// the statistics menu (src/unk_ov003_0210c654.cpp) it declares no destructor: the implicit one's copies (D1, D0,
// Thumb) come first, then the copies of vf10 and vf11 (ARM, inline functions defined out of the class in an ARM block
// at the end, vf11 first for the order of their strings), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02104afc_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_02042aa4.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: screen 0x35 (the single card play screen); only its unk_5C is known.
struct Unk_ov003_02104b44_35 {
    u8 unk_00[0x5c];
    s32 unk_5C;
};

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bd38(Unk_027e0c00* o, int v);
}

// ---- the unit ----

// EVIDENCE: MultiplayerMenuScreen: screen 0x34, the multiplayer menu: top "Frontend/Screen/MultiPlayerTopBG", title
//   "MultiplayerTitle", items "ButtonHotseat" (0x39), "ButtonMultiCardPlay" (0x36), "ButtonSingleCardPlay" (0x35),
//   "ButtonShare" (0x38); the main menu's "NetworkButton" leads to it. Was Unk_ov003_02104d14.
struct MultiplayerMenuScreen : FrontEndMenuScreen {
    MultiplayerMenuScreen();
    virtual void enter(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

MultiplayerMenuScreen::MultiplayerMenuScreen() : FrontEndMenuScreen(0x34) {}

void MultiplayerMenuScreen::enter(int arg) {
    FrontEndMenuScreen::enter(arg);
}

void MultiplayerMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    // REVISIT: the title is kept in a counted pointer and passed through func_0208f868, unlike the other menus.
    Unk_Ptr<Unk_0208e034> title(func_020acbd8(data_020ffcac, "MultiplayerTitle"));
    a.ptr->func_0209073c(func_0208f868(title.ptr));
}

void MultiplayerMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("ButtonHotseat", 0x39, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ButtonMultiCardPlay", 0x36, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ButtonSingleCardPlay", 0x35, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ButtonShare", 0x38, 0, 0, 0, 0));
    // REVISIT: both stored through one pointer to unk_34 (an Unk_Vec2, src/unk_020d1c4c.h); perhaps set by an inline
    // function.
    Unk_Vec2* v = &(*items)[2].unk_34;
    v->x = 0x5000;
    v->y = 0x2000;
    (*items)[2].unk_30 = 1;
    p->unk_04 = 5;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 4;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

BOOL MultiplayerMenuScreen::onItemChosen(int i) {
    if (i == 2) {
        ((Unk_ov003_02104b44_35*)stateMachine->getState(0x35))->unk_5C = 3;
    }
    func_ov003_0211bd38(data_027e0c00, 3);
    return TRUE;
}

#include <nitro/code32.h>

inline const char* MultiplayerMenuScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericSixButtonBottomBG";
}

inline const char* MultiplayerMenuScreen::topScreenBackground() {
    return "Frontend/Screen/MultiPlayerTopBG";
}

#include <nitro/codereset.h>
