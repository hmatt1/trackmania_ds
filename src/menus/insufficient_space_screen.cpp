// 0x020cc8d8..0x020ccd10 (.text), 0x020e47cc..0x020e48f0 (.data): one translation unit, all ARM code.
//
// InsufficientSpaceScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x76), derived from
// MenuScreen (src/menus/menu_screen.h). Its vf19..vf22 return the names "Editor/Screen/PauseTopBG",
// "Editor/Screen/help_all", "hud/screen/pausebottomscreen" and "hud/screen/hud_palette8bit"; its vf26 adds the texts
// "CustomDataInsufficentSpace" and "CustomDataSelectAlternativeSlot" and a node from uiSpriteTable to the tree. The
// copies of its inline functions come first (D1, the inline virtual functions, D0), then its functions in the reverse
// of their order here.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceTrack;
struct UiSpriteTable;
extern "C" {
extern RaceTrack* raceTrack;
extern UiSpriteTable* uiSpriteTable;

TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeBButton(UiSpriteTable* self, int kind);
void updateRace(RaceTrack* self, int frames);
}

// ---- the unit ----

// EVIDENCE: state 0x76: "CustomDataInsufficentSpace" and "CustomDataSelectAlternativeSlot"; A or B goes back
//   to the screen it came from. Was Unk_020cccec.
struct InsufficientSpaceScreen : MenuScreen {
    InsufficientSpaceScreen();
    // NOTE: inline for the order of its copies (D1, the inline virtual functions, D0 at the start of
    // the object): docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~InsufficientSpaceScreen() {}
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_) {}
    virtual const char* topScreenBackground() { return "Editor/Screen/PauseTopBG"; }
    virtual const char* topScreenPalette() { return "Editor/Screen/help_all"; }
    virtual const char* bottomScreenBackground() { return "hud/screen/pausebottomscreen"; }
    virtual const char* bottomScreenPalette() { return "hud/screen/hud_palette8bit"; }
    virtual void updateScreen(int frames);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
};

InsufficientSpaceScreen::InsufficientSpaceScreen() : MenuScreen(0x76) {}

void InsufficientSpaceScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 menuResult = getItemMenu().ptr->update();
    // REVISIT: the ROM tests -1, 1000 and 1001 one after the other; an if with || gives a range test.
    switch (menuResult) {
    case -1:
        break;
    case 1000:
    case 1001:
        goTo(prevScreen, 0, 0, 0, 1);
        break;
    }
    updateRace(raceTrack, frames);
    MenuScreen::updateScreen(frames);
}

void InsufficientSpaceScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    UiFactory* uiFactory_ = uiFactory;
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "CustomDataInsufficentSpace", 0xf7000, 0x23000, 1, 2, 1, 0xf2000));
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "CustomDataSelectAlternativeSlot", 0xf7000, 0x64000, 1, 2, 1, 0xf2000));
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 25));
}

