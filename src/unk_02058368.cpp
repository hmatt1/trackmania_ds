// 0x02058368..0x02058474 (.text), 0x020f5724 (.bss, data_020f5724): one translation unit, Thumb.
//
// The list of layers (Unk_020f5724, data_020f5724, made on first use by the layers' constructor): its constructor
// (room for four), adding a layer and removing one. The object's functions come in the reverse of their order
// here, then the vector's erase.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro.h>
#include <vector>

#include "unk_020f5724.h"

// Made on first use by the layers' constructor (src/unk_020578f0.cpp).
extern "C" {
Unk_020f5724* data_020f5724;
}

Unk_020f5724::Unk_020f5724() { unk_00.reserve(4); }

void Unk_020f5724::func_020583c8(Unk_02057d90* p) {
    unk_00.push_back(p);
}

void Unk_020f5724::func_02058368(Unk_02057d90* p) {
    for (std::vector<Unk_02057d90*>::iterator it = unk_00.begin(); it != unk_00.end();) {
        if (*it == p) {
            it = unk_00.erase(it);
        } else {
            ++it;
        }
    }
}
