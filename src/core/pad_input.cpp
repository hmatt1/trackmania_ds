// 0x020a7318..0x020a759c (.text), 0x020e2064..0x020e2074 (.data): one translation unit, ARM.
//
// PadInput (padInput, made and deleted in src/core/in_game_mode.cpp): seven words it fills from a table of two
// modes (padInputSetKeys) and three bytes it sets from them each frame through inputDevice's isHeld (padInputUpdate,
// called from ITCM). The eight empty functions before it are called only from overlay 2; their parameters are not
// known. The functions come in the reverse of their order here. Names still in placeholder form (an address, a vtable
// slot or an offset) say nothing about what a thing is for.
// DTCM .bss 0x027e0ba4: padInput itself (2026-12-10, docs/2026-12-10_dtcm_notes.md).
#include <nitro/types.h>

#include "input.h"

// EVIDENCE: the race's pad input: once a frame (padInputUpdate, from the frame code) it turns the keys held into a
//   throttle, brake and steer value, which LocalPlayer::applyControls copies (its PlayerInput) into the car's
//   CarControls; padInputSetKeys picks the keys of each. Was Unk_027e0ba4.
struct PadInput {
    u8 throttle;  // EVIDENCE: 0xff while throttleKey is held; LocalPlayer::applyControls' throttle. Was unk_04.
    u8 brake;  // EVIDENCE: 0xff while brakeKey is held; its brake. Was unk_05.
    s8 steer;  // EVIDENCE: 0x7f / -0x7f while steerLeftKey / steerRightKey is held; its steer. Was unk_06.
    s32 gear;  // EVIDENCE: applyControls' gear (gearboxSetGear with a manual gearbox). Was unk_08.
    u8 unk_0C;
    s32 throttleKey;  // EVIDENCE: the key mask tested for throttle (A, or the D-pad in the other hand). Was unk_10.
    s32 brakeKey;  // EVIDENCE: the key mask tested for brake. Was unk_14.
    s32 unk_18;  // NOTE: a key mask padInputSetKeys sets (Y, or left when swapHands) that nothing reads
    s32 steerLeftKey;  // EVIDENCE: the key mask giving steer 0x7f. Was unk_1C.
    s32 steerRightKey;  // EVIDENCE: the key mask giving steer -0x7f. Was unk_20.
    s32 unk_24;  // NOTE: unk_24/unk_28 key masks padInputSetKeys sets (R/L in scheme 0, A/B in scheme 1) that nothing reads
    s32 unk_28;
    s32 keyScheme;  // EVIDENCE: padInputSetKeys' first argument (0 or 1: the two key tables). Was unk_2C.
    u8 swapHands;  // EVIDENCE: padInputSetKeys' second argument: the key tables with the hands swapped. Was unk_30.
    s32 gearCount;  // EVIDENCE: InGameMode::enter copies the local car's forward gear count (Gearbox::gears.size()) into it after padInputReset; nothing reads it (a bound for gear?). Was unk_34.

    PadInput();
    virtual ~PadInput();
};

// The one PadInput (src/core/in_game_mode.cpp makes and deletes it), in DTCM.
// REVISIT: that this object defines it is read from the DTCM order, not shown: each singleton pointer of
// 0x027e0ba4..0x027e0c04 standing where its class's file stands in the link gives their order (by the
// constructors' modules and addresses); one object holding several of 0x027e0ba4..0x027e0bb8 (their creator
// src/core/in_game_mode.cpp, or overlay 2's RaceTrack object, linked after unk_020a0350.o by its ITCM part
// src/race/update_race.cpp, which uses all of them but 0bb0) would give it only by the size sort's chance order of
// equal-sized items. Each choice links to the same bytes; only the original's source or map would decide
// (docs/2026-12-10_dtcm_notes.md).
#include <nitro/dtcm_begin.h>
// EVIDENCE: the one PadInput. Was data_027e0ba4.
PadInput* padInput;
#include <nitro/dtcm_end.h>

extern "C" {
void func_020a7318(void);
void func_020a731c(void);
void func_020a7320(void);
void func_020a7324(void);
void func_020a7328(void);
void func_020a732c(void);
void func_020a7330(void);
void func_020a7334(void);
void padInputSetKeys(PadInput* self, int keyScheme, int swapHands);
void padInputUpdate(PadInput* self);
void padInputReset(PadInput* self);
}

#include <nitro/code32.h>

PadInput::PadInput() {
    throttle = 0;
    brake = 0;
    steer = 0;
    gear = 0;
    unk_0C = 0;
    keyScheme = 0;
    swapHands = 0;
    gearCount = 0;
}

PadInput::~PadInput() {}

// EVIDENCE: clears the values (InGameMode::enter, before padInputSetKeys). Was func_020a7518.
void padInputReset(PadInput* self) {
    self->throttle = 0;
    self->brake = 0;
    self->steer = 0;
    self->gear = 0;
    self->unk_0C = 0;
    self->gearCount = 0;
}

// EVIDENCE: see the class (inputDevice->isHeld on each key mask). Was func_020a743c.
void padInputUpdate(PadInput* self) {
    Input* in = inputDevice;
    self->throttle = 0;
    self->brake = 0;
    self->steer = 0;
    if (self->brakeKey != 0x800000 && in->isHeld(self->brakeKey)) {
        self->brake = 0xff;
    }
    if (self->throttleKey != 0x800000 && in->isHeld(self->throttleKey)) {
        self->throttle = 0xff;
    }
    if (self->steerLeftKey != 0x800000 && in->isHeld(self->steerLeftKey)) {
        self->steer = 0x7f;
        return;
    }
    if (self->steerRightKey != 0x800000 && in->isHeld(self->steerRightKey)) {
        self->steer = -0x7f;
    }
}

// EVIDENCE: sets the key masks from one of two tables (keyScheme), the hands swapped when swapHands; InGameMode::enter passes (0, 0).
//   Was func_020a7338.
void padInputSetKeys(PadInput* self, int keyScheme, int swapHands) {
    self->keyScheme = keyScheme;
    self->swapHands = swapHands;
    switch (keyScheme) {
    case 0:
        self->throttleKey = swapHands ? 0x20 : 1;
        self->brakeKey = swapHands ? 0x80 : 2;
        self->unk_18 = swapHands ? 0x20 : 0x800;
        self->steerLeftKey = swapHands ? 0x800 : 0x20;
        self->steerRightKey = swapHands ? 1 : 0x10;
        self->unk_24 = swapHands ? 0x200 : 0x100;
        self->unk_28 = swapHands ? 0x100 : 0x200;
        break;
    case 1:
        self->throttleKey = swapHands ? 0x200 : 0x100;
        self->brakeKey = swapHands ? 0x100 : 0x200;
        self->unk_18 = swapHands ? 0x20 : 0x800;
        self->steerLeftKey = swapHands ? 0x800 : 0x20;
        self->steerRightKey = swapHands ? 1 : 0x10;
        self->unk_24 = swapHands ? 0x10 : 1;
        self->unk_28 = swapHands ? 0x80 : 2;
        break;
    }
}

void func_020a7334(void) {}
void func_020a7330(void) {}
void func_020a732c(void) {}
void func_020a7328(void) {}
void func_020a7324(void) {}
void func_020a7320(void) {}
void func_020a731c(void) {}
void func_020a7318(void) {}
