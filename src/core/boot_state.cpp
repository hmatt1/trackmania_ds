// 0x0204279c..0x0204288c (.text), 0x020dd334..0x020dd35c (.data): one translation unit, ARM.
//
// BootState is the object at index 0 of StateMachine's table (src/core/state_machine_states.cpp creates it first). The
// object's functions come in the reverse of their order here. Its .data is sorted by size: recordingEnabled (used
// elsewhere), then the vtable.
#include <nitro/types.h>

#include <nitro/code32.h>

#include "state_machine.h"
#include "menus/text_table.h"
#include "brightness_fade.h"
#include "race_state_machine.h"


// EVIDENCE: always 1 here; RaceResultScreen tests it before startRecording, before replaying lastRecording and in
//   startReplay. Medium: what clears it in other builds is not shown. Was data_020dd334.
s32 recordingEnabled = 1;

BootState::BootState() : GameState(0, -1) {
}

BootState::~BootState() {
}

void BootState::enter(int prevState) {
    brightnessFadeToWhite(brightnessFade, 0x3f, 0x3f, 0xf6);
}

void BootState::update(int frames) {
    if (brightnessFade->fading) {
        return;
    }
    TextTable* textTable_ = textTable;
    textTableSetLanguage(textTable_, textTableDefaultLanguage(textTable_));
    switchMode(0, 3, 1);
}

#include <nitro/codereset.h>

