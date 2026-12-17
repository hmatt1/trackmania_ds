// Overlay 3, 0x0210c80c..0x0210de84 (.text), 0x02121a54..0x02121a6c (.init), 0x02121c28..0x02121c2c (.ctor),
// 0x02124598..0x02124984 (.data), 0x02126e38..0x02126e40 (.bss): one translation unit, Thumb code but the copies of
// the inline functions of the base class and the derived classes' vf15/vf16 (ARM).
//
// The statistics pages: StatisticsPageScreen, derived from FrontEndScreen (src/unk_ov003_0211fbb0.h), and four
// classes derived from it, which 0x02042b70 creates (src/unk_02042a10.cpp): RaceStatisticsScreen (index 0x89, the race
// records), PlatformStatisticsScreen (0x8a, platform), PuzzleStatisticsScreen (0x8b, puzzle) and PerformanceStatisticsScreen (0x8c,
// performance), the pages the statistics menu (src/unk_ov003_0210c654.cpp) leads to. They differ only in vf15 and
// vf16, the pages the left (node 1004) and right (1005) arrows lead to (0x98: none, no arrow). vf8 draws the title and
// the third save table's (Unk_020cc8b0) counts for the page's mode on the top screen (func_0210d250, func_0210c8b8)
// and the bottom one (func_0210ce54, func_0210c8b8), then the back button (1001, to the menu 0x88) and the arrows.
// The object starts with the copies of the base's inline functions (vf10, vf11, vf15, vf16), then the derived
// classes' constructors and the base's Thumb functions in the reverse of their order here, then the derived classes'
// destructors' and vf15/vf16 copies.
// See docs/2026-12-10_object_ov003_0210c80c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_0208a960.h"
#include "unk_0208a344.h"
#include "unk_02042600.h"
#include "unk_020ffbe0.h"

#include <nitro/code32.h>
#include "unk_ov003_0211fbb0.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

struct Unk_020ffcac;
extern "C" {
extern Unk_020ffcac* data_020ffcac;

Unk_0208fd8c* func_02090fa4(Unk_020ffc08* m, const char* s, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
Unk_0208e034* func_020acd98(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd60(Unk_020ffcac* p, u32 kind);
Unk_0208e034* func_020acd28(Unk_020ffcac* p, u32 kind);
void func_0208a380(char* dst, const char* src);

void func_ov003_021021c4(char* buf, int size, s32 a, s32 mode, int i, s32 c);
// REVISIT: as in src/unk_ov003_02100c3c.cpp.
void func_ov003_02111978(FrontEndScreen* p, Unk_Ptr<Unk_02090a08> b, u32 x, u32 y, u32 z, Unk_Vec2* pos);
}

// ---- the unit ----

// REVISIT: named after its D1 (its constructor is inline in the four derived classes' constructors).
// EVIDENCE: StatisticsPageScreen: the base of the statistics pages 0x89..0x8c: top
//   "FrontEnd/Screen/GenericBlankTopBG_B", draws the page's title ("StatisticsRaceRecordsTitle", ...) and the third
//   save table's counts ("StatisticsRaceTime", "StatisticsPlayTime", ...), back to 0x88. Was Unk_ov003_0210dd30.
struct StatisticsPageScreen : FrontEndScreen {
    s32 unk_58;  // the id of the node the pad is on (-1: none), kept by vf7; nothing reads it

    StatisticsPageScreen(u32 index) : FrontEndScreen(index) {}
    virtual ~StatisticsPageScreen();
    virtual void enter(int arg);
    virtual void leave(int arg);
    virtual void updateScreen(int arg);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual const char* topScreenBackground() { return "FrontEnd/Screen/GenericBlankTopBG_B"; }
    virtual const char* bottomScreenBackground() { return "FrontEnd/Screen/GenericBlankBottomBG_B"; }
    virtual u32 vf15() { return 0x98; }
    virtual u32 vf16() { return 0x98; }

    // The pages' contents by the screen's index (0x8d, "StatisticsRecentPlayersTitle", has none).
    void func_0210c8b4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    void func_0210c8b8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    void func_0210ce54(Unk_Ptr<Unk_02090a08> b, int mode);
    void func_0210d250(Unk_Ptr<Unk_02090a08> a, int mode);
};

#include <nitro/codereset.h>

// The place of the titles (set by __sinit_ov003_02121a54).
static Unk_Vec2 data_ov003_02126e38(FX32_CONST(128), FX32_CONST(25));

// The third save table (as in src/unk_ov003_02100c3c.cpp).
static inline Unk_020cc8b0* Unk_ov003_0210c80c_rec() {
    SaveTables* q = saveTables;
    return (Unk_020cc8b0*)q->tables[q->profile * 3 + 2].table;
}

// A text by its name.
static inline const char* Unk_ov003_0210c80c_text(const char* name) {
    Unk_020ffbe0* t = data_020ffbe0;
    return func_0208a4a4(t, func_0208a4c8(t, name));
}

// The names of the favourite environment and mode.
// REVISIT: static functions defined at the end of the file (the compiler inlines them, and pools their strings
// before the functions that use them, as in the ROM); their real form is not known.
static void Unk_ov003_0210c80c_envName(char* buf);
static void Unk_ov003_0210c80c_modeName(char* buf);

// The id of the node the pad is on (-1: none), the node released at once.
// REVISIT: an inline helper, as in src/unk_ov003_0210435c.cpp; its real form is not known.
static inline s32 Unk_ov003_0210c80c_id(Unk_02090a08* tree) {
    Unk_020ba574_Ptr<Unk_0208e034> n = tree->func_020ba574();
    return n.ptr != 0 ? n->unk_08 : -1;
}

// A time (fx32 seconds, 0..5999.99) as "h:mm:ss".
// REVISIT: an inline helper (the same code in func_0210d250's two branches and func_0210c8b8); its real form, and
// how the original wrote the limit 0x0176ffd7, are not known.
static inline void Unk_ov003_0210c80c_time(char* buf, char* tbuf, fx32 t) {
    if (t < 0) {
        t = 0;
    } else if (t >= FX32_CONST(5999.99)) {
        t = FX32_CONST(5999.99);
    }
    s32 s = t >> FX32_SHIFT;
    s32 h = s / 3600;
    s -= h * 3600;
    s32 m = s / 60;
    s -= m * 60;
    func_0208a344(buf, 30, "%s", func_0208a344(tbuf, 15, "%d:%02d:%02d", h, m, s));
}

StatisticsPageScreen::~StatisticsPageScreen() {}

// REVISIT: vf3 and vf5 only call the base's (tail calls); why they exist is not known.
void StatisticsPageScreen::enter(int arg) {
    FrontEndScreen::enter(arg);
}

void StatisticsPageScreen::leave(int arg) {
    FrontEndScreen::leave(arg);
}

void StatisticsPageScreen::updateScreen(int arg) {
    func_020d0714().ptr->func_020901f8();
    s32 r = func_020d06f4().ptr->func_020901f8();
    // The ROM tests -1 first and puts its block last: the switch is in the `if`.
    if (r != -1) {
        switch (r) {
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
        s32 id = Unk_ov003_0210c80c_id(func_020d06f4().ptr);
        if (unk_58 != id) {
            unk_58 = id;
        }
    }
}

void StatisticsPageScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    switch (index) {
    case 0x89:
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "StatisticsRaceRecordsTitle", data_ov003_02126e38.x,
                                           data_ov003_02126e38.y, 1, 1, 0, FX32_CONST(252)));
        func_0210d250(a, 0);
        func_0210ce54(b, 0);
        break;
    case 0x8a:
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "StatisticsPlatformRecordsTitle", data_ov003_02126e38.x,
                                           data_ov003_02126e38.y, 1, 1, 0, FX32_CONST(252)));
        func_0210d250(a, 2);
        func_0210ce54(b, 2);
        break;
    case 0x8b:
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "StatisticsPuzzleRecordsTitle", data_ov003_02126e38.x,
                                           data_ov003_02126e38.y, 1, 1, 0, FX32_CONST(252)));
        func_0210d250(a, 1);
        func_0210ce54(b, 1);
        break;
    case 0x8c:
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "StatisticsPerformanceTitle", data_ov003_02126e38.x,
                                           data_ov003_02126e38.y, 1, 1, 0, FX32_CONST(252)));
        func_0210c8b8(a, b);
        break;
    case 0x8d:
        a.ptr->func_0209073c(func_02091010(data_020ffc08, "StatisticsRecentPlayersTitle", data_ov003_02126e38.x,
                                           data_ov003_02126e38.y, 1, 1, 0, FX32_CONST(252)));
        func_0210c8b4(a, b);
        break;
    }
    b.ptr->func_0209073c(func_020acd98(data_020ffcac, 0x19));
    if (vf15() != 0x98) {
        b.ptr->func_0209073c(func_020acd60(data_020ffcac, 0x1a));
    }
    if (vf16() != 0x98) {
        b.ptr->func_0209073c(func_020acd28(data_020ffcac, 0x1b));
    }
}

void StatisticsPageScreen::func_0210d250(Unk_Ptr<Unk_02090a08> a, int mode) {
    char buf[30];
    char tbuf[15];
    Unk_020ffc08* m = data_020ffc08;
    Unk_020cc8b0* rec = Unk_ov003_0210c80c_rec();
    fx32 y = FX32_CONST(60);
    if (mode == 1) {
        Unk_ov003_0210c80c_time(buf, tbuf, rec->unk_08[mode]);
        a.ptr->func_0209073c(func_02091010(m, "StatisticsRaceTime", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
    } else {
        Unk_ov003_0210c80c_time(buf, tbuf, rec->unk_08[mode]);
        a.ptr->func_0209073c(func_02091010(m, "StatisticsPlayTime", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
        func_0208a344(buf, 30, "%u", rec->unk_1C[mode]);
        y += FX32_CONST(35);
        a.ptr->func_0209073c(func_02091010(m, "StatisticsResetCount", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), y + FX32_CONST(15), 0, 1, 0, FX32_CONST(252)));
    }
    func_0208a344(buf, 30, "%u", rec->unk_28[mode]);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsNumChallenges", FX32_CONST(128), y + FX32_CONST(35), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), y + FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%u", rec->unk_3C[mode]);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsFinishCount", FX32_CONST(128), y + FX32_CONST(70), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), y + FX32_CONST(85), 0, 1, 0, FX32_CONST(252)));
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
    u32 c;
    u32 d;
    u8 i;
    if (Unk_ov003_0210c80c_rec()->func_020cba44(mode, &c, &d, &i)) {
        func_ov003_021021c4(buf, 30, Unk_ov003_0210c80c_kind(mode), d, i, c);
    } else {
        func_0208a380(buf, "--");
    }
}

void StatisticsPageScreen::func_0210ce54(Unk_Ptr<Unk_02090a08> b, int mode) {
    char buf[30];
    Unk_020ffc08* m = data_020ffc08;
    Unk_020cc8b0* rec = Unk_ov003_0210c80c_rec();
    fx32 y = FX32_CONST(50);
    b.ptr->func_0209073c(func_02091010(m, "StatisticsCoppers", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%uc", rec->func_020cc2a4(mode));
    b.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(65), 0, 1, 0, FX32_CONST(252)));
    if (mode == 0) {
        Unk_ov003_0210c80c_envName(buf);
        y += FX32_CONST(35);
        b.ptr->func_0209073c(
            func_02091010(m, "StatisticsFavouriteEnvironment", FX32_CONST(128), y, 0, 1, 0, FX32_CONST(252)));
        b.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), y + FX32_CONST(15), 0, 1, 0, FX32_CONST(252)));
    }
    Unk_ov003_0210c80c_challenge(buf, mode);
    b.ptr->func_0209073c(func_02091010(m, "StatisticsFavouriteChallenge", FX32_CONST(128), y + FX32_CONST(35), 0, 1,
                                       0, FX32_CONST(252)));
    b.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), y + FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    // The medal counts of the mode (as the environment menu draws them); only modes 0..2 come here.
    int k;
    if (mode == 0) {
        k = 1;
    } else if (mode == 1) {
        k = 7;
    } else if (mode == 2) {
        k = 8;
    }
    func_ov003_02111978(this, b, rec->func_020cc164(2, k), rec->func_020cc164(1, k), rec->func_020cc164(0, k),
                        &Unk_Vec2(FX32_CONST(82), FX32_CONST(187)));
}

// The index 0..4 of the save table's counts.
// REVISIT: an enumeration: in func_0210c8b8 the ROM computes the index 4 times 4 at run time (once for two reads);
// an enum-typed local gives that, an int (or a literal, a const, a mapping function) is folded. The enumerators'
// names are not known.
enum Unk_ov003_0210c80c_Index { Unk_ov003_0210c80c_Index_0, Unk_ov003_0210c80c_Index_4 = 4 };

void StatisticsPageScreen::func_0210c8b8(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    char buf[30];
    char tbuf[15];
    Unk_020ffc08* m = data_020ffc08;
    Unk_020cc8b0* rec = Unk_ov003_0210c80c_rec();
    Unk_ov003_0210c80c_Index i = Unk_ov003_0210c80c_Index_4;
    Unk_ov003_0210c80c_time(buf, tbuf, rec->unk_08[i]);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsPlayTime", FX32_CONST(128), FX32_CONST(60), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(75), 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%d", rec->unk_28[i]);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsNumRaces", FX32_CONST(128), FX32_CONST(95), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(110), 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%u", rec->unk_46C);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsRacesWon", FX32_CONST(128), FX32_CONST(130), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(145), 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%u", rec->unk_470);
    a.ptr->func_0209073c(
        func_02091010(m, "StatisticsRacesLost", FX32_CONST(128), FX32_CONST(165), 0, 1, 0, FX32_CONST(252)));
    a.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(180), 0, 1, 0, FX32_CONST(252)));
    func_0208a344(buf, 30, "%dc", rec->func_020cc2a4(4));
    b.ptr->func_0209073c(
        func_02091010(m, "StatisticsCoppers", FX32_CONST(128), FX32_CONST(50), 0, 1, 0, FX32_CONST(252)));
    b.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(65), 0, 1, 0, FX32_CONST(252)));
    Unk_ov003_0210c80c_modeName(buf);
    b.ptr->func_0209073c(
        func_02091010(m, "StatisticsFavouriteMode", FX32_CONST(128), FX32_CONST(85), 0, 1, 0, FX32_CONST(252)));
    b.ptr->func_0209073c(func_02090fa4(m, buf, FX32_CONST(128), FX32_CONST(100), 0, 1, 0, FX32_CONST(252)));
}

void StatisticsPageScreen::func_0210c8b4(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {}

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
    switch (Unk_ov003_0210c80c_rec()->func_020cb9d4()) {
    case 0:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("NetRoundMode"));
        break;
    case 1:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("HotseatGameModeTimeAttack"));
        break;
    case 2:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("NetChampMode"));
        break;
    case 0xffff:  // none (func_020cb9d4)
    default:
        func_0208a380(buf, "--");
        break;
    }
}

static void Unk_ov003_0210c80c_envName(char* buf) {
    switch (Unk_ov003_0210c80c_rec()->func_020cbb68()) {
    case 0:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackStadiumPrefix"));
        break;
    case 1:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackDesertPrefix"));
        break;
    case 2:
        func_0208a344(buf, 30, "%s", Unk_ov003_0210c80c_text("TrackRallyPrefix"));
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
