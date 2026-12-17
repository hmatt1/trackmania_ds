// 0x02091d48..0x02091efc (.text), 0x020e137c..0x020e13c0 (.data): one translation unit, Thumb.
//
// GameModes: a list of three objects (of the classes made at 0x02093408, 0x02092da0 and 0x0209d574, other
// files') behind one interface, and two functions that call the interface's first two functions on one of them
// (3: none). The functions come in the reverse of their order here, then the vector's at.
// Names are placeholders except where an EVIDENCE comment gives the reason for one.
#include <nitro.h>
#include <vector>

// The interface, as far as this file calls it.
// EVIDENCE: what GameModes holds: one per mode, by number (0 FrontEndMode, 1 InGameMode, 2 Unk_0209d574);
//   ModeSwitchState enters one and leaves another. Was Unk_02091eb0_Elem.
// EVIDENCE (slots): enter is what enterMode calls (each mode loads its overlay, singletons and sounds there), leave
//   what leaveMode calls (each deletes them). Were vf0, vf1.
struct GameMode {
    virtual void enter() = 0;
    virtual void leave() = 0;
};

// See src/unk_02092e38.cpp.
struct FrontEndMode : GameMode {
    u32 index;  // See src/unk_02091efc.cpp. Was unk_04. (8 bytes in all)

    FrontEndMode();
    virtual void enter();
    virtual void leave();
};

struct InGameMode : GameMode {
    u32 index;  // See src/unk_02091efc.cpp. Was unk_04. (8 bytes in all)

    InGameMode();
    virtual void enter();
    virtual void leave();
};

struct Unk_0209d574 : GameMode {
    u32 index;  // See src/unk_02091efc.cpp. Was unk_04. (8 bytes in all)

    Unk_0209d574();
    virtual void enter();
    virtual void leave();
};

// EVIDENCE: the list of the game's modes (FrontEndMode, InGameMode, Unk_0209d574): ModeSwitchState leaves and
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

// EVIDENCE: news the three modes in order (FrontEndMode 0, InGameMode 1, mode 2); the constructor calls it. Was
//   func_02091d80.
void GameModes::createModes() {
    modes.push_back(new FrontEndMode());
    modes.push_back(new InGameMode());
    modes.push_back(new Unk_0209d574());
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
