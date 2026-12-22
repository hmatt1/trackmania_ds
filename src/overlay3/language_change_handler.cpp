// Overlay 3, 0x0211bb2c..0x0211bc88 (.text), 0x02126464..0x02126488 (.data): one translation unit, Thumb.
//
// FrontEndEntryState, one of the classes 0x02042b70 creates (src/core/state_machine_states.cpp), derived from GameState
// directly. Its vf3 runs when it is entered: from 2 it applies the language chosen (the texts' textTableSetLanguage), then,
// while the language shown differs from the language read (textTable's language and loadedLanguage), it calls
// switchMode(0, 1, 1), else it goes on to 0x90 (or back to 7 when textTableHasConsoleLanguage says no); from 7 the same test;
// from 0x23 (and from 0x91, which sets saveOnReturn) it takes both of the cross-fader's backgrounds off and calls
// saveScreenStart(5, 1, 1, 3). The functions come in the reverse of their order here.
// See docs/2026-12-10_object_ov003_0211bb2c_notes.md. Names are placeholders except where the code shows what a thing
// is.
#include <nitro/types.h>

#include "game_state.h"
#include "state_machine.h"
#include "menus/text_table.h"
#include "race_state_machine.h"

// ---- what the unit uses from elsewhere (dsd's names) ----

// REVISIT: the cross-fader backgroundFader (overlay 3, draft docs/drafts/unk_ov003_02115570.cpp.txt), only what this
// unit uses: its two parts' backgrounds (0x18 bytes each).
struct BackgroundFaderScreen {
    u8 unk_00[0x18];
};
struct BackgroundFader {
    virtual ~BackgroundFader();
    BackgroundFaderScreen unk_04[2];
};

extern "C" {
extern BackgroundFader* backgroundFader;

// the cross-fader's: takes a part's backgrounds off the layer
void removeBackgrounds(BackgroundFader* self, BackgroundFaderScreen* bg);
void saveScreenStart(int a, int b, int c, int d);
}

// ---- the unit ----

// EVIDENCE: FrontEndEntryState: state 1 (GameState(1, 1)), where the splashes go after the last: applies the
//   language chosen and goes on to the profile select (0x90) or the language select (7); entered from 0x23 or 0x91
//   it goes to the main menu (5). Was Unk_ov003_0211bc68.
//   Workbench sessions: entered after the splashes (20261121-083029 f68928, 20261121-091809 f73782: the language
//   calls, then setNextState) and after ProfileSlotMenuScreen::onItemChosen's setNextState (20261123-000950 f2212:
//   the 0x91 branch, removeBackgrounds twice, then saveScreenStart).
struct FrontEndEntryState : GameState {
    u8 saveOnReturn;  // EVIDENCE: set when entered from 0x91 (cleared from 2); coming back from 0x23 then starts the save screen. Was unk_0E.

    FrontEndEntryState();
    virtual ~FrontEndEntryState();
    virtual void enter(int prevState);
    virtual void update(int frames);
    virtual void leave(int nextState);
};

// Takes both of the cross-fader's backgrounds off.
static inline void clearBackgrounds() {  // Was Unk_ov003_0211bb2c_clear.
    BackgroundFader* backgroundFader_ = backgroundFader;
    removeBackgrounds(backgroundFader_, &backgroundFader_->unk_04[0]);
    removeBackgrounds(backgroundFader_, &backgroundFader_->unk_04[1]);
}

FrontEndEntryState::FrontEndEntryState() : GameState(1, 1), saveOnReturn(0) {}

FrontEndEntryState::~FrontEndEntryState() {}

void FrontEndEntryState::enter(int prevState) {
    if (prevState == 2) {
        saveOnReturn = 0;
        TextTable* textTable_ = textTable;
        if (!textTableHasConsoleLanguage(textTable_)) {
            stateMachine->setNextState(7);
            return;
        }
        textTableSetLanguage(textTable_, textTableDefaultLanguage(textTable_));
        if (textTable_->language != textTable_->loadedLanguage) {
            switchMode(0, 1, 1);
            return;
        }
        stateMachine->setNextState(0x90);
    } else if (prevState == 7) {
        TextTable* textTable_ = textTable;
        if (textTable_->language != textTable_->loadedLanguage) {
            switchMode(0, 1, 1);
            return;
        }
        stateMachine->setNextState(0x90);
    } else if (prevState == 0x23) {
        if (saveOnReturn) {
            clearBackgrounds();
            saveScreenStart(5, 1, 1, 3);
            return;
        }
        stateMachine->setNextState(0x90);
    } else if (prevState == 0x91) {
        saveOnReturn = 1;
        TextTable* textTable_ = textTable;
        if (textTable_->language != textTable_->loadedLanguage) {
            switchMode(0, 1, 1);
            return;
        }
        clearBackgrounds();
        saveScreenStart(5, 1, 1, 3);
    }
}

void FrontEndEntryState::update(int frames) {}

void FrontEndEntryState::leave(int nextState) {}

