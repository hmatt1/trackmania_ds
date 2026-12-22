// Overlay 2, 0x02110e78..0x02111758 (.text), 0x0212d30c..0x0212d368 (.data): one translation unit, all ARM code.
//
// GhostPlayer, a player that drives a recorded ghost (CarRecording, src/race/car_recording.h), derived from the
// players' base class (src/overlay2/ov002_player.h). load reads the recording "ghosts/<track>/<...>/<n>/<name>.bin"
// unless ghostIndex is -1, 3 or 4 (-1: the last race's recording, recordingManager->lastRecording, taken by reset); update puts the car
// and its four wheels where the recording says. The functions come in the reverse of their order here. See
// docs/2026-12-10_object_ov002_02110e78_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>
#include <stdio.h>

#include "overlay2/ov002_player.h"
#include "menus/ui_nodes.h"
#include "car_recording.h"
#include "race_setup.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// FxVec3 (src/collision/fx_vec3.h).
#include "fx_vec3.h"
#include "fx_vec3_impl.h"

// The vehicles' settings (src/car/vehicle_config.cpp); only getWheels is called here.
struct VehicleConfig {
    void getWheels(const VehicleNameId& name, FxVec3* front, FxVec3* rear, fx32* frontRadius, fx32* rearRadius);
};

// The recordings (src/race/recording_manager.cpp); only what this file uses.
struct RecordingManager {
    u8 unk_00[0x14];
    Ptr<CarRecording> lastRecording;  // the last race's
    Ptr<CarRecording> newRecording();
};

// The car's wheels (src/car/car_physics.h has the class as PlayerCarView).
// REVISIT: the player's car is PlayerCar (a view) in the base class's header; cast to this here.
struct PlayerCarView {
    u8 unk_000[0x84];
    s32 shownLod;  // See src/overlay2/ov002_player_car.cpp. Was unk_084.
    u8 unk_088[0x2b4 - 0x88];
    s32 wheelAngle;  // See src/overlay2/ov002_player_car.cpp. Was unk_2B4.
    fx32 bodyRoll;  // See src/overlay2/ov002_player_car.cpp. Was unk_2B8.
    void setWheel(int wheelIndex, const MtxFx43* wheelMatrix, u8 contact, s32 surface, s32 compression);
    void setHubMatrix(int wheelIndex, const MtxFx43* hubMatrix);
};

extern "C" {
extern VehicleConfig* vehicleConfig;
extern RecordingManager* recordingManager;

const char* raceSetupGetEnvironmentShortName(RaceSetup* self);
const char* raceSetupGetDifficultyName(RaceSetup* self);
const char* raceSetupGetMedalName(RaceSetup* self, s32 medal);
void playerCarSetVisible(PlayerCar* car, int visible);
}

static inline const MtxFx43* getMatrix(CarRecording* self) { return &self->matrix; }  // Was Unk_0209f3d8_getMtx.
static inline fx32 getWheelAngle(CarRecording* self) { return self->wheelAngle; }  // Was Unk_0209f3d8_getRx.
static inline fx32 getSteering(CarRecording* self) { return self->steering; }  // Was Unk_0209f3d8_getRy.
static inline u32 getWheelCompression(CarRecording* self) { return self->packedWheelCompressions; }  // Was Unk_0209f3d8_getW.

// An angle in fx32 radians as an FX_SinIdx/FX_CosIdx index (0x6488: 2 pi), as src/car/car_physics.cpp has it.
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
#define CAR(p) ((PlayerCarView*)(p))

// ---- the unit ----

// EVIDENCE: a player that replays a recorded ghost: load reads "ghosts/%s/%s/%d/%s.bin" (string at 0x0212d350) into
//   a CarRecording, update steps the recording and puts the car and its four wheels where it says; the players
//   manager's 0x0211fb90 news it and also keeps it in its ghosts vector (unk_24). Was Unk_ov002_0211171c.
struct GhostPlayer : Player {
    u8 unk_B4;
    u8 waiting;  // EVIDENCE: set by reset, cleared by start; update does not move the car while it is set. Was unk_B5.
    FxVec3 frontWheelPos;  // EVIDENCE: getWheels' front wheel place (CarParams), the first two wheels' x/z. Was unk_B8, then frontWheels.
    FxVec3 rearWheelPos;  // EVIDENCE: getWheels' rear wheel place, the last two wheels'. Was unk_C4, then rearWheels.
    s32 ghostIndex;  // EVIDENCE: the last %s of the ghost's path is raceSetupGetMedalName(ghostIndex); -1: the last race's recording (recordingManager->lastRecording); src/core/in_game_mode.cpp sets it from the race entry. Was unk_D0.
    Ptr<CarRecording> recording;  // EVIDENCE: the CarRecording load reads and update steps. Was unk_D4.
    s32 unk_D8;

    GhostPlayer(s32 index_);
    virtual ~GhostPlayer();
    virtual void load();
    virtual void setActive(u8 active_);
    virtual void start();
    virtual void reset();
    virtual void update(int frames);
    virtual void vf14();
    // (Read through this, ghostIndex is loaded again after the calls before it, as in the ROM.)
    s32 getGhostIndex() const { return ghostIndex; }
};

GhostPlayer::GhostPlayer(s32 index_)
    : Player(index_), unk_B4(0), waiting(0), ghostIndex(-1), unk_D8(0) {
}

GhostPlayer::~GhostPlayer() {
}

void GhostPlayer::load() {
    Player::load();
    if (ghostIndex != -1 && ghostIndex != 4 && ghostIndex != 3) {
        RaceSetup* raceSetup_ = raceSetup;
        s32 n = raceSetup_->trackNumber;
        char path[0x60];
        snprintf(path, sizeof(path), "ghosts/%s/%s/%d/%s.bin", raceSetupGetEnvironmentShortName(raceSetup_), raceSetupGetDifficultyName(raceSetup_), n,
                 raceSetupGetMedalName(raceSetup_, getGhostIndex()));
        recording = recordingManager->newRecording();
        recording.ptr->loadFile(path);
        recording.ptr->begin(1, 0, 0);
    }
    s32 frontRadius = 0;
    s32 rearRadius = 0;
    vehicleConfig->getWheels(vehicleName, &frontWheelPos, &rearWheelPos, &frontRadius, &rearRadius);
}

void GhostPlayer::setActive(u8 active_) {
    Player::setActive(active_);
    playerCarSetVisible(car, active_);
}

void GhostPlayer::update(int frames) {
    if (waiting) {
        return;
    }
    if (recording.ptr) {
        recording.ptr->stepFrame();
        const MtxFx43* recorded = getMatrix(recording.ptr);
        placeCar(recorded);
        CAR(car)->bodyRoll = recording.ptr->bodyRoll;
        if (CAR(car)->shownLod == 0) {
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
            fx32 rx = getWheelAngle(recording.ptr);
            MTX_RotX43(&tilt, FX_SinIdx(radToIdx(rx)), FX_CosIdx(radToIdx(rx)));
            MI_CpuCopyFast(recorded, &t, sizeof(MtxFx43));
            fx32 ry = FX_Mul(getSteering(recording.ptr), FX32_HALF);
            MTX_RotY43(&steer, FX_SinIdx(radToIdx(ry)), FX_CosIdx(radToIdx(ry)));
            u32 w = getWheelCompression(recording.ptr);

            TRANS(t) = frontWheelPos;
            t.m[3][1] += (w & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), recorded, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a0, sizeof(MtxFx43));
            MTX_Concat43(&a0, &steer, &a0);
            MI_CpuCopyFast(&a0, &b0, sizeof(MtxFx43));
            MTX_Concat43(&b0, &t, &b0);
            CAR(car)->setWheel(0, &b0, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c0, sizeof(MtxFx43));
            MTX_Concat43(&c0, &t, &c0);
            CAR(car)->setHubMatrix(0, &c0);

            TRANS(t) = frontWheelPos;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 8) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), recorded, &TRANS(t));
            MI_CpuCopyFast(&tilt, &a1, sizeof(MtxFx43));
            MTX_Concat43(&a1, &steer, &a1);
            MI_CpuCopyFast(&a1, &b1, sizeof(MtxFx43));
            MTX_Concat43(&b1, &t, &b1);
            CAR(car)->setWheel(1, &b1, 1, 0, 0);
            MI_CpuCopyFast(&steer, &c1, sizeof(MtxFx43));
            MTX_Concat43(&c1, &t, &c1);
            CAR(car)->setHubMatrix(1, &c1);

            TRANS(t) = rearWheelPos;
            t.m[3][1] += ((w >> 16) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), recorded, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b2, sizeof(MtxFx43));
            MTX_Concat43(&b2, &t, &b2);
            CAR(car)->setWheel(2, &b2, 1, 0, 0);
            CAR(car)->setHubMatrix(2, &t);

            TRANS(t) = rearWheelPos;
            t.m[3][0] = -t.m[3][0];
            t.m[3][1] += ((w >> 24) & 0xff) * 2;
            MTX_MultVec43(&TRANS(t), recorded, &TRANS(t));
            MI_CpuCopyFast(&tilt, &b3, sizeof(MtxFx43));
            MTX_Concat43(&b3, &t, &b3);
            CAR(car)->setWheel(3, &b3, 1, 0, 0);
            CAR(car)->setHubMatrix(3, &t);
        }
    }
    Player::update(frames);
    CAR(car)->wheelAngle = 0;
}

void GhostPlayer::vf14() {
    setActive(0);
}

void GhostPlayer::reset() {
    Player::reset();
    if (ghostIndex == -1) {
        recording = recordingManager->lastRecording.ptr;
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

