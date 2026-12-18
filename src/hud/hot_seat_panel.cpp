// 0x020b536c..0x020b7f00 (.text), 0x020e3024..0x020e30c0 (.data): one translation unit, Thumb code then ARM code
// (between nitro/code32.h and the end of the file, where the std::sort and std::vector copies are made).
//
// HotSeatPanel: the hot seat panel at raceHud + 0x298 (overlay 2 constructs and destroys it; the in-race
// HUD, 0x020b31e4, calls the rest). create sets it up for playerCount players ("HotSeatPlayer"), up to four rows
// (rowCount) of a name text, an overlay 2 counter and two sprites ("HUD/Cell/updownsprites"), two arrows (upArrow,
// downArrow) and the texts "HotSeatStart", "HotSeatTime" and "HotSeatNoTries". showRanking sorts the players by
// bestTimes and fills the rows. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "application.h"
#include "save_tables.h"
#include "menus/string_helpers.h"
#include "menus/ui_nodes.h"
#include "graphics_manager.h"
#include "menus/text_table.h"

#include <algorithm>
#include <vector>

// ---- what the unit uses from elsewhere (dsd's names) ----

// A counter of overlay 2's (84 bytes; as in src/unk_020c6010.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    HudTimer();
    ~HudTimer();
    void setTime(s32 seconds);
    void setShown(u8 show);
    void removeSprites();
    void createSprites(const Unk_Vec2& pos, int screen, int unused, u8 dashes_, int resetTime_, u8 smallFont);
};

extern "C" {
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_Ptr<Font> getFont(UiFactory* self, int fontIndex);
// NOTE: 0x0208f868 (toNodePtr): see the REVISIT at Unk_ptrFrom in src/unk_0208a960.h.
Unk_Ptr<MenuNode> toNodePtr(MenuNode* text);
void hudTimerResetCells(HudTimer* self);
void hudTimerResetCellsFor(HudTimer* self, int cellResetFrames);
}

// ---- the unit ----

// A player and the value the rows are sorted by (showRanking).
// EVIDENCE: HotSeatPanelEntry: showRanking's (best time, player) pairs, sorted by the time into the rows. Was
//   Unk_020b536c_Entry.
struct HotSeatPanelEntry {
    s32 time;    // EVIDENCE: bestTimes[player], the sort key. Was unk_00.
    s32 player;  // EVIDENCE: the player (rowPlayer, playerRow). Was unk_04.

    bool operator<(const HotSeatPanelEntry& o) const { return time < o.time; }
};

// EVIDENCE: the hot seat race's panel: HotSeatRace (state 0x29, src/unk_020b2570.cpp) creates it with the players,
//   gives it the time or tries each player has (setTimeLimit / setTriesLimit), their time used, tries and best
//   times, and shows "HotSeatPlayer" with "HotSeatStart", "HotSeatTime" (time used up) or "HotSeatNoTries" (tries
//   used up); RaceHud::hotSeatPanel. Was Unk_020b7068.
struct HotSeatPanel {
    typedef NameId<SpriteNames> H;

    // NOTE: 1 from the constructor, 0 from destroy; update does nothing while clear. Nothing sets it again (create does
    //   not): sessions 20261217-142025 f11473 and -143328 show only the constructor's 1 and destroy's 0.
    u8 unk_000;
    Unk_Ptr<Menu> topTree;      // EVIDENCE: a Menu on layer 0; the "HotSeat*" texts. Was unk_004.
    Unk_Ptr<Menu> bottomTree;   // EVIDENCE: a Menu on layer 1; the names. Was unk_008.
    HudTimer bestTimers[4];     // EVIDENCE: each row's best time (showRanking, setBestTime). Was unk_00C.
    Unk_Ptr<TextNode> nameTexts[4];  // EVIDENCE: each row's player name from the profile (showRanking). Was unk_15C.
    Unk_Ptr<TextNode> playerText;    // EVIDENCE: the "HotSeatPlayer" line in font 3. Was unk_16C.
    Unk_Ptr<TextNode> playerTextSmall;  // EVIDENCE: the same in font 2, shown when font 3 is too wide. Was unk_170.
    Unk_Ptr<TextNode> startText;     // EVIDENCE: "HotSeatStart". Was unk_174.
    Unk_Ptr<TextNode> timeText;      // EVIDENCE: "HotSeatTime". Was unk_178.
    Unk_Ptr<TextNode> noTriesText;   // EVIDENCE: "HotSeatNoTries". Was unk_17C.
    RefPtr<Visual2dSprite> barSprites[4];     // EVIDENCE: each row's bar of 8-pixel cells (updateBar). Was unk_180.
    RefPtr<Visual2dSprite> barEndSprites[4];  // EVIDENCE: the bar's last partial cell, placed after it. Was unk_190.
    RefPtr<Visual2dSprite> upArrow;    // EVIDENCE: frame 3 at the top; shown when rows are above. Was unk_1A0.
    RefPtr<Visual2dSprite> downArrow;  // EVIDENCE: frame 2 at the bottom; shown when rows are below. Was unk_1A4.
    s32 timeLimit;    // EVIDENCE: setTimeLimit (HotSeatRace's time each player has). Was unk_1A8.
    s32 triesLimit;   // EVIDENCE: setTriesLimit (the tries each player has). Was unk_1AC.
    s32 playerCount;  // the players. EVIDENCE: create's count. Was unk_1B0.
    s32 selected;     // the player shown selected. EVIDENCE: showRanking's sel. Was unk_1B4.
    s32 timeUsed[8];  // EVIDENCE: setTimeUsed (the record's time used); the bar in time mode. Was unk_1B8.
    s32 bestTimes[8]; // EVIDENCE: setBestTime; showRanking sorts by it. Was unk_1D8.
    fx32 barScale;    // EVIDENCE: the bar's scale: the time limit / 72, or 72 / the tries limit (the bar is 72 pixels). Was unk_1F8.
    s32 tries[8];     // EVIDENCE: setTries (the record's tries); the bar in tries mode. Was unk_1FC.
    s32 playerRow[8];  // each player's row, -1 for none. EVIDENCE: showRanking. Was unk_21C.
    s32 rowPlayer[4];  // each row's player. EVIDENCE: showRanking. Was unk_23C.
    s32 rowCount;      // the rows. EVIDENCE: min(playerCount, 4) (create). Was unk_24C.
    u8 shown;          // EVIDENCE: set by show, cleared by hide; the bars' visibility. Was unk_250.

    HotSeatPanel();
    ~HotSeatPanel();
    void updateBar(int playerIndex);        // EVIDENCE: sets player i's bar from the time used or the tries. Was func_020b536c.
    void setTriesLimit(s32 triesLimit_);    // EVIDENCE: HotSeatRace::enter by tries (triesLimit). Was func_020b554c.
    void setTimeLimit(s32 timeLimit_);     // EVIDENCE: HotSeatRace::enter by time (timeLimit). Was func_020b55a4.
    void hideMessage();           // EVIDENCE: hides the "HotSeat*" texts (HotSeatRace on a key). Was func_020b55cc.
    void showNoTries(int playerIndex);      // EVIDENCE: "HotSeatNoTries" (HotSeatRace when the tries run out). Was func_020b561c.
    void showOutOfTime(int playerIndex);    // EVIDENCE: "HotSeatTime" (HotSeatRace when the time used reaches the limit).
                                  //   Was func_020b5774.
    void showStart(int playerIndex);        // EVIDENCE: "HotSeatStart" with the player's name (each player's turn). Was func_020b58cc.
    void hide();                  // EVIDENCE: raceHudHideBottom. Was func_020b5a10.
    void show();                  // EVIDENCE: raceHudShowBottom. Was func_020b5b00.
    void setTries(int player, s32 count);      // EVIDENCE: sets tries[i]. Was func_020b5b30.
    void setTimeUsed(int player, s32 time);   // EVIDENCE: sets timeUsed[i]. Was func_020b5b3c.
    void setBestTime(int playerIndex, s32 time);   // EVIDENCE: sets bestTimes[i] and the row's counter. Was func_020b5b48.
    void showRanking(int sel);    // EVIDENCE: sorts the players by bestTimes into the rows around sel. Was func_020b5b8c.
    void update();                // EVIDENCE: raceHudUpdate; updateBar(selected). Was func_020b5fc4.
    void resetPlayers();          // EVIDENCE: clears timeUsed, bestTimes and tries (a new round, state 0x30). Was func_020b5ffc.
    void destroy();               // EVIDENCE: lets go of everything (the destructor). Was func_020b6048.
    void create(s32 count);       // EVIDENCE: HotSeatRace::enter (0x23) with the players. Was func_020b6408.

    void hideTexts() {
        if (playerText.ptr != 0) {
            playerText->setVisible(0);
            playerTextSmall->setVisible(0);
            startText->setVisible(0);
            timeText->setVisible(0);
            noTriesText->setVisible(0);
        }
    }
    void setName(int playerIndex);
};

// EVIDENCE: hotSeatPanelText: textTable's text by name ("HotSeatPlayer", "HotSeatStart", ...). Was Unk_020b536c_text.
static inline const char* hotSeatPanelText(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// EVIDENCE: hotSeatPlayerName: the profile's hotSeatNames[playerIndex]. Was Unk_020b536c_name.
static inline const char* hotSeatPlayerName(int playerIndex) {
    SaveTables* saveTables_ = saveTables;
    return ((Profile*)saveTables_->tables[saveTables_->profile * 3].table)->hotSeatNames[playerIndex];
}

// EVIDENCE: divOrZero: FX_Div, 0 when denom is 0. Was Unk_020b536c_div.
static inline fx32 divOrZero(fx32 numer, fx32 denom) {
    if (denom == 0) {
        return 0;
    }
    return FX_Div(numer, denom);
}

HotSeatPanel::HotSeatPanel()
    : unk_000(1), timeLimit(0), triesLimit(0), playerCount(0), selected(-1), barScale(0), rowCount(0), shown(1) {
}

HotSeatPanel::~HotSeatPanel() {
    destroy();
}

void HotSeatPanel::create(s32 count) {
    UiFactory* fonts = uiFactory;
    RefPtr<Layer> layer = application->getLayer(0);
    topTree = new Menu(layer, 0);
    bottomTree = new Menu(layer, 1);
    playerCount = count;
    fx32 step;
    Unk_Vec2 pos;
    pos.x = 0x60000;
    pos.y = 0x64000;
    Unk_Vec2 textPos;
    textPos.y = 0x62000;
    Unk_Vec2 spritePos;
    spritePos.y = 0x5a000;
    step = 0x14000;
    rowCount = playerCount >= 4 ? 4 : playerCount;
    if (rowCount == 2) {
        pos.y += 0xe000;
        textPos.y += 0xe000;
        spritePos.y += 0xe000;
        step = 0x20000;
    } else if (rowCount == 3) {
        pos.y += 0x8000;
        textPos.y += 0x8000;
        spritePos.y += 0x8000;
        step = 0x16000;
    }
    for (int i = 0; i < rowCount; i++) {
        bestTimers[i].createSprites(pos, 1, 0, 0, 0, 1);
        nameTexts[i] = makeTextByName(fonts, "", 0x1b000, textPos.y, 0, 0, 0, 0xfc000);
        bottomTree->addNode(toNodePtr(nameTexts[i].ptr));
        barSprites[i] = new (spritePool) Visual2dSprite();
        barSprites[i]->setCellsName(H("HUD/Cell/updownsprites"));
        barSprites[i]->setCharsName(H("HUD/Cell/updownsprites"));
        barSprites[i]->setPaletteName(H("HUD/Cell/hud_ui_palette"));
        barSprites[i]->setPos(0xa8000, spritePos.y);
        barSprites[i]->screen = 1;
        barSprites[i]->setCell(4);
        barSprites[i]->depth = 8;
        layer->addVisual(barSprites[i].ptr);
        barEndSprites[i] = new (spritePool) Visual2dSprite();
        barEndSprites[i]->setCellsName(H("HUD/Cell/updownsprites"));
        barEndSprites[i]->setCharsName(H("HUD/Cell/updownsprites"));
        barEndSprites[i]->setPaletteName(H("HUD/Cell/hud_ui_palette"));
        barEndSprites[i]->setPos(0xa8000, spritePos.y);
        barEndSprites[i]->screen = 1;
        barEndSprites[i]->setCell(4);
        barEndSprites[i]->visible = 0;
        barEndSprites[i]->depth = 4;
        layer->addVisual(barEndSprites[i].ptr);
        pos.y += step;
        textPos.y += step;
        spritePos.y += step;
    }
    for (int i = 0; i < playerCount; i++) {
        timeUsed[i] = 0;
        bestTimes[i] = 0;
        tries[i] = 0;
    }
    upArrow = new (spritePool) Visual2dSprite();
    upArrow->setCellsName(H("HUD/Cell/updownsprites"));
    upArrow->setCharsName(H("HUD/Cell/updownsprites"));
    upArrow->setPaletteName(H("HUD/Cell/hud_ui_palette"));
    upArrow->setPos(0x80000, 0x4a000);
    upArrow->screen = 1;
    upArrow->setCell(3);
    layer->addVisual(upArrow.ptr);
    downArrow = new (spritePool) Visual2dSprite();
    downArrow->setCellsName(H("HUD/Cell/updownsprites"));
    downArrow->setCharsName(H("HUD/Cell/updownsprites"));
    downArrow->setPaletteName(H("HUD/Cell/hud_ui_palette"));
    downArrow->setPos(0x80000, 0xaf000);
    downArrow->screen = 1;
    downArrow->setCell(2);
    layer->addVisual(downArrow.ptr);
    playerText = makeTextByName(fonts, "", 0xf7000, 0x2a000, 3, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(playerText.ptr));
    playerTextSmall = makeTextByName(fonts, "", 0xf7000, 0x2a000, 2, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(playerTextSmall.ptr));
    s32 w;
    w = getTextWidth(getFont(uiFactory, 1).ptr, hotSeatPanelText("HotSeatStart"));
    startText = makeTextByName(fonts, "HotSeatStart", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(startText.ptr));
    w = getTextWidth(getFont(uiFactory, 1).ptr, hotSeatPanelText("HotSeatTime"));
    timeText = makeTextByName(fonts, "HotSeatTime", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(timeText.ptr));
    w = getTextWidth(getFont(uiFactory, 1).ptr, hotSeatPanelText("HotSeatNoTries"));
    noTriesText = makeTextByName(fonts, "HotSeatNoTries", 0xf7000, 0x4e000, w < 0xf8000, 2, 0, 0xfc000);
    topTree->addNode(toNodePtr(noTriesText.ptr));
    shown = 1;
    hideTexts();
}

void HotSeatPanel::destroy() {
    RefPtr<Layer> layer = application->getLayer(0);
    topTree = 0;
    bottomTree = 0;
    for (int i = 0; i < 4; i++) {
        bestTimers[i].removeSprites();
    }
    for (int i = 0; i < 4; i++) {
        nameTexts[i] = 0;
    }
    playerText = 0;
    playerTextSmall = 0;
    startText = 0;
    timeText = 0;
    noTriesText = 0;
    for (int i = 0; i < 4; i++) {
        if (barSprites[i].ptr != 0) {
            layer->removeVisual(barSprites[i].ptr);
        }
        barSprites[i] = 0;
        if (barEndSprites[i].ptr != 0) {
            layer->removeVisual(barEndSprites[i].ptr);
        }
        barEndSprites[i] = 0;
    }
    if (upArrow.ptr != 0) {
        layer->removeVisual(upArrow.ptr);
    }
    upArrow = 0;
    if (downArrow.ptr != 0) {
        layer->removeVisual(downArrow.ptr);
    }
    downArrow = 0;
    unk_000 = 0;
    playerCount = 0;
    timeLimit = 0;
    triesLimit = 0;
    selected = -1;
    barScale = 0;
    rowCount = 0;
}

#include <nitro/code32.h>

void HotSeatPanel::resetPlayers() {
    for (int i = 0; i < playerCount; i++) {
        timeUsed[i] = 0;
        bestTimes[i] = 0;
        tries[i] = 0;
        updateBar(i);
    }
}

void HotSeatPanel::update() {
    if (playerCount != 0 && unk_000) {
        updateBar(selected);
    }
}

void HotSeatPanel::showRanking(int sel) {
    for (int i = 0; i < rowCount; i++) {
        hudTimerResetCells(&bestTimers[i]);
    }
    selected = sel;
    std::vector<HotSeatPanelEntry> entries(playerCount);
    for (int i = 0; i < playerCount; i++) {
        entries[i].player = i;
        entries[i].time = bestTimes[i];
    }
    std::sort(entries.begin(), entries.end());
    s32 pos = 0;
    for (int i = 0; i < playerCount; i++) {
        playerRow[i] = -1;
        if (sel == entries[i].player) {
            pos = i;
        }
    }
    s32 n = playerCount;
    s32 below = n - pos - 1;
    s32 first = 0;
    if (pos >= rowCount) {
        first = pos - rowCount + 1;
    }
    s32 last = first + n;
    if (last > first + rowCount) {
        last = first + rowCount;
    }
    if (last > n) {
        last = n;
    }
    s32 row = 0;
    SaveTables* tables = saveTables;
    Profile* rec = (Profile*)tables->tables[tables->profile * 3].table;
    for (; first < last; first++) {
        rowPlayer[row] = entries[first].player;
        playerRow[entries[first].player] = row;
        nameTexts[row]->setPaletteOffset(sel == entries[first].player ? (u8)4 : (u8)0);
        nameTexts[row]->setVisible(1);
        char buf[64];
        copyString(buf, rec->hotSeatNames[entries[first].player]);
        u32 len = stringLength(buf);
        char* end = buf + len;
        while (getTextWidth(getFont(uiFactory, 0).ptr, buf) > 0x42000) {
            if (len == 1) {
                break;
            }
            *--end = 0;
            len--;
        }
        nameTexts[row]->setText(buf);
        if (sel == entries[first].player) {
            hudTimerResetCellsFor(&bestTimers[row], 0);
        }
        bestTimers[row].setShown(1);
        bestTimers[row].setTime(bestTimes[entries[first].player]);
        updateBar(entries[first].player);
        row++;
    }
    if (downArrow.ptr != 0) {
        downArrow->visible = below != 0 && playerCount > 4;
    }
    if (upArrow.ptr != 0) {
        upArrow->visible = pos != 0 && playerCount > 4;
    }
}

void HotSeatPanel::setBestTime(int playerIndex, s32 time) {
    s32 row = playerRow[playerIndex];
    if (row != -1) {
        bestTimers[row].setTime(time);
    }
    bestTimes[playerIndex] = time;
}

void HotSeatPanel::setTimeUsed(int player, s32 time) {
    timeUsed[player] = time;
}

void HotSeatPanel::setTries(int player, s32 count) {
    tries[player] = count;
}

void HotSeatPanel::show() {
    shown = 1;
    if (selected != -1) {
        showRanking(selected);
    }
}

void HotSeatPanel::hide() {
    for (int i = 0; i < rowCount; i++) {
        bestTimers[i].setShown(0);
        if (nameTexts[i].ptr != 0) {
            nameTexts[i]->setVisible(0);
        }
        if (barSprites[i].ptr != 0) {
            barSprites[i]->visible = 0;
        }
        if (barEndSprites[i].ptr != 0) {
            barEndSprites[i]->visible = 0;
        }
    }
    if (downArrow.ptr != 0) {
        downArrow->visible = 0;
    }
    if (upArrow.ptr != 0) {
        upArrow->visible = 0;
    }
    shown = 0;
    hideTexts();
}

void HotSeatPanel::setName(int playerIndex) {
    char buf[256];
    const char* name = hotSeatPlayerName(playerIndex);
    formatString(buf, sizeof(buf), hotSeatPanelText("HotSeatPlayer"), name);
    playerText->setText(buf);
    playerTextSmall->setText(buf);
    bool wide = getTextWidth(getFont(uiFactory, 3).ptr, buf) > 0xf2000;
    playerText->setVisible(!wide);
    playerTextSmall->setVisible(wide);
}

void HotSeatPanel::showStart(int playerIndex) {
    char buf[256];
    SaveTables* saveTables_ = saveTables;
    Profile* rec = (Profile*)saveTables_->tables[saveTables_->profile * 3].table;
    formatString(buf, sizeof(buf), hotSeatPanelText("HotSeatPlayer"), rec->hotSeatNames[playerIndex]);
    playerText->setText(buf);
    playerTextSmall->setText(buf);
    bool wide = getTextWidth(getFont(uiFactory, 3).ptr, buf) > 0xf2000;
    playerText->setVisible(!wide);
    playerTextSmall->setVisible(wide);
    startText->setVisible(1);
    timeText->setVisible(0);
    noTriesText->setVisible(0);
}

void HotSeatPanel::showOutOfTime(int playerIndex) {
    setName(playerIndex);
    startText->setVisible(1);
    timeText->setVisible(0);
    noTriesText->setVisible(0);
    startText->setVisible(0);
    timeText->setVisible(1);
}

void HotSeatPanel::showNoTries(int playerIndex) {
    setName(playerIndex);
    startText->setVisible(1);
    timeText->setVisible(0);
    noTriesText->setVisible(0);
    startText->setVisible(0);
    noTriesText->setVisible(1);
}

void HotSeatPanel::hideMessage() {
    hideTexts();
}

void HotSeatPanel::setTimeLimit(s32 timeLimit_) {
    timeLimit = timeLimit_;
    triesLimit = 0;
    barScale = FX_Div(timeLimit, 0x48000);
}

void HotSeatPanel::setTriesLimit(s32 triesLimit_) {
    triesLimit = triesLimit_;
    timeLimit = 0;
    fx32 limit = (fx32)((triesLimit << FX32_SHIFT) + 0.5);
    barScale = limit == 0 ? 0 : FX_Div(0x48000, limit);
}

void HotSeatPanel::updateBar(int playerIndex) {
    // REVISIT: y and q declared first, C style: a long-lived local declared at the top takes a higher callee-saved
    // register than one declared where it is assigned (row r7, q r8, y r9 as in the ROM).
    fx32 y;
    Unk_Vec2* q;
    s32 w;
    if (triesLimit != 0) {
        fx32 limit = (fx32)((triesLimit << FX32_SHIFT) + 0.5);
        fx32 triesUsed = (fx32)((tries[playerIndex] << FX32_SHIFT) + 0.5);
        w = FX_Mul(barScale, limit - triesUsed) >> FX32_SHIFT;
    } else {
        w = (0x48000 - divOrZero(timeUsed[playerIndex], barScale)) >> FX32_SHIFT;
    }
    s32 hi = w / 8;
    s32 lo = w % 8;
    if (hi > 9) {
        hi = 9;
    }
    s32 row = playerRow[playerIndex];
    if (hi < 0) {
        hi = 0;
    }
    if (lo < 0) {
        lo = 0;
    }
    s32 barCell = 13 - hi;
    s32 endCell = 22 - lo;
    if (row == -1) {
        return;
    }
    barSprites[row]->setCell(barCell);
    barSprites[row]->visible = shown;
    barSprites[row]->paletteOffset = playerIndex == selected ? 2 : 0;
    barEndSprites[row]->setCell(endCell);
    barEndSprites[row]->visible = lo != 0 && shown ? 1 : 0;
    Visual2dSprite* bar = barSprites[row].ptr;
    Visual2dSprite* barEnd = barEndSprites[row].ptr;
    // REVISIT: the position read and written through pointers to the two words (the ROM's add #44 / ldr [rX, #4]).
    Unk_Vec2* p = (Unk_Vec2*)&bar->x;
    q = (Unk_Vec2*)&barEnd->x;
    y = p->y;
    q->x = p->x + (fx32)((hi << 15) + 0.5);
    q->y = y;
    barEndSprites[row]->paletteOffset = playerIndex == selected ? 2 : 0;
}

