// 0x0204279c..0x0204288c (.text), 0x020dd334..0x020dd35c (.data): one translation unit, ARM.
//
// BootState is the object at index 0 of StateMachine's table (src/unk_02042a10.cpp creates it first). The
// object's functions come in the reverse of their order here. Its .data is sorted by size: recordingEnabled (used
// elsewhere), then the vtable.
// Names are placeholders: an address, a vtable slot or an offset, nothing about what a thing is for.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "unk_02042aa4.h"
#include "unk_020ffbe0.h"
#include "unk_020ffc44.h"
#include "unk_020935ac.h"


// EVIDENCE: always 1 here; RaceResultScreen tests it before startRecording, before replaying lastRecording and in
//   startReplay. Medium: what clears it in other builds is not shown. Was data_020dd334.
s32 recordingEnabled = 1;

BootState::BootState() : GameState(0, -1) {
}

BootState::~BootState() {
}

void BootState::enter(int arg) {
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
}

void BootState::update(int arg) {
    if (brightnessFade->fading) {
        return;
    }
    TextTable* p = textTable;
    textTableSetLanguage(p, textTableDefaultLanguage(p));
    switchMode(0, 3, 1);
}

#include <nitro/codereset.h>
