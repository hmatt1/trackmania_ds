// Overlay 3, 0x0210a828..0x0210abf0 (.text), 0x02121824..0x02121838 (.rodata), 0x02123ef8..0x02123fd8 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The sound menu: SoundOptionsScreen (index 9), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h). One
// choice node (soundModeChoice): the sound mode ("SoundModeStereo"/"SoundModeSurround"/"SoundModeHeadphones"). enter shows the
// player's profile (unk_28); vf7 goes back to the options (6) on 1000 (keeping the choice: confirmed) or 1001; leave then
// writes it to the profile (profileSetSoundMode) and gives the sound object (soundSystem) its output mode (setSoundMode).
// The object starts with the copies of vf10 and vf11 (ARM), then its Thumb functions in the reverse of their order
// here.
// See docs/2026-12-10_object_ov003_0210a828_notes.md. Names are placeholders except where the code shows what a thing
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
void profileSetSoundMode(Profile* self, s32 soundMode);

// NOTE: see the REVISIT at frontEndCyclePalette in src/unk_ov003_02111904.cpp.
void frontEndCyclePalette(FrontEndScreen* self);
}

// The counted pointer to the node from a choice node's (ARM, src/unk_020c2230.cpp); NOTE: its real form, see the
// REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> choiceNodePtr(ChoiceNode* choice);

// ---- the unit ----

// EVIDENCE: SoundOptionsScreen: screen 9, the options' "OptionsSoundButton": top "FrontEnd/Screen/SoundTopBG",
//   title "AudioMenuTitle", "SoundModePrefix" ("SoundModeStereo"/"Surround"/"Headphones"). Was Unk_ov003_0210abd0.
struct SoundOptionsScreen : FrontEndScreen {
    u8 confirmed;  // EVIDENCE: set on 1000 (cleared on 1001); leave then writes the choice to the profile (profileSetSoundMode). Was unk_58.
    Unk_Ptr<ChoiceNode> soundModeChoice;  // EVIDENCE: the choice node "SoundModePrefix": "SoundModeStereo"/"SoundModeSurround"/"SoundModeHeadphones" (profile soundMode). Was unk_5C.

    SoundOptionsScreen();
    virtual ~SoundOptionsScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual void freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights (only the third is used)
static const fx32 s_ys[5] = {FX32_CONST(10), FX32_CONST(39), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

// The player's profile.
static inline Profile* Unk_ov003_0210a828_profile() {
    SaveTables* saveTables_ = saveTables;
    return (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
}

SoundOptionsScreen::SoundOptionsScreen() : FrontEndScreen(9), confirmed(0) {}

SoundOptionsScreen::~SoundOptionsScreen() {}

void SoundOptionsScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
    soundModeChoice->setChoice(Unk_ov003_0210a828_profile()->soundMode);
}

void SoundOptionsScreen::leave(int nextState) {
    if (confirmed != 0) {
        Profile* profile = Unk_ov003_0210a828_profile();
        profileSetSoundMode(profile, soundModeChoice->choice);
        int mode = 1;
        switch (profile->soundMode) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        soundSystem->setSoundMode(mode);
    }
    FrontEndScreen::leave(nextState);
}

void SoundOptionsScreen::updateScreen(int frames) {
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
    }
    frontEndCyclePalette(this);
}

void SoundOptionsScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "AudioMenuTitle");
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    soundModeChoice = new ChoiceNode(FX32_CONST(128), s_ys[2], FX32_CONST(240), 4, 2, 0, FX32_CONST(128));
    soundModeChoice->setLabelByName("SoundModePrefix");
    soundModeChoice->addChoiceByName("SoundModeStereo");
    soundModeChoice->addChoiceByName("SoundModeSurround");
    soundModeChoice->addChoiceByName("SoundModeHeadphones");
    itemMenu_.ptr->addNode(choiceNodePtr(soundModeChoice.ptr));
    itemMenu_.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

void SoundOptionsScreen::freeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    soundModeChoice = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* SoundOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* SoundOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/SoundTopBG";
}

#include <nitro/codereset.h>

