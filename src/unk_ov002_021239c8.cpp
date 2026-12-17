// Overlay 2, 0x021239c8..0x02123a88 (.text), 0x0212dcb8..0x0212dcd0 (.data): one translation unit, all ARM code.
//
// FixedCameraHandler ("FixedCamera" handler): reads optional "FOV" property (default 65.0) and registers a fixed
// camera with cameraManager (cameraManagerAddFixedCamera).
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "unk_020069b8.h"
#include "unk_02053a78.h"

#include <nitro/code32.h>

struct TrackObjectHandler {
    u8 unk_04;
    TrackObjectHandler() : unk_04(1) {}
    virtual ~TrackObjectHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t) = 0;
};

// EVIDENCE: overlay 2 registers it as the handler of the track's "FixedCamera" objects (src/unk_ov002_0211e7ac.cpp:408);
//   create reads "FOV" (65.0 by default) and adds the object's name and position to cameraManager's fixed cameras.
//   Was Unk_ov002_021239c8.
struct FixedCameraHandler : TrackObjectHandler {
    virtual ~FixedCameraHandler() {}
    virtual BOOL create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1, const VecFx32* r2,
                     LuaRef* t);
};

extern "C" {
extern void* cameraManager;
void cameraManagerAddFixedCamera(void* p, const Unk_020069b8_T<Unk_020f35fc>& name, const VecFx32* pos, fx32 fov);
}

BOOL FixedCameraHandler::create(const char* name, const VecFx32* pos, const VecFx32* r0, const VecFx32* r1,
                             const VecFx32* r2, LuaRef* t) {
    fx32 fov = FX32_CONST(65.0);
    if (t->has("FOV")) {
        fov = t->getNumber("FOV");
    }
    cameraManagerAddFixedCamera(cameraManager, Unk_020069b8_T<Unk_020f35fc>(name), pos, fov);
    return FALSE;
}
