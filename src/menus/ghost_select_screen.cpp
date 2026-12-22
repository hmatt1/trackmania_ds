// 0x020c4f64..0x020c5718 (.text), 0x020e3f18..0x020e4018 (.data): one translation unit, all ARM code.
//
// GhostSelectScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x58), derived from
// MenuScreen (src/menus/menu_screen.h), with a slot of its own (addGhostItem, was vf28). Its vf15 adds five items ("GhostAll", "GhostGold",
// "GhostSilver", "GhostBronze", "GhostNone"), each with a time written as minutes:seconds:hundredths (formatGhostTime);
// its vf26 adds the title "SelectGhostTitle" and a text made by overlay 2. vf3 and vf5 tell the players (overlay 2's
// playerManager) which of them are on. The functions come in the reverse of their order here, after the destructor's
// copies.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/menu_screen.h"
#include "race_setup.h"
#include "save_tables.h"
#include "player_manager.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceTrack;
struct UiSpriteTable;
extern "C" {
extern RaceTrack* raceTrack;
extern UiSpriteTable* uiSpriteTable;

TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at PtrFrom in src/menus/ui_nodes.h.
Ptr<MenuNode> toNodePtr(TextNode* text);
MenuNode* makeSubtitle(UiSpriteTable* self, const char* text_);
void updateRace(RaceTrack* p);

void getGhostFinishTimes(s32* bronze, s32* silver, s32* gold);
void getTrackNameAndAuthor(char* name, u32 nameSize, char* author, u32 authorSize);
void raceHudSetGhostChoice(RaceHud* self, u32 ghostChoice);
void raceHudSetMenuOpen(RaceHud* race, int open, int hideNow, int showTop);
void raceHudShowTop(RaceHud* self);
void raceHudShowBottom(RaceHud* self);
void raceHudHideTop(RaceHud* race);
void raceHudHideBottom(RaceHud* self);
void raceTrackResetWithHud(RaceTrack* self);
}

// ---- the unit ----

// EVIDENCE: "SelectGhostTitle" and the items "GhostAll", "GhostGold", "GhostSilver", "GhostBronze", "GhostNone";
//   leave shows those ghosts and passes the choice to raceHudSetGhostChoice; the pause screen's "RestartRaceMsg"
//   leads here (0x58) in mode 1. Was Unk_020c56ec.
struct GhostSelectScreen : MenuScreen {
    u32 chosenGhost;  // EVIDENCE: the item chosen, selected again next time (makeMenus). Was unk_B4.

    GhostSelectScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~GhostSelectScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
    virtual void makeItems(MenuItems* items, MenuItemLayout* layout_);
    virtual void makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_);
    virtual void addGhostItem(const char* name, s32 sprite, fx32 time, MenuItems* items);

    void formatGhostTime(fx32 time, char* buf);
};

GhostSelectScreen::GhostSelectScreen() : MenuScreen(0x58), chosenGhost(0) {}

void GhostSelectScreen::enter(int prevState) {
    MenuScreen::enter(prevState);
    RaceHud* raceHud_ = raceHud;
    raceHudHideTop(raceHud_);
    raceHudHideBottom(raceHud_);
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    PlayerManager* players;
    for (s32 i = 0; i < (s32)(players = playerManager)->players.size(); i++) {
        players->players[i]->setActive(i == players->localPlayerIndex ? 1 : 0);
    }
}

void GhostSelectScreen::leave(int nextState) {
    u32 mask_ = 0;
    switch (selected) {
    case 0:
        mask_ = 7;
        break;
    case 1:
        mask_ = 4;
        break;
    case 2:
        mask_ = 2;
        break;
    case 3:
        mask_ = 1;
        break;
    case 4:
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        if (i < playerManager->ghostCount) {
            PlayerView* ghost = playerManagerGetGhost(playerManager, i);
            ghost->setActive((mask_ & (1 << i)) ? 1 : 0);
        }
    }
    raceHudSetGhostChoice(raceHud, selected);
    raceHudSetMenuOpen(raceHud, 0, 0, 1);
    RaceHud* raceHud_ = raceHud;
    raceHudShowTop(raceHud_);
    raceHudShowBottom(raceHud_);
    raceTrackResetWithHud(raceTrack);
    chosenGhost = selected;
    MenuScreen::leave(nextState);
}

void GhostSelectScreen::update(int frames) {
    updateRace(raceTrack);
    MenuScreen::update(frames);
}

void GhostSelectScreen::makeMenus(Ptr<Menu> titleMenu_, Ptr<Menu> itemMenu_) {
    MenuScreen::makeMenus(titleMenu_, itemMenu_);
    Ptr<TextNode> title = makeTextByName(uiFactory, "SelectGhostTitle", 0xf7000, 0x28000, 2, 2, 2, 0xfc000);
    titleMenu_.ptr->addNode(toNodePtr(title.get()));
    char text[30];
    char text2[11];
    getTrackNameAndAuthor(text, sizeof(text), text2, sizeof(text2));
    titleMenu_.ptr->addNode(makeSubtitle(uiSpriteTable, text));
    itemMenu_.ptr->selectNodeById(chosenGhost);
}

// REVISIT: a stand-in for whatever zeroed the bronze time between reading the arguments and the call (the ROM stores
// the 0 there); inlined, it gives that order. The real form is not known.
// Was func_020c5174_inline: GhostSelectScreen::makeItems' inline step — zeros bronze and reads the best time.
inline void makeItems_inline(SaveTables* tables, RaceSetup* setup, s32* out) {
    SaveTable* table = tables->tables[tables->profile * 3 + 2].table;
    s32 environment = setup->environment;
    s32 difficulty = setup->difficulty;
    s32 trackNumber = setup->trackNumber;
    *out = 0;
    ((ProfileProgress*)table)->getRaceBestTime(environment, difficulty, trackNumber);
}

void GhostSelectScreen::makeItems(MenuItems* items, MenuItemLayout* layout_) {
    s32 gold;
    s32 silver;
    s32 bronze;
    makeItems_inline(saveTables, raceSetup, &bronze);
    getGhostFinishTimes(&bronze, &silver, &gold);
    addGhostItem("GhostAll", 145, 0, items);
    addGhostItem("GhostGold", 144, gold, items);
    addGhostItem("GhostSilver", 143, silver, items);
    addGhostItem("GhostBronze", 142, bronze, items);
    addGhostItem("GhostNone", 0, 0, items);
    layout_->shownCount = 5;
    layout_->firstY = FX32_CONST(19);
    layout_->itemStep = FX32_CONST(30);
}

// EVIDENCE: adds one ghost's item (its name, e.g. "GhostGold", and its time through formatGhostTime) to the list;
//   vf15 calls it five times. Was vf28.
void GhostSelectScreen::addGhostItem(const char* name, s32 sprite, fx32 time, MenuItems* items) {
    s32 nextScreen_ = 87;
    if (raceSetup->mode == 3) {
        nextScreen_ = 89;
    }
    char buf[12];
    MenuItem item(name, nextScreen_, 0, 0);
    item.sprite = sprite;
    item.spritePos.x = FX32_CONST(20);
    item.spritePos.y = FX32_CONST(19);
    formatGhostTime(time, buf);
    copyString(item.extraText, buf);
    item.extraTextPos.x = FX32_CONST(46);
    item.extraTextPos.y = 0;
    if (sprite == 145 || sprite == 0) {
        item.hasExtraText = 0;
    } else {
        item.hasExtraText = 1;
    }
    items->push_back(item);
}

// EVIDENCE: writes a ghost's time as "%.2d:%.2d:%.2d" (minutes, seconds, hundredths; "-" before a negative one,
//   "-- :-- :--" for none). Was func_020c4fac.
void GhostSelectScreen::formatGhostTime(fx32 time, char* buf) {
    BOOL negative = FALSE;
    if (time < 0) {
        time *= -1;
        negative = TRUE;
    }
    if (time < 0) {
        time = 0;
    } else if (time >= 0x176ffd7) {
        time = 0x176ffd7;
    }
    if (time == 0) {
        formatString(buf, 12, "-- :-- :--");
        return;
    }
    s32 seconds = time >> FX32_SHIFT;
    time -= seconds << FX32_SHIFT;
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_Mul(time, FX32_CONST(100)) >> FX32_SHIFT;
    if (negative) {
        formatString(buf, 10, "-%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    } else {
        formatString(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    }
}

