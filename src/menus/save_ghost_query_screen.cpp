// 0x020cde64..0x020cdfec (.text), 0x020e4c9c..0x020e4cf4 (.data): one translation unit, all ARM code.
//
// SaveGhostQueryScreen, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 0x73), derived from
// GameState (src/core/game_state.h). Its enter with 0x51 or 0x72 goes back to the object at returnState (0x98 at first);
// with another index it keeps that index in returnState, sets the texts "CustomDataSaveGhostTitle" and
// "CustomDataSaveNewGhostMsg" through the base MenuScreen's object's functions at 0x020bd640..0x020bd744, and
// goes to object 0x51. SaveGhostQueryScreen::setEntry sets entry of the instance 0x02042aa4 holds (0x020ca5a0 calls it). The
// destructor's copies come first, then the functions in the reverse of their order here.
#include <nitro/types.h>

#include "game_state.h"
#include "state_machine.h"

#include <nitro/code32.h>

// ---- what the unit uses from elsewhere (dsd's names) ----

extern "C" {
BOOL yesNoQueryAnsweredYes();
void yesNoQuerySetTitle(const char* text);
void yesNoQueryShowTitle(int showTitle);
void yesNoQuerySetMessage(const char* text);
void yesNoQueryShowMessage(int showMessage);
void yesNoQuerySetEditorBackground(int editorBackground);
}

// ---- the unit ----

// EVIDENCE: SaveGhostQueryScreen: state 0x73, sets the yes/no query (0x51) to "CustomDataSaveGhostTitle" /
//   "CustomDataSaveNewGhostMsg" and goes there, then back to the state it came from (SaveGhostScreen's blank slot
//   and overwrite lead here). Was Unk_020cdfa4.
struct SaveGhostQueryScreen : GameState {
    s32 returnState;  // EVIDENCE: the state enter came from (0x98 at first); it goes back there after the query. Was unk_10.
    s32 entry;  // EVIDENCE: the entry SaveGhostScreen chose (setEntry), -1 for none. Was unk_14.

    SaveGhostQueryScreen();
    // NOTE: inline for the order of its copies (D1, D0 at the start of the object):
    // docs/2026-11-30_mwcc_compiler_behaviour.md, "Copies of a vtable's inline functions".
    virtual ~SaveGhostQueryScreen() {}
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);

    // EVIDENCE: setEntry: the instance's entry (SaveGhostScreen: its chosen or blank slot entry, -1). Was
    //   func_020cdf80.
    static void setEntry(s32 entry_);
};

SaveGhostQueryScreen::SaveGhostQueryScreen() : GameState(0x73, 2), returnState(0x98), entry(-1) {}

void SaveGhostQueryScreen::setEntry(s32 entry_) {
    ((SaveGhostQueryScreen*)stateMachine->getState(0x73))->entry = entry_;
}

void SaveGhostQueryScreen::enter(int prevState) {
    if (prevState == 0x51) {
        if (yesNoQueryAnsweredYes()) {
            entry = -1;
        }
        stateMachine->setNextState(returnState);
        return;
    }
    if (prevState == 0x72) {
        if (entry != -1) {
            entry = -1;
        }
        stateMachine->setNextState(returnState);
        return;
    }
    returnState = prevState;
    entry = -1;
    yesNoQuerySetTitle("CustomDataSaveGhostTitle");
    yesNoQueryShowTitle(1);
    yesNoQuerySetMessage("CustomDataSaveNewGhostMsg");
    yesNoQueryShowMessage(1);
    yesNoQuerySetEditorBackground(1);
    stateMachine->setNextState(0x51);
}

void SaveGhostQueryScreen::leave(int nextState) {}

void SaveGhostQueryScreen::update(int frames) {
    stateMachine->setNextState(0x72);
}
