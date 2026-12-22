// 0x0203cfe0..0x0203d010 (.text): ARM getter returning a counted pointer from offset 0x5c.
#include <nitro/types.h>

#include "ref_counted.h"

#include <nitro/code32.h>

struct Visual3dAnimSet : virtual RefCounted {};

// EVIDENCE: a view of Visual3d (visual3dGetAnimSet reads Visual3d::animSet at 0x5c). Was Unk_0203cfe0_Holder.
// REVISIT: kept view: Visual3d::animSet is a RefPtr<Visual> (src/graphics/visual3d.h) while it holds a Visual3dAnimSet
//   (a counted object, not a Visual); with Visual3d the getter would need a cast of the counted pointer.
struct Visual3dView {
    u8 unk_00[0x5c];
    RefPtr<Visual3dAnimSet> animSet;  // See src/graphics/visual3d.h (Visual3d). Was unk_5C.
};

// EVIDENCE: returns the Visual3d's animSet, its Visual3dAnimSet, which drawVisual3dContext binds to the model
//   (src/graphics/visual3d_context.cpp). Was func_0203cfe0.
extern "C" RefPtr<Visual3dAnimSet> visual3dGetAnimSet(Visual3dView* self) {
    return self->animSet;
}
