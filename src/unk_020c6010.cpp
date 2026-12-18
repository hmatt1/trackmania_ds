// 0x020c6010..0x020c70c0 (.text), 0x020e4218..0x020e42b0 (.data): one translation unit, ARM code (the class's
// small functions, between nitro/code32.h and nitro/codereset.h) then Thumb code.
//
// NetworkPanel: the texts and sprites shown over a network race (not a class 0x02042b70 creates; overlay 2 and the
// ARM code at 0x020a7a78.. use it). create sets it up for playerCount players: their names (networkGame's,
// 0x02041104) in nameTexts with an overlay 2 counter each (bestTimers), a points limit ("PointsLimitText") or a time
// ("TimeRemainingText", with overlay 2's counter limitTimer), "NetRaceComplete", "NetRaceWait"/"NetRaceWaitRetry",
// "NetRetired" and two digit sprites ("HUD/cell/HUD_Small", countdownDigits) that setEndCountdown sets. The
// functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0203df5c.h"
#include "unk_0203ff90.h"
#include "unk_02046e5c.h"
#include "unk_02070894.h"
#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_020ffbe0.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
extern UiFactory* uiFactory;
extern NetworkGame* networkGame;

Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void raceHudShowCountdownBacking(RaceHud* self, int showCountdown);
}

// A counter of overlay 2's (84 bytes; its functions are overlay 2's: 0x0210f04c constructs it, 0x0210efa0 destroys
// it).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void setTime(s32 seconds);
    void setDashes(int dashes_);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

// ---- the unit ----

// EVIDENCE: the network race's HUD panel: NetworkRace (state 0x27, src/unk_020a7a0c.cpp) creates it with the
//   players, the points mode and the limit, keeps each player's best time in it (setBestTime from the players'
//   finish times; the result screens read getBestTime), and the strings above are its texts; RaceHud::networkPanel.
//   Was Unk_020c6ffc.
struct NetworkPanel {
    Unk_Ptr<Menu> topTree;      // EVIDENCE: a Menu on layer 0 (the top screen); the "NetRace*" texts. Was unk_00.
    Unk_Ptr<Menu> bottomTree;   // EVIDENCE: a Menu on layer 1; the names and the limit. Was unk_04.
    HudTimer bestTimers[4];     // EVIDENCE: each player's best time (update sets bestTimes into them). Was unk_08.
    HudTimer limitTimer;        // EVIDENCE: the time left under "TimeRemainingText" (setLimit). Was unk_158.
    Unk_Ptr<TextNode> nameTexts[4];   // EVIDENCE: the players' names. Was unk_1AC.
    Unk_Ptr<TextNode> limitText;      // EVIDENCE: "PointsLimitText" or "TimeRemainingText". Was unk_1BC.
    Unk_Ptr<TextNode> retiredText;    // EVIDENCE: "NetRetired". Was unk_1C0.
    Unk_Ptr<TextNode> waitText;       // EVIDENCE: "NetRaceWait" / "NetRaceWaitRetry". Was unk_1C4.
    Unk_Ptr<TextNode> completeText;   // EVIDENCE: "NetRaceComplete". Was unk_1C8.
    RefPtr<Visual2dSprite> countdownDigits[2];  // EVIDENCE: the tens and units setEndCountdown sets. Was unk_1CC.
    s32 playerCount;            // EVIDENCE: create's count; every loop's bound. Was unk_1D4.
    s32 bestTimes[4];           // EVIDENCE: getBestTime / setBestTime. Was unk_1D8.
    u8 unk_1E8[0x10];
    u8 finished;                // EVIDENCE: setFinished's value. Was unk_1F8.
    u8 shown;                   // EVIDENCE: set by show, cleared by hide. Was unk_1F9.
    u8 pointsMode;              // EVIDENCE: create's points: "PointsLimitText" instead of the time. Was unk_1FA.
    s32 limitValue;             // EVIDENCE: create's limit (points or time), the second "PointsLimitText" number. Was unk_1FC.
    s32 score;                  // EVIDENCE: setScore's value, the first "PointsLimitText" number. Was unk_200.

    NetworkPanel();
    ~NetworkPanel();
    void create(s32 count, u8 points, s32 limit);  // EVIDENCE: NetworkRace::enter; makes the texts. Once per race (session 20261217-180351 f29146..44108, 4 races). Was func_020c6694.
    void destroy();             // EVIDENCE: lets go of everything (the destructor). Was func_020c6468.
    void resetBestTimes();      // EVIDENCE: bestTimes = 0 (NetworkRace::restart). Points games only (sessions 20261217-181048 f55348, -181510 f76963..85280). Was func_020c6438.
    void update();              // EVIDENCE: raceHudUpdate; bestTimes into bestTimers. From raceHudUpdate (0x0211ba84): 19,047 calls in session 20261217-180351, where NetworkRace::update ran 15,214 times, so it runs on more frames than the race state's own. Was func_020c63b4.
    s32 getBestTime(int player);     // EVIDENCE: returns bestTimes[i]. Was func_020c63a8.
    void setBestTime(int player, s32 time);  // EVIDENCE: NetworkRace::update, a player's better finish time (session 20261217-181510 f78444 the other player's 00:21:17, f84828 the host's). Was func_020c639c.
    void setTimeLeft(s32 limitValue_);    // EVIDENCE: NetworkRace::update passes its time left (timeLeft). Every frame of a Time Attack race only (sessions 20261217-180351, -182354; never in the Rounds sessions -181048, -181510). Was func_020c6374.
    void setScore(s32 score_);       // EVIDENCE: the local player's points (networkGame->points[...]). Once per points race from NetworkRace::enter (sessions 20261217-181048 f55350, -181510 f76965..85282). Was func_020c62fc.
    void show();                // EVIDENCE: raceHudShowBottom. At each race start (session 20261217-180351 f29145..44107). Was func_020c6260.
    void hide();                // EVIDENCE: raceHudHideBottom. Was func_020c6168.
    void showRetired();         // EVIDENCE: shows retiredText (NetworkRace::retire). Session 20261217-180352 f17312 (Retire on the pause screen, "Retired - wait for others"), -181510 f79286 (the end countdown ran out). Was func_020c6140.
    void setFinished(u8 finished_);     // EVIDENCE: shows completeText and waitText; NetworkRace passes 1 at the finish (session 20261217-181512 f9036 00:21:17, -181510 f84828). Was func_020c60c8.
    void setEndCountdown(fx32 time);  // EVIDENCE: the two digits of NetworkRace's 15-second countdown (endCountdown) after a
                                   //   player's finish. Rounds only: session 20261217-181510 f78444..84831 (938 calls, from
                                   //   the other player's finish, 0xefd7 down), -181512 f9036... Was func_020c6010.

    void setLimit(s32 limitValue_) {
        limitValue = limitValue_;
        limitTimer.setTime(limitValue);
        limitTimer.setShown(shown);
    }
    void updatePoints();
};

// Defined out of the class body: its strings then open the unit's one string pool (0x020e4218), as in the ROM;
// in the body they get pools of their own. The calls inline it, and the link drops the unreferenced copy.
void NetworkPanel::updatePoints() {
    const char* name = limitValue == 0 ? "PointsLimitText2" : "PointsLimitText";
    TextTable* textTable_ = textTable;
    const char* fmt = textTableGetText(textTable_, textTableFindId(textTable_, name));
    char buf[128];
    formatString(buf, sizeof(buf), fmt, score, limitValue);
    limitText->setText(buf);
}


// The font for a text: `font` if the text fits in it, else `smaller`.
static inline const char* Unk_020c6010_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// REVISIT: the font set read through an inline getter: its value then takes the last spill slot (sp+44), as in the
// ROM's create (0x020c6694); read directly it is slotted with the declared locals.
static inline UiFactory* Unk_020c6010_fonts() { return uiFactory; }
static inline s32 Unk_020c6010_width(const Unk_Ptr<Font>& font, const char* text) {
    return getTextWidth(font.ptr, text);
}

NetworkPanel::NetworkPanel() {
    playerCount = 0;
    shown = 1;
    pointsMode = 0;
    limitValue = 0;
    score = 0;
}

NetworkPanel::~NetworkPanel() {
    destroy();
}

void NetworkPanel::create(s32 count, u8 points, s32 limit) {
    fx32 step;
    UiFactory* fonts;
    fonts = Unk_020c6010_fonts();
    RefPtr<Layer> layer = application->getLayer(0);
    topTree = new Menu(layer, 0);
    bottomTree = new Menu(layer, 1);
    shown = 1;
    playerCount = count;
    Unk_Vec2 pos;
    pos.x = 0xaa000;
    pos.y = 0x64000;
    // REVISIT: the names' position as a struct: its y is then slotted after the scalar locals and temporaries
    // (sp+40), as in the ROM; as a plain fx32 it takes the slot after step.
    Unk_Vec2 namePos;
    namePos.x = 0x1a000;
    namePos.y = 0x60000;
    step = 0x14000;
    if (playerCount == 2) {
        pos.y += 0xe000;
        namePos.y += 0xe000;
        step = 0x20000;
    } else if (playerCount == 3) {
        pos.y += 0x8000;
        namePos.y += 0x8000;
        step = 0x16000;
    }
    for (int i = 0; i < playerCount; i++) {
        bestTimers[i].createSprites(pos, 1, 0, 0, 0, 1);
        bestTimers[i].setDashes(1);
        nameTexts[i] = makeText(fonts, networkGame->getPlayerName(i)->unk_00, namePos.x, namePos.y, 0, 0, 0, 0xfc000);
        nameTexts[i]->setPaletteOffset(i == playerManagerGetLocalPlayer(playerManager)->index ? (u8)4 : (u8)0);
        bottomTree->addNode(toNodePtr(nameTexts[i].ptr));
        pos.y += step;
        namePos.y += step;
    }
    for (int i = 0; i < playerCount; i++) {
        bestTimes[i] = 0;
    }
    pointsMode = points;
    limitValue = limit;
    if (pointsMode) {
        limitText = makeText(fonts, "", 0xf4000, 0x42000, 0, 2, 0, 0xfc000);
        bottomTree->addNode(toNodePtr(limitText.ptr));
        updatePoints();
    } else {
        limitText = makeTextByName(fonts, "TimeRemainingText", 0xaa000, 0x44000, 0, 2, 0, 0xfc000);
        bottomTree->addNode(toNodePtr(limitText.ptr));
        limitTimer.createSprites(Unk_Vec2(0xae000, 0x46000), 1, 0, 0, 0, 1);
        setLimit(limitValue);
    }
    s32 w;
    w = Unk_020c6010_width(getFont(uiFactory, 3), Unk_020c6010_text("NetRaceComplete"));
    completeText = makeTextByName(fonts, "NetRaceComplete", 0xf7000, 0x28000, w < 0xf8000 ? 3 : 2, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(completeText.ptr));
    completeText->setVisible(0);
    const char* wait = points ? "NetRaceWait" : "NetRaceWaitRetry";
    w = Unk_020c6010_width(getFont(uiFactory, 1), Unk_020c6010_text(wait));
    waitText = makeTextByName(fonts, wait, 0xf7000, 0x4e000, w < 0xf8000 ? 1 : 0, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(waitText.ptr));
    waitText->setVisible(0);
    retiredText = makeTextByName(fonts, "NetRetired", 0x80000, 0x60000, 1, 1, 0, 0xfc000);
    bottomTree->addNode(toNodePtr(retiredText.ptr));
    retiredText->setVisible(0);
    for (int i = 0; i < 2; i++) {
        countdownDigits[i] = new (spritePool)
            Visual2dSprite(Visual2dSprite::H("HUD/cell/HUD_Small"), Visual2dSprite::H("HUD/cell/HUD_UI_palette"), 0, 50, 0);
        fx32 x = i == 0 ? 0x79000 : 0x84000;
        countdownDigits[i]->setPos(x, 0xbe000);
        countdownDigits[i]->visible = 0;
        layer->addVisual(countdownDigits[i].ptr);
    }
}

void NetworkPanel::destroy() {
    RefPtr<Layer> layer = application->getLayer(0);
    topTree = 0;
    bottomTree = 0;
    for (int i = 0; i < 4; i++) {
        bestTimers[i].removeSprites();
    }
    limitTimer.removeSprites();
    for (int i = 0; i < 4; i++) {
        nameTexts[i] = 0;
    }
    limitText = 0;
    for (int i = 0; i < 2; i++) {
        if (countdownDigits[i].ptr != 0) {
            layer->removeVisual(countdownDigits[i].ptr);
        }
        countdownDigits[i] = 0;
    }
    playerCount = 0;
    pointsMode = 0;
    limitValue = 0;
    waitText = 0;
    completeText = 0;
}

#include <nitro/code32.h>

void NetworkPanel::resetBestTimes() {
    for (int i = 0; i < playerCount; i++) {
        bestTimes[i] = 0;
    }
}

void NetworkPanel::update() {
    for (int i = 0; i < playerCount; i++) {
        bestTimers[i].setTime(bestTimes[i]);
        if (bestTimes[i] != 0 && bestTimes[i] < networkGame->maxRaceTime()) {
            bestTimers[i].setDashes(0);
        }
    }
}

s32 NetworkPanel::getBestTime(int player) {
    return bestTimes[player];
}

void NetworkPanel::setBestTime(int player, s32 time) {
    bestTimes[player] = time;
}

void NetworkPanel::setTimeLeft(s32 limitValue_) {
    setLimit(limitValue_);
}

void NetworkPanel::setScore(s32 score_) {
    score = score_;
    updatePoints();
}

void NetworkPanel::show() {
    if (retiredText.ptr != 0 && retiredText->visible != 0) {
        return;
    }
    for (int i = 0; i < playerCount; i++) {
        bestTimers[i].setShown(1);
        if (nameTexts[i].ptr != 0) {
            nameTexts[i]->setVisible(1);
        }
    }
    if (limitText.ptr != 0) {
        limitText->setVisible(1);
    }
    shown = 1;
}

void NetworkPanel::hide() {
    for (int i = 0; i < playerCount; i++) {
        bestTimers[i].setShown(0);
        if (nameTexts[i].ptr != 0) {
            nameTexts[i]->setVisible(0);
        }
    }
    if (limitText.ptr != 0) {
        limitText->setVisible(0);
    }
    if (retiredText.ptr != 0) {
        retiredText->setVisible(0);
    }
    if (waitText.ptr != 0) {
        waitText->setVisible(0);
    }
    if (completeText.ptr != 0) {
        completeText->setVisible(0);
    }
    if (countdownDigits[0].ptr != 0) {
        countdownDigits[0]->visible = 0;
    }
    if (countdownDigits[1].ptr != 0) {
        countdownDigits[1]->visible = 0;
    }
    raceHudShowCountdownBacking(raceHud, 0);
    limitTimer.setShown(0);
    shown = 0;
}

void NetworkPanel::showRetired() {
    if (retiredText.ptr != 0) {
        retiredText->setVisible(1);
    }
}

void NetworkPanel::setFinished(u8 finished_) {
    finished = finished_;
    if (waitText.ptr != 0) {
        waitText->setVisible(finished_ && shown);
    }
    if (completeText.ptr != 0) {
        completeText->setVisible(finished_ && shown);
    }
}

void NetworkPanel::setEndCountdown(fx32 time) {
    s32 n = time >> FX32_SHIFT;
    if (countdownDigits[0].ptr != 0) {
        s32 tens = n / 10;
        countdownDigits[0]->setCell(tens);
        countdownDigits[0]->visible = tens != 0;
    }
    if (countdownDigits[1].ptr != 0) {
        countdownDigits[1]->setCell(n % 10);
        countdownDigits[1]->visible = 1;
    }
    raceHudShowCountdownBacking(raceHud, 1);
}

#include <nitro/codereset.h>
