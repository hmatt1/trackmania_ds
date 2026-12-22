// 0x0204288c..0x02042a10 (.text): one translation unit, Thumb with an ARM region.
//
// StateMachine's functions other than its constructor and destructor (src/core/state_machine.h; those, with 0x02042b70,
// are in src/core/state_machine_states.cpp). The object's functions come in the reverse of their order here.
// (src/core/state_machine.h).
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "race_state.h"
#include "state_machine.h"
#include "brightness_fade.h"
#include "application.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

void StateMachine::addState(GameState* obj) {
    states[obj->index] = obj;
    stateMasks[obj->index] = obj->mask;
}

GameState* StateMachine::getState(int index) {
    return states[index];
}

void StateMachine::setNextState(int index) {
    pending = states[index];
}

#include <nitro/code32.h>

void StateMachine::updateCurrent(int frames) {
    if (pending != NULL) {
        GameState* next = pending;
        pending = NULL;
        u32 id = next->index;
        int prev = 0x98;
        if (current != NULL) {
            current->leave(id);
            prev = current->index;
        }
        next->enter(prev);
        current = next;
    }
    if (pending == NULL) {
        current->update(frames);
    }
    brightnessFadeUpdate(brightnessFade);
}

#include <nitro/codereset.h>

void StateMachine::loadAll(u32 flags) {
    if (flags & 1) {
        frontEndLoadCount++;
    }
    if (flags & 2) {
        raceLoadCount++;
    }
    u32 mask = application->loadedOverlays;
    for (int i = 0; i < states.size(); i++) {
        GameState* obj = states[i];
        if (obj != NULL && (mask & stateMasks[i]) != 0) {
            obj->load(flags);
        }
    }
}

void StateMachine::unloadAll(u32 flags) {
    if (flags & 1) {
        frontEndLoadCount--;
    }
    if (flags & 2) {
        raceLoadCount--;
    }
    u32 mask = application->loadedOverlays;
    for (int i = 0; i < states.size(); i++) {
        GameState* obj = states[i];
        if (obj != NULL && (mask & stateMasks[i]) != 0) {
            obj->unload(flags);
        }
    }
}
