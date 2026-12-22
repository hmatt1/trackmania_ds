// 0x02097604..0x0209763c (.text): one translation unit, Thumb.
//
// saveScreenShowResult sets the save screen (SaveScreen, src/menus/save_screen.cpp, the object at index 0x55) to its job 5
// with a result, like saveScreenStart there, and switches to it when asked.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>

#include "game_state.h"
#include "state_machine.h"

// ---- what the unit uses from elsewhere ----

// The save screen (src/menus/save_screen.cpp); only what this file sets.
struct SaveScreen : GameState {
    s32 nextState;  // the object to switch to when done
    s32 job;  // the job: 0..5
    s32 nextMode;  // 3: switch with setNextState, else switchMode(nextMode, nextState, 1)
    s32 unk_1C;
    s32 step;
    s32 frames;
    s32 result;  // the job's result
};

// ---- the unit ----

// EVIDENCE: saveScreenShowResult: SaveScreen's job 5 with the result to show (the error texts), then nextState. Was
//   func_02097604.
extern "C" void saveScreenShowResult(s32 result, BOOL now, s32 next, s32 how) {
    SaveScreen* screen = (SaveScreen*)stateMachine->getState(0x55);
    screen->result = result;
    screen->nextState = next;
    screen->job = 5;
    screen->nextMode = how;
    if (now) {
        stateMachine->setNextState(0x55);
    }
}
