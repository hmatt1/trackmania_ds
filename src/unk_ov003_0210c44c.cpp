// Overlay 3, 0x0210c44c..0x0210c654 (.text), 0x02124348..0x0212444c (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// The share menu ("ButtonShare" as its title): ShareMenuScreen (index 0x38), derived from FrontEndMenuScreen
// (src/unk_ov003_0211fbb0.h); the multiplayer menu's fourth item leads to it. Its vf25 makes two items,
// "ButtonSend" (to screen 0x46) and "ButtonReceive" (0x47), each with its unk_30..unk_38 set as the multiplayer
// menu's third item, three shown, back to the multiplayer menu (0x34) or, when the menu state's func_ov003_0211bd30
// gives 2, to 0x67 (kept in unk_10). vf3, vf5 and vf7 only call the base's.
// The object starts with the copies of the inline functions (vf27, vf10, vf11), then its Thumb functions in the
// reverse of their order here.
// See docs/2026-12-10_object_ov003_0210c44c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208e034* p);

// data_027e0c00's functions (overlay 3, ARM)
s32 func_ov003_0211bd30(Unk_027e0c00* o);
}

// ---- the unit ----

// EVIDENCE: ShareMenuScreen: screen 0x38: title "ButtonShare", items "ButtonSend" (0x46) and "ButtonReceive"
//   (0x47); the multiplayer menu's "ButtonShare" and the editor menu's "ShareChallengeButton" lead to it. Was
//   Unk_ov003_0210c63c.
struct ShareMenuScreen : FrontEndMenuScreen {
    // REVISIT: a slot of this class's own (FrontEndMenuScreen has 27, so it is slot 27 wherever it is declared);
    // what it is is not known. Declared first for the order of the copies (vf27, vf10, vf11).
    virtual BOOL vf27() { return FALSE; }

    ShareMenuScreen();
    virtual ~ShareMenuScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "Frontend/Screen/MultiPlayerTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual BOOL onItemChosen(int i);
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

ShareMenuScreen::ShareMenuScreen() : FrontEndMenuScreen(0x38) {}

ShareMenuScreen::~ShareMenuScreen() {}

void ShareMenuScreen::enter(int arg) {
    FrontEndMenuScreen::enter(arg);
}

void ShareMenuScreen::leave(int arg) {
    FrontEndMenuScreen::leave(arg);
}

void ShareMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("ButtonSend", 0x46, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ButtonReceive", 0x47, 0, 0, 0, 0));
    // REVISIT: as in src/unk_ov003_02104afc.cpp (both stored through one pointer to the Unk_Vec2 unk_34).
    Unk_Vec2* v = &(*items)[0].unk_34;
    v->x = 0x5000;
    v->y = 0x2000;
    (*items)[0].unk_30 = 1;
    v = &(*items)[1].unk_34;
    v->x = 0x5000;
    v->y = 0x2000;
    (*items)[1].unk_30 = 1;
    if (func_ov003_0211bd30(data_027e0c00) == 2) {
        prevScreen = 0x67;
    } else {
        prevScreen = 0x34;
    }
    p->unk_04 = prevScreen;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
}

BOOL ShareMenuScreen::onItemChosen(int i) {
    return TRUE;
}

void ShareMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    // REVISIT: as in src/unk_ov003_02104afc.cpp (the title kept in a counted pointer, passed through func_0208f868).
    Unk_Ptr<Unk_0208e034> title(func_020acbd8(data_020ffcac, "ButtonShare"));
    a.ptr->func_0209073c(func_0208f868(title.ptr));
}

void ShareMenuScreen::updateScreen(int arg) {
    FrontEndMenuScreen::updateScreen(arg);
}

