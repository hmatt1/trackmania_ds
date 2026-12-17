// 0x0204288c..0x02042a10 (.text): one translation unit, Thumb with an ARM region.
//
// StateMachine's functions other than its constructor and destructor (src/unk_02042aa4.h; those, with 0x02042b70,
// are in src/unk_02042a10.cpp). The object's functions come in the reverse of their order here.
// Names are placeholders (an address, a vtable slot or an offset) except where an EVIDENCE comment says otherwise
// (src/unk_02042aa4.h).
#include <nitro/types.h>
#include <vector>

#include <nitro/code32.h>
#include "unk_02006588.h"
#include "unk_02042aa4.h"
#include "unk_020ffc44.h"
#include "unk_0203df5c.h"
#include <nitro/codereset.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

void StateMachine::addState(GameState* obj) {
    states[obj->index] = obj;
    stateMasks[obj->index] = obj->mask;
}

GameState* StateMachine::getState(int i) {
    return states[i];
}

void StateMachine::setNextState(int i) {
    pending = states[i];
}

#include <nitro/code32.h>

void StateMachine::updateCurrent(int arg) {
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
        current->update(arg);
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
