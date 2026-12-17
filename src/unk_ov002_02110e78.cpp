// Overlay 2, 0x02110e78..0x02111758 (.text), 0x0212d30c..0x0212d368 (.data): one translation unit, all ARM code.
//
// GhostPlayer, a player that drives a recorded ghost (CarRecording, src/unk_0209f3d8.h), derived from the
// players' base class (src/unk_ov002_02110e00.h). load reads the recording "ghosts/<track>/<...>/<n>/<name>.bin"
// unless ghostIndex is -1, 3 or 4 (-1: the last race's recording, recordingManager->unk_14, taken by reset); update puts the car
// and its four wheels where the recording says. The functions come in the reverse of their order here. See
// docs/2026-12-10_object_ov002_02110e78_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <stdio.h>

#include "unk_ov002_02110e00.h"
#include "unk_0208a960.h"
#include "unk_0209f3d8.h"
#include "unk_020ffc58.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// The game's vector (each file that uses it has its own copy).
struct Unk_020738a0_Vec : VecFx32 {};

// The vehicles' settings (src/unk_020a863c.cpp); only getWheels is called here.
struct VehicleConfig {
    void getWheels(const Unk_020069b8& name, Unk_020738a0_Vec* front, Unk_020738a0_Vec* rear, s32* a, s32* b);
};

// The recordings (src/unk_0209d598.cpp); only what this file uses.
struct RecordingManager {
    u8 unk_00[0x14];
    Unk_Ptr<CarRecording> unk_14;  // the last race's
    Unk_Ptr<CarRecording> newRecording();
};

// The car's wheels (src/unk_020a58ac.h has the class as Unk_020a58ac_304).
// REVISIT: the player's car is PlayerCar (a view) in the base class's header; cast to this here.
struct Unk_020a58ac_304 {
    u8 unk_000[0x84];
    s32 unk_084;
    u8 unk_088[0x2b4 - 0x88];
    s32 unk_2B4;
    fx32 unk_2B8;
    void func_0210bfb8(int i, const MtxFx43* m, u8 contact, s32 surface, s32 v);
    void func_0210c00c(int i, const MtxFx43* m);
};

extern "C" {
extern VehicleConfig* vehicleConfig;
extern RecordingManager* recordingManager;

const char* raceSetupGetEnvironmentShortName(RaceSetup* p);
const char* raceSetupGetDifficultyName(RaceSetup* p);
const char* raceSetupGetMedalName(RaceSetup* p, s32 n);
void playerCarSetVisible(PlayerCar* car, int a);
}

static inline const MtxFx43* Unk_0209f3d8_getMtx(CarRecording* r) { return &r->matrix; }
static inline fx32 Unk_0209f3d8_getRx(CarRecording* r) { return r->wheelRoll; }
static inline fx32 Unk_0209f3d8_getRy(CarRecording* r) { return r->steerAngle; }
static inline u32 Unk_0209f3d8_getW(CarRecording* r) { return r->wheelHeights; }

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as src/unk_020a58ac.cpp has it.
static inline int radToIdx(fx32 rad) {
    BOOL neg = rad < 0 ? TRUE : FALSE;
    if (neg) {
        rad = -rad;
    }
    rad = FX_ModS32(rad, 0x6488);
    if (neg) {
        rad = 0x6488 - rad;
    }
    return rad * 0xffff / 0x6488;
}

// A matrix's translation row as a vector.
#define TRANS(mtx) (*(VecFx32*)(mtx).m[3])
#define CAR(p) ((Unk_020a58ac_304*)(p))

// ---- the unit ----

// EVIDENCE: a player that replays a recorded ghost: load reads "ghosts/%s/%s/%d/%s.bin" (string at 0x0212d350) into
//   a CarRecording, update steps the recording and puts the car and its four wheels where it says; the players
//   manager's 0x0211fb90 news it and also keeps it in its ghosts vector (unk_24). Was Unk_ov002_0211171c.
struct GhostPlayer : Player {
    u8 unk_B4;
    u8 waiting;  // EVIDENCE: set by reset, cleared by start; update does not move the car while it is set. Was unk_B5.
    Unk_020738a0_Vec frontWheels;  // EVIDENCE: getWheels' front wheel place (CarParams), the first two wheels' x/z. Was unk_B8.
    Unk_020738a0_Vec rearWheels;  // EVIDENCE: getWheels' rear wheel place, the last two wheels'. Was unk_C4.
    s32 ghostIndex;  // EVIDENCE: the last %s of the ghost's path is raceSetupGetMedalName(ghostIndex); -1: the last race's recording (recordingManager->unk_14); src/unk_02091efc.cpp sets it from the race entry. Was unk_D0.
    Unk_Ptr<CarRecording> recording;  // EVIDENCE: the CarRecording load reads and update steps. Was unk_D4.
    s32 unk_D8;

    GhostPlayer(s32 a);
    virtual ~GhostPlayer();
    virtual void load();
    virtual void vf4(u8 a);
    virtual void start();
    virtual void reset();
    virtual void update(int a);
    virtual void vf14();
    // (Read through this, unk_D0 is loaded again after the calls before it, as in the ROM.)
    s32 getGhostIndex() const { return ghostIndex; }
};

GhostPlayer::GhostPlayer(s32 a)
    : Player(a), unk_B4(0), waiting(0), ghostIndex(-1), unk_D8(0) {
}

GhostPlayer::~GhostPlayer() {
}

void GhostPlayer::load() {
    Player::load();
    if (ghostIndex != -1 && ghostIndex != 4 && ghostIndex != 3) {
        RaceSetup* s = raceSetup;
        s32 n = s->trackNumber;
        char path[0x60];
        snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", raceSetupGetEnvironmentShortName(s), raceSetupGetDifficultyName(s), n,
                 raceSetupGetMedalName(s, getGhostIndex()));
        recording = recordingManager->newRecording();
        recording.ptr->loadFile(path);
        recording.ptr->begin(1, 0, 0);
    }
    s32 a = 0;
    s32 b = 0;
    vehicleConfig->getWheels(vehicleName, &frontWheels, &rearWheels, &a, &b);
}

void GhostPlayer::vf4(u8 a) {
    Player::vf4(a);
    playerCarSetVisible(car, a);
}

void GhostPlayer::update(int a) {
    if (waiting) {
        return;
    }
    if (recording.ptr) {
        recording.ptr->stepFrame();
        const MtxFx43* m = Unk_0209f3d8_getMtx(recording.ptr);
        placeCar(m);
        CAR(car)->unk_2B8 = recording.ptr->unk_80;
        if (CAR(car)->unk_084 == 0) {
            MtxFx43 tilt;
            MtxFx43 steer;
            MtxFx43 t;
            MtxFx43 b0;
            MtxFx43 a0;
            MtxFx43 c0;
            MtxFx43 b1;
            MtxFx43 a1;
            MtxFx43 c1;
            MtxFx43 b2;
            MtxFx43 b3;
            fx32 rx = Unk_0209f3d8_getRx(recording.ptr);
            MTX_RotX43(&tilt, FX_SinIdx(radToIdx(rx)), FX_CosIdx(radToIdx(rx)));
            MI_CpuCopyFast(m, &t, sizeof(MtxFx43));
            fx32 ry = FX_Mul(Unk_0209f3d8_getRy(recording.ptr), FX32_HALF);
            MTX_RotY43(&steer, FX_SinIdx(radToIdx(ry)), FX_CosIdx(radToIdx(ry)));
            u32 w = Unk_0209f3d8_getW(recording.ptr);

            TRANS(t) = frontWheels;
            t.m[3][1] += (w & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a0, sizeof(MtxFx43));
            MTX_Concat43(&a0, &steer, &a0);
            MI_CpuCopyFast(&a0, &b0, sizeof(MtxFx43));
            MTX_Concat43(&b0, &t, &b0);
            CAR(car)->func_0210bfb8(0, &b0, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c0, sizeof(MtxFx43));
            MTX_Concat43(&c0, &t, &c0);
            CAR(car)->func_0210c00c(0, &c0);

            TRANS(t) = frontWheels;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 8) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a1, sizeof(MtxFx43));
            MTX_Concat43(&a1, &steer, &a1);
            MI_CpuCopyFast(&a1, &b1, sizeof(MtxFx43));
            MTX_Concat43(&b1, &t, &b1);
            CAR(car)->func_0210bfb8(1, &b1, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c1, sizeof(MtxFx43));
            MTX_Concat43(&c1, &t, &c1);
            CAR(car)->func_0210c00c(1, &c1);

            TRANS(t) = rearWheels;
            t.m[3][1] += ((w >> 16) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b2, sizeof(MtxFx43));
            MTX_Concat43(&b2, &t, &b2);
            CAR(car)->func_0210bfb8(2, &b2, 1, 0, 0);
            CAR(car)->func_0210c00c(2, &t);

            TRANS(t) = rearWheels;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 24) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), m, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b3, sizeof(MtxFx43));
            MTX_Concat43(&b3, &t, &b3);
            CAR(car)->func_0210bfb8(3, &b3, 1, 0, 0);
            CAR(car)->func_0210c00c(3, &t);
        }
    }
    Player::update(a);
    CAR(car)->unk_2B4 = 0;
}

void GhostPlayer::vf14() {
    vf4(0);
}

void GhostPlayer::reset() {
    Player::reset();
    if (ghostIndex == -1) {
        recording = recordingManager->unk_14.ptr;
        if (recording.ptr) {
            recording.ptr->begin(1, 0, 0);
        }
    } else if (recording.ptr) {
        recording.ptr->rewind();
        recording.ptr->begin(1, 0, 0);
    }
    waiting = 1;
}

void GhostPlayer::start() {
    waiting = 0;
}
