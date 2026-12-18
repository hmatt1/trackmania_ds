// Overlay 2, 0x021019d8..0x02101cd0 (.text), 0x0212c870..0x0212c9c0 (.data): one translation unit, Thumb code but
// the destructor's copies (ARM). The first unit of an overlay built from source (docs/2026-12-10_overlays_survey.md).
//
// QuickRaceDoneScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x52), derived from
// MenuScreen (src/unk_020bb914.h): two items ("YesButtonText" leading to 0x59, "NoButtonText" to 5) and the texts
// "QuickRaceDoneTitle" and "QuickRaceDoneMsg"; with frontEndBackgrounds set it shows the front end's backgrounds instead of the
// pause screen's. The functions come in the reverse of their order here, after the destructor's copies.
// See docs/2026-12-10_object_ov002_021019d8_notes.md. Names are placeholders except where the code shows what a
// thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's singleton carAudio (0x318 bytes, constructor 0x02119484), as src/unk_020bdbf0.cpp has it.
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// Overlay 2's race object raceTrack: only the object at 0x58, as src/unk_020bdbf0.cpp has it.
// EVIDENCE: a view of RaceState (raceTrack->state; slot 4 is GameState::update). Was Unk_ov002_0212e598_58.
struct RaceStateView {
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void update(int arg);  // See src/unk_02042750.h (GameState::update). Was vf4.
};
struct RaceTrack {
    u8 unk_0000[0x58];
    RaceStateView* state;  // See src/unk_ov002_021134b8.cpp. Was unk_0058.
};

extern "C" {
extern CarAudio* carAudio;
extern RaceTrack* raceTrack;
void raceSetupShuffleTracks(RaceSetup* self);
void carAudioReset(CarAudio* self);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
}

// ---- the unit ----

#include <nitro/code32.h>

// EVIDENCE: the end of a quick race: "QuickRaceDoneTitle", "QuickRaceDoneMsg", "YesButtonText" (to 0x59) and
//   "NoButtonText" (to the main menu, 5); QuickRaceResultScreen's "NextRaceButton" leads here (82 = 0x52) when
//   no track is left. Was Unk_ov002_02101cb0.
struct QuickRaceDoneScreen : MenuScreen {
    // REVISIT: 0xb4..0x1b4 is not touched by this file's code; src/unk_020bd5f8.cpp's class has a 0x100-byte text
    // there, which may be the same thing in another class.
    u8 unk_B4[0x1b4 - 0xb4];
    u8 frontEndBackgrounds;  // the front end's backgrounds (vf19..vf22) instead of the pause screen's.
                             //   EVIDENCE: the four background slots test it. Was unk_1B4.

    QuickRaceDoneScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object;
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions"); the class stands in a code32.h block for their ARM code, as in src/unk_020bdbf0.cpp.
    virtual ~QuickRaceDoneScreen() {}
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual const char* topScreenBackground();
    virtual const char* topScreenPalette();
    virtual const char* bottomScreenBackground();
    virtual const char* bottomScreenPalette();
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
};

#include <nitro/codereset.h>

QuickRaceDoneScreen::QuickRaceDoneScreen() : MenuScreen(0x52) {
    frontEndBackgrounds = 0;
}

void QuickRaceDoneScreen::enter(int prevState) {
    MenuScreen::enter(prevState);
    selected = 1;
    getItemMenu().ptr->selectNodeById(selected);
}

void QuickRaceDoneScreen::updateScreen(int frames) {
    raceTrack->state->update(frames);
    MenuScreen::updateScreen(frames);
}

void QuickRaceDoneScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* uiFactory_ = uiFactory;
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "QuickRaceDoneTitle", 0x80000, 0x1e000, 1, 1, 1, 0xdc000));
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "QuickRaceDoneMsg", 0x80000, 0x3e000, 1, 1, 1, 0xdc000));
}

void QuickRaceDoneScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    items->push_back(MenuItem("YesButtonText", 0x59, 2, 1));
    items->push_back(MenuItem("NoButtonText", 5, 2, 1));
    layout_->shownCount = 2;
    layout_->firstY = FX32_CONST(85);
    layout_->itemStep = FX32_CONST(26);
}

void QuickRaceDoneScreen::leave(int nextState) {
    raceSetupShuffleTracks(raceSetup);
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    carAudioReset(carAudio);
    MenuScreen::leave(nextState);
}

const char* QuickRaceDoneScreen::topScreenBackground() {
    return frontEndBackgrounds != 0 ? "FrontEnd/Screen/GenericBlankTopBG" : 0;
}

const char* QuickRaceDoneScreen::topScreenPalette() {
    return frontEndBackgrounds != 0 ? "FrontEnd/Screen/GenericBlankTopBG" : 0;
}

const char* QuickRaceDoneScreen::bottomScreenBackground() {
    return frontEndBackgrounds != 0 ? "Frontend/Screen/GenericSixButtonBottomBG" : "hud/screen/pausebottomscreen";
}

const char* QuickRaceDoneScreen::bottomScreenPalette() {
    return frontEndBackgrounds != 0 ? "Frontend/Screen/GenericSixButtonBottomBG" : "hud/screen/hud_palette8bit";
}
