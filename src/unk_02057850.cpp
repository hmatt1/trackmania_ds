// 0x02057850..0x020578f0 (.text), 0x020de1e8..0x020de210 (.data): one translation unit, Thumb.
//
// Unk_020578d4, the layer elements' base (src/unk_020578d4.h): its constructor and destructors. The object's
// functions come in the reverse of their order here; its virtual base thunks are copies the link takes from
// src/unk_020559dc.cpp's object, which comes first.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>

#include "unk_020578d4.h"

// X (src/unk_02046e5c.cpp): only a virtual destructor.
struct Unk_020dd5b8 {
    virtual ~Unk_020dd5b8() {}
};

Unk_020578d4::Unk_020578d4() : unk_04(0), unk_08(0), unk_0C(0), unk_10(1) {}

Unk_020578d4::~Unk_020578d4() { delete unk_0C; }
