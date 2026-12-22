// StateMachine (src/core/state_machine.cpp, src/core/state_machine_states.cpp) keeps 0x99 objects derived from GameState in a
// table, each at its index; BootState (src/core/boot_state.cpp) is the one at index 0.
// src/race/race_state.cpp calls setNextState on stateMachine. No instruction-mode pragmas: the including file
// chooses.
#ifndef UNK_02042AA4_H
#define UNK_02042AA4_H

#include <nitro/types.h>
#include <vector>

#include "game_state.h"

// EVIDENCE: state 0, the first of the table: enter fades to white; then it sets textTable's default language and
//   does switchMode(0, 3, 1) (LoadSaveState). Was Unk_02042858.
//   Workbench sessions recorded from boot (20261121-080229 and four more): enter and update ran once each, the first
//   states to run (f65); update called textTableDefaultLanguage, textTableSetLanguage and switchMode, and
//   LoadSaveState::enter followed (f73).
struct BootState : GameState {
    BootState();
    virtual ~BootState();
    virtual void enter(int prevState);
    virtual void update(int frames);
};

// EVIDENCE: StateMachine: owns the 0x99 GameStates (createStates makes them, addState files each by its index), keeps
//   the current one and the one chosen next, and switches between them: updateCurrent (0x02042954) runs once per
//   elapsed frame from the main loop (Application::runFrames), calls current->leave(next), next->enter(previous), then
//   current->update(frames). Was Unk_02042aa4.
//   Its partial views, replaced by it (V3): Was Unk_ov002_0212e598_3634.
struct StateMachine {
    StateMachine();
    virtual ~StateMachine();
    // EVIDENCE: unloadAll/loadAll: call unload/load (vf6/vf2) on each state whose mask matches, with flag 1 when the
    //   front end is torn down/set up (0x02093408::vf1/vf0), flag 2 for a race (0x02092da0). Were func_0204288c and
    //   func_020428f0.
    void unloadAll(u32 flags);
    void loadAll(u32 flags);
    // EVIDENCE: updateCurrent: the per-frame switch and update above. Was func_02042954.
    void updateCurrent(int frames);
    // EVIDENCE: setNextState: keeps states[i] as the state updateCurrent switches to (the screens' goTo, 0x020935ac,
    //   the boot code's setNextState(0)). Was func_020429e8.
    void setNextState(int index);
    // EVIDENCE: getState: returns states[i] (callers cast it to the state at that index). Was func_020429f4.
    GameState* getState(int index);
    // EVIDENCE: addState: stores the state and its mask at its index. Was func_020429fc.
    void addState(GameState* obj);
    // EVIDENCE: createStates: news the 108 state classes and adds each (src/core/state_machine_states.cpp). Was func_02042b70.
    void createStates();

    std::vector<u32> stateMasks;     // per index: the state's mask. EVIDENCE: stateMasks. Was unk_04.
    std::vector<GameState*> states;  // per index: the state. EVIDENCE: states. Was unk_10.
    GameState* current;              // EVIDENCE: current: the state updateCurrent updates. Was unk_1C.
    GameState* pending;              // EVIDENCE: pending: set by setNextState, cleared by the switch. Was unk_20.
    // EVIDENCE: loadAll(1) increments it, unloadAll(1) decrements it: the front end's states are loaded while 1.
    //   Workbench session 20261217-143041: unloadAll 0 at f10780 (Quick Race starts), loadAll 1 at f11386 (after Quit);
    //   -142025 f11486 loadAll 1. Was unk_24.
    s32 frontEndLoadCount;
    // EVIDENCE: the same for flag 2, a race's states: session 20261217-143041 loadAll 1 at f10940 (the Quick Race
    //   loads), unloadAll 0 after Quit; -143328 0 then 1 at f15849 (Revenge reloads the race). Was unk_28.
    s32 raceLoadCount;
};

// EVIDENCE: stateMachine: the one StateMachine (created at boot by 0x0203df5c's setup). Was data_020f3634.
extern StateMachine* stateMachine;

#endif
