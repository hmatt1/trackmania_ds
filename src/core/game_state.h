// GameState: the base of the classes 0x02042b70 creates (src/core/state_machine_states.cpp) and of RaceState
// (src/race/race_state.cpp); src/core/game_state.cpp has its vtable. No instruction-mode pragmas: the including file
// chooses.
#ifndef UNK_02042750_H
#define UNK_02042750_H

#include <nitro/types.h>

// EVIDENCE: GameState: one of the 0x99 states StateMachine (0x02042aa4) keeps by index; StateMachine::updateCurrent
//   (0x02042954, called once per frame from Application::runFrames) switches to the state setNextState chose and calls its
//   update every frame. Every menu screen (MenuScreen, FrontEndScreen), the race and the editor states derive from it.
//   Slots: load/unload (vf2/vf6) are what StateMachine::loadAll/unloadAll (0x020428f0/0x0204288c) call on every state
//   whose mask matches when the front end (flag 1, 0x02093408) or a race (flag 2, 0x02092da0) is set up / torn down;
//   enter (vf3) gets the state left, leave (vf5) the state entered, update (vf4) the frames elapsed.
//   Was Unk_02042750.
//   Workbench sessions (all with a mode switch): load ran from StateMachine::loadAll (and the MenuScreen/FrontEndScreen
//   overrides that chain to it) when the front end or a race was set up (f70, f2695, f5116); unload ran from
//   StateMachine::unloadAll / FrontEndScreen::unload only when the front end was torn down for a race (f2519, f5025).
struct GameState {
    GameState(u32 index_, s32 mask_) : index(index_), mask(mask_), loaded(0), unk_0D(0) {}
    virtual ~GameState() {}
    virtual void load(u32 flags);     // EVIDENCE: load: see above (StateMachine::loadAll). Was vf2.
    virtual void enter(int prevState) {}    // EVIDENCE: enter: StateMachine::updateCurrent calls it with the old state. Was vf3.
    virtual void update(int frames) = 0; // EVIDENCE: update: StateMachine::updateCurrent, each frame. Was vf4.
    virtual void leave(int nextState) {}    // EVIDENCE: leave: StateMachine::updateCurrent calls it with the new state. Was vf5.
    virtual void unload(u32 flags);   // EVIDENCE: unload: see above (StateMachine::unloadAll). Was vf6.

    u32 index;  // index of the object in StateMachine's tables. EVIDENCE: index (addState stores it there). Was unk_04.
    s32 mask;  // StateMachine stores it beside the object and ands it with a mask before calling load and unload.
               // EVIDENCE: mask. Was unk_08.
    u8 loaded;  // EVIDENCE: loaded: GameState::load sets it, unload clears it. Was unk_0C.
    u8 unk_0D;
};

#endif
