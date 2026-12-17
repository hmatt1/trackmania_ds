// 0x02057850..0x020578f0 (.text), 0x020de1e8..0x020de210 (.data): one translation unit, Thumb.
//
// Visual, the layer elements' base (src/unk_020578d4.h): its constructor and destructors. The object's
// functions come in the reverse of their order here; its virtual base thunks are copies the link takes from
// src/unk_020559dc.cpp's object, which comes first.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_020578d4.h"
#include "unk_020dd5b8.h"

Visual::Visual() : visualType(0), drawOrder(0), context(0), visible(1) {}

Visual::~Visual() { delete context; }
