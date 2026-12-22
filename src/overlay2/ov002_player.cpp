// Overlay 2, 0x021108dc..0x02110e78 (.text), 0x0212d2c8..0x0212d30c (.data): one translation unit, all ARM code.
//
// Player (src/overlay2/ov002_player.h), the base class of the players: the vehicle's name, the car the
// player drives (car, made by playerCarList in load), its transform and how far it moved. Its vtable is the
// .data; vf6 is the main module's. The functions come in the reverse of their order here. See
// docs/2026-12-10_object_ov002_021108dc_notes.md. Names are placeholders except where the code shows what a thing is.
#include <nitro.h>

#include "overlay2/ov002_player.h"
#include "overlay2/ov002_race_hud.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

// FxVec3 (src/collision/fx_vec3.h).
#include "fx_vec3.h"
#include "fx_vec3_impl.h"

// A vector times k, field by field into a default-constructed result.
// REVISIT: not FxVec3::operator*(fx32) (built by the constructor, which src/race/spring_camera.cpp, src/race/chase1_camera.cpp,
// src/race/chase2_camera.cpp, src/race/pull_back_camera.cpp and src/overlay2/ov002_sound_source_handler.cpp need): that one changes update's code. A
// free operator*(FxVec3, fx32) beside the member is ambiguous, so it has a name here; what the original wrote
// (a scale written out, another member) is not known.
static inline FxVec3 scaled(const FxVec3& a, fx32 k) {
    FxVec3 r;
    r.x = FX_Mul(a.x, k);
    r.y = FX_Mul(a.y, k);
    r.z = FX_Mul(a.z, k);
    return r;
}

// A matrix's translation row as the game's vector.
// REVISIT: the matrices are MtxFx43 here; the game's own matrix class (rows of vectors) is not known.
// (A macro: an inline function returning the reference changes the code.)
#define POS(mtx) (*(const FxVec3*)(mtx).m[3])

#include "car_params.h"

// The vehicles' settings (src/car/vehicle_config.cpp); only getCarParams is called here.
struct VehicleConfig {
    const CarParams* getCarParams(const VehicleNameId& name);
};

// The cars (src/car/player_car_list.cpp).
struct PlayerCarList {
    // REVISIT: its parameters are ints in src/car/player_car_list.cpp; they are the player, its name and carModel.
    PlayerCar* createCar(int player, int name, int variant);
};

// trackScene (an overlay 2 object in DTCM); only the matrix is read here.
struct TrackScene {
    u8 unk_00[0xc4];
    MtxFx43 startMatrix;  // See src/overlay2/ov002_track_scene_manager_data.cpp. Was unk_C4.
};

// The race object raceTrack; only unk_24AC is read here.
struct RaceTrack {
    u8 unk_0000[0x24ac];
    s32 lapCount;  // See src/overlay2/ov002_track_editor.cpp. Was unk_24AC.
};

struct TriggerList;

extern "C" {
extern PlayerCarList* playerCarList;
extern TrackScene* trackScene;
extern VehicleConfig* vehicleConfig;
extern RaceTrack* raceTrack;
extern TriggerList* triggerList;
extern s32 refreshRate;
extern fx32 frameTime;

void copyString(char* dst, const char* src);
void playerCarSetVisible(PlayerCar* car, int visible);
void triggerListResetPoint(TriggerList* self, s32 playerIndex, VecFx32* pos);
}

// ---- the unit ----

Player::Player(s32 index_) {
    carModel = 0;
    car = 0;
    index = index_;
    lapsCompleted = 0;
    unk_58 = 0;
    distance = 0;
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    speed = 0;
    unk_A4 = 0;
    finishTime = 0;
    active = 1;
    done = 0;
    topGearSpeed = 0;
    unk_0C[0] = 0;
    MTX_Identity43(&matrix);
}

Player::~Player() {
    unload();
}

void Player::setVehicle(const VehicleNameId& name, s32 carModel_) {
    vehicleName = name;
    carModel = carModel_;
}

void Player::func_ov002_02110d34(const char* name) {
    copyString(unk_0C, name);
}

void Player::load() {
    car = playerCarList->createCar((int)this, (int)&vehicleName, carModel);
    const CarParams* carParams = vehicleConfig->getCarParams(vehicleName);
    s32 top = carParams->numGears - 1;
    topGearSpeed = carParams->gearSpeed[top];
    MI_CpuCopyFast(&trackScene->startMatrix, &matrix, sizeof(MtxFx43));
    PlayerCar* car_ = this->car;
    if (car_) {
        car_->lastMove = POS(matrix) - POS(car_->matrix);
        MI_CpuCopyFast(&matrix, &car_->matrix, sizeof(MtxFx43));
    }
    triggerListResetPoint(triggerList, index, (VecFx32*)matrix.m[3]);
}

void Player::unload() {
    car = 0;
}

void Player::setActive(u8 active_) {
    active = active_;
    playerCarSetVisible(car, active_);
}

// Puts the car at matrix.
void Player::placeCar(const MtxFx43* matrix_) {
    PlayerCar* car_ = this->car;
    if (car_) {
        car_->lastMove = POS(*matrix_) - POS(car_->matrix);
        MI_CpuCopyFast(matrix_, &car_->matrix, sizeof(MtxFx43));
    }
}

void Player::placeAtStart() {
    MI_CpuCopyFast(&trackScene->startMatrix, &matrix, sizeof(MtxFx43));
    PlayerCar* car_ = this->car;
    if (car_) {
        car_->lastMove = POS(matrix) - POS(car_->matrix);
        MI_CpuCopyFast(&matrix, &car_->matrix, sizeof(MtxFx43));
    }
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    speed = 0;
    triggerListResetPoint(triggerList, index, (VecFx32*)matrix.m[3]);
}

void Player::reset() {
    lapsCompleted = 0;
    unk_58 = 0;
    finishTime = 0;
    velocity.x = 0;
    velocity.y = 0;
    velocity.z = 0;
    speed = 0;
    unk_A4 = 0;
    active = 1;
    MTX_Identity43(&matrix);
    MI_CpuCopyFast(&trackScene->startMatrix, &matrix, sizeof(MtxFx43));
    PlayerCar* car_ = this->car;
    if (car_) {
        car_->lastMove = POS(matrix) - POS(car_->matrix);
        MI_CpuCopyFast(&matrix, &car_->matrix, sizeof(MtxFx43));
    }
    triggerListResetPoint(triggerList, index, (VecFx32*)matrix.m[3]);
}

void Player::update(int frames) {
    PlayerCar* car_ = this->car;
    if (!car_) {
        return;
    }
    if (!active) {
        return;
    }
    MtxFx43* carMatrix = &car_->matrix;
    velocity = scaled(POS(*carMatrix) - POS(matrix), refreshRate);
    speed = VEC_Mag(&velocity);
    MI_CpuCopyFast(carMatrix, &matrix, sizeof(MtxFx43));
    distance += FX_Mul(speed, frameTime);
}

void Player::vf13() {
    if (finishTime != 0) {
        return;
    }
    RaceHud* hud = raceHud;
    if (lapsCompleted == raceTrack->lapCount) {
        finishTime = hud->raceTime;
        finishTime &= ~0x1f;
    }
}

// REVISIT: C linkage for the main module's files, which call it by this name (src/network/network_game.cpp,
// src/race/update_race.cpp, src/race/car_recording.cpp); it is probably a member function.
// EVIDENCE: returns &car->matrix, the car's matrix (placeCar and load write it); updateRace passes it to the camera.
//   Was func_ov002_021108fc.
// NOTE: declared with other result types where a file reads it through a view: CameraTargetView* (src/race/update_race.cpp,
//   src/car/local_player_update.cpp, src/network/network_game.cpp: rows 1/2 and the position) and RowMtx43* (src/race/car_recording.cpp); all
//   are this MtxFx43.
extern "C" MtxFx43* getPlayerCarMatrix(Player* self) {
    return &self->car->matrix;
}

void Player::vf14() {
}

s32 Player::isInAir() {
    return 0;
}

void Player::setFinishTime(u32 finishTime_) {
    finishTime = finishTime_ & ~0x1f;
}

void Player::vf7() {
}

void Player::start() {
}
