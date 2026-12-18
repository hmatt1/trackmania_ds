// Overlay 3, 0x0210a0f0..0x0210a828 (.text), 0x02121814..0x02121824 (.rodata), 0x02123dc4..0x02123ef8 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The display options menu: DisplayOptionsScreen (index 11), derived from FrontEndScreen
// (src/unk_ov003_0211fbb0.h). Four choice nodes: the camera of each environment (stadiumCameraChoice, desertCameraChoice,
// rallyCameraChoice; "CameraTypeChase1"/"CameraTypeBumper"/"CameraTypeChase2") and the opponents' names (opponentNamesChoice,
// "OpponentNamesOn"/"OpponentNamesOff"). vf3 shows the player's profile (cameras[0..2], showOpponentNames); vf7 goes back to
// the options (6) on 1000 (keeping the choices: saveChoices) or 1001; vf5 then writes them to the profile
// (profileSetCamera, profileSetShowOpponentNames).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210a0f0_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "save_tables.h"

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
void profileSetShowOpponentNames(Profile* self, u8 showOpponentNames);
void profileSetCamera(Profile* self, u32 environment, s32 cameraChoice);

// NOTE: see the REVISIT at frontEndCyclePalette in src/unk_ov003_02111904.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}

// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp); NOTE: its real form, see the
// REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: DisplayOptionsScreen: screen 11, the options' "OptionsDisplayOptionsButton": top
//   "FrontEnd/Screen/DisplayTopBG", title "DisplayOptionsMenuTitle", a camera per environment ("StadiumCamera",
//   "CameraTypeChase1"..), "OpponentNamesOn"/"Off". Was Unk_ov003_0210a800.
struct DisplayOptionsScreen : FrontEndScreen {
    u8 saveChoices;  // EVIDENCE: set when leaving with node 1000; leave then writes the choices to the profile. Was unk_58.
    Unk_Ptr<ChoiceNode> stadiumCameraChoice;  // EVIDENCE: "StadiumCamera"; profileSetCamera(0). Was unk_5C.
    Unk_Ptr<ChoiceNode> desertCameraChoice;  // EVIDENCE: "DesertCamera"; profileSetCamera(1). Was unk_60.
    Unk_Ptr<ChoiceNode> rallyCameraChoice;  // EVIDENCE: "RallyCamera"; profileSetCamera(2). Was unk_64.
    Unk_Ptr<ChoiceNode> opponentNamesChoice;  // EVIDENCE: "OpponentNamesPrefix"; profileSetShowOpponentNames. Was unk_68.

    DisplayOptionsScreen();
    virtual ~DisplayOptionsScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights
static const fx32 s_ys[4] = {FX32_CONST(16), FX32_CONST(53), FX32_CONST(90), FX32_CONST(125)};

// The player's profile.
static inline Profile* Unk_ov003_0210a0f0_profile() {
    SaveTables* saveTables_ = saveTables;
    return (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
}

DisplayOptionsScreen::DisplayOptionsScreen() : FrontEndScreen(11), saveChoices(0) {}

DisplayOptionsScreen::~DisplayOptionsScreen() {}

void DisplayOptionsScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    Profile* profile = Unk_ov003_0210a0f0_profile();
    stadiumCameraChoice->setChoice(profile->cameras[0]);
    desertCameraChoice->setChoice(profile->cameras[1]);
    rallyCameraChoice->setChoice(profile->cameras[2]);
    opponentNamesChoice->setChoice(profile->showOpponentNames == 0);
}

void DisplayOptionsScreen::leave(int nextState) {
    if (saveChoices != 0) {
        Profile* profile = Unk_ov003_0210a0f0_profile();
        profileSetCamera(profile, 0, stadiumCameraChoice->choice);
        profileSetCamera(profile, 1, desertCameraChoice->choice);
        profileSetCamera(profile, 2, rallyCameraChoice->choice);
        profileSetShowOpponentNames(profile, opponentNamesChoice->choice == 0);
    }
    FrontEndScreen::leave(nextState);
}

void DisplayOptionsScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 key = getItemMenu().ptr->update();
    switch (key) {
    case 1000:
        saveChoices = 1;
        goTo(6, 0, 0, 0, 1);
        break;
    case 1001:
        saveChoices = 0;
        goTo(6, 0, 0, 0, 1);
        break;
    }
    frontEndCyclePalette(this);
}

void DisplayOptionsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "DisplayOptionsMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    stadiumCameraChoice = new ChoiceNode(FX32_CONST(128), s_ys[0], FX32_CONST(240), 0, 3, 0, FX32_CONST(128));
    stadiumCameraChoice->setLabelByName("StadiumCamera");
    stadiumCameraChoice->addChoiceByName("CameraTypeChase1");
    stadiumCameraChoice->addChoiceByName("CameraTypeBumper");
    stadiumCameraChoice->addChoiceByName("CameraTypeChase2");
    itemMenu_.ptr->addNode(choiceNodePtr(stadiumCameraChoice.ptr));
    desertCameraChoice = new ChoiceNode(FX32_CONST(128), s_ys[1], FX32_CONST(240), 1, 3, 0, FX32_CONST(128));
    desertCameraChoice->setLabelByName("DesertCamera");
    desertCameraChoice->addChoiceByName("CameraTypeChase1");
    desertCameraChoice->addChoiceByName("CameraTypeBumper");
    desertCameraChoice->addChoiceByName("CameraTypeChase2");
    itemMenu_.ptr->addNode(choiceNodePtr(desertCameraChoice.ptr));
    rallyCameraChoice = new ChoiceNode(FX32_CONST(128), s_ys[2], FX32_CONST(240), 2, 3, 0, FX32_CONST(128));
    rallyCameraChoice->setLabelByName("RallyCamera");
    rallyCameraChoice->addChoiceByName("CameraTypeChase1");
    rallyCameraChoice->addChoiceByName("CameraTypeBumper");
    rallyCameraChoice->addChoiceByName("CameraTypeChase2");
    itemMenu_.ptr->addNode(choiceNodePtr(rallyCameraChoice.ptr));
    opponentNamesChoice = new ChoiceNode(FX32_CONST(128), s_ys[3], FX32_CONST(240), 3, 2, 0, FX32_CONST(128));
    opponentNamesChoice->setLabelByName("OpponentNamesPrefix");
    opponentNamesChoice->addChoiceByName("OpponentNamesOn");
    opponentNamesChoice->addChoiceByName("OpponentNamesOff");
    itemMenu_.ptr->addNode(choiceNodePtr(opponentNamesChoice.ptr));
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

void DisplayOptionsScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    stadiumCameraChoice = (ChoiceNode*)0;
    desertCameraChoice = (ChoiceNode*)0;
    rallyCameraChoice = (ChoiceNode*)0;
    opponentNamesChoice = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* DisplayOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* DisplayOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/DisplayTopBG";
}

#include <nitro/codereset.h>

