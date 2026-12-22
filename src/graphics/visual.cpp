// 0x02057850..0x020578f0 (.text), 0x020de1e8..0x020de210 (.data): one translation unit, Thumb.
//
// Visual, the layer elements' base (src/graphics/visual.h): its constructor and destructors. The object's
// functions come in the reverse of their order here; its virtual base thunks are copies the link takes from
// src/graphics/visual3d.cpp's object, which comes first.
#include <nitro.h>

#include "visual.h"
#include "visual_context.h"

Visual::Visual() : visualType(0), drawOrder(0), context(0), visible(1) {}

Visual::~Visual() { delete context; }
