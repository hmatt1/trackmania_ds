// Overlay 3, 0x02109ad4..0x0210a0f0 (.text), 0x0212180c..0x02121814 (.rodata), 0x02123cc4..0x02123dc4 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The control options menu: ControlOptionsScreen (index 10), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Two choice nodes: the hand (handChoice, "ControlRight"/"ControlLeft") and the rumble
// (rumbleChoice, "RumbleOn"/"RumbleOff", or only "RumbleNotFound" without a Rumble Pak). vf3 shows the player's profile
// (unk_0C, unk_0F); vf7 rumbles once when the rumble is turned on, and goes back to the options (6) on 1000 (keeping
// the choices: confirmed) or 1001; vf5 then writes them to the profile (profileSetRightHanded, profileSetRumble).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_02109ad4_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"
#include "rumble_pak.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* self, const char* name);
MenuNode* makeAButton(UiSpriteTable* self, u32 kind);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void profileSetRumble(Profile* self, u8 rumble);
void profileSetRightHanded(Profile* self, u8 rightHanded);

// NOTE: see the REVISIT at frontEndCyclePalette in src/unk_ov003_02111904.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}

// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp); NOTE: its real form, see the
// REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: ControlOptionsScreen: screen 10, the options' "OptionsControlOptionsButton": top
//   "FrontEnd/Screen/ControlsTopBG", title "ControlOptionsMenuTitle", "ControlHandedPrefix"
//   ("ControlRight"/"ControlLeft"), rumble "RumbleOn"/"RumbleOff"/"RumbleNotFound". Was Unk_ov003_0210a0b8.
struct ControlOptionsScreen : FrontEndScreen {
    u8 unk_58;
    u8 confirmed;  // EVIDENCE: set on 1000 (cleared on 1001); leave then writes the choices to the profile (profileSetRightHanded, profileSetRumble). Was unk_59.
    s32 padNode;  // EVIDENCE: the id of the node the pad is on (updateScreen keeps it). Was unk_5C.
    u32 lastRumbleChoice;  // EVIDENCE: rumbleChoice's choice last frame (from the profile at enter); going from 1 (off) to 0 (on) starts a test rumble. Was unk_60.
    Unk_Ptr<ChoiceNode> handChoice;  // EVIDENCE: the choice node "ControlHandedPrefix": "ControlRight"/"ControlLeft" (profile rightHanded). Was unk_64.
    Unk_Ptr<ChoiceNode> rumbleChoice;  // EVIDENCE: the choice node "RumblePrefix": "RumbleOn"/"RumbleOff" or "RumbleNotFound" (profile rumble). Was unk_68.
    s32 unk_6C[2];

    ControlOptionsScreen();
    virtual ~ControlOptionsScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights
static const fx32 s_ys[2] = {FX32_CONST(50), FX32_CONST(90)};

// The player's profile.
static inline Profile* Unk_ov003_02109ad4_profile() {
    SaveTables* saveTables_ = saveTables;
    return (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
}

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_02109ad4_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

ControlOptionsScreen::ControlOptionsScreen() : FrontEndScreen(10), unk_58(0), confirmed(0), padNode(0) {
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

ControlOptionsScreen::~ControlOptionsScreen() {}

void ControlOptionsScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    Profile* profile = Unk_ov003_02109ad4_profile();
    handChoice->setChoice(profile->rightHanded == 0);
    if (getRumblePak()->isInserted()) {
        rumbleChoice->setChoice(profile->rumble == 0);
    }
    lastRumbleChoice = profile->rumble == 0;
    for (int i = 0; i < 2; i++) {
        unk_6C[i] = -1;
    }
}

void ControlOptionsScreen::leave(int nextState) {
    if (confirmed != 0) {
        Profile* profile = Unk_ov003_02109ad4_profile();
        profileSetRightHanded(profile, handChoice->choice == 0);
        if (getRumblePak()->isInserted()) {
            profileSetRumble(profile, rumbleChoice->choice == 0);
        }
    }
    getRumblePak()->stopRumble();
    FrontEndScreen::leave(nextState);
}

void ControlOptionsScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1000:
        confirmed = 1;
        goTo(6, 0, 0, 0, 1);
        break;
    case 1001:
        confirmed = 0;
        goTo(6, 0, 0, 0, 1);
        break;
    case -1: {
        s32 id = Unk_ov003_02109ad4_id(getItemMenu().ptr);
        if (padNode != id) {
            padNode = id;
        }
        break;
    }
    }
    if (rumbleChoice.ptr != 0) {
        if (lastRumbleChoice == 1 && rumbleChoice->choice == 0) {
            RumblePulses pulses;
            pulses.pulseNum = 2;
            pulses.repeatNum = 1;
            pulses.pulses[0].onTime = pulses.pulses[0].offTime = 1500;
            // REVISIT: as the ROM stores them; pulses[1].offTime is left unset.
            pulses.pulses[1].onTime = pulses.pulses[0].offTime = 1500;
            pulses.restTime = 50000;
            getRumblePak()->startRumble(&pulses);
        }
        lastRumbleChoice = rumbleChoice->choice;
    }
    frontEndCyclePalette(this);
}

void ControlOptionsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "ControlOptionsMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    handChoice = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 2, 0, FX32_CONST(128));
    handChoice->setLabelByName("ControlHandedPrefix");
    handChoice->addChoiceByName("ControlRight");
    handChoice->addChoiceByName("ControlLeft");
    handChoice->wraps = 0;
    itemMenu_.ptr->addNode(choiceNodePtr(handChoice.ptr));
    rumbleChoice = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 2, 0, FX32_CONST(128));
    rumbleChoice->setLabelByName("RumblePrefix");
    if (getRumblePak()->isInserted()) {
        rumbleChoice->addChoiceByName("RumbleOn");
        rumbleChoice->addChoiceByName("RumbleOff");
    } else {
        rumbleChoice->addChoiceByName("RumbleNotFound");
    }
    itemMenu_.ptr->addNode(choiceNodePtr(rumbleChoice.ptr));
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

void ControlOptionsScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    handChoice = (ChoiceNode*)0;
    rumbleChoice = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* ControlOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* ControlOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/ControlsTopBG";
}

#include <nitro/codereset.h>

