// 0x020559dc..0x02055e14 (.text), 0x020d3814..0x020d3860 (.init), 0x020db5f4 (.ctor), 0x020ddd6c..0x020dddd8
// (.data), 0x020f56e8..0x020f5720 (.bss): one translation unit, Thumb.
//
// Visual3d (src/graphics/visual3d.h), the layer elements of type 1: its constructor and destructors, and its pool
// visual3dPool (made by the static initializer, its destructor 0x02055d44 registered for the end). The object's
// functions come in the reverse of their order here, then the pool's destructor and the virtual base thunks (the
// base's two come first: the base's own object, later in the link, has copies of them).
#include <nitro.h>

#include "visual3d.h"

// EVIDENCE: the pool of Visual3d, named "elVisual3d". Was data_020f56f4.
ObjectPool visual3dPool(0x136, "elVisual3d");

Visual3d::Visual3d()
    : scaleX(FX32_ONE), scaleY(FX32_ONE), scaleZ(FX32_ONE), animFrame(0), ambientR(0), ambientG(0), ambientB(0),
      ambientAlpha(FX32_ONE), diffuseR(FX32_ONE), diffuseG(FX32_ONE), diffuseB(FX32_ONE), diffuseAlpha(FX32_ONE), unk_84(0),
      alpha(0x1f), useAnimFrame(0), shadowVolume(0), useAmbient(0), useDiffuse(0), useAlpha(0), cull(1),
      swapCulling(0) {
    visualType = 1;
    MTX_Identity43(&matrix);
    drawOrder = 0x10;
}

Visual3d::~Visual3d() {
    animSet = 0;
    shader = 0;
}
