// Overlay 3, 0x0210c80c..0x0210de84 (.text), 0x02121a54..0x02121a6c (.init), 0x02121c28..0x02121c2c (.ctor),
// 0x02124598..0x02124984 (.data), 0x02126e38..0x02126e40 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf15/vf16 (ARM).
//
// The statistics pages: StatisticsPageScreen, derived from FrontEndScreen (src/unk_ov003_0211fbb0.h), and four
// classes derived from it, which 0x02042b70 creates (src/unk_02042a10.cpp): RaceStatisticsScreen (index 0x89, the race
// records), PlatformStatisticsScreen (0x8a, platform), PuzzleStatisticsScreen (0x8b, puzzle) and PerformanceStatisticsScreen (0x8c,
// performance), the pages the statistics menu (src/unk_ov003_0210c654.cpp) leads to. They differ only in vf15 and
// vf16, the pages the left (node 1004) and right (1005) arrows lead to (0x98: none, no arrow). vf8 draws the title and
// the third save table's (ProfileProgress) counts for the page's mode on the top screen (addPlayCounts, addPerformance)
// and the bottom one (addRecords, addPerformance), then the back button (1001, to the menu 0x88) and the arrows.
// The object starts with the copies of the base's inline functions (vf10, vf11, vf15, vf16), then the derived
// classes' constructors and the base's Thumb functions in the reverse of their order here, then the derived classes'
// destructors' and vf15/vf16 copies.
// See docs/2026-12-10_object_ov003_0210c80c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "menus/ui_nodes.h"
#include "menus/string_helpers.h"
#include "save_tables.h"
#include "menus/text_table.h"

#include <nitro/code32.h>
#include "front_end_menu_item.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct UiSpriteTable;
extern "C" {
extern UiSpriteTable* uiSpriteTable;

TextNode* makeText(UiFactory* self, const char* text, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
TextNode* makeTextByName(UiFactory* self, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
MenuNode* makeBButton(UiSpriteTable* self, u32 kind);
MenuNode* makeLButton(UiSpriteTable* self, u32 kind);
MenuNode* makeRButton(UiSpriteTable* self, u32 kind);
void func_0208a380(char* dst, const char* src);

void getChallengeName(char* buf, int size, s32 a, s32 mode, int challenge, s32 env);
// REVISIT: as in src/unk_ov003_02100c3c.cpp.
void drawMedalCounts(FrontEndScreen* self, Unk_Ptr<Menu> menu, u32 bronze, u32 silver, u32 gold, Unk_Vec2* pos);
}

// ---- the unit ----

// REVISIT: named after its D1 (its constructor is inline in the four derived classes' constructors).
// EVIDENCE: StatisticsPageScreen: the base of the statistics pages 0x89..0x8c: top
//   "FrontEnd/Screen/GenericBlankTopBG_B", draws the page's title ("StatisticsRaceRecordsTitle", ...) and the third
//   save table's counts ("StatisticsRaceTime", "StatisticsPlayTime", ...), back to 0x88. Was Unk_ov003_0210dd30.
struct StatisticsPageScreen : FrontEndScreen {
    s32 unk_58;  // the id of the node the pad is on (-1: none), kept by vf7; nothing reads it

    StatisticsPageScreen(u32 index_) : FrontEndScreen(index_) {}
    virtual ~StatisticsPageScreen();
    virtual void enter(int prevState);
    virtual void leave(int nextState);
    virtual void updateScreen(int frames);
    virtual void makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/GenericBlankTopBG_B"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankBottomBG_B"; }
    virtual u32 vf15() { return 0x98; }
    virtual u32 vf16() { return 0x98; }

    // The pages' contents by the screen's index (0x8d, "StatisticsRecentPlayersTitle", has none).
    void addRecentPlayers(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    void addPerformance(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_);
    void addRecords(Unk_Ptr<Menu> itemMenu_, int mode);
    void addPlayCounts(Unk_Ptr<Menu> titleMenu_, int mode);
};

#include <nitro/codereset.h>

// The place of the titles (set by __sinit_ov003_02121a54).
// EVIDENCE: the place of each statistics page's title ("StatisticsRaceRecordsTitle" ...). Was data_ov003_02126e38.
static Unk_Vec2 statisticsTitlePos(FX32_CONST(128), FX32_CONST(25));

// The third save table (as in src/unk_ov003_02100c3c.cpp).
static inline ProfileProgress* Unk_ov003_0210c80c_rec() {
    SaveTables* saveTables_ = saveTables;
    return (ProfileProgress*)saveTables_->tables[saveTables_->profile * 3 + 2].table;
}

// A text by its name.
static inline const char* Unk_ov003_0210c80c_text(const char* name) {
    TextTable* textTable_ = textTable;
    return textTableGetText(textTable_, textTableFindId(textTable_, name));
}

// The names of the favourite environment and mode.
// REVISIT: static functions defined at the end of the file (the compiler inlines them, and pools their strings
// before the functions that use them, as in the ROM); their real form is not known.
static void Unk_ov003_0210c80c_envName(char* buf);
static void Unk_ov003_0210c80c_modeName(char* buf);

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_0210c80c_id(Menu* tree) {
    Unk_020ba574_Ptr<MenuNode> n = tree->getSelectedNode();
    return n.ptr != 0 ? n->id : -1;
}

// A time (fx32 seconds, 0..5999.99) as "h:mm:ss".
// REVISIT: an inline helper (the same code in addPlayCounts's two branches and addPerformance); its real form, and
// how the original wrote the limit 0x0176ffd7, are not known.
static inline void Unk_ov003_0210c80c_time(char* buf, char* tbuf, fx32 time) {
    if (time < 0) {
        time = 0;
    } else if (time >= FX32_CONST(5999.99)) {
        time = FX32_CONST(5999.99);
    }
    s32 seconds = time >> FX32_SHIFT;
    s32 hours = seconds / 3600;
    seconds -= hours * 3600;
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    formatString(buf, 30, "%s", formatString(tbuf, 15, "%d:%02d:%02d", hours, minutes, seconds));
}

StatisticsPageScreen::~StatisticsPageScreen() {}

// REVISIT: enter and leave only call the base's (tail calls); why they exist is not known.
void StatisticsPageScreen::enter(int prevState) {
    FrontEndScreen::enter(prevState);
}

void StatisticsPageScreen::leave(int nextState) {
    FrontEndScreen::leave(nextState);
}

void StatisticsPageScreen::updateScreen(int frames) {
    getTitleMenu().ptr->update();
    s32 menuResult = getItemMenu().ptr->update();
    // The ROM tests -1 first and puts its block last: the switch is in the `if`.
    if (menuResult != -1) {
        switch (menuResult) {
        case 1001:
            goTo(0x88, 0, 0, 0, 1);
            break;
        case 1004:
            if (vf15() != 0x98) {
                goTo(vf15(), 0, 0, 0, 1);
            }
            break;
        case 1005:
            if (vf16() != 0x98) {
                goTo(vf16(), 0, 0, 0, 1);
            }
            break;
        }
    } else {
        s32 id = Unk_ov003_0210c80c_id(getItemMenu().ptr);
        if (unk_58 != id) {
            unk_58 = id;
        }
    }
}

void StatisticsPageScreen::makeMenus(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    switch (index) {
    case 0x89:
        titleMenu_.ptr->addNode(makeTextByName(uiFactory, "StatisticsRaceRecordsTitle", statisticsTitlePos.x,
                                           statisticsTitlePos.y, 1, 1, 0, FX32_CONST(252)));
        addPlayCounts(titleMenu_, 0);
        addRecords(itemMenu_, 0);
        break;
    case 0x8a:
        titleMenu_.ptr->addNode(makeTextByName(uiFactory, "StatisticsPlatformRecordsTitle", statisticsTitlePos.x,
                                           statisticsTitlePos.y, 1, 1, 0, FX32_CONST(252)));
        addPlayCounts(titleMenu_, 2);
        addRecords(itemMenu_, 2);
        break;
    case 0x8b:
        titleMenu_.ptr->addNode(makeTextByName(uiFactory, "StatisticsPuzzleRecordsTitle", statisticsTitlePos.x,
                                           statisticsTitlePos.y, 1, 1, 0, FX32_CONST(252)));
        addPlayCounts(titleMenu_, 1);
        addRecords(itemMenu_, 1);
        break;
    case 0x8c:
        titleMenu_.ptr->addNode(makeTextByName(uiFactory, "StatisticsPerformanceTitle", statisticsTitlePos.x,
                                           statisticsTitlePos.y, 1, 1, 0, FX32_CONST(252)));
        addPerformance(titleMenu_, itemMenu_);
        break;
    case 0x8d:
        titleMenu_.ptr->addNode(makeTextByName(uiFactory, "StatisticsRecentPlayersTitle", statisticsTitlePos.x,
                                           statisticsTitlePos.y, 1, 1, 0, FX32_CONST(252)));
        addRecentPlayers(titleMenu_, itemMenu_);
        break;
    }
    itemMenu_.ptr->addNode(makeBButton(uiSpriteTable, 0x19));
    if (vf15() != 0x98) {
        itemMenu_.ptr->addNode(makeLButton(uiSpriteTable, 0x1a));
    }
    if (vf16() != 0x98) {
        itemMenu_.ptr->addNode(makeRButton(uiSpriteTable, 0x1b));
    }
}

// EVIDENCE: addPlayCounts: the top screen's counts of a mode: "StatisticsPlayTime" ("StatisticsRaceTime" for puzzle),
//   "StatisticsResetCount", "StatisticsNumChallenges", "StatisticsFinishCount". Was func_0210d250.
void StatisticsPageScreen::addPlayCounts(Unk_Ptr<Menu> titleMenu_, int mode) {
    char buf[30];
    char tbuf[15];
    UiFactory* uiFactory_ = uiFactory;
    ProfileProgress* rec = Unk_ov003_0210c80c_rec();
    fx32 y = FX32_CONST(60);
    if (mode == 1) {
        Unk_ov003_0210c80c_time(buf, tbuf, rec->playTime[mode]);
        titleMenu_.ptr->addNode(makeTextByName(uiFactory_, "StatisticsRaceTime", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
    } else {
        Unk_ov003_0210c80c_time(buf, tbuf, rec->playTime[mode]);
        titleMenu_.ptr->addNode(makeTextByName(uiFactory_, "StatisticsPlayTime", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
        formatString(buf, 30, "%u", rec->resetCount[mode]);
        y += FX32_CONST(35);
        titleMenu_.ptr->addNode(makeTextByName(uiFactory_, "StatisticsResetCount", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), y + FX32_CONST(15), 0, 1, 0, FX32_CONST(252)));
    }
    formatString(buf, 30, "%u", rec->challengeCount[mode]);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsNumChallenges", FX32_CONST(128), y + FX32_CONST(35), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), y + FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%u", rec->finishCount[mode]);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsFinishCount", FX32_CONST(128), y + FX32_CONST(70), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), y + FX32_CONST(85), 0, 1, 0, FX32_CONST(252)));
}

// The mode (for the save table's functions) of an index 0..4: the reverse of the save table's mapping of a mode to
// 0..4 (src/unk_020cb8b8.cpp's modeIndex), which maps 1 and 3 to 0; so 0 is tested twice.
// REVISIT: written as the reverse of that mapping; its real form is not known.
static inline int Unk_ov003_0210c80c_kind(int mode) {
    if (mode == 0) {
        return 1;
    } else if (mode == 0) {
        return 3;
    } else if (mode == 1) {
        return 7;
    } else if (mode == 2) {
        return 8;
    } else if (mode == 4) {
        return 2;
    } else if (mode == 3) {
        return 9;
    }
    return 1;
}

// The favourite challenge's name ("--": none).
// REVISIT: an inline helper, for its locals' stack places (after the caller's temporaries); its real form is not
// known.
static inline void Unk_ov003_0210c80c_challenge(char* buf, int mode) {
    u32 environment;
    u32 difficulty;
    u8 challenge;
    if (Unk_ov003_0210c80c_rec()->getFavouriteChallenge(mode, &environment, &difficulty, &challenge)) {
        getChallengeName(buf, 30, Unk_ov003_0210c80c_kind(mode), difficulty, challenge, environment);
    } else {
        func_0208a380(buf, "--");
    }
}

// EVIDENCE: addRecords: the bottom screen's records of a mode: "StatisticsCoppers", "StatisticsFavouriteEnvironment"
//   (races), "StatisticsFavouriteChallenge" and the medal counts. Was func_0210ce54.
void StatisticsPageScreen::addRecords(Unk_Ptr<Menu> itemMenu_, int mode) {
    char buf[30];
    UiFactory* uiFactory_ = uiFactory;
    ProfileProgress* rec = Unk_ov003_0210c80c_rec();
    fx32 y = FX32_CONST(50);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "StatisticsCoppers", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%uc", rec->getCoppers(mode));
    itemMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(65), 0, 1, 0, FX32_CONST(252)));
    if (mode == 0) {
        Unk_ov003_0210c80c_envName(buf);
        y += FX32_CONST(35);
        itemMenu_.ptr->addNode(
            makeTextByName(uiFactory_, "StatisticsFavouriteEnvironment", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        itemMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), y + FX32_CONST(15), 0, 1, 0, FX32_CONST(252)));
    }
    Unk_ov003_0210c80c_challenge(buf, mode);
    itemMenu_.ptr->addNode(makeTextByName(uiFactory_, "StatisticsFavouriteChallenge", FX32_CONST(128), y + FX32_CONST(35), 0, 1,
                                       0, FX32_CONST(252)));
    itemMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), y + FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    // The medal counts of the mode (as the environment menu draws them); only modes 0..2 come here.
    int k;
    if (mode == 0) {
        k = 1;
    } else if (mode == 1) {
        k = 7;
    } else if (mode == 2) {
        k = 8;
    }
    drawMedalCounts(this, itemMenu_, rec->getMedalCount(2, k), rec->getMedalCount(1, k), rec->getMedalCount(0, k),
                        &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
}

// The index 0..4 of the save table's counts.
// REVISIT: an enumeration: in addPerformance the ROM computes the index 4 times 4 at run time (once for two reads);
// an enum-typed local gives that, an int (or a literal, a const, a mapping function) is folded. The enumerators'
// names are not known.
enum Unk_ov003_0210c80c_Index { Unk_ov003_0210c80c_Index_0, Unk_ov003_0210c80c_Index_4 = 4 };

// EVIDENCE: addPerformance: the performance page (0x8c, "StatisticsPerformanceTitle"): "StatisticsPlayTime",
//   "StatisticsNumRaces", "StatisticsRacesWon", "StatisticsRacesLost", "StatisticsCoppers", "StatisticsFavouriteMode". Was
//   func_0210c8b8.
void StatisticsPageScreen::addPerformance(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {
    char buf[30];
    char tbuf[15];
    UiFactory* uiFactory_ = uiFactory;
    ProfileProgress* rec = Unk_ov003_0210c80c_rec();
    Unk_ov003_0210c80c_Index i = Unk_ov003_0210c80c_Index_4;
    Unk_ov003_0210c80c_time(buf, tbuf, rec->playTime[i]);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsPlayTime", FX32_CONST(128), FX32_CONST(60), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%d", rec->challengeCount[i]);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsNumRaces", FX32_CONST(128), FX32_CONST(95), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(110), 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%u", rec->racesWon);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsRacesWon", FX32_CONST(128), FX32_CONST(130), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(145), 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%u", rec->racesLost);
    titleMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsRacesLost", FX32_CONST(128), FX32_CONST(165), 0, 1, 0, FX32_CONST(252)));
    titleMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(180), 0, 1, 0, FX32_CONST(252)));
    formatString(buf, 30, "%dc", rec->getCoppers(4));
    itemMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsCoppers", FX32_CONST(128), FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    itemMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(65), 0, 1, 0, FX32_CONST(252)));
    Unk_ov003_0210c80c_modeName(buf);
    itemMenu_.ptr->addNode(
        makeTextByName(uiFactory_, "StatisticsFavouriteMode", FX32_CONST(128), FX32_CONST(85), 0, 1, 0, FX32_CONST(252)));
    itemMenu_.ptr->addNode(makeText(uiFactory_, buf, FX32_CONST(128), FX32_CONST(100), 0, 1, 0, FX32_CONST(252)));
}

// EVIDENCE: addRecentPlayers: makeMenus calls it for 0x8d after the title "StatisticsRecentPlayersTitle"; empty. Was
//   func_0210c8b4.
void StatisticsPageScreen::addRecentPlayers(Unk_Ptr<Menu> titleMenu_, Unk_Ptr<Menu> itemMenu_) {}

// EVIDENCE: RaceStatisticsScreen: screen 0x89, StatisticsPageScreen with "StatisticsRaceRecordsTitle" (the
//   statistics menu's "StatisticsRaceButton"). Was Unk_ov003_0210c894.
struct RaceStatisticsScreen : StatisticsPageScreen {
    RaceStatisticsScreen();
    virtual u32 vf15();
    virtual u32 vf16();
};

// EVIDENCE: PlatformStatisticsScreen: screen 0x8a, StatisticsPageScreen with "StatisticsPlatformRecordsTitle". Was
//   Unk_ov003_0210c874.
struct PlatformStatisticsScreen : StatisticsPageScreen {
    PlatformStatisticsScreen();
    virtual u32 vf15();
    virtual u32 vf16();
};

// EVIDENCE: PuzzleStatisticsScreen: screen 0x8b, StatisticsPageScreen with "StatisticsPuzzleRecordsTitle". Was
//   Unk_ov003_0210c854.
struct PuzzleStatisticsScreen : StatisticsPageScreen {
    PuzzleStatisticsScreen();
    virtual u32 vf15();
    virtual u32 vf16();
};

// EVIDENCE: PerformanceStatisticsScreen: screen 0x8c, StatisticsPageScreen with "StatisticsPerformanceTitle"
//   ("StatisticsNumRaces", "StatisticsRacesWon", "StatisticsFavouriteMode"; the statistics menu's
//   "StatisticsMultiplayerButton"). Was Unk_ov003_0210c834.
struct PerformanceStatisticsScreen : StatisticsPageScreen {
    PerformanceStatisticsScreen();
    virtual u32 vf15();
    virtual u32 vf16();
};

RaceStatisticsScreen::RaceStatisticsScreen() : StatisticsPageScreen(0x89) {}
PlatformStatisticsScreen::PlatformStatisticsScreen() : StatisticsPageScreen(0x8a) {}
PuzzleStatisticsScreen::PuzzleStatisticsScreen() : StatisticsPageScreen(0x8b) {}
PerformanceStatisticsScreen::PerformanceStatisticsScreen() : StatisticsPageScreen(0x8c) {}

static void Unk_ov003_0210c80c_modeName(char* buf) {
    switch (Unk_ov003_0210c80c_rec()->getFavouriteNetworkMode()) {
    case 0:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("NetRoundMode"));
        break;
    case 1:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("HotseatGameModeTimeAttack"));
        break;
    case 2:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("NetChampMode"));
        break;
    case 0xffff:  // none (getFavouriteNetworkMode)
    default:
        func_0208a380(buf, "--");
        break;
    }
}

static void Unk_ov003_0210c80c_envName(char* buf) {
    switch (Unk_ov003_0210c80c_rec()->getFavouriteEnvironment()) {
    case 0:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackStadiumPrefix"));
        break;
    case 1:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackDesertPrefix"));
        break;
    case 2:
        formatString(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackRallyPrefix"));
        break;
    case 3:
        func_0208a380(buf, "--");
        break;
    }
}

#include <nitro/code32.h>
inline u32 RaceStatisticsScreen::vf15() { return 0x8c; }
inline u32 RaceStatisticsScreen::vf16() { return 0x8a; }
inline u32 PlatformStatisticsScreen::vf15() { return 0x89; }
inline u32 PlatformStatisticsScreen::vf16() { return 0x8b; }
inline u32 PuzzleStatisticsScreen::vf15() { return 0x8a; }
inline u32 PuzzleStatisticsScreen::vf16() { return 0x8c; }
inline u32 PerformanceStatisticsScreen::vf15() { return 0x8b; }
inline u32 PerformanceStatisticsScreen::vf16() { return 0x89; }
#include <nitro/codereset.h>

