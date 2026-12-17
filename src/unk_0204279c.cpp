// 0x0204279c..0x0204288c (.text), 0x020dd334..0x020dd35c (.data): one translation unit, ARM.
//
// Unk_02042858 is the object at index 0 of StateMachine's table (src/unk_02042a10.cpp creates it first). The
// object's functions come in the reverse of their order here. Its .data is sorted by size: data_020dd334 (used
// elsewhere), then the vtable.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"


s32 data_020dd334 = 1;

Unk_02042858::Unk_02042858() : GameState(0, -1) {
}

Unk_02042858::~Unk_02042858() {
}

void Unk_02042858::enter(int arg) {
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
}

void Unk_02042858::update(int arg) {
    if (brightnessFade->fading) {
        return;
    }
    TextTable* p = textTable;
    textTableSetLanguage(p, textTableDefaultLanguage(p));
    switchMode(0, 3, 1);
}

#include <nitro/codereset.h>
