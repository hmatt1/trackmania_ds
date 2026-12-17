// 0x0203cfe0..0x0203d010 (.text): ARM getter returning a counted pointer from offset 0x5c.
#include <nitro/types.h>

#include "unk_020065f0.h"

#include <nitro/code32.h>

struct Unk_0203cfe0_Target : virtual RefCounted {};

// EVIDENCE: a view of Visual3d (visual3dGetAnimSet reads Visual3d::animSet at 0x5c). Was Unk_0203cfe0_Holder.
struct Visual3dView {
    u8 unk_00[0x5c];
    RefPtr<Unk_0203cfe0_Target> animSet;  // See src/unk_020559dc.h (Visual3d). Was unk_5C.
};

// EVIDENCE: returns the Visual3d's animSet, its Visual3dAnimSet, which drawVisual3dContext binds to the model
//   (src/unk_02071d9c.cpp). Was func_0203cfe0.
extern "C" RefPtr<Unk_0203cfe0_Target> visual3dGetAnimSet(Visual3dView* self) {
    return self->animSet;
}
