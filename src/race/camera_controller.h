// CameraController, the base of the race's cameras: its matrix is the one mtxLookAt builds (see SpringCamera in
// src/race/spring_camera.cpp); fov starts at 55.0 and is moved by fovStep for fovSteps frames. Its functions are in
// src/race/camera_controller.cpp; its constructor is inline (0x020abae4 and others have it inlined), as is the destructor. kind
// is what the constructor is given: overlay 2's CameraManager makes one of each (1 Chase1Camera, 2 Chase2Camera,
// 3 CarMountedCamera, 4 PullBackCamera, 5 StaticCamera, 11 SpringCamera) and keeps it at that index.
#ifndef UNK_02097EB0_H
#define UNK_02097EB0_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>
#include <nitro/fx/fx_mtx43.h>

#include <nitro/code32.h>

// EVIDENCE: what CameraController::update is given and every camera places itself from: the car's matrix (overlay 2's
//   0x01fffa74 and 0x021134b8 pass getPlayerCarMatrix(player) to cameraManagerUpdate); Chase1Camera/Chase2Camera
//   follow forward as the forward row and up as the up row, all cameras put themselves at position,
//   CarMountedCamera puts its "BumperCamPos" through the whole matrix. Was Unk_020e1afc_Target.
//   Its partial views, replaced by it (V3): Was Unk_01fffa74_Target, Unk_ov002_021108fc, Unk_01fff43c_Target.
struct CameraTarget {
    VecFx32 unk_00;  // NOTE: the x row; Chase1Camera/Chase2Camera fall back to it (or its negation) when their forward
                     // row turns more than 90 degrees from the car's.
    VecFx32 up;  // EVIDENCE: the up row (Chase1Camera's up vector; CarMountedCamera's up with "BumperCamUpDamp"). Was unk_0C.
    VecFx32 forward;  // EVIDENCE: the forward row (dotted with the speed to tell driving backward). Was unk_18.
    VecFx32 position;  // EVIDENCE: the translation row; the chase cameras and SpringCamera place themselves from it. Was unk_24.
};

// EVIDENCE: the base of every camera overlay 2's CameraManager (cameraManager) owns: each computes a view matrix
//   (getMatrix) and a field of view (getFov) from the car's matrix in update; the manager blends the matrices of the
//   active ones by getWeight and writes the result and the blended FOV to the scene's camera
//   (application->getLayer(0)->camera, the camera Camera). Subclasses read "Chase1FOV", "Chase2FOV",
//   "BumperCamFOV" from "config/cameras" into fov. Was Unk_020e1afc.
//   Its partial views, replaced by it (V3): Was Unk_027e0bac_Item, Unk_027e0bac_Part, Unk_ov002_0212e598_Item.
struct CameraController {
    s32 kind;  // EVIDENCE: the constructor's argument; the manager stores the camera at this index and switches by it. Was unk_04.
    u8 active;  // EVIDENCE: what isActive returns; setActive sets it, update clears it when weight fades to 0. Was unk_08.
    fx32 weight;  // EVIDENCE: 0..1, what getWeight returns; the manager's blend weight (fov and matrix). Was unk_0C.
    fx32 weightSpeed;  // EVIDENCE: added to weight each second (startFade's argument). Was unk_10.
    VecFx32 position;  // EVIDENCE: the eye: CarMountedCamera writes its camera position here, SpringCamera looks from it. Was unk_14.
    s32 unk_20;  // NOTE: unk_20..unk_28: CarMountedCamera writes the direction to its target here (as a VecFx32).
    s32 unk_24;
    s32 unk_28;
    fx32 fov;  // EVIDENCE: getFov returns it; "Chase1FOV"/"Chase2FOV"/"BumperCamFOV" are read into it. Was unk_2C.
    fx32 fovStep;  // EVIDENCE: added to fov each frame while fovSteps counts down. Was unk_30.
    s32 fovSteps;  // EVIDENCE: frames left of the fovStep change. Was unk_34.
    MtxFx43 matrix;  // EVIDENCE: what getMatrix returns; each camera's update builds it with a look-at. Was unk_38.

    CameraController(s32 kind_) : kind(kind_), active(0), weight(0), weightSpeed(0) {
        position.x = 0;
        position.y = 0;
        position.z = 0;
        unk_20 = 0;
        unk_24 = 0;
        unk_28 = 1;
        fov = FX32_CONST(55);
        fovStep = 0;
        fovSteps = 0;
        MTX_Identity43(&matrix);
    }
    virtual ~CameraController() {}
    // EVIDENCE: returns active; the manager only blends cameras for which it is set. Was vf2.
    virtual u8 isActive();
    // EVIDENCE: the manager also updates a camera that is not active when this returns nonzero (the chase cameras
    //   return 1, so they keep following the car). Was vf3.
    virtual int alwaysUpdates() { return 0; }
    // EVIDENCE: sets weightSpeed and active; cameraManagerActivate calls it with +speed for the camera switched to and
    //   -speed for the others when not instant. Was vf4.
    virtual void startFade(fx32 speed);
    // EVIDENCE: sets active and the weight to 1 or 0 at once (the manager's instant switch). Was vf5.
    virtual void setActive(BOOL on);
    // EVIDENCE: the subclasses clear their following state here; cameraManagerSwitchTo calls it when asked to reset. Was vf6.
    virtual void reset();
    // vel: a speed (Chase1Camera and Chase2Camera take its length and its dot product with the forward row); flag:
    // set in the air (those two pick their "DirectionDampInAir" with it). Neither is used here; SpringCamera and
    // PullBackCamera pass 0 as the flag.
    // EVIDENCE: called once a frame by cameraManagerUpdate with the car's matrix; fades the weight and fov, the
    //   subclasses build matrix here. Was vf7.
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    // EVIDENCE: returns &matrix. Was vf8.
    virtual MtxFx43* getMatrix();
    // EVIDENCE: returns weight. Was vf9.
    virtual fx32 getWeight();
    // EVIDENCE: copies matrix, position, unk_20..unk_28 and fov from another camera. Was vf10.
    virtual void copyFrom(const CameraController* other);
    // Pure: the vtable's last slot holds 0 (0x020e1b30); SpringCamera (src/race/spring_camera.cpp) returns 0 from it.
    // NOTE: the chase cameras and CarMountedCamera return 1, PullBackCamera, SpringCamera and StaticCamera 0; no caller
    //   was found in src/.
    virtual int vf11() = 0;
    // EVIDENCE: returns fov; the manager weighs it by getWeight for the scene camera's FOV. Was func_02098018.
    fx32 getFov();
};

#include <nitro/codereset.h>

#endif
