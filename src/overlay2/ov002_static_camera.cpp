// Overlay 2, 0x02124314..0x0212437c (.text), 0x0212dd28..0x0212dd60 (.data): one translation unit, all ARM code.
//
// StaticCamera: concrete CameraController camera subclass (vtable 0x0212dd28), constructed inlined at 0x0211e10c.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "camera_controller.h"

#include <nitro/code32.h>

// EVIDENCE: the camera of kind 5: its update and reset only call the base's, so its matrix stays what its users copy
//   into getMatrix(): TrackEditor (src/editor/track_editor.cpp, "puz/%s/%d") copies a saved view into it and switches to kind 5.
//   Was Unk_ov002_02124314.
//   Workbench sessions 20261210-141258/141300: TrackEditor::enter switched to kind 5 with a reset (cameraManagerSwitchTo
//   -> StaticCamera::reset, f5160) on entering the editor; its update never ran there (cameraManagerUpdate did not
//   run in the editor; TrackEditor::updateCamera did). Session 20261217-125958 (new Stadium/Sunrise track): the
//   same, TrackEditor::enter -> cameraManagerSwitchTo -> StaticCamera::reset at f5047; SpringCamera did not run.
struct StaticCamera : CameraController {
    virtual ~StaticCamera() {}
    virtual void reset();
    virtual void update(const CameraTarget* target, const VecFx32* vel, int flag);
    virtual int vf11();
};

void StaticCamera::reset() {
    CameraController::reset();
}

void StaticCamera::update(const CameraTarget* target, const VecFx32* vel, int flag) {
    CameraController::update(target, vel, flag);
}

int StaticCamera::vf11() {
    return 0;
}
