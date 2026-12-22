// CameraManager (cameraManager, 0x58 bytes, made and deleted around the race): the race's cameras, one of each kind,
// and the fixed cameras by name. src/overlay2/ov002_camera_manager.cpp has its functions (cameraManager*) and says what
// it is.
#ifndef OV002_CAMERA_MANAGER_H
#define OV002_CAMERA_MANAGER_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <map>
#include <vector>

#include "name_table.h"

struct CameraController;
struct CollisionVertex;  // a point of a camera path; src/collision/collision_mesh.h, or the including file's own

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

#include "ov002_camera_manager_decls.h"

#endif
