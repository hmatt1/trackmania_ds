// Overlay 2, 0x0211d9b0..0x0211e660 (.text), 0x0212b760..0x0212b76c (.rodata), 0x0212d8b4..0x0212d900 (.data),
// DTCM .bss 0x027e0bac..0x027e0bb0: one translation unit.
//
// CameraManager (the singleton cameraManager): owns the camera instances (kinds 1, 2, 3, 4, 5, 11), the fixed-camera
// and camera-path maps, the FOV kick and lerp, camera switching, and the matrix/FOV blending.
#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_cp.h>
#include <nitro/fx/fx_mtx43.h>
#include <nitro/mi/memory.h>

#include <algorithm>
#include <map>
#include <vector>

#include "name_table.h"
#include "application.h"
#include "save_tables.h"
#include "camera_controller.h"
// FxVec3 (the game's vector) is read here in ARM: SpringCamera's velocity and lookAt are made zero by its constructor
// FxVec3(x, y, z), whose copy (0x0211e114) is ARM (src/car/car_physics.h, after this, has the class Thumb otherwise).
// This file had its own class for SpringCamera's vectors, SpringCameraVec.
#include <nitro/code32.h>
#include "fx_vec3.h"
#include <nitro/codereset.h>
#include "car_physics.h"
#include "input.h"
#include "player_manager.h"

struct CollisionVertex {
    fx32 x;
    fx32 y;
    fx32 z;
};

struct Chase1Camera : CameraController {
    u8 unk_68[0xC8 - 0x68];
    Chase1Camera();
    virtual ~Chase1Camera();
    virtual int vf11();
};

struct Chase2Camera : CameraController {
    u8 unk_68[0xB0 - 0x68];
    Chase2Camera();
    virtual ~Chase2Camera();
    virtual int vf11();
};

struct CarMountedCamera : CameraController {
    u8 unk_68[0x88 - 0x68];
    CarMountedCamera(s32 kind_);
    virtual ~CarMountedCamera();
    virtual int vf11();
};

struct PullBackCamera : CameraController {
    u8 unk_68[0xB0 - 0x68];
    PullBackCamera() : CameraController(4) { reset(); }
    virtual ~PullBackCamera();
    virtual void setActive(BOOL on);
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

#include <nitro/code32.h>
struct SpringCamera : CameraController {
    FxVec3 velocity;
    FxVec3 lookAt;
    // REVISIT: dead statements keep MWCC from inlining CameraController(11) and FxVec3(0, 0, 0) inside this
    // inlined constructor, matching the ROM's out-of-line ARM copies (0x0211e114, 0x0211e124).
    SpringCamera() : CameraController(11), velocity(0, 0, 0), lookAt(0, 0, 0) {
        int _x = 0;
        _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++; _x++;
    }
    virtual ~SpringCamera();
    virtual void setActive(BOOL on);
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};
#include <nitro/codereset.h>

struct StaticCamera : CameraController {
    StaticCamera() : CameraController(5) {}
    virtual ~StaticCamera();
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

// EVIDENCE: what cameraManagerAddFixedCamera stores per name: a position and a field of view; its only caller is the
//   "FixedCamera" handler (FixedCameraHandler, src/overlay2/ov002_fixed_camera_handler.cpp: "FOV", default 65.0). Was
//   Unk_027e0bac_FixedCam.
struct FixedCameraEntry {
    VecFx32 pos;
    fx32 fov;

    FixedCameraEntry() {}
    FixedCameraEntry(const VecFx32& pos_, fx32 fov_) : pos(pos_), fov(fov_) {}
    FixedCameraEntry(const FixedCameraEntry& other) {
        pos.x = other.pos.x;
        pos.y = other.pos.y;
        pos.z = other.pos.z;
        fov = other.fov;
    }
};

// RaceSetup (src/race/race_setup.h, src/race/race_setup.cpp), only what this file reads. Was Unk_027e0bac_020ffc58.
struct RaceSetup {
    u8 unk_00[0x20];
    u32 environment;  // See src/race/race_setup.cpp. Was unk_20.
};

// EVIDENCE: a view of LocalPlayer (physics at 0xb4). Was Unk_027e0bac_Player.
struct LocalPlayerView {
    u8 unk_00[0xB4];
    CarPhysics* physics;  // See src/overlay2/ov002_local_player.cpp (LocalPlayer). Was unk_B4.
};

// EVIDENCE: owns one CameraController of each kind (indexed by kind), updates them each frame with the car's matrix
//   (cameraManagerUpdate), blends the active ones by weight into the scene camera's matrix and FOV, and switches
//   between them (cameraManagerActivate/SwitchTo/FadeTo; race-end states switch to kind 4,
//   TrackEditor (src/editor/track_editor.cpp, "puz/%s/%d") to kind 5). Made and deleted by 0x02091efc and 0x02095904 around the race. Was Unk_027e0bac.
struct CameraManager {
    std::vector<CameraController*> cameras;  // EVIDENCE: 12 slots, each camera at its kind; cameraManagerGetCamera returns one. Was unk_00.
    std::map<NameId<CameraNames>, FixedCameraEntry> fixedCameras;  // EVIDENCE: cameraManagerAddFixedCamera's map (name -> pos, fov). Was unk_0C.
    // NOTE: a map from a name to a list of points (CollisionVertex); nothing in this unit fills or reads it.
    std::map<NameId<CameraNames>, std::vector<CollisionVertex> > unk_18;
    s32 mainKind;  // EVIDENCE: the kind of the active camera with the greatest weight, set each update. Was unk_24.
    fx32 fovKick;  // EVIDENCE: added to the FOV; rises by 0xA66 a frame while fovKickRising, then falls by 0x10A. Was unk_28.
    u8 fovKickRising;  // EVIDENCE: set by the car only when a wheel gets onto SURFACE_SPEED_BOOST (CarPhysics::updateSurface, with the boost sound, while torqueScale is not yet speedBoostTorque) to start fovKick; cleared above 9.0 and by raceTrackRestart. Was unk_2C.
    s32 unk_30;
    fx32 fovLerpFrom;  // EVIDENCE: fovOverride runs from this to fovLerpTo over fovLerpDuration. Was unk_34.
    fx32 fovOverride;  // EVIDENCE: the FOV used instead of the blended one when not negative (starts at -4095). Was unk_38.
    fx32 fovLerpTo;  // EVIDENCE: see fovLerpFrom. Was unk_3C.
    fx32 fovLerpDuration;  // EVIDENCE: the lerp's length (fovLerpTime / this is the lerp factor). Was unk_40.
    fx32 fovLerpTime;  // EVIDENCE: the lerp's clock, advanced by the frame's time; negative when idle. Was unk_44.
    u8 switchEnabled;  // EVIDENCE: cameraManagerHandleSwitchButton does nothing while clear. Was unk_48.
    u32 cycleIndex;  // EVIDENCE: index into cameraSwitchCycle, advanced by the camera button. Was unk_4C.
    s32 initialKind;  // EVIDENCE: the kind cameraManagerSetChosenKind is given (1 from the constructor); never read in the ROM (cameraManagerGetCycleKind returns cameraSwitchCycle[cycleIndex] instead). Was unk_50, then chosenKind.
    s32 activeKind;  // EVIDENCE: the kind cameraManagerActivate last switched to. Was unk_54.

    CameraManager();
    ~CameraManager();
};

extern "C" {
extern fx32 frameTime;
extern RaceSetup* raceSetup;

void mtxInterpolate43(MtxFx43* dst, const MtxFx43* a, const MtxFx43* b, fx32 t);
void profileSetCamera(void* self, u32 environment, s32 cameraChoice);

void cameraManagerSetSwitchEnabled(CameraManager* self, u8 allow);
s32 cameraManagerGetCycleKind(CameraManager* self);
void cameraManagerSetChosenKind(CameraManager* self, s32 kind);
void cameraManagerUpdateFov(CameraManager* self, fx32 defaultFov);
void cameraManagerHandleSwitchButton(CameraManager* self);
void cameraManagerAddFixedCamera(CameraManager* self, const NameId<CameraNames>& name, const VecFx32* pos, fx32 fov);
s32 cameraManagerGetMainKind(CameraManager* self);
CameraController* cameraManagerGetCamera(CameraManager* self, int kind);
void cameraManagerFadeTo(CameraManager* self, s32 kind, fx32 speed);
void cameraManagerSwitchTo(CameraManager* self, s32 kind, BOOL reset);
void cameraManagerActivate(CameraManager* self, s32 kind, BOOL instant, fx32 speed);
void cameraManagerUpdate(CameraManager* self, const CameraTarget* target, const VecFx32* vel, int flag);
}

#include <nitro/dtcm_begin.h>
// EVIDENCE: the CameraManager singleton (new/delete in 0x02091efc and 0x02095904; every camera call passes it).
//   Was data_027e0bac.
CameraManager* cameraManager;
#include <nitro/dtcm_end.h>

// EVIDENCE: the kinds the camera button cycles through (Chase1Camera, CarMountedCamera, Chase2Camera), indexed by
//   cycleIndex. Was data_ov002_0212b760. Session 20261217-122327: SELECT gave 3, 2, 1, 3 from kind 1.
static const s32 cameraSwitchCycle[3] = { 1, 3, 2 };

// REVISIT: volatile read keeps MWCC from reordering the c->kind load after cameras's data pointer load.
static inline s32 getCamKind(const CameraController* self) {
    return *(const volatile s32*)&self->kind;
}

CameraManager::CameraManager()
    : mainKind(1),
      fovKick(0),
      fovKickRising(0),
      unk_30(0),
      fovLerpFrom(0),
      fovOverride(-4095),
      fovLerpTo(0),
      fovLerpDuration(0),
      fovLerpTime(-4095),
      switchEnabled(0),
      cycleIndex(0),
      initialKind(1),
      activeKind(0) {
    cameras.resize(12);
    std::fill(cameras.begin(), cameras.end(), (CameraController*)0);

    CameraController* controller;
    controller = new Chase1Camera();
    cameras[getCamKind(controller)] = controller;
    controller = new Chase2Camera();
    cameras[getCamKind(controller)] = controller;
    controller = new CarMountedCamera(3);
    cameras[getCamKind(controller)] = controller;
    controller = new PullBackCamera();
    cameras[getCamKind(controller)] = controller;
    controller = new SpringCamera();
    cameras[getCamKind(controller)] = controller;
    controller = new StaticCamera();
    cameras[getCamKind(controller)] = controller;

    cameraManagerActivate(this, 1, TRUE, FX32_ONE);
    cameras[1]->reset();
}

CameraManager::~CameraManager() {
    for (std::vector<CameraController*>::iterator it = cameras.begin(); it != cameras.end(); ++it) {
        delete *it;
        *it = 0;
    }
    cameras.clear();
}

// EVIDENCE: once a frame (0x01fffa74 with the player's matrix and speed): handles the camera button, updates the
//   cameras, blends the active ones' matrices into the scene camera's and sets the FOV. Was func_ov002_0211dcf8.
void cameraManagerUpdate(CameraManager* self, const CameraTarget* target, const VecFx32* vel, int flag) {
    cameraManagerHandleSwitchButton(self);

    MtxFx43 mtxs[2];
    fx32 weights[2];
    fx32 fovSum;
    fx32 weightSum;
    fx32 maxWeight;
    MtxFx43* dst = &application->getLayer(0)->camera->matrix;
    int count = 0;
    fovSum = 0;
    weightSum = 0;
    self->mainKind = 0;
    maxWeight = -1;

    for (std::vector<CameraController*>::iterator it = self->cameras.begin(); it != self->cameras.end(); ++it) {
        CameraController* cam = *it;
        if (cam != 0 && (cam->isActive() != 0 || cam->alwaysUpdates() != 0)) {
            cam->update(target, vel, flag);
        }
    }

    for (std::vector<CameraController*>::iterator it = self->cameras.begin(); it != self->cameras.end(); ++it) {
        CameraController* cam = *it;
        if (cam != 0 && cam->isActive() != 0) {
            count++;
            MI_CpuCopyFast(cam->getMatrix(), &mtxs[count - 1], sizeof(MtxFx43));
            weights[count - 1] = cam->getWeight();
            fovSum += FX_MulInline(cam->getFov(), cam->getWeight());
            weightSum += cam->getWeight();
            if (cam->getWeight() > maxWeight) {
                maxWeight = cam->getWeight();
                self->mainKind = cam->kind;
            }
        }
    }

    if (count == 0) {
        MTX_Identity43(dst);
        fovSum = FX32_CONST(65.0);
        weightSum = FX32_ONE;
    } else if (count == 1) {
        MI_CpuCopyFast(&mtxs[0], dst, sizeof(MtxFx43));
    } else if (count == 2) {
        fx32 sum = weights[0] + weights[1];
        fx32 blend = (sum == 0) ? 0 : FX_Div(weights[1], sum);
        mtxInterpolate43(dst, &mtxs[0], &mtxs[1], blend);
    } else {
        MTX_Identity43(dst);
    }

    fx32 fov = (weightSum == 0) ? 0 : FX_Div(fovSum, weightSum);
    cameraManagerUpdateFov(self, fov);
}

// EVIDENCE: makes the camera of kind active (at once, or fading in at speed) and the other active ones inactive (or
//   fading out). Was func_ov002_0211dc74.
void cameraManagerActivate(CameraManager* self, s32 kind, BOOL instant, fx32 speed) {
    for (std::vector<CameraController*>::iterator it = self->cameras.begin(); it != self->cameras.end(); ++it) {
        CameraController* cam = *it;
        if (cam != 0) {
            if (kind == cam->kind) {
                if (instant) {
                    cam->setActive(TRUE);
                } else {
                    cam->startFade(speed);
                }
            } else if (cam->isActive() != 0) {
                if (instant) {
                    cam->setActive(FALSE);
                } else {
                    cam->startFade(-speed);
                }
            }
        }
    }
    self->activeKind = kind;
}

// EVIDENCE: cameraManagerActivate at once, then the camera's reset when asked. Was func_ov002_0211dc4c.
void cameraManagerSwitchTo(CameraManager* self, s32 kind, BOOL reset) {
    cameraManagerActivate(self, kind, TRUE, FX32_ONE);
    if (reset) {
        self->cameras[kind]->reset();
    }
}

// EVIDENCE: cameraManagerActivate with a fade at speed. Was func_ov002_0211dc3c.
void cameraManagerFadeTo(CameraManager* self, s32 kind, fx32 speed) {
    cameraManagerActivate(self, kind, FALSE, speed);
}

// EVIDENCE: returns cameras[kind] (the camera of that kind, as cameraManagerSwitchTo indexes it). Was func_ov002_0211dc34.
CameraController* cameraManagerGetCamera(CameraManager* self, int kind) {
    return self->cameras[kind];
}

// EVIDENCE: returns mainKind. Was func_ov002_0211dc30.
s32 cameraManagerGetMainKind(CameraManager* self) {
    return self->mainKind;
}

// EVIDENCE: stores pos and fov under name in fixedCameras; called by the "FixedCamera" handler. Was func_ov002_0211dc10.
void cameraManagerAddFixedCamera(CameraManager* self, const NameId<CameraNames>& name, const VecFx32* pos, fx32 fov) {
    fx32 x = pos->x;
    fx32 y = pos->y;
    fx32 z = pos->z;
    FixedCameraEntry& fc = self->fixedCameras[name];
    fc.pos.x = x;
    fc.pos.y = y;
    fc.pos.z = z;
    fc.fov = fov;
}

// EVIDENCE: while switchEnabled and one camera is active, an input test (inputDevice's isPressed(4) and not isHeld(0x100):
//   by the pad bits, SELECT and not R) moves cycleIndex on, saves the choice (profileSetCamera 0/1/2) and switches to
//   the next kind of cameraSwitchCycle. Was func_ov002_0211dae0.
//   Workbench session 20261123-000950: called by cameraManagerUpdate every race frame (3447); it tested the pad
//   (PadTouchInput::isPressed) only in f2718..6010, while switchEnabled was set (RaceState::restart set it at f2716,
//   RaceModeRace::update cleared it at the finish, f6010). The camera was never switched in the recording, so the
//   button bit itself is not confirmed by it.
//   Workbench session 20261217-122327 (StadiumA1, recording R1): SELECT pressed at f7426, 7449, 7472, 7495 -> each
//   time profileSetCamera and cameraManagerActivate with kind 3, 2, 1, 3 (r1; cameraSwitchCycle's order from kind 1).
//   The screenshots: kind 3 shows no car (CarMountedCamera), kind 2 the car far behind (Chase2Camera), kind 1 close
//   behind (Chase1Camera).
void cameraManagerHandleSwitchButton(CameraManager* self) {
    Input* inp = inputDevice;
    if (!self->switchEnabled) {
        return;
    }
    if (!inp->isPressed(4) || inp->isHeld(0x100)) {
        return;
    }

    int activeCount = 0;
    for (std::vector<CameraController*>::iterator it = self->cameras.begin(); it != self->cameras.end(); ++it) {
        if (*it != 0 && (*it)->isActive() != 0) {
            activeCount++;
        }
    }
    if (activeCount != 1) {
        return;
    }

    u32 prev = self->cycleIndex;
    self->cycleIndex++;
    if (self->cycleIndex >= 3) {
        self->cycleIndex = 0;
    }

    if (cameraSwitchCycle[self->cycleIndex] == 0 && self->cameras[0] != 0) {
        self->cameras[0]->copyFrom(self->cameras[self->mainKind]);
    }
    if (cameraSwitchCycle[prev] == 0) {
        CameraController** cams = &self->cameras[0];
        CarPhysics* car = ((LocalPlayerView*)playerManagerGetLocalPlayer(playerManager))->physics;
        car->setMatrix(cams[0]->getMatrix(), FALSE);
    }

    RaceSetup* list = raceSetup;
    SaveTables* tables = saveTables;
    void* slot = tables->tables[tables->profile * 3].table;
    s32 cam = cameraSwitchCycle[self->cycleIndex];
    if (cam == 1) {
        profileSetCamera(slot, list->environment, 0);
    } else if (cam == 3) {
        profileSetCamera(slot, list->environment, 1);
    } else if (cam == 2) {
        profileSetCamera(slot, list->environment, 2);
    }

    cameraManagerActivate(self, cameraSwitchCycle[self->cycleIndex], TRUE, FX32_ONE);
}

// EVIDENCE: runs the FOV lerp and kick and sets the scene camera's FOV (setFov), the blended FOV when there is
//   no override. Was func_ov002_0211d9f4.
void cameraManagerUpdateFov(CameraManager* self, fx32 defaultFov) {
    if (self->fovLerpTime >= 0 && self->fovLerpTime < self->fovLerpDuration) {
        fx32 progress = (self->fovLerpDuration == 0) ? 0 : FX_Div(self->fovLerpTime, self->fovLerpDuration);
        self->fovLerpTime += frameTime;
        self->fovOverride = self->fovLerpFrom + FX_MulInline(self->fovLerpTo - self->fovLerpFrom, progress);
    }

    if (self->fovKickRising != 0) {
        self->fovKick += 0xA66;
        if (self->fovKick > 0x9000) {
            self->fovKickRising = 0;
        }
    }
    if (self->fovKick > 0) {
        self->fovKick -= 0x10A;
    }
    if (self->fovKick < 0) {
        self->fovKick = 0;
    }

    fx32 fov = self->fovOverride;
    if (fov < 0) {
        fov = defaultFov;
    }
    if (self->fovKick != 0) {
        fov += self->fovKick;
    }
    application->getLayer(0)->camera->setFov(fov);
}

// EVIDENCE: sets initialKind and cycleIndex to that kind's place in cameraSwitchCycle (0x021134b8 passes 1, 3 or 2
//   from a saved value 0, 1, 2: the values cameraManagerHandleSwitchButton saves). Was func_ov002_0211d9c8.
void cameraManagerSetChosenKind(CameraManager* self, s32 kind) {
    self->initialKind = kind;
    for (u32 i = 0; i < 3; i++) {
        if (kind == cameraSwitchCycle[i]) {
            self->cycleIndex = i;
            return;
        }
    }
}

// EVIDENCE: returns cameraSwitchCycle[cycleIndex], the camera button's current kind (not initialKind); 0x020052cc and 0x021134b8
//   switch to it with cameraManagerSwitchTo. Was func_ov002_0211d9b8.
s32 cameraManagerGetCycleKind(CameraManager* self) {
    return cameraSwitchCycle[self->cycleIndex];
}

// EVIDENCE: sets switchEnabled; callers clear it before switching to kinds 4 and 5 and set it back after. Was
//   func_ov002_0211d9b0.
//   R2's sessions: LocalPlayer::update clears it for the loop camera (kind 3) and sets it back after the loop
//   (20261217-131449, f12382 and f12671); also EditorTestDrive::startTestDrive/update, TrackEditor::enter,
//   RaceModeRace::update at the finish (20261217-133725 f14873) and RaceState::restart (f15151).
void cameraManagerSetSwitchEnabled(CameraManager* self, u8 allow) {
    self->switchEnabled = allow;
}
