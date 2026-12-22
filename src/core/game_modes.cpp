// 0x02091d48..0x02091efc (.text), 0x020e137c..0x020e13c0 (.data): one translation unit, Thumb.
//
// GameModes: a list of three objects (of the classes made at 0x02093408, 0x02092da0 and 0x0209d574, other
// files') behind one interface, and two functions that call the interface's first two functions on one of them
// (3: none). The functions come in the reverse of their order here, then the vector's at.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>
#include <vector>

// The interface of the modes (GameMode).
#include "game_modes.h"

// See src/core/front_end_mode.cpp.
struct FrontEndMode : GameMode {
    FrontEndMode();
    virtual void enter();
    virtual void leave();
};

struct InGameMode : GameMode {
    InGameMode();
    virtual void enter();
    virtual void leave();
};

// EditorMode is defined in editor_mode.cpp (was Unk_0209d574); named only from the editor sound banks its enter loads,
//   not shown to be the track editor's mode (see the NOTE there).
struct EditorMode : GameMode {
    EditorMode();
    virtual void enter();
    virtual void leave();
};

// EVIDENCE: the list of the game's modes (FrontEndMode, InGameMode, EditorMode): ModeSwitchState leaves and
//   enters them by number. Was Unk_02091eb0.
struct GameModes {
    // EVIDENCE: the three modes by number (createModes pushes 0, 1, 2; enterMode/leaveMode index it). Was unk_04.
    std::vector<GameMode*> modes;

    GameModes();
    virtual ~GameModes();
    void createModes();
    void enterMode(int mode);
    void leaveMode(int mode);
};

GameModes::GameModes() { createModes(); }

GameModes::~GameModes() {}

// EVIDENCE: news the three modes in order (FrontEndMode 0, InGameMode 1, EditorMode 2); the constructor calls it. Was
//   func_02091d80.
void GameModes::createModes() {
    modes.push_back(new FrontEndMode());
    modes.push_back(new InGameMode());
    modes.push_back(new EditorMode());
}

// EVIDENCE: calls mode mode's enter (GameMode slot 0; 3: none); ModeSwitchState::update calls it for toMode. Was func_02091d64.
void GameModes::enterMode(int mode) {
    if (mode != 3) {
        modes.at(mode)->enter();
    }
}

// EVIDENCE: calls mode mode's leave (GameMode slot 1; 3: none); ModeSwitchState::update calls it for fromMode. Was func_02091d48.
void GameModes::leaveMode(int mode) {
    if (mode != 3) {
        modes.at(mode)->leave();
    }
}
