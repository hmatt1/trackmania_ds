// Overlay 2, 0x021239c8..0x02123a88 (.text), 0x0212dcb8..0x0212dcd0 (.data): one translation unit, all ARM code.
//
// FixedCameraHandler ("FixedCamera" handler): reads optional "FOV" property (default 65.0) and registers a fixed
// camera with cameraManager (cameraManagerAddFixedCamera).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "name_table.h"
#include "lua_ref.h"

#include <nitro/code32.h>

struct TrackObjectHandler {
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    // NOTE: returns 0 (FALSE) on success and nonzero on failure: every override returns FALSE after making its
    //   object; CameraTriggerHandler::create returns TRUE only when it made no trigger (src/collision/camera_trigger_handler.cpp).
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table) = 0;
};

// EVIDENCE: overlay 2 registers it as the handler of the track's "FixedCamera" objects (src/overlay2/ov002_track_object_handlers_data.cpp:408);
//   create reads "FOV" (65.0 by default) and adds the object's name and position to cameraManager's fixed cameras.
//   Was Unk_ov002_021239c8.
struct FixedCameraHandler : TrackObjectHandler {
    virtual ~FixedCameraHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY, const VecFx32* axisZ,
                     LuaRef* table);
};

extern "C" {
extern void* cameraManager;
void cameraManagerAddFixedCamera(void* self, const NameId<CameraNames>& name, const VecFx32* pos, fx32 fov);
}

BOOL FixedCameraHandler::create(const char* name, const VecFx32* pos, const VecFx32* axisX, const VecFx32* axisY,
                             const VecFx32* axisZ, LuaRef* table) {
    fx32 fov = FX32_CONST(65.0);
    if (table->has("FOV")) {
        fov = table->getNumber("FOV");
    }
    cameraManagerAddFixedCamera(cameraManager, NameId<CameraNames>(name), pos, fov);
    return FALSE;
}
