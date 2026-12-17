// Overlay 3, 0x02100824..0x02100a00 (.text), 0x02121f80..0x021220a0 (.data): one translation unit, Thumb code but the
// copies of the inline functions (ARM).
//
// EditorMenuScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x67), derived from
// FrontEndMenuScreen (src/unk_ov003_0211fbb0.h): the editor menu. Its vf25 makes three items
// ("CreateChallengeButton" leading to 99, "LoadChallengeButton" 0x68, "ShareChallengeButton" 0x38), three shown, the
// first at y 7, step 26, back to screen 5 (the main menu), and sets the menu state's func_ov003_0211bcf8 value to -1;
// its vf8 adds the title "EditorMenuTitle"; its vf3 sets raceSetup->trackNumber to -1. The object starts with the
// copies of its inline functions (D1, vf10, vf11, D0), then its Thumb functions in the reverse of their order here.
// See docs/2026-12-10_object_ov003_02100824_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
struct Unk_027e0c00;
extern "C" {
extern Unk_020ffcac* data_020ffcac;
extern Unk_027e0c00* data_027e0c00;

Unk_0208e034* func_020acbd8(Unk_020ffcac* p, const char* s);

// data_027e0c00's functions (overlay 3, ARM)
void func_ov003_0211bcf8(Unk_027e0c00* o, s32 v);
}

// ---- the unit ----

// EVIDENCE: EditorMenuScreen: screen 0x67, the editor menu: top "FrontEnd/Screen/EditorTopBG", title
//   "EditorMenuTitle", items "CreateChallengeButton" (99), "LoadChallengeButton" (0x68), "ShareChallengeButton"
//   (0x38); the main menu's "EditorButton" leads to it. Was Unk_ov003_021009e8.
struct EditorMenuScreen : FrontEndMenuScreen {
    EditorMenuScreen();
    // REVISIT: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of the object).
    virtual ~EditorMenuScreen() {}
    virtual void enter(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/EditorTopBG"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericSixButtonBottomBG"; }
    virtual void makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p);
};

#include <nitro/codereset.h>

EditorMenuScreen::EditorMenuScreen() : FrontEndMenuScreen(0x67) {}

void EditorMenuScreen::enter(int arg) {
    FrontEndMenuScreen::enter(arg);
    raceSetup->trackNumber = -1;
}

void EditorMenuScreen::makeItems(Unk_ov003_0211113c_Items* items, Unk_ov003_0211113c_25* p) {
    items->push_back(Unk_020d1c4c("CreateChallengeButton", 99, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("LoadChallengeButton", 0x68, 0, 0, 0, 0));
    items->push_back(Unk_020d1c4c("ShareChallengeButton", 0x38, 0, 0, 0, 0));
    p->unk_04 = 5;
    p->unk_08 = 1;
    p->unk_0C = 0;
    p->unk_10 = 3;
    p->unk_18 = FX32_CONST(7);
    p->unk_1C = FX32_CONST(26);
    p->unk_14 = 1;
    func_ov003_0211bcf8(data_027e0c00, -1);
}

void EditorMenuScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    FrontEndMenuScreen::makeMenus(a, b);
    a.ptr->func_0209073c(func_020acbd8(data_020ffcac, "EditorMenuTitle"));
}
