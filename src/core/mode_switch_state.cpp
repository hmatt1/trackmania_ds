// 0x0209342c..0x020935ac (.text), 0x020e146c..0x020e1490 (.data), 0x020ffc54..0x020ffc58 (.bss): one translation
// unit. All of it is ARM code.
//
// ModeSwitchState, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x23). Its update runs
// once when its count reaches 1: it leaves the mode fromMode names and enters the one toMode names (gameModes,
// created on first use), then goes on to nextState. The functions come in the reverse of their order here.
#include <nitro/types.h>
#include <vector>

#include "game_state.h"
#include "state_machine.h"
#include "application.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere ----

// src/core/game_modes.cpp has its functions.
struct GameMode;
struct GameModes {
    std::vector<GameMode*> modes;  // See src/core/game_modes.cpp. Was unk_04.

    GameModes();
    virtual ~GameModes();
    void enterMode(int mode);
    void leaveMode(int mode);
};

// ---- the unit ----

// The list of three objects, created on first use (0x02096558 reads it too).
// EVIDENCE: the one GameModes (see src/core/game_modes.cpp). Was data_020ffc54.
GameModes* gameModes;

static inline GameModes* func_getList() {
    if (gameModes == 0) {
        gameModes = new GameModes();
    }
    return gameModes;
}

// EVIDENCE: game state 0x23: switchMode (src/race/track_info.cpp) fills it and switches to it; on its second update it
//   leaves one mode of gameModes, enters another and sets the next state. Was Unk_02093554.
struct ModeSwitchState : GameState {
    s32 fromMode;  // EVIDENCE: the mode update leaves (4 at first: none); switchMode copies toMode into it. Was unk_10.
    s32 toMode;    // EVIDENCE: the mode update enters (switchMode's first argument). Was unk_14.
    s32 nextState;  // EVIDENCE: update's setNextState (switchMode's second argument). Was unk_18.
    s32 updates;   // EVIDENCE: enter clears it, update counts its calls and acts on the second. Was unk_1C.
    u8 leaveFromMode;  // EVIDENCE: update leaves fromMode only while set (switchMode's third argument). Was unk_20.

    ModeSwitchState();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState_);
    // NOTE: inline only for the order of its copies (D1, D0 at the start of the object, as in the ROM):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~ModeSwitchState() {}
};

ModeSwitchState::ModeSwitchState() : GameState(0x23, -1) {
    fromMode = 4;
    toMode = 4;
    nextState = 5;
    updates = 0;
    leaveFromMode = 1;
}

void ModeSwitchState::enter(int prevState) {
    updates = 0;
}

void ModeSwitchState::update(int frames) {
    if (updates++ != 1) {
        return;
    }
    if (fromMode != 4 && leaveFromMode) {
        func_getList()->leaveMode(fromMode);
    }
    func_getList()->enterMode(toMode);
    stateMachine->setNextState(nextState);
    fromMode = toMode;
}

void ModeSwitchState::leave(int nextState_) {}
