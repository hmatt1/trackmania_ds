// 0x020957d0..0x020958a4 (.text), 0x020e1624..0x020e1648 (.data): one translation unit, Thumb except vf4.
//
// LoadSaveState, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp, its index 3). The functions come in
// the reverse of their order here.
// Names are placeholders except where the code shows what a thing is.
#include <nitro/types.h>
#include <nitro/fx/fx.h>

#include "game_state.h"
#include "state_machine.h"
#include "save_tables.h"
#include "audio_manager.h"
#include "menus/text_table.h"
#include "race_state_machine.h"

// ---- what the unit uses from elsewhere ----

extern "C" void audioManagerSetMusicOn(AudioManager* self, u8 enable, fx32 fadeSeconds, s32 track);
extern "C" void saveScreenStart(int a, int b, int c, int d);

// Profile (src/io/save_tables.h) in place of a view; Profile was Unk_020957d4_Rec (a view) here.

// ---- the unit ----

// EVIDENCE: state 3, which BootState (state 0) switches to: entered from the mode switch (0x23) it starts the
//   save screen with job 0, load (saveScreenStart(3, 0, 1, 3)); back from it (0x55) it turns the menu music on
//   and goes to the splash screens (state 2), or switches mode when the language changed. Was Unk_02095884.
//   Workbench sessions recorded from boot (20261121-080229, 083029, 091809, 205434): entered twice each run, first
//   after BootState (saveScreenStart, f73), then back from the save screen (setNextState, f124).
struct LoadSaveState : GameState {
    LoadSaveState();
    virtual ~LoadSaveState();
    virtual void enter(int prevState);
    virtual void update(int frames);
};

LoadSaveState::LoadSaveState() : GameState(3, -1) {
}

LoadSaveState::~LoadSaveState() {
}

void LoadSaveState::enter(int prevState) {
    if (prevState == 0x23) {
        saveScreenStart(3, 0, 1, 3);
    } else if (prevState == 0x55) {
        SaveTables* tables = saveTables;
        if (tables->hasProfile != 0) {
            Profile* rec = (Profile*)tables->tables[tables->profile * 3].table;
            audioManagerSetMusicOn(audioManager, rec->menuMusic, 0xc00, 1);
        }
        if (textTable->language != textTable->loadedLanguage) {
            switchMode(0, 2, 1);
        } else {
            stateMachine->setNextState(2);
        }
    }
}

// REVISIT: update is ARM code in the ROM (the rest is Thumb); why the original had it in a code32 block is not known.
#include <nitro/code32.h>
void LoadSaveState::update(int frames) {
}
#include <nitro/codereset.h>

