// 0x020b2570..0x020b5208 (.text), 0x020e2f78..0x020e3004 (.data): one translation unit, ARM.
//
// HotSeatRace, one of the classes 0x02042b70 creates (src/unk_02042a10.cpp, its index 0x29), on RaceState
// (src/unk_020052cc.cpp): the hot seat race. unk_64 keeps a record per player (a ghost, the best time, the time
// used, the last time, the tries); vf3 sets them up (states 0x23 and 0x30) and, in state 0x29, picks the next player
// who still has time or tries left and gives the other players' ghosts to the race's three ghost cars; vf4 runs a
// turn and the hot seat panel at raceHud + 0x298 (src/unk_020b536c.cpp) shows them. The std::vector and
// std::sort copies come after the constructor. The functions come in the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_02042750.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020065f0.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020e54c0.h"
#include "unk_020ffc58.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <algorithm>
#include <vector>

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// src/unk_0209d598.cpp.
struct RecordingManager {
    std::vector<Unk_Ptr<CarRecording> > unk_00;
    u8* unk_0C;
    Unk_Ptr<CarRecording> unk_10;
    Unk_Ptr<CarRecording> unk_14;

    void func_0209d79c(int a, int b);
    void func_0209d690(BOOL keep, BOOL b);
};

// A counter of overlay 2's (as in src/unk_020b536c.cpp).
struct HudTimer {
    u8 unk_00[0x54];

    void setTime(s32 v);
    void setShown(u8 show);
};

// The hot seat panel (src/unk_020b536c.cpp); only what this file calls.
struct HotSeatPanel {
    void setTriesLimit(s32 v);
    void setTimeLimit(s32 v);
    void hideMessage();
    void showNoTries(int i);
    void showOutOfTime(int i);
    void showStart(int i);
    void hide();
    void show();
    void setTries(int i, s32 v);
    void setTimeUsed(int i, s32 v);
    void setBestTime(int i, s32 v);
    void showRanking(int sel);
    void resetPlayers();
    void create(s32 count);
};

// Overlay 2's object at raceTrack; only what this file uses.
struct RaceTrack {
    u8 unk_0000[0x24a0];
    u8 pauseAllowed;
};

struct TrackScene {
    u8 unk_00[0xe8];
    u8 unk_E8[4];
};

extern "C" {
extern RecordingManager* recordingManager;
extern RaceTrack* raceTrack;
extern TrackScene* trackScene;
extern void* cameraManager;

void updateRace(RaceTrack* p, int arg);
void func_ov002_0210bdfc(Unk_027e0bb4_4C* p, s32 v);
void hudTimerStop(HudTimer* p);
void hudTimerSetCountDown(HudTimer* p);
void hudTimerBlink(HudTimer* p, int v);
void func_ov002_0210e974(HudTimer* p, int v);
void hudTimerReset(HudTimer* p);
void raceTrackUpdateDetail(RaceTrack* p, void* q, int a);
void raceHudSetMenuOpen(RaceHud* p, int a, int b, int c);
void raceHudHideBottom(RaceHud* p);
void raceHudHideTop(RaceHud* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
void playerManagerResetAll(PlayerManager* p);
void playerManagerStartAll(PlayerManager* p);
}

extern fx32 frameTime;

// REVISIT: the race object's counter (unk_128) and hot seat panel (unk_298) by offset; src/unk_ov002_0212e5c0.h
// keeps that part as bytes.
static inline HudTimer* Unk_020b39f4_counter(RaceHud* race) {
    return (HudTimer*)race->unk_128;
}

static inline HotSeatPanel* Unk_020b39f4_panel(RaceHud* race) {
    return (HotSeatPanel*)((u8*)race + 0x298);
}

// REVISIT: a player's ghost (unk_D4) is a counted pointer; src/unk_027e0bb4.h has it as a plain pointer. This view
// of a player has it as one.
struct Unk_020b39f4_Player {
    u8 unk_00[0xd4];
    Unk_Ptr<CarRecording> unk_D4;

    void setGhost(CarRecording* g) { unk_D4 = g; }
};

static inline Unk_020b39f4_Player* Unk_020b39f4_ghost(Unk_027e0bb4_Elem* e) {
    return (Unk_020b39f4_Player*)e;
}

// ---- the unit ----

// A player's record.
struct Unk_020b39f4_Rec {
    Unk_Ptr<CarRecording> unk_00;  // the ghost of the best time
    s32 unk_04;                    // the best time (0x7fffffff: none)
    s32 unk_08;                    // the time used
    s32 unk_0C;                    // the last time
    s32 unk_10;                    // the tries
    u8 unk_14;

    Unk_020b39f4_Rec() : unk_04(0x7fffffff), unk_08(0), unk_0C(0), unk_10(0), unk_14(1) {}
};

// A player and their best time, sorted by the time.
struct Unk_020b39f4_Entry {
    u32 unk_00;
    s32 unk_04;

    Unk_020b39f4_Entry(u32 i, s32 t) : unk_00(i), unk_04(t) {}
    bool operator<(const Unk_020b39f4_Entry& o) const { return unk_04 < o.unk_04; }
};

// EVIDENCE: the hot seat race (state 0x29): a record per player (a ghost, the best time, the time used, the tries);
//   the panel it drives (src/unk_020b536c.cpp) shows the texts "HotSeatPlayer", "HotSeatStart", "HotSeatTime" and
//   "HotSeatNoTries", and the result screen (src/unk_020bdbf0.cpp, "HotSeatWinner") asks it for the winner.
//   Was Unk_020b39f4.
struct HotSeatRace : RaceState {
    u8 unk_46;
    s32 unk_48;
    s32 currentPlayer;  // EVIDENCE: the player whose turn it is (panel showRanking/showStart, the records' index). Was unk_4C.
    s32 timeLimit;  // EVIDENCE: the time each player has: raceSetup's unk_30, HotSeatPanel::setTimeLimit; a turn ends when the time used reaches it. Was unk_50.
    s32 unk_54;
    s32 triesLimit;  // EVIDENCE: the tries each player has: raceSetup's unk_34, HotSeatPanel::setTriesLimit; a turn ends past it. Was unk_58.
    u8 byTime;   // EVIDENCE: by time (raceSetup->mode 4), else by tries; chooses timeLimit or triesLimit. Was unk_5C.
    u8 unk_5D;
    u8 unk_5E;
    u8 unk_5F;
    u8 unk_60;
    u8 unk_61;
    u8 unk_62;
    u8 unk_63;
    std::vector<Unk_020b39f4_Rec> unk_64;
    s32 unk_70;
    u8* unk_74[8];

    HotSeatRace();
    virtual ~HotSeatRace() {}
    virtual void enter(int arg);
    virtual void update(int arg);
    virtual void unload(u32 flags);
    virtual void restart(BOOL arg);
    virtual BOOL canRestart() { return unk_61; }

    // A player's best ghost and best time. 0x020b273c reads the ghost twice and forms the record's address for
    // the time on its own; only the two reads through separate inline accessors give that.
    CarRecording* ghostOf(int j) const { return unk_64[j].unk_00.ptr; }
    s32 bestOf(int j) const { return unk_64[j].unk_04; }

    void func_020b28b8();
    CarRecording* func_020b273c();
    s32 func_020b25d8();
};

HotSeatRace::HotSeatRace()
    : RaceState(0x29), unk_48(0), currentPlayer(0), timeLimit(0), triesLimit(0), byTime(1), unk_5D(0), unk_5E(0), unk_5F(0),
      unk_61(1), unk_62(0), unk_70(0) {
    for (int i = 0; i < 8; i++) {
        unk_74[i] = 0;
    }
}

void HotSeatRace::enter(int arg) {
    // The buffers' loop index is declared here, before s: as a local of the loop the settings take r4 and arg r5,
    // the other way round from the ROM (docs/2026-11-30_mwcc_compiler_behaviour.md, "Found finishing the hot seat race").
    int i;
    RaceSetup* s;
    if (arg == 0x50 && unk_5D) {
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
        unk_5D = 0;
    }
    if (arg == 0x50 || arg == 0x51) {
        return;
    }
    playerManagerResetAll(playerManager);
    for (int i = 0; i < 3; i++) {
        playerManagerGetGhost(playerManager, i)->vf4(0);
    }
    RaceState::enter(arg);
    u32 fastest;
    RecordingManager* ghosts = recordingManager;
    if (arg == 0x23 || arg == 0x30) {
        s = raceSetup;
        if (arg == 0x23) {
            unk_70 = 0x19000;
            if (s->playerCount >= 6) {
                unk_70 -= 0x8000;
            } else if (s->playerCount >= 4) {
                unk_70 -= 0x4000;
            }
            for (i = 0; i < s->playerCount; i++) {
                unk_74[i] = new u8[unk_70];
            }
        }
        unk_48 = 0;
        unk_62 = 0;
        unk_46 = 1;
        currentPlayer = 0;
        unk_5F = 1;
        unk_61 = 1;
        unk_5E = 0;
        unk_60 = 0;
        unk_63 = 0;
        unk_5D = 0;
        unk_64.clear();
        unk_64.resize(s->playerCount);
        ghosts->func_0209d79c((int)unk_74[currentPlayer], unk_70);
        ghosts->unk_10.ptr->unk_B8 = 0;
        timeLimit = s->timeLimit;
        triesLimit = s->tries;
        byTime = s->mode == 4;
        unk_54 = 0;
        restart(TRUE);
        HotSeatPanel* panel = Unk_020b39f4_panel(raceHud);
        if (arg == 0x23) {
            panel->create(unk_64.size());
            if (byTime) {
                panel->setTimeLimit(timeLimit);
            } else {
                panel->setTriesLimit(triesLimit);
            }
        } else {
            panel->resetPlayers();
            panel->show();
        }
        panel->showRanking(currentPlayer);
        panel->showStart(currentPlayer);
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
        return;
    }
    if (arg != 0x29) {
        return;
    }
    u32 next = (u32)-1;
    s32 left = 0;
    fastest = (u32)-1;
    s32 worst = 0;
    s32 best = 0x7ffffffe;
    for (int i = 0; i < unk_64.size(); i++) {
        bool on;
        if (byTime) {
            on = unk_64[i].unk_08 < timeLimit;
        } else {
            on = unk_64[i].unk_10 < triesLimit ? true : false;
        }
        if (on) {
            left++;
        }
        if (on && unk_64[i].unk_04 > worst) {
            worst = unk_64[i].unk_04;
            next = i;
        }
        if (on && unk_64[i].unk_04 < unk_54) {
            unk_54 = unk_64[i].unk_04;
        }
        if (unk_64[i].unk_04 < best) {
            best = unk_64[i].unk_04;
            fastest = i;
        }
    }
    if (!(next != (u32)-1 && (!byTime || left != 1 || unk_64[next].unk_04 == 0x7fffffff) &&
          (byTime || left != 1 || next != fastest))) {
        RaceHud* race = raceHud;
        raceHudHideTop(race);
        raceHudHideBottom(race);
        Unk_020b39f4_panel(raceHud)->hide();
        unk_61 = 0;
        unk_62 = 1;
        stateMachine->setNextState(0x30);
    } else {
        unk_48 = 0;
        unk_46 = 1;
        currentPlayer = next;
        unk_5F = 1;
        unk_5E = 0;
        unk_60 = 0;
        unk_63 = 0;
        unk_5D = 0;
        // REVISIT: the loop stand-in (docs/2026-11-30_mwcc_compiler_behaviour.md, "Argument before the object") keeps
        // the name's load before the call, as in the ROM.
        s32 name;
        for (int i = 0; i < 1; i++) {
            name = playerManager->players[currentPlayer % 4]->unk_08;
        }
        func_ov002_0210bdfc(playerManagerGetLocalPlayer(playerManager)->unk_4C, name);
        ghosts->func_0209d79c((int)unk_74[currentPlayer], unk_70);
        int k = 0;
        ghosts->unk_10.ptr->unk_B8 = 0;
        std::vector<Unk_020b39f4_Entry> order;
        for (int i = 0; i < unk_64.size(); i++) {
            order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
        }
        std::sort(order.begin(), order.end());
        for (int i = 0; i < unk_64.size(); i++) {
            s32 j = order[i].unk_00;
            if (j != currentPlayer && unk_64[j].unk_00.ptr != 0 && k < 3) {
                Unk_027e0bb4_Elem* e = playerManagerGetGhost(playerManager, k);
                Unk_020b39f4_ghost(e)->setGhost(unk_64[j].unk_00.ptr);
                e->vf4(1);
                func_ov002_0210bdfc(e->unk_4C, playerManager->players[j % 4]->unk_08);
                k++;
            }
        }
        for (int i = 0; i < 3; i++) {
            playerManagerGetGhost(playerManager, i)->reset();
        }
        restart(TRUE);
        HotSeatPanel* panel = Unk_020b39f4_panel(raceHud);
        panel->showRanking(currentPlayer);
        panel->showStart(currentPlayer);
        raceHudSetMenuOpen(raceHud, 1, 0, 1);
    }
}

void HotSeatRace::unload(u32 flags) {
    for (int i = 0; i < 8; i++) {
        delete[] unk_74[i];
        unk_74[i] = 0;
    }
    std::vector<Unk_020b39f4_Rec> none;
    none.swap(unk_64);
    currentPlayer = 0;
}

void HotSeatRace::restart(BOOL arg) {
    int i;
    if (unk_5E) {
        return;
    }
    if (arg == FALSE && checkpointsPassed == 0) {
        arg = TRUE;
    }
    RaceState::restart(arg);
    RaceHud* race = raceHud;
    if (arg != FALSE) {
    unk_5E = 0;
    unk_46 = 0;
    countdownRunning = 1;
    unk_61 = 0;
    countdownStep = -1;
    hudTimerReset(Unk_020b39f4_counter(race));
    Unk_020b39f4_counter(race)->setShown(1);
    Unk_020b39f4_counter(race)->setTime(0x3000);
    hudTimerSetCountDown(Unk_020b39f4_counter(race));
    func_ov002_0210e974(Unk_020b39f4_counter(race), 0xb4);
    u8* buf = unk_74[currentPlayer];
    if (buf != 0) {
        recordingManager->func_0209d79c((int)buf, unk_70);
        for (i = 0; i < 3; i++) {
            Unk_027e0bb4_Elem* e = playerManagerGetGhost(playerManager, i);
            if (e->unk_AC && e->unk_D4 != 0) {
                CarRecording* g = Unk_020b39f4_ghost(e)->unk_D4.ptr;
                g->rewind();
                Unk_020b39f4_ghost(e)->unk_D4.ptr->begin(1, 0, 0);
                Unk_020b39f4_ghost(e)->unk_D4.ptr->pause();
            }
        }
    }
    if (!unk_62 && !byTime && currentPlayer >= 0 && (u32)currentPlayer < unk_64.size()) {
        Unk_020b39f4_Rec& r = unk_64[currentPlayer];
        if (!r.unk_14) {
            r.unk_10++;
        }
        unk_64[currentPlayer].unk_14 = 0;
        if (unk_64[currentPlayer].unk_10 > triesLimit) {
            func_020b28b8();
        }
        Unk_020b39f4_panel(race)->setTries(currentPlayer, unk_64[currentPlayer].unk_10);
    }
    raceTrackUpdateDetail(raceTrack, trackScene->unk_E8, 1);
    } else {
        playerManagerStartAll(playerManager);
    }
}

void HotSeatRace::update(int arg) {
    Unk_027e0bb4_Elem* me = playerManagerGetLocalPlayer(playerManager);
    RaceHud* race = raceHud;
    updateRace(raceTrack, arg);
    if (unk_62) {
        return;
    }
    if (countdownRunning && !unk_5F) {
        updateCountdown();
        if (!countdownRunning) {
            unk_61 = 1;
            for (int i = 0; i < 3; i++) {
                Unk_027e0bb4_Elem* e = playerManagerGetGhost(playerManager, i);
                if (e->unk_AC && e->unk_D4 != 0) {
                    Unk_020b39f4_ghost(e)->unk_D4.ptr->resume();
                }
            }
        }
    }
    if (!unk_5F && !unk_60 && !countdownRunning) {
        Unk_020b39f4_Rec& r = unk_64[currentPlayer];
        fx32 step = (u32)(arg << 12) + 0.5;
        r.unk_08 += FX_MUL(step, frameTime);
    }
    Unk_020b39f4_panel(race)->setTimeUsed(currentPlayer, unk_64[currentPlayer].unk_08);
    if (finished) {
        void* q = cameraManager;
        if (!unk_5E) {
            s32 t = race->raceTime;
            me->vf6();
            me->setFinishTime(t);
            unk_64[currentPlayer].unk_0C = t;
            Unk_020b39f4_Rec& r = unk_64[currentPlayer];
            if (t < r.unk_04 || r.unk_04 == 0) {
                r.unk_04 = t;
                unk_63 = 1;
            } else {
                unk_63 = 0;
            }
            unk_64[currentPlayer].unk_10++;
            hudTimerStop(Unk_020b39f4_counter(race));
            hudTimerBlink(Unk_020b39f4_counter(race), 1000);
            Unk_020b39f4_panel(race)->setBestTime(currentPlayer, unk_64[currentPlayer].unk_04);
            Unk_020b39f4_panel(race)->setTries(currentPlayer, unk_64[currentPlayer].unk_10);
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
            unk_5E = 1;
            unk_60 = 1;
            unk_48 = 0;
        }
    }
    if (byTime && !unk_5F && !unk_60 && unk_64[currentPlayer].unk_08 >= timeLimit) {
        raceHudSetMenuOpen(race, 1, 0, 1);
        hudTimerStop(Unk_020b39f4_counter(race));
        hudTimerBlink(Unk_020b39f4_counter(race), 1000);
        Unk_020b39f4_panel(race)->showOutOfTime(currentPlayer);
        me->vf6();
        me->setFinishTime(timeLimit);
        unk_64[currentPlayer].unk_08 = timeLimit;
        unk_61 = 0;
        recordingManager->func_0209d690(FALSE, FALSE);
        void* q = cameraManager;
        cameraManagerSetSwitchEnabled(q, 0);
        cameraManagerSwitchTo(q, 4, 0);
        unk_5F = 1;
        unk_48 = 0;
    }
    Input* in = inputDevice;
    if (unk_5F && in->isPressed(1)) {
        if (countdownRunning) {
            raceHudSetMenuOpen(race, 0, 0, 1);
            Unk_020b39f4_panel(race)->hideMessage();
            unk_5F = 0;
        } else {
            recordingManager->func_0209d690(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            unk_5F = 0;
            unk_60 = 0;
            unk_5D = 0;
        }
    }
    if (unk_60) {
        unk_48++;
        if (!((u8*)race)[0xa8] && unk_48 > 0x78) {
            if (unk_63) {
                unk_64[currentPlayer].unk_00 = recordingManager->unk_10.ptr;
            }
            CarRecording* g = unk_64[currentPlayer].unk_00.ptr;
            if (g != 0) {
                g->dataSize = g->position;
                g->fromFile = 1;
            }
            recordingManager->func_0209d690(FALSE, FALSE);
            stateMachine->setNextState(0x29);
            unk_5F = 0;
            unk_60 = 0;
            unk_63 = 0;
            return;
        }
    }
    raceTrack->pauseAllowed = !unk_5F;
    RaceState::update(arg);
}

void HotSeatRace::func_020b28b8() {
    if (byTime) {
        unk_64[currentPlayer].unk_08 = timeLimit;
    } else {
        unk_64[currentPlayer].unk_10 = triesLimit;
        finished = 0;
        unk_61 = 0;
        unk_5E = 0;
        countdownRunning = 0;
        unk_5D = 1;
        RaceHud* race = raceHud;
        Unk_020b39f4_counter(race)->setTime(0);
        raceHudSetMenuOpen(race, 1, 0, 1);
        hudTimerStop(Unk_020b39f4_counter(race));
        hudTimerBlink(Unk_020b39f4_counter(race), 1000);
        Unk_020b39f4_panel(race)->showNoTries(currentPlayer);
        Unk_020b39f4_panel(race)->setTries(currentPlayer, unk_64[currentPlayer].unk_10);
        void* q = cameraManager;
        cameraManagerSetSwitchEnabled(q, 0);
        cameraManagerSwitchTo(q, 4, 0);
        unk_5F = 1;
        unk_48 = 0;
    }
    unk_61 = 0;
    countdownRunning = 0;
}

CarRecording* HotSeatRace::func_020b273c() {
    std::vector<Unk_020b39f4_Entry> order;
    for (int i = 0; i < unk_64.size(); i++) {
        order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < unk_64.size(); i++) {
        s32 j = order[i].unk_00;
        if (j != currentPlayer) {
            if (ghostOf(j) && bestOf(j)) {
                return ghostOf(j);
            }
        }
    }
    return 0;
}

// The winner: the player with the best time (-1: nobody has one). The result screen (src/unk_020bdbf0.cpp) calls it.
s32 HotSeatRace::func_020b25d8() {
    std::vector<Unk_020b39f4_Entry> order;
    for (int i = 0; i < unk_64.size(); i++) {
        order.push_back(Unk_020b39f4_Entry(i, unk_64[i].unk_04));
    }
    std::sort(order.begin(), order.end());
    for (int i = 0; i < unk_64.size(); i++) {
        s32 t = order[i].unk_04;
        if (t != 0 && t != 0x7fffffff) {
            return order[i].unk_00;
        }
    }
    return -1;
}
