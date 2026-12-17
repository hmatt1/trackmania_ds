// 0x020c4f64..0x020c5718 (.text), 0x020e3f18..0x020e4018 (.data): one translation unit, all ARM code.
//
// GhostSelectScreen, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x58), derived from
// MenuScreen (src/unk_020bb914.h), with a slot of its own (vf28). Its vf15 adds five items ("GhostAll", "GhostGold",
// "GhostSilver", "GhostBronze", "GhostNone"), each with a time written as minutes:seconds:hundredths (func_020c4fac);
// its vf26 adds the title "SelectGhostTitle" and a text made by overlay 2. vf3 and vf5 tell the players (overlay 2's
// playerManager) which of them are on. The functions come in the reverse of their order here, after the destructor's
// copies.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020bb914.h"
#include "unk_020ffc58.h"
#include "unk_02042600.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

struct RaceTrack;
struct Unk_020ffcac;
extern "C" {
extern RaceTrack* raceTrack;
extern Unk_020ffcac* data_020ffcac;

Unk_0208fd8c* func_02091010(Unk_020ffc08* m, const char* name, fx32 x, fx32 y, int font, s32 halign, s32 valign,
                            fx32 width);
// REVISIT: 0x0208f868 makes the counted pointer to the node from the text's (src/unk_0208a960.h, Unk_ptrFrom); its
// real form is not known.
Unk_Ptr<Unk_0208e034> func_0208f868(Unk_0208fd8c* p);
Unk_0208e034* func_020acabc(Unk_020ffcac* p, const char* s);
void updateRace(RaceTrack* p);

void getGhostFinishTimes(s32* a, s32* b, s32* c);
void getTrackNameAndAuthor(char* a, u32 aSize, char* b, u32 bSize);
void raceHudSetGhostChoice(RaceHud* p, u32 i);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);
void raceHudShowTop(RaceHud* p);
void raceHudShowBottom(RaceHud* p);
void raceHudHideTop(RaceHud* p);
void raceHudHideBottom(RaceHud* p);
void func_ov002_02115bac(RaceTrack* p);
}

// ---- the unit ----

// EVIDENCE: "SelectGhostTitle" and the items "GhostAll", "GhostGold", "GhostSilver", "GhostBronze", "GhostNone";
//   leave shows those ghosts and passes the choice to raceHudSetGhostChoice; the pause screen's "RestartRaceMsg"
//   leads here (0x58) in mode 1. Was Unk_020c56ec.
struct GhostSelectScreen : MenuScreen {
    u32 chosenGhost;  // EVIDENCE: the item chosen, selected again next time (makeMenus). Was unk_B4.

    GhostSelectScreen();
    // REVISIT: inline for the order of its copies (D1, D0 at the start of the object), as in src/unk_02091efc.cpp.
    virtual ~GhostSelectScreen() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void leave(int arg);
    virtual void makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p);
    virtual void makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b);
    virtual void vf28(const char* name, s32 a, fx32 time, Unk_020bb914_Items* items);

    void func_020c4fac(fx32 time, char* buf);
};

GhostSelectScreen::GhostSelectScreen() : MenuScreen(0x58), chosenGhost(0) {}

void GhostSelectScreen::enter(int arg) {
    MenuScreen::enter(arg);
    RaceHud* p = raceHud;
    raceHudHideTop(p);
    raceHudHideBottom(p);
    raceHudSetMenuOpen(raceHud, 1, 0, 1);
    PlayerManager* players;
    for (s32 i = 0; i < (s32)(players = playerManager)->players.size(); i++) {
        players->players[i]->vf4(i == players->localPlayerIndex ? 1 : 0);
    }
}

void GhostSelectScreen::leave(int arg) {
    u32 mask = 0;
    switch (selected) {
    case 0:
        mask = 7;
        break;
    case 1:
        mask = 4;
        break;
    case 2:
        mask = 2;
        break;
    case 3:
        mask = 1;
        break;
    case 4:
        break;
    }
    for (s32 i = 0; i < 4; i++) {
        if (i < playerManager->unk_28) {
            Unk_027e0bb4_Elem* e = playerManagerGetGhost(playerManager, i);
            e->vf4((mask & (1 << i)) ? 1 : 0);
        }
    }
    raceHudSetGhostChoice(raceHud, selected);
    raceHudSetMenuOpen(raceHud, 0, 0, 1);
    RaceHud* p = raceHud;
    raceHudShowTop(p);
    raceHudShowBottom(p);
    func_ov002_02115bac(raceTrack);
    chosenGhost = selected;
    MenuScreen::leave(arg);
}

void GhostSelectScreen::update(int arg) {
    updateRace(raceTrack);
    MenuScreen::update(arg);
}

void GhostSelectScreen::makeMenus(Unk_Ptr<Unk_02090a08> a, Unk_Ptr<Unk_02090a08> b) {
    MenuScreen::makeMenus(a, b);
    Unk_Ptr<Unk_0208fd8c> title = func_02091010(data_020ffc08, "SelectGhostTitle", 0xf7000, 0x28000, 2, 2, 2, 0xfc000);
    a.ptr->func_0209073c(func_0208f868(title.get()));
    char text[30];
    char text2[11];
    getTrackNameAndAuthor(text, sizeof(text), text2, sizeof(text2));
    a.ptr->func_0209073c(func_020acabc(data_020ffcac, text));
    b.ptr->func_020900a8(chosenGhost);
}

// REVISIT: a stand-in for whatever zeroed the bronze time between reading the arguments and the call (the ROM stores
// the 0 there); inlined, it gives that order. The real form is not known.
inline void func_020c5174_inline(SaveTables* m, RaceSetup* s, s32* out) {
    SaveTable* e = m->tables[m->profile * 3 + 2].table;
    s32 a = s->environment;
    s32 b = s->difficulty;
    s32 c = s->trackNumber;
    *out = 0;
    ((Unk_020cc8b0*)e)->func_020cbf78(a, b, c);
}

void GhostSelectScreen::makeItems(Unk_020bb914_Items* items, Unk_020bb914_15* p) {
    s32 gold;
    s32 silver;
    s32 bronze;
    func_020c5174_inline(saveTables, raceSetup, &bronze);
    getGhostFinishTimes(&bronze, &silver, &gold);
    vf28("GhostAll", 145, 0, items);
    vf28("GhostGold", 144, gold, items);
    vf28("GhostSilver", 143, silver, items);
    vf28("GhostBronze", 142, bronze, items);
    vf28("GhostNone", 0, 0, items);
    p->unk_10 = 5;
    p->unk_18 = FX32_CONST(19);
    p->unk_1C = FX32_CONST(30);
}

void GhostSelectScreen::vf28(const char* name, s32 a, fx32 time, Unk_020bb914_Items* items) {
    s32 b = 87;
    if (raceSetup->mode == 3) {
        b = 89;
    }
    char buf[12];
    Unk_020bb9d0 item(name, b, 0, 0);
    item.unk_30 = a;
    item.unk_34.x = FX32_CONST(20);
    item.unk_34.y = FX32_CONST(19);
    func_020c4fac(time, buf);
    func_0208a388(item.unk_19, buf);
    item.unk_28.x = FX32_CONST(46);
    item.unk_28.y = 0;
    if (a == 145 || a == 0) {
        item.unk_18 = 0;
    } else {
        item.unk_18 = 1;
    }
    items->push_back(item);
}

void GhostSelectScreen::func_020c4fac(fx32 time, char* buf) {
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
        func_0208a344(buf, 12, "-- :-- :--");
        return;
    }
    s32 seconds = time >> FX32_SHIFT;
    time -= seconds << FX32_SHIFT;
    s32 minutes = seconds / 60;
    seconds -= minutes * 60;
    s32 hundredths = FX_Mul(time, FX32_CONST(100)) >> FX32_SHIFT;
    if (negative) {
        func_0208a344(buf, 10, "-%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    } else {
        func_0208a344(buf, 10, "%.2d:%.2d:%.2d", minutes, seconds, hundredths);
    }
}
