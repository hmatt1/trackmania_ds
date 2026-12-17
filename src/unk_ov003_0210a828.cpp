// Overlay 3, 0x0210a828..0x0210abf0 (.text), 0x02121824..0x02121838 (.rodata), 0x02123ef8..0x02123fd8 (.data): one
// translation unit, Thumb code but the copies of vf10 and vf11 (ARM).
//
// The sound menu: SoundOptionsScreen (index 9), derived from FrontEndScreen (src/unk_ov003_0211fbb0.h). One
// choice node (unk_5C): the sound mode ("SoundModeStereo"/"SoundModeSurround"/"SoundModeHeadphones"). vf3 shows the
// player's profile (unk_28); vf7 goes back to the options (6) on 1000 (keeping the choice: unk_58) or 1001; vf5 then
// writes it to the profile (profileSetSoundMode) and gives the sound object (soundSystem) its output mode (setSoundMode).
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

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

MenuNode* makeFittedTextByName(UiSpriteTable* p, const char* s);
MenuNode* makeAButton(UiSpriteTable* p, u32 kind);
MenuNode* makeBButton(UiSpriteTable* p, u32 kind);
// REVISIT: see src/unk_020c6010.cpp; 0x0208f868's real form is not known.
Unk_Ptr<MenuNode> func_0208f868(MenuNode* p);
void profileSetSoundMode(Profile* p, s32 v);

// REVISIT: a non-virtual function of FrontEndScreen (its object, Thumb); its real form is not known.
void func_ov003_02111908(FrontEndScreen* p);
}

// REVISIT: see src/unk_020c2230.cpp.
Unk_Ptr<MenuNode> func_020c4198(ChoiceNode* p);

// ---- the unit ----

// EVIDENCE: SoundOptionsScreen: screen 9, the options' "OptionsSoundButton": top "FrontEnd/Screen/SoundTopBG",
//   title "AudioMenuTitle", "SoundModePrefix" ("SoundModeStereo"/"Surround"/"Headphones"). Was Unk_ov003_0210abd0.
struct SoundOptionsScreen : FrontEndScreen {
    u8 unk_58;                     // leaving with 1000: write the choice to the profile
    Unk_Ptr<ChoiceNode> unk_5C;  // the sound mode

    SoundOptionsScreen();
    virtual ~SoundOptionsScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual void freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b);
    virtual const char* topScreenBackground();
    virtual const char* bottomScreenBackground();
};

// the choice nodes' heights (only the third is used)
static const fx32 s_ys[5] = {FX32_CONST(10), FX32_CONST(39), FX32_CONST(68), FX32_CONST(97), FX32_CONST(126)};

// The player's profile.
static inline Profile* Unk_ov003_0210a828_profile() {
    SaveTables* q = saveTables;
    return (Profile*)q->tables[q->profile * 3].table;
}

SoundOptionsScreen::SoundOptionsScreen() : FrontEndScreen(9), unk_58(0) {}

SoundOptionsScreen::~SoundOptionsScreen() {}

void SoundOptionsScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
    unk_5C->setChoice(Unk_ov003_0210a828_profile()->soundMode);
}

void SoundOptionsScreen::leave(int arg) {
    if (unk_58 != 0) {
        Profile* p = Unk_ov003_0210a828_profile();
        profileSetSoundMode(p, unk_5C->choice);
        int mode = 1;
        switch (p->soundMode) {
        case 1:
            mode = 2;
            break;
        case 2:
            mode = 3;
            break;
        }
        soundSystem->setSoundMode(mode);
    }
    FrontEndScreen::leave(arg);
}

void SoundOptionsScreen::updateScreen(int arg) {
    func_020d0714().ptr->update();
    s32 key = func_020d06f4().ptr->update();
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

void SoundOptionsScreen::makeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    Unk_Ptr<MenuNode> title = makeFittedTextByName(uiSpriteTable, "AudioMenuTitle");
    a.ptr->addNode(func_0208f868(title.get()));
    unk_5C = new ChoiceNode(FX32_CONST(128), s_ys[2], FX32_CONST(240), 4, 2, 0, FX32_CONST(128));
    unk_5C->setLabelByName("SoundModePrefix");
    unk_5C->addChoiceByName("SoundModeStereo");
    unk_5C->addChoiceByName("SoundModeSurround");
    unk_5C->addChoiceByName("SoundModeHeadphones");
    b.ptr->addNode(func_020c4198(unk_5C.ptr));
    b.ptr->addNode(makeAButton(uiSpriteTable, 0x17));
    b.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
}

void SoundOptionsScreen::freeMenus(Unk_Ptr<Menu> a, Unk_Ptr<Menu> b) {
    unk_5C = (ChoiceNode*)0;
}

#include <nitro/code32.h>

inline const char* SoundOptionsScreen::bottomScreenBackground() {
    return "FrontEnd/Screen/GenericBlankButtonBG";
}

inline const char* SoundOptionsScreen::topScreenBackground() {
    return "FrontEnd/Screen/SoundTopBG";
}

#include <nitro/codereset.h>
