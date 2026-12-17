// Overlay 3, 0x02109ad4..0x0210a0f0 (.text), 0x0212180c..0x02121814 (.rodata), 0x02123cc4..0x02123dc4 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The control options menu: ControlOptionsScreen (index 10), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Two choice nodes: the hand (unk_64, "ControlRight"/"ControlLeft") and the rumble
// (unk_68, "RumbleOn"/"RumbleOff", or only "RumbleNotFound" without a Rumble Pak). vf3 shows the player's profile
// (unk_0C, unk_0F); vf7 rumbles once when the rumble is turned on, and goes back to the options (6) on 1000 (keeping
// the choices: unk_59) or 1001; vf5 then writes them to the profile (profileSetRightHanded, profileSetRumble).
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

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* p);
void profileSetRumble(Profile* p, u8 v);
void profileSetRightHanded(Profile* p, u8 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void frontEndCyclePalette(FrontEndScreen* p);
}

// REVISIT: see src/unk_020c2230.cpp.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* p);

// ---- the unit ----

// EVIDENCE: ControlOptionsScreen: screen 10, the options' "OptionsControlOptionsButton": top
//   "FrontEnd/Screen/ControlsTopBG", title "ControlOptionsMenuTitle", "ControlHandedPrefix"
//   ("ControlRight"/"ControlLeft"), rumble "RumbleOn"/"RumbleOff"/"RumbleNotFound". Was Unk_ov003_0210a0b8.
struct ControlOptionsScreen : FrontEndScreen {
    u8 unk_58;
    u8 unk_59;                     // leaving with 1000: write the choices to the profile
    s32 unk_5C;                    // the node the pad is on
    u32 unk_60;                    // the rumble was on (the choice shown 0)
    Unk_Ptr<ChoiceNode> unk_64;  // the hand
    Unk_Ptr<ChoiceNode> unk_68;  // the rumble
    s32 unk_6C[2];

    ControlOptionsScreen();
    virtual ~ControlOptionsScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights
static const fx32 s_ys[2] = {FX32_CONST(50), FX32_CONST(90)};

// The player's profile.
static inline Profile* Unk_ov003_02109ad4_profile() {
    SaveTables* q = saveTables;
    return (Profile*)q->tables[q->profile * 3].table;
}

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_02109ad4_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

ControlOptionsScreen::ControlOptionsScreen() : FrontEndScreen(10), unk_58(0), unk_59(0), unk_5C(0) {
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

ControlOptionsScreen::~ControlOptionsScreen() {}

void ControlOptionsScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    Profile* p = Unk_ov003_02109ad4_profile();
    unk_64->setChoice(p->rightHanded == 0);
    if (getRumblePak()->isInserted()) {
        unk_68->setChoice(p->rumble == 0);
    }
    unk_60 = p->rumble == 0;
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

void ControlOptionsScreen::leave(int arg) {
    if (unk_59 != 0) {
        Profile* p = Unk_ov003_02109ad4_profile();
        profileSetRightHanded(p, unk_64->choice == 0);
        if (getRumblePak()->isInserted()) {
            profileSetRumble(p, unk_68->choice == 0);
        }
    }
    getRumblePak()->stopRumble();
    FrontEndScreen::leave(arg);
}

void ControlOptionsScreen::updateScreen(int arg) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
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
        s32 id = Unk_ov003_02109ad4_id(getItemMenu().ptr);
        if (unk_5C != id) {
            unk_5C = id;
        }
        break;
    }
    }
    if (unk_68.ptr != 0) {
        if (unk_60 == 1 && unk_68->choice == 0) {
            RumblePulses p;
            p.pulseNum = 2;
            p.repeatNum = 1;
            p.pulses[0].onTime = p.pulses[0].offTime = 1500;
            // REVISIT: as the ROM stores them; pulses[1].offTime is left unset.
            p.pulses[1].onTime = p.pulses[0].offTime = 1500;
            p.restTime = 50000;
            getRumblePak()->startRumble(&p);
        }
        unk_60 = unk_68->choice;
    }
    frontEndCyclePalette(this);
}

void ControlOptionsScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "ControlOptionsMenuTitle");
    a.ptr->addNode(toNodePtr(title.get()));
    unk_64 = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    unk_64->setLabelByName("ControlHandedPrefix");
    unk_64->addChoiceByName("ControlRight");
    unk_64->addChoiceByName("ControlLeft");
    unk_64->wraps = 0;
    b.ptr->addNode(choiceNodePtr(unk_64.ptr));
    unk_68 = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 2, 0, FX32_CONST(128));
    unk_68->setLabelByName("RumblePrefix");
    if (getRumblePak()->isInserted()) {
        unk_68->addChoiceByName("RumbleOn");
        unk_68->addChoiceByName("RumbleOff");
    } else {
        unk_68->addChoiceByName("RumbleNotFound");
    }
    b.ptr->addNode(choiceNodePtr(unk_68.ptr));
    b.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    b.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

void ControlOptionsScreen::freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    unk_64 = (ChoiceNode*)0;
    unk_68 = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* ControlOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* ControlOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/ControlsTopBG";
}

#include <nitro/codereset.h>
