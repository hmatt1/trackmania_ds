// Overlay 2, 0x02123a88..0x02124314 (.text), 0x0212dcd0..0x0212dd28 (.data): one translation unit, all ARM code.
//
// PuzzleTestDrive (src/unk_ov002_0212426c.h), one of the classes 0x02042b70 creates (index 0x98): the puzzle
// editor's unk_54 in its test drive (src/unk_020986dc.cpp; src/unk_020b1070.cpp derives the other kind from it).
// vf13 opens it (the "HUD/cell/HUD_UI_palette" palette, the race reset); vf4 runs it: a key ends the test drive
// (state 0x50) or restarts it, and at the race's end it waits unk_10 frames before state 0x2d. vf8 drops the car
// onto the track below the place puzzleTestDriveSetStart set. The functions come in the reverse of their order here,
// after the destructor's and constructor's copies. See docs/2026-12-10_object_ov002_02123a88_notes.md. Names are
// placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include <vector>

#include "unk_02046e5c.h"
// The 12th table (src/unk_02046e5c.h), which src/unk_0205e334.h needs, as src/unk_02079064.cpp has it.
UNK_0204C114_TABLE(CollisionMeshTable, GraphicsNames)
#include "unk_0205e334.h"
#include "unk_020065f0.h"
#include "unk_020069b8.h"
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020e54c0.h"
#include "unk_027e0bb4.h"
#include "unk_ov002_0212e5c0.h"

#include <nitro/code32.h>

#include "unk_ov002_0212426c.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// Overlay 2's race object raceTrack; only what this file reads.
// REVISIT: unk_0004's type is not known; the code reaches its two bytes through its address.
struct Unk_ov002_0212e598_04 {
    u8 unk_00;
    u8 unk_01;
};

struct RaceTrack {
    u8 unk_0000[4];
    Unk_ov002_0212e598_04 unk_0004;
    u8 unk_0006[0x24a9 - 0x6];
    u8 unk_24A9;
    u8 unk_24AA[2];
    s32 lapCount;  // See src/unk_ov002_021134b8.cpp. Was unk_24AC.
};

// Overlay 2's singleton carAudio (0x318 bytes, constructor 0x02119484), as src/unk_020b1070.cpp has it.
struct CarAudio {
    u8 unk_00[0x318];
    CarAudio();
};

// data_020ffca4 (0x48 bytes, constructor 0x020a79ac), as src/unk_ov002_020ffe00.cpp has it.
struct Unk_020a79ac {
    u8 unk_00[0x48];
    Unk_020a79ac();
};

// What Unk_0209d25c_e598Elem::unk_94 points to (src/unk_020986dc.cpp); only what this file writes.
// REVISIT: unk_18's type is not known; three of its bytes are written.
struct Unk_0209d25c_94 : virtual Unk_020065f0 {
    u8 unk_04[0x14];
    u8* unk_18;
};

// An element of overlay 2's 0x0212e598 list; its counted getter is main's (src/unk_020986dc.cpp).
struct Unk_0209d25c_e598Elem {
    Unk_0203fb84_T<Unk_0209d25c_94> func_0209d150();
};

// The race's Unk_020b86ec at 0x264 (src/unk_020b7f00.h); only the function called here.
struct Unk_020b86ec {
    void func_020b7f84(long a);
};

struct Unk_ov002_0212e674;
struct TrackScene;

extern "C" {
extern RaceTrack* raceTrack;
extern CarAudio* carAudio;
extern Unk_ov002_0212e674* data_ov002_0212e674;
extern Unk_020a79ac* data_020ffca4;
extern void* cameraManager;
extern TrackScene* trackScene;

void updateRace(RaceTrack* p, int arg);
void func_020a76c8(Unk_020a79ac* p);
void func_ov002_02108b28(Unk_0209d25c_e598Elem* e);
Unk_0209d25c_e598Elem* raceTrackGetStart(RaceTrack* p);
void raceTrackSetPieces(RaceTrack* p, Unk_ov002_0212e674* grid, int a);
BOOL func_ov002_0211584c(RaceTrack* p, VecFx32* pos);
void carAudioFadeOut(CarAudio* p, int a);
void raceHudSetGhostChoice(RaceHud* p, int a);
void raceHudHideBottom(RaceHud* p);
void raceHudShowBottom(RaceHud* p);
void raceHudHideTop(RaceHud* p);
void raceHudShowTop(RaceHud* p);
void raceHudReset(RaceHud* p);
void raceHudUpdateTrackName(RaceHud* p);
void raceHudShowRetries(RaceHud* p);
void raceHudShowClock(RaceHud* p);
void cameraManagerSetSwitchEnabled(void* p, int a);
void cameraManagerSwitchTo(void* p, int a, int b);
void func_ov002_02120d64(TrackScene* p, Unk_0209d25c_94* q);
}

static inline CarAudio* carAudioGetInstance() {
    if (carAudio == 0) {
        carAudio = new CarAudio();
    }
    return carAudio;
}

// ---- the unit ----

// REVISIT: main calls these two by address (src/unk_020986dc.cpp) with its view of the class; C linkage kept.
extern "C" {
void func_ov002_02123d88(PuzzleTestDrive* p);
void puzzleTestDriveSetStart(PuzzleTestDrive* p, int a, VecFx32* pos, u8 rot);
}

PuzzleTestDrive::PuzzleTestDrive() : RaceState(0x98) {
    restarted = 0;
    fullRun = 0;
    RaceHud* race = raceHud;
    raceHudHideTop(race);
    raceHudHideBottom(race);
}

PuzzleTestDrive::~PuzzleTestDrive() {}

void PuzzleTestDrive::restart(BOOL arg) {
    RaceState::restart(arg);
    if (hasStart) {
        VecFx32 pos;
        pos.x = startPos.x;
        pos.y = startPos.y;
        pos.z = startPos.z;
        for (; pos.y >= 0; pos.y -= 0x8000) {
            if (func_ov002_0211584c(raceTrack, &pos)) {
                Unk_0205d438_Seg seg;
                seg.unk_00.x = pos.x;
                seg.unk_00.y = pos.y + 0x4000;
                seg.unk_00.z = pos.z;
                seg.unk_0C.x = 0;
                seg.unk_0C.y = -0xfff;
                seg.unk_0C.z = 0;
                seg.unk_18 = 0x12000;
                std::vector<Unk_0205d438_Hit> hits;
                if (Unk_020dec44_T<Unk_020debe8>::s_instance->vf8(&seg, &hits, 1, 0) && hits.size() != 0) {
                    const Unk_0205d438_Vec& v = hits[0].unk_08;
                    startPos.x = v.x;
                    startPos.y = v.y;
                    startPos.z = v.z;
                    break;
                }
            }
        }
        if (pos.y < 0) {
            startPos.y = 0;
        }
        setRespawnPoint(&startPos, startDir, 0);
        playerManagerGetLocalPlayer(playerManager)->reset();
        countdownRunning = 0;
        Unk_0209d25c_e598Elem* e = raceTrackGetStart(raceTrack);
        if (e != 0) {
            Unk_0209d25c_94* q = e->func_0209d150();
            if (q != 0) {
                q->unk_18[4] = 13;
                q->unk_18[5] = 0;
                q->unk_18[6] = 0;
            }
        }
    }
    if (fullRun) {
        raceHudSetGhostChoice(raceHud, 0);
    } else {
        playerManagerGetLocalPlayer(playerManager)->start();
        // REVISIT: the race's byte at 0x54 (inside what main reads as unk_03C).
        raceHud->unk_03C[0x54 - 0x3c] = 0;
    }
    raceHudUpdateTrackName(raceHud);
}

void PuzzleTestDrive::vf13() {
    raceTrackSetPieces(raceTrack, data_ov002_0212e674, 1);
    Unk_0209d25c_e598Elem* e = raceTrackGetStart(raceTrack);
    if (e != 0) {
        func_ov002_02108b28(e);
        func_ov002_02120d64(trackScene, e->func_0209d150().ptr);
    }
    graphicsManager->setSpritePalette(NameId<SpriteNames>("HUD/cell/HUD_UI_palette"), 0);
    RaceTrack* p = raceTrack;
    RaceHud* race = raceHud;
    Unk_ov002_0212e598_04* s = &p->unk_0004;
    if (fullRun) {
        u8 v = s->unk_00;
        p->lapCount = v;
        p->unk_24A9 = v != 1;
    } else {
        p->lapCount = 1;
        p->unk_24A9 = 0;
    }
    if (s->unk_01) {
        raceHudShowRetries(race);
        ((Unk_020b86ec*)race->unk_264)->func_020b7f84(0);
    } else {
        raceHudShowClock(race);
    }
    raceHudReset(race);
    raceHudShowTop(race);
    raceHudShowBottom(race);
    unk_10 = 100;
    restarted = 0;
    endHandled = 0;
    unk_23 = 1;
    restart(TRUE);
    cameraManagerSetSwitchEnabled(cameraManager, 1);
}

// EVIDENCE: stores hasStart and, when set, startPos and startDir; PuzzleMode (src/unk_020986dc.cpp) passes the
//   placed piece's position or none. Was func_ov002_02123db0.
void puzzleTestDriveSetStart(PuzzleTestDrive* p, int a, VecFx32* pos, u8 rot) {
    p->hasStart = a;
    if (p->hasStart) {
        p->startPos.x = pos->x;
        p->startPos.y = pos->y;
        p->startPos.z = pos->z;
        p->startDir = rot;
    }
}

// NOTE: raceTrackSetPieces(raceTrack, data_ov002_0212e674, 0), the counterpart of vf13's (..., 1); PuzzleMode
//   calls it (src/unk_020986dc.cpp).
void func_ov002_02123d88(PuzzleTestDrive* p) {
    raceTrackSetPieces(raceTrack, data_ov002_0212e674, 0);
}

void PuzzleTestDrive::update(int arg) {
    updateRace(raceTrack, arg);
    if (fullRun && countdownRunning) {
        updateCountdown();
    }
    Unk_027e0bb4_Elem* e = playerManagerGetLocalPlayer(playerManager);
    Unk_020e54c0* in = data_020e54c0;
    if (unk_23 && in->vf4(8) && !in->vf2(0x100)) {
        if (fullRun) {
            if (!finished) {
                stateMachine->setNextState(0x50);
            }
            return;
        }
        e->reset();
        e->vf4(0);
        cameraManagerSetSwitchEnabled(cameraManager, 0);
        cameraManagerSwitchTo(cameraManager, 5, 1);
        carAudioFadeOut(carAudioGetInstance(), 0);
        RaceHud* race = raceHud;
        raceHudHideTop(race);
        raceHudHideBottom(race);
        restarted = 1;
        return;
    }
    if (fullRun && finished) {
        RaceHud* race = raceHud;
        if (!endHandled) {
            Unk_027e0bb4_Elem* e2 = playerManagerGetLocalPlayer(playerManager);
            e2->vf6();
            e2->setFinishTime(race->raceTime);
            endHandled = 1;
            void* q = cameraManager;
            cameraManagerSetSwitchEnabled(q, 0);
            cameraManagerSwitchTo(q, 4, 0);
        }
        unk_23 = 0;
        unk_10 -= arg;
        if (unk_10 <= 0 && stateMachine->current->index == 0x56) {
            if (data_020ffca4 == 0) {
                data_020ffca4 = new Unk_020a79ac();
            }
            func_020a76c8(data_020ffca4);
            stateMachine->setNextState(0x2d);
        }
    }
    RaceState::update(arg);
}

void PuzzleTestDrive::onCheckpoint(int index, int arg) {
    if (fullRun) {
        RaceState::onCheckpoint(index, arg);
    }
}

void PuzzleTestDrive::onFinishLine(int arg) {
    if (fullRun) {
        RaceState::onFinishLine(arg);
    }
}

void PuzzleTestDrive::leave(int arg) {}
