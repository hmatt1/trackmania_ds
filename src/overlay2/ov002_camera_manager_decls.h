// The camera manager's global and C functions (cameraManager*, src/overlay2/ov002_camera_manager.cpp). Light: the
// classes are only named here (src/overlay2/ov002_camera_manager.h has CameraManager, and includes this file).
#ifndef OV002_CAMERA_MANAGER_DECLS_H
#define OV002_CAMERA_MANAGER_DECLS_H

#include <nitro/types.h>
#include <nitro/fx/fx.h>

struct CameraManager;
struct CameraController;
struct CameraTarget;
struct CameraNames;
template <class T>
struct NameId;

extern "C" {
extern CameraManager* cameraManager;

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

#endif
